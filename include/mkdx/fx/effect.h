// effect.h - fx batch B14-fx, group `effect`
// Layout of the group's guest classes: see types.h (generated from the
// full-1141 corpus). Reconstructed functions are declared here.
#pragma once

#include "types.h"

namespace mkdx::fx {


// LIKELY view of the object read by 0x0066A6F0 / 0x0066A710: only the two
// floats at +0xE0/+0xE4 are proven (summed, then compared against a double
// constant). The real class is not established.
struct EffectTimeView {
    uint8_t _reserved_00[0xE0];  // +0x00..0xE0
    float field_E0;             // +0xE0 LIKELY
    float field_E4;             // +0xE4 LIKELY
};

// LIKELY view of the object indexed by 0x00864420: +0x310 holds a signed
// slot count and +0x3E0 an array of 8-byte {table, values} pairs. Only those
// offsets are proven; the real class is not established.
struct EffectLookupEntry {
    void *table;                 // +0x0
    void *values;                // +0x4
};

struct EffectLookupTable {
    uint8_t _reserved_00[0x310];      // +0x00..0x310
    int32_t count_310;              // +0x310 LIKELY signed slot count
    uint8_t _reserved_314[0xCC];      // +0x314..0x3E0
    EffectLookupEntry entries_3E0[1]; // +0x3E0 LIKELY, count_310 entries
};

// LIKELY view of the object switched on by 0x00847560: three alternative
// value slots at +0x10/+0x14/+0x18 and a destination at +0x9C. Only those
// offsets are proven; the real class is not established.
struct EffectSelectorView {
    uint8_t _reserved_00[0x10];      // +0x00..0x10
    void *field_10;                 // +0x10 LIKELY
    void *field_14;                 // +0x14 LIKELY
    void *field_18;                 // +0x18 LIKELY
    uint8_t _reserved_1C[0x80];      // +0x1C..0x9C
    void *field_9C;                 // +0x9C LIKELY
};



// LIKELY view of the object gated by 0x005D3A80: only +0x50 (state),
// +0xE8 (mode) and +0x10C (byte flag) are proven. Real class not established.
struct EffectGateView {
    uint8_t _reserved_00[0x50];      // +0x00..0x50
    uint32_t field_50;              // +0x50 LIKELY state selector
    uint8_t _reserved_54[0x94];      // +0x54..0xE8
    uint32_t field_E8;              // +0xE8 LIKELY mode compared against 1
    uint8_t _reserved_EC[0x10];      // +0xEC..0xFC
    uint8_t field_FC;              // +0xFC LIKELY byte flag
    uint8_t _reserved_FD[0xF];       // +0xFD..0x10C
    uint8_t field_10C;              // +0x10C LIKELY byte flag
};

// LIKELY view of the object indexed by 0x00864750: a signed slot count at
// +0x314 and 12-byte entries at +0x420. Only those offsets are proven.
struct EffectLookupEntry3 {
    void *table;                 // +0x0
    void *values;                // +0x4
    void *mask;                  // +0x8
};

struct EffectLookupTable3 {
    uint8_t _reserved_00[0x314];      // +0x00..0x314
    int32_t count_314;             // +0x314 LIKELY signed slot count
    uint8_t _reserved_318[0x108];     // +0x318..0x420
    EffectLookupEntry3 entries_420[1]; // +0x420 LIKELY, count_314 entries
};

// Wider view of the renderer vtable for 0x00419550: slot +0x60 is called there
// with four arguments (count, state array, depth target) and slot +0x78 with
// three (count, viewport). EffectViewportRect's layout is proven only by the
// stores in that function; the depth range sits after the four bounds.
struct EffectViewportRect {
    int32_t left;     // +0x0
    int32_t top;      // +0x4
    int32_t width;    // +0x8
    int32_t height;   // +0xC
    float min_depth;  // +0x10
    float max_depth;  // +0x14
};

struct EffectRendererVtableCascade {
    uint8_t _reserved_00[0x60];      // +0x00..0x60
    void (*slot_60)(uint32_t self, int32_t count, uint32_t *state,
                    uint32_t depth_target);                    // +0x60
    uint8_t _reserved_64[0x14];      // +0x64..0x78
    void (*slot_78)(uint32_t self, uint32_t count, void *viewport); // +0x78
};

// LIKELY view of the cascade cache at [0xEAF4B0], restricted to the offsets
// 0x00419550 proves. The element layout is opaque here (the cache is filled
// elsewhere), so the two fixed slots are byte anchors, not typed objects.
struct EffectCascadeCache {
    uint8_t _reserved_000[0x9F0];   // +0x00..0x9F0
    uint8_t slot_9F0;              // +0x9F0 LIKELY element for indices 0/1
    uint8_t _reserved_9F1[0x34F];   // +0x9F1..0xD40
    uint8_t slot_D40;              // +0xD40 LIKELY element on the float match
    uint8_t _reserved_D41[0x1A7];   // +0xD41..0xEE8
    uint32_t element_EE8;          // +0xEE8 selected element pointer LIKELY
    uint32_t index_EEC;            // +0xEEC current index
    float compare_EF0;             // +0xEF0 compared against 0.0
    uint8_t _reserved_EF4[8];       // +0xEF4..0xEFC
    uint32_t requested_EFC;        // +0xEFC index the element was requested for
    uint8_t mode_F00;              // +0xF00 LIKELY mode byte
};

// MSVC std::string (0x1C bytes): 16-byte buffer, size at +0x10, capacity at
// +0x14. Proven by the capacity >= 0x10 tests and the buffer pointer reads.
struct GuestString {
    char buffer_0[0x10];
    uint32_t size_10;
    uint32_t capacity_14;
};

// LIKELY view of the owner object 0x0040D830 fills: only the eight dwords at
// +0x44AC are proven (copied from the source block).
struct MaterialAnimParamOwner {
    uint8_t _reserved_00[0x44AC];
    uint32_t data_44AC[8];   // +0x44AC LIKELY 32-byte record
};

// LIKELY view of the object 0x008DE850 walks: a vtable-carrying member with a
// context pointer, an iterator object, a cached key and a callback pair.
// Only the offsets below are proven; the real class is not established.
struct EffectMemberView;

struct EffectMemberVtable {
    uint8_t _reserved_00[0x68];      // +0x00..0x68
    uint32_t (*slot_68)(uint32_t self, uint32_t *out); // +0x68
    uint8_t _reserved_6C[0x50];      // +0x6C..0xBC
    void (*slot_BC)(uint32_t self, uint32_t *out);     // +0xBC
};

struct EffectUpdateEntry {
    uint32_t key_0;      // +0x0 compared against the range and the cached key
    uint32_t value_4;    // +0x4 compared against the slot 0x68 result
    uint32_t payload_8;  // +0x8 byte offset of the element inside the array
    uint32_t field_C;    // +0xC unused by 0x008DE850
};

struct EffectUpdateContext {
    uint8_t _reserved_00[0xA8];      // +0x00..0xA8
    uint32_t range_Begin_A8;       // +0xA8 LIKELY lower key bound
    uint32_t range_End_AC;         // +0xAC LIKELY upper key bound
    uint8_t _reserved_B0[0x18];      // +0xB0..0xC8
    uint32_t count_C8;            // +0xC8 LIKELY signed count in the lift
    EffectUpdateEntry *entries_CC; // +0xCC LIKELY 16-byte entries
};

struct EffectMemberView {
    EffectMemberVtable *vtable_0; // +0x0
    uint32_t field_4;           // +0x4 passed as the last callback argument
    uint8_t _reserved_8[0x28];      // +0x8..0x30
    EffectUpdateContext *context_30; // +0x30
    uint32_t iterator_34;      // +0x34 object with a vtable
    uint8_t _reserved_38[0x144];     // +0x38..0x17C
    uint32_t currentKey_17C;    // +0x17C cached key
    uint32_t callback_180;      // +0x180 LIKELY callback function
    uint32_t callbackArg_184;   // +0x184 first callback argument
};

// LIKELY view of the state object written by 0x005EDFF0 and 0x008A62D0:
// only +0x4, +0x8 and +0x54 are proven. Real class not established.
struct EffectStateView {
    uint32_t field_0;              // +0x0 (untouched)
    void *field_4;                // +0x4 LIKELY source resource
    void *field_8;                // +0x8 LIKELY created handle
    uint8_t _reserved_C[0x48];       // +0x0C..0x54
    uint32_t field_54;             // +0x54 LIKELY state code
};

// LIKELY view of the resource object 0x008A62D0 marks: only the flag byte
// at +0x9 is proven (bit 0 tested and set).
struct EffectResourceObj {
    uint8_t _reserved_00[9];         // +0x00..0x09
    uint8_t flags_9;               // +0x09 LIKELY
};

// LIKELY view of the array owner cleared by 0x0086ACB0: pointer at +0x58,
// signed count at +0x5C, state at +0x60. Only those offsets are proven.
struct EffectArrayView {
    uint8_t _reserved_00[0x58];      // +0x00..0x58
    void *array_58;                // +0x58 LIKELY element array
    int32_t count_5C;              // +0x5C LIKELY element count
    uint32_t field_60;             // +0x60 LIKELY
};

// LIKELY view of the render-state object 0x00419B80 reads and writes: only
// the four slot dwords, the byte at +0x44 and the published slot at +0xA0
// are proven. Real class not established.
struct RenderMrtState {
    uint8_t _reserved_00[0x28];      // +0x00..0x28
    uint32_t field_28;             // +0x28 LIKELY
    uint32_t field_2C;             // +0x2C LIKELY
    uint32_t field_30;             // +0x30 LIKELY
    uint32_t field_34;             // +0x34 LIKELY
    uint8_t _reserved_38[0xC];       // +0x38..0x44
    uint8_t flag_44;              // +0x44 LIKELY
    uint8_t _reserved_45[0x5B];      // +0x45..0xA0
    uint32_t current_A0;           // +0xA0 LIKELY current MRT slot
};

// LIKELY view of the iteration source of 0x0086AC40: base at +0x2C,
// signed count at +0x30.
struct EffectIterView {
    uint8_t _reserved_00[0x2C];      // +0x00..0x2C
    void *array_2C;               // +0x2C LIKELY id array
    int32_t count_30;             // +0x30 LIKELY signed count
};

// LIKELY view of the mask argument of 0x0086AC40 (only +0x1C is proven).
struct EffectMaskView {
    uint8_t _reserved_00[0x1C];      // +0x00..0x1C
    uint32_t field_1C;             // +0x1C LIKELY
};

// LIKELY view of the collection target of 0x0086AC40: selector at +0x10 and
// a {data, count} vector at +0x38.
struct EffectVector {
    uint32_t *data;              // +0x0
    uint32_t count;              // +0x4
};

struct EffectVectorView {
    uint8_t _reserved_00[0x10];      // +0x00..0x10
    uint32_t field_10;             // +0x10 LIKELY
    uint8_t _reserved_14[0x24];      // +0x14..0x38
    EffectVector vector_38;        // +0x38 LIKELY
};

// LIKELY view of the array owner cleared by 0x0086AFB0: pointer at +0x138,
// signed count at +0x13C, state at +0x140. Only those offsets are proven.
struct EffectArrayView2 {
    uint8_t _reserved_00[0x138];     // +0x00..0x138
    void *array_138;              // +0x138 LIKELY element array
    int32_t count_13C;            // +0x13C LIKELY element count
    uint32_t field_140;           // +0x140 LIKELY
};

// LIKELY view of the parameter-set object 0x0076E260 reads: only +0x48 is
// proven (pointer to the slot block). Real class not established.
struct EffectParamSet {
    uint8_t _reserved_00[0x48];      // +0x00..0x48
    void *field_48;               // +0x48 LIKELY slot block
};

// LIKELY view of the slot block: three object pointers and a flag byte.
struct EffectParamSlot {
    void *object_00;             // +0x0 LIKELY
    void *object_04;             // +0x4 LIKELY
    void *object_08;             // +0x8 LIKELY
    uint8_t _reserved_0C[0xD];       // +0x0C..0x19
    uint8_t flag_19;              // +0x19 LIKELY
};

// LIKELY view of the object 0x008A8690 writes: only +0x1F0 is proven.
struct EffectHolder {
    uint8_t _reserved_00[0x1F0];     // +0x00..0x1F0
    uint32_t field_1F0;           // +0x1F0 LIKELY
};

// LIKELY view of the ring owner read by 0x005DA320: base pointer/counter at
// +0x98 and slot count at +0x9C. Real class not established.
struct EffectRingView {
    uint8_t _reserved_00[0x98];      // +0x00..0x98
    uint32_t base_98;              // +0x98 LIKELY
    uint32_t count_9C;             // +0x9C LIKELY
};

// LIKELY view of the cursor 0x005DA320 advances: xorshift128 state at
// +0x0..+0xC and the advance flag byte at +0x10.
struct EffectRingCursor {
    uint32_t state_0;              // +0x0 LIKELY
    uint32_t state_4;              // +0x4 LIKELY
    uint32_t state_8;              // +0x8 LIKELY
    uint32_t state_C;              // +0xC LIKELY
    uint8_t advance_10;            // +0x10 LIKELY
};

// LIKELY view of the object 0x005D3A10 also reads: byte +0x130 is proven
// there (bit 0 forces a true predicate); 005D3AD0 additionally reads the mode
// byte at +0x100. Real class not established.
struct EffectGateOwner {
    uint8_t _reserved_00[0x100];     // +0x00..0x100
    uint8_t byte_100;             // +0x100 LIKELY mode byte compared against 1
    uint8_t _reserved_101[0x2F];     // +0x101..0x130
    uint8_t flags_130;             // +0x130 LIKELY
};

// LIKELY view of the record state 005D3AD0 advances: a float accumulator at
// +0x0, two signed bounds at +0x4/+0x8, a countdown at +0xC and a float scale
// at +0x10. Only those five offsets are proven.
struct EffectRecordState {
    float field_0;               // +0x0 float accumulator
    int32_t field_4;            // +0x4 advanced by the delta
    int32_t field_8;            // +0x8 upper bound of field_4
    int32_t field_C;            // +0xC countdown / ring slot
    float field_10;             // +0x10 multiplied by the rate
};

// LIKELY view of the rate source 005D3AD0 reads (one float at +0x18).
struct EffectRateView {
    uint8_t _reserved_00[0x18];      // +0x00..0x18
    float field_18;              // +0x18
};

// LIKELY view of the ring owner 005D3AD0 drives: +0x7C and +0x90 gate the
// work, +0x88 is the idiv divisor, and 005DA320 reads the ring through the
// EffectRingView overlay at +0x98 (base) / +0x9C (count).
struct EffectRingOwner {
    uint8_t _reserved_00[0x7C];      // +0x00..0x7C
    int32_t field_7C;            // +0x7C LIKELY compared against 0
    uint8_t _reserved_80[8];         // +0x80..0x88
    int32_t divisor_88;         // +0x88 LIKELY idiv divisor
    uint8_t _reserved_8C[4];         // +0x8C..0x90
    uint8_t byte_90;             // +0x90 LIKELY
};

// LIKELY view of the {value,value,value} triples compared by 0x005D3A10 at
// +0x0/+0x4 (second argument) and +0x4/+0x8 (stack argument). Signed.
struct EffectRange {
    int32_t value_0;              // +0x0 LIKELY
    int32_t value_4;              // +0x4 LIKELY
    int32_t value_8;              // +0x8 LIKELY
};

// LIKELY view of the callback embedded at +0x64 of the objects read by
// 007E1EC0: only the vtable slots at +0x14 (5) and +0x20 (8) are proven.
struct EffectCallback {
    virtual int slot_08(uint32_t id);                    // vtable +0x20
    virtual void slot_05(uint32_t id, uint32_t value);   // vtable +0x14
};

struct EffectCallbackHost {
    uint8_t _reserved_00[0x64];      // +0x00..0x64
    EffectCallback callback_64;     // +0x64 LIKELY
    uint8_t _reserved_68[0x4D];      // +0x68..0xB5
    uint8_t byte_B5;              // +0xB5 LIKELY
};

// LIKELY view of the object updated by 007E1EC0: only the callback pointers
// at +0xC0/+0xC8 and the three state fields at +0xD8..+0xE0 are proven.
struct EffectUpdateView {
    uint8_t _reserved_00[0xC0];      // +0x00..0xC0
    EffectCallbackHost *field_C0;  // +0xC0 LIKELY
    EffectCallbackHost *field_C8;  // +0xC8 LIKELY
    uint8_t _reserved_CC[0xC];       // +0xCC..0xD8
    uint32_t field_D8;             // +0xD8 LIKELY
    float field_DC;               // +0xDC LIKELY
    uint8_t field_E0;             // +0xE0 LIKELY
};

// LIKELY view of the singleton at [0xEAEE6C] touched by 007E1EC0: only the
// pointer at +0x1C and the dword at its +0x3C are proven.
struct EffectSingletonInner {
    uint8_t _reserved_00[0x3C];      // +0x00..0x3C
    uint32_t field_3C;             // +0x3C LIKELY
};

struct EffectSingleton {
    uint8_t _reserved_00[0x1C];      // +0x00..0x1C
    EffectSingletonInner *field_1C; // +0x1C LIKELY
};

// LIKELY view of the object released by 0086AEF0: a tracked pointer array at
// +0x65C with its signed count at +0x660, and three block fields.
struct EffectOwnerBlockView {
    uint8_t _reserved_00[0x650];     // +0x00..0x650
    uint32_t field_650;           // +0x650 LIKELY
    uint32_t field_654;           // +0x654 LIKELY
    uint32_t field_658;           // +0x658 LIKELY
    struct EffectArrayView2 **array_65C; // +0x65C LIKELY
    int32_t count_660;            // +0x660 LIKELY signed
    uint32_t field_664;           // +0x664 LIKELY
};

// LIKELY view of the vtable slots 006EE160 calls: +0x108 returns a float,
// +0x10C takes one dword and returns a double (x87 st0).
struct EffectMethodVtable {
    uint8_t _reserved_00[0x108];     // +0x00..0x108
    float (*get_value_108)(void *self);                // +0x108
    double (*get_scale_10C)(void *self, uint32_t arg); // +0x10C
};

// LIKELY view of the object 006EE160 binds: vtable at +0, payload fields.
struct EffectMethodView {
    EffectMethodVtable *vtable_0;  // +0x0 LIKELY
    uint8_t _reserved_04[0x6C];      // +0x04..0x70
    uint32_t field_70;            // +0x70 LIKELY
    uint8_t _reserved_74[8];         // +0x74..0x7C
    uint32_t field_7C;            // +0x7C LIKELY
    uint8_t _reserved_80[0x2C];      // +0x80..0xAC
    float scale_AC;              // +0xAC LIKELY
    float scale_B0;              // +0xB0 LIKELY
    float scale_B4;              // +0xB4 LIKELY
    uint8_t _reserved_B8[0xC];       // +0xB8..0xC4
    float field_C4;              // +0xC4 LIKELY
    uint8_t _reserved_C8[0x12C];     // +0xC8..0x1F4
    uint32_t field_1F4;           // +0x1F4 LIKELY
};

// LIKELY views for the surface descriptor filled by 0086F620. Only the
// structure of the code is proven; the class identities are not.
struct EffectRect {
    int32_t left;   // +0x0
    int32_t top;    // +0x4
    int32_t right;  // +0x8
    int32_t bottom; // +0xC
};

struct EffectRectProviderVtable {
    uint8_t _reserved_00[0x1C];      // +0x00..0x1C
    void (*get_rect_1C)(void *self, EffectRect *rect); // +0x1C
};

struct EffectRectProvider {
    EffectRectProviderVtable *vtable_0; // +0x0
};

struct EffectSurfaceInfo {
    uint32_t field_0;              // +0x0
    uint32_t field_4;              // +0x4
    EffectRectProvider *field_8;   // +0x8
};

struct EffectSurfaceDesc {
    uint32_t width_0;             // +0x0
    uint32_t height_4;            // +0x4
    uint32_t field_8;              // +0x8
    uint32_t field_C;              // +0xC
    uint32_t format_10;           // +0x10
    uint32_t field_14;            // +0x14
    uint32_t field_18;            // +0x18
};

// Placeholder for the unused `this` of 0086F620 (only moved to EDI).
struct EffectDisplayRequest {
    uint8_t _reserved_00[4];         // +0x00..0x04
};

// LIKELY view of the display-manager object 0086F620 obtains first; the
// helper 0086DFC0 turns it plus a request into an EffectSurfaceInfo.
struct EffectSurface {
    uint8_t _reserved_00[4];         // +0x00..0x04
};

// Wider LIKELY view of the object 00869D90 clears (the corpus view only
// covers +0x58..+0x60): four {pointer, count, state} triples.
struct EffectArrayFullView {
    uint8_t _reserved_00[0x14];      // +0x00..0x14
    void *array_14;               // +0x14 LIKELY
    int32_t count_18;            // +0x18 LIKELY signed
    uint32_t field_1C;            // +0x1C LIKELY
    void *array_20;               // +0x20 LIKELY
    int32_t count_24;            // +0x24 LIKELY signed
    uint32_t field_28;            // +0x28 LIKELY
    void *array_2C;               // +0x2C LIKELY
    int32_t count_30;            // +0x30 LIKELY signed
    uint32_t field_34;            // +0x34 LIKELY
    uint8_t _reserved_38[0x20];      // +0x38..0x58
    void *array_58;               // +0x58 LIKELY
    int32_t count_5C;            // +0x5C LIKELY signed
    uint32_t field_60;            // +0x60 LIKELY
};

// LIKELY views for 0086ABA0. The COM object is [arg + 4]; only vtable slot
// +0x2C is proven.
struct EffectComVtable {
    uint8_t _reserved_00[0x28];      // +0x00..0x28
    int32_t (*submit_28)(void *self, uint32_t obj, uint32_t a0, uint32_t a1,
                          uint32_t a2, uint32_t a3, uint32_t a4, uint32_t item); // +0x28
    int32_t (*process_2C)(void *self, uint32_t obj, uint32_t a0, uint32_t a1,
                          uint32_t item, uint32_t a2, uint32_t entry, uint32_t zero); // +0x2C
    int32_t (*submit_30)(void *self, uint32_t obj, uint32_t a0, uint32_t a1,
                          uint32_t a2, uint32_t a3, uint32_t item); // +0x30
};

struct EffectComObj {
    EffectComVtable *vtable_0;     // +0x0
};

struct EffectJobArg {
    uint32_t field_0;             // +0x0
    EffectComObj *field_4;        // +0x4
};

struct EffectPair {
    uint32_t first;               // +0x0
    uint32_t second;              // +0x4
};

struct EffectJobView {
    uint32_t field_0;             // +0x0
    uint32_t field_4;             // +0x4
    uint32_t field_8;             // +0x8
    uint32_t field_C;             // +0xC
    uint32_t field_10;            // +0x10
    void *array_14;               // +0x14
    int32_t count_18;            // +0x18
    uint32_t field_1C;            // +0x1C
    void *array_20;               // +0x20
    int32_t count_24;            // +0x24
    uint32_t field_28;            // +0x28
    void *array_2C;               // +0x2C
    int32_t count_30;            // +0x30
    uint32_t field_34;            // +0x34
    void *array_38;               // +0x38
    int32_t count_3C;            // +0x3C
    uint32_t field_40;            // +0x40
    EffectPair *vector_44;        // +0x44
    int32_t count_48;            // +0x48
    uint32_t field_4C;            // +0x4C
    uint32_t field_50;            // +0x50 LIKELY owner set by 0086A710
    uint32_t field_54;            // +0x54 LIKELY mask set by 0086A710
};

// LIKELY views for the resource-blob fixup 008A5BF0: `in` is a blob whose
// self-relative offsets are at +0x20/+0x28/+0x30/+0x38/+0x40/+0x48 with
// counts at +0x2C/+0x34; `out` records the absolute base and derived pointers.
struct EffectResourceIn {
    uint8_t _reserved_00[0x20];      // +0x00..0x20
    uint32_t field_20;            // +0x20 LIKELY
    uint8_t _reserved_24[4];         // +0x24..0x28
    uint32_t field_28;            // +0x28 LIKELY
    uint32_t count_2C;            // +0x2C LIKELY
    uint32_t field_30;            // +0x30 LIKELY
    uint32_t count_34;            // +0x34 LIKELY
    uint32_t field_38;            // +0x38 LIKELY
    uint8_t _reserved_3C[4];         // +0x3C..0x40
    uint32_t field_40;            // +0x40 LIKELY
    uint8_t _reserved_44[4];         // +0x44..0x48
    uint32_t field_48;            // +0x48 LIKELY
};

struct EffectResourceOut {
    uint32_t field_0;             // +0x0
    EffectResourceIn *field_4;     // +0x4
    uint32_t field_8;             // +0x8
    uint32_t field_C;             // +0xC
    uint32_t field_10;            // +0x10
    uint32_t field_14;            // +0x14
    uint32_t field_18;            // +0x18
    uint32_t field_1C;            // +0x1C
};

// LIKELY views for the item validation 004D6DF0.
struct EffectTypeObj {
    uint32_t type_0;             // +0x0 LIKELY type code
};

struct EffectItemSource {
    uint8_t _reserved_00[0x10];      // +0x00..0x10
    uint32_t count_10;            // +0x10 LIKELY
    EffectTypeObj **array_14;      // +0x14 LIKELY
};

struct EffectItemCheckView {
    uint8_t _reserved_00[4];         // +0x00..0x04
    EffectItemSource *field_4;     // +0x4 LIKELY
    uint8_t _reserved_08[0x10];      // +0x08..0x18
    int16_t *indices_18;          // +0x18 LIKELY
    uint8_t _reserved_1C[0xB0];      // +0x1C..0xCC
    uint32_t field_CC;            // +0xCC LIKELY base offset
};

// LIKELY view of one 0xF8-byte render slot initialised by 00486600. Only the
// written offsets are named; the slot base is the loop's pointer minus 4.
struct EffectRenderSlot {
    uint32_t field_0;             // +0x0
    uint32_t field_4;             // +0x4
    uint32_t field_8;             // +0x8
    uint8_t _reserved_C[0x10];       // +0xC..0x1C
    uint32_t field_1C;            // +0x1C
    uint32_t field_20;            // +0x20
    uint32_t field_24;            // +0x24
    uint32_t field_28;            // +0x28
    uint32_t field_2C;            // +0x2C
    uint8_t byte_30;             // +0x30
    uint32_t field_31;            // +0x31
    uint8_t _reserved_35[3];         // +0x35..0x38
    uint32_t field_38;            // +0x38
    uint32_t field_3C;            // +0x3C
    uint32_t field_40;            // +0x40
    uint8_t _reserved_44[0xB4];      // +0x44..0xF8
};

// LIKELY view of the object 00486600 initialises: the post-effect state block
// at +0x67C..+0x6B8 is proven; the slot array at +0xB8 is modelled in code.
struct EffectPostStateView {
    uint8_t _reserved_00[0x67C];     // +0x00..0x67C
    uint32_t field_67C;           // +0x67C
    uint32_t field_680;           // +0x680
    uint32_t field_684;           // +0x684
    uint32_t field_688;           // +0x688
    uint32_t field_68C;           // +0x68C
    uint32_t field_690;           // +0x690
    uint32_t field_694;           // +0x694
    uint32_t field_698;           // +0x698
    uint32_t field_69C;           // +0x69C
    uint32_t field_6A0;           // +0x6A0
    uint32_t field_6A4;           // +0x6A4
    uint32_t field_6A8;           // +0x6A8
    uint8_t _reserved_6AC[8];        // +0x6AC..0x6B4
    uint16_t field_6B4;           // +0x6B4
    uint8_t _reserved_6B6[2];        // +0x6B6..0x6B8
    uint32_t field_6B8;           // +0x6B8
};

// LIKELY views of the renderer singleton [0xEABAA8] vtable slots used by the
// effect render-state methods (0041DA80, 0041E240, 00420E00, 00420ED0).
struct EffectRendererVtable {
    uint8_t _reserved_00[0x2C];      // +0x00..0x2C
    void (*slot_2C)(uint32_t self, uint32_t layer);                          // +0x2C
    uint8_t _reserved_30[0x30];      // +0x30..0x60
    void (*slot_60)(uint32_t self, int32_t count, void *state);              // +0x60
    uint8_t _reserved_64[0x10];      // +0x64..0x74
    void (*slot_74)(uint32_t self, uint32_t value);                          // +0x74
    void (*slot_78)(uint32_t self, uint32_t a, EffectRect *rect, uint32_t b); // +0x78
    uint8_t _reserved_7C[0x10];      // +0x7C..0x8C
    void (*slot_8C)(uint32_t self, uint32_t target, float *color);           // +0x8C
    void (*slot_90)(uint32_t self, uint32_t target, uint32_t a, float f, uint32_t b); // +0x90
};

// LIKELY view of the render-state singleton [0xEAF49C]: the selected cascade
// targets at +0x10..+0x18, the current target at +0x9C and a flag at +0xB4.
struct EffectRenderState {
    uint8_t _reserved_00[0x10];      // +0x00..0x10
    uint32_t field_10;            // +0x10 LIKELY
    uint32_t field_14;            // +0x14 LIKELY
    uint32_t field_18;            // +0x18 LIKELY
    uint8_t _reserved_1C[0x80];      // +0x1C..0x9C
    uint32_t field_9C;            // +0x9C LIKELY
    uint8_t _reserved_A0[0x14];      // +0xA0..0xB4
    uint32_t field_B4;            // +0xB4 LIKELY
};

// LIKELY view of the effect vtable slots used: +0x28 on the shadow effect.
struct EffectShadowVtable {
    uint8_t _reserved_00[0x28];      // +0x00..0x28
    void (*slot_28)(void *self);                            // +0x28
};

// LIKELY view of the pass object vtable slots used by 0041E240.
struct EffectPassVtable {
    uint8_t _reserved_00[0x10];      // +0x00..0x10
    uint32_t (*slot_10)(void *self, uint32_t arg);          // +0x10
};

struct EffectPassVtable2 {
    uint8_t _reserved_00[0x1C];      // +0x00..0x1C
    void (*slot_1C)(uint32_t self, uint32_t arg);           // +0x1C
};

// LIKELY view of the pass vtable slot 00838BC0 calls: +0x4 fills a 2-dword
// descriptor.
struct EffectPassVtable3 {
    uint8_t _reserved_00[4];         // +0x00..0x04
    void (*slot_4)(void *self, uint32_t *desc);              // +0x4
};

// LIKELY views for the sampler-like descriptor built by 00870940. Only the
// offsets touched by the code are named; the real structure is not
// established.
struct EffectSamplerSourceView {
    uint32_t field_0;             // +0x0
    uint32_t field_4;             // +0x4
    uint8_t _reserved_8[4];          // +0x08..0x0C
    uint32_t field_C;             // +0xC
    uint32_t field_10;            // +0x10
    uint32_t field_14;            // +0x14
    uint32_t field_18;            // +0x18
    uint32_t field_1C;            // +0x1C
    uint32_t field_20;            // +0x20
    uint32_t field_24;            // +0x24
    uint32_t field_28;            // +0x28
    uint32_t field_2C;            // +0x2C
    uint32_t field_30;            // +0x30
    uint32_t field_34;            // +0x34
    uint32_t field_38;            // +0x38
    uint32_t field_3C;            // +0x3C
    uint8_t _reserved_40[4];         // +0x40..0x44
    uint32_t field_44;            // +0x44
    uint8_t _reserved_48[4];         // +0x48..0x4C
    uint32_t field_4C;            // +0x4C
};

struct EffectSamplerDescView {
    uint32_t field_0;             // +0x0
    uint32_t field_4;             // +0x4
    uint32_t field_8;             // +0x8
    uint32_t field_C;             // +0xC
    uint32_t field_10;            // +0x10
    uint32_t field_14;            // +0x14
    uint32_t field_18;            // +0x18
    uint32_t field_1C;            // +0x1C
    uint32_t field_20;            // +0x20
    uint32_t field_24;            // +0x24
    uint32_t field_28;            // +0x28
    uint32_t field_2C;            // +0x2C
    uint32_t field_30;            // +0x30
    uint32_t field_34;            // +0x34
    uint32_t field_38;            // +0x38
    uint32_t field_3C;            // +0x3C
    uint32_t field_40;            // +0x40
    uint32_t field_44;            // +0x44
    uint32_t field_48;            // +0x48
    uint32_t field_4C;            // +0x4C
    uint32_t field_50;            // +0x50
};

// LIKELY view of the effect-variable vtable slots the light binding calls.
struct EffectVarVtable {
    uint8_t _reserved_00[0x64];      // +0x00..0x64
    void (*slot_64)(uint32_t self, uint32_t value);          // +0x64
    uint8_t _reserved_68[0xC];       // +0x68..0x74
    void (*slot_74)(uint32_t self, uint32_t value);          // +0x74
};

// LIKELY view of clEffectDeferredRendering extended with the light slots:
// seven effect variables at +0x10F48 and the latch fields at +0x11160.
struct clEffectDeferredRenderingLights : clEffectDeferredRendering {
    uint8_t _reserved_00[0x10F48];   // +0x00000..0x10F48
    void *light_slots[7];         // +0x10F48 LIKELY
    uint8_t _reserved_10F64[0x1FC];  // +0x10F64..0x11160
    uint32_t field_11160;         // +0x11160 LIKELY
    uint8_t _reserved_11164[4];     // +0x11164..0x11168
    uint32_t field_11168;         // +0x11168 LIKELY
};

// LIKELY view of the source 005D71B0 reads its angle from.
struct EffectMatrixSource {
    uint8_t _reserved_00[0x60];      // +0x00..0x60
    float angle_60;              // +0x60 LIKELY
};

// LIKELY view of the coefficient block 005D71B0 multiplies with (in ESI).
struct EffectTrigCoeffs {
    uint8_t _reserved_00[8];         // +0x00..0x08
    float s8;                    // +0x8 LIKELY
    float sC;                    // +0xC LIKELY
    float s10;                   // +0x10 LIKELY
    uint8_t _reserved_14[4];         // +0x14..0x18
    float s18;                   // +0x18 LIKELY
    float s1C;                   // +0x1C LIKELY
    float s20;                   // +0x20 LIKELY
};

// LIKELY view of the singleton 0083F400 queries: two flag bytes and a pointer.
struct EffectSceneStateView {
    uint8_t _reserved_00[0x2F5];     // +0x00..0x2F5
    uint8_t byte_2F5;             // +0x2F5 LIKELY
    uint8_t byte_2F6;             // +0x2F6 LIKELY
    uint8_t _reserved_2F7[0xA1];     // +0x2F7..0x398
    uint32_t field_398;           // +0x398 LIKELY
};

// LIKELY view of the xorshift state object 004BE930, 004BE650 and 005D3AD0
// advance (same generator shape as 005DA320).
struct EffectJitterState {
    uint32_t state_0;            // +0x0 LIKELY
    uint32_t state_4;            // +0x4 LIKELY
    uint32_t state_8;            // +0x8 LIKELY
    uint32_t state_C;            // +0xC LIKELY
    uint8_t byte_10;             // +0x10 LIKELY
};

// One xorshift128 step (shifts 11/8/19), shared by 004BE650 and 005D3AD0.
inline void effectJitterAdvance(EffectJitterState *self)
{
    uint32_t t = self->state_0 ^ (self->state_0 << 11);
    self->state_0 = self->state_4;
    self->state_4 = self->state_8;
    self->state_8 = self->state_C;
    self->state_C = self->state_C ^ (self->state_C >> 19) ^ t ^ (t >> 8);
}

// LIKELY views for the nearest-entry query 0086C900.
struct EffectQueryEntry {
    uint32_t field_0;            // +0x0
    uint32_t field_4;            // +0x4
    uint32_t field_8;            // +0x8
    uint32_t field_C;            // +0xC
};

struct EffectQueryRect {
    int32_t value_0;             // +0x0
    int32_t value_4;             // +0x4
    int32_t value_8;             // +0x8
    int32_t value_C;             // +0xC
};

struct EffectQueryOwner {
    void *array_650;             // +0x650 LIKELY
    int32_t count_654;           // +0x654 LIKELY
};

struct EffectQueryView {
    uint8_t _reserved_00[8];        // +0x00..0x08
    uint32_t field_8;            // +0x8 LIKELY
    uint8_t _reserved_C[4];         // +0x0C..0x10
    uint32_t field_10;           // +0x10 LIKELY
    uint8_t _reserved_14[0x3C];     // +0x14..0x50
    uint32_t field_50;           // +0x50 LIKELY owner pointer
};

// LIKELY view of the object 00417EB0 forwards parameters to: effect-variable
// pointers at +0x10674/+0x1067C..+0x10694 and a value at +0x10800.
struct EffectForwardParamView {
    uint8_t _reserved_00[0x10674];   // +0x00000..0x10674
    uint32_t field_10674;        // +0x10674 LIKELY
    uint8_t _reserved_10678[4];     // +0x10678..0x1067C
    uint32_t field_1067C;        // +0x1067C LIKELY
    uint32_t field_10680;        // +0x10680 LIKELY
    uint32_t field_10684;        // +0x10684 LIKELY
    uint32_t field_10688;        // +0x10688 LIKELY
    uint32_t field_1068C;        // +0x1068C LIKELY
    uint32_t field_10690;        // +0x10690 LIKELY
    uint32_t field_10694;        // +0x10694 LIKELY
    uint8_t _reserved_10698[0x168];  // +0x10698..0x10800
    uint32_t field_10800;        // +0x10800 LIKELY
};

// LIKELY views for the nearest-element pick 0086E390.
struct EffectDisplayManager {
    uint8_t _reserved_00[0x38];      // +0x00..0x38
    void **array_38;              // +0x38 LIKELY
    int32_t count_3C;            // +0x3C LIKELY signed
};

struct EffectRenderItem {
    uint32_t field_0;             // +0x0 LIKELY object passed to 0086F620
    uint8_t _reserved_04[0x240];     // +0x04..0x244
    void *array_244;              // +0x244 LIKELY element array
    int32_t count_248;            // +0x248 LIKELY signed element count
};

// The output of 0086E390: 0x17 dwords (0x5C bytes) copied from a local matrix.
struct EffectPickOut {
    uint32_t dwords[0x17];        // +0x0..0x5C
};

// LIKELY view of the 0x5C-byte effect record 0086E4A0 fills and 0086E620
// compares: exactly the offsets the lifts touch (a surface/matrix record with
// dimensions at +0xC/+0x10, format at +0x1C and a state flag at +0x3C).
struct EffectRecord {
    uint32_t field_0;             // +0x0
    uint32_t field_4;             // +0x4
    uint32_t field_8;             // +0x8
    uint32_t width_C;             // +0xC
    uint32_t height_10;           // +0x10
    uint32_t field_14;            // +0x14
    uint32_t field_18;            // +0x18
    uint32_t format_1C;           // +0x1C
    uint32_t field_20;            // +0x20 LIKELY array pointer in 0086E620
    uint8_t _reserved_24[4];      // +0x24..0x28
    uint32_t field_28;            // +0x28
    uint32_t field_2C;            // +0x2C
    uint32_t field_30;            // +0x30
    uint32_t field_34;            // +0x34
    uint8_t _reserved_38[4];      // +0x38..0x3C
    uint32_t field_3C;            // +0x3C
    uint32_t field_40;            // +0x40
    uint8_t _reserved_44[4];      // +0x44..0x48
    uint32_t field_48;            // +0x48
    uint32_t field_4C;            // +0x4C
    uint32_t field_50;            // +0x50
    uint8_t flag_54;             // +0x54
    uint8_t _reserved_55[3];      // +0x55..0x58
    uint32_t field_58;            // +0x58
};

// LIKELY view of the request mask 0086E4A0 reads at [ebp+0xc]: a non-zero
// field means "copy this field from the source record".
struct EffectRecordRequest {
    uint32_t field_0;             // +0x0
    uint32_t field_4;             // +0x4
    uint32_t field_8;             // +0x8
    uint32_t field_C;             // +0xC
    uint32_t field_10;            // +0x10
    uint32_t field_14;            // +0x14 LIKELY (0086B5D0)
    uint32_t field_18;            // +0x18 LIKELY (0086B5D0)
    uint32_t field_1C;            // +0x1C
    uint32_t field_20;            // +0x20
    uint32_t field_24;            // +0x24
    uint32_t field_28;            // +0x28
    uint32_t field_2C;            // +0x2C
    uint32_t field_30;            // +0x30
    uint32_t field_34;            // +0x34
    uint32_t field_38;            // +0x38
    uint32_t field_3C;            // +0x3C
    uint32_t field_40;            // +0x40
};

// LIKELY view of the entry list reached through EffectRecord +0x34 by
// 0086E620: count at +0x6C, 0x1C-byte entries at +0x68.
struct EffectRecordEntry {
    uint32_t field_0;            // +0x0 compared with current +0xC
    uint32_t field_4;            // +0x4 compared with current +0x10
    uint32_t field_8;            // +0x8 ratio numerator
    uint32_t field_C;            // +0xC ratio denominator
    uint32_t field_10;           // +0x10
    uint32_t field_14;           // +0x14
    uint32_t field_18;           // +0x18
};

struct EffectRecordList {
    uint8_t _reserved_00[0x68];      // +0x00..0x68
    EffectRecordEntry *entries_68; // +0x68 LIKELY entry array
    int32_t count_6C;            // +0x6C LIKELY signed entry count
};

struct EffectSlotSourceObject;

struct EffectSlotVtable {
    uint8_t _reserved_00[0x24];      // +0x00..0x24
    int32_t (*slot_24)(EffectSlotSourceObject *object, uint32_t manager0, uint32_t mask4, uint32_t element, uint32_t constant, uint32_t pass); // +0x24
    int32_t (*slot_28)(EffectSlotSourceObject *object, uint32_t manager0, uint32_t mask4, uint32_t element, uint32_t flags, uint32_t mode, uint32_t constant); // +0x28
};

struct EffectSlotSourceObject {
    EffectSlotVtable *vtable_0;    // +0x0
};

struct EffectSlotSource {
    uint8_t _reserved_00[4];         // +0x00..0x04
    EffectSlotSourceObject *object_4; // +0x4
    uint32_t callback_8;          // +0x8
    uint32_t callback_arg_C;      // +0xC
    uint8_t flag_10;             // +0x10
};

struct EffectSlotManager {
    uint32_t field_0;             // +0x0
    uint8_t _reserved_04[0x650];     // +0x04..0x654
    int32_t count_654;           // +0x654
};

// The object that arrives in ECX: three live fields plus the entry array at
// +0x138 (see EffectArrayView2 for the array itself).
struct EffectSlotMask {
    uint32_t field_0;             // +0x0
    uint32_t field_4;             // +0x4
    uint32_t field_8;             // +0x8
};

struct EffectSlotOwner {
    uint32_t *array_0;           // +0x0
    int32_t count_4;            // +0x4
};

// LIKELY view of the 0x48-byte render record 0086B5D0 fills and 0086B420
// copies out: exactly the offsets both lifts touch.
struct EffectRecordOut {
    uint32_t field_0;             // +0x0
    uint32_t field_4;             // +0x4
    uint32_t field_8;             // +0x8
    uint32_t field_C;             // +0xC
    uint32_t field_10;            // +0x10
    uint32_t field_14;            // +0x14
    uint32_t field_18;            // +0x18
    uint32_t field_1C;            // +0x1C
    uint32_t field_20;            // +0x20
    uint32_t field_24;            // +0x24
    uint32_t field_28;            // +0x28
    uint8_t _reserved_2C[4];      // +0x2C..0x30
    uint32_t field_30;            // +0x30
    uint8_t _reserved_34[4];      // +0x34..0x38
    uint32_t field_38;            // +0x38
    uint32_t field_3C;            // +0x3C
    uint32_t field_40;            // +0x40
    uint32_t field_44;            // +0x44
};

// LIKELY view of the 0x14-byte records sorted by 005DF6F0 and searched by
// 005D31D0: the sort key is the float at +0x10, and 005D31D0 sums the float
// at +0xC through __ftol2. The record is built on the stack with tag 1 and
// zeros in the other fields, so only +0x10 and +0xC carry meaning here.
struct EffectRecord14 {
    uint32_t field_0;            // +0x0 tag (1 in the search records)
    float field_4;               // +0x4 zero in the search records
    float field_8;               // +0x8 zero in the search records
    float field_C;               // +0xC cost summed through __ftol2
    float key_10;                // +0x10 sort key
};

// LIKELY view of the record list owner 005D31D0 searches: only the four
// offsets the function touches are proven. count_AC * 0x14 is the array span.
struct EffectRecordListOwner {
    uint8_t _reserved_00[0x80];      // +0x00..0x80
    uint32_t field_80;            // +0x80 LIKELY compared against 1
    uint8_t _reserved_84[0x20];      // +0x84..0xA4
    uint8_t byte_A4;             // +0xA4 LIKELY
    uint8_t _reserved_A5[7];         // +0xA5..0xAC
    int32_t count_AC;            // +0xAC LIKELY record count
    EffectRecord14 *records_B0;   // +0xB0 LIKELY 0x14-byte records
};

// LIKELY view of the counter argument of 005D31D0.
struct EffectCountArg {
    uint32_t field_0;            // +0x0 decremented when the search reaches the end
    float field_4;               // +0x4 updated with the computed key
};

// LIKELY view of the parameter block 005D31D0 reads.
struct EffectKeyParam {
    uint8_t _reserved_00[8];         // +0x00..0x08
    float field_8;               // +0x8
    float field_C;               // +0xC
};

// LIKELY view of the coefficient block multiplied into the second key.
struct EffectKeyCoeffs {
    uint8_t _reserved_00[0x18];      // +0x00..0x18
    float field_18;              // +0x18
};

// LIKELY view of the spawner singleton [0xEAD0BC] used by 00410AF0: +0x388
// is a pointer to the eight slot pointers, +0x3A0 a pointer to 0x34-byte
// source records. The corpus has one class with both offsets
// (clRaceStateLiveWait) but two offsets do not establish the identity.
struct EffectSpawner;

struct EffectSpawnSource {
    float field_0;               // +0x0 copied to block+0x30
    float field_4;               // +0x4 copied to block+0x34
    float field_8;               // +0x8 copied to block+0x38
    float field_C;               // +0xC copied to block+0x8
    float field_10;              // +0x10 copied to block+0x14
    float field_14;              // +0x14 copied to block+0x18
    float field_18;              // +0x18 copied to block+0x20
    float field_1C;              // +0x1C copied to block+0x24
    float field_20;              // +0x20 copied to block+0x28
    float field_24;              // +0x24 copied to block+0x60
    float field_28;              // +0x28 copied to block+0x64
    float field_2C;              // +0x2C copied to block+0x68
    float field_30;              // +0x30 copied to block+0x58
};

struct EffectSpawner {
    uint8_t _reserved_00[0x388];     // +0x00..0x388
    uint32_t *slots_388;          // +0x388 LIKELY eight slot pointers
    uint8_t _reserved_38C[0x14];     // +0x38C..0x3A0
    EffectSpawnSource *records_3A0; // +0x3A0 LIKELY 0x34-byte records
};

// LIKELY view of the 0x9C-byte block 00410AF0 builds: every field the
// function or 00849AB0 touches is named; the layout comes only from those
// accesses. +0x08 is written as a float and then has its low byte cleared.
struct EffectSpawnBlock {
    uint8_t tag_00;              // +0x0
    uint8_t _reserved_01[3];      // +0x01..0x04
    uint32_t field_04;           // +0x4
    union {
        float value_08;          // +0x8 LIKELY
        uint8_t tag_08;          // +0x8 low byte only
    };
    uint32_t field_0C;           // +0xC
    float field_10;              // +0x10
    float field_14;              // +0x14
    float field_18;              // +0x18
    float field_1C;              // +0x1C
    float field_20;              // +0x20
    float field_24;              // +0x24
    float field_28;              // +0x28
    float field_2C;              // +0x2C
    float field_30;              // +0x30
    float field_34;              // +0x34
    float field_38;              // +0x38
    float field_3C;              // +0x3C
    float field_40;              // +0x40
    float field_44;              // +0x44
    float field_48;              // +0x48
    float field_4C;              // +0x4C
    float field_50;              // +0x50
    float field_54;              // +0x54
    float field_58;              // +0x58
    float field_5C;              // +0x5C
    float field_60;              // +0x60
    float field_64;              // +0x64
    float field_68;              // +0x68
    uint8_t _reserved_6C[4];      // +0x6C..0x70
    uint32_t field_70;           // +0x70
    uint32_t field_74;           // +0x74
    uint32_t field_78;           // +0x78
    uint32_t field_7C;           // +0x7C
    float field_80;              // +0x80
    float field_84;              // +0x84
    float field_88;              // +0x88
    uint8_t _reserved_8C[0x10];   // +0x8C..0x9C
};

// LIKELY view of one 0x60-byte record walked by the vfx_matrix_batch wrappers
// 0x004CCC10 / 0x004CD6E0 / 0x004CF9C0 / 0x004D0520. Every offset is proven by
// the lift; the roles are inferred from how they are combined.
struct VfxMatrixBatchRecord {
    uint8_t _reserved_00[0x34];   // +0x00..0x34
    void *owner_34;              // +0x34 LIKELY object whose +0xE4 byte gates the record
    uint32_t index_38;           // +0x38 LIKELY element index
    uint32_t index_3C;           // +0x3C LIKELY element index
    uint32_t index_40;           // +0x40 LIKELY element index
    uint32_t id_44;              // +0x44 matched against the state's match id
    uint32_t result_48;          // +0x48 element count written by the wrapper
};

// LIKELY view of the object behind VfxMatrixBatchRecord::owner_34: only the
// byte at +0xE4 is proven (a zero skips the record).
struct VfxBatchOwner {
    uint8_t _reserved_00[0xE4];   // +0x00..0xE4
    uint8_t active_E4;           // +0xE4 LIKELY record-active byte
};

// LIKELY view of the batch state of 0x004CCC10 / 0x004CD6E0 / 0x004CF9C0.
// All offsets are proven by those lifts; the names describe how each field is
// used, not a corpus class.
struct VfxMatrixBatchState {
    uint32_t field_08;           // +0x08 LIKELY kernel argument
    uint8_t _reserved_0C[0x14];   // +0x0C..0x20
    uint32_t matrix_base_20;      // +0x20 LIKELY base of the stride-sized element array
    uint32_t entries_24;         // +0x24 LIKELY base of the 4-byte slot array
    uint32_t entry_count_28;      // +0x28 running slot count (reset by the wrapper)
    uint32_t records_2C;         // +0x2C LIKELY base of the 0x60-byte record array
    uint8_t _reserved_30[0x4];    // +0x30..0x34
    uint32_t match_id_34;        // +0x34 record id select
    uint8_t _reserved_38[0x8];    // +0x38..0x40
    uint32_t record_count_40;     // +0x40 record count
    uint32_t live_count_44;       // +0x44 live record count (reset by the wrapper)
    uint8_t _reserved_48[0x10];   // +0x48..0x58
    uint32_t context_58;         // +0x58 kernel context passed by address
};

// LIKELY view of the batch state of 0x004D0520: the same algorithm with every
// field 0xC later (whether this is a class version or a subobject pointer is
// not established).
struct VfxMatrixBatchStateShifted {
    uint32_t field_08;           // +0x08 LIKELY kernel argument
    uint8_t _reserved_0C[0x20];   // +0x0C..0x2C
    uint32_t matrix_base_2C;      // +0x2C LIKELY base of the stride-sized element array
    uint32_t entries_30;         // +0x30 LIKELY base of the 4-byte slot array
    uint32_t entry_count_34;      // +0x34 running slot count (reset by the wrapper)
    uint32_t records_38;         // +0x38 LIKELY base of the 0x60-byte record array
    uint8_t _reserved_3C[0x4];    // +0x3C..0x40
    uint32_t match_id_40;        // +0x40 record id select
    uint8_t _reserved_44[0x8];    // +0x44..0x4C
    uint32_t record_count_4C;     // +0x4C record count
    uint32_t live_count_50;       // +0x50 live record count (reset by the wrapper)
    uint8_t _reserved_54[0x10];   // +0x54..0x64
    uint32_t context_64;         // +0x64 kernel context passed by address
};

// LIKELY view of the parameter block filled by 0x005F4700. Only the written
// offsets are proven; the real class is not established.
struct EffectParamBlock {
    uint8_t _reserved_00[0x4];    // +0x00..0x4
    void *owner_04;              // +0x04 LIKELY object used by the three member calls
    uint8_t _reserved_08[0xD8];   // +0x08..0xE0
    float matrix_0E0[16];        // +0xE0 4x4 copied from the cache
    float matrix_120[16];        // +0x120 4x4 copied from the cache
    float matrix_160[16];        // +0x160 4x4 copied from the cache
    uint8_t _reserved_1A0[0x5C];  // +0x1A0..0x1FC
    float field_1FC;             // +0x1FC
    float field_200;             // +0x200
    float field_204;             // +0x204
    float field_208;             // +0x208
    float field_20C;             // +0x20C
    float field_210;             // +0x210
    float field_214;             // +0x214
    float field_218;             // +0x218
    float field_21C;             // +0x21C
    float field_220;             // +0x220
    float field_224;             // +0x224
    float field_228;             // +0x228
    float field_22C;             // +0x22C
    float field_230;             // +0x230
    float field_234;             // +0x234
    float field_238;             // +0x238
    float field_23C;             // +0x23C
    float field_240;             // +0x240
    float field_244;             // +0x244
    float field_248;             // +0x248
    float field_24C;             // +0x24C
    float field_250;             // +0x250
    float field_254;             // +0x254
    float field_258;             // +0x258
};

// LIKELY views for the four giant vfx_matrix_batch kernels (0x004E5F20 /
// 0x004EEA60 / 0x004F7DC0 / 0x004FF3B0). The kernels take no C++ this: the
// objects arrive as stack arguments, so these roles are inferred from use.
// Only the offsets proven by those lifts are named.
struct VfxMatrixKernelVtable {
    void *slot_00;               // +0x00
    void (*method_04)(void *);    // +0x04 called at entry, ECX = owner
    void (*method_08)(void *);    // +0x08 called at exit, ECX = owner
};

struct VfxMatrixKernelOwner {
    VfxMatrixKernelVtable *vtable_00; // +0x00
    uint8_t _reserved_04[0x18];   // +0x04..0x1C
    int32_t field_1C;           // +0x1C added to the element fraction (004F7E45)
};

// The state object read by the four kernels by base register ESI. Every
// member is a dword read in the setup path of at least one kernel; the
// selector members are bit-packed (2 bits each) and the rest are opaque.
struct VfxMatrixKernelState {
    uint8_t _reserved_000[0x100];  // +0x000..0x100
    uint32_t field_100;          // +0x100 selector (004FF3B0)
    uint32_t field_104;          // +0x104 selector (004E5F20 / 004EEA60 / 004F7DC0)
    uint8_t _reserved_108[0x6C];  // +0x108..0x174
    uint32_t field_174;          // +0x174 selector (004FF3B0)
    uint32_t field_178;          // +0x178 selector (004E5F20 / 004EEA60 / 004F7DC0)
    uint8_t _reserved_17C[0x6C];  // +0x17C..0x1E8
    uint32_t field_1E8;          // +0x1E8 selector (004FF3B0)
    uint32_t field_1EC;          // +0x1EC selector (004E5F20 / 004EEA60 / 004F7DC0)
    uint8_t _reserved_1F0[0x6C];  // +0x1F0..0x25C
    uint32_t field_25C;          // +0x25C mode selector (004FF3B0)
    uint8_t _reserved_260[0x4];   // +0x260..0x264
    uint32_t field_264;          // +0x264 mode selector (004E5F20 / 004EEA60 / 004F7DC0)
    uint8_t _reserved_268[0x30];  // +0x268..0x298
    uint32_t field_298;          // +0x298 mode selector (004E5F20 / 004EEA60 / 004F7DC0)
    uint8_t _reserved_29C[0x24];  // +0x29C..0x2C0
    uint32_t field_2C0;          // +0x2C0 mode selector (004FF3B0)
    uint8_t _reserved_2C4[0xC];   // +0x2C4..0x2D0
    uint32_t field_2D0;          // +0x2D0 index into 0x9B3E48 (004EEA60)
    uint8_t _reserved_2D4[0x24];  // +0x2D4..0x2F8
    uint32_t field_2F8;          // +0x2F8 index into 0x9B3E48 (004EEA60 / 004FF3B0)
    uint8_t _reserved_2FC[0x24];  // +0x2FC..0x320
    uint32_t field_320;          // +0x320 mode selector (004E5F20 / 004FF3B0)
    uint8_t _reserved_324[0xC];   // +0x324..0x330
    uint32_t field_330;          // +0x330 opaque (004EEA60)
    uint8_t _reserved_334[0x24];  // +0x334..0x358
    uint32_t field_358;          // +0x358 index into 0x9B3E48 (004E5F20 / 004FF3B0)
    uint8_t _reserved_35C[0x24];  // +0x35C..0x380
    uint32_t field_380;          // +0x380 opaque (004E5F20)
    uint8_t _reserved_384[0x34];  // +0x384..0x3B8
    uint32_t field_3B8;          // +0x3B8 opaque (004E5F20)
    uint8_t _reserved_3BC[0x24];  // +0x3BC..0x3E0
    uint32_t field_3E0;          // +0x3E0 mode selector (004E5F20)
};

// LIKELY view of the queried object of 00873150: an element count at +0x4, an
// element array at +0x8 (stride 0x78) and a value at +0xC handed to
// 0085BD60. Only those offsets are proven.
struct EffectSpatialQuery {
    uint8_t _reserved_00[4];       // +0x00..0x04
    int32_t count_4;            // +0x4 LIKELY element count
    void *array_8;              // +0x8 LIKELY element array
    uint32_t field_C;           // +0xC LIKELY
};

// LIKELY view of the emitter object 005D3530 reads: a state selector at +0x98,
// a gate byte at +0xBC, an element count at +0xC4 and the element array base at
// +0xC8 (elements are 0x14 bytes apart). Only those offsets are proven.
struct EffectEmitterView {
    uint8_t _reserved_00[0x98];     // +0x00..0x98
    uint32_t field_98;           // +0x98 LIKELY compared against 1
    uint8_t _reserved_9C[0x20];      // +0x9C..0xBC
    uint8_t gate_BC;            // +0xBC LIKELY
    uint8_t _reserved_BD[7];        // +0xBD..0xC4
    uint32_t count_C4;         // +0xC4 LIKELY element count (x0x14)
    uint8_t *array_C8;         // +0xC8 LIKELY element array
};

// LIKELY view of the {count, value} pair 005D3530 takes on the stack: the
// count is decremented (clamped at 0) and the float is overwritten when the
// scanned range reaches the end. Only +0x0/+0x4 are proven.
struct EffectCountView {
    uint32_t count_0;            // +0x0
    float value_4;               // +0x4
};

// LIKELY view of the 0x14-byte search record 005D3530 builds at [ebp-0x18]:
// an integer tag followed by four floats; the key float is at +0x10 (the
// offset 005DF6F0 compares). Field roles beyond the key are not established.
struct EffectSearchRecord {
    int32_t kind_0;              // +0x0 always 1 in this function
    float x_4;                   // +0x4
    float y_8;                   // +0x8
    float z_C;                   // +0xC
    float w_10;                  // +0x10 search key
};

// LIKELY views for the four giant vfx_matrix_batch kernels (0x004E5F20 /
// 0x004EEA60 / 0x004F7DC0 / 0x004FF3B0). The kernels take no C++ this: the
// objects arrive as stack arguments, so these roles are inferred from use.
// Only the offsets proven by those lifts are named.

// LIKELY view of one 0x154-byte element walked by 0x004D99B0: a matrix
// pointer at +0x0, the multiplied vector at +0x88, the cached result at
// +0x12C and the additive offset at +0x13C. Every offset is proven by the
// lift; the roles are inferred from how they are combined.
struct VfxMatrixElement154 {
    void *matrix_0;             // +0x0 LIKELY row-major 4x4 float matrix
    uint8_t _reserved_04[0x84];     // +0x04..0x88
    float vec_88[4];            // +0x88..0x94 multiplied by the matrix
    uint8_t _reserved_94[0x98];     // +0x94..0x12C
    float cached_12C[4];        // +0x12C..0x138 last transformed components
    float offset_13C[3];        // +0x13C..0x144 added to xyz
};

// LIKELY view of the accumulator 0x004D99B0 updates (only +0x114 is proven).
struct VfxBatchAccum {
    uint8_t _reserved_00[0x114];    // +0x00..0x114
    int32_t field_114;          // +0x114 LIKELY running counter
};

// LIKELY view of the command list 0x004D99B0 scans: a mask at +0x10 and an
// array of entry pointers at +0x14. Only those offsets are proven.
struct VfxCommandList {
    uint8_t _reserved_00[0x10];     // +0x00..0x10
    int32_t mask_10;            // +0x10 LIKELY clamped to 0x40
    uint32_t *entries_14;       // +0x14 LIKELY entry pointers, type tag at entry[0]
};

// LIKELY views of the three stack objects 00508A90 receives (no C++ this).
// Only the offsets that function reads are named: the table's two key pairs
// and header bytes, the four-word hash state and the output record header.
struct HashTable {
    uint8_t _reserved_00[0xC];     // +0x00..0x0C
    uint8_t byte_C;             // +0x0C LIKELY header byte
    uint8_t _reserved_0D[0x33];     // +0x0D..0x40
    uint32_t field_40;          // +0x40 LIKELY key range 2 start
    uint32_t field_44;          // +0x44 LIKELY key range 2 end
    uint32_t field_48;          // +0x48 LIKELY key range 1 start
    uint32_t field_4C;          // +0x4C LIKELY key range 1 end
    uint8_t byte_50;            // +0x50 LIKELY header byte
};

struct HashState {
    uint32_t field_0;           // +0x0 LIKELY hash word
    uint32_t field_4;           // +0x4 LIKELY hash word
    uint32_t field_8;           // +0x8 LIKELY hash word
    uint32_t field_C;           // +0xC LIKELY hash word / divisor source
    uint8_t byte_10;            // +0x10 LIKELY mix-enable byte
};

struct OutRecord {
    uint32_t field_0;           // +0x0 LIKELY bucket index << 16
    uint32_t field_4;           // +0x4 cleared
    uint8_t _reserved_8[8];        // +0x8..0x10
    uint8_t byte_10;            // +0x10 LIKELY table byte +0xC bit 0
    uint8_t byte_11;            // +0x11
    uint8_t byte_12;            // +0x12 LIKELY table byte +0x50
};

struct HashRecord {
    uint32_t field_0;           // +0x0 LIKELY
    uint32_t field_4;           // +0x4 LIKELY
};
void asset_bin_0040D830(MaterialAnimParamOwner *self);  // 0040D830
int32_t effect_spawn_matrix_build(uint32_t index);  // 00410AF0
void asset_bin_004138F0();  // 004138F0
void effect_forward_params_00417EB0(EffectForwardParamView *self, uint32_t *list);  // 00417EB0
void clEffectAlphaRendering__reset_counters(clEffectAlphaRendering *self);  // 00417FC0
void clEffectAlphaRendering__set_blend_state(clEffectAlphaRendering *self, const uint32_t *param);  // 00417FD0
void clEffectAlphaRendering__set_pass_param(clEffectAlphaRendering *self, void *param);  // 00418020
uint32_t clEffectAlphaRendering__current_technique_index(clEffectAlphaRendering *self);  // 00418040
void clEffectAlphaRendering__set_depth_stencil_state(clEffectAlphaRendering *self, uint8_t flagA, uint8_t flagB);  // 00418770
void clEffectCascadeDepthBufferShadow__begin_pass(clEffectCascadeDepthBufferShadow *self);  // 00419550
void clEffectDeferredRendering__set_mrt_slot(clEffectDeferredRendering *self, uint8_t flagA, uint8_t flagB);  // 00419B80
void clEffectDeferredRendering__reset(clEffectDeferredRendering *self);  // 0041B070
void clEffectDeferredRendering__begin_pass(clEffectDeferredRendering *self);  // 0041B100
void clEffectDeferredRendering__set_light_list(clEffectDeferredRenderingLights *self, uint32_t *list);  // 0041D540
void clEffectDeferredRendering__release_mrt_set(clEffectDeferredRendering *self);  // 0041D950
void clEffectDepthBufferShadow__set_shadow_params(clEffectDepthBufferShadow *self, uint32_t size);  // 0041DA80
uint32_t clEffectDepthBufferShadow__get_pass(clEffectDepthBufferShadow *self, uint32_t arg0, int32_t index);  // 0041E240
void clEffectDepthBufferShadow__set_cascade(clEffectDepthBufferShadow *self, int32_t cascade);  // 0041E2E0
uint32_t clEffectForwardRendering__current_technique_index(clEffectForwardRendering *self);  // 0041E9B0
void clEffectForwardRendering__set_param(clEffectForwardRendering *self, uint8_t flagA, uint8_t flagB);  // 0041EBA0
uint32_t clEffectGodRayRendering__current_technique_index(clEffectGodRayRendering *self);  // 0041EE70
void clEffectGodRayRendering__set_texture(clEffectGodRayRendering *self, uint8_t flagA, uint8_t flagB);  // 0041EE80
void clEffectLensFlare__set_texture(clEffectLensFlare *self, uint8_t flagA, uint8_t flagB);  // 0041F720
void clEffectBase__set_blend_state(uint32_t arg);  // 0041FA10
void clEffectProjectionShadow__reset(clEffectProjectionShadow *self);  // 00420E00
void clEffectProjectionShadow__begin_pass(clEffectProjectionShadow *self);  // 00420ED0
uint32_t clEffectWaterRendering__current_technique_index(clEffectWaterRendering *self);  // 00425FA0
void clEffectWaterRendering__set_param(clEffectWaterRendering *self, uint8_t flagA, uint8_t flagB);  // 00426350
uint32_t clEffectWaterRippleRendering__current_technique_index(clEffectWaterRippleRendering *self);  // 00426F60
void clEffectWaterRippleRendering__set_param(clEffectWaterRippleRendering *self, uint8_t flagA, uint8_t flagB);  // 004270D0
void effect_post_state_init(EffectPostStateView *self);  // 00486600
float fpu_acos_wrapper(float x);  // 004BE180
float vec3_length_squared_004BE360(const float *p);  // 004BE360
void table_insert(EffectJitterState *self, float *out, const float *center, const float *extent);  // 004BE650
void effect_value_jitter_004BE930(EffectJitterState *self, float *out, uint32_t use_random, float *pa, float *pb);  // 004BE930
void vfx_matrix_batch_004CCC10(VfxMatrixBatchState *self, uint32_t arg);  // 004CCC10
void vfx_matrix_batch_004CD6E0(VfxMatrixBatchState *self, uint32_t arg);  // 004CD6E0
void vfx_matrix_batch_004CF9C0(VfxMatrixBatchState *self, uint32_t arg);  // 004CF9C0
void vfx_matrix_batch_004D0520(VfxMatrixBatchStateShifted *self, uint32_t arg);  // 004D0520
void effect__vec4_zero_then_copy(float *out, const float *in);  // 004D4460
bool effect_items_valid(EffectItemCheckView *self);  // 004D6DF0
void vfx_matrix_batch_004D99B0(uint32_t regEax, uint32_t regEcx, VfxMatrixElement154 *elements, int32_t count, const uint32_t *indexList, VfxBatchAccum *state, VfxCommandList *list, int32_t delta, uint8_t mode);  // 004D99B0
uint32_t vfx_matrix_batch_kernel_004E5F20(uint32_t elem, uint32_t elemEnd, uint32_t argIndex, uint32_t *slot, uint32_t ownerArg, uint32_t stateArg, uint32_t *context);  // 004E5F20
uint32_t vfx_matrix_batch_kernel_004EEA60(uint32_t elem, uint32_t elemEnd, uint32_t argIndex, uint32_t *slot, uint32_t ownerArg, uint32_t stateArg, uint32_t *context);  // 004EEA60
uint32_t vfx_matrix_batch_kernel_004F7DC0(uint32_t elem, uint32_t elemEnd, uint32_t argIndex, uint32_t *slot, uint32_t ownerArg, uint32_t stateArg);  // 004F7DC0
uint32_t vfx_matrix_batch_kernel_004FF3B0(uint32_t elem, uint32_t elemEnd, uint32_t argIndex, uint32_t *slot, uint32_t ownerArg, uint32_t stateArg, uint32_t *context);  // 004FF3B0
uint32_t vfx_hash_table_register_00508A90(HashTable *table, HashState *state, OutRecord *out);  // 00508A90
uint32_t effect__helper_005D31D0(EffectRecordListOwner *self, EffectCountArg *arg, EffectKeyParam *param, EffectGateOwner *gate, EffectKeyCoeffs *coeff);  // 005D31D0
uint32_t effect__member_005D3530(EffectEmitterView *self, EffectGateOwner *gate, EffectRateView *rate, EffectCountView *countArg, const float *param);  // 005D3530
bool effect_state_predicate(EffectGateView *self, EffectGateOwner *owner, EffectRange *range, EffectRange *range_edx);  // 005D3A10
bool effect__gate_005D3A80(EffectGateView *self, uint32_t *arg, uint8_t *flags, const int32_t *range);  // 005D3A80
uint32_t effect__member_005D3AD0(EffectJitterState *rng, EffectRecordState *record, EffectRateView *rate, EffectRingOwner *ring, EffectGateOwner *gate);  // 005D3AD0
void vfx_trig_quad_build(EffectMatrixSource *src, float *row0, float *row1, EffectTrigCoeffs *coeff);  // 005D71B0
uint32_t effect_ring_next(EffectRingView *ring, EffectRingCursor *cursor);  // 005DA320
uint8_t *effect__binary_search_005DF6F0(uint8_t *begin, uint8_t *end, const uint8_t *key);  // 005DF6F0
bool effect__helper_005EDFF0(void *arg0, int32_t count, EffectStateView *state);  // 005EDFF0
void effect_param_fill_0x1FC(EffectParamBlock *block);  // 005F4700
uint32_t clEffectBase__current_technique_index(void *self);  // 00625EE0
void clEffectBase__noop_stub(void *self, uint32_t arg0, uint32_t arg1);  // 00627660
bool effect__time_gt_0066A6F0(EffectTimeView *self);  // 0066A6F0
bool effect__time_ordered_0066A710(EffectTimeView *self);  // 0066A710
void clEffectBase__noop_arg(void *self, uint32_t arg);  // 006D2990
void effect_bind_transform(EffectMethodView *self, uint32_t arg_8, uint32_t arg_C, float f_10, float f_14, float f_18, float f_1C);  // 006EE160
void effect__helper_007448F0(uint32_t object, uint32_t row, uint32_t column);  // 007448F0
void effect_param_dispatch_float_0076E260(EffectParamSet *set, float value);  // 0076E260
void effect_update_step(EffectUpdateView *self);  // 007E1EC0
uint32_t d3dx10_effect_create_from_file(const char *ecxPath, const char *stackArg);  // 00838940
void clEffectBase__ctor(XelibClEffectBase *self);  // 00838B20
uint32_t clEffectBase__get_pass_desc(XelibClEffectBase *self, uint32_t *out, int32_t index);  // 00838BC0
int32_t clEffectBase__get_pass(XelibClEffectBase *self, void *arg, int32_t index);  // 00838C60
bool effect_record_state_query_0083F400();  // 0083F400
void effect__helper_00847560(EffectSelectorView *self, uint32_t selector);  // 00847560
int clEffectBase__predicate_false(void *self, uint32_t arg);  // 0085CEB0
uint32_t get_field_0x310_00864420(EffectLookupTable *self, int32_t index);  // 00864420
uint32_t effect__lookup_00864750(int32_t index, EffectLookupTable3 *self, uint32_t mask);  // 00864750
uint32_t *effect_singleton_init_00869C80();  // 00869C80
void effect_clear_blocks_00869D90(EffectArrayFullView *self);  // 00869D90
uint32_t effect__helper_0086A710(EffectSlotSource *source, EffectSlotManager *manager, EffectSlotOwner *owner, EffectSlotMask *mask);  // 0086A710
void effect_clear_job_blocks(EffectJobView *self);  // 0086A9B0
void effect_submit_items(EffectJobView *self, EffectJobArg *arg);  // 0086AA60
void effect_process_jobs(EffectJobView *self, EffectJobArg *arg);  // 0086ABA0
void effect__helper_0086AC40(EffectIterView *a, EffectMaskView *b, EffectVectorView *c);  // 0086AC40
void effect__helper_0086ACB0(EffectArrayView *self);  // 0086ACB0
uint32_t effect__helper_0086ADC0(uint32_t value);  // 0086ADC0
uint32_t effect__helper_0086AE40(uint32_t value);  // 0086AE40
void effect_release_blocks(EffectOwnerBlockView *self);  // 0086AEF0
void effect__helper_0086AFB0(EffectArrayView2 *self);  // 0086AFB0
uint32_t effect__helper_0086B420(uint32_t *out, uint32_t arg1, uint32_t ecx_arg, uint32_t edx_arg);  // 0086B420
void effect__helper_0086B5D0(const EffectRecordOut *src, const EffectRecordRequest *request, EffectRecordOut *out);  // 0086B5D0
uint32_t effect_query_0086C900(EffectQueryView *self, EffectQueryRect *out, uint32_t x, uint32_t y, uint32_t z, uint32_t w);  // 0086C900
uint32_t effect_pick_nearest_0086E390(EffectPickOut *out, uint32_t a1, uint32_t a2, uint32_t a3);  // 0086E390
void effect__helper_0086E4A0(EffectRecord *self, const EffectRecord *src, const EffectRecordRequest *request);  // 0086E4A0
uint32_t effect__helper_0086E620(const EffectRecord *wanted, const EffectRecord *current, const EffectRecordRequest *mask);  // 0086E620
float effect__helper_0086E800(const EffectRecord *wanted, const EffectRecord *current);  // 0086E800
int32_t effect__helper_0086F620(EffectDisplayRequest *self, uint32_t request, EffectSurfaceDesc *desc);  // 0086F620
void effect_sampler_desc_00870940(EffectSamplerSourceView *source, EffectSamplerDescView *desc);  // 00870940
void effect_sampler_desc2_00870A30(EffectSamplerSourceView *source, EffectSamplerDescView *desc);  // 00870A30
uint32_t effect__helper_00870C40(uint32_t selector);  // 00870C40
uint32_t effect__member_00873150(EffectSpatialQuery *self, uint32_t arg8, const uint32_t *block);  // 00873150
void vfx_ground_hit_dispatch_00899400(void *arg, float value);  // 00899400
void alias_of_vfx_type_update_00899740(const float *vec, void *arg);  // 00899740
void vec3_read_float_triplet(const float *vec, void *arg);  // 00899770
void vfx_frame_from_two_vectors(float *out, const float *a, const float *b, const float *up);  // 00899D20
void effect_resource_fixup_008A5BF0(EffectResourceOut *out, EffectResourceIn *in);  // 008A5BF0
void effect__helper_008A62D0(EffectResourceObj *resource, EffectStateView *out);  // 008A62D0
void effect__member_008A8690(EffectHolder *self);  // 008A8690
void effect__member_008DE850(EffectMemberView *self);  // 008DE850

} // namespace mkdx::fx
