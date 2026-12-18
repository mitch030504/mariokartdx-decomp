// ---------------------------------------------------------------------------
// clHudManager.h - the clHudManager container constructed by 0x006A3640.
//
// RTTI clHudManager, vtable 0x009DA314 (7 slots), base xelib::clTaskBase,
// exact allocation 0xF5C (`push 0xF5C` in 0x007480E0). Layout follows the
// validated type corpus (docs/validation/RE/types/full-1141/mkdx_types.h,
// mkdx_cl_hud_manager); only the members this pass's reconstruction touches
// are declared, with their guest byte offsets.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"
#include "mkdx/core/clTaskBase.h"

namespace mkdx {

struct clHudManager : clTaskBase {
    u8 nameBuf[0x10];     // +0x1C  MSVC std::string SSO buffer
    u32 nameLen;         // +0x2C
    u32 nameCap;         // +0x30
    u32 listNode38;      // +0x38
    u32 listNode3C;      // +0x3C
    u32 listNode40;      // +0x40
    s32 flags44;         // +0x44  init 0x101
    s32 field48;         // +0x48
    s32 field4C;         // +0x4C
    s32 field50;         // +0x50
    s32 field54;         // +0x54
    u8 flag58;           // +0x58
    s32 field5C;         // +0x5C
    u32 ownedPtr64;      // +0x64
    s32 field68;         // +0x68
    s32 field6C;         // +0x6C
    s32 field70;         // +0x70
    s32 index74;         // +0x74  init -1
    s32 field78;         // +0x78
    s32 hudState;        // +0x7C
    s32 field80;         // +0x80
    s32 field88;         // +0x88
    u32 field8C;         // +0x8C
    u32 field90;         // +0x90
    s32 field94;         // +0x94
    s32 field98;         // +0x98
    s32 field9C;         // +0x9C
    s32 fieldA0;         // +0xA0
    u32 fieldA4;         // +0xA4
    u32 fieldA8;         // +0xA8
    u32 fieldAC;         // +0xAC
    u32 fieldB0;         // +0xB0
    s32 fieldB4;         // +0xB4
    s32 fieldB8;         // +0xB8
    u32 allocPtr1AC;     // +0x1AC
    u32 allocPtr1B0;     // +0x1B0
    u32 allocPtr1B4;     // +0x1B4
    u32 ownedPtr1B8;     // +0x1B8
    s32 field1BC;        // +0x1BC
    s32 field1C0;        // +0x1C0
    s32 field1C4;        // +0x1C4
    u8 flag1C8;          // +0x1C8
    s32 field1CC;        // +0x1CC
    s32 field630;        // +0x630
    s32 field634;        // +0x634
    s32 field958;        // +0x958
    s32 field95C;        // +0x95C
    s32 field960;        // +0x960
    u32 ownedPtr964;     // +0x964
    s32 field968;        // +0x968
    s32 field96C;        // +0x96C
    u32 byteFlags970;    // +0x970  init 0x01010101
    u32 byteFlags974;    // +0x974  init 0x01010101
    u16 field978;        // +0x978
    u8 flag97A;          // +0x97A
    float float984;      // +0x984
    u8 flag988;          // +0x988
    float float98C;      // +0x98C
    u8 flag990;          // +0x990
    s32 fieldD5C;        // +0xD5C
    s32 fieldD60;        // +0xD60
    u16 fieldDBC;        // +0xDBC  init 1
    u8 flagDBE;          // +0xDBE
    s32 fieldDC0;        // +0xDC0
    u8 flagDC4;          // +0xDC4
    float floatDC8;      // +0xDC8
    float floatDCC;      // +0xDCC
    float floatDD0;      // +0xDD0
    float floatDD4;      // +0xDD4
    float floatDD8;      // +0xDD8
    s32 fieldDDC;        // +0xDDC
    s32 fieldDE0;        // +0xDE0
    s32 fieldDE4;        // +0xDE4
    s32 fieldDE8;        // +0xDE8
    u32 ownedPtrDEC;     // +0xDEC
    u32 ownedPtrDF0;     // +0xDF0
    s32 fieldDF4;        // +0xDF4
    u8 flagDF8;          // +0xDF8  init 1
    s32 fieldDFC;        // +0xDFC
    u8 flagF00;          // +0xF00
    u32 ownedPtrF04;     // +0xF04
    u32 ownedPtrF08;     // +0xF08
    s32 fieldF0C;        // +0xF0C
    u32 ownedPtrF10;     // +0xF10
    u32 ownedPtrF14;     // +0xF14
    u32 ownedPtrF18;     // +0xF18
    u32 ownedPtrF1C;     // +0xF1C
    u32 ownedPtrF20;     // +0xF20
    u32 ownedPtrF24;     // +0xF24
    s32 fieldF28;        // +0xF28
    u32 byteFlagsF2C;    // +0xF2C  init 0x01010101
    u16 fieldF30;        // +0xF30  init 0x101
    u8 flagF32;          // +0xF32  init 1
    s32 fieldF34;        // +0xF34
    s32 fieldF38;        // +0xF38
    u32 ownedPtrF3C;     // +0xF3C
    u8 flagF40;          // +0xF40  init 1

    clHudManager *Init_9DA314(void *mem); // 0x006A3640 (ret 4)
};

// Callees of 0x006A3640 reconstructed outside this batch.
void Sub6B6F20(void *obj);     // 0x006B6F20
void Sub6B4AA0(void *obj);     // 0x006B4AA0
void Sub6B58C0(void *obj);     // 0x006B58C0
void Sub6BC4C0(void *obj);     // 0x006BC4C0
void Sub6A2550(void *obj);     // 0x006A2550
void Sub798230(void *out, void *manager);     // 0x00798230
void Sub798A60(void *out, void *manager);     // 0x00798A60
void Sub797810(u32 a, u32 b, u32 c, void *out, void *manager); // 0x00797810
void Sub887110();             // 0x00887110
void Sub606C50();             // 0x00606C50
void Sub4B9EB0(void *owner, u32 obj); // 0x004B9EB0
void Sub4B8AB0();             // 0x004B8AB0
u32 Sub77A830(void *obj);      // 0x0077A830
u32 Sub781630(void *obj);      // 0x00781630
u32 Sub6BD880(void *obj);      // 0x006BD880
u32 Sub6C5470(void *obj);      // 0x006C5470
void Sub6C9A10(void *obj);     // 0x006C9A10
u32 Sub6B28F0(void *obj);      // 0x006B28F0
u32 Sub6C5C90(void *obj);      // 0x006C5C90

} // namespace mkdx
