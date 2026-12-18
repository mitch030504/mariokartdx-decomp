// B12-render continuation 14: the scene/demo root constructor 0x00406330.
//
// Builds the 0x5FB4-byte no-RTTI frame root at [0x00EAD0B0]
// (docs/plans/re/classes-managers.md section 4.2): the 8 x 0x68 record array at
// +0x0C, the 16-float camera block at +0x354, 32 embedded xelib::clTexture
// members (25 singles + 7 arrays, 0x144 B each, element ctor 0x00836AD0 /
// dtor 0x00836B40), the effect objects at +0x4468..+0x4498, and the two
// matrices at +0x354 / +0x394.  `this` arrives on the stack ([ebp+8], kept in
// EBX) and is returned in EAX (ret 4).
//
// Every x87 instruction of the PE body is transcribed through X87Stack
// (X87Stack.h), keyed by the PE opcode byte (tools/draft_00406330.txt is the
// authority for operand forms).  The lift's flat _fpN model renumbers after
// every pop, so its operand indices are not read.  PE corrections over the
// lift: the whole +0x354/+0x394 matrix build (0x406883-0x4069EF) is one
// persistent x87 value written by repeated `fst` (the lift repeats `_fp0`
// without stack depth); `fxch st(1)` at 0x40693D and `fxch st(2)` at
// 0x406947/0x40696C are present in the PE and absent from the lift model; the
// first 16-dword copy at 0x40694C happens before the 0x40694E-0x40698B stores.
#include <cstring>
#include <new>
#include "mkdx/render/SceneRoot.h"
#include "mkdx/render/X87Stack.h"
namespace render {
// 0x00405EF0 / 0x00625D90: element ctor/dtor of the 8 x 0x68 array at +0x0C.
void SpriteBlock68_ctor(void* self);
void SpriteBlock68_dtor(void* self);
// 0x00836AD0 / 0x00836B40: xelib::clTexture element ctor/dtor.
void clTexture_ctor(void* self);
void clTexture_dtor(void* self);
// Guest globals named by this function.
float g_float_98BCBC;     // 0x0098BCBC
float g_float_A17D5C;     // 0x00A17D5C
float g_float_A8CFE4;     // 0x00A8CFE4
// Sub-object entry points whose guest convention is not the MSVC default.
void clEffectProjectionShadow__helper_00406070(ProjectionShadowHelper* self); // 0x00406070, this in EAX
void clTextureBoard_base_ctor_00838B20(void* self);         // 0x00838B20
uint32_t clTextureHolder(void* self);                        // 0x00887940, this in EDX
void* OperatorNew(uint32_t size);                            // 0x00830CA0
extern uint32_t g_allocCount;     // 0x00EAF02C
extern void (*g_freeProc)(void*); // 0x00943480
// @lift 00406330
// @this ebx
// @class SceneRoot
// @extra 0x0, 0xC, 0x354, 0x3D8, 0x51C, 0x660, 0x7A4, 0x8E8, 0xA2C, 0xB70, 0xCB4, 0xF3C, 0x11C4, 0x1308, 0x144C, 0x1590, 0x16D4, 0x3F54, 0x4510, 0x4654, 0x4798, 0x48DC, 0x4A20, 0x4B64, 0x4CA8, 0x4DEC, 0x4F30, 0x5074, 0x51B8, 0x52FC, 0x5440, 0x56C8, 0x5950, 0x5A94, 0x5BD8, 0x5E74
//      (@extra: every one of these is reached only through lea or a sub-object
//      entry point, so the lift never rd/wr's it through ebx directly)
// @branches 16
// @indirect 0
// @cc custom: `this` is the only stack argument ([ebp+8], also kept in EBX);
//      returns EAX = this; ret 4
//
// Name: the object has no RTTI name; docs/plans/re/classes-managers.md calls it
// the scene/demo root and the type-corpus entry is mkdx_no_rtti_scene_root.
SceneRoot* ConstructSceneRoot(SceneRoot* self)
{
    X87Stack x;
    SceneRoot* root = self;              // EBX

    // 0x40635E-0x406373: 8 x 0x68 records at +0x0C.
    ConstructArray(&root->array_8x68, 0x68, 8,
                   SpriteBlock68_ctor, SpriteBlock68_dtor);

    // 0x406378: the 16-float camera block at +0x354 (EDI = this+0x354).
    x.fldz();                            // 0x406383
    root->vec_354[15] = x.fst32();        // 0x406385
    root->vec_354[14] = x.fst32();        // 0x40638E
    root->vec_354[13] = x.fst32();        // 0x406391
    root->vec_354[12] = x.fst32();        // 0x406394
    root->vec_354[11] = x.fst32();        // 0x406397
    root->vec_354[10] = x.fst32();        // 0x40639A
    root->vec_354[9] = x.fst32();         // 0x40639D
    root->vec_354[8] = x.fst32();         // 0x4063A0
    root->vec_354[7] = x.fst32();         // 0x4063A3
    root->vec_354[6] = x.fst32();         // 0x4063A6
    root->vec_354[5] = x.fst32();         // 0x4063A9
    root->vec_354[4] = x.fst32();         // 0x4063AC
    root->vec_354[3] = x.fst32();         // 0x4063AF
    root->vec_354[2] = x.fst32();         // 0x4063B2
    root->vec_354[1] = x.fst32();         // 0x4063B5
    root->vec_354[0] = x.fst32();         // 0x4063B8
    root->field_3D0 = x.fst32();          // 0x4063BA
    root->field_3CC = x.fst32();          // 0x4063C0
    root->field_3C8 = x.fst32();          // 0x4063C6
    root->field_3C4 = x.fst32();          // 0x4063CC
    root->field_3C0 = x.fst32();          // 0x4063D2
    root->field_3BC = x.fst32();          // 0x4063D8
    root->field_3B8 = x.fst32();          // 0x4063DE
    root->field_3B4 = x.fst32();          // 0x4063E4
    root->field_3B0 = x.fst32();          // 0x4063EA
    root->field_3AC = x.fst32();          // 0x4063F0
    root->field_3A8 = x.fst32();          // 0x4063F6
    root->field_3A4 = x.fst32();          // 0x4063FC
    root->field_3A0 = x.fst32();          // 0x406402
    root->field_39C = x.fst32();          // 0x406408
    root->field_398 = x.fst32();          // 0x40640E
    root->field_394 = x.fstp32();         // 0x406414

    // 0x40641A-0x40645C: seven single embedded clTexture slots.
    new (&root->subobj_3D8) clTexture{};  // 0x40641A
    new (&root->subobj_51C) clTexture{};  // 0x406425
    new (&root->subobj_660) clTexture{};  // 0x406430
    new (&root->subobj_7A4) clTexture{};  // 0x40643B
    new (&root->subobj_8E8) clTexture{};  // 0x406446
    new (&root->subobj_A2C) clTexture{};  // 0x406451
    new (&root->subobj_B70) clTexture{};  // 0x40645C

    // 0x40647D: clTexture[2] at +0xCB4; 0x40649E: clTexture[2] at +0xF3C.
    ConstructArray(&root->arr_CB4_2x144, 0x144, 2, clTexture_ctor, clTexture_dtor);
    ConstructArray(&root->arr_F3C_2x144, 0x144, 2, clTexture_ctor, clTexture_dtor);

    // 0x4064A9-0x4064CA: four more single slots.
    new (&root->subobj_11C4) clTexture{}; // 0x4064A9
    new (&root->subobj_1308) clTexture{}; // 0x4064B4
    new (&root->subobj_144C) clTexture{}; // 0x4064BF
    new (&root->subobj_1590) clTexture{}; // 0x4064CA

    // 0x4064EB: clTexture[0x20] at +0x16D4; 0x40650C: clTexture[4] at +0x3F54.
    ConstructArray(&root->arr_16D4_32x144, 0x144, 0x20, clTexture_ctor, clTexture_dtor);
    ConstructArray(&root->arr_3F54_4x144, 0x144, 4, clTexture_ctor, clTexture_dtor);

    // 0x406517: one slot at +0x4510, then singles at +0x4654..+0x52FC.
    new (&root->subobj_4510) clTexture{}; // 0x406517
    new (&root->subobj_4654) clTexture{}; // 0x406522
    new (&root->subobj_4798) clTexture{}; // 0x40652D
    new (&root->subobj_48DC) clTexture{}; // 0x406538
    new (&root->subobj_4A20) clTexture{}; // 0x406543
    new (&root->subobj_4B64) clTexture{}; // 0x40654E
    new (&root->subobj_4CA8) clTexture{}; // 0x406559
    new (&root->subobj_4DEC) clTexture{}; // 0x406564
    new (&root->subobj_4F30) clTexture{}; // 0x40656F
    new (&root->subobj_5074) clTexture{}; // 0x40657A
    new (&root->subobj_51B8) clTexture{}; // 0x406585
    new (&root->subobj_52FC) clTexture{}; // 0x406590
    ConstructArray(&root->arr_5440_2x144, 0x144, 2, clTexture_ctor, clTexture_dtor);
    ConstructArray(&root->arr_56C8_2x144, 0x144, 2, clTexture_ctor, clTexture_dtor);
    new (&root->subobj_5950) clTexture{}; // 0x4065DD
    new (&root->subobj_5A94) clTexture{}; // 0x4065E8
    ConstructArray(&root->arr_5BD8_2x144, 0x144, 2, clTexture_ctor, clTexture_dtor);

    // 0x40660E: three floats at +0x5E64..+0x5E6C cleared through the stack.
    x.fldz();                            // 0x40660E
    root->field_5E6C = x.fst32();         // 0x406610
    root->field_5E68 = x.fst32();         // 0x40661C
    root->field_5E64 = x.fstp32();        // 0x406622
    clEffectProjectionShadow__helper_00406070(&root->subobj_5E74); // 0x406628, EAX

    // 0x40662D: the seven floats at +0x5F94..+0x5FAC.
    x.fldz();                            // 0x40662D
    root->field_5F9C = x.fst32();         // 0x40662F
    root->field_5F98 = x.fst32();         // 0x406635
    root->field_5F94 = x.fst32();         // 0x40663B
    root->field_5FA4 = x.fst32();         // 0x406641
    root->field_5FA0 = x.fst32();         // 0x406647
    root->field_5FAC = x.fst32();         // 0x40664D
    root->field_5FA8 = x.fstp32();        // 0x406653

    root->field_44A6 = 0;                 // 0x406659
    root->field_44A8 = 0;                 // 0x406660

    // 0x406667-0x40668B: lazily create the shared texture holder.
    if (g_textureHolder == 0) {
        void* holder = OperatorNew(0x1C0); // 0x406674
        g_textureHolder = holder ? clTextureHolder(holder) : 0;
    }

    // 0x406690: effect object (0x1120C, vtable 0x99E37C) at +0x4468.
    {
        uint8_t* obj = static_cast<uint8_t*>(OperatorNew(0x1120C)); // 0x406695
        root->field_4468 =
            obj ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(
                      clEffectDeferredRendering__vtable_init_00419740(obj))) : 0;
    }
    // 0x4066B2: effect object (0x10678, vtable 0x99E61C) at +0x446C.
    {
        uint8_t* obj = static_cast<uint8_t*>(OperatorNew(0x10678)); // 0x4066BD
        root->field_446C =
            obj ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(
                      clEffectForwardRendering__vtable_init_0041E2F0(obj))) : 0;
    }
    // 0x4066D4: effect object (0x10638, vtable 0x99ECD4) at +0x4470.
    uint32_t obj10638;
    {
        uint8_t* obj = static_cast<uint8_t*>(OperatorNew(0x10638)); // 0x4066DF
        if (obj) {
            clTextureBoard_base_ctor_00838B20(obj); // 0x4066ED
            *reinterpret_cast<void**>(obj) = reinterpret_cast<void*>(0x0099ECD4);
            *reinterpret_cast<uint32_t*>(obj + 0x10620) = 0; // 0x4066F8
            *reinterpret_cast<uint32_t*>(obj + 0x10624) = 0; // 0x4066FE
            *reinterpret_cast<uint32_t*>(obj + 0x10628) = 0; // 0x406704
            *reinterpret_cast<uint32_t*>(obj + 0x1062C) = 0; // 0x40670A
            *reinterpret_cast<uint32_t*>(obj + 0x10630) = 0; // 0x406710
            *reinterpret_cast<uint32_t*>(obj + 0x10634) = 0; // 0x406716
        }
        obj10638 = reinterpret_cast<uint32_t>(obj);
        root->field_4470 = obj10638;     // 0x406725
    }
    // 0x406720: effect object (0x10660, vtable 0x99E40C) at +0x4474.
    {
        uint8_t* obj = static_cast<uint8_t*>(OperatorNew(0x10660)); // 0x40672B
        root->field_4474 =
            obj ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(
                      clEffectDepthBufferShadow__vtable_init_0041DA00(obj))) : 0;
    }
    // 0x406742: effect object (0x1077C, vtable 0x99D8F4) at +0x4478.
    {
        uint8_t* obj = static_cast<uint8_t*>(OperatorNew(0x1077C)); // 0x40674D
        root->field_4478 =
            obj ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(
                      clEffectCascadeDepthBufferShadow__vtable_init_00418B60(obj))) : 0;
    }
    // 0x40676A: effect object (0x10818, vtable 0x99D8A4) at +0x447C.
    {
        uint8_t* obj = static_cast<uint8_t*>(OperatorNew(0x10818)); // 0x406775
        root->field_447C =
            obj ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(
                      clEffectAlphaRendering__vtable_init_004155B0(obj))) : 0;
    }
    // 0x40678C: effect object (0x106A8, vtable 0x99F3F4) at +0x4480.
    {
        uint8_t* obj = static_cast<uint8_t*>(OperatorNew(0x106A8)); // 0x406797
        root->field_4480 =
            obj ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(
                      clEffectWaterRippleRendering__vtable_init_00426680(obj))) : 0;
    }
    // 0x4067AE: effect object (0x1072C, vtable 0x99F37C) at +0x4484.
    {
        uint8_t* obj = static_cast<uint8_t*>(OperatorNew(0x1072C)); // 0x4067B9
        root->field_4484 =
            obj ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(
                      clEffectWaterRendering__vtable_init_004250F0(obj))) : 0;
    }
    // 0x4067D0: effect object (0x1064C, vtable 0x99E794) at +0x4488.
    {
        uint8_t* obj = static_cast<uint8_t*>(OperatorNew(0x1064C)); // 0x4067DB
        root->field_4488 =
            obj ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(
                      clEffectLensFlare__vtable_init_0041F260(obj))) : 0;
    }
    // 0x4067F2: effect object (0x55A8, vtable 0x99F078) at +0x4494.
    {
        uint8_t* obj = static_cast<uint8_t*>(OperatorNew(0x55A8)); // 0x4067FD
        root->field_4494 =
            obj ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(
                      clEffectToneBloom__vtable_init_004217D0(obj))) : 0;
    }
    // 0x40681A: effect object (0x3C0, vtable 0x99E71C) at +0x4498.
    {
        uint8_t* obj = static_cast<uint8_t*>(OperatorNew(0x3C0)); // 0x406825
        root->field_4498 =
            obj ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(
                      clEffectGodRayRendering__vtable_init_0041EC20(obj))) : 0;
    }
    // 0x40683C: effect object (0x10688) at +0x448C.
    {
        uint8_t* obj = static_cast<uint8_t*>(OperatorNew(0x10688)); // 0x406847
        root->field_448C =
            obj ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(
                      clEffectProjectionShadow__helper_0041FA80(obj))) : 0;
    }
    // 0x40685E: a 0x28-byte record with three zeroed pointers at +0x18..+0x20.
    uint32_t obj28;
    {
        uint8_t* obj = static_cast<uint8_t*>(OperatorNew(0x28)); // 0x406866
        if (obj) {
            *reinterpret_cast<uint32_t*>(obj + 0x18) = 0; // 0x406872
            *reinterpret_cast<uint32_t*>(obj + 0x1C) = 0; // 0x406875
            *reinterpret_cast<uint32_t*>(obj + 0x20) = 0; // 0x406878
            obj[0x24] = 0;                                // 0x40687B
        }
        obj28 = reinterpret_cast<uint32_t>(obj);
    }

    // 0x406883: build the 4x4 basis/light matrix in the staging buffer
    // [ebp-0x50..-0x10]: the first copy goes to +0x354 at 0x40694C, the
    // rewritten second half to +0x394 at 0x40698E.
    float basis[16]; // [ebp-0x50]
    float tail[3];   // [ebp-0x5C..-0x54]
    x.fldz();                            // 0x406883
    root->field_450C = 0;                // 0x406885
    basis[14] = x.fst32();                // 0x40688B
    root->field_44D8 = 0;                // 0x40688E
    basis[13] = x.fst32();                // 0x406894
    root->field_44DC = 0;                // 0x406897
    basis[12] = x.fst32();                // 0x40689D
    root->field_44E0 = 0;                // 0x4068A0
    basis[11] = x.fst32();                // 0x4068A6
    root->field_44E4 = 0;                // 0x4068A9
    basis[9] = x.fst32();                 // 0x4068AF
    root->field_44E8 = 0;                // 0x4068B2
    basis[8] = x.fst32();                 // 0x4068B8
    root->field_44EC = 0;                // 0x4068BB
    basis[7] = x.fst32();                 // 0x4068C1
    root->field_44F4 = 0;                // 0x4068C4
    basis[6] = x.fst32();                 // 0x4068CA
    root->field_44FC = 0;                // 0x4068CD
    basis[4] = x.fst32();                 // 0x4068D3
    root->field_44F0 = 0;                // 0x4068D6
    basis[3] = x.fst32();                 // 0x4068DC
    root->field_44F8 = 0;                // 0x4068DF
    basis[2] = x.fst32();                 // 0x4068E5
    root->field_4500 = 0;                // 0x4068E8
    basis[1] = x.fst32();                 // 0x4068EE
    root->field_4504 = 0;                // 0x4068F1
    x.fld1();                            // 0x4068F7
    root->field_4508 = 0;                // 0x4068F9
    basis[15] = x.fst32();                // 0x4068FF
    root->field_44D0 = 0;                // 0x406902
    x.fld(g_float_98BCBC);               // 0x406908
    root->field_44D4 = 0;                // 0x40690E
    basis[0] = x.fst32();                 // 0x406914
    root->field_4490 = obj28;             // 0x406917 (EAX still holds the 0x28 record)
    x.fld(g_float_A17D5C);               // 0x40691D
    root->field_5E60 = 0;                // 0x406923
    basis[5] = x.fstp32();                // 0x40692C
    root->field_44A4 = 0;                // 0x40692F
    root->field_5F10 = 0;                // 0x406936
    x.fxch(1);                           // 0x40693D
    basis[10] = x.fst32();                // 0x40693F
    x.fxch(2);                           // 0x406947
    std::memcpy(root->vec_354, basis, sizeof basis); // 0x40694C (EDI = this+0x354)
    basis[11] = x.fst32();                // 0x40694E
    basis[9] = x.fst32();                 // 0x406951
    basis[8] = x.fst32();                 // 0x406954
    basis[7] = x.fst32();                 // 0x406957
    basis[6] = x.fst32();                 // 0x40695A
    basis[4] = x.fst32();                 // 0x40695D
    basis[3] = x.fst32();                 // 0x406960
    basis[2] = x.fst32();                 // 0x406963
    basis[1] = x.fst32();                 // 0x406966
    basis[14] = x.fst32();                // 0x406969
    x.fxch(2);                           // 0x40696C
    basis[15] = x.fst32();                // 0x40696E
    basis[10] = x.fst32();                // 0x406976
    basis[5] = x.fst32();                 // 0x40697C
    basis[0] = x.fstp32();                // 0x406985
    basis[12] = x.fst32();                // 0x406988
    basis[13] = x.fstp32();               // 0x40698B
    std::memcpy(&root->field_394, basis, sizeof basis); // 0x40698E

    tail[0] = x.fst32();                  // 0x406990
    tail[1] = x.fst32();                  // 0x406993
    tail[2] = x.fst32();                  // 0x406996
    const float t0 = tail[0];             // 0x40699C EDX
    const float t1 = tail[1];             // 0x406999 EAX
    const float t2 = tail[2];             // 0x40699F ECX
    tail[1] = x.fst32();                  // 0x4069A2
    x.fld(g_float_A8CFE4);               // 0x4069A5
    root->field_5F94 = t0;                // 0x4069AB
    tail[2] = x.fstp32();                 // 0x4069B4
    root->field_5F98 = t1;                // 0x4069B7
    root->field_5F9C = t2;                // 0x4069C0
    root->field_5FA0 = tail[1];           // 0x4069C6
    root->field_5FA4 = tail[2];           // 0x4069CC
    tail[1] = x.fst32();                  // 0x4069D2
    tail[2] = x.fst32();                  // 0x4069D8
    root->field_5FA8 = tail[1];           // 0x4069DE
    root->field_5FAC = tail[2];           // 0x4069E4
    root->field_004 = x.fst32();          // 0x4069EA
    root->field_008 = x.fstp32();         // 0x4069EF

    root->field_34C = 0;                  // 0x4069F7
    root->field_350 = 0;                  // 0x4069FD
    root->field_44A5 = 0;                 // 0x406A04
    root->field_000 = 0;                  // 0x406A0B

    // 0x406A0D-0x406A5D: the 0x7B0-byte record with a 0x30-stride, 0x28-count
    // container at +0x2C (element ctor/dtor 0x42C950 / 0x42C960).
    {
        uint8_t* obj = static_cast<uint8_t*>(OperatorNew(0x7B0)); // 0x406A0D
        if (obj) {
            for (uint32_t k = 0; k < 0xB; ++k) // 0x406A34-0x406A51: eleven zero dwords
                *reinterpret_cast<uint32_t*>(obj + 4 * k) = 0;
            ConstructArray(obj + 0x2C, 0x30, 0x28,
                           stl_container_ctor_0042C950,
                           stl_container_dtor_0042C960); // 0x406A54
        }
        root->field_44A0 = reinterpret_cast<uint32_t>(obj); // 0x406A5D
    }
    root->field_5FB0 = 0;                 // 0x406A63

    return root;                         // 0x406A69: EAX = EBX
}
}
