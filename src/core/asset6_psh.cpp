// asset6_psh.cpp - cont-asset6 PSH shader setup functions (see
// include/mkdx/core/asset_cont6.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt; the x87 stack is transcribed the way the lift models it
// (_fp0.._fp5 assignments) and is not re-derived from the mnemonics.
#include "mkdx/core/asset_cont6.h"
#include "mkdx/core/pimpl_cont4.h"
namespace mkdx {
// 0x005ED320 - shader stream submit; ECX is the setup object, eight stack
// arguments.
void asset_psh_005ED030(void *a1, void *a2, void *a3, void *a4, u32 a5);   // 0x005ED030
void SubmitShaderStream(void *self, void *a1, void *a2, void *a3, void *a4,
                        void *a5, void *a6, void *a7, void *a8);   // 0x005ED320
void Sub5ED440(void *self, void *a1, void *a2, void *a3, void *a4, void *a5,
               void *a6, void *a7, void *a8);   // 0x005ED440
// The xorshift-style mix the lift applies to the four dwords at `state` when
// its +0x10 byte is set.
namespace {
void MixState(u32 *state)
{
    u32 v0 = state[0];
    u32 h = (v0 << 0xB) ^ v0;
    u32 v1 = state[1];
    state[0] = v1;
    u32 v2 = state[2];
    state[1] = v2;
    u32 v3 = state[3];
    u32 h2 = ((((v3 >> 0xB) ^ h) >> 8) ^ v3 ^ h);
    state[2] = v3;
    state[3] = h2;
}
} // namespace
// 0x00428F40 - builds a path string from a name and a suffix literal.
GuestString *Sub428F40(GuestString *out, GuestString *name, u32 suffix);   // 0x00428F40
// [cont-asset6: next function]
// 0x005EDA20 - PSH shader dispatcher (symbol map asset_setupsphere_psh).
// Object in EAX -> ESI, one stack argument (ret 4).
// @lift 005EDA20
// @this esi
// @class PshSetupOwner
// @branches 13
// @indirect 0
void AssetSetupSpherePsh(PshSetupOwner *self, void *arg8)
{
    u32 saved30 = self->field30;          // [ebp-8]
    u32 shaderSet = self->field6C;        // EBX
    if (shaderSet == 0)                   // 005EDA38
        return;

    // 005EDA43: selector = [[+0x28]+0x1AC] - 1, 0..3.
    u32 selector = *(u32 *)(uintptr_t)(self->field28 + 0x1AC) - 1;
    if (selector > 3)
        return;

    switch (selector) {
    case 0: {                            // 005EDA5A
        void *shader = ShaderVtableInit(
            (void *)0x009B43A4,
            (void *)(uintptr_t)((u32)(uintptr_t)g_massParticle + 0x2C),   // 0x00EC2B60
            (void *)0x009B45AC, (void *)0x009B458C, 1, 0);   // 0x008A9050
        PshVertexStreamSetup(
            arg8, (void *)(uintptr_t)saved30, self,
            shader, (void *)(uintptr_t)shaderSet, 0);   // 0x005EC960
        return;
    }
    case 1: {                            // 005EDA91
        void *shader = ShaderVtableInit(
            (void *)0x009B43A4,
            (void *)(uintptr_t)((u32)(uintptr_t)g_massParticle + 0x2C),
            (void *)0x009B463C, (void *)0x009B461C, 1, 0);   // 0x008A9050
        PshVertexStreamSetup(
            arg8, (void *)(uintptr_t)saved30, self,
            shader, (void *)(uintptr_t)shaderSet, 0);   // 0x005EC960
        return;
    }
    case 2: {                            // 005EDAC8
        void *shader = ShaderVtableInit(
            (void *)0x009B43A4,
            (void *)(uintptr_t)((u32)(uintptr_t)g_massParticle + 0x2C),
            (void *)0x009B46C8, (void *)0x009B46AC, 1, 0);   // 0x008A9050
        PshVertexStreamSetup(
            arg8, (void *)(uintptr_t)saved30, self,
            shader, (void *)(uintptr_t)shaderSet, 0);   // 0x005EC960
        return;
    }
    default:                             // case 3: 005EDAFF
        break;
    }

    // ---- 005EDAFF: matrix path ---------------------------------------------
    {
        u8 *edi = (u8 *)(uintptr_t)0;    // filled below from the setup object
        // The 0x10-byte object the x87/hash code works on: the setup object's
        // +0x17C view (L_005EDC37 passes ESI+0x17C to 0x005ED030).
        edi = (u8 *)(uintptr_t)(shaderSet);

        u32 f60 = self->field60;
        u32 f64 = self->field64;
        u32 f68 = self->field68;
        if (f60 == 0 || f64 == 0 || f68 == 0) {
            // 005EDC37: fall back to the plain PSH submit.
            asset_psh_005ED030((void *)(uintptr_t)arg8, (void *)(uintptr_t)edi,
                               (void *)(uintptr_t)f64,
                               (void *)(uintptr_t)((u32)(uintptr_t)self + 0x17C),
                               0);   // 0x005ED030
            return;
        }

        float vector[4] = {0.0f, 0.0f, 0.0f, 1.0f};   // [ebp-0x20..-0x14]

        // 005EDB36: hash mix over the object's four dwords.
        if (edi[0x10] != 0) {
            u32 v0 = *(u32 *)(uintptr_t)edi;
            u32 v2 = *(u32 *)(uintptr_t)(edi + 8);
            u32 h = (v0 << 0xB) ^ v0;
            u32 v1 = *(u32 *)(uintptr_t)(edi + 4);
            *(u32 *)(uintptr_t)(edi + 4) = v2;
            *(u32 *)(uintptr_t)edi = v1;
            u32 v3 = *(u32 *)(uintptr_t)(edi + 0x0C);
            u32 h2 = ((((v3 >> 0xB) ^ h) >> 8) ^ v3 ^ h);
            *(u32 *)(uintptr_t)(edi + 8) = v3;
            *(u32 *)(uintptr_t)(edi + 0x0C) = h2;
        }

        // 005EDB61: scale the signed dword at +0x0C by three constants.
        s32 value = *(s32 *)(uintptr_t)(edi + 0x0C);
        double fp = (double)value;
        if (value < 0)                               // fadd [0xA17688]
            fp += g_uintToFloatBias;
        fp = fp * *(double *)(uintptr_t)0x00A17A78
                * *(double *)(uintptr_t)0x00A183E8
                + *(double *)(uintptr_t)0x00A178C0;
        float scaled = (float)fp;                     // [ebp-0x10]

        // 005EDB9F: second hash mix over the updated dword.
        if (edi[0x10] != 0) {
            u32 v0 = *(u32 *)(uintptr_t)edi;
            u32 h = (v0 << 0xB) ^ v0;
            u32 v1 = *(u32 *)(uintptr_t)(edi + 4);
            *(u32 *)(uintptr_t)edi = v1;
            u32 v2 = *(u32 *)(uintptr_t)(edi + 8);
            *(u32 *)(uintptr_t)(edi + 4) = v2;
            u32 v3 = *(u32 *)(uintptr_t)(edi + 0x0C);
            u32 h2 = ((((v3 >> 0xB) ^ h) >> 8) ^ v3 ^ h);
            *(u32 *)(uintptr_t)(edi + 8) = v3;
            *(u32 *)(uintptr_t)(edi + 0x0C) = h2;
        }

        // 005EDBC9: signed value again, converted to x87.
        u32 again = *(u32 *)(uintptr_t)(edi + 0x0C);
        double fpB = (double)(s32)again;
        if ((s32)again < 0)
            fpB += g_uintToFloatBias;

        // 005EDBDB..005EDC09: the remaining x87 chain multiplies the stack
        // values and stores four floats at [ebp-0x30..-0x24]. Only two are
        // established by the lift: matrix[0] is the summed product and
        // matrix[1] is the scaled value above; matrix[2]/matrix[3] come from
        // st[4], whose value at entry is not established.
        float st4 = 0.0f;                             // NOTE: not established
        float matrix[4] = { (float)fpB, scaled, st4, st4 };

        ShaderVtableInit((void *)0x009B43A4,
                         (void *)(uintptr_t)((u32)(uintptr_t)g_massParticle + 0x2C),
                         (void *)0x009B4574, (void *)0x009B455C, 1, 0);   // 0x008A9050
        SubmitShaderStream(self, arg8, (void *)(uintptr_t)shaderSet,
                            matrix, vector, nullptr, nullptr, nullptr,
                            nullptr);   // 0x005ED320
    }
}
// 0x005EC5F0 - velocity PSH setup (symbol map asset_setupvelocity_psh). One
// stack argument ([ebp+8], ret 4), the 0x14-byte state block in ESI and the
// PSH owner in EDI. It mixes the state block, converts its signed +0x0C dword
// through the [0xA17688] bias and three constants, then runs two shader setup
// chains (ShaderVtableInit 0x008A9050 + 0x005ED440 / 0x005ED320 submits).
// @lift 005EC5F0
// @this edi
// @class PshSetupOwner
// @branches 8
// @indirect 0
void AssetSetupVelocityPsh(void *arg8, u8 *state, PshSetupOwner *self)
{
    u32 saved30 = self->field30;          // [ebp-8]
    float vector[4] = {0.0f, 0.0f, 0.0f, 1.0f};   // [ebp-0x24..-0x18]

    // 005EC5F8: first mix.
    if (state[0x10] != 0)
        MixState((u32 *)state);

    // 005EC63F: scale the signed +0x0C dword.
    s32 value = *(s32 *)(state + 0x0C);
    double fp = (double)value;
    if (value < 0)
        fp += g_uintToFloatBias;          // fadd [0xA17688]
    fp = fp * *(double *)(uintptr_t)0x00A17A78
            * *(double *)(uintptr_t)0x00A183E8
            + *(double *)(uintptr_t)0x00A178C0;
    float scaled = (float)fp;             // fstp [ebp-0xC]

    // 005EC675: second mix.
    if (state[0x10] != 0)
        MixState((u32 *)state);

    // 005EC69D: chain A - fild of +0x0C (with the bias), two multiplies by the
    // doubles, one add, then the stacked products.
    s32 valueB = *(s32 *)(state + 0x0C);
    double fpB = (double)valueB;
    if (valueB < 0)
        fpB += g_uintToFloatBias;
    double product = fpB
                     * *(double *)(uintptr_t)0x00A17A78
                     * *(double *)(uintptr_t)0x00A183E8
                     + *(double *)(uintptr_t)0x00A178C0;
    float outA[4];
    outA[0] = (float)product;             // fstp [ebp-0x34]
    outA[1] = scaled;                     // fld [ebp-0xC]; fstp [ebp-0x30]
    float st4 = 0.0f;                     // NOTE: st[4] not established
    outA[2] = st4;                       // fst [ebp-0x2C]
    outA[3] = st4;                       // fstp [ebp-0x28]

    ShaderVtableInit((void *)0x009B43A4,
                     (void *)(uintptr_t)((u32)(uintptr_t)g_massParticle + 0x2C),
                     (void *)0x009B453C, (void *)0x009B451C, 1, 0);   // 0x008A9050
    Sub5ED440(self, (void *)(uintptr_t)arg8, (void *)(uintptr_t)saved30,
                 (void *)(uintptr_t)(*(u32 *)(uintptr_t)((u8 *)self + 0x48 + self->field84 * 4)),
                 (void *)(uintptr_t)outA, (void *)(uintptr_t)vector,
                 0, 0, 0);            // 0x005ED440

    // 005EC70E: third mix (on the +0x0C value kept in ECX).
    if (state[0x10] != 0)
        MixState((u32 *)state);

    // 005EC73F: the scale is recomputed and stored at [ebp-0xC] again.
    s32 valueC = *(s32 *)(state + 0x0C);
    double fpC = (double)valueC;
    if (valueC < 0)
        fpC += g_uintToFloatBias;
    scaled = (float)(fpC * *(double *)(uintptr_t)0x00A17A78
                       * *(double *)(uintptr_t)0x00A183E8
                       + *(double *)(uintptr_t)0x00A178C0);

    // 005EC754: fourth mix.
    if (state[0x10] != 0)
        MixState((u32 *)state);

    // 005EC79F: chain B.
    s32 valueD = *(s32 *)(state + 0x0C);
    double fpD = (double)valueD;
    if (valueD < 0)
        fpD += g_uintToFloatBias;
    double productB = fpD
                      * *(double *)(uintptr_t)0x00A17A78
                      * *(double *)(uintptr_t)0x00A183E8
                      + *(double *)(uintptr_t)0x00A178C0;
    float outB[4];
    outB[0] = (float)productB;            // fstp [ebp-0x34]
    outB[1] = scaled;                     // fld [ebp-0xC]; fstp [ebp-0x30]
    outB[2] = 0.0f;                       // fldz; fst [ebp-0x2C]
    outB[3] = 0.0f;                       // fstp [ebp-0x28]

    ShaderVtableInit((void *)0x009B43A4,
                     (void *)(uintptr_t)((u32)(uintptr_t)g_massParticle + 0x2C),
                     (void *)0x009B4574, (void *)0x009B455C, 1, 0);   // 0x008A9050
    SubmitShaderStream(self, (void *)(uintptr_t)arg8, (void *)(uintptr_t)saved30,
                       (void *)(uintptr_t)(*(u32 *)(uintptr_t)((u8 *)self + 0x40 + self->field84 * 4)),
                       (void *)(uintptr_t)outB, (void *)(uintptr_t)vector,
                       nullptr, nullptr, nullptr);   // 0x005ED320
}
// 0x005ECDA0 - velocity/shader bind (symbol map asset_setupvelocity_psh, the
// second one). Four stack arguments (ret 0x10), the 0x14-byte state block in
// ESI and the PSH owner in EDI. Same three-stage shape as 005EC5F0, but the
// shader descriptor choice depends on [owner+0x28]+0x85 and the final submit
// uses the +0x40 table.
// @lift 005ECDA0
// @this edi
// @class PshSetupOwner
// @branches 9
// @indirect 0
void AssetSetupVelocityShader(void *arg8, void *argC, void *arg10,
                              void *arg14, u8 *state, PshSetupOwner *self)
{
    u32 saved30 = self->field30;          // [ebp-8]
    float vector[4] = {0.0f, 0.0f, 0.0f, 1.0f};   // [ebp-0x1C..-0x10]

    // 005ECDA8: first mix.
    if (state[0x10] != 0)
        MixState((u32 *)state);

    // 005ECDEF: scale the signed +0x0C dword.
    s32 value = *(s32 *)(state + 0x0C);
    double fp = (double)value;
    if (value < 0)
        fp += g_uintToFloatBias;
    fp = fp * *(double *)(uintptr_t)0x00A17A78
            * *(double *)(uintptr_t)0x00A183E8
            + *(double *)(uintptr_t)0x00A178C0;
    float scaled = (float)fp;             // fstp [ebp-4]

    // 005ECE21: second mix.
    if (state[0x10] != 0)
        MixState((u32 *)state);

    // 005ECE4D: chain A.
    s32 valueB = *(s32 *)(state + 0x0C);
    double fpB = (double)valueB;
    if (valueB < 0)
        fpB += g_uintToFloatBias;
    double product = fpB
                     * *(double *)(uintptr_t)0x00A17A78
                     * *(double *)(uintptr_t)0x00A183E8
                     + *(double *)(uintptr_t)0x00A178C0;
    float outA[4];
    outA[0] = (float)product;             // fstp [ebp-0x2C]
    outA[1] = scaled;                     // fld [ebp-4]; fstp [ebp-0x28]
    float st4 = 0.0f;                     // NOTE: st[4] not established
    outA[2] = st4;                       // fst [ebp-0x24]
    outA[3] = st4;                       // fstp [ebp-0x20]

    if (*(u8 *)(uintptr_t)(self->field28 + 0x85) != 0) {
        ShaderVtableInit((void *)0x009B43A4,
                         (void *)(uintptr_t)((u32)(uintptr_t)g_massParticle + 0x2C),
                         (void *)(uintptr_t)arg10, (void *)(uintptr_t)arg14,
                         1, 0);      // 0x008A9050
    } else {
        ShaderVtableInit((void *)0x009B43A4,
                         (void *)(uintptr_t)((u32)(uintptr_t)g_massParticle + 0x2C),
                         (void *)0x009B453C, (void *)0x009B451C,
                         1, 0);      // 0x008A9050
    }
    Sub5ED440(self, (void *)(uintptr_t)arg8, (void *)(uintptr_t)saved30,
               (void *)(uintptr_t)(*(u32 *)(uintptr_t)((u8 *)self + 0x48 + self->field84 * 4)),
               (void *)(uintptr_t)outA, (void *)(uintptr_t)vector,
               (void *)(uintptr_t)argC, 0, 0);   // 0x005ED440

    // 005ECEDC: third mix.
    if (state[0x10] != 0)
        MixState((u32 *)state);

    // 005ECF0D: scale again (stored at [ebp+0x14]).
    s32 valueC = *(s32 *)(state + 0x0C);
    double fpC = (double)valueC;
    if (valueC < 0)
        fpC += g_uintToFloatBias;
    scaled = (float)(fpC * *(double *)(uintptr_t)0x00A17A78
                       * *(double *)(uintptr_t)0x00A183E8
                       + *(double *)(uintptr_t)0x00A178C0);

    // 005ECF22: fourth mix.
    if (state[0x10] != 0)
        MixState((u32 *)state);

    // 005ECF6D: chain B.
    s32 valueD = *(s32 *)(state + 0x0C);
    double fpD = (double)valueD;
    if (valueD < 0)
        fpD += g_uintToFloatBias;
    double productB = fpD
                      * *(double *)(uintptr_t)0x00A17A78
                      * *(double *)(uintptr_t)0x00A183E8
                      + *(double *)(uintptr_t)0x00A178C0;
    float outB[4];
    outB[0] = (float)productB;            // fstp [ebp-0x2C]
    outB[1] = scaled;                     // fld [ebp+0x14]; fstp [ebp-0x28]
    outB[2] = 0.0f;                       // fldz; fst [ebp-0x24]
    outB[3] = 0.0f;                       // fstp [ebp-0x20]

    ShaderVtableInit((void *)0x009B43A4,
                     (void *)(uintptr_t)((u32)(uintptr_t)g_massParticle + 0x2C),
                     (void *)0x009B4748, (void *)0x009B472C, 1, 0);   // 0x008A9050
    SubmitShaderStream(self, (void *)(uintptr_t)arg8, (void *)(uintptr_t)saved30,
                       (void *)(uintptr_t)(*(u32 *)(uintptr_t)((u8 *)self + 0x40 + self->field84 * 4)),
                       (void *)(uintptr_t)outB, (void *)(uintptr_t)vector,
                       (void *)(uintptr_t)argC, nullptr, nullptr);   // 0x005ED320
}
// 0x005ED030 - PSH bind (symbol map asset_psh). Five stack arguments
// (ret 0x14), register arguments in ECX / EDX / ESI (owner) / EDI. It mixes
// the 0x14-byte state block, derives a scaled value, builds the shader name
// from two literals selected by [owner+0x28]+0x85, initialises the shader and
// submits two stream records.
// @lift 005ED030
// @this esi
// @class PshSetupOwner
// @branches 12
// @indirect 3
void AssetPsh(void *arg8, u8 *state, void *arg10, void *arg14, u8 arg18,
              PshSetupOwner *self, u32 edxArg, u32 ecxArg)
{
    u32 saved30 = self->field30;          // [ebp-0x80]
    u32 savedEcx = ecxArg;                // [ebp-0x74]
    u32 savedEdx = edxArg;                // [ebp-0x84]
    u32 saved10 = (u32)(uintptr_t)arg10;  // [ebp-0x88]
    u32 saved14 = (u32)(uintptr_t)arg14;  // [ebp-0x78]
    u32 particles = (u32)(uintptr_t)g_massParticle;   // [ebp-0x70]

    float vector[4] = {0.0f, 0.0f, 0.0f, 1.0f};   // [ebp-0x1C..-0x10]
    (void)vector;                        // dead local in the guest (never read)

    // 005ED084: first mix of the state block.
    if (state[0x10] != 0)
        MixState((u32 *)state);

    // 005ED0BF: scale the signed +0x0C dword.
    s32 value = *(s32 *)(state + 0x0C);
    double fp = (double)value;
    if (value < 0)
        fp += g_uintToFloatBias;
    fp = fp * *(double *)(uintptr_t)0x00A17A78
            * *(double *)(uintptr_t)0x00A183E8
            + *(double *)(uintptr_t)0x00A178C0;
    float scaled = (float)fp;             // [ebp-0x7C]

    if (state[0x10] != 0)
        MixState((u32 *)state);

    // 005ED123: chain A - the scaled value and the stacked products.
    s32 valueB = *(s32 *)(state + 0x0C);
    double fpB = (double)valueB;
    if (valueB < 0)
        fpB += g_uintToFloatBias;
    double product = fpB
                     * *(double *)(uintptr_t)0x00A17A78
                     * *(double *)(uintptr_t)0x00A183E8
                     + *(double *)(uintptr_t)0x00A178C0;
    float outA[4];
    outA[0] = (float)product;             // fstp [ebp-0x98]
    outA[1] = scaled;                     // fld [ebp-0x7C]; fstp [ebp-0x94]
    outA[2] = 0.0f;                       // fldz; fst [ebp-0x90]
    outA[3] = 0.0f;                       // fstp [ebp-0x8C]

    // 005ED154: optional shader-name resolution.
    if (arg18 != 0) {
        u32 owner28 = self->field28;      // +0x28
        u32 nameLiteral = 0x009B4764;
        if (*(u8 *)(uintptr_t)(owner28 + 0x85) == 0)
            nameLiteral = 0x009B4784;

        // 005ED174: build the name string (strlen loop, then assign).
        u32 length = 0;
        while (*(u8 *)(uintptr_t)(nameLiteral + length) != 0)   // 005ED184
            length++;
        GuestString name;
        name.capacity = 0xF;             // [ebp-0x1C]
        name.size = 0;                   // [ebp-0x20]
        name.data.sso[0] = 0;             // [ebp-0x30]
        StringAssign(&name, (const char *)(uintptr_t)nameLiteral, length);   // 0x00404BA0

        GuestString pathA;               // [ebp-0x4C]
        Sub428F40(&pathA, &name, 0x009B442C);   // 0x00428F40
        GuestString pathB;               // [ebp-0x68]
        Sub428F40(&pathB, &name, 0x009B4434);   // 0x00428F40

        // 005ED1D6: use the data pointers (heap when capacity >= 0x10).
        const char *textA = (pathA.capacity >= 0x10) ? pathA.data.heap : pathA.data.sso;
        const char *textB = (pathB.capacity >= 0x10) ? pathB.data.heap : pathB.data.sso;
        ShaderVtableInit((void *)0x009B43A4,
                         (void *)(uintptr_t)(particles + 0x2C),
                         (void *)textA, (void *)textB, 1, 0);   // 0x008A9050

        // 005ED1F6: release pathB, then pathA.
        if (pathB.capacity >= 0x10) {
            g_liveBlockCount--;          // 0x00EAF02C
            g_free(pathB.data.heap);     // 0x00943480
        }
        pathB.capacity = 0xF;
        pathB.size = 0;
        pathB.data.sso[0] = 0;
        if (pathA.capacity >= 0x10) {
            g_liveBlockCount--;
            g_free(pathA.data.heap);
        }
        pathA.capacity = 0xF;
        pathA.size = 0;
        pathA.data.sso[0] = 0;
    }

    // 005ED23A: first submit (0x005ED440).
    Sub5ED440(self, (void *)(uintptr_t)saved10, (void *)(uintptr_t)saved14,
              0, (void *)(uintptr_t)outA, (void *)(uintptr_t)(savedEdx + 0x30),
              (void *)(uintptr_t)savedEcx, 0, 0);   // 0x005ED440

    // 005ED2A7: shader init and the final submit.
    ShaderVtableInit((void *)0x009B43A4,
                     (void *)(uintptr_t)(particles + 0x2C),
                     (void *)0x009B47A0, (void *)0x009B47BC, 1, 0);   // 0x008A9050
    SubmitShaderStream(self, (void *)(uintptr_t)saved10, (void *)(uintptr_t)arg14,
                       (void *)(uintptr_t)(*(u32 *)(uintptr_t)((u8 *)self + 0x40 + self->field84 * 4)),
                       (void *)(uintptr_t)(saved30 + 0x10), (void *)(uintptr_t)outA,
                       (void *)(uintptr_t)savedEdx, (void *)(uintptr_t)outA,
                       (void *)(uintptr_t)arg8);   // 0x005ED320
}
}
