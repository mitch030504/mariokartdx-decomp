// asset7_psh.cpp - cont-asset7 PSH state setup (see
// include/mkdx/core/asset_cont7.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt. The x87 chain is transcribed from the lift's _fpN
// assignments: `fst` stores st0 without popping, so the block at 005F2FD2
// writes 1.0 (the fld1 value) into some slots and 0.0 (the fldz value) into the
// rest; the entry x87 stack is empty and no value is invented.
#include <cstring>
#include "mkdx/core/asset_cont7.h"
namespace mkdx {
// Out-of-batch helpers (roles not established; names from the call sites).
void Sub5EE2E0(void *eaxArg, void *ecxArg, void *edxArg);  // 0x005EE2E0
void Sub5EE330(void *ecxArg, void *edxArg, void *stackArg); // 0x005EE330
void Sub5EE390(void *ecxArg, void *edxArg, void *a, void *b); // 0x005EE390
void Sub5EE8D0(void *a, void *b, void *c);              // 0x005EE8D0
u32 Sub5EF420(void *object);                          // 0x005EF420
void Sub5F3A70(void *object, void *arg);               // 0x005F3A70
void Sub8A8150(void *object, void *a, void *b);        // 0x008A8150
void Sub428F40(void *out, void *base, void *suffix);   // 0x00428F40
// 0x00EC38AC / 0x00EC38B0 - counters incremented by the draw submission.
extern u32 g_pshCountA;   // 0x00EC38AC
extern u32 g_pshCountB;   // 0x00EC38B0
// ---------------------------------------------------------------------------
// 0x005F2E20 - PSH state setup (symbol map asset_psh_005F2E20).
//
// this in ECX (ESI), three stack arguments ([ebp+8], [ebp+0xC], [ebp+0x10]),
// ret 0xC. The descriptor at [ebp+0x10] owns +0x28 (a PSH table object): its
// byte +0x2C gates the whole body, +0x40C is a string source, +0x414 is a
// count used for a two-value mode, +0x534 a float copied into the state.
//
// The body builds three guest strings from 0x009B4D10 (0x1A bytes) and two
// suffix literals (0x009B442C / 0x009B4434), initialises a shader stream
// (0x008A9050), fills a 0x1C-float argument block, runs the geometry pass
// (0x005EE2E0 / 0x005EE330 / 0x005EE390) and commits the state words
// +0x100..+0x2D0.
// ---------------------------------------------------------------------------
// @lift 005F2E20
// @this esi
// @class PshStateOwner
// @branches 13
// @indirect 5
// @extra 0x1B8 0x1BC 0x1C0 0x1C4 0x1C8 0x1CC 0x1D0 0x1D4 0x1D8 0x1DC (x87 float stores)
void PshStateSetup(PshStateOwner *self, void *arg8, void *argC,
                   PshDescriptor *desc)
{
    // 005F2E57: the gating byte of the PSH table object.
    u8 *table = (u8 *)(uintptr_t)desc->field28;              // [ebx+0x28]
    if (table[0x2C] == 0)
        return;                                             // 005F320B tail

    u32 line = 0;                     // [ebp-0x7C], the shader-line result
    if (*(u8 *)((u8 *)argC + 1) == 0) {                      // 005F2E74
        // 005F2E79: measure the wide string at [table+0x40C] and submit a
        // 0x1C-byte string view through 0x0040FFC0 / 0x005EF420.
        const u16 *wide = *(const u16 **)(table + 0x40C);
        struct WideView {
            u16 first;           // [ecx+0x00]
            u32 pad;
            u32 field10;         // [ecx+0x10]
            u32 field14;         // [ecx+0x14] = 7
        } view = {0, 0, 0, 7};
        const u16 *p = wide;
        while (*p != 0)              // 005F2EA0: wide-string length
            p++;
        u32 halfLength = (u32)(p - wide) >> 1;               // 005F2EAE sar 1
        StringAssignEx(&view, (const char *)wide, halfLength);    // 0x0040FFC0
        line = Sub5EF420(self);                             // 0x005EF420
    }

    u8 *psh = (u8 *)(uintptr_t)g_massParticle;               // 0x00EC2B60

    // 005F2EC4: the base guest string from 0x009B4D10 (0x1A bytes).
    GuestString base;
    base.capacity = 0xF;
    base.size = 0;
    base.data.sso[0] = 0;
    StringAssign(&base, (const char *)0x009B4D10, 0x1A);     // 0x00404BA0

    // 005F2EF2 / 005F2F07: two derived strings.
    GuestString derivedA;               // [ebp-0x68]
    Sub428F40(&derivedA, &base, (void *)0x009B442C);         // 0x00428F40
    GuestString derivedB;               // [ebp-0x4C]
    Sub428F40(&derivedB, &base, (void *)0x009B4434);         // 0x00428F40

    // 005F2F37: shader stream init: ECX = the stream descriptor literal,
    // EDX = the PSH object +0x2C, stack: derivedA, derivedB, 3, 0.
    u32 shader = (u32)(uintptr_t)ShaderVtableInit(
        (void *)0x009B48EC, psh + 0x2C, &derivedA, &derivedB, 3, 0);  // 0x008A9050

    // 005F2F6B: release the two derived strings (the second one first).
    if (derivedB.capacity >= 0x10) {
        g_liveBlockCount--;                                  // 0x00EAF02C
        g_free(derivedB.data.heap);                           // 0x00943480
    }
    derivedB.capacity = 0xF;
    derivedB.size = 0;
    derivedB.data.sso[0] = 0;
    if (derivedA.capacity >= 0x10) {
        g_liveBlockCount--;
        g_free(derivedA.data.heap);
    }
    derivedA.capacity = 0xF;
    derivedA.size = 0;
    derivedA.data.sso[0] = 0;

    if (shader != 0) {                                        // 005F2FAC
        // 005F2FB4: register the shader with the table object and the two
        // descriptor words at +0x04 / +0x0C.
        Sub5F3A70(table, arg8);                              // 0x005F3A70
        Sub8A8150(argC, (void *)(uintptr_t)desc->field04,
                  (void *)(uintptr_t)desc->field0C);          // 0x008A8150

        // 005F2FD2: the x87 argument block [ebp-0xEC], 0x1C floats. fld1
        // stores 1.0, fldz then stores 0.0, and `fst` does not pop, so the
        // pattern repeats those two values. This is a calling convention for
        // 0x005EE2E0, not a source structure.
        float args[0x1C] = {0};
        args[0x00] = 1.0f;    // 005F2FD7 fst  [ebp-0xEC]  (fld1)
        args[0x05] = 1.0f;    // 005F306A fst  [ebp-0xD8]
        args[0x0A] = 1.0f;    // 005F3070 fst  [ebp-0xC4]
        args[0x0F] = 1.0f;    // 005F3076 fst  [ebp-0xB0]
        args[0x14] = 1.0f;    // 005F307C fst  [ebp-0x9C]
        args[0x15] = 1.0f;    // 005F3082 fst  [ebp-0x98]
        args[0x16] = 1.0f;    // 005F3088 fst  [ebp-0x94]
        args[0x17] = 1.0f;    // 005F308E fstp [ebp-0x90]
        // the other slots keep the fldz value (0.0).

        // 005F3094: geometry pass: EAX = the state, ECX = argC+0x30C,
        // EDX = the argument block.
        Sub5EE2E0(self, (u8 *)argC + 0x30C, args);           // 0x005EE2E0

        // 005F309B: clear the three stream words.
        self->field100 = 0;
        self->field104 = 0;
        self->field108 = 0;

        // 005F30B0: ECX = table+0x28, EDX = table+8, stack: self.
        Sub5EE330(table + 0x28, table + 8, self);             // 0x005EE330

        // 005F30BC: fldz, pushed as a float; ECX = args+0x18, EDX = args+0x10,
        // stack: self.
        float zero = 0.0f;                                    // fldz / fstp [esp]
        Sub5EE390(&args[0x18], &args[0x10], self, &zero);      // 0x005EE390

        // 005F30DB: fldz stores into eight state floats (fst does not pop).
        float z = 0.0f;
        self->field1B8 = z;
        self->field1BC = z;
        self->field1C0 = z;
        self->field1C4 = z;
        self->field1C8 = z;
        self->field1CC = z;
        self->field1D0 = z;
        self->field1D4 = z;

        // 005F310D: fild [argC+0x2C0]; fadd st0, st0; store.
        float scaled = (float)(s32)(*(u32 *)((u8 *)argC + 0x2C0));
        self->field1D8 = scaled + scaled;
        // 005F311E: the +0x534 float of the table object.
        self->field1DC = *(float *)(table + 0x534);

        // 005F312D: the guest encodes a two-value mode from [table+0x414]:
        // 0 when the count is 0, 1 when count-1 is 0, else 0.
        u32 count = *(u32 *)(table + 0x414);
        u32 mode;
        if (count == 0) {
            mode = 0;
        } else if (count - 1 == 0) {
            mode = 1;
        } else {
            mode = 0;
        }

        // 005F3146: the shader word and the mode words.
        self->field28C = line;
        self->field290 = 0;
        if (line != 0) {
            self->field294 = 3;
            self->field298 = 3;
            self->field29C = mode;
            self->field2A0 = mode;
            self->field2A4 = mode;
        }

        // 005F3185: the descriptor +0x3C dword gates the second group.
        self->field2BC = *(u32 *)((u8 *)argC + 0x3C);
        if (self->field2BC != 0) {
            self->field2C0 = 3;
            self->field2C4 = 3;
            self->field2C8 = 1;
            self->field2CC = 1;
            self->field2D0 = 1;
        }

        // 005F31BA: draw submission (self, shader, the shader word).
        Sub5EE8D0(self, (void *)(uintptr_t)shader,
                  (void *)(uintptr_t)shader);                 // 0x005EE8D0

        // 005F31C5: two vtable submissions through the asset manager at
        // [0x00EC337C]: slot +0x48 with 5, slot +0x24 with (amount, 0).
        void *manager = (void *)(uintptr_t)g_assetManager;    // 0x00EC337C
        void *inner = *(void **)manager;                      // [esi]
        u32 amount = *(u32 *)((u8 *)argC + 0x10);             // [ebx+0x10]
        void (*slot48)(void *, u32) =
            *(void (**)(void *, u32))((u8 *)inner + 0x48);
        slot48(manager, 5);
        void (*slot24)(void *, u32, u32) =
            *(void (**)(void *, u32, u32))((u8 *)inner + 0x24);
        slot24(manager, amount, 0);

        // 005F31E3: the draw counters.
        g_pshCountA += amount;                                // 0x00EC38AC
        amount -= 2;
        g_pshCountB += amount;                                // 0x00EC38B0
    }

    // 005F31F2: release the base string when heap allocated.
    if (base.capacity >= 0x10) {
        g_liveBlockCount--;                                  // 0x00EAF02C
        g_free(base.data.heap);                               // 0x00943480
    }
}
}
