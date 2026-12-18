// vfx12_name_equal.cpp - B14-fx continuation 12, group `vfx`.
// 005E26C0 vfx_record_name_equal: compares a record's name (a std::wstring at
// +0x30 of the object at record+0) against a caller-supplied wide string.
#include "mkdx/fx/vfx12.h"
#include "mkdx/fx/guest/vfx.h"
namespace mkdx::fx {
namespace {

// The heap deallocator slot (g_freeFn_943480) and the allocator's live-block
// counter (g_liveBlockCount) are declared in globals.h.

} // namespace
// ---------------------------------------------------------------------------
// 005E26C0 vfx_record_name_equal_005E26C0   [reconstructed]
// ECX = record, EDX = name (wchar_t *) at the two call sites in
// 005E5900/005E5941; returns the byte in AL.
//
// 1. record->field_00 == null -> false;
// 2. a 0x18-byte temporary string is built at [ebp-0x2C] (0089A200);
// 3. the record's name buffer is selected (SSO at +0x30 unless the capacity at
//    +0x44 is >= 8) and its length is scanned to the NUL terminator;
// 4. 00469B00(temp (ECX), buffer (EDX), temp.size (EAX)) compares them and
//    returns 0 when equal;
// 5. when the temporary's capacity (+0x14 of the temp) is >= 8 its heap buffer
//    is released through [0x943480] and the block counter is decremented;
// 6. returns (compare result == 0).
// The callee identities are from the batch call registry only: 0089A200 is an
// alias of uses_crt_0089A060 and 00469B00 has no established name.
// @lift 005E26C0
// @this esi   (esi = the incoming ecx; only [esi] is read)
// @class VfxNameRecord
// @branches 6
// @indirect 2
bool vfx_record_name_equal_005E26C0(VfxNameRecord *self, const wchar_t *name)
{
    // The SEH frame (handler at g_8FED88) and the stack cookie (g_A57ABC) are
    // compiler bookkeeping and are not reconstructed.
    // The two call sites set EDX = name, but the body overwrites EDX with the
    // record's own buffer before any read, so the argument is not consumed.
    (void)name;
    if (self->field_00 == nullptr)                                    // +0x00
        return false;

    VfxWString temp;   // [ebp-0x2C], 0x18 bytes, LIKELY std::wstring layout
    guest::alias_of_uses_crt_0089A060_0089A200(&temp);

    // 005E2700: buffer selection and length scan on the record's name.
    VfxWString &stored = self->field_00->name_30;
    wchar_t *stored_buffer = stored.capacity_14 < 8
                                 ? stored.buffer_00
                                 : *reinterpret_cast<wchar_t **>(stored.buffer_00);
    uint32_t length = 0;
    while (stored_buffer[length] != L'\0')
        ++length;

    // 005E272D: ECX = &temp, EDX = stored_buffer, EAX = temp.size_10.
    uint32_t result = static_cast<uint32_t>(
        guest::network_seen_in_caller_cluster_00469B00(
            reinterpret_cast<uintptr_t>(&temp),
            reinterpret_cast<uintptr_t>(stored_buffer), temp.size_10));

    // 005E2736 / 005E2753: release the heap buffer of the temporary.
    if (temp.capacity_14 >= 8) {
        --*reinterpret_cast<int32_t *>(&g_liveBlockCount);
        using FreeFn = void (*)(void *);
        reinterpret_cast<FreeFn>(g_freeFn_943480)(temp.buffer_00);
    }

    // 005E2780: KEEP_security_check_cookie(cookie), cookie = g_A57ABC ^ ebp.
    guest::KEEP_security_check_cookie(g_A57ABC);
    return result == 0;
}
}
