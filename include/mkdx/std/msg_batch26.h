#pragma once
// ---------------------------------------------------------------------------
// msg_batch26.h - msg shapes of the cont-msg12 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "msg_batch25.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 00768AC0 - boot/reset sequence.  Free function: no this register; the code
// works on the singletons at 0x00EAEE5C and friends.
//   - a no-argument call 0x00605750, then 0x0069EB90, then the byte at
//     [0xEAEE5C+0x26F4] = 0;
//   - 0x006F3FB0([0xEAEEB8]), 0x00675B00(**[0xEAEEC4]);
//     byte [[0xAAAC3C]]->+0x58 = 0;
//   - when [0xEAEE6C]->+0x18 exists and its +0x184 byte is 0, memset 0xD0
//     zeros at [0xEC3738]+0x20;
//   - when [0xEAEED0] is set, its +0x18 byte becomes 1 and its vtable slot 0
//     is called with 1; the global is then cleared;
//   - when [0xEC2A00] is set, [0xEAEE5C]+0x8C takes its +0x28 word and the
//     string at [0xEAEE5C]+0x38 is assigned from 0x00462AF0's result;
//     otherwise +0x8C becomes 9 and the string gets the 4 bytes at
//     0x009F5D2C.
// ---------------------------------------------------------------------------
struct ResetVtbl {
    void (*_Slot0)(void *self, int arg);                        // +0x00
};
class ResetObj {
public:
    ResetVtbl *_Vtbl0;                                         // +0x00
    char _Reserved4[0x18 - 4];
    unsigned char _Flag18;                                     // +0x18
};
class BigObjEC2A00 {
public:
    char _Reserved0[0x28];
    std::uint32_t _Word28;                                     // +0x28
};
extern void *g_atEAEEB8;                                       // 0x00EAEEB8
extern void *g_ptrEAEEC4;                                      // 0x00EAEEC4
extern void *g_ptrAAAC3C;                                      // 0x00AAAC3C
extern void *g_ptrEAEE6C;                                      // 0x00EAEE6C
extern void *g_objectEC3738;                                   // 0x00EC3738
extern ResetObj *g_resetEAEED0;                                // 0x00EAEED0
extern BigObjEC2A00 *g_objEC2A00;                              // 0x00EC2A00
extern char g_text9F5D2C[];                                    // 0x009F5D2C
void msg_00000000000000000000_00605750();                      // 0x00605750
void uses_crt_0069EB90(void *context);                         // 0x0069EB90
void clXnContBase__member_006F3FB0(void *self);                // 0x006F3FB0
void conquest_reward_helper_00675B00(void *self);              // 0x00675B00
void memset_008C6F7E(void *dest, int value, std::uint32_t size); // 0x008C6F7E
char *msg_called_clallnetauthmanager_00462AF0();               // 0x00462AF0
void boot_reset_768AC0();
    }
}
#pragma pack(pop)
