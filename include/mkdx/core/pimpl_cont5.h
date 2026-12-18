// ---------------------------------------------------------------------------
// pimpl_cont5.h - continuation of the `Pimpl` group.
//
// pimpl_cont4.h reconstructed the constructor and deleting destructor of the
// 0x009B4EF0 object and the 0x009BA930 dongle object. This continuation adds
// the remaining two slots of the group:
//
//   0x005F57D0  vtable slot 1 of 0x009B4EF0 (the wait/drain entry)
//   0x00820920  vtable slot 2 of 0x00A0F7D0 (the glyph/parameter emitter)
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/pimpl_cont4.h"

namespace mkdx {

// ---------------------------------------------------------------------------
// 0x005F57D0 - the 0x8C-byte sub-object at PimplObjectDFull::+0x28.
//
// Its vtable is 0x009B4EAC. 0x005F57D0 builds one temporary of this class on
// its stack frame ([esp+0x54]) and writes the same defaults into the real
// sub-object: +0x04/+0x08 clamped counts, +0x0C..+0x34 state words, +0x44 a
// flag set at the end. Only +0x0C/+0x24/+0x28/+0x30/+0x34 are given values
// that differ from the defaults.
// ---------------------------------------------------------------------------
class PimplWaitSub {
public:
    u32 vtable00;             // +0x00  vtable 0x009B4EAC
    u32 field04;              // +0x04
    u32 field08;              // +0x08
    u32 field0C;              // +0x0C
    u32 field10;              // +0x10
    u32 field14;              // +0x14
    u32 field18;              // +0x18
    u32 field1C;              // +0x1C
    u32 field20;              // +0x20
    u32 field24;              // +0x24
    u32 field28;              // +0x28
    u32 field2C;              // +0x2C
    u32 field30;              // +0x30
    u32 field34;              // +0x34
    u8 pad38[0x0C];
    u32 field44;              // +0x44
};

// The slots of 0x009B4EAC that 0x005F57D0 calls through the inner object:
// +0x0C returns a byte (work pending), +0x10 returns a byte, +0x14 takes no
// stack argument. Slots 0-2 are not called here.
class PimplWaitSubVtable {
public:
    void *slot0;                       // +0x00
    void *slot1;                       // +0x04
    void *slot2;                       // +0x08
    u8 (*slot3)(PimplWaitSub *self);    // +0x0C
    u8 (*slot4)(PimplWaitSub *self);    // +0x10
    void (*slot5)(PimplWaitSub *self);  // +0x14
};

// 0x005F57D0 - vtable slot 1 of the 0x009B4EF0 object (this in ECX -> EBX).
// Drains the object's wait state: while the +0x04 host's +0x12 flag is clear
// it runs the inner +0x24 object's work/back-off paths, sleeps in slices of
// at most 8 ms, publishes +0x30/+0x34 timestamps, and releases the +0x74
// handle under the +0x70 lock; the final locked section stores the status at
// +0x18 and reports a non-zero status through 0x006095C0.
void PimplObjectDWait(PimplObjectDFull *self);

// 0x005F5C80 - reads/flushes the pair at object+0x50 (this in EDI, argument
// in [esp+4]); symbol-map name msg_02x_005F5C80, stdcall with one argument.
u32 Sub5F5C80(void *value);

// 0x005F5D00 - reads/flushes the pair at object+0x5A (stdcall with two
// arguments); symbol-map name msg_02x_005F5D00.
u32 Sub5F5D00(void *self, void *value);

// 0x00854050 - single-call wrapper (symbol map says it wraps the /GS check;
// its role at this call site is not established).
u8 Sub854050();
// 0x008542B0 - symbol map names it jvs_serial_builder; called with no stack
// arguments here, so the register convention is not established.
u8 jvs_serial_builder();

// 0x006095C0 - error queue emit (symbol-map name error_queue_emit); its
// receiver arrives in EDI from [0x00AAAC3C].
void error_queue_emit(void *receiver, u32 code);

// ---------------------------------------------------------------------------
// 0x00820920 - vtable slot 2 of the 0x00A0F7D0 object (this in ECX -> EDI,
// one stack argument that the body never reads; `ret 4`).
//
// The body switches on +0x24 (four cases, values 0-3) and emits patch records
// through PimplPatchCommit (0x008883A0): case 0 fills a 0x300 x 0x550 grid
// from a 16-byte colour palette, case 1 a 0x3B x 0x3A grid, case 2 one record,
// case 3 a shape whose offsets follow Fibonacci numbers. +0x28 is a running
// counter, +0x20 points at the render context whose first dword is the
// receiver passed to the commit.
// ---------------------------------------------------------------------------
class PimplGlyphObject {
public:
    u8 pad00[0x20];
    u32 field20;              // +0x20  render context (its first dword is the receiver)
    u32 field24;              // +0x24  mode switch
    u32 field28;              // +0x28  running counter
};

// The patch record built on the stack (base [esp+0x20]) and handed to
// PimplPatchCommit, plus the extra fields the same buffer carries for
// 0x008899D0 (0x58..0xA8).
class PimplGlyphRecord {
public:
    u32 field00;              // +0x00
    u32 field04;              // +0x04
    u32 field08;              // +0x08
    float field0C;            // +0x0C
    float field10;            // +0x10
    float field14;            // +0x14
    float field18;            // +0x18
    float field1C;            // +0x1C
    float field20;            // +0x20
    float field24;            // +0x24
    float field28;            // +0x28
    float field2C;            // +0x2C
    float field30;            // +0x30
    u32 field34;              // +0x34
    u32 field38;              // +0x38
    float field3C;            // +0x3C
    float field40;            // +0x40
    u32 field44;              // +0x44
    u32 field48;              // +0x48
    u32 field4C;              // +0x4C (byte view +0x4D..+0x4F below)
    u8 field4D;               // +0x4D
    u8 field4E;               // +0x4E
    u8 field4F;               // +0x4F
    u32 field50;              // +0x50
    u32 field58;              // +0x58
    u32 field5C;              // +0x5C
    u32 field60;              // +0x60
    u32 field64;              // +0x64
    u32 field68;              // +0x68
    u32 field6C;              // +0x6C
    u32 field70;              // +0x70
    u32 field74;              // +0x74
    u32 field78;              // +0x78
    u32 field7C;              // +0x7C
    u32 field80;              // +0x80
    u32 field84;              // +0x84
    u32 field88;              // +0x88
    u32 field8C;              // +0x8C
    u32 field90;              // +0x90
    u32 field94;              // +0x94
    u32 field98;              // +0x98
    u32 field9C;              // +0x9C  colour palette (case 0)
    u32 fieldA0;              // +0xA0
    u32 fieldA4;              // +0xA4
    u32 fieldA8;              // +0xA8
};

// 0x00820920 - vtable slot 2 of the 0x00A0F7D0 object (this in ECX -> EDI).
void PimplGlyphPatchEmit(PimplGlyphObject *self);

// 0x008899D0 - initialises the stack buffer handed to it in EAX (role not
// established; it is called before every PimplPatchCommit here).
void Sub8899D0(void *buffer);
// 0x00410180 - local-matrix helper (this in ECX, buffer on the stack).
void Sub410180(void *matrix);
// 0x0041D9C0 - follow-up transform of the same buffer.
void Sub41D9C0(void *matrix);

// 0x00EC29C8 - global object used by the emitter (+0x28 counter, +0x2C word).
extern u32 *g_glyphManager;   // 0x00EC29C8

} // namespace mkdx
