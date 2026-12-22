# CVMaestro — Consonant-Vowel Live Performance Synthesizer for M-VAVE FM-1

![CVMaestro Home Screen](docs/img/screen-home.png)

**CVMaestro** is an expressive 6-voice **Consonant-Vowel (CV)** synthesizer for the **M-VAVE FM-1**, combining sculpted **initial attack transients (Consonants)** with rich, harmonically **stable sustaining bodies (Vowels)** — built specifically for live stage performance with instant front-panel access to **16 Consonants**, **16 Vowels**, **8 Chorus/Rotary algorithms**, **8 Reverb spaces**, and **64 gig-ready live presets** (`P00`–`P63`) plus **64 saveable user slots** (`U00`–`U63`).

## Highlights

- **Consonant-Vowel (CV) Synthesis Architecture**:
  - **16 Initial Consonants (Attack Transients)**: `OFF`, `HAMMER`, `TINE`, `KEYCLK`, `PLUCK`, `PICK`, `MALLET`, `CHIME`, `BREATH`, `REED`, `BRASS`, `BOW`, `SLAP`, `TONGUE`, `WOOD`, `ANALOG` — with adjustable Level, Decay (`8–328 ms`), and Tone/Brightness.
  - **16 Stable Vowels (Sustaining Bodies)**: `GRAND`, `TINE EP`, `B3 ORG`, `COMBO`, `BRASS`, `REED`, `STRINGS`, `CELLO`, `NYLON`, `CLAV`, `VIBES`, `CHOIR A`, `CHOIR O`, `FLUTE`, `WARM PD`, `BASS` — with Tone, Dual-Voice Detune, Sub-Octave, Warm 2-Pole Tone Filter, and Tube/Tape Warmth.
- **8 Chorus / Modulation Algorithms**:
  - `OFF` · `STUDIO` (warm 2-voice stereo) · `DIMEN-D` (wide spatial stereo without wobble) · `ENSEMBL` (lush 3-phase string machine BBD) · `TRI-CHR` (deep 80s rack tri-stereo chorus) · `CELESTE` (shimmering slow detune) · `ROTARY` (warm Leslie stereo rotary speaker swirl) · `VIB-CHR` (expressive dual-rate vibrato + chorus).
- **8 Reverb Space Algorithms + Stereo Ping-Pong Delay**:
  - `OFF` · `ROOM` (intimate wooden room) · `STUDIO` (clean studio chamber) · `PLATE` (classic bright EMT-140 gold-foil plate) · `STAGE` (warm live club/stage space) · `HALL` (lush symphonic concert hall) · `CATHDRL` (majestic stone cathedral) · `SHIMMER` (ethereal octave-up angelic shimmer halo).
- **128 Total Presets (64 Live Factory + 64 Saveable User Slots)**:
  - Organized into **8 instant-jump Live Categories** (`ALGO` knob jumps straight between categories on stage!):
    - `P00–P07` **PIANO & EP**: `CONCRT GRND`, `STAGE RHODS`, `WURLI BARK`, `DYNO TINE80`, `FUNK CLAVI`, `FELT BALLAD`, `HARPSICHORD`, `TACK SALOON`
    - `P08–P15` **ORGAN & KEY**: `JAZZ B3 888`, `GOSPEL FULL`, `PERC ORGAN`, `VOX CONTIN`, `FARFISA POP`, `PIPE CATHDR`, `PARIS MUSET`, `HARMONIUM`
    - `P16–P23` **BRASS & REED**: `LIVE HORNS`, `SOLO TRUMPT`, `FLUGELHORN`, `ALTO SAX`, `FRENCH HORN`, `TOTO BRASS`, `CLARINET`, `CONCRT FLUT`
    - `P24–P31` **STRINGS**: `ORCH STRNGS`, `CHAMBER QRT`, `SOLO CELLO`, `PIZZICATO`, `SOLINA 74`, `SLOW ADAGIO`, `WARM VIOLA`, `OCTAVE STRG`
    - `P32–P39` **GUIT & PLK**: `NYLON GUITR`, `12-STR FOLK`, `JAZZ HOLLOW`, `CLEAN STRAT`, `CONCRT HARP`, `MANDOLIN`, `ACOUST BANJ`, `UPRIGHT BSS`
    - `P40–P47` **MALLET & BL**: `JAZZ VIBES`, `WARM MARIMB`, `CELESTA`, `KALIMBA`, `STEEL PAN`, `GLOCKENSPL`, `BELL RHODES`, `TUBULAR CHM`
    - `P48–P55` **CHOIR & PAD**: `AAH CHOIR`, `OOH VOICES`, `GOSPEL HUM`, `SILK PAD`, `SHIMMER PAD`, `GLASS WARM`, `PAN FLUTE`, `ANALOG CHOR`
    - `P56–P63` **BASS & LEAD**: `FINGER BASS`, `SLAP FUNK`, `MOOG SUB`, `FRETLESS`, `FUSION LEAD`, `SQUARE LEAD`, `LUCKY LEAD`, `INIT CV`

## Screens & Live Controls

| Home (CV Fusion Stage) | Consonant Edit | 8-Mode Chorus | 8-Mode Reverb |
| :---: | :---: | :---: | :---: |
| ![Home](docs/img/screen-home.png) | ![Consonant](docs/img/screen-con.png) | ![Chorus](docs/img/screen-chr.png) | ![Reverb](docs/img/screen-rev.png) |

| Control | Function |
| :--- | :--- |
| **`HOME` Knobs 1–4** | Instant 1-turn access: **`1 CON`** (16 Consonants), **`2 VOW`** (16 Vowels), **`3 CHR`** (8 Choruses), **`4 REV`** (8 Reverbs) |
| **`PRESET` knob** | Browse all **128 patches** (`P00–P63` + `U00–U63`) |
| **`ALGO` knob** | Instant **Live Category Jump** (`PIANO` → `ORGAN` → `BRASS` → `STRNG` → `GUIT` → `MALLT` → `CHOIR` → `BASS`) |
| **`EDIT`** | Toggle **`CONSONNT`** (`TYPE`, `LVL`, `DEC`, `TONE`) ↔ **`VOWEL`** (`TYPE`, `TONE`, `DETUNE`, `SUB OCT`) |
| **`SEL`** | Toggle **`FILTER`** (`CUTOFF`, `RESO`, `FLT ENV`, `WARMTH`) ↔ **`PLAY`** (`VEL SENS`, `VOICE`, `GLIDE`, `SPREAD`) |
| **`ENV`** | **`AMP ENV`** (`AMP ATK`, `AMP DEC`, `AMP SUS`, `AMP REL`) |
| **`FX`** | Toggle **`CHORUS`** (`TYPE`, `MIX`, `RATE`, `DLY MIX`) ↔ **`REVERB`** (`TYPE`, `MIX`, `SIZE`, `DLY TIME`) |
| **`LFO` / `GLO`** | Modulation (`VIB RATE`, `VIB DPTH`, `TREMOLO`, `WARMTH`) and Global (`MIDI CH`, `VEL CRV`, `BEND RNG`, `PRESSURE`) |
| **`SEQ`** | Instant flip between **Factory (`P00–P63`)** and **User (`U00–U63`)** banks |
| **`ARP`** | Instant **A/B Compare** (`ORIG` vs `EDIT`) |
| **`PLAY`** | Play / stop built-in live groove demo |
| **`SAVE`** | Save custom patches into any of the **64 user slots (`U00–U63`)** |
| **`REC` (hold 1s)** | Toggle Bluetooth MIDI ON/OFF (short tap mutes all voices) |

### MIDI CC Map
- **CC 1**: Mod Wheel (Vibrato) · **CC 64**: Sustain · **CC 70**: Consonant Type (`0–15`) · **CC 71**: Vowel Type (`0–15`) · **CC 72**: Amp Release · **CC 73**: Consonant Level · **CC 74**: Filter Cutoff · **CC 91**: Reverb Mix · **CC 93**: Chorus Mix · **Program Change (`0–127`)**: Direct access to all 64 Factory (`0–63`) + 64 User (`64–127`) slots!

## Installation

1. **Back up your FM-1 first** using **M-Flasher** (full 2 MB flash backup).
2. Download the verified `.fwsc` package from [Releases](https://github.com/maestroaamann/fm1-cvmaestro/releases/latest) (or `firmware/` in this repo):
   - **`cvmaestro-1.0.1.fwsc`** — Full build with Bluetooth MIDI + USB-MIDI + USB Audio (**recommended**)
   - **`cvmaestro-usb-1.0.1.fwsc`** — USB-only build (no BLE stack)
3. Flash via **M-Flasher** (hold **`REC`** while powering on if you ever need recovery mode).

## Building from Source

Built on [fm1-base](https://github.com/charlesvestal/fm1-base) (JieLi AC791N / `pi32v2`):

```bash
python3 ../fm1-base/tools/build.py --host .
./build/host/cvmaestro_host tests/verify.txt build/host

python3 ../fm1-base/tools/build.py --release 1.0.0 .
python3 ../fm1-base/tools/build.py --release 1.0.0 --no-ble .
```

## License

MPL-2.0
