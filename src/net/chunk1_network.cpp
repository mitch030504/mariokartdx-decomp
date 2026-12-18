// chunk1_network - B17-net chunk1 slice: network singleton helpers.
#include "mkdx/net/chunk1_network.h"
#include "mkdx/net/chunk1_auth.h"
#include <cstring>
namespace mkdx {
    namespace net {
// @lift 00463940
// @this esi
// @class HopNumState
// @branches 2
// @indirect 2
// @extra 0x15
//
// `this` in ECX. Measures the text at +0x15: an empty string stores 0 at
// +0x118. Otherwise inet_addr parses it and GetRTTAndHopCount probes 10 hops;
// the address is kept only when the probe succeeds (returns 1).
void HopNumState::ParseAddress()
{
    char *text = text_15;
    char *p = text;
    while (*p)
        ++p;
    if (p == text) {
        field_118 = 0;
        return;
    }
    uint32_t addr = 0;
    uint32_t hops = 0;
    addr = g_inet_addr(text);  // 0x009436DC
    uint32_t result = g_GetRTTAndHopCount(addr, &hops, 10, 0);  // 0x0094305C
    field_118 = result == 1 ? addr : 0;
}
// @lift 00463A30
// @branches 6
// @indirect 0
//
// Three stack arguments: key wide string, out value, out count. Defaults are
// 0x7530 and 2; the 20-entry table at 0x00A9F8F0 (stride 0x14) is scanned with
// an inlined wide-string compare, and a hit copies the entry's +4/+8 dwords.
void LookupWideAuthEntry(const wchar_t *key, uint32_t *value, uint32_t *count)
{
    *value = 0x7530;
    *count = 2;
    for (size_t i = 0; i < 20; ++i) {
        const wchar_t *a = g_wideAuthTable[i].name;
        const wchar_t *b = key;
        while (*a == *b) {
            if (*a == 0) {
                *value = g_wideAuthTable[i].value;
                *count = g_wideAuthTable[i].count;
                return;
            }
            ++a;
            ++b;
        }
    }
}
// @lift 00464760
// @branches 2
// @indirect 1
//
// `ret 4`, owner on the stack. Releases the 16 0x18-stride slots at owner+8:
// each slot's +0x14 object is destroyed through vtable slot 0 (argument 1) and
// the slot's +0 and +0x10 dwords are cleared; the trailing +0xD88 dword is
// cleared last.
void NetSlotOwner::ReleaseSlots()
{
    for (int i = 0; i < 16; ++i) {
        NetSlot &slot = slots[i];
        slot.field_00 = 0;
        if (slot.object_14 != 0) {
            slot.object_14->Release(true);  // vtable slot 0
            slot.object_14 = 0;
        }
        slot.field_10 = 0;
    }
    field_D88 = 0;
}
extern const char msg_9B24B0[];  // 0x009B24B0
extern const char msg_9B24D4[];  // 0x009B24D4
extern const char msg_9B24FC[];  // 0x009B24FC
// @lift 0046C070
// @branches 1
// @indirect 2
//
// Non-blocking readability poll of one socket: select(socket+1, &set, 0, 0,
// zero timeout) and, when it reports a ready descriptor, __WSAFDIsSet.
bool SocketReadable(uint32_t socket)
{
    GuestFdSet set = {};
    GuestTimeval timeout = {0, 0};
    set.fd_count = 1;
    set.fd_array[0] = socket;
    if (g_select(static_cast<int32_t>(socket) + 1, &set, 0, 0, &timeout) <= 0)  // 0x009436E0
        return false;
    return g_WSAFDIsSet(socket, &set) != 0;  // 0x009436E4
}
// @lift 0046C720
// @this esi
// @class NetworkInfo
// @branches 0
// @indirect 1
//
// Resets the six dwords at +0x10..+0x28 and two 0x100-byte scratch buffers,
// then formats the info strings (0x004712A0), logs them through 0x00830EB0
// and creates the directory named by msg_9B24B0 with _wmkdir.
void NetworkInfo::InitBuffers()
{
    char bufferA[0x100];
    char bufferB[0x100];
    field_10 = 0;
    field_14 = 0;
    field_18 = 0;
    field_1C = 0;
    field_20 = 0;
    field_28 = 0;
    memset(bufferA, 0, 0x100);  // 0x8C6F7E (word at -0x104 then 0xFE bytes)
    memset(bufferB, 0, 0x100);  // 0x8C6F7E
    BuildNetworkInfoStrings(bufferB, this, bufferA);  // 0x004712A0
    SingleCallLog(msg_9B24B0, msg_9B24D4);  // 0x00830EB0
    g_wmkdir(reinterpret_cast<const wchar_t *>(msg_9B24B0));  // 0x0094343C
}
// @lift 0046C7D0
// @this eax
// @class NetRangeQueue
// @branches 4
// @indirect 0
//
// True when the pending range differs (0x2C != 0x30) or when any record of
// the [0x5C, 0x60) vector has a non-zero (end - start) / 0x1C quotient.
// The division is the compiler's magic-number sequence for signed / 28.
bool NetRangeQueue::HasPendingRange()
{
    if (field_2C != field_30)
        return true;
    uint32_t count = (field_60 - field_5C) >> 4;
    for (uint32_t i = 0; i < count; ++i) {
        const int32_t *record = reinterpret_cast<const int32_t *>(
            static_cast<uintptr_t>(field_5C) + i * 0x10);
        int32_t size = record[1] - record[0];
        if (size / 0x1C != 0)
            return true;
    }
    return false;
}
// @lift 004704F0
// @branches 0
// @indirect 0
//
// `ret 4`: destination object on the stack, source object in EDI (both
// NetworkInfoRecord). Initialises the two std::string slots of the
// destination (SSO empty) and copies the 28-dword block +0x38..+0xA4
// field by field. Returns the destination.
NetworkInfoRecord *CopyNetworkInfoBlock(NetworkInfoRecord *dst,
                                        const NetworkInfoRecord *src)
{
    dst->name_00.capacity_14 = 0xF;
    dst->name_00.size_10 = 0;
    dst->name_00.small_00[0] = 0;
    ContainerElementInit(&dst->name_00, 0, 0xFFFFFFFFu);  // 0x004047D0
    dst->text_1C.capacity_14 = 0xF;
    dst->text_1C.size_10 = 0;
    dst->text_1C.small_00[0] = 0;
    ContainerElementInit(&dst->text_1C, 0, 0xFFFFFFFFu);  // 0x004047D0
    for (size_t i = 0; i < 28; ++i)
        dst->block_38[i] = src->block_38[i];
    return dst;
}
// @lift 004751D0
// @branches 0
// @indirect 0
//
// `ret 0x30`: hands out 13 sub-object addresses. The first goes through EDX,
// the other twelve through stack arguments at +8..+0x34. Only lea offsets are
// involved, so there is no field set to check.
void GetSubobjectPointers(NetworkSingleton *self, uint32_t **out)
{
    out[0] = reinterpret_cast<uint32_t *>(&self->field_08);
    out[1] = reinterpret_cast<uint32_t *>(&self->field_100);
    out[2] = reinterpret_cast<uint32_t *>(&self->field_110);
    out[3] = reinterpret_cast<uint32_t *>(&self->field_120);
    out[4] = reinterpret_cast<uint32_t *>(&self->field_130);
    out[5] = reinterpret_cast<uint32_t *>(&self->field_158);
    out[6] = reinterpret_cast<uint32_t *>(&self->field_448);
    out[7] = reinterpret_cast<uint32_t *>(&self->field_484);
    out[8] = reinterpret_cast<uint32_t *>(&self->field_494);
    out[9] = reinterpret_cast<uint32_t *>(&self->field_574);
    out[10] = reinterpret_cast<uint32_t *>(&self->field_590);
    out[11] = reinterpret_cast<uint32_t *>(&self->field_5C8);
    out[12] = reinterpret_cast<uint32_t *>(&self->field_5AC);
}
// @lift 00468F60
// @branches 6
// @indirect 0
//
// Readiness probe: true when g_netConfig exists; if g_netStateObject exists its
// object's +0xAD0 dword must equal 1 instead. When ready, the config object's
// +0x399 byte gates a switch on +0x3C0: states 1 and 2 notify through
// 0x0046C1E0, state 3 skips, anything else falls through to the notify at exit.
void NotifyNetState()
{
    bool ready = g_netConfig != 0;
    if (g_netStateObject != 0)
        ready = g_netStateObject->object_00->field_AD0 == 1;
    if (ready) {
        NetGlobalObject *config = g_netConfig->object_00;
        if (config->byte_399 != 0) {
            switch (config->field_3C0) {
            case 1:
            case 2:
                NetSlotNotify(0);  // 0x0046C1E0
                return;
            case 3:
                return;
            default:
                break;
            }
        }
    }
    NetSlotNotify(0);  // 0x0046C1E0
}
// @lift 004676E0
// @branches 5
// @indirect 0
//
// `ret 4`, owner on the stack. When no slot A is active, scan the 16 slots at
// +8: the first slot in state 1 whose shared counter is a multiple of 0x3C is
// marked state 2 and becomes the active slot; when +0xDAE is clear the state
// notification runs.
void AllocateSlotA(NetSubsystem *owner)
{
    if (owner->active_A != 0)
        return;
    for (int i = 0; i < 16; ++i) {
        NetSlot18 *slot = &owner->slots_08[i];
        if (slot->field_00 == 1 && owner->field_D9C % 0x3C == 0) {
            slot->field_00 = 2;
            owner->active_A = slot;
            if (owner->byte_DAE == 0)
                NotifyNetState();  // 0x00468F60
            return;
        }
    }
}
// @lift 00467B30
// @branches 10
// @indirect 0
//
// `ret 4`, owner on the stack. Same scan for the 0x80 slots at +0x188, gated on
// the two active pointers and +0xEF9 being clear. On a hit it locks the mutex
// slice (0x00484270), resolves a wide name (0x00463A30), reinitialises the
// protected slice (0x00484290) and records the slot's two payload dwords plus
// state 2; the state notification follows when +0xDAE is clear.
void AllocateSlotB(NetSubsystem *owner)
{
    if (owner->active_B != 0 || owner->active_A != 0 || owner->byte_EF9 != 0)
        return;
    for (int i = 0; i < 0x80; ++i) {
        NetSlotB *slot = &owner->slots_188[i];
        if (slot->field_00 != 1 || owner->field_D9C % 0x3C != 0)
            continue;
        uint32_t init = 0;
        uint32_t value = 0;
        NetMutexSlice(0);  // 0x00484270
        LookupWideAuthEntry(0, &value, &init);  // 0x00463A30
        bool locked = NetMutexReinit(value);     // 0x00484290
        slot->field_0C = locked ? 0 : value;
        slot->field_08 = init;
        slot->field_00 = 2;
        owner->active_B = slot;
        if (owner->byte_DAE == 0)
            NotifyNetState();  // 0x00468F60
        return;
    }
}
// @lift 004675D0
// @branches 11
// @indirect 2
//
// Object arrives in EAX (no stack argument). When no A slot is active it
// finds the first of the 16 slots (+8, stride 0x18) whose state is 6 or 7 and
// whose +4 byte is zero, destroys that slot's object and compacts the array by
// shifting every later record up one position (six dwords), releasing the
// object pointer of the last record afterwards.
void CompactSlotsA(NetSubsystem *owner)
{
    if (owner->active_A != 0)
        return;
    int index = 0;
    while (index < 16) {
        NetSlot18 &slot = owner->slots_08[index];
        if ((slot.field_00 == 6 || slot.field_00 == 7) && slot.byte_04 == 0)
            break;
        ++index;
    }
    if (index >= 16)
        return;
    NetSlot18 &slot = owner->slots_08[index];
    slot.field_00 = 0;
    if (slot.object_14 != 0) {
        slot.object_14->Release(true);  // vtable slot 0
        slot.object_14 = 0;
    }
    slot.field_10 = 0;
    for (int j = index; j < 15; ++j)
        owner->slots_08[j] = owner->slots_08[j + 1];
    NetOwnedObject *tailObject = owner->slots_08[15].object_14;
    if (tailObject != 0)
        tailObject->Release(true);  // vtable slot 0
}
// @lift 00467A00
// @branches 14
// @indirect 2
//
// Same compaction for the 0x80-slot array at +0x188, gated on active_B. A
// slot is erased when its state is 6 or 7 with a zero +4 byte - for state 7
// additionally the object at +0x10 must have a non-zero +0xA3 byte and the
// +0xC dword must be positive.
void CompactSlotsB(NetSubsystem *owner)
{
    if (owner->active_B != 0)
        return;
    int index = 0;
    while (index < 0x80) {
        NetSlotB &slot = owner->slots_188[index];
        if ((slot.field_00 == 6 || slot.field_00 == 7) && slot.byte_04 == 0) {
            if (slot.field_00 != 7)
                break;
            uint32_t obj = slot.field_10;
            if (*reinterpret_cast<uint8_t *>(static_cast<uintptr_t>(obj) + 0xA3) != 0 &&
                static_cast<int32_t>(slot.field_0C) > 0)
                break;
        }
        ++index;
    }
    if (index >= 0x80)
        return;
    NetSlotB &slot = owner->slots_188[index];
    slot.field_00 = 0;
    if (slot.object_14 != 0) {
        slot.object_14->Release(true);  // vtable slot 0
        slot.object_14 = 0;
    }
    slot.field_10 = 0;
    for (int j = index; j < 0x7F; ++j)
        owner->slots_188[j] = owner->slots_188[j + 1];
    NetOwnedObject *tailObject = owner->slots_188[0x7F].object_14;
    if (tailObject != 0)
        tailObject->Release(true);  // vtable slot 0
}
extern const char msg_9B2298[];  // 0x009B2298 directory pattern
extern const wchar_t msg_9B2298W[];  // same literal viewed as UTF-16
// @lift 00469260
// @branches 7
// @indirect 5
//
// Directory scan (this in ECX, output vector in EDI). Builds the UTF-16
// pattern msg_9B2298 into a std::wstring, FindFirstFileW into a
// WIN32_FIND_DATA, and for every entry that is not a directory converts the
// name and pushes it into the vector (0x0040FFC0 + 0x004696C0). The handle is
// closed with FindClose. The SEH frame and the std::wstring temporaries make
// the exact sequence LIKELY only.
void ScanDirectoryEntries(void *vector, void *self)
{
    uint8_t findData[0x140] = {};  // WIN32_FIND_DATAW
    wchar_t pattern[0x16] = {};
    for (int i = 0; i < 0x16; ++i)
        pattern[i] = msg_9B2298W[i];
    (void)self;

    uint32_t handle = g_FindFirstFileW(pattern, findData);  // 0x009431C8
    if (handle != 0xFFFFFFFFu) {
        do {
            if ((*reinterpret_cast<uint32_t *>(findData) & 0x10) == 0) {
                char name[0x104];
                memset(name, 0, 0x104);  // 0x008C6F7E
                FrameUnionHelper(name, findData + 0x2C, 0x104);  // 0x0040FFC0
                ContainerInsertAt(reinterpret_cast<RecordVector *>(vector),
                                  reinterpret_cast<uint32_t>(static_cast<uintptr_t>(
                                      reinterpret_cast<uintptr_t>(name))));
                --g_liveBlockCount;
                g_free(name);
            }
        } while (g_FindNextFileW(handle, findData) != 0);  // 0x009431CC
    }
    g_FindClose(handle);  // 0x009431D0
}
// @lift 004696C0
// @this edi
// @class RecordVector
// @branches 6
// @indirect 0
// @extra 0x0
//
// Insert one record at a byte position of the 0x1C-stride vector (container
// header in EDI, position in ECX). The position must lie inside
// [begin, end); the element index is (position - begin) / 0x1C. The vector is
// grown (0x00469BD0) when full, a temporary string is built at the element
// (0x0040FBB0), and the end pointer advances by one record.
void ContainerInsertAt(RecordVector *v, uint32_t position)
{
    if (position < v->end_04 && position >= v->begin_00) {
        uint32_t index = (position - v->begin_00) / 0x1C;
        if (v->end_04 == v->capacity_08)
            ReserveVector(v);  // 0x00469BD0
        uint32_t element = v->begin_00 + index * 0x1C;
        InvalidStringPosition(reinterpret_cast<void *>(static_cast<uintptr_t>(element)));  // 0x0040FBB0
    } else {
        if (v->end_04 == v->capacity_08)
            ReserveVector(v);  // 0x00469BD0
        InvalidStringPosition(reinterpret_cast<void *>(static_cast<uintptr_t>(v->end_04)));  // 0x0040FBB0
    }
    v->end_04 += 0x1C;
}
// @lift 004697A0
// @branches 2
// @indirect 0
//
// `ret 0xC`: (vector, out, position). Erases the records after `position` by
// shifting them down one at a time (0x00469800), unwinds the last element
// (0x0046B410), shrinks the end pointer by one record and writes the
// position back through `out`.
void ContainerEraseRange(RecordVector *v, uint32_t *out, uint32_t position)
{
    uint32_t end = v->end_04;
    uint32_t first = position;
    for (uint32_t p = position + 0x1C; p != end; p += 0x1C)
        EraseRecord(first, p);  // 0x00469800
    ArrayUnwindHelper(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(v)), end - 0x1C);  // 0x0046B410
    v->end_04 -= 0x1C;
    *out = position;
}
// @lift 00469A80
// @branches 8
// @indirect 0
//
// `ret 8`: (text, count) on the stack, needle std::wstring in EDI. Returns -1
// for an empty text or needle; otherwise it walks the text backwards from the
// last needle character, comparing UTF-16 units, and returns the unit index
// relative to the string data (or to the object itself for SSO strings) when
// the whole needle matched, or -1 when 0x00410100 reports the search fell
// off the front. The exact two-level pointer bookkeeping is LIKELY.
int32_t WStringSearch(const wchar_t *text, int32_t count, const StdWString *needle)
{
    if (count == 0 || needle->size_10 == 0)
        return -1;
    const wchar_t *needleData =
        needle->size_10 < 8 ? reinterpret_cast<const wchar_t *>(needle)
                           : reinterpret_cast<const wchar_t *>(
                                 static_cast<uintptr_t>(needle->data_00));
    int32_t index = static_cast<int32_t>(needle->size_10) - 1;
    const wchar_t *target = needleData + index;
    for (;;) {
        const wchar_t *p = text;
        int32_t left = count;
        wchar_t wanted = *target;
        while (*p != wanted) {
            ++p;
            if (--left == 0) {
                NetFieldObject *obj = reinterpret_cast<NetFieldObject *>(
                    const_cast<StdWString *>(needle));
                if (target == reinterpret_cast<const wchar_t *>(
                                   static_cast<uintptr_t>(obj->GetPointerOrSelf())))  // 0x00410100
                    return -1;
                --target;
                goto next;
            }
        }
        {
            uint32_t base = needle->size_10 < 8
                                ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(needle))
                                : needle->data_00;
            return static_cast<int32_t>((reinterpret_cast<uintptr_t>(p) - base) / 2);
        }
    next:;
    }
}
extern const char msg_99CEA0[];  // 0x0099CEA0
extern const char msg_9B2724[];  // 0x009B2724
extern const char msg_9B2AB8[];  // 0x009B2AB8
extern const char msg_9B2AE4[];  // 0x009B2AE4
extern char msg_9B0F98[];  // 0x009B0F98
void SetInfoStrings(const char *name, const char *text);  // 0x004711E0
extern const wchar_t msg_9B0EB4W[];  // 0x009B0EB4 UTF-16 literal
// @lift 00463AC0
// @branches 4
// @indirect 3
//
// Constructor of the 0xF48-byte network singleton (object on the stack,
// `ret 4`). It registers the 16-slot array at +8 and the 0x80-slot array at
// +0x188 with __ArrayConstruct (element ctor 0x0046C170, element dtor
// 0x0046C190), clears every scalar up to +0xF44, initialises two string
// slots, publishes the current time at +0xDC0/+0xDC4 and zeroes the 0x100
// byte buffer at +0xDD0. The two slot arrays are then swept releasing any
// element objects.
NetSubsystem *NetSubsystem::Construct()
{
    field_00 = 0;
    field_04 = 0;
    ArrayConstruct(slots_08, 0x10, 0x18,
                   reinterpret_cast<void *>(0x0046C170),
                   reinterpret_cast<void *>(0x0046C190));  // 0x008C6920
    ArrayConstruct(slots_188, 0x80, 0x18,
                   reinterpret_cast<void *>(0x0046C170),
                   reinterpret_cast<void *>(0x0046C190));  // 0x008C6920
    field_D90 = 0;
    field_D9C = 0;
    byte_DAE = 0;
    active_A = 0;
    active_B = 0;
    field_ED0 = 0;
    field_ED4 = 0;
    field_ED8 = 0;
    field_EEC = 0;
    field_EF0 = 0;
    field_EF4 = 0;
    string_EFC_14 = 0xF;
    string_EFC_10 = 0;
    string_EFC_00 = 0;
    InitStringFromLiteral(&string_EFC_00, msg_99CEA0);  // 0x00404BA0
    string_F18_14 = 7;
    string_F18_10 = 0;
    string_F18_00 = 0;
    FrameUnionHelper(&string_F18_00, msg_9B0EB4W, 0x14);  // 0x0040FFC0
    for (int i = 0; i < 16; ++i) {
        NetSlot18 &slot = slots_08[i];
        slot.field_00 = 0;
        if (slot.object_14 != 0) {
            slot.object_14->Release(true);
            slot.object_14 = 0;
        }
        slot.field_10 = 0;
    }
    for (int i = 0; i < 0x80; ++i) {
        NetSlotB &slot = slots_188[i];
        slot.field_00 = 0;
        if (slot.object_14 != 0) {
            slot.object_14->Release(true);
            slot.object_14 = 0;
        }
        slot.field_10 = 0;
    }
    active_A = 0;
    active_B = 0;
    field_DC0 = g_time64(0);  // 0x009433AC
    field_DC4 = 0;
    memset(buffer_DD0, 0, 0x100);  // 0x008C6F7E
    return this;
}
// @lift 00463CE0
// @branches 3
// @indirect 3
//
// Partial destructor (`ret 4`, object on the stack): releases the parts
// (0x004645B0), frees and resets the wstring at +0xF18 and the string at
// +0xEFC, releases +0xED0 and unwinds both slot arrays with __ArrayUnwind.
void NetSubsystem::DestroyPart()
{
    ReleaseParts();  // 0x004645B0
    if (string_F18_14 >= 8) {
        --g_liveBlockCount;
        g_free(reinterpret_cast<void *>(static_cast<uintptr_t>(string_F18_00)));
    }
    string_F18_14 = 7;
    string_F18_10 = 0;
    string_F18_00 = 0;
    if (string_EFC_14 >= 0x10) {
        --g_liveBlockCount;
        g_free(reinterpret_cast<void *>(static_cast<uintptr_t>(string_EFC_00)));
    }
    string_EFC_14 = 0xF;
    string_EFC_10 = 0;
    string_EFC_00 = 0;
    if (field_ED0 != 0) {
        ArrayUnwindHelper(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(this)),
                          field_ED4);  // 0x0046B410
        --g_liveBlockCount;
        g_free(reinterpret_cast<void *>(static_cast<uintptr_t>(field_ED0)));
        field_ED0 = 0;
    }
    ArrayUnwind(slots_188, 0x80, 0x18,
                reinterpret_cast<void *>(0x0046C190));  // 0x008C69E3
    ArrayUnwind(slots_08, 0x10, 0x18,
                reinterpret_cast<void *>(0x0046C190));  // 0x008C69E3
}
// @lift 004645B0
// @branches 8
// @indirect 3
//
// Releases the three owned handles at +0xEF4/+0xEEC/+0xEF0 through
// 0x0046A560, frees +0xD90, clears the two active-slot pointers and sweeps
// the 0x80 slots at +0x19C and the 16 slots at +0x1C releasing their objects.
void NetSubsystem::ReleaseParts()
{
    if (field_EF4 != 0) {
        ReleaseThreadHandle(field_EF4);  // 0x0046A560
        field_EF4 = 0;
    }
    if (field_EEC != 0) {
        ReleaseThreadHandle(field_EEC);  // 0x0046A560
        field_EEC = 0;
    }
    if (field_EF0 != 0) {
        ReleaseThreadHandle(field_EF0);  // 0x0046A560
        field_EF0 = 0;
    }
    if (field_D90 != 0) {
        --g_liveBlockCount;
        g_free(reinterpret_cast<void *>(static_cast<uintptr_t>(field_D90)));
        field_D90 = 0;
    }
    active_B = 0;
    active_A = 0;
    for (int i = 0; i < 0x80; ++i) {
        NetSlotB &slot = slots_188[i];
        if (slot.object_14 != 0) {
            slot.object_14->Release(true);
            slot.object_14 = 0;
        }
    }
    for (int i = 0; i < 16; ++i) {
        NetSlot18 &slot = slots_08[i];
        if (slot.object_14 != 0) {
            slot.object_14->Release(true);
            slot.object_14 = 0;
        }
    }
}
// @lift 00469B00
// @branches 8
// @indirect 0
//
// Wide-string compare of at most min(a->size_10, limit, count) units between
// the std::wstring image in ECX and the pointer argument at [ebp+8]. Returns
// 0 when equal for the whole compared run, 1 when the string is longer than
// the limit, -1 when the run ended before `limit`, else the wmemcmp sign.
int32_t WStringCompareN(uint32_t limit, uint32_t count, const StdWString *a,
                        const wchar_t *b)
{
    uint32_t n = a->size_10 < limit ? a->size_10 : limit;
    n = n < count ? n : count;
    const wchar_t *text = a->capacity_14 < 8
                              ? reinterpret_cast<const wchar_t *>(a)
                              : reinterpret_cast<const wchar_t *>(
                                    static_cast<uintptr_t>(a->data_00));
    uint32_t left = n;
    while (left != 0) {
        if (*text != *b)
            return *text < *b ? -1 : 1;
        ++text;
        ++b;
        --left;
    }
    if (n < limit)
        return -1;
    return n != limit ? 1 : 0;
}
// @lift 0046C4B0
// @branches 0
// @indirect 0
//
// Constructor of the network-info record (object on the stack, `ret 4`):
// clears every scalar through +0x64, sets up the string slots at +0x70 and
// +0x368, initialises the ten sub-records at +0x370.. and the two containers
// at +0x480 / +0xAF0, then seeds the four state dwords at +0 and calls the
// buffer init (0x0046C720).
NetworkInfo *NetworkInfo::Construct()
{
    field_10 = 0;
    field_14 = 0;
    field_18 = 0;
    field_1C = 0;
    field_20 = 0;
    field_24 = 0;
    field_28 = 0;
    field_2C = 0;
    field_30 = 0;
    field_34 = 0;
    field_3C = 0;
    field_40 = 0;
    field_44 = 0;
    field_4C = 0;
    field_50 = 0;
    field_54 = 0;
    field_5C = 0;
    field_60 = 0;
    field_64 = 0;
    field_74 = 0xFFFFFFFFu;
    field_70 = 0x009B2A8Cu;
    StringArrayDefaultInit();  // 0x0046ED10
    field_36C = 0xFFFFFFFFu;
    field_368 = 0x009B2A7Cu;
    field_380 = 0;
    field_384 = 0xF;
    byte_38C = 0;
    field_39C = 0;
    field_3A0 = 0xF;
    byte_3A8 = 0;
    field_3B8 = 0;
    field_3BC = 0xF;
    byte_3C4 = 0;
    field_3D4 = 0;
    field_3D8 = 0xF;
    byte_3E0 = 0;
    field_3F0 = 0;
    field_3F4 = 0xF;
    PlayerAllVtableInit();  // 0x00474820
    JudgeDataAllVtableInit();  // 0x0047A0E0
    uint32_t word = 0;
    uint32_t value = (word << 16) | word;
    field_00 = value;
    field_04 = value;
    field_08 = value;
    field_0C = value;
    InitBuffers();  // 0x0046C720
    return this;
}
// @lift 0046C820
// @this esi
// @class NetworkInfo
// @branches 3
// @indirect 1
// @extra 0x4C 0x5C 0x60 0x10 0x14 0x18 0x1C 0x24 0x9C6
//
// Rebuilds the config name: formats msg_9B24FC into a std::string, then if the
// record at +0x4C has entries it inserts the formatted pair into the map at
// +0x5C/0x60 (0x00469B70, 0x0047C810, 0x0047C880). Finally it forwards the
// string to 0x00470AE0 and clears +0x10..+0x24, releasing the temporary.
void NetworkInfo::LoadConfig()
{
    char text[0x20] = {};
    uint32_t stringView[6] = {0, 0, 7, 0, 0, 0};
    FrameUnionHelper(stringView, msg_9B24FC, 7);  // 0x0040FFC0
    if (field_4C != 0) {
        uint32_t temp[4] = {0, 0, 0, 0};
        VectorDestroyRange();  // 0x00469B70
        (void)temp;
        if (field_5C != field_60) {
            uint32_t node = NetworkHelper47C810();  // 0x0047C810
            PlayerAmidHelper();  // 0x0047C880
            field_60 = node;
        }
    }
    field_24 = 0;
    ApplyConfig(reinterpret_cast<const char *>(stringView), text);  // 0x00470AE0
    field_10 = 0;
    field_14 = 0;
    field_18 = 0;
    field_1C = 0;
    if (stringView[5] >= 8) {
        --g_liveBlockCount;
        g_free(reinterpret_cast<void *>(static_cast<uintptr_t>(stringView[0])));
    }
}
// @lift 0046DD10
// @this esi
// @class NetworkInfo
// @branches 0
// @indirect 0
//
// Publishes the engine statistic block (0xEB8FE4) into [0xEAEE5C]+0xBC..+0xD0,
// merges the two dwords at +0x3C/+0x40 through 0x004287A0, reloads the config
// (0x0046C820), builds the two info texts (0x004712A0) and runs the playdata
// and judge-data serializers (0x0046F6F0, 0x00470660) before a final config
// reload. Member +0x40 is the sole checked field access through ESI.
void NetworkInfo::PublishStats()
{
    uint8_t *engine = *reinterpret_cast<uint8_t **>(
        reinterpret_cast<void *>(static_cast<uintptr_t>(0x00EAEE5C)));
    *reinterpret_cast<uint32_t *>(engine + 0xBC) =
        *reinterpret_cast<uint32_t *>(g_netStatBlock + 0);
    *reinterpret_cast<uint32_t *>(engine + 0xC0) =
        *reinterpret_cast<uint32_t *>(g_netStatBlock + 4);
    *reinterpret_cast<uint32_t *>(engine + 0xC4) =
        *reinterpret_cast<uint32_t *>(g_netStatBlock + 8);
    *reinterpret_cast<uint32_t *>(engine + 0xC8) =
        *reinterpret_cast<uint8_t *>(g_netStatBlock + 0xC);
    *reinterpret_cast<uint32_t *>(engine + 0xCC) =
        *reinterpret_cast<uint8_t *>(g_netStatBlock + 0xD);
    *reinterpret_cast<uint32_t *>(engine + 0xD0) =
        *reinterpret_cast<uint8_t *>(g_netStatBlock + 0xE);
    StlRuntimeCall(field_3C, field_40);  // 0x004287A0
    LoadConfig();  // 0x0046C820
    char bufferA[0x100];
    char bufferB[0x100];
    memset(bufferA, 0, 0x100);  // 0x008C6F7E
    memset(bufferB, 0, 0x100);  // 0x008C6F7E
    BuildNetworkInfoStrings(bufferB, this, bufferA);  // 0x004712A0
    SerializePlayData(this);  // 0x0046F6F0
    SerializeJudgeData(this);  // 0x00470660
    LoadConfig();  // 0x0046C820
}
// @lift 004711E0
// @branches 2
// @indirect 0
//
// `ret 4`: two string arguments. Copies each into a temporary std::string
// (0x00404BA0), then hands both to 0x00850B00 for destruction. The object
// pointer in ECX is otherwise unused.
void NetworkInfo::SetInfoStrings(const char *name, const char *text)
{
    uint32_t nameSlot[6] = {0, 0, 0, 0, 0xF, 0};
    size_t nameLen = 0;
    while (name[nameLen])
        ++nameLen;
    InitStringFromLiteral(nameSlot, name);  // 0x00404BA0
    uint32_t textSlot[6] = {0, 0, 0, 0, 0xF, 0};
    size_t textLen = 0;
    while (text[textLen])
        ++textLen;
    InitStringFromLiteral(textSlot, text);  // 0x00404BA0
    StringTripleDtor();  // 0x00850B00
}
// @lift 004693F0
// @branches 5
// @indirect 4
//
// Slot-A check, gated on owner+0xEFA being clear and active_A set. Under the
// target's +0xD4 mutex it compares the wide string at +0x24 (0x12 units) with
// msg_9B07D8; a match runs the debug log. Then the same for 0x13 units against
// msg_9B0E60, and finally - after locking the protected slice - 0x12 units
// against msg_9B0E38; the two failures emit msg_9B22C8 / msg_9B22D8 through
// 0x0046DE10 with g_netBootState_EC2A14.
void CheckAuthSlotA(NetSubsystem *owner)
{
    if (owner->byte_EFA != 0 || owner->active_A == 0)
        return;
    NetSlotTarget *target = reinterpret_cast<NetSlotTarget *>(
        static_cast<uintptr_t>(owner->active_A->field_10));
    g_waitForSingleObject(target->handle_D4, 0xFFFFFFFF);  // 0x009431C0
    g_releaseMutex(target->handle_D4);                      // 0x00943180
    if (WStringCompareN(0x12, target->field_34,
                        reinterpret_cast<StdWString *>(
                            static_cast<uintptr_t>(target->field_24)),
                        msg_9B07D8) == 0) {
        NetDebugLogA(owner);  // 0x00468D70
        return;
    }
    g_waitForSingleObject(target->handle_D4, 0xFFFFFFFF);  // 0x009431C0
    g_releaseMutex(target->handle_D4);                      // 0x00943180
    if (WStringCompareN(0x13, target->field_34,
                        reinterpret_cast<StdWString *>(
                            static_cast<uintptr_t>(target->field_24)),
                        msg_9B0E60) == 0) {
        NetErrorMsg(g_netBootState_EC2A14, msg_9B22C8);  // 0x0046DE10
        return;
    }
    NetMutexSlice(0);  // 0x00484270
    if (WStringCompareN(0x12, target->field_34,
                        reinterpret_cast<StdWString *>(
                            static_cast<uintptr_t>(target->field_24)),
                        msg_9B0E38) == 0)
        NetErrorMsg(g_netBootState_EC2A14, msg_9B22D8);  // 0x0046DE10
}
// @lift 00469500
// @branches 5
// @indirect 4
//
// The same slot check for the B array (+0xEF9 gate, active_B), with the same
// three wide-string comparisons and mutex/slice sequence.
void CheckAuthSlotB(NetSubsystem *owner)
{
    if (owner->byte_EF9 != 0 || owner->active_B == 0)
        return;
    NetSlotTarget *target = reinterpret_cast<NetSlotTarget *>(
        static_cast<uintptr_t>(owner->active_B->field_10));
    g_waitForSingleObject(target->handle_D4, 0xFFFFFFFF);  // 0x009431C0
    g_releaseMutex(target->handle_D4);                      // 0x00943180
    if (WStringCompareN(0x12, target->field_34,
                        reinterpret_cast<StdWString *>(
                            static_cast<uintptr_t>(target->field_24)),
                        msg_9B07D8) == 0) {
        NetDebugLogA(owner);  // 0x00468D70
        return;
    }
    g_waitForSingleObject(target->handle_D4, 0xFFFFFFFF);  // 0x009431C0
    g_releaseMutex(target->handle_D4);                      // 0x00943180
    if (WStringCompareN(0x13, target->field_34,
                        reinterpret_cast<StdWString *>(
                            static_cast<uintptr_t>(target->field_24)),
                        msg_9B0E60) == 0) {
        NetErrorMsg(g_netBootState_EC2A14, msg_9B22C8);  // 0x0046DE10
        return;
    }
    NetMutexSlice(0);  // 0x00484270
    if (WStringCompareN(0x12, target->field_34,
                        reinterpret_cast<StdWString *>(
                            static_cast<uintptr_t>(target->field_24)),
                        msg_9B0E38) == 0)
        NetErrorMsg(g_netBootState_EC2A14, msg_9B22D8);  // 0x0046DE10
}
// @lift 0046CE00
// @branches 2
// @indirect 2
//
// `ret 4`, owner on the stack. When the pending pointer pair at +0x2C/+0x30
// differs, the first wide string is measured (lstrlenW), converted with
// wcstombs into a 0x100-byte buffer, passed to 0x004711E0 together with
// msg_9B2724 and the element is erased from the 0x1C-stride vector
// (0x004697A0). Always returns true.
bool FlushPendingEntryA(uint32_t owner)
{
    uint8_t *base = reinterpret_cast<uint8_t *>(static_cast<uintptr_t>(owner));
    uint32_t *begin = reinterpret_cast<uint32_t *>(base + 0x2C);
    if (*begin == begin[1])
        return true;
    char buffer[0x100];
    uint32_t text = *begin;
    if (*reinterpret_cast<uint32_t *>(text + 0x14) >= 8)
        text = *reinterpret_cast<uint32_t *>(text);
    buffer[0] = 0;
    memset(buffer + 1, 0, 0xFF);  // 0x008C6F7E
    int len = g_lstrlenW(reinterpret_cast<const wchar_t *>(text));  // 0x009431D4
    g_wcstombs(buffer, reinterpret_cast<const wchar_t *>(text), len);  // 0x0094344C
    SetInfoStrings(buffer, msg_9B2724);  // 0x004711E0
    uint32_t out = 0;
    ContainerEraseRange(reinterpret_cast<RecordVector *>(begin), &out,
                        begin[1]);  // 0x004697A0
    return true;
}
// @lift 0046D2C0
// @branches 2
// @indirect 2
//
// The same flush for a different owner view: it converts the wide string at
// +0x2C with wcstombs, forwards it to 0x004711E0 with msg_9B2724 and erases
// the element. Always returns true.
bool FlushPendingEntryB(uint32_t owner)
{
    uint8_t *base = reinterpret_cast<uint8_t *>(static_cast<uintptr_t>(owner));
    uint32_t *begin = reinterpret_cast<uint32_t *>(base + 0x2C);
    if (*begin == begin[1])
        return true;
    char buffer[0x100];
    uint32_t text = *begin;
    if (*reinterpret_cast<uint32_t *>(text + 0x14) >= 8)
        text = *reinterpret_cast<uint32_t *>(text);
    buffer[0] = 0;
    memset(buffer + 1, 0, 0xFF);  // 0x008C6F7E
    int len = g_lstrlenW(reinterpret_cast<const wchar_t *>(text));  // 0x009431D4
    g_wcstombs(buffer, reinterpret_cast<const wchar_t *>(text), len);  // 0x0094344C
    SetInfoStrings(buffer, msg_9B2724);  // 0x004711E0
    uint32_t out = 0;
    ContainerEraseRange(reinterpret_cast<RecordVector *>(begin), &out,
                        begin[1]);  // 0x004697A0
    return true;
}
// @lift 0047C620
// @branches 0
// @indirect 0
//
// Builds and initialises the ShareK log stream: constructs the wide output
// stream (0x0046A5D0), inserts msg_9B2724 (0x0046B0A0), installs it in the
// owning object (0x0046A670) and initialises the ostringstream vtable
// (0x0046A4D0). The object pointer is returned.
void SharekLogObject::Init()
{
    uint8_t stream[0xA0];
    OstreamVtableInit(stream);  // 0x0046A5D0
    OstreamInsertCstr(stream, msg_9B2724);  // 0x0046B0A0
    WostreamInit(stream);  // 0x0046A670
    OstringstreamVtableInit(stream);  // 0x0046A4D0
}
// @lift 0047CF20
// @this esi
// @class SharekErrorLog
// @branches 6
// @indirect 4
// @extra 0x0 0x28
//
// `ret 4`, file name on the stack. Returns early while the config link's object
// has a set +0x394 byte. A null name logs msg_9B2AB8 and returns. A name that
// does not contain msg_9B2AE4 is ignored. Otherwise the five 0x28-byte record
// slots starting at +0x28 are refilled with strncpy from the name (0x27 bytes
// each), the record selected by +0xC8 is formatted with _snprintf into
// msg_9B0F98 and the index advances.
void SharekErrorLog::EnqueueError(const char *name)
{
    if (g_netConfig != 0 && g_netConfig->object_00->byte_394 != 0)
        return;
    if (name == 0) {
        log_printf_va(msg_9B2AB8);
        return;
    }
    if (g_strstr(name, msg_9B2AE4) == 0)
        return;
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
    field_0C = 0;
    field_10 = 0;
    field_14 = 0;
    field_18 = 0;
    field_1C = 0;
    field_20 = 0;
    field_24 = 0;
    char *record = reinterpret_cast<char *>(this) + 0x28;
    for (int i = 0; i < 5; ++i) {
        g_strncpy(record, name, 0x27);  // 0x00943470
        record += 0x28;
    }
    char *selected = reinterpret_cast<char *>(this) + field_C8 * 0x28 + 0x28;
    g_snprintf(msg_9B0F98, 0x28, selected);  // 0x009433DC
    ++field_C8;
}
// @lift 0046C1E0
// @branches 3
// @indirect 4
//
// Builds the AMID info request text (owner in EDI): selects one of four
// message prefixes by the config ratio (0x00480660, 100 % falls back to 0),
// sprintf's the request line into a narrow buffer (msg_9B23A0), converts it to
// UTF-16 (msg_9B23B8 via mbstowcs), completes the wide line with wsprintfW,
// measures it with lstrlenW and hands it to the WinHTTP request object at
// owner+0x10 (0x00484CB0). The exact stack-argument plumbing is LIKELY.
void RequestAmidInfo(void *owner)
{
    uint8_t *base = reinterpret_cast<uint8_t *>(owner);
    uint32_t percent = g_netConfig != 0 ? RatioPercent(g_netConfig->object_00) : 0;
    if (g_netConfig == 0 || percent == 0x64)
        percent = 0;
    const char *prefixes[4] = {msg_99CEA0, msg_9B2398, msg_9B0DE4, msg_9B239C};
    char narrow[0x100];
    narrow[0] = 0;
    memset(narrow + 1, 0, 0xFF);  // 0x008C6F7E
    g_sprintf(narrow, msg_9B23A0, 1, 0x12, 0x10, msg_99C724, percent,
              prefixes[0]);  // 0x009434CC
    wchar_t wide[0x100];
    wide[0] = 0;
    size_t length = 0;
    while (narrow[length])
        ++length;
    g_mbstowcs(wide + 1, narrow, length);  // 0x00943444
    wchar_t line[0x100];
    line[0] = 0;
    g_wsprintfW(line, msg_9B23B8, AmidInfoMember(g_netAux),
                wide);  // 0x0094366C
    int wideLength = g_lstrlenW(line);  // 0x009431D4
    WinHttpRequest(*reinterpret_cast<uint32_t *>(base + 0x10), line,
                   static_cast<uint32_t>(wideLength));  // 0x00484CB0
}
// @lift 0047D370
// @this edi
// @class SharekErrorLog
// @branches 3
// @indirect 0
//
// Resets the error ring (object in EDI): skipped while the config object's
// +0x394 byte is set. Two std::strings are built (msg_9B2AFC and msg_9B0C88)
// and destroyed through 0x00850B00; msg_9B2B90 is logged with msg_9B2340 or
// msg_9B2338 depending on the 0x00850B00 result; the first 0xC8 bytes of the
// ring are zeroed and the index at +0xC8 is cleared.
void SharekErrorLogReset(SharekErrorLog *log)
{
    if (g_netConfig != 0 && g_netConfig->object_00->byte_394 != 0)
        return;
    uint32_t first[6] = {0, 0, 0, 0, 0xF, 0};
    InitStringFromLiteral(first, msg_9B2AFC);  // 0x00404BA0
    uint32_t second[6] = {0, 0, 0, 0, 0xF, 0};
    InitStringFromLiteral(second, msg_9B0C88);  // 0x00404BA0
    uint32_t result = 0;
    result = SharekStringRelease();  // 0x00850B00
    log_printf_va(msg_9B2B90, result == 1 ? msg_9B2340 : msg_9B2338);  // 0x00830E90
    memset(log, 0, 0xC8);  // 0x008C6F7E
    log->field_C8 = 0;
}
// @lift 00470E30
// @this esi
// @class AllNetAuth
// @branches 3
// @indirect 2
// @extra 0x3C
//
// `ret 0x10`, this in ECX (moved to EDI), four stack arguments. While the
// counter at +0x24 is below 0x1F4 it formats a request line (sprintf
// msg_9B23A0-style with msg_9B2264/msg_9B2A0C), logs it through 0x0071DDF0,
// builds a std::string and inserts it into the vector at +0x3C
// (0x0047B370), then bumps +0x24.
void HttpReqLogRequest(AllNetAuth *self, uint32_t arg1, uint32_t arg2,
                       uint32_t arg3)
{
    if (static_cast<int32_t>(self->field_24) >= 0x1F4)
        return;
    char buffer[0x110];
    buffer[0] = 0;
    memset(buffer + 1, 0, 0xFF);  // 0x008C6F7E
    g_sprintf(buffer, msg_9B2A0C, msg_9B2264, self, arg2, arg1);  // 0x009434CC
    AssetLoaderLog(msg_9B2954, arg3, arg2, 4);  // 0x0071DDF0
    uint32_t slot[6] = {0, 0, 0, 0, 0xF, 0};
    size_t length = 0;
    while (buffer[length])
        ++length;
    InitStringFromLiteral(slot, buffer);  // 0x00404BA0
    VectorStringInsert(&self->field_3C, slot);  // 0x0047B370
    if (slot[5] >= 0x10) {
        --g_liveBlockCount;
        g_free(reinterpret_cast<void *>(static_cast<uintptr_t>(slot[0])));
    }
    ++self->field_24;
}
// @lift 0046DE10
// @branches 7
// @indirect 0
//
// `ret 4`, owner on the stack, message text in EAX. Walks the 0x1C-stride
// record vector [owner+0x3C, owner+0x40): for the first record whose string
// equals the message (0x0047BCE0), it passes the record text to 0x004711E0
// with msg_9B2954, shifts the following records down (0x00404690) and shrinks
// the end pointer by one record (0x004293E0).
void NetErrorMsg(uint32_t owner, const char *message)
{
    uint8_t *base = reinterpret_cast<uint8_t *>(static_cast<uintptr_t>(owner));
    uint32_t *begin = reinterpret_cast<uint32_t *>(base + 0x3C);
    uint32_t *end = reinterpret_cast<uint32_t *>(base + 0x40);
    uint32_t record = *begin;
    while (record != *end) {
        uint32_t text = record;
        if (*reinterpret_cast<uint32_t *>(text + 0x14) >= 0x10)
            text = *reinterpret_cast<uint32_t *>(text);
        if (StringFindChar(message, static_cast<int>(*reinterpret_cast<uint8_t *>(text))) != -1) {
            SetInfoStrings(msg_9B2954, reinterpret_cast<const char *>(static_cast<uintptr_t>(text)));  // 0x004711E0
            uint32_t tail = record + 0x1C;
            while (tail != *end) {
                FreeRecord(reinterpret_cast<void *>(static_cast<uintptr_t>(tail)));  // 0x00404690
                tail += 0x1C;
            }
            VectorElementDestroy(reinterpret_cast<void *>(static_cast<uintptr_t>(*end - 0x1C)));  // 0x004293E0
            *end -= 0x1C;
            return;
        }
        record += 0x1C;
    }
}
// @lift 0047CCC0
// @this ebx
// @class SharekErrorLog
// @branches 11
// @indirect 8
// @extra 0x0 0x28
//
// `ret 8`: extended error enqueue (log object at [ebp+8], output string at
// [ebp+0xC], name in ECX, extra in EDX). Skipped while the config object's
// +0x394 byte is set; a null name logs msg_9B2AB8 and a name without
// msg_9B2AE4 is ignored. Otherwise it copies the name into a local string,
// appends '\\', resolves it (0x0047D450) and releases the temporary
// (0x00404690). A time stamp is formatted (0x009433AC + sprintf 0x009434C4),
// and the 0x28-byte ring record selected by +0xC8 is written with _snprintf
// (0x009433DC) - when the index is 5 the ring is cleared and refilled first,
// otherwise the index advances. Ends releasing the formatted buffer.
void SharekErrorLog::EnqueueErrorEx(const char *name, char *out, uint32_t extra)
{
    if (g_netConfig != 0 && g_netConfig->object_00->byte_394 != 0)
        return;
    if (name == 0) {
        log_printf_va(msg_9B2AB8);  // 0x00830E90
        return;
    }
    if (g_strstr(name, msg_9B2AE4) == 0)  // 0x00943434
        return;
    uint32_t local[6] = {0, 0, 0, 0, 0xF, 0};
    InitStringFromLiteral(local, name);  // 0x00404BA0
    char separator = '\\';
    NetStringFind(local, &separator);  // 0x00428400
    SharekResolvePath(local, &separator, out);  // 0x0047D450
    FreeRecord(local);  // 0x00404690
    char buffer[0x100];
    buffer[0] = 0;
    memset(buffer + 1, 0, 0xFF);  // 0x008C6F7E
    int64_t now = 0;
    now = g_time64(0);  // 0x009433AC
    g_sprintf_s(buffer, 0x100, msg_9B2490, now, 0);  // 0x009434C4
    if (field_C8 == 5) {
        field_00 = 0;
        field_04 = 0;
        field_08 = 0;
        field_0C = 0;
        field_10 = 0;
        field_14 = 0;
        field_18 = 0;
        field_1C = 0;
        field_20 = 0;
        field_24 = 0;
        char *record = reinterpret_cast<char *>(this) + 0x28;
        for (int i = 0; i < 4; ++i) {
            g_strncpy(record, buffer, 0x27);  // 0x00943470
            record += 0x28;
        }
        g_snprintf(reinterpret_cast<char *>(this) + field_C8 * 0x28, 0x28,
                   msg_9B2AF0, buffer, out, extra);  // 0x009433DC
    } else {
        g_snprintf(reinterpret_cast<char *>(this) + field_C8 * 0x28, 0x28,
                   msg_9B2AF0, buffer, out, extra);  // 0x009433DC
        ++field_C8;
    }
    if (local[4] >= 0x10) {
        --g_liveBlockCount;
        g_free(reinterpret_cast<void *>(static_cast<uintptr_t>(local[0])));  // 0x00943480
    }
}
extern const wchar_t msg_9B2A2CW[];  // 0x009B2A2C UTF-16 view
extern const wchar_t msg_9B2A38W[];  // 0x009B2A38 UTF-16 view
extern const wchar_t msg_9B2264W[];  // 0x009B2264 UTF-16 view
// UTF-16 data of a std::wstring image (SSO when capacity < 8).
const wchar_t *WStringAt(uint32_t slot)
{
    uint8_t *p = reinterpret_cast<uint8_t *>(static_cast<uintptr_t>(slot));
    uint32_t capacity = *reinterpret_cast<uint32_t *>(p + 0x14);
    if (capacity < 8)
        return reinterpret_cast<const wchar_t *>(p);
    return reinterpret_cast<const wchar_t *>(
        static_cast<uintptr_t>(*reinterpret_cast<uint32_t *>(p)));
}
// @lift 004712A0
// @branches 28
// @indirect 8
//
// Builds the network info text block (owner at [ebp+8], output at [ebp+0xC],
// third argument ignored). Four output dwords are cleared, then:
//  - when the pending pair +0x2C/+0x30 differs, that wide string is copied
//    out and msg_9B2A2C appended;
//  - else when +0x4C/+0x50 and +0x5C/+0x60 both differ, the record vector is
//    walked: a ShareK log stream is created (0x0047C620), record text is
//    appended (0x00469C50 with msg_9B2A38), converted (0x943444) and inserted
//    (0x004BAE70); records with a non-empty +0x80 name are destroyed
//    (0x004293E0) and the config is reloaded (0x0046C820);
//  - otherwise msg_9B2264 is appended (0x943444 + 0x00469C50).
// Temporaries are released (g_liveBlockCount, 0x00943480) and the scratch
// block is cleared (0x008C6F7E). The pointer juggling is LIKELY.
void BuildNetworkInfoStrings(void *out, void *self, const void *src)
{
    (void)src;
    NetworkInfo *info = reinterpret_cast<NetworkInfo *>(self);
    uint8_t *dst = reinterpret_cast<uint8_t *>(out);
    *reinterpret_cast<uint32_t *>(dst) = 0;
    *reinterpret_cast<uint32_t *>(dst + 4) = 0;
    *reinterpret_cast<uint32_t *>(dst + 8) = 0;
    *reinterpret_cast<uint32_t *>(dst + 0xC) = 0;

    if (info->field_2C != info->field_30) {
        const wchar_t *text = WStringAt(info->field_2C);
        size_t n = 0;
        while (text[n]) {
            dst[n] = static_cast<uint8_t>(text[n]);
            ++n;
        }
        const wchar_t *suffix = msg_9B2A2CW;
        for (size_t k = 0; suffix[k]; ++k)
            dst[n++] = static_cast<uint8_t>(suffix[k]);
        dst[n] = 0;
        return;
    }

    if (info->field_4C != info->field_50 && info->field_5C != info->field_60) {
        SharekLogObject stream = {};
        stream.Init();  // 0x0047C620
        for (uint32_t record = info->field_4C; record != info->field_50;
             record += 0x1C) {
            const wchar_t *text = WStringAt(record);
            AppendWideString(0, text);        // 0x00469C50
            AppendWideString(0, msg_9B2A38W); // 0x00469C50
            int len = static_cast<int>(g_lstrlenW(text));  // 0x009431D4
            char narrow[0x100];
            g_wcstombs(narrow, text, len);  // 0x0094344C
            NetStringFind(narrow, 0);  // 0x00428400
            NetStringAppend2(&stream, narrow);  // 0x004BAE70
            uint32_t name = *reinterpret_cast<uint32_t *>(
                reinterpret_cast<uint8_t *>(static_cast<uintptr_t>(record)) + 0x80);
            if (name != 0) {
                VectorElementDestroy(reinterpret_cast<void *>(
                    static_cast<uintptr_t>(record)));  // 0x004293E0
                --g_liveBlockCount;
                g_free(reinterpret_cast<void *>(static_cast<uintptr_t>(name)));  // 0x00943480
            }
        }
        info->LoadConfig();  // 0x0046C820
    } else {
        char narrow[0x100];
        wchar_t wide[0x100];
        g_wcstombs(narrow, msg_9B2264W, 0x10);       // 0x0094344C
        g_mbstowcs(wide, narrow, 0x10);              // 0x00943444
        AppendWideString(0, wide);                   // 0x00469C50
    }

    uint32_t scratch[6] = {0, 0, 0, 0, 0xF, 0};
    InitStringFromLiteral(scratch, reinterpret_cast<const char *>(dst));  // 0x00404BA0
    memset(scratch, 0, sizeof scratch);  // 0x008C6F7E
}
// @lift 00468850
// @branches 4
// @indirect 2
//
// `ret 8`: (owner, out). Skipped while the auxiliary net object's +0xCDC byte
// is set. It moves the pending entry out of the vector at owner+0xED0
// (0x00469B70), rescans the directory into a local vector (0x00469260),
// assigns it back (0x00469670) when it changed, unwinds and frees the old
// block (0x0046B410 + 0x00943480), clears the 0x100-byte buffer at owner+0xDD0
// and formats the log line (0x009434CC) that 0x0071DDF0 writes.
void FlushAssetRecord(uint32_t owner, uint32_t out)
{
    (void)out;
    uint8_t *base = reinterpret_cast<uint8_t *>(static_cast<uintptr_t>(owner));
    if (g_netAux != 0 && *reinterpret_cast<uint8_t *>(
            *reinterpret_cast<uint32_t *>(static_cast<uintptr_t>(g_netAux)) + 0xCDC) != 0)
        return;
    uint32_t *vector = reinterpret_cast<uint32_t *>(base + 0xED0);
    uint32_t value = vector[0];
    uint32_t local[4] = {0, 0, 0, 0};
    VectorDestroyRange();  // 0x00469B70
    ScanDirectoryEntries(local, 0);  // 0x00469260
    if (local != vector) {
        VectorAssign670(local, vector);  // 0x00469670
        vector[0] = local[0];
        vector[1] = local[1];
        vector[2] = local[2];
        local[0] = 0;
        local[1] = 0;
        local[2] = 0;
    }
    if (local[0] != 0) {
        ArrayUnwindHelper(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(local)), 0);  // 0x0046B410
        --g_liveBlockCount;
        g_free(reinterpret_cast<void *>(static_cast<uintptr_t>(local[0])));  // 0x00943480
    }
    (void)value;
    memset(base + 0xDD0, 0, 0x100);  // 0x008C6F7E
    char text[0x100];
    uint32_t field = *reinterpret_cast<uint32_t *>(base + 0x3C);
    g_sprintf(text, msg_9B226C, msg_9B2264, field, 0);  // 0x009434CC
    AssetLoaderLog(msg_9B2284, owner, 0x54, 5);  // 0x0071DDF0
}
// @lift 0046F4B0
// @branches 4
// @indirect 1
//
// `ret 4`: (owner). Allocates the 0x1314-byte frame, reloads the config
// (0x0046C820), fills a local record (0x0046DEB0), runs the +0x78 helper
// (0x00471760), builds a std::string from msg_99CEA0 (0x00404BA0), queries the
// stream at owner+0x70 (0x00485740) and, when it has content, copies it,
// logs it through 0x00470E30, reloads the config and destroys the temporary
// (0x0046EDA0).
void NetworkInfoBuildRecord(uint32_t owner)
{
    uint8_t *base = reinterpret_cast<uint8_t *>(static_cast<uintptr_t>(owner));
    ChkStkProbe();  // 0x008C70A0
    NetworkInfo *info = reinterpret_cast<NetworkInfo *>(base);
    info->LoadConfig();  // 0x0046C820
    uint8_t record[0x1314] = {};
    BuildPlayRecord(record);  // 0x0046DEB0
    SubsystemHelper471760(base + 0x78);  // 0x00471760
    uint32_t text[6] = {0, 0, 0, 0, 0xF, 0};
    InitStringFromLiteral(text, msg_99CEA0);  // 0x00404BA0
    uint32_t stream[4] = {0, 0, 0, 0};
    FastWriterInit(base + 0x70, stream);  // 0x00485740
    uint32_t length = stream[2];
    if (length != 0) {
        char narrow[0x100];
        narrow[0] = 0;
        memset(narrow + 1, 0, 0xFFF - 1);  // 0x008C6F7E
        if (text[4] < 0x10) {
            const char *src = reinterpret_cast<const char *>(text);
            for (uint32_t k = 0; k <= length; ++k)
                narrow[k] = src[k];
        } else {
            const char *src = reinterpret_cast<const char *>(
                static_cast<uintptr_t>(text[0]));
            for (uint32_t k = 0; k <= length; ++k)
                narrow[k] = src[k];
        }
        uint32_t engine = *reinterpret_cast<uint32_t *>(
            reinterpret_cast<void *>(static_cast<uintptr_t>(0x00EAEE5C)));
        HttpReqLogRequest(reinterpret_cast<AllNetAuth *>(info), *reinterpret_cast<uint32_t *>(engine + 0x598),
                          static_cast<uint32_t>(reinterpret_cast<uintptr_t>(narrow)),
                          msg_9B29B8);  // 0x00470E30
        info->LoadConfig();  // 0x0046C820
    }
    StringSlotDtor(text);  // 0x0046EDA0
    if (text[4] >= 0x10) {
        --g_liveBlockCount;
        g_free(reinterpret_cast<void *>(static_cast<uintptr_t>(text[0])));  // 0x00943480
    }
}
// @lift 0046CC60
// @branches 6
// @indirect 6
//
// Refreshes the auth strings from the network-info record (owner in ESI):
// formats the info block (0x004712A0) into two local buffers, converts the
// formatted text (mbstowcs 0x943444) when the first buffer is empty, measures
// both (lstrlenW 0x9431D4), converts them back (wcstombs 0x94344C), passes the
// pair to 0x004711E0 and erases the consumed record through 0x004697A0 -
// first from the +0x2C pair, else from the +0x4C/+0x5C pairs. Always true.
bool NetworkInfoRefreshAuthString(uint32_t owner)
{
    uint8_t *base = reinterpret_cast<uint8_t *>(static_cast<uintptr_t>(owner));
    wchar_t bufferA[0x100];
    wchar_t bufferB[0x100];
    bufferA[0] = 0;
    memset(bufferA + 1, 0, 0xFE);  // 0x008C6F7E
    bufferB[0] = 0;
    memset(bufferB + 1, 0, 0xFE);  // 0x008C6F7E

    BuildNetworkInfoStrings(bufferB, base, bufferA);  // 0x004712A0

    if (g_lstrlenW(bufferB) == 0) {  // 0x009431D4
        wchar_t wide[0x100];
        wide[0] = 0;
        g_mbstowcs(wide + 1, msg_9B2724, 0xC);  // 0x00943444
        for (int k = 0; k < 0x100; ++k)
            bufferA[k] = wide[k];
    }

    char narrowA[0x80];
    char narrowB[0x80];
    narrowA[0] = 0;
    memset(narrowA + 1, 0, 0x7F);  // 0x008C6F7E
    narrowB[0] = 0;
    memset(narrowB + 1, 0, 0x7F);  // 0x008C6F7E
    int lenA = g_lstrlenW(bufferA);  // 0x009431D4
    g_wcstombs(narrowA, bufferA, lenA);  // 0x0094344C
    int lenB = g_lstrlenW(bufferB);  // 0x009431D4
    g_wcstombs(narrowB, bufferB, lenB);  // 0x0094344C

    SetInfoStrings(narrowA, narrowB);  // 0x004711E0

    uint32_t out = 0;
    uint32_t *vector = reinterpret_cast<uint32_t *>(base + 0x2C);
    if (vector[0] != vector[1]) {
        ContainerEraseRange(reinterpret_cast<RecordVector *>(vector), &out,
                            vector[0]);  // 0x004697A0
    } else if (*reinterpret_cast<uint32_t *>(base + 0x4C) !=
               *reinterpret_cast<uint32_t *>(base + 0x50)) {
        ContainerEraseRange(
            reinterpret_cast<RecordVector *>(base + 0x4C), &out,
            *reinterpret_cast<uint32_t *>(base + 0x5C));  // 0x004697A0
    }
    return true;
}
// @lift 0047D0E0
// @branches 13
// @indirect 2
//
// Auth-file loader on the ShareK error log (object in EDI). Skipped while the
// config object's +0x394 byte is set. It clears the first 0xC8 bytes and the
// index at +0xC8, initialises two std::string names (msg_9B2AFC/msg_9B0C88)
// and the file-system object (0x008504D0), resets the string and runs the two
// STL helpers plus the asset loader (0x00850AA0). A size other than 0xCC is
// logged (0x00830E90), then the load path runs (0x00850920); when the loaded
// flag is set it logs msg_9B2B58, and a non-empty name logs msg_9B2B34. The
// vtable init (0x00850560) finishes, releasing the two temporaries
// (g_liveBlockCount + 0x00943480).
void SharekErrorLogLoad(SharekErrorLog *log)
{
    if (g_netConfig != 0 && g_netConfig->object_00->byte_394 != 0)
        return;
    memset(log, 0, 0xC8);  // 0x008C6F7E
    FileSaveSystemView fs = {0};
    log->field_C8 = 0;
    FileSaveVtableInitA(&fs);  // 0x008504D0
    uint32_t s1[6] = {0, 0, 0, 0, 0xF, 0};
    InitStringFromLiteral(s1, msg_9B2AFC);  // 0x00404BA0
    uint32_t s2[6] = {0, 0, 0, 0, 0xF, 0};
    InitStringFromLiteral(s2, msg_9B0C88);  // 0x00404BA0
    StringResetSmall(s2);  // 0x00850650
    StlRuntimePair(0, 0);  // 0x004B6870
    StlRuntimePair(0, 0);  // 0x004B6870
    uint32_t size = AssetLoaderHelper();  // 0x00850AA0
    if (size != 0xCC)
        log_printf_va(msg_9B2B0C);  // 0x00830E90
    LoadAuthFile(&fs);  // 0x00850920
    if (log->field_C8 != 0)
        log_printf_va(msg_9B2B58);  // 0x00830E90
    SaveAuthBlocks(&fs);  // 0x00850A20
    FileSaveVtableInitB(&fs);  // 0x00850560
    log_enabled(2);  // msg_9B2B34 via 0x00830D10
    if (s2[4] >= 0x10) {
        --g_liveBlockCount;
        g_free(reinterpret_cast<void *>(static_cast<uintptr_t>(s2[0])));  // 0x00943480
    }
    if (s1[4] >= 0x10) {
        --g_liveBlockCount;
        g_free(reinterpret_cast<void *>(static_cast<uintptr_t>(s1[0])));  // 0x00943480
    }
}
// @lift 004740C0
// @branches 5
// @indirect 0
//
// Fills the eight request string slots of the object (this in ECX, also at
// [ebp+8]). It copies the engine's +0x108 word to this+0x53C and two more
// engine words to +0x550/+0x554, then for K = 1..8 inserts one map entry:
// key text from the engine object or the +0x9A6 auth string, value from
// this+0x40 or this+0x8. Each entry uses the helper quartet (0x00893050 key
// init, 0x008938B0 begin, 0x00893320 value, 0x00893280 end). An empty source
// string logs and falls back through the last-auth file (0x00462E60), else
// msg_9B0C04 is logged. The per-block source pairing is LIKELY.
void BuildRequestStrings(NetRequestBuilder *builder)
{
    uint8_t *engine = *reinterpret_cast<uint8_t **>(
        reinterpret_cast<void *>(static_cast<uintptr_t>(0x00EAEE5C)));
    builder->field_53C = *reinterpret_cast<uint32_t *>(engine + 0x108);
    builder->field_550 = *reinterpret_cast<uint32_t *>(engine + 0x598);
    builder->field_554 = *reinterpret_cast<uint32_t *>(engine + 0x59C);

    const wchar_t *engineName = WStringAt(
        static_cast<uint32_t>(reinterpret_cast<uintptr_t>(engine) + 0x578));
    const wchar_t *bootName = WStringAt(g_netBootSlot + 0x9A6);

    for (uint32_t k = 1; k <= 8; ++k) {
        const wchar_t *key = (k == 1) ? engineName : bootName;
        MapKeyInit(key);   // 0x00893050
        MapEntryBegin(k);  // 0x008938B0
        MapValueBegin();   // 0x00893320
        MapEntryEnd();     // 0x00893280
    }
    if (*bootName == 0) {
        log_enabled(2);  // msg_9B0BD8
        if (!LastAuthFileReady(g_netBootSlot))  // 0x00462E60
            log_enabled(1);  // msg_9B0C04
    }
}
    }
}
