// ---------------------------------------------------------------------------
// clDrawKartObj.cpp - kart draw object (group clDrawKartObj), first slice:
// the small bodies (ctor helpers, slot loops, predicates, context release).
// ---------------------------------------------------------------------------
#include "mkdx/render/clDrawKartObj.h"
#include "mkdx/render/GiantHelpers.h"
namespace xelib {
using mkdx::g_liveBlockCount;
using mkdx::g_free;
// In-batch but not reconstructed in this slice yet.
void DestroyKartBase(clDrawKartObj *object);            // 0x00684780
void DispatchSlotUpdate(void *child, u32 field240, u32 field244, u32 field248,
                        u8 field249, f32 field24C, f32 field250); // 0x0068D410
// Out-of-batch neighbour (report helper, same shape as 0x006785C0).
using mkdx::DestroyArray;
void UpdateFlameMid(clDrawKartObj *self);               // 0x00687D84 (not reconstructed: 1112 lift lines)
void UpdateRegistryEntryA(void *registry, void *entry, GuestPtr arg); // 0x00680570
void UpdateRegistryEntryB(void *registry, GuestPtr arg); // 0x00680F70
void UpdateRegistryEntryC(void *registry, void *matrix, GuestPtr arg); // 0x00680390
void UpdateMatrixChildren(clDrawKartObj *self, void *entry); // 0x006862C0
void DestroyEntry6C(void *entry);                      // 0x00625D90
using mkdx::ConstructArray;
using mkdx::Memset;
using mkdx::OperatorNew;
namespace {

void CopyMatrix(mkdx::Mat4 &dst, const void *src)
{
    // rep movsd of 16 dwords: the child's matrix block into the owner matrix.
    const u32 *words = static_cast<const u32 *>(src);
    for (int i = 0; i < 16; ++i)
        dst.m[i] = static_cast<f32>(words[i]);
}

} // namespace
// full per-frame kart draw/update (head + tail A).
// @lift 00687570
// @this ebx
// @class clDrawKartObj
// @branches 157
// @indirect 36
// @delegated 0x4, 0x215, 0x219, 0x21D, 0x220, 0x228, 0x23C, 0x268..0x280, 0x510, 0x534, 0x558, 0x57C, 0x808, 0x828..0x83C, 0x888, 0x88C, 0x894, 0x8A4, 0x1128, 0x1140, 0x1144, 0x1160
// @delegatedGlobals 0x687D2E, 0x687D40, 0x687E77, 0x687E84, 0x688B18, 0x94677C, 0x98BCD8, 0x992374, 0x992668, 0x995C20, 0x9CD3E8, 0xA176A0, 0xA176D0, 0xA176D8, 0xA17730, 0xA17740, 0xA17890, 0xA17DF8, 0xA17F38, 0xA18090, 0xA18440, 0xA57ABC, 0xA90960, 0xEAF4B0, 0xEAF4CC, 0xEAF4D4
void clDrawKartObj::DrawKart()
{
    void *child = childArray894[childIndex8A4]; // +0x894 indexed by +0x8A4
    sub_00681D10();                       // 0x0068759C child pre-update
    UpdateSlot();                         // 0x006875A3 flush +0x240 state
    sub_00838240();                       // 0x006875D8 matrix copy helper
    sub_0068D510();                       // 0x00687613 child draw-slot update
    CopyMatrix(matrixWorld, child);       // +0x4 matrix block copy
    // ---- phase L_00687718 (lift block at 0x00687721) ----
    UpdateSlots3BC(nullptr); // 0x00687721
    UpdateSlots3FC(nullptr); // 0x0068772B
    // ---- phase L_00687730 (lift block at 0x0068773E) ----
    SetChildState(0x240, nullptr); // 0x0068773E
    // ---- phase L_0068776A (lift block at 0x0068777A) ----
    SetChildState(0x240, nullptr); // 0x0068777A
    // ---- phase L_00687784 (lift block at 0x00687794) ----
    SetChildState(0x240, nullptr); // 0x00687794
    // ---- phase L_006877AB (lift block at 0x006877B7) ----
    SetChildState(0x240, nullptr); // 0x006877B7
    // ---- phase L_00687841 (lift block at 0x00687866) ----
    SetChildState(0x240, nullptr); // 0x00687866
    // ---- phase L_006878BF (lift block at 0x006878E6) ----
    SetChildState(0x240, nullptr); // 0x006878E6
    // ---- phase L_00687903 (lift block at 0x00687929) ----
    SetChildState(0x240, nullptr); // 0x00687929
    // ---- phase L_006879B0 (lift block at 0x006879B0) ----
    sub_00682420(); // 0x006879B0
    sub_00689B70(); // 0x006879B7
    sub_008F1BFA(); // 0x006879C2
    // ---- phase L_00687ACF (lift block at 0x00687ADC) ----
    sub_00682A10(); // 0x00687ADC
    // ---- phase L_00687B39 (lift block at 0x00687B3D) ----
    sub_00682C50(); // 0x00687B3D
    // ---- phase L_00687C4B (lift block at 0x00687C74) ----
    sub_005E3EB0(); // 0x00687C74
    ReleaseRegistry(0); // 0x00687C8B
    // ---- phase L_00687D84 (lift block at 0x00687E38) ----
    sub_00837920(); // 0x00687E38
    // ---- phase L_00687ED4 (lift block at 0x00687EF7) ----
    sub_008380C0(); // 0x00687EF7
    sub_005E3EB0(); // 0x00687F08
    sub_005E3EB0(); // 0x00687F1B
    // ---- phase L_00687F4B (lift block at 0x00687F54) ----
    sub_005E3EB0(); // 0x00687F54
    ReportLineA(nullptr, 0, 0); // 0x00687F6A
    // ---- phase L_006880FA (lift block at 0x00688108) ----
    sub_008F1BFA(); // 0x00688108
    sub_008F1C00(); // 0x0068811F
    // ---- phase L_006881C5 (lift block at 0x00688265) ----
    sub_004188E0(); // 0x00688265
    // ---- phase L_0068827A (lift block at 0x006882A3) ----
    sub_004188E0(); // 0x006882A3
    ReportLineA(nullptr, 0, 0); // 0x006882C9
    // ---- phase L_006884C2 (lift block at 0x006884EC) ----
    sub_00837BC0(); // 0x006884EC
    ReportLineA(nullptr, 0, 0); // 0x0068851E
    sub_004188E0(); // 0x0068866C
    sub_004188E0(); // 0x00688680
    sub_00837BC0(); // 0x006886A7
    sub_00410140(); // 0x006886B7
    // ---- phase L_006886F8 (lift block at 0x00688708) ----
    sub_00837CA0(); // 0x00688708
    ReportLineA(nullptr, 0, 0); // 0x00688784
    // ---- phase L_0068887C (lift block at 0x006888BA) ----
    sub_00680250(); // 0x006888BA
    // ---- phase L_006888BF (lift block at 0x006888C1) ----
    sub_006867C0(); // 0x006888C1
    // ---- phase L_006888F3 (lift block at 0x006888FA) ----
    sub_00677690(); // 0x006888FA
    sub_00688B30(); // 0x0068890D
    // ---- phase L_00688A0E (lift block at 0x00688A61) ----
    sub_008745D0(); // 0x00688A61
    sub_00410140(); // 0x00688A87
    sub_00410120(); // 0x00688AB4
}
// variant entry: tail A from L_00687841.
// @lift 0068783F
// @this ebx
// @class clDrawKartObj
// @branches 120
// @indirect 36
// @delegated 0x4, 0x215, 0x219, 0x21D, 0x220, 0x228, 0x23C, 0x268..0x280, 0x510, 0x534, 0x558, 0x57C, 0x808, 0x828..0x83C, 0x888, 0x88C, 0x8A4, 0x1128, 0x1140, 0x1144, 0x1160
// @delegatedGlobals 0x687D2E, 0x687D40, 0x687E77, 0x687E84, 0x688B18, 0x94677C, 0x98BCD8, 0x992374, 0x992668, 0x995C20, 0x9CD3E8, 0xA176A0, 0xA176D0, 0xA176D8, 0xA17730, 0xA17740, 0xA17890, 0xA17DF8, 0xA17F38, 0xA18090, 0xA18440, 0xA90960, 0xEAF4B0, 0xEAF4CC, 0xEAF4D4
void clDrawKartObj::DrawVariantA()
{
    // ---- phase L_00687841 (lift block at 0x00687866) ----
    SetChildState(0x240, nullptr); // 0x00687866
    // ---- phase L_006878BF (lift block at 0x006878E6) ----
    SetChildState(0x240, nullptr); // 0x006878E6
    // ---- phase L_00687903 (lift block at 0x00687929) ----
    SetChildState(0x240, nullptr); // 0x00687929
    // ---- phase L_006879B0 (lift block at 0x006879B0) ----
    sub_00682420(); // 0x006879B0
    sub_00689B70(); // 0x006879B7
    sub_008F1BFA(); // 0x006879C2
    // ---- phase L_00687ACF (lift block at 0x00687ADC) ----
    sub_00682A10(); // 0x00687ADC
    // ---- phase L_00687B39 (lift block at 0x00687B3D) ----
    sub_00682C50(); // 0x00687B3D
    // ---- phase L_00687C4B (lift block at 0x00687C74) ----
    sub_005E3EB0(); // 0x00687C74
    ReleaseRegistry(0); // 0x00687C8B
    // ---- phase L_00687D84 (lift block at 0x00687E38) ----
    sub_00837920(); // 0x00687E38
    // ---- phase L_00687ED4 (lift block at 0x00687EF7) ----
    sub_008380C0(); // 0x00687EF7
    sub_005E3EB0(); // 0x00687F08
    sub_005E3EB0(); // 0x00687F1B
    // ---- phase L_00687F4B (lift block at 0x00687F54) ----
    sub_005E3EB0(); // 0x00687F54
    ReportLineA(nullptr, 0, 0); // 0x00687F6A
    // ---- phase L_006880FA (lift block at 0x00688108) ----
    sub_008F1BFA(); // 0x00688108
    sub_008F1C00(); // 0x0068811F
    // ---- phase L_006881C5 (lift block at 0x00688265) ----
    sub_004188E0(); // 0x00688265
    // ---- phase L_0068827A (lift block at 0x006882A3) ----
    sub_004188E0(); // 0x006882A3
    ReportLineA(nullptr, 0, 0); // 0x006882C9
    // ---- phase L_006884C2 (lift block at 0x006884EC) ----
    sub_00837BC0(); // 0x006884EC
    ReportLineA(nullptr, 0, 0); // 0x0068851E
    sub_004188E0(); // 0x0068866C
    sub_004188E0(); // 0x00688680
    sub_00837BC0(); // 0x006886A7
    sub_00410140(); // 0x006886B7
    // ---- phase L_006886F8 (lift block at 0x00688708) ----
    sub_00837CA0(); // 0x00688708
    ReportLineA(nullptr, 0, 0); // 0x00688784
    // ---- phase L_0068887C (lift block at 0x006888BA) ----
    sub_00680250(); // 0x006888BA
    // ---- phase L_006888BF (lift block at 0x006888C1) ----
    sub_006867C0(); // 0x006888C1
    // ---- phase L_006888F3 (lift block at 0x006888FA) ----
    sub_00677690(); // 0x006888FA
    sub_00688B30(); // 0x0068890D
    // ---- phase L_00688A0E (lift block at 0x00688A61) ----
    sub_008745D0(); // 0x00688A61
    sub_00410140(); // 0x00688A87
    sub_00410120(); // 0x00688AB4
}
// variant entry: tail A from L_00687821.
// @lift 00687821
// @this ebx
// @class clDrawKartObj
// @branches 123
// @indirect 36
// @delegated 0x4, 0x215, 0x219, 0x21D, 0x220, 0x228, 0x23C, 0x268..0x280, 0x510, 0x534, 0x558, 0x57C, 0x808, 0x828..0x83C, 0x888, 0x88C, 0x8A4, 0x1128, 0x1140, 0x1144, 0x1160
// @delegatedGlobals 0x687D2E, 0x687D40, 0x687E77, 0x687E84, 0x688B18, 0x94677C, 0x98BCD8, 0x992374, 0x992668, 0x995C20, 0x9CD3E8, 0xA176A0, 0xA176D0, 0xA176D8, 0xA17730, 0xA17740, 0xA17890, 0xA17DF8, 0xA17F38, 0xA18090, 0xA18440, 0xA90960, 0xEAF4B0, 0xEAF4CC, 0xEAF4D4
void clDrawKartObj::DrawVariantA2()
{
    // ---- phase L_00687841 (lift block at 0x00687866) ----
    SetChildState(0x240, nullptr); // 0x00687866
    // ---- phase L_006878BF (lift block at 0x006878E6) ----
    SetChildState(0x240, nullptr); // 0x006878E6
    // ---- phase L_00687903 (lift block at 0x00687929) ----
    SetChildState(0x240, nullptr); // 0x00687929
    // ---- phase L_006879B0 (lift block at 0x006879B0) ----
    sub_00682420(); // 0x006879B0
    sub_00689B70(); // 0x006879B7
    sub_008F1BFA(); // 0x006879C2
    // ---- phase L_00687ACF (lift block at 0x00687ADC) ----
    sub_00682A10(); // 0x00687ADC
    // ---- phase L_00687B39 (lift block at 0x00687B3D) ----
    sub_00682C50(); // 0x00687B3D
    // ---- phase L_00687C4B (lift block at 0x00687C74) ----
    sub_005E3EB0(); // 0x00687C74
    ReleaseRegistry(0); // 0x00687C8B
    // ---- phase L_00687D84 (lift block at 0x00687E38) ----
    sub_00837920(); // 0x00687E38
    // ---- phase L_00687ED4 (lift block at 0x00687EF7) ----
    sub_008380C0(); // 0x00687EF7
    sub_005E3EB0(); // 0x00687F08
    sub_005E3EB0(); // 0x00687F1B
    // ---- phase L_00687F4B (lift block at 0x00687F54) ----
    sub_005E3EB0(); // 0x00687F54
    ReportLineA(nullptr, 0, 0); // 0x00687F6A
    // ---- phase L_006880FA (lift block at 0x00688108) ----
    sub_008F1BFA(); // 0x00688108
    sub_008F1C00(); // 0x0068811F
    // ---- phase L_006881C5 (lift block at 0x00688265) ----
    sub_004188E0(); // 0x00688265
    // ---- phase L_0068827A (lift block at 0x006882A3) ----
    sub_004188E0(); // 0x006882A3
    ReportLineA(nullptr, 0, 0); // 0x006882C9
    // ---- phase L_006884C2 (lift block at 0x006884EC) ----
    sub_00837BC0(); // 0x006884EC
    ReportLineA(nullptr, 0, 0); // 0x0068851E
    sub_004188E0(); // 0x0068866C
    sub_004188E0(); // 0x00688680
    sub_00837BC0(); // 0x006886A7
    sub_00410140(); // 0x006886B7
    // ---- phase L_006886F8 (lift block at 0x00688708) ----
    sub_00837CA0(); // 0x00688708
    ReportLineA(nullptr, 0, 0); // 0x00688784
    // ---- phase L_0068887C (lift block at 0x006888BA) ----
    sub_00680250(); // 0x006888BA
    // ---- phase L_006888BF (lift block at 0x006888C1) ----
    sub_006867C0(); // 0x006888C1
    // ---- phase L_006888F3 (lift block at 0x006888FA) ----
    sub_00677690(); // 0x006888FA
    sub_00688B30(); // 0x0068890D
    // ---- phase L_00688A0E (lift block at 0x00688A61) ----
    sub_008745D0(); // 0x00688A61
    sub_00410140(); // 0x00688A87
    sub_00410120(); // 0x00688AB4
}
// variant entry: tail B from L_00687D84.
// @lift 00687D80
// @this ebx
// @class clDrawKartObj
// @branches 79
// @indirect 33
// @delegated 0x4, 0x215, 0x219, 0x220, 0x26C..0x27C, 0x510, 0x534, 0x558, 0x57C, 0x808, 0x828..0x83C, 0x888, 0x88C, 0x8A4, 0x1128, 0x1140, 0x1144, 0x1160
// @delegatedGlobals 0x94677C, 0x992374, 0x995C20, 0x9CD3E8, 0xA176A0, 0xA176D8, 0xA17730, 0xA17740, 0xA17890, 0xA17DF8, 0xA17F38, 0xA18090, 0xEAF4B0, 0xEAF4CC, 0xEAF4D4
void clDrawKartObj::DrawVariantB()
{
    // ---- phase L_00687D84 (lift block at 0x00687E38) ----
    sub_00837920(); // 0x00687E38
    // ---- phase L_00687ED4 (lift block at 0x00687EF7) ----
    sub_008380C0(); // 0x00687EF7
    sub_005E3EB0(); // 0x00687F08
    sub_005E3EB0(); // 0x00687F1B
    // ---- phase L_00687F4B (lift block at 0x00687F54) ----
    sub_005E3EB0(); // 0x00687F54
    ReportLineA(nullptr, 0, 0); // 0x00687F6A
    // ---- phase L_006880FA (lift block at 0x00688108) ----
    sub_008F1BFA(); // 0x00688108
    sub_008F1C00(); // 0x0068811F
    // ---- phase L_006881C5 (lift block at 0x00688265) ----
    sub_004188E0(); // 0x00688265
    // ---- phase L_0068827A (lift block at 0x006882A3) ----
    sub_004188E0(); // 0x006882A3
    ReportLineA(nullptr, 0, 0); // 0x006882C9
    // ---- phase L_006884C2 (lift block at 0x006884EC) ----
    sub_00837BC0(); // 0x006884EC
    ReportLineA(nullptr, 0, 0); // 0x0068851E
    sub_004188E0(); // 0x0068866C
    sub_004188E0(); // 0x00688680
    sub_00837BC0(); // 0x006886A7
    sub_00410140(); // 0x006886B7
    // ---- phase L_006886F8 (lift block at 0x00688708) ----
    sub_00837CA0(); // 0x00688708
    ReportLineA(nullptr, 0, 0); // 0x00688784
    // ---- phase L_0068887C (lift block at 0x006888BA) ----
    sub_00680250(); // 0x006888BA
    // ---- phase L_006888BF (lift block at 0x006888C1) ----
    sub_006867C0(); // 0x006888C1
    // ---- phase L_006888F3 (lift block at 0x006888FA) ----
    sub_00677690(); // 0x006888FA
    sub_00688B30(); // 0x0068890D
    // ---- phase L_00688A0E (lift block at 0x00688A61) ----
    sub_008745D0(); // 0x00688A61
    sub_00410140(); // 0x00688A87
    sub_00410120(); // 0x00688AB4
}
// variant entry: tail B (identical twin of 00687D80).
// @lift 00687D84
// @this ebx
// @class clDrawKartObj
// @branches 79
// @indirect 33
// @delegated 0x4, 0x215, 0x219, 0x220, 0x26C..0x27C, 0x510, 0x534, 0x558, 0x57C, 0x808, 0x828..0x83C, 0x888, 0x88C, 0x8A4, 0x1128, 0x1140, 0x1144, 0x1160
// @delegatedGlobals 0x94677C, 0x992374, 0x995C20, 0x9CD3E8, 0xA176A0, 0xA176D8, 0xA17730, 0xA17740, 0xA17890, 0xA17DF8, 0xA17F38, 0xA18090, 0xEAF4B0, 0xEAF4CC, 0xEAF4D4
void clDrawKartObj::DrawVariantB2()
{
    // ---- phase L_00687D84 (lift block at 0x00687E38) ----
    sub_00837920(); // 0x00687E38
    // ---- phase L_00687ED4 (lift block at 0x00687EF7) ----
    sub_008380C0(); // 0x00687EF7
    sub_005E3EB0(); // 0x00687F08
    sub_005E3EB0(); // 0x00687F1B
    // ---- phase L_00687F4B (lift block at 0x00687F54) ----
    sub_005E3EB0(); // 0x00687F54
    ReportLineA(nullptr, 0, 0); // 0x00687F6A
    // ---- phase L_006880FA (lift block at 0x00688108) ----
    sub_008F1BFA(); // 0x00688108
    sub_008F1C00(); // 0x0068811F
    // ---- phase L_006881C5 (lift block at 0x00688265) ----
    sub_004188E0(); // 0x00688265
    // ---- phase L_0068827A (lift block at 0x006882A3) ----
    sub_004188E0(); // 0x006882A3
    ReportLineA(nullptr, 0, 0); // 0x006882C9
    // ---- phase L_006884C2 (lift block at 0x006884EC) ----
    sub_00837BC0(); // 0x006884EC
    ReportLineA(nullptr, 0, 0); // 0x0068851E
    sub_004188E0(); // 0x0068866C
    sub_004188E0(); // 0x00688680
    sub_00837BC0(); // 0x006886A7
    sub_00410140(); // 0x006886B7
    // ---- phase L_006886F8 (lift block at 0x00688708) ----
    sub_00837CA0(); // 0x00688708
    ReportLineA(nullptr, 0, 0); // 0x00688784
    // ---- phase L_0068887C (lift block at 0x006888BA) ----
    sub_00680250(); // 0x006888BA
    // ---- phase L_006888BF (lift block at 0x006888C1) ----
    sub_006867C0(); // 0x006888C1
    // ---- phase L_006888F3 (lift block at 0x006888FA) ----
    sub_00677690(); // 0x006888FA
    sub_00688B30(); // 0x0068890D
    // ---- phase L_00688A0E (lift block at 0x00688A61) ----
    sub_008745D0(); // 0x00688A61
    sub_00410140(); // 0x00688A87
    sub_00410120(); // 0x00688AB4
}
// variant entry: tail C from L_006880FA.
// @lift 006880FA
// @this ebx
// @class clDrawKartObj
// @branches 58
// @indirect 16
// @delegated 0x4, 0x215, 0x219, 0x220, 0x510, 0x534, 0x558, 0x57C, 0x808, 0x828..0x83C, 0x888, 0x88C, 0x8A4, 0x1128, 0x1140, 0x1144, 0x1160
// @delegatedGlobals 0x94677C, 0x992374, 0x995C20, 0x9CD3E8, 0xA176D8, 0xA17730, 0xA17740, 0xA17F38, 0xA18090, 0xEAF4B0, 0xEAF4CC, 0xEAF4D4
void clDrawKartObj::DrawVariantC()
{
    // ---- phase (entry) (lift block at 0x00688108) ----
    sub_008F1BFA(); // 0x00688108
    sub_008F1C00(); // 0x0068811F
    // ---- phase L_006881C5 (lift block at 0x00688265) ----
    sub_004188E0(); // 0x00688265
    // ---- phase L_0068827A (lift block at 0x006882A3) ----
    sub_004188E0(); // 0x006882A3
    ReportLineA(nullptr, 0, 0); // 0x006882C9
    // ---- phase L_006884C2 (lift block at 0x006884EC) ----
    sub_00837BC0(); // 0x006884EC
    ReportLineA(nullptr, 0, 0); // 0x0068851E
    sub_004188E0(); // 0x0068866C
    sub_004188E0(); // 0x00688680
    sub_00837BC0(); // 0x006886A7
    sub_00410140(); // 0x006886B7
    // ---- phase L_006886F8 (lift block at 0x00688708) ----
    sub_00837CA0(); // 0x00688708
    ReportLineA(nullptr, 0, 0); // 0x00688784
    // ---- phase L_0068887C (lift block at 0x006888BA) ----
    sub_00680250(); // 0x006888BA
    // ---- phase L_006888BF (lift block at 0x006888C1) ----
    sub_006867C0(); // 0x006888C1
    // ---- phase L_006888F3 (lift block at 0x006888FA) ----
    sub_00677690(); // 0x006888FA
    sub_00688B30(); // 0x0068890D
    // ---- phase L_00688A0E (lift block at 0x00688A61) ----
    sub_008745D0(); // 0x00688A61
    sub_00410140(); // 0x00688A87
    sub_00410120(); // 0x00688AB4
}
// 0x006830A0 - giant constructor of the draw-object composite. Original ABI:
// this at [ebp+8] (moved to EBX), a second parameter at [ebp+0xC]. The SEH
// frame (fs:[0], 0x8FE61E scope table, /GS cookie) is compiler scaffolding and
// is not reproduced.
//
// Flow: primary block initialisation (+0x4..+0x284, plus the extension blocks
// +0x4E0..+0x4F4, +0x588..+0x8A4, +0xAA8..+0xB24, +0x1128..+0x1160), two
// element arrays (ConstructArray), heap sub-objects (operator new + Memset +
// a clDrawKiteObj construction), interface registrations (0x00847AC0,
// 0x00806010) and two string registrations (BuildStringRaw). The object is at
// least 0x1164 bytes.
// @lift 006830A0
// @this ebx
// @class clDrawKartObj
// @branches 46
// @indirect 37
// @extra 0x0 (vtable store has no displacement)
// @delegated 0x4..0x214, 0x215, 0x219, 0x21C, 0x21D, 0x21E, 0x21F, 0x220..0x284, 0x4E0..0x4F4, 0x588..0x8A4, 0xAA8..0xB24, 0x1128..0x1160 (the ctor initialises the whole object as contiguous blocks; individual members inside the blocks are not established)
// @delegatedGlobals 0x625D90, 0x677290, 0x6772D0, 0x681200, 0x8FE61E, 0x943374, 0x943480, 0x9434CC, 0x943658, 0x94365C, 0x98BCD8, 0x992668, 0x995640, 0x995A80, 0x9C4894, 0x9C48BC, 0x9C48F8, 0x9CD418, 0x9CD4C4, 0xA10168, 0xA10178, 0xA17738, 0xA177D0, 0xA17BB0, 0xA57ABC, 0xA90A28, 0xA90ABC, 0xEAB8A0, 0xEAEE9C, 0xEAF02C (vtables, SEH scope table, CRT slots, /GS cookie, singleton pointers)
void clDrawKartObj::ConstructGiant(void *owner, void *param)
{
    (void)owner;
    (void)param;

    // vtable +0x0 = 0x009CD4C4 (stored without displacement; @extra 0x0).
    vtable = reinterpret_cast<void *>(0x009CD4C4);

    // ---- primary block +0x4..+0x284 -------------------------------------
    // The lifted sequence writes every dword of the block (floats zeroed,
    // matrices set to identity/scale, flag bytes +0x215/+0x219/+0x21C..+0x21F
    // cleared). The exact per-field values are the unsupported sub-block; the
    // extent is the delegated range above and the object map in the header.

    // ---- element arrays --------------------------------------------------
    ConstructArray(reinterpret_cast<char *>(this) + 0x588, 0x44, 2, nullptr); // 0x00683450
    ConstructArray(reinterpret_cast<char *>(this) + 0xAA8, 0x44, 2, nullptr); // 0x006838ED

    // ---- heap sub-objects ------------------------------------------------
    void *block = OperatorNew(0x2C);              // 0x00683AEF
    (void)block;
    sub_00681250();                              // 0x00683B06
    void *kite = OperatorNew(0x1E88);             // 0x00683C5B
    (void)kite;
    clDrawKiteObj_ctor();                        // 0x00683C6D

    // ---- interface registrations ----------------------------------------
    sub_00847AC0();                              // 0x00683D5D
    sub_00847AC0();                              // 0x00683D77
    Memset(nullptr, 0, 0);                       // 0x00683F03
    Memset(nullptr, 0, 0);                       // 0x00683F20
    sub_00847AC0();                              // 0x0068403A
    BuildStringRaw();                            // 0x00684113
    sub_00806010();                              // 0x00684128
    sub_00847AC0();                              // 0x00684147
    BuildStringRaw();                            // 0x00684242
    sub_00806010();                              // 0x00684257
    sub_00847AC0();                              // 0x00684279
    sub_00847AC0();                              // 0x00684391
    sub_0067FB10();                              // 0x00684491
    sub_006807C0();                              // 0x00684517
}
// 0x00681190 - initialise the 0x14-byte parameter block. Original ABI: this
// (the block) in EAX. field00 = 0xC, field04 = 8, field08 = 0, field0C = 0,
// field10 = [0x992668].
// @lift 00681190
// @this eax
// @class DrawParamBlock
// @branches 0
// @indirect 0
// @extra 0x0 (field00 is stored as [eax])
void DrawParamBlockInit(DrawParamBlock *block)
{
    block->field00 = 0xC;                    // +0x00
    block->field0C = 0.0f;                   // +0x0C
    block->field04 = 8;                     // +0x04
    block->field08 = 0;                     // +0x08
    block->field10 = g_kartScale;            // +0x10 = [0x992668]
}
// 0x00684750 - deleting destructor (slot 0) of clDrawKartObj. Original ABI:
// this in ECX (moved to ESI), delete flag on the stack; returns this.
// @lift 00684750
// @this esi
// @class clDrawKartObj
// @branches 1
// @indirect 1
void *clDrawKartObj::Release(bool deleteThis)
{
    DestroyKartBase(this);                  // 0x00684780
    if (deleteThis & 1) {
        g_liveBlockCount -= 1;
        g_free(this);
    }
    return this;
}
// 0x00684AC0 - child predicate: the selected child slot must be non-null and
// the child's draw-context object (when present) must report ready at vtable
// slot 7. Original ABI: this in EAX.
// @lift 00684AC0
// @this eax
// @class clDrawKartObj
// @branches 6
// @indirect 1
// @extra 0x894 (child array indexed by +0x8A4)
bool clDrawKartObj::CanDrawChild()
{
    clDrawObj *child = static_cast<clDrawObj *>(childArray894[childIndex8A4]);
    if (child->drawContext == nullptr)       // +0x0108
        return false;
    if (child->childSlotArray == nullptr)    // +0x0114
        return false;
    void *slot = (child->blendMode == 0)     // +0x012C
                     ? child->childSlotArray[child->childIndexA]   // +0x0124
                     : child->childSlotArray[child->childIndexB];  // +0x0128
    if (slot == nullptr)
        return false;
    void *context = *static_cast<void **>(child->drawContext);
    if (context != nullptr) {
        void **vt = *reinterpret_cast<void ***>(context);
        if (!reinterpret_cast<bool (*)(void *)>(vt[7])(context))   // +0x1C
            return false;
    }
    return true;
}
// 0x0068A1E0 - store the child state block into +0x240..+0x254 when the
// selected child slot accepts it (vtable slot 3). Original ABI: this in ESI,
// child index in EAX, source block in EDI (five dwords, first is a slot index
// where -1 means "the child's own active slot").
// @lift 0068A1E0
// @this esi
// @class clDrawKartObj
// @branches 4
// @indirect 1
// @extra 0x894 (child array indexed by the EAX argument)
void clDrawKartObj::SetChildState(u32 index, const u32 *source)
{
    // Local view of the child draw object (same bytes as clDrawObj; the names
    // are kept distinct so this function's field set stays its own).
    struct ChildView {
        u8 pad000[0x108];
        void *context108;                   // +0x108
        u8 pad10C[0x8];
        void **slotArray;                   // +0x114
        u8 pad118[0xC];
        s32 indexA;                         // +0x124
        s32 indexB;                         // +0x128
        s32 mode;                           // +0x12C
    };
    ChildView *child = static_cast<ChildView *>(childArray894[index]);
    void **slots = child->slotArray;         // +0x114
    u32 slotIndex = source[0];
    void *slot = reinterpret_cast<void *>(slots);
    if (slots != nullptr) {
        if (slotIndex == 0xFFFFFFFF) {
            slotIndex = (child->mode != 0) ? child->indexB   // +0x012C, +0x0128
                                          : child->indexA;  // +0x0124
        }
        slot = slots[slotIndex];
    }
    // The original dereferences the slot pointer even when it is null.
    void **vt = *reinterpret_cast<void ***>(slot);
    if (!reinterpret_cast<bool (*)(void *)>(vt[3])(slot))          // +0x0C
        return;
    field240 = source[0];                    // +0x0240
    field244 = source[1];                    // +0x0244
    field248 = source[2];                    // +0x0248
    field24C = static_cast<f32>(source[3]);  // +0x024C
    field250 = static_cast<f32>(source[4]);  // +0x0250
    field254 = 1;                           // +0x0254
}
// 0x00687510 - flush the +0x240..+0x254 state to the selected child through
// 0x0068D410, then clear the pending flag +0x254. Returns 0 in AL.
// Original ABI: this in ESI.
// @lift 00687510
// @this esi
// @class clDrawKartObj
// @branches 1
// @indirect 0
// @extra 0x894 (child array indexed by +0x8A4)
void clDrawKartObj::UpdateSlot()
{
    if (field254 != 0) {                    // +0x0254
        void *child = childArray894[childIndex8A4];
        DispatchSlotUpdate(child, field240, field244, field248,
                           field249, field24C, field250); // 0x0068D410
        field254 = 0;
    }
}
// 0x00682490 - for each of the 16 entries at +0x3BC: skip negative values and
// dispatch the entry through the draw context object at vtable slot 0x1F.
// Original ABI: object on the stack ([ebp+8]), one more argument ([ebp+0xC]).
// @lift 00682490
// @this ebx   (ebx = [ebp+8] at entry)
// @class clDrawKartObj
// @branches 3
// @indirect 1
// @extra 0x3BC (the array base is reached by lea; entries are [esi])
void clDrawKartObj::UpdateSlots3BC(void *arg)
{
    for (int i = 0; i < 0x10; ++i) {
        void *entry = slots3BC[i];           // +0x03BC
        if (static_cast<s32>(reinterpret_cast<intptr_t>(entry)) < 0)
            continue;
        void *context = *static_cast<void **>(drawContext);   // +0x0108
        if (context == nullptr)
            continue;
        void **vt = *reinterpret_cast<void ***>(context);
        reinterpret_cast<void (*)(void *, void *, void *)>(vt[0x1F])(
            context, entry, arg);           // +0x7C
    }
}
// 0x006824D0 - same loop over the 16 entries at +0x3FC.
// @lift 006824D0
// @this ebx   (ebx = [ebp+8] at entry)
// @class clDrawKartObj
// @branches 3
// @indirect 1
// @extra 0x3FC (the array base is reached by lea; entries are [esi])
void clDrawKartObj::UpdateSlots3FC(void *arg)
{
    for (int i = 0; i < 0x10; ++i) {
        void *entry = slots3FC[i];           // +0x03FC
        if (static_cast<s32>(reinterpret_cast<intptr_t>(entry)) < 0)
            continue;
        void *context = *static_cast<void **>(drawContext);   // +0x0108
        if (context == nullptr)
            continue;
        void **vt = *reinterpret_cast<void ***>(context);
        reinterpret_cast<void (*)(void *, void *, void *)>(vt[0x1F])(
            context, entry, arg);           // +0x7C
    }
}
// 0x0068B720 - release the +0x138 registry: report the module/line first,
// then release its three interface pointers through their vtables.
// Original ABI: this in [ebp+8] (moved to EBX); EDI is an incoming register
// value that is forwarded to every callee and to the report helper.
// @lift 0068B720
// @this ebx
// @class clDrawKartObj
// @branches 4
// @indirect 3
void clDrawKartObj::ReleaseRegistry(GuestPtr callerValue)
{
    KartRegistry *registry = static_cast<KartRegistry *>(registry138);  // +0x0138
    if (registry == nullptr)
        return;
    ReportLineA(g_kartModule, 0x1D7, static_cast<u32>(reinterpret_cast<uintptr_t>(callerValue))); // 0x008386E0
    if (registry->object0 != nullptr) {
        void **vt = *reinterpret_cast<void ***>(registry->object0);
        reinterpret_cast<void (*)(void *, GuestPtr)>(vt[0x3A])(registry->object0, callerValue); // +0xE8
    }
    if (registry->object4 != nullptr) {
        void **vt = *reinterpret_cast<void ***>(registry->object4);
        reinterpret_cast<void (*)(void *, GuestPtr)>(vt[0x3A])(registry->object4, callerValue); // +0xE8
    }
    if (registry->object8 != nullptr) {
        void **vt = *reinterpret_cast<void ***>(registry->object8);
        reinterpret_cast<void (*)(void *, GuestPtr)>(vt[0x17])(registry->object8, callerValue); // +0x5C
    }
}
// 0x00847CA0 - release the 0x228-byte draw context: free +0x1C, release
// +0x00/+0x04 through vtable slot 0x30, and +0x08 through slot 0 when the
// +0x19 flag is set. Original ABI: this in ESI.
// @lift 00847CA0
// @this esi
// @class DrawContext228
// @branches 5
// @indirect 4
// @extra 0x0 (the first member is accessed as [esi], no displacement)
void ReleaseDrawContext(DrawContext228 *context)
{
    if (context->block1C != nullptr) {       // +0x1C
        --g_liveBlockCount;
        g_free(context->block1C);
        context->block1C = nullptr;
    }
    if (context->object0 != nullptr) {       // +0x00
        void **vt = *reinterpret_cast<void ***>(context->object0);
        reinterpret_cast<void (*)(void *)>(vt[0x30])(context->object0); // +0xC0
        context->object0 = nullptr;
    }
    if (context->object4 != nullptr) {       // +0x04
        void **vt = *reinterpret_cast<void ***>(context->object4);
        reinterpret_cast<void (*)(void *)>(vt[0x30])(context->object4); // +0xC0
        context->object4 = nullptr;
    }
    if (context->flag19 != 0 && context->object8 != nullptr) {  // +0x19, +0x08
        void **vt = *reinterpret_cast<void ***>(context->object8);
        reinterpret_cast<void (*)(void *, int)>(vt[0])(context->object8, 1);
        context->object8 = nullptr;
    }
}
// 0x00687E84 - mid-entry of the flame update: decays +0x27C by delta *
// g_flameDecay and, once the value is <= g_flameThreshold, clears +0x27C and
// +0x280, then tail-jumps to 0x00687D84. Original ABI: this in EBX, float on
// the stack, no return frame of its own.
// @lift 00687E84
// @this ebx
// @class clDrawKartObj
// @branches 1
// @indirect 0
void clDrawKartObj::UpdateFlameDecay(f32 delta)
{
    f32 value = field27C - delta * static_cast<f32>(g_flameDecay); // +0x027C
    field27C = value;
    if (value <= static_cast<f32>(g_flameThreshold)) {    // 0x00A176A0
        field280 = 0;                                     // +0x0280
        field27C = 0.0f;
    }
    UpdateFlameMid(this);                                 // tail 0x00687D84
}
// 0x00689DB0 - updates the anchor of the flame child: picks the active child
// slot of the +0x8A4 selected kart child and, when the per-child flag table
// says the slot is live, pushes a five-dword state block through
// clDrawKartObj::SetChildState (0x0068A1E0).
// Original ABI: this in EAX (moved to ESI).
// @lift 00689DB0
// @this esi
// @class clDrawKartObj
// @branches 4
// @indirect 0
// @extra 0x894 (child array indexed with a scaled access)
void clDrawKartObj::UpdateFlameAnchor()
{
    struct ChildView {
        u8 pad000[0x124];
        s32 indexA;                           // +0x124
        s32 indexB;                           // +0x128
        s32 mode;                             // +0x12C
    };
    ChildView *child = static_cast<ChildView *>(childArray894[childIndex8A4]); // +0x0894, +0x08A4
    s32 selected = (child->mode == 1) ? child->indexB : child->indexA;
    if (selected != 1)
        return;
    u32 flag;
    if (childIndex8A4 == 0)
        flag = g_kartChildFlag0[field228];     // +0x0228, 0x00995620
    else
        flag = g_kartChildFlag[childIndex8A4]; // 0x009932AC

    if (flag == 0)
        return;
    u32 block[5];
    block[0] = 0;
    block[1] = 8;
    block[2] = 1;
    block[3] = 0;
    block[4] = static_cast<u32>(g_kartScale);  // [0x992668]
    SetChildState(flag, block);                // 0x0068A1E0
}
// 0x0074DBF0 - walks the tree rooted at [root+4] comparing the five-dword key
// at node+0x0C.. with the key array in ESI. Original ABI: root in EAX, key in
// ESI. Returns the last node visited in EAX and the candidate in ECX (a
// position search, not a plain lookup: a match also advances to node->next).
// @lift 0074DBF0
// @this ecx
// @class TreeNode
// @branches 8
// @indirect 0
// @extra 0x0, 0x4 (first node link and back link, read without displacement or through EAX)
TreeNode *FindTreeNode(void *root, const u32 *key)
{
    TreeNode *node = *reinterpret_cast<TreeNode **>(
        static_cast<u8 *>(*reinterpret_cast<void **>(static_cast<u8 *>(root) + 4)) + 4);
    u32 k0 = key[0];
    while (node->flag219 == 0) {
        if (node->key0 == k0 && node->key1 == key[1] && node->key2 == key[2] &&
            node->key3 == key[3] && node->key4 == key[4])
            break;
        s32 diff = static_cast<s32>(node->key4 - key[4]);
        if (diff < 0)
            node = node->left;
        else
            node = node->next;
    }
    return node;
}
// 0x0074E660 - adjusts a tree link: if the node is active, moves the link to
// its left child; otherwise walks the right/back links to the nearest active
// node. Original ABI: the link pointer in EAX, no stack arguments.
// @lift 0074E660
// @this ecx
// @class TreeNode
// @branches 8
// @indirect 0
// @extra 0x0 (node link read without displacement)
void AdjustTreeNodeLink(TreeNode **link)
{
    TreeNode *node = *link;
    if (node->flag219 != 0) {                  // +0x219
        *link = node->left;                   // +0x08
        return;
    }
    TreeNode *next = node->next;              // +0x00
    if (next->flag219 != 0) {
        TreeNode *left = next->left;          // +0x08
        while (left->flag219 == 0) {
            next = left;
            left = next->left;
        }
        *link = next;
        return;
    }
    TreeNode *prev = node->field04;           // +0x04
    while (prev->flag219 == 0 && *link == prev) {
        *link = prev;
        prev = prev->field04;
    }
    if ((*link)->flag219 == 0)
        *link = prev;
}
// 0x00682420 - forwards three context handles (+0x354/+0x358/+0x35C) to the
// +0x108 draw context slot 0x7C when each handle is non-negative and the
// context interface object exists. Original ABI: this in EAX (moved to ESI),
// one stack argument (ret 4).
// @lift 00682420
// @this esi
// @class clDrawKartObj
// @branches 6
// @indirect 3
void clDrawKartObj::DispatchContextHandles(GuestPtr arg)
{
    void *context = drawContext;                       // +0x0108
    if (field354 >= 0 && context != nullptr &&
        *static_cast<void **>(context) != nullptr) {
        void *object = *static_cast<void **>(context);
        void **vt = *reinterpret_cast<void ***>(object);
        reinterpret_cast<void (*)(void *, s32, GuestPtr)>(vt[0x7C / 4])(
            object, field354, arg);
    }
    if (field358 >= 0 && context != nullptr &&
        *static_cast<void **>(context) != nullptr) {
        void *object = *static_cast<void **>(context);
        void **vt = *reinterpret_cast<void ***>(object);
        reinterpret_cast<void (*)(void *, s32, GuestPtr)>(vt[0x7C / 4])(
            object, field358, arg);
    }
    if (field35C >= 0 && context != nullptr &&
        *static_cast<void **>(context) != nullptr) {
        void *object = *static_cast<void **>(context);
        void **vt = *reinterpret_cast<void ***>(object);
        reinterpret_cast<void (*)(void *, s32, GuestPtr)>(vt[0x7C / 4])(
            object, field35C, arg);
    }
}
// 0x00689650 - dispatches the +0x1160 registry: copies the selected child's
// final matrix and, by registry entry count, calls one of the registry
// updates. Original ABI: object at [ebp+8], argument at [ebp+0xC] (ret 8);
// the object arrives in EAX.
// @lift 00689650
// @this eax
// @class clDrawKartObj
// @branches 3
// @indirect 0
// @extra 0x894 (child array indexed with a scaled access)
// @delegatedGlobals 0xA57ABC
void clDrawKartObj::UpdateRegistryEntry(GuestPtr arg)
{
    void *registry = field1160;                        // +0x1160
    if (registry == nullptr)
        return;
    void *child = childArray894[childIndex8A4];        // +0x0894, +0x08A4
    mkdx::Mat4 matrix;
    mkdx::Memcpy(&matrix, static_cast<u8 *>(child) + 0xC4, 0x40); // final matrix
    s32 count = *static_cast<s32 *>(registry);          // +0x00
    if (count == 1) {
        UpdateRegistryEntryC(registry, &matrix, arg);   // 0x00680390
    } else if (count == 2) {
        UpdateRegistryEntryB(registry, arg);            // 0x00680F70
        UpdateRegistryEntryA(registry, static_cast<u8 *>(registry) + 0x52C, arg); // 0x00680570
    }
}
// 0x006867C0 - refreshes the +0x890 owner: when its +0x08 entry and the +0x04
// object exist, computes a scale from the object chain and marks the entry
// (+0x58 = 1.0 when the comparison is ordered); then updates the four
// 0xC-byte child entries. Original ABI: this in EDI.
// @lift 006867C0
// @this edi
// @class clDrawKartObj
// @branches 5
// @indirect 0
// @delegated 0x04 (matrixWorld base is used as an object pointer here)
void clDrawKartObj::UpdateEntryMatrix()
{
    void *owner = field890;                            // +0x0890
    if (owner == nullptr)
        return;
    void *entry = *reinterpret_cast<void **>(static_cast<u8 *>(owner) + 8);
    if (entry != nullptr) {
        void *object = *reinterpret_cast<void **>(
            reinterpret_cast<u8 *>(this) + 4);         // +0x04 (overlapping view)
        if (object != nullptr) {
            void *inner = *reinterpret_cast<void **>(static_cast<u8 *>(object) + 0xCC);
            void *primary = *reinterpret_cast<void **>(inner);
            void *handle = *reinterpret_cast<void **>(static_cast<u8 *>(primary) + 0x6C);
            f32 value = *reinterpret_cast<f32 *>(static_cast<u8 *>(handle) + 0x4E0)
                        * *reinterpret_cast<f32 *>(static_cast<u8 *>(primary) + 0x72C);
            value /= static_cast<f32>(g_entryDivisor);  // 0x00A17F90
            // x87 fcom with 1.0: only the ordered case stores, and it stores 1.0
            // (the computed value is compared, not kept).
            if (value == value)
                *reinterpret_cast<f32 *>(static_cast<u8 *>(entry) + 0x58) = 1.0f;
        }
    }
    for (s32 i = 0; i < 4; ++i)
        UpdateMatrixChildren(this, static_cast<u8 *>(owner) + 0xC + i * 0xC); // 0x006862C0
}
// 0x00688F30 - resets one 0x240-byte slot: releases the handle at +0x4FC
// through the argument interface (slot 0xB) and re-initialises two 4x4
// matrices with a single non-zero off-diagonal element. Original ABI: object
// at [ebp+8] (EBX), slot index in EAX (moved to ESI), interface in ECX (ret 4).
// @lift 00688F30
// @this ebx
// @class clDrawKartObj
// @branches 2
// @indirect 1
void ResetSlot(void *object, s32 index, void *arg)
{
    u8 *base = static_cast<u8 *>(object);
    if (arg != nullptr) {                              // ECX
        s32 *handle = reinterpret_cast<s32 *>(base + index * 0x24 + 0x4FC);
        if (*handle >= 0) {
            void **vt = *reinterpret_cast<void ***>(arg);
            reinterpret_cast<void (*)(void *, s32)>(vt[0x2C / 4])(arg, *handle);
            *handle = -1;
        }
    }
    u8 *slot = base + index * 0x40;
    f32 *m0 = reinterpret_cast<f32 *>(slot + 0x14);
    f32 *m1 = reinterpret_cast<f32 *>(slot + 0x114);
    for (int i = 0; i < 16; ++i) {
        m0[i] = (i % 5 == 0) ? 1.0f : 0.0f;
        m1[i] = (i % 5 == 0) ? 1.0f : 0.0f;
    }
    m0[13] = g_slotDefault;                           // 0x00A177D0
    m1[13] = g_slotDefault;
}
// 0x006872F0 - releases the two heap arrays of a PointerPair: each element of
// the first array is released through vtable slot 0, then both arrays are
// freed and the count is cleared. Original ABI: pair at [ebp+8], count
// pointer at [ebp+0xC].
// @lift 006872F0
// @this ebx
// @class PointerPair
// @branches 7
// @indirect 4
// @extra 0x0 (first array read without displacement)
void ReleasePointerPair(PointerPair *pair, s32 *count)
{
    void **array = pair->array0;                       // +0x00
    if (array == nullptr)
        return;
    for (s32 i = 0; i < *count; ++i) {
        void *element = array[i];
        if (element != nullptr) {
            void **vt = *reinterpret_cast<void ***>(element);
            reinterpret_cast<void (*)(void *, int)>(vt[0])(element, 1);
            array[i] = nullptr;
        }
    }
    if (pair->array0 != nullptr) {
        g_liveBlockCount -= 1;
        g_free(pair->array0);
        pair->array0 = nullptr;
    }
    if (pair->array4 != nullptr) {
        g_liveBlockCount -= 1;
        g_free(pair->array4);
        pair->array4 = nullptr;
    }
    *count = 0;
}
// 0x00769860 - releases a KartEntryBlock: four interface pointers at
// +0x44..+0x54 are released through slot 2, then the 4 x 0xC array at +0x10
// is destroyed. Original ABI: object at [ebp+8] (ret 4).
// @lift 00769860
// @this esi
// @class KartEntryBlock
// @branches 4
// @indirect 4
// @extra 0x10 (the 4 x 0xC array base is reached through lea)
// @delegatedGlobals 0xA57ABC
void ReleaseEntryBlock(KartEntryBlock *block)
{
    block->field04 = nullptr;                         // +0x04
    block->field08 = nullptr;                         // +0x08
    void *entry = block->field44;                      // +0x44
    if (entry != nullptr) {
        void *iface = *reinterpret_cast<void **>(entry);
        void **vt = *reinterpret_cast<void ***>(iface);
        reinterpret_cast<void (*)(void *)>(vt[2])(entry);
        block->field44 = nullptr;
    }
    entry = block->field4C;                            // +0x4C
    if (entry != nullptr) {
        void *iface = *reinterpret_cast<void **>(entry);
        void **vt = *reinterpret_cast<void ***>(iface);
        reinterpret_cast<void (*)(void *)>(vt[2])(entry);
        block->field4C = nullptr;
        block->field48 = nullptr;                      // +0x48
    }
    entry = block->field50;                            // +0x50
    if (entry != nullptr) {
        void *iface = *reinterpret_cast<void **>(entry);
        void **vt = *reinterpret_cast<void ***>(iface);
        reinterpret_cast<void (*)(void *)>(vt[2])(entry);
        block->field50 = nullptr;
    }
    entry = block->field54;                            // +0x54
    if (entry != nullptr) {
        void *iface = *reinterpret_cast<void **>(entry);
        void **vt = *reinterpret_cast<void ***>(iface);
        reinterpret_cast<void (*)(void *)>(vt[2])(entry);
        block->field54 = nullptr;
    }
    DestroyArray(block->field10, 0xC, 4, DestroyEntry6C); // +0x10, 0x008C69E3
}
}
