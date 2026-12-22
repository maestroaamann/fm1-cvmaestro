/* SPDX-License-Identifier: MPL-2.0 */
/* CVMaestro 64 Live-Stage Consonant-Vowel Factory Presets (P00 .. P63):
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
        CV_CHR_DIMEN,  22, 32, CV_REV_HALL,   36, 64,  0, 45),

    CVP("STAGE RHODS", CV_CAT_PIANO, CV_CON_TINE,   74, 28, 66, CV_VOW_TINE,   56, 18, 10,
        66, 16, 44, 28, 82,  0, 58, 28, 36,  42,  0, 38, 0,  0, 66,
        CV_CHR_STUDIO, 42, 38, CV_REV_STAGE,  34, 56, 12, 52),

    CVP("WURLI BARK",  CV_CAT_PIANO, CV_CON_HAMMER, 68, 22, 74, CV_VOW_TINE,   72, 14,  8,
        70, 22, 56, 62, 88,  0, 52, 22, 28,  58,  0, 52, 0,  0, 48,
        CV_CHR_VIBCH,  28, 48, CV_REV_ROOM,   26, 44,  0, 40),

    CVP("DYNO TINE80", CV_CAT_PIANO, CV_CON_CHIME,  72, 32, 82, CV_VOW_TINE,   68, 34, 10,
        78, 18, 52, 14, 76,  0, 64, 26, 42,  36,  4, 20, 0,  0, 74,
        CV_CHR_TRICHR, 58, 42, CV_REV_PLATE,  42, 66, 18, 56),

    CVP("FUNK CLAVI",  CV_CAT_PIANO, CV_CON_PICK,   86, 14, 84, CV_VOW_CLAV,   78,  6, 12,
        76, 36, 62, 44, 90,  0, 34, 10, 14,  30,  0,  0, 0,  0, 32,
        CV_CHR_OFF,     0, 30, CV_REV_ROOM,   18, 34,  0, 36),

    CVP("FELT BALLAD", CV_CAT_PIANO, CV_CON_HAMMER, 54, 34, 28, CV_VOW_GRAND,  32, 22, 18,
        46,  8, 28, 24, 72,  2, 68, 20, 46,  24,  0,  0, 0,  0, 64,
        CV_CHR_CELESTE,32, 24, CV_REV_HALL,   52, 76, 10, 58),

    CVP("HARPSICHORD", CV_CAT_PIANO, CV_CON_PICK,   90, 16, 92, CV_VOW_CLAV,   86, 18,  0,
        88, 14, 24, 10, 28,  0, 44, 16, 18,  26,  0,  0, 0,  0, 54,
        CV_CHR_OFF,     0, 30, CV_REV_STUDIO, 30, 50,  0, 42),

    CVP("TACK SALOON", CV_CAT_PIANO, CV_CON_PICK,   82, 20, 86, CV_VOW_GRAND,  76, 68, 10,
        82, 18, 46, 36, 74,  0, 48, 14, 22,  30,  0,  0, 0,  0, 52,
        CV_CHR_STUDIO, 26, 44, CV_REV_STAGE,  28, 48,  0, 40),

    /* ============ P08 - P15: ORGANS & KEYBOARDS ============ */
    CVP("JAZZ B3 888", CV_CAT_ORGAN, CV_CON_KEYCLK, 76, 12, 68, CV_VOW_B3,     44, 12, 28,
        66, 12, 14, 48, 18,  0, 18, 96, 10,  36,  0,  0, 0,  0, 50,
        CV_CHR_ROTARY, 66, 22, CV_REV_ROOM,   28, 46,  0, 40),

    CVP("GOSPEL FULL", CV_CAT_ORGAN, CV_CON_KEYCLK, 82, 14, 78, CV_VOW_B3,     88, 18, 44,
        84, 16, 16, 68, 22,  0, 16, 98, 12,  48,  0,  0, 0,  0, 62,
        CV_CHR_ROTARY, 82, 82, CV_REV_HALL,   40, 66,  0, 44),

    CVP("PERC ORGAN",  CV_CAT_ORGAN, CV_CON_KEYCLK, 94, 24, 86, CV_VOW_B3,     58, 10, 24,
        74, 14, 20, 42, 28,  0, 22, 94, 10,  40,  0,  0, 0,  0, 48,
        CV_CHR_ROTARY, 58, 36, CV_REV_STAGE,  32, 52,  0, 40),

    CVP("VOX CONTIN",  CV_CAT_ORGAN, CV_CON_KEYCLK, 64, 10, 82, CV_VOW_COMBO,  72, 16, 10,
        80, 22, 14, 38, 14,  0, 14, 96,  8,  52, 14,  0, 0,  0, 46,
        CV_CHR_STUDIO, 36, 46, CV_REV_ROOM,   26, 44,  0, 40),

    CVP("FARFISA POP", CV_CAT_ORGAN, CV_CON_PICK,   58, 12, 88, CV_VOW_COMBO,  86, 22,  0,
        86, 26, 16, 32, 16,  0, 12, 96,  8,  56, 18,  0, 0,  0, 50,
        CV_CHR_VIBCH,  48, 54, CV_REV_PLATE,  34, 54, 12, 46),

    CVP("PIPE CATHDR", CV_CAT_ORGAN, CV_CON_BREATH, 52, 34, 48, CV_VOW_B3,     76, 32, 62,
        76, 10, 12, 22, 12,  4, 22, 98, 30,  20,  0,  0, 0,  0, 72,
        CV_CHR_ENSEM,  38, 28, CV_REV_CATHDR, 64, 84,  0, 50),

    CVP("PARIS MUSET", CV_CAT_ORGAN, CV_CON_REED,   58, 24, 72, CV_VOW_REED,   76, 78, 12,
        78, 20, 22, 26, 46,  4, 24, 94, 16,  44, 10,  0, 0,  0, 58,
        CV_CHR_CELESTE,46, 38, CV_REV_STAGE,  34, 54,  0, 42),

    CVP("HARMONIUM",   CV_CAT_ORGAN, CV_CON_BREATH, 46, 38, 40, CV_VOW_REED,   46, 34, 26,
        56, 18, 22, 36, 52, 10, 28, 92, 24,  28,  6,  0, 0,  0, 52,
        CV_CHR_DIMEN,  30, 26, CV_REV_ROOM,   32, 50,  0, 40),

    /* ============ P16 - P23: BRASS & REEDS ============ */
    CVP("LIVE HORNS",  CV_CAT_BRASS, CV_CON_BRASS,  82, 26, 76, CV_VOW_BRASS,  72, 42, 18,
        70, 20, 56, 34, 78,  4, 34, 84, 20,  42,  8,  0, 0,  0, 68,
        CV_CHR_STUDIO, 30, 34, CV_REV_STAGE,  34, 56,  0, 44),

    CVP("SOLO TRUMPT", CV_CAT_BRASS, CV_CON_BRASS,  86, 22, 84, CV_VOW_BRASS,  82, 10,  0,
        78, 26, 52, 32, 82,  4, 28, 86, 18,  52, 22,  0, 2, 12, 30,
        CV_CHR_OFF,     0, 32, CV_REV_PLATE,  36, 58, 10, 48),

    CVP("FLUGELHORN",  CV_CAT_BRASS, CV_CON_BREATH, 64, 30, 46, CV_VOW_BRASS,  38, 14, 12,
        50, 14, 38, 28, 76,  8, 34, 84, 26,  44, 18,  0, 2, 14, 34,
        CV_CHR_DIMEN,  22, 26, CV_REV_HALL,   44, 68, 12, 54),

    CVP("ALTO SAX",    CV_CAT_BRASS, CV_CON_REED,   76, 26, 72, CV_VOW_REED,   68, 12,  8,
        68, 26, 46, 42, 82,  6, 30, 86, 20,  50, 24,  0, 2, 16, 32,
        CV_CHR_OFF,     0, 30, CV_REV_PLATE,  38, 60, 14, 50),

    CVP("FRENCH HORN", CV_CAT_BRASS, CV_CON_BRASS,  66, 34, 48, CV_VOW_CELLO,  44, 24, 24,
        52, 16, 40, 26, 72, 10, 36, 86, 30,  34, 10,  0, 0,  0, 60,
        CV_CHR_DIMEN,  26, 24, CV_REV_HALL,   54, 76,  0, 48),

    CVP("TOTO BRASS",  CV_CAT_BRASS, CV_CON_ANALOG, 78, 28, 78, CV_VOW_BRASS,  84, 58, 28,
        74, 24, 62, 42, 74,  6, 38, 82, 32,  38, 10,  0, 0,  0, 78,
        CV_CHR_TRICHR, 54, 40, CV_REV_PLATE,  44, 68, 16, 52),

    CVP("CLARINET",    CV_CAT_BRASS, CV_CON_REED,   66, 22, 54, CV_VOW_REED,   34,  8,  0,
        58, 20, 32, 18, 76,  6, 26, 88, 18,  46, 16,  0, 2, 10, 34,
        CV_CHR_OFF,     0, 28, CV_REV_STUDIO, 34, 52,  0, 44),

    CVP("CONCRT FLUT", CV_CAT_BRASS, CV_CON_BREATH, 82, 36, 66, CV_VOW_FLUTE,  56, 10,  0,
        72, 12, 28, 10, 78, 10, 28, 88, 24,  52, 24,  0, 0,  8, 44,
        CV_CHR_STUDIO, 22, 30, CV_REV_HALL,   46, 70, 14, 54),

    /* ============ P24 - P31: STRINGS & CHAMBER ============ */
    CVP("ORCH STRNGS", CV_CAT_STRNG, CV_CON_BOW,    58, 46, 56, CV_VOW_STRINGS,66, 54, 18,
        68, 12, 32, 18, 62, 24, 42, 92, 48,  44, 12,  0, 0,  0, 82,
        CV_CHR_ENSEM,  66, 42, CV_REV_HALL,   52, 78,  0, 50),

    CVP("CHAMBER QRT", CV_CAT_STRNG, CV_CON_BOW,    68, 38, 62, CV_VOW_CELLO,  58, 36, 14,
        64, 16, 36, 22, 68, 16, 38, 88, 34,  48, 16,  0, 0,  0, 68,
        CV_CHR_DIMEN,  38, 30, CV_REV_STUDIO, 42, 60,  0, 46),

    CVP("SOLO CELLO",  CV_CAT_STRNG, CV_CON_BOW,    74, 40, 58, CV_VOW_CELLO,  64, 14, 22,
        60, 20, 40, 30, 76, 14, 36, 90, 30,  50, 26,  0, 2, 14, 34,
        CV_CHR_OFF,     0, 28, CV_REV_HALL,   46, 70,  0, 46),

    CVP("PIZZICATO",   CV_CAT_STRNG, CV_CON_PLUCK,  84, 18, 64, CV_VOW_NYLON,  52, 26, 16,
        62, 14, 38, 16, 80,  0, 28,  4, 20,  30,  0,  0, 0,  0, 66,
        CV_CHR_DIMEN,  24, 30, CV_REV_HALL,   42, 64,  0, 44),

    CVP("SOLINA 74",   CV_CAT_STRNG, CV_CON_OFF,     0, 20, 50, CV_VOW_STRINGS,76, 48, 22,
        74, 14, 20, 28, 42, 22, 36, 94, 46,  38,  8,  0, 0,  0, 84,
        CV_CHR_ENSEM,  88, 52, CV_REV_PLATE,  44, 68,  0, 48),

    CVP("SLOW ADAGIO", CV_CAT_STRNG, CV_CON_BOW,    44, 64, 42, CV_VOW_STRINGS,52, 62, 26,
        56, 10, 28, 20, 58, 44, 52, 94, 66,  36, 10,  0, 0,  0, 88,
        CV_CHR_CELESTE,58, 26, CV_REV_CATHDR, 62, 86, 12, 60),

    CVP("WARM VIOLA",  CV_CAT_STRNG, CV_CON_BOW,    62, 42, 52, CV_VOW_CELLO,  48, 38, 12,
        58, 14, 32, 24, 66, 18, 38, 90, 38,  46, 14,  0, 0,  0, 70,
        CV_CHR_DIMEN,  44, 32, CV_REV_STAGE,  42, 62,  0, 46),

    CVP("OCTAVE STRG", CV_CAT_STRNG, CV_CON_BOW,    52, 44, 60, CV_VOW_STRINGS,72, 58, 54,
        70, 12, 30, 22, 58, 20, 40, 94, 50,  40, 10,  0, 0,  0, 86,
        CV_CHR_ENSEM,  74, 46, CV_REV_HALL,   52, 78,  0, 50),

    /* ============ P32 - P39: GUITARS, HARP & PLUCKS ============ */
    CVP("NYLON GUITR", CV_CAT_GUIT,  CV_CON_PLUCK,  82, 22, 58, CV_VOW_NYLON,  54, 14, 12,
        66, 14, 42, 18, 82,  0, 52,  8, 28,  34,  4,  0, 0,  0, 52,
        CV_CHR_OFF,     0, 30, CV_REV_STAGE,  34, 54,  8, 48),

    CVP("12-STR FOLK", CV_CAT_GUIT,  CV_CON_PICK,   84, 24, 78, CV_VOW_NYLON,  72, 66,  8,
        80, 14, 46, 16, 78,  0, 56, 12, 32,  32,  4,  0, 0,  0, 74,
        CV_CHR_CELESTE,46, 32, CV_REV_HALL,   40, 64, 14, 54),

    CVP("JAZZ HOLLOW", CV_CAT_GUIT,  CV_CON_PLUCK,  68, 18, 36, CV_VOW_GRAND,  38, 10, 14,
        50, 16, 36, 34, 84,  0, 46, 14, 24,  36,  6,  0, 0,  0, 42,
        CV_CHR_STUDIO, 22, 30, CV_REV_ROOM,   28, 46,  0, 42),

    CVP("CLEAN STRAT", CV_CAT_GUIT,  CV_CON_PICK,   80, 20, 76, CV_VOW_NYLON,  68, 20,  6,
        76, 22, 48, 22, 82,  0, 50, 16, 28,  40,  4,  0, 0,  0, 68,
        CV_CHR_DIMEN,  56, 38, CV_REV_PLATE,  38, 58, 24, 56),

    CVP("CONCRT HARP", CV_CAT_GUIT,  CV_CON_PLUCK,  78, 28, 72, CV_VOW_NYLON,  66, 28,  8,
        78, 10, 34,  8, 76,  0, 68, 12, 48,  28,  0,  0, 0,  0, 76,
        CV_CHR_STUDIO, 28, 28, CV_REV_HALL,   52, 76, 12, 58),

    CVP("MANDOLIN",    CV_CAT_GUIT,  CV_CON_PICK,   88, 16, 84, CV_VOW_CLAV,   68, 52,  0,
        82, 18, 42, 16, 78,  0, 36,  6, 18,  48,  8,  0, 0,  0, 56,
        CV_CHR_STUDIO, 24, 42, CV_REV_STAGE,  32, 50,  0, 42),

    CVP("ACOUST BANJ", CV_CAT_GUIT,  CV_CON_PICK,   92, 14, 90, CV_VOW_NYLON,  82, 14,  0,
        84, 28, 52, 28, 84,  0, 30,  4, 14,  30,  0,  0, 0,  0, 42,
        CV_CHR_OFF,     0, 30, CV_REV_ROOM,   22, 38,  0, 38),

    CVP("UPRIGHT BSS", CV_CAT_GUIT,  CV_CON_WOOD,   82, 22, 42, CV_VOW_NYLON,  36,  8, 46,
        46, 16, 38, 26, 80,  0, 44, 12, 22,  32,  0,  0, 2,  8, 20,
        CV_CHR_OFF,     0, 24, CV_REV_ROOM,   20, 36,  0, 38),

    /* ============ P40 - P47: MALLETS & BELLS ============ */
    CVP("JAZZ VIBES",  CV_CAT_MALLT, CV_CON_MALLET, 76, 24, 58, CV_VOW_VIBES,  46, 16,  0,
        74, 10, 24, 10, 78,  0, 68, 16, 46,  52,  0, 58, 0,  0, 62,
        CV_CHR_STUDIO, 26, 32, CV_REV_STAGE,  38, 60,  0, 46),

    CVP("WARM MARIMB", CV_CAT_MALLT, CV_CON_WOOD,   84, 20, 52, CV_VOW_VIBES,  34, 10, 12,
        62, 12, 30, 16, 82,  0, 34,  4, 22,  30,  0,  0, 0,  0, 54,
        CV_CHR_OFF,     0, 28, CV_REV_ROOM,   28, 44,  0, 40),

    CVP("CELESTA",     CV_CAT_MALLT, CV_CON_CHIME,  78, 30, 76, CV_VOW_VIBES,  62, 24,  0,
        84, 10, 26,  6, 74,  0, 58, 12, 42,  28,  0,  0, 0,  0, 68,
        CV_CHR_CELESTE,38, 28, CV_REV_HALL,   48, 72, 12, 54),

    CVP("KALIMBA",     CV_CAT_MALLT, CV_CON_WOOD,   86, 18, 68, CV_VOW_NYLON,  48, 16,  0,
        72, 20, 36, 14, 80,  0, 42,  6, 26,  30,  0,  0, 0,  0, 64,
        CV_CHR_DIMEN,  42, 34, CV_REV_STAGE,  40, 62, 22, 52),

    CVP("STEEL PAN",   CV_CAT_MALLT, CV_CON_MALLET, 84, 22, 82, CV_VOW_CLAV,   62, 28,  0,
        78, 22, 44, 22, 80,  0, 44, 10, 24,  42,  6,  0, 0,  0, 60,
        CV_CHR_STUDIO, 36, 40, CV_REV_STAGE,  34, 54, 10, 46),

    CVP("GLOCKENSPL",  CV_CAT_MALLT, CV_CON_CHIME,  90, 36, 94, CV_VOW_VIBES,  84, 14,  0,
        92, 12, 20,  4, 72,  0, 64, 10, 46,  28,  0,  0, 0,  0, 62,
        CV_CHR_DIMEN,  24, 30, CV_REV_PLATE,  46, 68, 14, 50),

    CVP("BELL RHODES", CV_CAT_MALLT, CV_CON_CHIME,  74, 34, 78, CV_VOW_TINE,   58, 36, 12,
        74, 14, 38, 16, 76,  0, 66, 28, 48,  34,  4, 26, 0,  0, 76,
        CV_CHR_TRICHR, 54, 36, CV_REV_SHIMMR, 46, 72, 18, 58),

    CVP("TUBULAR CHM", CV_CAT_MALLT, CV_CON_CHIME,  88, 52, 82, CV_VOW_GRAND,  56, 38, 16,
        76, 16, 30, 14, 70,  0, 78, 16, 64,  24,  0,  0, 0,  0, 78,
        CV_CHR_CELESTE,34, 22, CV_REV_CATHDR, 64, 86,  0, 56),

    /* ============ P48 - P55: CHOIRS & STAGE PADS ============ */
    CVP("AAH CHOIR",   CV_CAT_CHOIR, CV_CON_TONGUE, 54, 34, 54, CV_VOW_CHOIR_A,64, 48, 14,
        68, 16, 24, 16, 56, 24, 40, 92, 52,  42, 12,  0, 0,  0, 82,
        CV_CHR_ENSEM,  62, 38, CV_REV_HALL,   56, 80,  0, 52),

    CVP("OOH VOICES",  CV_CAT_CHOIR, CV_CON_BREATH, 56, 44, 44, CV_VOW_CHOIR_O,36, 52, 16,
        56, 14, 20, 14, 52, 30, 44, 94, 58,  38, 14,  0, 0,  0, 86,
        CV_CHR_CELESTE,56, 28, CV_REV_CATHDR, 62, 84, 12, 58),

    CVP("GOSPEL HUM",  CV_CAT_CHOIR, CV_CON_OFF,     0, 24, 40, CV_VOW_CHOIR_O,28, 42, 24,
        48, 14, 18, 22, 50, 20, 38, 94, 46,  40, 12,  0, 0,  0, 76,
        CV_CHR_DIMEN,  54, 32, CV_REV_STAGE,  46, 66,  0, 48),

    CVP("SILK PAD",    CV_CAT_CHOIR, CV_CON_OFF,     0, 30, 48, CV_VOW_WARMPAD,54, 64, 24,
        58, 14, 26, 24, 50, 36, 48, 94, 62,  32,  8,  0, 0,  0, 88,
        CV_CHR_TRICHR, 68, 34, CV_REV_HALL,   58, 82, 16, 60),

    CVP("SHIMMER PAD", CV_CAT_CHOIR, CV_CON_CHIME,  48, 52, 72, CV_VOW_WARMPAD,62, 68, 20,
        66, 12, 24, 14, 54, 34, 52, 92, 68,  28,  8,  0, 0,  0, 90,
        CV_CHR_CELESTE,64, 24, CV_REV_SHIMMR, 66, 86, 22, 64),

    CVP("GLASS WARM",  CV_CAT_CHOIR, CV_CON_TINE,   62, 42, 74, CV_VOW_WARMPAD,58, 56, 18,
        64, 16, 30, 18, 62, 14, 46, 88, 58,  34,  8,  0, 0,  0, 84,
        CV_CHR_DIMEN,  58, 34, CV_REV_SHIMMR, 54, 78, 20, 58),

    CVP("PAN FLUTE",   CV_CAT_CHOIR, CV_CON_BREATH, 88, 42, 68, CV_VOW_FLUTE,  48, 22,  0,
        66, 14, 28, 16, 74,  8, 32, 86, 34,  48, 20,  0, 0,  8, 62,
        CV_CHR_STUDIO, 36, 32, CV_REV_HALL,   54, 76, 24, 58),

    CVP("ANALOG CHOR", CV_CAT_CHOIR, CV_CON_TONGUE, 46, 36, 58, CV_VOW_CHOIR_A,74, 56, 20,
        64, 20, 24, 32, 48, 26, 40, 94, 50,  40, 12,  0, 0,  0, 82,
        CV_CHR_ENSEM,  78, 48, CV_REV_PLATE,  50, 74,  0, 50),

    /* ============ P56 - P63: LIVE BASSES & LEADS ============ */
    CVP("FINGER BASS", CV_CAT_BASS,  CV_CON_WOOD,   72, 18, 48, CV_VOW_BASS,   44,  6, 42,
        50, 18, 44, 34, 82,  0, 44, 62, 16,  30,  0,  0, 2,  4, 16,
        CV_CHR_OFF,     0, 24, CV_REV_ROOM,   14, 30,  0, 36),

    CVP("SLAP FUNK",   CV_CAT_BASS,  CV_CON_SLAP,   90, 22, 86, CV_VOW_BASS,   74,  8, 36,
        72, 28, 64, 42, 90,  0, 36, 46, 14,  30,  0,  0, 2,  0, 22,
        CV_CHR_OFF,     0, 28, CV_REV_STUDIO, 18, 34,  0, 36),

    CVP("MOOG SUB",    CV_CAT_BASS,  CV_CON_ANALOG, 68, 20, 60, CV_VOW_BASS,   64, 22, 74,
        44, 34, 68, 52, 76,  0, 40, 72, 18,  34,  0,  0, 2, 14, 12,
        CV_CHR_OFF,     0, 24, CV_REV_OFF,     0, 30,  0, 36),

    CVP("FRETLESS",    CV_CAT_BASS,  CV_CON_PLUCK,  64, 24, 56, CV_VOW_BASS,   54, 14, 32,
        58, 28, 48, 28, 78,  4, 48, 74, 24,  46, 16,  0, 2, 22, 40,
        CV_CHR_STUDIO, 44, 34, CV_REV_STAGE,  26, 46,  0, 42),

    CVP("FUSION LEAD", CV_CAT_BASS,  CV_CON_BRASS,  72, 24, 74, CV_VOW_BRASS,  76, 36, 18,
        74, 28, 56, 48, 74,  2, 34, 88, 28,  52, 22,  0, 2, 24, 50,
        CV_CHR_TRICHR, 42, 38, CV_REV_PLATE,  38, 60, 26, 56),

    CVP("SQUARE LEAD", CV_CAT_BASS,  CV_CON_ANALOG, 62, 18, 64, CV_VOW_REED,   62, 24, 16,
        66, 24, 44, 36, 70,  2, 30, 88, 24,  50, 20,  0, 2, 20, 46,
        CV_CHR_VIBCH,  38, 44, CV_REV_STAGE,  34, 54, 28, 54),

    CVP("LUCKY LEAD",  CV_CAT_BASS,  CV_CON_ANALOG, 58, 26, 68, CV_VOW_WARMPAD,74, 64, 36,
        68, 26, 52, 46, 64,  4, 36, 92, 34,  46, 18,  0, 1, 28, 72,
        CV_CHR_DIMEN,  44, 36, CV_REV_HALL,   42, 66, 20, 56),

    CVP("INIT CV",     CV_CAT_BASS,  CV_CON_HAMMER, 60, 24, 55, CV_VOW_GRAND,  55, 16, 10,
        72, 12, 36, 16, 70,  0, 50, 65, 30,  40,  6,  0, 0,  0, 50,
        CV_CHR_STUDIO, 28, 34, CV_REV_STAGE,  30, 52,  0, 46)
};
