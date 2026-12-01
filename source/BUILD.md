# Porchlight 0.6.3 Lab 4 · E5D35056

Run these commands from the **root of the v0.6.3-lab4 source tree** in Bash on x86-64 Linux. The kit includes a complete source snapshot. No additional patches are needed to build it. Use a clean dependency folder and the specified revisions. The checks run locally and use a simulated target.

```bash
set -eu
(cd source && sha256sum -c SHA256SUMS)
bash tools/test
cd source
set -eu
mkdir -p ../porch-deps
D="$(cd ../porch-deps && pwd)"
export FM1_BASE="$D/fm1-base"
git clone --no-checkout https://github.com/charlesvestal/fm1-base.git "$FM1_BASE"
git -C "$FM1_BASE" checkout --detach 72e48cbb3021f0ad5ceaaf922dd0c6d02d003ca2
git -C "$FM1_BASE" submodule update --init bsp
test "$(git -C "$FM1_BASE/bsp" rev-parse HEAD)" = 135fe4ba3ae1c7988a0c95e41eda4cf22d556844
python3 -m venv "$D/python"
. "$D/python/bin/activate"
python3 -m pip install Pillow==13.0.0 mido==1.3.3
curl -fLsS https://jl-update.oss-cn-shenzhen.aliyuncs.com/jieli-linux-toolchains-20260730.1.tar.xz -o "$D/jl.tar.xz"
echo "a1545cddbc451a06bac43eb5cd96d831470c42a97c5c0b1f98879a20fc7647bd  $D/jl.tar.xz" | sha256sum -c -
tar xf "$D/jl.tar.xz" -C "$D"
export JIELI_TOOLCHAIN="$D/jieli-linux-toolchains-20260730.1"
export AC79_SDK="$D/sdk"
T="$AC79_SDK/cpu/wl82/tools"
mkdir -p "$T/cfg"
for file in uboot.boot cfg_tool.bin cfg/eq_cfg_hw.bin; do
  curl -fLsS "https://gitee.com/Jieli-Tech/fw-AC79_AIoT_SDK/raw/d179b4484759423312073f5fbb232501aa491047/cpu/wl82/tools/$file" -o "$T/$file"
done
echo "4e3b4c220dc96641cb5a723f41e68ce41d5261ae9434bb33fbd7f2c59976ded4  $T/uboot.boot" | sha256sum -c -
echo "276579954f076886a6a7694f65dc71c034a63a2c204b76749065c0ac7b010d1b  $T/cfg_tool.bin" | sha256sum -c -
echo "41167491bffed4651750719c973d2758adeb9021a5670d02d6a53c85ed80ea7d  $T/cfg/eq_cfg_hw.bin" | sha256sum -c -
sh build.sh
cp firmware/build/porchlight-0.6.3-lab4.fwsc .
echo "b6d3d472dc06fb778084e015058755ded3c96855390100887a68b4102eb030de  porchlight-0.6.3-lab4.fwsc" | sha256sum -c -
python3 audit.py
```

## Tests

The suite checks the 44.1 kHz frame clock, the 125/126 BPM boundary, track variation, panel controls, recording and playback. Compile tools/events.c with -iquote source/firmware to export PLAY (0) and the 16 pad event sequences for each of the 64 arrangements. The source includes generated display and audio tables. Rebuilding the firmware uses those tables directly.

## Listening

Compile the desktop test renderer in the kit root. Its arguments are city index, pad index (−1 for PLAY), solo bit mask (0 for mix), bars, bank index and optional track/delta pairs. Tracks are zero based, −1 selects the whole band. The output is 44.1 kHz interleaved stereo with a one-second tail.

```bash
cc -std=c11 -O2 -iquote source/firmware tools/render.c -lm -o render
./render 0 -1 0 4 0 1 1 > guitar2.f32
ffmpeg -f f32le -ar 44100 -ac 2 -i guitar2.f32 guitar2.wav
```

The kit has no USB installation step. Back up the device first. Physical controls, analog output and sustained on-device load still require hardware checks. Refer to README.md for slot compatibility and the song reference table.

## Browser audio

The offline player uses WebAssembly compiled from the same C engine. To rebuild the module from the kit root, use Zig 0.13.0.

```sh
zig cc -target wasm32-freestanding -std=c11 -O3 -fno-builtin -ffreestanding -nostdlib -ffp-contract=off -iquote source/firmware -Wl,--no-entry -Wl,--export=audition -Wl,--export=audio_address -Wl,--export-memory -Wl,--strip-all tools/listen.c -o band.wasm
```

The player embeds this module as wasm64. For comparison it reconstructs the Lab 3 module from two unique sections and the common sample payload. The exported audition function expects a zero-based city and bank, channel (-1 for the band), a one-based variation number, bars and riff (0 for PLAY, 1 to 16 for the lower keyboard).


---

[📡 free trading signals — daily picks](https://194-242-56-10.sslip.io/m/gh)
