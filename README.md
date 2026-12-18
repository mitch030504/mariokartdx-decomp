# Mario Kart Arcade GP DX - source reconstruction

A decompilation of **Mario Kart Arcade GP DX** (Namco System ES3, 2013/2020,
Win32 x86), reconstructed from the static lift of `MK_AGP3_FINAL.exe`
v1.18.16 into readable C++.

This repository contains **reconstructed source code only**. It does not
contain the game executable, any game data, assets, ROMs or keys.

## You need your own copy of the game

The sources here are a description of the original program, not a playable
game. To compare against the original or to build anything runnable you need
your own legally obtained copy of Mario Kart Arcade GP DX. Nothing is
downloaded, bundled or linked here.

## Status

Work in progress. At this snapshot:

| metric | value |
|---|---:|
| reconstructed functions (distinct guest VAs) | 21,992 |
| functions in the partition plan | 26,435 |
| coverage | 83.2% |
| source files | 2671 (1460 `.cpp`, 1211 headers) |
| syntax check | **1,460 pass / 0 fail of 1,460 (100%)** |

`STATUS.md` has the per-family breakdown (the syntax gate is now clean; remaining work is behavioural fidelity, not parse errors);
`MANIFEST.tsv` records which batch and VA range each file came from.
Everything is still being extended: the batches under the assembly input keep
growing, so the counts move.

## Layout

```
include/mkdx/<family>/   reconstructed headers (types, globals, declarations)
src/<family>/            reconstructed translation units
tools/syntax-check.py    the syntax checker used for the status table
MANIFEST.tsv             file -> source batch + guest VA range
CONFLICTS.md             every merge decision made while assembling the tree
STATUS.md                progress and remaining syntax-check failures
.recomp.json             project metadata for recomp.fyi
```

Each reconstructed function carries the guest virtual address it came from:

```cpp
// @lift 004315A0
bool Vec3IsZero(const Vec3f *v) { ... }
```

## Method

1. The original PE is scanned for functions and each one is lifted to C
   (`games/mariokartdx/generated` in the main working repository).
2. Every lifted body is reconstructed by hand into idiomatic C++, using the
   lift as ground truth for behaviour and a validated 1,141-class type corpus
   for layouts. Names are marked `LIKELY`/`inferred` when they are guesses.
3. Each unit is self-checked against the lift: field offsets, direct calls,
   globals, branch and indirect-call counts.
4. The units are merged into this tree, and every duplicate path is resolved
   in favour of the later continuation (see `CONFLICTS.md`).

The full method is `docs/validation/decomp/2026-12-17/pilot/METHOD.md` in the
main working repository.

## How to check the sources

Requires `g++` with 32-bit support (`gcc-multilib` on Debian/Ubuntu):

```bash
python3 tools/syntax-check.py            # every src/**/*.cpp
python3 tools/syntax-check.py src/math/vec3.cpp
```

It resolves quoted includes inside this tree only and runs
`g++ -m32 -std=c++17 -fsyntax-only`. A `FAIL` means a merge conflict between
headers reconstructed independently by two batches, not a missing file.

## How to contribute

- Pick a function that still fails or is missing and compare it with its
  `@lift` body and the type corpus.
- Keep the `@lift <VA>` annotation and the `// +0xNN` offset comments; do not
  invent semantics where the evidence stops - mark it `LIKELY`.
- Run the syntax check before sending a change.
- Batch reports and the partition plan in the main repository describe what
  is already done.

## License

No license has been chosen yet; see `LICENSE-TODO.md`. The reconstructed game
code is derived from a commercial game and remains the property of its rights
holders.

## Related projects

- Upstream static recompilation: https://github.com/sp00nznet/mariokartdx-systemes3-recomp
- Companion launcher (Arcade GDX): https://github.com/mitch030504/Arcade-GDX
