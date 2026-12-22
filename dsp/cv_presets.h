/* SPDX-License-Identifier: MPL-2.0 */
/* CVMaestro 64 Live-Stage Consonant-Vowel Factory Presets (P00 .. P63) — v1.0.1:
 *   Re-voiced with clean, tight, feedback-free live-stage Chorus, Delay & Reverb levels.
 *   P00-P07 : Pianos & Electric Pianos
 *   P08-P15 : Organs & Keyboards
 *   P16-P23 : Brass & Reeds
 *   P24-P31 : Strings & Chamber
 *   P32-P39 : Guitars, Harp & Plucks
 *   P40-P47 : Mallets & Bells
 *   P48-P55 : Choirs & Stage Pads
 *   P56-P63 : Live Basses & Leads */
#pragma once
#include "cv_dsp.h"

#define CVP(nm, cat, ct, cl, cd, ctn, vt, vtn, det, sub, \
            cut, res, fe, wrm, vel, \
            aa, ad, as, ar, \
            vr, vd, trm, vm, gl, sp, \
            cht, chm, chr, rvt, rvm, rvs, dm, dt) \
    { nm, cat, ct, cl, cd, ctn, vt, vtn, det, sub, \
      cut, res, fe, wrm, vel, \
      aa, ad, as, ar, \
      vr, vd, trm, vm, gl, sp, \
      cht, chm, chr, rvt, rvm, rvs, dm, dt, {0,0,0,0} }

static const cv_preset_t CV_FACTORY[CV_NFACTORY] = {
    /* ============ P00 - P07: PIANOS & ELECTRIC PIANOS ============ */
    CVP("CONCRT GRND", CV_CAT_PIANO, CV_CON_HAMMER, 76, 26, 62, CV_VOW_GRAND,  64, 24, 14,
        74, 10, 48, 16, 78,  0, 62, 18, 34,  28,  0,  0, 0,  0, 58,
        CV_CHR_DIMEN,  18, 32, CV_REV_HALL,   26, 48,  0, 45),

    CVP("STAGE RHODS", CV_CAT_PIANO, CV_CON_TINE,   74, 28, 66, CV_VOW_TINE,   56, 18, 10,
        66, 14, 44, 26, 82,  0, 58, 28, 36,  42,  0, 36, 0,  0, 66,
        CV_CHR_STUDIO, 34, 36, CV_REV_STAGE,  24, 44,  8, 50),

    CVP("WURLI BARK",  CV_CAT_PIANO, CV_CON_HAMMER, 68, 22, 74, CV_VOW_TINE,   72, 14,  8,
        70, 18, 56, 56, 88,  0, 52, 22, 28,  58,  0, 48, 0,  0, 48,
        CV_CHR_VIBCH,  22, 46, CV_REV_ROOM,   20, 36,  0, 40),

    CVP("DYNO TINE80", CV_CAT_PIANO, CV_CON_CHIME,  72, 32, 82, CV_VOW_TINE,   68, 34, 10,
        78, 16, 52, 14, 76,  0, 64, 26, 42,  36,  4, 18, 0,  0, 74,
        CV_CHR_TRICHR, 46, 40, CV_REV_PLATE,  30, 50, 12, 54),

    CVP("FUNK CLAVI",  CV_CAT_PIANO, CV_CON_PICK,   86, 14, 84, CV_VOW_CLAV,   78,  6, 12,
        76, 30, 62, 40, 90,  0, 34, 10, 14,  30,  0,  0, 0,  0, 32,
        CV_CHR_OFF,     0, 30, CV_REV_ROOM,   14, 28,  0, 36),

    CVP("FELT BALLAD", CV_CAT_PIANO, CV_CON_HAMMER, 54, 34, 28, CV_VOW_GRAND,  32, 22, 18,
        46,  8, 28, 22, 72,  2, 68, 20, 44,  24,  0,  0, 0,  0, 64,
        CV_CHR_CELESTE,26, 24, CV_REV_HALL,   36, 58,  6, 54),

    CVP("HARPSICHORD", CV_CAT_PIANO, CV_CON_PICK,   90, 16, 92, CV_VOW_CLAV,   86, 18,  0,
        88, 14, 24, 10, 28,  0, 44, 16, 18,  26,  0,  0, 0,  0, 54,
        CV_CHR_OFF,     0, 30, CV_REV_STUDIO, 22, 40,  0, 42),

    CVP("TACK SALOON", CV_CAT_PIANO, CV_CON_PICK,   82, 20, 86, CV_VOW_GRAND,  76, 68, 10,
        82, 16, 46, 32, 74,  0, 48, 14, 22,  30,  0,  0, 0,  0, 52,
        CV_CHR_STUDIO, 22, 42, CV_REV_STAGE,  20, 38,  0, 40),

    /* ============ P08 - P15: ORGANS & KEYBOARDS ============ */
    CVP("JAZZ B3 888", CV_CAT_ORGAN, CV_CON_KEYCLK, 76, 12, 68, CV_VOW_B3,     44, 12, 28,
        66, 12, 14, 44, 18,  0, 18, 94, 10,  36,  0,  0, 0,  0, 50,
        CV_CHR_ROTARY, 56, 22, CV_REV_ROOM,   20, 36,  0, 40),

    CVP("GOSPEL FULL", CV_CAT_ORGAN, CV_CON_KEYCLK, 82, 14, 78, CV_VOW_B3,     88, 18, 44,
        84, 14, 16, 62, 22,  0, 16, 96, 12,  48,  0,  0, 0,  0, 62,
        CV_CHR_ROTARY, 68, 80, CV_REV_HALL,   28, 50,  0, 44),

    CVP("PERC ORGAN",  CV_CAT_ORGAN, CV_CON_KEYCLK, 94, 24, 86, CV_VOW_B3,     58, 10, 24,
        74, 14, 20, 38, 28,  0, 22, 92, 10,  40,  0,  0, 0,  0, 48,
        CV_CHR_ROTARY, 50, 36, CV_REV_STAGE,  22, 42,  0, 40),

    CVP("VOX CONTIN",  CV_CAT_ORGAN, CV_CON_KEYCLK, 64, 10, 82, CV_VOW_COMBO,  72, 16, 10,
        80, 18, 14, 34, 14,  0, 14, 94,  8,  52, 14,  0, 0,  0, 46,
        CV_CHR_STUDIO, 30, 44, CV_REV_ROOM,   20, 36,  0, 40),

    CVP("FARFISA POP", CV_CAT_ORGAN, CV_CON_PICK,   58, 12, 88, CV_VOW_COMBO,  86, 22,  0,
        86, 22, 16, 28, 16,  0, 12, 94,  8,  56, 18,  0, 0,  0, 50,
        CV_CHR_VIBCH,  38, 52, CV_REV_PLATE,  24, 42,  8, 46),

    CVP("PIPE CATHDR", CV_CAT_ORGAN, CV_CON_BREATH, 52, 34, 48, CV_VOW_B3,     76, 32, 62,
        76, 10, 12, 20, 12,  4, 22, 96, 28,  20,  0,  0, 0,  0, 72,
        CV_CHR_ENSEM,  32, 28, CV_REV_CATHDR, 42, 64,  0, 50),

    CVP("PARIS MUSET", CV_CAT_ORGAN, CV_CON_REED,   58, 24, 72, CV_VOW_REED,   76, 78, 12,
        78, 18, 22, 24, 46,  4, 24, 92, 16,  44, 10,  0, 0,  0, 58,
        CV_CHR_CELESTE,36, 36, CV_REV_STAGE,  24, 42,  0, 42),

    CVP("HARMONIUM",   CV_CAT_ORGAN, CV_CON_BREATH, 46, 38, 40, CV_VOW_REED,   46, 34, 26,
        56, 16, 22, 32, 52, 10, 28, 90, 24,  28,  6,  0, 0,  0, 52,
        CV_CHR_DIMEN,  24, 26, CV_REV_ROOM,   22, 40,  0, 40),

    /* ============ P16 - P23: BRASS & REEDS ============ */
    CVP("LIVE HORNS",  CV_CAT_BRASS, CV_CON_BRASS,  82, 26, 76, CV_VOW_BRASS,  72, 42, 18,
        70, 18, 56, 30, 78,  4, 34, 84, 20,  42,  8,  0, 0,  0, 68,
        CV_CHR_STUDIO, 24, 34, CV_REV_STAGE,  24, 44,  0, 44),

    CVP("SOLO TRUMPT", CV_CAT_BRASS, CV_CON_BRASS,  86, 22, 84, CV_VOW_BRASS,  82, 10,  0,
        78, 22, 52, 28, 82,  4, 28, 86, 18,  52, 22,  0, 2, 12, 30,
        CV_CHR_OFF,     0, 32, CV_REV_PLATE,  26, 46,  8, 48),

    CVP("FLUGELHORN",  CV_CAT_BRASS, CV_CON_BREATH, 64, 30, 46, CV_VOW_BRASS,  38, 14, 12,
        50, 14, 38, 24, 76,  8, 34, 84, 26,  44, 18,  0, 2, 14, 34,
        CV_CHR_DIMEN,  18, 26, CV_REV_HALL,   32, 52,  8, 52),

    CVP("ALTO SAX",    CV_CAT_BRASS, CV_CON_REED,   76, 26, 72, CV_VOW_REED,   68, 12,  8,
        68, 22, 46, 38, 82,  6, 30, 86, 20,  50, 24,  0, 2, 16, 32,
        CV_CHR_OFF,     0, 30, CV_REV_PLATE,  26, 46, 10, 50),

    CVP("FRENCH HORN", CV_CAT_BRASS, CV_CON_BRASS,  66, 34, 48, CV_VOW_CELLO,  44, 24, 24,
        52, 14, 40, 24, 72, 10, 36, 86, 30,  34, 10,  0, 0,  0, 60,
        CV_CHR_DIMEN,  22, 24, CV_REV_HALL,   36, 56,  0, 48),

    CVP("TOTO BRASS",  CV_CAT_BRASS, CV_CON_ANALOG, 78, 28, 78, CV_VOW_BRASS,  84, 58, 28,
        74, 20, 62, 38, 74,  6, 38, 82, 32,  38, 10,  0, 0,  0, 78,
        CV_CHR_TRICHR, 42, 38, CV_REV_PLATE,  30, 52, 12, 52),

    CVP("CLARINET",    CV_CAT_BRASS, CV_CON_REED,   66, 22, 54, CV_VOW_REED,   34,  8,  0,
        58, 18, 32, 16, 76,  6, 26, 88, 18,  46, 16,  0, 2, 10, 34,
        CV_CHR_OFF,     0, 28, CV_REV_STUDIO, 24, 42,  0, 44),

    CVP("CONCRT FLUT", CV_CAT_BRASS, CV_CON_BREATH, 82, 36, 66, CV_VOW_FLUTE,  56, 10,  0,
        72, 12, 28, 10, 78, 10, 28, 88, 24,  52, 24,  0, 0,  8, 44,
        CV_CHR_STUDIO, 18, 30, CV_REV_HALL,   32, 54, 10, 52),

    /* ============ P24 - P31: STRINGS & CHAMBER ============ */
    CVP("ORCH STRNGS", CV_CAT_STRNG, CV_CON_BOW,    58, 46, 56, CV_VOW_STRINGS,66, 54, 18,
        68, 12, 32, 16, 62, 24, 42, 90, 46,  44, 12,  0, 0,  0, 82,
        CV_CHR_ENSEM,  52, 40, CV_REV_HALL,   36, 58,  0, 50),

    CVP("CHAMBER QRT", CV_CAT_STRNG, CV_CON_BOW,    68, 38, 62, CV_VOW_CELLO,  58, 36, 14,
        64, 14, 36, 20, 68, 16, 38, 88, 34,  48, 16,  0, 0,  0, 68,
        CV_CHR_DIMEN,  30, 30, CV_REV_STUDIO, 30, 48,  0, 46),

    CVP("SOLO CELLO",  CV_CAT_STRNG, CV_CON_BOW,    74, 40, 58, CV_VOW_CELLO,  64, 14, 22,
        60, 18, 40, 26, 76, 14, 36, 90, 30,  50, 26,  0, 2, 14, 34,
        CV_CHR_OFF,     0, 28, CV_REV_HALL,   32, 54,  0, 46),

    CVP("PIZZICATO",   CV_CAT_STRNG, CV_CON_PLUCK,  84, 18, 64, CV_VOW_NYLON,  52, 26, 16,
        62, 14, 38, 16, 80,  0, 28,  4, 20,  30,  0,  0, 0,  0, 66,
        CV_CHR_DIMEN,  20, 30, CV_REV_HALL,   30, 48,  0, 44),

    CVP("SOLINA 74",   CV_CAT_STRNG, CV_CON_OFF,     0, 20, 50, CV_VOW_STRINGS,76, 48, 22,
        74, 12, 20, 24, 42, 22, 36, 92, 44,  38,  8,  0, 0,  0, 84,
        CV_CHR_ENSEM,  66, 50, CV_REV_PLATE,  30, 50,  0, 48),

    CVP("SLOW ADAGIO", CV_CAT_STRNG, CV_CON_BOW,    44, 64, 42, CV_VOW_STRINGS,52, 62, 26,
        56, 10, 28, 18, 58, 44, 52, 92, 62,  36, 10,  0, 0,  0, 88,
        CV_CHR_CELESTE,46, 26, CV_REV_CATHDR, 42, 64,  8, 58),

    CVP("WARM VIOLA",  CV_CAT_STRNG, CV_CON_BOW,    62, 42, 52, CV_VOW_CELLO,  48, 38, 12,
        58, 14, 32, 22, 66, 18, 38, 90, 38,  46, 14,  0, 0,  0, 70,
        CV_CHR_DIMEN,  36, 32, CV_REV_STAGE,  30, 48,  0, 46),

    CVP("OCTAVE STRG", CV_CAT_STRNG, CV_CON_BOW,    52, 44, 60, CV_VOW_STRINGS,72, 58, 54,
        70, 12, 30, 20, 58, 20, 40, 92, 48,  40, 10,  0, 0,  0, 86,
        CV_CHR_ENSEM,  58, 44, CV_REV_HALL,   36, 58,  0, 50),

    /* ============ P32 - P39: GUITARS, HARP & PLUCKS ============ */
    CVP("NYLON GUITR", CV_CAT_GUIT,  CV_CON_PLUCK,  82, 22, 58, CV_VOW_NYLON,  54, 14, 12,
        66, 14, 42, 18, 82,  0, 52,  8, 28,  34,  4,  0, 0,  0, 52,
        CV_CHR_OFF,     0, 30, CV_REV_STAGE,  24, 42,  6, 46),

    CVP("12-STR FOLK", CV_CAT_GUIT,  CV_CON_PICK,   84, 24, 78, CV_VOW_NYLON,  72, 66,  8,
        80, 14, 46, 16, 78,  0, 56, 12, 32,  32,  4,  0, 0,  0, 74,
        CV_CHR_CELESTE,36, 32, CV_REV_HALL,   28, 48, 10, 52),

    CVP("JAZZ HOLLOW", CV_CAT_GUIT,  CV_CON_PLUCK,  68, 18, 36, CV_VOW_GRAND,  38, 10, 14,
        50, 14, 36, 30, 84,  0, 46, 14, 24,  36,  6,  0, 0,  0, 42,
        CV_CHR_STUDIO, 18, 30, CV_REV_ROOM,   20, 36,  0, 42),

    CVP("CLEAN STRAT", CV_CAT_GUIT,  CV_CON_PICK,   80, 20, 76, CV_VOW_NYLON,  68, 20,  6,
        76, 18, 48, 20, 82,  0, 50, 16, 28,  40,  4,  0, 0,  0, 68,
        CV_CHR_DIMEN,  44, 36, CV_REV_PLATE,  26, 44, 16, 54),

    CVP("CONCRT HARP", CV_CAT_GUIT,  CV_CON_PLUCK,  78, 28, 72, CV_VOW_NYLON,  66, 28,  8,
        78, 10, 34,  8, 76,  0, 68, 12, 46,  28,  0,  0, 0,  0, 76,
        CV_CHR_STUDIO, 22, 28, CV_REV_HALL,   36, 56,  8, 54),

    CVP("MANDOLIN",    CV_CAT_GUIT,  CV_CON_PICK,   88, 16, 84, CV_VOW_CLAV,   68, 52,  0,
        82, 16, 42, 16, 78,  0, 36,  6, 18,  48,  8,  0, 0,  0, 56,
        CV_CHR_STUDIO, 20, 40, CV_REV_STAGE,  22, 40,  0, 42),

    CVP("ACOUST BANJ", CV_CAT_GUIT,  CV_CON_PICK,   92, 14, 90, CV_VOW_NYLON,  82, 14,  0,
        84, 24, 52, 26, 84,  0, 30,  4, 14,  30,  0,  0, 0,  0, 42,
        CV_CHR_OFF,     0, 30, CV_REV_ROOM,   16, 30,  0, 38),

    CVP("UPRIGHT BSS", CV_CAT_GUIT,  CV_CON_WOOD,   82, 22, 42, CV_VOW_NYLON,  36,  8, 46,
        46, 14, 38, 24, 80,  0, 44, 12, 22,  32,  0,  0, 2,  8, 20,
        CV_CHR_OFF,     0, 24, CV_REV_ROOM,   14, 28,  0, 38),

    /* ============ P40 - P47: MALLETS & BELLS ============ */
    CVP("JAZZ VIBES",  CV_CAT_MALLT, CV_CON_MALLET, 76, 24, 58, CV_VOW_VIBES,  46, 16,  0,
        74, 10, 24, 10, 78,  0, 68, 16, 46,  52,  0, 54, 0,  0, 62,
        CV_CHR_STUDIO, 22, 32, CV_REV_STAGE,  28, 46,  0, 46),

    CVP("WARM MARIMB", CV_CAT_MALLT, CV_CON_WOOD,   84, 20, 52, CV_VOW_VIBES,  34, 10, 12,
        62, 12, 30, 16, 82,  0, 34,  4, 22,  30,  0,  0, 0,  0, 54,
        CV_CHR_OFF,     0, 28, CV_REV_ROOM,   20, 36,  0, 40),

    CVP("CELESTA",     CV_CAT_MALLT, CV_CON_CHIME,  78, 30, 76, CV_VOW_VIBES,  62, 24,  0,
        84, 10, 26,  6, 74,  0, 58, 12, 42,  28,  0,  0, 0,  0, 68,
        CV_CHR_CELESTE,30, 28, CV_REV_HALL,   34, 54,  8, 52),

    CVP("KALIMBA",     CV_CAT_MALLT, CV_CON_WOOD,   86, 18, 68, CV_VOW_NYLON,  48, 16,  0,
        72, 18, 36, 14, 80,  0, 42,  6, 26,  30,  0,  0, 0,  0, 64,
        CV_CHR_DIMEN,  32, 34, CV_REV_STAGE,  28, 48, 14, 50),

    CVP("STEEL PAN",   CV_CAT_MALLT, CV_CON_MALLET, 84, 22, 82, CV_VOW_CLAV,   62, 28,  0,
        78, 18, 44, 20, 80,  0, 44, 10, 24,  42,  6,  0, 0,  0, 60,
        CV_CHR_STUDIO, 28, 38, CV_REV_STAGE,  24, 42,  8, 46),

    CVP("GLOCKENSPL",  CV_CAT_MALLT, CV_CON_CHIME,  90, 36, 94, CV_VOW_VIBES,  84, 14,  0,
        92, 12, 20,  4, 72,  0, 64, 10, 46,  28,  0,  0, 0,  0, 62,
        CV_CHR_DIMEN,  20, 30, CV_REV_PLATE,  32, 52, 10, 50),

    CVP("BELL RHODES", CV_CAT_MALLT, CV_CON_CHIME,  74, 34, 78, CV_VOW_TINE,   58, 36, 12,
        74, 14, 38, 16, 76,  0, 66, 28, 46,  34,  4, 24, 0,  0, 76,
        CV_CHR_TRICHR, 42, 36, CV_REV_SHIMMR, 32, 54, 12, 56),

    CVP("TUBULAR CHM", CV_CAT_MALLT, CV_CON_CHIME,  88, 52, 82, CV_VOW_GRAND,  56, 38, 16,
        76, 14, 30, 14, 70,  0, 78, 16, 60,  24,  0,  0, 0,  0, 78,
        CV_CHR_CELESTE,28, 22, CV_REV_CATHDR, 44, 66,  0, 56),

    /* ============ P48 - P55: CHOIRS & STAGE PADS ============ */
    CVP("AAH CHOIR",   CV_CAT_CHOIR, CV_CON_TONGUE, 54, 34, 54, CV_VOW_CHOIR_A,64, 48, 14,
        68, 14, 24, 14, 56, 24, 40, 90, 48,  42, 12,  0, 0,  0, 82,
        CV_CHR_ENSEM,  48, 36, CV_REV_HALL,   38, 60,  0, 52),

    CVP("OOH VOICES",  CV_CAT_CHOIR, CV_CON_BREATH, 56, 44, 44, CV_VOW_CHOIR_O,36, 52, 16,
        56, 12, 20, 14, 52, 30, 44, 92, 54,  38, 14,  0, 0,  0, 86,
        CV_CHR_CELESTE,44, 28, CV_REV_CATHDR, 42, 64,  8, 56),

    CVP("GOSPEL HUM",  CV_CAT_CHOIR, CV_CON_OFF,     0, 24, 40, CV_VOW_CHOIR_O,28, 42, 24,
        48, 12, 18, 20, 50, 20, 38, 92, 44,  40, 12,  0, 0,  0, 76,
        CV_CHR_DIMEN,  42, 32, CV_REV_STAGE,  32, 50,  0, 48),

    CVP("SILK PAD",    CV_CAT_CHOIR, CV_CON_OFF,     0, 30, 48, CV_VOW_WARMPAD,54, 64, 24,
        58, 12, 26, 20, 50, 36, 48, 92, 58,  32,  8,  0, 0,  0, 88,
        CV_CHR_TRICHR, 52, 34, CV_REV_HALL,   40, 62, 10, 58),

    CVP("SHIMMER PAD", CV_CAT_CHOIR, CV_CON_CHIME,  48, 52, 72, CV_VOW_WARMPAD,62, 68, 20,
        66, 12, 24, 14, 54, 34, 52, 90, 62,  28,  8,  0, 0,  0, 90,
        CV_CHR_CELESTE,50, 24, CV_REV_SHIMMR, 44, 64, 14, 60),

    CVP("GLASS WARM",  CV_CAT_CHOIR, CV_CON_TINE,   62, 42, 74, CV_VOW_WARMPAD,58, 56, 18,
        64, 14, 30, 16, 62, 14, 46, 86, 54,  34,  8,  0, 0,  0, 84,
        CV_CHR_DIMEN,  46, 34, CV_REV_SHIMMR, 38, 58, 12, 56),

    CVP("PAN FLUTE",   CV_CAT_CHOIR, CV_CON_BREATH, 88, 42, 68, CV_VOW_FLUTE,  48, 22,  0,
        66, 14, 28, 14, 74,  8, 32, 86, 34,  48, 20,  0, 0,  8, 62,
        CV_CHR_STUDIO, 28, 32, CV_REV_HALL,   36, 56, 16, 56),

    CVP("ANALOG CHOR", CV_CAT_CHOIR, CV_CON_TONGUE, 46, 36, 58, CV_VOW_CHOIR_A,74, 56, 20,
        64, 16, 24, 28, 48, 26, 40, 92, 48,  40, 12,  0, 0,  0, 82,
        CV_CHR_ENSEM,  58, 46, CV_REV_PLATE,  34, 54,  0, 50),

    /* ============ P56 - P63: LIVE BASSES & LEADS ============ */
    CVP("FINGER BASS", CV_CAT_BASS,  CV_CON_WOOD,   72, 18, 48, CV_VOW_BASS,   44,  6, 42,
        50, 16, 44, 30, 82,  0, 44, 62, 16,  30,  0,  0, 2,  4, 16,
        CV_CHR_OFF,     0, 24, CV_REV_ROOM,   10, 24,  0, 36),

    CVP("SLAP FUNK",   CV_CAT_BASS,  CV_CON_SLAP,   90, 22, 86, CV_VOW_BASS,   74,  8, 36,
        72, 24, 64, 36, 90,  0, 36, 46, 14,  30,  0,  0, 2,  0, 22,
        CV_CHR_OFF,     0, 28, CV_REV_STUDIO, 14, 28,  0, 36),

    CVP("MOOG SUB",    CV_CAT_BASS,  CV_CON_ANALOG, 68, 20, 60, CV_VOW_BASS,   64, 22, 74,
        44, 28, 68, 46, 76,  0, 40, 72, 18,  34,  0,  0, 2, 14, 12,
        CV_CHR_OFF,     0, 24, CV_REV_OFF,     0, 28,  0, 36),

    CVP("FRETLESS",    CV_CAT_BASS,  CV_CON_PLUCK,  64, 24, 56, CV_VOW_BASS,   54, 14, 32,
        58, 24, 48, 24, 78,  4, 48, 74, 24,  46, 16,  0, 2, 22, 40,
        CV_CHR_STUDIO, 34, 34, CV_REV_STAGE,  18, 36,  0, 42),

    CVP("FUSION LEAD", CV_CAT_BASS,  CV_CON_BRASS,  72, 24, 74, CV_VOW_BRASS,  76, 36, 18,
        74, 24, 56, 42, 74,  2, 34, 88, 28,  52, 22,  0, 2, 24, 50,
        CV_CHR_TRICHR, 34, 36, CV_REV_PLATE,  26, 46, 18, 54),

    CVP("SQUARE LEAD", CV_CAT_BASS,  CV_CON_ANALOG, 62, 18, 64, CV_VOW_REED,   62, 24, 16,
        66, 20, 44, 32, 70,  2, 30, 88, 24,  50, 20,  0, 2, 20, 46,
        CV_CHR_VIBCH,  30, 42, CV_REV_STAGE,  24, 44, 20, 52),

    CVP("LUCKY LEAD",  CV_CAT_BASS,  CV_CON_ANALOG, 58, 26, 68, CV_VOW_WARMPAD,74, 64, 36,
        68, 22, 52, 40, 64,  4, 36, 90, 32,  46, 18,  0, 1, 28, 72,
        CV_CHR_DIMEN,  36, 36, CV_REV_HALL,   30, 50, 14, 54),

    CVP("INIT CV",     CV_CAT_BASS,  CV_CON_HAMMER, 60, 24, 55, CV_VOW_GRAND,  55, 16, 10,
        72, 12, 36, 16, 70,  0, 50, 65, 30,  40,  6,  0, 0,  0, 50,
        CV_CHR_STUDIO, 22, 34, CV_REV_STAGE,  22, 40,  0, 46)
};
