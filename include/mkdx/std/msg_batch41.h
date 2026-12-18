#pragma once
// ---------------------------------------------------------------------------
// msg_batch41.h - msg shapes of the cont-msg14 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "msg_batch39.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 006A55D0 - course table entry update.  `this` is already in esi (the extent
// never saves or sets it), no stack arguments.
//   dispatch on this+0x114 (vtable +0x14, key 0xADA7ADF9, flag 1);
//   record = [this+0xA4]->+0x40 + table[[0xEB8FA4]] * 0x14
//            (20-dword local table, no bounds check in the lift);
//   iface = [this+0xC4]->+0x70;
//   if (iface) entry = iface->+0x1C + iface->vtable+0x24(iface, 0x009DA290)*0x14,
//              entry = { record, 0.0f, 0.0f, 1.0f, 1.0f };
//   [this+0x46] = 1; [this+0x968] = 1.
// ---------------------------------------------------------------------------
class SubA441 {
public:
    char _Reserved0[0x40];
    char *_Base40;                             // +0x40
};
class SubC441 {
public:
    char _Reserved0[0x70];
    RecordIface39 *_Iface70;                   // +0x70
};
struct DispatchVtbl41 {
    void (*_Reserved0[5])();                   // +0x00..+0x10
    void (*_Slot14)(void *self, std::uint32_t magic,
                    std::int32_t flag);        // +0x14
};
class DispatchObj41 {
public:
    DispatchVtbl41 *_Vtbl0;                    // +0x00
};
class MsgHost41 {
public:
    char _Reserved0[0x46];
    unsigned char _Byte46;                     // +0x46
    char _Reserved47[0xA4 - 0x47];
    SubA441 *_OwnerA4;                         // +0xA4
    char _ReservedA8[0xC4 - 0xA8];
    SubC441 *_OwnerC4;                         // +0xC4
    char _ReservedC8[0x114 - 0xC8];
    DispatchObj41 _Dispatch114;               // +0x114
    char _Reserved118[0x968 - 0x118];
    std::uint32_t _Field968;                   // +0x968
};
extern std::uint32_t g_indexEB8FA4;             // 0x00EB8FA4
extern const char g_text9DA290[];               // 0x009DA290
void security_check_cookie();                  // 0x008C68A1
void race_start_swtex_course_006A55D0(MsgHost41 *self);
    }
}
#pragma pack(pop)
