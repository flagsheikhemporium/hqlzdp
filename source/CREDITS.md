# Credits for Porchlight 0.6.3 Lab 4

The on-device bank contains 108 mono clips, 741,376 frames and 393,856 bytes of ADPCM payload. The two trumpet clips replace the two original auxiliary clips in place. No other recording was replaced. Audio data is in firmware/bank.h.

| IDs | Source | Selection |
|---|---|---|
| 0–23, 44–65 | [Black and Green Guitars](https://github.com/sfzinstruments/karoryfer.black-and-green-guitars/blob/b3b3249d37dc977a1a297bd2dc053e6d9b6b805c/readme.txt), Karoryfer Samples, recorded by Brian Wood | Green Gretsch Anniversary, 24 picked attacks and 22 hammer-ons |
| 24–43, 66–74 | Same library and recordist | Black Höfner Club, 20 rhythm attacks, 8 staccato samples and 1 release. Both guitar channels can use staccato and release. |
| 75–83 | [Growlybass](https://github.com/sfzinstruments/karoryfer.growlybass/blob/4f483268fc66b5a6d5781d421c0d11b8d08d3fc6/readme.txt), Karoryfer Samples | 9 quiet sustains |
| 84–102 | [Virtuosity Drums](https://github.com/sfzinstruments/virtuosity_drums/blob/9f04cf9a734527edfbb0a4eee1f674e45bbf71bc/README.md), Versilian Studios and Karoryfer Samples, performed by Austin McMahon | 19 mid-microphone kit hits played with sticks |
| 103–104 | Versilian Studios, VSCO 2 Community Edition | Trumpet, open sustain, concert C4 and G4 |
| 105 | Karoryfer Swirly Drums via Keyboardia | Brush snare, brush-hit |
| 106 | Versilian Community Sample Library via Keyboardia | Vibraphone, D5-mf |
| 107 | VSCO 2 Community Edition via Keyboardia | String section, G3 |

[Black and Green](https://github.com/sfzinstruments/karoryfer.black-and-green-guitars/blob/b3b3249d37dc977a1a297bd2dc053e6d9b6b805c/LICENSE), [Growlybass](https://github.com/sfzinstruments/karoryfer.growlybass/blob/4f483268fc66b5a6d5781d421c0d11b8d08d3fc6/LICENSE) and [Virtuosity](https://github.com/sfzinstruments/virtuosity_drums/blob/9f04cf9a734527edfbb0a4eee1f674e45bbf71bc/LICENSE) have identical [CC0 1.0](licenses/CC0-1.0.txt) texts at the selected commits.

[Keyboardia’s sample ledger](https://github.com/adewale/keyboardia/blob/aa67598560f8eaf2509a3ad4bc73edee2f8bea8a/app/public/instruments/LICENSE.md) and the following instrument manifests describe the three retained files as CC0 1.0. The linked library texts were checked independently.

- [Trumpet](https://github.com/sgossner/VSCO-2-CE/tree/440300901dfe9275fd84e0b7763af1f8443ae62e/Brass/Trumpet/sus), VSCO 2 CE, CC0. Sum_SHTrumpet_sus_C3_v3_rr1.wav and Sum_SHTrumpet_sus_G3_v3_rr1.wav. Stereo summed to mono, trimmed, resampled at 10,800 Hz, tapered and encoded using the existing decoder table.
- [Brush snare](https://github.com/adewale/keyboardia/blob/aa67598560f8eaf2509a3ad4bc73edee2f8bea8a/app/public/instruments/brushes-snare/manifest.json) · [Swirly Drums](https://github.com/sfzinstruments/karoryfer.swirly-drums/blob/c40dafe0011cb2e54c0c220ff0fa308a11fc60f5/license)
- [Vibraphone](https://github.com/adewale/keyboardia/blob/aa67598560f8eaf2509a3ad4bc73edee2f8bea8a/app/public/instruments/vibraphone/manifest.json) · [VCSL](https://github.com/sgossner/VCSL/blob/c1ea7bcc3c7309650ab0da9d15c9cd1fbc4a4c7e/LICENSE)
- [Strings](https://github.com/adewale/keyboardia/blob/aa67598560f8eaf2509a3ad4bc73edee2f8bea8a/app/public/instruments/string-section/manifest.json) · [VSCO 2 CE](https://github.com/sgossner/VSCO-2-CE/blob/440300901dfe9275fd84e0b7763af1f8443ae62e/LICENSE)

## Firmware and display

- The source includes the Porchlight contributors’ MIT notices. The Berwyn illustration was generated for this project and indexed for the native display, with each string fitted to the pixel grid. Other city covers are city-themed pixel illustrations. City and musician references identify creative inspiration; Porchlight is independent and unaffiliated with the artists or venues.
- [fm1-base](https://github.com/charlesvestal/fm1-base/tree/72e48cbb3021f0ad5ceaaf922dd0c6d02d003ca2) and [felucca-bsp](https://github.com/hugelton/felucca-bsp/tree/135fe4ba3ae1c7988a0c95e41eda4cf22d556844), including the update loader, by Charles Vestal, Leo Kuroshita and contributors. See the pinned source trees, the two licensing guides, NOTICE files and MPL 2.0 text under licenses.
- Zhuhai JieLi Technology, [AC79 SDK](https://gitee.com/Jieli-Tech/fw-AC79_AIoT_SDK/blob/d179b4484759423312073f5fbb232501aa491047/LICENSE). The package builder reads uboot.boot, cfg_tool.bin and eq_cfg_hw.bin. See licenses/Apache-2.0.txt.
- Barlow Semi Condensed, The Barlow Project Authors (2017), DM Sans, The DM Sans Project Authors (2014), and Inter, The Inter Project Authors (2020). SIL OFL 1.1 texts and notices are in licenses.
- LCD previews were captured using tests/cuts_panel.c and tests/export_cues.c with mocked device I/O on the host.


---

📡 Signals: [free trading signals — daily picks](https://194-242-56-10.sslip.io/m/gh)
