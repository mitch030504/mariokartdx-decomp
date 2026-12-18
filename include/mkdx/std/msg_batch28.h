#pragma once
// ---------------------------------------------------------------------------
// msg_batch28.h - msg shapes of the cont-msg13 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 0075E340 - version-string comparison.  Free function (no this register):
//   - the Dinkum string at [0xEAEE5C]+0x54 gives its character data (heap
//     pointer when capacity +0x14 >= 0x10, else the object itself);
//   - that text is copied into a zeroed 0x20-byte stack area, then "18.16"
//     (0x0099C714) is copied at +0x10 of it;
//   - each of the two 0x10-spaced texts is parsed as acc = acc*10 + (c - '0')
//     with '.' skipped (chars are sign-extended);
//   - returns the signed comparison acc0 <= acc1.
// The interpretation "version strings" comes from the two texts; nothing
// else about the caller is established.
// ---------------------------------------------------------------------------
class DinkumStringView {
public:
    char _BufOrPtr0[0x10];                                     // +0x00
    std::uint32_t _Size10;                                     // +0x10
    std::uint32_t _Capacity14;                                 // +0x14
};
class VersionHost {
public:
    char _Reserved0[0x54];
    DinkumStringView _VersionString54;                         // +0x54
};
extern VersionHost *g_versionEAEE5C;                           // 0x00EAEE5C
extern char g_text99C714[];                                    // 0x0099C714
void __security_check_cookie();                                // 0x008C68A1
int version_at_most_0075E340();
    }
}
#pragma pack(pop)
