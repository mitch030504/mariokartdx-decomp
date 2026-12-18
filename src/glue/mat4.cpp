// ---------------------------------------------------------------------------
// mat4.cpp - reconstructed glue sources, group "mat4" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/mat4.h"
namespace mkdx {
    namespace glue {
// 0x00837240 - mat4_sub
// symbol-map: confirmed
// subtracts two 4x4 matrices element-wise
// @lift 00837240
// @this ecx
// @branches 0
// @indirect 0
uint32_t mat4_sub(uint32_t in_eax, uint32_t self, uint32_t a0)
{
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    double _fp5;
    double _fp6;
    double _fp7;
    double _fp8;
    double _fp9;
    double _fp10;
    double _fp11;
    double _fp12;
    double _fp13;
    double _fp14;
    double _fp15;
    double _fp16;
    double _fp17;
    double _fp18;
    double _fp19;
    double _fp20;
    double _fp21;
    double _fp22;
    double _fp23;
    double _fp24;
    double _fp25;
    double _fp26;
    double _fp27;
    double _fp28;
    double _fp29;
    double _fp30;
    uint32_t v_m8;
    uint32_t v_mC;
    uint32_t v_m10;
    uint32_t v_m14;
    uint32_t v_m18;
    uint32_t v_m1C;
    uint32_t v_m20;
    uint32_t v_m24;
    uint32_t v_m28;
    uint32_t v_m2C;
    uint32_t v_m30;
    uint32_t v_m34;
    uint32_t v_m38;
    uint32_t v_m3C;
    _fp0 = field<uint32_t>(a0, 0x4);
    _fp0 = _fp0 - field<uint32_t>(self, 0x4);
    a0 = _fp0;
    _fp1 = field<uint32_t>(a0, 0x8);
    _fp1 = _fp1 - field<uint32_t>(self, 0x8);
    v_m8 = _fp1;
    _fp2 = field<uint32_t>(a0, 0xc);
    _fp2 = _fp2 - field<uint32_t>(self, 0xc);
    v_mC = _fp2;
    _fp3 = field<uint32_t>(a0, 0x10);
    _fp3 = _fp3 - field<uint32_t>(self, 0x10);
    v_m10 = _fp3;
    _fp4 = field<uint32_t>(a0, 0x14);
    _fp4 = _fp4 - field<uint32_t>(self, 0x14);
    v_m14 = _fp4;
    _fp5 = field<uint32_t>(a0, 0x18);
    _fp5 = _fp5 - field<uint32_t>(self, 0x18);
    v_m18 = _fp5;
    _fp6 = field<uint32_t>(a0, 0x1c);
    _fp6 = _fp6 - field<uint32_t>(self, 0x1c);
    v_m1C = _fp6;
    _fp7 = field<uint32_t>(a0, 0x20);
    _fp7 = _fp7 - field<uint32_t>(self, 0x20);
    v_m20 = _fp7;
    _fp8 = field<uint32_t>(a0, 0x24);
    _fp8 = _fp8 - field<uint32_t>(self, 0x24);
    v_m24 = _fp8;
    _fp9 = field<uint32_t>(a0, 0x28);
    _fp9 = _fp9 - field<uint32_t>(self, 0x28);
    v_m28 = _fp9;
    _fp10 = field<uint32_t>(a0, 0x2c);
    _fp10 = _fp10 - field<uint32_t>(self, 0x2c);
    v_m2C = _fp10;
    _fp11 = field<uint32_t>(a0, 0x30);
    _fp11 = _fp11 - field<uint32_t>(self, 0x30);
    v_m30 = _fp11;
    _fp12 = field<uint32_t>(a0, 0x34);
    _fp12 = _fp12 - field<uint32_t>(self, 0x34);
    v_m34 = _fp12;
    _fp13 = field<uint32_t>(a0, 0x38);
    _fp13 = _fp13 - field<uint32_t>(self, 0x38);
    v_m38 = _fp13;
    _fp14 = field<uint32_t>(a0, 0x3c);
    _fp14 = _fp14 - field<uint32_t>(self, 0x3c);
    v_m3C = _fp14;
    _fp15 = gmem<uint32_t>(a0);
    _fp15 = _fp15 - gmem<uint32_t>(self);
    gmem<uint32_t>(in_eax) = f2u(_fp15);
    _fp16 = _fp0;
    field<uint32_t>(in_eax, 0x4) = f2u(_fp16);
    _fp17 = _fp1;
    field<uint32_t>(in_eax, 0x8) = f2u(_fp17);
    _fp18 = _fp2;
    field<uint32_t>(in_eax, 0xc) = f2u(_fp18);
    _fp19 = _fp3;
    field<uint32_t>(in_eax, 0x10) = f2u(_fp19);
    _fp20 = _fp4;
    field<uint32_t>(in_eax, 0x14) = f2u(_fp20);
    _fp21 = _fp5;
    field<uint32_t>(in_eax, 0x18) = f2u(_fp21);
    _fp22 = _fp6;
    field<uint32_t>(in_eax, 0x1c) = f2u(_fp22);
    _fp23 = _fp7;
    field<uint32_t>(in_eax, 0x20) = f2u(_fp23);
    _fp24 = _fp8;
    field<uint32_t>(in_eax, 0x24) = f2u(_fp24);
    _fp25 = _fp9;
    field<uint32_t>(in_eax, 0x28) = f2u(_fp25);
    _fp26 = _fp10;
    field<uint32_t>(in_eax, 0x2c) = f2u(_fp26);
    _fp27 = _fp11;
    field<uint32_t>(in_eax, 0x30) = f2u(_fp27);
    _fp28 = _fp12;
    field<uint32_t>(in_eax, 0x34) = f2u(_fp28);
    _fp29 = _fp13;
    field<uint32_t>(in_eax, 0x38) = f2u(_fp29);
    _fp30 = _fp14;
    field<uint32_t>(in_eax, 0x3c) = f2u(_fp30);
    return in_eax;
}
// 0x00837920 - mat4_vec4_transform_batch
// symbol-map: likely
// builds a 4x4 transform from the float arguments and multiplies it by the vec4 at [ebp+0x10],
//   returning the transformed vec4 through mat4_mul_vec4
// @lift 00837920
// @branches 0
// @indirect 0
// @calls 005E3EB0
uint32_t mat4_vec4_transform_batch(uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    double _fp5;
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m8;
    uint32_t v_m14;
    uint32_t v_m18;
    uint32_t v_m1C;
    uint32_t v_m20;
    uint32_t v_m28;
    uint32_t v_m2C;
    uint32_t v_m30;
    uint32_t v_m34;
    uint32_t v_m3C;
    uint32_t v_m40;
    uint32_t v_m44;
    uint32_t v_m48;
    uint32_t v_m10;
    uint32_t v_m4C;
    uint32_t v_m38;
    uint32_t v_m24;
    (void)a4;
    (void)a0;
    _fp0 = a1;
    v_m8 = _fp0;
    _fp1 = 0.0;
    v_m14 = _fp1;
    v_m18 = _fp1;
    v_m1C = _fp1;
    v_m20 = _fp1;
    v_m28 = _fp1;
    v_m2C = _fp1;
    v_m30 = _fp1;
    v_m34 = _fp1;
    v_m3C = _fp1;
    v_m40 = _fp1;
    v_m44 = _fp1;
    v_m48 = _fp1;
    _fp2 = 1.0;
    v_m10 = _fp2;
    _fp3 = _fp0;
    v_m4C = _fp3;
    _fp4 = a2;
    v_m38 = _fp4;
    _fp5 = a3;
    v_m24 = _fp5;
    return sub_005E3EB0(frame - 0x48);
}
// 0x00837980 - mat4_build_and_mul_vec4
// symbol-map: likely
// builds a 4x4 matrix from scalar arguments (identity init) and multiplies a vector with
//   mat4_mul_vec4
// @lift 00837980
// @branches 0
// @indirect 0
// @calls 005E3EB0
uint32_t mat4_build_and_mul_vec4(uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    (void)a0;
    _fp0 = 0.0;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x40 + 0x2C) = f2u(_fp0);
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x40 + 0x24) = f2u(_fp0);
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x40 + 0x20) = f2u(_fp0);
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x40 + 0x1C) = f2u(_fp0);
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x40 + 0x18) = f2u(_fp0);
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x40 + 0x10) = f2u(_fp0);
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x40 + 12) = f2u(_fp0);
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x40 + 8) = f2u(_fp0);
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x40 + 4) = f2u(_fp0);
    _fp1 = 1.0;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x40 + 0x3C) = f2u(_fp1);
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x40 + 0x28) = f2u(_fp1);
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x40 + 0x14) = f2u(_fp1);
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x40) = f2u(_fp1);
    _fp2 = a1;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x40 + 0x30) = f2u(_fp2);
    _fp3 = a2;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x40 + 0x34) = f2u(_fp3);
    _fp4 = a3;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x40 + 0x38) = f2u(_fp4);
    return sub_005E3EB0((frame - 4 & 0xFFFFFFF8) - 0x40, a4);
}
    }
}
