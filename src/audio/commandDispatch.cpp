// ---------------------------------------------------------------------------
// commandDispatch.cpp - NUS3 bank container walk, source command dispatch and
// the "sprs" sound command.
//
// Reconstructed from the lifted bodies (lift/<VA>.c). The handle entry point
// reuses the shared guard written as HandleGuardFailed() in engineHelpers.cpp.
// ---------------------------------------------------------------------------
#include "mkdx/audio/nusoundCore.h"
#include <cstring>
namespace mkdx {
// ===========================================================================
// Bank container parser (0x008D8850)
// ===========================================================================
// 0x008D8850 - walk the big-endian chunk list of a NUS3 bank image. The first
// dword is a byte-swapped length: bits 10..13 select the bank type (index into
// 0x00A172F8) and bits 6..8 a sub index. Each chunk starts with a length whose
// top bits must read 0xFFF00000; the chunk step combines its low byte, a field
// of the following dword and two bits of the length. The result block records
// the type table value, the chunk count << 10 and the sub index.
// ABI: bank image in EAX, size and out block on the stack.
// @lift 008D8850
// @branches 3
// @indirect 0
int32_t ParseBankContainer(const uint8_t *bank, uint32_t size, BankInfo *out)
{
    uint32_t header = __builtin_bswap32(
        *reinterpret_cast<const uint32_t *>(bank));
    uint32_t typeIndex = ((header >> 10) & 0xF);
    uint32_t subIndex = ((header >> 6) & 0x7);

    uint32_t offset = 0;
    uint32_t count = 0;
    while (count < size) {
        uint32_t chunk = __builtin_bswap32(
            *reinterpret_cast<const uint32_t *>(bank + offset));
        if ((chunk & 0xFFF60000u) != 0xFFF00000u)
            break;
        uint32_t descriptor =
            *reinterpret_cast<const uint32_t *>(bank + offset + 0x04);
        uint32_t step = ((descriptor & 0xFF) << 3) |
                        ((descriptor >> 13) & 0x7) |
                        ((chunk & 0x3) << 11);
        offset += step;
        ++count;
        if (offset >= size)
            break;
    }

    out->field0C = g_bankTypeTable[typeIndex];
    out->field04 = count << 10;
    out->field08 = subIndex;
    out->field14 = 0;
    out->field10 = 0;
    return 0;
}
// ===========================================================================
// Source command dispatch (0x008EDBE0)
// ===========================================================================
// 0x008EDBE0 - handle one command record of the source object. The tag at
// +0x00 selects:
//   "sipf" (0x66706973) - set the source matrix float: InitSourceObject with
//                         base +0x10 and value +0x14;
//   "sipu" (0x75706973) - publish the source object (+0x10/+0x14 in ESI/EDI);
//   "rvin" (0x6E697672) - commit the source object;
//   "fenc" (0x636E6566) - close a timing window: the two samples are converted
//                         to float (with a bias for negative values), divided
//                         and stored at 0x00EAFA18, then cleared.
// Anything else returns 0x80000008.
// @lift 008EDBE0
// @this ecx
// @class NuSourceCommand
// @branches 7
// @indirect 0
int32_t DispatchSourceCommand(NuSourceCommand *command)
{
    switch (command->tag) {
    case 0x66706973:                            // "sipf"
        InitSourceObject(reinterpret_cast<void *>(
                             static_cast<uintptr_t>(command->source)),
                         command->value);
        return 0;
    case 0x75706973:                            // "sipu"
        PublishSourceObject(command->source, static_cast<uint32_t>(command->value));
        return 0;
    case 0x6E697672:                            // "rvin"
        CommitSourceObject();
        return 0;
    case 0x636E6566: {                          // "fenc"
        int32_t rawA = static_cast<int32_t>(g_timingSampleA);
        float a = static_cast<float>(rawA);
        if (rawA < 0)
            a += g_negativeBias;
        --g_soundCommandCount;
        int32_t rawB = static_cast<int32_t>(g_timingSampleB);
        float b = static_cast<float>(rawB);
        if (rawB < 0)
            b += g_negativeBias;
        g_timingSampleA = 0;
        g_timingSampleB = 0;
        g_timingAverage = a / b;
        return 0;
    }
    default:
        return 0x80000008;
    }
}
// ===========================================================================
// "sprs" sound command (0x008F1770)
// ===========================================================================
// 0x008F1770 - send the "sprs" (spatial source) command for a CHandle. After
// the guard the target's slots +0x2C (with the first stack argument) and
// +0x28 are called; when the first result is not below the second the function
// fails with 0x80000011. Otherwise a 0x30-byte record is filled and queued:
// +0x00 tag, +0x04 payload size 0x20, +0x08 target, +0x10 first result,
// +0x14 0, +0x18 0, +0x1C 1, +0x20 default gain, +0x24 0, +0x28/+0x2C 0.
// (The second stack argument is kept just before the record and is not part
// of it.) ABI: handle in ESI.
// @lift 008F1770
// @this esi
// @class CHandle
// @delegated 0x4,0x8,0xC,0x10 (the shared guard is written as HandleGuardFailed())
// @delegatedGlobals 0xEAF507,0xEAFA0C (read by the guard)
// @branches 7
// @indirect 3
int32_t SendSoundCommand(nus3::CHandle *handle, uint32_t value, uint32_t extra)
{
    (void)extra;                                // stored just before the record
    if (HandleGuardFailed(handle))
        return 0x80000019;
    void *target = handle->target;
    uint32_t targetVtable = *reinterpret_cast<uint32_t *>(target);
    uint32_t slotA = *reinterpret_cast<uint32_t *>(targetVtable + 0x2C);
    uint32_t resultA = reinterpret_cast<uint32_t (*)(void *, uint32_t)>(slotA)(
        target, value);
    targetVtable = *reinterpret_cast<uint32_t *>(target);
    uint32_t slotB = *reinterpret_cast<uint32_t *>(targetVtable + 0x28);
    uint32_t resultB = reinterpret_cast<uint32_t (*)(void *)>(slotB)(target);
    if (resultA >= resultB)
        return 0x80000011;

    struct SprsCommand {
        uint32_t tag;                           // +0x00
        uint32_t size;                          // +0x04
        uint32_t target;                        // +0x08
        uint32_t field0C;                       // +0x0C untouched
        uint32_t param10;                       // +0x10
        uint32_t param14;                       // +0x14
        uint32_t param18;                       // +0x18
        uint32_t param1C;                       // +0x1C
        float gain;                             // +0x20
        float zero24;                           // +0x24
        uint32_t zero28;                        // +0x28
        uint32_t zero2C;                        // +0x2C
    } command;
    command.tag = 0x73727073;                    // "sprs"
    command.size = 0x20;
    command.target = reinterpret_cast<uint32_t>(target);
    command.param10 = resultA;
    command.param14 = 0;
    command.param18 = 0;
    command.param1C = 1;
    command.gain = g_soundGroupDefaultGain;
    command.zero24 = 0.0f;
    command.zero28 = 0;
    command.zero2C = 0;
    return QueueHandleCommand(
        reinterpret_cast<HandleCommand *>(&command), 0x30);
}
// ===========================================================================
// Bank entry loading (0x008DBE60)
// ===========================================================================
// 0x008DBE60 - load one bank entry. The manager at +0x6C holds an array of
// 8-byte descriptors; entry `index` gives an offset whose bytes start at
// table+offset+8. A 0x7C-byte block is allocated, seeded with 0xF dwords from
// 0x00948A3C, parsed, then published: its size and index are stored and the
// pointer goes into the list at descriptor+0x18. Returns 0x80000004 when the
// allocation fails, or the parser error after releasing the block.
// @lift 008DBE60
// @branches 2
// @indirect 0
int32_t LoadSoundBankEntry(void *manager, uint32_t index)
{
    uint32_t table = *reinterpret_cast<uint32_t *>(
        reinterpret_cast<uintptr_t>(manager) + 0x6C);
    uint32_t offset = *reinterpret_cast<uint32_t *>(
        static_cast<uintptr_t>(table) + index * 8 + 0x0C);
    uint8_t *descriptor = reinterpret_cast<uint8_t *>(
        static_cast<uintptr_t>(offset + table + 8));
    uint32_t *block = reinterpret_cast<uint32_t *>(AllocSourceObject(0x7C));
    if (!block)
        return 0x80000004;
    const uint32_t *defaults = reinterpret_cast<const uint32_t *>(0x00948A3C);
    for (int i = 0; i < 0xF; ++i)                // rep movsd of 15 dwords
        block[i] = defaults[i];
    int32_t result = ParseSoundGroupDescriptor(block);
    if (result != 0) {
        ReleaseSourceObject(reinterpret_cast<uint32_t>(block));
        return result;
    }
    block[1] = index;
    block[2] = 0x7C;
    uint32_t list = *reinterpret_cast<uint32_t *>(descriptor + 0x18);
    *reinterpret_cast<uint32_t *>(list + index * 4) =
        reinterpret_cast<uint32_t>(block);
    return 0;
}
// ===========================================================================
// Bank name resolution (0x00609990)
// ===========================================================================
// 0x00609990 - resolve a bank name: the string at this+4 is assigned the
// static prefix twice, then the two name-table entries selected by the two
// stack arguments are appended. Returns the heap pointer when the string no
// longer fits its 0x10-byte SSO buffer, otherwise the inline buffer.
// ABI: this in EAX.
// @lift 00609990
// @branches 3
// @indirect 0
const char *ResolveBankName(void *manager, int index0, int index1)
{
    GuestString *name = reinterpret_cast<GuestString *>(
        reinterpret_cast<uintptr_t>(manager) + 0x04);
    StringAssign(name, reinterpret_cast<const char *>(0x0099CEA0));
    StringAssign(name, reinterpret_cast<const char *>(0x0099CEA0));
    const char *text = g_bankNameTable0[index0];
    StringAppend(name, text, static_cast<uint32_t>(strlen(text)));
    text = g_bankNameTable1[index1];
    StringAppend(name, text, static_cast<uint32_t>(strlen(text)));
    if (name->capacity >= 0x10)
        return name->storage.heap;
    return name->storage.sso;
}
}
