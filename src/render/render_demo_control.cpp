// B12-render continuation 8: the demo-control fade updater 0x00405D90
// (member of the object at 0x00EAF4BC, called from render pass 34).
//
// The x87 chain is transcribed one instruction at a time through X87Stack
// (X87Stack.h); the instruction order and operand forms were read from the PE
// disassembly of 0x00405D90, not from the lift alone.  What the chain
// computes is only partly established: the ordered paths all leave 3.0 in the
// scratch slot used as the time delta (the shared 0x0094677C constant), while
// an unordered (NaN) delta keeps its own value.  The intent of that idiom is
// NOT established; the structure is preserved verbatim.
#include <cstdint>
#include "mkdx/render/GameDemoControl.h"
#include "mkdx/render/X87Stack.h"
namespace render {
FrameTimeRecord* g_frameTime; // 0x00EC29BC
float g_fpThree;              // 0x0094677C
// @lift 00405D90
// @this ecx
// @class render::GameDemoControl
// @branches 10
// @indirect 0
//
// Per-frame fade update of the demo-cancel block.  With the cancel flag clear
// it accumulates a clamped time delta into +0x14, derives alpha = elapsed /
// period (0 when the two compare equal), optionally inverts it (1 - alpha) and
// clears +0x18 when the inverted alpha has collapsed.  The x87 stack is left
// non-empty at return; the sibling 0x00405E70 shares and cleans it (the pair is
// always called in sequence from 0x0040EEE0) - noted, not modelled here.
void GameDemoControl::UpdateFade()
{
    if (cancel != 0)                                  // 405D94 cmpb [ecx+0x1a],0
        return;

    X87Stack x;
    float scratch = 0.0f;                             // [ebp-4]

    // ---- delta source: [0xEC29BC]+4, or 1.0 when the record is absent ----
    x.fld1();                                        // 405DA3
    if (g_frameTime != nullptr) {                     // 405DA5 test eax,eax; je
        x.fld(g_frameTime->delta);                    // 405DA9 flds [eax+4]
        scratch = x.fstp32();                        // 405DAC fstps [ebp-4]
    } else {
        scratch = x.fst32();                         // 405DB1 fsts [ebp-4]
    }
    x.fld(scratch);                                  // 405DB4 flds [ebp-4]
    scratch = x.fstp32();                            // 405DB7 fstps [ebp-4] (round to float)

    // ---- compare the delta with the shared 3.0 constant -------------------
    x.fld(g_fpThree);                                // 405DBA flds [0x94677C]
    x.fld(scratch);                                  // 405DC0 flds [ebp-4]
    x.fcom(1);                                       // 405DC3 fcom st(1)
    std::uint32_t ax = x.fnstsw();                    // 405DC5 fnstsw ax
    x.fldz();                                        // 405DC7
    if (((ax >> 8) & 0x41u) == 0) {                   // 405DC9 test ah,0x41; jne
        // delta > 3.0
        x.fstp(1);                                   // 405DCE fstp st(1)
        x.fxch(1);                                   // 405DD0 fxch st(1)
        scratch = x.fstp32();                        // 405DD2 fstps [ebp-4]
    } else {
        x.fstp(2);                                   // 405DD7 fstp st(2)
        x.fcomp(1);                                  // 405DD9 fcomp st(1)
        ax = x.fnstsw();                             // 405DDB fnstsw ax
        if (!even_parity((ax >> 8) & 0x05u))          // 405DDD test ah,0x05; jp
            scratch = x.fst32();                     // 405DE2 fsts [ebp-4]
    }

    // ---- elapsed += delta; elapsed = min(alpha-ish, ...) ------------------
    x.fld(elapsed);                                  // 405DE5 flds [ecx+0x14]
    x.faddMem(scratch);                              // 405DE8 fadds [ebp-4]
    scratch = x.fstp32();                            // 405DEB fstps [ebp-4]
    x.fld(scratch);                                  // 405DEE
    elapsed = x.fst32();                             // 405DF1 fsts [ecx+0x14]
    x.fld(period);                                   // 405DF4 flds [ecx+0x10]
    x.fldst(2);                                      // 405DF7 fld st(2)
    x.fucompp();                                     // 405DF9 fucompp
    ax = x.fnstsw();                                 // 405DFB
    if (!even_parity((ax >> 8) & 0x44u)) {            // 405DFD test ah,0x44; jnp
        x.fdivMem(period);                           // 405E02 fdivs [ecx+0x10]
    } else {
        x.fstp(0);                                   // 405E07 fstp st(0)
        x.fldz();                                    // 405E09 fldz
    }
    std::uint8_t dl = invert;                         // 405E0B mov dl,[ecx+0x19]
    scratch = x.fstp32();                            // 405E0E fstps [ebp-4]
    x.fld(scratch);                                  // 405E11
    alpha = x.fst32();                               // 405E14 fsts [ecx+0xc]
    if (dl != 0) {                                   // 405E17 test dl,dl; je
        x.fld1();                                    // 405E1B
        x.fsubp(1);                                  // 405E1D fsubp st(1),st
        alpha = x.fstp32();                          // 405E1F fstps [ecx+0xc]
    } else {
        x.fstp(0);                                   // 405E24 fstp st(0)
    }

    // ---- clamp alpha to 1 (the <= branch clamps to the period instead) ----
    x.fld(alpha);                                    // 405E26 flds [ecx+0xc]
    scratch = x.fstp32();                            // 405E29 fstps [ebp-4]
    x.fld(scratch);                                  // 405E2C
    x.fcom(2);                                       // 405E2F fcom st(2)
    ax = x.fnstsw();                                 // 405E31
    if (((ax >> 8) & 0x41u) != 0) {                   // 405E33 test ah,0x41; jne 405E5A
        x.fstp(2);                                   // 405E5A fstp st(2)
        x.fcom(1);                                   // 405E5C fcom st(1)
        ax = x.fnstsw();                             // 405E5E
        if (((ax >> 8) & 0x41u) == 0) {               // 405E60 test ah,0x41; jne 405E3A
            x.fstp(1);                               // 405E65 fstp st(1)
            scratch = x.fst32();                     // 405E67 fsts [ebp-4]
            goto store_alpha;                        // 405E6A jmp 405E3F
        }
    } else {
        x.fstp(0);                                   // 405E38 fstp st(0)
    }
    x.fxch(1);                                       // 405E3A fxch st(1)
    scratch = x.fstp32();                            // 405E3C fstps [ebp-4]
store_alpha:
    x.fld(scratch);                                  // 405E3F flds [ebp-4]
    alpha = x.fst32();                               // 405E42 fsts [ecx+0xc]
    x.fucompp();                                     // 405E45 fucompp
    ax = x.fnstsw();                                 // 405E47
    if (even_parity((ax >> 8) & 0x44u))               // 405E49 test ah,0x44; jp
        return;
    if (dl == 0)                                     // 405E4E test dl,dl; je
        return;
    flag18 = 0;                                      // 405E52 mov byte [ecx+0x18],0
}
}
