#pragma once
// ---------------------------------------------------------------------------
// msg_batch51.h - msg shapes of the cont-msg15 continuation (B04-std).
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
// 00783300 - set a selector and dispatch popup events for it.
// this in edi (no prologue), selector in eax, no stack arguments.
//   [this+0x8C] = selector;
//   switch (selector) {
//   case 0: dispatch(0xBC233684, 0); return;
//   case 1: dispatch(0xBC233684, 0); dispatch(0xA37071E2, 2);
//           append(this+0xC, text9F64C0, [this+0x90]+0x40); return;
//   case 2: flag = ([0xEAEE5C]+0x2778 > 0 && [0xEAEE5C]+0x277C > 0) ? 0 : 1;
//           dispatch(0xBC233684, 0); dispatch(0xDC9ECB0D, flag);
//           dispatch(0x426D7257, [0xEAEE5C]+0x2778); dispatch(0x7A77E05B, 0x1E);
//           dispatch(0x45AD3497, 0x1F4); dispatch(0xA37071E2, 3);
//           append(this+0xC, text9F64C0, [this+0x98]+0x40); return;
//   default: return;
//   }
// The dispatch object at +0x64 calls its vtable slot +0x14.
// ---------------------------------------------------------------------------
class DispatchVtbl51 {
public:
    void (*_Reserved0[5])();                  // +0x00..+0x10
    void (*_Slot14)(void *self, std::uint32_t key,
                    std::uint32_t value);     // +0x14
};
class DispatchObj51 {
public:
    DispatchVtbl51 *_Vtbl0;                   // +0x00
};
class Sub9051 {
public:
    char _Reserved0[0x40];
    std::uint32_t _Field40;                   // +0x40
};
class PopupHost51 {
public:
    char _Reserved0[0x0C];
    char _FieldC;                             // +0x0C (destination of the record append)
    char _ReservedD[0x64 - 0x0D];
    DispatchObj51 _Dispatch64;                // +0x64
    char _Reserved68[0x8C - 0x68];
    std::uint32_t _Selector8C;                // +0x8C
    Sub9051 *_Ptr90;                          // +0x90
    char _Reserved94[0x98 - 0x94];
    Sub9051 *_Ptr98;                          // +0x98
};
class SceneStateEAEE5C {
public:
    char _Reserved0[0x2778];
    std::int32_t _Value2778;                  // +0x2778
    std::int32_t _Value277C;                  // +0x277C
};
extern void *g_ptrEAEE5C;                     // 0x00EAEE5C (also declared in msg_batch28.h under another name)
extern const char g_text9F64C0[];             // 0x009F64C0
// 0x004032E0 - appends a formatted record; the destination arrives in eax.
void record20_rgba_append(void *out, const char *format, std::uint32_t value);
void popup_get_qr_swtex_panel_00783300(PopupHost51 *self,
                                       std::uint32_t selector);
    }
}
#pragma pack(pop)
