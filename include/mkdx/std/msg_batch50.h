#pragma once
// ---------------------------------------------------------------------------
// msg_batch50.h - msg shapes of the cont-msg15 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "mkdx/std/std_batch5.h"
#include "mkdx/std/msg_batch26.h"
#include "mkdx/std/msg_batch30.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 00761760 - clContinueScene scene creation step (symbol-map name
// clContinueScene).  this in ecx (kept in esi), no stack arguments.
//   [0xEC2A08]+0x165 = 1; ++[this+0x38];
//   if ([this+0x38] <= 0x708 && [0xEAEE6C]+0x6B == 0) return;
//   [0xEC2A08]+0x164 = 0;
//   task = [0xEAEE6C]+0x14;
//   if (task->+0x10A0 != -1) { table[task->+0x10A0](task);
//                             task->+0x1098 = task->+0x1088 = 3; }
//   if ([this+0x3D] == 0) {
//     if ([this+0x30] == 0) { [this+0x30] = new(0x240) or
//                            0x007DDBF0(new(0x240)); log(text9F52BC, 0x213); }
//     else log(text9F52D8, 0x214);
//     0x0078C910([0xEAEE6C]+0x1C);
//   } else {
//     [0xEAEE58]+0x40 = 0x38 + ((−[this+0x3E]) ? 5 : 0);
//   }
//   [this+0x40] = 0; [this+0x38] = 0; 0x006FD7F0();
//   if ([0xEC2A0C]) 0x00464760([0xEC2A0C]);
// ---------------------------------------------------------------------------
class ContinueScene {
public:
    char _Reserved0[0x30];
    void *_Field30;                           // +0x30
    char _Reserved34[0x38 - 0x34];
    std::int32_t _Counter38;                  // +0x38
    char _Reserved3C[1];
    std::uint8_t _Byte3D;                     // +0x3D
    std::uint8_t _Byte3E;                     // +0x3E
    char _Reserved3F[1];
    std::uint32_t _Field40;                   // +0x40
};
class TaskObject {
public:
    char _Reserved0[0x1088];
    std::uint32_t _Word1088;                  // +0x1088
    char _Reserved108C[0x1098 - 0x108C];
    std::uint32_t _Word1098;                  // +0x1098
    char _Reserved109C[0x10A0 - 0x109C];
    std::int32_t _Index10A0;                  // +0x10A0
};
class MsgGlobalEC2A08 {
public:
    char _Reserved0[0x164];
    std::uint8_t _Byte164;                    // +0x164
    std::uint8_t _Byte165;                    // +0x165
};
class MsgRootEAEE6C {
public:
    char _Reserved0[0x14];
    TaskObject *_Task14;                      // +0x14
    char _Reserved18[0x1C - 0x18];
    void *_Task1C;                            // +0x1C
    char _Reserved20[0x6B - 0x20];
    std::uint8_t _Byte6B;                     // +0x6B
};
class SceneHostEAEE58 {
public:
    char _Reserved0[0x40];
    std::uint32_t _Field40;                   // +0x40
};
extern void (*g_tableA621D8[])(void *);        // 0x00A621D8 (slot table)
extern void *g_ptrEAEE58;                     // 0x00EAEE58
extern void *g_ptrEC2A0C;                     // 0x00EC2A0C
extern char g_text9F52BC[];                   // 0x009F52BC
extern char g_text9F52D8[];                   // 0x009F52D8
void log_printf_va(const char *format, ...);   // 0x00830E90
void *clContinueScene__vtable_init_007DDBF0(void *object); // 0x007DDBF0
void clTaskBase__member_0078C910(void *object); // 0x0078C910
void CHandle__helper_006FD7F0(void *object);   // 0x006FD7F0 (object in eax at the call)
void network__member_00464760(void *object);   // 0x00464760
void cl_continue_scene_create_00761760(ContinueScene *self);
    }
}
#pragma pack(pop)
