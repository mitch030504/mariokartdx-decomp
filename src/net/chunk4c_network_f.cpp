// chunk4c_network_f - relocated-record pointer fixup (0089AD90).
#include "mkdx/net/chunk4c_network.h"
namespace mkdx {
    namespace net {
// ---------------------------------------------------------------------------
// @lift 0089AD90
// @this ebx
// @class NetRelocObject
// @extra 0x54
// @branches 19
// @indirect 0
// ---------------------------------------------------------------------------
// network__member_0089AD90 (parent name; ret 8, so two stack arguments plus
// one register argument in EAX). Every pointer field is rebased: -1 stays the
// "null" sentinel and becomes 0, any other value gets the base delta added.
// Then 0x89A690 updates the block at +0x54 and 0x89C2C0 is called with the
// object, delta1 and delta2; the returned value plus [ebx+4] is the result.
uint32_t network__member_0089AD90(NetRelocObject *obj, int32_t delta2,
                                  int32_t delta1) // delta1 arrives in EAX
{
    obj->field_18 = (obj->field_18 == -1) ? 0 : obj->field_18 + delta1; // 0089AD9B
    helper_clSkinMeshTest_0089A690(&obj->field_54);                            // 0089ADB2
    obj->field_68 = (obj->field_68 == -1) ? 0 : obj->field_68 + delta1; // 0089ADB7
    obj->field_A8 = (obj->field_A8 == -1) ? 0 : obj->field_A8 + delta2; // 0089ADC8
    obj->field_D0 = (obj->field_D0 == -1) ? 0 : obj->field_D0 + delta2; // 0089ADE1
    obj->field_11C = (obj->field_11C == -1) ? 0 : obj->field_11C + delta2; // 0089ADF8
    obj->field_144 = (obj->field_144 == -1) ? 0 : obj->field_144 + delta2; // 0089AE0F
    obj->field_194 = (obj->field_194 == -1) ? 0 : obj->field_194 + delta2; // 0089AE26
    obj->field_1BC = (obj->field_1BC == -1) ? 0 : obj->field_1BC + delta2; // 0089AE3D
    obj->field_20C = (obj->field_20C == -1) ? 0 : obj->field_20C + delta2; // 0089AE54
    obj->field_224 = (obj->field_224 == -1) ? 0 : obj->field_224 + delta2; // 0089AE6B
    obj->field_244 = (obj->field_244 == -1) ? 0 : obj->field_244 + delta1; // 0089AE82
    obj->field_248 = (obj->field_248 == -1) ? 0 : obj->field_248 + delta1; // 0089AE99
    obj->field_260 = (obj->field_260 == -1) ? 0 : obj->field_260 + delta1; // 0089AEB0
    obj->field_264 = (obj->field_264 == -1) ? 0 : obj->field_264 + delta1; // 0089AEC7
    obj->field_26C = (obj->field_26C == -1) ? 0 : obj->field_26C + delta1; // 0089AEDE
    obj->field_270 = (obj->field_270 == -1) ? 0 : obj->field_270 + delta1; // 0089AEF5
    obj->field_284 = (obj->field_284 == -1) ? 0 : obj->field_284 + delta1; // 0089AF0C
    obj->field_288 = (obj->field_288 == -1) ? 0 : obj->field_288 + delta1; // 0089AF23
    obj->field_14 = (obj->field_14 == -1) ? 0 : obj->field_14 + delta2;   // 0089AF3A
    int32_t saved = obj->field_4;                                       // 0089AF4D
    uint32_t result = clSkinMeshTest__task_schedule(obj->field_4, delta1,
                                              delta2);                   // 0089AF51
    return result + saved;                                               // 0089AF5A: add eax, esi
}
    }
}
