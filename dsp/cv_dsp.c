/* SPDX-License-Identifier: MPL-2.0 */
/* CVMaestro DSP engine:
 *   - 6-voice Consonant-Vowel (CV) live performance synthesizer
 *   - 16 distinct Initial Consonant Attack Transients (unified parametric transient core)
 *   - 16 rich Stable Sustaining Vowel Bodies (Chebyshev additive + saw/pulse + formant core)
 *   - Per-voice warm 2-pole State-Variable Tone Filter + soft warmth saturation + sub-octave
 *   - 8 Chorus / Modulation algorithms (Off, Studio, Dimen-D, Ensemble, Tri-Chr, Celeste, Rotary, Vib-Ch)
 *   - 8 Reverb space algorithms (Off, Room, Studio, Plate, Stage, Hall, Cathedral, Shimmer)
 *   - Stereo Ping-Pong Delay + stereo DC blocker + live demo
 *
 * Compiled at -O2 (fm1.toml: o2 = ["dsp/cv_dsp.c"]).
 * Hot per-sample inner loop runs from SRAM (PLAT_RAM_CODE) with ZERO XIP calls
 * and ZERO floating-point divisions. Instant boot (<0.1 ms). */

#include <stdint.h>
#include "plat.h"
#include "fastmath.h"
#include "cv_dsp.h"

#define CV_SR       44117.6f
#define CV_INV_SR   (1.0f / CV_SR)

#define CHR_LEN     2048u
#define CHR_MASK    (CHR_LEN - 1u)
#define DLY_LEN     16384u
#define DLY_MASK    (DLY_LEN - 1u)
#define SHIM_LEN    2048u
#define SHIM_MASK   (SHIM_LEN - 1u)

/* Dattorro-inspired stereo reverb tank (~32 KB float in PLAT_POOL) */
#define RV_AP1 149u
#define RV_AP2 113u
#define RV_AP3 367u
#define RV_AP4 271u
#define RV_LA1 643u
#define RV_LD1 1597u
#define RV_LA2 787u
#define RV_LD2 1217u
#define RV_RA1 691u
#define RV_RD1 1487u
#define RV_RA2 839u
#define RV_RD2 1151u

static float   chr_l[CHR_LEN] PLAT_POOL;
static float   chr_r[CHR_LEN] PLAT_POOL;
static int16_t dly_l[DLY_LEN] PLAT_POOL;
static int16_t dly_r[DLY_LEN] PLAT_POOL;
static float   shim_buf[SHIM_LEN] PLAT_POOL;

static float rv_ap1[RV_AP1] PLAT_POOL;
static float rv_ap2[RV_AP2] PLAT_POOL;
static float rv_ap3[RV_AP3] PLAT_POOL;
static float rv_ap4[RV_AP4] PLAT_POOL;
static float rv_la1[RV_LA1] PLAT_POOL;
static float rv_ld1[RV_LD1] PLAT_POOL;
static float rv_la2[RV_LA2] PLAT_POOL;
static float rv_ld2[RV_LD2] PLAT_POOL;
static float rv_ra1[RV_RA1] PLAT_POOL;
static float rv_rd1[RV_RD1] PLAT_POOL;
static float rv_ra2[RV_RA2] PLAT_POOL;
static float rv_rd2[RV_RD2] PLAT_POOL;

enum {
    ENV_IDLE = 0,
    ENV_ATK,
    ENV_DEC,
    ENV_SUS,
    ENV_REL
};

typedef struct {
    int32_t  note;
    uint32_t age;
    uint8_t  active;
    uint8_t  gate;
    uint8_t  held;
    uint8_t  vel;
    uint8_t  prs;
    uint8_t  amp_st;
    float    vel_f;
    float    pitch_cur;
    float    pitch_tgt;
    /* Vowel phase accumulators */
    float    ph1;
    float    ph2;
    float    ph_sub;
    /* Consonant phase accumulators & transient envelopes */
    float    ph_c1;
    float    ph_c2;
    float    con_env;                   /* main transient envelope */
    float    con_snap;                  /* ultra-fast 4-12 ms impact click/thump */
    float    con_nz_lp;                 /* shaped breath/bow/pick noise filter */
    /* Amplitude & tone filter states */
    float    amp_env;
    float    svf_lp;
    float    svf_bp;
    /* Block-rate precomputed per-voice scalars */
    float    inc1;
    float    inc2;
    float    inc_sub;
    float    inc_c1;
    float    inc_c2;
    float    svf_f;                     /* clamped SVF frequency coeff */
    float    svf_q;                     /* SVF damping coeff */
    float    fmt_mult;                  /* harmonic formant ratio for choir/cello/reed */
    float    con_gain;                  /* velocity-scaled consonant level */
    float    amp_scale;
    float    pan_l, pan_r;
} cv_voice_t;

typedef struct {
    uint32_t chr_wr;
    float    chr_ph_a, chr_ph_b;
    float    chr_lp_l, chr_lp_r;
    uint32_t dly_wr;
    float    dly_lp_l, dly_lp_r;
    float    dly_time_sm;
    uint32_t shim_wr;
    float    shim_ph;
    float    shim_lp;
    float    shim_dc_x, shim_dc_y;
    uint32_t rv_i1, rv_i2, rv_i3, rv_i4;
    uint32_t rv_la1, rv_ld1, rv_la2, rv_ld2;
    uint32_t rv_ra1, rv_rd1, rv_ra2, rv_rd2;
    float    rv_lpf_l, rv_lpf_r, rv_l_out, rv_r_out;
    float    rv_lfo_ph;
    float    dc_xl, dc_yl, dc_xr, dc_yr;
    uint32_t rng;
    float    trem_ph;
    float    peak_con;
    float    peak_vow;
    float    peak_l;
    float    peak_r;
} cv_fx_t;

typedef struct {
    uint32_t n;
    /* Consonant parameters (block-rate) */
    uint8_t  con_on;
    float    con_dec_c;
    float    con_snap_c;
    float    con_harm1;
    float    con_harm2;
    float    con_fm;
    float    con_nz;
    float    con_nz_a;                  /* noise LP coeff */
    float    con_hp;                    /* 0=warm lowpass noise, 1=bright crisp noise */
    float    con_blip;                  /* pitch scoop depth (brass/analog) */
    /* Vowel parameters (block-rate) */
    float    v_h1, v_h2, v_h3, v_h4;
    float    v_saw;
    float    v_pls;
    float    v_pw;
    float    v_fmt_amt;
    float    v_det_mix;
    float    v_sub;
    float    v_warm;                    /* warmth drive */
    /* ADSR & Tremolo */
    float    amp_atk, amp_dec, amp_sus, amp_rel;
    float    trem_inc, trem_dep;
    /* 8-Mode Chorus / Rotary */
    uint8_t  chr_on;
    uint8_t  chr_rotary;                /* 1 for Leslie rotary speaker AM+FM */
    float    chr_inc_a, chr_inc_b;
    float    chr_base_l, chr_base_r;
    float    chr_dep_a, chr_dep_b;
    float    chr_wet;
    float    chr_cross;                 /* stereo cross-mix / dimension width */
    float    chr_rot_am;                /* rotary amplitude modulation depth */
    /* Stereo Delay */
    float    dly_tgt, dly_fb, dly_mix;
    /* 8-Mode Reverb */
    uint8_t  rev_on;
    float    rev_decay;
    float    rev_damp;
    float    rev_diff;
    float    rev_mix;
    float    rev_shim;
    float    rev_pre_lp;
    /* Master gain */
    float    master_tgt;
} cv_block_t;

static cv_voice_t  voices[CV_VOICES];
static cv_fx_t     fx;
static cv_preset_t cur_p;
static cv_meter_t  meter;

static uint32_t voice_clock;
static float    vib_ph;
static float    bend_semi;
static float    mod_wheel;
static float    chan_prs;
static uint8_t  sustain_down;
static uint8_t  g_bend_range = 2u;
static uint8_t  g_vel_curve  = 1u;
static uint8_t  g_prs_dest   = 1u;
static float    gain_now;

/* Built-in live musical showcase demo (warm jazz-pop chords & melody!) */
typedef struct { uint8_t len; uint8_t n[4]; uint8_t vel; } demo_step_t;
static const demo_step_t DEMO_SEQ[12] = {
    { 3, { 48, 55, 60, 64 }, 96 },  /* Cmaj7 */
    { 1, { 67,  0,  0,  0 }, 88 },  /* G melody */
    { 2, { 64, 62,  0,  0 }, 84 },  /* E-D */
    { 3, { 45, 52, 57, 60 }, 94 },  /* Am7 */
    { 1, { 64,  0,  0,  0 }, 86 },  /* E */
    { 2, { 60, 59,  0,  0 }, 82 },  /* C-B */
    { 3, { 41, 48, 53, 57 }, 98 },  /* Fmaj7 */
    { 1, { 62,  0,  0,  0 }, 90 },  /* D */
    { 2, { 60, 57,  0,  0 }, 86 },  /* C-A */
    { 3, { 43, 50, 55, 59 }, 96 },  /* G6/9 */
    { 1, { 62,  0,  0,  0 }, 92 },  /* D */
    { 2, { 64, 67,  0,  0 }, 90 }   /* E-G */
};

static uint8_t  demo_on;
static uint32_t demo_step;
static uint32_t demo_samples;
static uint8_t  demo_held[4];

/* ------------------------------------------- ultra-fast SRAM inline helpers --- */

/* Fast parabolic sine for phase in [0, 1) — zero division, ~0.001 accuracy */
static inline __attribute__((always_inline)) float cv_sin(float ph)
{
    float x = ph - (float)(int32_t)ph;
    if (x < 0.0f) x += 1.0f;
    float s = (x < 0.5f) ? (4.0f * x * (1.0f - 2.0f * x))
                         : (-4.0f * (x - 0.5f) * (1.0f - 2.0f * (x - 0.5f)));
    return s * (0.775f + 0.225f * (s < 0.0f ? -s : s));
}

/* Fast soft analog tube/tape saturation — zero division! */
static inline __attribute__((always_inline)) float cv_sat(float x)
{
    if (x > 1.35f) return 0.90f;
    if (x < -1.35f) return -0.90f;
    return x * (1.0f - 0.182f * x * x);
}

static inline __attribute__((always_inline)) float cv_clampf(float x, float lo, float hi)
{
    return (x < lo) ? lo : (x > hi) ? hi : x;
}

static inline __attribute__((always_inline)) float cv_read_chr(const float *buf, uint32_t wr, float dly)
{
    int32_t di = (int32_t)dly;
    float frac = dly - (float)di;
    uint32_t i0 = (wr - (uint32_t)di) & CHR_MASK;
    uint32_t i1 = (i0 - 1u) & CHR_MASK;
    return buf[i0] + (buf[i1] - buf[i0]) * frac;
}

/* ----------------------------------------------------- SRAM hot render loop --- */

static PLAT_RAM_CODE __attribute__((noinline)) void cv_dsp_loop(int32_t *lr, const cv_block_t *b)
{
    uint32_t i, v;
    uint32_t n = b->n;
    float gnow = gain_now;
    float gtgt = b->master_tgt;
    uint32_t rng = fx.rng;
    float trem_ph = fx.trem_ph;
    float pk_con = fx.peak_con * 0.84f;
    float pk_vow = fx.peak_vow * 0.84f;
    float pk_l = fx.peak_l * 0.84f;
    float pk_r = fx.peak_r * 0.84f;

    for (i = 0; i < n; i++) {
        float mix_l = 0.0f;
        float mix_r = 0.0f;
        float trem_l = 1.0f, trem_r = 1.0f;

        /* Fast stereo tremolo LFO (Rhodes / Wurli / Vibraphone autopan!) */
        if (b->trem_dep > 0.002f) {
            float ts;
            trem_ph += b->trem_inc;
            if (trem_ph >= 1.0f) trem_ph -= 1.0f;
            ts = cv_sin(trem_ph) * b->trem_dep;
            trem_l = 1.0f - 0.42f * b->trem_dep + 0.42f * ts;
            trem_r = 1.0f - 0.42f * b->trem_dep - 0.42f * ts;
        }

        /* Fast xorshift noise for breath/bow/pick/hammer consonants */
        rng ^= rng << 13;
        rng ^= rng >> 17;
        rng ^= rng << 5;
        float wnoise = (float)(int32_t)(rng >> 9) * (1.0f / 4194304.0f);

        /* ========== 1. 6-VOICE CONSONANT-VOWEL SYNTHESIS ENGINE ========== */
        for (v = 0; v < CV_VOICES; v++) {
            cv_voice_t *vc = &voices[v];
            float amp, ph1, ph2, phs, vow = 0.0f, con = 0.0f, sig, lp, bp, hp;
            if (!vc->active) continue;

            /* Amplitude ADSR */
            amp = vc->amp_env;
            if (vc->amp_st == ENV_ATK) {
                amp += (1.03f - amp) * b->amp_atk;
                if (amp >= 1.0f) { amp = 1.0f; vc->amp_st = ENV_DEC; }
            } else if (vc->amp_st == ENV_DEC) {
                amp += (b->amp_sus - amp) * b->amp_dec;
                if (amp <= b->amp_sus + 0.002f) { amp = b->amp_sus; vc->amp_st = ENV_SUS; }
            } else if (vc->amp_st == ENV_SUS) {
                amp += (b->amp_sus - amp) * 0.003f;
            } else {
                amp -= amp * b->amp_rel;
                if (amp < 0.00025f) {
                    vc->amp_env = 0.0f; vc->active = 0u; vc->amp_st = ENV_IDLE; continue;
                }
            }
            vc->amp_env = amp;

            /* ===== A. INITIAL CONSONANT ATTACK TRANSIENT ===== */
            if (b->con_on && vc->con_env > 0.0008f) {
                float ce = vc->con_env;
                float sn = vc->con_snap;
                float blip = 1.0f + b->con_blip * sn;
                float pc1 = vc->ph_c1 + vc->inc_c1 * blip;
                float pc2 = vc->ph_c2 + vc->inc_c2;
                float nz, t1, t2;
                if (pc1 >= 1.0f) pc1 -= (float)(int32_t)pc1;
                if (pc2 >= 1.0f) pc2 -= (float)(int32_t)pc2;
                vc->ph_c1 = pc1;
                vc->ph_c2 = pc2;

                /* Shaped acoustic attack noise (felt thump / breath chiff / rosin bow / pick click) */
                vc->con_nz_lp += (wnoise - vc->con_nz_lp) * b->con_nz_a;
                nz = b->con_hp ? (wnoise - vc->con_nz_lp) : vc->con_nz_lp;

                /* Pitched transient partials (with optional metallic FM ping) */
                t2 = cv_sin(pc2);
                t1 = cv_sin(pc1 + b->con_fm * t2 * ce);

                con = (t1 * b->con_harm1 + t2 * b->con_harm2 + nz * b->con_nz * (0.45f + 0.55f * sn))
                      * ce * vc->con_gain;

                vc->con_env  = ce * b->con_dec_c;
                vc->con_snap = sn * b->con_snap_c;

                {
                    float ac = con < 0.0f ? -con : con;
                    if (ac > pk_con) pk_con = ac;
                }
            }

            /* ===== B. STABLE SUSTAINING VOWEL BODY ===== */
            ph1 = vc->ph1 + vc->inc1;
            if (ph1 >= 1.0f) ph1 -= 1.0f;
            vc->ph1 = ph1;

            ph2 = vc->ph2 + vc->inc2;
            if (ph2 >= 1.0f) ph2 -= 1.0f;
            vc->ph2 = ph2;

            phs = vc->ph_sub + vc->inc_sub;
            if (phs >= 1.0f) phs -= 1.0f;
            vc->ph_sub = phs;

            {
                /* Fast Chebyshev harmonic core (H1..H4 from 1 sine + 1 cosine!) */
                float s1 = cv_sin(ph1);
                float c1 = cv_sin(ph1 + 0.25f);
                float s2 = 2.0f * s1 * c1;
                float s3 = s1 * (3.0f - 4.0f * s1 * s1);
                float c2 = 1.0f - 2.0f * s1 * s1;
                float s4 = 2.0f * s2 * c2;
                float add = s1 * b->v_h1 + s2 * b->v_h2 + s3 * b->v_h3 + s4 * b->v_h4;

                /* Analog saw & narrow-pulse components (Brass, Strings, Clav, Combo) */
                float saw1 = 2.0f * ph1 - 1.0f;
                float pls1 = (ph1 < b->v_pw) ? 0.85f : -0.85f;
                float body = add + saw1 * b->v_saw + pls1 * b->v_pls;

                /* Cosine-windowed Formant resonator (Choir AAH/OOH, Cello, Reed) */
                if (b->v_fmt_amt > 0.01f) {
                    float win = 0.5f - 0.5f * c1;
                    float fph = ph1 * vc->fmt_mult;
                    float fmt = cv_sin(fph) * win * 1.45f;
                    body += fmt * b->v_fmt_amt;
                }

                /* Detuned 2nd ensemble oscillator for Grand Piano / Strings / Pads / Brass */
                if (b->v_det_mix > 0.01f) {
                    float d2 = (b->v_saw > 0.15f) ? (2.0f * ph2 - 1.0f) : cv_sin(ph2);
                    body = body * (1.0f - 0.32f * b->v_det_mix) + d2 * (0.68f * b->v_det_mix);
                }

                /* Warm -1 octave sub reinforcement */
                if (b->v_sub > 0.01f) {
                    body += cv_sin(phs) * b->v_sub * 0.52f;
                }

                vow = body * amp;
                {
                    float av = vow < 0.0f ? -vow : vow;
                    if (av > pk_vow) pk_vow = av;
                }
            }

            /* ===== C. CONSONANT + VOWEL FUSION -> WARM 2-POLE SVF TONE FILTER ===== */
            sig = vow + con;
            if (b->v_warm > 0.02f) {
                sig = cv_sat(sig * (1.0f + b->v_warm * 0.95f));
            }

            /* Dynamic cutoff brightness from velocity + amp envelope + transient punch */
            {
                float f = vc->svf_f * (0.58f + 0.42f * amp + 0.30f * vc->con_env);
                if (f > 0.78f) f = 0.78f;
                lp = vc->svf_lp;
                bp = vc->svf_bp;
                /* 2x oversampled chamberlin SVF step for silky stability up to high notes */
                hp = sig - lp - vc->svf_q * bp;
                bp += f * hp;
                lp += f * bp;
                hp = sig - lp - vc->svf_q * bp;
                bp += f * hp;
                lp += f * bp;
                vc->svf_lp = lp;
                vc->svf_bp = bp;
            }

            {
                float out = lp * vc->amp_scale;
                mix_l += out * vc->pan_l;
                mix_r += out * vc->pan_r;
            }
        }

        /* Apply stereo tremolo (Rhodes / Wurli / Vibraphone) */
        mix_l *= trem_l;
        mix_r *= trem_r;

        /* ========== 2. 8-ALGORITHM STEREO CHORUS / ENSEMBLE / ROTARY ========== */
        if (b->chr_on) {
            uint32_t wr = fx.chr_wr;
            float dry_l = mix_l, dry_r = mix_r;
            float pa = fx.chr_ph_a + b->chr_inc_a;
            float pb = fx.chr_ph_b + b->chr_inc_b;
            float la, lb, lc, dl1, dl2, dr1, dr2, wl, wrs;
            if (pa >= 1.0f) pa -= 1.0f;
            if (pb >= 1.0f) pb -= 1.0f;
            fx.chr_ph_a = pa;
            fx.chr_ph_b = pb;

            chr_l[wr] = dry_l;
            chr_r[wr] = dry_r;

            la = cv_sin(pa);
            lb = cv_sin(pa + 0.333333f);
            lc = cv_sin(pb);

            dl1 = b->chr_base_l + la * b->chr_dep_a + lc * b->chr_dep_b;
            dr1 = b->chr_base_r - la * b->chr_dep_a + cv_sin(pb + 0.25f) * b->chr_dep_b;
            dl2 = b->chr_base_l * 1.32f + lb * b->chr_dep_a * 0.85f;
            dr2 = b->chr_base_r * 1.32f + cv_sin(pa + 0.666667f) * b->chr_dep_a * 0.85f;

            wl  = 0.56f * cv_read_chr(chr_l, wr, dl1) + 0.44f * cv_read_chr(chr_r, wr, dl2);
            wrs = 0.56f * cv_read_chr(chr_r, wr, dr1) + 0.44f * cv_read_chr(chr_l, wr, dr2);

            /* Warm BBD analog filtering on wet chorus voices */
            fx.chr_lp_l += (wl  - fx.chr_lp_l) * 0.55f;
            fx.chr_lp_r += (wrs - fx.chr_lp_r) * 0.55f;

            if (b->chr_rotary) {
                /* Warm Leslie rotary speaker horn/drum stereo amplitude & doppler swirl */
                float am_l = 1.0f + b->chr_rot_am * la;
                float am_r = 1.0f - b->chr_rot_am * la;
                mix_l = (dry_l * (1.0f - b->chr_wet * 0.55f) + fx.chr_lp_l * b->chr_wet * 0.85f) * am_l;
                mix_r = (dry_r * (1.0f - b->chr_wet * 0.55f) + fx.chr_lp_r * b->chr_wet * 0.85f) * am_r;
            } else {
                float xl = fx.chr_lp_l + (fx.chr_lp_l - fx.chr_lp_r) * b->chr_cross;
                float xr = fx.chr_lp_r + (fx.chr_lp_r - fx.chr_lp_l) * b->chr_cross;
                mix_l = dry_l * (1.0f - b->chr_wet * 0.35f) + xl * b->chr_wet;
                mix_r = dry_r * (1.0f - b->chr_wet * 0.35f) + xr * b->chr_wet;
            }
            fx.chr_wr = (wr + 1u) & CHR_MASK;
        }

        /* ========== 3. STEREO PING-PONG DELAY ========== */
        if (b->dly_mix > 0.002f) {
            uint32_t wr = fx.dly_wr;
            int32_t dt_l, dt_r;
            float tap_l, tap_r, fb_l, fb_r;
            fx.dly_time_sm += (b->dly_tgt - fx.dly_time_sm) * 0.0009f;
            dt_l = (int32_t)fx.dly_time_sm;
            dt_r = (int32_t)(fx.dly_time_sm * 0.75f);
            if (dt_l < 64) dt_l = 64;
            if (dt_l > (int32_t)(DLY_LEN - 8u)) dt_l = (int32_t)(DLY_LEN - 8u);
            if (dt_r < 64) dt_r = 64;

            tap_l = (float)dly_l[(wr - (uint32_t)dt_l) & DLY_MASK] * (1.0f / 28000.0f);
            tap_r = (float)dly_r[(wr - (uint32_t)dt_r) & DLY_MASK] * (1.0f / 28000.0f);

            fx.dly_lp_l += (tap_l - fx.dly_lp_l) * 0.42f;
            fx.dly_lp_r += (tap_r - fx.dly_lp_r) * 0.42f;

            fb_l = cv_sat(mix_l + fx.dly_lp_r * b->dly_fb);
            fb_r = cv_sat(mix_r + fx.dly_lp_l * b->dly_fb);

            dly_l[wr] = (int16_t)cv_clampf(fb_l * 28000.0f, -32000.0f, 32000.0f);
            dly_r[wr] = (int16_t)cv_clampf(fb_r * 28000.0f, -32000.0f, 32000.0f);
            fx.dly_wr = (wr + 1u) & DLY_MASK;

            mix_l += fx.dly_lp_l * b->dly_mix;
            mix_r += fx.dly_lp_r * b->dly_mix;
        }

        /* ========== 4. 8-ALGORITHM STUDIO / HALL / PLATE / SHIMMER REVERB ========== */
        if (b->rev_on && b->rev_mix > 0.002f) {
            float rin = (mix_l + mix_r) * 0.44f;
            float d = b->rev_diff;
            float d2 = d * 0.85f;
            float dec = b->rev_decay;
            float dmp = b->rev_damp;
            float x, t, v, xl, xr, out_l, out_r;
            uint32_t t_rd, t_ld;

            /* Feed-forward octave-up Shimmer pitch-shifter (ZERO feedback loop!) */
            if (b->rev_shim > 0.005f) {
                uint32_t swr = fx.shim_wr;
                float sph, s1, s2, w1, w2, d1, d2s, sh, sh_dc;
                shim_buf[swr] = rin;
                sph = fx.shim_ph + (1.0f / 1024.0f);
                if (sph >= 1.0f) sph -= 1.0f;
                fx.shim_ph = sph;

                d1 = (1.0f - sph) * 1024.0f + 16.0f;
                d2s = (1.0f - (sph < 0.5f ? sph + 0.5f : sph - 0.5f)) * 1024.0f + 16.0f;
                w1 = (sph < 0.5f) ? (sph * 2.0f) : ((1.0f - sph) * 2.0f);
                w2 = 1.0f - w1;

                {
                    int32_t i1 = (int32_t)d1, i2 = (int32_t)d2s;
                    float f1 = d1 - (float)i1, f2 = d2s - (float)i2;
                    uint32_t a1 = (swr - (uint32_t)i1) & SHIM_MASK;
                    uint32_t a2 = (swr - (uint32_t)i2) & SHIM_MASK;
                    s1 = shim_buf[a1] + (shim_buf[(a1 - 1u) & SHIM_MASK] - shim_buf[a1]) * f1;
                    s2 = shim_buf[a2] + (shim_buf[(a2 - 1u) & SHIM_MASK] - shim_buf[a2]) * f2;
                }
                sh = s1 * w1 + s2 * w2;
                fx.shim_lp += (sh - fx.shim_lp) * 0.34f;
                sh_dc = fx.shim_lp - fx.shim_dc_x + 0.992f * fx.shim_dc_y;
                fx.shim_dc_x = fx.shim_lp;
                fx.shim_dc_y = sh_dc;
                rin += cv_sat(sh_dc) * b->rev_shim;
                fx.shim_wr = (swr + 1u) & SHIM_MASK;
            }

            /* 4-stage TRUE unity-gain Schroeder input diffuser (|H(jw)| == 1.000) */
            x = cv_sat(rin);
            t = rv_ap1[fx.rv_i1]; v = x + t * d;  rv_ap1[fx.rv_i1] = v; x = t - v * d;
            if (++fx.rv_i1 >= RV_AP1) fx.rv_i1 = 0u;
            t = rv_ap2[fx.rv_i2]; v = x + t * d;  rv_ap2[fx.rv_i2] = v; x = t - v * d;
            if (++fx.rv_i2 >= RV_AP2) fx.rv_i2 = 0u;
            t = rv_ap3[fx.rv_i3]; v = x + t * d2; rv_ap3[fx.rv_i3] = v; x = t - v * d2;
            if (++fx.rv_i3 >= RV_AP3) fx.rv_i3 = 0u;
            t = rv_ap4[fx.rv_i4]; v = x + t * d2; rv_ap4[fx.rv_i4] = v; x = t - v * d2;
            if (++fx.rv_i4 >= RV_AP4) fx.rv_i4 = 0u;

            /* Left figure-8 tank (strictly passive: loop gain <= dec < 0.82!) */
            xl = x + fx.rv_r_out * dec;
            t = rv_la1[fx.rv_la1]; v = xl - t * 0.50f; rv_la1[fx.rv_la1] = v; xl = t + v * 0.50f;
            if (++fx.rv_la1 >= RV_LA1) fx.rv_la1 = 0u;
            rv_ld1[fx.rv_ld1] = xl;
            if (++fx.rv_ld1 >= RV_LD1) fx.rv_ld1 = 0u;
            xl = rv_ld1[fx.rv_ld1];
            fx.rv_lpf_l += (xl - fx.rv_lpf_l) * dmp;
            xl = fx.rv_lpf_l * dec;
            t = rv_la2[fx.rv_la2]; v = xl + t * 0.42f; rv_la2[fx.rv_la2] = v; xl = t - v * 0.42f;
            if (++fx.rv_la2 >= RV_LA2) fx.rv_la2 = 0u;
            rv_ld2[fx.rv_ld2] = xl;
            if (++fx.rv_ld2 >= RV_LD2) fx.rv_ld2 = 0u;
            fx.rv_l_out = rv_ld2[fx.rv_ld2];

            /* Right figure-8 tank (strictly passive: loop gain <= dec < 0.82!) */
            xr = x + fx.rv_l_out * dec;
            t = rv_ra1[fx.rv_ra1]; v = xr - t * 0.50f; rv_ra1[fx.rv_ra1] = v; xr = t + v * 0.50f;
            if (++fx.rv_ra1 >= RV_RA1) fx.rv_ra1 = 0u;
            rv_rd1[fx.rv_rd1] = xr;
            if (++fx.rv_rd1 >= RV_RD1) fx.rv_rd1 = 0u;
            xr = rv_rd1[fx.rv_rd1];
            fx.rv_lpf_r += (xr - fx.rv_lpf_r) * dmp;
            xr = fx.rv_lpf_r * dec;
            t = rv_ra2[fx.rv_ra2]; v = xr + t * 0.42f; rv_ra2[fx.rv_ra2] = v; xr = t - v * 0.42f;
            if (++fx.rv_ra2 >= RV_RA2) fx.rv_ra2 = 0u;
            rv_rd2[fx.rv_rd2] = xr;
            if (++fx.rv_rd2 >= RV_RD2) fx.rv_rd2 = 0u;
            fx.rv_r_out = rv_rd2[fx.rv_rd2];

            t_rd = fx.rv_rd1 + 421u; if (t_rd >= RV_RD1) t_rd -= RV_RD1;
            t_ld = fx.rv_ld1 + 503u; if (t_ld >= RV_LD1) t_ld -= RV_LD1;
            out_l = 0.62f * fx.rv_l_out + 0.38f * rv_rd1[t_rd];
            out_r = 0.62f * fx.rv_r_out + 0.38f * rv_ld1[t_ld];

            mix_l += out_l * b->rev_mix;
            mix_r += out_r * b->rev_mix;
        }

        /* ========== 5. STEREO DC BLOCKER + MASTER GAIN + SOFT LIMITER ========== */
        {
            float yl = mix_l - fx.dc_xl + 0.9965f * fx.dc_yl;
            float yr = mix_r - fx.dc_xr + 0.9965f * fx.dc_yr;
            float al, ar;
            fx.dc_xl = mix_l; fx.dc_yl = yl;
            fx.dc_xr = mix_r; fx.dc_yr = yr;

            yl = cv_sat(yl * 0.85f);
            yr = cv_sat(yr * 0.85f);

            al = yl < 0.0f ? -yl : yl;
            ar = yr < 0.0f ? -yr : yr;
            if (al > pk_l) pk_l = al;
            if (ar > pk_r) pk_r = ar;

            gnow += (gtgt - gnow) * 0.010f;
            lr[2u * i]      = (int32_t)(yl * gnow);
            lr[2u * i + 1u] = (int32_t)(yr * gnow);
        }
    }

    gain_now    = gnow;
    fx.rng      = rng;
    fx.trem_ph  = trem_ph;
    fx.peak_con = pk_con;
    fx.peak_vow = pk_vow;
    fx.peak_l   = pk_l;
    fx.peak_r   = pk_r;
}

/* ------------------------------------------- block-rate helpers (XIP) --- */

static float cv_env_c(uint8_t val)
{
    float x = (float)val * 0.01f;
    float ms = 2.0f + x * x * 2400.0f;
    return 1.0f - fm_exp2f(-1.442695f / (ms * (CV_SR * 0.001f)));
}

static float cv_note_hz(float note)
{
    return 440.0f * fm_exp2f((note - 69.0f) * (1.0f / 12.0f));
}

static float cv_vel_map(uint8_t vel)
{
    float v = (float)vel * (1.0f / 127.0f);
    if (g_vel_curve == 0u) return fm_sqrtf(v);      /* SOFT */
    if (g_vel_curve == 2u) return v * v;           /* HARD */
    return v;                                      /* NORM */
}

static void cv_clear_fx(void)
{
    uint32_t i;
    for (i = 0; i < CHR_LEN; i++)  { chr_l[i] = 0.0f; chr_r[i] = 0.0f; }
    for (i = 0; i < DLY_LEN; i++)  { dly_l[i] = 0;    dly_r[i] = 0; }
    for (i = 0; i < SHIM_LEN; i++) { shim_buf[i] = 0.0f; }
    for (i = 0; i < RV_AP1; i++) rv_ap1[i] = 0.0f;
    for (i = 0; i < RV_AP2; i++) rv_ap2[i] = 0.0f;
    for (i = 0; i < RV_AP3; i++) rv_ap3[i] = 0.0f;
    for (i = 0; i < RV_AP4; i++) rv_ap4[i] = 0.0f;
    for (i = 0; i < RV_LA1; i++) rv_la1[i] = 0.0f;
    for (i = 0; i < RV_LD1; i++) rv_ld1[i] = 0.0f;
    for (i = 0; i < RV_LA2; i++) rv_la2[i] = 0.0f;
    for (i = 0; i < RV_LD2; i++) rv_ld2[i] = 0.0f;
    for (i = 0; i < RV_RA1; i++) rv_ra1[i] = 0.0f;
    for (i = 0; i < RV_RD1; i++) rv_rd1[i] = 0.0f;
    for (i = 0; i < RV_RA2; i++) rv_ra2[i] = 0.0f;
    for (i = 0; i < RV_RD2; i++) rv_rd2[i] = 0.0f;
}

static void cv_clear_voices(void)
{
    uint32_t v;
    for (v = 0; v < CV_VOICES; v++) {
        voices[v] = (cv_voice_t){0};
        voices[v].note = -1;
    }
}

/* ------------------------------------------- public DSP control API --- */

void cv_dsp_init(void)
{
    cv_clear_voices();
    fx = (cv_fx_t){0};
    fx.rng = 0x1983C571u;
    fx.dly_time_sm = 7200.0f;
    cv_clear_fx();
    meter = (cv_meter_t){0};
    voice_clock = 0u;
    vib_ph = 0.0f;
    bend_semi = 0.0f;
    mod_wheel = 0.0f;
    chan_prs = 0.0f;
    sustain_down = 0u;
    gain_now = 0.0f;
    demo_on = 0u;
    demo_step = 0u;
    demo_samples = 0u;
    demo_held[0] = demo_held[1] = demo_held[2] = demo_held[3] = 0u;
}

void cv_dsp_set_preset(const cv_preset_t *p)
{
    if (p) cur_p = *p;
}

void cv_dsp_set_global(uint8_t bend_range, uint8_t vel_curve, uint8_t prs_dest)
{
    g_bend_range = bend_range < 1u ? 1u : (bend_range > 12u ? 12u : bend_range);
    g_vel_curve  = vel_curve > 2u ? 1u : vel_curve;
    g_prs_dest   = prs_dest > 3u ? 1u : prs_dest;
}

static int32_t alloc_voice(int32_t note)
{
    uint32_t v;
    int32_t best = -1;
    uint32_t oldest = 0xFFFFFFFFu;

    /* Reuse same note if already active */
    for (v = 0; v < CV_VOICES; v++) {
        if (voices[v].active && voices[v].note == note) return (int32_t)v;
    }
    /* Prefer free voice */
    for (v = 0; v < CV_VOICES; v++) {
        if (!voices[v].active) return (int32_t)v;
    }
    /* Steal oldest releasing voice */
    for (v = 0; v < CV_VOICES; v++) {
        if (!voices[v].gate && voices[v].age < oldest) {
            oldest = voices[v].age;
            best = (int32_t)v;
        }
    }
    if (best >= 0) return best;
    /* Steal oldest active voice */
    oldest = 0xFFFFFFFFu;
    for (v = 0; v < CV_VOICES; v++) {
        if (voices[v].age < oldest) { oldest = voices[v].age; best = (int32_t)v; }
    }
    return best < 0 ? 0 : best;
}

static void trigger_voice(uint32_t idx, int32_t note, uint8_t vel, float det_semi, float pan)
{
    cv_voice_t *vc = &voices[idx];
    float vf = cv_vel_map(vel);
    float vs = (float)cur_p.vel_sens * 0.01f;
    float dyn = (1.0f - vs) + vs * vf;
    int legato = (cur_p.voice_mode == 2u && vc->active && vc->gate && cur_p.glide > 0u);

    vc->note = note;
    vc->age = ++voice_clock;
    vc->active = 1u;
    vc->gate = 1u;
    vc->held = 0u;
    vc->vel = vel;
    vc->prs = 0u;
    vc->vel_f = vf;
    vc->pitch_tgt = (float)note + det_semi;
    if (!legato || vc->pitch_cur < 1.0f) {
        vc->pitch_cur = vc->pitch_tgt;
        vc->ph1 = 0.0f;
        vc->ph2 = 0.25f;
        vc->ph_sub = 0.0f;
        vc->ph_c1 = 0.0f;
        vc->ph_c2 = 0.13f;
        vc->amp_st = ENV_ATK;
        vc->con_env = 1.0f;
        vc->con_snap = 1.0f;
    } else {
        vc->con_env = 0.35f;
        vc->con_snap = 0.20f;
    }

    vc->con_gain = (float)cur_p.con_lvl * 0.01f * (0.38f + 0.72f * dyn);
    vc->amp_scale = (0.18f + 0.22f * dyn) * ((cur_p.voice_mode == 1u) ? 0.62f : 1.0f);

    /* Stereo pan spread */
    {
        float sp = (float)cur_p.spread * 0.01f;
        float p = 0.5f + pan * 0.42f * sp;
        vc->pan_l = fm_sqrtf(cv_clampf(1.0f - p, 0.05f, 0.95f));
        vc->pan_r = fm_sqrtf(cv_clampf(p, 0.05f, 0.95f));
    }
}

void cv_dsp_note_on(int32_t note, uint8_t vel)
{
    if (vel == 0u) { cv_dsp_note_off(note); return; }
    if (note < 12) note = 12;
    if (note > 115) note = 115;

    if (cur_p.voice_mode == 2u) {
        /* MONO lead/bass */
        trigger_voice(0u, note, vel, 0.0f, 0.0f);
    } else if (cur_p.voice_mode == 1u) {
        /* UNI3: 3-note wide stereo unison */
        float d = (float)cur_p.detune * 0.0022f;
        trigger_voice(0u, note, vel,  0.0f,  0.0f);
        trigger_voice(1u, note, vel, -d,    -0.85f);
        trigger_voice(2u, note, vel,  d,     0.85f);
    } else {
        /* POLY6: 6-voice polyphony with musical stereo spread */
        static const float PAN6[6] = { -0.75f, 0.75f, -0.35f, 0.35f, -0.58f, 0.58f };
        int32_t idx = alloc_voice(note);
        trigger_voice((uint32_t)idx, note, vel, 0.0f, PAN6[idx % 6]);
    }
}

void cv_dsp_note_off(int32_t note)
{
    uint32_t v;
    for (v = 0; v < CV_VOICES; v++) {
        if (voices[v].active && voices[v].note == note && voices[v].gate) {
            if (sustain_down) {
                voices[v].held = 1u;
            } else {
                voices[v].gate = 0u;
                voices[v].amp_st = ENV_REL;
            }
        }
    }
}

void cv_dsp_poly_pressure(int32_t note, uint8_t prs)
{
    uint32_t v;
    for (v = 0; v < CV_VOICES; v++) {
        if (voices[v].active && voices[v].note == note) voices[v].prs = prs;
    }
}

void cv_dsp_channel_pressure(uint8_t prs) { chan_prs = (float)prs * (1.0f / 127.0f); }
void cv_dsp_pitch_bend(int32_t bend14)    { bend_semi = ((float)bend14 * (1.0f / 8192.0f)) * (float)g_bend_range; }
void cv_dsp_mod_wheel(uint8_t val)        { mod_wheel = (float)val * (1.0f / 127.0f); }

void cv_dsp_sustain(uint8_t down)
{
    uint32_t v;
    sustain_down = down ? 1u : 0u;
    if (!sustain_down) {
        for (v = 0; v < CV_VOICES; v++) {
            if (voices[v].active && voices[v].held) {
                voices[v].held = 0u;
                voices[v].gate = 0u;
                voices[v].amp_st = ENV_REL;
            }
        }
    }
}

void cv_dsp_all_notes_off(void)
{
    uint32_t v;
    sustain_down = 0u;
    for (v = 0; v < CV_VOICES; v++) {
        if (voices[v].active) {
            voices[v].gate = 0u;
            voices[v].held = 0u;
            voices[v].amp_st = ENV_REL;
        }
    }
}

void cv_dsp_panic(void)
{
    demo_on = 0u;
    cv_clear_voices();
    cv_clear_fx();
}

static void demo_release_held(void)
{
    uint32_t i;
    for (i = 0; i < 4u; i++) {
        if (demo_held[i]) {
            cv_dsp_note_off((int32_t)demo_held[i]);
            demo_held[i] = 0u;
        }
    }
}

void cv_dsp_demo_toggle(int on)
{
    if (on && !demo_on) {
        demo_on = 1u;
        demo_step = 0u;
        demo_samples = 1u;
    } else if (!on && demo_on) {
        demo_on = 0u;
        demo_release_held();
    }
}

int cv_dsp_demo_running(void) { return demo_on ? 1 : 0; }

void cv_dsp_get_meter(cv_meter_t *m)
{
    if (m) *m = meter;
}

/* ------------------------------------------- block setup & render entry --- */

static void setup_consonant(cv_block_t *blk, float *r1_out, float *r2_out)
{
    uint8_t ct = cur_p.con_type;
    float tone = (float)cur_p.con_tone * 0.01f;
    float d_ms = 8.0f + (float)cur_p.con_dec * (float)cur_p.con_dec * 0.032f; /* 8..328 ms */
    float r1 = 1.0f, r2 = 2.0f;

    blk->con_on = (ct != CV_CON_OFF && cur_p.con_lvl > 0u) ? 1u : 0u;
    blk->con_dec_c = fm_exp2f(-1.442695f / (d_ms * (CV_SR * 0.001f)));
    blk->con_snap_c = fm_exp2f(-1.442695f / (10.0f * (CV_SR * 0.001f)));
    blk->con_harm1 = 0.55f;
    blk->con_harm2 = 0.35f;
    blk->con_fm    = 0.0f;
    blk->con_nz    = 0.15f;
    blk->con_nz_a  = 0.12f + tone * 0.55f;
    blk->con_hp    = 0.0f;
    blk->con_blip  = 0.0f;

    switch (ct) {
    case CV_CON_HAMMER: /* Felt grand piano hammer thump + warm wood strike */
        r1 = 1.0f; r2 = 2.76f; blk->con_harm1 = 0.55f; blk->con_harm2 = 0.32f + tone * 0.35f;
        blk->con_nz = 0.42f; blk->con_nz_a = 0.08f + tone * 0.18f; blk->con_hp = 0.0f;
        break;
    case CV_CON_TINE:   /* Rhodes / Wurli electric piano sparkling bell tine */
        r1 = 1.0f; r2 = 7.0f; blk->con_harm1 = 0.25f; blk->con_harm2 = 0.65f + tone * 0.30f;
        blk->con_fm = 0.45f + tone * 0.65f; blk->con_nz = 0.12f; blk->con_hp = 1.0f;
        break;
    case CV_CON_KEYCLK: /* Hammond B3 9-contact key-click + 3rd harmonic percussion */
        r1 = 3.0f; r2 = 2.0f; blk->con_harm1 = 0.78f; blk->con_harm2 = 0.28f;
        blk->con_nz = 0.48f; blk->con_nz_a = 0.35f; blk->con_hp = 1.0f;
        blk->con_snap_c = fm_exp2f(-1.442695f / (4.5f * (CV_SR * 0.001f)));
        break;
    case CV_CON_PLUCK:  /* Acoustic guitar / harp finger string pluck */
        r1 = 2.0f; r2 = 3.0f; blk->con_harm1 = 0.55f; blk->con_harm2 = 0.45f;
        blk->con_fm = 0.35f; blk->con_nz = 0.28f; blk->con_hp = 1.0f;
        break;
    case CV_CON_PICK:   /* Crisp harpsichord / clavinet / steel-string plectrum */
        r1 = 3.0f; r2 = 5.0f; blk->con_harm1 = 0.50f; blk->con_harm2 = 0.55f;
        blk->con_fm = 0.70f + tone * 0.55f; blk->con_nz = 0.36f; blk->con_hp = 1.0f;
        break;
    case CV_CON_MALLET: /* Concert vibraphone / marimba wooden mallet strike */
        r1 = 1.0f; r2 = 3.98f; blk->con_harm1 = 0.42f; blk->con_harm2 = 0.62f;
        blk->con_nz = 0.22f; blk->con_nz_a = 0.14f + tone * 0.25f; blk->con_hp = 0.0f;
        break;
    case CV_CON_CHIME:  /* Celesta / glockenspiel shimmering metallic chime */
        r1 = 2.756f; r2 = 5.404f; blk->con_harm1 = 0.62f; blk->con_harm2 = 0.58f;
        blk->con_fm = 0.60f + tone * 0.50f; blk->con_nz = 0.08f; blk->con_hp = 1.0f;
        break;
    case CV_CON_BREATH: /* Concert flute / pan-pipe airy breath chiff */
        r1 = 2.0f; r2 = 1.0f; blk->con_harm1 = 0.22f; blk->con_harm2 = 0.12f;
        blk->con_nz = 0.85f; blk->con_nz_a = 0.22f + tone * 0.38f; blk->con_hp = 1.0f;
        break;
    case CV_CON_REED:   /* Sax / clarinet / oboe cane-reed tongue attack */
        r1 = 3.0f; r2 = 1.5f; blk->con_harm1 = 0.52f; blk->con_harm2 = 0.36f;
        blk->con_fm = 0.42f; blk->con_nz = 0.32f; blk->con_hp = 1.0f; blk->con_blip = -0.025f;
        break;
    case CV_CON_BRASS:  /* Trumpet / horn lip-blip pitch scoop + brass flare */
        r1 = 1.0f; r2 = 2.0f; blk->con_harm1 = 0.62f; blk->con_harm2 = 0.48f;
        blk->con_fm = 0.50f + tone * 0.45f; blk->con_nz = 0.18f; blk->con_blip = -0.042f;
        break;
    case CV_CON_BOW:    /* Violin / cello rosin bow-bite onset */
        r1 = 2.0f; r2 = 3.02f; blk->con_harm1 = 0.32f; blk->con_harm2 = 0.28f;
        blk->con_nz = 0.58f; blk->con_nz_a = 0.16f + tone * 0.28f; blk->con_hp = 1.0f;
        break;
    case CV_CON_SLAP:   /* Electric bass thumb-slap / string-pop */
        r1 = 1.0f; r2 = 4.0f; blk->con_harm1 = 0.68f; blk->con_harm2 = 0.52f;
        blk->con_fm = 0.72f; blk->con_nz = 0.44f; blk->con_hp = 1.0f; blk->con_blip = 0.085f;
        break;
    case CV_CON_TONGUE: /* Choir / vocal soft consonant T/K articulation */
        r1 = 2.0f; r2 = 4.0f; blk->con_harm1 = 0.26f; blk->con_harm2 = 0.22f;
        blk->con_nz = 0.68f; blk->con_nz_a = 0.38f + tone * 0.35f; blk->con_hp = 1.0f;
        break;
    case CV_CON_WOOD:   /* Hollow woody knock (marimba / kalimba / upright bass) */
        r1 = 1.5f; r2 = 2.5f; blk->con_harm1 = 0.56f; blk->con_harm2 = 0.44f;
        blk->con_nz = 0.46f; blk->con_nz_a = 0.10f + tone * 0.15f; blk->con_hp = 0.0f;
        break;
    case CV_CON_ANALOG: /* Punchy vintage synth transient zap */
        r1 = 1.0f; r2 = 2.0f; blk->con_harm1 = 0.72f; blk->con_harm2 = 0.42f;
        blk->con_fm = 0.85f * tone; blk->con_nz = 0.10f; blk->con_blip = 0.14f;
        break;
    default:
        break;
    }

    *r1_out = r1;
    *r2_out = r2;
}

static void setup_vowel(cv_block_t *blk, float *fmt_hz_out)
{
    uint8_t vt = cur_p.vow_type;
    float br = (float)cur_p.vow_tone * 0.01f;
    float fmt_hz = 900.0f;

    blk->v_h1 = 0.85f; blk->v_h2 = 0.25f; blk->v_h3 = 0.12f; blk->v_h4 = 0.05f;
    blk->v_saw = 0.0f; blk->v_pls = 0.0f; blk->v_pw = 0.5f;
    blk->v_fmt_amt = 0.0f;
    blk->v_det_mix = (float)cur_p.detune * 0.01f;
    blk->v_sub = (float)cur_p.sub_lvl * 0.01f;
    blk->v_warm = (float)cur_p.warmth * 0.01f;

    switch (vt) {
    case CV_VOW_GRAND:   /* Acoustic Grand Piano harmonic body */
        blk->v_h1 = 0.74f; blk->v_h2 = 0.38f + 0.18f * br; blk->v_h3 = 0.18f + 0.16f * br;
        blk->v_h4 = 0.08f + 0.14f * br; blk->v_saw = 0.10f * br;
        break;
    case CV_VOW_TINE:    /* Classic Rhodes / Wurli warm tine + subtle bark */
        blk->v_h1 = 0.90f; blk->v_h2 = 0.18f + 0.22f * br; blk->v_h3 = 0.08f + 0.18f * br;
        blk->v_h4 = 0.04f * br;
        break;
    case CV_VOW_B3:      /* Hammond B3 drawbar organ (888 / full) */
        blk->v_h1 = 0.62f; blk->v_h2 = 0.52f; blk->v_h3 = 0.36f + 0.20f * br;
        blk->v_h4 = 0.26f + 0.24f * br;
        break;
    case CV_VOW_COMBO:   /* Vox / Farfisa reedy combo organ */
        blk->v_h1 = 0.45f; blk->v_h2 = 0.25f; blk->v_h3 = 0.38f; blk->v_h4 = 0.22f;
        blk->v_pls = 0.36f + 0.24f * br; blk->v_pw = 0.28f;
        break;
    case CV_VOW_BRASS:   /* Warm analog horn & brass section */
        blk->v_h1 = 0.42f; blk->v_h2 = 0.28f; blk->v_h3 = 0.15f; blk->v_h4 = 0.08f;
        blk->v_saw = 0.62f + 0.26f * br; blk->v_pls = 0.16f; blk->v_pw = 0.38f;
        break;
    case CV_VOW_REED:    /* Hollow sax / clarinet / oboe / accordion */
        blk->v_h1 = 0.60f; blk->v_h2 = 0.10f; blk->v_h3 = 0.42f + 0.16f * br; blk->v_h4 = 0.06f;
        blk->v_pls = 0.34f + 0.18f * br; blk->v_pw = 0.50f;
        blk->v_fmt_amt = 0.28f + 0.24f * br; fmt_hz = 850.0f + br * 950.0f;
        break;
    case CV_VOW_STRINGS: /* Lush dual-detuned bowed orchestral strings */
        blk->v_h1 = 0.35f; blk->v_h2 = 0.24f; blk->v_h3 = 0.16f; blk->v_h4 = 0.10f;
        blk->v_saw = 0.68f + 0.22f * br; blk->v_fmt_amt = 0.18f; fmt_hz = 1150.0f + br * 700.0f;
        break;
    case CV_VOW_CELLO:   /* Deep resonant solo cello / chamber viola */
        blk->v_h1 = 0.50f; blk->v_h2 = 0.32f; blk->v_h3 = 0.20f; blk->v_h4 = 0.10f;
        blk->v_saw = 0.45f + 0.18f * br; blk->v_fmt_amt = 0.42f + 0.22f * br; fmt_hz = 520.0f + br * 560.0f;
        break;
    case CV_VOW_NYLON:   /* Warm acoustic guitar / harp / upright plucked body */
        blk->v_h1 = 0.78f; blk->v_h2 = 0.36f + 0.14f * br; blk->v_h3 = 0.18f + 0.14f * br;
        blk->v_h4 = 0.06f + 0.10f * br; blk->v_pls = 0.12f * br; blk->v_pw = 0.35f;
        break;
    case CV_VOW_CLAV:    /* Funky narrow-pulse Clavinet / Harpsichord */
        blk->v_h1 = 0.32f; blk->v_h2 = 0.26f; blk->v_h3 = 0.24f; blk->v_h4 = 0.22f;
        blk->v_pls = 0.66f + 0.24f * br; blk->v_pw = 0.16f + 0.12f * (1.0f - br);
        break;
    case CV_VOW_VIBES:   /* Pure concert vibraphone / marimba / celesta bar */
        blk->v_h1 = 0.96f; blk->v_h2 = 0.08f * br; blk->v_h3 = 0.06f + 0.12f * br; blk->v_h4 = 0.03f * br;
        break;
    case CV_VOW_CHOIR_A: /* Lush human 'AAH' choral vowel */
        blk->v_h1 = 0.52f; blk->v_h2 = 0.24f; blk->v_h3 = 0.12f; blk->v_h4 = 0.06f;
        blk->v_fmt_amt = 0.64f + 0.24f * br; fmt_hz = 730.0f + br * 520.0f;
        break;
    case CV_VOW_CHOIR_O: /* Haunting velvet 'OOH / EEH' vocal vowel */
        blk->v_h1 = 0.66f; blk->v_h2 = 0.18f; blk->v_h3 = 0.08f; blk->v_h4 = 0.04f;
        blk->v_fmt_amt = 0.56f + 0.28f * br; fmt_hz = 380.0f + br * 1350.0f;
        break;
    case CV_VOW_FLUTE:   /* Silky pure concert flute / pan-pipe */
        blk->v_h1 = 0.92f; blk->v_h2 = 0.16f + 0.18f * br; blk->v_h3 = 0.05f * br; blk->v_h4 = 0.0f;
        break;
    case CV_VOW_WARMPAD: /* Lush detuned analog velvet stage pad */
        blk->v_h1 = 0.52f; blk->v_h2 = 0.30f; blk->v_h3 = 0.16f; blk->v_h4 = 0.08f;
        blk->v_saw = 0.44f + 0.20f * br; blk->v_pls = 0.22f; blk->v_pw = 0.42f;
        break;
    case CV_VOW_BASS:    /* Fat, tight live electric / synth bass */
        blk->v_h1 = 0.76f; blk->v_h2 = 0.44f + 0.18f * br; blk->v_h3 = 0.22f + 0.18f * br;
        blk->v_h4 = 0.10f * br; blk->v_saw = 0.28f * br;
        break;
    default:
        break;
    }

    *fmt_hz_out = fmt_hz;
}

static void setup_chorus(cv_block_t *blk)
{
    uint8_t ct = cur_p.chr_type;
    float mix = (float)cur_p.chr_mix * 0.01f;
    float spd = 0.45f + (float)cur_p.chr_rate * 0.015f; /* 0.45x .. 1.95x */

    blk->chr_on = (ct != CV_CHR_OFF && cur_p.chr_mix > 0u) ? 1u : 0u;
    blk->chr_rotary = 0u;
    blk->chr_inc_a  = 0.42f * spd * CV_INV_SR;
    blk->chr_inc_b  = 0.78f * spd * CV_INV_SR;
    blk->chr_base_l = 380.0f;
    blk->chr_base_r = 410.0f;
    blk->chr_dep_a  = 75.0f;
    blk->chr_dep_b  = 18.0f;
    blk->chr_wet    = mix * 0.75f;
    blk->chr_cross  = 0.0f;
    blk->chr_rot_am = 0.0f;

    switch (ct) {
    case CV_CHR_STUDIO:  /* Classic warm 2-voice stereo studio chorus */
        blk->chr_inc_a = 0.42f * spd * CV_INV_SR; blk->chr_inc_b = 0.73f * spd * CV_INV_SR;
        blk->chr_base_l = 340.0f; blk->chr_base_r = 370.0f;
        blk->chr_dep_a = 72.0f; blk->chr_dep_b = 14.0f;
        blk->chr_wet = mix * 0.68f; blk->chr_cross = 0.12f;
        break;
    case CV_CHR_DIMEN:   /* Wide Dimension-D spatial stereo widening (subtle pitch!) */
        blk->chr_inc_a = 0.28f * spd * CV_INV_SR; blk->chr_inc_b = 0.51f * spd * CV_INV_SR;
        blk->chr_base_l = 220.0f; blk->chr_base_r = 290.0f;
        blk->chr_dep_a = 34.0f; blk->chr_dep_b = 10.0f;
        blk->chr_wet = mix * 0.78f; blk->chr_cross = 0.36f;
        break;
    case CV_CHR_ENSEM:   /* Lush 3-phase Solina / string-machine BBD ensemble */
        blk->chr_inc_a = 0.56f * spd * CV_INV_SR; blk->chr_inc_b = 5.60f * CV_INV_SR;
        blk->chr_base_l = 420.0f; blk->chr_base_r = 460.0f;
        blk->chr_dep_a = 115.0f; blk->chr_dep_b = 22.0f;
        blk->chr_wet = mix * 0.84f; blk->chr_cross = 0.22f;
        break;
    case CV_CHR_TRICHR:  /* Deep 80s studio rack Tri-Stereo Chorus */
        blk->chr_inc_a = 0.34f * spd * CV_INV_SR; blk->chr_inc_b = 0.89f * spd * CV_INV_SR;
        blk->chr_base_l = 520.0f; blk->chr_base_r = 610.0f;
        blk->chr_dep_a = 155.0f; blk->chr_dep_b = 42.0f;
        blk->chr_wet = mix * 0.82f; blk->chr_cross = 0.28f;
        break;
    case CV_CHR_CELESTE: /* Shimmering slow concert celeste detune */
        blk->chr_inc_a = 0.16f * spd * CV_INV_SR; blk->chr_inc_b = 0.29f * spd * CV_INV_SR;
        blk->chr_base_l = 640.0f; blk->chr_base_r = 710.0f;
        blk->chr_dep_a = 175.0f; blk->chr_dep_b = 28.0f;
        blk->chr_wet = mix * 0.72f; blk->chr_cross = 0.18f;
        break;
    case CV_CHR_ROTARY:  /* Warm Leslie stereo rotary speaker swirl */
        blk->chr_rotary = 1u;
        blk->chr_inc_a = (0.75f + (float)cur_p.chr_rate * 0.058f) * CV_INV_SR; /* slow->fast horn! */
        blk->chr_inc_b = (0.40f + (float)cur_p.chr_rate * 0.032f) * CV_INV_SR;
        blk->chr_base_l = 160.0f; blk->chr_base_r = 185.0f;
        blk->chr_dep_a = 44.0f; blk->chr_dep_b = 14.0f;
        blk->chr_wet = mix * 0.85f;
        blk->chr_rot_am = 0.18f + mix * 0.26f;
        break;
    case CV_CHR_VIBCH:   /* Expressive dual-rate vibrato + chorus wash */
        blk->chr_inc_a = 4.6f * (0.6f + (float)cur_p.chr_rate * 0.008f) * CV_INV_SR;
        blk->chr_inc_b = 0.45f * spd * CV_INV_SR;
        blk->chr_base_l = 280.0f; blk->chr_base_r = 340.0f;
        blk->chr_dep_a = 42.0f; blk->chr_dep_b = 88.0f;
        blk->chr_wet = mix * 0.76f; blk->chr_cross = 0.20f;
        break;
    default:
        break;
    }
}

static void setup_reverb(cv_block_t *blk)
{
    uint8_t rt = cur_p.rev_type;
    float mix  = (float)cur_p.rev_mix * 0.01f;
    float sz   = (float)cur_p.rev_size * 0.01f;

    blk->rev_on    = (rt != CV_REV_OFF && cur_p.rev_mix > 0u) ? 1u : 0u;
    blk->rev_decay = 0.48f + sz * 0.42f;
    blk->rev_damp  = 0.42f;
    blk->rev_diff  = 0.65f;
    blk->rev_mix   = mix * 0.82f;
    blk->rev_shim  = 0.0f;

    switch (rt) {
    case CV_REV_ROOM:   /* Tight intimate wooden live room */
        blk->rev_decay = 0.26f + sz * 0.24f;
        blk->rev_damp  = 0.42f;
        blk->rev_diff  = 0.54f;
        blk->rev_mix   = mix * 0.65f;
        break;
    case CV_REV_STUDIO: /* Clean balanced studio chamber */
        blk->rev_decay = 0.34f + sz * 0.26f;
        blk->rev_damp  = 0.52f;
        blk->rev_diff  = 0.60f;
        blk->rev_mix   = mix * 0.68f;
        break;
    case CV_REV_PLATE:  /* Classic bright EMT-140 gold-foil plate */
        blk->rev_decay = 0.42f + sz * 0.28f;
        blk->rev_damp  = 0.68f;
        blk->rev_diff  = 0.66f;
        blk->rev_mix   = mix * 0.72f;
        break;
    case CV_REV_STAGE:  /* Warm natural live club / stage space */
        blk->rev_decay = 0.40f + sz * 0.28f;
        blk->rev_damp  = 0.48f;
        blk->rev_diff  = 0.64f;
        blk->rev_mix   = mix * 0.70f;
        break;
    case CV_REV_HALL:   /* Lush symphonic concert hall (strictly passive) */
        blk->rev_decay = 0.46f + sz * 0.30f;
        blk->rev_damp  = 0.46f;
        blk->rev_diff  = 0.66f;
        blk->rev_mix   = mix * 0.75f;
        break;
    case CV_REV_CATHDR: /* Vast majestic stone cathedral (strictly passive) */
        blk->rev_decay = 0.52f + sz * 0.28f;
        blk->rev_damp  = 0.38f;
        blk->rev_diff  = 0.68f;
        blk->rev_mix   = mix * 0.76f;
        break;
    case CV_REV_SHIMMR: /* Ethereal feed-forward octave-up shimmer halo */
        blk->rev_decay = 0.48f + sz * 0.26f;
        blk->rev_damp  = 0.50f;
        blk->rev_diff  = 0.66f;
        blk->rev_mix   = mix * 0.72f;
        blk->rev_shim  = 0.20f + sz * 0.16f;
        break;
    default:
        break;
    }
}

void cv_dsp_render(int32_t *lr, uint32_t n, uint32_t master_q12)
{
    cv_block_t blk;
    uint32_t v, active_cnt = 0u;
    float r1 = 1.0f, r2 = 2.0f, fmt_hz = 900.0f;
    float vib_hz, vib_val, det_ratio, glide_c, base_cut;

    /* Advance built-in live musical demo */
    if (demo_on) {
        if (demo_samples <= n) {
            uint32_t i;
            const demo_step_t *st = &DEMO_SEQ[demo_step];
            demo_release_held();
            for (i = 0; i < 4u; i++) {
                if (st->n[i]) {
                    cv_dsp_note_on((int32_t)st->n[i], st->vel);
                    demo_held[i] = st->n[i];
                }
            }
            demo_step = (demo_step + 1u) % 12u;
            demo_samples = (uint32_t)st->len * 10500u; /* ~126 BPM live groove */
        } else {
            demo_samples -= n;
        }
    }

    /* Block-rate vibrato LFO */
    vib_hz = 1.8f + (float)cur_p.vib_rate * 0.068f;
    vib_ph += vib_hz * (float)n * CV_INV_SR;
    if (vib_ph >= 1.0f) vib_ph -= (float)(int32_t)vib_ph;
    vib_val = fm_sin_turns(vib_ph);

    /* Configure Consonant, Vowel, Chorus, and Reverb at block rate */
    blk = (cv_block_t){0};
    blk.n = n;
    setup_consonant(&blk, &r1, &r2);
    setup_vowel(&blk, &fmt_hz);
    setup_chorus(&blk);
    setup_reverb(&blk);

    blk.amp_atk = cv_env_c(cur_p.amp_atk);
    blk.amp_dec = cv_env_c(cur_p.amp_dec);
    blk.amp_sus = (float)cur_p.amp_sus * 0.01f;
    blk.amp_rel = cv_env_c(cur_p.amp_rel);
    blk.trem_inc = (1.6f + (float)cur_p.vib_rate * 0.055f) * CV_INV_SR;
    blk.trem_dep = (float)cur_p.tremolo * 0.01f;

    blk.dly_tgt = 2400.0f + (float)cur_p.dly_time * 134.0f;
    blk.dly_fb  = 0.18f + (float)cur_p.dly_mix * 0.0018f;
    blk.dly_mix = (float)cur_p.dly_mix * 0.0056f;
    blk.master_tgt = (float)master_q12 * (1.0f / 4096.0f) * 8600000.0f;

    det_ratio = fm_exp2f(((float)cur_p.detune * 0.18f) * (1.0f / 1200.0f));
    glide_c = (cur_p.glide == 0u) ? 1.0f
            : (1.0f - fm_exp2f(-1.442695f * (float)n / (800.0f + (float)cur_p.glide * (float)cur_p.glide * 3.8f)));
    base_cut = 0.018f + (float)cur_p.cutoff * (float)cur_p.cutoff * 0.000062f;

    /* Per-voice block-rate pitch, filter, and formant ratio update */
    for (v = 0; v < CV_VOICES; v++) {
        cv_voice_t *vc = &voices[v];
        meter.voice_lvl[v] = 0u;
        if (!vc->active) continue;
        active_cnt++;

        {
            float p_prs = (float)vc->prs * (1.0f / 127.0f);
            float prs = (p_prs > chan_prs) ? p_prs : chan_prs;
            float v_dep = (float)cur_p.vib_depth * 0.0045f + mod_wheel * 0.35f
                        + ((g_prs_dest == 2u || g_prs_dest == 3u) ? prs * 0.30f : 0.0f);
            float cut_mod = ((g_prs_dest == 1u || g_prs_dest == 3u) ? prs * 0.25f : 0.0f)
                          + (float)cur_p.flt_env * 0.0032f * vc->vel_f;
            float hz, cut;

            vc->pitch_cur += (vc->pitch_tgt - vc->pitch_cur) * glide_c;
            hz = cv_note_hz(vc->pitch_cur + bend_semi + vib_val * v_dep);
            if (hz < 20.0f) hz = 20.0f;
            if (hz > 14000.0f) hz = 14000.0f;

            vc->inc1    = hz * CV_INV_SR;
            vc->inc2    = hz * det_ratio * CV_INV_SR;
            vc->inc_sub = hz * 0.5f * CV_INV_SR;
            vc->inc_c1  = cv_clampf(hz * r1, 24.0f, 16500.0f) * CV_INV_SR;
            vc->inc_c2  = cv_clampf(hz * r2, 24.0f, 17500.0f) * CV_INV_SR;

            /* Harmonic formant ratio for Choir / Cello / Reed */
            vc->fmt_mult = cv_clampf(fmt_hz / hz, 1.0f, 12.0f);

            /* Warm 2-pole SVF cutoff with subtle keyboard tracking */
            cut = base_cut + cut_mod + (vc->pitch_cur - 60.0f) * 0.0022f;
            vc->svf_f = cv_clampf(cut, 0.025f, 0.72f);
            vc->svf_q = 1.45f - (float)cur_p.reso * 0.0112f; /* 1.45 (warm) -> 0.33 (resonant) */

            meter.voice_lvl[v] = (uint8_t)cv_clampf(vc->amp_env * 255.0f, 0.0f, 255.0f);
        }
    }

    PLAT_FAR(cv_dsp_loop)(lr, &blk);

    meter.active_count = (uint8_t)active_cnt;
    meter.con_meter = (uint8_t)cv_clampf(fx.peak_con * 310.0f, 0.0f, 255.0f);
    meter.vow_meter = (uint8_t)cv_clampf(fx.peak_vow * 260.0f, 0.0f, 255.0f);
    meter.out_l     = (uint8_t)cv_clampf(fx.peak_l * 280.0f, 0.0f, 255.0f);
    meter.out_r     = (uint8_t)cv_clampf(fx.peak_r * 280.0f, 0.0f, 255.0f);
}
