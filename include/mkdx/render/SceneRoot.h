#pragma once
// B12-render continuation 14: the no-RTTI scene/demo root at [0x00EAD0B0].
//
// Source for every offset and member name: the type corpus entry
// `mkdx_no_rtti_scene_root` in docs/validation/RE/types/full-1141/mkdx_types.h
// (1141-class corpus, CONFIRMED offsets) cross-checked against the lifts of the
// ctor 0x00406330 and the dtor 0x00407FF0.  There is no RTTI name for this
// object; the docs call it the scene/demo root (docs/plans/re/
// classes-managers.md section 4.2), size 0x5FB4.
#include <stdint.h>
namespace render {
// xelib::clTexture (size 0x144, vtable 0x0099CF98, base xelib::clResource).
// Only the vtable pointer and the size matter to this file: the frame root
// embeds it many times and calls its virtual slot 1 through the vtable on
// release.  The full layout lives in its own unit.
struct clTexture {
    void** vtable;       // +0x00 vtable 0x0099CF98
    uint8_t rest[0x140];
};
// 8 x 0x68-byte records built at +0x0C with element ctor 0x00405EF0 and
// element dtor 0x00625D90 (mkdx_sprite_block_68).
struct SpriteBlock68 {
    uint8_t bytes[0x68];
};
// 0x9C-byte helper sub-object at +0x5E74, initialised by 0x00406070 with the
// object address in EAX (clEffectProjectionShadow helper per the symbol map;
// the exact class is not established).
struct ProjectionShadowHelper {
    uint8_t bytes[0x9C];
};
// A 4-byte owned pointer whose virtual slot 1 (vtable[1]) is called with the
// address of the pointer slot as `this` on release.
struct OwnedSlot {
    void* object;        // +0x00 first dword is an object with a vtable
    uint8_t rest[0x140];
};
struct SceneRoot {
    uint32_t field_000;      // +0x0
    float field_004;        // +0x4
    float field_008;        // +0x8
    SpriteBlock68 array_8x68[8]; // +0xC 8 x 0x68 records, ctor 0x405EF0, dtor 0x625D90
    uint32_t field_34C;     // +0x34C
    uint8_t field_350;      // +0x350
    uint8_t _reserved_0351[0x3]; // +0x351
    float vec_354[0x10];    // +0x354 16-float camera/light block cleared by the ctor
    float field_394;       // +0x394
    float field_398;       // +0x398
    float field_39C;       // +0x39C
    float field_3A0;       // +0x3A0
    float field_3A4;       // +0x3A4
    float field_3A8;       // +0x3A8
    float field_3AC;       // +0x3AC
    float field_3B0;       // +0x3B0
    float field_3B4;       // +0x3B4
    float field_3B8;       // +0x3B8
    float field_3BC;       // +0x3BC
    float field_3C0;       // +0x3C0
    float field_3C4;       // +0x3C4
    float field_3C8;       // +0x3C8
    float field_3CC;       // +0x3CC
    float field_3D0;       // +0x3D0
    uint8_t _reserved_03D4[0x4]; // +0x3D4
    clTexture subobj_3D8;  // +0x3D8
    clTexture subobj_51C;  // +0x51C
    clTexture subobj_660;  // +0x660
    clTexture subobj_7A4;  // +0x7A4
    clTexture subobj_8E8;  // +0x8E8
    clTexture subobj_A2C;  // +0xA2C
    clTexture subobj_B70;  // +0xB70
    clTexture arr_CB4_2x144[2]; // +0xCB4 2 x clTexture
    clTexture arr_F3C_2x144[2]; // +0xF3C 2 x clTexture
    clTexture subobj_11C4; // +0x11C4
    clTexture subobj_1308; // +0x1308
    clTexture subobj_144C; // +0x144C
    clTexture subobj_1590; // +0x1590
    clTexture arr_16D4_32x144[0x20]; // +0x16D4 0x20 x clTexture
    clTexture arr_3F54_4x144[4]; // +0x3F54 4 x clTexture
    uint8_t _reserved_4464[0x4]; // +0x4464
    uint32_t field_4468;    // +0x4468
    uint32_t field_446C;    // +0x446C
    uint32_t field_4470;    // +0x4470
    uint32_t field_4474;    // +0x4474
    uint32_t field_4478;    // +0x4478
    uint32_t field_447C;    // +0x447C
    uint32_t field_4480;    // +0x4480
    uint32_t field_4484;    // +0x4484
    uint32_t field_4488;    // +0x4488
    uint32_t field_448C;    // +0x448C
    uint32_t field_4490;    // +0x4490
    uint32_t field_4494;    // +0x4494
    uint32_t field_4498;    // +0x4498
    uint8_t _reserved_449C[0x4]; // +0x449C
    uint32_t field_44A0;    // +0x44A0
    uint8_t field_44A4;     // +0x44A4
    uint8_t field_44A5;     // +0x44A5
    uint16_t field_44A6;    // +0x44A6
    uint8_t field_44A8;     // +0x44A8
    uint8_t _reserved_44A9[0x27]; // +0x44A9
    uint32_t field_44D0;    // +0x44D0
    uint32_t field_44D4;    // +0x44D4
    uint32_t field_44D8;    // +0x44D8
    uint32_t field_44DC;    // +0x44DC
    uint32_t field_44E0;    // +0x44E0
    uint32_t field_44E4;    // +0x44E4
    uint32_t field_44E8;    // +0x44E8
    uint32_t field_44EC;    // +0x44EC
    uint32_t field_44F0;    // +0x44F0
    uint32_t field_44F4;    // +0x44F4
    uint32_t field_44F8;    // +0x44F8
    uint32_t field_44FC;    // +0x44FC
    uint32_t field_4500;    // +0x4500
    uint32_t field_4504;    // +0x4504
    uint32_t field_4508;    // +0x4508
    uint32_t field_450C;    // +0x450C
    clTexture subobj_4510; // +0x4510
    clTexture subobj_4654; // +0x4654
    clTexture subobj_4798; // +0x4798
    clTexture subobj_48DC; // +0x48DC
    clTexture subobj_4A20; // +0x4A20
    clTexture subobj_4B64; // +0x4B64
    clTexture subobj_4CA8; // +0x4CA8
    clTexture subobj_4DEC; // +0x4DEC
    clTexture subobj_4F30; // +0x4F30
    clTexture subobj_5074; // +0x5074
    clTexture subobj_51B8; // +0x51B8
    clTexture subobj_52FC; // +0x52FC
    clTexture arr_5440_2x144[2]; // +0x5440 2 x clTexture
    clTexture arr_56C8_2x144[2]; // +0x56C8 2 x clTexture
    clTexture subobj_5950; // +0x5950
    clTexture subobj_5A94; // +0x5A94
    clTexture arr_5BD8_2x144[2]; // +0x5BD8 2 x clTexture
    uint16_t field_5E60;   // +0x5E60
    uint8_t _reserved_5E62[0x2]; // +0x5E62
    float field_5E64;      // +0x5E64
    float field_5E68;      // +0x5E68
    float field_5E6C;      // +0x5E6C
    uint32_t field_5E70;    // +0x5E70 owned pointer, deleted in the dtor
    ProjectionShadowHelper subobj_5E74; // +0x5E74 helper object, init 0x406070
    uint8_t field_5F10;    // +0x5F10
    uint8_t _reserved_5F11[0x83]; // +0x5F11
    float field_5F94;      // +0x5F94
    float field_5F98;      // +0x5F98
    float field_5F9C;      // +0x5F9C
    float field_5FA0;      // +0x5FA0
    float field_5FA4;      // +0x5FA4
    float field_5FA8;      // +0x5FA8
    float field_5FAC;      // +0x5FAC
    uint32_t field_5FB0;   // +0x5FB0
};
// Constructs `count` elements of `size` bytes at `dst` with element ctor
// `ctor` (0x008C6920, MSVC array-construction helper).
void ConstructArray(void* dst, uint32_t size, uint32_t count,
                    void (*ctor)(void*), void (*dtor)(void*)); // 0x008C6920
// MSVC __ArrayUnwind (0x008C69E3).
void DestroyArray(void* dst, uint32_t size, uint32_t count, void (*dtor)(void*));
// Element ctor/dtor of the 0x30-stride container at +0x44A0+0x2C (0x42C950 /
// 0x42C960, pushed as constants by the ctor).
void stl_container_ctor_0042C950(void* self);
void stl_container_dtor_0042C960(void* self);
// Effect entry points called by the ctor (0x00406330).  Each is the
// ctor/dtor of the object at the field named in the source; the signatures
// follow the guest's argument passing (object pushed, or in EDX for 0x41E2F0).
void* clEffectDeferredRendering__vtable_init_00419740(void* self); // 0x00419740
void* clEffectForwardRendering__vtable_init_0041E2F0(void* self);  // 0x0041E2F0, object in EDX
void* clEffectCascadeDepthBufferShadow__vtable_init_00418B60(void* self); // 0x00418B60
void* clEffectAlphaRendering__vtable_init_004155B0(void* self);    // 0x004155B0
void* clEffectWaterRippleRendering__vtable_init_00426680(void* self); // 0x00426680
void* clEffectWaterRendering__vtable_init_004250F0(void* self);    // 0x004250F0
void* clEffectLensFlare__vtable_init_0041F260(void* self);         // 0x0041F260
void* clEffectToneBloom__vtable_init_004217D0(void* self);         // 0x004217D0
void* clEffectGodRayRendering__vtable_init_0041EC20(void* self);   // 0x0041EC20
void* clEffectProjectionShadow__helper_0041FA80(void* self);       // 0x0041FA80
void* clEffectDepthBufferShadow__vtable_init_0041DA00(void* self); // 0x0041DA00
// Effect entry points called by the dtor (0x00407FF0).
void clEffectDeferredRendering__vtable_init_0040F810(void* self);  // 0x0040F810
void d3d10_resource__get_field_0x8_0040F890(void* self);           // 0x0040F890
void d3d10_resource__helper_0040F910(void* self);                  // 0x0040F910
void clEffectCascadeDepthBufferShadow__vtable_init_00418C30(void* self); // 0x00418C30
void clEffectBase__member_0041DFC0(void* self);                    // 0x0041DFC0
void d3d10_resource__helper_004212D0(void* self);                  // 0x004212D0
void clEffectToneBloom__vtable_init_00421A90(void* self);          // 0x00421A90
void d3d10_resource__helper_0042C120(void* self);                  // 0x0042C120
void d3d10_resource__helper_0042CB80(void* self);                  // 0x0042CB80
extern uint32_t g_allocCount;      // 0x00EAF02C
extern uint32_t g_textureHolder;    // 0x00EC29C4 shared texture-holder singleton
extern void (*g_freeProc)(void*);  // 0x00943480 operator delete
// 0x00406330: build the whole frame root; `this` on the stack, returned in EAX.
SceneRoot* ConstructSceneRoot(SceneRoot* self);
// 0x00407FF0: release every owned member; `this` on the stack.
void DestroySceneRoot(SceneRoot* self);
}
