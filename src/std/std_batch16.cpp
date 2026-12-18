// ---------------------------------------------------------------------------
// std_batch16.cpp - continuation B04-std (cont-msg13), std group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/std_batch16.h"
namespace mkdx {
    namespace stdx {
// @lift 008684C0
// @this edi
// @class MapTree
// @branches 12
// @indirect 0
void **std_map_grow_8684C0(MapTree *self, void **result, void *arg1,
                           void *arg2)
{
    void *argB = arg2;                                        // ebx
    MapNode *node = (MapNode *)self->_Root4;                  // +0x04

    if (self->_Size8 == 0) {                                   // +0x08
        msg_map_set_t_too_long_00868770(self, result, 1, argB); // 0x00868770
        return result;
    }

    if (arg1 == node->_Key0) {                                 // [eax]
        if (stl_runtime_00461020(arg1, (char *)arg1 + 0xC) == 0) // 0x00461020
            goto final;
        msg_map_set_t_too_long_00868770(self, result, 1, argB);
        return result;
    }

    if (arg1 == self->_Root4) {                                // cmp ecx, eax
        if (stl_runtime_00461020(
                (char *)argB + 0xC,
                *(void **)((char *)self->_Root4 + 8)) == 0)    // eax/ecx/edx roles
            goto final;                                       //   not established
        msg_map_set_t_too_long_00868770(
            self, result, 0, *(void **)((char *)self->_Root4 + 8));
        return result;
    }

    if (stl_runtime_00461020(arg1, (char *)arg1 + 0xC) != 0) {
        arg2 = arg1;                                          // [ebp+0xC] = [ebp+8]
        bad_alloc__helper_008688E0(&arg2, arg1);               // 0x008688E0
        if (stl_runtime_00461020((char *)argB + 0xC,
                                 (char *)arg2 + 0xC) != 0) {
            void *p8 = *(void **)((char *)arg2 + 8);
            if (*(unsigned char *)((char *)p8 + 0x31) == 0) {
                // eax also carries arg1 here (register argument, role open).
                msg_map_set_t_too_long_00868770(self, result, 1, argB);
                return result;
            }
            msg_map_set_t_too_long_00868770(self, result, 0, argB);
            return result;
        }
    }

    if (stl_runtime_00461020((char *)argB + 0xC,
                             (char *)arg1 + 0xC) == 0) {
        goto final;
    }
    arg2 = arg1;
    std_map_helper_00772860(&arg2);                            // 0x00772860
    if (arg2 != self->_Root4) {                                // cmp eax, [edi+4]
        if (stl_runtime_00461020((char *)arg2 + 0xC,
                                 (char *)argB + 0xC) == 0)
            goto final;
    }

    {
        void *p8 = *(void **)((char *)arg1 + 8);
        if (*(unsigned char *)((char *)p8 + 0x31) == 0) {
            msg_map_set_t_too_long_00868770(self, result, 1, argB);
            return result;
        }
        msg_map_set_t_too_long_00868770(self, result, 0, argB);
        return result;
    }

final:
    {
        void *found = 0;
        void *holder = bad_alloc__member_00868630(self, &found, argB); // 0x00868630
        *result = *(void **)holder;
        return result;
    }
}
    }
}
