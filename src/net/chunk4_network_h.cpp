// chunk4_network_h - B17-net continuation, chunk 4 (block clear, loader
// registration, menu key update).
#include "mkdx/net/chunk4_network.h"
namespace mkdx {
    namespace net {
// --- external call targets used in this file -------------------------------
void guest_memset(void *dst, int32_t value, uint32_t count);  // 0x008C6F7E
uint32_t clTexture__vtable_init_00836AD0(void *self);         // 0x00836AD0 (arg in ECX)
void clTexture__helper_00836CD0(uint32_t object);              // 0x00836CD0 (arg in EDI)
void CHandle__vtable_init_004B75D0(void *owner, uint32_t value, uint32_t regEcx,
                                  uint32_t regEdx);           // 0x004B75D0
// @lift 008C9D10
// @this ebx
// @class NetClearTarget
// @branches 4
// @indirect 0
// @extra 0x278 0x27C 0x280 0x284
//
// Clears a large target once its +0x24 byte is clear: eight 0x1C-stride
// entries each clear two buffers, four 0x10-stride entries do the same, then
// the +0x274 buffer (count at +0x270), the +0x268 dword and four floats.
// The object arrives on the stack (ret 4).
void network__member_008C9D10(NetClearTarget *target)
{
    if (target->byte_24 != 0)
        return;
    uint8_t *entry = reinterpret_cast<uint8_t *>(target) + 0x38;
    for (int i = 8; i != 0; --i, entry += 0x1C) {
        guest_memset(entry, 0, *reinterpret_cast<uint32_t *>(entry + 4) * 4);
        guest_memset(*reinterpret_cast<void **>(entry + 0xE0), 0,
                     *reinterpret_cast<uint32_t *>(entry + 0xE4) * 4);
    }
    uint8_t *block = reinterpret_cast<uint8_t *>(target) + 0x1EC;
    for (int i = 4; i != 0; --i, block += 0x10) {
        guest_memset(*reinterpret_cast<void **>(block), 0,
                     *reinterpret_cast<uint32_t *>(block + 4) * 4);
        guest_memset(*reinterpret_cast<void **>(block + 0x40), 0,
                     *reinterpret_cast<uint32_t *>(block + 0x44) * 4);
    }
    if (target->field_274 != 0)
        guest_memset(reinterpret_cast<void *>(target->field_274), 0,
                     target->field_270 * 4);
    target->field_268 = 0;
    target->float_278 = 0.0f;
    target->float_27C = 0.0f;
    target->float_280 = 0.0f;
    target->float_284 = 0.0f;
}
// @lift 00723490
// @this edi
// @class NetLoadOwner
// @branches 5
// @indirect 4
// @extra 0x1A8
//
// Walks field_58 entries at +0x17C in 8-byte steps. Entries whose kind-table
// byte is clear are zeroed. Otherwise a 0x144-byte block is malloc'd (with the
// live-block counter bumped); a failed allocation builds an error message and
// shows it with MessageBoxA, a successful one goes through the clTexture
// retry helper. Both then resolve the record cell from the +0x1B8 table
// (indirect when its +0x14 dword is at least 0x10), initialise it and publish
// the slot as a dword of the +0x1A8 array at index*0x20, storing the address
// back into the entry.
void network__member_00723490(NetLoadOwner *owner)
{
    uint32_t index = 0;
    if (static_cast<int32_t>(owner->field_58) <= 0)
        return;
    uint32_t *entry = reinterpret_cast<uint32_t *>(
        reinterpret_cast<uint8_t *>(owner) + 0x17C);
    for (;;) {
        uint32_t kind = entry[-1];
        uint32_t scaled = kind * 7;
        if (*reinterpret_cast<uint8_t *>(owner->field_188 + scaled * 4 + 0x18) == 0) {
            *entry = 0;
            goto advance;
        }
        {
            uint32_t allocIndex = kind - owner->field_4C;
            ++g_liveBlockCount;
            void *block = g_malloc(0x144);
            uint32_t slotValue;
            if (block != 0) {
                slotValue = clTexture__vtable_init_00836AD0(block);
                goto register_cell;
            }
            g_changeDisplaySettingsW(block, reinterpret_cast<uint32_t>(block));
            g_sprintf(g_errorBuffer, g_errorFormat, 0x144, g_liveBlockCount);
            g_messageBoxA(nullptr, g_errorBuffer, g_errorCaption, 0x51000);
            slotValue = 0;
        register_cell:
            {
                uint32_t cellAddr = owner->field_1B8 + allocIndex * 7 * 4;
                uint32_t cell = cellAddr;
                if (*reinterpret_cast<uint32_t *>(cellAddr + 0x14) >= 0x10)
                    cell = *reinterpret_cast<uint32_t *>(cellAddr);
                clTexture__helper_00836CD0(cell);
                NetLoadTable *records = reinterpret_cast<NetLoadTable *>(owner);
                uint32_t byteOffset = allocIndex * 0x20;
                uint8_t *recordBase = reinterpret_cast<uint8_t *>(
                    static_cast<uintptr_t>(records->field_1A8));
                *reinterpret_cast<uint32_t *>(recordBase + byteOffset) = slotValue;
                *entry = records->field_1A8 + byteOffset;
            }
        }
    advance:
        ++index;
        entry += 2;
        if (static_cast<int32_t>(index) < static_cast<int32_t>(owner->field_58))
            continue;
        return;
    }
}
namespace {

// Pushes key/value through the setter at +0x14 of the object referenced by
// host+0x58; the receiver is host+0x58 itself.
void SetKey(void *host, uint32_t key, uint32_t value)
{
    uint8_t *slice = static_cast<uint8_t *>(host) + 0x58;
    void *inner = *reinterpret_cast<void **>(slice);
    void (*set)(void *, uint32_t, uint32_t) =
        *reinterpret_cast<void (**)(void *, uint32_t, uint32_t)>(
            static_cast<uint8_t *>(inner) + 0x14);
    set(slice, key, value);
}

}  // namespace
// @lift 007768C0
// @this edi
// @class MenuUpdateObject
// @branches 12
// @indirect 1
// @extra 0x4
//
// Menu update: three float thresholds gate the +0xA4/+0xA5/+0xA2 latches
// (each sets its byte and, when a menu tick owner exists, calls the CHandle
// helper). The third threshold also refreshes ten key bindings: for each
// index the setter at +0x84/+0x58 receives the key from the 0xA9CB48 table
// and whether +0x9C equals the index, then +0xA2 is set.
void network__member_007768C0(MenuUpdateObject *menu)
{
    if (ParityEven(FpuCompareAh(g_menuThresholdA, menu->field_04) & 0x41))
        goto second;
    if (menu->byte_A4 != 0)
        goto second;
    if (g_menuTickOwner != nullptr)
        CHandle__vtable_init_004B75D0(g_menuTickOwner, 0x61B, 0, 5);
    menu->byte_A4 = 1;
    goto third;
second:
    if (ParityEven(FpuCompareAh(g_menuThresholdB, menu->field_04) & 0x41))
        goto third;
    if (menu->byte_A5 != 0)
        goto third;
    if (g_menuTickOwner != nullptr)
        CHandle__vtable_init_004B75D0(g_menuTickOwner, 0x61C, 0, 5);
    menu->byte_A5 = 1;
third:
    if (ParityEven(FpuCompareAh(g_menuThresholdC, menu->field_04) & 0x41))
        goto tail;
    if (menu->byte_A2 != 0)
        goto tail;
    for (uint32_t i = 0; i < 10; ++i)
        SetKey(menu->field_84, g_menuKeyTable[i], menu->field_9C == i ? 1 : 0);
    menu->byte_A2 = 1;
tail:
    if (menu->byte_A5 != 0 && menu->byte_A4 != 0 && menu->byte_A2 != 0) {
        NetLobbyRoot *lobby = static_cast<NetLobbyRoot *>(g_netLobbyRoot);
        lobby->byte_165 = 1;
        menu->field_8C = 8;
    }
}
    }
}
