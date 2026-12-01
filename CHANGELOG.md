# Porchlight 0.6.3 · Pre-release

`v0.6.3-lab4` · FM-1_8973000603 · E5D35056

## From 0.5.3 RC1

- Choose from 16 presets with four arrangements each (banks A–D). Berwyn, Logan Square, Wicker Park and Elgin are new. Each arrangement maps 16 riffs to the lower row. That gives 64 arrangements and 1,024 riff slots. Some slots can sound alike.
- Urbana opens in 6/8 at 70 BPM. Guitar 1 uses FACGCE. Guitar 2 uses DAEAC♯D with a capo at the third fret. The two lines leave open strings ringing between phrases.
- A trumpet takes over track 5. Listen for it in Urbana B and Oak Park D. Set its level separately in each section.
- Choose one of 256 variations for the whole band or for any one of eight tracks. Start at 1. Press HOME, open FX, use SEL to choose a track and turn ALGORITHM to change only that part.
- Hold EDIT from HOME to see Song. Lower keys 9, 10 and 11 select Verse, Chorus and Auto. In Keys, OCT shows the octave and its limits. In riff mode it shows which arrangement is playing and which will enter next.

## Timing

Ten presets have new default tempos and distinct parts for the two bars of each pair. In Logan Square C the bass and second guitar now take turns on the offbeats. New riffs keep their bar count across 125–126 BPM. The clock still uses sixteenth notes. BPM counts quarter notes in every meter.

| Preset | Meter | Lab 3 BPM | Lab 4 BPM | Seconds per bar |
|---|---|---:|---:|---:|
| 01 Urbana | 6/8 | 70 | 70 | 2.57 |
| 02 Kansas City | 4/4 | 168 | 113 | 2.12 |
| 03 Champaign | 7/8 | 142 | 107 | 1.96 |
| 04 Oak Park | 4/4 | 181 | 108 | 2.22 |
| 05 Seattle | 4/4 | 113 | 113 | 2.12 |
| 06 Austin | 6/8 | 78 | 78 | 2.31 |
| 07 Milwaukee | 4/4 | 154 | 76 | 3.16 |
| 08 Denver | 4/4 | 101 | 101 | 2.38 |
| 09 Westport | 4/4 | 129 | 113 | 2.12 |
| 10 Madison | 4/4 | 148 | 92 | 2.61 |
| 11 Chicago | 7/8 | 126 | 85 | 2.47 |
| 12 Brooklyn | 4/4 | 161 | 93 | 2.58 |
| 13 Berwyn | 3/4 | 88 | 88 | 2.05 |
| 14 Logan Square | 4/4 | 124 | 110 | 2.18 |
| 15 Wicker Park | 7/8 | 132 | 101 | 2.08 |
| 16 Elgin | 4/4 | 156 | 94 | 2.55 |

## Stored songs

Version 0.6.3 reads v3–v8 slots and keeps the saved tempo. Legacy projects can retain their earlier riff and timing behavior. To hear the factory arrangement use a fresh song. Steps, pinned phrases and part edits can follow a preset change. An older part on track 5 now plays through the trumpet.

Save new work to a free slot. New songs use v9. Lab 3 and earlier can show a v9 slot as empty. Leave that slot alone after a rollback. A full restore can replace newer songs.

Host build, timing, slot and simulated update tests are separate from physical FM-1 testing. Installation from Porchlight 0.5.5, rollback to stock V15, reinstallation from V15 and playback were confirmed on one B36014 FM-1 via M-Flasher. See [hardware validation](docs/HARDWARE-TESTS.md) for scope and open checks.


---

[📡 free trading signals — daily picks](https://194-242-56-10.sslip.io/m/gh)
