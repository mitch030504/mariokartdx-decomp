// clNBGPSyncClock - sync clock record.
#include "mkdx/net/clNBGPSyncClock.h"
namespace mkdx {
    namespace net {
// @lift 006F8AF0
// @this ecx
// @class clNBGPSyncClock
// @branches 2
// @indirect 0
//
// `ret 8` (object + two stack arguments).
//   if (available < 0x10) return available - 0x10;
//   if (field_04 != 0x10) return 0;
//   field_10 = src[0]; field_14 = src[1]; field_18 = src[2]; field_1C = src[3];
//   return 0x10;
int clNBGPSyncClock::ImportTime(const void *src, int available)
{
    if (available < 0x10)
        return available - 0x10;
    if (field_04 != 0x10)
        return 0;
    const uint32_t *words = static_cast<const uint32_t *>(src);
    field_10 = words[0];
    field_14 = words[1];
    field_18 = words[2];
    field_1C = words[3];
    return 0x10;
}
// @lift 006F8B40
// @this ecx
// @class clNBGPSyncClock
// @branches 2
// @indirect 0
//
// `ret 8`: same guard with the four dwords copied out.
int clNBGPSyncClock::ExportTime(void *dst, int available)
{
    if (available < 0x10)
        return available - 0x10;
    if (field_04 != 0x10)
        return 0;
    uint32_t *words = static_cast<uint32_t *>(dst);
    words[0] = field_10;
    words[1] = field_14;
    words[2] = field_18;
    words[3] = field_1C;
    return 0x10;
}
// @lift 006F8B90
// @class clNBGPSyncClock
// @branches 0
// @indirect 0
//
// Returns 0x10; ECX is unused.
int clNBGPSyncClock::TimeSize()
{
    return 0x10;
}
// @lift 006FB080
// @this eax
// @class clNBGPSyncClock
// @branches 0
// @indirect 0
// @extra 0x0 (vtable is stored as [eax], no explicit displacement)
//
// Initialises a 0x1C-byte object whose address arrives in EAX (no stack
// arguments, plain `ret`): vtable 0x009ED6B4, field_04 = -1, field_08 = 0,
// field_10 = field_14 = 0, byte_18 = 0, word_19 = 0, byte_1B = 0. ECX is
// zeroed and returned.
void clNBGPSyncClock::InitObject()
{
    vtable = 0x009ED6B4;
    field_04 = 0xFFFFFFFFu;
    field_08 = 0;
    field_10 = 0;
    field_14 = 0;
    byte_18 = 0;
    word_19 = 0;
    byte_1B = 0;
}
// @lift 0071CEB0
// @branches 8
// @indirect 1
//
// Free function, no stack arguments. count = g_testModeNetwork as an integer.
// When count <= 0 it returns count. Otherwise for i = 0..count-1 (signed):
// while i <= 3, g_netSyncFlag and g_netSyncObject are non-zero and i != count,
// it reads the object at g_netSyncOwner+0x12174+i*4, calls its vtable slot 1
// and returns i when that returns true; otherwise it keeps scanning and
// returns count when nothing was ready.
int FindReadySlot()
{
    int32_t count = reinterpret_cast<intptr_t>(g_testModeNetwork);
    if (count <= 0)
        return count;
    for (int32_t i = 0; i < count; ++i) {
        if (i > 3)
            continue;
        if (g_netSyncFlag == 0)
            continue;
        if (g_netSyncObject == nullptr)
            continue;
        if (i == count)
            continue;
        if (i >= 4)
            continue;
        uint32_t obj = *reinterpret_cast<uint32_t *>(
            static_cast<uint8_t *>(g_netSyncOwner) + 0x12174 + i * 4);
        void *vt = *reinterpret_cast<void **>(obj);
        using Fn = bool (*)(void *);
        Fn fn = *reinterpret_cast<Fn *>(static_cast<uint8_t *>(vt) + 4);
        if (fn(reinterpret_cast<void *>(obj)))
            return i;
    }
    return count;
}
    }
}
