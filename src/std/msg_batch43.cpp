// ---------------------------------------------------------------------------
// msg_batch43.cpp - continuation B04-std (cont-msg15), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch43.h"
namespace mkdx {
    namespace stdx {
// @lift 008E0930
// @this edi   (constructor: this arrives in edi and is returned in eax)
// @class MsgObject1A0
// @branches 1
// @indirect 0
// @extra 0x00, 0x54, 0x58, 0x5C, 0x60, 0x64, 0x70, 0x8C, 0xF8, 0x108, 0x16C, 0x170, 0x174, 0x18C, 0x190, 0x198, 0x19C
//   (extra = movss stores and lea-only addresses; the checker counts only rd/wr on edi)
MsgObject1A0 *msg_object1A0_ctor_008E0930(MsgObject1A0 *self)
{
    float zero = 0.0f;                                     // xorps xmm0, xmm0
    float constant = g_float94679C;                         // 0x0094679C (movss xmm1)

    self->_Vtbl4 = g_vt_948D50;                             // +0x04
    self->_Word8 = 0xFFFFFFFFu;                             // +0x08
    self->_WordC = 0;                                      // +0x0C
    self->_Word10 = 0;                                     // +0x10
    self->_Word14 = 0;                                     // +0x14
    self->_Word18 = 0;                                     // +0x18
    self->_Word20 = 0;                                     // +0x20
    self->_Word1C = 0;                                     // +0x1C
    self->_Word28 = 0;                                     // +0x28
    self->_Word24 = 0;                                     // +0x24
    self->_Byte2C = 0;                                     // +0x2C
    self->_Vtbl0 = g_vt_A15D38;                             // +0x00
    self->_Word30 = 0;                                     // +0x30
    self->_Word34 = 0;                                     // +0x34
    self->_Word38 = 1;                                     // +0x38
    self->_Word3C = 0;                                     // +0x3C
    self->_Half40 = 0;                                     // +0x40 (word store)
    self->_Word44 = 0;                                     // +0x44
    self->_Word48 = 0;                                     // +0x48
    self->_Word4C = 0;                                     // +0x4C
    self->_Byte50 = 0;                                     // +0x50
    self->_Float54 = zero;                                 // +0x54 (movss)
    self->_Float58 = zero;                                 // +0x58 (movss)
    self->_Float5C = zero;                                 // +0x5C (movss)
    self->_Float60 = constant;                             // +0x60 (movss)
    self->_FloatAt64 = zero;                                 // +0x64 (movss)
    self->_Word68 = 0;                                     // +0x68
    self->_Word6C = 0;                                     // +0x6C

    // Arguments at the call site: kind in ecx, object in eax, size pushed.
    sub_8E0CE0(3, self->_Sub8C, 0x6C);                     // 0x008E0CE0

    self->_Vtbl70 = g_vt_A15D30;                            // +0x70 (stored through esi = this + 0x70)
    self->_Word10C = 0;                                    // +0x10C
    self->_Word110 = 0;                                    // +0x110
    self->_Word114 = 0;                                    // +0x114
    self->_Byte118 = 0;                                    // +0x118
    self->_Word11C = 0;                                    // +0x11C
    self->_Word148 = 0;                                    // +0x148
    self->_Word14C = 0;                                    // +0x14C
    self->_Word150 = 0;                                    // +0x150
    self->_Word154 = 0;                                    // +0x154
    self->_Word158 = 0;                                    // +0x158
    self->_Word15C = 0;                                    // +0x15C
    self->_Word160 = 0;                                    // +0x160
    self->_Word164 = 0;                                    // +0x164
    self->_Word168 = 0;                                    // +0x168
    self->_Float16C = zero;                                // +0x16C (movss)
    self->_Float170 = zero;                                // +0x170 (movss)
    self->_Float174 = zero;                                // +0x174 (movss)
    self->_Word178 = 0;                                    // +0x178
    self->_Word17C = 0;                                    // +0x17C
    self->_Word180 = 0;                                    // +0x180
    self->_Word184 = 0;                                    // +0x184
    self->_Byte188 = 0;                                    // +0x188
    self->_Float18C = constant;                            // +0x18C (movss)
    self->_Float190 = constant;                            // +0x190 (movss)
    self->_Byte194 = 0;                                    // +0x194
    self->_Float198 = constant;                            // +0x198 (movss)
    self->_Float19C = constant;                            // +0x19C (movss)

    for (std::uint32_t i = 0; i < 4; ++i) {                 // 008E0AA3: jb back
        self->_FloatF8[i] = zero;                           // [eax] = xmm1, eax = this + 0xF8 + i*4
        self->_Byte108[i] = 1;                              // [edi + i + 0x108] = 1
    }

    return self;                                           // 008E0AA6: mov eax, edi
}
    }
}
