// ---------------------------------------------------------------------------
// msg_batch13.cpp - msg slice of the cont-msg9 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "mkdx/std/msg_misc13.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Error/assert report.
//  - owner = [arg+0xD0] (read without a null check), then [owner+4]; the
//    sub-object is [owner+4]+0xC or null.
//  - [sub+0x220] is compared with 0x13 (equality).
//  - text = (kind == 0x13 && index == 0) ? 0x9CD494 : table[index], with
//    index = [sub+0x228] and table = 0xA90A28.
//  - a 0x10-byte scratch at [ebp-0x110] is initialised with the three static
//    words (0xA90AE8/0xA90AEC/0xA90AF0) and a zero byte at +0xC, then
//    (0xA90AE8, text) is formatted into it by 0x607A30 (scratch in edx).
//  - after the format call the scratch word at +0 is overwritten with the
//    scratch address, [sub+0x894]+0x108 is reported by 0x677380 (scratch in
//    eax) when [sub+0x928] is zero and that object is non-null, and
//    [sub+0x930] is set to 1.
// The /GS cookie (0xA57ABC xor ebp) and the __security_check_cookie call are
// scaffolding and are not reproduced.
// @lift 00642CF0
// @this none   (object arrives at [ebp+8]; esi holds the sub-object)
// @branches 5
// @indirect 0
void msg_error_report(void *object)
{
    std::uint32_t owner = *reinterpret_cast<std::uint32_t *>(
        static_cast<char *>(object) + 0xD0);                 // +0xD0
    void *link = *reinterpret_cast<void **>(
        static_cast<char *>(reinterpret_cast<void *>(owner)) + 4); // +0x04
    MsgErrSub *sub = nullptr;                                 // esi
    if (link)
        sub = *reinterpret_cast<MsgErrSub **>(static_cast<char *>(link) + 0xC);

    std::uint32_t kind = sub->_Kind220;                        // +0x220, cmp 0x13
    MsgScratch16 scratch;
    scratch._Word4 = g_msgScratchWord4;                        // [ebp-0x10C]
    scratch._Word0 = g_msgScratchWord0;                        // [ebp-0x110]
    scratch._Word8 = g_msgScratchWord8;                        // [ebp-0x108]
    scratch._ByteC = 0;                                       // [ebp-0x104]
    std::uint32_t index = sub->_Index228;                      // +0x228
    const char *text;
    if (kind == 0x13 && index == 0) {
        text = g_msgDefaultText;                              // 0x009CD494
    } else {
        text = g_msgTextTable[index];                          // 0x00A90A28
    }
    msg_format_pair(g_msgScratchWord0, text, &scratch);        // 0x00607A30

    void *chain = sub->_Chain894;                              // +0x894
    std::uint32_t *slot = &sub->_Slot928;                      // esi +0x928
    scratch._Word0 = reinterpret_cast<std::uint32_t>(&scratch); // [ebp-0x110]
    std::uint32_t *target = *reinterpret_cast<std::uint32_t **>(
        static_cast<char *>(chain) + 0x108);                   // +0x108
    if (*slot == 0 && target != nullptr) {
        msg_report_slot(&scratch, slot, target, 0);            // 0x00677380
    }
    sub->_Flag930 = 1;                                        // +0x930
    __security_check_cookie();                                // 0x008C68A1 (scaffolding)
}
    }
}
