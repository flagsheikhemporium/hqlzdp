#!/bin/sh
set -eu
: "${FM1_BASE:?set FM1_BASE to the pinned checkout}"
test "$(git -C "$FM1_BASE" rev-parse HEAD)" = 72e48cbb3021f0ad5ceaaf922dd0c6d02d003ca2
test "$(git -C "$FM1_BASE/bsp" rev-parse HEAD)" = 135fe4ba3ae1c7988a0c95e41eda4cf22d556844
test -z "$(git -C "$FM1_BASE" status --porcelain --untracked-files=no)"
test -z "$(git -C "$FM1_BASE/bsp" status --porcelain --untracked-files=no)"
python3 "$FM1_BASE/tools/build.py" firmware --release 0.6.3-lab4
