#pragma once
// ---------------------------------------------------------------------------
// msg_batch42.h - msg shapes of the cont-msg14 continuation (B04-std).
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
// 00790F40 - QR panel record update.  `this` is already in esi (the extent
// never saves or sets it), no stack arguments.
//   if ([this+0x8C] != 0) return;
//   sel = ([this+0x90] == 0);
//   [this+0x8C] = 1;
//   dispatch on this+0x64: (0xA37071E2, sel + 7), (0x2EBF051B, 1);
//   record = [this+0x94]->+0x40 + sel*0x14;
//   iface = [this+0x14]->+0x70;
//   if (iface) entry = iface->+0x1C + iface->vtable+0x24(iface, 0x009F64C0)*0x14,
//              entry = { record, 0.0f, 0.0f, 1.0f, 1.0f };
//   [this+4] = 1.0f (the value left on the x87 stack by fld1);
//   [this+8] = 1;
//   if ([0xEC2A34]) 0x004B7AC0([0xEC2A34], 5, 3, edi = 0).
// ---------------------------------------------------------------------------
class Sub1442 {
public:
    char _Reserved0[0x70];
    RecordIface39 *_Iface70;                   // +0x70
};
class Sub9442 {
public:
    char _Reserved0[0x40];
    char *_Base40;                             // +0x40
};
struct DispatchVtbl42 {
    void (*_Reserved0[5])();                   // +0x00..+0x10
    void (*_Slot14)(void *self, std::uint32_t magic,
                    std::int32_t flag);        // +0x14
};
class DispatchObj42 {
public:
    DispatchVtbl42 *_Vtbl0;                    // +0x00
};
class MsgHost42 {
public:
    char _Reserved0[4];
    float _Float04;                            // +0x04
    unsigned char _Byte08;                     // +0x08
    char _Reserved09[0x14 - 0x09];
    Sub1442 *_Owner14;                         // +0x14
    char _Reserved18[0x64 - 0x18];
    DispatchObj42 _Dispatch64;                 // +0x64
    char _Reserved68[0x8C - 0x68];
    std::uint32_t _State8C;                    // +0x8C
    unsigned char _Byte90;                     // +0x90
    char _Reserved91[0x94 - 0x91];
    Sub9442 *_Owner94;                         // +0x94
};
extern void *g_ptrEC2A34;                       // 0x00EC2A34 (same address as msg_batch21.h)
extern const char g_text9F64C0[];               // 0x009F64C0
void report_4B7AC0(void *object, std::int32_t code, std::int32_t arg2,
                   std::int32_t arg3);          // 0x004B7AC0 (role LIKELY: report)
void popup_get_qr_swtex_panel_00790F40(MsgHost42 *self);
    }
}
#pragma pack(pop)
