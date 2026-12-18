// ---------------------------------------------------------------------------
// d3d10_resource5.h - d3d10-resource group (continuation pass cont-backend5-res).
//
// Classes and globals for the remaining reconstructed bodies. Field offsets are
// guest byte offsets from the lifts (lift/<VA>.c).
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace d3d10_res {

// ---------------------------------------------------------------------------
// Shared float/double constants (values from docs/plans/re: kart-physics.md,
// qr-timing-okao.md, demo-assets.md; roles as used by these bodies)
// ---------------------------------------------------------------------------
extern double g_doubleHalf;                    // 0x00A177D8  0.5
extern double g_doubleDegToRad;                // 0x00A17908  pi/180
extern double g_doubleRingStep;                // 0x00A17748  30.0 degrees
extern double g_doubleFps;                     // 0x00A17738  60.0 frames/s
extern double g_doubleNegOne;                  // 0x00A17868  -1.0
extern double g_doubleTwo;                     // 0x00A176E0  2.0
extern float  g_floatThree;                    // 0x0094677C  3.0

// Render subsystem singletons.
extern GuestPtr g_pSceneRoot;                  // 0x00EAD0B0
extern GuestPtr g_pDrawContext;                // 0x00EAD0B8 the 0x4xx+ draw context
extern GuestPtr g_pDeviceWrapper;              // 0x00EABAA8 D3D10 device wrapper
extern GuestPtr g_pRenderer;                   // 0x00EAF4B0 renderer singleton
extern GuestPtr g_pRendererB4;                 // 0x00EAF4B4 renderer sibling
extern GuestPtr g_pRendererB8;                 // 0x00EAF4B8 renderer sibling

// /GS cookie (compiler prologue/epilogue only).
extern u32 g_securityCookie;                   // 0x00A57ABC

// Heap counter and free import slot (MSVC string/vector teardown).
extern u32 g_heapAllocCount;                   // 0x00EAF02C
extern void (*g_freeHeap)(void *);             // 0x00943480

// ---------------------------------------------------------------------------
// 0x00413010 - generate the ring vertex buffer
// ---------------------------------------------------------------------------
// Source object passed at [esp+4] (EBX): only the ring height and the base
// angle are read.
struct RingSource
{
    u8 pad000[0x50];                          // +0x000..+0x50
    f32 height50;                             // +0x50 ring height (radius scale)
    u8 pad054[0x14];                          // +0x54..+0x68
    f32 angle68;                              // +0x68 base angle in degrees
};

// Output object passed at [esp+8]: the caller owns the buffer slot (it is
// passed by address, so the slot is the object's first dword).
struct RingOutput
{
    GuestPtr buffer;                          // +0x00 created/bound vertex buffer
};

// One 0x18-byte ring vertex; only the first four dwords are ever written.
struct RingVertex18
{
    f32 x;                                    // +0x00
    f32 y;                                    // +0x04
    f32 z;                                    // +0x08
    f32 w;                                    // +0x0C
    u8 pad010[8];                             // +0x10..+0x18 (never written)
};

// D3D10 buffer descriptor and initial data (same shape as the previous pass).
struct BufferDesc
{
    u32 byteWidth;                            // +0x00
    u32 usage;                                // +0x04 (not written here)
    u32 bindFlags;                            // +0x08
    u32 cpuAccess;                            // +0x0C (not written here)
    u32 misc;                                 // +0x10 (not written here)
};
struct SubresourceData
{
    const void *sysMem;                       // +0x00
    u32 pitch;                                // +0x04
    u32 slicePitch;                           // +0x08
};

// D3D10 texture/view descriptors (only the fields these bodies write).
struct Texture2DDesc
{
    u32 width;                                // +0x00
    u32 height;                               // +0x04
    u32 mipLevels;                            // +0x08
    u32 arraySize;                            // +0x0C
    u32 format;                               // +0x10
    u32 sampleCount;                          // +0x14
    u32 sampleQuality;                        // +0x18
    u32 usage;                                // +0x1C
    u32 bindFlags;                            // +0x20
    u32 cpuAccessFlags;                       // +0x24
    u32 miscFlags;                            // +0x28
};
struct ShaderResourceViewDesc
{
    u32 format;                               // +0x00
    u32 viewDimension;                        // +0x04
    u32 mostDetailedMip;                      // +0x08
    u32 mipLevels;                            // +0x0C (not always written)
};

// x87 angle helpers called by 0x00413010 (0x8F1BF4, 0x8F1BFA, 0x8F1C00):
// they consume one angle from the x87 stack and leave one result. Which one
// is sine and which is cosine is not established.
f32 AngleHelper008F1BF4(f32 angle);            // 0x008F1BF4
f32 AngleHelper008F1BFA(f32 angle);            // 0x008F1BFA
f32 AngleHelper008F1C00(f32 angle);            // 0x008F1C00

// 0x00413010 - build 13 0x18-byte ring vertices (0x138 bytes): the first is
// zero in its four named dwords, the other twelve are
// {A(t), B(t), source height, 1.0} with t = i*30 degrees in radians and the
// radius from the base angle. Then create the 0x138-byte vertex buffer
// (bind flags 1) through the device wrapper vtable +0x11C when the output slot
// is empty, or update it through +0x88.
// Original ABI: source at [esp+4] (EBX), output at [esp+8] (ret 8).
void GenerateRingVertices(RingSource *source, RingOutput *out);

// ---------------------------------------------------------------------------
// 0x00412AB0 - rebuild the draw-context render-target vectors
// ---------------------------------------------------------------------------
// The draw context at 0xEAD0B8 owns three vectors and a count:
//   +0x4B0 vector of 0x144-byte slots (the render targets that are drawn),
//   +0x4C0 vector of 0x1A8-byte elements (camera slots),
//   +0x4D0 element count, +0x4D4 vector of 0x144-byte slots.
struct RenderSlot144
{
    u8 pad000[0x10C];                         // +0x000..+0x10C
    GuestPtr view10C;                         // +0x10C first shader resource view
    u8 pad110[4];                             // +0x110..+0x114
    GuestPtr view114;                         // +0x114 second shader resource view
    u8 pad118[0x1D];                          // +0x118..+0x135
    u8 created135;                            // +0x135 created flag
    u8 pad136[2];                             // +0x136..+0x138
    GuestPtr texture138;                      // +0x138 created texture
    u32 width13C;                             // +0x13C
    u32 height140;                            // +0x140
};

struct DrawContext4D0
{
    u8 pad000[0x4B0];                         // +0x000..+0x4B0
    RenderSlot144 *targets4B0;                // +0x4B0 vector begin
    RenderSlot144 *targets4B4;                // +0x4B4 vector end
    RenderSlot144 *targets4B8;                // +0x4B8 vector capacity end
    u8 pad4BC[4];                             // +0x4BC..+0x4C0
    u8 *camera4C0;                            // +0x4C0 vector begin (0x1A8 elements)
    u8 *camera4C4;                            // +0x4C4 vector end
    u8 *camera4C8;                            // +0x4C8 vector capacity end
    u8 pad4CC[4];                             // +0x4CC..+0x4D0
    u32 count4D0;                             // +0x4D0 clamped element count
    u8 *extra4D4;                             // +0x4D4 vector begin (0x144 elements)
    u8 *extra4D8;                             // +0x4D8 vector end
    u8 *extra4DC;                             // +0x4DC vector capacity end
};

// 0x004141B0 / 0x00414260 (reconstructed in cont-backend4-res).
void Vector144Resize(void *vector, u32 count, u32 value);  // 0x004141B0
void Vector1A8Resize(void *vector, u32 count, u32 value);  // 0x00414260
// 0x007A27E0 - resize a 0x144-byte slot vector in place (this ECX, count stack).
void ResizeSlotVector(RenderSlot144 **vector, u32 count);  // 0x007A27E0
// 0x008F9158 - SEH handler installed by the prologue.
void SehHandler008F9158();                     // 0x008F9158

// 0x00412AB0 - clamp the requested count to [0, 0xA] and store it at +0x4D0,
// then rebuild the three vectors: swap each with an empty local and release
// the old storage (element destructors through vtable +0x04 / +0x00, buffer
// through 0x943480), resize the +0x4D4 and +0x4B0 vectors, create a 0x400 x
// 0x400 texture (format 0x2C, bind flags 0x48) and two views per +0x4B0 slot
// (formats 0x2E/0x2D), record the extent and created flag, and resize the
// +0x4C0 camera vector. The three vector roles are not established beyond
// their element sizes.
// Original ABI: count at [esp+4] (ret 4).
void RebuildRenderTargets(u32 requested);



// ---------------------------------------------------------------------------
// 0x00680390 - apply the scaled effect matrix to one slot
// ---------------------------------------------------------------------------
// The slot (this in ECX, moved to ESI).
struct EffectSlot
{
    u8 pad000[4];                            // +0x000..+0x04
    u32 field04;                             // +0x04 handle: passed in ECX to
                                             //       0x6E5900 and used as a
                                             //       record index (stride 0x30)
    GuestPtr object08;                       // +0x08 sub-object owning three
                                             //       interfaces and a flag
    u8 pad00C[0x56C];                         // +0x00C..+0x578
    f32 field578;                            // +0x578 ratio numerator
    f32 field57C;                            // +0x57C ratio denominator
};

// The object at slot+0x08: three interface pointers and a state byte.
struct SlotSubObjects
{
    GuestPtr interface00;                    // +0x00
    GuestPtr interface04;                    // +0x04
    GuestPtr interface08;                    // +0x08
    u8 pad00C[0xC];                           // +0x00C..+0x18
    u8 field18;                              // +0x18 state byte set to 1
};

// One 0x30-byte record of the table at [0xEAEE9C]+0x138.
struct EffectTableRecord30
{
    u8 pad000[0x2C];                          // +0x00..+0x2C
    f32 field2C;                             // +0x2C value scaled into the matrix
};
struct EffectTable
{
    u8 pad000[0x138];                         // +0x000..+0x138
    EffectTableRecord30 *records138;         // +0x138
};
extern GuestPtr g_effectTableEAEE9C;          // 0x00EAEE9C

void FillMatrixSource6E5900(void *handle, void *out);  // 0x006E5900
void BuildMatrix838180(void *source, void *out);       // 0x00838180
u32 *MatrixHelper4188E0(void *a, void *b);              // 0x004188E0 (custom ABI)
void Call847D70(void *object);                          // 0x00847D70 (arg in EAX)

// 0x00680390 - when the slot's +0x08 object exists and the mode argument is 0
// (2 is remapped to 0, anything else returns): call 0x6E5900 on the +0x04
// handle, read the +0x2C float of the 0x30-byte record indexed by it, compute
// the ratio +0x578/+0x57C, build the scale matrix diag(ratio,ratio,ratio,1),
// and pass it to the three interfaces of the +0x08 object (vtable +0xE8,
// +0xE8, +0x5C), storing the ratio at interface00+0x148 and setting +0x18;
// then call the +0x54 slot of the first two interfaces and 0x847D70.
// Original ABI: this in ECX, mode at [esp+4], target object in EDX (ret 4).
void UpdateEffectSlot(EffectSlot *slot, u32 mode, void *target);

// ---------------------------------------------------------------------------
// 0x00410F20 - per-slot float update
// ---------------------------------------------------------------------------
struct FloatSlot
{
    u8 pad000[0x50];                          // +0x000..+0x50
    f32 field50;                             // +0x50 rearranged by the three-way compare
    u8 pad054[0x44];                          // +0x054..+0x98
    f32 field98;                             // +0x98 value compared and decremented
};
struct FloatSlotHost
{
    u8 pad000[0x240];                         // +0x000..+0x240
    GuestPtr begin240;                       // +0x240 0x1C-byte record vector begin
    GuestPtr end244;                         // +0x244 vector end
    u8 pad248[0x140];                         // +0x248..+0x388
    GuestPtr array388;                       // +0x388 eight slot pointers
};
extern GuestPtr g_pRenderObject3AC;           // 0x00EAD0BC the 0x3AC-byte render object
extern double g_doubleFps;                   // 0x00A17738 60.0

void Call410E40(FloatSlot *slot, f32 value);  // 0x00410E40

// 0x00410F20 - when the flags table pointer is non-null, every 0x1C-byte record
// of the vector at host+0x240 whose +0x14 index is <= 0x3F gets the table byte
// [+0x14+4+index] copied to record+0x18. Then for each of the eight slots at
// host+0x388: when non-null and its +0x98 compares above zero, subtract
// value/60.0 from +0x98, rearrange +0x50 with a three-way x87 compare, store
// +0x98 back and call 0x410E40(slot, value).
// Original ABI: flags table in EDX, value at [esp+4] (ret 4).
// Note: the x87 block's operand order is not fully established: the
// comparisons are recorded as their flag tests (0x41 pair idiom, 0x5 parity).
void UpdateSlotFloats(f32 value, const u8 *flags);

// ---------------------------------------------------------------------------
// 0x0073FD80 - effect parameter setup
// ---------------------------------------------------------------------------
struct EffectCaller
{
    u8 pad000[0x25AC];                        // +0x0000..+0x25AC
    u32 field25AC;                           // +0x25AC
    u32 field25B0;                           // +0x25B0
    u8 pad25B4[0x18CD50 - 0x25B4];            // +0x25B4..+0x18CD50
    u8 field18CD50;                          // +0x18CD50 enable byte
};
struct EffectHost4478
{
    u8 pad000[0x1061C];                       // +0x00000..+0x1061C
    u32 field1061C;                          // +0x1061C cleared
    GuestPtr field10620;                    // +0x10620
};
struct EffectHost447C
{
    u8 pad000[0x1061C];                       // +0x00000..+0x1061C
    u32 field1061C;                          // +0x1061C cleared
};
struct ParameterState
{
    u8 pad00000[0x107DC];                    // +0x00000..+0x107DC
    u32 field107DC;                          // +0x107DC
    u8 pad107E0[0x9F0];                       // +0x107E0..+0x111D0
    u32 field111D0;                          // +0x111D0
};

// Scene root fields used by 0x0073FD80.
struct SceneRoot73FD
{
    u8 pad0000[0x4468];                       // +0x0000..+0x4468
    GuestPtr field4468;                      // +0x4468 parameter host
    u8 pad446C[0xC];                          // +0x446C..+0x4478
    GuestPtr field4478;                      // +0x4478 resource host
    GuestPtr field447C;                      // +0x447C resource host
    u8 pad4480[0xFE1];                        // +0x4480..+0x5E61
    u8 field5E61;                            // +0x5E61 enable byte
    u8 pad5E62[2];                            // +0x5E62..+0x5E64
    u32 field5E64;                           // +0x5E64 source triple
    u32 field5E68;                           // +0x5E68
    u32 field5E6C;                           // +0x5E6C
    u8 pad5E70[0x8C];                         // +0x5E70..+0x5EFC
    f32 field5EFC;                           // +0x5EFC cached float
};

void Call410280(u32 index);                   // 0x00410280
void Call418CD0(void *object);                 // 0x00418CD0 (this ECX)
void Call8F1A20();                             // 0x008F1A20 (float->int, x87 arg)
void Call740420(EffectCaller *caller);         // 0x00740420
void Call410F20(s32 converted, void *data);     // 0x00410F20 (int arg, EDX table)

// 0x0073FD80 - effect parameter setup on the scene root:
// when the caller's +0x18CD50 byte is set: run 0x410280 for the eight 0x68-byte
// records, run the +0x30 slot of the +0x447C host, clear its +0x1061C, set
// root+0x5E61, create the texture/views (0x418CD0) on +0x4478, clamp the
// cached +0x5EFC to [0.0, 3.0] (0x94677C) into +0x111D0 of the +0x4468 host
// and into +0x107DC of +0x447C, copy the triple at [0xEAF4B8]+0x4C4 into
// +0x5E64..+0x5E6C, call 0x740420(caller) and 0x410F20 with the int conversion
// of the float argument (0x8F1A20) against the caller's +0x25AC/+0x25B0 data.
// When the byte is clear: run the +0x30 slot, clear +0x1061C, set +0x5E61=0
// and run the +0x04 slot of [root+0x4478]+0x10620.
// Original ABI: caller at [esp+4], float at [esp+8] (ret 8).
void SetupEffectParameters73FD80(EffectCaller *caller, f32 value);

// 0x0060FA30 - the same effect-parameter setup with a different caller:
// no +0x18CD50 gate, caller update 0x60F820, and the index data at
// +0xC7880/+0xC7884 instead of +0x25AC/+0x25B0.
struct EffectCaller60
{
    u8 pad0000[0xC7880];                     // +0x00000..+0xC7880
    u32 fieldC7880;                          // +0xC7880 index table present
    u32 fieldC7884;                          // +0xC7884 index table
};
void Call60F820(EffectCaller60 *caller);      // 0x0060F820

// 0x0060FA30 - effect parameter setup (see 0x0073FD80 for the shared body):
// run 0x410280 for the eight records, run the +0x30 slot of +0x447C, clear
// +0x1061C, set +0x5E61, create the texture (0x418CD0), clamp the cached
// +0x5EFC into [0.0, 3.0] into +0x111D0 and +0x107DC, copy the triple from
// [0xEAF4B8]+0x4C4, call 0x60F820(caller), then 0x410F20 with the int
// conversion of the float argument and the caller's +0xC7880/+0xC7884 data.
// Original ABI: caller at [esp+4], float at [esp+8] (ret 8).
void SetupEffectParameters60FA30(EffectCaller60 *caller, f32 value);


// ---------------------------------------------------------------------------
// 0x0042AC40 - build one 0x48-byte projection record
// ---------------------------------------------------------------------------
struct FloatRecordOwner
{
    u8 pad000[8];                             // +0x00..+0x08
    s32 count08;                             // +0x08 record count
    u8 pad00C[8];                             // +0x0C..+0x14
    GuestPtr output14;                       // +0x14 destination record
};
// The projection source at 0xEC29C0: two dimensions.
struct ProjectionSource
{
    u8 pad000[4];                             // +0x00..+0x04
    s32 width04;                             // +0x04
    s32 height08;                            // +0x08
};
extern GuestPtr g_projectionEC29C0;           // 0x00EC29C0
struct ProjectionRecord48
{
    f32 field00;                             // +0x00
    f32 field04;                             // +0x04
    f32 field08;                             // +0x08
    f32 field0C;                             // +0x0C (never written)
    f32 field10;                             // +0x10 (never written)
    f32 field14;                             // +0x14
    f32 field18;                             // +0x18
    f32 field1C;                             // +0x1C
    f32 field20;                             // +0x20 (never written)
    f32 field24;                             // +0x24 (never written)
    f32 field28;                             // +0x28
    f32 field2C;                             // +0x2C
    f32 field30;                             // +0x30
    f32 field34;                             // +0x34 (never written)
    f32 field38;                             // +0x38 (never written)
    f32 field3C;                             // +0x3C
    f32 field40;                             // +0x40
    f32 field44;                             // +0x44
};

// 0x0042AC40 - when the owner's +0x08 count is positive: halve the two
// dimensions of 0xEC29C0 (sign-corrected), convert them with fild, and build
// the 0x48-byte record at owner+0x14 with a 19-value x87 chain over the
// halves and the two integer arguments. Only the fields listed above are
// written; the others keep their previous content. Original ABI: owner in EAX,
// two integer arguments on the stack (ret 8).
void BuildProjectionRecord(FloatRecordOwner *owner, s32 arg8, s32 argC);
} // namespace d3d10_res
