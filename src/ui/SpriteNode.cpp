// ---------------------------------------------------------------------------
// SpriteNode.cpp - reconstructed runtime sources, group "SpriteNode" (6 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/SpriteNode.h"
namespace mkdx {
    namespace ui {
// 0x0089DD40 - SpriteNode__dtor_delete_00A168D8
// @lift 0089DD40
// @this ecx
// @branches 1
// @indirect 0
// @calls 00830CA0
uint32_t SpriteNode__dtor_delete_00A168D8(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    uint32_t r7;
    uint32_t eax_unk = guest_undefined();
    uint32_t t8;
    double _fp0 = guest_undefined();
    field<uint32_t>(self, 0x4) = a0;
    r7 = sub_00830CA0(self, 0x2C, in_esi, a2);
    if (r7 != 0) {
        t8 = field<uint32_t>(self, 0x4);
        field<uint32_t>(eax_unk, 0x24) = _fp0;
        field<uint32_t>(eax_unk, 0x4) = 0;
        field<uint32_t>(eax_unk, 0x8) = 0;
        field<uint32_t>(eax_unk, 0xc) = 0;
        field<uint32_t>(eax_unk, 0x10) = 0;
        field<uint32_t>(eax_unk, 0x14) = 0;
        field<uint32_t>(eax_unk, 0x18) = 3;
        field<uint32_t>(eax_unk, 0x1c) = 0;
        field<uint32_t>(eax_unk, 0x20) = 0;
        eax_unk = 0xA1657C;
        field<uint32_t>(eax_unk, 0x28) = t8;
        field<uint32_t>(self, 0x8) = eax_unk;
    return 0;
    }
    field<uint32_t>(self, 0x8) = 0;
    return 0;
}
// 0x0089DDA0 - SpriteNode__vslot2_00A168D8
// @lift 0089DDA0
// @this ecx
// @branches 0
// @indirect 0
uint32_t SpriteNode__vslot2_00A168D8(uint32_t self)
{
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    double _fp5;
    double _fp6 = guest_undefined();
    uint32_t t2;
    _fp0 = field<uint32_t>(field<uint32_t>(self, 0x4), 0x9c);
    t2 = field<uint32_t>(self, 0x4);
    field<uint32_t>(self, 0x30) = _fp0;
    _fp1 = field<uint32_t>(t2, 0xa0);
    field<uint32_t>(self, 0x34) = _fp1;
    _fp2 = field<uint32_t>(t2, 0x8c);
    field<uint32_t>(self, 0x18) = _fp2;
    _fp3 = field<uint32_t>(t2, 0x90);
    field<uint32_t>(self, 0x1c) = _fp3;
    _fp4 = field<uint32_t>(t2, 0xc4);
    field<uint32_t>(self, 0x24) = _fp4;
    _fp5 = field<uint32_t>(t2, 0xc8);
    field<uint32_t>(self, 0x28) = _fp5;
    field<uint32_t>(self, 0x38) = _fp6;
    field<uint32_t>(self, 0x3c) = _fp6;
    return t2;
}
// 0x0089DDF0 - SpriteNode__vslot3_00A168D8
// @lift 0089DDF0
// @this ecx
// @branches 4
// @indirect 0
uint32_t SpriteNode__vslot3_00A168D8(uint32_t self, uint32_t in_esi, uint32_t a0)
{
    double _fp0;
    double _fp1;
    double _fp4;
    double _fp3 = guest_undefined();
    double _fp5;
    double _fp2 = guest_undefined();
    double _fp9 = guest_undefined();
    double _fp14 = guest_undefined();
    double _fp15 = guest_undefined();
    double _fp16 = guest_undefined();
    double _fp17 = guest_undefined();
    double _fp18 = guest_undefined();
    double _fp19 = guest_undefined();
    double _fp8;
    double _fp11;
    double _fp12;
    double _fp13;
    uint32_t t19;
    uint32_t t20;
    uint32_t t21;
    uint32_t eax_unk = guest_undefined();
    uint32_t t22;
    uint32_t v_m8;
    uint32_t v_mC;
    uint32_t v_m10;
    if ((int32_t)(field<uint32_t>(a0, 0x114) + 0x18) > (int32_t)field<uint32_t>(a0, 0x110)) goto L_0089DF42;
    if (field<uint32_t>(a0, 0x10c) + field<uint32_t>(a0, 0x114) == 0) goto L_0089DF42;
    if (field<uint32_t>(self, 0x8) != 0) {
        _fp0 = field<uint32_t>(self, 0x24);
        _fp0 = _fp0 + field<uint32_t>(self, 0x18);
        t19 = field<uint32_t>(a0, 0x10c) + field<uint32_t>(a0, 0x114);
        t20 = field<uint32_t>(a0, 0x114);
        a0 = _fp0;
        _fp1 = field<uint32_t>(self, 0x28);
        _fp1 = _fp1 + field<uint32_t>(self, 0x1c);
        v_m8 = _fp1;
        _fp4 = field<uint32_t>(self, 0x38);
        _fp4 = _fp4 * field<uint32_t>(self, 0x30);
        a0 = _fp3;
        _fp5 = field<uint32_t>(self, 0x3c);
        _fp5 = _fp5 * field<uint32_t>(self, 0x34);
        v_mC = _fp5;
        _fp8 = field<uint32_t>(self, 0x30);
        _fp11 = field<uint32_t>(self, 0x38);
        v_m10 = _fp2;
        _fp12 = field<uint32_t>(self, 0x34);
        _fp13 = field<uint32_t>(self, 0x3c);
        field<uint32_t>(t19, 0xc) = in_esi | 0xFFFFFFFF;
        v_m8 = _fp9;
        t19 = _fp14;
        field<uint32_t>(t19, 0x4) = _fp15;
        field<uint32_t>(t19, 0x8) = _fp16;
        field<uint32_t>(t19, 0x10) = _fp16;
        field<uint32_t>(t19, 0x14) = _fp17;
        field<uint32_t>(t19, 0x18) = _fp14;
        field<uint32_t>(t19, 0x24) = in_esi | 0xFFFFFFFF;
        field<uint32_t>(t19, 0x1c) = _fp18;
        field<uint32_t>(t19, 0x20) = _fp16;
        field<uint32_t>(t19, 0x28) = _fp16;
        field<uint32_t>(t19, 0x2c) = _fp16;
        field<uint32_t>(t19, 0x30) = _fp19;
        field<uint32_t>(t19, 0x3c) = in_esi | 0xFFFFFFFF;
        field<uint32_t>(t19, 0x34) = _fp15;
        field<uint32_t>(t19, 0x38) = _fp16;
        field<uint32_t>(t19, 0x40) = _fp17;
        field<uint32_t>(t19, 0x44) = _fp17;
        field<uint32_t>(t19, 0x54) = in_esi | 0xFFFFFFFF;
        field<uint32_t>(t19, 0x48) = _fp19;
        field<uint32_t>(t19, 0x4c) = _fp18;
        field<uint32_t>(t19, 0x50) = _fp16;
        field<uint32_t>(t19, 0x58) = _fp17;
        field<uint32_t>(t19, 0x5c) = _fp16;
        field<uint32_t>(a0, 0x114) += 0x60;
        t21 = field<uint32_t>(self, 0x8);
        field<uint32_t>(field<uint32_t>(self, 0x8), 0x4) = t20;
        field<uint32_t>(t21, 0x8) = 0x19;
        field<uint32_t>(t21, 0xc) = 0x18;
        field<uint32_t>(t21, 0x18) = 4;
        field<uint32_t>(t21, 0x24) = _fp16;
        field<uint32_t>(t21, 0x1c) = 1;
        field<uint32_t>(t21, 0x10) = 4;
        field<uint32_t>(t21, 0x14) = 4;
        field<uint32_t>(t21, 0x20) = 0;
        if (field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0xffffff10), 0x148), 0x4) != 0) {
            t22 = field<uint32_t>(field<uint32_t>(self, 0xffffff10), 0x148);
            gmem<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0xffffff10), 0x148), 0x4) + field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0xffffff10), 0x148), 0x8) * 4) = eax_unk;
            ++field<uint32_t>(t22, 0x8);
        }
    }
    return 0;
    L_0089DF42:;
}
// 0x0089DF50 - SpriteNode__vtable_init_0089DF50
// @lift 0089DF50
// @this ecx
// @branches 2
// @indirect 0
// @calls 008A3140, 004C28E0, 008A2900
uint32_t sub_0089DF50(uint32_t self, uint32_t in_esi, uint32_t a0, uint32_t a1)
{
    uint32_t t16;
    uint32_t ecx_unk = guest_undefined();
    uint32_t _ct;
    (void)in_esi;
    (void)a0;
    (void)a1;
    t16 = field<uint32_t>(self, 0x100);
    self = 0xA168C8;
    field<uint32_t>(self, 0xf8) = 0xA168D8;
    if (t16 != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(ecx_unk));
        invoke(_ct, 1);
        field<uint32_t>(self, 0x100) = 0;
    }
    field<uint32_t>(self, 0xf8) = 0xA164F8;
    self = 0xA168EC;
    if (field<uint32_t>(self, 0x4) != 0) {
        sub_008A3140(self);
        sub_004C28E0();
        sub_008A2900();
        field<uint32_t>(self, 0x4) = 0;
        field<uint32_t>(self, 0x8) = 0;
    }
    return 0;
}
// 0x0089E020 - SpriteNode__dtor_00A168C8
// @lift 0089E020
// @this ecx
// @branches 1
// @indirect 0
// @calls 0089DF50
uint32_t SpriteNode__dtor_00A168C8(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_0089DF50(self, guest_undefined(), in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x008A3DD0 - SpriteNode__dtor_00A168D8
// @lift 008A3DD0
// @this ecx
// @branches 0
// @indirect 0
// @calls 0089E020
uint32_t SpriteNode__dtor_00A168D8(uint32_t self)
{
    return sub_0089E020(self - 0xF8);
}
    }
}
