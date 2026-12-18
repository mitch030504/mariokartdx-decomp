// ---------------------------------------------------------------------------
// psh.h - psh group (continuation pass cont-backend4-res).
//
// Post-effect shader state helpers. Field offsets are guest byte offsets from
// the lifts.
// ---------------------------------------------------------------------------
#pragma once
#include "Common.h"
#include "clTexture.h"
namespace psh {
// Device/state singleton: [0xEC337C] points at an object whose first word is
// the D3D10-style device interface pointer.
extern GuestPtr g_pshDeviceOwner;             // 0x00EC337C
// Upload bookkeeping bumped by every state/constant push.
extern s32 g_pshUploadCount;                  // 0x00EC38B4
extern s32 g_pshStateChangeCount;             // 0x00EC38B8
extern s32 g_pshBoundConstantCount;           // 0x00EC38BC
// Per-geometry-pass counters indexed by pass id (0x005F16A0).
extern s32 g_pshGeometryCounters[8];          // 0x00EC2B10
// Geometry-pass mode table read by the switch at 0x005F16A0.
extern const u32 g_pshGeometryModeTable[7];   // 0x005F1700
// Import slot: MSVCR100 memcpy_s (symbol map).
extern s32 (*g_memcpyS)(void *, u32, const void *, u32); // 0x009434F8
// The device facade: first word is a vtable of interface methods.
struct PshDevice {
    void **vtable;                            // +0x00
};
// Shader-state object whose +0x04 is the bound resource.
struct PshShaderState {
    u8 pad000[4];                             // +0x000
    GuestPtr resource_04;                    // +0x04 bound resource interface
};
// A byte/dword slot written at both widths (the guest stores a dword but
// tests/caches only the low byte).
union PshSlotWord {
    u8 byte;
    u32 dword;
};
// Render-state object toggled by 0x008A8420.
struct PshStateObject {
    u8 pad000[0x20];                          // +0x000
    GuestPtr resources_20[0x73];              // +0x020..+0x1EC per-slot resources
    PshSlotWord slot_1EC;                    // +0x1EC current slot byte/dword
    u32 value_1F0;                            // +0x1F0 current value
};
// Constant-slot object bound by 0x008AA7A0: two texture arrays with counts,
// then the resource-handle table.
struct PshConstantState {
    u8 pad000[0x28];                          // +0x000
    GuestPtr textures_28[0x11];               // +0x028..+0x06C first texture pool
    u32 count_6C;                             // +0x06C
    GuestPtr textures_70[0x11];               // +0x070..+0x0B4 second texture pool
    u32 count_B4;                             // +0x0B4
    u8 pad0B8[0xCC];                          // +0x0B8..+0x184
    s32 slots_184[];                         // +0x184 resource handles, indexed
};
// Source object for 0x008AA7A0: +0x04 points at a clTexture.
struct PshTextureSource {
    u8 pad000[4];                             // +0x000
    xelib::clTexture *texture;                // +0x04
};
// Resource table used by 0x008AA720 (the object arrives in EDI).
struct PshConstantTable {
    u8 pad000[0x18];                          // +0x000
    GuestPtr data_18;                        // +0x18 base added to 30-bit handles
    GuestPtr data_1C;                        // +0x1C base added to 30-bit handles
    u8 pad020[0x98];                          // +0x020..+0xB8
    s32 handles_B8[];                        // +0xB8 resource handles, indexed
};
// PSH asset state initialised by 0x005EA820 (9 rows of {0,0,0,1} at +0x3C,
// ten dword fields at +0x14..+0x38).
struct PshAssetState {
    u8 pad000[0x14];                          // +0x000..+0x14
    u32 field14;                              // +0x14 = 1
    u32 field18;                              // +0x18 = 1
    u32 field1C;                              // +0x1C = 1
    u32 field20;                              // +0x20 = 1
    u32 field24;                              // +0x24 = 1
    u32 field28;                              // +0x28 = 3
    u32 field2C;                              // +0x2C = 3
    u32 field30;                              // +0x30 = 0
    u32 field34;                              // +0x34 = 0
    u32 field38;                              // +0x38 = 0
    mkdx::Vec4 rows_3C[9];                     // +0x3C..+0xC8 nine {0,0,0,1} rows
};
// Geometry-pass object read by 0x005F16A0.
struct PshGeometryPass {
    u8 pad000[0x10];                          // +0x000
    GuestPtr stream_10;                      // +0x10 stream object passed to the mode apply
    u32 passType_18;                          // +0x18 selector into g_pshGeometryModeTable
    u32 streamStride_1C;                      // +0x1C count added to the pass counter
};
// 0x005EA820 - initialise the asset state: nine identity-ish rows and the
// dword defaults. Original ABI: this in EAX.
void InitAssetState(PshAssetState *state);
// 0x005F16A0 - map the pass type through the mode table and apply it, then
// account the stream stride on the per-pass counter.
// Original ABI: pass in EDI, one stack argument (ret 4).
void GeometryPassHelper(PshGeometryPass *pass, u32 passIndex);
// 0x008A8260 - apply one geometry-pass mode value.
void psh_geometry_mode_apply(u32 mode, u32 value); // mode ECX, value on stack
// 0x008AA7A0 - bind one constant slot by index.
bool BindConstantSlot(PshConstantState *state, u32 index,
                      PshTextureSource *source);        // this in EAX, index in EDX
// 0x008AA720 - upload one 8-byte constant block through memcpy_s.
bool CopyConstantBlock(void *dst, PshConstantTable *table,
                       u32 index);                      // dst in EAX, table in EDI
// 0x008A8420 - set the render-state slot and notify the device on change.
void SetStateSlot(PshStateObject *state, const u32 *pair); // state in ECX, pair in EDX
// 0x008A81D0 - upload a constant block to the device.
void SetConstantBlock(PshShaderState *state, void *arg, GuestPtr value,
                      GuestPtr *slots);                 // this in EAX, arg on stack
// 0x008A8150 - rebind the constant slots of this through the device vtable.
void ReadConstantSlots(PshShaderState *state, u32 arg, GuestPtr value,
                       GuestPtr *slots);                // this in EAX, arg on stack
// Parameter block written by 0x005EA920: a flat run of dwords from +0x3C to
// +0xC8 (each one is a float copied verbatim from a source vector).
struct PshParamBlock {
    u8 pad000[0x3C];                          // +0x000..+0x3C
    u32 field3C;                              // +0x3C
    u32 field40;                              // +0x40
    u32 field44;                              // +0x44
    u32 field48;                              // +0x48
    u32 field4C;                              // +0x4C
    u32 field50;                              // +0x50
    u32 field54;                              // +0x54
    u32 field58;                              // +0x58
    u32 field5C;                              // +0x5C
    u32 field60;                              // +0x60
    u32 field64;                              // +0x64
    u32 field68;                              // +0x68
    u32 field6C;                              // +0x6C
    u32 field70;                              // +0x70
    u32 field74;                              // +0x74
    u32 field78;                              // +0x78
    u32 field7C;                              // +0x7C
    u32 field80;                              // +0x80
    u32 field84;                              // +0x84
    u32 field88;                              // +0x88
    u32 field8C;                              // +0x8C
    u32 field90;                              // +0x90
    u32 field94;                              // +0x94
    u32 field98;                              // +0x98
    u32 field9C;                              // +0x9C
    u32 fieldA0;                              // +0xA0
    u32 fieldA4;                              // +0xA4
    u32 fieldA8;                              // +0xA8
    u32 fieldAC;                              // +0xAC
    u32 fieldB0;                              // +0xB0
    u32 fieldB4;                              // +0xB4
    u32 fieldB8;                              // +0xB8
    u32 fieldBC;                              // +0xBC
    u32 fieldC0;                              // +0xC0
    u32 fieldC4;                              // +0xC4
    u32 fieldC8;                              // +0xC8
};
// 0x005EA920 - copy seven source vectors into the parameter block: the four
// stack vectors at +0x3C..+0x78, the EDX vector at +0x7C, the ECX vector at
// +0x8C, and the three optional stack vectors at +0x9C/+0xAC/+0xBC.
void PshParamUpload(PshParamBlock *block, Vec4 *regEdx, Vec4 *regEcx,
                    Vec4 *argC, Vec4 *arg10, Vec4 *arg14, Vec4 *arg18,
                    Vec4 *arg1C, Vec4 *arg20, Vec4 *arg24); // this EAX, ret 0x20
// MSVC std::string with an 8-byte inline buffer (the render-state key passed
// by value to 0x005EF420). Same 0x18-byte layout as the string used by the
// d3d10-resource group, but this one treats capacity < 8 as inline.
struct PshString
{
    char buffer[0x10];                       // +0x00 inline buffer or heap pointer
    u32 size;                                // +0x10
    u32 capacity;                            // +0x14
};
// Root of the five 0x20-byte bm3::StandardHash objects (slot 5 is the render
// state lookup). The vtable and object extent are out of this batch.
extern GuestPtr g_renderStateHash;            // 0x00EC2B30
// Heap allocation counter decremented before every heap string is freed.
extern u32 g_heapAllocCount;                  // 0x00EAF02C
// Free function pointer (operator delete).
extern void (*g_free943480)(void *);          // 0x00943480
// 0x008A6900 - StandardHash slot 5: look up a key in the hash table and
// return the entry (or null). Out of batch; the second argument is the
// zero pushed by the caller.
void *LookupRenderState(GuestPtr hash, const char *key, u32 zero);
// Data pointer of a PshString (inline buffer or heap pointer).
const char *PshStringData(const PshString *string);
// 0x005EF420 (symbol map: psh_render_state_release) - when the by-value key
// is non-empty, look it up in the render-state hash and take the resource at
// entry+0x174; destroy the key copy (free when it owns heap storage) and
// reset it to an empty inline string. Returns the resource or null.
// ABI: the 0x18-byte string is passed by value on the stack, ret 4.
void *ReleaseRenderState(PshString key);
}
