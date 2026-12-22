/* SPDX-License-Identifier: MPL-2.0 */
/* CVMaestro: Consonant-Vowel Live Performance Polysynth for M-VAVE FM-1.
 *
 * Luminous Concert Velvet, Champagne Gold & Sapphire Teal Art-Deco Interface:
 *   - Live Consonant -> Vowel Fusion Stage visualizer with real-time transient & body meters
 *   - Instant 1-turn live access to Consonant (16), Vowel (16), Chorus (8), and Reverb (8) right on HOME
 *   - Instant Category Jump on ALGO encoder across all 8 live categories (64 factory + 64 user = 128)
 *   - Full USB-MIDI, TRS MIDI IN, BLE-MIDI (own stack), USB Audio, velocity + poly aftertouch */

#include "fastmath.h"
#include "cv_dsp.h"
#include "cv_presets.h"

/* --------------------------- Luminous Art-Deco Concert Studio Palette --- */
#define CV_BG       RGB(14, 17, 29)      /* velvet midnight-indigo chassis */
#define CV_DEEP     RGB(9, 12, 22)       /* recessed stage visualizer backdrop */
#define CV_CARD     RGB(22, 27, 45)      /* satin slate-indigo module card */
#define CV_CARD_HI  RGB(38, 48, 78)      /* active turned module card */
#define CV_HDR_BAR  RGB(29, 36, 60)      /* card header strip */
#define CV_BORDER   RGB(64, 78, 116)     /* crisp architectural border */

#define CV_GOLD     RGB(246, 202, 108)   /* champagne gold primary emblem & accents */
#define CV_GOLD_DIM RGB(134, 106, 54)    /* brushed antique brass hairline */
#define CV_CORAL    RGB(255, 118, 92)    /* warm amber-coral: CONSONANT attack transient */
#define CV_CORAL_DK RGB(84, 34, 28)      /* consonant dark meter bed */
#define CV_TEAL     RGB(74, 228, 212)    /* luminous sapphire-teal: VOWEL sustaining body */
#define CV_TEAL_DK  RGB(22, 74, 74)      /* vowel dark meter bed */
#define CV_VIOLET   RGB(188, 148, 255)   /* silky lavender-violet: CHORUS (8 modes) */
#define CV_SKY      RGB(112, 194, 255)   /* crystal sky-blue: REVERB (8 modes) */
#define CV_EMERALD  RGB(82, 232, 162)    /* user bank & demo glow */
#define CV_IVORY    RGB(246, 244, 236)   /* warm concert ivory text */
#define CV_MUTED    RGB(148, 162, 194)   /* secondary silver-indigo legend */
#define CV_DIM      RGB(76, 88, 122)     /* inactive label */

/* -------------------------------------------------------- flash persistence --- */
#define CV_SET_MAGIC   0x43563031u       /* "CV01" */
#define CV_USER_MAGIC  0x43565531u       /* "CVU1" */
#define CV_USER_HALF   32u
#define CV_TOTAL_SLOTS (CV_NFACTORY + CV_NUSER) /* 128 total (0..63=P00..P63, 64..127=U00..U63) */

typedef struct {
    uint32_t magic;
    int8_t   octave;
    uint8_t  slot;
    uint8_t  midi_ch;
    uint8_t  vel_curve;
    uint8_t  bend_range;
    uint8_t  prs_dest;                   /* 0=OFF, 1=CUTOFF, 2=VIB, 3=BOTH */
    uint8_t  ble_off;
    uint8_t  rsv;
} cv_settings_t;

typedef struct {
    uint32_t magic;
    uint32_t version;
    uint32_t count;
    uint32_t rsv;
    cv_preset_t p[CV_USER_HALF];
} cv_user_bank_t;

_Static_assert(sizeof(cv_user_bank_t) <= PLAT_STORE_MAX, "cv_user_bank_t fits in store object");

static cv_settings_t set;
static cv_user_bank_t user_a PLAT_POOL;
static cv_user_bank_t user_b PLAT_POOL;

static cv_preset_t edit_p;
static cv_preset_t saved_copy;
static uint8_t dirty;
static uint8_t comparing;
static uint8_t save_mode;
static uint8_t save_slot;
static uint8_t save_name_idx;

/* -------------------------------------------------------------- UI pages --- */
enum {
    PG_HOME = 0,
    PG_CON,                              /* EDIT 1/2: Consonant Type, Level, Decay, Tone */
    PG_VOW,                              /* EDIT 2/2: Vowel Type, Tone, Detune, Sub Oct */
    PG_FLT,                              /* SEL  1/2: Cutoff, Reso, Flt Env, Warmth */
    PG_PLAY,                             /* SEL  2/2: Vel Sens, Voice Mode, Glide, Spread */
    PG_ENV,                              /* ENV     : Amp Attack, Decay, Sustain, Release */
    PG_CHR,                              /* FX   1/2: Chorus Type (8), Mix, Rate, Delay Mix */
    PG_REV,                              /* FX   2/2: Reverb Type (8), Mix, Size, Delay Time */
    PG_LFO,                              /* LFO     : Vib Rate, Vib Depth, Tremolo, Warmth */
    PG_GLO,                              /* GLO     : MIDI Ch, Vel Curve, Bend, Pressure */
    PG_COUNT
};

static const char *const PG_NAME[PG_COUNT] = {
    "HOME", "CONSONNT", "VOWEL", "FILTER", "PLAY",
    "AMP ENV", "CHORUS", "REVERB", "MOD/TRM", "GLOBAL"
};

static const char *const CON_FULL[CV_NCONS] = {
    "OFF", "HAMMER", "TINE", "KEYCLK", "PLUCK", "PICK", "MALLET", "CHIME",
    "BREATH", "REED", "BRASS", "BOW", "SLAP", "TONGUE", "WOOD", "ANALOG"
};
static const char *const CON_SHORT[CV_NCONS] = {
    "OFF", "HAMR", "TINE", "KCLK", "PLCK", "PICK", "MALT", "CHIM",
    "BRTH", "REED", "BRAS", "BOW", "SLAP", "TONG", "WOOD", "ANLG"
};

static const char *const VOW_FULL[CV_NVOWELS] = {
    "GRAND", "TINE EP", "B3 ORG", "COMBO", "BRASS", "REED", "STRINGS", "CELLO",
    "NYLON", "CLAV", "VIBES", "CHOIR A", "CHOIR O", "FLUTE", "WARM PD", "BASS"
};
static const char *const VOW_SHORT[CV_NVOWELS] = {
    "GRND", "EP", "B3", "CMBO", "BRAS", "REED", "STRG", "CELO",
    "NYLN", "CLAV", "VIBE", "CH-A", "CH-O", "FLUT", "WPAD", "BASS"
};

static const char *const CHR_FULL[CV_NCHORUS] = {
    "OFF", "STUDIO", "DIMEN-D", "ENSEMBL", "TRI-CHR", "CELESTE", "ROTARY", "VIB-CHR"
};
static const char *const CHR_SHORT[CV_NCHORUS] = {
    "OFF", "STUD", "DIMN", "ENSM", "TRIC", "CLST", "ROTR", "VIBC"
};

static const char *const REV_FULL[CV_NREVERB] = {
    "OFF", "ROOM", "STUDIO", "PLATE", "STAGE", "HALL", "CATHDRL", "SHIMMER"
};
static const char *const REV_SHORT[CV_NREVERB] = {
    "OFF", "ROOM", "STUD", "PLAT", "STAG", "HALL", "CATH", "SHIM"
};

static const char *const CAT_STR[CV_NCATS] = {
    "PIANO", "ORGAN", "BRASS", "STRNG", "GUIT", "MALLT", "CHOIR", "BASS"
};
static const char *const VMODE_STR[3]  = { "POLY 6", "UNI 3", "MONO" };
static const char *const VCURVE_STR[3] = { "SOFT", "NORM", "HARD" };
static const char *const PRS_STR[4]    = { "OFF", "CUTOFF", "VIB", "BOTH" };

static const char *const USER_NAMES[13] = {
    "(KEEP)", "LIVE PIANO", "LIVE EP", "LIVE ORGAN", "LIVE BRASS",
    "LIVE STRNG", "LIVE GUITR", "LIVE VIBES", "LIVE CHOIR", "LIVE PAD",
    "LIVE BASS", "LIVE LEAD", "CUSTOM CV"
};

static struct {
    uint8_t  page;
    uint8_t  redraw;
    uint32_t keys, btn;
    uint8_t  vel[NKEYS], prs[NKEYS];
    int32_t  key_note[NKEYS];
    uint32_t rec_t;
    uint32_t turned_at[4];
    char     msg[2][24];
    uint32_t msg_until;
    uint32_t cpu_pct;
} ui;

static volatile uint32_t midi_rx_cnt;
static volatile uint8_t  midi_pc_pending;
static volatile uint8_t  midi_pc_val;
static volatile uint8_t  midi_cc_dirty;

/* --------------------------------------------------------- string helpers --- */
static void s_cat(char *d, const char *s)
{
    while (*d) d++;
    while (*s) *d++ = *s++;
    *d = 0;
}

static void s_copy(char *d, const char *s, uint32_t max)
{
    uint32_t i;
    for (i = 0; i + 1u < max && s && s[i]; i++) d[i] = s[i];
    d[i] = 0;
}

static void s_int(int32_t v, char *b)
{
    char t[12];
    int n = 0;
    uint32_t u = (uint32_t)(v < 0 ? -v : v);
    do t[n++] = (char)('0' + u % 10u);
    while ((u /= 10u) && n < 11);
    if (v < 0) *b++ = '-';
    while (n) *b++ = t[--n];
    *b = 0;
}

static void s_signed(int32_t v, char *b)
{
    if (v > 0) { *b++ = '+'; s_int(v, b); }
    else s_int(v, b);
}

static void s_slot_tag(uint32_t slot, char *b)
{
    uint32_t n = (slot < CV_NFACTORY) ? slot : (slot - CV_NFACTORY);
    b[0] = (slot < CV_NFACTORY) ? 'P' : 'U';
    b[1] = (char)('0' + (n / 10u) % 10u);
    b[2] = (char)('0' + n % 10u);
    b[3] = 0;
}

/* ------------------------------------------------------ preset persistence --- */
static cv_preset_t *user_ptr(uint32_t uidx)
{
    uidx &= 63u;
    if (uidx < CV_USER_HALF) return &user_a.p[uidx];
    return &user_b.p[uidx - CV_USER_HALF];
}

static const cv_preset_t *slot_ptr(uint32_t slot)
{
    if (slot < CV_NFACTORY) return &CV_FACTORY[slot];
    return user_ptr(slot - CV_NFACTORY);
}

static void init_user_slot(cv_preset_t *dst, uint32_t uidx)
{
    *dst = CV_FACTORY[CV_NFACTORY - 1u];
    dst->name[0] = 'U'; dst->name[1] = 'S'; dst->name[2] = 'E'; dst->name[3] = 'R';
    dst->name[4] = ' ';
    dst->name[5] = (char)('0' + (uidx / 10u) % 10u);
    dst->name[6] = (char)('0' + uidx % 10u);
    dst->name[7] = 0;
}

static void user_banks_default(void)
{
    uint32_t i;
    user_a.magic = CV_USER_MAGIC; user_a.version = 1u; user_a.count = CV_USER_HALF; user_a.rsv = 0u;
    user_b.magic = CV_USER_MAGIC; user_b.version = 1u; user_b.count = CV_USER_HALF; user_b.rsv = 0u;
    for (i = 0; i < CV_NUSER; i++) init_user_slot(user_ptr(i), i);
}

static void settings_defaults(void)
{
    set.magic = CV_SET_MAGIC;
    set.octave = 0;
    set.slot = 0u;
    set.midi_ch = 0u;
    set.vel_curve = 1u;
    set.bend_range = 2u;
    set.prs_dest = 1u;
    set.ble_off = 0u;
    set.rsv = 0u;
}

static void sanitize_preset(cv_preset_t *p)
{
    p->name[11] = 0;
    if (p->cat >= CV_NCATS) p->cat = CV_CAT_PIANO;
    if (p->con_type >= CV_NCONS) p->con_type = CV_CON_HAMMER;
    if (p->con_lvl > 100u) p->con_lvl = 70u;
    if (p->con_dec > 100u) p->con_dec = 26u;
    if (p->con_tone > 100u) p->con_tone = 60u;
    if (p->vow_type >= CV_NVOWELS) p->vow_type = CV_VOW_GRAND;
    if (p->vow_tone > 100u) p->vow_tone = 60u;
    if (p->detune > 100u) p->detune = 24u;
    if (p->sub_lvl > 100u) p->sub_lvl = 14u;
    if (p->cutoff > 100u) p->cutoff = 72u;
    if (p->reso > 100u) p->reso = 14u;
    if (p->flt_env > 100u) p->flt_env = 40u;
    if (p->warmth > 100u) p->warmth = 20u;
    if (p->vel_sens > 100u) p->vel_sens = 76u;
    if (p->amp_atk > 100u) p->amp_atk = 0u;
    if (p->amp_dec > 100u) p->amp_dec = 55u;
    if (p->amp_sus > 100u) p->amp_sus = 25u;
    if (p->amp_rel > 100u) p->amp_rel = 34u;
    if (p->vib_rate > 100u) p->vib_rate = 36u;
    if (p->vib_depth > 100u) p->vib_depth = 8u;
    if (p->tremolo > 100u) p->tremolo = 0u;
    if (p->voice_mode > 2u) p->voice_mode = 0u;
    if (p->glide > 100u) p->glide = 0u;
    if (p->spread > 100u) p->spread = 60u;
    if (p->chr_type >= CV_NCHORUS) p->chr_type = CV_CHR_STUDIO;
    if (p->chr_mix > 100u) p->chr_mix = 32u;
    if (p->chr_rate > 100u) p->chr_rate = 36u;
    if (p->rev_type >= CV_NREVERB) p->rev_type = CV_REV_HALL;
    if (p->rev_mix > 100u) p->rev_mix = 36u;
    if (p->rev_size > 100u) p->rev_size = 62u;
    if (p->dly_mix > 100u) p->dly_mix = 0u;
    if (p->dly_time > 100u) p->dly_time = 50u;
}

static void load_slot(uint32_t slot)
{
    if (slot >= CV_TOTAL_SLOTS) slot = 0u;
    set.slot = (uint8_t)slot;
    edit_p = *slot_ptr(slot);
    sanitize_preset(&edit_p);
    saved_copy = edit_p;
    dirty = 0u;
    comparing = 0u;
    save_mode = 0u;
    cv_dsp_set_preset(&edit_p);
    ui.redraw = 1u;
}

static void store_load_all(void)
{
    uint32_t i;
    if (plat_store_load(OBJ_SETTINGS, &set, sizeof set) != (int)sizeof set || set.magic != CV_SET_MAGIC
        || set.octave < -2 || set.octave > 2 || set.slot >= CV_TOTAL_SLOTS || set.midi_ch > 16u
        || set.vel_curve > 2u || set.bend_range < 1u || set.bend_range > 12u
        || set.prs_dest > 3u || set.ble_off > 1u) {
        settings_defaults();
    }
    user_banks_default();
    if (plat_store_load(OBJ_USER_A, &user_a, sizeof user_a) != (int)sizeof user_a
        || user_a.magic != CV_USER_MAGIC || user_a.count != CV_USER_HALF) {
        user_a.magic = CV_USER_MAGIC; user_a.version = 1u; user_a.count = CV_USER_HALF; user_a.rsv = 0u;
        for (i = 0; i < CV_USER_HALF; i++) init_user_slot(&user_a.p[i], i);
    }
    if (plat_store_load(OBJ_USER_B, &user_b, sizeof user_b) != (int)sizeof user_b
        || user_b.magic != CV_USER_MAGIC || user_b.count != CV_USER_HALF) {
        user_b.magic = CV_USER_MAGIC; user_b.version = 1u; user_b.count = CV_USER_HALF; user_b.rsv = 0u;
        for (i = 0; i < CV_USER_HALF; i++) init_user_slot(&user_b.p[i], CV_USER_HALF + i);
    }
}

int cv_ble_off(void) { return set.ble_off; }

/* ------------------------------------------------------------- MIDI input --- */
static void midi_in_poll(void)
{
    uint32_t pkt;
    int port;
    while (plat_midi_in(&pkt, &port)) {
        uint32_t st = (pkt >> 8) & 0xFFu;
        uint32_t d1 = (pkt >> 16) & 0x7Fu;
        uint32_t d2 = (pkt >> 24) & 0x7Fu;
        uint32_t cmd = st & 0xF0u;
        uint32_t ch = (st & 0x0Fu) + 1u;
        (void)port;

        if (st >= 0xF8u) continue;
        if (set.midi_ch != 0u && ch != set.midi_ch) continue;
        midi_rx_cnt++;

        if (cmd == 0x90u && d2 > 0u) {
            cv_dsp_note_on((int32_t)d1, (uint8_t)d2);
        } else if (cmd == 0x80u || (cmd == 0x90u && d2 == 0u)) {
            cv_dsp_note_off((int32_t)d1);
        } else if (cmd == 0xA0u) {
            cv_dsp_poly_pressure((int32_t)d1, (uint8_t)d2);
        } else if (cmd == 0xD0u) {
            cv_dsp_channel_pressure((uint8_t)d1);
        } else if (cmd == 0xE0u) {
            cv_dsp_pitch_bend(((int32_t)d1 | ((int32_t)d2 << 7)) - 8192);
        } else if (cmd == 0xC0u) {
            if (d1 < CV_TOTAL_SLOTS) {
                midi_pc_val = (uint8_t)d1;
                midi_pc_pending = 1u;
            }
        } else if (cmd == 0xB0u) {
            uint8_t pct = (uint8_t)((d2 * 100u + 63u) / 127u);
            if (d1 == 1u)       cv_dsp_mod_wheel((uint8_t)d2);
            else if (d1 == 64u) cv_dsp_sustain(d2 >= 64u ? 1u : 0u);
            else if (d1 == 120u || d1 == 123u) cv_dsp_all_notes_off();
            else if (d1 == 70u) { edit_p.con_type = (uint8_t)((d2 * 15u + 63u) / 127u); midi_cc_dirty = 1u; }
            else if (d1 == 71u) { edit_p.vow_type = (uint8_t)((d2 * 15u + 63u) / 127u); midi_cc_dirty = 1u; }
            else if (d1 == 72u) { edit_p.amp_rel  = pct; midi_cc_dirty = 1u; }
            else if (d1 == 73u) { edit_p.con_lvl  = pct; midi_cc_dirty = 1u; }
            else if (d1 == 74u) { edit_p.cutoff   = pct; midi_cc_dirty = 1u; }
            else if (d1 == 91u) { edit_p.rev_mix  = pct; midi_cc_dirty = 1u; }
            else if (d1 == 93u) { edit_p.chr_mix  = pct; midi_cc_dirty = 1u; }
            if (midi_cc_dirty) cv_dsp_set_preset(&edit_p);
        }
    }
}

void app_render(int32_t *lr, uint32_t n, uint32_t master_q12)
{
    midi_in_poll();
    cv_dsp_render(lr, n, master_q12);
}

void app_panic(void) { cv_dsp_panic(); }

void app_init(void)
{
    uint32_t i;
    for (i = 0; i < NKEYS; i++) ui.key_note[i] = -1;
    cv_dsp_init();
    store_load_all();
    cv_dsp_set_global(set.bend_range, set.vel_curve, set.prs_dest);
    load_slot(set.slot);
}

/* ----------------------------------------------------------- app_say / TTS --- */
void app_say(const char *a, const char *b)
{
    char t[48];
    s_copy(ui.msg[0], a, 24u);
    s_copy(ui.msg[1], b, 24u);
    ui.msg_until = plat_ms() + 1150u;
    ui.redraw = 1u;
    if (ann_on()) {
        t[0] = 0;
        s_cat(t, ui.msg[0]);
        if (ui.msg[1][0]) { s_cat(t, " "); s_cat(t, ui.msg[1]); }
        ann_say(t, 0, ANN_NOW);
    }
}

static void speak(void)
{
    if (ann_on() && ann_where()) {
        char t[96], tag[6];
        s_slot_tag(set.slot, tag);
        t[0] = 0;
        s_cat(t, "CVMaestro "); s_cat(t, tag); s_cat(t, " ");
        s_cat(t, edit_p.name); s_cat(t, ". "); s_cat(t, PG_NAME[ui.page]);
        ann_say(t, 0, ANN_NOW);
    }
    ann_tick(plat_ms());
}

/* --------------------------------------------------- parameter adjustment --- */
static void apply_edit(const char *lbl, const char *val)
{
    if (comparing) { comparing = 0u; saved_copy = *slot_ptr(set.slot); }
    dirty = 1u;
    cv_dsp_set_preset(&edit_p);
    app_say(lbl, val);
}

static int32_t adj_u8(uint8_t *p, int32_t d, int32_t lo, int32_t hi)
{
    int32_t v = clamp((int32_t)*p + d, lo, hi);
    *p = (uint8_t)v;
    return v;
}

static void turn_knob(uint32_t k, int32_t d)
{
    char b[16];
    int32_t v;
    int32_t step = d;
    if (d > 2 || d < -2) step = d * 2;
    ui.turned_at[k] = plat_ms();

    if (save_mode) {
        if (k == 0u) {
            int32_t ni = (int32_t)save_name_idx + d;
            while (ni < 0) ni += 13;
            while (ni >= 13) ni -= 13;
            save_name_idx = (uint8_t)ni;
            ui.redraw = 1u;
        }
        return;
    }

    switch (ui.page) {
    case PG_HOME:
        /* Instant Live Stage Controls: 1=Consonant, 2=Vowel, 3=Chorus(8), 4=Reverb(8)! */
        if (k == 0u) {
            v = adj_u8(&edit_p.con_type, d, 0, (int32_t)CV_NCONS - 1);
            if (v > 0 && edit_p.con_lvl < 25u) edit_p.con_lvl = 68u;
            apply_edit("CONSONANT", CON_FULL[v]);
        } else if (k == 1u) {
            v = adj_u8(&edit_p.vow_type, d, 0, (int32_t)CV_NVOWELS - 1);
            apply_edit("VOWEL", VOW_FULL[v]);
        } else if (k == 2u) {
            v = adj_u8(&edit_p.chr_type, d, 0, (int32_t)CV_NCHORUS - 1);
            if (v > 0 && edit_p.chr_mix < 20u) edit_p.chr_mix = 45u;
            apply_edit("CHORUS", CHR_FULL[v]);
        } else {
            v = adj_u8(&edit_p.rev_type, d, 0, (int32_t)CV_NREVERB - 1);
            if (v > 0 && edit_p.rev_mix < 20u) edit_p.rev_mix = 40u;
            apply_edit("REVERB", REV_FULL[v]);
        }
        break;

    case PG_CON:
        if (k == 0u) {
            v = adj_u8(&edit_p.con_type, d, 0, (int32_t)CV_NCONS - 1);
            if (v > 0 && edit_p.con_lvl < 25u) edit_p.con_lvl = 68u;
            apply_edit("CONSONANT", CON_FULL[v]);
        } else if (k == 1u) {
            v = adj_u8(&edit_p.con_lvl, step * 2, 0, 100);
            s_int(v, b); apply_edit("CON LVL", b);
        } else if (k == 2u) {
            v = adj_u8(&edit_p.con_dec, step * 2, 0, 100);
            s_int(v, b); apply_edit("CON DEC", b);
        } else {
            v = adj_u8(&edit_p.con_tone, step * 2, 0, 100);
            s_int(v, b); apply_edit("CON TONE", b);
        }
        break;

    case PG_VOW:
        if (k == 0u) {
            v = adj_u8(&edit_p.vow_type, d, 0, (int32_t)CV_NVOWELS - 1);
            apply_edit("VOWEL", VOW_FULL[v]);
        } else if (k == 1u) {
            v = adj_u8(&edit_p.vow_tone, step * 2, 0, 100);
            s_int(v, b); apply_edit("VOW TONE", b);
        } else if (k == 2u) {
            v = adj_u8(&edit_p.detune, step * 2, 0, 100);
            s_int(v, b); apply_edit("DETUNE", b);
        } else {
            v = adj_u8(&edit_p.sub_lvl, step * 2, 0, 100);
            s_int(v, b); apply_edit("SUB OCT", b);
        }
        break;

    case PG_FLT:
        if (k == 0u) {
            v = adj_u8(&edit_p.cutoff, step * 2, 0, 100);
            s_int(v, b); apply_edit("CUTOFF", b);
        } else if (k == 1u) {
            v = adj_u8(&edit_p.reso, step * 2, 0, 100);
            s_int(v, b); apply_edit("RESO", b);
        } else if (k == 2u) {
            v = adj_u8(&edit_p.flt_env, step * 2, 0, 100);
            s_int(v, b); apply_edit("FLT ENV", b);
        } else {
            v = adj_u8(&edit_p.warmth, step * 2, 0, 100);
            s_int(v, b); apply_edit("WARMTH", b);
        }
        break;

    case PG_PLAY:
        if (k == 0u) {
            v = adj_u8(&edit_p.vel_sens, step * 2, 0, 100);
            s_int(v, b); apply_edit("VEL SENS", b);
        } else if (k == 1u) {
            v = adj_u8(&edit_p.voice_mode, d, 0, 2);
            cv_dsp_all_notes_off();
            apply_edit("VOICE", VMODE_STR[v]);
        } else if (k == 2u) {
            v = adj_u8(&edit_p.glide, step * 2, 0, 100);
            s_int(v, b); apply_edit("GLIDE", b);
        } else {
            v = adj_u8(&edit_p.spread, step * 2, 0, 100);
            s_int(v, b); apply_edit("SPREAD", b);
        }
        break;

    case PG_ENV:
        if (k == 0u) {
            v = adj_u8(&edit_p.amp_atk, step * 2, 0, 100);
            s_int(v, b); apply_edit("AMP ATK", b);
        } else if (k == 1u) {
            v = adj_u8(&edit_p.amp_dec, step * 2, 0, 100);
            s_int(v, b); apply_edit("AMP DEC", b);
        } else if (k == 2u) {
            v = adj_u8(&edit_p.amp_sus, step * 2, 0, 100);
            s_int(v, b); apply_edit("AMP SUS", b);
        } else {
            v = adj_u8(&edit_p.amp_rel, step * 2, 0, 100);
            s_int(v, b); apply_edit("AMP REL", b);
        }
        break;

    case PG_CHR:
        if (k == 0u) {
            v = adj_u8(&edit_p.chr_type, d, 0, (int32_t)CV_NCHORUS - 1);
            if (v > 0 && edit_p.chr_mix < 20u) edit_p.chr_mix = 45u;
            apply_edit("CHORUS", CHR_FULL[v]);
        } else if (k == 1u) {
            v = adj_u8(&edit_p.chr_mix, step * 2, 0, 100);
            s_int(v, b); apply_edit("CHR MIX", b);
        } else if (k == 2u) {
            v = adj_u8(&edit_p.chr_rate, step * 2, 0, 100);
            s_int(v, b); apply_edit("CHR RATE", b);
        } else {
            v = adj_u8(&edit_p.dly_mix, step * 2, 0, 100);
            s_int(v, b); apply_edit("DELAY", b);
        }
        break;

    case PG_REV:
        if (k == 0u) {
            v = adj_u8(&edit_p.rev_type, d, 0, (int32_t)CV_NREVERB - 1);
            if (v > 0 && edit_p.rev_mix < 20u) edit_p.rev_mix = 40u;
            apply_edit("REVERB", REV_FULL[v]);
        } else if (k == 1u) {
            v = adj_u8(&edit_p.rev_mix, step * 2, 0, 100);
            s_int(v, b); apply_edit("REV MIX", b);
        } else if (k == 2u) {
            v = adj_u8(&edit_p.rev_size, step * 2, 0, 100);
            s_int(v, b); apply_edit("REV SIZE", b);
        } else {
            v = adj_u8(&edit_p.dly_time, step * 2, 0, 100);
            s_int(55 + (v * 303) / 100, b); s_cat(b, "ms");
            apply_edit("DLY TIME", b);
        }
        break;

    case PG_LFO:
        if (k == 0u) {
            v = adj_u8(&edit_p.vib_rate, step * 2, 0, 100);
            s_int(v, b); apply_edit("VIB RATE", b);
        } else if (k == 1u) {
            v = adj_u8(&edit_p.vib_depth, step * 2, 0, 100);
            s_int(v, b); apply_edit("VIB DPTH", b);
        } else if (k == 2u) {
            v = adj_u8(&edit_p.tremolo, step * 2, 0, 100);
            s_int(v, b); apply_edit("TREMOLO", b);
        } else {
            v = adj_u8(&edit_p.warmth, step * 2, 0, 100);
            s_int(v, b); apply_edit("WARMTH", b);
        }
        break;

    case PG_GLO:
        if (k == 0u) {
            v = adj_u8(&set.midi_ch, d, 0, 16);
            if (v == 0) app_say("MIDI CH", "OMNI");
            else { s_int(v, b); app_say("MIDI CH", b); }
        } else if (k == 1u) {
            v = adj_u8(&set.vel_curve, d, 0, 2);
            cv_dsp_set_global(set.bend_range, set.vel_curve, set.prs_dest);
            app_say("VEL CRV", VCURVE_STR[v]);
        } else if (k == 2u) {
            v = adj_u8(&set.bend_range, d, 1, 12);
            cv_dsp_set_global(set.bend_range, set.vel_curve, set.prs_dest);
            s_int(v, b); s_cat(b, " ST");
            app_say("BEND", b);
        } else {
            v = adj_u8(&set.prs_dest, d, 0, 3);
            cv_dsp_set_global(set.bend_range, set.vel_curve, set.prs_dest);
            app_say("PRESSURE", PRS_STR[v]);
        }
        break;

    default:
        break;
    }
}

static void save_confirm_write(void)
{
    int rc_p, rc_s;
    char tag[6];
    if (save_name_idx > 0u && save_name_idx < 13u)
        s_copy(edit_p.name, USER_NAMES[save_name_idx], 12u);

    *user_ptr(save_slot) = edit_p;
    set.slot = (uint8_t)(CV_NFACTORY + save_slot);
    saved_copy = edit_p;
    comparing = 0u;
    save_mode = 0u;

    cv_dsp_all_notes_off();
    if (save_slot < CV_USER_HALF)
        rc_p = plat_store_save(OBJ_USER_A, &user_a, sizeof user_a);
    else
        rc_p = plat_store_save(OBJ_USER_B, &user_b, sizeof user_b);
    rc_s = plat_store_save(OBJ_SETTINGS, &set, sizeof set);

    s_slot_tag(set.slot, tag);
    if (rc_p == 0 && rc_s == 0) {
        dirty = 0u;
        app_say("STORED", tag);
    } else {
        app_say("SAVE", "FAILED");
    }
}

/* ----------------------------------------------------------- input handler --- */
static void input(void)
{
    uint32_t keys, btn = plat_buttons(), k;
    int32_t e;

    if (midi_pc_pending) {
        uint8_t pc = midi_pc_val;
        midi_pc_pending = 0u;
        load_slot(pc);
        {
            char tag[6];
            s_slot_tag(pc, tag);
            app_say(tag, edit_p.name);
        }
    }
    if (midi_cc_dirty) {
        midi_cc_dirty = 0u;
        dirty = 1u;
        ui.redraw = 1u;
    }

    touch_poll();
    keys = touch_keys();
    for (k = 0; k < NKEYS; k++) {
        uint32_t bit = 1u << k;
        if ((keys & bit) && !(ui.keys & bit)) {
            uint32_t v = touch_vel(k);
            int32_t note = 53 + (int32_t)k + 12 * set.octave;
            ui.vel[k] = (uint8_t)v;
            ui.prs[k] = 0u;
            ui.key_note[k] = note;
            cv_dsp_note_on(note, (uint8_t)v);
            plat_midi_send(0x09u | (0x90u << 8) | ((uint32_t)note << 16) | (v << 24), TO_USB | TO_BLE);
        } else if (!(keys & bit) && (ui.keys & bit)) {
            int32_t note = ui.key_note[k];
            ui.prs[k] = 0u;
            ui.key_note[k] = -1;
            if (note >= 0) {
                cv_dsp_note_off(note);
                plat_midi_send(0x08u | (0x80u << 8) | ((uint32_t)note << 16), TO_USB | TO_BLE);
            }
        } else if ((keys & bit) && touch_pressure(k) != ui.prs[k]) {
            int32_t note = ui.key_note[k];
            ui.prs[k] = touch_pressure(k);
            if (note >= 0) {
                cv_dsp_poly_pressure(note, ui.prs[k]);
                plat_midi_send(0x0Au | (0xA0u << 8) | ((uint32_t)note << 16) | ((uint32_t)ui.prs[k] << 24),
                               TO_USB | TO_BLE);
            }
            ui.redraw = 1u;
        }
    }

    for (k = 0; k < NB; k++) {
        uint32_t bit = 1u << k;
        if (!(btn & bit) || (ui.btn & bit)) continue;

        if (save_mode && k != B_SAVE) {
            save_mode = 0u;
            app_say("SAVE", "CANCEL");
            continue;
        }

        if (k == B_HOME) {
            ui.page = PG_HOME; ui.msg_until = 0u; ui.redraw = 1u;
        } else if (k == B_EDIT) {
            ui.page = (ui.page == PG_CON) ? PG_VOW : PG_CON;
            ui.msg_until = 0u; ui.redraw = 1u;
        } else if (k == B_SEL) {
            ui.page = (ui.page == PG_FLT) ? PG_PLAY : PG_FLT;
            ui.msg_until = 0u; ui.redraw = 1u;
        } else if (k == B_ENV) {
            ui.page = PG_ENV; ui.msg_until = 0u; ui.redraw = 1u;
        } else if (k == B_FX) {
            ui.page = (ui.page == PG_CHR) ? PG_REV : PG_CHR;
            ui.msg_until = 0u; ui.redraw = 1u;
        } else if (k == B_LFO) {
            ui.page = PG_LFO; ui.msg_until = 0u; ui.redraw = 1u;
        } else if (k == B_GLO) {
            ui.page = PG_GLO; ui.msg_until = 0u; ui.redraw = 1u;
        } else if (k == B_OCTDN || k == B_OCTUP) {
            int32_t o = clamp(set.octave + (k == B_OCTUP ? 1 : -1), -2, 2);
            if (o != set.octave) {
                char b[6];
                set.octave = (int8_t)o;
                s_signed(o, b);
                app_say("OCTAVE", b);
            }
        } else if (k == B_PLAY) {
            int on = !cv_dsp_demo_running();
            cv_dsp_demo_toggle(on);
            app_say("DEMO", on ? "PLAY" : "STOP");
        } else if (k == B_ARP) {
            cv_preset_t tmp = edit_p;
            edit_p = saved_copy;
            saved_copy = tmp;
            comparing = (uint8_t)!comparing;
            cv_dsp_set_preset(&edit_p);
            app_say("COMPARE", comparing ? "ORIG" : "EDIT");
        } else if (k == B_SEQ) {
            uint32_t next = (set.slot < CV_NFACTORY)
                          ? (CV_NFACTORY + (set.slot % CV_NUSER))
                          : ((set.slot - CV_NFACTORY) % CV_NFACTORY);
            char tag[6];
            load_slot(next);
            s_slot_tag(next, tag);
            app_say(next < CV_NFACTORY ? "PRESET" : "USER", tag);
        } else if (k == B_SAVE) {
            if (!save_mode) {
                save_mode = 1u;
                save_slot = (set.slot >= CV_NFACTORY) ? (uint8_t)(set.slot - CV_NFACTORY) : 0u;
                save_name_idx = 0u;
                ui.msg_until = 0u;
                ui.redraw = 1u;
            } else {
                save_confirm_write();
            }
        } else if (k == B_REC && FM1B_BLE) {
            ui.rec_t = plat_ms();
        }
    }

    if (FM1B_BLE && ui.rec_t) {
        if ((btn >> B_REC) & 1u) {
            if (plat_ms() - ui.rec_t >= 1000u) {
                ui.rec_t = 0u;
                set.ble_off = (uint8_t)!set.ble_off;
                plat_ble_enable(!set.ble_off);
                plat_store_save(OBJ_SETTINGS, &set, sizeof set);
                app_say("BLUETOOTH", set.ble_off ? "OFF" : "ON");
            }
        } else {
            ui.rec_t = 0u;
            cv_dsp_all_notes_off();
            app_say("VOICES", "MUTED");
        }
    }

    if ((e = plat_enc(EN_PRESET)) != 0) {
        if (save_mode) {
            int32_t s = (int32_t)save_slot + e;
            while (s < 0) s += (int32_t)CV_NUSER;
            while (s >= (int32_t)CV_NUSER) s -= (int32_t)CV_NUSER;
            save_slot = (uint8_t)s;
            ui.redraw = 1u;
        } else {
            int32_t idx = (int32_t)set.slot + e;
            while (idx < 0) idx += (int32_t)CV_TOTAL_SLOTS;
            while (idx >= (int32_t)CV_TOTAL_SLOTS) idx -= (int32_t)CV_TOTAL_SLOTS;
            load_slot((uint32_t)idx);
            {
                char tag[6];
                s_slot_tag((uint32_t)idx, tag);
                app_say(tag, edit_p.name);
            }
        }
    }

    if ((e = plat_enc(EN_SELECT)) != 0) {
        if (!save_mode) {
            int32_t pg = (int32_t)ui.page + e;
            while (pg < 0) pg += PG_COUNT;
            while (pg >= PG_COUNT) pg -= PG_COUNT;
            ui.page = (uint8_t)pg;
            ui.msg_until = 0u;
            ui.redraw = 1u;
        }
    }

    /* ALGO encoder = Instant Live Category Jump (PIANO -> ORGAN -> BRASS -> STRNG -> GUIT -> MALLT -> CHOIR -> BASS)! */
    if ((e = plat_enc(EN_ALGO)) != 0) {
        if (!save_mode) {
            int32_t cur_cat = (set.slot < CV_NFACTORY) ? (int32_t)(set.slot / 8u) : 0;
            int32_t next_cat = cur_cat + (e > 0 ? 1 : -1);
            while (next_cat < 0) next_cat += (int32_t)CV_NCATS;
            while (next_cat >= (int32_t)CV_NCATS) next_cat -= (int32_t)CV_NCATS;
            load_slot((uint32_t)(next_cat * 8));
            app_say(CAT_STR[next_cat], edit_p.name);
        }
    }

    for (k = 0; k < 4u; k++) {
        if ((e = plat_enc((int)(EN_K1 + k))) != 0) turn_knob(k, e);
    }

    if (keys != ui.keys || btn != ui.btn) ui.redraw = 1u;
    ui.keys = keys;
    ui.btn = btn;

    {
        uint32_t bleds = 0u;
        if (ui.page == PG_HOME) bleds |= 1u << B_HOME;
        else if (ui.page == PG_CON || ui.page == PG_VOW) bleds |= 1u << B_EDIT;
        else if (ui.page == PG_FLT || ui.page == PG_PLAY) bleds |= 1u << B_SEL;
        else if (ui.page == PG_ENV) bleds |= 1u << B_ENV;
        else if (ui.page == PG_CHR || ui.page == PG_REV) bleds |= 1u << B_FX;
        else if (ui.page == PG_LFO) bleds |= 1u << B_LFO;
        else if (ui.page == PG_GLO) bleds |= 1u << B_GLO;
        if (dirty || save_mode) bleds |= 1u << B_SAVE;
        if (comparing) bleds |= 1u << B_ARP;
        if (set.slot >= CV_NFACTORY) bleds |= 1u << B_SEQ;
        if (cv_dsp_demo_running()) bleds |= 1u << B_PLAY;
        plat_play_red(0);
        plat_glow(1);
        plat_leds(bleds | btn, keys);
    }
}

void app_input_only(void) { input(); }

/* ----------------------------------------------------------- UI drawing --- */

/* Art-Deco Satin Concert Parameter Card */
static void draw_card(int32_t x, int32_t y, int32_t w, int32_t h,
                      const char *ktag, const char *label, const char *val,
                      int32_t pct, int lit, uint16_t accent)
{
    uint16_t bg = lit ? CV_CARD_HI : CV_CARD;
    uint16_t br = lit ? accent : CV_BORDER;
    int32_t bw = w - 10;
    int32_t fill = (clamp(pct, 0, 100) * bw) / 100;
    int compact = (w < 80);

    cv_rect(x, y, w, h, br);
    cv_rect(x + 1, y + 1, w - 2, h - 2, bg);
    cv_rect(x + 1, y + 1, w - 2, compact ? 14 : 15, lit ? accent : CV_HDR_BAR);
    cv_rect(x + 1, y + (compact ? 15 : 16), w - 2, 1, lit ? accent : CV_GOLD_DIM);

    if (compact) {
        cv_text(x + 3, y + 2, &FONT_T, ktag, lit ? C_BLACK : accent);
        cv_text(x + 14, y + 2, &FONT_T, label, lit ? C_BLACK : CV_IVORY);
        cv_text(x + (w - text_w(&FONT_S, val)) / 2, y + 22, &FONT_S, val, CV_IVORY);
    } else {
        cv_text(x + 5, y + 2, &FONT_XS, ktag, lit ? C_BLACK : accent);
        cv_text(x + 25, y + 2, &FONT_XS, label, lit ? C_BLACK : CV_IVORY);
        cv_text(x + (w - text_w(&FONT_B, val)) / 2, y + 21, &FONT_B, val, CV_IVORY);
    }

    cv_rect(x + 5, y + h - 8, bw, 4, CV_DEEP);
    if (fill > 0) cv_rect(x + 5, y + h - 8, fill, 4, accent);
}

/* Luminous Art-Deco Consonant -> Vowel Fusion Stage Visualizer (HOME centerpiece!) */
static void draw_cv_stage(int32_t x, int32_t y, int32_t w, int32_t h, const cv_meter_t *m)
{
    int32_t i;
    int32_t box_w = 96;
    int32_t lx = x + 6;
    int32_t rx = x + w - box_w - 6;
    int32_t mid_x = x + w / 2;
    int32_t con_bar = (m->con_meter * (box_w - 10)) / 255;
    int32_t vow_bar = (m->vow_meter * (box_w - 10)) / 255;

    /* Outer brushed champagne-gold frame & deep velvet stage */
    cv_rect(x, y, w, h, CV_GOLD_DIM);
    cv_rect(x + 1, y + 1, w - 2, h - 2, CV_DEEP);
    /* Art-Deco gold corner highlights */
    cv_rect(x, y, 8, 1, CV_GOLD); cv_rect(x, y, 1, 8, CV_GOLD);
    cv_rect(x + w - 8, y, 8, 1, CV_GOLD); cv_rect(x + w - 1, y, 1, 8, CV_GOLD);
    cv_rect(x, y + h - 1, 8, 1, CV_GOLD); cv_rect(x + w - 8, y + h - 1, 8, 1, CV_GOLD);

    /* LEFT MODULE: INITIAL CONSONANT (Attack Transient) */
    cv_rect(lx, y + 5, box_w, 42, m->con_meter > 40u ? CV_CORAL : CV_CORAL_DK);
    cv_rect(lx + 1, y + 6, box_w - 2, 40, RGB(24, 18, 28));
    cv_rect(lx + 1, y + 6, box_w - 2, 12, CV_CORAL_DK);
    cv_text(lx + 5, y + 7, &FONT_T, "CONSONANT", CV_CORAL);
    /* Mini transient spike glyph */
    cv_line(lx + box_w - 16, y + 16, lx + box_w - 14, y + 8, CV_CORAL);
    cv_line(lx + box_w - 14, y + 8,  lx + box_w - 6,  y + 16, CV_CORAL);
    {
        const char *cn = CON_FULL[edit_p.con_type];
        cv_text(lx + (box_w - text_w(&FONT_S, cn)) / 2, y + 20, &FONT_S, cn, CV_IVORY);
    }
    /* Live transient attack meter */
    cv_rect(lx + 5, y + 39, box_w - 10, 4, CV_DEEP);
    if (con_bar > 0) cv_rect(lx + 5, y + 39, con_bar, 4, CV_CORAL);

    /* CENTER: GOLDEN CV FUSION BRIDGE + 6 VOICE JEWELS */
    cv_line(mid_x - 10, y + 24, mid_x + 9, y + 24, CV_GOLD);
    cv_line(mid_x - 10, y + 25, mid_x + 9, y + 25, CV_GOLD);
    cv_line(mid_x + 4, y + 20, mid_x + 9, y + 24, CV_GOLD);
    cv_line(mid_x + 4, y + 29, mid_x + 9, y + 25, CV_GOLD);
    cv_text(mid_x - 7, y + 8, &FONT_T, "CV", CV_GOLD);

    /* 6 vertical polyphony voice jewels in the center bridge */
    for (i = 0; i < (int32_t)CV_VOICES; i++) {
        int32_t gx = mid_x - 10 + (i % 3) * 8;
        int32_t gy = y + 33 + (i / 3) * 7;
        int on = (m->voice_lvl[i] > 6u);
        cv_rect(gx, gy, 5, 5, on ? CV_GOLD : RGB(36, 42, 62));
        if (on) cv_rect(gx + 1, gy + 1, 3, 3, CV_IVORY);
    }

    /* RIGHT MODULE: STABLE VOWEL (Sustaining Body) */
    cv_rect(rx, y + 5, box_w, 42, m->vow_meter > 28u ? CV_TEAL : CV_TEAL_DK);
    cv_rect(rx + 1, y + 6, box_w - 2, 40, RGB(14, 24, 34));
    cv_rect(rx + 1, y + 6, box_w - 2, 12, CV_TEAL_DK);
    cv_text(rx + 5, y + 7, &FONT_T, "VOWEL BODY", CV_TEAL);
    /* Mini smooth sustain wave glyph */
    cv_line(rx + box_w - 17, y + 14, rx + box_w - 12, y + 9, CV_TEAL);
    cv_line(rx + box_w - 12, y + 9,  rx + box_w - 5,  y + 12, CV_TEAL);
    {
        const char *vn = VOW_FULL[edit_p.vow_type];
        cv_text(rx + (box_w - text_w(&FONT_S, vn)) / 2, y + 20, &FONT_S, vn, CV_IVORY);
    }
    /* Live sustaining body meter */
    cv_rect(rx + 5, y + 39, box_w - 10, 4, CV_DEEP);
    if (vow_bar > 0) cv_rect(rx + 5, y + 39, vow_bar, 4, CV_TEAL);

    /* BOTTOM STAGE RIBBON: Active Chorus + Reverb + Stereo L/R output bar */
    cv_rect(x + 6, y + 50, w - 12, 1, RGB(34, 42, 66));
    cv_text(x + 7,  y + 53, &FONT_T, "CH:", CV_VIOLET);
    cv_text(x + 25, y + 53, &FONT_T, CHR_FULL[edit_p.chr_type], edit_p.chr_type ? CV_IVORY : CV_DIM);

    cv_text(x + 92,  y + 53, &FONT_T, "RV:", CV_SKY);
    cv_text(x + 110, y + 53, &FONT_T, REV_FULL[edit_p.rev_type], edit_p.rev_type ? CV_IVORY : CV_DIM);

    /* Crisp stereo L/R output level meters on bottom-right */
    {
        int32_t mw = 40;
        int32_t ml = (m->out_l * mw) / 255;
        int32_t mr = (m->out_r * mw) / 255;
        cv_rect(x + w - mw - 7, y + 54, mw, 3, RGB(24, 30, 48));
        cv_rect(x + w - mw - 7, y + 59, mw, 3, RGB(24, 30, 48));
        if (ml > 0) cv_rect(x + w - mw - 7, y + 54, ml, 3, CV_GOLD);
        if (mr > 0) cv_rect(x + w - mw - 7, y + 59, mr, 3, CV_TEAL);
    }
}

/* Compact live CV fusion strip for EDIT:CON and EDIT:VOW pages */
static void draw_cv_mini(int32_t x, int32_t y, int32_t w, int32_t h, const cv_meter_t *m)
{
    int32_t bw = 72;
    int32_t cm = (m->con_meter * bw) / 255;
    int32_t vm = (m->vow_meter * bw) / 255;

    cv_rect(x, y, w, h, CV_GOLD_DIM);
    cv_rect(x + 1, y + 1, w - 2, h - 2, CV_DEEP);

    cv_text(x + 6, y + 3, &FONT_T, "CON", CV_CORAL);
    cv_text(x + 30, y + 3, &FONT_T, CON_FULL[edit_p.con_type], CV_IVORY);
    cv_rect(x + 6, y + 18, bw, 5, CV_CORAL_DK);
    if (cm > 0) cv_rect(x + 6, y + 18, cm, 5, CV_CORAL);

    cv_text(x + w / 2 - 8, y + 8, &FONT_T, ">>", CV_GOLD);

    cv_text(x + w / 2 + 12, y + 3, &FONT_T, "VOW", CV_TEAL);
    cv_text(x + w / 2 + 38, y + 3, &FONT_T, VOW_FULL[edit_p.vow_type], CV_IVORY);
    cv_rect(x + w / 2 + 12, y + 18, bw, 5, CV_TEAL_DK);
    if (vm > 0) cv_rect(x + w / 2 + 12, y + 18, vm, 5, CV_TEAL);
}

static void draw(void)
{
    cv_meter_t m;
    uint32_t i, now = plat_ms();
    char b0[16], b1[16], b2[16], b3[16];
    char tag[6];
    int lit[4];

    cv_dsp_get_meter(&m);
    for (i = 0; i < 4u; i++)
        lit[i] = (ui.turned_at[i] && now - ui.turned_at[i] < 450u) ? 1 : 0;

    /* ===== TOP ART-DECO CONCERT HEADER (240 x 52) ===== */
    cv_begin(240, 52, CV_BG);
    cv_text(6, 2, &FONT_XS, "CVMaestro", CV_GOLD);
    if (cv_dsp_demo_running())
        cv_text(88, 3, &FONT_T, "DEMO", CV_EMERALD);
    else if (comparing)
        cv_text(88, 3, &FONT_T, "CMP", CV_GOLD);
    else if (FM1B_BLE)
        cv_text(88, 3, &FONT_T, "BLE", plat_ble_connected() ? CV_TEAL : CV_DIM);

    {
        const char *pt = save_mode ? "SAVE PATCH" : PG_NAME[ui.page];
        int32_t pw = text_w(&FONT_T, pt) + 8;
        uint16_t pc = save_mode ? CV_CORAL
                    : (ui.page == PG_HOME) ? CV_GOLD
                    : (ui.page == PG_CON)  ? CV_CORAL
                    : (ui.page == PG_VOW)  ? CV_TEAL
                    : (ui.page == PG_CHR)  ? CV_VIOLET
                    : (ui.page == PG_REV)  ? CV_SKY
                    : (ui.page == PG_ENV)  ? CV_IVORY : CV_GOLD;
        cv_rect(234 - pw, 2, pw, 13, pc);
        cv_text(234 - pw + 4, 3, &FONT_T, pt, C_BLACK);
    }

    /* Double Art-Deco champagne gold divider */
    cv_rect(4, 17, 232, 1, CV_GOLD);

    /* Concert Preset Display Bar (y=20..49) */
    cv_rect(4, 20, 232, 29, CV_GOLD_DIM);
    cv_rect(5, 21, 230, 27, CV_CARD);
    if (now < ui.msg_until) {
        int32_t x = cv_text(10, 26, &FONT_B, ui.msg[0], CV_GOLD);
        cv_text(x + 8, 26, &FONT_B, ui.msg[1], CV_IVORY);
    } else {
        uint16_t bcol = (set.slot < CV_NFACTORY) ? CV_GOLD : CV_EMERALD;
        s_slot_tag(set.slot, tag);
        cv_rect(8, 24, 35, 21, bcol);
        cv_text(8 + (35 - text_w(&FONT_XS, tag)) / 2, 27, &FONT_XS, tag, C_BLACK);
        {
            int32_t x = cv_text(49, 26, &FONT_B, edit_p.name, CV_IVORY);
            if (dirty) cv_text(x + 3, 26, &FONT_B, "*", CV_CORAL);
        }
        {
            const char *ct = (set.slot >= CV_NFACTORY) ? "USER" : CAT_STR[edit_p.cat];
            uint16_t cc = (set.slot >= CV_NFACTORY) ? CV_EMERALD
                        : (edit_p.cat == CV_CAT_PIANO) ? CV_GOLD
                        : (edit_p.cat == CV_CAT_ORGAN) ? CV_CORAL
                        : (edit_p.cat == CV_CAT_BRASS) ? CV_GOLD
                        : (edit_p.cat == CV_CAT_STRNG) ? CV_TEAL
                        : (edit_p.cat == CV_CAT_GUIT)  ? CV_EMERALD
                        : (edit_p.cat == CV_CAT_MALLT) ? CV_SKY
                        : (edit_p.cat == CV_CAT_CHOIR) ? CV_VIOLET : CV_CORAL;
            int32_t cw = text_w(&FONT_T, ct) + 8;
            cv_rect(232 - cw, 27, cw, 14, CV_DEEP);
            cv_text(232 - cw + 4, 28, &FONT_T, ct, cc);
        }
    }
    cv_blit(0, 0);

    /* ===== MAIN WORKSPACE (240 x 134, y=52) ===== */
    cv_begin(240, 134, CV_BG);

    if (save_mode) {
        char utag[6];
        s_slot_tag(CV_NFACTORY + save_slot, utag);
        cv_rect(8, 4, 224, 126, CV_GOLD);
        cv_rect(9, 5, 222, 124, CV_CARD);
        cv_text(18, 12, &FONT_B, "STORE LIVE PRESET", CV_GOLD);
        cv_text(18, 35, &FONT_XS, "USER SLOT (PRESET):", CV_MUTED);
        cv_rect(18, 50, 46, 22, CV_EMERALD);
        cv_text(27, 54, &FONT_B, utag, C_BLACK);
        cv_text(72, 54, &FONT_B, user_ptr(save_slot)->name, CV_IVORY);
        cv_text(18, 80, &FONT_XS, "NAME (K1):", CV_MUTED);
        cv_text(88, 80, &FONT_XS, save_name_idx == 0u ? edit_p.name : USER_NAMES[save_name_idx], CV_TEAL);
        cv_rect(18, 102, 204, 21, CV_GOLD);
        cv_text(18 + (204 - text_w(&FONT_XS, "PRESS SAVE TO STORE")) / 2, 106,
                &FONT_XS, "PRESS SAVE TO STORE", C_BLACK);
    } else if (ui.page == PG_HOME) {
        draw_cv_stage(6, 2, 228, 67, &m);
        draw_card(6,   73, 54, 57, "1", "CON", CON_SHORT[edit_p.con_type],
                  (int32_t)edit_p.con_type * 100 / 15, lit[0], CV_CORAL);
        draw_card(64,  73, 54, 57, "2", "VOW", VOW_SHORT[edit_p.vow_type],
                  (int32_t)edit_p.vow_type * 100 / 15, lit[1], CV_TEAL);
        draw_card(122, 73, 54, 57, "3", "CHR", CHR_SHORT[edit_p.chr_type],
                  (int32_t)edit_p.chr_type * 100 / 7,  lit[2], CV_VIOLET);
        draw_card(180, 73, 54, 57, "4", "REV", REV_SHORT[edit_p.rev_type],
                  (int32_t)edit_p.rev_type * 100 / 7,  lit[3], CV_SKY);
    } else if (ui.page == PG_CON) {
        draw_cv_mini(6, 2, 228, 28, &m);
        s_int(edit_p.con_lvl, b1); s_int(edit_p.con_dec, b2); s_int(edit_p.con_tone, b3);
        draw_card(6,   34, 112, 47, "K1", "CONSONNT", CON_FULL[edit_p.con_type], (int32_t)edit_p.con_type * 100 / 15, lit[0], CV_CORAL);
        draw_card(122, 34, 112, 47, "K2", "CON LVL",  b1, edit_p.con_lvl,  lit[1], CV_CORAL);
        draw_card(6,   85, 112, 47, "K3", "CON DEC",  b2, edit_p.con_dec,  lit[2], CV_GOLD);
        draw_card(122, 85, 112, 47, "K4", "CON TONE", b3, edit_p.con_tone, lit[3], CV_IVORY);
    } else if (ui.page == PG_VOW) {
        draw_cv_mini(6, 2, 228, 28, &m);
        s_int(edit_p.vow_tone, b1); s_int(edit_p.detune, b2); s_int(edit_p.sub_lvl, b3);
        draw_card(6,   34, 112, 47, "K1", "VOWEL",    VOW_FULL[edit_p.vow_type], (int32_t)edit_p.vow_type * 100 / 15, lit[0], CV_TEAL);
        draw_card(122, 34, 112, 47, "K2", "VOW TONE", b1, edit_p.vow_tone, lit[1], CV_TEAL);
        draw_card(6,   85, 112, 47, "K3", "DETUNE",   b2, edit_p.detune,   lit[2], CV_GOLD);
        draw_card(122, 85, 112, 47, "K4", "SUB OCT",  b3, edit_p.sub_lvl,  lit[3], CV_IVORY);
    } else if (ui.page == PG_FLT) {
        s_int(edit_p.cutoff, b0); s_int(edit_p.reso, b1);
        s_int(edit_p.flt_env, b2); s_int(edit_p.warmth, b3);
        draw_card(6,   6, 112, 58, "K1", "CUTOFF",   b0, edit_p.cutoff,  lit[0], CV_GOLD);
        draw_card(122, 6, 112, 58, "K2", "RESO",     b1, edit_p.reso,    lit[1], CV_CORAL);
        draw_card(6,  69, 112, 58, "K3", "FLT ENV",  b2, edit_p.flt_env, lit[2], CV_TEAL);
        draw_card(122,69, 112, 58, "K4", "WARMTH",   b3, edit_p.warmth,  lit[3], CV_GOLD);
    } else if (ui.page == PG_PLAY) {
        s_int(edit_p.vel_sens, b0); s_int(edit_p.glide, b2); s_int(edit_p.spread, b3);
        draw_card(6,   6, 112, 58, "K1", "VEL SENS", b0, edit_p.vel_sens, lit[0], CV_GOLD);
        draw_card(122, 6, 112, 58, "K2", "VOICE",    VMODE_STR[edit_p.voice_mode], (int32_t)edit_p.voice_mode * 50, lit[1], CV_TEAL);
        draw_card(6,  69, 112, 58, "K3", "GLIDE",    b2, edit_p.glide,    lit[2], CV_VIOLET);
        draw_card(122,69, 112, 58, "K4", "SPREAD",   b3, edit_p.spread,   lit[3], CV_EMERALD);
    } else if (ui.page == PG_ENV) {
        s_int(edit_p.amp_atk, b0); s_int(edit_p.amp_dec, b1);
        s_int(edit_p.amp_sus, b2); s_int(edit_p.amp_rel, b3);
        draw_card(6,   6, 112, 58, "K1", "AMP ATK",  b0, edit_p.amp_atk, lit[0], CV_IVORY);
        draw_card(122, 6, 112, 58, "K2", "AMP DEC",  b1, edit_p.amp_dec, lit[1], CV_IVORY);
        draw_card(6,  69, 112, 58, "K3", "AMP SUS",  b2, edit_p.amp_sus, lit[2], CV_GOLD);
        draw_card(122,69, 112, 58, "K4", "AMP REL",  b3, edit_p.amp_rel, lit[3], CV_GOLD);
    } else if (ui.page == PG_CHR) {
        s_int(edit_p.chr_mix, b1); s_int(edit_p.chr_rate, b2); s_int(edit_p.dly_mix, b3);
        draw_card(6,   6, 112, 58, "K1", "CHR TYPE", CHR_FULL[edit_p.chr_type], (int32_t)edit_p.chr_type * 100 / 7, lit[0], CV_VIOLET);
        draw_card(122, 6, 112, 58, "K2", "CHR MIX",  b1, edit_p.chr_mix,  lit[1], CV_VIOLET);
        draw_card(6,  69, 112, 58, "K3", "CHR RATE", b2, edit_p.chr_rate, lit[2], CV_TEAL);
        draw_card(122,69, 112, 58, "K4", "DLY MIX",  b3, edit_p.dly_mix,  lit[3], CV_GOLD);
    } else if (ui.page == PG_REV) {
        s_int(edit_p.rev_mix, b1); s_int(edit_p.rev_size, b2);
        s_int(55 + ((int32_t)edit_p.dly_time * 303) / 100, b3); s_cat(b3, "ms");
        draw_card(6,   6, 112, 58, "K1", "REV TYPE", REV_FULL[edit_p.rev_type], (int32_t)edit_p.rev_type * 100 / 7, lit[0], CV_SKY);
        draw_card(122, 6, 112, 58, "K2", "REV MIX",  b1, edit_p.rev_mix,  lit[1], CV_SKY);
        draw_card(6,  69, 112, 58, "K3", "REV SIZE", b2, edit_p.rev_size, lit[2], CV_VIOLET);
        draw_card(122,69, 112, 58, "K4", "DLY TIME", b3, edit_p.dly_time, lit[3], CV_GOLD);
    } else if (ui.page == PG_LFO) {
        s_int(edit_p.vib_rate, b0); s_int(edit_p.vib_depth, b1);
        s_int(edit_p.tremolo, b2);  s_int(edit_p.warmth, b3);
        draw_card(6,   6, 112, 58, "K1", "VIB RATE", b0, edit_p.vib_rate,  lit[0], CV_TEAL);
        draw_card(122, 6, 112, 58, "K2", "VIB DPTH", b1, edit_p.vib_depth, lit[1], CV_GOLD);
        draw_card(6,  69, 112, 58, "K3", "TREMOLO",  b2, edit_p.tremolo,   lit[2], CV_CORAL);
        draw_card(122,69, 112, 58, "K4", "WARMTH",   b3, edit_p.warmth,    lit[3], CV_VIOLET);
    } else {
        if (set.midi_ch == 0u) s_copy(b0, "OMNI", 8u); else s_int(set.midi_ch, b0);
        s_int(set.bend_range, b2); s_cat(b2, " ST");
        draw_card(6,   6, 112, 58, "K1", "MIDI CH",  b0, (int32_t)set.midi_ch * 6, lit[0], CV_GOLD);
        draw_card(122, 6, 112, 58, "K2", "VEL CRV",  VCURVE_STR[set.vel_curve], (int32_t)set.vel_curve * 50, lit[1], CV_CORAL);
        draw_card(6,  69, 112, 58, "K3", "BEND RNG", b2, (int32_t)set.bend_range * 8, lit[2], CV_TEAL);
        draw_card(122,69, 112, 58, "K4", "PRESSURE", PRS_STR[set.prs_dest], (int32_t)set.prs_dest * 33, lit[3], CV_VIOLET);
    }
    cv_blit(0, 52);

    /* ===== BOTTOM ART-DECO TAB BAR + IVORY KEYBOARD + TELEMETRY (240 x 54, y=186) ===== */
    cv_begin(240, 54, CV_BG);
    cv_rect(0, 0, 240, 1, CV_GOLD_DIM);
    {
        static const char *const TABS[5] = { "HOME", "EDIT:CV", "SEL:TONE", "ENV:ADSR", "FX:CH/RV" };
        static const uint16_t TCOL[5]    = { CV_GOLD, CV_CORAL, CV_TEAL, CV_IVORY, CV_VIOLET };
        int active_tab = (ui.page == PG_HOME) ? 0
                       : (ui.page == PG_CON || ui.page == PG_VOW) ? 1
                       : (ui.page == PG_FLT || ui.page == PG_PLAY) ? 2
                       : (ui.page == PG_ENV) ? 3
                       : (ui.page == PG_CHR || ui.page == PG_REV) ? 4 : -1;
        for (i = 0; i < 5u; i++) {
            int32_t tx = 4 + (int32_t)i * 47;
            int on = ((int)i == active_tab);
            cv_rect(tx, 3, 44, 16, on ? TCOL[i] : CV_CARD);
            cv_rect(tx, 3, 44, 2,  TCOL[i]);
            cv_text(tx + (44 - text_w(&FONT_T, TABS[i])) / 2, 6, &FONT_T, TABS[i], on ? C_BLACK : CV_IVORY);
        }
    }

    /* Concert ivory & ebony 27-key keyboard visualizer */
    {
        static const uint8_t WK[16] = PLAT_WHITE_KEYS;
        static const uint8_t BK[11] = PLAT_BLACK_KEYS;
        static const uint8_t AT[11] = { 0, 1, 2, 4, 5, 7, 8, 9, 11, 12, 14 };
        for (i = 0; i < 16u; i++) {
            int on = (ui.keys >> WK[i]) & 1u;
            cv_rect(8 + (int32_t)i * 14, 27, 12, 9, on ? CV_GOLD : RGB(46, 54, 82));
        }
        for (i = 0; i < 11u; i++) {
            int on = (ui.keys >> BK[i]) & 1u;
            cv_rect(8 + (int32_t)AT[i] * 14 + 8, 22, 10, 6, on ? CV_CORAL : RGB(24, 30, 48));
        }
    }

    cv_text(6, 40, &FONT_XS, "OCT", CV_MUTED);
    s_signed(set.octave, b0);
    cv_text(30, 40, &FONT_XS, b0, CV_GOLD);

    cv_text(58, 40, &FONT_XS, VMODE_STR[edit_p.voice_mode], CV_TEAL);

    cv_text(116, 40, &FONT_XS, "CPU", CV_MUTED);
    s_int((int32_t)ui.cpu_pct, b1); s_cat(b1, "%");
    cv_text(140, 40, &FONT_XS, b1, ui.cpu_pct > 75u ? CV_CORAL : CV_EMERALD);

    cv_text(178, 40, &FONT_XS, "VOL", CV_MUTED);
    s_int((int32_t)(plat_master() * 100u / 4096u), b2); s_cat(b2, "%");
    cv_text(204, 40, &FONT_XS, b2, CV_IVORY);
    cv_blit(0, 186);
}

void app_ui_init(void)
{
    touch_on(1);
    lcd_fill(0, 0, 240, 240, CV_BG);
    ui.redraw = 1u;
}

void app_frame(void)
{
    static uint32_t last_pct, last_ble, last_midi, last_anim_t;
    uint32_t i, now = plat_ms(), pct = plat_master() * 100u / 4096u;
    uint32_t ble_st = (uint32_t)plat_ble_connected();

    input();
    speak();

    for (i = 0; i < 4u; i++) {
        if (ui.turned_at[i] && now - ui.turned_at[i] >= 450u) {
            ui.turned_at[i] = 0u;
            ui.redraw = 1u;
        }
    }

    if (now - last_anim_t >= 66u) {
        last_anim_t = now;
        ui.cpu_pct = plat_cpu_pct();
        if (ui.page <= PG_VOW || cv_dsp_demo_running())
            ui.redraw = 1u;
    }

    if (midi_rx_cnt != last_midi || pct != last_pct || ble_st != last_ble
        || (ui.msg_until && now >= ui.msg_until)) {
        last_midi = midi_rx_cnt;
        last_pct = pct;
        last_ble = ble_st;
        if (now >= ui.msg_until) ui.msg_until = 0u;
        ui.redraw = 1u;
    }

    if (ui.redraw) {
        ui.redraw = 0u;
        draw();
    }
}

int app_file_busy(void) { return cv_dsp_demo_running(); }

void app_file_changed(uint32_t obj)
{
    if (obj == OBJ_SETTINGS || obj == OBJ_USER_A || obj == OBJ_USER_B) {
        store_load_all();
        cv_dsp_set_global(set.bend_range, set.vel_curve, set.prs_dest);
        load_slot(set.slot);
    }
}

#ifdef PLAT_HOST
int app_expect(const char *what, int *got)
{
    cv_meter_t m;
    cv_dsp_get_meter(&m);
    if (!strcmp(what, "slot"))         *got = (int)set.slot;
    else if (!strcmp(what, "page"))    *got = (int)ui.page;
    else if (!strcmp(what, "voices"))  *got = (int)m.active_count;
    else if (!strcmp(what, "con"))     *got = (int)edit_p.con_type;
    else if (!strcmp(what, "vow"))     *got = (int)edit_p.vow_type;
    else if (!strcmp(what, "chr"))     *got = (int)edit_p.chr_type;
    else if (!strcmp(what, "rev"))     *got = (int)edit_p.rev_type;
    else if (!strcmp(what, "cutoff"))  *got = (int)edit_p.cutoff;
    else if (!strcmp(what, "dirty"))   *got = (int)dirty;
    else if (!strcmp(what, "demo"))    *got = cv_dsp_demo_running();
    else if (!strcmp(what, "savemode"))*got = (int)save_mode;
    else return 0;
    return 1;
}
#endif
