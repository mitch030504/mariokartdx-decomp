# Status

Snapshot of `/var/tmp/opencode/decomp-batches` taken while the reconstruction
fleet was still running; continuations keep landing, so the counts move.

| metric | value |
|---|---:|
| functions reconstructed (distinct guest VAs in the tree) | 21,992 |
| functions in the partition plan | 26,435 |
| coverage | 83.2% |
| source files | 2,671 (1,460 `.cpp`, 1,211 headers) |
| syntax check (`g++ -m32 -fsyntax-only`) | **1,460 pass / 0 fail of 1,460 (100%)** |
| merge decisions recorded | 9,494 |

The plan is 26,435 functions over 24 batches (see the partition in the
main repository). Coverage counts only functions whose `@lift` VA made it
into the merged tree; a function can be reconstructed in more than one
continuation, which the merge collapses to one.

## Batch families (from the 2026-12-18 progress snapshot)

| family | planned functions |
|---|---:|
| runtime | 10,583 |
| glue | 3,257 |
| shape | 3,074 |
| ui | 2,196 |
| race | 1,465 |
| std | 1,195 |
| items | 1,193 |
| core | 801 |
| net | 776 |
| fx | 532 |
| render | 456 |
| camera | 320 |
| audio | 177 |
| math | 171 |
| card | 143 |
| input | 96 |

Reported complete at snapshot time: **B02-runtime** (1,751/1,751),
**B03-runtime** (1,844/1,844), **B06-runtime** (1,748/1,748),
**B07-runtime** (1,748/1,748), **B12-render** (final 005C9350, 1090/1090 x87),
**B14-fx** (260/260), **B21-race** (all tiers and 29 tail-merged giants) and the
clTaskBase slice of **B09-core** (209/209). The other batches are still in
continuations, which is why this tree is a snapshot.

## Syntax-check failures by first header

None remain: all 1,460 translation units pass `g++ -m32 -std=c++17 -fsyntax-only` (1,460/1,460, RC=0). The earlier conflicts between independently reconstructed headers were reconciled by choosing one canonical declaration per type and keeping irreconcilable views under distinct names (see CONFLICTS.md).
