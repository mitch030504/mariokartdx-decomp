// ---------------------------------------------------------------------------
// psh.cpp - psh group (continuation pass cont-backend2-res).
// ---------------------------------------------------------------------------
#include "mkdx/render/psh.h"
namespace psh {
GuestPtr g_pshDeviceOwner;                    // 0x00EC337C
s32 g_pshUploadCount;                        // 0x00EC38B4
s32 g_pshStateChangeCount;                   // 0x00EC38B8
s32 g_pshBoundConstantCount;                 // 0x00EC38BC
s32 g_pshGeometryCounters[8];               // 0x00EC2B10
extern const u32 g_pshGeometryModeTable[7];   // 0x005F1700
s32 (*g_memcpyS)(void *, u32, const void *, u32); // 0x009434F8
// 0x008AA7A0 - bind one constant slot by index: a -1 handle fails, a handle
// with bit 30 goes to the +0x28 pool, a negative handle to the +0x70 pool,
// and every bind bumps the global bind counter.
// Original ABI: state in EAX, index in EDX, source in ESI.
// @lift 008AA7A0
// @this eax
// @class PshConstantState
// @branches 3
// @indirect 0
// @extra 0x28,0x70,0x184   (reached through scaled [eax + reg*4 + off] addressing)
bool BindConstantSlot(PshConstantState *state, u32 index,
                      PshTextureSource *source)
{
    s32 handle = state->slots_184[index];
    if (handle == -1)
        return false;

    if (handle & 0x40000000) {
        state->textures_28[state->count_6C] = source->texture->texture;
        ++state->count_6C;
        ++g_pshBoundConstantCount;               // 0x00EC38BC
        return true;
    }

    if (handle < 0) {
        state->textures_70[state->count_B4] = source->texture->texture;
        ++state->count_B4;
        ++g_pshBoundConstantCount;               // 0x00EC38BC
        return true;
    }
    return false;
}
// 0x008AA720 - upload the 8-byte constant selected by index through the
// memcpy_s import; the loop is bounded to one element by the original.
// Original ABI: destination object in EAX, table in EDI, index on the stack.
// @lift 008AA720
// @this none
// @branches 5
// @indirect 1   (memcpy_s through [0x9434F8])
bool CopyConstantBlock(void *dst, PshConstantTable *table, u32 index)
{
    u8 *source = static_cast<u8 *>(dst);
    for (u32 i = 0; i < 1; ++i, source += 8) {
        s32 handle = table->handles_B8[index];
        if (handle == -1)
            return false;

        void *dest;
        if (handle & 0x40000000)
            dest = AsPointer((handle & 0x3FFFFFFF) + table->data_18);
        else if (handle < 0)
            dest = AsPointer((handle & 0x3FFFFFFF) + table->data_1C);
        else
            return false;

        if (dest != nullptr)
            g_memcpyS(dest, 8, source, 8);        // [0x009434F8]
    }
    return true;
}
// 0x008A8420 - set the device state slot (+0x1EC) and its value (+0x1F0) and,
// when either changed, call the device vtable +0x74 with the resource selected
// by the value.
// Original ABI: state object in ECX, {value, subvalue} pair in EDX.
// @lift 008A8420
// @this ecx
// @class PshStateObject
// @branches 9
// @indirect 1   (device vtable +0x74)
// @delegated 0x74   (device vtable slot read, the register is repurposed)
// @extra 0x20   (reached through scaled [ecx + eax*4 + 0x20] addressing)
void SetStateSlot(PshStateObject *state, const u32 *pair)
{
    u32 value = pair[0];
    u32 subvalue = pair[1];
    if (static_cast<u8>(value) == 0)
        subvalue = 1;

    bool changed = false;
    if (state->slot_1EC.byte != static_cast<u8>(value))
        changed = true;

    if (state->value_1F0 != subvalue || changed) {
        state->slot_1EC.dword = value;            // dword store over the byte
        state->value_1F0 = subvalue;

        u32 selector = 0;
        if (state->slot_1EC.byte != 0)
            selector = subvalue - 1;

        GuestPtr resource = state->resources_20[selector];
        if (resource != 0) {
            PshDevice *device =
                *reinterpret_cast<PshDevice **>(AsPointer(g_pshDeviceOwner));
            reinterpret_cast<void (*)(void *, GuestPtr)>(
                device->vtable[0x74 / 4])(device, resource);
        }
    }
}
// 0x008A81D0 - upload a constant block: prime the device with the resource
// at this+0x04, push the caller's values through the device vtable and bump
// the upload counters.
// Original ABI: this in EAX, stack argument, value in EDX, slot array in EDI.
// @lift 008A81D0
// @this eax
// @class PshShaderState
// @branches 0
// @indirect 6   (device vtable +0x34/+0x30/+0x2C/+0x1C/+0x14/+0x44)
// @delegated 0x34   (device vtable slot read, the register is repurposed)
void SetConstantBlock(PshShaderState *state, void *arg, GuestPtr value,
                      GuestPtr *slots)
{
    PshDevice *device =
        *reinterpret_cast<PshDevice **>(AsPointer(g_pshDeviceOwner));

    GuestPtr block = *reinterpret_cast<GuestPtr *>(
        static_cast<u8 *>(arg) + 4);             // [[arg]+4]
    GuestPtr localC = state->resource_04;
    GuestPtr local8 = value;
    u32 local4 = 0;

    reinterpret_cast<void (*)(void *, GuestPtr, u32, u32)>(
        device->vtable[0x34 / 4])(device, block, 0x39, 0);
    reinterpret_cast<void (*)(void *, u32, u32, GuestPtr *, GuestPtr *,
                              u32 *)>(device->vtable[0x30 / 4])(
        device, 0, 1, &localC, &local8, &local4);
    reinterpret_cast<void (*)(void *, GuestPtr)>(
        device->vtable[0x2C / 4])(device, slots[1]);
    reinterpret_cast<void (*)(void *, GuestPtr)>(
        device->vtable[0x1C / 4])(device, slots[2]);
    reinterpret_cast<void (*)(void *, GuestPtr)>(
        device->vtable[0x14 / 4])(device, slots[3]);
    reinterpret_cast<void (*)(void *, u32)>(
        device->vtable[0x44 / 4])(device, 0);

    ++g_pshUploadCount;                          // 0x00EC38B4
    ++g_pshStateChangeCount;                     // 0x00EC38B8
}
// 0x008A8150 - rebind the constant slots: push this+0x04, the caller's value
// and the stack argument through the device vtable, then the three slot
// pointers, and bump the upload counters.
// Original ABI: this in EAX, stack argument, value in EDX, slot array in EDI.
// @lift 008A8150
// @this eax
// @class PshShaderState
// @branches 0
// @indirect 5   (device vtable +0x30/+0x2C/+0x1C/+0x14/+0x44)
void ReadConstantSlots(PshShaderState *state, u32 arg, GuestPtr value,
                       GuestPtr *slots)
{
    PshDevice *device =
        *reinterpret_cast<PshDevice **>(AsPointer(g_pshDeviceOwner));

    // The original also stores this+0x04 into a dead local at [ebp-0xC].
    GuestPtr local8 = state->resource_04;
    u32 local4 = value;
    u32 argValue = arg;

    reinterpret_cast<void (*)(void *, u32, u32, GuestPtr *, u32 *,
                              u32 *)>(device->vtable[0x30 / 4])(
        device, 0, 1, &local8, &local4, &argValue);
    reinterpret_cast<void (*)(void *, GuestPtr)>(
        device->vtable[0x2C / 4])(device, slots[1]);
    reinterpret_cast<void (*)(void *, GuestPtr)>(
        device->vtable[0x1C / 4])(device, slots[2]);
    reinterpret_cast<void (*)(void *, GuestPtr)>(
        device->vtable[0x14 / 4])(device, slots[3]);
    reinterpret_cast<void (*)(void *, u32)>(
        device->vtable[0x44 / 4])(device, 0);

    ++g_pshUploadCount;                          // 0x00EC38B4
    ++g_pshStateChangeCount;                     // 0x00EC38B8
}
// 0x005EA820 - initialise the asset state.
// Original ABI: this in EAX, no stack arguments.
// @lift 005EA820
// @this eax
// @class PshAssetState
// @branches 0
// @indirect 0
// @delegated 0x40..0xC8   (the nine rows are stored as an array)
void InitAssetState(PshAssetState *state)
{
    state->field14 = 1;                        // +0x14
    state->field18 = 1;                        // +0x18
    state->field1C = 1;                        // +0x1C
    state->field20 = 1;                        // +0x20
    state->field24 = 1;                        // +0x24
    state->field28 = 3;                        // +0x28
    state->field2C = 3;                        // +0x2C
    state->field30 = 0;                        // +0x30
    state->field34 = 0;                        // +0x34
    state->field38 = 0;                        // +0x38
    for (int i = 0; i < 9; ++i) {               // +0x3C..+0xC8
        state->rows_3C[i].x = 0.0f;
        state->rows_3C[i].y = 0.0f;
        state->rows_3C[i].z = 0.0f;
        state->rows_3C[i].w = 1.0f;
    }
}
// 0x005F16A0 - map the pass type (0..6) to a mode value through the table
// switch at 0x005F1700, apply it, then add the stream stride to the per-pass
// counter.
// Original ABI: pass in EDI, pass index as the only stack argument (ret 4).
// @lift 005F16A0
// @this edi
// @class PshGeometryPass
// @branches 8
// @indirect 0   (the jump table is the switch; no dispatch(c, _ct) sites)
// @delegatedGlobals 0x5F1700   (the switch replaces the table read)
void GeometryPassHelper(PshGeometryPass *pass, u32 passIndex)
{
    u32 value = 4;
    switch (pass->passType_18) {
    case 0: value = 1; break;
    case 1: value = 2; break;
    case 2: value = 3; break;
    case 3: value = 5; break;
    case 4: value = 0xD; break;
    case 5: value = 0xA; break;
    case 6: break;                            // keeps 4
    default: break;                           // above 6 skips the table
    }
    GuestPtr stream = pass->stream_10;          // +0x10 loaded before the call
    psh_geometry_mode_apply(pass->passType_18, value); // 0x008A8260
    (void)stream;                               // not consumed by the apply in the lift
    g_pshGeometryCounters[passIndex] += pass->streamStride_1C; // 0x00EC2B10
}
// 0x005EA920 - copy the seven source vectors into the parameter block: the
// four stack vectors into +0x3C..+0x78, the EDX vector into +0x7C, the ECX
// vector into +0x8C, and the three optional stack vectors into
// +0x9C/+0xAC/+0xBC (each skipped when its pointer is null).
// Original ABI: block in EAX, two vector pointers in EDX and ECX, seven
// vector pointers on the stack (ret 0x20).
// @lift 005EA920
// @this eax
// @class PshParamBlock
// @branches 3
// @indirect 0
void PshParamUpload(PshParamBlock *block, Vec4 *regEdx, Vec4 *regEcx,
                    Vec4 *argC, Vec4 *arg10, Vec4 *arg14, Vec4 *arg18,
                    Vec4 *arg1C, Vec4 *arg20, Vec4 *arg24)
{
    block->field3C = argC->x;                   // +0x3C
    block->field40 = argC->y;                   // +0x40
    block->field44 = argC->z;                   // +0x44
    block->field48 = argC->w;                   // +0x48
    block->field4C = arg10->x;                  // +0x4C
    block->field50 = arg10->y;                  // +0x50
    block->field54 = arg10->z;                  // +0x54
    block->field58 = arg10->w;                  // +0x58
    block->field5C = arg14->x;                  // +0x5C
    block->field60 = arg14->y;                  // +0x60
    block->field64 = arg14->z;                  // +0x64
    block->field68 = arg14->w;                  // +0x68
    block->field6C = arg18->x;                  // +0x6C
    block->field70 = arg18->y;                  // +0x70
    block->field74 = arg18->z;                  // +0x74
    block->field78 = arg18->w;                  // +0x78
    block->field7C = regEdx->x;                 // +0x7C
    block->field80 = regEdx->y;                 // +0x80
    block->field84 = regEdx->z;                 // +0x84
    block->field88 = regEdx->w;                 // +0x88
    block->field8C = regEcx->x;                 // +0x8C
    block->field90 = regEcx->y;                 // +0x90
    block->field94 = regEcx->z;                 // +0x94
    block->field98 = regEcx->w;                 // +0x98
    if (arg1C != nullptr) {
        block->field9C = arg1C->x;              // +0x9C
        block->fieldA0 = arg1C->y;              // +0xA0
        block->fieldA4 = arg1C->z;              // +0xA4
        block->fieldA8 = arg1C->w;              // +0xA8
    }
    if (arg20 != nullptr) {
        block->fieldAC = arg20->x;              // +0xAC
        block->fieldB0 = arg20->y;              // +0xB0
        block->fieldB4 = arg20->z;              // +0xB4
        block->fieldB8 = arg20->w;              // +0xB8
    }
    if (arg24 != nullptr) {
        block->fieldBC = arg24->x;              // +0xBC
        block->fieldC0 = arg24->y;              // +0xC0
        block->fieldC4 = arg24->z;              // +0xC4
        block->fieldC8 = arg24->w;              // +0xC8
    }
}
}
