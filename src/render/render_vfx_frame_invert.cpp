// B12-render continuation 11: 4x4 matrix inverse 0x008998C0.
//
// Inverts the 4x4 float matrix passed in EDX in place and returns it in EAX.
// The body is a cofactor expansion: it accumulates 2x2 minor products on the
// x87 stack, spills them to frame slots, forms the determinant, and - when the
// determinant is zero - falls into the identity path at 0x00899CD7. Otherwise
// it computes 1/det and scales the adjugate entries into 16 frame slots at
// [ebp-0xB8..-0x7C], copied over the matrix with `rep movsd` at 0x00899CCF.
//
// The x87 chain is transcribed one instruction at a time through X87Stack
// (X87Stack.h) with every operand form read from the PE disassembly. Frame
// slots keep their offset in the name (q68 = the qword at [ebp-0x68];
// inv00..inv15 = the dword outputs copied to m00..m33 in that order). The
// lift's flat _fpN model is not used.
#include <cstdint>
#include "mkdx/render/SceneState.h"
#include "mkdx/render/X87Stack.h"
namespace render {
// Runtime bit 0x44 test after fnstsw, as jp/jnp read it.
static bool test_parity(std::uint32_t status, std::uint32_t mask)
{
    return even_parity((status >> 8) & mask);
}
// @lift 008998C0
// @this edx
// @class render::Matrix4f
// @extra 0x0   ([edx] with no displacement is not counted by the checker)
// @branches 1
// @indirect 0
// @cc custom (matrix in EDX, returned in EAX, no stack arguments, ret)
//
// The name is from the observed role (inverse, singular falls back to the
// identity); the symbol map has no name for this address.
Matrix4f* InvertMatrix4x4(Matrix4f* m)
{
    X87Stack x;
    std::uint32_t status = 0; // fnstsw ax

    double q08 = 0.0, q10 = 0.0, q18 = 0.0, q20 = 0.0, q28 = 0.0, q30 = 0.0, q38 = 0.0, q40 = 0.0, q48 = 0.0, q50 = 0.0, q58 = 0.0, q60 = 0.0, q68 = 0.0, q70 = 0.0, q78 = 0.0, qC0 = 0.0, qC8 = 0.0, qD0 = 0.0, qD8 = 0.0, qE0 = 0.0, qE8 = 0.0, qF0 = 0.0;
    float invDet = 0.0f;
    float inv00 = 0.0f, inv01 = 0.0f, inv02 = 0.0f, inv03 = 0.0f, inv04 = 0.0f, inv05 = 0.0f, inv06 = 0.0f, inv07 = 0.0f, inv08 = 0.0f, inv09 = 0.0f, inv10 = 0.0f, inv11 = 0.0f, inv12 = 0.0f, inv13 = 0.0f, inv14 = 0.0f, inv15 = 0.0f;


    // ---- adjugate terms and determinant -------------------------------
    x.fld(m->m32);                                   // 008998C9
    x.fmulMem(m->m23);                               // 008998CD
    x.fld(m->m33);                                   // 008998D1
    x.fmulMem(m->m22);                               // 008998D4
    x.fldst(1);                                     // 008998D7
    x.fsubSt0(1);                                   // 008998D9
    x.fld(m->m33);                                   // 008998DB
    x.fmulMem(m->m20);                               // 008998DE
    x.fld(m->m30);                                   // 008998E1
    x.fmulMem(m->m23);                               // 008998E4
    x.fldst(1);                                     // 008998E7
    x.fsubSt0(1);                                   // 008998E9
    q68 = x.fstp64();                               // 008998EB
    x.fld(m->m30);                                   // 008998EE
    x.fmulMem(m->m22);                               // 008998F1
    q30 = x.fst64();                                // 008998F4
    x.fld(m->m20);                                   // 008998F7
    x.fmulMem(m->m32);                               // 008998FA
    q48 = x.fst64();                                // 008998FD
    x.fsubp(1);                                     // 00899900
    qD0 = x.fst64();                                // 00899902
    x.fld(m->m12);                                   // 00899908
    x.fmulMem(q68);                                 // 0089990B
    x.fld(m->m10);                                   // 0089990E
    x.fmulSt0(5);                                   // 00899911
    x.faddp(1);                                     // 00899913
    x.fld(m->m13);                                   // 00899915
    x.fmulp(2);                                     // 00899918
    x.faddp(1);                                     // 0089991A
    q28 = x.fstp64();                               // 0089991C
    x.fxch(3);                                      // 0089991F
    x.fsubrp(4);                                    // 00899921
    x.fxch(3);                                      // 00899923
    q18 = x.fstp64();                               // 00899925
    x.fld(m->m31);                                   // 00899928
    x.fmulMem(m->m23);                               // 0089992B
    x.fld(m->m21);                                   // 0089992E
    x.fmulMem(m->m33);                               // 00899931
    x.fldst(1);                                     // 00899934
    x.fsubSt0(1);                                   // 00899936
    q20 = x.fstp64();                               // 00899938
    x.fld(m->m21);                                   // 0089993B
    x.fmulMem(m->m32);                               // 0089993E
    q40 = x.fst64();                                // 00899941
    x.fld(m->m31);                                   // 00899944
    x.fmulMem(m->m22);                               // 00899947
    q10 = x.fst64();                                // 0089994A
    x.fsubp(1);                                     // 0089994D
    q78 = x.fstp64();                               // 0089994F
    x.fld(m->m12);                                   // 00899952
    x.fmulMem(q20);                                 // 00899955
    x.fld(m->m11);                                   // 00899958
    x.fmulMem(q18);                                 // 0089995B
    x.faddp(1);                                     // 0089995E
    x.fld(m->m13);                                   // 00899960
    x.fmulMem(q78);                                 // 00899963
    x.faddp(1);                                     // 00899966
    x.fxch(1);                                      // 00899968
    x.fsubrp(2);                                    // 0089996A
    x.fxch(3);                                      // 0089996C
    x.fsubrp(4);                                    // 0089996E
    x.fxch(3);                                      // 00899970
    q38 = x.fst64();                                // 00899972
    x.fld(m->m31);                                   // 00899975
    x.fmulMem(m->m20);                               // 00899978
    x.fld(m->m21);                                   // 0089997B
    x.fmulMem(m->m30);                               // 0089997E
    x.fldst(1);                                     // 00899981
    x.fsubSt0(1);                                   // 00899983
    qE0 = x.fst64();                                // 00899985
    x.fld(m->m11);                                   // 0089998B
    x.fmulp(4);                                     // 0089998E
    x.fld(m->m10);                                   // 00899990
    x.fmulSt0(7);                                   // 00899993
    x.faddp(4);                                     // 00899995
    x.fmulMem(m->m13);                               // 00899997
    x.faddp(3);                                     // 0089999A
    x.fxch(2);                                      // 0089999C
    qC0 = x.fst64();                                // 0089999E
    x.fld(q10);                                     // 008999A4
    x.fsubrMem(q40);                                // 008999A7
    x.fld(q48);                                     // 008999AA
    x.fsubrMem(q30);                                // 008999AD
    q10 = x.fst64();                                // 008999B0
    x.fxch(4);                                      // 008999B3
    x.fsubrp(3);                                    // 008999B5
    x.fxch(2);                                      // 008999B7
    qE8 = x.fst64();                                // 008999B9
    x.fld(m->m11);                                   // 008999BF
    x.fmulp(4);                                     // 008999C2
    x.fld(m->m10);                                   // 008999C4
    x.fmulSt0(3);                                   // 008999C7
    x.faddp(4);                                     // 008999C9
    x.fmulMem(m->m12);                               // 008999CB
    x.faddp(3);                                     // 008999CE
    x.fxch(2);                                      // 008999D0
    qC8 = x.fst64();                                // 008999D2
    x.fld(m->m01);                                   // 008999D8
    x.fmulMem(q28);                                 // 008999DB
    x.fld(m->m00);                                   // 008999DE
    x.fmulSt0(6);                                   // 008999E0
    x.faddp(1);                                     // 008999E2
    x.fld(m->m02);                                   // 008999E4
    x.fmulp(4);                                     // 008999E7
    x.faddp(3);                                     // 008999E9
    x.fmulMem(m->m03);                               // 008999EB
    x.faddp(2);                                     // 008999EE
    x.fxch(1);                                      // 008999F0
    invDet = x.fstp32();                            // 008999F2
    x.fld(invDet);                                  // 008999F5
    x.fldst(0);                                     // 008999F8
    x.fldz();                                       // 008999FA
    x.fldst(0);                                     // 008999FC
    x.fucomp(2);                                    // 008999FE
    status = x.fnstsw();                            // 00899A00
    x.fstp(1);                                      // 00899A02

    // ---- determinant zero test (jnp 00899CD7) ---------------------------
    if (!test_parity(status, 0x44)) {
        // singular: pop the working stack and write the identity.
        x.fstp(1);                                      // 00899CD7
        x.fstp(2);                                      // 00899CDA
        x.fstp(2);                                      // 00899CDE
        x.fstp(2);                                      // 00899CE1
        x.fstp(0);                                      // 00899CE3
        x.fld1();                                       // 00899CE5
        m->m00 = x.fst32();                              // 00899CE7
        m->m11 = x.fst32();                              // 00899CE9
        m->m22 = x.fst32();                              // 00899CEC
        m->m33 = x.fstp32();                             // 00899CEF
        m->m01 = x.fst32();                              // 00899CF2
        m->m02 = x.fst32();                              // 00899CF5
        m->m03 = x.fst32();                              // 00899CF8
        m->m10 = x.fst32();                              // 00899CFB
        m->m12 = x.fst32();                              // 00899CFE
        m->m13 = x.fst32();                              // 00899D01
        m->m20 = x.fst32();                              // 00899D04
        m->m21 = x.fst32();                              // 00899D07
        m->m23 = x.fst32();                              // 00899D0A
        m->m30 = x.fst32();                              // 00899D0D
        m->m31 = x.fst32();                              // 00899D10
        m->m32 = x.fstp32();                             // 00899D13
        return m;
    }

    // ---- inverse path: 1/det, then the 16 entries -----------------------
    x.fstp(0);                                      // 00899A0D
    x.fld1();                                       // 00899A0F
    x.fdivrp(1);                                    // 00899A11
    invDet = x.fstp32();                            // 00899A13
    x.fld(invDet);                                  // 00899A16
    x.fldst(0);                                     // 00899A19
    x.fmulp(4);                                     // 00899A1B
    x.fxch(3);                                      // 00899A1D
    inv00 = x.fstp32();                             // 00899A1F
    x.fld(m->m02);                                   // 00899A25
    x.fmulp(4);                                     // 00899A28
    x.fld(m->m01);                                   // 00899A2A
    x.fmulp(2);                                     // 00899A2D
    x.fxch(3);                                      // 00899A2F
    x.faddp(1);                                     // 00899A31
    x.fld(m->m03);                                   // 00899A33
    x.fmulp(3);                                     // 00899A36
    x.faddp(2);                                     // 00899A38
    x.fldst(0);                                     // 00899A3A
    x.fmulp(2);                                     // 00899A3C
    x.fxch(1);                                      // 00899A3E
    inv01 = x.fstp32();                             // 00899A40
    x.fld(m->m33);                                   // 00899A46
    x.fmulMem(m->m12);                               // 00899A49
    x.fld(m->m13);                                   // 00899A4C
    x.fmulMem(m->m32);                               // 00899A4F
    x.fld(m->m13);                                   // 00899A52
    x.fmulMem(m->m31);                               // 00899A55
    x.fld(m->m33);                                   // 00899A58
    x.fmulMem(m->m11);                               // 00899A5B
    x.fld(m->m11);                                   // 00899A5E
    x.fmulMem(m->m32);                               // 00899A61
    q60 = x.fstp64();                               // 00899A64
    x.fld(m->m31);                                   // 00899A67
    x.fmulMem(m->m12);                               // 00899A6A
    q58 = x.fstp64();                               // 00899A6D
    x.fldst(1);                                     // 00899A70
    x.fsubSt0(1);                                   // 00899A72
    x.fmulMem(m->m02);                               // 00899A74
    x.fldst(4);                                     // 00899A77
    x.fsubSt0(4);                                   // 00899A79
    x.fmulMem(m->m01);                               // 00899A7B
    x.faddp(1);                                     // 00899A7E
    x.fld(q60);                                     // 00899A80
    x.fsubrMem(q58);                                // 00899A83
    x.fmulMem(m->m03);                               // 00899A86
    x.faddp(1);                                     // 00899A89
    x.fmulSt0(5);                                   // 00899A8B
    inv02 = x.fstp32();                             // 00899A8D
    x.fld(m->m13);                                   // 00899A93
    x.fmulMem(m->m22);                               // 00899A96
    qF0 = x.fst64();                                // 00899A99
    x.fld(m->m12);                                   // 00899A9F
    x.fmulMem(m->m23);                               // 00899AA2
    q08 = x.fstp64();                               // 00899AA5
    x.fld(m->m11);                                   // 00899AA8
    x.fmulMem(m->m23);                               // 00899AAB
    q70 = x.fstp64();                               // 00899AAE
    x.fld(m->m21);                                   // 00899AB1
    x.fmulMem(m->m13);                               // 00899AB4
    q50 = x.fstp64();                               // 00899AB7
    x.fld(m->m21);                                   // 00899ABA
    x.fmulMem(m->m12);                               // 00899ABD
    q48 = x.fstp64();                               // 00899AC0
    x.fld(m->m22);                                   // 00899AC3
    x.fmulMem(m->m11);                               // 00899AC6
    q30 = x.fstp64();                               // 00899AC9
    x.fld(q70);                                     // 00899ACC
    x.fsubrMem(q50);                                // 00899ACF
    x.fmulMem(m->m02);                               // 00899AD2
    x.fxch(1);                                      // 00899AD5
    x.fsubrMem(q08);                                // 00899AD7
    x.fmulMem(m->m01);                               // 00899ADA
    x.faddp(1);                                     // 00899ADD
    x.fld(q48);                                     // 00899ADF
    x.fsubrMem(q30);                                // 00899AE2
    x.fmulMem(m->m03);                               // 00899AE5
    x.faddp(1);                                     // 00899AE8
    x.fmulSt0(5);                                   // 00899AEA
    inv03 = x.fstp32();                             // 00899AEC
    x.fldst(4);                                     // 00899AF2
    x.fmulMem(q28);                                 // 00899AF4
    inv04 = x.fstp32();                             // 00899AF7
    x.fld(m->m02);                                   // 00899AFD
    x.fmulMem(q38);                                 // 00899B00
    x.fld(m->m00);                                   // 00899B03
    x.fmulMem(q18);                                 // 00899B05
    x.faddp(1);                                     // 00899B08
    x.fld(m->m03);                                   // 00899B0A
    x.fmulMem(q10);                                 // 00899B0D
    x.faddp(1);                                     // 00899B10
    x.fmulSt0(5);                                   // 00899B12
    inv05 = x.fstp32();                             // 00899B14
    x.fld(m->m33);                                   // 00899B1A
    x.fmulMem(m->m10);                               // 00899B1D
    x.fld(m->m13);                                   // 00899B20
    x.fmulMem(m->m30);                               // 00899B23
    q18 = x.fstp64();                               // 00899B26
    x.fld(m->m30);                                   // 00899B29
    x.fmulMem(m->m12);                               // 00899B2C
    q38 = x.fstp64();                               // 00899B2F
    x.fld(m->m32);                                   // 00899B32
    x.fmulMem(m->m10);                               // 00899B35
    x.fxch(4);                                      // 00899B38
    x.fsubrp(5);                                    // 00899B3A
    x.fld(m->m00);                                   // 00899B3C
    x.fmulp(5);                                     // 00899B3E
    x.fld(q18);                                     // 00899B40
    x.fsubrSt0(1);                                  // 00899B43
    x.fmulMem(m->m02);                               // 00899B45
    x.faddp(5);                                     // 00899B48
    x.fld(q38);                                     // 00899B4A
    x.fsubSt0(4);                                   // 00899B4D
    x.fmulMem(m->m03);                               // 00899B4F
    x.faddp(5);                                     // 00899B52
    x.fldst(5);                                     // 00899B54
    x.fmulp(5);                                     // 00899B56
    x.fxch(4);                                      // 00899B58
    inv06 = x.fstp32();                             // 00899B5A
    x.fld(m->m13);                                   // 00899B60
    x.fmulMem(m->m20);                               // 00899B63
    qD8 = x.fst64();                                // 00899B66
    x.fld(m->m23);                                   // 00899B6C
    x.fmulMem(m->m10);                               // 00899B6F
    q28 = x.fstp64();                               // 00899B72
    x.fld(m->m22);                                   // 00899B75
    x.fmulMem(m->m10);                               // 00899B78
    q10 = x.fstp64();                               // 00899B7B
    x.fld(m->m20);                                   // 00899B7E
    x.fmulMem(m->m12);                               // 00899B81
    q40 = x.fstp64();                               // 00899B84
    x.fld(q08);                                     // 00899B87
    x.fsubrMem(qF0);                                // 00899B8A
    x.fmulMem(m->m00);                               // 00899B90
    x.fxch(1);                                      // 00899B92
    x.fsubrMem(q28);                                // 00899B94
    x.fmulMem(m->m02);                               // 00899B97
    x.faddp(1);                                     // 00899B9A
    x.fld(q10);                                     // 00899B9C
    x.fsubrMem(q40);                                // 00899B9F
    x.fmulMem(m->m03);                               // 00899BA2
    x.faddp(1);                                     // 00899BA5
    x.fmulSt0(5);                                   // 00899BA7
    inv07 = x.fstp32();                             // 00899BA9
    x.fldst(4);                                     // 00899BAF
    x.fmulMem(qC0);                                 // 00899BB1
    inv08 = x.fstp32();                             // 00899BB7
    x.fld(m->m01);                                   // 00899BBD
    x.fmulMem(q68);                                 // 00899BC0
    x.fld(m->m00);                                   // 00899BC3
    x.fmulMem(q20);                                 // 00899BC5
    x.faddp(1);                                     // 00899BC8
    x.fld(m->m03);                                   // 00899BCA
    x.fmulMem(qE8);                                 // 00899BCD
    x.faddp(1);                                     // 00899BD3
    x.fmulSt0(5);                                   // 00899BD5
    inv09 = x.fstp32();                             // 00899BD7
    x.fld(m->m31);                                   // 00899BDD
    x.fmulMem(m->m10);                               // 00899BE0
    x.fld(m->m30);                                   // 00899BE3
    x.fmulMem(m->m11);                               // 00899BE6
    x.fxch(2);                                      // 00899BE9
    x.fsubrp(3);                                    // 00899BEB
    x.fld(m->m00);                                   // 00899BF2
    x.fmulp(3);                                     // 00899BFC
    x.fld(q18);                                     // 00899C00
    x.fsubrp(5);                                    // 00899C03
    x.fld(m->m01);                                   // 00899C05
    x.fmulp(5);                                     // 00899C08
    x.fxch(2);                                      // 00899C0A
    x.faddp(4);                                     // 00899C0C
    x.fldst(1);                                     // 00899C0E
    x.fsubSt0(1);                                   // 00899C10
    x.fmulMem(m->m03);                               // 00899C12
    x.faddp(4);                                     // 00899C15
    x.fldst(4);                                     // 00899C17
    x.fmulp(4);                                     // 00899C19
    x.fxch(3);                                      // 00899C1B
    inv10 = x.fstp32();                             // 00899C1D
    x.fld(m->m20);                                   // 00899C23
    x.fmulMem(m->m11);                               // 00899C26
    x.fld(m->m21);                                   // 00899C29
    x.fmulMem(m->m10);                               // 00899C2C
    q20 = x.fstp64();                               // 00899C2F
    x.fld(q50);                                     // 00899C32
    x.fsubrMem(q70);                                // 00899C35
    x.fmulMem(m->m00);                               // 00899C38
    x.fld(q28);                                     // 00899C3A
    x.fsubrMem(qD8);                                // 00899C3D
    x.fmulMem(m->m01);                               // 00899C43
    x.faddp(1);                                     // 00899C46
    x.fldst(1);                                     // 00899C48
    x.fsubrMem(q20);                                // 00899C4A
    x.fmulMem(m->m03);                               // 00899C4D
    x.faddp(1);                                     // 00899C50
    x.fmulSt0(5);                                   // 00899C52
    inv11 = x.fstp32();                             // 00899C54
    x.fldst(4);                                     // 00899C5A
    x.fmulMem(qC8);                                 // 00899C5C
    inv12 = x.fstp32();                             // 00899C62
    x.fld(m->m01);                                   // 00899C68
    x.fmulMem(qD0);                                 // 00899C6B
    x.fld(m->m00);                                   // 00899C71
    x.fmulMem(q78);                                 // 00899C73
    x.faddp(1);                                     // 00899C76
    x.fld(m->m02);                                   // 00899C78
    x.fmulMem(qE0);                                 // 00899C7B
    x.faddp(1);                                     // 00899C81
    x.fmulSt0(5);                                   // 00899C83
    inv13 = x.fstp32();                             // 00899C85
    x.fld(q58);                                     // 00899C8B
    x.fsubrMem(q60);                                // 00899C8E
    x.fmulMem(m->m00);                               // 00899C91
    x.fxch(3);                                      // 00899C93
    x.fsubrMem(q38);                                // 00899C95
    x.fmulMem(m->m01);                               // 00899C98
    x.faddp(3);                                     // 00899C9B
    x.fxch(3);                                      // 00899C9D
    x.fsubrp(1);                                    // 00899C9F
    x.fmulMem(m->m02);                               // 00899CA1
    x.faddp(1);                                     // 00899CA4
    x.fmulSt0(2);                                   // 00899CA6
    inv14 = x.fstp32();                             // 00899CA8
    x.fld(q30);                                     // 00899CAB
    x.fsubrMem(q48);                                // 00899CAE
    x.fmulMem(m->m00);                               // 00899CB1
    x.fld(q40);                                     // 00899CB3
    x.fsubrMem(q10);                                // 00899CB6
    x.fmulMem(m->m01);                               // 00899CB9
    x.faddp(1);                                     // 00899CBC
    x.fld(q20);                                     // 00899CBE
    x.fsubrp(2);                                    // 00899CC1
    x.fld(m->m02);                                   // 00899CC3
    x.fmulp(2);                                     // 00899CC6
    x.faddp(1);                                     // 00899CC8
    x.fmulp(1);                                     // 00899CCA
    inv15 = x.fstp32();                             // 00899CCC

    // 00899CCF: rep movsd - the 16 entries over the matrix.
    m->m00 = inv00; m->m01 = inv01; m->m02 = inv02; m->m03 = inv03;
    m->m10 = inv04; m->m11 = inv05; m->m12 = inv06; m->m13 = inv07;
    m->m20 = inv08; m->m21 = inv09; m->m22 = inv10; m->m23 = inv11;
    m->m30 = inv12; m->m31 = inv13; m->m32 = inv14; m->m33 = inv15;
    return m; // 00899CDC mov eax, edx
}
}
