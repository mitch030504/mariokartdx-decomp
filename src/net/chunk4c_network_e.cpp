// chunk4c_network_e - recursive node evaluator (00862270).
#include "mkdx/net/chunk4c_network.h"
namespace mkdx {
    namespace net {
// ---------------------------------------------------------------------------
// @lift 00862270
// @branches 18
// @indirect 0
// ---------------------------------------------------------------------------
// network__member_00862270 (parent name; thiscall, 3 stack arguments, ret 0xC).
// No @this is claimed: ECX holds `self` only for the +0xD0 test, and is then
// reloaded from [ebp+8] before the +0xEE8 read, so one register serves two
// objects.
//
// Shape (LIKELY): recursive graph evaluator. Gates on the owner and the list's
// two flags, requires a positive descriptor limit, honours a self bit, then
// runs a mode state machine (0/1/2) that either marks the list or computes a
// scaled length with x87 and asks the leaf helper 0x8323A0. Finally it
// recurses over the 0x2F0-stride children and reports whether any child or
// the sticky flag is set. The x87 stack choreography is rendered as the
// float/double expressions it was proven to compute (see SELFCHECK); the
// helper roles are not established.
bool network__member_00862270(NetworkJudge *self, NetEvalOwner *owner,
                              NetNodeList *list, int mode)
{
    float cached = 0.0f;   // [esp+0x10]
    uint32_t scaled = 0;   // [esp+0x14]
    uint8_t anyFlag;       // [esp+0xF] set/read across the scan label

    if (owner == 0)                            // 00862284: je 0x862450
        return false;
    // [ebp+0xC] is dereferenced without a null check in the lift; kept as is.
    if (list->field_60 == 0)                    // 00862291
        return false;
    if (list->flag_17C == 0)                    // 0086229E
        return false;
    NetNodeDesc *desc = (NetNodeDesc *)(uintptr_t)list->field_4C;
    if (!(0.0f < desc->limit_34))               // 008622A9: fcomp + test ah,1
        return false;
    if ((self->field_D0 & 0x400) != 0)          // 008622B7
        return true;                           // 008622C3

    if (mode == 2) {                           // 008622D4
        list->flag_17D = 0;                    // 0086238B
        goto scan;
    }
    if (mode == 0) {                           // 008622DC
        list->flag_17D = 1;                    // 008622DE
        goto scan;
    }

    {
        // mode is neither 0 nor 2.
        uint32_t ownerThis = (uint32_t)(uintptr_t)self + 4; // 008622EA: lea edi,[ecx+4]
        scaled = alias_of_vec3_transform_perspective_0085DC10(
            ownerThis, (uint32_t)(uintptr_t)list);   // 008622F1
        cached = clSkinMeshTest__update_cached_length_0085DC60(ownerThis); // 008622FC
        NetEvalDesc *eval = (NetEvalDesc *)(uintptr_t)owner->eval_EE8; // 00862308
        // 0086230E..22: descriptor triple into a local vector.
        uint32_t vec[3] = { eval->field_00, eval->field_04, eval->field_08 };
        uint32_t local2C = 0;
        // 0086232F: vector helper with ECX = &vec, EAX = &local2C,
        // `scaled` pushed.
        sub_3_component_vector_subtract_00410140(vec, &local2C, scaled);
        // 00862339..4A: (double)count * desc->scale * cached, doubled.
        double ratio = (double)g_evalGlobal->field_08 * (double)eval->scale_B4
                       * (double)cached;
        ratio += ratio;
        // 00862350: the FPU leaf returns its result on the x87 stack.
        double divisor = (double)math_subsystem_0040FA00(&local2C);
        float value = (float)(ratio / divisor);    // 00862355: fdivr
        if (value < 0.0f)                          // 0086235B..64: fcomp + fchs
            value = -value;                       // = fabs(value)
        if (eval->flag_194 != 0)                   // 00862366
            goto afterClamp;                      // 008623E7: fstp st(0)
        if (value < g_evalThreshold) {             // 00862377: fcomp + test ah,5 / jp
            mode = 2;                             // 00862384
            list->flag_17D = 0;                   // 0086238B
            goto scan;
        }
    }

afterClamp:                                   // 008623E9
    if (mode == 1) {                          // 008623E9
        list->flag_17D = 1;                   // 008623EF
        goto scan;
    }
    {
        // 008623F8: refetch the cached float and the scaled value, then ask
        // the leaf helper 0x8323A0. The byte pointer handed over in EDI points
        // one byte below `cached`; its role is not established.
        NetEvalDesc *eval = (NetEvalDesc *)(uintptr_t)owner->eval_EE8; // 00862407
        uint8_t *out = (uint8_t *)(uintptr_t)&cached - 1;              // 0086240D
        uint32_t ok = fpu_leaf_008323A0((uint32_t)(uintptr_t)eval, out, cached); // 00862411
        list->flag_17D = (uint8_t)ok;          // 00862416
        if ((uint8_t)ok == 0) {                // 0086241E
            mode = 2;                         // 00862384
            list->flag_17D = 0;               // 0086238B
            goto scan;
        }
        if (anyFlag != 0) {                   // 00862430: cmp [esp+0xf], 0
            list->flag_17D = 1;               // 00862429
            goto scan;
        }
        mode = 1;                             // 00862436
        goto scan;
    }

scan:                                         // 00862392
    {
        bool any = false;                     // [esp+0xF]
        anyFlag = 0;                          // 00862394
        for (int32_t i = 0; i < list->count_58; ++i) { // 0086239C
            NetNodeList *child = (NetNodeList *)(uintptr_t)
                (list->array_5C + (uint32_t)i * 0x2F0); // 008623A0..AA
            if (network__member_00862270(self, owner, child, mode)) // 008623B2
                any = true;                   // 008623BB
        }
        if (list->flag_17D != 0 || any)        // 008623D3/DA
            return true;                      // 00862442
        return false;                         // 008623E4
    }
}
    }
}
