// network_chunk4o - B17-net continuation slice 4c3.
// 0x0067 car-model string copy.
// Reconstructed from B17-net/lift/<VA>.c.
#include "mkdx/net/network_chunk4c3.h"
#include <cstring>
namespace mkdx {
    namespace net {
extern void std_string_assign(void *block, const char *text, uint32_t length);  // 00404BA0
extern void string_record_assign_004605E0(void *target, void *source);  // 004605E0
// @lift 00678180
// @this ebx
// @class NetCarRecord2
// @branches 25
// @indirect 2
//
// Car-model string copy (ret 4, object at [ebp+8] moved to EBX). It first
// notifies the object at +0x108 through vtable slots 2 and 1, then selects a
// model-name table by +0x150 (with +0x160 as the sub-key) unless the current
// sequence value is found in the 0xA77D80 list. Finally it walks the 0x28-stride
// record and assigns the four C strings at +4/+8/+0xC/+0x10 into the target
// strings at [out-8]/[out]/[out+8]/[out+0x10], using a stack temporary
// (capacity 0xF, length 0) built with 0x00404BA0 and copied by 0x004605E0.
void car_model_string_copy_00678180(NetCarRecord2 *self)
{
    NetModelSource *const source = reinterpret_cast<NetModelSource *>(uintptr_t(self->field_108));
    void *const linked = reinterpret_cast<void *>(uintptr_t(source->field_00));
    if (linked != nullptr) {
        typedef uint32_t (*SlotFn)(void *);
        if (reinterpret_cast<SlotFn>((*reinterpret_cast<void ***>(linked))[2])(linked) != 0) {
            typedef void (*NotifyFn)(void *);
            reinterpret_cast<NotifyFn>((*reinterpret_cast<void ***>(linked))[1])(linked);
        }
    }

    const uint32_t mode = self->field_150;
    const uint32_t sub = self->field_160;
    if (mode == 0) {
        g_modelTable[mode] = (uint32_t)(uintptr_t)(sub == 2 ? g_modelName_A910D0
                                                           : g_modelName_A91088);
    } else if (mode == 4) {
        g_modelTable[mode] = (uint32_t)(uintptr_t)(sub == 1 ? g_modelName_A91250
                                                           : g_modelName_A91208);
    } else if (mode == 7) {
        g_modelTable[mode] = (uint32_t)(uintptr_t)(
            sub == 1 ? g_modelName_A913E8
                     : (sub == 2 ? g_modelName_A91478 : g_modelName_A91358));
    }

    (void)g_netJsonObject;  // copied to [esp+0x14] and never read

    if (g_netModeObject != 0) {
        const uint32_t sequence = g_netSequenceObject;
        const uint32_t key =
            sequence != 0
                ? *reinterpret_cast<uint32_t *>(uintptr_t(sequence) + 0x3C)
                : 0xFFFFFFFFu;
        for (int i = 0; i < 6; ++i) {
            if (key == g_sequenceList[i])
                return;
        }
    }

    uint32_t *const record = reinterpret_cast<uint32_t *>(uintptr_t(g_modelTable[mode]));
    if ((int32_t)record[0] < 0)
        return;

    uint8_t *out = reinterpret_cast<uint8_t *>(self) + 0x408;
    uint32_t index = 0;
    for (;;) {
        for (int slot = 0; slot < 4; ++slot) {
            const char *const text = reinterpret_cast<const char *>(
                uintptr_t(record[index * 6 + 1 + slot]));
            if (text == nullptr)
                continue;
            // 0x1C-byte MSVC string temporary at [esp]: SSO buffer at +0,
            // length +0x10, capacity +0x14.
            uint32_t temp[7] = {0, 0, 0, 0, 0, 0, 0xF};
            std_string_assign(temp, text, (uint32_t)std::strlen(text));
            string_record_assign_004605E0(out + slot * 8 - 8, temp);
        }
        out += 0x28;
        index += 1;
        if ((int32_t)record[index * 6] < 0)
            break;
    }
}
    }
}
