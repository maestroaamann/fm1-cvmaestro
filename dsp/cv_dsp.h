/* SPDX-License-Identifier: MPL-2.0 */
/* CVMaestro DSP interface:
 *   - 6-voice Consonant-Vowel (CV) live performance synthesizer
 *   - 16 distinct Initial Consonant Attack Transients (Hammer, Tine, Keyclk, Pluck, Pick,
 *     Mallet, Chime, Breath, Reed, Brass, Bow, Slap, Tongue, Wood, Analog + Off)
 *   - 16 rich Stable Sustaining Vowel Bodies (Grand, Tine EP, B3 Org, Combo, Brass, Reed,
 *     Strings, Cello, Nylon, Clav, Vibes, Choir A, Choir O, Flute, Warm Pad, Bass)
 *   - Per-voice warm 2-pole SVF tone filter + sub-octave + velocity & aftertouch control
 *   - 8 Chorus / Modulation algorithms (Off, Studio, Dimen-D, Ensemble, Tri-Chr, Celeste, Rotary, Vib-Ch)
 *   - 8 Reverb algorithms (Off, Room, Studio, Plate, Stage, Hall, Cathedral, Shimmer)
 *   - Stereo Ping-Pong Delay
 *   - 64 Live-Ready Factory Presets (P00..P63) + 64 Saveable User Slots (U00..U63) = 128 total */
#pragma once
#include <stdint.h>

#define CV_VOICES    6u
#define CV_NCONS     16u        /* 16 initial Consonant attack transients */
#define CV_NVOWELS   16u        /* 16 stable Vowel sustaining bodies */
#define CV_NCHORUS   8u         /* 8 Chorus / Modulation algorithms */
#define CV_NREVERB   8u         /* 8 Reverb space algorithms */
#define CV_NCATS     8u         /* 8 live performance categories */
#define CV_NFACTORY  64u        /* P00..P63 live performance factory presets */
#define CV_NUSER     64u        /* U00..U63 saveable user slots (128 total = full MIDI PC!) */

/* 16 Initial Consonant Attack Transients */
enum {
    CV_CON_OFF = 0,             /* 00: No transient (pure smooth vowel onset) */
    CV_CON_HAMMER,              /* 01: Felt piano hammer strike + wood thump */
    CV_CON_TINE,                /* 02: Electric piano metallic tine ping */
    CV_CON_KEYCLK,              /* 03: B3 organ key-click + 3rd-harmonic percussion */
    CV_CON_PLUCK,               /* 04: Finger-plucked nylon / harp string transient */
    CV_CON_PICK,                /* 05: Crisp plectrum / harpsichord / clavinet bite */
    CV_CON_MALLET,              /* 06: Vibraphone / marimba yarn & wood mallet */
    CV_CON_CHIME,               /* 07: Celesta / glockenspiel metallic bell strike */
    CV_CON_BREATH,              /* 08: Concert flute / pan-pipe airy breath chiff */
    CV_CON_REED,                /* 09: Sax / clarinet / oboe cane-reed tongue onset */
    CV_CON_BRASS,               /* 10: Trumpet / horn lip-blip pitch scoop + flare */
    CV_CON_BOW,                 /* 11: Bowed cello / violin rosin attack bite */
    CV_CON_SLAP,                /* 12: Funk bass thumb-slap / fret-pop punch */
    CV_CON_TONGUE,              /* 13: Vocal choir T/K soft consonant articulation */
    CV_CON_WOOD,                /* 14: Hollow woody knock (marimba / kalimba / upright) */
    CV_CON_ANALOG               /* 15: Punchy vintage synth transient zap */
};

/* 16 Stable Sustaining Vowel Bodies */
enum {
    CV_VOW_GRAND = 0,           /* 00: Acoustic grand piano warm harmonic body */
    CV_VOW_TINE,                /* 01: Classic Rhodes/Wurli warm tine + subtle bark */
    CV_VOW_B3,                  /* 02: Hammond B3 drawbar organ additive body */
    CV_VOW_COMBO,               /* 03: Vox / Farfisa bright transistor combo organ */
    CV_VOW_BRASS,               /* 04: Warm analog horn & brass section saw-pulse */
    CV_VOW_REED,                /* 05: Hollow sax / oboe / clarinet / accordion reed */
    CV_VOW_STRINGS,             /* 06: Lush dual-detuned orchestral string section */
    CV_VOW_CELLO,               /* 07: Deep resonant solo cello / chamber body */
    CV_VOW_NYLON,               /* 08: Warm acoustic guitar / harp / upright body */
    CV_VOW_CLAV,                /* 09: Funky narrow-pulse clavinet / harpsichord */
    CV_VOW_VIBES,               /* 10: Pure resonant concert vibraphone / bell bar */
    CV_VOW_CHOIR_A,             /* 11: Lush human 'AAH' choral formant vowel */
    CV_VOW_CHOIR_O,             /* 12: Velvet 'OOH / EEH' vocal formant vowel */
    CV_VOW_FLUTE,               /* 13: Silky pure concert flute / pan-pipe body */
    CV_VOW_WARMPAD,             /* 14: Lush detuned live-stage analog velvet pad */
    CV_VOW_BASS                 /* 15: Fat, tight live electric / synth bass body */
};

/* 8 Chorus / Modulation Types */
enum {
    CV_CHR_OFF = 0,
    CV_CHR_STUDIO,              /* Classic warm 2-voice Roland-style stereo chorus */
    CV_CHR_DIMEN,               /* Wide spatial Dimension-D (subtle pitch, huge width) */
    CV_CHR_ENSEM,               /* Lush 3-phase string-machine BBD ensemble */
    CV_CHR_TRICHR,              /* Deep 80s rack Tri-Stereo Chorus */
    CV_CHR_CELESTE,             /* Shimmering slow concert celeste detune */
    CV_CHR_ROTARY,              /* Warm Leslie-style stereo rotary speaker swirl */
    CV_CHR_VIBCH                /* Expressive dual-rate vibrato + chorus wash */
};

/* 8 Reverb Space Types */
enum {
    CV_REV_OFF = 0,
    CV_REV_ROOM,                /* Tight intimate wooden room */
    CV_REV_STUDIO,              /* Clean balanced studio chamber */
    CV_REV_PLATE,               /* Bright classic EMT-140 gold-foil plate */
    CV_REV_STAGE,               /* Natural warm live club/stage ambiance */
    CV_REV_HALL,                /* Lush symphonic concert hall */
    CV_REV_CATHDR,              /* Vast majestic cathedral tail */
    CV_REV_SHIMMR               /* Ethereal octave-up angelic shimmer halo */
};

/* 8 Live Performance Categories (8 presets each = 64 total) */
enum {
    CV_CAT_PIANO = 0,           /* P00..P07: Pianos & Electric Pianos */
    CV_CAT_ORGAN,               /* P08..P15: Organs & Keyboards */
    CV_CAT_BRASS,               /* P16..P23: Brass & Reeds */
    CV_CAT_STRNG,               /* P24..P31: Strings & Chamber */
    CV_CAT_GUIT,                /* P32..P39: Guitars, Harp & Plucks */
    CV_CAT_MALLT,               /* P40..P47: Mallets & Bells */
    CV_CAT_CHOIR,               /* P48..P55: Choirs & Stage Pads */
    CV_CAT_BASS                 /* P56..P63: Live Basses & Leads */
};

/* Preset record: 48 bytes exact -> 32 * 48 + 16 = 1552 B <= PLAT_STORE_MAX (3840 B) */
typedef struct {
    char    name[12];           /* 11 ASCII chars + NUL */
    uint8_t cat;                /* CV_CAT_* (0..7) */
    /* Consonant Layer (Initial Attack Transient) */
    uint8_t con_type;           /* CV_CON_* (0..15) */
    uint8_t con_lvl;            /* 0..100 transient loudness */
    uint8_t con_dec;            /* 0..100 transient duration (8 ms .. 320 ms) */
    uint8_t con_tone;           /* 0..100 transient brightness / harmonic bite */
    /* Vowel Layer (Sustaining Body) */
    uint8_t vow_type;           /* CV_VOW_* (0..15) */
    uint8_t vow_tone;           /* 0..100 vowel brilliance / formant brightness */
    uint8_t detune;             /* 0..100 dual-voice warmth & ensemble thickness */
    uint8_t sub_lvl;            /* 0..100 -1 octave warm sub reinforcement */
    /* Warm Tone Filter & Dynamics */
    uint8_t cutoff;             /* 0..100 2-pole warm SVF low-pass cutoff */
    uint8_t reso;               /* 0..100 filter resonance / focus */
    uint8_t flt_env;            /* 0..100 envelope -> filter brightness sweep */
    uint8_t warmth;             /* 0..100 soft tube/tape harmonic saturation */
    uint8_t vel_sens;           /* 0..100 velocity -> consonant punch & brightness */
    /* Amplitude ADSR */
    uint8_t amp_atk;            /* 0..100 */
    uint8_t amp_dec;            /* 0..100 */
    uint8_t amp_sus;            /* 0..100 */
    uint8_t amp_rel;            /* 0..100 */
    /* Modulation & Performance */
    uint8_t vib_rate;           /* 0..100 */
    uint8_t vib_depth;          /* 0..100 */
    uint8_t tremolo;            /* 0..100 EP/organ/vibes stereo tremolo depth */
    uint8_t voice_mode;         /* 0=POLY6, 1=UNI3, 2=MONO */
    uint8_t glide;              /* 0..100 */
    uint8_t spread;             /* 0..100 stereo voice pan spread */
    /* Rich Chorus, Delay & Reverb Stage FX */
    uint8_t chr_type;           /* CV_CHR_* (0..7) */
    uint8_t chr_mix;            /* 0..100 chorus/rotary wet depth */
    uint8_t chr_rate;           /* 0..100 chorus/rotary modulation speed */
    uint8_t rev_type;           /* CV_REV_* (0..7) */
    uint8_t rev_mix;            /* 0..100 reverb wet mix */
    uint8_t rev_size;           /* 0..100 reverb tail length */
    uint8_t dly_mix;            /* 0..100 stereo ping-pong delay mix */
    uint8_t dly_time;           /* 0..100 stereo delay time (55..358 ms) */
    uint8_t rsv[4];
} cv_preset_t;

_Static_assert(sizeof(cv_preset_t) == 48u, "cv_preset_t size check");

/* Live telemetry for the CVMaestro Consonant -> Vowel fusion visualizer */
typedef struct {
    uint8_t active_count;       /* 0..6 active voices */
    uint8_t voice_lvl[CV_VOICES];
    uint8_t con_meter;          /* 0..255 live Consonant transient energy */
    uint8_t vow_meter;          /* 0..255 live Vowel sustaining body energy */
    uint8_t out_l;              /* 0..255 stereo L meter */
    uint8_t out_r;              /* 0..255 stereo R meter */
} cv_meter_t;

void cv_dsp_init(void);
void cv_dsp_set_preset(const cv_preset_t *p);
void cv_dsp_set_global(uint8_t bend_range, uint8_t vel_curve, uint8_t prs_dest);
void cv_dsp_note_on(int32_t note, uint8_t vel);
void cv_dsp_note_off(int32_t note);
void cv_dsp_poly_pressure(int32_t note, uint8_t prs);
void cv_dsp_channel_pressure(uint8_t prs);
void cv_dsp_pitch_bend(int32_t bend14);
void cv_dsp_mod_wheel(uint8_t val);
void cv_dsp_sustain(uint8_t down);
void cv_dsp_all_notes_off(void);
void cv_dsp_panic(void);
void cv_dsp_demo_toggle(int on);
int  cv_dsp_demo_running(void);
void cv_dsp_render(int32_t *lr, uint32_t n, uint32_t master_q12);
void cv_dsp_get_meter(cv_meter_t *m);
