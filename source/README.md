# Porchlight 0.6.3 Lab 4

See [BUILD](BUILD.md) for pinned dependencies, host tests, rendering, packaging and verification. The project is for the M-VAVE FM-1. Use the [player’s guide](../docs/Porchlight-en.md) for the controls and migration notes.

- The firmware entry point is in firmware/app.c. The sample clock, voice rendering, song storage and event scheduler are in firmware/engine.c and adjacent headers.
- The complete build inputs include the final generated tables. [CLIPS.tsv](CLIPS.tsv) maps all 108 encoded regions to their source blob, offset, length and SHA-256. The source_index column refers to the earlier sample selection. The two new direct trumpet inputs have no index in that selection. See [CREDITS](CREDITS.md) for upstream revisions and conversions.
- The test suite uses host I/O. A passing build does not certify a flash chip, bootloader or analog output.
- See [LICENSE](LICENSE), [component terms](licenses/) and [source availability](SOURCE.md). Keep the corresponding notices with the package.
