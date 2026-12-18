// B12-render continuation 14: the scene/demo root destructor 0x00407FF0.
//
// Releases every owned member of the 0x5FB4-byte frame root in the guest's
// order: the texture-holder pointer at +0x5E70, the effect objects at
// +0x4468..+0x4498, the sixty-odd embedded xelib::clTexture slots (virtual
// slot 1 called with the slot address as `this`), the pointer members at
// +0x44D0..+0x4508 (virtual slot 2 called with the pointee), the shared
// texture holder at [0x00EC29C4], and the container at +0x44A0.  `this` is the
// only stack argument ([ebp+8], kept in EBX); ret 4.
//
// There are no x87 instructions in this body (PE count 0), so no X87Stack
// facsimile is used.
#include <cstdint>
#include "mkdx/render/RenderSubsys.h"
#include "mkdx/render/SceneRoot.h"
namespace render {
// 0x00830E90: texture diagnostic report (symbol-map DebugReportTexture).
void DebugReportTexture(void* obj, void* tag, int mode);
// 0x00836BD0: xelib::clTexture::ReleaseInterfaces (MAPPING.tsv).
void ReleaseInterfaces(clTexture* self);
// Embedded clTexture release: the guest does
//   edx = [slot] (vtable); eax = [edx+4] (slot 1); ecx = &slot; call eax.
static void ReleaseTexture(clTexture& tex)
{
    reinterpret_cast<void (*)(void*)>(tex.vtable[1])(&tex);
}
// Pointer member release: the guest does
//   eax = [field]; ecx = [eax] (vtable); edx = [ecx+8] (slot 2);
//   push eax; call edx; [field] = 0.
static void ReleasePointer(uint32_t& field)
{
    void* obj = reinterpret_cast<void*>(field);
    if (obj) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void (*)(void*)>(vtbl[2])(obj);
        field = 0;
    }
}
// @lift 00407FF0
// @this ebx
// @class SceneRoot
// @extra 0x1308, 0x16D4, 0x3F54 (array bases reached only through lea)
// @delegated 0x5584, 0x580C, 0x5D1C, 0xDF8, 0x1080
//      (second elements of arr_5440_2x144, arr_56C8_2x144, arr_5BD8_2x144,
//       arr_CB4_2x144 and arr_F3C_2x144; each element is released in place)
// @branches 38
// @indirect 68
// @cc custom: `this` is the only stack argument ([ebp+8], kept in EBX); ret 4
void DestroySceneRoot(SceneRoot* self)
{
    SceneRoot* root = self;              // EBX

    // 0x408019: the pointer at +0x5E70.
    if (root->field_5E70) {
        d3d10_resource__helper_0042C120(
            reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_5E70))); // 0x408026
        --g_allocCount;                  // 0x40802B
        g_freeProc(reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_5E70))); // 0x408038
        root->field_5E70 = 0;             // 0x40803D
    }

    // 0x40804B: +0x4468 (clEffectDeferredRendering, vtable 0x99E37C).
    if (root->field_4468) {
        clEffectDeferredRendering__vtable_init_0040F810(
            reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_4468))); // 0x408056
        root->field_4468 = 0;             // 0x40805B
    }

    // 0x408061: +0x446C (clEffectForwardRendering, vtable 0x99E61C).
    if (root->field_446C) {
        void* obj = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_446C));
        *reinterpret_cast<void**>(obj) = reinterpret_cast<void*>(0x0099E61C);
        clEffectBase__member_0041DFC0(obj); // 0x408077
        --g_allocCount;                  // 0x408086
        *reinterpret_cast<void**>(obj) = static_cast<void*>(&g_vtableClEffectBase);
        g_freeProc(obj);                 // 0x408093
        root->field_446C = 0;             // 0x408098
    }

    // 0x40809E: +0x4470 (vtable 0x99ECD4).
    if (root->field_4470) {
        void* obj = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_4470));
        *reinterpret_cast<void**>(obj) = reinterpret_cast<void*>(0x0099ECD4);
        d3d10_resource__helper_004212D0(obj); // 0x4080BA
        --g_allocCount;                  // 0x4080C6
        *reinterpret_cast<void**>(obj) = static_cast<void*>(&g_vtableClEffectBase);
        g_freeProc(obj);                 // 0x4080D3
        root->field_4470 = 0;             // 0x4080E2
    }

    // 0x4080E8: +0x4474 (vtable 0x99E40C).
    if (root->field_4474) {
        void* obj = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_4474));
        *reinterpret_cast<void**>(obj) = reinterpret_cast<void*>(0x0099E40C);
        clEffectBase__member_0041DFC0(obj); // 0x408102
        --g_allocCount;                  // 0x408111
        *reinterpret_cast<void**>(obj) = static_cast<void*>(&g_vtableClEffectBase);
        g_freeProc(obj);                 // 0x40811E
        root->field_4474 = 0;             // 0x408123
    }

    // 0x408129: +0x4478 (vtable 0x99D8F4).
    if (root->field_4478) {
        void* obj = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_4478));
        clEffectCascadeDepthBufferShadow__vtable_init_00418C30(obj); // 0x408137
        --g_allocCount;                  // 0x40813F
        g_freeProc(obj);                 // 0x408146
        root->field_4478 = 0;             // 0x40814B
    }

    // 0x408151: +0x4480 (vtable 0x99F3F4).
    if (root->field_4480) {
        void* obj = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_4480));
        *reinterpret_cast<void**>(obj) = reinterpret_cast<void*>(0x0099F3F4);
        clEffectBase__member_0041DFC0(obj); // 0x40816B
        --g_allocCount;                  // 0x40817A
        *reinterpret_cast<void**>(obj) = static_cast<void*>(&g_vtableClEffectBase);
        g_freeProc(obj);                 // 0x408187
        root->field_4480 = 0;             // 0x40818C
    }

    // 0x408192: +0x4484 (vtable 0x99F37C).
    if (root->field_4484) {
        void* obj = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_4484));
        *reinterpret_cast<void**>(obj) = reinterpret_cast<void*>(0x0099F37C);
        clEffectBase__member_0041DFC0(obj); // 0x4081AC
        --g_allocCount;                  // 0x4081BB
        *reinterpret_cast<void**>(obj) = static_cast<void*>(&g_vtableClEffectBase);
        g_freeProc(obj);                 // 0x4081C8
        root->field_4484 = 0;             // 0x4081CD
    }

    // 0x4081D3: +0x447C (vtable 0x99D8A4).
    if (root->field_447C) {
        void* obj = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_447C));
        *reinterpret_cast<void**>(obj) = reinterpret_cast<void*>(0x0099D8A4);
        clEffectBase__member_0041DFC0(obj); // 0x4081ED
        --g_allocCount;                  // 0x4081FC
        *reinterpret_cast<void**>(obj) = static_cast<void*>(&g_vtableClEffectBase);
        g_freeProc(obj);                 // 0x408209
        root->field_447C = 0;             // 0x40820E
    }

    // 0x408214: +0x4488 (vtable 0x99E794).
    if (root->field_4488) {
        void* obj = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_4488));
        *reinterpret_cast<void**>(obj) = reinterpret_cast<void*>(0x0099E794);
        clEffectBase__member_0041DFC0(obj); // 0x40822E
        --g_allocCount;                  // 0x40823D
        *reinterpret_cast<void**>(obj) = static_cast<void*>(&g_vtableClEffectBase);
        g_freeProc(obj);                 // 0x40824A
        root->field_4488 = 0;             // 0x40824F
    }

    // 0x408255: +0x4494 (vtable 0x99F078).
    if (root->field_4494) {
        void* obj = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_4494));
        clEffectToneBloom__vtable_init_00421A90(obj); // 0x408263, object in EAX
        --g_allocCount;                  // 0x40826B
        g_freeProc(obj);                 // 0x408272
        root->field_4494 = 0;             // 0x408277
    }

    // 0x40827D: +0x4498.
    if (root->field_4498) {
        d3d10_resource__get_field_0x8_0040F890(
            reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_4498))); // 0x408288
        root->field_4498 = 0;             // 0x40828D
    }

    // 0x408293: +0x448C (vtable 0x99E71C).
    if (root->field_448C) {
        void* obj = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_448C));
        *reinterpret_cast<void**>(obj) = reinterpret_cast<void*>(0x0099E71C);
        clEffectBase__member_0041DFC0(obj); // 0x4082AD
        --g_allocCount;                  // 0x4082BC
        *reinterpret_cast<void**>(obj) = static_cast<void*>(&g_vtableClEffectBase);
        g_freeProc(obj);                 // 0x4082C9
        root->field_448C = 0;             // 0x4082CE
    }

    // 0x4082D4: +0x4490, released through 0x40F910 with the object in ESI.
    if (root->field_4490) {
        d3d10_resource__helper_0040F910(
            reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_4490))); // 0x4082E0
        root->field_4490 = 0;             // 0x4082E5
    }

    // 0x4082F1: the embedded clTexture slots, released in guest order.
    ReleaseTexture(root->subobj_4654);   // 0x408300
    ReleaseTexture(root->subobj_4798);   // 0x408311
    ReleaseTexture(root->subobj_48DC);   // 0x408322
    ReleaseTexture(root->subobj_4A20);   // 0x408333
    ReleaseTexture(root->subobj_4B64);   // 0x408344
    ReleaseTexture(root->subobj_4CA8);   // 0x408355
    ReleaseTexture(root->subobj_4DEC);   // 0x408366
    ReleaseTexture(root->subobj_4F30);   // 0x408377
    ReleaseTexture(root->subobj_5074);   // 0x408388
    ReleaseTexture(root->subobj_51B8);   // 0x408399
    ReleaseTexture(root->subobj_52FC);   // 0x4083AA
    ReleaseTexture(root->arr_5440_2x144[0]); // 0x4083BB
    ReleaseTexture(root->arr_5440_2x144[1]); // 0x4083CE
    ReleaseTexture(root->arr_56C8_2x144[0]); // 0x4083DD
    ReleaseTexture(root->arr_56C8_2x144[1]); // 0x4083EE
    ReleaseTexture(root->subobj_5950);   // 0x4083FF
    ReleaseTexture(root->subobj_5A94);   // 0x408410
    ReleaseTexture(root->arr_5BD8_2x144[0]); // 0x408421
    ReleaseTexture(root->arr_5BD8_2x144[1]); // 0x408432
    ReleaseTexture(root->subobj_11C4);   // 0x408443
    ReleaseTexture(root->subobj_1308);   // 0x408450
    ReleaseTexture(root->subobj_144C);   // 0x408461
    ReleaseTexture(root->subobj_1590);   // 0x408472
    for (int k = 0; k < 4; ++k)          // 0x408481..0x408493
        ReleaseTexture(root->arr_3F54_4x144[k]);
    for (int k = 0; k < 0x20; ++k)       // 0x4084A2..0x4084B4
        ReleaseTexture(root->arr_16D4_32x144[k]);

    // 0x4084B6-0x408522: the pointer members at +0x44D0..+0x4508.
    ReleasePointer(root->field_44D8);    // 0x4084C8
    ReleasePointer(root->field_44DC);    // 0x4084E0
    ReleasePointer(root->field_44E0);    // 0x4084F8
    ReleasePointer(root->field_44E4);    // 0x408510
    ReleasePointer(root->field_44E8);    // 0x408528
    ReleasePointer(root->field_44EC);    // 0x408540
    ReleasePointer(root->field_44F0);    // 0x408558
    ReleasePointer(root->field_44F4);    // 0x408570
    ReleasePointer(root->field_44F8);    // 0x408588
    ReleasePointer(root->field_44FC);    // 0x4085A0
    ReleasePointer(root->field_4500);    // 0x4085B8
    ReleasePointer(root->field_4504);    // 0x4085D0
    ReleasePointer(root->field_4508);    // 0x4085E8
    ReleasePointer(root->field_44D0);    // 0x408600
    ReleasePointer(root->field_44D4);    // 0x408618
    ReleaseTexture(root->subobj_4510);   // 0x40862D

    // 0x40862F-0x4086A4: seven more embedded clTexture slots.
    ReleaseTexture(root->subobj_A2C);    // 0x40863E
    ReleaseTexture(root->subobj_3D8);    // 0x40864F
    ReleaseTexture(root->subobj_51C);    // 0x408660
    ReleaseTexture(root->subobj_660);    // 0x408671
    ReleaseTexture(root->subobj_8E8);    // 0x408682
    ReleaseTexture(root->subobj_7A4);    // 0x408693
    ReleaseTexture(root->subobj_B70);    // 0x4086A4

    // 0x4086A6-0x408762: tear down the shared texture holder at [0xEC29C4].
    if (g_textureHolder) {
        uint8_t* holder = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(g_textureHolder));
        clTexture* tex = reinterpret_cast<clTexture*>(holder + 0x4C); // 0x4086C7
        reinterpret_cast<void (*)(void*)>(
            (*reinterpret_cast<void***>(tex))[1])(tex);   // 0x4086CA
        if (*reinterpret_cast<uint32_t*>(holder + 0x3C)) { // 0x4086CC
            void* p = *reinterpret_cast<void**>(holder + 0x3C);
            reinterpret_cast<void (*)(void*)>(
                (*reinterpret_cast<void***>(p))[2])(p);   // 0x4086D9
            *reinterpret_cast<uint32_t*>(holder + 0x3C) = 0;
        }
        if (*reinterpret_cast<uint32_t*>(holder + 0x44)) { // 0x4086DE
            void* p = *reinterpret_cast<void**>(holder + 0x44);
            reinterpret_cast<void (*)(void*)>(
                (*reinterpret_cast<void***>(p))[2])(p);   // 0x4086EB
            *reinterpret_cast<uint32_t*>(holder + 0x44) = 0;
        }
        *reinterpret_cast<uint32_t*>(holder + 0x48) = 0;   // 0x4086F0
        tex->vtable = reinterpret_cast<void**>(0x0099CF98); // 0x4086F9
        if (reinterpret_cast<uint8_t*>(tex)[0x134] != 0 &&    // 0x408706
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(tex) + 0x130) != 0x80004001) {
            reinterpret_cast<uint8_t*>(tex)[0x134] = 0;       // 0x40871B
        }
        if (reinterpret_cast<uint8_t*>(tex)[0x134] != 0) {    // 0x408722
            DebugReportTexture(tex, reinterpret_cast<void*>(0x00A102B8), 1); // 0x408736
        }
        ReleaseInterfaces(tex);          // 0x408740
        --g_allocCount;                  // 0x40874F
        tex->vtable = reinterpret_cast<void**>(0x0099CFBC); // 0x408756
        g_freeProc(holder);              // 0x40875C
    }

    // 0x408765: the last embedded clTexture slots.
    ReleaseTexture(root->arr_CB4_2x144[0]);   // 0x40877A
    ReleaseTexture(root->arr_CB4_2x144[1]); // 0x40878B
    ReleaseTexture(root->arr_F3C_2x144[0]);   // 0x40879C
    ReleaseTexture(root->arr_F3C_2x144[1]); // 0x4087AD

    // 0x4087AF: the container at +0x44A0.
    if (root->field_44A0) {
        void* obj = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_44A0));
        d3d10_resource__helper_0042CB80(obj); // 0x4087C4
        DestroyArray(reinterpret_cast<uint8_t*>(obj) + 0x2C, 0x30, 0x28,
                     stl_container_dtor_0042C960); // 0x4087DD
        --g_allocCount;                  // 0x4087E2
        g_freeProc(obj);                 // 0x4087E9
        root->field_44A0 = 0;             // 0x4087F2
    }
}
}
