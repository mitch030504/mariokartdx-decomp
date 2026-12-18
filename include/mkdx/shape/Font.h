// Font.h - B10-shape chunk B fragment (Font group).
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
//
// Layout view: every member carries its guest offset as `// +0xNN`. This is a
// byte-layout view, not a real struct: members are named by offset because no
// evidence establishes a semantic name for most of them. Roles that are
// directly visible in the lift are described as LIKELY in the comment.
// Members of secondary objects carry their own prefix (src_, glyph_, sub_)
// so a source line can never be mistaken for a member of Font by the checker.
#pragma once
#include <cstdint>
#include "mkdx/shape/Common.h"
namespace mkdx {
typedef uintptr_t (*GuestFn0)();
typedef uintptr_t (*GuestFn1)(uintptr_t);
typedef uintptr_t (*GuestFn2)(uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn3)(uintptr_t, uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn4)(uintptr_t, uintptr_t, uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn5)(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn6)(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn7)(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn8)(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn9)(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn10)(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn11)(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn12)(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn13)(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn14)(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn15)(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn16)(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
// The Font object (vtable 0xA14C94, see the vslot symbols of the group).
struct Font {
    uint32_t field_00; // +0x00 vptr (0x00A14C94)
    uint32_t field_04; // +0x04 LIKELY render/update context pointer
    uint32_t field_08; // +0x08 LIKELY secondary context pointer
    uint8_t field_0C; // +0x0C flag tested by the update helpers

    uint16_t field_18; // +0x18 first element of the int16 table (see 004C45D0)
    uint8_t pad_1A[0x0E];
    uint32_t field_28; // +0x28 pointer released by the deleting destructors
    uint8_t pad_2C[0x0C];
    uint32_t field_38; // +0x38 sub-object vptr (0xA15D30)
    uint8_t pad_3C[0x4];
    // +0x40..0x48: Font.cpp reads this run byte by byte (field_40..field_47);
    // B10-shape-contB modelled one dword here.  The byte view wins because it
    // is the .cpp that survived the merge.
    uint8_t field_40; // +0x40
    uint8_t field_41; // +0x41
    uint8_t field_42; // +0x42
    uint8_t field_43; // +0x43
    uint8_t field_44; // +0x44
    uint8_t field_45; // +0x45
    uint8_t field_46; // +0x46
    uint8_t field_47; // +0x47
    uint8_t pad_48[0x20];
    uint32_t field_68; // +0x68 sub-object vptr (0xA15C54/0xA15CAC)
    uint8_t pad_6C[0x2C];
    uint8_t field_98; // +0x98 done flag: the update helpers skip when non-zero and store their result here
    uint32_t field_9C; // +0x9C element count
    uint32_t field_A4; // +0xA4 array count
    uint32_t field_A8; // +0xA8 array base
    uint32_t field_AC; // +0xAC parallel array base
    uint32_t field_B0; // +0xB0 ring capacity
    uint32_t field_B4; // +0xB4 ring write cursor
    uint32_t field_B8; // +0xB8 scratch counter
    uint32_t field_BC; // +0xBC ring read cursor
    uint32_t field_C0; // +0xC0 record array base (0x164-byte records)
    uint32_t field_C4; // +0xC4 parallel record array base (0xE4-byte records)
    uint32_t field_C8; // +0xC8 index array
    uint32_t field_CC; // +0xCC glyph table count
    float field_D4; // +0xD4 fractional advance accumulator
    uint8_t field_D9; // +0xD9 LIKELY "advance applied" flag
    float field_DC; // +0xDC last delta time
    uint32_t field_E0; // +0xE0 LIKELY glyph/quad descriptor pointer
    float field_E4; // +0xE4 LIKELY scale factor
    float field_E8; // +0xE8 matrix row (see 004CEA20/004CEC30)
    float field_EC; // +0xEC matrix row
    float field_F0; // +0xF0 matrix row
    float field_F4; // +0xF4 matrix row
    float field_F8; // +0xF8 matrix row
    float field_FC; // +0xFC matrix row
    float field_110; // +0x110 accumulated time
    uint8_t field_114; // +0x114 LIKELY "primed" flag
    float field_118; // +0x118 last delta time

    static uint32_t helper_Font_008ED470(uint32_t); // 008ED470
    uint32_t field_1C; // +0x1C
    uint32_t field_30; // +0x30
    uint32_t field_34; // +0x34
    uint32_t field_3C; // +0x3C
    uint32_t field_48; // +0x48
    uint32_t field_50; // +0x50
    uint32_t field_5C; // +0x5C
    uint32_t field_60; // +0x60
    uint32_t field_64; // +0x64
    uint32_t field_78; // +0x78
    uint32_t field_88; // +0x88
    uint8_t field_D8; // +0xD8
    uint8_t field_DA; // +0xDA
    uint8_t field_120; // +0x120
    float field_124; // +0x124
    uint8_t field_130; // +0x130
    uint32_t field_134; // +0x134
    uint32_t field_138; // +0x138
    uint32_t field_D0; // +0xD0
    uint32_t field_10; // +0x10
    uint32_t field_14; // +0x14
    uint32_t field_4C; // +0x4C
    uint32_t field_54; // +0x54
    uint32_t field_58; // +0x58
    uint32_t field_74; // +0x74
    uint32_t field_7C; // +0x7C
    uint32_t field_80; // +0x80
    uint32_t field_8C; // +0x8C
    uint32_t field_100; // +0x100
};
extern uint32_t g_A14C94; // 0xA14C94
extern uint32_t g_A176C8; // 0xA176C8
extern uint32_t g_A58AB8; // 0xA58AB8
extern uint32_t g_A8CFE4; // 0xA8CFE4
template <typename... A> uint32_t table_dispatch_008E9360(A...);
template <typename... A> uint32_t Font__helper_008DD560(A...);
template <typename... A> uint32_t wrss(A...);
template <typename... A> uint32_t nf_add(A...);
template <typename... A> uint32_t Font_helper_Font_008ED470(A...);
uint32_t Font__member_008884E0(Font *self);
void Font__dtor_00A14C94(Font *self);
void Font__vtable_init_008922B0(Font *self);
uint32_t Font__helper_008D8BC0();
uint32_t Font__helper_008D8CA0();
uint32_t Font__helper_008D8D80();
uint32_t Font__vslot158_00A14C94(Font *self);
uint32_t Font__vslot186_00A14C94(Font *self);
uint32_t Font__vslot180_00A14C94();
uint32_t Font__vslot175_00A14C94(Font *self);
uint32_t Font__vslot174_00A14C94();
uint32_t Font__vslot172_00A14C94(Font *self, uint32_t arg0);
uint32_t Font__vslot155_00A14C94(Font *self);
void Font__vslot207_00A14C94();
uint32_t Font__vslot206_00A14C94(Font *self, uint32_t arg1, uint32_t arg2);
uint32_t Font__vslot205_00A14C94(Font *self, uint32_t arg1, uint32_t arg2);
uint32_t Font__vslot204_00A14C94(Font *self);
uint32_t Font__vslot170_00A14C94(Font *self, uint32_t arg0);
uint32_t Font__vslot162_00A14C94();
uint32_t Font__vslot161_00A14C94(Font *self, uint32_t arg0);
uint32_t Font__vslot160_00A14C94(Font *self, uint32_t arg0);
uint32_t Font__vslot198_00A14C94(uint32_t arg0);
uint32_t Font__vslot197_00A14C94(Font *self, uint32_t arg0);
uint32_t Font__vslot159_00A14C94(Font *self);
uint32_t Font__vslot113_00A14C94(Font *self);
uint32_t Font__vslot151_00A14C94(Font *self, uint32_t arg0);
uint32_t Font__vslot149_00A14C94(Font *self, uint32_t arg0);
void Font__vslot147_00A14C94();
void Font__vslot112_00A14C94(Font *self);
uint32_t Font__vslot64_00A14C94();
void Font__vslot63_00A14C94();
uint32_t Font__vslot62_00A14C94();
uint32_t Font__vslot61_00A14C94();
void Font__vslot60_00A14C94();
void Font__vslot59_00A14C94();
uint32_t Font__vslot58_00A14C94();
void Font__vslot57_00A14C94();
uint32_t Font__vslot56_00A14C94();
uint32_t Font__vslot55_00A14C94();
uint32_t Font__vslot54_00A14C94();
uint32_t Font__vslot53_00A14C94();
uint32_t Font__vslot52_00A14C94();
uint32_t Font__vslot51_00A14C94();
uint32_t Font__vslot50_00A14C94();
uint32_t Font__vslot49_00A14C94();
uint32_t Font__vslot48_00A14C94();
uint32_t Font__vslot47_00A14C94();
uint32_t Font__vslot46_00A14C94();
uint32_t Font__vslot45_00A14C94();
uint32_t Font__vslot44_00A14C94();
uint32_t Font__vslot43_00A14C94();
uint32_t Font__vslot42_00A14C94();
uint32_t Font__vslot41_00A14C94();
uint32_t Font__vslot40_00A14C94();
uint32_t Font__vslot39_00A14C94();
uint32_t Font__vslot38_00A14C94();
uint32_t Font__vslot37_00A14C94();
uint32_t Font__vslot36_00A14C94();
uint32_t Font__vslot31_00A14C94(Font *self);
uint32_t Font__vslot30_00A14C94();
uint32_t Font__vslot109_00A14C94(Font *self);
uint32_t Font__vslot107_00A14C94(Font *self);
uint32_t Font__vslot105_00A14C94(Font *self);
uint32_t Font__vslot103_00A14C94(Font *self);
uint32_t Font__vslot101_00A14C94(Font *self);
uint32_t Font__vslot100_00A14C94(Font *self, uint32_t arg0, uint32_t arg1);
uint32_t Font__vslot98_00A14C94(Font *self);
uint32_t Font__vslot96_00A14C94(Font *self);
uint32_t Font__vslot94_00A14C94(Font *self);
uint32_t Font__vslot92_00A14C94(Font *self);
uint32_t Font__vslot90_00A14C94(Font *self);
void Font__vslot89_00A14C94();
uint32_t Font__vslot35_00A14C94(Font *self);
uint32_t Font__vslot88_00A14C94();
uint32_t Font__vslot87_00A14C94();
uint32_t Font__vslot83_00A14C94();
uint32_t Font__vslot82_00A14C94();
uint32_t Font__vslot81_00A14C94();
uint32_t Font__vslot80_00A14C94();
uint32_t Font__vslot79_00A14C94();
uint32_t Font__vslot78_00A14C94();
uint32_t Font__vslot76_00A14C94();
uint32_t Font__vslot75_00A14C94();
uint32_t Font__vslot74_00A14C94();
uint32_t Font__vslot73_00A14C94();
uint32_t Font__vslot72_00A14C94();
uint32_t Font__vslot70_00A14C94();
uint32_t Font__vslot69_00A14C94();
uint32_t Font__vslot71_00A14C94();
uint32_t Font__vslot68_00A14C94();
uint32_t Font__vslot67_00A14C94();
uint32_t Font__vslot66_00A14C94();
uint32_t Font__vslot65_00A14C94();
uint32_t Font__vslot146_00A14C94(Font *self, uint32_t arg0);
uint32_t Font__vslot143_00A14C94(Font *self);
void Font__vslot142_00A14C94();
void Font__vslot141_00A14C94();
uint32_t Font__vslot140_00A14C94(Font *self);
uint32_t Font__vslot138_00A14C94();
uint32_t Font__vslot133_00A14C94(Font *self);
uint32_t Font__vslot131_00A14C94(uint32_t arg0);
uint32_t Font__vslot120_00A14C94();
uint32_t Font__vslot119_00A14C94(Font *self, uint32_t arg0);
uint32_t Font__vslot118_00A14C94(Font *self, uint32_t arg0);
uint32_t Font__vslot117_00A14C94(Font *self);
uint32_t Font__vslot115_00A14C94(Font *self);
uint32_t table_dispatch_008EA7B0(Font *self);
uint32_t Font__helper_008EBAA0();
uint32_t Font__vslot28_00A14C94();
uint32_t Font__vslot27_00A14C94();
uint32_t Font__vslot25_00A14C94();
uint32_t Font__vslot24_00A14C94();
// 0x164-byte per-glyph record (layout view; only touched members named).
struct FontGlyph {
    uint32_t glyph_00; // +0x00 LIKELY vptr/descriptor
    uint8_t pad_04[0x3C];
    float glyph_40; // +0x40
    float glyph_44; // +0x44
    float glyph_48; // +0x48
    float glyph_4C; // +0x4C
    uint8_t pad_50[0x40];
    float glyph_90; // +0x90
    float glyph_94; // +0x94
    float glyph_98; // +0x98
    float glyph_9C; // +0x9C
    uint32_t glyph_A0; // +0xA0 owner/source pointer
    uint8_t pad_A4[0x2C];
    uint32_t glyph_B4; // +0xB4
    uint32_t glyph_B8; // +0xB8
    uint32_t glyph_BC; // +0xBC
    uint32_t glyph_C0; // +0xC0
    uint8_t pad_C4[0x4];
    uint32_t glyph_C8; // +0xC8
    uint32_t glyph_CC; // +0xCC
    uint32_t glyph_D0; // +0xD0
    uint32_t glyph_D4; // +0xD4
    uint32_t glyph_D8; // +0xD8
    uint32_t glyph_DC; // +0xDC
    uint32_t glyph_E0; // +0xE0 descriptor pointer
    uint8_t glyph_E4; // +0xE4 visible flag
    uint8_t pad_E5[3];
    uint32_t glyph_E8; // +0xE8
    uint32_t glyph_EC; // +0xEC
    uint32_t glyph_F0; // +0xF0
    uint32_t glyph_F4; // +0xF4
    uint8_t pad_F8[0x6C];
    uint32_t glyph_C4; // +0xC4
};
// 0xE4-byte parallel record.
struct FontQuad {
    uint8_t pad_00[0xC8];
    float quad_C8; // +0xC8
    float quad_CC; // +0xCC
    float quad_D0; // +0xD0
    float quad_D4; // +0xD4
};
// Layout view of the object behind the 0x8E3xxx/0x8E4xxx interface slots
// (ecx-based vtable object; member names carry the slot_ prefix).
struct FontSlot {
    uint32_t slot_00; // +0x00 vptr
    uint32_t slot_04; // +0x04
    uint32_t slot_08; // +0x08
    uint8_t pad_0C[0x18];
    uint32_t slot_24; // +0x24
    uint32_t slot_28; // +0x28
    uint8_t slot_2C; // +0x2C
    uint8_t pad_2D[3];
    uint32_t slot_30; // +0x30 backend object
    uint32_t slot_34; // +0x34
    uint32_t slot_38; // +0x38
    uint32_t slot_3C; // +0x3C
    uint32_t slot_40; // +0x40
    uint8_t slot_41; // +0x41
    uint8_t slot_42; // +0x42
    uint8_t slot_43; // +0x43
    uint8_t slot_44; // +0x44
    uint8_t slot_45; // +0x45
    uint8_t slot_46; // +0x46
    uint8_t pad_47;
    uint32_t slot_48; // +0x48
    uint32_t slot_4C; // +0x4C dirty flags
    uint32_t slot_50; // +0x50
    uint32_t slot_54; // +0x54
    uint8_t slot_55; // +0x55
    uint8_t pad_56;
    uint8_t slot_57; // +0x57
    float slot_58; // +0x58
    uint8_t slot_59; // +0x59
    uint8_t pad_5A[2];
    uint32_t slot_5C; // +0x5C
    uint32_t slot_60; // +0x60
    uint32_t slot_64; // +0x64
    uint8_t slot_68; // +0x68
    uint8_t pad_69[0x0F];
    uint32_t slot_78; // +0x78
    uint32_t slot_7C; // +0x7C
    uint32_t slot_80; // +0x80
    uint8_t pad_84[0x10];
    uint32_t slot_94; // +0x94
    uint32_t slot_98; // +0x98
    uint8_t pad_9C[8];
    uint32_t slot_A4; // +0xA4
    uint32_t slot_AC; // +0xAC
    uint32_t slot_B0; // +0xB0
    uint32_t slot_B4; // +0xB4
    uint32_t slot_B8; // +0xB8
    uint32_t slot_BC; // +0xBC
    uint32_t slot_C8; // +0xC8
    uint32_t slot_CC; // +0xCC
    uint32_t slot_D0; // +0xD0
    uint32_t slot_D4; // +0xD4
    uint8_t pad_D8b[0x3C];
    uint32_t slot_114; // +0x114
    uint8_t pad_D8[8];
    float slot_E0; // +0xE0
    float slot_E4; // +0xE4
    float slot_E8; // +0xE8
    float slot_EC; // +0xEC
    uint8_t pad_F0[0x30];
    uint8_t slot_120; // +0x120
    uint8_t pad_121;
    uint8_t slot_122; // +0x122
    uint8_t pad_123[0x15];
    uint32_t slot_138; // +0x138
    uint32_t slot_0C; // +0x0C
    uint32_t slot_10; // +0x10
    uint8_t slot_68b; // +0x68 low byte (byte store in 008E7F70)
    uint32_t slot_BCb; // +0xBC
    uint32_t slot_20; // +0x20
    uint8_t slot_D9; // +0xD9
    uint8_t slot_DB; // +0xDB
    uint32_t slot_DC; // +0xDC
    uint32_t slot_178; // +0x178
    uint32_t slot_244; // +0x244
    uint32_t slot_248; // +0x248
    uint32_t slot_24C; // +0x24C
    uint32_t slot_250; // +0x250
    uint32_t slot_25C; // +0x25C
    uint32_t slot_360; // +0x360
    uint32_t slot_14; // +0x14
};
// Owner object reached through FontGlyph::glyph_E0.
struct FontOwner {
    uint8_t pad_00[0xE8];
    float own_E8; // +0xE8
    float own_EC; // +0xEC
    float own_F0; // +0xF0
    float own_F4; // +0xF4
};
// Source object passed to the update helpers.
struct FontSource {
    uint8_t pad_00[0x18];
    float src_delta; // +0x18 delta time
    uint8_t pad_1C[4];
    uint8_t src_flag; // +0x20 LIKELY "interpolate" flag
    uint8_t pad_21[0xC3];
    float src_speed; // +0xE4 LIKELY speed/scale
};
// Opaque sub-object reached through Font::field_C0 in 004C32A0 (a different
// object than Font; only the touched tail members are named).
struct FontSubObject {
    uint8_t pad_00[0xD0];
    uint32_t sub_D0; // +0xD0
    uint32_t sub_D4; // +0xD4
    uint32_t sub_D8; // +0xD8
    uint32_t sub_DC; // +0xDC
};
// ---------------------------------------------------------------------------
// Group functions referenced across this fragment (defined in this file or in
// the rest of the Font group; each VA is in MAPPING.tsv).
// ---------------------------------------------------------------------------
void Font__helper_004C2B40(Font *, FontSource *); // 004C2B40
uint32_t Font__helper_004C2C70(Font *, uint32_t); // 004C2C70
void Font__helper_004C32A0(Font *, Font *); // 004C32A0
uint8_t Font__helper_004C3820(Font *); // 004C3820
void Font__glyph_quad_004C4410(Font *, uint32_t, uint32_t, FontGlyph *); // 004C4410
uint32_t vfx_matrix_batch_004C4520(uint32_t, uint32_t *, Font *, uint32_t, uint32_t); // 004C4520
void Font__helper_004C45D0(Font *); // 004C45D0
void Font__helper_004C4CA0(Font *, FontSource *); // 004C4CA0
void Font__helper_004C4F40(Font *, FontSource *); // 004C4F40
void Font__helper_004C5120(Font *, FontSource *); // 004C5120
void Font__helper_004C51E0(Font *, FontSource *); // 004C51E0
void Font__helper_004C5320(Font *, FontSource *); // 004C5320
void Font__helper_004CB6D0(Font *, FontSource *); // 004CB6D0
uint32_t Font__helper_004CB820(Font *, uint32_t); // 004CB820
void Font__helper_004CBE90(Font *, Font *); // 004CBE90
uint8_t Font__helper_004CC230(Font *); // 004CC230
void Font__helper_004CEA20(Font *, FontSource *); // 004CEA20
void Font__helper_004CEC30(Font *, FontSource *); // 004CEC30
uint32_t vfx__helper_004CEE70(Font *, FontSource *); // 004CEE70
uint32_t vfx_curve_billboard_004CEFF0(Font *, FontSource *); // 004CEFF0
uint8_t array30_check_all_004CF1C0(Font *); // 004CF1C0
void vfx__helper_004CF220(Font *); // 004CF220
uint8_t Font__helper_004D7B50(uint32_t, uint32_t); // 004D7B50
uint32_t Font__helper_00512790(uint32_t, uint32_t, uint32_t); // 00512790 (ctx, ctx2, entry)
uint32_t Font__helper_008EDD50(uint32_t, uint32_t *); // 008EDD50
uint32_t Font__helper_008EDEF0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t *); // 008EDEF0
uint32_t Font__helper_008EDFA0(uint32_t, uint32_t, uint32_t, uint32_t *); // 008EDFA0
uint32_t Font__helper_008EE0C0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t *); // 008EE0C0
uint32_t Font__helper_008EE170(uint32_t, uint32_t, uint32_t, uint32_t *); // 008EE170
uint32_t audio_registry_find_008ECEA0(uint32_t); // 008ECEA0
uint32_t msg_null_008ED7A0(uint32_t, uint32_t *); // 008ED7A0
uint32_t msg_null_008ED820(uint32_t, uint32_t *); // 008ED820
    namespace boot {
 uint32_t global_hook_dispatch(uint32_t); 
    }
    namespace crt {
 void *memset(void *, int, uint32_t); 
 uint32_t alias_0050F1C0_004D79E0(uint32_t, uint32_t *, Font *, uint32_t, uint32_t); 
 uint32_t alias_005054C0_004D71F0(uint32_t, uint32_t *, Font *, uint32_t, uint32_t); 
template <typename... A> uint32_t alias_004DEC10_004D4B70(A...);
template <typename... A> uint32_t ftol2(A...);
    }
uint32_t crt_memset(void *, int, uint32_t); // flattened registry alias of crt::memset (008C6F7E)
uint32_t effect__helper_004D6DF0(Font *); // 004D6DF0
uint32_t Font__helper_004D0EB0(Font *); // 004D0EB0
void Font__helper_004D0F70(Font *); // 004D0F70
uint32_t Font__helper_004D10C0(Font *); // 004D10C0
void Font__helper_004D1140(Font *); // 004D1140
void Font__helper_004D14E0(Font *, Font *); // 004D14E0
void Font__helper_004D16C0(Font *); // 004D16C0
void Font__helper_004D1880(Font *, Font *); // 004D1880
void Font__helper_004D1C00(Font *); // 004D1C00
void Font__helper_004D1D50(Font *); // 004D1D50
void Font__helper_004D23C0(Font *); // 004D23C0
void Font__helper_004D2760(Font *); // 004D2760
uint8_t Font__helper_004D28C0(Font *); // 004D28C0
void Font__helper_004D2A80(Font *); // 004D2A80
uint32_t Font__helper_004D2BD0(Font *); // 004D2BD0
void Font__helper_004D3240(Font *); // 004D3240
uint32_t parallel_array_insert_0x80_004D5F90(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t); // 004D5F90
uint32_t fpu_record_sort_004F5EB0(uint32_t, uint32_t, uint32_t, float, float, float, float, float); // 004F5EB0
uint32_t Font__glyph_batch_004D70E0(Font *, uint32_t, uint32_t, uint32_t); // 004D70E0
uint32_t vfx_hash_table_register_range_004D6EE0(Font *, uint32_t, uint32_t); // 004D6EE0
uint32_t vfx_hash_table_register_range_004D77E0(Font *, uint32_t, uint32_t); // 004D77E0
uint32_t vfx_type_update_kernel_004DB830(uint32_t, uint32_t *, uint32_t); // 004DB830
uint32_t vfx_type_update_kernel_004DB9A0(uint32_t, uint32_t *, uint32_t); // 004DB9A0
uint32_t Font__helper_004D77E0(Font *, uint32_t, uint32_t); // 004D77E0
uint32_t network__member_004DBEE0(uint32_t, uint32_t, uint32_t, uint32_t); // 004DBEE0
uint8_t Font__state_predicate_005D3350(uint32_t, uint32_t, uint32_t, uint32_t); // 005D3350
uint8_t Font__helper_005D33C0(uint32_t, uint32_t, uint32_t, uint32_t); // 005D33C0
uint8_t Font__state_predicate_005D36B0(uint32_t, uint32_t, uint32_t, uint32_t); // 005D36B0
uint8_t Font__helper_005D3720(uint32_t, uint32_t, uint32_t, uint32_t); // 005D3720
uint32_t Font__glyph_batch_004D79E0(uint32_t, uint32_t *, Font *, uint32_t, uint32_t); // 004D79E0
uint32_t clFileSaveSystem__member_004DBEE0(uint32_t, uint32_t, uint32_t, uint32_t); // 004DBEE0
uint32_t vfx_type_update_kernel_004DBFD0(uint32_t, uint32_t *, uint32_t); // 004DBFD0
uint32_t vfx_type_update_kernel_004DC140(uint32_t, uint32_t *, uint32_t); // 004DC140
uint32_t Font__helper_008E5720(uint32_t); // 008E5720
uint32_t race__member_008E3590(uint32_t); // 008E3590
uint32_t Font__helper_008E4D00(uint32_t); // 008E4D00
    namespace race {
 uint32_t member_008E3590(uint32_t); 
    }
uint32_t clTaskBase__member_008D9050(uint32_t, uint32_t, uint32_t, uint32_t); // 008D9050
uint32_t audio_stream_format_parse_008D8850(uint32_t, uint32_t, uint32_t); // 008D8850
uint32_t clNBGPGNAppInfo__member_008D8970(uint32_t, uint32_t, uint32_t); // 008D8970
uint32_t Font__helper_008D8BC0(uint32_t, uint32_t, uint32_t); // 008D8BC0
uint32_t Font__helper_008D8CA0(uint32_t, uint32_t, uint32_t); // 008D8CA0
uint32_t Font__helper_008D8D80(uint32_t, uint32_t, uint32_t); // 008D8D80
template <typename... A> uint32_t Font__glyph_quad_004D4A60(A...);
template <typename... A> uint32_t Font__helper_004C3650(A...);
template <typename... A> uint32_t Font__helper_004C3C50(A...);
template <typename... A> uint32_t Quad__helper_0089A410(A...);
template <typename... A> uint32_t UpdateInfo__helper_004C4210(A...);
template <typename... A> uint32_t UpdateInfo__helper_004C6AA0(A...);
template <typename... A> uint32_t effect__member_004D35E0(A...);
template <typename... A> uint32_t ftol2(A...);
template <typename... A> uint32_t geometry_query_leaf(A...);
template <typename... A> uint32_t mat4x3_identity_fill(A...);
template <typename... A> uint32_t network__member_004D4CE0(A...);
template <typename... A> uint32_t network__member_004DB740(A...);
template <typename... A> uint32_t network__member_008A5270(A...);
template <typename... A> uint32_t render_basis_from_three_vec3(A...);
template <typename... A> uint32_t vfx_hash_table_register_range_004D4860(A...);
template <typename... A> uint32_t vfx_matrix_batch_kernel_004C85D0(A...);
template <typename... A> uint32_t vfx_type_update_kernel_004C48E0(A...);
template <typename... A> uint32_t vfx_type_update_kernel_004C4A40(A...);
template <typename... A> uint32_t vfx_type_update_kernel_004D4DD0(A...);
template <typename... A> uint32_t vfx_type_update_kernel_004D4F40(A...);
    namespace effect {
template <typename... A> uint32_t vfx_matrix_batch_kernel_004C85D0(A...);
    }
    namespace math {
template <typename... A> uint32_t geometry_query_leaf(A...);
    }
template <typename... A> uint32_t Font__helper_008ED710(A...);
template <typename... A> uint32_t Font__helper_008ED980(A...);
template <typename... A> uint32_t Font__helper_008ED9F0(A...);
template <typename... A> uint32_t Font__helper_008EDA50(A...);
template <typename... A> uint32_t Font__helper_008ED8A0(A...);
template <typename... A> uint32_t msg_null_008ED600(A...);
template <typename... A> uint32_t msg_null_008ED690(A...);
template <typename... A> uint32_t nus3_resolve_named_bus_008EDCA0(A...);
extern double g_A176A0; // 0xA176A0
}
