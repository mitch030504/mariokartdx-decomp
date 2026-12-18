// ---------------------------------------------------------------------------
// d3d10_resource.cpp - d3d10-resource group (continuation pass
// cont-backend4-res): MSVC vector instantiations and offset relocation.
// ---------------------------------------------------------------------------
#include "mkdx/render/d3d10_resource.h"
namespace d3d10_res {
// ---------------------------------------------------------------------------
// 0x00411C30 - reserve 0x1C-byte elements
// ---------------------------------------------------------------------------
// 0x00411C30 - reserve `count` elements of a vector of 0x1C-byte elements:
// reject count above max_size (0x9249249) with the length_error text at
// 0x99C72C, grow only when the current capacity is smaller: allocate the new
// buffer (0x4291B0 when count is non-zero), transfer the old range
// (0x412200), destroy and free the old buffer (0x943480, counter 0xEAF02C),
// then reset begin/end/capacity.
// Original ABI: vector in ECX, count on the stack (ret 4).
// @lift 00411C30
// @this edi the vector (Vector1C; this arrives in ECX and is moved to EDI)
// @class Vector1C
// @branches 6
// @indirect 1
// @extra 0x0   (offset 0 has no displacement in the lift)
// @delegatedGlobals 0xA57ABC   (/GS cookie, compiler prologue only)
void Vector1CReserve(Vector1C *self, u32 count)
{
    if (count > 0x9249249u)                          // max_size()
        ThrowLengthError("vector<T> too long");      // 0x008B2BC6, text 0x99C72C
    u32 capacity = static_cast<u32>(self->capacityEnd - self->begin) / 0x1C;
    if (capacity >= count)
        return;
    u8 *newBegin = count != 0 ? AllocateRecord1C(count) : nullptr; // 0x004291B0
    TransferRecord1C(newBegin, self->begin, self->end, count);      // 0x00412200
    if (self->begin != nullptr) {
        // The original walks the elements (trivial destructor, no calls).
        --g_heapAllocCount;                          // 0x00EAF02C
        g_free943480(self->begin);                    // 0x00943480
    }
    u32 size = static_cast<u32>(self->end - self->begin) / 0x1C;
    self->begin = newBegin;
    self->end = newBegin + size * 0x1C;
    self->capacityEnd = newBegin + count * 0x1C;
}
// ---------------------------------------------------------------------------
// 0x00414090 - reserve 0x34-byte records
// ---------------------------------------------------------------------------
// 0x00414090 - reserve `count` elements of a vector of 0x34-byte records: the
// same reserve shape as 0x00411C30 with max_size 0x4EC4EC4, allocation
// 0x414420 and range transfer 0x415380.
// Original ABI: vector in ECX, count on the stack (ret 4).
// @lift 00414090
// @this edi the vector (Record34Vector; this arrives in ECX and is moved to EDI)
// @class Record34Vector
// @branches 5
// @indirect 1
// @extra 0x0   (offset 0 has no displacement in the lift)
// @delegatedGlobals 0xA57ABC   (/GS cookie, compiler prologue only)
void Vector34Reserve(Record34Vector *self, u32 count)
{
    if (count > 0x4EC4EC4u)                           // max_size()
        ThrowLengthError("vector<T> too long");      // 0x008B2BC6, text 0x99C72C
    u32 capacity = static_cast<u32>(self->capacityEnd - self->begin) / 0x34;
    if (capacity >= count)
        return;
    u8 *newBegin = AllocateRecord34(count);           // 0x00414420 (count in ECX)
    TransferRecord34(newBegin, self->begin, self->end, count);      // 0x00415380
    if (self->begin != nullptr) {
        // The original walks the elements (trivial destructor, no calls).
        --g_heapAllocCount;                          // 0x00EAF02C
        g_free943480(self->begin);                    // 0x00943480
    }
    u32 size = static_cast<u32>(self->end - self->begin) / 0x34;
    self->begin = newBegin;
    self->end = newBegin + size * 0x34;
    self->capacityEnd = newBegin + count * 0x34;
}
// ---------------------------------------------------------------------------
// 0x004141B0 - resize the clTexture vector
// ---------------------------------------------------------------------------
// 0x004141B0 - resize a vector of 0x144-byte clTexture elements to `count`:
// when the current size is larger, erase the tail through 0x414480; when it is
// smaller, reserve the difference (0x4144E0), construct the new elements
// (0x414C70) and rewrite end. The value argument is only forwarded.
// Original ABI: vector in EDI, count in EAX, element value in ECX.
// @lift 004141B0
// @this edi the vector (TextureVector)
// @class TextureVector
// @branches 2
// @indirect 0
// @extra 0x0   (offset 0 has no displacement in the lift)
void Vector144Resize(TextureVector *self, u32 count, u32 value)
{
    u32 local = value;
    u32 size = static_cast<u32>(self->end - self->begin) / 0x144;
    if (size > count) {
        EraseTextureRange(self, &local, self->begin + count * 0x144,
                          self->end);                // 0x00414480
        return;
    }
    if (size == count)
        return;
    ReserveTextureMore(self, count - size);          // 0x004144E0
    u32 size2 = static_cast<u32>(self->end - self->begin) / 0x144;
    ConstructTextureArray(self->end, count - size2, local); // 0x00414C70
    u32 size3 = static_cast<u32>(self->end - self->begin) / 0x144;
    self->end += (count - size3) * 0x144;
}
// ---------------------------------------------------------------------------
// 0x00414260 - resize the clAppCameraBase vector
// ---------------------------------------------------------------------------
// 0x00414260 - resize a vector of 0x1A8-byte clAppCameraBase elements to
// `count`: erase the tail through 0x4150F0 when shrinking, otherwise reserve
// (0x4145B0), construct (0x414D90) and rewrite end.
// Original ABI: vector in EDI, count in EAX, element value in ECX.
// @lift 00414260
// @this edi the vector (AppCameraVector)
// @class AppCameraVector
// @branches 3
// @indirect 0
// @extra 0x0   (offset 0 has no displacement in the lift)
void Vector1A8Resize(AppCameraVector *self, u32 count, u32 value)
{
    u32 local = value;
    u32 size = static_cast<u32>(self->end - self->begin) / 0x1A8;
    if (size > count) {
        if (self->begin + count * 0x1A8 != self->end)
            self->end = EraseCameraElements(self->end, self->end,
                                            local);  // 0x004150F0
        return;
    }
    if (size == count)
        return;
    ReserveCameraMore(self, count - size);           // 0x004145B0
    u32 size2 = static_cast<u32>(self->end - self->begin) / 0x1A8;
    ConstructCameraRange(self->end, count - size2, local); // 0x00414D90
    u32 size3 = static_cast<u32>(self->end - self->begin) / 0x1A8;
    self->end += (count - size3) * 0x1A8;
}
// ---------------------------------------------------------------------------
// 0x0089B630 - relocate the stored offsets of a loaded resource object
// ---------------------------------------------------------------------------
// Rebase an offset field: -1 means "not present" and becomes 0, anything else
// is a file offset that is increased by the base.
static u32 RebaseOffset(u32 value, u32 delta)
{
    return value == 0xFFFFFFFFu ? 0u : value + delta;
}
// 0x0089B630 - rebase every offset field of the object: all fields by the
// base value (first register argument) except +0x14/+0x160/+0x1A8 which are
// rebased by the second stack argument; the +0x50 sub-object is fixed up
// through 0x0089A690 first. The array at +0x04 is relocated through
// 0x0089C2C0 and its base is added to the result.
// Original ABI: base value in EAX, object at [esp+4], delta at [esp+8] (ret 8).
// @lift 0089B630
// @branches 15
// @indirect 0
u32 RelocateResourceOffsets(ResourceReloc *object, u32 base, u32 delta)
{
    object->field18 = RebaseOffset(object->field18, base);   // +0x18
    SubObjectFixup50(&object->sub50);                         // 0x0089A690, +0x50
    object->field5C = RebaseOffset(object->field5C, base);    // +0x5C
    object->field88 = RebaseOffset(object->field88, base);    // +0x88
    object->field8C = RebaseOffset(object->field8C, base);    // +0x8C
    object->field160 = RebaseOffset(object->field160, delta); // +0x160
    object->field17C = RebaseOffset(object->field17C, base);  // +0x17C
    object->field180 = RebaseOffset(object->field180, base);  // +0x180
    object->field184 = RebaseOffset(object->field184, base);  // +0x184
    object->field188 = RebaseOffset(object->field188, base);  // +0x188
    object->field1A8 = RebaseOffset(object->field1A8, delta); // +0x1A8
    object->field1B0 = RebaseOffset(object->field1B0, base);  // +0x1B0
    object->field1B4 = RebaseOffset(object->field1B4, base);  // +0x1B4
    object->field208 = RebaseOffset(object->field208, base);  // +0x208
    object->field20C = RebaseOffset(object->field20C, base);  // +0x20C
    object->field14 = RebaseOffset(object->field14, delta);   // +0x14
    u32 arrayBase = object->arrayBase04;                      // +0x04
    return RelocateResourceArray(object, base, delta) + arrayBase; // 0x0089C2C0
}
// ---------------------------------------------------------------------------
// 0x0075C780 - scan the 0x24-byte record array and fill the flag tables
// ---------------------------------------------------------------------------
// 0x0075C780 - walk the record array of the resource reached through
// [0xEC2A28]+0xC->+0x18 (0x24-byte records) and, for each inner index j in
// 0..0x1D matching a record's +0x00, set the j-th pair flag and entry flag,
// record +0x04 == 1, and when +0x0C / +0x10 are non-zero record the
// +0x18 == 1 / +0x1C == 1 results in the entry's +0x02 / +0x04 bytes.
// No this register, no arguments.
// Note: the inner loop reloads EDX from the record offset before every
// iteration (the lift's EDX is the offset at 0x75C7D5 in every path).
// @lift 0075C780
// @branches 6
// @indirect 0
void ScanRecords75C780()
{
    RecordHolder *holder = reinterpret_cast<RecordHolder *>(
        *reinterpret_cast<u8 **>(AsPointer(g_recordOwnerEC2A28)) + 0xC);
    // holder = [[0xEC2A28]+0xC]+0x18 - see below
    FlagTableObject *table = reinterpret_cast<FlagTableObject *>(
        AsPointer(g_flagTableEAEE5C));        // 0x00EAEE5C
    RecordHolder *records = reinterpret_cast<RecordHolder *>(
        *reinterpret_cast<u8 **>(
            reinterpret_cast<u8 *>(holder) + 0x18));
    u32 count = static_cast<u32>(records->recordEnd - records->recordBegin) / 0x24;
    if (count == 0)
        return;
    u32 processed = 0;
    u32 offset = 0;
    do {
        for (u32 j = 0; j < 0x1E; ) {
            Record24 *record = reinterpret_cast<Record24 *>(
                reinterpret_cast<u8 *>(records->recordBegin) + offset);
            if (record->field00 == j) {
                table->pairs[j].flag = 1;
                table->pairs[j].match1 = record->field04 == 1 ? 1 : 0;
                FlagEntry6 *entry = &table->entries[j];
                entry->flag = 1;
                if (record->field0C != 0) {
                    entry->flag6AE = 1;
                    entry->match6 = record->field18 == 1 ? 1 : 0;
                }
                if (record->field10 != 0) {
                    entry->flag6B0 = 1;
                    entry->match7 = record->field1C == 1 ? 1 : 0;
                }
            }
            j += 1;
        }
        processed += 1;
        offset += 0x24;
    } while (processed < count);
}
// ---------------------------------------------------------------------------
// 0x0041D7D0 - create the seven texture/view slots
// ---------------------------------------------------------------------------
// 0x0041D7D0 - walk the seven 0x144-byte slots based at +0x10624: run the
// slot interface's vtable +0x04, remap the per-slot format, create the texture
// through the device wrapper's vtable +0x124, then the two views through
// +0x12C/+0x130 (format 0x2C/0x2D -> 0x2E). Every HRESULT is checked
// negative (skip the slot); on success store the extent and the created byte.
// Original ABI: this in ECX, width/height on the stack (ret 8).
// Note: the device wrapper's first dword is the interface whose vtable holds
// the create slots; the wrapper itself is passed as the first stack argument.
// @lift 0041D7D0
// @this ecx anchors the slot array at +0x10624 (slot accesses via ESI)
// @delegated 0x124 0x12C 0x130   (device interface vtable slots, not fields of this)
// @extra 0x0 0x135 0x138 0x13C 0x140   (slot fields reached through ESI)
// @branches 11
// @indirect 4
// @delegatedGlobals 0xA57ABC   (/GS cookie, compiler prologue only)
void CreateSlotTextures(void *self, u32 width, u32 height)
{
    static const u32 formats[7] = {0x1C, 0x1C, 0x1C, 2, 0x1C, 0x1C, 0xA};
    u8 *slotBase = reinterpret_cast<u8 *>(self) + 0x10624; // slot 0
    for (u32 i = 0; i < 7; ++i) {
        ResourceSlot144 *slot = reinterpret_cast<ResourceSlot144 *>(
            slotBase + i * 0x144);
        void *device = AsPointer(g_d3d10Device);          // 0x00EABAA8
        if (device == nullptr)
            continue;
        // Slot interface: vtable +0x04 with the slot address as this.
        void **ifaceVtable = *reinterpret_cast<void ***>(slot);
        reinterpret_cast<void (*)(void *)>(ifaceVtable[0x04 / 4])(slot);
        u32 format = formats[i];
        if (format == 0x2E || format == 0x2D)
            format = 0x2C;
        Texture2DDesc desc = {width, height, 1, 1, format, 1, 0, 0, 0x28, 0, 0};
        void **deviceVtable = *reinterpret_cast<void ***>(device);
        typedef s32 (*DeviceCall)(void *, const void *, const void *,
                                  const void *);
        s32 hr = reinterpret_cast<DeviceCall>(
            deviceVtable[0x124 / 4])(device, &desc, nullptr, &slot->texture);
        if (hr < 0)
            continue;
        u32 viewFormat = format;
        if (viewFormat == 0x2C || viewFormat == 0x2D)
            viewFormat = 0x2E;
        ShaderResourceViewDesc view1 = {viewFormat, 4, 0, 1};
        hr = reinterpret_cast<DeviceCall>(
            deviceVtable[0x12C / 4])(device, AsPointer(slot->texture), &view1,
                                     reinterpret_cast<u8 *>(slot) + 0x10C);
        if (hr < 0)
            continue;
        // The second view's mipLevels is never written by the original.
        ShaderResourceViewDesc view2 = {viewFormat, 4, 0, 0};
        hr = reinterpret_cast<DeviceCall>(
            deviceVtable[0x130 / 4])(device, AsPointer(slot->texture), &view2,
                                     reinterpret_cast<u8 *>(slot) + 0x110);
        if (hr < 0)
            continue;
        slot->width = width;                             // +0x13C
        slot->height = height;                           // +0x140
        slot->field135 = 1;                              // +0x135
    }
}
// ---------------------------------------------------------------------------
// 0x00406A90 - destroy the texture subsystem
// ---------------------------------------------------------------------------
// 0x00406A90 - destructor body of the big texture-owning object: base
// destructor, then the clTexture members from +0x5BD8 down to +0x3D8 (array
// members through the EH vector destructor iterator 0x8C69E3, single members
// through 0x836B40), then the eight 0x68-byte blocks at +0x0C.
// Original ABI: this on the stack (ret 4).
// @lift 00406A90
// @this none (this on the stack; the object is moved to ESI)
// @branches 0
// @indirect 0
// @delegatedGlobals 0xA57ABC   (/GS cookie, compiler prologue only)
void DestroyTextureSubsystem(TextureSubsystem *self)
{
    BaseDtor407FF0(self);                               // 0x00407FF0
    // textures4510[19..18]                              +0x5BD8
    DestroyArrayElements(&self->textures4510[18], 0x144, 2,
                         [](void *e) { static_cast<clTexture *>(e)->~clTexture(); });
    self->textures4510[17].~clTexture();                 // +0x5A94, 0x00836B40
    self->textures4510[16].~clTexture();                 // +0x5950
    DestroyArrayElements(&self->textures4510[14], 0x144, 2, [](void *e) { static_cast<clTexture *>(e)->~clTexture(); }); // +0x56C8
    DestroyArrayElements(&self->textures4510[12], 0x144, 2, [](void *e) { static_cast<clTexture *>(e)->~clTexture(); }); // +0x5440
    self->textures4510[11].~clTexture();                 // +0x52FC
    self->textures4510[10].~clTexture();                 // +0x51B8
    self->textures4510[9].~clTexture();                  // +0x5074
    self->textures4510[8].~clTexture();                  // +0x4F30
    self->textures4510[7].~clTexture();                  // +0x4DEC
    self->textures4510[6].~clTexture();                  // +0x4CA8
    self->textures4510[5].~clTexture();                  // +0x4B64
    self->textures4510[4].~clTexture();                  // +0x4A20
    self->textures4510[3].~clTexture();                  // +0x48DC
    self->textures4510[2].~clTexture();                  // +0x4798
    self->textures4510[1].~clTexture();                  // +0x4654
    self->textures4510[0].~clTexture();                  // +0x4510
    DestroyArrayElements(&self->textures3F54[0], 0x144, 4, [](void *e) { static_cast<clTexture *>(e)->~clTexture(); });  // +0x3F54
    DestroyArrayElements(&self->textures16D4[0], 0x144, 0x20, [](void *e) { static_cast<clTexture *>(e)->~clTexture(); }); // +0x16D4
    self->textures3D8[14].~clTexture();                  // +0x1590
    self->textures3D8[13].~clTexture();                  // +0x144C
    self->textures3D8[12].~clTexture();                  // +0x1308
    self->textures3D8[11].~clTexture();                  // +0x11C4
    DestroyArrayElements(&self->textures3D8[9], 0x144, 2, [](void *e) { static_cast<clTexture *>(e)->~clTexture(); });   // +0xF3C
    DestroyArrayElements(&self->textures3D8[7], 0x144, 2, [](void *e) { static_cast<clTexture *>(e)->~clTexture(); });   // +0xCB4
    self->textures3D8[6].~clTexture();                   // +0xB70
    self->textures3D8[5].~clTexture();                   // +0xA2C
    self->textures3D8[4].~clTexture();                   // +0x8E8
    self->textures3D8[3].~clTexture();                   // +0x7A4
    self->textures3D8[2].~clTexture();                   // +0x660
    self->textures3D8[1].~clTexture();                   // +0x51C
    self->textures3D8[0].~clTexture();                   // +0x3D8
    DestroyArrayElements(&self->blocksC[0], 0x68, 8,     // +0x0C
                         reinterpret_cast<void (*)(void *)>(&DestroyBlock68));
}
// ---------------------------------------------------------------------------
// 0x0073F0C0 - animate the two effect values from the timer
// ---------------------------------------------------------------------------
// x87 unordered test (C2 set: neither less, greater nor equal).
static bool IsUnordered(f32 a, f32 b)
{
    return !(a < b) && !(a > b) && !(a == b);
}
// 0x0073F0C0 - when the actor's +0x253C byte is set and the scene root
// exists: read a three-float vector (from 0xEAEE88 when present), gate it by
// the +0x2541 direction byte against two double thresholds (also setting the
// +0x4468 host's +0x111B0 flag to 1 or 0), advance the timer-driven pair
// 0xAA5888/0xAA588C, and when the period 0xEC5428 exceeds the phase reset the
// pair and notify the scene; finally store the positive phase (or 0) into the
// host's +0x111A4.
// Original ABI: object in EAX (moved to ESI), no stack arguments.
// Note: the x87 ZF after `test ah,0x41` means "greater", not "equal":
// C3|C0 is 0 only when ST(0) > source.
// @lift 0073F0C0
// @this esi the object (this arrives in EAX and is moved to ESI)
// @class SceneActor73
// @branches 14
// @indirect 3
void AnimateEffectValues73F0C0(SceneActor73 *actor)
{
    if (actor->field253C == 0)                           // +0x253C
        return;
    SceneRoot73 *root = reinterpret_cast<SceneRoot73 *>(
        AsPointer(g_pSceneRoot));                       // 0x00EAD0B0
    if (root == nullptr)
        return;
    Vec4 vector = {0.0f, 0.0f, 0.0f, 0.0f};              // [ebp-0x10..-0x08]
    if (g_objectEAEE88 != 0) {                           // 0x00EAEE88
        Vec4 *result = GetVector430150(AsPointer(g_objectEAEE88), &vector);
        vector.x = result->x;
        vector.y = result->y;
        vector.z = result->z;
    }
    EffectParamHost *host = reinterpret_cast<EffectParamHost *>(
        AsPointer(root->field4468));                     // +0x4468
    if (actor->field2541 != 0) {                         // +0x2541
        if (host != nullptr)
            host->field111B0 = 1.0f;                     // +0x111B0
        if (IsUnordered(vector.x, static_cast<f32>(g_doubleA17C48))) // 0x00A17C48
            return;
    } else {
        if (host != nullptr)
            host->field111B0 = 0.0f;                     // +0x111B0
        if (!(vector.x >= g_doubleA17C40))               // below (or NaN)
            return;
    }
    // Timer-driven animation.
    u32 (*timer)() = g_timerFn9434D0;                    // 0x009434D0
    if ((g_timerFlagsEC542C & 1) == 0) {                 // 0x00EC542C
        g_timerFlagsEC542C |= 1;
        g_timerPeriodEC5428 = static_cast<f32>(static_cast<s32>(timer() & 0x3FF)) *
                              static_cast<f32>(g_doubleA17C38) *
                              static_cast<f32>(g_doubleA17868); // 0x00EC5428
    }
    g_animPhaseAA5888 = g_animPhaseAA5888 - g_animStepAA588C;  // 0x00AA5888
    if (!IsUnordered(g_floatA17C30, g_animStepAA588C))   // 0x00A17C30
        g_animStepAA588C = g_animStepAA588C * static_cast<f32>(g_doubleA17C28);
    if (g_timerPeriodEC5428 > g_animPhaseAA5888) {       // 0x41 mask: greater
        g_animPhaseAA5888 = g_animResetA98BCD8;          // 0x0098BCD8
        g_animStepAA588C = g_animResetB98BCE4;           // 0x0098BCE4
        g_timerPeriodEC5428 = static_cast<f32>(static_cast<s32>(timer() & 0x3FF)) *
                              static_cast<f32>(g_doubleA17C38) *
                              static_cast<f32>(g_doubleA17880) -
                              static_cast<f32>(g_doubleA176A0);
        s32 phase = static_cast<s32>(timer()) % 4;      // sign-preserving remainder
        UpdateSceneTimer4096B0(root, phase);             // 0x004096B0
    }
    f32 value = g_animPhaseAA5888 > g_doubleA176A0       // 0x00A176A0
                    ? g_animPhaseAA5888 : 0.0f;
    if (host != nullptr)
        host->field111A4 = value;                        // +0x111A4
}
// ---------------------------------------------------------------------------
// 0x00412690 - initialise the effect subsystem slots and index buffer
// ---------------------------------------------------------------------------
// 0x00412690 - initialise the [0xEAD0B8] object: eight 0x90-byte slot blocks,
// eight zero dwords, a 0x32-element reservation of the +0x480 vector, then a
// 66-dword triangle-fan index table uploaded as a 0x108-byte index buffer
// (bind flags 2) through device vtable +0x11C into +0x760.
// No arguments, no this register.
// Note: the table tail is (0xC, 0xB) - the last triangle's third index is not
// written (the table is exactly 66 dwords).
// @lift 00412690
// @branches 1
// @indirect 1
// @delegatedGlobals 0xA57ABC   (/GS cookie, compiler prologue only)
void InitEffectSubsystem()
{
    EffectSubsystem *self = reinterpret_cast<EffectSubsystem *>(
        AsPointer(g_effectSubsystemEAD0B8));         // 0x00EAD0B8
    for (u32 i = 0; i < 8; ++i) {
        EffectBlock90 *block = &self->blocks[i];      // + i*0x90
        block->field00 = 1;                           // +0x00
        block->field04 = 3;                           // +0x04
        block->field50 = g_floatA17770;                // +0x50, 0x00A17770 (500.0)
        block->field58 = 1.0f;                         // +0x58
        block->field5C = 0.0f;                         // +0x5C
        block->field60 = 0.0f;                         // +0x60
        block->field64 = g_float98CE18;                // +0x64, 0x0098CE18
        block->field68 = g_float99239C;                // +0x68, 0x0099239C
        self->fields490[i] = 0;                        // +0x490 + i*4
    }
    Vector34Reserve(&self->vector480, 0x32);           // 0x00414090
    // Triangle-fan index table: 12 fan triangles, a rewritten last index and
    // the (k, k-1, 0) pairs.
    u32 index[66];
    u32 cursor = 0;
    u32 value = 2;
    u32 count = 0xC;
    do {
        index[cursor++] = 0;
        index[cursor++] = value - 1;
        index[cursor++] = value;
        ++value;
    } while (--count != 0);
    index[cursor - 1] = 0;                             // the 12th fan triangle
    index[cursor++] = 0;
    for (u32 k = 3; k <= 0xC; ++k) {
        index[cursor++] = k;
        index[cursor++] = k - 1;
        if (k < 0xC)
            index[cursor++] = 0;
    }
    BufferDesc5 desc = {0x108, 0, 2, 0, 0};
    u32 subresource[3] = {AsGuestPtr(index), 0, 0};    // only sysMem is written
    void *device = AsPointer(g_d3d10Device);            // 0x00EABAA8
    void **deviceVtable = *reinterpret_cast<void ***>(device);
    typedef s32 (*CreateBuffer5Fn)(void *, const BufferDesc5 *, const u32 *,
                                   GuestPtr *);
    reinterpret_cast<CreateBuffer5Fn>(
        deviceVtable[0x11C / 4])(device, &desc, subresource,
                                &self->indexBuffer760); // +0x760
}
// ---------------------------------------------------------------------------
// 0x00410D00 - build the 29 scaled vertex records and upload them
// ---------------------------------------------------------------------------
// 0x00410D00 - output object in EDI (return when null), source in EDX. The
// table walk reads a 7-float window (stride 6) per record; every written float
// is the window value times the source scale times the two double constants,
// rounded once by the dword store (x87 extended precision inside).
// Then: when the output's +0x00 buffer is null create it through device
// vtable +0x11C (0x570 bytes, bind flags 1 = vertex buffer) with the records
// as initial data, else update it through vtable +0x88.
// No this register; no stack arguments.
// Note: the table value at window index 6 is loaded but never stored (it is
// the next record's first value).
// @lift 00410D00
// @this edi the output object (VertexBufferOut)
// @class VertexBufferOut
// @extra 0x0   (offset 0 has no displacement in the lift)
// @branches 3
// @indirect 2
// @delegatedGlobals 0xA57ABC   (/GS cookie, compiler prologue only)
void BuildEffectVertexData(VertexBufferOut *out, EffectSource *source)
{
    if (out == nullptr)
        return;
    const double k1 = g_doubleA17740;                    // 0x00A17740
    const double k2 = g_doubleA17A98;                    // 0x00A17A98
    const f32 scale = source->scale50;                   // +0x50
    VertexRecord30 records[29];                         // [ebp-0x574]
    const f32 *window = reinterpret_cast<const f32 *>(0x00A950C8u); // static table
    VertexRecord30 *record = records;
    while (window < &g_tableEndA95384) {                 // 0x00A95384
        record->field00 = static_cast<f32>(window[0] * scale * k1 * k2); // +0x00
        record->field04 = static_cast<f32>(scale * window[1] * k1 * k2); // +0x04
        record->field08 = static_cast<f32>(window[2] * scale * k1 * k2); // +0x08
        record->field0C = 1.0f;                          // +0x0C
        record->field18 = static_cast<f32>(window[3] * scale * k1 * k2); // +0x18
        record->field1C = static_cast<f32>(window[4] * scale * k1 * k2); // +0x1C
        record->field20 = static_cast<f32>(window[5] * scale * k1 * k2); // +0x20
        record->field24 = 1.0f;                          // +0x24
        window += 6;
        ++record;
    }
    void *device = AsPointer(g_d3d10Device);              // 0x00EABAA8
    void **deviceVtable = *reinterpret_cast<void ***>(device);
    if (out->buffer == 0) {                              // +0x00
        BufferDesc5 desc = {0x570, 0, 1, 0, 0};
        u32 subresource[3] = {AsGuestPtr(records), 0, 0};
        typedef s32 (*CreateBuffer5Fn)(void *, const BufferDesc5 *,
                                       const u32 *, GuestPtr *);
        reinterpret_cast<CreateBuffer5Fn>(
            deviceVtable[0x11C / 4])(device, &desc, subresource,
                                    &out->buffer);       // +0x00
    } else {
        typedef void (*UpdateSubresourceFn)(void *, GuestPtr, u32, u32,
                                            const void *, u32, u32);
        reinterpret_cast<UpdateSubresourceFn>(
            deviceVtable[0x88 / 4])(device, out->buffer, 0, 0, records, 0, 0);
    }
}
}
