#pragma once
// ---------------------------------------------------------------------------
// msg_batch49.h - msg shapes of the cont-msg15 continuation (B04-std).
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
// 008B69AF - initialise a collate-like facet object from the C locale.
// this in ecx (kept in esi), two stack arguments, ret 8.  Only [ebp+0xC] (a
// flag) is read; [ebp+8] is not used by the extent.
//   lconv = 0x008C6B34();
//   [this+8] = [this+0x10] = [this+0x14] = 0;
//   source = flag ? 0x0099CEA0 : lconv->+8;
//   [this+8]  = 0x004BDE10(&local, 0, source);
//   [this+0x10] = 0x008B5F43(&local, 0, 0x009B2338);
//   [this+0x14] = 0x008B5F43(&local, 0, 0x009B2340);
//   [this+0xC] = (word)0x008B5F15(&local, 0, lconv->+0[0]);
//   [this+0xE] = (word)0x008B5F15(&local, 0, lconv->+4[0]);
//   if (flag) {
//     [this+0xC] = (word)0x008B5F15(&local, 0, '.');
//     [this+0xE] = (word)0x008B5F15(&local, 0, ',');
//   }
// The object owner and the roles of +0xC/+0xE are not established.
// ---------------------------------------------------------------------------
class CollateObject {
public:
    char _Reserved0[8];
    void *_Field8;                            // +0x08
    std::uint16_t _HalfC;                     // +0x0C
    std::uint16_t _HalfE;                     // +0x0E
    void *_Field10;                           // +0x10
    void *_Field14;                           // +0x14
};
// The lconv structure (C locale fields in their standard order).
class GuestLconv {
public:
    char *_DecimalPoint0;                     // +0x00
    char *_ThousandsSep4;                     // +0x04
    char *_Grouping8;                         // +0x08
};
extern char g_text99CEA0[];                   // 0x0099CEA0
extern char g_text9B2338[];                   // 0x009B2338
extern char g_text9B2340[];                   // 0x009B2340
// SEH/scaffolding entries reproduced by name only.
void crt_eh_prolog3_catch_008C6E8F(std::uint32_t handler, std::uint32_t size); // 0x008C6E8F
void security_check_cookie_8C6EFB();          // 0x008C6EFB
void *thunk_localeconv_008C6B34();            // 0x008C6B34
void *crt_getcoll_008B3631();                 // 0x008B3631
void *operator_new_004BDE10(void *out, std::uint32_t zero,
                            void *source);   // 0x004BDE10 (symbol-map name)
void *std_maklocstr_008B5F43(void *out, std::uint32_t zero,
                            const char *text); // 0x008B5F43
std::uint32_t std_maklocchr_008B5F15(void *out, std::uint32_t zero,
                                    std::uint32_t ch); // 0x008B5F15
void collate_init_008B69AF(CollateObject *self, std::uint32_t arg1,
                           std::uint8_t flag);
    }
}
#pragma pack(pop)
