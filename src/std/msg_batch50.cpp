// ---------------------------------------------------------------------------
// msg_batch50.cpp - continuation B04-std (cont-msg15), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch50.h"
namespace mkdx {
    namespace stdx {
// @lift 00761760
// @this esi   (thiscall: this arrives in ecx and is copied to esi)
// @class ContinueScene
// @branches 7
// @indirect 1
void cl_continue_scene_create_00761760(ContinueScene *self)
{
    MsgGlobalEC2A08 *msgGlobal =
        static_cast<MsgGlobalEC2A08 *>(g_msgGlobal);       // 00761788
    ++self->_Counter38;                                    // 00761792
    msgGlobal->_Byte165 = 1;                                // 00761795
    MsgRootEAEE6C *root = static_cast<MsgRootEAEE6C *>(g_ptrEAEE6C); // 007617A6
    if (self->_Counter38 > 0x708 ||                         // 007617A4: jg
        root->_Byte6B != 0) {                               // 007617AC
        msgGlobal->_Byte164 = 0;                            // 007617B5
        TaskObject *task = root->_Task14;                   // 007617C1
        std::int32_t index = task->_Index10A0;              // 007617C4
        if (index != -1) {                                  // 007617CD: je
            void (*slot)(void *) = g_tableA621D8[index];    // 007617CF
            slot(task);                                    // 007617D8: call eax (this = edi)
            task->_Word1098 = 3;                           // 007617DF
            task->_Word1088 = 3;                           // 007617E5
        }
    }

    if (self->_Byte3D == 0) {                               // 007617EB: cmp [esi+0x3D], bl
        if (self->_Field30 == 0) {                          // 007617F0
            void *object = operator_new(0x240);             // 0x00830CA0
            if (object != nullptr)                          // 0076180A
                object = clContinueScene__vtable_init_007DDBF0(object); // 0x007DDBF0
            self->_Field30 = object;                        // 00761822
            log_printf_va(g_text9F52BC, 0x213);             // 0x00830E90
        } else {
            log_printf_va(g_text9F52D8, 0x214);             // 0x00830E90
        }
        clTaskBase__member_0078C910(root->_Task1C);         // 0x0078C910 (this = [0xEAEE6C]+0x1C)
    } else {
        // 00761858: neg / sbb / and 5 / add 0x38
        std::uint32_t value =
            static_cast<std::uint32_t>(self->_Byte3E != 0 ? 0xFFFFFFFFu : 0u) & 5u;
        value += 0x38;                                     // 00761868
        SceneHostEAEE58 *host = static_cast<SceneHostEAEE58 *>(g_ptrEAEE58);
        host->_Field40 = value;                            // 0076186B
    }

    self->_Field40 = 0;                                    // 00761873
    self->_Counter38 = 0;                                  // 00761876
    CHandle__helper_006FD7F0(g_msgEC2A28);                 // 0x006FD7F0 (object in eax)
    void *handle = g_ptrEC2A0C;                             // 0076187E
    if (handle != nullptr)                                 // 00761885: je
        network__member_00464760(handle);                   // 0x00464760

}
    }
}
