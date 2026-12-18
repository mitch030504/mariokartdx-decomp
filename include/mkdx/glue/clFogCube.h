// ---------------------------------------------------------------------------
// clFogCube.h - reconstructed glue sources, group "clFogCube"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 11 functions
//
// Every declaration carries the guest VA in its comment; the corresponding
// lifted body is kept under lift/<VA>.c of the batch directory. This is a
// source reconstruction, not a drop-in replacement.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/glue/externals.h"
#include "mkdx/glue/model.h"

namespace mkdx {
namespace glue {

// Owner type in the validated type corpus: clFogCube

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x01  (field_001)
//   +0x02  (field_002)
//   +0x03  (field_003)
//   +0x04  (id)
//   +0x08  (has_source_entry)
//   +0x0C  (fog_0c)
//   +0x10  (fog_10)
//   +0x12
//   +0x13
//   +0x14  (fog_14)
//   +0x15
//   +0x18  (fog_18)
//   +0x19
//   +0x1C  (fog_1c)
//   +0x20  (fog_20)
//   +0x24  (_reserved_0024)
//   +0x28
//   +0x2C
//   +0x30
//   +0x34
//   +0x35
//   +0x38
//   +0x3C
//   +0x40  (field_040)
//   +0x44  (_reserved_0044)
//   +0x48
//   +0x4C  (field_04C)
//   +0x50  (_reserved_0050)
//   +0x54
//   +0x58
//   +0x5C
//   +0x60
//   +0x64
//   +0x68
//   +0x6C
//   +0x70
//   +0x71
//   +0x74
//   +0x78
//   +0x7C
//   +0x80
//   +0x84
//   +0x88
//   +0x8C
//   +0x90
//   +0x94
//   +0x98
//   +0x9C
//   +0xA0
//   +0xA4
//   +0xA8
//   +0xAC
//   +0xB0
//   +0xB4
//   +0xB8
//   +0xBC
//   +0xC0
//   +0xC4
//   +0xC8
//   +0xCC
//   +0xD0
//   +0xD4
//   +0xD8
//   +0xD9
//   +0xDC
//   +0xE0
//   +0xE4
//   +0xE8
//   +0xEC
//   +0xF0
//   +0xF4
//   +0xF8
//   +0xFC
//   +0x100
//   +0x104
//   +0x108
//   +0x10C
//   +0x110
//   +0x114
//   +0x118
//   +0x11C
//   +0x120
//   +0x124
//   +0x128
//   +0x12C
//   +0x130
//   +0x134
//   +0x138
//   +0x13C
//   +0x140
//   +0x141
//   +0x144
//   +0x148
//   +0x14C
//   +0x150
//   +0x154
//   +0x158
//   +0x15C
//   +0x160
//   +0x164
//   +0x168
//   +0x16C
//   +0x170
//   +0x174
//   +0x178
//   +0x17C
//   +0x180
//   +0x184
//   +0x188
//   +0x18C
//   +0x190
//   +0x194
//   +0x198
//   +0x19C
//   +0x1A0
//   +0x1A4
//   +0x1A8
//   +0x1A9
//   +0x240
//   +0x244
//   +0x480
//   +0x484
//   +0x4D4
//   +0x4D8
//   +0x2554
//   +0x2580
//   +0x2584
//   +0x2588
//   +0x258C
//   +0x2590
//   +0x2594
//   +0x2598
//   +0x259C
//   +0x2618
//   +0x261C
//   +0x2620
//   +0x2624
//   +0x2628
//   +0x262C
//   +0x2630
//   +0x2634
//   +0x2638
//   +0x263C
//   +0x2640
//   +0x2650
//   +0x2658
//   +0x265C
//   +0x267C
//   +0x450C
//   +0x5E60
//   +0x5EB4
//   +0x5EB8
//   +0x5EBC
//   +0x5EC0
//   +0x5EC4
//   +0x5EC8
//   +0x5ECC
//   +0x5ED4
//   +0x5EFC
//   +0x5F00
//   +0x5F04
//   +0x5F08
//   +0x5F0C
//   +0x5F10
//   +0xC77BC
//   +0xFFFFFFEC
//   +0xFFFFFFF0
//   +0xFFFFFFF4
//   +0xFFFFFFF8
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943180; // 0x00943180
extern uint32_t g_009431C0; // 0x009431C0
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_009434B8; // 0x009434B8
extern uint32_t g_009D7158; // 0x009D7158
extern uint32_t g_009D7159; // 0x009D7159
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00A8F5F4; // 0x00A8F5F4
extern uint32_t g_00A9F364; // 0x00A9F364
extern uint32_t g_00A9F368; // 0x00A9F368
extern uint32_t g_00A9F36C; // 0x00A9F36C
extern uint32_t g_00A9F370; // 0x00A9F370
extern uint32_t g_00EAD0B0; // 0x00EAD0B0
extern uint32_t g_00EAD0B8; // 0x00EAD0B8
extern uint32_t g_00EAD0BC; // 0x00EAD0BC
extern uint32_t g_00EAEE20; // 0x00EAEE20
extern uint32_t g_00EAEE24; // 0x00EAEE24
extern uint32_t g_00EAEE80; // 0x00EAEE80
extern uint32_t g_00EAEE84; // 0x00EAEE84
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EAFC10; // 0x00EAFC10
extern uint32_t g_00EAFC14; // 0x00EAFC14
extern uint32_t g_00EAFC18; // 0x00EAFC18
extern uint32_t g_00EAFC1C; // 0x00EAFC1C
extern uint32_t g_00EAFC68; // 0x00EAFC68
extern uint32_t g_00EAFC6C; // 0x00EAFC6C
extern uint32_t g_00EAFC70; // 0x00EAFC70
extern uint32_t g_00EAFC74; // 0x00EAFC74
extern uint32_t g_00EAFC78; // 0x00EAFC78
extern uint32_t g_00EAFC7C; // 0x00EAFC7C
extern uint32_t g_00EAFCC0; // 0x00EAFCC0
extern uint32_t g_00EAFCC4; // 0x00EAFCC4
extern uint32_t g_00EAFCC8; // 0x00EAFCC8
extern uint32_t g_00EAFCCC; // 0x00EAFCCC
extern uint32_t g_00EAFCD0; // 0x00EAFCD0
extern uint32_t g_00EAFCD4; // 0x00EAFCD4
extern uint32_t g_00EB8288; // 0x00EB8288
extern uint32_t g_00EB828C; // 0x00EB828C
extern uint32_t g_00EB8290; // 0x00EB8290
extern uint32_t g_00EB8294; // 0x00EB8294
extern uint32_t g_00EB8298; // 0x00EB8298
extern uint32_t g_00EB829C; // 0x00EB829C
extern uint32_t g_00EB82A0; // 0x00EB82A0
extern uint32_t g_00EB82A4; // 0x00EB82A4
extern uint32_t g_00EB82A8; // 0x00EB82A8
extern uint32_t g_00EB82AC; // 0x00EB82AC
extern uint32_t g_00EB82B0; // 0x00EB82B0
extern uint32_t g_00EB82B4; // 0x00EB82B4
extern uint32_t g_00EB82B8; // 0x00EB82B8
extern uint32_t g_00EB82BC; // 0x00EB82BC
extern uint32_t g_00EB82C0; // 0x00EB82C0
extern uint32_t g_00EB82C4; // 0x00EB82C4
extern uint32_t g_00EB82C8; // 0x00EB82C8
extern uint32_t g_00EB82CC; // 0x00EB82CC
extern uint32_t g_00EB82D0; // 0x00EB82D0
extern uint32_t g_00EB82D4; // 0x00EB82D4
extern uint32_t g_00EB82D8; // 0x00EB82D8
extern uint32_t g_00EB82DC; // 0x00EB82DC
extern uint32_t g_00EB82E0; // 0x00EB82E0
extern uint32_t g_00EB82E4; // 0x00EB82E4
extern uint32_t g_00EB82E8; // 0x00EB82E8
extern uint32_t g_00EB82EC; // 0x00EB82EC
extern uint32_t g_00EB82ED; // 0x00EB82ED
extern uint32_t g_00EB82F0; // 0x00EB82F0
extern uint32_t g_00EB82F4; // 0x00EB82F4
extern uint32_t g_00EB82F8; // 0x00EB82F8
extern uint32_t g_00EB82FC; // 0x00EB82FC
extern uint32_t g_00EB8300; // 0x00EB8300
extern uint32_t g_00EB8304; // 0x00EB8304
extern uint32_t g_00EB8308; // 0x00EB8308
extern uint32_t g_00EB830C; // 0x00EB830C
extern uint32_t g_00EB8310; // 0x00EB8310
extern uint32_t g_00EB8314; // 0x00EB8314
extern uint32_t g_00EB8318; // 0x00EB8318
extern uint32_t g_00EB831C; // 0x00EB831C
extern uint32_t g_00EB8320; // 0x00EB8320
extern uint32_t g_00EB8324; // 0x00EB8324
extern uint32_t g_00EB8328; // 0x00EB8328
extern uint32_t g_00EB832C; // 0x00EB832C
extern uint32_t g_00EB8330; // 0x00EB8330
extern uint32_t g_00EB8334; // 0x00EB8334
extern uint32_t g_00EB8338; // 0x00EB8338
extern uint32_t g_00EB833C; // 0x00EB833C
extern uint32_t g_00EB8340; // 0x00EB8340
extern uint32_t g_00EB8344; // 0x00EB8344
extern uint32_t g_00EB8348; // 0x00EB8348
extern uint32_t g_00EB834C; // 0x00EB834C
extern uint32_t g_00EB8350; // 0x00EB8350
extern uint32_t g_00EB8354; // 0x00EB8354
extern uint32_t g_00EB8355; // 0x00EB8355
extern uint32_t g_00EB8358; // 0x00EB8358
extern uint32_t g_00EB835C; // 0x00EB835C
extern uint32_t g_00EB8360; // 0x00EB8360
extern uint32_t g_00EB8364; // 0x00EB8364
extern uint32_t g_00EB8368; // 0x00EB8368
extern uint32_t g_00EB836C; // 0x00EB836C
extern uint32_t g_00EB8370; // 0x00EB8370
extern uint32_t g_00EB8374; // 0x00EB8374
extern uint32_t g_00EB8378; // 0x00EB8378
extern uint32_t g_00EB837C; // 0x00EB837C
extern uint32_t g_00EB8380; // 0x00EB8380
extern uint32_t g_00EB8384; // 0x00EB8384
extern uint32_t g_00EB8388; // 0x00EB8388
extern uint32_t g_00EB838C; // 0x00EB838C
extern uint32_t g_00EB8390; // 0x00EB8390
extern uint32_t g_00EB8394; // 0x00EB8394
extern uint32_t g_00EB8398; // 0x00EB8398
extern uint32_t g_00EB839C; // 0x00EB839C
extern uint32_t g_00EB83A0; // 0x00EB83A0
extern uint32_t g_00EB83A4; // 0x00EB83A4
extern uint32_t g_00EB83A8; // 0x00EB83A8
extern uint32_t g_00EB83AC; // 0x00EB83AC
extern uint32_t g_00EB83B0; // 0x00EB83B0
extern uint32_t g_00EB83B4; // 0x00EB83B4
extern uint32_t g_00EB83B8; // 0x00EB83B8
extern uint32_t g_00EB83BC; // 0x00EB83BC
extern uint32_t g_00EB83BD; // 0x00EB83BD
extern uint32_t g_00EB83C0; // 0x00EB83C0
extern uint32_t g_00EB83C4; // 0x00EB83C4
extern uint32_t g_00EB83C8; // 0x00EB83C8
extern uint32_t g_00EB83CC; // 0x00EB83CC
extern uint32_t g_00EB83D0; // 0x00EB83D0
extern uint32_t g_00EB83D4; // 0x00EB83D4
extern uint32_t g_00EB83D8; // 0x00EB83D8
extern uint32_t g_00EB83DC; // 0x00EB83DC
extern uint32_t g_00EB83E0; // 0x00EB83E0
extern uint32_t g_00EB83E4; // 0x00EB83E4
extern uint32_t g_00EB83E8; // 0x00EB83E8
extern uint32_t g_00EB83EC; // 0x00EB83EC
extern uint32_t g_00EB83F0; // 0x00EB83F0
extern uint32_t g_00EB83F4; // 0x00EB83F4
extern uint32_t g_00EB83F8; // 0x00EB83F8
extern uint32_t g_00EB83FC; // 0x00EB83FC
extern uint32_t g_00EB8400; // 0x00EB8400
extern uint32_t g_00EB8404; // 0x00EB8404
extern uint32_t g_00EB8408; // 0x00EB8408
extern uint32_t g_00EB840C; // 0x00EB840C
extern uint32_t g_00EB8410; // 0x00EB8410
extern uint32_t g_00EB8414; // 0x00EB8414
extern uint32_t g_00EB8418; // 0x00EB8418
extern uint32_t g_00EB841C; // 0x00EB841C
extern uint32_t g_00EB8420; // 0x00EB8420
extern uint32_t g_00EB8424; // 0x00EB8424
extern uint32_t g_00EB8425; // 0x00EB8425
extern uint32_t g_00EC29D4; // 0x00EC29D4

// Reconstructed functions.
uint32_t sub_0068D8E0(uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t sub_0068D960(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_0068DC40(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t sub_0068E0B0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t clFogCube__update(uint32_t self);
uint32_t sub_0068FB90(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
double clFogCube__dtor_delete_009D7178();
uint32_t clFogCube__dtor_009D7178(uint32_t self, uint32_t a0);
uint32_t clFogCube__member_0068FE90();
uint32_t clFogCube__member_0073E0B0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8);
uint32_t clFogCube__destroy(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7);

} // namespace glue
} // namespace mkdx
