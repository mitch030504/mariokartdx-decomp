// ---------------------------------------------------------------------------
// msg_batch15.cpp - msg slice of the cont-msg9 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "mkdx/std/msg_misc15.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Constructor of a 0x138-byte object.  The writes are kept in the lift's
// order; the sub-object at +0x54 is initialised by 0x8E0CE0 with kind 2 and
// size 0x58, then the sub-vtable at +0x38 is installed.  The xmm0 zero and the
// two float constants are stored through movss (not modelled by the checker;
// listed in @extra).  No SEH and no cookie check.
// @lift 008E9690
// @this edi   (constructor: this arrives in edi and is returned in eax)
// @class MsgFloatObject
// @extra 0x0, 0x38, 0xE0, 0xE4, 0xE8, 0xEC, 0xF0, 0x124, 0x128, 0x12C
// @branches 0
// @indirect 0
MsgFloatObject *msg_float_object_ctor(MsgFloatObject *self)
{
    float zero = 0.0f;                                        // xorps xmm0
    self->_Vtbl4 = g_vt_948D50;                                // +0x04
    self->_Word8 = 0xFFFFFFFFu;                                // +0x08
    self->_WordC = 0;                                         // +0x0C
    self->_Word10 = 0;                                        // +0x10
    self->_Word14 = 0;                                        // +0x14
    self->_Word18 = 0;                                        // +0x18
    self->_Word20 = 0;                                        // +0x20
    self->_Word1C = 0;                                        // +0x1C
    self->_Word28 = 0;                                        // +0x28
    self->_Word24 = 0;                                        // +0x24
    self->_Byte2C = 0;                                        // +0x2C
    self->_Vtbl0 = g_vt_A154C8;                                // +0x00
    self->_Word30 = 0;                                        // +0x30
    self->_Byte34 = 0;                                        // +0x34
    sub_8E0CE0(2, reinterpret_cast<char *>(self) + 0x54, 0x58); // 0x008E0CE0
    self->_Vtbl38 = g_vt_A15D30;                               // +0x38
    self->_WordAC = 0;                                        // +0xAC
    self->_WordB0 = 0;                                        // +0xB0
    self->_WordC8 = 0;                                        // +0xC8
    self->_WordCC = 0;                                        // +0xCC
    self->_WordD0 = 0;                                        // +0xD0
    self->_WordD4 = 0;                                        // +0xD4
    self->_FloatE0 = zero;                                    // +0xE0 (movss)
    self->_FloatE4 = zero;                                    // +0xE4 (movss)
    self->_FloatE8 = zero;                                    // +0xE8 (movss)
    self->_Float124 = zero;                                   // +0x124 (movss)
    float constant0 = g_float94679C;                           // 0x0094679C
    self->_WordD8 = 0;                                        // +0xD8
    self->_WordDC = 0;                                        // +0xDC
    self->_Word114 = 0;                                       // +0x114
    self->_Word118 = 0;                                       // +0x118
    self->_Word11C = 0;                                       // +0x11C
    self->_Byte120 = 0;                                       // +0x120
    self->_Byte122 = 0;                                       // +0x122
    self->_Word134 = 0;                                       // +0x134
    self->_Byte130 = 0;                                       // +0x130
    self->_FloatEC = g_float99B624;                            // +0xEC (movss)
    self->_FloatF0 = g_float99B624;                            // +0xF0 (movss)
    self->_FloatAt128 = constant0;                              // +0x128 (movss)
    self->_Float12C = constant0;                              // +0x12C (movss)
    self->_WordF4 = 0;                                        // +0xF4
    self->_Word104 = 0;                                       // +0x104
    self->_WordF8 = 0;                                        // +0xF8
    self->_Word108 = 0;                                       // +0x108
    self->_WordFC = 0;                                        // +0xFC
    self->_Word10C = 0;                                       // +0x10C
    self->_Word100 = 0;                                       // +0x100
    self->_Word110 = 0;                                       // +0x110
    return self;                                              // eax = edi
}
    }
}
