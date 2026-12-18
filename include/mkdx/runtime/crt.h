// ---------------------------------------------------------------------------
// crt.h - reconstructed runtime sources, group "crt"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 1744 functions
//
// Every declaration carries the guest VA in its comment; the corresponding
// lifted body is kept under lift/<VA>.c of the batch directory. This is a
// source reconstruction, not a drop-in replacement.
// ---------------------------------------------------------------------------
#pragma once
#include "mkdx/runtime/externals.h"
#include "mkdx/runtime/model.h"
namespace mkdx {
    namespace runtime {
// Guest globals referenced by this group (image addresses).
extern uint32_t g_00000000; // 0x00000000
extern uint32_t g_00000001; // 0x00000001
extern uint32_t g_00000002; // 0x00000002
extern uint32_t g_00000003; // 0x00000003
extern uint32_t g_00000004; // 0x00000004
extern uint32_t g_00000005; // 0x00000005
extern uint32_t g_00000006; // 0x00000006
extern uint32_t g_00000007; // 0x00000007
extern uint32_t g_00000008; // 0x00000008
extern uint32_t g_0000000C; // 0x0000000C
extern uint32_t g_00000010; // 0x00000010
extern uint32_t g_00000014; // 0x00000014
extern uint32_t g_00000018; // 0x00000018
extern uint32_t g_0000001C; // 0x0000001C
extern uint32_t g_00000020; // 0x00000020
extern uint32_t g_00000024; // 0x00000024
extern uint32_t g_00000028; // 0x00000028
extern uint32_t g_0000002C; // 0x0000002C
extern uint32_t g_00000030; // 0x00000030
extern uint32_t g_00000036; // 0x00000036
extern uint32_t g_00000108; // 0x00000108
extern uint32_t g_00000134; // 0x00000134
extern uint32_t g_000005A8; // 0x000005A8
extern uint32_t g_000005AC; // 0x000005AC
extern uint32_t g_00001000; // 0x00001000
extern uint32_t g_00400000; // 0x00400000
extern uint32_t g_0040003C; // 0x0040003C
extern uint32_t g_00943030; // 0x00943030
extern uint32_t g_00943048; // 0x00943048
extern uint32_t g_0094304C; // 0x0094304C
extern uint32_t g_00943050; // 0x00943050
extern uint32_t g_00943054; // 0x00943054
extern uint32_t g_00943060; // 0x00943060
extern uint32_t g_00943064; // 0x00943064
extern uint32_t g_00943068; // 0x00943068
extern uint32_t g_00943070; // 0x00943070
extern uint32_t g_00943074; // 0x00943074
extern uint32_t g_00943078; // 0x00943078
extern uint32_t g_0094307C; // 0x0094307C
extern uint32_t g_00943080; // 0x00943080
extern uint32_t g_00943090; // 0x00943090
extern uint32_t g_00943094; // 0x00943094
extern uint32_t g_00943098; // 0x00943098
extern uint32_t g_0094309C; // 0x0094309C
extern uint32_t g_009430A4; // 0x009430A4
extern uint32_t g_009430A8; // 0x009430A8
extern uint32_t g_009430AC; // 0x009430AC
extern uint32_t g_009430B0; // 0x009430B0
extern uint32_t g_009430B4; // 0x009430B4
extern uint32_t g_009430C0; // 0x009430C0
extern uint32_t g_009430DC; // 0x009430DC
extern uint32_t g_009430E0; // 0x009430E0
extern uint32_t g_009430E8; // 0x009430E8
extern uint32_t g_009430EC; // 0x009430EC
extern uint32_t g_009430F4; // 0x009430F4
extern uint32_t g_009430F8; // 0x009430F8
extern uint32_t g_00943108; // 0x00943108
extern uint32_t g_0094310C; // 0x0094310C
extern uint32_t g_00943118; // 0x00943118
extern uint32_t g_0094311C; // 0x0094311C
extern uint32_t g_00943140; // 0x00943140
extern uint32_t g_0094315C; // 0x0094315C
extern uint32_t g_0094316C; // 0x0094316C
extern uint32_t g_00943170; // 0x00943170
extern uint32_t g_00943174; // 0x00943174
extern uint32_t g_00943178; // 0x00943178
extern uint32_t g_0094317C; // 0x0094317C
extern uint32_t g_00943180; // 0x00943180
extern uint32_t g_00943184; // 0x00943184
extern uint32_t g_00943190; // 0x00943190
extern uint32_t g_0094319C; // 0x0094319C
extern uint32_t g_009431A0; // 0x009431A0
extern uint32_t g_009431A4; // 0x009431A4
extern uint32_t g_009431A8; // 0x009431A8
extern uint32_t g_009431AC; // 0x009431AC
extern uint32_t g_009431B0; // 0x009431B0
extern uint32_t g_009431B4; // 0x009431B4
extern uint32_t g_009431C0; // 0x009431C0
extern uint32_t g_009431C4; // 0x009431C4
extern uint32_t g_009431C8; // 0x009431C8
extern uint32_t g_009431CC; // 0x009431CC
extern uint32_t g_009431D0; // 0x009431D0
extern uint32_t g_009431D4; // 0x009431D4
extern uint32_t g_009431DC; // 0x009431DC
extern uint32_t g_009431E0; // 0x009431E0
extern uint32_t g_009431EC; // 0x009431EC
extern uint32_t g_009431F0; // 0x009431F0
extern uint32_t g_009431F4; // 0x009431F4
extern uint32_t g_009431F8; // 0x009431F8
extern uint32_t g_00943214; // 0x00943214
extern uint32_t g_00943224; // 0x00943224
extern uint32_t g_00943228; // 0x00943228
extern uint32_t g_0094322C; // 0x0094322C
extern uint32_t g_00943230; // 0x00943230
extern uint32_t g_00943234; // 0x00943234
extern uint32_t g_00943238; // 0x00943238
extern uint32_t g_0094323C; // 0x0094323C
extern uint32_t g_00943240; // 0x00943240
extern uint32_t g_00943244; // 0x00943244
extern uint32_t g_00943248; // 0x00943248
extern uint32_t g_0094324C; // 0x0094324C
extern uint32_t g_00943250; // 0x00943250
extern uint32_t g_00943254; // 0x00943254
extern uint32_t g_00943258; // 0x00943258
extern uint32_t g_0094325C; // 0x0094325C
extern uint32_t g_00943260; // 0x00943260
extern uint32_t g_00943264; // 0x00943264
extern uint32_t g_00943268; // 0x00943268
extern uint32_t g_0094326C; // 0x0094326C
extern uint32_t g_00943270; // 0x00943270
extern uint32_t g_00943274; // 0x00943274
extern uint32_t g_00943278; // 0x00943278
extern uint32_t g_0094327C; // 0x0094327C
extern uint32_t g_00943280; // 0x00943280
extern uint32_t g_00943284; // 0x00943284
extern uint32_t g_00943288; // 0x00943288
extern uint32_t g_0094328C; // 0x0094328C
extern uint32_t g_00943290; // 0x00943290
extern uint32_t g_00943294; // 0x00943294
extern uint32_t g_00943298; // 0x00943298
extern uint32_t g_0094329C; // 0x0094329C
extern uint32_t g_009432A0; // 0x009432A0
extern uint32_t g_009432A4; // 0x009432A4
extern uint32_t g_009432A8; // 0x009432A8
extern uint32_t g_009432AC; // 0x009432AC
extern uint32_t g_009432B0; // 0x009432B0
extern uint32_t g_009432B4; // 0x009432B4
extern uint32_t g_009432B8; // 0x009432B8
extern uint32_t g_009432BC; // 0x009432BC
extern uint32_t g_009432C0; // 0x009432C0
extern uint32_t g_009432C4; // 0x009432C4
extern uint32_t g_009432C8; // 0x009432C8
extern uint32_t g_009432CC; // 0x009432CC
extern uint32_t g_009432D0; // 0x009432D0
extern uint32_t g_009432D4; // 0x009432D4
extern uint32_t g_009432D8; // 0x009432D8
extern uint32_t g_009432DC; // 0x009432DC
extern uint32_t g_009432E0; // 0x009432E0
extern uint32_t g_009432E4; // 0x009432E4
extern uint32_t g_009432E8; // 0x009432E8
extern uint32_t g_009432F0; // 0x009432F0
extern uint32_t g_009432F4; // 0x009432F4
extern uint32_t g_009432F8; // 0x009432F8
extern uint32_t g_009432FC; // 0x009432FC
extern uint32_t g_0094330C; // 0x0094330C
extern uint32_t g_00943314; // 0x00943314
extern uint32_t g_00943320; // 0x00943320
extern uint32_t g_00943328; // 0x00943328
extern uint32_t g_0094332C; // 0x0094332C
extern uint32_t g_00943330; // 0x00943330
extern uint32_t g_00943334; // 0x00943334
extern uint32_t g_0094333C; // 0x0094333C
extern uint32_t g_00943340; // 0x00943340
extern uint32_t g_00943344; // 0x00943344
extern uint32_t g_0094334C; // 0x0094334C
extern uint32_t g_00943350; // 0x00943350
extern uint32_t g_00943354; // 0x00943354
extern uint32_t g_00943358; // 0x00943358
extern uint32_t g_0094335C; // 0x0094335C
extern uint32_t g_00943360; // 0x00943360
extern uint32_t g_00943368; // 0x00943368
extern uint32_t g_0094336C; // 0x0094336C
extern uint32_t g_00943370; // 0x00943370
extern uint32_t g_00943374; // 0x00943374
extern uint32_t g_00943378; // 0x00943378
extern uint32_t g_0094337C; // 0x0094337C
extern uint32_t g_00943380; // 0x00943380
extern uint32_t g_00943388; // 0x00943388
extern uint32_t g_00943390; // 0x00943390
extern uint32_t g_00943394; // 0x00943394
extern uint32_t g_00943398; // 0x00943398
extern uint32_t g_009433A0; // 0x009433A0
extern uint32_t g_009433A4; // 0x009433A4
extern uint32_t g_009433A8; // 0x009433A8
extern uint32_t g_009433AC; // 0x009433AC
extern uint32_t g_009433B0; // 0x009433B0
extern uint32_t g_009433B4; // 0x009433B4
extern uint32_t g_009433B8; // 0x009433B8
extern uint32_t g_009433BC; // 0x009433BC
extern uint32_t g_009433D4; // 0x009433D4
extern uint32_t g_009433D8; // 0x009433D8
extern uint32_t g_009433DC; // 0x009433DC
extern uint32_t g_009433E0; // 0x009433E0
extern uint32_t g_009433E4; // 0x009433E4
extern uint32_t g_009433E8; // 0x009433E8
extern uint32_t g_009433EC; // 0x009433EC
extern uint32_t g_009433F0; // 0x009433F0
extern uint32_t g_009433F4; // 0x009433F4
extern uint32_t g_009433F8; // 0x009433F8
extern uint32_t g_00943434; // 0x00943434
extern uint32_t g_00943438; // 0x00943438
extern uint32_t g_00943440; // 0x00943440
extern uint32_t g_00943444; // 0x00943444
extern uint32_t g_00943448; // 0x00943448
extern uint32_t g_0094344C; // 0x0094344C
extern uint32_t g_00943454; // 0x00943454
extern uint32_t g_00943464; // 0x00943464
extern uint32_t g_00943468; // 0x00943468
extern uint32_t g_0094346C; // 0x0094346C
extern uint32_t g_00943470; // 0x00943470
extern uint32_t g_00943478; // 0x00943478
extern uint32_t g_0094347C; // 0x0094347C
// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00943484; // 0x00943484
extern uint32_t g_00943488; // 0x00943488
extern uint32_t g_0094348C; // 0x0094348C
extern uint32_t g_00943490; // 0x00943490
extern uint32_t g_00943494; // 0x00943494
extern uint32_t g_00943498; // 0x00943498
extern uint32_t g_0094349C; // 0x0094349C
extern uint32_t g_009434A0; // 0x009434A0
extern uint32_t g_009434A4; // 0x009434A4
extern uint32_t g_009434AC; // 0x009434AC
extern uint32_t g_009434B0; // 0x009434B0
extern uint32_t g_009434B4; // 0x009434B4
extern uint32_t g_009434B8; // 0x009434B8
extern uint32_t g_009434BC; // 0x009434BC
extern uint32_t g_009434C0; // 0x009434C0
extern uint32_t g_009434C4; // 0x009434C4
extern uint32_t g_009434CC; // 0x009434CC
extern uint32_t g_009434D0; // 0x009434D0
extern uint32_t g_009434D4; // 0x009434D4
extern uint32_t g_009434D8; // 0x009434D8
extern uint32_t g_009434DC; // 0x009434DC
extern uint32_t g_009434E0; // 0x009434E0
extern uint32_t g_009434E8; // 0x009434E8
extern uint32_t g_009434F4; // 0x009434F4
extern uint32_t g_009434F8; // 0x009434F8
extern uint32_t g_009434FC; // 0x009434FC
extern uint32_t g_00943500; // 0x00943500
extern uint32_t g_00943504; // 0x00943504
extern uint32_t g_00943508; // 0x00943508
extern uint32_t g_00943510; // 0x00943510
extern uint32_t g_00943518; // 0x00943518
extern uint32_t g_0094351C; // 0x0094351C
extern uint32_t g_00943520; // 0x00943520
extern uint32_t g_00943524; // 0x00943524
extern uint32_t g_00943548; // 0x00943548
extern uint32_t g_0094354C; // 0x0094354C
extern uint32_t g_00943560; // 0x00943560
extern uint32_t g_00943588; // 0x00943588
extern uint32_t g_00943590; // 0x00943590
extern uint32_t g_0094359C; // 0x0094359C
extern uint32_t g_009435A0; // 0x009435A0
extern uint32_t g_009435A4; // 0x009435A4
extern uint32_t g_009435A8; // 0x009435A8
extern uint32_t g_009435AC; // 0x009435AC
extern uint32_t g_009435B8; // 0x009435B8
extern uint32_t g_009435C4; // 0x009435C4
extern uint32_t g_009435F4; // 0x009435F4
extern uint32_t g_0094362C; // 0x0094362C
extern uint32_t g_00943638; // 0x00943638
extern uint32_t g_0094363C; // 0x0094363C
extern uint32_t g_00943648; // 0x00943648
extern uint32_t g_0094364C; // 0x0094364C
extern uint32_t g_00943658; // 0x00943658
extern uint32_t g_0094365C; // 0x0094365C
extern uint32_t g_0094366C; // 0x0094366C
extern uint32_t g_00943674; // 0x00943674
extern uint32_t g_009436B8; // 0x009436B8
extern uint32_t g_009436BC; // 0x009436BC
extern uint32_t g_009436DC; // 0x009436DC
extern uint32_t g_009436E8; // 0x009436E8
extern uint32_t g_009436F8; // 0x009436F8
extern uint32_t g_00943700; // 0x00943700
extern uint32_t g_00943708; // 0x00943708
extern uint32_t g_00943710; // 0x00943710
extern uint32_t g_0094371C; // 0x0094371C
extern uint32_t g_00943720; // 0x00943720
extern uint32_t g_0094376C; // 0x0094376C
extern uint32_t g_00943794; // 0x00943794
extern uint32_t g_009437A4; // 0x009437A4
extern uint32_t g_00944678; // 0x00944678
extern uint32_t g_0094467C; // 0x0094467C
extern uint32_t g_00944798; // 0x00944798
extern uint32_t g_00946774; // 0x00946774
extern uint32_t g_0094679C; // 0x0094679C
extern uint32_t g_0098BE38; // 0x0098BE38
extern uint32_t g_0098CF48; // 0x0098CF48
extern uint32_t g_0098DB10; // 0x0098DB10
extern uint32_t g_0098FE1C; // 0x0098FE1C
extern uint32_t g_00991618; // 0x00991618
extern uint32_t g_00991620; // 0x00991620
extern uint32_t g_00992668; // 0x00992668
extern uint32_t g_00992934; // 0x00992934
extern uint32_t g_00995C78; // 0x00995C78
extern uint32_t g_00995F54; // 0x00995F54
extern uint32_t g_00996FA0; // 0x00996FA0
extern uint32_t g_00996FA4; // 0x00996FA4
extern uint32_t g_00996FA8; // 0x00996FA8
extern uint32_t g_00996FAC; // 0x00996FAC
extern uint32_t g_00996FB0; // 0x00996FB0
extern uint32_t g_0099A784; // 0x0099A784
extern uint32_t g_0099A850; // 0x0099A850
extern uint32_t g_0099A868; // 0x0099A868
extern uint32_t g_0099CEA0; // 0x0099CEA0
extern uint32_t g_0099CEA1; // 0x0099CEA1
extern uint32_t g_009B0BD0; // 0x009B0BD0
extern uint32_t g_009B0BD1; // 0x009B0BD1
extern uint32_t g_009B0EA4; // 0x009B0EA4
extern uint32_t g_009B0EA6; // 0x009B0EA6
extern uint32_t g_009B0EA8; // 0x009B0EA8
extern uint32_t g_009B0EAA; // 0x009B0EAA
extern uint32_t g_009B0EB4; // 0x009B0EB4
extern uint32_t g_009B2338; // 0x009B2338
extern uint32_t g_009B2340; // 0x009B2340
extern uint32_t g_009B589C; // 0x009B589C
extern uint32_t g_009B589D; // 0x009B589D
extern uint32_t g_009B62A8; // 0x009B62A8
extern uint32_t g_009B62AC; // 0x009B62AC
extern uint32_t g_009B62B0; // 0x009B62B0
extern uint32_t g_009B62B4; // 0x009B62B4
extern uint32_t g_009B62B8; // 0x009B62B8
extern uint32_t g_009B62BC; // 0x009B62BC
extern uint32_t g_009B62C0; // 0x009B62C0
extern uint32_t g_009B62C4; // 0x009B62C4
extern uint32_t g_009B62C8; // 0x009B62C8
extern uint32_t g_009D7158; // 0x009D7158
extern uint32_t g_009D7159; // 0x009D7159
extern uint32_t g_009DB4E4; // 0x009DB4E4
extern uint32_t g_009DB4E8; // 0x009DB4E8
extern uint32_t g_009DB4EC; // 0x009DB4EC
extern uint32_t g_009EA038; // 0x009EA038
extern uint32_t g_009EA039; // 0x009EA039
extern uint32_t g_009EF0B8; // 0x009EF0B8
extern uint32_t g_009EF0BC; // 0x009EF0BC
extern uint32_t g_009EF0C0; // 0x009EF0C0
extern uint32_t g_00A03D4C; // 0x00A03D4C
extern uint32_t g_00A03D50; // 0x00A03D50
extern uint32_t g_00A03D54; // 0x00A03D54
extern uint32_t g_00A03D58; // 0x00A03D58
extern uint32_t g_00A03D5A; // 0x00A03D5A
extern uint32_t g_00A0475C; // 0x00A0475C
extern uint32_t g_00A04760; // 0x00A04760
extern uint32_t g_00A04764; // 0x00A04764
extern uint32_t g_00A04768; // 0x00A04768
extern uint32_t g_00A04A54; // 0x00A04A54
extern uint32_t g_00A04A58; // 0x00A04A58
extern uint32_t g_00A04A5C; // 0x00A04A5C
extern uint32_t g_00A04B90; // 0x00A04B90
extern uint32_t g_00A04B94; // 0x00A04B94
extern uint32_t g_00A04B98; // 0x00A04B98
extern uint32_t g_00A0E224; // 0x00A0E224
extern uint32_t g_00A0E228; // 0x00A0E228
extern uint32_t g_00A0E22C; // 0x00A0E22C
extern uint32_t g_00A0E230; // 0x00A0E230
extern uint32_t g_00A0E234; // 0x00A0E234
extern uint32_t g_00A0E238; // 0x00A0E238
extern uint32_t g_00A0E23C; // 0x00A0E23C
extern uint32_t g_00A0E240; // 0x00A0E240
extern uint32_t g_00A0E244; // 0x00A0E244
extern uint32_t g_00A0E248; // 0x00A0E248
extern uint32_t g_00A0E24C; // 0x00A0E24C
extern uint32_t g_00A0E250; // 0x00A0E250
extern uint32_t g_00A0E254; // 0x00A0E254
extern uint32_t g_00A0E258; // 0x00A0E258
extern uint32_t g_00A0E25C; // 0x00A0E25C
extern uint32_t g_00A0E260; // 0x00A0E260
extern uint32_t g_00A0E264; // 0x00A0E264
extern uint32_t g_00A0E268; // 0x00A0E268
extern uint32_t g_00A0E26C; // 0x00A0E26C
extern uint32_t g_00A0E270; // 0x00A0E270
extern uint32_t g_00A0E274; // 0x00A0E274
extern uint32_t g_00A11D78; // 0x00A11D78
extern uint32_t g_00A11D7C; // 0x00A11D7C
extern uint32_t g_00A11D80; // 0x00A11D80
extern uint32_t g_00A11D84; // 0x00A11D84
extern uint32_t g_00A11D88; // 0x00A11D88
extern uint32_t g_00A11D8C; // 0x00A11D8C
extern uint32_t g_00A11D90; // 0x00A11D90
extern uint32_t g_00A11D94; // 0x00A11D94
extern uint32_t g_00A16EC4; // 0x00A16EC4
extern uint32_t g_00A17160; // 0x00A17160
extern uint32_t g_00A17164; // 0x00A17164
extern uint32_t g_00A17165; // 0x00A17165
extern uint32_t g_00A17688; // 0x00A17688
extern uint32_t g_00A176A0; // 0x00A176A0
extern uint32_t g_00A176D0; // 0x00A176D0
extern uint32_t g_00A176E8; // 0x00A176E8
extern uint32_t g_00A17738; // 0x00A17738
extern uint32_t g_00A17740; // 0x00A17740
extern uint32_t g_00A17748; // 0x00A17748
extern uint32_t g_00A177CC; // 0x00A177CC
extern uint32_t g_00A177D8; // 0x00A177D8
extern uint32_t g_00A177E0; // 0x00A177E0
extern uint32_t g_00A177E8; // 0x00A177E8
extern uint32_t g_00A17838; // 0x00A17838
extern uint32_t g_00A17868; // 0x00A17868
extern uint32_t g_00A178D0; // 0x00A178D0
extern uint32_t g_00A178F8; // 0x00A178F8
extern uint32_t g_00A17910; // 0x00A17910
extern uint32_t g_00A17920; // 0x00A17920
extern uint32_t g_00A17940; // 0x00A17940
extern uint32_t g_00A1794C; // 0x00A1794C
extern uint32_t g_00A179B0; // 0x00A179B0
extern uint32_t g_00A179B8; // 0x00A179B8
extern uint32_t g_00A17A08; // 0x00A17A08
extern uint32_t g_00A17B28; // 0x00A17B28
extern uint32_t g_00A17DD8; // 0x00A17DD8
extern uint32_t g_00A17DE0; // 0x00A17DE0
extern uint32_t g_00A18380; // 0x00A18380
extern uint32_t g_00A31284; // 0x00A31284
extern uint32_t g_00A3128C; // 0x00A3128C
extern uint32_t g_00A571C8; // 0x00A571C8
extern uint32_t g_00A57AA0; // 0x00A57AA0
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00A57AC0; // 0x00A57AC0
extern uint32_t g_00A57AD8; // 0x00A57AD8
extern uint32_t g_00A57ADC; // 0x00A57ADC
extern uint32_t g_00A58B38; // 0x00A58B38
extern uint32_t g_00A58B3C; // 0x00A58B3C
extern uint32_t g_00A58B3D; // 0x00A58B3D
extern uint32_t g_00A58B3E; // 0x00A58B3E
extern uint32_t g_00A58B40; // 0x00A58B40
extern uint32_t g_00A5C33E; // 0x00A5C33E
extern uint32_t g_00A5C33F; // 0x00A5C33F
extern uint32_t g_00A6219C; // 0x00A6219C
extern uint32_t g_00A621A8; // 0x00A621A8
extern uint32_t g_00A75488; // 0x00A75488
extern uint32_t g_00A7548C; // 0x00A7548C
extern uint32_t g_00A75490; // 0x00A75490
extern uint32_t g_00A75528; // 0x00A75528
extern uint32_t g_00A7AF18; // 0x00A7AF18
extern uint32_t g_00A7AF20; // 0x00A7AF20
extern uint32_t g_00A7AF24; // 0x00A7AF24
extern uint32_t g_00A7B148; // 0x00A7B148
extern uint32_t g_00A7B14C; // 0x00A7B14C
extern uint32_t g_00A7B150; // 0x00A7B150
extern uint32_t g_00A7B154; // 0x00A7B154
extern uint32_t g_00A7B158; // 0x00A7B158
extern uint32_t g_00A7C600; // 0x00A7C600
extern uint32_t g_00A7C604; // 0x00A7C604
extern uint32_t g_00A7C608; // 0x00A7C608
extern uint32_t g_00A7C60C; // 0x00A7C60C
extern uint32_t g_00A7C610; // 0x00A7C610
extern uint32_t g_00A7CAB0; // 0x00A7CAB0
extern uint32_t g_00A7CAB4; // 0x00A7CAB4
extern uint32_t g_00A7CAB8; // 0x00A7CAB8
extern uint32_t g_00A7CABC; // 0x00A7CABC
extern uint32_t g_00A7CAC0; // 0x00A7CAC0
extern uint32_t g_00A7CCF8; // 0x00A7CCF8
extern uint32_t g_00A7CCFC; // 0x00A7CCFC
extern uint32_t g_00A7CD00; // 0x00A7CD00
extern uint32_t g_00A7CD04; // 0x00A7CD04
extern uint32_t g_00A7CD08; // 0x00A7CD08
extern uint32_t g_00A7CE00; // 0x00A7CE00
extern uint32_t g_00A7CE04; // 0x00A7CE04
extern uint32_t g_00A7CE08; // 0x00A7CE08
extern uint32_t g_00A7CE0C; // 0x00A7CE0C
extern uint32_t g_00A7CE10; // 0x00A7CE10
extern uint32_t g_00A7DC78; // 0x00A7DC78
extern uint32_t g_00A7DC7C; // 0x00A7DC7C
extern uint32_t g_00A7DC80; // 0x00A7DC80
extern uint32_t g_00A7DC84; // 0x00A7DC84
extern uint32_t g_00A7DC88; // 0x00A7DC88
extern uint32_t g_00A7F4C8; // 0x00A7F4C8
extern uint32_t g_00A7F4CC; // 0x00A7F4CC
extern uint32_t g_00A7F4D0; // 0x00A7F4D0
extern uint32_t g_00A7F4D4; // 0x00A7F4D4
extern uint32_t g_00A7F4D8; // 0x00A7F4D8
extern uint32_t g_00A803C8; // 0x00A803C8
extern uint32_t g_00A803CC; // 0x00A803CC
extern uint32_t g_00A803D0; // 0x00A803D0
extern uint32_t g_00A803D4; // 0x00A803D4
extern uint32_t g_00A803D8; // 0x00A803D8
extern uint32_t g_00A80B08; // 0x00A80B08
extern uint32_t g_00A80B0C; // 0x00A80B0C
extern uint32_t g_00A80B10; // 0x00A80B10
extern uint32_t g_00A80B14; // 0x00A80B14
extern uint32_t g_00A80B18; // 0x00A80B18
extern uint32_t g_00A8B130; // 0x00A8B130
extern uint32_t g_00A8B134; // 0x00A8B134
extern uint32_t g_00A8B138; // 0x00A8B138
extern uint32_t g_00A8B13C; // 0x00A8B13C
extern uint32_t g_00A8B140; // 0x00A8B140
extern uint32_t g_00A8CFE4; // 0x00A8CFE4
extern uint32_t g_00A90A2C; // 0x00A90A2C
extern uint32_t g_00A90AE8; // 0x00A90AE8
extern uint32_t g_00A90AEC; // 0x00A90AEC
extern uint32_t g_00A90AF0; // 0x00A90AF0
extern uint32_t g_00A90C74; // 0x00A90C74
extern uint32_t g_00A918EC; // 0x00A918EC
extern uint32_t g_00A91B88; // 0x00A91B88
extern uint32_t g_00A94598; // 0x00A94598
extern uint32_t g_00A94FD8; // 0x00A94FD8
extern uint32_t g_00A9EBD8; // 0x00A9EBD8
extern uint32_t g_00A9EBE8; // 0x00A9EBE8
extern uint32_t g_00A9EBEC; // 0x00A9EBEC
extern uint32_t g_00A9F294; // 0x00A9F294
extern uint32_t g_00A9F298; // 0x00A9F298
extern uint32_t g_00A9F29C; // 0x00A9F29C
extern uint32_t g_00A9F2A0; // 0x00A9F2A0
extern uint32_t g_00A9F304; // 0x00A9F304
extern uint32_t g_00A9F308; // 0x00A9F308
extern uint32_t g_00A9F30C; // 0x00A9F30C
extern uint32_t g_00A9F310; // 0x00A9F310
extern uint32_t g_00A9F374; // 0x00A9F374
extern uint32_t g_00A9F378; // 0x00A9F378
extern uint32_t g_00A9F37C; // 0x00A9F37C
extern uint32_t g_00A9F380; // 0x00A9F380
extern uint32_t g_00A9F488; // 0x00A9F488
extern uint32_t g_00A9F48C; // 0x00A9F48C
extern uint32_t g_00A9F490; // 0x00A9F490
extern uint32_t g_00A9F494; // 0x00A9F494
extern uint32_t g_00A9F840; // 0x00A9F840
extern uint32_t g_00AAA5A8; // 0x00AAA5A8
extern uint32_t g_00AAA5AC; // 0x00AAA5AC
extern uint32_t g_00AAA5B4; // 0x00AAA5B4
extern uint32_t g_00AAA8A0; // 0x00AAA8A0
extern uint32_t g_00AAA8A4; // 0x00AAA8A4
extern uint32_t g_00AAA8A8; // 0x00AAA8A8
extern uint32_t g_00AAA8AC; // 0x00AAA8AC
extern uint32_t g_00AAA8B0; // 0x00AAA8B0
extern uint32_t g_00AAA8B4; // 0x00AAA8B4
extern uint32_t g_00AAA8B8; // 0x00AAA8B8
extern uint32_t g_00AAA8BC; // 0x00AAA8BC
extern uint32_t g_00AAA8EC; // 0x00AAA8EC
extern uint32_t g_00AAA8F0; // 0x00AAA8F0
extern uint32_t g_00AAA8F4; // 0x00AAA8F4
extern uint32_t g_00AAA8F8; // 0x00AAA8F8
extern uint32_t g_00AAA8FC; // 0x00AAA8FC
extern uint32_t g_00AAA900; // 0x00AAA900
extern uint32_t g_00AAA904; // 0x00AAA904
extern uint32_t g_00AAA90C; // 0x00AAA90C
extern uint32_t g_00AAA950; // 0x00AAA950
extern uint32_t g_00AAA958; // 0x00AAA958
extern uint32_t g_00AAA9E4; // 0x00AAA9E4
extern uint32_t g_00AAA9E8; // 0x00AAA9E8
extern uint32_t g_00AAA9EC; // 0x00AAA9EC
extern uint32_t g_00AAA9F0; // 0x00AAA9F0
extern uint32_t g_00AAA9F4; // 0x00AAA9F4
extern uint32_t g_00AAA9F8; // 0x00AAA9F8
extern uint32_t g_00AAA9FC; // 0x00AAA9FC
extern uint32_t g_00AAAA00; // 0x00AAAA00
extern uint32_t g_00AAAA04; // 0x00AAAA04
extern uint32_t g_00AAAA08; // 0x00AAAA08
extern uint32_t g_00AAAA0C; // 0x00AAAA0C
extern uint32_t g_00AAAA10; // 0x00AAAA10
extern uint32_t g_00AAAA14; // 0x00AAAA14
extern uint32_t g_00AAAA18; // 0x00AAAA18
extern uint32_t g_00AAAA1C; // 0x00AAAA1C
extern uint32_t g_00AAAA20; // 0x00AAAA20
extern uint32_t g_00AAAC24; // 0x00AAAC24
extern uint32_t g_00AAAC28; // 0x00AAAC28
extern uint32_t g_00AAAC2C; // 0x00AAAC2C
extern uint32_t g_00AAAC30; // 0x00AAAC30
extern uint32_t g_00AAAC3C; // 0x00AAAC3C
extern uint32_t g_00AAAC4C; // 0x00AAAC4C
extern uint32_t g_00AAAC50; // 0x00AAAC50
extern uint32_t g_00AAAC54; // 0x00AAAC54
extern uint32_t g_00AAAC58; // 0x00AAAC58
extern uint32_t g_00AAAC5C; // 0x00AAAC5C
extern uint32_t g_00AAAC60; // 0x00AAAC60
extern uint32_t g_00AAAC64; // 0x00AAAC64
extern uint32_t g_00AAAC76; // 0x00AAAC76
extern uint32_t g_00AAAC77; // 0x00AAAC77
extern uint32_t g_00AAAC78; // 0x00AAAC78
extern uint32_t g_00AAAC79; // 0x00AAAC79
extern uint32_t g_00AAAC7A; // 0x00AAAC7A
extern uint32_t g_00AAAC7B; // 0x00AAAC7B
extern uint32_t g_00AAAC7C; // 0x00AAAC7C
extern uint32_t g_00AAAC7D; // 0x00AAAC7D
extern uint32_t g_00AAAC7E; // 0x00AAAC7E
extern uint32_t g_00AAAC7F; // 0x00AAAC7F
extern uint32_t g_00AAAC80; // 0x00AAAC80
extern uint32_t g_00AAAC81; // 0x00AAAC81
extern uint32_t g_00AAAC82; // 0x00AAAC82
extern uint32_t g_00AAAC83; // 0x00AAAC83
extern uint32_t g_00AAAC93; // 0x00AAAC93
extern uint32_t g_00AAAC94; // 0x00AAAC94
extern uint32_t g_00AAAC95; // 0x00AAAC95
extern uint32_t g_00AAAC96; // 0x00AAAC96
extern uint32_t g_00AAAC97; // 0x00AAAC97
extern uint32_t g_00AAAC98; // 0x00AAAC98
extern uint32_t g_00AAAC99; // 0x00AAAC99
extern uint32_t g_00AAAC9A; // 0x00AAAC9A
extern uint32_t g_00AAAC9B; // 0x00AAAC9B
extern uint32_t g_00AAAC9C; // 0x00AAAC9C
extern uint32_t g_00AAAC9D; // 0x00AAAC9D
extern uint32_t g_00AAAC9E; // 0x00AAAC9E
extern uint32_t g_00AAAC9F; // 0x00AAAC9F
extern uint32_t g_00AAACA0; // 0x00AAACA0
extern uint32_t g_00AAACA1; // 0x00AAACA1
extern uint32_t g_00EABAA8; // 0x00EABAA8
extern uint32_t g_00EABBB4; // 0x00EABBB4
extern uint32_t g_00EACFEC; // 0x00EACFEC
extern uint32_t g_00EACFF0; // 0x00EACFF0
extern uint32_t g_00EAD0A4; // 0x00EAD0A4
extern uint32_t g_00EAD0A8; // 0x00EAD0A8
extern uint32_t g_00EAD0AC; // 0x00EAD0AC
extern uint32_t g_00EAD0B0; // 0x00EAD0B0
extern uint32_t g_00EAD0B4; // 0x00EAD0B4
extern uint32_t g_00EAD0C8; // 0x00EAD0C8
extern uint32_t g_00EAD0D1; // 0x00EAD0D1
extern uint32_t g_00EAD0EF; // 0x00EAD0EF
extern uint32_t g_00EAD1D9; // 0x00EAD1D9
extern uint32_t g_00EAEC58; // 0x00EAEC58
extern uint32_t g_00EAEE58; // 0x00EAEE58
extern uint32_t g_00EAEE5C; // 0x00EAEE5C
extern uint32_t g_00EAEE60; // 0x00EAEE60
extern uint32_t g_00EAEE64; // 0x00EAEE64
extern uint32_t g_00EAEE6C; // 0x00EAEE6C
extern uint32_t g_00EAEE70; // 0x00EAEE70
extern uint32_t g_00EAEE7C; // 0x00EAEE7C
extern uint32_t g_00EAEE80; // 0x00EAEE80
extern uint32_t g_00EAEE84; // 0x00EAEE84
extern uint32_t g_00EAEE90; // 0x00EAEE90
extern uint32_t g_00EAEEA0; // 0x00EAEEA0
extern uint32_t g_00EAEEA4; // 0x00EAEEA4
extern uint32_t g_00EAEEAC; // 0x00EAEEAC
extern uint32_t g_00EAEEB8; // 0x00EAEEB8
extern uint32_t g_00EAEEC4; // 0x00EAEEC4
extern uint32_t g_00EAEEDC; // 0x00EAEEDC
extern uint32_t g_00EAEEE4; // 0x00EAEEE4
extern uint32_t g_00EAEEF8; // 0x00EAEEF8
extern uint32_t g_00EAEEF9; // 0x00EAEEF9
extern uint32_t g_00EAEF34; // 0x00EAEF34
extern uint32_t g_00EAEF40; // 0x00EAEF40
extern uint32_t g_00EAEF50; // 0x00EAEF50
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EAF480; // 0x00EAF480
extern uint32_t g_00EAF484; // 0x00EAF484
extern uint32_t g_00EAF488; // 0x00EAF488
extern uint32_t g_00EAF48C; // 0x00EAF48C
extern uint32_t g_00EAF49C; // 0x00EAF49C
extern uint32_t g_00EAF4A4; // 0x00EAF4A4
extern uint32_t g_00EAF4CC; // 0x00EAF4CC
extern uint32_t g_00EAF4D0; // 0x00EAF4D0
extern uint32_t g_00EAF4D4; // 0x00EAF4D4
extern uint32_t g_00EAF4D8; // 0x00EAF4D8
extern uint32_t g_00EAF4EC; // 0x00EAF4EC
extern uint32_t g_00EAF507; // 0x00EAF507
extern uint32_t g_00EAF588; // 0x00EAF588
extern uint32_t g_00EAF9C4; // 0x00EAF9C4
extern uint32_t g_00EAFA0C; // 0x00EAFA0C
extern uint32_t g_00EAFA75; // 0x00EAFA75
extern uint32_t g_00EAFA76; // 0x00EAFA76
extern uint32_t g_00EAFA77; // 0x00EAFA77
extern uint32_t g_00EAFAE0; // 0x00EAFAE0
extern uint32_t g_00EAFB10; // 0x00EAFB10
extern uint32_t g_00EB87C8; // 0x00EB87C8
extern uint32_t g_00EB87CC; // 0x00EB87CC
extern uint32_t g_00EB87D0; // 0x00EB87D0
extern uint32_t g_00EB8998; // 0x00EB8998
extern uint32_t g_00EB899C; // 0x00EB899C
extern uint32_t g_00EB89A0; // 0x00EB89A0
extern uint32_t g_00EB89A8; // 0x00EB89A8
extern uint32_t g_00EB89AC; // 0x00EB89AC
extern uint32_t g_00EB89B0; // 0x00EB89B0
extern uint32_t g_00EB8C7C; // 0x00EB8C7C
extern uint32_t g_00EB8F88; // 0x00EB8F88
extern uint32_t g_00EB8F8C; // 0x00EB8F8C
extern uint32_t g_00EB8F90; // 0x00EB8F90
extern uint32_t g_00EB8F94; // 0x00EB8F94
extern uint32_t g_00EB8F98; // 0x00EB8F98
extern uint32_t g_00EB8F9C; // 0x00EB8F9C
extern uint32_t g_00EB8FA0; // 0x00EB8FA0
extern uint32_t g_00EB8FA4; // 0x00EB8FA4
extern uint32_t g_00EB8FA8; // 0x00EB8FA8
extern uint32_t g_00EB8FAC; // 0x00EB8FAC
extern uint32_t g_00EB8FB0; // 0x00EB8FB0
extern uint32_t g_00EB8FB4; // 0x00EB8FB4
extern uint32_t g_00EB8FB8; // 0x00EB8FB8
extern uint32_t g_00EB8FBC; // 0x00EB8FBC
extern uint32_t g_00EB8FC0; // 0x00EB8FC0
extern uint32_t g_00EB8FC4; // 0x00EB8FC4
extern uint32_t g_00EB8FCC; // 0x00EB8FCC
extern uint32_t g_00EB8FD0; // 0x00EB8FD0
extern uint32_t g_00EB8FD4; // 0x00EB8FD4
extern uint32_t g_00EB8FD8; // 0x00EB8FD8
extern uint32_t g_00EB8FD9; // 0x00EB8FD9
extern uint32_t g_00EB8FDA; // 0x00EB8FDA
extern uint32_t g_00EB8FDB; // 0x00EB8FDB
extern uint32_t g_00EB8FDC; // 0x00EB8FDC
extern uint32_t g_00EB8FE0; // 0x00EB8FE0
extern uint32_t g_00EB8FE4; // 0x00EB8FE4
extern uint32_t g_00EB8FE8; // 0x00EB8FE8
extern uint32_t g_00EB8FEC; // 0x00EB8FEC
extern uint32_t g_00EB8FF0; // 0x00EB8FF0
extern uint32_t g_00EB8FF1; // 0x00EB8FF1
extern uint32_t g_00EB8FF2; // 0x00EB8FF2
extern uint32_t g_00EB8FF3; // 0x00EB8FF3
extern uint32_t g_00EB8FF4; // 0x00EB8FF4
extern uint32_t g_00EB90A8; // 0x00EB90A8
extern uint32_t g_00EB90B0; // 0x00EB90B0
extern uint32_t g_00EB90B8; // 0x00EB90B8
extern uint32_t g_00EB9230; // 0x00EB9230
extern uint32_t g_00EB9240; // 0x00EB9240
extern uint32_t g_00EB9244; // 0x00EB9244
extern uint32_t g_00EB9248; // 0x00EB9248
extern uint32_t g_00EBFFE8; // 0x00EBFFE8
extern uint32_t g_00EBFFEC; // 0x00EBFFEC
extern uint32_t g_00EBFFF0; // 0x00EBFFF0
extern uint32_t g_00EBFFF4; // 0x00EBFFF4
extern uint32_t g_00EBFFF6; // 0x00EBFFF6
extern uint32_t g_00EBFFF8; // 0x00EBFFF8
extern uint32_t g_00EBFFFC; // 0x00EBFFFC
extern uint32_t g_00EC0000; // 0x00EC0000
extern uint32_t g_00EC0168; // 0x00EC0168
extern uint32_t g_00EC016C; // 0x00EC016C
extern uint32_t g_00EC28A8; // 0x00EC28A8
extern uint32_t g_00EC29C0; // 0x00EC29C0
extern uint32_t g_00EC29C4; // 0x00EC29C4
extern uint32_t g_00EC29C8; // 0x00EC29C8
extern uint32_t g_00EC29D0; // 0x00EC29D0
extern uint32_t g_00EC29D4; // 0x00EC29D4
extern uint32_t g_00EC29DC; // 0x00EC29DC
extern uint32_t g_00EC29E0; // 0x00EC29E0
extern uint32_t g_00EC29E4; // 0x00EC29E4
extern uint32_t g_00EC29E8; // 0x00EC29E8
extern uint32_t g_00EC29EC; // 0x00EC29EC
extern uint32_t g_00EC29F0; // 0x00EC29F0
extern uint32_t g_00EC29F4; // 0x00EC29F4
extern uint32_t g_00EC29FC; // 0x00EC29FC
extern uint32_t g_00EC2A00; // 0x00EC2A00
extern uint32_t g_00EC2A04; // 0x00EC2A04
extern uint32_t g_00EC2A08; // 0x00EC2A08
extern uint32_t g_00EC2A0C; // 0x00EC2A0C
extern uint32_t g_00EC2A10; // 0x00EC2A10
extern uint32_t g_00EC2A18; // 0x00EC2A18
extern uint32_t g_00EC2A20; // 0x00EC2A20
extern uint32_t g_00EC2A24; // 0x00EC2A24
extern uint32_t g_00EC2A28; // 0x00EC2A28
extern uint32_t g_00EC2A2C; // 0x00EC2A2C
extern uint32_t g_00EC2A34; // 0x00EC2A34
extern uint32_t g_00EC2B58; // 0x00EC2B58
extern uint32_t g_00EC2B60; // 0x00EC2B60
extern uint32_t g_00EC2B68; // 0x00EC2B68
extern uint32_t g_00EC3734; // 0x00EC3734
extern uint32_t g_00EC3738; // 0x00EC3738
extern uint32_t g_00EC373C; // 0x00EC373C
extern uint32_t g_00EC3740; // 0x00EC3740
extern uint32_t g_00EC3744; // 0x00EC3744
extern uint32_t g_00EC3750; // 0x00EC3750
extern uint32_t g_00EC3754; // 0x00EC3754
extern uint32_t g_00EC3758; // 0x00EC3758
extern uint32_t g_00EC3840; // 0x00EC3840
extern uint32_t g_00EC3858; // 0x00EC3858
extern uint32_t g_00EC3860; // 0x00EC3860
extern uint32_t g_00EC387C; // 0x00EC387C
extern uint32_t g_00EC5430; // 0x00EC5430
extern uint32_t g_00EC5434; // 0x00EC5434
extern uint32_t g_00EC5438; // 0x00EC5438
extern uint32_t g_00EC5440; // 0x00EC5440
extern uint32_t g_00EC5B68; // 0x00EC5B68
extern uint32_t g_00EC5B9C; // 0x00EC5B9C
extern uint32_t g_00EC5BA8; // 0x00EC5BA8
extern uint32_t g_00EC5BAC; // 0x00EC5BAC
extern uint32_t g_00EC5BB4; // 0x00EC5BB4
extern uint32_t g_00EC5BB8; // 0x00EC5BB8
extern uint32_t g_00EC5BBC; // 0x00EC5BBC
extern uint32_t g_00EC5BC0; // 0x00EC5BC0
extern uint32_t g_00EC5BE0; // 0x00EC5BE0
extern uint32_t g_00EC5BE8; // 0x00EC5BE8
extern uint32_t g_00EC5BEC; // 0x00EC5BEC
extern uint32_t g_00EC5BF6; // 0x00EC5BF6
extern uint32_t g_00EC5BF8; // 0x00EC5BF8
extern uint32_t g_00EC5C00; // 0x00EC5C00
extern uint32_t g_00EC5C01; // 0x00EC5C01
extern uint32_t g_00EC5C03; // 0x00EC5C03
extern uint32_t g_00EC5C04; // 0x00EC5C04
extern uint32_t g_00EC5C05; // 0x00EC5C05
extern uint32_t g_00EC5F34; // 0x00EC5F34
extern uint32_t g_00EC5F35; // 0x00EC5F35
extern uint32_t g_00EC6261; // 0x00EC6261
extern uint32_t g_00EC6288; // 0x00EC6288
extern uint32_t g_00EC628C; // 0x00EC628C
extern uint32_t g_00EC6290; // 0x00EC6290
extern uint32_t g_00EC6298; // 0x00EC6298
extern uint32_t g_00EC62B0; // 0x00EC62B0
extern uint32_t g_00EC62B4; // 0x00EC62B4
extern uint32_t g_00EC62B8; // 0x00EC62B8
extern uint32_t g_00EC62C4; // 0x00EC62C4
extern uint32_t g_00EC62C8; // 0x00EC62C8
extern uint32_t g_00EC62CC; // 0x00EC62CC
extern uint32_t g_00EC62D0; // 0x00EC62D0
extern uint32_t g_00EC62D4; // 0x00EC62D4
extern uint32_t g_00EC62D8; // 0x00EC62D8
extern uint32_t g_00EC67CC; // 0x00EC67CC
extern uint32_t g_00EC67D8; // 0x00EC67D8
extern uint32_t g_00EC67E8; // 0x00EC67E8
extern uint32_t g_00EC67F4; // 0x00EC67F4
extern uint32_t g_00EC6804; // 0x00EC6804
extern uint32_t g_00EC6810; // 0x00EC6810
extern uint32_t g_00EC6820; // 0x00EC6820
extern uint32_t g_00EC682C; // 0x00EC682C
extern uint32_t g_00EC6840; // 0x00EC6840
extern uint32_t g_00EC68C8; // 0x00EC68C8
extern uint32_t g_00EC69AC; // 0x00EC69AC
extern uint32_t g_00EC69B0; // 0x00EC69B0
extern uint32_t g_00EC6A68; // 0x00EC6A68
extern uint32_t g_00EC6A6A; // 0x00EC6A6A
extern uint32_t g_00EED0F1; // 0x00EED0F1
extern uint32_t g_100000000; // 0x100000000
extern uint32_t g_100000004; // 0x100000004
extern uint32_t g_100000008; // 0x100000008
extern uint32_t g_100000034; // 0x100000034
extern uint32_t g_100AAAC68; // 0x100AAAC68
extern uint32_t g_100AAAC69; // 0x100AAAC69
extern uint32_t g_100AAAC6A; // 0x100AAAC6A
extern uint32_t g_100AAAC6B; // 0x100AAAC6B
extern uint32_t g_100AAAC6C; // 0x100AAAC6C
extern uint32_t g_100AAAC6D; // 0x100AAAC6D
extern uint32_t g_100AAAC6E; // 0x100AAAC6E
extern uint32_t g_100AAAC6F; // 0x100AAAC6F
extern uint32_t g_100AAAC70; // 0x100AAAC70
extern uint32_t g_100AAAC71; // 0x100AAAC71
extern uint32_t g_100AAAC72; // 0x100AAAC72
extern uint32_t g_100AAAC73; // 0x100AAAC73
extern uint32_t g_100AAAC74; // 0x100AAAC74
extern uint32_t g_100AAAC75; // 0x100AAAC75
extern uint32_t g_100AAAC84; // 0x100AAAC84
extern uint32_t g_100AAAC85; // 0x100AAAC85
extern uint32_t g_100AAAC86; // 0x100AAAC86
extern uint32_t g_100AAAC87; // 0x100AAAC87
extern uint32_t g_100AAAC88; // 0x100AAAC88
extern uint32_t g_100AAAC89; // 0x100AAAC89
extern uint32_t g_100AAAC8A; // 0x100AAAC8A
extern uint32_t g_100AAAC8B; // 0x100AAAC8B
extern uint32_t g_100AAAC8C; // 0x100AAAC8C
extern uint32_t g_100AAAC8D; // 0x100AAAC8D
extern uint32_t g_100AAAC8E; // 0x100AAAC8E
extern uint32_t g_100AAAC8F; // 0x100AAAC8F
extern uint32_t g_100AAAC90; // 0x100AAAC90
extern uint32_t g_100AAAC91; // 0x100AAAC91
extern uint32_t g_100AAAC92; // 0x100AAAC92
// Reconstructed functions.
uint32_t sub_00401270(uint32_t in_esi, uint32_t a1);
uint32_t allnet_auth__status_predicate_004012F0(uint32_t a1, uint32_t a0);
uint32_t empty_stub_0040135D(...);
uint32_t allnet_auth__status_predicate_00401360(uint32_t a1, uint32_t a0);
uint32_t allnet_auth__version_pair_compare_00401460(uint32_t a1, uint32_t a0);
uint32_t allnet_auth__content_version_online_004014E0(uint32_t a1, uint32_t a0);
uint32_t allnet_auth__content_version_check_00401540(uint32_t self, uint32_t in_esi, uint32_t a1);
uint32_t sub_004016C0(uint32_t a1, uint32_t a0);
uint32_t sub_00401720(uint32_t a1, uint32_t a0);
uint32_t sub_00401780(uint32_t a1, uint32_t a0);
uint32_t sub_004017E0(uint32_t a1, uint32_t a0);
uint32_t allnet_auth__connect_state_machine_00401AB0(uint32_t self, uint32_t in_esi, uint32_t a1);
uint32_t allnet_auth__status_dump_00401BA0(uint32_t in_esi, uint32_t a1);
uint32_t stl_runtime_00401C70(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t process_heap_introspection_00401E40(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t stl_runtime_00401F80(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t stl_runtime_00402000(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t crt_stl_deallocation_004020D5(uint32_t a0);
uint32_t stl_runtime_00402100(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_00402170(uint32_t self, uint32_t a1);
uint32_t std_vector_erase_range_004021D0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t sub_00402280(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0);
uint32_t sub_004022A0();
uint32_t bad_alloc__dtor_009446C4(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_004022F0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t table_dispatch_00402310(uint32_t in_eax, uint32_t self);
uint32_t ParameterProducer__dtor_0099C7DC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t empty_stub_00402399(...);
uint32_t mid_entry_of_004023D0_004023E0(uint32_t self, uint32_t d0);
uint32_t alias_of_mid_entry_of_004023D0_004023E0_00402400(uint32_t in_eax, uint32_t self);
uint32_t SpriteAnimeParameterMapLocal__vslot4_0099C824(uint32_t self, uint32_t a2, uint32_t a1);
uint32_t SpriteAnimeParameterMapLocal__vslot5_0099C824(uint32_t self, uint32_t a2, uint32_t a1);
uint32_t SpriteAnimeParameterMapLocal__vslot7_0099C824(uint32_t self, uint32_t a2, uint32_t a1);
uint32_t SpriteAnimeParameterMapLocal__vslot9_0099C824(uint32_t self, uint32_t a2, uint32_t a1);
uint32_t SpriteAnimeParameterMapLocal__vslot11_0099C824(uint32_t self, uint32_t a2, uint32_t a1);
uint32_t SpriteAnimeParameterMapLocal__vslot13_0099C824(uint32_t self, uint32_t a2, uint32_t a1);
uint32_t SpriteAnimeParameterMapLocal__vslot15_0099C824(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t SpriteAnimeParameterMapLocal__vslot16_0099C824(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t SpriteAnimeParameterMapLocal__dtor_0099C824(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t sub_00402810(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t sub_00402A20(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t sub_00402AF0(uint32_t in_ebx, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2, uint32_t a3, uint32_t a7);
uint32_t crt_stl_deallocation_00402BB0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t ParamResource__dtor_0099C7C0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t base_object_dtor(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a6);
uint32_t stl_runtime_00402DE0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t empty_stub_004032D9(...);
uint32_t stl_runtime_004033B0(uint32_t self, uint32_t in_esi, uint32_t a3, uint32_t a0);
uint32_t stl_runtime_004033F0(uint32_t self, uint32_t d0, uint32_t in_esi, uint32_t a3, uint32_t a0);
uint32_t crt_stl_deallocation_00403420(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t crt_stl_deallocation_00403470(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t sub_004034C0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t map_find(uint32_t in_eax, uint32_t self, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t crt_stl_deallocation_004036E0(uint32_t in_esi, uint32_t in_edi);
uint32_t crt_stl_deallocation_00403730(uint32_t self, uint32_t in_esi, uint32_t a1);
uint32_t crt_stl_deallocation_00403790(uint32_t self, uint32_t in_esi, uint32_t a1);
uint32_t crt_stl_deallocation_004037F0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t crt_stl_deallocation_00403840(uint32_t in_eax);
uint32_t stl_string_runtime_00403860(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t sub_00403980(uint32_t self, uint32_t in_esi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t stl_runtime_004039F0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a9);
uint32_t msg_invalid_string_position_00403AB0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t stl_runtime_00403BA0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t sub_00403C1F(uint32_t in_edi, uint32_t a0);
uint32_t sub_00403C31(uint32_t in_edi, uint32_t a0);
uint32_t msg_invalid_map_set_t_iterator_00403C60(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t crt_stl_deallocation_00403F20(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t stl_runtime_00403FC0(uint32_t self, uint32_t a0);
uint32_t stl_runtime_00404020(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t stl_runtime_00404160(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t msg_map_set_t_too_long_00404270(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t stl_runtime_00404460(uint32_t in_eax, uint32_t self);
uint32_t stl_runtime_004044C0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t sub_0040457D(uint32_t a0);
uint32_t sub_00404599(uint32_t in_eax, uint32_t a0);
uint32_t stl_list_runtime_004045C0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a9);
uint32_t stl_runtime_00404646(uint32_t in_ebx, uint32_t a0);
uint32_t uses_crt_00404690(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t std_string_dtor(uint32_t self, uint32_t in_esi);
uint32_t msg_invalid_string_position_00404740(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t msg_invalid_string_position_004047D0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a9, uint32_t a5, uint32_t a6);
uint32_t sub_004048C0(uint32_t self, uint32_t a1, uint32_t a0, uint32_t a3, uint32_t a2);
uint32_t sub_00404910(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t crt_stl_deallocation_004049E7(uint32_t a0);
uint32_t crt_stl_deallocation_004049ED(uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t crt_stl_deallocation_alias_00404A00(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t crt_stl_deallocation_00404A53(uint32_t a0);
uint32_t std_string_assign_n(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t stl_string_runtime_00404AE0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t std_string_assign(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a9, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8);
uint32_t std_string_assignment_clear_00404CA0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a6);
uint32_t std_string_c_str_00404CE0(uint32_t self);
uint32_t sub_00405030(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t clAppCameraBase__dtor_0099C894(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t stl_runtime_004050E0(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);
uint32_t stl_runtime_00405100(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t sub_00405380(uint32_t in_ebx, uint32_t in_esi, uint32_t a1, uint32_t a0);
uint32_t clAppCameraManager__dtor_0099C8FC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_004054E0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1);
uint32_t stl_runtime_00405600(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t stl_list_runtime_00405660(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t crt_stl_deallocation_004056C0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t fnptr_clcoursesoundmanager_vtable__00405720(uint32_t self);
uint32_t stl_runtime_00405920(uint32_t self, uint32_t d0, uint32_t in_esi, uint32_t a3, uint32_t a0);
uint32_t sub_00405950(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a6);
uint32_t crt_stl_deallocation_004059F0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t std_ref_count_decref_00405BA0();
uint32_t sub_00405BE0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t std_shared_ptr_assign_00405C10(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t addr_taken_00405CE7(uint32_t a0);
uint32_t fnptr_cleffectprojectionshadow_vta_00405EF0(uint32_t self, uint32_t a0);
uint32_t get_field_0x14_00407F00(uint32_t in_esi, uint32_t a1);
uint32_t sub_0040F890(uint32_t in_esi, uint32_t a1, uint32_t a0);
uint32_t sub_0040F910(uint32_t in_esi);
uint32_t std_wstring_dtor(uint32_t self, uint32_t in_esi);
uint32_t msg_invalid_string_position_0040FB20(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t msg_invalid_string_position_0040FBB0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t sub_0040FCB0(uint32_t self, uint32_t a1, uint32_t a0, uint32_t a3, uint32_t a2);
uint32_t sub_0040FD10(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t fnptr_bad_alloc_vtable_init_0040fd_0040FDEE(uint32_t a0);
uint32_t alias_of_thunk_memcpy_008C6E50_0040FDF7(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t addr_taken_0040FE5E(uint32_t a0);
uint32_t sub_0040FEA0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t stl_string_runtime_0040FF00(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t helper_clFrameUnionRival_0040FFC0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t addr_taken_00411D36(uint32_t a0);
uint32_t std_vector_reserve_00411ED0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t std_vector_reserve_00411F50(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t std_vector_reallocate_00411FD0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t addr_taken_004120CE(uint32_t a0);
uint32_t sub_004120F0(uint32_t self, uint32_t a1);
uint32_t addr_taken_00414175(uint32_t a0);
uint32_t std_vector_reserve_004143B0(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_00414420(uint32_t self, uint32_t a1);
uint32_t std_vector_reserve_004144E0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t std_vector_reserve_004145B0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t std_vector_reserve_00414630(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t std_vector_reallocate_004146B0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t addr_taken_0041479D(uint32_t a0);
uint32_t std_vector_reallocate_004147E0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t addr_taken_004148CE(uint32_t a0);
uint32_t std_vector_reallocate_004148F0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t addr_taken_004149EE(uint32_t a0);
uint32_t sub_00414A10(uint32_t self, uint32_t a1);
uint32_t sub_00414A70(uint32_t self, uint32_t a1);
uint32_t sub_00414AD0(uint32_t self, uint32_t a1);
uint32_t addr_taken_00414D3F(uint32_t a0);
uint32_t tail_00838BC0_00417FB0(uint32_t a0);
uint32_t sub_00421770(uint32_t in_eax, uint32_t self);
uint32_t empty_stub_00425F6D(...);
uint32_t sub_004277A0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t stl_runtime_00427820(uint32_t self, uint32_t a2, uint32_t a0);
uint32_t stl_runtime_00427850(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t sub_00427900(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t sub_004279E0(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2, uint32_t a3, uint32_t a7, uint32_t a5, uint32_t a6, uint32_t a10, uint32_t a8);
uint32_t basic_filebuf__vslot3_0094486C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t basic_filebuf__vslot7_0094486C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t basic_filebuf__vslot10_0094486C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t basic_filebuf__vslot11_0094486C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a7, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
uint32_t basic_filebuf__vslot12_0094486C(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t empty_stub_004281B9(...);
uint32_t basic_filebuf__vslot14_0094486C(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t sub_00428240(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t basic_filebuf__dtor_0094486C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t stl_string_runtime_00428320(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t helper_collate_004283D0(uint32_t self, uint32_t in_esi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t stl_runtime_00428400(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t stl_runtime_00428480(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t sub_00428530(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a8, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a13, uint32_t a9);
uint32_t stl_runtime_004285C0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t stl_runtime_00428706(uint32_t a0);
uint32_t stl_runtime_mid_00428734(...);
uint32_t stl_runtime_0042873A(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t stl_runtime_004287A0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t stl_runtime_00428800(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t stl_runtime_00428880(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t helper_clFileSaveSystem_00428980(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t stl_runtime_004289D0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t helper_basic_filebuf_00428A20(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t helper_basic_filebuf_00428B60(uint32_t self);
uint32_t stl_string_runtime_00428C30(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t sub_00428CF0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t helper_basic_filebuf_00428DB0(uint32_t self, uint32_t a0, uint32_t a1);
uint32_t stl_runtime_00428E10(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t crt_stl_deallocation_00428F18(uint32_t a0);
uint32_t helper_SpriteAnimeResourcePathProducerLocal_00428F40(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t empty_stub_0042901E(...);
uint32_t stl_runtime_00429020(uint32_t self, uint32_t d0, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t msg_bad_cast_00429070(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a8);
uint32_t sub_004291B0(uint32_t in_eax, uint32_t self, uint32_t a1);
uint32_t helper_money_get_00429210(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t sub_00429250(uint32_t in_ebx, uint32_t in_esi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t crt_stl_deallocation_00429300(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t addr_taken_0042938F(uint32_t in_ebx, uint32_t a0);
uint32_t crt_stl_deallocation_004293E0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1);
uint32_t stl_runtime_00429430(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t addr_taken_0042949A(uint32_t in_ebx, uint32_t a0);
uint32_t stl_runtime_00429510(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a12, uint32_t a8);
uint32_t stl_runtime_004295A0(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t stl_runtime_00429670(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t ctype__dtor_009447EC(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t sub_00429990(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t crt_stl_deallocation_00429A40(uint32_t self, uint32_t in_esi);
uint32_t crt_stl_deallocation_00429A60(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t stl_runtime_00429B10(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t msg_bad_cast_00429BF0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t stl_runtime_00429D30(uint32_t self, uint32_t d0, uint32_t a0);
uint32_t alias_of_memset_00429DB0(uint32_t self, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t basic_streambuf__dtor_0094482C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t empty_stub_0042A0CC(...);
uint32_t sub_0042A120(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a6);
uint32_t sub_0042A1A0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
inline constexpr auto &thunk_exception_dtor_0042A1E0 = imp__1exception_std_UAE_XZ_975c; // 0x0042A1E0 tail alias
uint32_t sub_0042A1F0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t sub_0042A220(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_0042A240(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t basic_istream__dtor_0099F6E8(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_0042A440(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t sub_0042A930(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t stl_runtime_0042AA40(uint32_t in_eax, uint32_t self, uint32_t in_esi);
uint32_t stl_runtime_0042AAA0(uint32_t in_esi, uint32_t a1);
uint32_t crt_stl_deallocation_0042AB20(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t render_object_release_0042B3F0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t msg_invalid_vector_t_subscript_0042BBD0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t msg_invalid_vector_t_subscript_0042BCD0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t crt_malloc_debug_0042BDE0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t crt_list_array_clear_0042BFD0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t sub_0042C060(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t sub_0042C120(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t crt_list_array_delete_0042C1D0(uint32_t in_eax, uint32_t in_esi);
uint32_t alias_of_msg_invalid_vector_t_subscript_0042BCD0_0042C1F0(uint32_t in_eax, uint32_t in_esi);
uint32_t set_field_0x4_0042C280(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t fnptr_cleffectprojectionshadow_vta_0042C960(uint32_t self);
uint32_t sub_0042D5B0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t sub_0042F9D0(uint32_t in_eax, uint32_t in_esi);
uint32_t helper_memory_stream_0042FA00(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t std_vector_reserve_0042FA60(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t uses_crt_0042FB90(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t sub_0042FC00(uint32_t self, uint32_t a1, uint32_t a0, uint32_t a3);
uint32_t uses_crt_0042FC50(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t crt_static_dtor_0042FDF0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_004321B0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t empty_stub_004330C9(...);
uint32_t sub_004331D0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t sub_00433A40(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);
uint32_t std_vector_reserve_00433AC0(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t std_vector_reallocate_00433B30(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t addr_taken_00433C17(uint32_t a0);
uint32_t stream_teardown_thunk(uint32_t self, uint32_t in_esi);
uint32_t stream_teardown_alias();
uint32_t sub_004340D0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t std_string_tidy_004607B0(uint32_t in_esi);
uint32_t stl_table_string_for_bulk_load_004607E0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a6, uint32_t a0, uint32_t a4, uint32_t a5);
uint32_t stl_table_string_for_bulk_load_00460990(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a6, uint32_t a0, uint32_t a4, uint32_t a5);
uint32_t msg_invalid_map_set_t_iterator_00460D20(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a2);
uint32_t stl_runtime_00460FC0(uint32_t self, uint32_t a0);
uint32_t stl_runtime_00461020(uint32_t in_eax, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t stl_runtime_00461080(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t msg_map_set_t_too_long_004611E0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t stl_runtime_00461390(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t sub_00461431(uint32_t a0);
uint32_t sub_0046144D(uint32_t in_eax, uint32_t a0);
uint32_t stl_runtime_00461480(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t allnet_auth__record_complete_004620C0(uint32_t a0);
uint32_t uses_crt_00469800(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t msg_invalid_string_position_00469890(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a6, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t std_vector_reserve_00469BD0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t stl_string_runtime_00469C50(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t msg_invalid_string_position_00469D70(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a7, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t std_vector_reallocate_0046A0A0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t addr_taken_0046A1A8(uint32_t a0);
uint32_t msg_invalid_string_position_0046A1D0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t std_wstring_assign_0046A3B0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t addr_taken_0046AC90(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t crt_helper_0046AD90(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t alias_0046B398_0046B2F0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t std_vector_helper_0046B490(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t msg_bad_cast_0046BAD0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t tail_008B2FE1_0046BC40(uint32_t self);
uint32_t tail_008B2FEA_0046BC50(uint32_t self);
uint32_t playdata_save_player_00473EF0(uint32_t in_esi, uint32_t in_edi);
uint32_t std_vector_fill_ctor_0047B120(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t addr_taken_0047B1C4(uint32_t a0);
uint32_t uses_crt_0047B1E0(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t std_vector_string_insert_0047B370(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t std_vector_dtor_0047B660(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t std_vector_wstring_pop_back_0047BAF0(uint32_t in_esi, uint32_t in_edi);
uint32_t sub_0047BB30(uint32_t self, uint32_t in_esi, uint32_t a2);
uint32_t sub_0047BB80(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t msg_invalid_bitset_n_position_0047BC20(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t msg_invalid_bitset_n_position_0047BC80(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t std_vector_base_ctor_0047BD90(uint32_t in_esi, uint32_t in_edi);
uint32_t free_three_pointer_block(uint32_t in_esi);
uint32_t std_vector_base_ctor_0047BE00(uint32_t in_esi, uint32_t in_edi);
uint32_t std_vector_base_ctor_0047BEB0(uint32_t in_esi, uint32_t in_edi);
uint32_t std_vector_base_ctor_0047BEF0(uint32_t in_esi, uint32_t in_edi);
uint32_t std_vector_reserve_0047BF30(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t std_vector_base_ctor_0047BFB0(uint32_t in_esi, uint32_t in_edi);
uint32_t std_vector_reserve_0047C060(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t addr_taken_0047C187(uint32_t a0);
uint32_t sub_0047C1B0(uint32_t self, uint32_t a1);
uint32_t std_vector_reallocate_0047C210(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t addr_taken_0047C30A(uint32_t a0);
uint32_t std_vector_reallocate_0047C330(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t addr_taken_0047C407(uint32_t a0);
uint32_t sub_0047C430(uint32_t self, uint32_t a1);
uint32_t std_vector_reallocate_0047C4E0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t addr_taken_0047C5A1(uint32_t a0);
uint32_t sub_0047C810(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t std_vector_fill_ctor_0047C930(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t addr_taken_0047CAEB(uint32_t in_ebx, uint32_t a0);
uint32_t std_string_reset_0047CB60(uint32_t in_esi);
uint32_t std_vector_helper_0047CBC0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a8);
uint32_t uses_crt_0047D010(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_0047DAB0(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t tail_0048111E_004811D4();
uint32_t delete_singleton_00482D30(uint32_t in_eax);
uint32_t sub_00482D50(uint32_t in_esi, uint32_t a1);
uint32_t msg_invalid_map_set_t_iterator_00482DC0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a2);
uint32_t sub_00483090(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t stl_tree_min_00483110(uint32_t in_eax, uint32_t self);
uint32_t stl_tree_lbound_004831F0(uint32_t in_eax, uint32_t self, uint32_t a0);
uint32_t sub_00483240(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t msg_map_set_t_too_long_00483320(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a2);
uint32_t sub_004834D0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t sub_00483571(uint32_t a0);
uint32_t sub_0048358D(uint32_t d0, uint32_t a0);
uint32_t std_string_ctor_cstr_00485D90(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t a3);
uint32_t set_field_0x20_00485E10(uint32_t in_esi);
uint32_t sub_00485F10(uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t sub_00486930(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_0048AD90(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t std_vector_reserve_0048B1F0(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t sub_00495300(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t sub_00495FD0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t sub_00496E30(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t sub_004AC5E0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t object_delete_004B5D40(uint32_t in_eax, uint32_t in_esi);
uint32_t set_field_0x4_004B5DF0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t sub_004B5EB0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t uses_crt_004B6000(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t msg_deque_t_too_long_004B6080(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t sub_004B6260(uint32_t self, uint32_t in_ebx, uint32_t in_esi);
uint32_t sub_004B6300(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1);
uint32_t stl_runtime_004B6740(...);  // argument list not established: flattened guest ABI
uint32_t stl_runtime_004B67E6(uint32_t a0);
uint32_t stl_runtime_004B6814(uint32_t in_ebx, uint32_t a0);
uint32_t stl_runtime_004B6817(uint32_t in_ebx, uint32_t in_edi, uint32_t a1);
uint32_t stl_runtime_004B6819(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t stl_runtime_004B6870(uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t fnptr_addr_taken_004b8bff_004B8C05(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t alias_of_clHudEffectMikeMessage__destroy_004B8CB0(uint32_t in_esi, uint32_t in_edi);
uint32_t sub_004B8F70(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t fnptr_addr_taken_004ba2ba_004BA2C7(uint32_t in_ebx, uint32_t a0);
uint32_t container_free_and_clear(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t set_field_0x8_004BA600(uint32_t in_esi);
uint32_t utf8_to_ansi_004BA980(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1);
uint32_t fnptr_addr_taken_004bb0f2_004BB120(uint32_t in_ebx, uint32_t in_esi, uint32_t a0);
uint32_t crt_helper_004BB880(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t helper_basic_stringbuf_004BBB80(uint32_t in_esi);
uint32_t helper_num_put_004BC640(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a12, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9, uint32_t a10);
uint32_t helper_num_put_004BCCB0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a10, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7);
uint32_t streambuf_sputn_004BCF90(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a6, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
uint32_t num_put_integer_004BD220(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a8, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6);
uint32_t sub_004BD2C0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t fnptr_addr_taken_004bd572_004BD5A0(uint32_t in_ebx, uint32_t a0);
uint32_t tail_004BD720_004BD82A(uint32_t in_ebx, uint32_t a1);
uint32_t tail_004BD7BD_004BD8CA(uint32_t a0);
uint32_t msg_false_004BDD10(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a1);
uint32_t alias_of_operator_new_004BDE10(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a6);
uint32_t tail_dispatch_0x38_004BDFD0();
uint32_t uses_crt_004BE020(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t calls_only_thunk_memcpy_008C6E50_004BFDB0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t empty_stub_004CFFFF(...);
uint32_t alias_004DEC10_004D4B70(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a6, uint32_t a0, uint32_t arg_7, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t alias_005054C0_004D71F0(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a6, uint32_t a0, uint32_t arg_7, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t alias_0050A340_004D7670(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a6, uint32_t a0, uint32_t arg_7, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t alias_0050F1C0_004D79E0(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a6, uint32_t a0, uint32_t arg_7, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t alias_0050F1C0_004D79E8(uint32_t in_eax, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t empty_stub_005DAA4F(...);
uint32_t uses_crt_005E3880(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t uses_crt_005E3940(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t alias_of_alias_of_uses_crt_005E3880_005E3E60_005E3D20(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t alias_of_uses_crt_005E3880_005E3E60(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t uses_crt_005E4E60(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t set_field_0x300_005E5040(uint32_t in_esi);
uint32_t get_field_0x4_005E7590(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t alias_of_get_field_0x4_005E7590_005E7600(uint32_t in_esi);
uint32_t msg_effects_texture_005EA690(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t sub_005EF4E0(uint32_t in_eax);
uint32_t asset_psh_005F0E70(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a9, uint32_t a0, uint32_t a4, uint32_t a5, uint32_t a7, uint32_t a8);
uint32_t asset_psh_005F10A0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a7, uint32_t a0, uint32_t a1, uint32_t a5, uint32_t a6, uint32_t a8, uint32_t a9, uint32_t a17);
uint32_t sub_005F4AE0(uint32_t in_esi, uint32_t in_edi);
uint32_t empty_stub_005F4D5F(...);
uint32_t empty_stub_005F5558(...);
uint32_t empty_stub_005F6F67(...);
uint32_t empty_stub_005F6F6C(...);
uint32_t empty_stub_005F7CCE(...);
uint32_t uses_crt_005F9040(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t uses_crt_005FE020(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t a1);
uint32_t msg_1_na_mpr0_005FE1C0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t five_string_members_dtor_005FF330(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t string_double_dtor_b(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t std_vector_reserve_helper_005FF6E0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t std_vector_reserve_005FF790(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t std_vector_reallocate_005FF800(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t addr_taken_005FF8D7(uint32_t a0);
uint32_t empty_stub_00600007(...);
uint32_t empty_stub_0060000B(...);
uint32_t empty_stub_00600069(...);
uint32_t fnptr_addr_taken_006009e2_00600A10(uint32_t in_ebx, uint32_t in_esi, uint32_t a0);
uint32_t addr_taken_00604B20(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t tail_006053C4_006054D2(uint32_t in_esi, uint32_t a1);
uint32_t tail_00605465_00605562(uint32_t a0);
uint32_t msg_i64d_00605570(uint32_t in_ebx, uint32_t in_esi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t alias_of_base_object_dtor_00605710(uint32_t self, uint32_t in_esi);
uint32_t msg_00000000000000000000_00605750(uint32_t in_esi, uint32_t in_edi);
uint32_t shared_ptr_decref(uint32_t self, uint32_t in_esi, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6);
uint32_t helper_clFileSaveSystem_00606CA0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t sub_00606D30(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t std_vector_fill_ctor_00606DB0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t addr_taken_00606E77(uint32_t a0);
uint32_t sub_00606E90(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a8);
uint32_t addr_taken_00606F0A(uint32_t in_ebx, uint32_t a0);
uint32_t alias_of_draw_obj_release_buffers_006079E0(uint32_t in_esi, uint32_t in_edi);
uint32_t uses_crt_00608410(uint32_t self, uint32_t in_esi, uint32_t a1);
uint32_t uses_crt_00608480(uint32_t self, uint32_t in_esi, uint32_t a1);
uint32_t addr_taken_006098B0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t table_dispatch_0060D770(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t refcount_release_object(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6);
uint32_t addr_taken_00611730(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t addr_taken_00612370(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t addr_taken_00613300(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t alias_of_alias_of_uses_crt_005E3880_005E3E60_00616F70(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t empty_stub_00617474(...);
uint32_t empty_stub_00617475(...);
uint32_t uses_crt_0061AD30(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a6, uint32_t a3);
uint32_t uses_crt_0061AEB0(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t asset_bin_helper_0061B100(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t uses_crt_0061B630(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t asset_bin_helper_0061B750(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t addr_taken_0061BA20(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t asset_bin_0061C040(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t sub_0061F6F0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t addr_taken_0061F7A3(uint32_t a0);
uint32_t std_vector_base_ctor_0061F8D0(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);
uint32_t std_vector_reserve_0061F910(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clDistortionManager__buffer_init_00622710(uint32_t in_ebx, uint32_t in_esi);
uint32_t ret_stub_2();
uint32_t asset_racecommon_bin_006265E0(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4);
uint32_t uses_crt_006273E0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t empty_stub_006276CF(...);
uint32_t caractbase__array_ctor_006283A0(uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t alias_of_clCarActDamageSlip__state_check_0062FCB0(uint32_t in_esi);
uint32_t tail_006363D0_00633FD0(uint32_t a0);
uint32_t empty_stub_00637465(...);
uint32_t alias_006A4730_0063D3CF(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t msg_cannon_body_rot_0063D41E(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t mid_entry_of_0063D2F0_0063D47B(uint32_t in_eax, uint32_t in_esi, uint32_t a2);
uint32_t tail_0063D47B_0063D505(uint32_t in_eax, uint32_t self);
uint32_t addr_taken_00642600(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t tail_00641850_00642690(uint32_t a0);
uint32_t tail_00641D90_006426A0(uint32_t a0);
uint32_t msg_norm_jugemu_00642DD0(uint32_t in_esi, uint32_t a1, uint32_t a0);
uint32_t crt_helper_00649830(uint32_t in_eax);
uint32_t addr_taken_0064B220(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t alias_0064F6B6_0064F5D1(uint32_t in_eax, uint32_t in_ebx, uint32_t a5);
uint32_t alias_clmakecarbase_00652a33_00652AAD(uint32_t in_eax, uint32_t in_ebx, uint32_t a3);
uint32_t empty_stub_00655648(...);
uint32_t empty_stub_006556BE(...);
uint32_t empty_stub_0065574A(...);
uint32_t empty_stub_00655E9C(...);
uint32_t empty_stub_0065674E(...);
uint32_t empty_stub_0066008F(...);
uint32_t tail_clmakecarbase_dtor_009be50_00660210(uint32_t self);
uint32_t uses_crt_00660D48(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t uses_crt_00660E0D(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t uses_crt_00660EC5(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t mid_entry_of_00660390_00660F25(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t a3);
uint32_t mid_entry_of_00660390_00660F2C(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4);
uint32_t alias_uses_crt_00660ec5_00660F8B(uint32_t in_eax, uint32_t in_edi);
uint32_t crt_helper_00660FAB(uint32_t in_eax);
uint32_t tail_clplayercar_dtor_009be6dc_006644B0(uint32_t self);
uint32_t tail_clrivalcar_dtor_009be89c_00668BC0(uint32_t self);
uint32_t uses_crt_00669500(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t alias_00606A80_006744C0(uint32_t in_ebx);
uint32_t race_goal_replay_record(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t string_keyed_table_lookup_00674BB0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t conquest_reward_loader_00675A60(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t msg_03x_00675E60(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t uses_crt_00675F60(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t uses_crt_00676030(uint32_t in_ebx, uint32_t in_edi, uint32_t a0);
uint32_t msg_invalid_stoi_argument_00676090(uint32_t in_eax, uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t asset_conquestrewardall_bin_00676430(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t empty_stub_00676F6C(...);
uint32_t fnptr_cldrawdriverobj_vtable_init__006772D0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t alias_of_msg_model_driver_don_motion_do_006785C0_00678480(uint32_t self);
uint32_t msg_model_driver_don_motion_do_006785C0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1);
uint32_t asset_it_bumper_01_bin_0067FB10(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t empty_stub_00680028(...);
uint32_t empty_stub_0068002A(...);
uint32_t empty_stub_0068002D(...);
uint32_t msg_tire_fl_00681D10(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t helper_clCarModelLoadManager_006866F0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t msg_norm_jugemu_00686920(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t alias_cldrawkartobj_00687d80_00687E77(uint32_t in_ebx);
uint32_t alias_cldrawkartobj_00687d84_00687EC9();
uint32_t empty_stub_0068A85C(...);
uint32_t uses_crt_0068AA70(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t alias_of_operator_new_0068D890(uint32_t in_esi, uint32_t in_edi);
uint32_t empty_stub_0068EE97(...);
uint32_t std_vector_reserve_00691EB0(uint32_t in_esi);
uint32_t uses_crt_00691F10(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t addr_taken_00692BD0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t table_dispatch_00692EA0(uint32_t self, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t std_vector_reserve_00695400(uint32_t in_esi);
uint32_t std_vector_reserve_00695460(uint32_t in_esi);
uint32_t uses_crt_006954C0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t uses_crt_00695560(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t addr_taken_00696F30(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t crt_global_free_00697990();
uint32_t mid_entry_of_00699A10_00699FBC(uint32_t in_eax, uint32_t in_ebx, uint32_t in_edi, uint32_t a4, uint32_t a8);
uint32_t table_dispatch_0069A190(uint32_t self, uint32_t in_esi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t alias_of_worker_thread_teardown_0069C7C0(uint32_t in_esi, uint32_t in_edi);
uint32_t table_dispatch_0069CA10(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t sub_0069D630(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t alias_00697780_0069D9A0(uint32_t in_esi, uint32_t in_edi);
uint32_t msg_test_0069E5C0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t uses_crt_0069EB90(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4);
uint32_t msg_japanese_0069F800(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t crt_helper_0069F8D0(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t crt_helper_0069FAC0(uint32_t self, uint32_t d0);
uint32_t crt_helper_0069FB20(uint32_t in_eax, uint32_t self);
uint32_t crt_helper_0069FB80(uint32_t self, uint32_t in_edi);
uint32_t crt_helper_0069FBC0(uint32_t d0, uint32_t in_edi);
uint32_t sub_006A0200(uint32_t self, uint32_t in_esi, uint32_t a2);
uint32_t std_vector_reserve_wrapper_006A03D0(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);
uint32_t std_vector_reserve_006A04F0(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t std_vector_reallocate_006A0610(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t addr_taken_006A06C3(uint32_t a0);
uint32_t uses_crt_006A30B0(uint32_t in_esi, uint32_t a1);
uint32_t crt_helper_006A3130();
uint32_t addr_taken_006AA4A7(uint32_t a0);
uint32_t uses_crt_006AD870(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t addr_taken_006B3050(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t addr_taken_006B37F0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t class_dtor_vtable_9DAB14(uint32_t self, uint32_t in_esi, uint32_t a1);
uint32_t asset_hinttipscategory_bin_006B50B0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t mid_entry_of_006B9C20_006BA43C(uint32_t in_ebx, uint32_t in_esi, uint32_t a2);
uint32_t msg_res_con_prm_006BF9B0(uint32_t in_esi);
uint32_t asset_eggslotitemparam_bin_006C0F90(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t asset_eggslotitemparam_bin_006C3D90(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t empty_stub_006C6C75(...);
uint32_t tail_clitembananatrain_dtor_009_006D2880(uint32_t self);
uint32_t tail_clitembarrier_dtor_009de51_006D2980(uint32_t self);
uint32_t std_string_tidy_006D32D0(uint32_t in_esi);
uint32_t alias_clmakelinemanager_00431990_006D7230();
uint32_t empty_stub_006D726F(...);
uint32_t alias_0076A420_006D7AD0(uint32_t self, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t tail_clitemaroundatk_vtable_ini_006DAB20(uint32_t self);
uint32_t tail_clitemshot_dtor_009df6d4_006DAB40(uint32_t self);
uint32_t tail_clitemfrontbound_vtable_in_006DAB70(uint32_t self);
uint32_t tail_clitemobsess_dtor_009dfa24_006DAB80(uint32_t self);
uint32_t tail_clitemfront_dtor_009de89c_006DABD0(uint32_t self);
uint32_t tail_clitembase_dtor_009de6f4_006DABF0(uint32_t self);
uint32_t tail_clitemrollup_vtable_init_0_006DAC10(uint32_t self);
uint32_t tail_clitembazookapie_dtor_009d_006DB9B0(uint32_t self);
uint32_t tail_clitembulletpie_dtor_009df_006DB9C0(uint32_t self);
uint32_t tail_clitembazookaegg_dtor_009e_006DB9D0(uint32_t self);
uint32_t tail_clitembulletegg_dtor_009e0_006DB9E0(uint32_t self);
uint32_t tail_clitemswing_vtable_init_00_006DC1D0(uint32_t self);
uint32_t tail_clitemblackegg_dtor_009e09_006DCDE0(uint32_t self);
uint32_t tail_clitembossgalaga_dtor_009e_006DD3A0(uint32_t self);
uint32_t tail_clitemput_vtable_init_006d_006DD400(uint32_t self);
uint32_t tail_clitemcharakanban_dtor_009_006DDA70(uint32_t self);
uint32_t tail_clitemcloud_vtable_init_00_006DE0A0(uint32_t self);
uint32_t tail_clitemdajaremic_dtor_009e2_006DED90(uint32_t self);
uint32_t tail_clitemdajaremiccoll_dtor_0_006DEDB0(uint32_t self);
uint32_t tail_clitemdossun_dtor_009e23e4_006DFCA0(uint32_t self);
uint32_t empty_stub_006E002E(...);
uint32_t empty_stub_006E002F(...);
uint32_t tail_clitemfireball_dtor_009e27_006E0820(uint32_t self);
uint32_t tail_clitemflamesource_dtor_009_006E0A60(uint32_t self);
uint32_t tail_clitemgabyo_dtor_009e2d7c_006E1710(uint32_t self);
uint32_t tail_clitemgummi_dtor_009e30fc_006E1820(uint32_t self);
uint32_t tail_clitemhanamegane_dtor_009e_006E19D0(uint32_t self);
uint32_t tail_clitemharisenbon_dtor_009e_006E1E30(uint32_t self);
uint32_t tail_clitemhigepen_dtor_009e3f4_006E22F0(uint32_t self);
uint32_t tail_clitemyoyo_dtor_009e4324_006E2A70(uint32_t self);
uint32_t tail_clitemiceball_dtor_009e450_006E2F00(uint32_t self);
uint32_t tail_clitemkansyakuball_dtor_00_006E3BA0(uint32_t self);
uint32_t tail_clitemkartpie_dtor_009e4d5_006E3CC0(uint32_t self);
uint32_t tail_clitemkinokopaper_dtor_009_006E45D0(uint32_t self);
uint32_t tail_clitemkinokomini_dtor_009e_006E45E0(uint32_t self);
uint32_t tail_clitemkouraparadice_dtor_0_006E7D80(uint32_t self);
uint32_t tail_clitemback_vtable_init_006_006E7DA0(uint32_t self);
uint32_t tail_clitemmagicball_dtor_009e7_006E8040(uint32_t self);
uint32_t tail_clitemmariocoin_dtor_009e7_006E8C80(uint32_t self);
uint32_t tail_clitemmariocoinobj_dtor_00_006E8C90(uint32_t self);
uint32_t tail_clitemojamaframe_dtor_009e_006E9FB0(uint32_t self);
uint32_t tail_clitemonchispeaker_dtor_00_006EA560(uint32_t self);
uint32_t tail_clitempowblock_dtor_009e8d_006EB770(uint32_t self);
uint32_t tail_clitempowerup_vtable_init__006EB800(uint32_t self);
uint32_t tail_clitempump_dtor_009e90ac_006EC3F0(uint32_t self);
uint32_t tail_clitemrabbitear_dtor_009e9_006EC560(uint32_t self);
uint32_t tail_clitemrallyx_dtor_009e95d4_006ECD60(uint32_t self);
uint32_t tail_clitemspidernet_dtor_009ea_006ED330(uint32_t self);
uint32_t tail_clitemstar_dtor_009ea21c_006ED5C0(uint32_t self);
uint32_t tail_clitemtarai_vtable_init_00_006EEA00(uint32_t self);
uint32_t tail_clitemtaru_dtor_009eac24_006EF490(uint32_t self);
uint32_t empty_stub_006F004C(...);
uint32_t empty_stub_006F004D(...);
uint32_t empty_stub_006F004E(...);
uint32_t empty_stub_006F004F(...);
uint32_t empty_stub_006F0059(...);
uint32_t empty_stub_006F0068(...);
uint32_t empty_stub_006F0069(...);
uint32_t empty_stub_006F006C(...);
uint32_t empty_stub_006F006D(...);
uint32_t empty_stub_006F006E(...);
uint32_t empty_stub_006F006F(...);
uint32_t tail_clitemteresa_dtor_009eadfc_006F0070(uint32_t self);
uint32_t tail_clitemteresa_dtor_009eadfc_006F0073();
uint32_t empty_stub_006F0079(...);
uint32_t empty_stub_006F007A(...);
uint32_t tail_clitemtimerbomb_dtor_009eb_006F1030(uint32_t self);
uint32_t tail_clitemfrontfloat_vtable_in_006F11C0(uint32_t self);
uint32_t tail_clitemtornado_dtor_009eb92_006F1B30(uint32_t self);
uint32_t tail_clitemuniboobj_dtor_009eba_006F2800(uint32_t self);
uint32_t tail_clitemunibo_dtor_009ebcac_006F2810(uint32_t self);
uint32_t tail_006DA510_006F2A40();
uint32_t tail_clitemvirus_vtable_init_00_006F3070(uint32_t self);
uint32_t tail_clitemwaraibukuro_dtor_009_006F34E0(uint32_t self);
uint32_t uses_crt_006F6E00(uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t uses_crt_006F7345(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t clJugemu__register_assets_006F73B4(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4);
uint32_t race__copy_00701D90(uint32_t in_esi, uint32_t in_edi);
uint32_t alias_of_std_string_assign_007050E0(uint32_t in_esi, uint32_t in_edi);
uint32_t sub_007068E0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t addr_taken_00706A8D(uint32_t a0);
uint32_t empty_stub_00706B5F(...);
uint32_t empty_stub_00706B6B(...);
uint32_t sub_00707790(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a17, uint32_t a0, uint32_t a2, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a9, uint32_t a10, uint32_t a11, uint32_t a12, uint32_t a13, uint32_t a14, uint32_t a15, uint32_t a16);
uint32_t clHttpReq_EventInfo__vector_dtor_00712320(uint32_t self, uint32_t in_esi, uint32_t a2);
uint32_t addr_taken_00712577(uint32_t a0);
uint32_t addr_taken_007131AD(uint32_t a0);
uint32_t merge_absfloat_pairs_00715280(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t addr_taken_00716CD0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t net_connection_teardown_00718BE0(uint32_t in_eax, uint32_t in_esi);
uint32_t uses_crt_0071B090(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t network_wsa_startup_0071BB10(uint32_t a0);
uint32_t sub_0071BE05(uint32_t in_edi, uint32_t a0);
uint32_t mid_entry_of_0071BB70_0071BFA5(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t msg_unable_to_allocate_memory__0071C180(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t msg_wsasocket_d_failed_to_get__0071C3C0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t msg_mk3100_1_na_mpr0_0071C8A0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t msg_getadaptersinfo_error_d_0071CB20(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t fnptr_clfilesavesystem_vtable_init_0071DFC0(uint32_t self, uint32_t in_esi);
uint32_t fnptr_clfilesavesystem_vtable_init_0071E030(uint32_t self, uint32_t in_esi);
uint32_t sub_0071E0B0(uint32_t in_ebx, uint32_t in_esi, uint32_t a1, uint32_t a0);
uint32_t uses_crt_0071F2A0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t helper_clHttpReq_AMIDInfo_0071FAD0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t msg_null_0071FB40(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t uses_crt_0071FCA0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t empty_stub_0072008F(...);
uint32_t std_vector_base_ctor_00720090(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);
uint32_t std_vector_base_ctor_007200D0(uint32_t in_esi, uint32_t in_edi);
uint32_t msg_mk3100_1_na_mpr0_00720190(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t uses_crt_00720340(uint32_t in_esi, uint32_t a1);
uint32_t msg_icmpsendecho_failed_error__007204A0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t uses_crt_007236F0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t fnptr_bad_alloc_vtable_init_00723a_00723A70(uint32_t self, uint32_t in_edi);
uint32_t std_list_transfer_range_00723F00(uint32_t in_eax, uint32_t d0, uint32_t in_esi, uint32_t in_edi, uint32_t a6, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t std_vector_reallocate_00723F70(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t addr_taken_00724067(uint32_t a0);
uint32_t std_vector_reallocate_00724090(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t addr_taken_0072415A(uint32_t a0);
uint32_t crt_helper_00725210(uint32_t in_esi, uint32_t a1, uint32_t a0);
uint32_t crt_helper_00725710(uint32_t in_esi, uint32_t a1, uint32_t a0);
uint32_t msg_vs_param_00728300(uint32_t in_esi, uint32_t a1, uint32_t a0);
uint32_t asset_vsparam_bin_00728740(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t object_member_release_0072DA40(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t msg_excel_header_0072DB20(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t msg_data_model_stage_0072E010(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t fnptr_clmapobj_fceventaliengroupa__0072E2E0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t tail_racemapobjects_0072f1c0_0072F820();
uint32_t empty_stub_0073000A(...);
uint32_t empty_stub_0073254E(...);
uint32_t empty_stub_00736772(...);
uint32_t tail_0072E9A0_00736B80();
uint32_t empty_stub_0073745F(...);
uint32_t empty_stub_0073776F(...);
uint32_t addr_taken_0073A3D0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t asset_sky01_bin_00741A60(uint32_t in_esi);
uint32_t asset_sky01_bin_00741B70(uint32_t self, uint32_t in_esi);
uint32_t asset_sky01_bin_00741CE0(uint32_t self, uint32_t in_esi);
uint32_t asset_kp_sky_m_bin_00741E40(uint32_t self, uint32_t in_esi);
uint32_t asset_sky01_bin_00741FC0(uint32_t self, uint32_t in_esi);
uint32_t asset_sky01_bin_00742150(uint32_t self, uint32_t in_esi);
uint32_t asset_kp_sky_m_bin_007422B0(uint32_t self, uint32_t in_esi);
uint32_t asset_mr_s_n_godray_bin_00742460(uint32_t self, uint32_t in_esi);
uint32_t asset_mr_s_r_godray_bin_007425E0(uint32_t self, uint32_t in_esi);
uint32_t asset_mr_s_n_godray_bin_00742760(uint32_t self, uint32_t in_esi);
uint32_t asset_mr_l_n_godray_bin_007428E0(uint32_t self, uint32_t in_esi);
uint32_t asset_mr_l_r_godray_bin_00742A60(uint32_t self, uint32_t in_esi);
uint32_t asset_mr_l_n_godray_bin_00742BE0(uint32_t self, uint32_t in_esi);
uint32_t asset_tk_sky_n_bin_00742D60(uint32_t self, uint32_t in_esi);
uint32_t asset_tk_sky_n_bin_00742E20(uint32_t self, uint32_t in_esi);
uint32_t asset_tk_sky_s_n_m_bin_00742ED0(uint32_t self, uint32_t in_esi);
uint32_t asset_tk_l_n_godray_bin_00742FA0(uint32_t self, uint32_t in_esi);
uint32_t asset_tk_l_r_godray_bin_00743090(uint32_t self, uint32_t in_esi);
uint32_t asset_tk_l_n_godray_bin_00743180(uint32_t self, uint32_t in_esi);
uint32_t asset_jr_sky_n_bin_00743270(uint32_t self, uint32_t in_esi);
uint32_t asset_jr_sky_d_bin_00743340(uint32_t self, uint32_t in_esi);
uint32_t asset_jr_sky_n_m_bin_00743410(uint32_t self, uint32_t in_esi);
uint32_t asset_jr_sky_n_bin_007434F0(uint32_t self, uint32_t in_esi);
uint32_t asset_jr_sky_d_bin_007435C0(uint32_t self, uint32_t in_esi);
uint32_t asset_jr_sky_n_m_bin_00743690(uint32_t self, uint32_t in_esi);
uint32_t asset_ko_sky01_bin_00743770(uint32_t self, uint32_t in_esi);
uint32_t asset_ko_sky01_bin_00743850(uint32_t self, uint32_t in_esi);
uint32_t asset_ko_sky_m_bin_00743930(uint32_t self, uint32_t in_esi);
uint32_t asset_ko_sky01_bin_00743A10(uint32_t self, uint32_t in_esi);
uint32_t asset_ko_sky01_bin_00743AF0(uint32_t self, uint32_t in_esi);
uint32_t asset_ko_sky_m_bin_00743BD0(uint32_t self, uint32_t in_esi);
uint32_t asset_fc_sky_d_bin_00743CB0(uint32_t self, uint32_t in_esi);
uint32_t asset_fc_sky_d_bin_00743D80(uint32_t self, uint32_t in_esi);
uint32_t asset_fc_sky_d_m_bin_00743E50(uint32_t self, uint32_t in_esi);
uint32_t asset_fc_sky_d_m_bin_00743F20(uint32_t self, uint32_t in_esi);
uint32_t asset_fm_sky_bin_00743FF0(uint32_t self, uint32_t in_esi);
uint32_t asset_fm_sky_bin_007440B0(uint32_t self, uint32_t in_esi);
uint32_t asset_fj_s_n_sky_bin_00744170(uint32_t self, uint32_t in_esi);
uint32_t asset_fj_s_n_sky_m_bin_00744240(uint32_t self, uint32_t in_esi);
uint32_t asset_fj_l_n_sky_bin_00744320(uint32_t self, uint32_t in_esi);
uint32_t asset_fj_l_n_sky_m_bin_007443F0(uint32_t self, uint32_t in_esi);
uint32_t addr_taken_007466A0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t map_loader_buffer_free_b_007466D0(uint32_t in_esi, uint32_t in_edi);
uint32_t crt_free_helper_007469F0(uint32_t self, uint32_t in_esi, uint32_t a2);
uint32_t addr_taken_00746D59(uint32_t a0);
uint32_t addr_taken_00746E5E(uint32_t in_ebx, uint32_t a0);
uint32_t asset_raceparam_bin_00747310(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t crt_free_helper_00747F30(uint32_t in_esi);
uint32_t alias_008C68A1_0074B346(uint32_t self, uint32_t d0, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t alias_008C68A1_0074B366(uint32_t in_eax, uint32_t self, uint32_t d0, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t alias_008C68A1_0074B392(uint32_t self, uint32_t d0, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t uses_crt_0074C5C0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t addr_taken_0074CF20(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t mid_entry_of_0074D1A0_0074D35E(uint32_t in_ebx, uint32_t in_edi, uint32_t a0);
uint32_t addr_taken_0074DFDB(uint32_t a0);
uint32_t addr_taken_0074E830(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t uses_crt_0074F790(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t uses_crt_0074F890(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t popup_atrco_window_build(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t popup_atrco_window_paths(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t empty_stub_0076008F(...);
uint32_t addr_taken_00762800(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t addr_taken_00762E50(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t empty_stub_0076378B(...);
uint32_t set_field_0x4_00765BA0(uint32_t in_esi, uint32_t in_edi);
uint32_t set_field_0x8_00769710(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t crt_helper_00769800(uint32_t in_esi, uint32_t in_edi);
uint32_t set_field_0x8_0076A0A0(uint32_t in_eax);
uint32_t clSteerEffect__reset_0076A760(uint32_t in_esi);
uint32_t table_dispatch_0076AB40(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t table_dispatch_0076B020(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t table_dispatch_0076B180(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t crt_helper_0076B2C0(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t msg_game_start_0076EDE0(uint32_t in_ebx, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_00770600(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t scalar_deleting_dtor_00771BB0(uint32_t in_esi);
uint32_t alias_of_container_free_block_00771E70(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_00771FD0(uint32_t in_eax, uint32_t in_esi);
uint32_t sub_00771FF0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t set_field_0x20_00772030(uint32_t in_esi, uint32_t in_edi);
uint32_t alias_of___ArrayUnwind_007721A0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t addr_taken_007722A0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t tail_00772970_00772910();
uint32_t std_ref_count_release_00772920(uint32_t self, uint32_t in_esi, uint32_t a0);
uint32_t refcount_release_shared(uint32_t in_esi);
uint32_t std_ref_count_decref_00772A20(uint32_t in_esi);
uint32_t alias_00773320_007732C0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t msg_https_user_banapassport_ne_007745D0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t fnptr_static_init_00936270_0077FA70(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t asset_continueslotitem_bin_00785660(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t a1);
uint32_t crt_helper_00785740(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t empty_stub_0078FFEE(...);
uint32_t fnptr_clglobalanimation_vtable_ini_00795180(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t fnptr_clglobalanimation_vtable_ini_00795370(uint32_t self, uint32_t in_esi, uint32_t a1);
uint32_t std_vector_shared_ptr_push_back_0079A630(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);
uint32_t std_vector_reserve_0079A6A0(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t std_vector_reallocate_0079A6F0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t addr_taken_0079A7B1(uint32_t a0);
uint32_t helper_clKartSelectAnimation_007A27E0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t addr_taken_007A2896(uint32_t a0);
uint32_t selector_id_lookup_007A2E00(uint32_t self, uint32_t a2, uint32_t a0);
uint32_t msg_sw_panel_007A6CE0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t msg_playanimation_select_d_007A7880(uint32_t in_eax, uint32_t in_esi);
uint32_t uses_crt_007AB330(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t crt_helper_007AEC20(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t alias_007AFAF0_007AF9D0(uint32_t self);
uint32_t uses_crt_007B5AA0(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t table_dispatch_007B6E40(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t table_dispatch_007B73A0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t asset_bin_007BD170(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t alias_0069E490_007BE710(uint32_t in_edi);
uint32_t fnptr_single_call_008c69e3_009426d_007BF7F0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t uses_crt_007C00F0(uint32_t self, uint32_t in_esi, uint32_t a1);
uint32_t uses_crt_007C05E0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t uses_crt_007C0670(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t addr_taken_007C0CF8(uint32_t a0);
uint32_t alias_of_worker_thread_teardown_007C18E0(uint32_t in_esi, uint32_t in_edi);
uint32_t asset_eggslotattackitem_bin_007C1C40(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t uses_crt_007C2630(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t alias_008C68A1_007C28C0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t msg_e_kart_prm_007C4C50(uint32_t self, uint32_t a1);
uint32_t mid_entry_of_007C8050_007C8255(uint32_t in_ebx, uint32_t in_edi, uint32_t a6);
uint32_t mid_entry_of_007C8050_007C8336(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a6);
uint32_t mid_entry_of_007C8050_007C8415(uint32_t in_eax, uint32_t in_ebx);
uint32_t tail_007C8415_007C8567(uint32_t in_eax, uint32_t in_esi);
uint32_t tail_007C8493_007C8580(uint32_t in_eax, uint32_t in_edi);
uint32_t scalar_deleting_dtor_007CE190(uint32_t in_eax, uint32_t in_edi);
uint32_t std_list_insert_node_007CE1B0(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);
uint32_t msg_chr_sel_prm_007CE9B0(uint32_t in_esi, uint32_t a1);
uint32_t empty_stub_007CF656(...);
uint32_t msg_krt_sel_prm_007D02C0(uint32_t in_esi, uint32_t a1);
uint32_t tail_007FC410_007D5A00();
uint32_t empty_stub_007E007C(...);
uint32_t empty_stub_007E007D(...);
uint32_t std_shared_ptr_release_007E43D0(uint32_t in_esi);
uint32_t empty_stub_007E74E5(...);
uint32_t empty_stub_007E74E9(...);
uint32_t fnptr_clnamcamselectscene_vtable_i_007EC320(uint32_t self, uint32_t in_esi);
uint32_t crt_helper_007F0AB0(uint32_t in_eax);
uint32_t alias_of_clNamCamSelectScene__get_field_0x4_007F1340_007F0AC0(uint32_t self, uint32_t in_esi, uint32_t a2);
uint32_t std_vector_reserve_007F0C00(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t std_vector_reallocate_007F0D00(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t addr_taken_007F0DC8(uint32_t a0);
uint32_t alias_007F1400_007F1390(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t addr_taken_007F1667(uint32_t a0);
uint32_t sub_007F16C0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t msg_eggslt_param_007F3F30(uint32_t in_esi, uint32_t a1);
uint32_t alias_008C68A1_007F9DB0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t alias_008C68A1_007F9E30(uint32_t in_ebx, uint32_t a0);
uint32_t alias_of_alias_008C68A1_007F9E30_007F9E93(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t mid_entry_of_007F9DB0_007F9EB1(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t a2);
uint32_t asset_bgcloneparam_bin_008006F0(uint32_t in_esi, uint32_t a1, uint32_t a0);
uint32_t uses_crt_00802CC0(uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t alias_of___security_check_cookie_00803710(uint32_t a0);
uint32_t alias_of___security_check_cookie_008037B0(uint32_t a0);
uint32_t std_string_helper_00803C50(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_00803D70(uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t addr_taken_008043B0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t msg_namcamtex_d_008045E0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t msg_sendtex_d_00804A20(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t msg_namcamtexsmall_d_00804B40(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t msg_sendtexsmall_d_00804F80(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t addr_taken_00805810(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t crt_helper_00805B90(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t qr_code_encode_decode_00805D30(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t qr_code_encode_decode_00805DF0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t qr_decode_string_00805F20(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t get_field_0x30_00805FF0(uint32_t in_eax);
uint32_t alias_008076FA_00807963(uint32_t in_ebx, uint32_t a13);
uint32_t helper_clTestModeMenuOther_00807D40(uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t alias_008143E2_0081429C(uint32_t in_esi, uint32_t in_edi);
uint32_t mid_entry_of_0081E270_0081E722(uint32_t in_ebx, uint32_t in_edi, uint32_t a2);
uint32_t alias_of_mid_entry_of_0081E270_0081E722_0081E724(uint32_t in_ebx, uint32_t in_edi, uint32_t a2);
uint32_t msg_icmpsendecho_failed_error__00820360(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0);
uint32_t msg_192_168_112_254_00820510(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t Pimpl__set_field_0x20_008208B0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t sub_00821940(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t helper_clTestModeMenuOnlineNetwork_00828020(uint32_t self, uint32_t in_esi, uint32_t a2);
uint32_t msg_icmpsendecho_failed_error__00828100(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t alias_0082FEE6_0082FC60(uint32_t in_eax, uint32_t self, uint32_t d0, uint32_t in_esi);
uint32_t alias_0082FEE5_0082FD20(uint32_t self, uint32_t d0, uint32_t in_esi);
uint32_t operator_new(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a5, uint32_t a3, uint32_t a4, uint32_t a8, uint32_t a6, uint32_t a7, uint32_t a11);
uint32_t operator_delete(uint32_t a0);
uint32_t log_enabled(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t log_printf(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t log_printf_va(uint32_t in_eax, uint32_t self, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a6);
uint32_t aligned_frame_helper(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t refcounted_ptr_assign(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);
uint32_t guest__rng_range(uint32_t in_eax);
uint32_t assert_fail(uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t list_node_unregister_dtor(uint32_t self);
uint32_t msg_invalid_vector_t_subscript_00833C50(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t fnptr_addr_taken_00834ae9_00834B17(uint32_t in_ebx, uint32_t in_esi, uint32_t a0);
uint32_t container_ptr_release(uint32_t in_eax, uint32_t in_esi);
uint32_t addr_taken_00834F91(uint32_t a0);
uint32_t sub_008352B0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t alias_of_crt_stl_deallocation_004293E0_00835320(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t alias_of_crt_stl_deallocation_004293E0_00835430(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t addr_taken_008356EA(uint32_t in_ebx, uint32_t in_edi, uint32_t a0);
uint32_t addr_taken_0083587B(uint32_t in_ebx, uint32_t a0);
uint32_t sub_00835BA0(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1);
uint32_t string_record_ctor_00835CA0(uint32_t self, uint32_t d0, uint32_t in_esi, uint32_t in_edi, uint32_t a8, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t msg_xelib_00835D60(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t matrix_nan_check_messagebox(uint32_t self, uint32_t d0, uint32_t in_esi, uint32_t a4, uint32_t a0);
uint32_t get_field_0x330_0083A210(uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t get_field_0x350_0083A490(uint32_t in_ebx, uint32_t a2, uint32_t a0);
uint32_t get_field_0x38C(uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t get_field_0x3D4(uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t get_addr_0x604(uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t crt_object_delete_0083AF10(uint32_t in_esi, uint32_t in_edi);
uint32_t set_field_0x600_0083AF60(uint32_t in_esi, uint32_t in_edi);
uint32_t lazy_singleton_getter(uint32_t self, uint32_t in_esi, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t alias_of_lazy_singleton_getter_0083B370(uint32_t in_esi);
uint32_t set_field_pair_0x370_0x3B8(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t set_field_pair_0x398_0x3E0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t set_field_pair_0x39C_0x3E4(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t set_field_pair_0x3A0_0x3E8(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t set_field_pair_0x3AC_0x3F4(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t set_field_pair_0x3A4_0x3EC(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t set_field_pair_0x3A8_0x3F0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t get_field_pair_0x398_0x3E0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1);
uint32_t sub_0083C400(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t sub_0083C480(uint32_t in_esi, uint32_t in_edi);
uint32_t sub_0083EEB0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t effect_record_state_query_0083F300(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_0083F9A0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4);
uint32_t resource_manager_update_00840370(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4);
uint32_t sub_00842D30(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_00843180(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t fnptr_clclonebattlescene_window_up_00843D10(uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t set_field_0x308_008443C0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t sub_008455B0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t sub_00845A60(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t frame_timer_update_00845D00(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t sub_008463D0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_00846450(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0);
uint32_t alias_of_operator_new_00847A70(uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t set_field_0x90_008483A0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t uses_crt_00849420(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t worker_thread_teardown(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t uses_crt_008495F0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t sub_00849660(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t alias_00849AB0_00849A60(uint32_t self);
uint32_t helper_clItemCharaKanban_0084AF40(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t addr_taken_0084BC99(uint32_t a0);
uint32_t qpc_now(uint32_t in_esi, uint32_t a1);
uint32_t sub_0084C2F0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t alias_of___ArrayUnwind_0084C3A0(uint32_t in_esi, uint32_t in_edi);
uint32_t crt_tail_thunk_0084D1A0(uint32_t in_eax);
uint32_t crt_helper_0084F450(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t sub_008533E0(uint32_t in_ebx, uint32_t in_esi, uint32_t a3, uint32_t a0);
uint32_t alias_of___security_check_cookie_00854050(uint32_t in_esi, uint32_t a1);
uint32_t uses_crt_00854810(uint32_t self, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2);
uint32_t addr_taken_00854AA0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t alias_of_screen_label_append_00854E70(uint32_t in_esi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t uses_crt_00856EE0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t addr_taken_00857000(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t helper_clEventGrd_00857570(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t clEventGrd__vector_grow_008579E0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t sub_00857FA0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t sub_00858580(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a6, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t alias_of___ArrayUnwind_00859200(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t alias_0085A6B0_0085A660(uint32_t in_eax);
uint32_t alias_of___ArrayUnwind_0085BC20(uint32_t in_eax);
uint32_t sub_0085CC20(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a8, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t fnptr_msg_kp_water_0085e550_0085D5D0(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t alias_00862180_00860AB0(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t alias_0085D960_00860C00(uint32_t in_eax);
uint32_t crt_helper_00862180(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t sub_00865C90(uint32_t self, uint32_t in_esi, uint32_t a2);
uint32_t addr_taken_0086613E(uint32_t a0);
uint32_t addr_taken_00866247(uint32_t a0);
uint32_t addr_taken_00866331(uint32_t a0);
uint32_t addr_taken_00866435(uint32_t a0);
uint32_t addr_taken_00866535(uint32_t a0);
uint32_t std_move_16_00866A50(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t sub_00866E40(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t create_game_window_00867430(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t std_list_insert_node_00867A60(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t sub_00867B30(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t crt_helper_00867D60(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t std_list_erase_node_00868020(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t std_shared_ptr_assign_00868460(uint32_t self, uint32_t in_esi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t std_list_insert_node_00868940(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t addr_taken_008689C6(uint32_t in_ebx, uint32_t a0);
uint32_t shared_file_resource_init_00868B30(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t addr_taken_008698AE(uint32_t a0);
uint32_t std_vector_fill_ctor_00869910(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t sub_00869D10(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi);
uint32_t sub_0086A4A0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t sub_0086AAF0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t crt_helper_0086B040(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t crt_helper_0086B120(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);
uint32_t crt_helper_0086B340(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);
uint32_t mid_entry_of_0086C000_0086C6C4(uint32_t in_esi);
uint32_t mid_entry_of_0086C000_0086C77F(uint32_t in_esi);
uint32_t mid_entry_of_0086C77F_0086C785(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t mid_entry_of_0086C000_0086C792(uint32_t in_ebx, uint32_t in_edi, uint32_t a1);
uint32_t mid_entry_of_0086C000_0086C7B2(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t uses_crt_0086D020(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t mid_entry_of_0086D1A0_0086D270(uint32_t in_ebx, uint32_t in_esi, uint32_t a0);
uint32_t sub_0086D590(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t sub_0086DA30(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t sub_0086DDF0(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);
uint32_t crt_helper_0086E070(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t sub_0086EBB0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t monitor_rect_query_0086F490(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a7);
uint32_t crt_string_tidy_0086F710(uint32_t in_esi, uint32_t in_edi);
uint32_t uses_crt_0086F740(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t uses_crt_0086F7F0(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t uses_crt_0086F8A0(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t uses_crt_0086F950(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t uses_crt_0086FA00(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t wide_string_span_replace(uint32_t in_eax, uint32_t in_esi, uint32_t a0);
uint32_t shell_execute_00870D50(uint32_t a0);
uint32_t uses_crt_00872370(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t helper_clFileSaveSystem_00872690(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t mem_move_008727F0(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t std_vector_reserve_00872850(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t uses_crt_008728A0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t format_vsnprintf_00873320(uint32_t self, uint32_t in_esi, uint32_t a3, uint32_t a0);
uint32_t format_vsnwprintf_008733A0(uint32_t self, uint32_t in_esi, uint32_t a3, uint32_t a0);
uint32_t __break(...);
uint32_t crt_ptr_array_free_00873650(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t uses_crt_008737E0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t uses_crt_00873900(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t uses_crt_00873970(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t uses_crt_00873A20(uint32_t self, uint32_t in_ebx, uint32_t a2, uint32_t a0);
uint32_t sub_00874ED0(uint32_t in_esi, uint32_t a1, uint32_t a0);
uint32_t crt_helper_00875EB0(uint32_t in_esi, uint32_t a1, uint32_t a0);
uint32_t crt_helper_0087FAE0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t sub_00882160(uint32_t self, uint32_t d0, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7);
uint32_t sub_00882E10(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t sub_008831F0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t crt_object_delete_00883FC0(uint32_t in_esi, uint32_t in_edi);
uint32_t sub_00884030(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t std_shared_ptr_assign_00884330(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t fnptr_sprite_anime_drawer_release_00885730(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t tail_008869C0_00886720();
uint32_t new_8byte_block(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);
uint32_t alias_of___ArrayUnwind_00886980(uint32_t in_esi, uint32_t in_edi);
uint32_t refcount_release_small(uint32_t self, uint32_t in_esi, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7);
uint32_t alias_of___ArrayUnwind_00886A10(uint32_t in_esi, uint32_t in_edi);
uint32_t crt_helper_00886A50(uint32_t in_esi);
uint32_t alias_of___ArrayUnwind_00886A70(uint32_t in_esi, uint32_t in_edi);
uint32_t alias_of___ArrayUnwind_00886AB0(uint32_t in_esi, uint32_t in_edi);
uint32_t set_field_0x4_00886AF0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t crt_nested_free_00886B40(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t sub_00886B90(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_00886CD0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t fnptr_sprite_anime_drawer_release_00886D50(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t std_shared_ptr_assign_00887110(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);
uint32_t alias_of_operator_new_008878A0(uint32_t in_eax, uint32_t in_esi);
uint32_t msg_fx_4_0_00887980(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t crt_helper_00887CB0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a6);
uint32_t crt_helper_008881C0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t object_member_release_00888280(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t crt_helper_00888320(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t crt_free_ptr_008887B0(uint32_t in_esi);
uint32_t sub_0088BB90(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t empty_stub_0088BE2F(...);
uint32_t tail_shared_ptr_decref_0088CCE0();
uint32_t refcount_release_pair_0088D2B0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t delete_object_0088D310(uint32_t in_eax);
uint32_t stl_list_node_splice(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a6, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a11, uint32_t a7);
uint32_t sub_0088DC30(uint32_t in_eax, uint32_t self, uint32_t in_esi);
uint32_t std_array_shared_realloc_0088ECC0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t std_shared_ptr_release_0088F040(uint32_t in_esi);
uint32_t empty_stub_0089004C(...);
uint32_t sub_00891160(uint32_t self, uint32_t in_esi, uint32_t a2);
uint32_t addr_taken_0089129F(uint32_t a0);
uint32_t std_vector_reserve_00891390(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_00891B30(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t sub_008922C0(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t addr_taken_008924C0(uint32_t self, uint32_t in_esi);
uint32_t table_dispatch_00892510(uint32_t self, uint32_t in_esi);
uint32_t table_dispatch_00892560(uint32_t self, uint32_t in_esi);
uint32_t addr_taken_008925A0(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t table_dispatch_00892610(uint32_t self, uint32_t in_esi);
uint32_t table_dispatch_00892650(uint32_t self, uint32_t in_esi, uint32_t a0);
uint32_t addr_taken_00892680(uint32_t self, uint32_t in_esi);
uint32_t table_dispatch_00892710(uint32_t self, uint32_t in_esi);
uint32_t addr_taken_00892760(uint32_t self, uint32_t in_esi);
uint32_t addr_taken_008927B0(uint32_t self, uint32_t in_esi);
uint32_t table_dispatch_00892800(uint32_t self, uint32_t in_esi);
uint32_t table_dispatch_00892850(uint32_t self, uint32_t in_esi, uint32_t a0);
uint32_t table_dispatch_00892880(uint32_t self, uint32_t in_esi);
uint32_t table_dispatch_008928B0(uint32_t self, uint32_t in_esi);
uint32_t table_dispatch_00892A10(uint32_t self, uint32_t in_esi);
uint32_t table_dispatch_00892A60(uint32_t self, uint32_t in_esi);
uint32_t table_dispatch_00892A90(uint32_t self, uint32_t in_esi, uint32_t a0);
uint32_t table_dispatch_00892AC0(uint32_t self, uint32_t in_esi);
uint32_t table_dispatch_00892B10(uint32_t self, uint32_t in_esi, uint32_t a0);
uint32_t addr_taken_00892B40(uint32_t self, uint32_t in_esi);
uint32_t table_dispatch_00892B80(uint32_t self, uint32_t in_esi, uint32_t a0);
uint32_t table_dispatch_00892BB0(uint32_t self, uint32_t in_esi);
uint32_t addr_taken_00892BE0(uint32_t self, uint32_t in_esi, uint32_t a0);
uint32_t std_string_helper_00893DB0(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t sub_00894040(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t int_to_std_string_00894FB0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t uint_to_std_string_00895030(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t msg_16g_008950A0(uint32_t in_ebx, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t msg_true_008951D0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t cli_string_split_join(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t msg_null_008956B0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t json_string_builder(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t get_field_0x70_00896680(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t mid_entry_of_008968A0_00896D26(uint32_t in_eax, uint32_t in_ebx, uint32_t in_edi, uint32_t a1);
uint32_t mid_entry_of_008968A0_00896D65(uint32_t in_esi, uint32_t a0);
uint32_t mid_entry_of_008968A0_00896E8A(uint32_t in_ebx, uint32_t a1);
uint32_t mid_entry_of_00897B21_00897B43(uint32_t in_ebx, uint32_t in_edi, uint32_t a0);
uint32_t tail_008979FB_00897B6C(uint32_t in_eax, uint32_t in_ebx);
uint32_t tail_008979FB_00897B73(uint32_t in_eax);
uint32_t addr_taken_00898B11(uint32_t in_ebx, uint32_t a0);
uint32_t uses_crt_0089A060(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t uses_crt_0089A130(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t mem_move_0089A2A0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a7, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a11);
uint32_t std_vector_reserve_0089A330(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t uses_crt_0089A390(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t empty_stub_0089AAFB(...);
uint32_t addr_taken_0089FBD0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t addr_taken_0089FC00(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t addr_taken_0089FC30(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t addr_taken_0089FC60(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t addr_taken_0089FD50(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t addr_taken_0089FD80(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_008A3CB0(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t sub_008A3D30(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t empty_stub_008A3ECE(...);
uint32_t addr_taken_008A5240(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t alias_of_std_wstring_dtor_008A6A50(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t sub_008A6AA0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t addr_taken_008A6D4C(uint32_t a0);
uint32_t throw_bad_alloc(uint32_t a0);
uint32_t hash_table_alloc_node(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t addr_taken_008A70C4(uint32_t a0);
uint32_t throw_bad_alloc_b(uint32_t d0, uint32_t a1);
uint32_t model_handle_copy(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t sub_008A9280(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t addr_taken_008A957D(uint32_t a0);
uint32_t string_bounds_error(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t sub_008A9880(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a7, uint32_t a0, uint32_t a1, uint32_t a5, uint32_t a6);
uint32_t sub_008A9A60(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a7, uint32_t a0, uint32_t a1, uint32_t a5, uint32_t a6);
uint32_t alias_008ABDE6_008ABE03(uint32_t in_eax, uint32_t d0, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t msg_com3_008AC1B0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t coin_record_array_reset_008AC390(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t alias_008AF960_008ACA30(uint32_t in_eax);
uint32_t msg_namco_ltd_008ACC40(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t jvs_node_field_format_008AD580(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t set_field_0x98_008AFDF0(uint32_t in_esi);
uint32_t uses_crt_008B0CC0(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t uses_crt_008B0DD0(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t uses_crt_008B1480(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t uses_crt_008B15C0(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t uses_crt_008B16B0(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t alias_008F1ACC_008B1A50(uint32_t a0, uint32_t a1);
uint32_t tail_008C6908_008B2B74();
uint32_t system_error_category_get_008B2E96();
uint32_t table_AAA538_cleanup_008B2F48(uint32_t in_esi);
uint32_t std_mutex_008B2FB0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t table_AAA538_entry_delete_008B2FCA(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t alias_of_thunk_setlocale_008C6B52_008B315D(uint32_t self, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a5, uint32_t a3, uint32_t a4, uint32_t a8, uint32_t a6, uint32_t a7, uint32_t a11, uint32_t a9);
uint32_t std_locinfo_ctor_008B3178(uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t crt_getctype_008B3361(uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t crt_helper_008B34F2(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t crt_fclose_return_zero_008B355F();
uint32_t tail_008B34F2_008B359A(uint32_t self, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2);
uint32_t tail_008C6F54_008B35A5();
uint32_t crt_getcoll_008B3631(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t crt_createlocforcp_008B3647(uint32_t self, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t crt_getlocaleforcp_008B3689(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t get_field_0x8_008B3724(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t crt_mbrtowc_008B3777(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a7, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a4);
uint32_t crt_atexit_008B5C99(uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t crt_thunk_fun_008b5cec_008B5CCB();
uint32_t _Inside(uint32_t self, uint32_t in_edi, uint32_t a0);
uint32_t msg_sun_sunday_mon_monday_tue__008B6F05(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1);
uint32_t msg_jan_january_feb_february_m_008B6F37(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1);
uint32_t std_init_008B78B3(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t fnptr_single_call_bad_alloc_vtable_008B7BC0(uint32_t a0);
uint32_t std_getcat_008B8853(uint32_t in_edi, uint32_t a0);
uint32_t std_getcat_008B8A8E(uint32_t in_edi, uint32_t a0);
uint32_t _Grow(uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t tail_008BB7A0_008BB7CE(uint32_t in_edi, uint32_t a0);
uint32_t tail_tail_008bb7a0_008bb7ce_008BB824();
uint32_t tail_008BBD20_008BBD4E(uint32_t in_edi, uint32_t a0);
uint32_t tail_tail_008bbd20_008bbd4e_008BBDA4();
uint32_t table_dispatch_008C31F8(uint32_t in_eax, uint32_t self);
uint32_t table_dispatch_008C31FC(uint32_t in_eax, uint32_t self);
uint32_t table_dispatch_008C3200(uint32_t self, uint32_t in_edi, uint32_t a0);
uint32_t std_put_008C327B(uint32_t self, uint32_t in_edi, uint32_t a6, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t std_rep_008C32AD(uint32_t self, uint32_t in_edi, uint32_t a6, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t msg_xv_008C32D8(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t addr_taken_008C3407(uint32_t a0);
uint32_t std_init_008C3634(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t addr_taken_008C3699(uint32_t in_ebx, uint32_t a0);
uint32_t msg_bad_cast_008C36AB(uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t msg_bad_cast_008C3748(uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t msg_bad_cast_008C37E5(uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t msg_bad_cast_008C3882(uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t std_getcat_008C3AAB(uint32_t in_edi, uint32_t a0, uint32_t a2, uint32_t a1);
uint32_t std_getfmt_008C3B2D(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a5, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a9, uint32_t a6, uint32_t a7);
uint32_t std_getint_008C3C2D(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a6, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a5);
uint32_t msg_bad_cast_008C3D9D(uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a3);
uint32_t msg_bad_cast_008C3E3A(uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a3);
uint32_t msg_bad_cast_008C3ED7(uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t mid_entry_of_008C4545_008C459A(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t mid_entry_of_008C4545_008C45D1(uint32_t in_eax, uint32_t in_esi, uint32_t a0);
uint32_t mid_entry_of_008C4545_008C4620(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t mid_entry_of_008C4545_008C4634(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t mid_entry_of_008C4545_008C4636(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a4);
uint32_t tail_008C4636_008C4664(uint32_t in_edi, uint32_t a0);
uint32_t tail_tail_008c4636_008c4664_008C46BA();
uint32_t mid_entry_of_008C4545_008C47AC(uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t table_dispatch_008C4951(uint32_t self, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t table_dispatch_008C496D(uint32_t self, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t table_dispatch_008C4989(uint32_t self, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t msg_bad_cast_008C4A5C(uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t mid_entry_of_008C4F2F_008C51FB(uint32_t in_edi, uint32_t a1);
uint32_t tail_008C5736_008C524A(uint32_t a0);
uint32_t mid_entry_of_008C4F2F_008C5736(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t mid_entry_of_008C4F2F_008C5738(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t mid_entry_of_008C4F2F_008C5777(uint32_t in_esi, uint32_t a0);
uint32_t mid_entry_of_008C4F2F_008C57AA(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t std_putmfld_008C5863(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t crt_stollx_008C614F(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a6, uint32_t a0, uint32_t a1, uint32_t arg_11, uint32_t a2, uint32_t a3);
uint32_t tail_helper_num_get_008b5cf6_008C6416(uint32_t in_edi, uint32_t a1);
uint32_t crt_strcoll_008C6421(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a7, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t crt_getcoll_008C64B5(uint32_t in_esi, uint32_t in_edi);
uint32_t crt_getdateorder_008C64CB(uint32_t self, uint32_t in_edi, uint32_t a2);
uint32_t crt_wcscoll_008C651A(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a7, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t mid_entry_of_008C651A_008C656E(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);
uint32_t crt_wcsxfrm_008C65C3(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a7, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t crt_strxfrm_008C6683(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a7, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t com_error_message_008C6730(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t com_issue_error_008C6850(uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t __security_check_cookie(uint32_t self);
inline constexpr auto &thunk_exception_ctor_008C68B0 = imp__0exception_std_QAE_ABV01_Z_14a9; // 0x008C68B0 tail alias
uint32_t addr_taken_008C68B6(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
inline constexpr auto &thunk_what_008C6902 = imp_what_exception_std_UBEPBDXZ_2214; // 0x008C6902 tail alias
inline constexpr auto &thunk_exception_dtor_008C6908 = imp__1exception_std_UAE_XZ_975c; // 0x008C6908 tail alias
inline constexpr auto &free_thunk = imp__0exception_std_QAE_ABQBD_Z_5767; // 0x008C690E tail alias
inline constexpr auto &thunk_memmove_008C6914 = memmove; // 0x008C6914 tail alias
inline constexpr auto &ret_stub = _purecall; // 0x008C691A tail alias
uint32_t __ArrayConstruct(uint32_t self, uint32_t in_esi, uint32_t a0, uint32_t a2, uint32_t a1, uint32_t a4, uint32_t a3, uint32_t a6, uint32_t a5, uint32_t a8, uint32_t a7, uint32_t a10, uint32_t a9, uint32_t a13, uint32_t a11, uint32_t a12);
uint32_t addr_taken_008C696D(uint32_t a0);
uint32_t __ArrayUnwind_core(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t addr_taken_008C69A8(uint32_t a0);
uint32_t table_dispatch_008C69D1(uint32_t a0);
uint32_t alias_of___SEH_epilog4_008C69D4(uint32_t a0);
uint32_t __ArrayUnwind(uint32_t self, uint32_t in_esi, uint32_t a0, uint32_t a2, uint32_t a1, uint32_t a4, uint32_t a3, uint32_t a7, uint32_t a5, uint32_t a6, uint32_t a10, uint32_t a8, uint32_t a9);
uint32_t addr_taken_008C6A2E(uint32_t a0);
inline constexpr auto &thunk_sprintf_s_008C6A46 = sprintf_s; // 0x008C6A46 tail alias
uint32_t _onexit(uint32_t in_esi, uint32_t a0, uint32_t a2, uint32_t a1);
uint32_t addr_taken_008C6AE4();
uint32_t atexit(uint32_t self, uint32_t in_edi, uint32_t a2, uint32_t a0);
inline constexpr auto &thunk_memcpy_s_008C6B04 = memcpy_s; // 0x008C6B04 tail alias
inline constexpr auto &thunk_bad_cast_ctor_008C6B0A = imp__0bad_cast_std_QAE_ABV01_Z_15fc; // 0x008C6B0A tail alias
inline constexpr auto &thunk_bad_cast_dtor_008C6B10 = imp__1bad_cast_std_UAE_XZ_0965; // 0x008C6B10 tail alias
inline constexpr auto &thunk_bad_cast_ctor_008C6B16 = imp__0bad_cast_std_QAE_PBD_Z_7070; // 0x008C6B16 tail alias
inline constexpr auto &thunk_free_008C6B1C = free; // 0x008C6B1C tail alias
inline constexpr auto &thunk_fclose_008C6B22 = fclose; // 0x008C6B22 tail alias
inline constexpr auto &thunk_iob_func_008C6B28 = __iob_func; // 0x008C6B28 tail alias
inline constexpr auto &thunk_memchr_008C6B2E = memchr; // 0x008C6B2E tail alias
inline constexpr auto &thunk_localeconv_008C6B34 = localeconv; // 0x008C6B34 tail alias
inline constexpr auto &thunk_strcspn_008C6B3A = strcspn; // 0x008C6B3A tail alias
inline constexpr auto &thunk_memmove_s_008C6B40 = memmove_s; // 0x008C6B40 tail alias
inline constexpr auto &thunk_strtod_008C6B46 = strtod; // 0x008C6B46 tail alias
inline constexpr auto &thunk_fseek_008C6B4C = fseek; // 0x008C6B4C tail alias
inline constexpr auto &thunk_setlocale_008C6B52 = setlocale; // 0x008C6B52 tail alias
inline constexpr auto &errno_thunk = _errno; // 0x008C6B58 tail alias
inline constexpr auto &thunk_mb_cur_max_func_008C6B5E = ___mb_cur_max_func; // 0x008C6B5E tail alias
uint32_t __security_init_cookie_helper();
uint32_t crt_tmaincrtstartup_008C6BAF(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t mid_entry_of_008C6BAF_008C6BF1(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t mid_entry_of_008C6BAF_008C6CC1(uint32_t in_eax, uint32_t in_ebx, uint32_t a0);
uint32_t addr_taken_008C6D30(uint32_t a0);
uint32_t uses_crt_008C6D44(uint32_t a0);
uint32_t alias_of_alias_of___SEH_epilog4_008C6D7A_008C6D60(uint32_t in_ebx, uint32_t a1);
uint32_t alias_of___SEH_epilog4_008C6D7A(uint32_t self);
uint32_t uses_crt_008C6D80();
uint32_t crt_entry_008C6E3A();
inline constexpr auto &throw_exception_thunk = _CxxThrowException; // 0x008C6E44 tail alias
inline constexpr auto &thunk_strlen_008C6E4A = strlen; // 0x008C6E4A tail alias
inline constexpr auto &thunk_memcpy_008C6E50 = memcpy; // 0x008C6E50 tail alias
// alias dropped during assembly: __CxxFrameHandler3_thunk is also declared as a function
uint32_t __SEH_prolog_var(uint32_t in_eax, uint32_t a2, uint32_t a0);
uint32_t crt_eh_prolog3_catch_008C6E8F(uint32_t in_eax, uint32_t a2, uint32_t a0);
uint32_t __EH_prolog3_GS(uint32_t in_eax, uint32_t a2, uint32_t a0);
uint32_t __security_failure_stub(uint32_t self, uint32_t a0);
uint32_t __security_check_cookie_report(uint32_t a0);
inline constexpr auto &thunk_strerror_008C6F1E = strerror; // 0x008C6F1E tail alias
inline constexpr auto &thunk_crtlcmapstringa_008C6F24 = __crtLCMapStringA; // 0x008C6F24 tail alias
inline constexpr auto &thunk_pctype_func_008C6F2A = __pctype_func; // 0x008C6F2A tail alias
inline constexpr auto &thunk_isupper_008C6F30 = isupper; // 0x008C6F30 tail alias
inline constexpr auto &thunk_lc_codepage_func_008C6F36 = ___lc_codepage_func; // 0x008C6F36 tail alias
inline constexpr auto &thunk_lc_handle_func_008C6F3C = ___lc_handle_func; // 0x008C6F3C tail alias
inline constexpr auto &thunk_calloc_crt_008C6F42 = _calloc_crt; // 0x008C6F42 tail alias
inline constexpr auto &thunk_islower_008C6F48 = islower; // 0x008C6F48 tail alias
inline constexpr auto &thunk_fsopen_008C6F4E = _fsopen; // 0x008C6F4E tail alias
inline constexpr auto &thunk_uncaught_exception_008C6F54 = __uncaught_exception; // 0x008C6F54 tail alias
inline constexpr auto &thunk_mb_cur_max_l_func_008C6F5A = ___mb_cur_max_l_func; // 0x008C6F5A tail alias
inline constexpr auto &thunk_create_locale_008C6F60 = _create_locale; // 0x008C6F60 tail alias
inline constexpr auto &thunk_ui64toa_s_008C6F66 = _ui64toa_s; // 0x008C6F66 tail alias
inline constexpr auto &thunk_free_locale_008C6F6C = _free_locale; // 0x008C6F6C tail alias
inline constexpr auto &thunk_malloc_crt_008C6F72 = _malloc_crt; // 0x008C6F72 tail alias
inline constexpr auto &thunk_crtlcmapstringw_008C6F78 = __crtLCMapStringW; // 0x008C6F78 tail alias
// alias dropped during assembly: sub_008C6F7E is also declared in runtime/externals.h
inline constexpr auto &thunk_isspace_008C6F90 = isspace; // 0x008C6F90 tail alias
inline constexpr auto &thunk_rand_s_008C6F96 = rand_s; // 0x008C6F96 tail alias
inline constexpr auto &thunk_exception_ctor_008C6F9C = imp__0exception_std_QAE_ABQBDH_Z_96a8; // 0x008C6F9C tail alias
inline constexpr auto &thunk_realloc_crt_008C6FA2 = _realloc_crt; // 0x008C6FA2 tail alias
inline constexpr auto &thunk_ldexp_008C6FA8 = ldexp; // 0x008C6FA8 tail alias
inline constexpr auto &thunk_strcmp_008C6FAE = strcmp; // 0x008C6FAE tail alias
inline constexpr auto &thunk_abort_008C6FB4 = abort; // 0x008C6FB4 tail alias
inline constexpr auto &thunk_tolower_008C6FBA = tolower; // 0x008C6FBA tail alias
inline constexpr auto &thunk_gettnames_008C6FC0 = _Gettnames; // 0x008C6FC0 tail alias
inline constexpr auto &thunk_wcslen_008C6FC6 = wcslen; // 0x008C6FC6 tail alias
inline constexpr auto &thunk_getdays_008C6FCC = _Getdays; // 0x008C6FCC tail alias
inline constexpr auto &thunk_getmonths_008C6FD2 = _Getmonths; // 0x008C6FD2 tail alias
inline constexpr auto &thunk_strftime_008C6FD8 = _Strftime; // 0x008C6FD8 tail alias
uint32_t crt_aulldiv_008C6FE0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t crt_allmul_008C7050(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
inline constexpr auto &thunk_crtcomparestringa_008C7084 = __crtCompareStringA; // 0x008C7084 tail alias
inline constexpr auto &thunk_memcmp_008C708A = memcmp; // 0x008C708A tail alias
inline constexpr auto &thunk_lc_collate_cp_func_008C7090 = ___lc_collate_cp_func; // 0x008C7090 tail alias
inline constexpr auto &thunk_crtcomparestringw_008C7096 = __crtCompareStringW; // 0x008C7096 tail alias
uint32_t crt_alloca_probe_008C70A0(uint32_t in_eax, uint32_t self, uint32_t a0);
inline constexpr auto &thunk_open_008C70CC = _open; // 0x008C70CC tail alias
inline constexpr auto &thunk_write_008C70D2 = _write; // 0x008C70D2 tail alias
inline constexpr auto &thunk_close_008C70D8 = _close; // 0x008C70D8 tail alias
uint32_t __alloca_probe(uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t __except_handler3(uint32_t in_eax, uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a6);
uint32_t __SEH_prolog4(uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t __SEH_epilog4(uint32_t a0);
inline constexpr auto &thunk_terminate_008C72AA = imp_terminate_YAXXZ_e577; // 0x008C72AA tail alias
inline constexpr auto &thunk_unlock_008C72B0 = _unlock; // 0x008C72B0 tail alias
inline constexpr auto &thunk_dllonexit_008C72B6 = __dllonexit; // 0x008C72B6 tail alias
inline constexpr auto &thunk_lock_008C72BC = _lock; // 0x008C72BC tail alias
uint32_t alias_of_thunk_terminate_008C72AA_008C72C2(uint32_t in_edi, uint32_t a2, uint32_t a0);
inline constexpr auto &thunk_amsg_exit_008C7312 = _amsg_exit; // 0x008C7312 tail alias
uint32_t crt_initterm_table_008C7318(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t fnptr_security_init_cookie_helper_008C733E(uint32_t in_esi, uint32_t in_edi);
inline constexpr auto &thunk_xcptfilter_008C7364 = _XcptFilter; // 0x008C7364 tail alias
uint32_t crt_validateimagebase_008C7370(uint32_t in_edi, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t crt_findpesection_008C73B0(uint32_t in_edi, uint32_t a0, uint32_t a1);
uint32_t crt_isnonwritableincurrentimage_008C7400(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t addr_taken_008C748B(uint32_t a0);
uint32_t table_dispatch_008C749E(uint32_t a0);
uint32_t mid_entry_of_008C7400_008C74A1(uint32_t a0);
inline constexpr auto &thunk_initterm_008C74BC = _initterm; // 0x008C74BC tail alias
inline constexpr auto &thunk_initterm_e_008C74C2 = _initterm_e; // 0x008C74C2 tail alias
uint32_t crt_controlfp_s_init_008C74C8(uint32_t in_esi, uint32_t in_edi);
uint32_t icf_table_dispatch_00625EE0_008C74F0();
uint32_t crt_security_init_cookie_008C74F3(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
inline constexpr auto &thunk_except_handler4_common_008C758E = _except_handler4_common; // 0x008C758E tail alias
inline constexpr auto &thunk_crt_debugger_hook_008C7594 = _crt_debugger_hook; // 0x008C7594 tail alias
inline constexpr auto &thunk_type_info_dtor_internal_meth_008C759A = imp_type_info_dtor_internal_method_type_info_QAEXXZ_4d90; // 0x008C759A tail alias
inline constexpr auto &thunk_invoke_watson_008C75A0 = _invoke_watson; // 0x008C75A0 tail alias
inline constexpr auto &thunk_controlfp_s_008C75A6 = _controlfp_s; // 0x008C75A6 tail alias
uint32_t crt_helper_008C7C10(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t crt_helper_008C7D60(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t crt_helper_008C7F70(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t mid_entry_of_008C7F70_008C8139(...);
uint32_t table_dispatch_008CC310(uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t crt_helper_008CDCF0(uint32_t in_eax, uint32_t self, uint32_t d0);
uint32_t table_dispatch_008D1D90(uint32_t in_esi, uint32_t a0);
uint32_t empty_stub_008D5C8B(...);
uint32_t crt_helper_008D6660();
uint32_t table_dispatch_008DAD20(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t table_dispatch_008DADC0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t table_dispatch_008DAE40(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t alias_008CDCF0_008DDE10(uint32_t self);
uint32_t empty_stub_008DE588(...);
uint32_t tail_008DED80_008E6DB0(uint32_t in_eax, uint32_t self);
uint32_t tail_008DEE60_008E6DC0(uint32_t self);
uint32_t tail_008D6660_008E7920();
uint32_t table_dispatch_008EA5F0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t table_dispatch_008EBCC0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t get_field_0x4_008EF3C0(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t empty_stub_008EFFAC(...);
uint32_t empty_stub_008F008D(...);
uint32_t __ftol2(uint32_t self, uint32_t a0, uint32_t a1);
uint32_t __ftol2_sse_path();
uint32_t __ftol2_x87_path();
uint32_t crt_allshl_008F1B90(uint32_t in_eax, uint32_t self, uint32_t d0);
uint32_t crt_allrem_008F1C20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t tail_008B2F99_008F1CF0(uint32_t a0);
uint32_t eh_handler_008F1CF8(uint32_t a1);
uint32_t tail_008B2F99_008F1D2C(uint32_t a0);
uint32_t eh_handler_008F1D34(uint32_t a1);
uint32_t tail_008B2F99_008F1D4F(uint32_t a0);
uint32_t eh_handler_008F1D57(uint32_t a1);
uint32_t tail_facet_vtable_init_0042a0c0_008F1D7C(uint32_t a0);
uint32_t eh_handler_008F1D84(uint32_t a1);
uint32_t tail_00429A60_008F1D9F(uint32_t a0);
uint32_t tail_008B2F99_008F1DA7(uint32_t a0);
uint32_t eh_handler_008F1DAF(uint32_t a1);
uint32_t tail_std_string_dtor_008F1DCA(uint32_t a0);
uint32_t tail_std_string_dtor_008F1DD2(uint32_t a0);
uint32_t eh_handler_008F1DDA(uint32_t a1);
uint32_t tail_helper_num_get_0042a0d0_008F1DFF(uint32_t a0);
uint32_t tail_std_string_dtor_008F1E07(uint32_t a0);
uint32_t tail_std_string_dtor_008F1E0F(uint32_t a0);
uint32_t eh_handler_008F1E17(uint32_t a1);
uint32_t tail_std_string_dtor_008F1E3C(uint32_t a0);
uint32_t eh_handler_008F1E44(uint32_t a1);
uint32_t tail_helper_num_get_0042a0d0_008F1E69(uint32_t a0);
uint32_t tail_std_string_dtor_008F1E71(uint32_t a0);
uint32_t tail_std_string_dtor_008F1E79(uint32_t a0);
uint32_t eh_handler_008F1E81(uint32_t a1);
uint32_t tail_helper_num_get_0042a0d0_008F1EA6(uint32_t a0);
uint32_t tail_std_string_dtor_008F1EAE(uint32_t a0);
uint32_t tail_std_string_dtor_008F1EB6(uint32_t a0);
uint32_t tail_std_string_dtor_008F1EBE(uint32_t a0);
uint32_t tail_helper_num_get_0042a0d0_008F1EC6(uint32_t a0);
uint32_t eh_handler_008F1ECE(uint32_t a1);
uint32_t eh_handler_008F1EF3(uint32_t a1);
uint32_t eh_handler_008F1F0E(uint32_t a1);
uint32_t eh_handler_008F1F33(uint32_t a1);
uint32_t tail_facet_vtable_init_0042a0c0_008F1F71(uint32_t a0);
uint32_t eh_handler_008F1F79(uint32_t a1);
uint32_t eh_handler_008F1F94(uint32_t a1);
uint32_t eh_handler_008F1FAF(uint32_t a1);
uint32_t tail_facet_vtable_init_008b6011_008F1FCA(uint32_t a0);
uint32_t eh_handler_008F1FD2(uint32_t a1);
uint32_t eh_handler_008F2010(uint32_t a1);
uint32_t tail_helper_num_get_0042a0d0_008F202B(uint32_t a0);
uint32_t eh_handler_008F2033(uint32_t a1);
uint32_t tail_helper_num_get_0042a0d0_008F204E(uint32_t a0);
uint32_t tail_std_string_dtor_008F2056(uint32_t a0);
uint32_t eh_handler_008F205E(uint32_t a1);
uint32_t tail_helper_num_get_0042a0d0_008F2083(uint32_t a0);
uint32_t tail_std_string_dtor_008F208E(uint32_t a0);
uint32_t tail_std_string_dtor_008F2096(uint32_t a0);
uint32_t eh_handler_008F209E(uint32_t a1);
uint32_t tail_std_string_dtor_008F20C6(uint32_t a0);
uint32_t eh_handler_008F20CE(uint32_t a1);
uint32_t tail_helper_num_get_0042a0d0_008F20F3(uint32_t a0);
uint32_t tail_std_string_dtor_008F20FB(uint32_t a0);
uint32_t tail_std_string_dtor_008F2103(uint32_t a0);
uint32_t eh_handler_008F210B(uint32_t a1);
uint32_t tail_helper_num_get_0042a0d0_008F2130(uint32_t a0);
uint32_t tail_std_string_dtor_008F2138(uint32_t a0);
uint32_t tail_std_string_dtor_008F2140(uint32_t a0);
uint32_t eh_handler_008F2148(uint32_t a1);
uint32_t tail_std_string_dtor_008F2170(uint32_t a0);
uint32_t tail_std_string_dtor_008F2178(uint32_t a0);
uint32_t eh_handler_008F2180(uint32_t a1);
uint32_t tail_helper_num_get_0042a0d0_008F21A5(uint32_t a0);
uint32_t tail_std_wstring_dtor_008F21AD(uint32_t a0);
uint32_t tail_std_wstring_dtor_008F21B5(uint32_t a0);
uint32_t tail_std_wstring_dtor_008F21BD(uint32_t a0);
uint32_t tail_helper_num_get_0042a0d0_008F21C5(uint32_t a0);
uint32_t eh_handler_008F21CD(uint32_t a1);
uint32_t tail_helper_num_get_0042a0d0_008F21F2(uint32_t a0);
uint32_t eh_handler_008F21FA(uint32_t a1);
uint32_t tail_helper_num_get_0042a0d0_008F221F(uint32_t a0);
uint32_t eh_handler_008F2227(uint32_t a1);
uint32_t tail_helper_num_get_0042a0d0_008F224C(uint32_t a0);
uint32_t tail_008B798D_008F2254(uint32_t a0);
uint32_t tail_008B798D_008F225C(uint32_t a0);
uint32_t tail_008B798D_008F2264(uint32_t a0);
uint32_t tail_helper_num_get_0042a0d0_008F226C(uint32_t a0);
uint32_t eh_handler_008F2274(uint32_t a1);
uint32_t tail_helper_num_get_0042a0d0_008F2299(uint32_t a0);
uint32_t eh_handler_008F22A1(uint32_t a1);
uint32_t tail_helper_num_get_0042a0d0_008F22C6(uint32_t a0);
uint32_t eh_handler_008F22CE(uint32_t a1);
uint32_t tail_helper_num_get_0042a0d0_008F22F3(uint32_t a0);
uint32_t tail_std_wstring_dtor_008F22FB(uint32_t a0);
uint32_t tail_std_wstring_dtor_008F2303(uint32_t a0);
uint32_t tail_std_wstring_dtor_008F230B(uint32_t a0);
uint32_t eh_handler_008F2313(uint32_t a1);
uint32_t tail_helper_num_get_0042a0d0_008F2338(uint32_t a0);
uint32_t tail_helper_num_get_0042a0d0_008F2343(uint32_t a0);
uint32_t tail_std_wstring_dtor_008F234E(uint32_t a0);
uint32_t tail_std_wstring_dtor_008F2356(uint32_t a0);
uint32_t tail_helper_num_get_0042a0d0_008F235E(uint32_t a0);
uint32_t tail_std_string_dtor_008F2369(uint32_t a0);
uint32_t tail_std_string_dtor_008F2371(uint32_t a0);
uint32_t tail_std_wstring_dtor_008F23BD(uint32_t a0);
uint32_t tail_std_wstring_dtor_008F240C(uint32_t a0);
uint32_t tail_std_wstring_dtor_008F2417(uint32_t a0);
uint32_t eh_handler_008F241F(uint32_t a1);
uint32_t tail_std_wstring_dtor_008F2447(uint32_t a0);
uint32_t tail_helper_num_get_0042a0d0_008F244F(uint32_t a0);
uint32_t tail_helper_num_get_0042a0d0_008F245A(uint32_t a0);
uint32_t tail_std_string_dtor_008F2465(uint32_t a0);
uint32_t tail_std_wstring_dtor_008F246D(uint32_t a0);
uint32_t tail_std_wstring_dtor_008F2475(uint32_t a0);
uint32_t tail_std_wstring_dtor_008F247D(uint32_t a0);
uint32_t tail_std_wstring_dtor_008F2485(uint32_t a0);
uint32_t tail_std_wstring_dtor_008F248D(uint32_t a0);
uint32_t eh_handler_008F2495(uint32_t a1);
uint32_t tail_facet_vtable_init_0042a0c0_008F24C7(uint32_t a0);
uint32_t tail_facet_vtable_init_008b6011_008F24D9(uint32_t a0);
uint32_t tail_facet_vtable_init_008b6011_008F24EB(uint32_t a0);
uint32_t eh_handler_008F24FD(uint32_t a1);
uint32_t eh_handler_008F2531(uint32_t a1);
uint32_t tail_std_wstring_dtor_008F254C(uint32_t a0);
uint32_t tail_std_string_dtor_008F2554(uint32_t a0);
uint32_t eh_handler_008F255C(uint32_t a1);
uint32_t tail_std_wstring_dtor_008F2581(uint32_t a0);
uint32_t eh_handler_008F2589(uint32_t a1);
uint32_t tail_std_wstring_dtor_008F25AE(uint32_t a0);
uint32_t eh_handler_008F25B6(uint32_t a1);
uint32_t tail_std_wstring_dtor_008F25DB(uint32_t a0);
uint32_t eh_handler_008F25E3(uint32_t a1);
uint32_t tail_helper_num_get_0042a0d0_008F2608(uint32_t a0);
uint32_t tail_008B798D_008F2610(uint32_t a0);
uint32_t tail_008B798D_008F2618(uint32_t a0);
uint32_t tail_008B798D_008F2620(uint32_t a0);
uint32_t eh_handler_008F2628(uint32_t a1);
uint32_t tail_008B798D_008F264D(uint32_t a0);
uint32_t tail_helper_num_get_0042a0d0_008F2655(uint32_t a0);
uint32_t tail_helper_num_get_0042a0d0_008F2660(uint32_t a0);
uint32_t tail_std_string_dtor_008F266B(uint32_t a0);
uint32_t tail_008B798D_008F2673(uint32_t a0);
uint32_t tail_008B798D_008F267B(uint32_t a0);
uint32_t tail_008B798D_008F2683(uint32_t a0);
uint32_t tail_008B798D_008F268B(uint32_t a0);
uint32_t tail_008B798D_008F2693(uint32_t a0);
uint32_t eh_handler_008F269B(uint32_t a1);
uint32_t eh_handler_008F26DC(uint32_t a1);
uint32_t tail_008B798D_008F26F7(uint32_t a0);
uint32_t eh_handler_008F26FF(uint32_t a1);
uint32_t tail_008B798D_008F2724(uint32_t a0);
uint32_t eh_handler_008F272C(uint32_t a1);
uint32_t tail_helper_num_get_0042a0d0_008F2751(uint32_t a0);
uint32_t tail_helper_num_get_0042a0d0_008F275C(uint32_t a0);
uint32_t tail_008B798D_008F2767(uint32_t a0);
uint32_t tail_008B798D_008F276F(uint32_t a0);
uint32_t tail_helper_num_get_0042a0d0_008F2777(uint32_t a0);
uint32_t tail_std_string_dtor_008F2782(uint32_t a0);
uint32_t tail_std_string_dtor_008F278A(uint32_t a0);
uint32_t tail_008B798D_008F27D6(uint32_t a0);
uint32_t tail_008B798D_008F2825(uint32_t a0);
uint32_t tail_008B798D_008F2830(uint32_t a0);
uint32_t eh_handler_008F2838(uint32_t a1);
uint32_t tail_008B798D_008F2860(uint32_t a0);
uint32_t tail_std_string_dtor_008F2868(uint32_t a0);
uint32_t eh_handler_008F2870(uint32_t a1);
uint32_t tail_008B798D_008F2895(uint32_t a0);
uint32_t eh_handler_008F289D(uint32_t a1);
uint32_t eh_handler_008F28C2(uint32_t a1);
uint32_t eh_handler_008F28DD(uint32_t a1);
uint32_t tail_008B2F99_008F28F8(uint32_t a0);
uint32_t eh_handler_008F2900(uint32_t a1);
uint32_t tail_facet_vtable_init_008b6011_008F293E(uint32_t a0);
uint32_t eh_handler_008F2946(uint32_t a1);
uint32_t tail_std_string_dtor_008F2961(uint32_t a0);
uint32_t eh_handler_008F2969(uint32_t a1);
uint32_t eh_handler_008F29B1(uint32_t a1);
uint32_t tail_facet_vtable_init_008b6011_008F29E0(uint32_t a0);
uint32_t tail_facet_vtable_init_008b6011_008F29F2(uint32_t a0);
uint32_t eh_handler_008F2A04(uint32_t a1);
uint32_t eh_handler_008F2A38(uint32_t a1);
uint32_t tail_helper_num_get_0042a0d0_008F2A53(uint32_t a0);
uint32_t tail_helper_num_get_0042a0d0_008F2A5E(uint32_t a0);
uint32_t tail_std_string_dtor_008F2A69(uint32_t a0);
uint32_t tail_std_string_dtor_008F2A71(uint32_t a0);
uint32_t tail_helper_num_get_0042a0d0_008F2A79(uint32_t a0);
uint32_t tail_std_string_dtor_008F2A84(uint32_t a0);
uint32_t tail_std_string_dtor_008F2A8C(uint32_t a0);
uint32_t tail_std_string_dtor_008F2AD8(uint32_t a0);
uint32_t tail_std_string_dtor_008F2B27(uint32_t a0);
uint32_t tail_std_string_dtor_008F2B32(uint32_t a0);
uint32_t eh_handler_008F2B3A(uint32_t a1);
uint32_t tail_std_string_dtor_008F2B62(uint32_t a0);
uint32_t tail_helper_num_get_0042a0d0_008F2B6A(uint32_t a0);
uint32_t tail_helper_num_get_0042a0d0_008F2B75(uint32_t a0);
uint32_t tail_std_string_dtor_008F2B80(uint32_t a0);
uint32_t tail_std_string_dtor_008F2B88(uint32_t a0);
uint32_t tail_std_string_dtor_008F2B90(uint32_t a0);
uint32_t tail_std_string_dtor_008F2B98(uint32_t a0);
uint32_t tail_std_string_dtor_008F2BA0(uint32_t a0);
uint32_t tail_std_string_dtor_008F2BA8(uint32_t a0);
uint32_t eh_handler_008F2BB0(uint32_t a1);
uint32_t tail_std_string_dtor_008F2BD8(uint32_t a0);
uint32_t tail_std_string_dtor_008F2BE0(uint32_t a0);
uint32_t eh_handler_008F2BE8(uint32_t a1);
uint32_t tail_std_string_dtor_008F2C0D(uint32_t a0);
uint32_t eh_handler_008F2C15(uint32_t a1);
uint32_t tail_std_string_dtor_008F2C3A(uint32_t a0);
uint32_t eh_handler_008F2C42(uint32_t a1);
uint32_t tail_std_string_dtor_008F2C67(uint32_t a0);
uint32_t eh_handler_008F2C6F(uint32_t a1);
uint32_t eh_handler_008F2CA0(uint32_t a1);
uint32_t tail_0088D310_008F2CC0(uint32_t a0);
uint32_t eh_handler_008F2CCD(uint32_t a1);
uint32_t tail_00482D30_008F2CF0(uint32_t a0);
uint32_t tail_00482D30_008F2CFB(uint32_t a0);
uint32_t eh_handler_008F2D06(uint32_t a1);
uint32_t tail_indexbufferplatformdepende_008F2D30(uint32_t a0);
uint32_t eh_handler_008F2D38(uint32_t a1);
uint32_t tail_shaderplatformdependency_v_008F2D60(uint32_t a0);
uint32_t eh_handler_008F2D68(uint32_t a1);
uint32_t tail_vertexbufferplatformdepend_008F2D90(uint32_t a0);
uint32_t eh_handler_008F2D98(uint32_t a1);
uint32_t tail_008887B0_008F2DC0(uint32_t a0);
uint32_t eh_handler_008F2DCB(uint32_t a1);
uint32_t tail_008887B0_008F2DF0(uint32_t a0);
uint32_t eh_handler_008F2DFB(uint32_t a1);
uint32_t tail_0086F710_008F2E20(uint32_t a0);
uint32_t eh_handler_008F2E2B(uint32_t a1);
uint32_t tail_0042F9F0_008F2E50(uint32_t a0);
uint32_t eh_handler_008F2E58(uint32_t a1);
uint32_t eh_handler_008F2E80(uint32_t a1);
uint32_t tail_0042F9F0_008F2EA0(uint32_t a0);
uint32_t eh_handler_008F2EA8(uint32_t a1);
uint32_t tail_0042F9F0_008F2ED0(uint32_t a0);
uint32_t eh_handler_008F2ED8(uint32_t a1);
uint32_t eh_handler_008F2F16(uint32_t a1);
uint32_t eh_handler_008F2F4B(uint32_t a1);
uint32_t tail_clmodebase_vtable_init_008_008F2F70(uint32_t a0);
uint32_t eh_handler_008F2F78(uint32_t a1);
uint32_t tail_clmodebase_vtable_init_008_008F2FA0(uint32_t a0);
uint32_t eh_handler_008F2FA8(uint32_t a1);
uint32_t eh_handler_008F2FD0(uint32_t a1);
uint32_t tail_0047BDD0_008F2FF0(uint32_t a0);
uint32_t eh_handler_008F2FF8(uint32_t a1);
uint32_t eh_handler_008F3036(uint32_t a1);
uint32_t tail_clsequencebase_vtable_init_008F3060(uint32_t a0);
uint32_t eh_handler_008F3068(uint32_t a1);
uint32_t tail_clracestateinterface_vtabl_008F3090(uint32_t a0);
uint32_t eh_handler_008F3098(uint32_t a1);
uint32_t eh_handler_008F30C0(uint32_t a1);
uint32_t tail_clhudnamcameffectbase_vtab_008F30E0(uint32_t a0);
uint32_t eh_handler_008F30E8(uint32_t a1);
uint32_t eh_handler_008F3110(uint32_t a1);
uint32_t tail_clcarmanager_vtable_init_0_008F3130(uint32_t a0);
uint32_t eh_handler_008F3138(uint32_t a1);
uint32_t eh_handler_008F3160(uint32_t a1);
uint32_t eh_handler_008F31D5(uint32_t a1);
uint32_t tail_clbasedemoloader_vtable_in_008F31F0(uint32_t a0);
uint32_t eh_handler_008F31F8(uint32_t a1);
uint32_t eh_handler_008F3220(uint32_t a1);
uint32_t eh_handler_008F3240(uint32_t a1);
uint32_t tail_007CE190_008F3260(uint32_t a0);
uint32_t tail_005E7200_008F3268(uint32_t a0);
uint32_t tail_007CE190_008F3273(uint32_t a0);
uint32_t eh_handler_008F327B(uint32_t a1);
uint32_t eh_handler_008F32A0(uint32_t a1);
uint32_t eh_handler_008F32C0(uint32_t a1);
uint32_t eh_handler_008F32E0(uint32_t a1);
uint32_t tail_cleffectbase_vtable_init_0_008F3300(uint32_t a0);
uint32_t eh_handler_008F3308(uint32_t a1);
uint32_t tail_008B2F99_008F3330(uint32_t a0);
uint32_t tail_00429A40_008F3338(uint32_t a0);
uint32_t tail_00429A40_008F3343(uint32_t a0);
uint32_t tail_00429A40_008F334E(uint32_t a0);
uint32_t tail_00429A40_008F3359(uint32_t a0);
uint32_t eh_handler_008F3364(uint32_t a1);
uint32_t eh_handler_008F3380(uint32_t a1);
uint32_t tail_004BA600_008F33A0(uint32_t a0);
uint32_t eh_handler_008F33AB(uint32_t a1);
uint32_t eh_handler_008F33D0(uint32_t a1);
uint32_t tail_sprite_vtable_init_00889a5_008F33F0(uint32_t a0);
uint32_t eh_handler_008F33FB(uint32_t a1);
uint32_t tail_008869C0_008F3420(uint32_t a0);
uint32_t tail_008869C0_008F342B(uint32_t a0);
uint32_t eh_handler_008F3436(uint32_t a1);
uint32_t tail_spriteanimedrawer_vtable_i_008F3460(uint32_t a0);
uint32_t eh_handler_008F3468(uint32_t a1);
uint32_t eh_handler_008F34CD(uint32_t a1);
uint32_t eh_handler_008F34FD(uint32_t a1);
uint32_t tail_0085BC20_008F3520(uint32_t a0);
uint32_t eh_handler_008F352B(uint32_t a1);
uint32_t tail_0086F710_008F3550(uint32_t a0);
uint32_t tail_0086F710_008F355E(uint32_t a0);
uint32_t tail_0086F710_008F356C(uint32_t a0);
uint32_t eh_handler_008F357A(uint32_t a1);
uint32_t eh_handler_008F35A0(uint32_t a1);
uint32_t tail_logbasic_vtable_init_00868_008F35C0(uint32_t a0);
uint32_t eh_handler_008F35C8(uint32_t a1);
uint32_t eh_handler_008F35F0(uint32_t a1);
uint32_t tail_serialdevice_vtable_init_0_008F3610(uint32_t a0);
uint32_t eh_handler_008F3618(uint32_t a1);
uint32_t tail_mutex_vtable_init_0084bd70_008F3640(uint32_t a0);
uint32_t eh_handler_008F364B(uint32_t a1);
uint32_t eh_handler_008F3688(uint32_t a1);
uint32_t tail_004B5D40_008F36B0(uint32_t a0);
uint32_t tail_004B5D40_008F36BD(uint32_t a0);
uint32_t eh_handler_008F36CA(uint32_t a1);
uint32_t tail_00805FF0_008F36F0(uint32_t a0);
uint32_t eh_handler_008F36F8(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_008F3720(uint32_t a0);
uint32_t tail_chandle_vtable_init_004864_008F373E(uint32_t a0);
uint32_t tail_chandle_vtable_init_004864_008F374C(uint32_t a0);
uint32_t eh_handler_008F375A(uint32_t a1);
uint32_t eh_handler_008F37A0(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_008F37C0(uint32_t a0);
uint32_t tail_std_string_dtor_008F37C8(uint32_t a0);
uint32_t tail_chandle_vtable_init_004864_008F37D6(uint32_t a0);
uint32_t eh_handler_008F37E4(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_008F3800(uint32_t a0);
uint32_t tail_std_string_dtor_008F3808(uint32_t a0);
uint32_t tail_0047BDD0_008F3816(uint32_t a0);
uint32_t eh_handler_008F3824(uint32_t a1);
uint32_t tail_0047BDD0_008F3840(uint32_t a0);
uint32_t eh_handler_008F3848(uint32_t a1);
uint32_t tail_0047BDD0_008F3870(uint32_t a0);
uint32_t eh_handler_008F3878(uint32_t a1);
uint32_t tail_std_string_dtor_008F38A0(uint32_t a0);
uint32_t eh_handler_008F38AB(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_008F38D0(uint32_t a0);
uint32_t tail_std_string_dtor_008F38D8(uint32_t a0);
uint32_t eh_handler_008F38E3(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_008F3900(uint32_t a0);
uint32_t tail_std_string_dtor_008F3908(uint32_t a0);
uint32_t eh_handler_008F3913(uint32_t a1);
uint32_t eh_handler_008F3949(uint32_t a1);
uint32_t tail_clsequencebase_vtable_init_008F3970(uint32_t a0);
uint32_t eh_handler_008F3978(uint32_t a1);
uint32_t tail_clsequencemenunetbase_vtab_008F39A0(uint32_t a0);
uint32_t tail_chandle_vtable_init_004864_008F39A8(uint32_t a0);
uint32_t tail_chandle_vtable_init_004864_008F39B3(uint32_t a0);
uint32_t eh_handler_008F39C1(uint32_t a1);
uint32_t tail_clsequencemenunetbase_vtab_008F39E0(uint32_t a0);
uint32_t tail_chandle_vtable_init_004864_008F39E8(uint32_t a0);
uint32_t tail_chandle_vtable_init_004864_008F39F3(uint32_t a0);
uint32_t eh_handler_008F3A01(uint32_t a1);
uint32_t tail_facet_vtable_init_0042a0c0_008F3A20(uint32_t a0);
uint32_t tail_00429A40_008F3A28(uint32_t a0);
uint32_t eh_handler_008F3A33(uint32_t a1);
uint32_t eh_handler_008F3A50(uint32_t a1);
uint32_t tail_004BA600_008F3A70(uint32_t a0);
uint32_t tail_std_string_dtor_008F3A7B(uint32_t a0);
uint32_t tail_004BA600_008F3A89(uint32_t a0);
uint32_t eh_handler_008F3A97(uint32_t a1);
uint32_t tail_std_string_dtor_008F3AC0(uint32_t a0);
uint32_t eh_handler_008F3ACB(uint32_t a1);
uint32_t eh_handler_008F3AF0(uint32_t a1);
uint32_t tail_mutex_vtable_init_0084bd70_008F3B10(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_008F3B1B(uint32_t a0);
uint32_t tail_00718BE0_008F3B41(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_008F3B4E(uint32_t a0);
uint32_t eh_handler_008F3B5C(uint32_t a1);
uint32_t tail_clnbserverhandler_vtable_i_008F3B80(uint32_t a0);
uint32_t eh_handler_008F3B95(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F3BB0(uint32_t a0);
extern uint32_t g_0098DB18; // 0x0098DB18
extern uint32_t g_0098DB20; // 0x0098DB20
uint32_t wmemmove_0040FB00(uint32_t self, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2); // was: memmove
uint32_t get_field_0x4_0042F9F0(uint32_t in_eax); // was: ReleaseMutex
uint32_t crt_vsprintf_s_100_00601A80(uint32_t d0, uint32_t a2, uint32_t a0); // was: vsprintf_s
uint32_t crt_vswprintf_s_128_00605250(uint32_t self, uint32_t d0, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a5, uint32_t a3); // was: vswprintf_s
uint32_t crt_vsprintf_s_256_00607A30(uint32_t self, uint32_t d0, uint32_t a2, uint32_t a0, uint32_t a1); // was: vsprintf_s
uint32_t table_dispatch_00696A70(uint32_t self, uint32_t a3, uint32_t a0, uint32_t a1); // was: memcpy_s
uint32_t table_dispatch_0069CAA0(uint32_t self, uint32_t a3, uint32_t a0, uint32_t a1); // was: memcpy_s
uint32_t helper_clTestModeMenuUpDateCheck_007B62C0(uint32_t d0, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a4, uint32_t a3); // was: vswprintf_s
uint32_t monitor_rect_query_0086F490(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a7);
uint32_t crt_mtxinit_008B5C59(uint32_t in_edi, uint32_t a2, uint32_t a0); // was: InitializeCriticalSection
uint32_t crt_pointer_free_008B5C69(uint32_t self, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1); // was: DeleteCriticalSection
uint32_t crt_mtxlock_008B5C79(uint32_t in_edi, uint32_t a2, uint32_t a0); // was: EnterCriticalSection
uint32_t crt_mtxunlock_008B5C89(uint32_t in_edi, uint32_t a2, uint32_t a0); // was: LeaveCriticalSection
uint32_t table_dispatch_008C7304(); // was: SetUnhandledExceptionFilter
// Reconstructed functions.
uint32_t eh_handler_008F3BB8(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F3BE0(uint32_t a0);
uint32_t eh_handler_008F3BE8(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F3C10(uint32_t a0);
uint32_t eh_handler_008F3C18(uint32_t a1);
uint32_t tail_0042F9F0_008F3C40(uint32_t a0);
uint32_t tail_clnbgpheader_vtable_init_0_008F3C48(uint32_t a0);
uint32_t tail_clnbgpheader_vtable_init_0_008F3C50(uint32_t a0);
uint32_t tail_clnbgpheader_vtable_init_0_008F3C58(uint32_t a0);
uint32_t eh_handler_008F3C60(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F3C80(uint32_t a0);
uint32_t eh_handler_008F3C88(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F3CB0(uint32_t a0);
uint32_t eh_handler_008F3CBB(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F3CF0(uint32_t a0);
uint32_t tail_0042F9F0_008F3CFB(uint32_t a0);
uint32_t eh_handler_008F3D06(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F3D30(uint32_t a0);
uint32_t eh_handler_008F3D38(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F3D60(uint32_t a0);
uint32_t eh_handler_008F3D68(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F3D90(uint32_t a0);
uint32_t eh_handler_008F3D98(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F3DC0(uint32_t a0);
uint32_t eh_handler_008F3DC8(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F3DF0(uint32_t a0);
uint32_t eh_handler_008F3DFB(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F3E30(uint32_t a0);
uint32_t eh_handler_008F3E38(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F3E60(uint32_t a0);
uint32_t eh_handler_008F3E68(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_008F3E90(uint32_t a0);
uint32_t tail_std_string_dtor_008F3E98(uint32_t a0);
uint32_t tail_004BA600_008F3EA3(uint32_t a0);
uint32_t eh_handler_008F3EAE(uint32_t a1);
uint32_t eh_handler_008F3ED0(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_008F3EF0(uint32_t a0);
uint32_t tail_0084D1A0_008F3EF8(uint32_t a0);
uint32_t eh_handler_008F3F03(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_008F3F20(uint32_t a0);
uint32_t tail_0084D1A0_008F3F28(uint32_t a0);
uint32_t eh_handler_008F3F33(uint32_t a1);
uint32_t tail_00772A20_008F3F50(uint32_t a0);
uint32_t eh_handler_008F3F5E(uint32_t a1);
uint32_t eh_handler_008F3F96(uint32_t a1);
uint32_t tail_0047BDD0_008F3FC0(uint32_t a0);
uint32_t eh_handler_008F3FC8(uint32_t a1);
uint32_t tail_004C1E70_008F3FF0(uint32_t a0);
uint32_t eh_handler_008F3FF8(uint32_t a1);
uint32_t eh_handler_008F402D(uint32_t a1);
uint32_t tail_0047BDD0_008F4050(uint32_t a0);
uint32_t eh_handler_008F405E(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_008F4080(uint32_t a0);
uint32_t eh_handler_008F4088(uint32_t a1);
uint32_t tail_0042F9F0_008F40B0(uint32_t a0);
uint32_t eh_handler_008F40B8(uint32_t a1);
uint32_t tail_arcadecredit_vtable_init_0_008F40E0(uint32_t a0);
uint32_t eh_handler_008F40E8(uint32_t a1);
uint32_t tail_std_wstring_dtor_008F4110(uint32_t a0);
uint32_t eh_handler_008F4118(uint32_t a1);
uint32_t tail_tail_008494d0_00433f70_008F4140(uint32_t a0);
uint32_t tail_std_string_dtor_008F4148(uint32_t a0);
uint32_t eh_handler_008F4153(uint32_t a1);
uint32_t tail_chandle_vtable_init_00487d_008F4170(uint32_t a0);
uint32_t eh_handler_008F4178(uint32_t a1);
uint32_t tail_chandle_vtable_init_00487d_008F41A0(uint32_t a0);
uint32_t eh_handler_008F41A8(uint32_t a1);
uint32_t tail_chandle_vtable_init_004864_008F41D0(uint32_t a0);
uint32_t eh_handler_008F41D8(uint32_t a1);
uint32_t tail_chandle_vtable_init_004864_008F4200(uint32_t a0);
uint32_t eh_handler_008F4208(uint32_t a1);
uint32_t tail_chandle_vtable_init_00487d_008F4230(uint32_t a0);
uint32_t tail_chandle_vtable_init_004864_008F4238(uint32_t a0);
uint32_t eh_handler_008F4243(uint32_t a1);
uint32_t eh_handler_008F427E(uint32_t a1);
uint32_t tail_chandle_vtable_init_00487d_008F42A0(uint32_t a0);
uint32_t tail_chandle_vtable_init_00487d_008F42AB(uint32_t a0);
uint32_t tail_chandle_vtable_init_00487d_008F42B6(uint32_t a0);
uint32_t tail_chandle_vtable_init_00487d_008F42C1(uint32_t a0);
uint32_t tail_0047BDD0_008F42E2(uint32_t a0);
uint32_t tail_0047BDD0_008F42F0(uint32_t a0);
uint32_t tail_0047BDD0_008F42FE(uint32_t a0);
uint32_t tail_004BA600_008F430C(uint32_t a0);
uint32_t eh_handler_008F431A(uint32_t a1);
uint32_t eh_handler_008F434A(uint32_t a1);
uint32_t tail_00403840_008F4370(uint32_t a0);
uint32_t eh_handler_008F4378(uint32_t a1);
uint32_t eh_handler_008F43A0(uint32_t a1);
uint32_t tail_0047BDD0_008F43C0(uint32_t a0);
uint32_t tail_0047BDD0_008F43C8(uint32_t a0);
uint32_t tail_0047BDD0_008F43D3(uint32_t a0);
uint32_t tail_0047BDD0_008F43DE(uint32_t a0);
uint32_t eh_handler_008F43E9(uint32_t a1);
uint32_t tail_mutex_vtable_init_0084bd70_008F4410(uint32_t a0);
uint32_t tail_0042F9D0_008F441E(uint32_t a0);
uint32_t eh_handler_008F4436(uint32_t a1);
uint32_t tail_0047BDD0_008F4460(uint32_t a0);
uint32_t eh_handler_008F4468(uint32_t a1);
uint32_t tail_008B2F99_008F4490(uint32_t a0);
uint32_t tail_00429A40_008F4498(uint32_t a0);
uint32_t tail_00429A40_008F44A3(uint32_t a0);
uint32_t tail_00429A40_008F44AE(uint32_t a0);
uint32_t tail_00429A40_008F44B9(uint32_t a0);
uint32_t eh_handler_008F44C4(uint32_t a1);
uint32_t tail_008B2F99_008F44E0(uint32_t a0);
uint32_t eh_handler_008F44E8(uint32_t a1);
uint32_t tail_helper_num_get_0042a0d0_008F4510(uint32_t a0);
uint32_t eh_handler_008F4518(uint32_t a1);
uint32_t eh_handler_008F4540(uint32_t a1);
uint32_t eh_handler_008F4560(uint32_t a1);
uint32_t eh_handler_008F4580(uint32_t a1);
uint32_t eh_handler_008F45A0(uint32_t a1);
uint32_t tail_004BA600_008F45C0(uint32_t a0);
uint32_t tail_00405BA0_008F45CB(uint32_t a0);
uint32_t eh_handler_008F45D6(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_008F4600(uint32_t a0);
uint32_t tail_std_string_dtor_008F4608(uint32_t a0);
uint32_t tail_007CE190_008F4613(uint32_t a0);
uint32_t eh_handler_008F461E(uint32_t a1);
uint32_t eh_handler_008F4640(uint32_t a1);
uint32_t tail_std_string_dtor_008F4660(uint32_t a0);
uint32_t eh_handler_008F4668(uint32_t a1);
uint32_t tail_std_string_dtor_008F4690(uint32_t a0);
uint32_t eh_handler_008F4698(uint32_t a1);
uint32_t tail_004B5D40_008F46C0(uint32_t a0);
uint32_t eh_handler_008F46C8(uint32_t a1);
uint32_t eh_handler_008F46F0(uint32_t a1);
uint32_t eh_handler_008F4742(uint32_t a1);
uint32_t tail_spriteanimedrawer_vtable_i_008F4760(uint32_t a0);
uint32_t tail_spriteanimeframeproducer_v_008F4768(uint32_t a0);
uint32_t tail_008887B0_008F4773(uint32_t a0);
uint32_t tail_008869C0_008F477E(uint32_t a0);
uint32_t eh_handler_008F4789(uint32_t a1);
uint32_t tail_00883FC0_008F47B0(uint32_t a0);
uint32_t eh_handler_008F47C3(uint32_t a1);
uint32_t tail_tail_008869c0_00886720_008F47E0(uint32_t a0);
uint32_t tail_00886CD0_008F47E8(uint32_t a0);
uint32_t eh_handler_008F47F0(uint32_t a1);
uint32_t tail_008869C0_008F4810(uint32_t a0);
uint32_t eh_handler_008F4823(uint32_t a1);
uint32_t tail_008869C0_008F4840(uint32_t a0);
uint32_t eh_handler_008F4848(uint32_t a1);
uint32_t eh_handler_008F4888(uint32_t a1);
uint32_t eh_handler_008F491F(uint32_t a1);
uint32_t eh_handler_008F494D(uint32_t a1);
uint32_t eh_handler_008F4986(uint32_t a1);
uint32_t tail_0086F710_008F49B0(uint32_t a0);
uint32_t tail_0086F710_008F49BB(uint32_t a0);
uint32_t eh_handler_008F49C6(uint32_t a1);
uint32_t tail_0047BDD0_008F49F0(uint32_t a0);
uint32_t eh_handler_008F4A09(uint32_t a1);
uint32_t tail_00403840_008F4A30(uint32_t a0);
uint32_t eh_handler_008F4A38(uint32_t a1);
uint32_t eh_handler_008F4A6B(uint32_t a1);
uint32_t tail_0084C3A0_008F4A90(uint32_t a0);
uint32_t tail_0084D1A0_008F4A9B(uint32_t a0);
uint32_t eh_handler_008F4AA6(uint32_t a1);
uint32_t tail_0042F9F0_008F4AD0(uint32_t a0);
uint32_t eh_handler_008F4AD8(uint32_t a1);
uint32_t tail_0042F9F0_008F4B00(uint32_t a0);
uint32_t eh_handler_008F4B08(uint32_t a1);
uint32_t tail_004B5D40_008F4B30(uint32_t a0);
uint32_t tail_004B5D40_008F4B3D(uint32_t a0);
uint32_t tail_004B5D40_008F4B4A(uint32_t a0);
uint32_t eh_handler_008F4B57(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_008F4B80(uint32_t a0);
uint32_t eh_handler_008F4B88(uint32_t a1);
uint32_t eh_handler_008F4BD6(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_008F4C00(uint32_t a0);
uint32_t eh_handler_008F4C08(uint32_t a1);
uint32_t eh_handler_008F4C30(uint32_t a1);
uint32_t eh_handler_008F4C50(uint32_t a1);
uint32_t eh_handler_008F4C92(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_008F4CB0(uint32_t a0);
uint32_t tail_std_string_dtor_008F4CB8(uint32_t a0);
uint32_t tail_shared_ptr_decref_008F4CC6(uint32_t a0);
uint32_t tail_shared_ptr_decref_008F4CD4(uint32_t a0);
uint32_t eh_handler_008F4CE2(uint32_t a1);
uint32_t tail_0064DEF0_008F4D00(uint32_t a0);
uint32_t eh_handler_008F4D0B(uint32_t a1);
uint32_t eh_handler_008F4D46(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_008F4D70(uint32_t a0);
uint32_t tail_std_string_dtor_008F4D78(uint32_t a0);
uint32_t eh_handler_008F4D83(uint32_t a1);
uint32_t eh_handler_008F4DB3(uint32_t a1);
uint32_t tail_clsequencemenunetbase_vtab_008F4DE0(uint32_t a0);
uint32_t eh_handler_008F4DE8(uint32_t a1);
uint32_t tail_clsequencebase_vtable_init_008F4E10(uint32_t a0);
uint32_t eh_handler_008F4E18(uint32_t a1);
uint32_t tail_007CD580_008F4E40(uint32_t a0);
uint32_t eh_handler_008F4E4B(uint32_t a1);
uint32_t tail_facet_vtable_init_0042a0c0_008F4E70(uint32_t a0);
uint32_t tail_00429A40_008F4E78(uint32_t a0);
uint32_t eh_handler_008F4E83(uint32_t a1);
uint32_t eh_handler_008F4EAB(uint32_t a1);
uint32_t eh_handler_008F4ED0(uint32_t a1);
uint32_t eh_handler_008F4EFB(uint32_t a1);
uint32_t tail_helper_num_get_0042a0d0_008F4F20(uint32_t a0);
uint32_t tail_std_string_dtor_008F4F2B(uint32_t a0);
uint32_t tail_std_wstring_dtor_008F4F36(uint32_t a0);
uint32_t tail_facet_vtable_init_0042a0c0_008F4F4C(uint32_t a0);
uint32_t eh_handler_008F4F54(uint32_t a1);
uint32_t tail_clracemapobject_vtable_ini_008F4F70(uint32_t a0);
uint32_t eh_handler_008F4F87(uint32_t a1);
uint32_t eh_handler_008F4FDE(uint32_t a1);
uint32_t tail_00723A70_008F5000(uint32_t a0);
uint32_t eh_handler_008F5021(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F5050(uint32_t a0);
uint32_t eh_handler_008F5058(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F5080(uint32_t a0);
uint32_t eh_handler_008F5088(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F50B0(uint32_t a0);
uint32_t eh_handler_008F50B8(uint32_t a1);
uint32_t tail_0042F9F0_008F50E0(uint32_t a0);
uint32_t tail_00719C60_008F50EB(uint32_t a0);
uint32_t tail_0042F9F0_008F50F6(uint32_t a0);
uint32_t tail_0042F9F0_008F5101(uint32_t a0);
uint32_t eh_handler_008F510C(uint32_t a1);
uint32_t tail_0042F9F0_008F5140(uint32_t a0);
uint32_t tail_0042F9F0_008F5148(uint32_t a0);
uint32_t tail_0042F9F0_008F5150(uint32_t a0);
uint32_t tail_0042F9F0_008F5158(uint32_t a0);
uint32_t eh_handler_008F5160(uint32_t a1);
uint32_t tail_mutex_vtable_init_0084bd70_008F5180(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_008F518B(uint32_t a0);
uint32_t tail_00718BE0_008F51B1(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_008F51BE(uint32_t a0);
uint32_t eh_handler_008F51CC(uint32_t a1);
uint32_t tail_clnbserverhandler_vtable_i_008F51F0(uint32_t a0);
uint32_t tail_clnbgamenethandler_vtable__008F5210(uint32_t a0);
uint32_t eh_handler_008F5218(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F5240(uint32_t a0);
uint32_t eh_handler_008F5248(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F5270(uint32_t a0);
uint32_t tail_clnbgpheader_vtable_init_0_008F5278(uint32_t a0);
uint32_t eh_handler_008F5280(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F52B0(uint32_t a0);
uint32_t tail_clnbgpheader_vtable_init_0_008F52B8(uint32_t a0);
uint32_t eh_handler_008F52C0(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F52F0(uint32_t a0);
uint32_t eh_handler_008F52F8(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F5320(uint32_t a0);
uint32_t eh_handler_008F532B(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F5360(uint32_t a0);
uint32_t eh_handler_008F5368(uint32_t a1);
uint32_t tail_clnbgamenetclienthandler_v_008F5390(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_008F5398(uint32_t a0);
uint32_t eh_handler_008F53A3(uint32_t a1);
uint32_t tail_0047BDD0_008F53C0(uint32_t a0);
uint32_t eh_handler_008F53CB(uint32_t a1);
uint32_t tail_shared_ptr_decref_008F5400(uint32_t a0);
uint32_t eh_handler_008F540B(uint32_t a1);
uint32_t tail_cldrawlayerinterface_vtabl_008F5430(uint32_t a0);
uint32_t tail_004BA600_008F5450(uint32_t a0);
uint32_t eh_handler_008F545E(uint32_t a1);
uint32_t tail_clevent_vtable_init_0069ac_008F5480(uint32_t a0);
uint32_t eh_handler_008F5488(uint32_t a1);
uint32_t tail_clevent_vtable_init_0069ac_008F54B0(uint32_t a0);
uint32_t eh_handler_008F54D0(uint32_t a1);
uint32_t eh_handler_008F5520(uint32_t a1);
uint32_t tail_cltanklocalstep_vtable_ini_008F5540(uint32_t a0);
uint32_t tail_006280A0_008F5548(uint32_t a0);
uint32_t eh_handler_008F5553(uint32_t a1);
uint32_t tail_clactionbase_vtable_init_0_008F5570(uint32_t a0);
uint32_t eh_handler_008F5578(uint32_t a1);
uint32_t tail_clcaractitemreactions_vtab_008F55A0(uint32_t a0);
uint32_t eh_handler_008F55F0(uint32_t a1);
uint32_t tail_clactionbase_vtable_init_0_008F5610(uint32_t a0);
uint32_t eh_handler_008F5618(uint32_t a1);
uint32_t tail_clactionbase_vtable_init_0_008F5640(uint32_t a0);
uint32_t eh_handler_008F5648(uint32_t a1);
uint32_t eh_handler_008F5683(uint32_t a1);
uint32_t tail_thread_vtable_init_0085355_008F56B0(uint32_t a0);
uint32_t eh_handler_008F56B8(uint32_t a1);
uint32_t tail_m3dgmodelhandle_vtable_ini_008F56E0(uint32_t a0);
uint32_t tail_tail_008494d0_00433f70_008F56E8(uint32_t a0);
uint32_t tail_std_wstring_dtor_008F56F3(uint32_t a0);
uint32_t eh_handler_008F56FE(uint32_t a1);
uint32_t eh_handler_008F5720(uint32_t a1);
uint32_t tail_0088D310_008F5740(uint32_t a0);
uint32_t eh_handler_008F5748(uint32_t a1);
uint32_t tail_007CE190_008F5770(uint32_t a0);
uint32_t tail_005E7200_008F5778(uint32_t a0);
uint32_t tail_007CE190_008F5783(uint32_t a0);
uint32_t eh_handler_008F578B(uint32_t a1);
uint32_t tail_0047BDD0_008F57B0(uint32_t a0);
uint32_t tail_0047BDD0_008F57BB(uint32_t a0);
uint32_t eh_handler_008F57C6(uint32_t a1);
uint32_t tail_base_vtable_init_004c2b10_008F57F0(uint32_t a0);
uint32_t eh_handler_008F57F8(uint32_t a1);
uint32_t tail_facet_vtable_init_0042a0c0_008F5844(uint32_t a0);
uint32_t eh_handler_008F584C(uint32_t a1);
uint32_t tail_helper_num_get_0042a0d0_008F5870(uint32_t a0);
uint32_t tail_std_string_dtor_008F5878(uint32_t a0);
uint32_t eh_handler_008F5880(uint32_t a1);
uint32_t tail_chandle_vtable_init_004864_008F58B0(uint32_t a0);
uint32_t eh_handler_008F58B8(uint32_t a1);
uint32_t tail_004B5D40_008F58E0(uint32_t a0);
uint32_t eh_handler_008F58E8(uint32_t a1);
uint32_t tail_004B5D40_008F5910(uint32_t a0);
uint32_t eh_handler_008F5918(uint32_t a1);
uint32_t eh_handler_008F5940(uint32_t a1);
uint32_t eh_handler_008F5970(uint32_t a1);
uint32_t tail_chandle_vtable_init_004864_008F59D1(uint32_t a0);
uint32_t eh_handler_008F59DF(uint32_t a1);
uint32_t eh_handler_008F5A20(uint32_t a1);
uint32_t tail_mutex_vtable_init_00483650_008F5A40(uint32_t a0);
uint32_t tail_std_wstring_dtor_008F5A4B(uint32_t a0);
uint32_t tail_std_wstring_dtor_008F5A56(uint32_t a0);
uint32_t tail_std_string_dtor_008F5A61(uint32_t a0);
uint32_t tail_mutex_vtable_init_00483650_008F5A6C(uint32_t a0);
uint32_t tail_mutex_vtable_init_00483650_008F5A77(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_008F5A85(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_008F5A93(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_008F5AA1(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_008F5AAF(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_008F5ABD(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_008F5ACB(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_008F5AD9(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_008F5AE7(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_008F5AF5(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_008F5B03(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_008F5B11(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_008F5B1F(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_008F5B2D(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_008F5B3B(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_008F5B49(uint32_t a0);
uint32_t tail_00403840_008F5B57(uint32_t a0);
uint32_t eh_handler_008F5B5F(uint32_t a1);
uint32_t tail_basic_ostream_vtable_init__008F5B80(uint32_t a0);
uint32_t eh_handler_008F5B8B(uint32_t a1);
uint32_t tail_00469670_008F5BE1(uint32_t a0);
uint32_t tail_std_string_dtor_008F5BEF(uint32_t a0);
uint32_t tail_std_wstring_dtor_008F5BFD(uint32_t a0);
uint32_t eh_handler_008F5C0B(uint32_t a1);
uint32_t eh_handler_008F5C3E(uint32_t a1);
uint32_t tail_0047BDD0_008F5C70(uint32_t a0);
uint32_t tail_0047BDD0_008F5C78(uint32_t a0);
uint32_t tail_0047BDD0_008F5C80(uint32_t a0);
uint32_t tail_0047BDD0_008F5C88(uint32_t a0);
uint32_t eh_handler_008F5C90(uint32_t a1);
uint32_t eh_handler_008F5CC3(uint32_t a1);
uint32_t eh_handler_008F5D03(uint32_t a1);
uint32_t tail_0047BDD0_008F5D30(uint32_t a0);
uint32_t eh_handler_008F5D43(uint32_t a1);
uint32_t eh_handler_008F5D6B(uint32_t a1);
uint32_t eh_handler_008F5E40(uint32_t a1);
uint32_t eh_handler_008F5E9C(uint32_t a1);
uint32_t eh_handler_008F5FE8(uint32_t a1);
uint32_t tail_0047BDD0_008F6036(uint32_t a0);
uint32_t tail_004141A0_008F6044(uint32_t a0);
uint32_t tail_0047BDD0_008F6051(uint32_t a0);
uint32_t tail_0047BDD0_008F605F(uint32_t a0);
uint32_t tail_0047BDD0_008F606D(uint32_t a0);
uint32_t tail_0047BDD0_008F607B(uint32_t a0);
uint32_t tail_0047BDD0_008F6089(uint32_t a0);
uint32_t eh_handler_008F6097(uint32_t a1);
uint32_t tail_0047BDD0_008F60D6(uint32_t a0);
uint32_t tail_0047BDD0_008F60E4(uint32_t a0);
uint32_t tail_0047BDD0_008F60F2(uint32_t a0);
uint32_t tail_0047BDD0_008F6100(uint32_t a0);
uint32_t eh_handler_008F610E(uint32_t a1);
uint32_t tail_0047BDD0_008F6146(uint32_t a0);
uint32_t tail_0047BDD0_008F6154(uint32_t a0);
uint32_t tail_0047BDD0_008F6162(uint32_t a0);
uint32_t eh_handler_008F6170(uint32_t a1);
uint32_t eh_handler_008F6190(uint32_t a1);
uint32_t eh_handler_008F61B0(uint32_t a1);
uint32_t tail_008869C0_008F61D0(uint32_t a0);
uint32_t eh_handler_008F61D8(uint32_t a1);
uint32_t tail_0047BDD0_008F6200(uint32_t a0);
uint32_t tail_0047BDD0_008F6208(uint32_t a0);
uint32_t eh_handler_008F6210(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_008F6230(uint32_t a0);
uint32_t eh_handler_008F6238(uint32_t a1);
uint32_t tail_00403840_008F6260(uint32_t a0);
uint32_t eh_handler_008F6268(uint32_t a1);
uint32_t tail_0088F040_008F6290(uint32_t a0);
uint32_t eh_handler_008F62A8(uint32_t a1);
uint32_t tail_spriteanimeframeproducer_v_008F62D0(uint32_t a0);
uint32_t tail_008869C0_008F62D8(uint32_t a0);
uint32_t tail_0088D310_008F62E3(uint32_t a0);
uint32_t eh_handler_008F62EB(uint32_t a1);
uint32_t tail_spriteanimeframeproducer_v_008F6310(uint32_t a0);
uint32_t tail_008869C0_008F6318(uint32_t a0);
uint32_t eh_handler_008F6323(uint32_t a1);
uint32_t eh_handler_008F634B(uint32_t a1);
uint32_t tail_0088D310_008F6370(uint32_t a0);
uint32_t eh_handler_008F6378(uint32_t a1);
uint32_t tail_008869C0_008F63A0(uint32_t a0);
uint32_t tail_tail_008869c0_00886720_008F63A8(uint32_t a0);
uint32_t eh_handler_008F63B0(uint32_t a1);
uint32_t tail_shared_ptr_decref_008F63D0(uint32_t a0);
uint32_t tail_tail_shared_ptr_decref_008_008F63D8(uint32_t a0);
uint32_t eh_handler_008F63E0(uint32_t a1);
uint32_t tail_textureproducer_vtable_ini_008F6400(uint32_t a0);
uint32_t tail_0088D2B0_008F6422(uint32_t a0);
uint32_t tail_0088D310_008F642D(uint32_t a0);
uint32_t tail_0088D310_008F6435(uint32_t a0);
uint32_t eh_handler_008F643D(uint32_t a1);
uint32_t tail_textureproducer_vtable_ini_008F6460(uint32_t a0);
uint32_t tail_0088D2B0_008F6482(uint32_t a0);
uint32_t tail_008869C0_008F648D(uint32_t a0);
uint32_t tail_tail_shared_ptr_decref_008_008F6498(uint32_t a0);
uint32_t tail_tail_008869c0_00886720_008F64A0(uint32_t a0);
uint32_t eh_handler_008F64B3(uint32_t a1);
uint32_t tail_spriteanimeplayer_vtable_i_008F64D0(uint32_t a0);
uint32_t tail_00403840_008F64D8(uint32_t a0);
uint32_t eh_handler_008F64E0(uint32_t a1);
uint32_t tail_spriteanimeframeproducer_v_008F6500(uint32_t a0);
uint32_t tail_parameteraccessor_vtable_i_008F6508(uint32_t a0);
uint32_t eh_handler_008F6513(uint32_t a1);
uint32_t tail_spriteanimedrawer_vtable_i_008F6530(uint32_t a0);
uint32_t tail_spriteanimeframeproducer_v_008F6538(uint32_t a0);
uint32_t tail_008887B0_008F6543(uint32_t a0);
uint32_t tail_008869C0_008F654E(uint32_t a0);
uint32_t tail_008869C0_008F6559(uint32_t a0);
uint32_t eh_handler_008F6564(uint32_t a1);
uint32_t eh_handler_008F658B(uint32_t a1);
uint32_t tail_font_vtable_init_008922b0_008F65B0(uint32_t a0);
uint32_t eh_handler_008F65B8(uint32_t a1);
uint32_t eh_handler_008F65ED(uint32_t a1);
uint32_t tail_0047BDD0_008F6610(uint32_t a0);
uint32_t tail_004141A0_008F661E(uint32_t a0);
uint32_t tail_0047BDD0_008F662B(uint32_t a0);
uint32_t tail_0047BDD0_008F6639(uint32_t a0);
uint32_t tail_0047BDD0_008F6647(uint32_t a0);
uint32_t eh_handler_008F6655(uint32_t a1);
uint32_t eh_handler_008F6670(uint32_t a1);
uint32_t eh_handler_008F6690(uint32_t a1);
uint32_t eh_handler_008F66B0(uint32_t a1);
uint32_t tail_clmeshbase_vtable_init_008_008F66D0(uint32_t a0);
uint32_t tail_0047BDD0_008F66D8(uint32_t a0);
uint32_t tail_0047BDD0_008F66E6(uint32_t a0);
uint32_t tail_0047BDD0_008F66F4(uint32_t a0);
uint32_t tail_0047BDD0_008F6702(uint32_t a0);
uint32_t tail_0047BDD0_008F6710(uint32_t a0);
uint32_t tail_00865C90_008F671E(uint32_t a0);
uint32_t tail_0047BDD0_008F672C(uint32_t a0);
uint32_t tail_007CE190_008F673A(uint32_t a0);
uint32_t eh_handler_008F6747(uint32_t a1);
uint32_t tail_clhitobjectbase_vtable_ini_008F6770(uint32_t a0);
uint32_t tail_008591F0_008F678E(uint32_t a0);
uint32_t eh_handler_008F6799(uint32_t a1);
uint32_t tail_clhitobjectbase_vtable_ini_008F67C0(uint32_t a0);
uint32_t eh_handler_008F67C8(uint32_t a1);
uint32_t eh_handler_008F67FD(uint32_t a1);
uint32_t eh_handler_008F682A(uint32_t a1);
uint32_t eh_handler_008F6866(uint32_t a1);
uint32_t tail_004B5D40_008F68A0(uint32_t a0);
uint32_t eh_handler_008F68AD(uint32_t a1);
uint32_t tail_0042F9F0_008F68D0(uint32_t a0);
uint32_t eh_handler_008F68D8(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_008F6900(uint32_t a0);
uint32_t tail_chandle_vtable_init_004864_008F691E(uint32_t a0);
uint32_t tail_chandle_vtable_init_004864_008F692C(uint32_t a0);
uint32_t eh_handler_008F693A(uint32_t a1);
uint32_t tail_0064DEF0_008F6960(uint32_t a0);
uint32_t eh_handler_008F696B(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_008F6990(uint32_t a0);
uint32_t tail_std_string_dtor_008F6998(uint32_t a0);
uint32_t tail_0047BDD0_008F69BB(uint32_t a0);
uint32_t eh_handler_008F69C9(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_008F69F0(uint32_t a0);
uint32_t tail_std_string_dtor_008F69F8(uint32_t a0);
uint32_t eh_handler_008F6A1B(uint32_t a1);
uint32_t tail_007CE190_008F6A40(uint32_t a0);
uint32_t tail_tail_008494d0_00433f70_008F6A4B(uint32_t a0);
uint32_t tail_004BA390_008F6A56(uint32_t a0);
uint32_t tail_004B8CB0_008F6A61(uint32_t a0);
uint32_t tail_shared_ptr_decref_008F6A6C(uint32_t a0);
uint32_t eh_handler_008F6A7A(uint32_t a1);
uint32_t eh_handler_008F6AA0(uint32_t a1);
uint32_t tail_chandle_vtable_init_004864_008F6AC0(uint32_t a0);
uint32_t eh_handler_008F6AC8(uint32_t a1);
uint32_t tail_shared_ptr_decref_008F6AF0(uint32_t a0);
uint32_t eh_handler_008F6AF8(uint32_t a1);
uint32_t tail_008B2F99_008F6B20(uint32_t a0);
uint32_t tail_00429A40_008F6B28(uint32_t a0);
uint32_t tail_00429A40_008F6B30(uint32_t a0);
uint32_t tail_00429A40_008F6B38(uint32_t a0);
uint32_t tail_00429A40_008F6B40(uint32_t a0);
uint32_t tail_00429A60_008F6B48(uint32_t a0);
uint32_t eh_handler_008F6B50(uint32_t a1);
uint32_t tail_00403840_008F6B70(uint32_t a0);
uint32_t eh_handler_008F6B78(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F6BA0(uint32_t a0);
uint32_t eh_handler_008F6BAB(uint32_t a1);
uint32_t tail_std_string_dtor_008F6BE0(uint32_t a0);
uint32_t tail_std_string_dtor_008F6BE8(uint32_t a0);
uint32_t tail_std_string_dtor_008F6BF3(uint32_t a0);
uint32_t tail_std_string_dtor_008F6BFE(uint32_t a0);
uint32_t eh_handler_008F6C67(uint32_t a1);
uint32_t tail_clracemapobject_vtable_ini_008F6C90(uint32_t a0);
uint32_t tail_005E3D20_008F6C98(uint32_t a0);
uint32_t eh_handler_008F6CB5(uint32_t a1);
uint32_t tail_clracemapobject_vtable_ini_008F6CD0(uint32_t a0);
uint32_t tail_005E3D20_008F6CD8(uint32_t a0);
uint32_t eh_handler_008F6CFE(uint32_t a1);
uint32_t tail_clracemapobject_vtable_ini_008F6D20(uint32_t a0);
uint32_t tail_005E3D20_008F6D28(uint32_t a0);
uint32_t eh_handler_008F6D36(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F6D60(uint32_t a0);
uint32_t eh_handler_008F6D68(uint32_t a1);
uint32_t tail_00712320_008F6D90(uint32_t a0);
uint32_t tail_00713070_008F6D98(uint32_t a0);
uint32_t tail_std_string_dtor_008F6DA3(uint32_t a0);
uint32_t eh_handler_008F6DAE(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F6DD0(uint32_t a0);
uint32_t eh_handler_008F6DDB(uint32_t a1);
uint32_t tail_0042F9F0_008F6E29(uint32_t a0);
uint32_t eh_handler_008F6E31(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F6E50(uint32_t a0);
uint32_t tail_clnbgpheader_vtable_init_0_008F6E58(uint32_t a0);
uint32_t eh_handler_008F6E60(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F6E90(uint32_t a0);
uint32_t eh_handler_008F6E9B(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F6ED0(uint32_t a0);
uint32_t eh_handler_008F6ED8(uint32_t a1);
uint32_t tail_0069B4C0_008F6F00(uint32_t a0);
uint32_t eh_handler_008F6F08(uint32_t a1);
uint32_t tail_0047BDD0_008F6F30(uint32_t a0);
uint32_t tail_chandle_vtable_init_004864_008F6F38(uint32_t a0);
uint32_t eh_handler_008F6F40(uint32_t a1);
uint32_t tail_shared_ptr_decref_008F6F70(uint32_t a0);
uint32_t eh_handler_008F710F(uint32_t a1);
uint32_t eh_handler_008F71BE(uint32_t a1);
uint32_t tail_shared_ptr_decref_008F71F0(uint32_t a0);
uint32_t eh_handler_008F71F8(uint32_t a1);
uint32_t tail_0069B4C0_008F7220(uint32_t a0);
uint32_t eh_handler_008F7228(uint32_t a1);
uint32_t tail_cldrawlayerinterface_vtabl_008F7250(uint32_t a0);
uint32_t eh_handler_008F7258(uint32_t a1);
uint32_t tail_clevent_vtable_init_0069ac_008F7280(uint32_t a0);
uint32_t eh_handler_008F7288(uint32_t a1);
uint32_t tail_clevent_vtable_init_0069ac_008F72B0(uint32_t a0);
uint32_t eh_handler_008F72B8(uint32_t a1);
uint32_t eh_handler_008F72EB(uint32_t a1);
uint32_t eh_handler_008F7339(uint32_t a1);
uint32_t eh_handler_008F737E(uint32_t a1);
uint32_t tail_005E3D20_008F73B0(uint32_t a0);
uint32_t tail_004BA600_008F73BB(uint32_t a0);
uint32_t eh_handler_008F73E1(uint32_t a1);
uint32_t tail_005E3D20_008F7400(uint32_t a0);
uint32_t tail_004BA600_008F740B(uint32_t a0);
uint32_t eh_handler_008F7419(uint32_t a1);
uint32_t tail_clactionbase_vtable_init_0_008F7440(uint32_t a0);
uint32_t eh_handler_008F7448(uint32_t a1);
uint32_t tail_clcaractitemreactions_vtab_008F7470(uint32_t a0);
uint32_t eh_handler_008F7478(uint32_t a1);
uint32_t tail_clcaractitemreactions_vtab_008F74A0(uint32_t a0);
uint32_t eh_handler_008F74D8(uint32_t a1);
uint32_t tail_clcaractitemreactions_vtab_008F7500(uint32_t a0);
uint32_t eh_handler_008F7538(uint32_t a1);
uint32_t tail_clcaractitemreactions_vtab_008F7560(uint32_t a0);
uint32_t eh_handler_008F7598(uint32_t a1);
uint32_t tail_thread_vtable_init_0085355_008F75C0(uint32_t a0);
uint32_t tail_arcadetestmode_vtable_init_008F75C8(uint32_t a0);
uint32_t tail_arcadebookkeeping_vtable_i_008F75DE(uint32_t a0);
uint32_t tail_arcadelamp_vtable_init_005_008F75E9(uint32_t a0);
uint32_t eh_handler_008F75F4(uint32_t a1);
uint32_t tail_thread_vtable_init_0085355_008F7610(uint32_t a0);
uint32_t tail_serialcontrolerwindows_vta_008F7618(uint32_t a0);
uint32_t eh_handler_008F7623(uint32_t a1);
uint32_t tail_thread_vtable_init_0085355_008F7640(uint32_t a0);
uint32_t eh_handler_008F7648(uint32_t a1);
uint32_t tail_005E7D60_008F7670(uint32_t a0);
uint32_t eh_handler_008F7678(uint32_t a1);
uint32_t tail_basic_iostream_vtable_init_008F76A0(uint32_t a0);
uint32_t eh_handler_008F76AB(uint32_t a1);
uint32_t tail_sprite_vtable_init_00889a5_008F76D0(uint32_t a0);
uint32_t eh_handler_008F76DB(uint32_t a1);
uint32_t tail_sprite_vtable_init_00889a5_008F7710(uint32_t a0);
uint32_t eh_handler_008F771B(uint32_t a1);
uint32_t tail_0047BDD0_008F7750(uint32_t a0);
uint32_t tail_004B5D40_008F7758(uint32_t a0);
uint32_t tail_0047BDD0_008F7760(uint32_t a0);
uint32_t eh_handler_008F7768(uint32_t a1);
uint32_t tail_0048B170_008F7790(uint32_t a0);
uint32_t tail_0048B180_008F779D(uint32_t a0);
uint32_t tail_0047BDD0_008F77AA(uint32_t a0);
uint32_t tail_chandle_vtable_init_004864_008F77B8(uint32_t a0);
uint32_t tail_0047BDD0_008F77C6(uint32_t a0);
uint32_t tail_004B5D40_008F77D4(uint32_t a0);
uint32_t tail_0047BDD0_008F77E1(uint32_t a0);
uint32_t eh_handler_008F7818(uint32_t a1);
uint32_t tail_helper_num_get_0042a0d0_008F7840(uint32_t a0);
uint32_t eh_handler_008F7848(uint32_t a1);
uint32_t eh_handler_008F787A(uint32_t a1);
uint32_t tail_0047BDD0_008F78A0(uint32_t a0);
uint32_t tail_0047BDD0_008F78A8(uint32_t a0);
uint32_t tail_0047BDD0_008F78B0(uint32_t a0);
uint32_t tail_0047BDD0_008F78B8(uint32_t a0);
uint32_t eh_handler_008F78C0(uint32_t a1);
uint32_t tail_helper_num_get_0042a0d0_008F78E0(uint32_t a0);
uint32_t eh_handler_008F78E8(uint32_t a1);
uint32_t eh_handler_008F79BA(uint32_t a1);
uint32_t eh_handler_008F79F0(uint32_t a1);
uint32_t eh_handler_008F7A10(uint32_t a1);
uint32_t eh_handler_008F7A30(uint32_t a1);
uint32_t tail_textureplatformdependency__008F7A50(uint32_t a0);
uint32_t eh_handler_008F7A58(uint32_t a1);
uint32_t tail_rendertextureplatformdepen_008F7A80(uint32_t a0);
uint32_t eh_handler_008F7A88(uint32_t a1);
uint32_t eh_handler_008F7AC1(uint32_t a1);
uint32_t eh_handler_008F7AE0(uint32_t a1);
uint32_t tail_sprite_vtable_init_00889a5_008F7B00(uint32_t a0);
uint32_t eh_handler_008F7B0B(uint32_t a1);
uint32_t tail_008869C0_008F7B40(uint32_t a0);
uint32_t tail_0088F1D0_008F7B48(uint32_t a0);
uint32_t eh_handler_008F7B50(uint32_t a1);
uint32_t tail_0088F040_008F7B70(uint32_t a0);
uint32_t tail_00403840_008F7B7B(uint32_t a0);
uint32_t eh_handler_008F7B83(uint32_t a1);
uint32_t tail_spriteanimeplayer_vtable_i_008F7BA0(uint32_t a0);
uint32_t eh_handler_008F7BB5(uint32_t a1);
uint32_t tail_spriteanimeframeproducer_v_008F7BD0(uint32_t a0);
uint32_t tail_parameteraccessor_vtable_i_008F7BD8(uint32_t a0);
uint32_t tail_00886A70_008F7BE3(uint32_t a0);
uint32_t eh_handler_008F7BF9(uint32_t a1);
uint32_t tail_font_vtable_init_008922b0_008F7C20(uint32_t a0);
uint32_t tail_00403840_008F7C35(uint32_t a0);
uint32_t eh_handler_008F7C3D(uint32_t a1);
uint32_t eh_handler_008F7C6B(uint32_t a1);
uint32_t eh_handler_008F7C9B(uint32_t a1);
uint32_t tail_0085BC20_008F7CCB(uint32_t a0);
uint32_t eh_handler_008F7CD6(uint32_t a1);
uint32_t tail_tail_008494d0_00433f70_008F7D00(uint32_t a0);
uint32_t eh_handler_008F7D08(uint32_t a1);
uint32_t tail_mutex_vtable_init_0084bd70_008F7D3A(uint32_t a0);
uint32_t tail_00403840_008F7D45(uint32_t a0);
uint32_t eh_handler_008F7D4D(uint32_t a1);
uint32_t tail_clresource_vtable_init_004_008F7D70(uint32_t a0);
uint32_t eh_handler_008F7D78(uint32_t a1);
uint32_t tail_cltexture_vtable_init_0083_008F7DCF(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008F7E10(uint32_t a0);
uint32_t eh_handler_008F7E1E(uint32_t a1);
uint32_t tail_cltexture_vtable_init_0083_008F7E6F(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008F7EB0(uint32_t a0);
uint32_t eh_handler_008F7EBE(uint32_t a1);
uint32_t tail_std_string_dtor_008F7EE0(uint32_t a0);
uint32_t tail_thread_vtable_init_0085355_008F7EF6(uint32_t a0);
uint32_t eh_handler_008F7EFE(uint32_t a1);
uint32_t tail_std_string_dtor_008F7F2A(uint32_t a0);
uint32_t eh_handler_008F7F38(uint32_t a1);
uint32_t tail_chandle_vtable_init_004864_008F7F60(uint32_t a0);
uint32_t eh_handler_008F7F68(uint32_t a1);
uint32_t tail_basic_istream_vtable_init__008F7F90(uint32_t a0);
uint32_t eh_handler_008F7F9B(uint32_t a1);
uint32_t tail_00771BB0_008F7FC0(uint32_t a0);
uint32_t tail_00771BB0_008F7FC8(uint32_t a0);
uint32_t tail_00403840_008F7FD3(uint32_t a0);
uint32_t eh_handler_008F7FDB(uint32_t a1);
uint32_t tail_clsequencemenunetbase_vtab_008F8000(uint32_t a0);
uint32_t tail_00769710_008F8008(uint32_t a0);
uint32_t eh_handler_008F8013(uint32_t a1);
uint32_t tail_clsequencemenunetbase_vtab_008F8030(uint32_t a0);
uint32_t tail_00769710_008F8038(uint32_t a0);
uint32_t eh_handler_008F8043(uint32_t a1);
uint32_t tail_clsequencemenunetbase_vtab_008F8060(uint32_t a0);
uint32_t tail_00769710_008F8068(uint32_t a0);
uint32_t eh_handler_008F8073(uint32_t a1);
uint32_t tail_clsequencemenunetbase_vtab_008F8090(uint32_t a0);
uint32_t tail_00769710_008F8098(uint32_t a0);
uint32_t eh_handler_008F80A3(uint32_t a1);
uint32_t tail_clsequencemenunetbase_vtab_008F80C0(uint32_t a0);
uint32_t tail_00769710_008F80C8(uint32_t a0);
uint32_t eh_handler_008F80D3(uint32_t a1);
uint32_t tail_clsequencebase_vtable_init_008F80F0(uint32_t a0);
uint32_t tail_00769710_008F80F8(uint32_t a0);
uint32_t eh_handler_008F8103(uint32_t a1);
uint32_t tail_shared_ptr_decref_008F8120(uint32_t a0);
uint32_t tail_shared_ptr_decref_008F8128(uint32_t a0);
uint32_t tail_shared_ptr_decref_008F8133(uint32_t a0);
uint32_t tail_shared_ptr_decref_008F813E(uint32_t a0);
uint32_t eh_handler_008F8149(uint32_t a1);
uint32_t tail_clactor_vtable_init_00739c_008F8170(uint32_t a0);
uint32_t eh_handler_008F8178(uint32_t a1);
uint32_t tail_clactor_vtable_init_00739c_008F81A0(uint32_t a0);
uint32_t eh_handler_008F81A8(uint32_t a1);
uint32_t tail_clracemapspecialobject_vta_008F81D0(uint32_t a0);
uint32_t eh_handler_008F81F0(uint32_t a1);
uint32_t tail_clracemapspecialobject_vta_008F8210(uint32_t a0);
uint32_t eh_handler_008F8218(uint32_t a1);
uint32_t tail_clracemapspecialobject_vta_008F8240(uint32_t a0);
uint32_t eh_handler_008F8248(uint32_t a1);
uint32_t tail_clracemapspecialobject_vta_008F8270(uint32_t a0);
uint32_t eh_handler_008F828E(uint32_t a1);
uint32_t tail_clracemapspecialobject_vta_008F82B0(uint32_t a0);
uint32_t eh_handler_008F82B8(uint32_t a1);
uint32_t tail_clracemapspecialobject_vta_008F82E0(uint32_t a0);
uint32_t eh_handler_008F8300(uint32_t a1);
uint32_t tail_clracemapspecialobject_vta_008F8320(uint32_t a0);
uint32_t eh_handler_008F8328(uint32_t a1);
uint32_t tail_00723A70_008F8350(uint32_t a0);
uint32_t eh_handler_008F8358(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F8380(uint32_t a0);
uint32_t eh_handler_008F8388(uint32_t a1);
uint32_t tail_0042F9F0_008F83B0(uint32_t a0);
uint32_t eh_handler_008F83B8(uint32_t a1);
uint32_t eh_handler_008F83EB(uint32_t a1);
uint32_t eh_handler_008F842B(uint32_t a1);
uint32_t tail_clframehumanrival_vtable_i_008F8450(uint32_t a0);
uint32_t eh_handler_008F8458(uint32_t a1);
uint32_t tail_cldrawobj_vtable_init_0068_008F8480(uint32_t a0);
uint32_t eh_handler_008F8488(uint32_t a1);
uint32_t tail_cldrawobj_vtable_init_0068_008F84B0(uint32_t a0);
uint32_t eh_handler_008F84D0(uint32_t a1);
uint32_t tail_cldrawobj_vtable_init_0068_008F84F0(uint32_t a0);
uint32_t eh_handler_008F84F8(uint32_t a1);
uint32_t tail_cldrawobj_vtable_init_0068_008F8520(uint32_t a0);
uint32_t tail_cldriverpendulum_vtable_in_008F8528(uint32_t a0);
uint32_t eh_handler_008F8566(uint32_t a1);
uint32_t tail_cldrawobj_vtable_init_0068_008F8590(uint32_t a0);
uint32_t tail_cldriverpendulum_vtable_in_008F8598(uint32_t a0);
uint32_t eh_handler_008F85D6(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_008F8600(uint32_t a0);
uint32_t tail_cldrawlayerinterface_vtabl_008F8608(uint32_t a0);
uint32_t tail_004BA600_008F8613(uint32_t a0);
uint32_t tail_0064DEF0_008F8621(uint32_t a0);
uint32_t tail_0076A0A0_008F864C(uint32_t a0);
uint32_t eh_handler_008F866C(uint32_t a1);
uint32_t tail_clcaractitemreactions_vtab_008F8690(uint32_t a0);
uint32_t eh_handler_008F8698(uint32_t a1);
uint32_t tail_clcaractitemreactions_vtab_008F86C0(uint32_t a0);
uint32_t eh_handler_008F86C8(uint32_t a1);
uint32_t tail_clcaractitemreactions_vtab_008F86F0(uint32_t a0);
uint32_t eh_handler_008F86F8(uint32_t a1);
uint32_t eh_handler_008F872B(uint32_t a1);
uint32_t tail_clappcamerabase_vtable_ini_008F8750(uint32_t a0);
uint32_t eh_handler_008F8758(uint32_t a1);
uint32_t tail_std_string_dtor_008F8780(uint32_t a0);
uint32_t eh_handler_008F8788(uint32_t a1);
uint32_t eh_handler_008F87C6(uint32_t a1);
uint32_t eh_handler_008F8806(uint32_t a1);
uint32_t tail_basic_ostream_vtable_init__008F8830(uint32_t a0);
uint32_t eh_handler_008F883B(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_008F8860(uint32_t a0);
uint32_t tail_std_string_dtor_008F8868(uint32_t a0);
uint32_t eh_handler_008F8882(uint32_t a1);
uint32_t tail_arcadecredit_vtable_init_0_008F88A0(uint32_t a0);
uint32_t eh_handler_008F88B3(uint32_t a1);
uint32_t tail_handlebase_vtable_init_008_008F88D0(uint32_t a0);
uint32_t tail_tail_008494d0_00433f70_008F88D8(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008F88E3(uint32_t a0);
uint32_t tail_std_wstring_dtor_008F88EE(uint32_t a0);
uint32_t tail_std_string_dtor_008F88FC(uint32_t a0);
uint32_t eh_handler_008F890A(uint32_t a1);
uint32_t tail_memoryallocatorinterface_v_008F8930(uint32_t a0);
uint32_t tail_requestresourceinterface_v_008F8951(uint32_t a0);
uint32_t tail_memoryallocatorinterface_v_008F895C(uint32_t a0);
uint32_t tail_drawinfo_vtable_init_005f4_008F897D(uint32_t a0);
uint32_t tail_texture_vtable_init_008aae_008F898B(uint32_t a0);
uint32_t eh_handler_008F8999(uint32_t a1);
uint32_t tail_base_vtable_init_004c2b10_008F89C0(uint32_t a0);
uint32_t tail_base_vtable_init_004c20b0_008F89C8(uint32_t a0);
uint32_t eh_handler_008F89D0(uint32_t a1);
uint32_t tail_005E77D0_008F89F0(uint32_t a0);
uint32_t tail_0047BDD0_008F89FB(uint32_t a0);
uint32_t eh_handler_008F8A06(uint32_t a1);
uint32_t eh_handler_008F8A3B(uint32_t a1);
uint32_t tail_004BA600_008F8A60(uint32_t a0);
uint32_t tail_std_wstring_dtor_008F8A6B(uint32_t a0);
uint32_t eh_handler_008F8A79(uint32_t a1);
uint32_t tail_chandle_vtable_init_00487d_008F8AA0(uint32_t a0);
uint32_t tail_chandle_vtable_init_00487d_008F8AF1(uint32_t a0);
uint32_t tail_std_string_dtor_008F8AFF(uint32_t a0);
uint32_t eh_handler_008F8B25(uint32_t a1);
uint32_t tail_0048A960_008F8B40(uint32_t a0);
uint32_t eh_handler_008F8B48(uint32_t a1);
uint32_t tail_0048A960_008F8B70(uint32_t a0);
uint32_t eh_handler_008F8B78(uint32_t a1);
uint32_t tail_chandle_vtable_init_004864_008F8BD1(uint32_t a0);
uint32_t eh_handler_008F8BDF(uint32_t a1);
uint32_t eh_handler_008F8C00(uint32_t a1);
uint32_t tail_basic_ostream_vtable_init__008F8C3C(uint32_t a0);
uint32_t tail_basic_streambuf_vtable_ini_008F8C47(uint32_t a0);
uint32_t eh_handler_008F8C4F(uint32_t a1);
uint32_t eh_handler_008F8C81(uint32_t a1);
uint32_t tail_00403840_008F8CB7(uint32_t a0);
uint32_t tail_00403840_008F8CBF(uint32_t a0);
uint32_t eh_handler_008F8CC7(uint32_t a1);
uint32_t tail_0042F9F0_008F8CF0(uint32_t a0);
uint32_t tail_0042F9F0_008F8CF8(uint32_t a0);
uint32_t eh_handler_008F8D00(uint32_t a1);
uint32_t eh_handler_008F8D3B(uint32_t a1);
uint32_t eh_handler_008F8D60(uint32_t a1);
uint32_t tail_std_string_dtor_008F8D80(uint32_t a0);
uint32_t eh_handler_008F8D88(uint32_t a1);
uint32_t tail_cltexture_vtable_init_0083_008F8DB0(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008F8DBB(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008F8E1A(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008F8E28(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008F8EBD(uint32_t a0);
uint32_t tail_004275A0_008F8EE6(uint32_t a0);
uint32_t eh_handler_008F8EF4(uint32_t a1);
uint32_t tail_cltexture_vtable_init_0083_008F8F10(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008F8F1B(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008F8F7A(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008F8F88(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008F901D(uint32_t a0);
uint32_t eh_handler_008F902B(uint32_t a1);
uint32_t tail_cleffectbase_vtable_init_0_008F9050(uint32_t a0);
uint32_t eh_handler_008F9058(uint32_t a1);
uint32_t tail_cleffectbase_vtable_init_0_008F9080(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008F9088(uint32_t a0);
uint32_t eh_handler_008F9096(uint32_t a1);
uint32_t tail_cleffectbase_vtable_init_0_008F90C0(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008F90C8(uint32_t a0);
uint32_t eh_handler_008F90E1(uint32_t a1);
uint32_t tail_clresource_vtable_init_004_008F9100(uint32_t a0);
uint32_t eh_handler_008F910B(uint32_t a1);
uint32_t tail_0047BDD0_008F9140(uint32_t a0);
uint32_t tail_004141A0_008F9148(uint32_t a0);
uint32_t tail_0047BDD0_008F9150(uint32_t a0);
uint32_t eh_handler_008F9158(uint32_t a1);
uint32_t tail_0047BDD0_008F9196(uint32_t a0);
uint32_t tail_004141A0_008F91A4(uint32_t a0);
uint32_t tail_0047BDD0_008F91B1(uint32_t a0);
uint32_t tail_0047BDD0_008F91BF(uint32_t a0);
uint32_t tail_0047BDD0_008F91CD(uint32_t a0);
uint32_t tail_0047BDD0_008F91DB(uint32_t a0);
uint32_t eh_handler_008F91E9(uint32_t a1);
uint32_t tail_cltexture_vtable_init_0083_008F9210(uint32_t a0);
uint32_t eh_handler_008F921E(uint32_t a1);
uint32_t tail_cleffectbase_vtable_init_0_008F9240(uint32_t a0);
uint32_t eh_handler_008F9263(uint32_t a1);
uint32_t tail_0088D310_008F9280(uint32_t a0);
uint32_t eh_handler_008F9288(uint32_t a1);
uint32_t tail_rendertextureplatformdepen_008F92B0(uint32_t a0);
uint32_t eh_handler_008F92CE(uint32_t a1);
uint32_t tail_std_string_dtor_008F92F0(uint32_t a0);
uint32_t eh_handler_008F92F8(uint32_t a1);
uint32_t eh_handler_008F9320(uint32_t a1);
uint32_t tail_ret_stub_2_008F9340();
uint32_t tail_ret_stub_2_008F9345();
uint32_t eh_handler_008F934A(uint32_t a1);
uint32_t tail_ret_stub_2_008F9370();
uint32_t tail_ret_stub_2_008F9375();
uint32_t tail_ret_stub_2_008F937A();
uint32_t tail_ret_stub_2_008F937F();
uint32_t eh_handler_008F9384(uint32_t a1);
uint32_t eh_handler_008F93B1(uint32_t a1);
uint32_t tail_00485E10_008F93D0(uint32_t a0);
uint32_t eh_handler_008F93D8(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_008F9400(uint32_t a0);
uint32_t eh_handler_008F9408(uint32_t a1);
uint32_t tail_00890480_008F9430(uint32_t a0);
uint32_t tail_00403840_008F9438(uint32_t a0);
uint32_t eh_handler_008F9440(uint32_t a1);
uint32_t tail_spriteanimedrawobjectproce_008F9460(uint32_t a0);
uint32_t tail_00891160_008F9468(uint32_t a0);
uint32_t tail_00403840_008F9473(uint32_t a0);
uint32_t eh_handler_008F947B(uint32_t a1);
uint32_t tail_spriteanimedrawobjectproce_008F94A0(uint32_t a0);
uint32_t tail_00891160_008F94A8(uint32_t a0);
uint32_t tail_0047BDD0_008F94C0(uint32_t a0);
uint32_t tail_00890480_008F94CB(uint32_t a0);
uint32_t tail_00403840_008F94D3(uint32_t a0);
uint32_t eh_handler_008F94DB(uint32_t a1);
uint32_t tail_008869C0_008F950B(uint32_t a0);
uint32_t eh_handler_008F9513(uint32_t a1);
uint32_t tail_std_string_dtor_008F9530(uint32_t a0);
uint32_t eh_handler_008F9538(uint32_t a1);
uint32_t tail_cltexture_vtable_init_0083_008F9560(uint32_t a0);
uint32_t eh_handler_008F956B(uint32_t a1);
uint32_t tail_0047BDD0_008F9590(uint32_t a0);
uint32_t tail_004141A0_008F959E(uint32_t a0);
uint32_t tail_0047BDD0_008F95AB(uint32_t a0);
uint32_t tail_0047BDD0_008F95B9(uint32_t a0);
uint32_t eh_handler_008F95C7(uint32_t a1);
uint32_t eh_handler_008F9601(uint32_t a1);
uint32_t tail_00772A20_008F9620(uint32_t a0);
uint32_t tail_tail_00772970_00772910_008F9628(uint32_t a0);
uint32_t eh_handler_008F9630(uint32_t a1);
uint32_t tail_00772920_008F9660(uint32_t a0);
uint32_t eh_handler_008F9668(uint32_t a1);
uint32_t tail_00771BB0_008F9690(uint32_t a0);
uint32_t tail_00771BB0_008F9698(uint32_t a0);
uint32_t eh_handler_008F96A3(uint32_t a1);
uint32_t tail_clmeshbase_vtable_init_008_008F96C0(uint32_t a0);
uint32_t tail_0047BDD0_008F96C8(uint32_t a0);
uint32_t tail_0047BDD0_008F96D6(uint32_t a0);
uint32_t tail_0047BDD0_008F96E4(uint32_t a0);
uint32_t tail_0047BDD0_008F96F2(uint32_t a0);
uint32_t tail_0047BDD0_008F9700(uint32_t a0);
uint32_t tail_00865C90_008F970E(uint32_t a0);
uint32_t tail_0047BDD0_008F971C(uint32_t a0);
uint32_t tail_007CE190_008F972A(uint32_t a0);
uint32_t tail_0047BDD0_008F9737(uint32_t a0);
uint32_t tail_0047BDD0_008F9745(uint32_t a0);
uint32_t eh_handler_008F9753(uint32_t a1);
uint32_t eh_handler_008F9786(uint32_t a1);
uint32_t eh_handler_008F97C1(uint32_t a1);
uint32_t tail_004607B0_008F97E0(uint32_t a0);
uint32_t eh_handler_008F97E8(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008F9810(uint32_t a0);
uint32_t eh_handler_008F981B(uint32_t a1);
uint32_t tail_std_string_dtor_008F9850(uint32_t a0);
uint32_t eh_handler_008F9858(uint32_t a1);
uint32_t tail_basic_istream_vtable_init__008F989C(uint32_t a0);
uint32_t tail_basic_streambuf_vtable_ini_008F98A7(uint32_t a0);
uint32_t eh_handler_008F98AF(uint32_t a1);
uint32_t tail_std_string_dtor_008F98D0(uint32_t a0);
uint32_t eh_handler_008F98D8(uint32_t a1);
uint32_t tail_004BA600_008F9900(uint32_t a0);
uint32_t eh_handler_008F990B(uint32_t a1);
uint32_t tail_0084D1A0_008F9930(uint32_t a0);
uint32_t tail_007469F0_008F993B(uint32_t a0);
uint32_t eh_handler_008F9949(uint32_t a1);
uint32_t eh_handler_008F9983(uint32_t a1);
uint32_t tail_clmapobj_fceventaliengroup_008F99B0(uint32_t a0);
uint32_t eh_handler_008F99B8(uint32_t a1);
uint32_t tail_std_string_dtor_008F99E0(uint32_t a0);
uint32_t eh_handler_008F99EB(uint32_t a1);
uint32_t tail_std_string_dtor_008F9A10(uint32_t a0);
uint32_t eh_handler_008F9A1B(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_008F9A40(uint32_t a0);
uint32_t tail_std_string_dtor_008F9A48(uint32_t a0);
uint32_t eh_handler_008F9A53(uint32_t a1);
uint32_t eh_handler_008F9A8C(uint32_t a1);
uint32_t tail_clmakecarbase_vtable_init__008F9AC0(uint32_t a0);
uint32_t tail_std_string_dtor_008F9AC8(uint32_t a0);
uint32_t eh_handler_008F9AD6(uint32_t a1);
uint32_t eh_handler_008F9B0E(uint32_t a1);
uint32_t eh_handler_008F9B4B(uint32_t a1);
uint32_t eh_handler_008F9B8C(uint32_t a1);
uint32_t tail_basic_ostream_vtable_init__008F9BCC(uint32_t a0);
uint32_t tail_basic_streambuf_vtable_ini_008F9BD7(uint32_t a0);
uint32_t eh_handler_008F9BDF(uint32_t a1);
uint32_t tail_std_string_dtor_008F9C00(uint32_t a0);
uint32_t eh_handler_008F9C08(uint32_t a1);
uint32_t tail_std_string_dtor_008F9C30(uint32_t a0);
uint32_t eh_handler_008F9C38(uint32_t a1);
uint32_t tail_std_wstring_dtor_008F9C71(uint32_t a0);
uint32_t eh_handler_008F9C79(uint32_t a1);
uint32_t tail_std_wstring_dtor_008F9CAD(uint32_t a0);
uint32_t tail_005E7600_008F9CB5(uint32_t a0);
uint32_t eh_handler_008F9CBD(uint32_t a1);
uint32_t tail_004C1E70_008F9CF0(uint32_t a0);
uint32_t eh_handler_008F9CFD(uint32_t a1);
uint32_t tail_helper_num_get_0042a0d0_008F9D20(uint32_t a0);
uint32_t tail_std_string_dtor_008F9D28(uint32_t a0);
uint32_t tail_std_string_dtor_008F9D30(uint32_t a0);
uint32_t eh_handler_008F9D38(uint32_t a1);
uint32_t tail_basic_istream_vtable_init__008F9D8C(uint32_t a0);
uint32_t tail_basic_iostream_vtable_init_008F9D97(uint32_t a0);
uint32_t tail_basic_streambuf_vtable_ini_008F9DA2(uint32_t a0);
uint32_t eh_handler_008F9DAA(uint32_t a1);
uint32_t tail_0048A960_008F9DD0(uint32_t a0);
uint32_t eh_handler_008F9DD8(uint32_t a1);
uint32_t tail_0048A960_008F9E00(uint32_t a0);
uint32_t eh_handler_008F9E08(uint32_t a1);
uint32_t tail_0048A960_008F9E30(uint32_t a0);
uint32_t eh_handler_008F9E38(uint32_t a1);
uint32_t tail_0048A960_008F9E60(uint32_t a0);
uint32_t eh_handler_008F9E68(uint32_t a1);
uint32_t tail_0042F9F0_008F9E90(uint32_t a0);
uint32_t tail_0042F9F0_008F9E98(uint32_t a0);
uint32_t tail_0042F9F0_008F9EA0(uint32_t a0);
uint32_t eh_handler_008F9EA8(uint32_t a1);
uint32_t eh_handler_008F9EE1(uint32_t a1);
uint32_t eh_handler_008F9F00(uint32_t a1);
uint32_t tail_std_string_dtor_008F9F20(uint32_t a0);
uint32_t tail_std_string_dtor_008F9F2B(uint32_t a0);
uint32_t tail_std_string_dtor_008F9F36(uint32_t a0);
uint32_t tail_std_string_dtor_008F9F41(uint32_t a0);
uint32_t tail_std_string_dtor_008F9F4C(uint32_t a0);
uint32_t tail_std_string_dtor_008F9F57(uint32_t a0);
uint32_t tail_std_string_dtor_008F9F65(uint32_t a0);
uint32_t tail_std_string_dtor_008F9F73(uint32_t a0);
uint32_t eh_handler_008F9F81(uint32_t a1);
uint32_t tail_004BDFD0_008F9FA0(uint32_t a0);
uint32_t eh_handler_008F9FA8(uint32_t a1);
uint32_t tail_004BDFD0_008F9FD0(uint32_t a0);
uint32_t tail_helper_num_get_0042a0d0_008F9FE2(uint32_t a0);
uint32_t tail_004BDFD0_008F9FEA(uint32_t a0);
uint32_t eh_handler_008F9FF2(uint32_t a1);
uint32_t eh_handler_008FA021(uint32_t a1);
uint32_t tail_std_string_dtor_008FA040(uint32_t a0);
uint32_t tail_004607B0_008FA048(uint32_t a0);
uint32_t eh_handler_008FA050(uint32_t a1);
uint32_t tail_std_string_dtor_008FA080(uint32_t a0);
uint32_t tail_004607B0_008FA088(uint32_t a0);
uint32_t eh_handler_008FA090(uint32_t a1);
uint32_t tail_std_string_dtor_008FA0C0(uint32_t a0);
uint32_t tail_004607B0_008FA0C8(uint32_t a0);
uint32_t eh_handler_008FA0D0(uint32_t a1);
uint32_t tail_0042C1D0_008FA100(uint32_t a0);
uint32_t tail_0042C1F0_008FA108(uint32_t a0);
uint32_t eh_handler_008FA113(uint32_t a1);
uint32_t eh_handler_008FA130(uint32_t a1);
uint32_t tail_basic_streambuf_vtable_ini_008FA150(uint32_t a0);
uint32_t eh_handler_008FA158(uint32_t a1);
uint32_t tail_basic_istream_vtable_init__008FA19C(uint32_t a0);
uint32_t tail_basic_filebuf_vtable_init__008FA1A7(uint32_t a0);
uint32_t eh_handler_008FA1B2(uint32_t a1);
uint32_t tail_basic_istream_vtable_init__008FA1D0(uint32_t a0);
uint32_t eh_handler_008FA1DB(uint32_t a1);
uint32_t tail_cleffectbase_vtable_init_0_008FA200(uint32_t a0);
uint32_t tail_cleffectbase_vtable_init_0_008FA208(uint32_t a0);
uint32_t tail_cleffectbase_vtable_init_0_008FA210(uint32_t a0);
uint32_t tail_cleffectbase_vtable_init_0_008FA218(uint32_t a0);
uint32_t tail_cleffectbase_vtable_init_0_008FA220(uint32_t a0);
uint32_t tail_cleffectbase_vtable_init_0_008FA228(uint32_t a0);
uint32_t tail_cleffectbase_vtable_init_0_008FA230(uint32_t a0);
uint32_t tail_cleffectbase_vtable_init_0_008FA238(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA240(uint32_t a0);
uint32_t tail_clresource_vtable_init_004_008FA24B(uint32_t a0);
uint32_t eh_handler_008FA269(uint32_t a1);
uint32_t tail_cltexture_vtable_init_0083_008FA2A6(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA2B4(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA2C2(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA2D0(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA2DE(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA2EC(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA2FA(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA33E(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA34C(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA35A(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA368(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA3AC(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA3BA(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA3C8(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA3D6(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA3E4(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA3F2(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA400(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA40E(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA41C(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA42A(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA438(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA446(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA48A(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA498(uint32_t a0);
uint32_t eh_handler_008FA4C1(uint32_t a1);
uint32_t tail_cltexture_vtable_init_0083_008FA4F6(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA504(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA512(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA520(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA52E(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA53C(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA54A(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA58E(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA59C(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA5AA(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA5B8(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA5FC(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA60A(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA618(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA626(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA634(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA642(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA650(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA65E(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA66C(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA67A(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA688(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA696(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA6DA(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FA6E8(uint32_t a0);
uint32_t eh_handler_008FA73D(uint32_t a1);
uint32_t tail_cleffectbase_vtable_init_0_008FA770(uint32_t a0);
uint32_t eh_handler_008FA778(uint32_t a1);
uint32_t tail_0088D310_008FA7A0(uint32_t a0);
uint32_t eh_handler_008FA7A8(uint32_t a1);
uint32_t eh_handler_008FA7E1(uint32_t a1);
uint32_t eh_handler_008FA800(uint32_t a1);
uint32_t tail_std_string_dtor_008FA831(uint32_t a0);
uint32_t eh_handler_008FA839(uint32_t a1);
uint32_t tail_00485E10_008FA860(uint32_t a0);
uint32_t eh_handler_008FA879(uint32_t a1);
uint32_t tail_ret_stub_2_008FA8A0();
uint32_t eh_handler_008FA8A5(uint32_t a1);
uint32_t tail_std_string_dtor_008FA8C0(uint32_t a0);
uint32_t tail_std_string_dtor_008FA8C8(uint32_t a0);
uint32_t eh_handler_008FA8D0(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_008FA911(uint32_t a0);
uint32_t eh_handler_008FA919(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_008FA940(uint32_t a0);
uint32_t eh_handler_008FA948(uint32_t a1);
uint32_t tail_std_string_dtor_008FA970(uint32_t a0);
uint32_t tail_std_string_dtor_008FA978(uint32_t a0);
uint32_t tail_std_string_dtor_008FA980(uint32_t a0);
uint32_t eh_handler_008FA988(uint32_t a1);
uint32_t eh_handler_008FA9B0(uint32_t a1);
uint32_t tail_ios_base_vtable_init_004ba_008FA9D0(uint32_t a0);
uint32_t tail_std_string_dtor_008FA9DB(uint32_t a0);
uint32_t tail_std_string_dtor_008FA9E9(uint32_t a0);
uint32_t eh_handler_008FA9F7(uint32_t a1);
uint32_t tail_basic_ostream_vtable_init__008FAA3C(uint32_t a0);
uint32_t tail_basic_filebuf_vtable_init__008FAA47(uint32_t a0);
uint32_t eh_handler_008FAA52(uint32_t a1);
uint32_t tail_basic_ostream_vtable_init__008FAA70(uint32_t a0);
uint32_t eh_handler_008FAA7B(uint32_t a1);
uint32_t eh_handler_008FAAB1(uint32_t a1);
uint32_t eh_handler_008FAAE1(uint32_t a1);
uint32_t eh_handler_008FAB00(uint32_t a1);
uint32_t eh_handler_008FAB20(uint32_t a1);
uint32_t tail_00712320_008FAB40(uint32_t a0);
uint32_t eh_handler_008FAB48(uint32_t a1);
uint32_t tail_std_string_dtor_008FAB70(uint32_t a0);
uint32_t tail_std_string_dtor_008FAB78(uint32_t a0);
uint32_t eh_handler_008FAB80(uint32_t a1);
uint32_t tail_0077FA70_008FABB0(uint32_t a0);
uint32_t eh_handler_008FABBB(uint32_t a1);
uint32_t tail_std_string_dtor_008FABF0(uint32_t a0);
uint32_t eh_handler_008FABFB(uint32_t a1);
uint32_t tail_std_wstring_dtor_008FAC30(uint32_t a0);
uint32_t tail_std_wstring_dtor_008FAC38(uint32_t a0);
uint32_t eh_handler_008FAC40(uint32_t a1);
uint32_t tail_005F4C20_008FAC70(uint32_t a0);
uint32_t tail_std_string_dtor_008FAC89(uint32_t a0);
uint32_t eh_handler_008FAC91(uint32_t a1);
uint32_t tail_004BA600_008FACCD(uint32_t a0);
uint32_t tail_0072DA40_008FACDB(uint32_t a0);
uint32_t tail_007466D0_008FACE9(uint32_t a0);
uint32_t tail_004BA600_008FACF7(uint32_t a0);
uint32_t tail_004BA600_008FAD05(uint32_t a0);
uint32_t tail_0068DDF0_008FAD13(uint32_t a0);
uint32_t tail_cltiretrace_vtable_init_00_008FAD21(uint32_t a0);
uint32_t tail_cltiretracenml_vtable_init_008FAD2F(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FAD3D(uint32_t a0);
uint32_t tail_cltexture_vtable_init_0083_008FAD4B(uint32_t a0);
uint32_t tail_hitplane_vtable_init_0085b_008FADA1(uint32_t a0);
uint32_t eh_handler_008FADC5(uint32_t a1);
uint32_t eh_handler_008FADF3(uint32_t a1);
uint32_t eh_handler_008FAE41(uint32_t a1);
uint32_t eh_handler_008FAE60(uint32_t a1);
uint32_t eh_handler_008FAE91(uint32_t a1);
uint32_t eh_handler_008FAEB0(uint32_t a1);
uint32_t eh_handler_008FAEF2(uint32_t a1);
uint32_t eh_handler_008FAF10(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_008FAF30(uint32_t a0);
uint32_t tail_cldrawlayerinterface_vtabl_008FAF38(uint32_t a0);
uint32_t tail_006D32D0_008FAF43(uint32_t a0);
uint32_t tail_006D32D0_008FAF51(uint32_t a0);
uint32_t eh_handler_008FAF6E(uint32_t a1);
uint32_t tail_clitembase_vtable_init_006_008FAF90(uint32_t a0);
uint32_t eh_handler_008FAF98(uint32_t a1);
uint32_t eh_handler_008FAFE6(uint32_t a1);
uint32_t eh_handler_008FB021(uint32_t a1);
uint32_t eh_handler_008FB1C1(uint32_t a1);
uint32_t tail_basic_istream_vtable_init__008FB1FC(uint32_t a0);
uint32_t eh_handler_008FB207(uint32_t a1);
uint32_t eh_handler_008FB24C(uint32_t a1);
uint32_t eh_handler_008FB291(uint32_t a1);
uint32_t eh_handler_008FB2B0(uint32_t a1);
uint32_t tail_memoryallocatorinterface_v_008FB2D0(uint32_t a0);
uint32_t tail_requestresourceinterface_v_008FB2F1(uint32_t a0);
uint32_t tail_memoryallocatorinterface_v_008FB2FC(uint32_t a0);
uint32_t tail_drawinfo_vtable_init_005f4_008FB31D(uint32_t a0);
uint32_t tail_texture_vtable_init_008aae_008FB32B(uint32_t a0);
uint32_t tail_textureplatformdependency__008FB339(uint32_t a0);
uint32_t eh_handler_008FB341(uint32_t a1);
uint32_t tail_005E7240_008FB360(uint32_t a0);
uint32_t eh_handler_008FB368(uint32_t a1);
uint32_t tail_005E5040_008FB390(uint32_t a0);
uint32_t tail_0047BDD0_008FB39B(uint32_t a0);
uint32_t tail_0047BDD0_008FB3A9(uint32_t a0);
uint32_t tail_007CE190_008FB3B7(uint32_t a0);
uint32_t eh_handler_008FB3CF(uint32_t a1);
uint32_t eh_handler_008FB409(uint32_t a1);
uint32_t tail_004BDFD0_008FB430(uint32_t a0);
uint32_t tail_004BDFD0_008FB442(uint32_t a0);
uint32_t eh_handler_008FB44A(uint32_t a1);
uint32_t tail_004BDFD0_008FB470(uint32_t a0);
uint32_t tail_004BDFD0_008FB482(uint32_t a0);
uint32_t eh_handler_008FB48A(uint32_t a1);
uint32_t tail_helper_num_get_0042a0d0_008FB4B0(uint32_t a0);
uint32_t tail_std_string_dtor_008FB4B8(uint32_t a0);
uint32_t tail_std_string_dtor_008FB4C0(uint32_t a0);
uint32_t tail_std_string_dtor_008FB4C8(uint32_t a0);
uint32_t eh_handler_008FB4D0(uint32_t a1);
uint32_t tail_004BDFD0_008FB500(uint32_t a0);
uint32_t tail_helper_num_get_0042a0d0_008FB512(uint32_t a0);
uint32_t tail_004BDFD0_008FB51A(uint32_t a0);
uint32_t eh_handler_008FB522(uint32_t a1);
uint32_t tail_basic_istream_vtable_init__008FB55C(uint32_t a0);
uint32_t tail_basic_filebuf_vtable_init__008FB567(uint32_t a0);
uint32_t eh_handler_008FB572(uint32_t a1);
uint32_t tail_0048A960_008FB590(uint32_t a0);
uint32_t eh_handler_008FB598(uint32_t a1);
uint32_t eh_handler_008FB5D1(uint32_t a1);
uint32_t eh_handler_008FB601(uint32_t a1);
uint32_t eh_handler_008FB620(uint32_t a1);
uint32_t eh_handler_008FB662(uint32_t a1);
uint32_t tail_std_wstring_dtor_008FB680(uint32_t a0);
uint32_t tail_std_wstring_dtor_008FB688(uint32_t a0);
uint32_t tail_std_wstring_dtor_008FB690(uint32_t a0);
uint32_t eh_handler_008FB698(uint32_t a1);
uint32_t tail_basic_ostringstream_vtable_008FB6C0(uint32_t a0);
uint32_t eh_handler_008FB6E4(uint32_t a1);
uint32_t tail_004BDFD0_008FB710(uint32_t a0);
uint32_t tail_004BDFD0_008FB718(uint32_t a0);
uint32_t eh_handler_008FB720(uint32_t a1);
uint32_t tail_basic_istream_vtable_init__008FB740(uint32_t a0);
uint32_t eh_handler_008FB74B(uint32_t a1);
uint32_t eh_handler_008FB781(uint32_t a1);
uint32_t tail_0088D310_008FB7A0(uint32_t a0);
uint32_t eh_handler_008FB7A8(uint32_t a1);
uint32_t tail_0088D310_008FB7D0(uint32_t a0);
uint32_t eh_handler_008FB7D8(uint32_t a1);
uint32_t tail_memory_stream_vtable_init__008FB800(uint32_t a0);
uint32_t tail_memory_stream_vtable_init__008FB808(uint32_t a0);
uint32_t tail_std_string_dtor_008FB810(uint32_t a0);
uint32_t tail_std_string_dtor_008FB818(uint32_t a0);
uint32_t eh_handler_008FB820(uint32_t a1);
uint32_t tail_std_string_dtor_008FB850(uint32_t a0);
uint32_t tail_std_string_dtor_008FB858(uint32_t a0);
uint32_t eh_handler_008FB860(uint32_t a1);
uint32_t tail_std_string_dtor_008FB890(uint32_t a0);
uint32_t tail_std_string_dtor_008FB898(uint32_t a0);
uint32_t eh_handler_008FB8A0(uint32_t a1);
uint32_t eh_handler_008FB8E9(uint32_t a1);
uint32_t eh_handler_008FB910(uint32_t a1);
uint32_t tail_spriteanimeplayer_vtable_i_008FB930(uint32_t a0);
uint32_t tail_std_string_dtor_008FB938(uint32_t a0);
uint32_t tail_textureproducer_vtable_ini_008FB943(uint32_t a0);
uint32_t eh_handler_008FB94E(uint32_t a1);
uint32_t tail_spriteanimeframeproducer_v_008FB970(uint32_t a0);
uint32_t tail_parameteraccessor_vtable_i_008FB978(uint32_t a0);
uint32_t tail_0047BDD0_008FB983(uint32_t a0);
uint32_t tail_std_string_dtor_008FB98E(uint32_t a0);
uint32_t eh_handler_008FB996(uint32_t a1);
uint32_t tail_spriteanimeresourcepathpro_008FB9C0(uint32_t a0);
uint32_t tail_std_string_dtor_008FB9C8(uint32_t a0);
uint32_t tail_std_string_dtor_008FB9D3(uint32_t a0);
uint32_t tail_std_string_dtor_008FB9DE(uint32_t a0);
uint32_t tail_std_string_dtor_008FB9E9(uint32_t a0);
uint32_t eh_handler_008FB9F4(uint32_t a1);
uint32_t tail_008869C0_008FBA1B(uint32_t a0);
uint32_t tail_shared_ptr_decref_008FBA23(uint32_t a0);
uint32_t eh_handler_008FBA41(uint32_t a1);
uint32_t tail_std_string_dtor_008FBA60(uint32_t a0);
uint32_t tail_0047BDD0_008FBA68(uint32_t a0);
uint32_t eh_handler_008FBA73(uint32_t a1);
uint32_t tail_std_string_dtor_008FBA90(uint32_t a0);
uint32_t eh_handler_008FBA98(uint32_t a1);
uint32_t tail_00772A20_008FBAC0(uint32_t a0);
uint32_t tail_std_string_dtor_008FBAC8(uint32_t a0);
uint32_t eh_handler_008FBAD0(uint32_t a1);
uint32_t tail_std_string_dtor_008FBB00(uint32_t a0);
uint32_t tail_00772A20_008FBB08(uint32_t a0);
uint32_t eh_handler_008FBB10(uint32_t a1);
uint32_t tail_007729D0_008FBB40(uint32_t a0);
uint32_t eh_handler_008FBB48(uint32_t a1);
uint32_t tail_std_string_dtor_008FBB7E(uint32_t a0);
uint32_t tail_std_string_dtor_008FBB89(uint32_t a0);
uint32_t tail_std_string_dtor_008FBB94(uint32_t a0);
uint32_t tail_std_string_dtor_008FBB9F(uint32_t a0);
uint32_t tail_0042F9F0_008FBBAA(uint32_t a0);
uint32_t eh_handler_008FBBB5(uint32_t a1);
uint32_t tail_0042F9F0_008FBBF0(uint32_t a0);
uint32_t eh_handler_008FBBF8(uint32_t a1);
uint32_t tail_std_string_dtor_008FBC20(uint32_t a0);
uint32_t tail_std_string_dtor_008FBC28(uint32_t a0);
uint32_t eh_handler_008FBC33(uint32_t a1);
uint32_t tail_std_string_dtor_008FBC50(uint32_t a0);
uint32_t tail_std_string_dtor_008FBC58(uint32_t a0);
uint32_t tail_clfilesavesystem_vtable_in_008FBC63(uint32_t a0);
uint32_t eh_handler_008FBC6E(uint32_t a1);
uint32_t tail_mutex_vtable_init_0084bd70_008FBC90(uint32_t a0);
uint32_t tail_thread_vtable_init_0085355_008FBCA6(uint32_t a0);
uint32_t eh_handler_008FBCC7(uint32_t a1);
uint32_t tail_std_string_dtor_008FBCF0(uint32_t a0);
uint32_t eh_handler_008FBCF8(uint32_t a1);
uint32_t eh_handler_008FBD39(uint32_t a1);
uint32_t tail_0042F9F0_008FBD60(uint32_t a0);
uint32_t tail_std_string_dtor_008FBD68(uint32_t a0);
uint32_t tail_std_string_dtor_008FBD70(uint32_t a0);
uint32_t eh_handler_008FBD78(uint32_t a1);
uint32_t tail_0042F9F0_008FBDA0(uint32_t a0);
uint32_t tail_std_string_dtor_008FBDA8(uint32_t a0);
uint32_t tail_std_string_dtor_008FBDB0(uint32_t a0);
uint32_t eh_handler_008FBDB8(uint32_t a1);
uint32_t tail_std_string_dtor_008FBDE0(uint32_t a0);
uint32_t tail_std_string_dtor_008FBDEB(uint32_t a0);
uint32_t eh_handler_008FBDF3(uint32_t a1);
uint32_t tail_004BDFD0_008FBE20(uint32_t a0);
uint32_t tail_004BDFD0_008FBE28(uint32_t a0);
uint32_t eh_handler_008FBE30(uint32_t a1);
uint32_t tail_basic_ostream_vtable_init__008FBE50(uint32_t a0);
uint32_t eh_handler_008FBE5B(uint32_t a1);
uint32_t tail_004BDFD0_008FBE80(uint32_t a0);
uint32_t tail_004BDFD0_008FBE92(uint32_t a0);
uint32_t eh_handler_008FBE9A(uint32_t a1);
uint32_t tail_007729D0_008FBEC0(uint32_t a0);
uint32_t tail_std_string_dtor_008FBECB(uint32_t a0);
uint32_t eh_handler_008FBED6(uint32_t a1);
uint32_t tail_std_wstring_dtor_008FBF00(uint32_t a0);
uint32_t eh_handler_008FBF0B(uint32_t a1);
uint32_t tail_0046EDA0_008FBF40(uint32_t a0);
uint32_t eh_handler_008FBF4B(uint32_t a1);
uint32_t tail_0046EDA0_008FBF80(uint32_t a0);
uint32_t eh_handler_008FBF8B(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_008FBFC0(uint32_t a0);
uint32_t tail_std_string_dtor_008FBFCB(uint32_t a0);
uint32_t tail_0047BDD0_008FBFF4(uint32_t a0);
uint32_t eh_handler_008FC005(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_008FC030(uint32_t a0);
uint32_t tail_std_string_dtor_008FC038(uint32_t a0);
uint32_t eh_handler_008FC05B(uint32_t a1);
uint32_t tail_00713070_008FC080(uint32_t a0);
uint32_t tail_std_string_dtor_008FC08B(uint32_t a0);
uint32_t tail_std_string_dtor_008FC093(uint32_t a0);
uint32_t tail_std_string_dtor_008FC09B(uint32_t a0);
uint32_t tail_std_string_dtor_008FC0A3(uint32_t a0);
uint32_t eh_handler_008FC0AB(uint32_t a1);
uint32_t tail_std_string_dtor_008FC0E0(uint32_t a0);
uint32_t tail_00712320_008FC0E8(uint32_t a0);
uint32_t tail_std_string_dtor_008FC0F0(uint32_t a0);
uint32_t eh_handler_008FC0F8(uint32_t a1);
uint32_t tail_0047BDD0_008FC120(uint32_t a0);
uint32_t eh_handler_008FC128(uint32_t a1);
uint32_t tail_std_string_dtor_008FC150(uint32_t a0);
uint32_t eh_handler_008FC158(uint32_t a1);
uint32_t tail_0047BDD0_008FC180(uint32_t a0);
uint32_t eh_handler_008FC188(uint32_t a1);
uint32_t tail_0047BDD0_008FC1B0(uint32_t a0);
uint32_t tail_0047BDD0_008FC1B8(uint32_t a0);
uint32_t eh_handler_008FC1C0(uint32_t a1);
uint32_t tail_0047BDD0_008FC1F0(uint32_t a0);
uint32_t eh_handler_008FC1F8(uint32_t a1);
uint32_t tail_std_string_dtor_008FC220(uint32_t a0);
uint32_t eh_handler_008FC228(uint32_t a1);
uint32_t tail_006A0200_008FC250(uint32_t a0);
uint32_t eh_handler_008FC258(uint32_t a1);
uint32_t tail_std_string_dtor_008FC280(uint32_t a0);
uint32_t tail_std_string_dtor_008FC288(uint32_t a0);
uint32_t eh_handler_008FC290(uint32_t a1);
uint32_t tail_wstring_convert_vtable_ini_008FC2C0(uint32_t a0);
uint32_t tail_std_wstring_dtor_008FC2CB(uint32_t a0);
uint32_t tail_std_string_dtor_008FC2D3(uint32_t a0);
uint32_t eh_handler_008FC2DB(uint32_t a1);
uint32_t eh_handler_008FC310(uint32_t a1);
uint32_t eh_handler_008FC352(uint32_t a1);
uint32_t tail_0084D1A0_008FC370(uint32_t a0);
uint32_t eh_handler_008FC37B(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_008FC3A0(uint32_t a0);
uint32_t tail_std_string_dtor_008FC3A8(uint32_t a0);
uint32_t eh_handler_008FC3B3(uint32_t a1);
uint32_t tail_std_string_dtor_008FC3D0(uint32_t a0);
uint32_t eh_handler_008FC3DB(uint32_t a1);
uint32_t tail_std_string_dtor_008FC410(uint32_t a0);
uint32_t eh_handler_008FC41B(uint32_t a1);
uint32_t tail_std_string_dtor_008FC450(uint32_t a0);
uint32_t tail_std_string_dtor_008FC45B(uint32_t a0);
uint32_t tail_std_string_dtor_008FC463(uint32_t a0);
uint32_t eh_handler_008FC481(uint32_t a1);
uint32_t tail_tail_008494d0_00433f70_008FC4B0(uint32_t a0);
uint32_t eh_handler_008FC4B8(uint32_t a1);
uint32_t tail_00723A70_008FC4E0(uint32_t a0);
uint32_t eh_handler_008FC4E8(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_008FC510(uint32_t a0);
uint32_t eh_handler_008FC518(uint32_t a1);
uint32_t eh_handler_008FC559(uint32_t a1);
uint32_t tail_00712320_008FC580(uint32_t a0);
uint32_t tail_00713070_008FC588(uint32_t a0);
uint32_t eh_handler_008FC593(uint32_t a1);
uint32_t tail_std_string_dtor_008FC5B0(uint32_t a0);
uint32_t tail_std_string_dtor_008FC5BB(uint32_t a0);
uint32_t tail_std_string_dtor_008FC5C6(uint32_t a0);
uint32_t eh_handler_008FC5D1(uint32_t a1);
uint32_t tail_clitembase_vtable_init_006_008FC600(uint32_t a0);
uint32_t eh_handler_008FC608(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_008FC630(uint32_t a0);
uint32_t tail_cldrawlayerinterface_vtabl_008FC638(uint32_t a0);
uint32_t tail_std_string_dtor_008FC643(uint32_t a0);
uint32_t tail_006D32D0_008FC64E(uint32_t a0);
uint32_t tail_std_string_dtor_008FC65C(uint32_t a0);
uint32_t tail_006D32D0_008FC667(uint32_t a0);
uint32_t eh_handler_008FC6B0(uint32_t a1);
uint32_t tail_clitemput_vtable_init_006d_008FC6D0(uint32_t a0);
uint32_t eh_handler_008FC6F0(uint32_t a1);
uint32_t eh_handler_008FC731(uint32_t a1);
uint32_t tail_std_string_dtor_008FC760(uint32_t a0);
uint32_t eh_handler_008FC76B(uint32_t a1);
uint32_t tail_std_string_dtor_008FC7A0(uint32_t a0);
uint32_t tail_std_string_dtor_008FC7A8(uint32_t a0);
uint32_t eh_handler_008FC7B0(uint32_t a1);
uint32_t tail_std_string_dtor_008FC7E0(uint32_t a0);
uint32_t eh_handler_008FC7E8(uint32_t a1);
uint32_t tail_std_string_dtor_008FC810(uint32_t a0);
uint32_t tail_std_string_dtor_008FC818(uint32_t a0);
uint32_t tail_std_string_dtor_008FC820(uint32_t a0);
uint32_t eh_handler_008FC828(uint32_t a1);
uint32_t tail_std_string_dtor_008FC860(uint32_t a0);
uint32_t tail_std_wstring_dtor_008FC86B(uint32_t a0);
uint32_t tail_std_string_dtor_008FC876(uint32_t a0);
uint32_t eh_handler_008FC881(uint32_t a1);
uint32_t tail_004BDFD0_008FC8A0(uint32_t a0);
uint32_t tail_004BDFD0_008FC8B2(uint32_t a0);
uint32_t eh_handler_008FC8BA(uint32_t a1);
uint32_t tail_004BDFD0_008FC8E0(uint32_t a0);
uint32_t tail_helper_num_get_0042a0d0_008FC8F2(uint32_t a0);
uint32_t tail_004BDFD0_008FC8FA(uint32_t a0);
uint32_t eh_handler_008FC902(uint32_t a1);
uint32_t tail_m3dgmodelhandle_vtable_ini_008FC920(uint32_t a0);
uint32_t tail_tail_008494d0_00433f70_008FC928(uint32_t a0);
uint32_t tail_std_wstring_dtor_008FC933(uint32_t a0);
uint32_t eh_handler_008FC93E(uint32_t a1);
uint32_t eh_handler_008FC979(uint32_t a1);
uint32_t tail_handlebase_vtable_init_008_008FC9A0(uint32_t a0);
uint32_t tail_tail_008494d0_00433f70_008FC9A8(uint32_t a0);
uint32_t tail_std_wstring_dtor_008FC9B3(uint32_t a0);
uint32_t eh_handler_008FC9BE(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_008FC9E0(uint32_t a0);
uint32_t tail_std_string_dtor_008FC9E8(uint32_t a0);
uint32_t eh_handler_008FC9FE(uint32_t a1);
uint32_t tail_0047BDD0_008FCA20(uint32_t a0);
uint32_t tail_0047BDD0_008FCA2B(uint32_t a0);
uint32_t eh_handler_008FCA36(uint32_t a1);
uint32_t tail_005E5040_008FCA60(uint32_t a0);
uint32_t tail_0047BDD0_008FCA6B(uint32_t a0);
uint32_t tail_0047BDD0_008FCA79(uint32_t a0);
uint32_t tail_007CE190_008FCA87(uint32_t a0);
uint32_t eh_handler_008FCA94(uint32_t a1);
uint32_t tail_std_string_dtor_008FCAB0(uint32_t a0);
uint32_t tail_std_string_dtor_008FCAB8(uint32_t a0);
uint32_t tail_std_string_dtor_008FCAC0(uint32_t a0);
uint32_t eh_handler_008FCAC8(uint32_t a1);
uint32_t tail_std_string_dtor_008FCAF0(uint32_t a0);
uint32_t tail_ios_base_vtable_init_004ba_008FCAF8(uint32_t a0);
uint32_t tail_basic_iostream_vtable_init_008FCB1C(uint32_t a0);
uint32_t eh_handler_008FCB27(uint32_t a1);
uint32_t tail_chandle_vtable_init_00487d_008FCB50(uint32_t a0);
uint32_t tail_chandle_vtable_init_00487d_008FCBA1(uint32_t a0);
uint32_t tail_std_string_dtor_008FCBAF(uint32_t a0);
uint32_t eh_handler_008FCBD5(uint32_t a1);
uint32_t tail_004BDFD0_008FCBF0(uint32_t a0);
uint32_t tail_004BDFD0_008FCBF8(uint32_t a0);
uint32_t eh_handler_008FCC00(uint32_t a1);
uint32_t tail_basic_ifstream_vtable_init_008FCC20(uint32_t a0);
uint32_t tail_basic_istream_vtable_init__008FCC2B(uint32_t a0);
uint32_t tail_basic_filebuf_vtable_init__008FCC39(uint32_t a0);
uint32_t tail_ios_base_vtable_init_0042a_008FCC47(uint32_t a0);
uint32_t eh_handler_008FCC52(uint32_t a1);
uint32_t tail_std_string_dtor_008FCC80(uint32_t a0);
uint32_t eh_handler_008FCC99(uint32_t a1);
uint32_t eh_handler_008FCCEE(uint32_t a1);
uint32_t tail_std_wstring_dtor_008FCD10(uint32_t a0);
uint32_t tail_0047DEB0_008FCD18(uint32_t a0);
uint32_t eh_handler_008FCD20(uint32_t a1);
uint32_t tail_std_wstring_dtor_008FCD50(uint32_t a0);
uint32_t tail_std_wstring_dtor_008FCD58(uint32_t a0);
uint32_t tail_std_wstring_dtor_008FCD60(uint32_t a0);
uint32_t eh_handler_008FCD68(uint32_t a1);
uint32_t tail_std_string_dtor_008FCD90(uint32_t a0);
uint32_t tail_std_string_dtor_008FCD9B(uint32_t a0);
uint32_t eh_handler_008FCDA6(uint32_t a1);
uint32_t tail_basic_ostringstream_vtable_008FCDE0(uint32_t a0);
uint32_t eh_handler_008FCE04(uint32_t a1);
uint32_t tail_clijsonserializer_vtable_i_008FCE30(uint32_t a0);
uint32_t tail_0047BDD0_008FCE38(uint32_t a0);
uint32_t tail_0047BDD0_008FCE43(uint32_t a0);
uint32_t tail_0047BDD0_008FCE4E(uint32_t a0);
uint32_t tail_std_string_dtor_008FCE59(uint32_t a0);
uint32_t eh_handler_008FCE64(uint32_t a1);
uint32_t eh_handler_008FCE91(uint32_t a1);
uint32_t eh_handler_008FCEB0(uint32_t a1);
uint32_t tail_00469670_008FCF01(uint32_t a0);
uint32_t tail_std_string_dtor_008FCF0F(uint32_t a0);
uint32_t tail_std_wstring_dtor_008FCF1D(uint32_t a0);
uint32_t eh_handler_008FCF2B(uint32_t a1);
uint32_t tail_clfilesavesystem_vtable_in_008FCF50(uint32_t a0);
uint32_t tail_std_string_dtor_008FCF5B(uint32_t a0);
uint32_t tail_std_string_dtor_008FCF66(uint32_t a0);
uint32_t eh_handler_008FCF71(uint32_t a1);
uint32_t tail_std_wstring_dtor_008FCFBE(uint32_t a0);
uint32_t eh_handler_008FCFC9(uint32_t a1);
uint32_t tail_std_string_dtor_008FD000(uint32_t a0);
uint32_t eh_handler_008FD019(uint32_t a1);
uint32_t tail_std_wstring_dtor_008FD040(uint32_t a0);
uint32_t tail_std_wstring_dtor_008FD048(uint32_t a0);
uint32_t eh_handler_008FD050(uint32_t a1);
uint32_t eh_handler_008FD0B7(uint32_t a1);
uint32_t tail_0088D310_008FD0E0(uint32_t a0);
uint32_t eh_handler_008FD0E8(uint32_t a1);
uint32_t tail_0088D310_008FD110(uint32_t a0);
uint32_t eh_handler_008FD118(uint32_t a1);
uint32_t tail_00403730_008FD140(uint32_t a0);
uint32_t tail_00403790_008FD148(uint32_t a0);
uint32_t tail_0088D310_008FD150(uint32_t a0);
uint32_t tail_0088D310_008FD158(uint32_t a0);
uint32_t eh_handler_008FD160(uint32_t a1);
uint32_t tail_fileresource_vtable_init_0_008FD180(uint32_t a0);
uint32_t tail_00403840_008FD188(uint32_t a0);
uint32_t eh_handler_008FD190(uint32_t a1);
uint32_t tail_parameterproducer_vtable_i_008FD1B0(uint32_t a0);
uint32_t tail_00403840_008FD1B8(uint32_t a0);
uint32_t eh_handler_008FD1C0(uint32_t a1);
uint32_t tail_parameterproducer_vtable_i_008FD1E0(uint32_t a0);
uint32_t tail_00403840_008FD1E8(uint32_t a0);
uint32_t eh_handler_008FD1F0(uint32_t a1);
uint32_t tail_std_string_dtor_008FD210(uint32_t a0);
uint32_t tail_std_string_dtor_008FD218(uint32_t a0);
uint32_t tail_005F4C20_008FD220(uint32_t a0);
uint32_t eh_handler_008FD22B(uint32_t a1);
uint32_t tail_std_string_dtor_008FD260(uint32_t a0);
uint32_t tail_005F4C20_008FD268(uint32_t a0);
uint32_t eh_handler_008FD270(uint32_t a1);
uint32_t tail_std_string_dtor_008FD2A0(uint32_t a0);
uint32_t tail_std_string_dtor_008FD2A8(uint32_t a0);
uint32_t tail_std_string_dtor_008FD2B0(uint32_t a0);
uint32_t eh_handler_008FD2B8(uint32_t a1);
uint32_t tail_00403840_008FD2E0(uint32_t a0);
uint32_t eh_handler_008FD2E8(uint32_t a1);
uint32_t tail_00403840_008FD310(uint32_t a0);
uint32_t eh_handler_008FD318(uint32_t a1);
uint32_t eh_handler_008FD34B(uint32_t a1);
uint32_t tail_std_string_dtor_008FD370(uint32_t a0);
uint32_t eh_handler_008FD378(uint32_t a1);
uint32_t tail_008869C0_008FD3A0(uint32_t a0);
uint32_t tail_008869C0_008FD3C9(uint32_t a0);
uint32_t tail_008869C0_008FD3D1(uint32_t a0);
uint32_t eh_handler_008FD3D9(uint32_t a1);
uint32_t tail_fileresource_vtable_init_0_008FD400(uint32_t a0);
uint32_t tail_00886980_008FD408(uint32_t a0);
uint32_t tail_00403840_008FD413(uint32_t a0);
uint32_t eh_handler_008FD41B(uint32_t a1);
uint32_t tail_fileresource_vtable_init_0_008FD440(uint32_t a0);
uint32_t tail_shared_ptr_decref_008FD448(uint32_t a0);
uint32_t tail_00403840_008FD453(uint32_t a0);
uint32_t eh_handler_008FD45B(uint32_t a1);
uint32_t tail_0069B4C0_008FD480(uint32_t a0);
uint32_t eh_handler_008FD488(uint32_t a1);
uint32_t tail_0047BDD0_008FD4B0(uint32_t a0);
uint32_t tail_basic_ifstream_vtable_init_008FD4B8(uint32_t a0);
uint32_t eh_handler_008FD4C3(uint32_t a1);
uint32_t tail_004607B0_008FD4F0(uint32_t a0);
uint32_t eh_handler_008FD4F8(uint32_t a1);
uint32_t tail_std_string_dtor_008FD520(uint32_t a0);
uint32_t eh_handler_008FD52B(uint32_t a1);
uint32_t tail_std_string_dtor_008FD550(uint32_t a0);
uint32_t tail_std_string_dtor_008FD55B(uint32_t a0);
uint32_t tail_std_string_dtor_008FD566(uint32_t a0);
uint32_t tail_std_string_dtor_008FD571(uint32_t a0);
uint32_t tail_std_string_dtor_008FD57C(uint32_t a0);
uint32_t tail_std_string_dtor_008FD587(uint32_t a0);
uint32_t tail_std_string_dtor_008FD592(uint32_t a0);
uint32_t tail_std_string_dtor_008FD5B3(uint32_t a0);
uint32_t tail_std_string_dtor_008FD5BE(uint32_t a0);
uint32_t tail_std_string_dtor_008FD5C9(uint32_t a0);
uint32_t tail_std_string_dtor_008FD5D4(uint32_t a0);
uint32_t tail_std_string_dtor_008FD5DF(uint32_t a0);
uint32_t tail_std_string_dtor_008FD5EA(uint32_t a0);
uint32_t tail_std_string_dtor_008FD5F5(uint32_t a0);
uint32_t tail_std_string_dtor_008FD616(uint32_t a0);
uint32_t tail_std_string_dtor_008FD621(uint32_t a0);
uint32_t tail_std_string_dtor_008FD62C(uint32_t a0);
uint32_t tail_std_string_dtor_008FD637(uint32_t a0);
uint32_t tail_std_string_dtor_008FD642(uint32_t a0);
uint32_t tail_std_string_dtor_008FD64D(uint32_t a0);
uint32_t tail_std_string_dtor_008FD655(uint32_t a0);
uint32_t tail_basic_ofstream_vtable_init_008FD673(uint32_t a0);
uint32_t tail_basic_ofstream_vtable_init_008FD67E(uint32_t a0);
uint32_t tail_basic_ostream_vtable_init__008FD689(uint32_t a0);
uint32_t tail_basic_ostream_vtable_init__008FD697(uint32_t a0);
uint32_t tail_basic_ostream_vtable_init__008FD6A5(uint32_t a0);
uint32_t tail_basic_streambuf_vtable_ini_008FD6B3(uint32_t a0);
uint32_t tail_basic_ostream_vtable_init__008FD6BE(uint32_t a0);
uint32_t tail_basic_ostream_vtable_init__008FD6CC(uint32_t a0);
uint32_t tail_std_string_dtor_008FD6DA(uint32_t a0);
uint32_t tail_std_string_dtor_008FD6E5(uint32_t a0);
uint32_t tail_std_string_dtor_008FD6F0(uint32_t a0);
uint32_t tail_std_string_dtor_008FD6FB(uint32_t a0);
uint32_t tail_std_string_dtor_008FD706(uint32_t a0);
uint32_t tail_std_string_dtor_008FD711(uint32_t a0);
uint32_t tail_std_string_dtor_008FD71C(uint32_t a0);
uint32_t tail_std_string_dtor_008FD727(uint32_t a0);
uint32_t eh_handler_008FD732(uint32_t a1);
uint32_t tail_std_string_dtor_008FD760(uint32_t a0);
uint32_t tail_std_string_dtor_008FD76B(uint32_t a0);
uint32_t tail_std_string_dtor_008FD776(uint32_t a0);
uint32_t tail_std_string_dtor_008FD781(uint32_t a0);
uint32_t tail_std_string_dtor_008FD78C(uint32_t a0);
uint32_t tail_std_string_dtor_008FD797(uint32_t a0);
uint32_t tail_std_string_dtor_008FD7A2(uint32_t a0);
uint32_t tail_std_string_dtor_008FD7AD(uint32_t a0);
uint32_t tail_std_string_dtor_008FD7B8(uint32_t a0);
uint32_t tail_std_string_dtor_008FD7C3(uint32_t a0);
uint32_t tail_std_string_dtor_008FD7CE(uint32_t a0);
uint32_t tail_std_string_dtor_008FD7D9(uint32_t a0);
uint32_t tail_std_string_dtor_008FD7E4(uint32_t a0);
uint32_t tail_std_string_dtor_008FD7EF(uint32_t a0);
uint32_t tail_std_string_dtor_008FD7FA(uint32_t a0);
uint32_t tail_basic_ofstream_vtable_init_008FD81B(uint32_t a0);
uint32_t tail_basic_ofstream_vtable_init_008FD826(uint32_t a0);
uint32_t tail_basic_ostream_vtable_init__008FD831(uint32_t a0);
uint32_t tail_basic_ostream_vtable_init__008FD83F(uint32_t a0);
uint32_t tail_basic_ostream_vtable_init__008FD84D(uint32_t a0);
uint32_t tail_basic_streambuf_vtable_ini_008FD85B(uint32_t a0);
uint32_t tail_basic_ostream_vtable_init__008FD866(uint32_t a0);
uint32_t tail_basic_ostream_vtable_init__008FD874(uint32_t a0);
uint32_t eh_handler_008FD882(uint32_t a1);
uint32_t tail_std_string_dtor_008FD8B0(uint32_t a0);
uint32_t tail_std_string_dtor_008FD8B8(uint32_t a0);
uint32_t tail_std_string_dtor_008FD8C0(uint32_t a0);
uint32_t tail_std_string_dtor_008FD8CB(uint32_t a0);
uint32_t tail_std_string_dtor_008FD8D6(uint32_t a0);
uint32_t tail_std_string_dtor_008FD8E1(uint32_t a0);
uint32_t tail_std_string_dtor_008FD8EC(uint32_t a0);
uint32_t tail_std_string_dtor_008FD8F4(uint32_t a0);
uint32_t tail_std_string_dtor_008FD8FC(uint32_t a0);
uint32_t tail_std_string_dtor_008FD91A(uint32_t a0);
uint32_t eh_handler_008FD925(uint32_t a1);
uint32_t tail_std_string_dtor_008FD950(uint32_t a0);
uint32_t tail_std_string_dtor_008FD958(uint32_t a0);
uint32_t tail_std_string_dtor_008FD960(uint32_t a0);
uint32_t eh_handler_008FD968(uint32_t a1);
uint32_t tail_std_string_dtor_008FD990(uint32_t a0);
uint32_t tail_std_string_dtor_008FD99B(uint32_t a0);
uint32_t tail_std_string_dtor_008FD9A3(uint32_t a0);
uint32_t tail_std_string_dtor_008FD9AB(uint32_t a0);
uint32_t tail_basic_ifstream_vtable_init_008FD9B3(uint32_t a0);
uint32_t tail_std_string_dtor_008FD9BE(uint32_t a0);
uint32_t tail_basic_istream_vtable_init__008FD9C6(uint32_t a0);
uint32_t tail_basic_streambuf_vtable_ini_008FD9D4(uint32_t a0);
uint32_t tail_std_string_dtor_008FD9DF(uint32_t a0);
uint32_t tail_basic_istream_vtable_init__008FD9EA(uint32_t a0);
uint32_t tail_basic_streambuf_vtable_ini_008FD9F8(uint32_t a0);
uint32_t eh_handler_008FDA03(uint32_t a1);
uint32_t tail_std_string_dtor_008FDA30(uint32_t a0);
uint32_t eh_handler_008FDA3B(uint32_t a1);
uint32_t eh_handler_008FDA81(uint32_t a1);
uint32_t tail_tail_008494d0_00433f70_008FDAA0(uint32_t a0);
uint32_t tail_007729D0_008FDAA8(uint32_t a0);
uint32_t eh_handler_008FDABB(uint32_t a1);
uint32_t eh_handler_008FDAE0(uint32_t a1);
uint32_t tail_clfilesavesystem_vtable_in_008FDB10(uint32_t a0);
uint32_t tail_std_string_dtor_008FDB1B(uint32_t a0);
uint32_t tail_std_string_dtor_008FDB26(uint32_t a0);
uint32_t tail_std_string_dtor_008FDB31(uint32_t a0);
uint32_t tail_std_string_dtor_008FDB3C(uint32_t a0);
uint32_t eh_handler_008FDB47(uint32_t a1);
uint32_t tail_std_string_dtor_008FDB80(uint32_t a0);
uint32_t eh_handler_008FDB8B(uint32_t a1);
uint32_t tail_007655C0_008FDBC0();
uint32_t eh_handler_008FDBC5(uint32_t a1);
uint32_t tail_std_string_dtor_008FDBE0(uint32_t a0);
uint32_t tail_std_string_dtor_008FDBE8(uint32_t a0);
uint32_t tail_0047BDD0_008FDBF0(uint32_t a0);
uint32_t eh_handler_008FDBF8(uint32_t a1);
uint32_t tail_005F4C20_008FDC20(uint32_t a0);
uint32_t eh_handler_008FDC2B(uint32_t a1);
uint32_t tail_clfilesavesystem_vtable_in_008FDC60(uint32_t a0);
uint32_t tail_std_string_dtor_008FDC6B(uint32_t a0);
uint32_t tail_std_string_dtor_008FDC76(uint32_t a0);
uint32_t eh_handler_008FDC81(uint32_t a1);
uint32_t eh_handler_008FDE26(uint32_t a1);
uint32_t tail_ios_base_vtable_init_004ba_008FDE50(uint32_t a0);
uint32_t tail_std_string_dtor_008FDE5B(uint32_t a0);
uint32_t tail_std_string_dtor_008FDE63(uint32_t a0);
uint32_t tail_basic_iostream_vtable_init_008FDE6B(uint32_t a0);
uint32_t eh_handler_008FDE76(uint32_t a1);
uint32_t tail_std_string_dtor_008FDEA0(uint32_t a0);
uint32_t tail_std_string_dtor_008FDEA8(uint32_t a0);
uint32_t eh_handler_008FDEB0(uint32_t a1);
uint32_t tail_std_string_dtor_008FDEE0(uint32_t a0);
uint32_t tail_std_string_dtor_008FDEEB(uint32_t a0);
uint32_t tail_std_string_dtor_008FDEF3(uint32_t a0);
uint32_t tail_std_string_dtor_008FDEFB(uint32_t a0);
uint32_t eh_handler_008FDF03(uint32_t a1);
uint32_t tail_std_string_dtor_008FDF40(uint32_t a0);
uint32_t tail_std_string_dtor_008FDF61(uint32_t a0);
uint32_t tail_std_string_dtor_008FDF6C(uint32_t a0);
uint32_t tail_std_string_dtor_008FDF77(uint32_t a0);
uint32_t tail_std_string_dtor_008FDF98(uint32_t a0);
uint32_t tail_std_string_dtor_008FDFA3(uint32_t a0);
uint32_t eh_handler_008FDFAE(uint32_t a1);
uint32_t tail_std_string_dtor_008FDFE0(uint32_t a0);
uint32_t tail_std_string_dtor_008FDFE8(uint32_t a0);
uint32_t tail_std_string_dtor_008FDFF0(uint32_t a0);
uint32_t tail_std_string_dtor_008FE00B(uint32_t a0);
uint32_t tail_std_string_dtor_008FE016(uint32_t a0);
uint32_t eh_handler_008FE021(uint32_t a1);
uint32_t tail_std_string_dtor_008FE050(uint32_t a0);
uint32_t tail_std_string_dtor_008FE058(uint32_t a0);
uint32_t tail_std_string_dtor_008FE060(uint32_t a0);
uint32_t eh_handler_008FE09D(uint32_t a1);
uint32_t tail_std_string_dtor_008FE0D0(uint32_t a0);
uint32_t tail_std_string_dtor_008FE0DB(uint32_t a0);
uint32_t tail_std_string_dtor_008FE0E3(uint32_t a0);
uint32_t tail_std_string_dtor_008FE0EB(uint32_t a0);
uint32_t tail_std_string_dtor_008FE109(uint32_t a0);
uint32_t tail_std_string_dtor_008FE114(uint32_t a0);
uint32_t eh_handler_008FE11F(uint32_t a1);
uint32_t tail_std_string_dtor_008FE150(uint32_t a0);
uint32_t tail_std_string_dtor_008FE158(uint32_t a0);
uint32_t eh_handler_008FE160(uint32_t a1);
uint32_t tail_std_string_dtor_008FE190(uint32_t a0);
uint32_t tail_std_string_dtor_008FE198(uint32_t a0);
uint32_t eh_handler_008FE1DE(uint32_t a1);
uint32_t tail_std_string_dtor_008FE210(uint32_t a0);
uint32_t tail_std_string_dtor_008FE218(uint32_t a0);
uint32_t eh_handler_008FE220(uint32_t a1);
uint32_t tail_std_string_dtor_008FE250(uint32_t a0);
uint32_t tail_std_string_dtor_008FE258(uint32_t a0);
uint32_t tail_std_string_dtor_008FE260(uint32_t a0);
uint32_t eh_handler_008FE268(uint32_t a1);
uint32_t tail_std_string_dtor_008FE290(uint32_t a0);
uint32_t tail_std_string_dtor_008FE298(uint32_t a0);
uint32_t eh_handler_008FE2A0(uint32_t a1);
uint32_t tail_clitempowerup_vtable_init__008FE2C0(uint32_t a0);
uint32_t eh_handler_008FE2C8(uint32_t a1);
uint32_t tail_clitemrollup_vtable_init_0_008FE2F0(uint32_t a0);
uint32_t eh_handler_008FE2F8(uint32_t a1);
uint32_t tail_clitemrollup_vtable_init_0_008FE320(uint32_t a0);
uint32_t eh_handler_008FE328(uint32_t a1);
uint32_t tail_clitembase_vtable_init_006_008FE350(uint32_t a0);
uint32_t eh_handler_008FE358(uint32_t a1);
uint32_t tail_clitemfront_vtable_init_00_008FE380(uint32_t a0);
uint32_t eh_handler_008FE388(uint32_t a1);
uint32_t tail_clitempowerup_vtable_init__008FE3B0(uint32_t a0);
uint32_t eh_handler_008FE3B8(uint32_t a1);
uint32_t tail_clitempowerup_vtable_init__008FE3E0(uint32_t a0);
uint32_t eh_handler_008FE3E8(uint32_t a1);
uint32_t tail_clitemshot_vtable_init_006_008FE410(uint32_t a0);
uint32_t eh_handler_008FE418(uint32_t a1);
uint32_t tail_clitembase_vtable_init_006_008FE440(uint32_t a0);
uint32_t tail_std_string_dtor_008FE448(uint32_t a0);
uint32_t eh_handler_008FE453(uint32_t a1);
uint32_t tail_clitemput_vtable_init_006d_008FE470(uint32_t a0);
uint32_t eh_handler_008FE478(uint32_t a1);
uint32_t tail_0046F630_008FE4A0(uint32_t a0);
uint32_t tail_0046EDA0_008FE4A8(uint32_t a0);
uint32_t tail_005F4C20_008FE4B6(uint32_t a0);
uint32_t tail_005F4C20_008FE4C4(uint32_t a0);
uint32_t tail_006A0200_008FE4D2(uint32_t a0);
uint32_t tail_0047BDD0_008FE4E0(uint32_t a0);
uint32_t tail_0047BDD0_008FE4EE(uint32_t a0);
uint32_t tail_0047BDD0_008FE4FC(uint32_t a0);
uint32_t tail_0047BDD0_008FE50A(uint32_t a0);
uint32_t tail_0047BDD0_008FE518(uint32_t a0);
uint32_t tail_0047BDD0_008FE526(uint32_t a0);
uint32_t eh_handler_008FE534(uint32_t a1);
uint32_t eh_handler_008FE56E(uint32_t a1);
uint32_t tail_std_string_dtor_008FE5E4(uint32_t a0);
uint32_t tail_std_string_dtor_008FE5EF(uint32_t a0);
uint32_t tail_std_string_dtor_008FE5FA(uint32_t a0);
uint32_t tail_std_string_dtor_008FE605(uint32_t a0);
uint32_t eh_handler_008FE61E(uint32_t a1);
uint32_t tail_std_string_dtor_008FE650(uint32_t a0);
uint32_t tail_std_string_dtor_008FE658(uint32_t a0);
uint32_t tail_std_string_dtor_008FE660(uint32_t a0);
uint32_t tail_std_string_dtor_008FE668(uint32_t a0);
uint32_t tail_std_string_dtor_008FE670(uint32_t a0);
// Guest globals referenced by this group (image addresses).
extern EhFuncInfo g_ehFuncInfo_00A3DB28; // 0x00A3DB28
extern EhFuncInfo g_ehFuncInfo_00A3DB60; // 0x00A3DB60
extern EhFuncInfo g_ehFuncInfo_00A3DB90; // 0x00A3DB90
extern EhFuncInfo g_ehFuncInfo_00A3DBE0; // 0x00A3DBE0
extern EhFuncInfo g_ehFuncInfo_00A3DC10; // 0x00A3DC10
extern EhFuncInfo g_ehFuncInfo_00A3DC48; // 0x00A3DC48
extern EhFuncInfo g_ehFuncInfo_00A3DC88; // 0x00A3DC88
extern EhFuncInfo g_ehFuncInfo_00A3DCB8; // 0x00A3DCB8
extern EhFuncInfo g_ehFuncInfo_00A3DCE8; // 0x00A3DCE8
extern EhFuncInfo g_ehFuncInfo_00A3DD4C; // 0x00A3DD4C
extern EhFuncInfo g_ehFuncInfo_00A3DD90; // 0x00A3DD90
extern EhFuncInfo g_ehFuncInfo_00A3DDD0; // 0x00A3DDD0
extern EhFuncInfo g_ehFuncInfo_00A3DE38; // 0x00A3DE38
extern EhFuncInfo g_ehFuncInfo_00A3DE88; // 0x00A3DE88
extern EhFuncInfo g_ehFuncInfo_00A3DEE0; // 0x00A3DEE0
extern EhFuncInfo g_ehFuncInfo_00A3DF20; // 0x00A3DF20
extern EhFuncInfo g_ehFuncInfo_00A3DF60; // 0x00A3DF60
extern EhFuncInfo g_ehFuncInfo_00A3DFB0; // 0x00A3DFB0
extern EhFuncInfo g_ehFuncInfo_00A3DFF8; // 0x00A3DFF8
extern EhFuncInfo g_ehFuncInfo_00A3E040; // 0x00A3E040
extern EhFuncInfo g_ehFuncInfo_00A3E070; // 0x00A3E070
extern EhFuncInfo g_ehFuncInfo_00A3E0F8; // 0x00A3E0F8
extern EhFuncInfo g_ehFuncInfo_00A3E170; // 0x00A3E170
extern EhFuncInfo g_ehFuncInfo_00A3E1A0; // 0x00A3E1A0
extern EhFuncInfo g_ehFuncInfo_00A3E284; // 0x00A3E284
extern EhFuncInfo g_ehFuncInfo_00A3E2D0; // 0x00A3E2D0
extern EhFuncInfo g_ehFuncInfo_00A3E35C; // 0x00A3E35C
extern EhFuncInfo g_ehFuncInfo_00A3E3F4; // 0x00A3E3F4
extern EhFuncInfo g_ehFuncInfo_00A3E450; // 0x00A3E450
extern EhFuncInfo g_ehFuncInfo_00A3E498; // 0x00A3E498
extern EhFuncInfo g_ehFuncInfo_00A3E4F4; // 0x00A3E4F4
extern EhFuncInfo g_ehFuncInfo_00A3E54C; // 0x00A3E54C
extern EhFuncInfo g_ehFuncInfo_00A3E5A4; // 0x00A3E5A4
extern EhFuncInfo g_ehFuncInfo_00A3E5FC; // 0x00A3E5FC
extern EhFuncInfo g_ehFuncInfo_00A3E654; // 0x00A3E654
extern EhFuncInfo g_ehFuncInfo_00A3E6AC; // 0x00A3E6AC
extern EhFuncInfo g_ehFuncInfo_00A3E704; // 0x00A3E704
extern EhFuncInfo g_ehFuncInfo_00A3E75C; // 0x00A3E75C
extern EhFuncInfo g_ehFuncInfo_00A3E7B4; // 0x00A3E7B4
extern EhFuncInfo g_ehFuncInfo_00A3E80C; // 0x00A3E80C
extern EhFuncInfo g_ehFuncInfo_00A3E864; // 0x00A3E864
extern EhFuncInfo g_ehFuncInfo_00A3E8BC; // 0x00A3E8BC
extern EhFuncInfo g_ehFuncInfo_00A3E914; // 0x00A3E914
extern EhFuncInfo g_ehFuncInfo_00A3E96C; // 0x00A3E96C
extern EhFuncInfo g_ehFuncInfo_00A3E9C4; // 0x00A3E9C4
extern EhFuncInfo g_ehFuncInfo_00A3EA1C; // 0x00A3EA1C
extern EhFuncInfo g_ehFuncInfo_00A3EA74; // 0x00A3EA74
extern EhFuncInfo g_ehFuncInfo_00A3EACC; // 0x00A3EACC
extern EhFuncInfo g_ehFuncInfo_00A3EB24; // 0x00A3EB24
extern EhFuncInfo g_ehFuncInfo_00A3EB7C; // 0x00A3EB7C
extern EhFuncInfo g_ehFuncInfo_00A3EBD4; // 0x00A3EBD4
extern EhFuncInfo g_ehFuncInfo_00A3EC2C; // 0x00A3EC2C
extern EhFuncInfo g_ehFuncInfo_00A3EC84; // 0x00A3EC84
extern EhFuncInfo g_ehFuncInfo_00A3ECDC; // 0x00A3ECDC
extern EhFuncInfo g_ehFuncInfo_00A3ED34; // 0x00A3ED34
extern EhFuncInfo g_ehFuncInfo_00A3ED8C; // 0x00A3ED8C
extern EhFuncInfo g_ehFuncInfo_00A3EDE4; // 0x00A3EDE4
extern EhFuncInfo g_ehFuncInfo_00A3EE3C; // 0x00A3EE3C
extern EhFuncInfo g_ehFuncInfo_00A3EE94; // 0x00A3EE94
extern EhFuncInfo g_ehFuncInfo_00A3EEEC; // 0x00A3EEEC
extern EhFuncInfo g_ehFuncInfo_00A3EF44; // 0x00A3EF44
extern EhFuncInfo g_ehFuncInfo_00A3EF70; // 0x00A3EF70
extern EhFuncInfo g_ehFuncInfo_00A3EFA0; // 0x00A3EFA0
extern EhFuncInfo g_ehFuncInfo_00A3EFD0; // 0x00A3EFD0
extern EhFuncInfo g_ehFuncInfo_00A3F010; // 0x00A3F010
extern EhFuncInfo g_ehFuncInfo_00A3F0B0; // 0x00A3F0B0
extern EhFuncInfo g_ehFuncInfo_00A3F0E0; // 0x00A3F0E0
extern EhFuncInfo g_ehFuncInfo_00A3F120; // 0x00A3F120
extern EhFuncInfo g_ehFuncInfo_00A3F160; // 0x00A3F160
extern EhFuncInfo g_ehFuncInfo_00A3F1A0; // 0x00A3F1A0
extern EhFuncInfo g_ehFuncInfo_00A3F1D0; // 0x00A3F1D0
extern EhFuncInfo g_ehFuncInfo_00A3F210; // 0x00A3F210
extern EhFuncInfo g_ehFuncInfo_00A3F250; // 0x00A3F250
// Reconstructed functions.
uint32_t tail_std_string_dtor_008FE678(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FE683(uint32_t in_ebp);
uint32_t eh_handler_008FE68E(uint32_t record);
uint32_t eh_handler_008FE6D6(uint32_t record);
uint32_t tail_std_string_dtor_008FE700(uint32_t in_ebp);
uint32_t eh_handler_008FE70B(uint32_t record);
uint32_t tail_basic_ifstream_vtable_init_008FE740(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FE74B(uint32_t in_ebp);
uint32_t tail_0047BDD0_008FE756(uint32_t in_ebp);
uint32_t tail_basic_istream_vtable_init__008FE761(uint32_t in_ebp);
uint32_t tail_basic_istream_vtable_init__008FE76F(uint32_t in_ebp);
uint32_t eh_handler_008FE77D(uint32_t record);
uint32_t eh_handler_008FE7C3(uint32_t record);
uint32_t tail_std_string_dtor_008FE800(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FE808(uint32_t in_ebp);
uint32_t eh_handler_008FE810(uint32_t record);
uint32_t tail_std_string_dtor_008FE859(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FE861(uint32_t in_ebp);
uint32_t eh_handler_008FE869(uint32_t record);
uint32_t eh_handler_008FE89B(uint32_t record);
uint32_t eh_handler_008FE8CB(uint32_t record);
uint32_t tail_ios_base_vtable_init_004ba_008FE8F0(uint32_t in_ebp);
uint32_t eh_handler_008FE8FB(uint32_t record);
uint32_t tail_std_string_dtor_008FE920(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FE928(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FE930(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FE938(uint32_t in_ebp);
uint32_t eh_handler_008FE940(uint32_t record);
uint32_t tail_std_string_dtor_008FE970(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FE978(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FE980(uint32_t in_ebp);
uint32_t eh_handler_008FE988(uint32_t record);
uint32_t tail_std_wstring_dtor_008FE9B0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FE9B8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FE9C0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FE9C8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FE9D0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FE9D8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FE9E0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FE9E8(uint32_t in_ebp);
uint32_t eh_handler_008FE9F0(uint32_t record);
uint32_t tail_std_wstring_dtor_008FEA20(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEA28(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEA30(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEA38(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEA40(uint32_t in_ebp);
uint32_t eh_handler_008FEA48(uint32_t record);
uint32_t tail_std_string_dtor_008FEA70(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEA7B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEA83(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEA8B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEA93(uint32_t in_ebp);
uint32_t eh_handler_008FEA9B(uint32_t record);
uint32_t tail_std_string_dtor_008FEAD0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEAD8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEAE0(uint32_t in_ebp);
uint32_t eh_handler_008FEAE8(uint32_t record);
uint32_t tail_std_string_dtor_008FEB10(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEB18(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEB20(uint32_t in_ebp);
uint32_t eh_handler_008FEB28(uint32_t record);
uint32_t tail_std_string_dtor_008FEB50(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEB58(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEB60(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEB68(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEB70(uint32_t in_ebp);
uint32_t eh_handler_008FEB78(uint32_t record);
uint32_t tail_std_string_dtor_008FEBA0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEBA8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEBB0(uint32_t in_ebp);
uint32_t tail_framebufferplatformdepende_008FEBB8(uint32_t in_ebp);
uint32_t eh_handler_008FEBC0(uint32_t record);
uint32_t tail_std_string_dtor_008FEBF0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEBF8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEC00(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEC08(uint32_t in_ebp);
uint32_t eh_handler_008FEC10(uint32_t record);
uint32_t tail_std_wstring_dtor_008FEC40(uint32_t in_ebp);
uint32_t eh_handler_008FEC48(uint32_t record);
uint32_t tail_std_wstring_dtor_008FEC70(uint32_t in_ebp);
uint32_t tail_std_wstring_dtor_008FEC78(uint32_t in_ebp);
uint32_t tail_std_wstring_dtor_008FEC83(uint32_t in_ebp);
uint32_t tail_std_wstring_dtor_008FEC99(uint32_t in_ebp);
uint32_t tail_std_wstring_dtor_008FECA1(uint32_t in_ebp);
uint32_t tail_std_wstring_dtor_008FECAC(uint32_t in_ebp);
uint32_t tail_std_wstring_dtor_008FECB7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FECBF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FECCA(uint32_t in_ebp);
uint32_t eh_handler_008FECD5(uint32_t record);
uint32_t tail_std_wstring_dtor_008FED00(uint32_t in_ebp);
uint32_t tail_std_wstring_dtor_008FED08(uint32_t in_ebp);
uint32_t tail_std_wstring_dtor_008FED13(uint32_t in_ebp);
uint32_t tail_std_wstring_dtor_008FED29(uint32_t in_ebp);
uint32_t tail_std_wstring_dtor_008FED31(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FED39(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FED44(uint32_t in_ebp);
uint32_t eh_handler_008FED4F(uint32_t record);
uint32_t tail_std_wstring_dtor_008FED80(uint32_t in_ebp);
uint32_t eh_handler_008FED88(uint32_t record);
uint32_t tail_std_string_dtor_008FEDB0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEDB8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEDC3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEDCB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEDD3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEDDB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEDE6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEDF1(uint32_t in_ebp);
uint32_t tail_basic_ifstream_vtable_init_008FEDF9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEE04(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEE0C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEE17(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEE22(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEE2D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEE38(uint32_t in_ebp);
uint32_t eh_handler_008FEE40(uint32_t record);
uint32_t tail_tail_008494d0_00433f70_008FEE70(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEE78(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEE83(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEE8B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEE93(uint32_t in_ebp);
uint32_t eh_handler_008FEE9B(uint32_t record);
uint32_t tail_std_string_dtor_008FEEC0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEEC8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEED0(uint32_t in_ebp);
uint32_t tail_basic_ifstream_vtable_init_008FEED8(uint32_t in_ebp);
uint32_t eh_handler_008FEEE3(uint32_t record);
uint32_t tail_std_string_dtor_008FEF10(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEF18(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEF20(uint32_t in_ebp);
uint32_t tail_basic_ifstream_vtable_init_008FEF28(uint32_t in_ebp);
uint32_t tail_basic_istream_vtable_init__008FEF33(uint32_t in_ebp);
uint32_t tail_basic_streambuf_vtable_ini_008FEF41(uint32_t in_ebp);
uint32_t eh_handler_008FEF4C(uint32_t record);
uint32_t tail_tail_008494d0_00433f70_008FEF80(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEF99(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEFA7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEFAF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEFB7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FEFBF(uint32_t in_ebp);
uint32_t eh_handler_008FEFC7(uint32_t record);
uint32_t tail_0047BDD0_008FEFFD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FF008(uint32_t in_ebp);
uint32_t eh_handler_008FF021(uint32_t record);
uint32_t eh_handler_008FF050(uint32_t record);
uint32_t eh_handler_008FF080(uint32_t record);
uint32_t eh_handler_008FF0B0(uint32_t record);
uint32_t eh_handler_008FF0E0(uint32_t record);
uint32_t eh_handler_008FF110(uint32_t record);
uint32_t eh_handler_008FF140(uint32_t record);
uint32_t eh_handler_008FF170(uint32_t record);
uint32_t eh_handler_008FF1A0(uint32_t record);
uint32_t eh_handler_008FF1D0(uint32_t record);
uint32_t eh_handler_008FF200(uint32_t record);
uint32_t eh_handler_008FF230(uint32_t record);
uint32_t eh_handler_008FF260(uint32_t record);
uint32_t eh_handler_008FF290(uint32_t record);
uint32_t eh_handler_008FF2C0(uint32_t record);
uint32_t eh_handler_008FF2F0(uint32_t record);
uint32_t eh_handler_008FF320(uint32_t record);
uint32_t eh_handler_008FF350(uint32_t record);
uint32_t eh_handler_008FF380(uint32_t record);
uint32_t eh_handler_008FF3B0(uint32_t record);
uint32_t eh_handler_008FF3E0(uint32_t record);
uint32_t eh_handler_008FF410(uint32_t record);
uint32_t eh_handler_008FF440(uint32_t record);
uint32_t eh_handler_008FF470(uint32_t record);
uint32_t eh_handler_008FF4A0(uint32_t record);
uint32_t eh_handler_008FF4D0(uint32_t record);
uint32_t eh_handler_008FF500(uint32_t record);
uint32_t eh_handler_008FF530(uint32_t record);
uint32_t eh_handler_008FF560(uint32_t record);
uint32_t eh_handler_008FF590(uint32_t record);
uint32_t eh_handler_008FF5C0(uint32_t record);
uint32_t eh_handler_008FF5F0(uint32_t record);
uint32_t tail_00482D30_008FF620(uint32_t in_ebp);
uint32_t eh_handler_008FF628(uint32_t record);
uint32_t tail_std_wstring_dtor_008FF650(uint32_t in_ebp);
uint32_t eh_handler_008FF658(uint32_t record);
uint32_t tail_std_string_dtor_008FF680(uint32_t in_ebp);
uint32_t eh_handler_008FF688(uint32_t record);
uint32_t tail_clfilesavesystem_vtable_in_008FF6B0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FF6BB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FF6C6(uint32_t in_ebp);
uint32_t eh_handler_008FF6D1(uint32_t record);
uint32_t tail_clijsonserializer_vtable_i_008FF700(uint32_t in_ebp);
uint32_t tail_00470410_008FF708(uint32_t in_ebp);
uint32_t tail_0047BDD0_008FF713(uint32_t in_ebp);
uint32_t tail_0047BDD0_008FF721(uint32_t in_ebp);
uint32_t tail_0047BDD0_008FF72F(uint32_t in_ebp);
uint32_t tail_0046EDA0_008FF73D(uint32_t in_ebp);
uint32_t tail_0047CB60_008FF74B(uint32_t in_ebp);
uint32_t tail_0047B660_008FF759(uint32_t in_ebp);
uint32_t tail_005F4C20_008FF767(uint32_t in_ebp);
uint32_t tail_0047BDD0_008FF775(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FF783(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FF791(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FF79F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FF7AD(uint32_t in_ebp);
uint32_t tail_005F4C20_008FF7BB(uint32_t in_ebp);
uint32_t eh_handler_008FF7C9(uint32_t record);
uint32_t tail_std_string_dtor_008FF7F0(uint32_t in_ebp);
uint32_t eh_handler_008FF7F8(uint32_t record);
uint32_t tail_clfilesavesystem_vtable_in_008FF820(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FF82B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FF836(uint32_t in_ebp);
uint32_t eh_handler_008FF841(uint32_t record);
uint32_t tail_std_string_dtor_008FF892(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FF89D(uint32_t in_ebp);
uint32_t eh_handler_008FF8A8(uint32_t record);
uint32_t tail_std_wstring_dtor_008FF8D0(uint32_t in_ebp);
uint32_t tail_std_wstring_dtor_008FF8FA(uint32_t in_ebp);
uint32_t eh_handler_008FF902(uint32_t record);
uint32_t tail_std_string_dtor_008FF930(uint32_t in_ebp);
uint32_t eh_handler_008FF93B(uint32_t record);
uint32_t tail_clfilesavesystem_vtable_in_008FF970(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FF97B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FF986(uint32_t in_ebp);
uint32_t eh_handler_008FF991(uint32_t record);
uint32_t tail_clfilesavesystem_vtable_in_008FF9C0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FF9CB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FF9D6(uint32_t in_ebp);
uint32_t eh_handler_008FF9E1(uint32_t record);
uint32_t tail_std_string_dtor_008FFA10(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFA1B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFA26(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFA31(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFA3C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFA47(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFA52(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFA5D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFA68(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFA73(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFA7E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFA89(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFA94(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFA9F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFAAA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFAB5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFAC0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFACB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFAD6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFAE1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFAEC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFAF7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFB02(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFB0D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFB18(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFB23(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFB2E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFB39(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFB44(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFB4F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFB5A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFB65(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFB70(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFB7B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFB86(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFB91(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFB9C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFBA7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFBB2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFBBD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFBC8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFBD3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFBDE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFBE9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFBF4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFBFF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFC0A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFC15(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFC20(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFC2B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFC36(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFC41(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFC4C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFC57(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFC62(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFC6D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFC78(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFC83(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFC8E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFC99(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFCA4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFCAF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFCBA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFCC5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFCD0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFCDB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFCE6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFCF1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFCFC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFD07(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFD12(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFD1D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFD28(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFD33(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFD3E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFD49(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFD54(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFD5F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFD6A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFD75(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFD80(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFD8B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFD96(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFDA1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFDAC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFDB7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFDC2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFDCD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFDD8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFDE3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFDEE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFDF9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFE04(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFE0F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFE1A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFE25(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFE30(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFE3B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFE46(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFE51(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFE5C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFE67(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFE72(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFE7D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFE88(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFE93(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFE9E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFEA9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFEB4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFEBF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFECA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFED5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFEE0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFEEB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFEF6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFF01(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFF0C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFF17(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFF22(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFF2D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFF38(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFF43(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFF4E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFF59(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFF64(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFF6F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFF7A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFF85(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFF90(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFF9B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFFA6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFFB1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFFBC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFFC7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFFD2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFFDD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFFE8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFFF3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_008FFFFE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900009(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900014(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090001F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090002A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900035(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900040(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090004B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900056(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900061(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090006C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900077(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900082(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900088(uint32_t self);
uint32_t tail_std_string_dtor_0090008D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900098(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009000A3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009000A9(uint32_t self);
uint32_t tail_std_string_dtor_009000AE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009000B9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009000C4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009000CF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009000DA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009000E5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009000F0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009000FB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900106(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900111(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090011C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900127(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900132(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090013D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900148(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900153(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090015E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900169(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900174(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090017F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090018A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900195(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009001A0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009001AB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009001B6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009001C1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009001CC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009001D7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009001E2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009001ED(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009001F8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900203(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090020E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900219(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900224(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090022F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090023A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900245(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900250(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090025B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900266(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900271(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090027C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900287(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900292(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090029D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009002A8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009002B3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009002BE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009002C9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009002D4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009002DF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009002EA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009002F5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900300(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090030B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900316(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900321(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090032C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900337(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900342(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090034D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900358(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900363(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090036E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900379(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900384(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090038F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090039A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009003A5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009003B0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009003BB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009003C6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009003D1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009003DC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009003E7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009003F2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009003FD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900408(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900413(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090041E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900429(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900434(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090043F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090044A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900455(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900460(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090046B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900476(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900481(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090048C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900497(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009004A2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009004AD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009004B8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009004C3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009004CE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009004D9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009004E4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009004EF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009004FA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900505(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900510(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090051B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900526(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900531(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090053C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900547(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900552(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090055D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900568(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900573(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090057E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900589(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900594(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090059F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009005AA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009005B5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009005C0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009005CB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009005D6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009005E1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009005EC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009005F7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900602(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090060D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900618(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900623(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090062E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900639(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900644(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090064F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090065A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900665(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900670(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090067B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900686(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900691(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090069C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009006A7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009006B2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009006BD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009006C8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009006D3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009006DE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009006E9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009006F4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009006FF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090070A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900715(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900720(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090072B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900736(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900741(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090074C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900757(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900762(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090076D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900778(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900783(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090078E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900799(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009007A4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009007AF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009007BA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009007C5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009007D0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009007DB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009007E6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009007F1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009007FC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900807(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900812(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090081D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900828(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900833(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090083E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900849(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900854(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090085F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090086A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900875(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900880(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090088B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900896(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009008A1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009008AC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009008B7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009008C2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009008CD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009008D8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009008E3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009008EE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009008F9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900904(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090090F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090091A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900925(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900930(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090093B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900946(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900951(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090095C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900967(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900972(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090097D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900988(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900993(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090099E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009009A9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009009B4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009009BF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009009CA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009009D5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009009E0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009009EB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009009F6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900A01(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900A0C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900A17(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900A22(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900A2D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900A38(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900A43(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900A4E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900A59(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900A64(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900A6F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900A7A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900A85(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900A90(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900A9B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900AA6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900AB1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900ABC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900AC7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900AD2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900ADD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900AE8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900AF3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900AFE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900B09(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900B14(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900B1F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900B2A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900B35(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900B40(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900B4B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900B56(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900B61(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900B6C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900B77(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900B82(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900B8D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900B98(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900BA3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900BAE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900BB9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900BC4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900BCF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900BDA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900BE5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900BF0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900BFB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900C06(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900C11(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900C1C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900C27(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900C32(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900C3D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900C48(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900C53(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900C5E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900C69(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900C74(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900C7F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900C8A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900C95(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900CA0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900CAB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900CB6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900CC1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900CCC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900CD7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900CE2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900CED(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900CF8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900D03(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900D0E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900D19(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900D24(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900D2F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900D3A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900D45(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900D50(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900D5B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900D66(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900D71(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900D7C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900D87(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900D92(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900D9D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900DA8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900DB3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900DBE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900DC9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900DD4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900DDF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900DEA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900DF5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900E00(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900E0B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900E16(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900E21(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900E2C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900E37(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900E42(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900E4D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900E58(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900E63(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900E6E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900E79(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900E84(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900E8F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900E9A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900EA5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900EB0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900EBB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900EC6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900ED1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900EDC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900EE7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900EF2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900EFD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900F08(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900F13(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900F1E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900F29(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900F34(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900F3F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900F4A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900F55(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900F60(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900F6B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900F76(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900F81(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900F8C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900F97(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900FA2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900FAD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900FB8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900FC3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900FCE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900FD9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900FE4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900FEF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00900FFA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901005(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901010(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090101B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901026(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901031(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090103C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901047(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901052(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090105D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901068(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901073(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090107E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901089(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901094(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090109F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009010AA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009010B5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009010C0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009010CB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009010D6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009010E1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009010EC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009010F7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901102(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090110D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901118(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901123(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090112E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901139(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901144(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090114F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090115A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901165(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901170(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090117B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901186(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901191(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090119C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009011A7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009011B2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009011BD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009011C8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009011D3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009011DE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009011E9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009011F4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009011FF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090120A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901215(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901220(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090122B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901236(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901241(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090124C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901257(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901262(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090126D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901278(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901283(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090128E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901299(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009012A4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009012AF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009012BA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009012C5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009012D0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009012DB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009012E6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009012F1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009012FC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901307(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901312(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090131D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901328(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901333(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090133E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901349(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901354(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090135F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090136A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901375(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901380(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090138B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901396(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009013A1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009013AC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009013B7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009013C2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009013CD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009013D8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009013E3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009013EE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009013F9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901404(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090140F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090141A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901425(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901430(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090143B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901446(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901451(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090145C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901467(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901472(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090147D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901488(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901493(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090149E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009014A9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009014B4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009014BF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009014CA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009014D5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009014E0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009014EB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009014F6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901501(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090150C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901517(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901522(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090152D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901538(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901543(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090154E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901559(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901564(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090156F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090157A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901585(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901590(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090159B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009015A6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009015B1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009015BC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009015C7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009015D2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009015DD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009015E8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009015F3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009015FE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901609(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901614(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090161F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090162A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901635(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901640(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090164B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901656(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901661(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090166C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901677(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901682(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090168D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901698(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009016A3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009016AE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009016B9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009016C4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009016CF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009016DA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009016E5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009016F0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009016FB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901706(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901711(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090171C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901727(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901732(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090173D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901748(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901753(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090175E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901769(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901774(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090177F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090178A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901795(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009017A0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009017AB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009017B6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009017C1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009017CC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009017D7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009017E2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009017ED(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009017F8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901803(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090180E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901819(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901824(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090182F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090183A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901845(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901850(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090185B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901866(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901871(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090187C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901887(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901892(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090189D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009018A8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009018B3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009018BE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009018C9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009018D4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009018DF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009018EA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009018F5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901900(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090190B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901916(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901921(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090192C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901937(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901942(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090194D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901958(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901963(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090196E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901979(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901984(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090198F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090199A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009019A5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009019B0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009019BB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009019C6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009019D1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009019DC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009019E7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009019F2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009019FD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901A08(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901A13(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901A1E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901A29(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901A34(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901A3F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901A4A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901A55(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901A60(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901A66(uint32_t self);
uint32_t tail_std_string_dtor_00901A6B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901A76(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901A81(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901A8C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901A97(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901AA2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901AAD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901AB8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901AC3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901ACE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901AD9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901AE4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901AEF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901AFA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901B05(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901B10(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901B1B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901B26(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901B31(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901B3C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901B47(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901B52(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901B5D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901B68(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901B73(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901B7E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901B89(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901B94(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901B9F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901BAA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901BB5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901BC0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901BCB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901BD6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901BE1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901BEC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901BF7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901C02(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901C0D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901C18(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901C23(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901C2E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901C39(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901C44(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901C4F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901C5A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901C65(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901C70(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901C7B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901C86(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901C91(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901C9C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901CA7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901CB2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901CBD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901CC8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901CD3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901CDE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901CE9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901CF4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901CFF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901D0A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901D15(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901D20(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901D2B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901D36(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901D41(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901D4C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901D57(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901D62(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901D6D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901D78(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901D83(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901D8E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901D99(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901DA4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901DAF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901DBA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901DC5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901DD0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901DDB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901DE6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901DF1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901DFC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901E07(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901E12(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901E1D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901E28(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901E33(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901E3E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901E49(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901E54(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901E5F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901E6A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901E75(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901E80(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901E8B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901E96(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901EA1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901EAC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901EB7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901EC2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901ECD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901ED8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901EE3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901EEE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901EF9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901F04(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901F0F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901F1A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901F25(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901F30(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901F3B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901F46(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901F51(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901F5C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901F67(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901F72(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901F7D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901F88(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901F93(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901F9E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901FA9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901FB4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901FBF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901FCA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901FD5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901FE0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901FEB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00901FF6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902001(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090200C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902017(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902022(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090202D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902038(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902043(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090204E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902059(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902064(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090206F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090207A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902085(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902090(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090209B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009020A6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009020B1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009020BC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009020C7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009020D2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009020DD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009020E8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009020F3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009020FE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902109(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902114(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090211F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090212A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902135(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902140(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090214B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902156(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902161(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090216C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902177(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902182(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090218D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902198(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009021A3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009021AE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009021B9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009021C4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009021CF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009021DA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009021E5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009021F0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009021FB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902206(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902211(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090221C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902227(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902232(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090223D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902248(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902253(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090225E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902269(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902274(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090227F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090228A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902295(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009022A0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009022AB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009022B6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009022C1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009022CC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009022D7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009022E2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009022ED(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009022F8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902303(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090230E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902319(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902324(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090232F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090233A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902345(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902350(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090235B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902366(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902371(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090237C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902387(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902392(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090239D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009023A8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009023B3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009023BE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009023C9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009023D4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009023DF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009023EA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009023F5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902400(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090240B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902416(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902421(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090242C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902437(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902442(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090244D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902458(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902463(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090246E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902479(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902484(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090248F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090249A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009024A5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009024B0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009024BB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009024C6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009024D1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009024DC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009024E7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009024F2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009024FD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902508(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902513(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090251E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902529(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902534(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090253F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090254A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902555(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902560(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090256B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902576(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902581(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090258C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902597(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009025A2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009025AD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009025B8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009025C3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009025CE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009025D9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009025E4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009025EF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009025FA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902605(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902610(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090261B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902626(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902631(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090263C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902647(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902652(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090265D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902668(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902673(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090267E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902689(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902694(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090269F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009026AA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009026B5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009026C0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009026CB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009026D6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009026E1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009026EC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009026F7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902702(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090270D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902718(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902723(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090272E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902739(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902744(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090274F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090275A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902765(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902770(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090277B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902786(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902791(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090279C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009027A7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009027B2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009027BD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009027C8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009027D3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009027DE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009027E9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009027F4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009027FF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090280A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902815(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902820(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090282B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902836(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902841(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090284C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902857(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902862(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090286D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902878(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902883(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090288E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902899(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009028A4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009028AF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009028BA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009028C5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009028D0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009028DB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009028E6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009028F1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009028FC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902907(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902912(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090291D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902928(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902933(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090293E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902949(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902954(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090295F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090296A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902975(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902980(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090298B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902996(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009029A1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009029AC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009029B7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009029C2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009029CD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009029D8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009029E3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009029EE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009029F9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902A04(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902A0F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902A1A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902A25(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902A30(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902A3B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902A46(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902A51(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902A5C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902A67(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902A72(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902A7D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902A88(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902A93(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902A9E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902AA9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902AB4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902ABF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902ACA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902AD5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902AE0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902AEB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902AF6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902B01(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902B0C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902B17(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902B22(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902B2D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902B38(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902B43(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902B4E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902B59(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902B64(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902B6F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902B7A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902B85(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902B90(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902B9B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902BA6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902BB1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902BBC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902BC7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902BD2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902BDD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902BE8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902BF3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902BFE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902C09(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902C14(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902C1F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902C2A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902C35(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902C40(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902C4B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902C56(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902C61(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902C6C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902C77(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902C82(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902C8D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902C98(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902CA3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902CAE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902CB9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902CC4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902CCF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902CDA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902CE5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902CF0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902CFB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902D06(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902D11(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902D1C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902D27(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902D32(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902D3D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902D48(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902D53(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902D5E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902D69(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902D74(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902D7F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902D8A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902D95(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902DA0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902DAB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902DB6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902DC1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902DCC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902DD7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902DE2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902DED(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902DF8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902E03(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902E0E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902E19(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902E24(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902E2F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902E3A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902E45(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902E50(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902E5B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902E66(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902E71(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902E7C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902E87(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902E92(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902E9D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902EA8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902EB3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902EBE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902EC9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902ED4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902EDF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902EEA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902EF5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902F00(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902F0B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902F16(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902F21(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902F2C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902F37(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902F42(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902F4D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902F58(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902F63(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902F6E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902F79(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902F84(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902F8F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902F9A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902FA5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902FB0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902FBB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902FC6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902FD1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902FDC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902FE7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902FF2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00902FFD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903008(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903013(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090301E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903029(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903034(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090303F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090304A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903055(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903060(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090306B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903076(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903081(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090308C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903097(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009030A2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009030AD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009030B8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009030C3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009030CE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009030D9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009030E4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009030EF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009030FA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903105(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903110(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090311B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903126(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903131(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090313C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903147(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903152(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090315D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903168(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903173(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090317E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903189(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903194(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090319F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009031AA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009031B5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009031C0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009031CB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009031D6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009031E1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009031EC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009031F7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903202(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090320D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903218(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903223(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090322E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903239(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903244(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090324F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090325A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903265(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903270(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090327B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903286(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903291(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090329C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009032A7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009032B2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009032BD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009032C8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009032D3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009032DE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009032E9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009032F4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009032FF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090330A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903315(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903320(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090332B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903336(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903341(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090334C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903357(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903362(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090336D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903378(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903383(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090338E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903399(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009033A4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009033AF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009033BA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009033C5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009033D0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009033DB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009033E6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009033F1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009033FC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903407(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903412(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090341D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903428(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903433(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090343E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903449(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903454(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090345F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090346A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903475(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903480(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090348B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903496(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009034A1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009034AC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009034B7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009034C2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009034CD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009034D8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009034E3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009034EE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009034F9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903504(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090350F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090351A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903525(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903530(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090353B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903546(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903551(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090355C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903567(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903572(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090357D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903588(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903593(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090359E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009035A9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009035B4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009035BF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009035CA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009035D5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009035E0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009035EB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009035F6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903601(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090360C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903617(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903622(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090362D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903638(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903643(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090364E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903659(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903664(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090366F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090367A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903685(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903690(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090369B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009036A6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009036B1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009036BC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009036C7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009036D2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009036DD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009036E8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009036F3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009036FE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903709(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903714(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090371F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090372A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903735(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903740(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090374B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903756(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903761(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090376C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903777(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903782(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090378D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903798(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009037A3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009037AE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009037B9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009037C4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009037CF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009037DA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009037E5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009037F0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009037FB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903806(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903811(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090381C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903827(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903832(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090383D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903848(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903853(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090385E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903869(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903874(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090387F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090388A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903895(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009038A0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009038AB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009038B6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009038C1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009038CC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009038D7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009038E2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009038ED(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009038F8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903903(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090390E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903919(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903924(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090392F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090393A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903945(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903950(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090395B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903966(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903971(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090397C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903987(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903992(uint32_t in_ebp);
uint32_t tail_std_string_dtor_0090399D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009039A8(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009039B3(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009039BE(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009039C9(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009039D4(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009039DF(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009039EA(uint32_t in_ebp);
uint32_t tail_std_string_dtor_009039F5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903A00(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903A0B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903A16(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903A21(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903A2C(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903A37(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903A42(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903A4D(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903A58(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903A63(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903A6E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903A79(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903A84(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903A8F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903A9A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903AA5(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903AB0(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903ABB(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903AC6(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903AD1(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903ADC(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903AE7(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903AF2(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903AFD(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903B08(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903B13(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903B1E(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903B29(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903B34(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903B3F(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903B4A(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903B55(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903B60(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903B6B(uint32_t in_ebp);
uint32_t tail_std_string_dtor_00903B76(uint32_t in_ebp);
// Reconstructed functions.
uint32_t eh_handler_00908E78(uint32_t a1);
uint32_t tail_clitempowerup_vtable_init__00908EA0(uint32_t frame);
uint32_t eh_handler_00908EA8(uint32_t a1);
uint32_t tail_clitemrollup_vtable_init_0_00908ED0(uint32_t frame);
uint32_t eh_handler_00908ED8(uint32_t a1);
uint32_t tail_clitemfront_vtable_init_00_00908F00(uint32_t frame);
uint32_t eh_handler_00908F08(uint32_t a1);
uint32_t tail_00433E00_00908F30(uint32_t frame);
uint32_t tail_00433E00_00908F38(uint32_t frame);
uint32_t eh_handler_00908F40(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_00908F70(uint32_t frame);
uint32_t tail_std_string_dtor_00908F78(uint32_t frame);
uint32_t tail_00433E00_00908F83(uint32_t frame);
uint32_t tail_00433E00_00908F8B(uint32_t frame);
uint32_t tail_00433E00_00908F93(uint32_t frame);
uint32_t eh_handler_00908F9B(uint32_t a1);
uint32_t tail_00433E00_00908FC0(uint32_t frame);
uint32_t tail_00433E00_00908FC8(uint32_t frame);
uint32_t tail_00433E00_00908FD0(uint32_t frame);
uint32_t tail_00433E00_00908FD8(uint32_t frame);
uint32_t tail_00433E00_00908FE0(uint32_t frame);
uint32_t tail_00433E00_00908FE8(uint32_t frame);
uint32_t tail_00433E00_00908FF0(uint32_t frame);
uint32_t tail_00433E00_00908FF8(uint32_t frame);
uint32_t tail_00433E00_00909000(uint32_t frame);
uint32_t eh_handler_00909008(uint32_t a1);
uint32_t tail_tail_008494d0_00433f70_00909030(uint32_t frame);
uint32_t eh_handler_00909038(uint32_t a1);
uint32_t tail_0046EDA0_00909060(uint32_t frame);
uint32_t eh_handler_0090906B(uint32_t a1);
uint32_t tail_00433E00_009090A0(uint32_t frame);
uint32_t eh_handler_009090A8(uint32_t a1);
uint32_t tail_00433E00_009090D0(uint32_t frame);
uint32_t eh_handler_009090D8(uint32_t a1);
uint32_t tail_00433E00_00909100(uint32_t frame);
uint32_t eh_handler_00909108(uint32_t a1);
uint32_t tail_00433E00_00909130(uint32_t frame);
uint32_t tail_00433E00_00909138(uint32_t frame);
uint32_t tail_00433E00_00909140(uint32_t frame);
uint32_t tail_00433E00_00909148(uint32_t frame);
uint32_t eh_handler_00909150(uint32_t a1);
uint32_t tail_tail_008494d0_00433f70_00909180(uint32_t frame);
uint32_t eh_handler_00909188(uint32_t a1);
uint32_t eh_handler_009091BE(uint32_t a1);
uint32_t tail_tail_008494d0_00433f70_009091F0(uint32_t frame);
uint32_t tail_tail_008494d0_00433f70_009091F8(uint32_t frame);
uint32_t tail_tail_008494d0_00433f70_00909200(uint32_t frame);
uint32_t eh_handler_00909208(uint32_t a1);
uint32_t tail_00433E00_00909230(uint32_t frame);
uint32_t tail_00433E00_00909238(uint32_t frame);
uint32_t tail_00433E00_00909240(uint32_t frame);
uint32_t tail_00433E00_00909248(uint32_t frame);
uint32_t tail_00433E00_00909250(uint32_t frame);
uint32_t tail_00433E00_00909258(uint32_t frame);
uint32_t tail_tail_008494d0_00433f70_00909260(uint32_t frame);
uint32_t eh_handler_00909268(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_00909290(uint32_t frame);
uint32_t tail_cldrawlayerinterface_vtabl_00909298(uint32_t frame);
uint32_t tail_004BA600_009092A3(uint32_t frame);
uint32_t tail_0064DEF0_009092B1(uint32_t frame);
uint32_t tail_0076A0A0_009092DC(uint32_t frame);
uint32_t eh_handler_009093BA(uint32_t a1);
uint32_t eh_handler_009093EB(uint32_t a1);
uint32_t tail_tail_008494d0_00433f70_00909420(uint32_t frame);
uint32_t eh_handler_0090942B(uint32_t a1);
uint32_t eh_handler_00909476(uint32_t a1);
uint32_t tail_00433E00_009094A0(uint32_t frame);
uint32_t tail_00433E00_009094AB(uint32_t frame);
uint32_t tail_00433E00_009094B3(uint32_t frame);
uint32_t eh_handler_009094BB(uint32_t a1);
uint32_t tail_00433E00_009094F0(uint32_t frame);
uint32_t tail_00433E00_009094F8(uint32_t frame);
uint32_t tail_00433E00_00909500(uint32_t frame);
uint32_t tail_00433E00_00909508(uint32_t frame);
uint32_t eh_handler_00909510(uint32_t a1);
uint32_t tail_std_string_dtor_00909540(uint32_t frame);
uint32_t eh_handler_00909548(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_00909570(uint32_t frame);
uint32_t tail_007466D0_00909585(uint32_t frame);
uint32_t tail_cltiretrace_vtable_init_00_00909593(uint32_t frame);
uint32_t tail_cltexture_vtable_init_0083_009095A1(uint32_t frame);
uint32_t tail_0068DDF0_009095AF(uint32_t frame);
uint32_t tail_0072DA40_009095BD(uint32_t frame);
uint32_t tail_clresource_vtable_init_004_009095CB(uint32_t frame);
uint32_t eh_handler_009095D3(uint32_t a1);
uint32_t eh_handler_00909606(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_00909630(uint32_t frame);
uint32_t tail_std_string_dtor_0090963B(uint32_t frame);
uint32_t tail_00433E00_00909649(uint32_t frame);
uint32_t tail_00433E00_00909651(uint32_t frame);
uint32_t tail_00433E00_00909659(uint32_t frame);
uint32_t tail_00433E00_00909661(uint32_t frame);
uint32_t eh_handler_00909669(uint32_t a1);
uint32_t tail_std_string_dtor_009096A0(uint32_t frame);
uint32_t tail_std_string_dtor_009096A8(uint32_t frame);
uint32_t eh_handler_009096B0(uint32_t a1);
uint32_t tail_std_string_dtor_009096E0(uint32_t frame);
uint32_t tail_std_string_dtor_009096E8(uint32_t frame);
uint32_t eh_handler_009096F0(uint32_t a1);
uint32_t tail_clfilesavesystem_vtable_in_00909720(uint32_t frame);
uint32_t tail_std_string_dtor_0090972B(uint32_t frame);
uint32_t tail_std_string_dtor_00909733(uint32_t frame);
uint32_t tail_std_string_dtor_0090973B(uint32_t frame);
uint32_t tail_std_string_dtor_00909743(uint32_t frame);
uint32_t eh_handler_0090974B(uint32_t a1);
uint32_t tail_std_string_dtor_00909780(uint32_t frame);
uint32_t tail_std_string_dtor_0090978B(uint32_t frame);
uint32_t eh_handler_00909796(uint32_t a1);
uint32_t tail_arcadeio_vtable_init_005f6_009097D0(uint32_t frame);
uint32_t eh_handler_009097D8(uint32_t a1);
uint32_t tail_std_wstring_dtor_00909800(uint32_t frame);
uint32_t tail_std_wstring_dtor_00909808(uint32_t frame);
uint32_t tail_std_wstring_dtor_00909810(uint32_t frame);
uint32_t eh_handler_00909818(uint32_t a1);
uint32_t tail_framebufferplatformdepende_00909840(uint32_t frame);
uint32_t eh_handler_00909848(uint32_t a1);
uint32_t tail_00433E00_00909870(uint32_t frame);
uint32_t tail_00433E00_00909878(uint32_t frame);
uint32_t tail_00433E00_00909880(uint32_t frame);
uint32_t tail_00433E00_00909888(uint32_t frame);
uint32_t tail_00433E00_00909890(uint32_t frame);
uint32_t tail_00433E00_00909898(uint32_t frame);
uint32_t eh_handler_009098A0(uint32_t a1);
uint32_t tail_0048B170_009098E3(uint32_t frame);
uint32_t tail_0048B180_00909906(uint32_t frame);
uint32_t tail_0047BDD0_00909913(uint32_t frame);
uint32_t tail_chandle_vtable_init_004864_00909921(uint32_t frame);
uint32_t tail_0047BDD0_0090992F(uint32_t frame);
uint32_t tail_004B5FE0_0090993D(uint32_t frame);
uint32_t tail_004B5D40_00909945(uint32_t frame);
uint32_t tail_004B5D40_0090994D(uint32_t frame);
uint32_t tail_0047BDD0_0090995A(uint32_t frame);
uint32_t eh_handler_00909968(uint32_t a1);
uint32_t tail_tail_008494d0_00433f70_00909990(uint32_t frame);
uint32_t tail_tail_008494d0_00433f70_00909998(uint32_t frame);
uint32_t tail_tail_008494d0_00433f70_009099A0(uint32_t frame);
uint32_t eh_handler_009099A8(uint32_t a1);
uint32_t tail_chandle_vtable_init_00487d_009099D0(uint32_t frame);
uint32_t tail_chandle_vtable_init_00487d_009099DB(uint32_t frame);
uint32_t tail_chandle_vtable_init_00487d_009099E6(uint32_t frame);
uint32_t tail_chandle_vtable_init_00487d_009099F1(uint32_t frame);
uint32_t tail_0047BDD0_00909A12(uint32_t frame);
uint32_t tail_0047BDD0_00909A20(uint32_t frame);
uint32_t tail_0047BDD0_00909A2E(uint32_t frame);
uint32_t tail_004BA600_00909A3C(uint32_t frame);
uint32_t eh_handler_00909A4A(uint32_t a1);
uint32_t eh_handler_00909A70(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_00909A90(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_00909A98(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_00909AA0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_00909AA8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_00909AB0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_00909AB8(uint32_t frame);
uint32_t tail_std_string_dtor_00909AC0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_00909AC8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_00909AD0(uint32_t frame);
uint32_t tail_std_string_dtor_00909AD8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_00909AE0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_00909AE8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_00909AF0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_00909AF8(uint32_t frame);
uint32_t tail_std_string_dtor_00909B00(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_00909B08(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_00909B10(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_00909B18(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_00909B20(uint32_t frame);
uint32_t eh_handler_00909B28(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_00909B50(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_00909B58(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_00909B60(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_00909B68(uint32_t frame);
uint32_t tail_std_string_dtor_00909B70(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_00909B78(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_00909B80(uint32_t frame);
uint32_t eh_handler_00909B88(uint32_t a1);
uint32_t tail_std_string_dtor_00909BB0(uint32_t frame);
uint32_t eh_handler_00909BBB(uint32_t a1);
uint32_t tail_00469670_00909BF0(uint32_t frame);
uint32_t tail_std_wstring_dtor_00909BFB(uint32_t frame);
uint32_t tail_std_wstring_dtor_00909C03(uint32_t frame);
uint32_t tail_std_wstring_dtor_00909C0B(uint32_t frame);
uint32_t eh_handler_00909C13(uint32_t a1);
uint32_t tail_std_wstring_dtor_00909C40(uint32_t frame);
uint32_t eh_handler_00909C48(uint32_t a1);
uint32_t tail_00469670_00909C70(uint32_t frame);
uint32_t eh_handler_00909C78(uint32_t a1);
uint32_t tail_std_string_dtor_00909CA0(uint32_t frame);
uint32_t tail_std_string_dtor_00909CAB(uint32_t frame);
uint32_t eh_handler_00909CB6(uint32_t a1);
uint32_t tail_std_string_dtor_00909CF0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_00909CF8(uint32_t frame);
uint32_t eh_handler_00909D00(uint32_t a1);
uint32_t tail_std_string_dtor_00909D30(uint32_t frame);
uint32_t tail_std_string_dtor_00909D38(uint32_t frame);
uint32_t tail_std_string_dtor_00909D40(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_00909D48(uint32_t frame);
uint32_t eh_handler_00909D50(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_00909D80(uint32_t frame);
uint32_t tail_std_string_dtor_00909D88(uint32_t frame);
uint32_t tail_std_string_dtor_00909D90(uint32_t frame);
uint32_t tail_std_string_dtor_00909D98(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_00909DA0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_00909DA8(uint32_t frame);
uint32_t eh_handler_00909DB0(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_00909DEB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_00909DF3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_00909DFB(uint32_t frame);
uint32_t tail_00893A20_00909E03(uint32_t frame);
uint32_t eh_handler_00909E0B(uint32_t a1);
uint32_t tail_00886A10_00909E30(uint32_t frame);
uint32_t tail_008869C0_00909E38(uint32_t frame);
uint32_t tail_008869C0_00909E43(uint32_t frame);
uint32_t tail_00886A50_00909E4E(uint32_t frame);
uint32_t tail_shared_ptr_decref_00909E66(uint32_t frame);
uint32_t tail_008869C0_00909E71(uint32_t frame);
uint32_t tail_00886A50_00909E7C(uint32_t frame);
uint32_t tail_00886A70_00909E87(uint32_t frame);
uint32_t tail_00886AB0_00909E92(uint32_t frame);
uint32_t tail_00886A70_00909E9D(uint32_t frame);
uint32_t tail_004036E0_00909EB7(uint32_t frame);
uint32_t tail_00883FC0_00909EC5(uint32_t frame);
uint32_t tail_008869C0_00909EE2(uint32_t frame);
uint32_t tail_008869C0_00909EF0(uint32_t frame);
uint32_t tail_0088D310_00909EFE(uint32_t frame);
uint32_t eh_handler_00909F06(uint32_t a1);
uint32_t tail_008869C0_00909F30(uint32_t frame);
uint32_t tail_00886A10_00909F38(uint32_t frame);
uint32_t tail_008869C0_00909F40(uint32_t frame);
uint32_t tail_008869C0_00909F4B(uint32_t frame);
uint32_t tail_00886A50_00909F56(uint32_t frame);
uint32_t tail_007729D0_00909F61(uint32_t frame);
uint32_t tail_std_string_dtor_00909F6C(uint32_t frame);
uint32_t tail_shared_ptr_decref_00909F84(uint32_t frame);
uint32_t tail_008869C0_00909F8F(uint32_t frame);
uint32_t tail_00886A50_00909F9A(uint32_t frame);
uint32_t tail_00886A70_00909FA5(uint32_t frame);
uint32_t tail_00886AB0_00909FB0(uint32_t frame);
uint32_t tail_00886A70_00909FBB(uint32_t frame);
uint32_t tail_004036E0_00909FD5(uint32_t frame);
uint32_t tail_00883FC0_00909FE3(uint32_t frame);
uint32_t tail_008869C0_0090A000(uint32_t frame);
uint32_t tail_008869C0_0090A00E(uint32_t frame);
uint32_t tail_008869C0_0090A01C(uint32_t frame);
uint32_t tail_std_string_dtor_0090A02A(uint32_t frame);
uint32_t tail_std_string_dtor_0090A038(uint32_t frame);
uint32_t tail_0047BDD0_0090A046(uint32_t frame);
uint32_t tail_004B5D40_0090A063(uint32_t frame);
uint32_t tail_008869C0_0090A070(uint32_t frame);
uint32_t eh_handler_0090A078(uint32_t a1);
uint32_t tail_0047BDD0_0090A0A0(uint32_t frame);
uint32_t eh_handler_0090A0AB(uint32_t a1);
uint32_t tail_0047BDD0_0090A107(uint32_t frame);
uint32_t tail_0047BDD0_0090A11D(uint32_t frame);
uint32_t eh_handler_0090A128(uint32_t a1);
uint32_t eh_handler_0090A15B(uint32_t a1);
uint32_t tail_cltestmodemenutask_vtable__0090A180(uint32_t frame);
uint32_t eh_handler_0090A193(uint32_t a1);
uint32_t eh_handler_0090A1BB(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_0090A1F0(uint32_t frame);
uint32_t eh_handler_0090A1F8(uint32_t a1);
uint32_t tail_cltexture_vtable_init_0083_0090A220(uint32_t frame);
uint32_t eh_handler_0090A239(uint32_t a1);
uint32_t eh_handler_0090A270(uint32_t a1);
uint32_t eh_handler_0090A2B3(uint32_t a1);
uint32_t tail_0047BDD0_0090A2FE(uint32_t frame);
uint32_t tail_00405BA0_0090A316(uint32_t frame);
uint32_t tail_00403840_0090A321(uint32_t frame);
uint32_t eh_handler_0090A356(uint32_t a1);
uint32_t tail_std_string_dtor_0090A390(uint32_t frame);
uint32_t eh_handler_0090A398(uint32_t a1);
uint32_t tail_007CE190_0090A3C0(uint32_t frame);
uint32_t tail_tail_008494d0_00433f70_0090A3CB(uint32_t frame);
uint32_t tail_004BA390_0090A3E1(uint32_t frame);
uint32_t tail_004B8CB0_0090A3F7(uint32_t frame);
uint32_t tail_shared_ptr_decref_0090A402(uint32_t frame);
uint32_t eh_handler_0090A410(uint32_t a1);
uint32_t tail_004BA390_0090A43B(uint32_t frame);
uint32_t eh_handler_0090A443(uint32_t a1);
uint32_t tail_00482D30_0090A46B(uint32_t frame);
uint32_t eh_handler_0090A473(uint32_t a1);
uint32_t tail_chandle_vtable_init_004864_0090A490(uint32_t frame);
uint32_t eh_handler_0090A498(uint32_t a1);
uint32_t eh_handler_0090A4CB(uint32_t a1);
uint32_t eh_handler_0090A4FB(uint32_t a1);
uint32_t tail_004BA600_0090A52D(uint32_t frame);
uint32_t tail_0072DA40_0090A53B(uint32_t frame);
uint32_t tail_007466D0_0090A554(uint32_t frame);
uint32_t tail_004BA600_0090A562(uint32_t frame);
uint32_t tail_004BA600_0090A570(uint32_t frame);
uint32_t tail_0068DDF0_0090A57E(uint32_t frame);
uint32_t tail_cltiretrace_vtable_init_00_0090A58C(uint32_t frame);
uint32_t tail_cltiretracenml_vtable_init_0090A59A(uint32_t frame);
uint32_t tail_cltexture_vtable_init_0083_0090A5A8(uint32_t frame);
uint32_t tail_cltexture_vtable_init_0083_0090A5B6(uint32_t frame);
uint32_t eh_handler_0090A60C(uint32_t a1);
uint32_t tail_std_string_dtor_0090A630(uint32_t frame);
uint32_t tail_00886A50_0090A63B(uint32_t frame);
uint32_t eh_handler_0090A646(uint32_t a1);
uint32_t tail_std_string_dtor_0090A67B(uint32_t frame);
uint32_t eh_handler_0090A683(uint32_t a1);
uint32_t tail_std_string_dtor_0090A6AB(uint32_t frame);
uint32_t eh_handler_0090A6B3(uint32_t a1);
uint32_t tail_clfilesavesystem_vtable_in_0090A6D0(uint32_t frame);
uint32_t tail_std_string_dtor_0090A6DB(uint32_t frame);
uint32_t tail_std_string_dtor_0090A6E6(uint32_t frame);
uint32_t tail_007122C0_0090A6FF(uint32_t frame);
uint32_t tail_clfilesavesystem_vtable_in_0090A70A(uint32_t frame);
uint32_t tail_std_string_dtor_0090A715(uint32_t frame);
uint32_t tail_std_string_dtor_0090A720(uint32_t frame);
uint32_t tail_clfilesavesystem_vtable_in_0090A72B(uint32_t frame);
uint32_t tail_std_string_dtor_0090A736(uint32_t frame);
uint32_t tail_std_string_dtor_0090A741(uint32_t frame);
uint32_t tail_00712EF0_0090A75A(uint32_t frame);
uint32_t tail_clfilesavesystem_vtable_in_0090A765(uint32_t frame);
uint32_t tail_std_string_dtor_0090A770(uint32_t frame);
uint32_t tail_std_string_dtor_0090A77B(uint32_t frame);
uint32_t tail_clfilesavesystem_vtable_in_0090A786(uint32_t frame);
uint32_t tail_std_string_dtor_0090A791(uint32_t frame);
uint32_t tail_std_string_dtor_0090A79C(uint32_t frame);
uint32_t eh_handler_0090A7A7(uint32_t a1);
uint32_t tail_0071FD70_0090A7EB(uint32_t frame);
uint32_t eh_handler_0090A7F3(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_0090A810(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A81B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A826(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A831(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A83C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A847(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A852(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A85D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A868(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A873(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A87E(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A889(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A894(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A89F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A8AA(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A8B5(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A8C0(uint32_t frame);
uint32_t tail_std_string_dtor_0090A8CB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A8D6(uint32_t frame);
uint32_t tail_std_string_dtor_0090A8E1(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A8E9(uint32_t frame);
uint32_t eh_handler_0090A8F4(uint32_t a1);
uint32_t tail_00712EF0_0090A930(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A938(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A943(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A94E(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A959(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A964(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A96F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A97A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A985(uint32_t frame);
uint32_t tail_std_string_dtor_0090A990(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A99B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A9A6(uint32_t frame);
uint32_t tail_std_string_dtor_0090A9B1(uint32_t frame);
uint32_t eh_handler_0090A9BC(uint32_t a1);
uint32_t tail_007122C0_0090A9F0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090A9F8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AA03(uint32_t frame);
uint32_t tail_std_string_dtor_0090AA0E(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AA19(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AA24(uint32_t frame);
uint32_t tail_std_string_dtor_0090AA2F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AA3A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AA45(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AA50(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AA5B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AA66(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AA71(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AA7C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AA87(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AA92(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AA9D(uint32_t frame);
uint32_t eh_handler_0090AAA8(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_0090AAE0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AAE8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AAF0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AAF8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AB00(uint32_t frame);
uint32_t eh_handler_0090AB08(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_0090AB30(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AB38(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AB40(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AB48(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AB50(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AB58(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AB60(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AB68(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AB70(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AB78(uint32_t frame);
uint32_t eh_handler_0090AB80(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_0090ABB0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090ABB8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090ABC0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090ABC8(uint32_t frame);
uint32_t eh_handler_0090ABD0(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_0090ABF0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090ABFB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AC06(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AC11(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AC1C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AC27(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AC32(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AC3D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AC48(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AC53(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AC5E(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AC69(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AC74(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AC7F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AC8A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AC95(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090ACA0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090ACB6(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090ACC1(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090ACCC(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090ACD7(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090ACE2(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090ACED(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090ACF8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AD03(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AD0E(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AD19(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AD24(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AD2F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AD3A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AD45(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AD50(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AD5B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AD66(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AD71(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AD7C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AD87(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AD92(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AD9D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090ADA8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090ADB3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090ADBE(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090ADC9(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090ADD4(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090ADDF(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090ADEA(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090ADF5(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AE00(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AE0B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AE16(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AE21(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AE37(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AE4D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AE63(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AE6E(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AE79(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AE81(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AE89(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AE91(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AEA7(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AEB2(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AEBD(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AEC5(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AECD(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AEE3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AEEE(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AEF9(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AF0C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AF17(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AF22(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AF2D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AF38(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AF43(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AF4E(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AF59(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AF64(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AF6F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AF7A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AF85(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AF90(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AF9B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AFB1(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AFBC(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AFC7(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AFD2(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AFDD(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AFE8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090AFFE(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B009(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B014(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B01F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B02A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B035(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B040(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B04B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B056(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B061(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B06C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B077(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B082(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B098(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B0A3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B0AE(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B0C4(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B0CF(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B0DA(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B0F0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B0FB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B111(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B11C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B127(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B132(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B13D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B148(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B153(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B15E(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B169(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B17F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B18A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B195(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B19D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B1A5(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B1B0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B1B8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B1C3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B1CB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B1D3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B1DE(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B1E6(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B1F1(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B1FC(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B207(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B212(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B228(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B23E(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B249(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B254(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B26A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B280(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B28B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B2A1(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B2B7(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B2CD(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B2D8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B2EB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B2F6(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B301(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B30C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B317(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B322(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B338(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B343(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B34E(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B359(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B364(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B36F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B37A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B385(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B390(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B39B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B3A6(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B3B1(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B3BC(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B3C7(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B3D2(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B3DD(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B3E8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B3F3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B3FE(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B411(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B41C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B427(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B42F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B437(uint32_t frame);
uint32_t tail_std_string_dtor_0090B442(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B44A(uint32_t frame);
uint32_t eh_handler_0090B455(uint32_t a1);
uint32_t tail_006A0200_0090B490(uint32_t frame);
uint32_t tail_005F4C20_0090B49B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B4A6(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B4B1(uint32_t frame);
uint32_t tail_std_string_dtor_0090B4BC(uint32_t frame);
uint32_t tail_std_string_dtor_0090B4C7(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B4D2(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B4DD(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B4E8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B4F3(uint32_t frame);
uint32_t tail_std_string_dtor_0090B4FE(uint32_t frame);
uint32_t tail_std_string_dtor_0090B509(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B514(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B51F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B52A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B535(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B540(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B54B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B556(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B561(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B56C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B577(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B582(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B58D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B598(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B5A3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B5AE(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B5B9(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B5C4(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B5CF(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B5DA(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B5E5(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B5F0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B5FB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B606(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B611(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B61C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B627(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B632(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B63D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B648(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B653(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B65E(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B669(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B674(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B67F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B68A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B695(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B6A0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B6AB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B6B6(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B6C1(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B6CC(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B6D7(uint32_t frame);
uint32_t tail_std_string_dtor_0090B6E2(uint32_t frame);
uint32_t eh_handler_0090B6ED(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_0090B720(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B728(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B730(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B738(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B740(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B748(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B750(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B758(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B760(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B768(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B770(uint32_t frame);
uint32_t eh_handler_0090B778(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_0090B7A0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B7A8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B7B0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B7BB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B7C3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B7CE(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B7D6(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B7E1(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B7E9(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B7F4(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B7FC(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B807(uint32_t frame);
uint32_t eh_handler_0090B80F(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_0090B830(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B838(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B840(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B848(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B850(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B858(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B860(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B868(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B870(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B878(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B880(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B888(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B890(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B898(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B8A0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B8A8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B8B0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B8B8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B8C0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B8C8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B8D0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B8D8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B8E0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B8E8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B8F0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B8F8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B900(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B908(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B910(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B918(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B920(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B928(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B930(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B938(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B940(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B948(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B950(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B958(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B960(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B968(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B970(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B978(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B980(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B988(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B990(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B998(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B9A0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B9A8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B9B0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B9B8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B9C0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B9C8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B9D0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B9D8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B9E0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B9E8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B9F0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090B9F8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BA00(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BA08(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BA10(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BA18(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BA20(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BA28(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BA30(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BA38(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BA40(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BA48(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BA50(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BA58(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BA60(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BA68(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BA70(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BA78(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BA80(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BA88(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BA90(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BA98(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BAA0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BAA8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BAB0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BAB8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BAC0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BAD3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BADB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BAE3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BAEB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BAF3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BAFB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BB03(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BB0B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BB13(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BB1B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BB23(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BB2B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BB33(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BB3B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BB43(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BB4B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BB53(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BB5B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BB63(uint32_t frame);
uint32_t eh_handler_0090BB6B(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_0090BB90(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BB9B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BBA6(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BBB1(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BBBC(uint32_t frame);
uint32_t tail_std_string_dtor_0090BBC7(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BBD2(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BBDD(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BBE8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BBF3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BBFE(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BC09(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BC14(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BC1F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BC2A(uint32_t frame);
uint32_t tail_std_string_dtor_0090BC35(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BC40(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BC4B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BC56(uint32_t frame);
uint32_t tail_std_string_dtor_0090BC61(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BC6C(uint32_t frame);
uint32_t tail_std_string_dtor_0090BC77(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BC82(uint32_t frame);
uint32_t tail_std_string_dtor_0090BC8D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BC98(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BCA3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BCAE(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BCB9(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BCC4(uint32_t frame);
uint32_t tail_std_string_dtor_0090BCCF(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BCDA(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BCE5(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BCF0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BCFB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BD06(uint32_t frame);
uint32_t tail_std_string_dtor_0090BD11(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BD1C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BD27(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BD32(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BD3D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BD48(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BD53(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BD5E(uint32_t frame);
uint32_t tail_std_string_dtor_0090BD69(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BD74(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BD7F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BD8A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BD95(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BDA0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BDAB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BDB6(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BDC1(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BDCC(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BDD7(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BDE2(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BDED(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BDF8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BE03(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BE0E(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BE19(uint32_t frame);
uint32_t tail_std_string_dtor_0090BE24(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BE2F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BE3A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BE45(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BE50(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BE5B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BE66(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BE71(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BE7C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BE87(uint32_t frame);
uint32_t tail_std_string_dtor_0090BE92(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BE9D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BEA8(uint32_t frame);
uint32_t tail_std_string_dtor_0090BEB3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BEBE(uint32_t frame);
uint32_t eh_handler_0090BEC9(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_0090BF00(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BF08(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BF13(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BF1B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BF26(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BF2E(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BF39(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BF44(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BF4C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BF54(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BF5C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BF64(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BF6C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BF74(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BF7F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090BF8A(uint32_t frame);
uint32_t eh_handler_0090BF95(uint32_t a1);
uint32_t tail_clitemobsess_vtable_init_0_0090BFC0(uint32_t frame);
uint32_t eh_handler_0090BFC8(uint32_t a1);
uint32_t tail_clitemtarai_vtable_init_00_0090BFF0(uint32_t frame);
uint32_t eh_handler_0090BFF8(uint32_t a1);
uint32_t tail_clitembase_vtable_init_006_0090C020(uint32_t frame);
uint32_t eh_handler_0090C033(uint32_t a1);
uint32_t tail_clitembase_vtable_init_006_0090C050(uint32_t frame);
uint32_t eh_handler_0090C063(uint32_t a1);
uint32_t tail_clitemback_vtable_init_006_0090C080(uint32_t frame);
uint32_t eh_handler_0090C088(uint32_t a1);
uint32_t tail_clitemshot_vtable_init_006_0090C0B0(uint32_t frame);
uint32_t eh_handler_0090C0C3(uint32_t a1);
uint32_t tail_std_string_dtor_0090C0E0(uint32_t frame);
uint32_t tail_std_string_dtor_0090C0E8(uint32_t frame);
uint32_t eh_handler_0090C0F0(uint32_t a1);
uint32_t eh_handler_0090C12B(uint32_t a1);
uint32_t tail_std_string_dtor_0090C171(uint32_t frame);
uint32_t tail_std_string_dtor_0090C179(uint32_t frame);
uint32_t eh_handler_0090C181(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_0090C1B0(uint32_t frame);
uint32_t tail_007466D0_0090C1D0(uint32_t frame);
uint32_t tail_cltiretrace_vtable_init_00_0090C1DE(uint32_t frame);
uint32_t tail_cltexture_vtable_init_0083_0090C1EC(uint32_t frame);
uint32_t eh_handler_0090C1FA(uint32_t a1);
uint32_t eh_handler_0090C22B(uint32_t a1);
uint32_t tail_clfilesavesystem_vtable_in_0090C250(uint32_t frame);
uint32_t tail_std_string_dtor_0090C25B(uint32_t frame);
uint32_t tail_std_string_dtor_0090C266(uint32_t frame);
uint32_t eh_handler_0090C271(uint32_t a1);
uint32_t tail_thread_vtable_init_0085355_0090C2A0(uint32_t frame);
uint32_t tail_mutex_vtable_init_0084bd70_0090C2A8(uint32_t frame);
uint32_t eh_handler_0090C2B3(uint32_t a1);
uint32_t tail_007729D0_0090C2D0(uint32_t frame);
uint32_t tail_std_string_dtor_0090C2DB(uint32_t frame);
uint32_t eh_handler_0090C2E6(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_0090C310(uint32_t frame);
uint32_t tail_std_string_dtor_0090C318(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C320(uint32_t frame);
uint32_t eh_handler_0090C328(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_0090C350(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C358(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C360(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C368(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C370(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C378(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C380(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C388(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C390(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C398(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C3A0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C3A8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C3B0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C3B8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C3C0(uint32_t frame);
uint32_t eh_handler_0090C3C8(uint32_t a1);
uint32_t tail_basic_ostringstream_vtable_0090C3F0(uint32_t frame);
uint32_t tail_basic_ostringstream_vtable_0090C3FB(uint32_t frame);
uint32_t tail_std_string_dtor_0090C406(uint32_t frame);
uint32_t tail_std_string_dtor_0090C411(uint32_t frame);
uint32_t eh_handler_0090C41C(uint32_t a1);
uint32_t tail_clfilesavesystem_vtable_in_0090C450(uint32_t frame);
uint32_t tail_std_string_dtor_0090C45B(uint32_t frame);
uint32_t tail_std_string_dtor_0090C466(uint32_t frame);
uint32_t eh_handler_0090C471(uint32_t a1);
uint32_t tail_clfilesavesystem_vtable_in_0090C4A0(uint32_t frame);
uint32_t tail_std_string_dtor_0090C4AB(uint32_t frame);
uint32_t tail_std_string_dtor_0090C4B6(uint32_t frame);
uint32_t eh_handler_0090C4C1(uint32_t a1);
uint32_t tail_arcadeio_vtable_init_005f6_0090C4F0(uint32_t frame);
uint32_t eh_handler_0090C503(uint32_t a1);
uint32_t tail_serialsettingbase_vtable_i_0090C520(uint32_t frame);
uint32_t tail_0042F9F0_0090C528(uint32_t frame);
uint32_t eh_handler_0090C533(uint32_t a1);
uint32_t tail_framebufferplatformdepende_0090C560(uint32_t frame);
uint32_t eh_handler_0090C56B(uint32_t a1);
uint32_t tail_framebufferplatformdepende_0090C590(uint32_t frame);
uint32_t eh_handler_0090C598(uint32_t a1);
uint32_t tail_std_string_dtor_0090C5D9(uint32_t frame);
uint32_t tail_std_string_dtor_0090C5E1(uint32_t frame);
uint32_t eh_handler_0090C5E9(uint32_t a1);
uint32_t eh_handler_0090C631(uint32_t a1);
uint32_t tail_chandle_vtable_init_00487d_0090C666(uint32_t frame);
uint32_t tail_chandle_vtable_init_00487d_0090C66E(uint32_t frame);
uint32_t eh_handler_0090C676(uint32_t a1);
uint32_t tail_std_string_dtor_0090C6A0(uint32_t frame);
uint32_t tail_00835430_0090C6AB(uint32_t frame);
uint32_t eh_handler_0090C6B6(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_0090C6E0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C6EB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C6F3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C6FE(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C714(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C71F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C72A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C735(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C740(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C74B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C764(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C76F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C77A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C790(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C79B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C7A3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C7AB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C7B3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C7BB(uint32_t frame);
uint32_t eh_handler_0090C7C3(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_0090C7F0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C7FB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C806(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C811(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C82A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C835(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C840(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C84B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C856(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C861(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C86C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C877(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C882(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C88D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C898(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C8A3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C8AE(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C8B9(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C8C4(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C8CF(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C8DA(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C8E5(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C8F0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C8FB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C906(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C911(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C91C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C927(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C932(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C93D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C948(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C953(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C95E(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C969(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C974(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C97F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C98A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C9A3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C9BC(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C9D5(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C9E0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C9E8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C9F0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090C9F8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CA00(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CA19(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CA24(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CA2F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CA37(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CA3F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CA52(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CA5D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CA68(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CA7B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CA86(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CA91(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CA9C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CAA7(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CAB2(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CABD(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CAC8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CAD3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CADE(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CAE9(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CAF4(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CAFF(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CB0A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CB20(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CB2B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CB36(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CB41(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CB4C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CB57(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CB70(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CB7B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CB86(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CB91(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CB9C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CBA7(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CBB2(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CBBD(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CBC8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CBD3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CBDE(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CBE9(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CBF4(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CC0D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CC18(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CC23(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CC3C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CC47(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CC52(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CC6B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CC76(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CC8F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CC9A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CCA5(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CCB0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CCBB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CCC6(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CCD1(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CCDC(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CCE7(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CD00(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CD0B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CD16(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CD1E(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CD26(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CD2E(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CD36(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CD41(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CD49(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CD51(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CD59(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CD61(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CD6C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CD77(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CD82(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CD8D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CDA6(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CDBF(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CDCA(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CDD5(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CDEE(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CE07(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CE12(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CE39(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CE52(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CE6B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CE76(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CE7E(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CE89(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CE94(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CE9F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CEAA(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CEB5(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CECE(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CED9(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CEE4(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CEEF(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CEFA(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CF05(uint32_t frame);
uint32_t eh_handler_0090CF10(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_0090CF40(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CF48(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CF50(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CF58(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CF60(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CF68(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CF70(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CF78(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CF80(uint32_t frame);
uint32_t eh_handler_0090CF88(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_0090CFB0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CFBB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CFC6(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CFD1(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CFDC(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CFE7(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CFF2(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090CFFD(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090D008(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090D013(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090D01E(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090D029(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090D034(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090D03F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090D04A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090D055(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090D060(uint32_t frame);
uint32_t tail_std_string_dtor_0090D06B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090D076(uint32_t frame);
uint32_t tail_std_string_dtor_0090D081(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090D089(uint32_t frame);
uint32_t eh_handler_0090D094(uint32_t a1);
uint32_t tail_std_wstring_dtor_0090D0D0(uint32_t frame);
uint32_t tail_std_string_dtor_0090D0DB(uint32_t frame);
uint32_t eh_handler_0090D0E6(uint32_t a1);
uint32_t tail_00469670_0090D120(uint32_t frame);
uint32_t tail_00835430_0090D12B(uint32_t frame);
uint32_t tail_00469670_0090D136(uint32_t frame);
uint32_t tail_0047BB30_0090D141(uint32_t frame);
uint32_t tail_clplaydata_bookkeep_vtable_0090D14C(uint32_t frame);
uint32_t tail_clplaydata_playeramid_vtab_0090D157(uint32_t frame);
uint32_t tail_clplaydata_judgedataall_vt_0090D174(uint32_t frame);
uint32_t eh_handler_0090D182(uint32_t a1);
uint32_t tail_std_string_dtor_0090D1A0(uint32_t frame);
uint32_t tail_clfilesavesystem_vtable_in_0090D1AB(uint32_t frame);
uint32_t tail_std_string_dtor_0090D1B6(uint32_t frame);
uint32_t tail_std_string_dtor_0090D1C1(uint32_t frame);
uint32_t eh_handler_0090D1CC(uint32_t a1);
uint32_t eh_handler_0090D20E(uint32_t a1);
uint32_t tail_004036E0_0090D256(uint32_t frame);
uint32_t tail_std_string_dtor_0090D25E(uint32_t frame);
uint32_t eh_handler_0090D266(uint32_t a1);
uint32_t tail_008869C0_0090D290(uint32_t frame);
uint32_t tail_parameterproducer_vtable_i_0090D2B2(uint32_t frame);
uint32_t tail_00403840_0090D2BA(uint32_t frame);
uint32_t tail_fileresource_vtable_init_0_0090D2C2(uint32_t frame);
uint32_t tail_00403840_0090D2CA(uint32_t frame);
uint32_t eh_handler_0090D2D2(uint32_t a1);
uint32_t tail_00482D30_0090D2F0(uint32_t frame);
uint32_t tail_00482D30_0090D2FB(uint32_t frame);
uint32_t eh_handler_0090D306(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_0090D33B(uint32_t frame);
uint32_t tail_std_string_dtor_0090D343(uint32_t frame);
uint32_t eh_handler_0090D34B(uint32_t a1);
uint32_t tail_00835430_0090D370(uint32_t frame);
uint32_t tail_std_string_dtor_0090D378(uint32_t frame);
uint32_t eh_handler_0090D380(uint32_t a1);
uint32_t tail_std_string_dtor_0090D3B0(uint32_t frame);
uint32_t tail_std_string_dtor_0090D3CE(uint32_t frame);
uint32_t tail_007729D0_0090D3E1(uint32_t frame);
uint32_t tail_std_string_dtor_0090D3EC(uint32_t frame);
uint32_t eh_handler_0090D402(uint32_t a1);
uint32_t tail_00835430_0090D430(uint32_t frame);
uint32_t eh_handler_0090D449(uint32_t a1);
uint32_t tail_std_string_dtor_0090D4A8(uint32_t frame);
uint32_t tail_std_string_dtor_0090D4B0(uint32_t frame);
uint32_t eh_handler_0090D4E2(uint32_t a1);
uint32_t tail_std_string_dtor_0090D510(uint32_t frame);
uint32_t tail_std_string_dtor_0090D51E(uint32_t frame);
uint32_t tail_std_string_dtor_0090D52C(uint32_t frame);
uint32_t tail_std_string_dtor_0090D53A(uint32_t frame);
uint32_t tail_std_string_dtor_0090D548(uint32_t frame);
uint32_t tail_std_string_dtor_0090D556(uint32_t frame);
uint32_t tail_std_string_dtor_0090D564(uint32_t frame);
uint32_t tail_std_string_dtor_0090D572(uint32_t frame);
uint32_t tail_std_string_dtor_0090D580(uint32_t frame);
uint32_t tail_std_string_dtor_0090D58E(uint32_t frame);
uint32_t tail_std_string_dtor_0090D59C(uint32_t frame);
uint32_t tail_std_string_dtor_0090D5AA(uint32_t frame);
uint32_t eh_handler_0090D5B8(uint32_t a1);
uint32_t eh_handler_0090D5F6(uint32_t a1);
uint32_t tail_chandle_vtable_init_004864_0090D620(uint32_t frame);
uint32_t tail_chandle_vtable_init_004864_0090D62B(uint32_t frame);
uint32_t eh_handler_0090D636(uint32_t a1);
uint32_t tail_0047BDD0_0090D660(uint32_t frame);
uint32_t eh_handler_0090D668(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_0090D690(uint32_t frame);
uint32_t tail_std_string_dtor_0090D698(uint32_t frame);
uint32_t eh_handler_0090D6B0(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_0090D6D0(uint32_t frame);
uint32_t tail_std_string_dtor_0090D6D8(uint32_t frame);
uint32_t tail_004B8CB0_0090D6FB(uint32_t frame);
uint32_t tail_004BA390_0090D714(uint32_t frame);
uint32_t tail_std_wstring_dtor_0090D722(uint32_t frame);
uint32_t tail_std_wstring_dtor_0090D730(uint32_t frame);
uint32_t tail_004BA600_0090D73E(uint32_t frame);
uint32_t eh_handler_0090D74C(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_0090D770(uint32_t frame);
uint32_t tail_std_string_dtor_0090D778(uint32_t frame);
uint32_t tail_004BA390_0090D790(uint32_t frame);
uint32_t eh_handler_0090D79E(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_0090D7C0(uint32_t frame);
uint32_t tail_std_string_dtor_0090D7C8(uint32_t frame);
uint32_t tail_004BA390_0090D801(uint32_t frame);
uint32_t eh_handler_0090D80F(uint32_t a1);
uint32_t tail_0047BDD0_0090D830(uint32_t frame);
uint32_t tail_0047BDD0_0090D83B(uint32_t frame);
uint32_t tail_tail_008494d0_00433f70_0090D846(uint32_t frame);
uint32_t eh_handler_0090D851(uint32_t a1);
uint32_t tail_007729D0_0090D8A4(uint32_t frame);
uint32_t tail_std_string_dtor_0090D8AF(uint32_t frame);
uint32_t eh_handler_0090D8BA(uint32_t a1);
uint32_t eh_handler_0090D914(uint32_t a1);
uint32_t eh_handler_0090D964(uint32_t a1);
uint32_t eh_handler_0090D9B4(uint32_t a1);
uint32_t eh_handler_0090DA28(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_0090DA50(uint32_t frame);
uint32_t tail_std_string_dtor_0090DA58(uint32_t frame);
uint32_t eh_handler_0090DA70(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_0090DA90(uint32_t frame);
uint32_t tail_std_string_dtor_0090DA98(uint32_t frame);
uint32_t eh_handler_0090DAA3(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_0090DAC0(uint32_t frame);
uint32_t tail_std_string_dtor_0090DAC8(uint32_t frame);
uint32_t eh_handler_0090DAE0(uint32_t a1);
uint32_t tail_shared_ptr_decref_0090DB48(uint32_t frame);
uint32_t eh_handler_0090DB74(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_0090DBA0(uint32_t frame);
uint32_t tail_std_string_dtor_0090DBA8(uint32_t frame);
uint32_t tail_shared_ptr_decref_0090DBC0(uint32_t frame);
uint32_t tail_shared_ptr_decref_0090DBCE(uint32_t frame);
uint32_t tail_shared_ptr_decref_0090DBDC(uint32_t frame);
uint32_t tail_shared_ptr_decref_0090DBF5(uint32_t frame);
uint32_t tail_shared_ptr_decref_0090DBFD(uint32_t frame);
uint32_t eh_handler_0090DC05(uint32_t a1);
uint32_t tail_shared_ptr_decref_0090DC20(uint32_t frame);
uint32_t eh_handler_0090DC28(uint32_t a1);
uint32_t eh_handler_0090DC66(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_0090DC90(uint32_t frame);
uint32_t tail_std_string_dtor_0090DC98(uint32_t frame);
uint32_t eh_handler_0090DCAE(uint32_t a1);
uint32_t eh_handler_0090DCDA(uint32_t a1);
uint32_t tail_shared_ptr_decref_0090DD0A(uint32_t frame);
uint32_t tail_007729D0_0090DD3C(uint32_t frame);
uint32_t tail_std_string_dtor_0090DD47(uint32_t frame);
uint32_t eh_handler_0090DD52(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_0090DD80(uint32_t frame);
uint32_t tail_std_string_dtor_0090DD88(uint32_t frame);
uint32_t tail_00724540_0090DDA0(uint32_t frame);
uint32_t eh_handler_0090DDB7(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_0090DDE0(uint32_t frame);
uint32_t tail_std_string_dtor_0090DDE8(uint32_t frame);
uint32_t eh_handler_0090DE00(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_0090DE20(uint32_t frame);
uint32_t tail_std_string_dtor_0090DE28(uint32_t frame);
uint32_t tail_shared_ptr_decref_0090DE33(uint32_t frame);
uint32_t tail_shared_ptr_decref_0090DE3E(uint32_t frame);
uint32_t tail_shared_ptr_decref_0090DE49(uint32_t frame);
uint32_t tail_0047BDD0_0090DE75(uint32_t frame);
uint32_t tail_0047BDD0_0090DE83(uint32_t frame);
uint32_t tail_007239A0_0090DE91(uint32_t frame);
uint32_t tail_00835430_0090DE9E(uint32_t frame);
uint32_t eh_handler_0090DEAC(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_0090DED0(uint32_t frame);
uint32_t tail_std_string_dtor_0090DEDB(uint32_t frame);
uint32_t tail_shared_ptr_decref_0090DEE9(uint32_t frame);
uint32_t tail_shared_ptr_decref_0090DEF7(uint32_t frame);
uint32_t tail_shared_ptr_decref_0090DF05(uint32_t frame);
uint32_t tail_0047BDD0_0090DF3A(uint32_t frame);
uint32_t tail_0047BDD0_0090DF4B(uint32_t frame);
uint32_t tail_007239A0_0090DF5C(uint32_t frame);
uint32_t tail_00835430_0090DF6C(uint32_t frame);
uint32_t tail_shared_ptr_decref_0090DF7D(uint32_t frame);
uint32_t tail_007729D0_0090DFB5(uint32_t frame);
uint32_t tail_std_string_dtor_0090DFC3(uint32_t frame);
uint32_t tail_007729D0_0090DFFE(uint32_t frame);
uint32_t tail_std_string_dtor_0090E00C(uint32_t frame);
uint32_t tail_tail_008494d0_00433f70_0090E01A(uint32_t frame);
uint32_t eh_handler_0090E025(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_0090E050(uint32_t frame);
uint32_t tail_std_string_dtor_0090E058(uint32_t frame);
uint32_t tail_004BA600_0090E063(uint32_t frame);
uint32_t eh_handler_0090E079(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_0090E0A0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E0AB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E0B3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E0BE(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E0C6(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E0D1(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E0D9(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E0E4(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E0EC(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E0F7(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E0FF(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E10A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E112(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E11D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E125(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E130(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E138(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E143(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E14B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E156(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E15E(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E169(uint32_t frame);
uint32_t tail_std_string_dtor_0090E171(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E179(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E184(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E18C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E197(uint32_t frame);
uint32_t tail_std_string_dtor_0090E19F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E1A7(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E1B2(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E1BA(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E1C5(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E1CD(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E1D8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E1E0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E1EB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E1F3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E1FE(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E206(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E211(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E219(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E224(uint32_t frame);
uint32_t tail_std_string_dtor_0090E22C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E234(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E23F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E247(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E252(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E25A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E265(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E26D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E278(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E283(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E28E(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E296(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E2A1(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E2A9(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E2B4(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E2BC(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E2C7(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E2CF(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E2DA(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E2E2(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E2ED(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E2F5(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E300(uint32_t frame);
uint32_t tail_std_string_dtor_0090E308(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E310(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E31B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E323(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E32E(uint32_t frame);
uint32_t tail_std_string_dtor_0090E336(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E33E(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E349(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E351(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E35C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E364(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E36F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E377(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E382(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E38A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E395(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E39D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E3A8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E3B0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E3BB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E3C3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E3CE(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E3D6(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E3E1(uint32_t frame);
uint32_t eh_handler_0090E3E9(uint32_t a1);
uint32_t eh_handler_0090E4B0(uint32_t a1);
uint32_t tail_clitemobsess_vtable_init_0_0090E4E0(uint32_t frame);
uint32_t eh_handler_0090E4E8(uint32_t a1);
uint32_t tail_clitemback_vtable_init_006_0090E510(uint32_t frame);
uint32_t tail_00648D60_0090E518(uint32_t frame);
uint32_t eh_handler_0090E526(uint32_t a1);
uint32_t tail_clitemobsess_vtable_init_0_0090E550(uint32_t frame);
uint32_t eh_handler_0090E558(uint32_t a1);
uint32_t tail_clitemback_vtable_init_006_0090E580(uint32_t frame);
uint32_t eh_handler_0090E588(uint32_t a1);
uint32_t tail_clitemfrontfloat_vtable_in_0090E5B0(uint32_t frame);
uint32_t eh_handler_0090E5B8(uint32_t a1);
uint32_t tail_clitemback_vtable_init_006_0090E5E0(uint32_t frame);
uint32_t eh_handler_0090E5E8(uint32_t a1);
uint32_t tail_clitemback_vtable_init_006_0090E610(uint32_t frame);
uint32_t tail_00648D60_0090E618(uint32_t frame);
uint32_t eh_handler_0090E626(uint32_t a1);
uint32_t tail_clframehumanrival_vtable_i_0090E650(uint32_t frame);
uint32_t tail_shared_ptr_decref_0090E658(uint32_t frame);
uint32_t tail_shared_ptr_decref_0090E666(uint32_t frame);
uint32_t eh_handler_0090E66E(uint32_t a1);
uint32_t tail_shared_ptr_decref_0090E690(uint32_t frame);
uint32_t eh_handler_0090E6A3(uint32_t a1);
uint32_t tail_shared_ptr_decref_0090E6DC(uint32_t frame);
uint32_t eh_handler_0090E6EA(uint32_t a1);
uint32_t tail_shared_ptr_decref_0090E72C(uint32_t frame);
uint32_t tail_007729D0_0090E75E(uint32_t frame);
uint32_t tail_std_string_dtor_0090E769(uint32_t frame);
uint32_t eh_handler_0090E774(uint32_t a1);
uint32_t tail_004BA390_0090E7AA(uint32_t frame);
uint32_t tail_004BA390_0090E7B8(uint32_t frame);
uint32_t tail_004BA390_0090E7C6(uint32_t frame);
uint32_t eh_handler_0090E7D4(uint32_t a1);
uint32_t tail_004BA390_0090E805(uint32_t frame);
uint32_t tail_004BA390_0090E81E(uint32_t frame);
uint32_t tail_004BA390_0090E837(uint32_t frame);
uint32_t eh_handler_0090E850(uint32_t a1);
uint32_t eh_handler_0090E87B(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_0090E8A0(uint32_t frame);
uint32_t tail_std_string_dtor_0090E8A8(uint32_t frame);
uint32_t eh_handler_0090E8D8(uint32_t a1);
uint32_t tail_005E7D60_0090E900(uint32_t frame);
uint32_t tail_updateinfo_vtable_init_004_0090E908(uint32_t frame);
uint32_t tail_005E7D60_0090E913(uint32_t frame);
uint32_t tail_005E7D60_0090E91E(uint32_t frame);
uint32_t eh_handler_0090E926(uint32_t a1);
uint32_t tail_std_string_dtor_0090E950(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E966(uint32_t frame);
uint32_t tail_std_string_dtor_0090E96E(uint32_t frame);
uint32_t tail_std_string_dtor_0090E979(uint32_t frame);
uint32_t tail_std_string_dtor_0090E981(uint32_t frame);
uint32_t tail_00485E10_0090E989(uint32_t frame);
uint32_t tail_std_string_dtor_0090E994(uint32_t frame);
uint32_t tail_00485E10_0090E99F(uint32_t frame);
uint32_t tail_std_string_dtor_0090E9AA(uint32_t frame);
uint32_t tail_std_string_dtor_0090E9B2(uint32_t frame);
uint32_t eh_handler_0090E9BA(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_0090E9F0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090E9F8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EA00(uint32_t frame);
uint32_t tail_std_string_dtor_0090EA08(uint32_t frame);
uint32_t eh_handler_0090EA10(uint32_t a1);
uint32_t tail_std_string_dtor_0090EA40(uint32_t frame);
uint32_t tail_std_string_dtor_0090EA4B(uint32_t frame);
uint32_t tail_std_string_dtor_0090EA53(uint32_t frame);
uint32_t tail_std_string_dtor_0090EA5E(uint32_t frame);
uint32_t tail_std_string_dtor_0090EA69(uint32_t frame);
uint32_t tail_00835430_0090EA71(uint32_t frame);
uint32_t tail_std_string_dtor_0090EA7C(uint32_t frame);
uint32_t eh_handler_0090EA87(uint32_t a1);
uint32_t eh_handler_0090EAC0(uint32_t a1);
uint32_t eh_handler_0090EAF1(uint32_t a1);
uint32_t eh_handler_0090EB10(uint32_t a1);
uint32_t tail_basic_ifstream_vtable_init_0090EB30(uint32_t frame);
uint32_t tail_basic_istream_vtable_init__0090EB3B(uint32_t frame);
uint32_t tail_basic_streambuf_vtable_ini_0090EB49(uint32_t frame);
uint32_t eh_handler_0090EB54(uint32_t a1);
uint32_t tail_00433E00_0090EBB1(uint32_t frame);
uint32_t eh_handler_0090EBB9(uint32_t a1);
uint32_t tail_shared_ptr_decref_0090EBE0(uint32_t frame);
uint32_t tail_shared_ptr_decref_0090EBEE(uint32_t frame);
uint32_t tail_shared_ptr_decref_0090EBFC(uint32_t frame);
uint32_t tail_007729D0_0090EC3A(uint32_t frame);
uint32_t tail_std_string_dtor_0090EC48(uint32_t frame);
uint32_t tail_007729D0_0090EC83(uint32_t frame);
uint32_t tail_std_string_dtor_0090EC91(uint32_t frame);
uint32_t tail_shared_ptr_decref_0090EC9F(uint32_t frame);
uint32_t tail_00433E00_0090ECAA(uint32_t frame);
uint32_t eh_handler_0090ECB2(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_0090ECE0(uint32_t frame);
uint32_t tail_std_string_dtor_0090ECE8(uint32_t frame);
uint32_t tail_shared_ptr_decref_0090ED00(uint32_t frame);
uint32_t tail_shared_ptr_decref_0090ED0E(uint32_t frame);
uint32_t tail_shared_ptr_decref_0090ED1C(uint32_t frame);
uint32_t eh_handler_0090ED2A(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_0090ED50(uint32_t frame);
uint32_t tail_std_string_dtor_0090ED58(uint32_t frame);
uint32_t tail_00747F30_0090ED63(uint32_t frame);
uint32_t eh_handler_0090ED6E(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_0090ED90(uint32_t frame);
uint32_t tail_std_string_dtor_0090ED98(uint32_t frame);
uint32_t tail_004BA600_0090EDA3(uint32_t frame);
uint32_t eh_handler_0090EDAE(uint32_t a1);
uint32_t tail_0046F630_0090EDD0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EDDB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EDE6(uint32_t frame);
uint32_t tail_std_string_dtor_0090EDF1(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EDFC(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EE07(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EE12(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EE1D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EE28(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EE33(uint32_t frame);
uint32_t tail_std_string_dtor_0090EE3E(uint32_t frame);
uint32_t tail_std_string_dtor_0090EE49(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EE54(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EE5F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EE6A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EE75(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EE80(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EE8B(uint32_t frame);
uint32_t tail_std_string_dtor_0090EE96(uint32_t frame);
uint32_t tail_std_string_dtor_0090EEA1(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EEAC(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EEB7(uint32_t frame);
uint32_t tail_std_string_dtor_0090EEC2(uint32_t frame);
uint32_t tail_std_string_dtor_0090EECD(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EED8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EEE3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EEEE(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EEF9(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EF04(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EF0F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EF1A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EF25(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EF30(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EF3B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EF46(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EF51(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EF5C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EF67(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EF72(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EF7D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EF88(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EF93(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EF9E(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EFA9(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EFB4(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EFBF(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EFCA(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EFD5(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EFE0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EFEB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090EFF6(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F001(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F00C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F017(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F022(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F02D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F038(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F043(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F04E(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F059(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F064(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F06F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F07A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F085(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F090(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F09B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F0A6(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F0B1(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F0BC(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F0C7(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F0D2(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F0DD(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F0E8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F0F3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F0FE(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F109(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F114(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F11F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F12A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F135(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F140(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F14B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F156(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F161(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F16C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F177(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F182(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F18D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F198(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F1A3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F1AE(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F1B9(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F1C4(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F1CF(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F1DA(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F1E5(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F1F0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F1FB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F206(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F211(uint32_t frame);
uint32_t tail_std_string_dtor_0090F21C(uint32_t frame);
uint32_t tail_std_string_dtor_0090F227(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F232(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F23D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F248(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F253(uint32_t frame);
uint32_t tail_std_string_dtor_0090F25E(uint32_t frame);
uint32_t tail_std_string_dtor_0090F269(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F274(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F27F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F28A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F295(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F2A0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F2AB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F2B6(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F2C1(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F2CC(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F2D7(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F2E2(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F2ED(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F2F8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F303(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F30E(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F319(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F324(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F32F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F33A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F345(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F350(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F35B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F366(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F371(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F37C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F387(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F392(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F39D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F3A8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F3B3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F3BE(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F3C9(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F3D4(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F3DF(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F3EA(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F3F5(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F400(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F40B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F416(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F421(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F42C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F437(uint32_t frame);
uint32_t tail_std_string_dtor_0090F442(uint32_t frame);
uint32_t tail_0047CB60_0090F44D(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F458(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F463(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F46E(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F479(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F484(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F48F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F49A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F4A5(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F4B0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F4BB(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F4C6(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F4D1(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F4DC(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F4E7(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F4F2(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F4FD(uint32_t frame);
uint32_t tail_std_string_dtor_0090F508(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F513(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F51E(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F529(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F534(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F53F(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F54A(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F555(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F560(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F56B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F576(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F581(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F58C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F597(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F5A2(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F5AD(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F5B8(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F5C3(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F5CE(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F5D9(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F5E4(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F5EF(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F5FA(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F605(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F610(uint32_t frame);
uint32_t tail_std_string_dtor_0090F61B(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F626(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F631(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F63C(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F647(uint32_t frame);
uint32_t eh_handler_0090F652(uint32_t a1);
uint32_t tail_clitemvirus_vtable_init_00_0090F680(uint32_t frame);
uint32_t eh_handler_0090F688(uint32_t a1);
uint32_t tail_clitemback_vtable_init_006_0090F6B0(uint32_t frame);
uint32_t eh_handler_0090F6B8(uint32_t a1);
uint32_t eh_handler_0090F6E0(uint32_t a1);
uint32_t tail_clhudeffectbase_vtable_ini_0090F700(uint32_t frame);
uint32_t eh_handler_0090F708(uint32_t a1);
uint32_t tail_clhudeffectbase_vtable_ini_0090F730(uint32_t frame);
uint32_t tail_004BA390_0090F738(uint32_t frame);
uint32_t eh_handler_0090F746(uint32_t a1);
uint32_t tail_clhudeffectbase_vtable_ini_0090F770(uint32_t frame);
uint32_t tail_004BA390_0090F799(uint32_t frame);
uint32_t eh_handler_0090F7A7(uint32_t a1);
uint32_t tail_clhudeffectbase_vtable_ini_0090F7D0(uint32_t frame);
uint32_t eh_handler_0090F7E5(uint32_t a1);
uint32_t eh_handler_0090F816(uint32_t a1);
uint32_t tail_std_string_dtor_0090F840(uint32_t frame);
uint32_t tail_std_wstring_dtor_0090F848(uint32_t frame);
uint32_t eh_handler_0090F850(uint32_t a1);
uint32_t tail_std_wstring_dtor_0090F880(uint32_t frame);
uint32_t tail_std_wstring_dtor_0090F888(uint32_t frame);
uint32_t tail_std_wstring_dtor_0090F890(uint32_t frame);
uint32_t tail_std_wstring_dtor_0090F898(uint32_t frame);
uint32_t tail_std_wstring_dtor_0090F8AE(uint32_t frame);
uint32_t tail_std_string_dtor_0090F8B6(uint32_t frame);
uint32_t eh_handler_0090F8BE(uint32_t a1);
uint32_t tail_std_string_dtor_0090F8F0(uint32_t frame);
uint32_t tail_defaultvalueallocator_vtab_0090F8FB(uint32_t frame);
uint32_t tail_00485AC0_0090F906(uint32_t frame);
uint32_t eh_handler_0090F911(uint32_t a1);
uint32_t tail_defaultvalueallocator_vtab_0090F940(uint32_t frame);
uint32_t tail_fastwriter_vtable_init_004_0090F948(uint32_t frame);
uint32_t tail_std_string_dtor_0090F950(uint32_t frame);
uint32_t eh_handler_0090F958(uint32_t a1);
uint32_t tail_std_wstring_dtor_0090F980(uint32_t frame);
uint32_t eh_handler_0090F98B(uint32_t a1);
uint32_t tail_0047BDD0_0090F9C0(uint32_t frame);
uint32_t tail_0047BDD0_0090F9CB(uint32_t frame);
uint32_t tail_0047BDD0_0090F9D6(uint32_t frame);
uint32_t tail_std_string_dtor_0090F9E1(uint32_t frame);
uint32_t eh_handler_0090F9EC(uint32_t a1);
uint32_t tail_00470410_0090FA20(uint32_t frame);
uint32_t tail_std_string_dtor_0090FA2B(uint32_t frame);
uint32_t tail_0047BDD0_0090FA36(uint32_t frame);
uint32_t tail_0047BDD0_0090FA41(uint32_t frame);
uint32_t tail_0047BDD0_0090FA4C(uint32_t frame);
uint32_t tail_0046EDA0_0090FA57(uint32_t frame);
uint32_t tail_0047CB60_0090FA62(uint32_t frame);
uint32_t tail_0047B660_0090FA6D(uint32_t frame);
uint32_t tail_0047CB60_0090FA78(uint32_t frame);
uint32_t tail_005F4C20_0090FA83(uint32_t frame);
uint32_t tail_std_string_dtor_0090FA8E(uint32_t frame);
uint32_t tail_std_string_dtor_0090FA99(uint32_t frame);
uint32_t tail_std_string_dtor_0090FAA4(uint32_t frame);
uint32_t eh_handler_0090FAAF(uint32_t a1);
uint32_t tail_0046EDA0_0090FAE0(uint32_t frame);
uint32_t tail_std_string_dtor_0090FAEB(uint32_t frame);
uint32_t eh_handler_0090FAF6(uint32_t a1);
uint32_t tail_std_wstring_dtor_0090FB30(uint32_t frame);
uint32_t eh_handler_0090FB38(uint32_t a1);
uint32_t eh_handler_0090FB60(uint32_t a1);
extern uint32_t g_00A953D8; // 0x00A953D8
extern uint32_t g_00A953E8; // 0x00A953E8
extern uint32_t g_00A953EC; // 0x00A953EC
extern uint32_t g_00A9EBBC; // 0x00A9EBBC
extern uint32_t g_00A9EBCC; // 0x00A9EBCC
extern uint32_t g_00A9EBD0; // 0x00A9EBD0
extern uint32_t g_00A9EBF4; // 0x00A9EBF4
extern uint32_t g_00A9EBF8; // 0x00A9EBF8
extern uint32_t g_00A9EBFC; // 0x00A9EBFC
extern uint32_t g_00A9EC0C; // 0x00A9EC0C
extern uint32_t g_00A9EC10; // 0x00A9EC10
extern uint32_t g_00A9EC18; // 0x00A9EC18
extern uint32_t g_00A9EC28; // 0x00A9EC28
extern uint32_t g_00A9EC2C; // 0x00A9EC2C
extern uint32_t g_00A9EC34; // 0x00A9EC34
extern uint32_t g_00A9EC44; // 0x00A9EC44
extern uint32_t g_00A9EC48; // 0x00A9EC48
extern uint32_t g_00A9EC50; // 0x00A9EC50
extern uint32_t g_00A9EC54; // 0x00A9EC54
extern uint32_t g_00A9EC58; // 0x00A9EC58
extern uint32_t g_00A9EC68; // 0x00A9EC68
extern uint32_t g_00A9EC6C; // 0x00A9EC6C
extern uint32_t g_00A9EC74; // 0x00A9EC74
extern uint32_t g_00A9EC84; // 0x00A9EC84
extern uint32_t g_00A9EC88; // 0x00A9EC88
extern uint32_t g_00A9EC90; // 0x00A9EC90
extern uint32_t g_00A9ECA0; // 0x00A9ECA0
extern uint32_t g_00A9ECA4; // 0x00A9ECA4
extern uint32_t g_00A9ECAC; // 0x00A9ECAC
extern uint32_t g_00A9ECB0; // 0x00A9ECB0
extern uint32_t g_00A9ECB4; // 0x00A9ECB4
extern uint32_t g_00A9ECC4; // 0x00A9ECC4
extern uint32_t g_00A9ECC8; // 0x00A9ECC8
extern uint32_t g_00A9ECD0; // 0x00A9ECD0
extern uint32_t g_00A9ECE0; // 0x00A9ECE0
extern uint32_t g_00A9ECE4; // 0x00A9ECE4
extern uint32_t g_00A9ECEC; // 0x00A9ECEC
extern uint32_t g_00A9ECFC; // 0x00A9ECFC
extern uint32_t g_00A9ED00; // 0x00A9ED00
extern uint32_t g_00A9ED08; // 0x00A9ED08
extern uint32_t g_00A9ED0C; // 0x00A9ED0C
extern uint32_t g_00A9ED10; // 0x00A9ED10
extern uint32_t g_00A9ED20; // 0x00A9ED20
extern uint32_t g_00A9ED24; // 0x00A9ED24
extern uint32_t g_00A9ED2C; // 0x00A9ED2C
extern uint32_t g_00A9ED3C; // 0x00A9ED3C
extern uint32_t g_00A9ED40; // 0x00A9ED40
extern uint32_t g_00A9ED48; // 0x00A9ED48
extern uint32_t g_00A9ED58; // 0x00A9ED58
extern uint32_t g_00A9ED5C; // 0x00A9ED5C
extern uint32_t g_00A9ED64; // 0x00A9ED64
extern uint32_t g_00A9ED68; // 0x00A9ED68
extern uint32_t g_00A9ED6C; // 0x00A9ED6C
extern uint32_t g_00A9ED7C; // 0x00A9ED7C
extern uint32_t g_00A9ED80; // 0x00A9ED80
extern uint32_t g_00A9ED88; // 0x00A9ED88
extern uint32_t g_00A9ED98; // 0x00A9ED98
extern uint32_t g_00A9ED9C; // 0x00A9ED9C
extern uint32_t g_00A9EDA4; // 0x00A9EDA4
extern uint32_t g_00A9EDB4; // 0x00A9EDB4
extern uint32_t g_00A9EDB8; // 0x00A9EDB8
extern uint32_t g_00A9EDC0; // 0x00A9EDC0
extern uint32_t g_00A9EDC4; // 0x00A9EDC4
extern uint32_t g_00A9EDC8; // 0x00A9EDC8
extern uint32_t g_00A9EDD8; // 0x00A9EDD8
extern uint32_t g_00A9EDDC; // 0x00A9EDDC
extern uint32_t g_00A9EDE4; // 0x00A9EDE4
extern uint32_t g_00A9EDF4; // 0x00A9EDF4
extern uint32_t g_00A9EDF8; // 0x00A9EDF8
extern uint32_t g_00A9EE00; // 0x00A9EE00
extern uint32_t g_00A9EE10; // 0x00A9EE10
extern uint32_t g_00A9EE14; // 0x00A9EE14
extern uint32_t g_00A9EE1C; // 0x00A9EE1C
extern uint32_t g_00A9EE20; // 0x00A9EE20
extern uint32_t g_00A9EE24; // 0x00A9EE24
extern uint32_t g_00A9EE34; // 0x00A9EE34
extern uint32_t g_00A9EE38; // 0x00A9EE38
extern uint32_t g_00A9EE40; // 0x00A9EE40
extern uint32_t g_00A9EE50; // 0x00A9EE50
extern uint32_t g_00A9EE54; // 0x00A9EE54
extern uint32_t g_00A9EE5C; // 0x00A9EE5C
extern uint32_t g_00A9EE6C; // 0x00A9EE6C
extern uint32_t g_00A9EE70; // 0x00A9EE70
extern uint32_t g_00A9EE78; // 0x00A9EE78
extern uint32_t g_00A9EE7C; // 0x00A9EE7C
extern uint32_t g_00A9EE80; // 0x00A9EE80
extern uint32_t g_00A9EE90; // 0x00A9EE90
extern uint32_t g_00A9EE94; // 0x00A9EE94
extern uint32_t g_00A9EE9C; // 0x00A9EE9C
extern uint32_t g_00A9EEAC; // 0x00A9EEAC
extern uint32_t g_00A9EEB0; // 0x00A9EEB0
extern uint32_t g_00A9EEB8; // 0x00A9EEB8
extern uint32_t g_00A9EEC8; // 0x00A9EEC8
extern uint32_t g_00A9EECC; // 0x00A9EECC
extern uint32_t g_00A9EED4; // 0x00A9EED4
extern uint32_t g_00A9EED8; // 0x00A9EED8
extern uint32_t g_00A9EEDC; // 0x00A9EEDC
extern uint32_t g_00A9EEEC; // 0x00A9EEEC
extern uint32_t g_00A9EEF0; // 0x00A9EEF0
extern uint32_t g_00A9EEF8; // 0x00A9EEF8
extern uint32_t g_00A9EF08; // 0x00A9EF08
extern uint32_t g_00A9EF0C; // 0x00A9EF0C
extern uint32_t g_00A9EF14; // 0x00A9EF14
extern uint32_t g_00A9EF24; // 0x00A9EF24
extern uint32_t g_00A9EF28; // 0x00A9EF28
extern uint32_t g_00A9EF30; // 0x00A9EF30
extern uint32_t g_00A9EF34; // 0x00A9EF34
extern uint32_t g_00A9EF38; // 0x00A9EF38
extern uint32_t g_00A9EF48; // 0x00A9EF48
extern uint32_t g_00A9EF4C; // 0x00A9EF4C
extern uint32_t g_00A9EF54; // 0x00A9EF54
extern uint32_t g_00A9EF64; // 0x00A9EF64
extern uint32_t g_00A9EF68; // 0x00A9EF68
extern uint32_t g_00A9EF70; // 0x00A9EF70
extern uint32_t g_00A9EF80; // 0x00A9EF80
extern uint32_t g_00A9EF84; // 0x00A9EF84
extern uint32_t g_00A9EF8C; // 0x00A9EF8C
extern uint32_t g_00A9EF90; // 0x00A9EF90
extern uint32_t g_00A9EF94; // 0x00A9EF94
extern uint32_t g_00A9EFA4; // 0x00A9EFA4
extern uint32_t g_00A9EFA8; // 0x00A9EFA8
extern uint32_t g_00A9EFB0; // 0x00A9EFB0
extern uint32_t g_00A9EFC0; // 0x00A9EFC0
extern uint32_t g_00A9EFC4; // 0x00A9EFC4
extern uint32_t g_00A9EFCC; // 0x00A9EFCC
extern uint32_t g_00A9EFDC; // 0x00A9EFDC
extern uint32_t g_00A9EFE0; // 0x00A9EFE0
extern uint32_t g_00A9EFE8; // 0x00A9EFE8
extern uint32_t g_00A9EFEC; // 0x00A9EFEC
extern uint32_t g_00A9F204; // 0x00A9F204
extern uint32_t g_00A9F214; // 0x00A9F214
extern uint32_t g_00A9F218; // 0x00A9F218
extern uint32_t g_00A9F220; // 0x00A9F220
extern uint32_t g_00A9F230; // 0x00A9F230
extern uint32_t g_00A9F234; // 0x00A9F234
extern uint32_t g_00A9F2E8; // 0x00A9F2E8
extern uint32_t g_00A9F2F8; // 0x00A9F2F8
extern uint32_t g_00A9F2FC; // 0x00A9F2FC
extern uint32_t g_00A9F3A4; // 0x00A9F3A4
extern uint32_t g_00A9F3B4; // 0x00A9F3B4
extern uint32_t g_00A9F3B8; // 0x00A9F3B8
extern uint32_t g_00A9F3C0; // 0x00A9F3C0
extern uint32_t g_00A9F3D0; // 0x00A9F3D0
extern uint32_t g_00A9F3D4; // 0x00A9F3D4
extern uint32_t g_00A9F3DC; // 0x00A9F3DC
extern uint32_t g_00A9F3EC; // 0x00A9F3EC
extern uint32_t g_00A9F3F0; // 0x00A9F3F0
extern uint32_t g_00A9F3F8; // 0x00A9F3F8
extern uint32_t g_00A9F408; // 0x00A9F408
extern uint32_t g_00A9F40C; // 0x00A9F40C
extern uint32_t g_00A9F414; // 0x00A9F414
extern uint32_t g_00A9F424; // 0x00A9F424
extern uint32_t g_00A9F428; // 0x00A9F428
extern uint32_t g_00A9F430; // 0x00A9F430
extern uint32_t g_00A9F440; // 0x00A9F440
extern uint32_t g_00A9F444; // 0x00A9F444
extern uint32_t g_00A9F44C; // 0x00A9F44C
extern uint32_t g_00A9F45C; // 0x00A9F45C
extern uint32_t g_00A9F460; // 0x00A9F460
extern uint32_t g_00A9F468; // 0x00A9F468
extern uint32_t g_00A9F478; // 0x00A9F478
extern uint32_t g_00A9F47C; // 0x00A9F47C
extern uint32_t g_00AAA6C8; // 0x00AAA6C8
extern uint32_t g_00EB59C8; // 0x00EB59C8
extern uint32_t g_00EB59CC; // 0x00EB59CC
extern uint32_t g_00EB59D0; // 0x00EB59D0
extern uint32_t g_00EBBF88; // 0x00EBBF88
extern uint32_t g_00EBC650; // 0x00EBC650
extern uint32_t g_00EBC654; // 0x00EBC654
extern uint32_t g_00EC28B0; // 0x00EC28B0
// Reconstructed functions.
uint32_t tail_std_string_dtor_0090FB80(uint32_t a0);
uint32_t tail_00835430_0090FB88(uint32_t a0);
uint32_t tail_std_string_dtor_0090FB90(uint32_t a0);
uint32_t eh_handler_0090FBBA(uint32_t a1);
uint32_t tail_basic_ifstream_vtable_init_0090FBE0(uint32_t a0);
uint32_t tail_std_string_dtor_0090FBEB(uint32_t a0);
uint32_t tail_std_string_dtor_0090FBF3(uint32_t a0);
uint32_t eh_handler_0090FBFB(uint32_t a1);
uint32_t tail_clresource_vtable_init_004_0090FC30(uint32_t a0);
uint32_t tail_00834B90_0090FC38(uint32_t a0);
uint32_t eh_handler_0090FC43(uint32_t a1);
uint32_t tail_std_string_dtor_0090FC60(uint32_t a0);
uint32_t tail_std_string_dtor_0090FC68(uint32_t a0);
uint32_t tail_clcsvobject_vtable_init_00_0090FC70(uint32_t a0);
uint32_t tail_std_string_dtor_0090FC78(uint32_t a0);
uint32_t eh_handler_0090FC80(uint32_t a1);
uint32_t tail_clmodebase_vtable_init_008_0090FCB0(uint32_t a0);
uint32_t eh_handler_0090FCB8(uint32_t a1);
uint32_t tail_clmodebase_vtable_init_008_0090FCE0(uint32_t a0);
uint32_t eh_handler_0090FCFE(uint32_t a1);
uint32_t tail_0060D900_0090FD36(uint32_t a0);
uint32_t tail_shared_ptr_decref_0090FD41(uint32_t a0);
uint32_t tail_shared_ptr_decref_0090FD4F(uint32_t a0);
uint32_t eh_handler_0090FD6C(uint32_t a1);
uint32_t tail_0060D900_0090FD90(uint32_t a0);
uint32_t tail_shared_ptr_decref_0090FD98(uint32_t a0);
uint32_t eh_handler_0090FDA3(uint32_t a1);
uint32_t tail_shared_ptr_decref_0090FDC0(uint32_t a0);
uint32_t tail_0060D900_0090FDC8(uint32_t a0);
uint32_t tail_shared_ptr_decref_0090FDD3(uint32_t a0);
uint32_t tail_0060D900_0090FDDE(uint32_t a0);
uint32_t tail_shared_ptr_decref_0090FDE9(uint32_t a0);
uint32_t tail_shared_ptr_decref_0090FDF4(uint32_t a0);
uint32_t tail_shared_ptr_decref_0090FDFF(uint32_t a0);
uint32_t tail_shared_ptr_decref_0090FE0A(uint32_t a0);
uint32_t tail_shared_ptr_decref_0090FE15(uint32_t a0);
uint32_t tail_shared_ptr_decref_0090FE20(uint32_t a0);
uint32_t tail_shared_ptr_decref_0090FE41(uint32_t a0);
uint32_t tail_0060D900_0090FE4C(uint32_t a0);
uint32_t tail_0060D900_0090FE6D(uint32_t a0);
uint32_t tail_shared_ptr_decref_0090FE7B(uint32_t a0);
uint32_t tail_shared_ptr_decref_0090FE89(uint32_t a0);
uint32_t tail_shared_ptr_decref_0090FE97(uint32_t a0);
uint32_t tail_shared_ptr_decref_0090FEA5(uint32_t a0);
uint32_t tail_shared_ptr_decref_0090FEB3(uint32_t a0);
uint32_t tail_0060D900_0090FEC1(uint32_t a0);
uint32_t tail_0060D900_0090FECF(uint32_t a0);
uint32_t tail_0060D900_0090FEDD(uint32_t a0);
uint32_t tail_shared_ptr_decref_0090FEEB(uint32_t a0);
uint32_t tail_0060D900_0090FEF9(uint32_t a0);
uint32_t tail_0060D900_0090FF07(uint32_t a0);
uint32_t tail_0060D900_0090FF15(uint32_t a0);
uint32_t tail_0060D900_0090FF23(uint32_t a0);
uint32_t tail_0060D900_0090FF31(uint32_t a0);
uint32_t tail_shared_ptr_decref_0090FF3F(uint32_t a0);
uint32_t tail_shared_ptr_decref_0090FF4D(uint32_t a0);
uint32_t tail_shared_ptr_decref_0090FF5B(uint32_t a0);
uint32_t tail_shared_ptr_decref_0090FF81(uint32_t a0);
uint32_t tail_shared_ptr_decref_0090FF8F(uint32_t a0);
uint32_t tail_shared_ptr_decref_0090FF9D(uint32_t a0);
uint32_t eh_handler_0090FFAB(uint32_t a1);
uint32_t empty_stub_0090FFCE(...);
uint32_t tail_shared_ptr_decref_0090FFD0(uint32_t a0);
uint32_t tail_0060D900_0090FFD8(uint32_t a0);
uint32_t tail_shared_ptr_decref_0090FFE3(uint32_t a0);
uint32_t tail_0060D900_0090FFEE(uint32_t a0);
uint32_t tail_shared_ptr_decref_0090FFF9(uint32_t a0);
uint32_t tail_shared_ptr_decref_00910004(uint32_t a0);
uint32_t tail_shared_ptr_decref_0091000F(uint32_t a0);
uint32_t tail_shared_ptr_decref_0091001A(uint32_t a0);
uint32_t tail_shared_ptr_decref_00910025(uint32_t a0);
uint32_t tail_shared_ptr_decref_00910030(uint32_t a0);
uint32_t tail_shared_ptr_decref_00910051(uint32_t a0);
uint32_t tail_0060D900_0091005C(uint32_t a0);
uint32_t tail_0060D900_0091007D(uint32_t a0);
uint32_t tail_shared_ptr_decref_0091008B(uint32_t a0);
uint32_t tail_shared_ptr_decref_00910099(uint32_t a0);
uint32_t tail_shared_ptr_decref_009100A7(uint32_t a0);
uint32_t tail_shared_ptr_decref_009100B5(uint32_t a0);
uint32_t tail_shared_ptr_decref_009100C3(uint32_t a0);
uint32_t tail_0060D900_009100D1(uint32_t a0);
uint32_t tail_0060D900_009100DF(uint32_t a0);
uint32_t tail_0060D900_009100ED(uint32_t a0);
uint32_t tail_shared_ptr_decref_009100FB(uint32_t a0);
uint32_t tail_0060D900_00910109(uint32_t a0);
uint32_t tail_0060D900_00910117(uint32_t a0);
uint32_t tail_0060D900_00910125(uint32_t a0);
uint32_t tail_0060D900_00910133(uint32_t a0);
uint32_t tail_0060D900_00910141(uint32_t a0);
uint32_t tail_shared_ptr_decref_0091014F(uint32_t a0);
uint32_t tail_shared_ptr_decref_0091015D(uint32_t a0);
uint32_t tail_shared_ptr_decref_0091016B(uint32_t a0);
uint32_t eh_handler_00910179(uint32_t a1);
uint32_t tail_0060D900_009101A0(uint32_t a0);
uint32_t tail_shared_ptr_decref_009101AB(uint32_t a0);
uint32_t tail_shared_ptr_decref_009101B6(uint32_t a0);
uint32_t tail_shared_ptr_decref_009101C1(uint32_t a0);
uint32_t tail_shared_ptr_decref_009101CC(uint32_t a0);
uint32_t tail_00433E00_009101D7(uint32_t a0);
uint32_t eh_handler_009101E2(uint32_t a1);
uint32_t tail_0060D900_00910200(uint32_t a0);
uint32_t tail_shared_ptr_decref_00910208(uint32_t a0);
uint32_t tail_shared_ptr_decref_00910213(uint32_t a0);
uint32_t tail_shared_ptr_decref_0091021E(uint32_t a0);
uint32_t tail_shared_ptr_decref_00910229(uint32_t a0);
uint32_t tail_00433E00_00910234(uint32_t a0);
uint32_t tail_chandle_vtable_init_004864_00910242(uint32_t a0);
uint32_t eh_handler_00910250(uint32_t a1);
uint32_t tail_0060D900_00910286(uint32_t a0);
uint32_t tail_shared_ptr_decref_00910291(uint32_t a0);
uint32_t tail_shared_ptr_decref_0091029C(uint32_t a0);
uint32_t tail_shared_ptr_decref_009102A7(uint32_t a0);
uint32_t eh_handler_009102B2(uint32_t a1);
uint32_t tail_0060D900_009102D0(uint32_t a0);
uint32_t tail_shared_ptr_decref_009102DB(uint32_t a0);
uint32_t tail_shared_ptr_decref_009102E6(uint32_t a0);
uint32_t tail_std_string_dtor_009102F1(uint32_t a0);
uint32_t eh_handler_009102FC(uint32_t a1);
uint32_t tail_clsequencemenunetbase_vtab_00910320(uint32_t a0);
uint32_t tail_00769710_00910328(uint32_t a0);
uint32_t eh_handler_00910333(uint32_t a1);
uint32_t tail_std_string_dtor_00910350(uint32_t a0);
uint32_t tail_std_string_dtor_00910358(uint32_t a0);
uint32_t tail_clcsvobject_vtable_init_00_00910360(uint32_t a0);
uint32_t tail_std_string_dtor_00910368(uint32_t a0);
uint32_t eh_handler_00910370(uint32_t a1);
uint32_t tail_std_wstring_dtor_009103A0(uint32_t a0);
uint32_t eh_handler_009103A8(uint32_t a1);
uint32_t tail_std_wstring_dtor_009103D0(uint32_t a0);
uint32_t eh_handler_009103D8(uint32_t a1);
uint32_t tail_std_string_dtor_00910400(uint32_t a0);
uint32_t tail_std_string_dtor_00910408(uint32_t a0);
uint32_t eh_handler_00910410(uint32_t a1);
uint32_t eh_handler_0091092C(uint32_t a1);
uint32_t eh_handler_00910969(uint32_t a1);
uint32_t tail_0060D900_00910990(uint32_t a0);
uint32_t eh_handler_00910998(uint32_t a1);
uint32_t eh_handler_009109CD(uint32_t a1);
uint32_t tail_clhudeffectbase_vtable_ini_009109F0(uint32_t a0);
uint32_t tail_clhudeffectbase_vtable_ini_00910A0A(uint32_t a0);
uint32_t tail_clhudeffectbase_vtable_ini_00910A26(uint32_t a0);
uint32_t eh_handler_00910A33(uint32_t a1);
uint32_t tail_clbasedemoloader_vtable_in_00910A50(uint32_t a0);
uint32_t eh_handler_00910A58(uint32_t a1);
uint32_t eh_handler_00910A96(uint32_t a1);
uint32_t tail_std_wstring_dtor_00910AC0(uint32_t a0);
uint32_t eh_handler_00910AC8(uint32_t a1);
uint32_t tail_005FF330_00910AF0(uint32_t a0);
uint32_t tail_std_string_dtor_00910AFB(uint32_t a0);
uint32_t tail_0047BDD0_00910B06(uint32_t a0);
uint32_t tail_005FF4C0_00910B11(uint32_t a0);
uint32_t tail_std_string_dtor_00910B1C(uint32_t a0);
uint32_t tail_std_string_dtor_00910B27(uint32_t a0);
uint32_t tail_std_string_dtor_00910B32(uint32_t a0);
uint32_t tail_std_string_dtor_00910B3D(uint32_t a0);
uint32_t tail_std_string_dtor_00910B48(uint32_t a0);
uint32_t tail_std_string_dtor_00910B53(uint32_t a0);
uint32_t tail_std_string_dtor_00910B5E(uint32_t a0);
uint32_t tail_std_string_dtor_00910B69(uint32_t a0);
uint32_t tail_std_string_dtor_00910B74(uint32_t a0);
uint32_t tail_std_string_dtor_00910B7F(uint32_t a0);
uint32_t tail_std_string_dtor_00910B8A(uint32_t a0);
uint32_t tail_std_string_dtor_00910B95(uint32_t a0);
uint32_t eh_handler_00910BA0(uint32_t a1);
uint32_t tail_updateinfo_vtable_init_004_00910BD0(uint32_t a0);
uint32_t eh_handler_00910BE6(uint32_t a1);
uint32_t tail_004C1E70_00910C10(uint32_t a0);
uint32_t eh_handler_00910C1D(uint32_t a1);
uint32_t tail_mutex_vtable_init_00483650_00910C40(uint32_t a0);
uint32_t tail_std_wstring_dtor_00910C4B(uint32_t a0);
uint32_t tail_std_wstring_dtor_00910C56(uint32_t a0);
uint32_t tail_std_string_dtor_00910C61(uint32_t a0);
uint32_t tail_mutex_vtable_init_00483650_00910C6C(uint32_t a0);
uint32_t tail_mutex_vtable_init_00483650_00910C77(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_00910C85(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_00910C93(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_00910CA1(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_00910CAF(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_00910CBD(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_00910CCB(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_00910CD9(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_00910CE7(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_00910CF5(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_00910D03(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_00910D11(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_00910D1F(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_00910D2D(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_00910D3B(uint32_t a0);
uint32_t tail_mutex_vtable_init_0084bd70_00910D49(uint32_t a0);
uint32_t tail_0042F9F0_00910D66(uint32_t a0);
uint32_t tail_std_string_dtor_00910D6E(uint32_t a0);
uint32_t tail_std_string_dtor_00910D76(uint32_t a0);
uint32_t tail_clresource_vtable_init_004_00910D7E(uint32_t a0);
uint32_t tail_00834B90_00910D86(uint32_t a0);
uint32_t tail_clcsvobject_vtable_init_00_00910D8E(uint32_t a0);
uint32_t tail_std_string_dtor_00910D96(uint32_t a0);
uint32_t eh_handler_00910D9E(uint32_t a1);
uint32_t tail_std_string_dtor_00910DD0(uint32_t a0);
uint32_t tail_std_string_dtor_00910DDB(uint32_t a0);
uint32_t tail_clresource_vtable_init_004_00910DE6(uint32_t a0);
uint32_t tail_00834B90_00910DF1(uint32_t a0);
uint32_t tail_clcsvobject_vtable_init_00_00910DFC(uint32_t a0);
uint32_t tail_std_string_dtor_00910E07(uint32_t a0);
uint32_t tail_clfilesavesystem_vtable_in_00910E12(uint32_t a0);
uint32_t tail_std_string_dtor_00910E1D(uint32_t a0);
uint32_t tail_std_string_dtor_00910E28(uint32_t a0);
uint32_t eh_handler_00910E33(uint32_t a1);
uint32_t tail_std_string_dtor_00910E70(uint32_t a0);
uint32_t eh_handler_00910E7B(uint32_t a1);
uint32_t tail_std_string_dtor_00910EB0(uint32_t a0);
uint32_t eh_handler_00910EBB(uint32_t a1);
uint32_t tail_clfilesavesystem_vtable_in_00910EF0(uint32_t a0);
uint32_t tail_std_string_dtor_00910EFB(uint32_t a0);
uint32_t tail_std_string_dtor_00910F06(uint32_t a0);
uint32_t tail_std_string_dtor_00910F11(uint32_t a0);
uint32_t tail_std_string_dtor_00910F1C(uint32_t a0);
uint32_t tail_clresource_vtable_init_004_00910F27(uint32_t a0);
uint32_t tail_00834B90_00910F32(uint32_t a0);
uint32_t tail_clcsvobject_vtable_init_00_00910F3D(uint32_t a0);
uint32_t tail_std_string_dtor_00910F48(uint32_t a0);
uint32_t tail_std_wstring_dtor_00910F53(uint32_t a0);
uint32_t eh_handler_00910F5E(uint32_t a1);
uint32_t tail_std_string_dtor_00910F90(uint32_t a0);
uint32_t tail_std_string_dtor_00910F98(uint32_t a0);
uint32_t tail_clresource_vtable_init_004_00910FA0(uint32_t a0);
uint32_t tail_00834B90_00910FA8(uint32_t a0);
uint32_t tail_clcsvobject_vtable_init_00_00910FB0(uint32_t a0);
uint32_t tail_std_string_dtor_00910FB8(uint32_t a0);
uint32_t eh_handler_00910FC0(uint32_t a1);
uint32_t tail_std_string_dtor_00910FF0(uint32_t a0);
uint32_t tail_clresource_vtable_init_004_00910FFB(uint32_t a0);
uint32_t tail_00834B90_00911003(uint32_t a0);
uint32_t tail_clcsvobject_vtable_init_00_0091100B(uint32_t a0);
uint32_t tail_clresource_vtable_init_004_00911013(uint32_t a0);
uint32_t tail_00834B90_0091101B(uint32_t a0);
uint32_t tail_clcsvobject_vtable_init_00_00911023(uint32_t a0);
uint32_t tail_std_string_dtor_0091102B(uint32_t a0);
uint32_t eh_handler_00911033(uint32_t a1);
uint32_t eh_handler_009110A6(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_009110E0(uint32_t a0);
uint32_t tail_std_string_dtor_009110E8(uint32_t a0);
uint32_t tail_chandle_vtable_init_004864_009110F6(uint32_t a0);
uint32_t tail_0047BDD0_00911104(uint32_t a0);
uint32_t eh_handler_00911112(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00911130(uint32_t a0);
uint32_t tail_007729D0_00911174(uint32_t a0);
uint32_t tail_std_string_dtor_0091117F(uint32_t a0);
uint32_t tail_007729D0_009111AE(uint32_t a0);
uint32_t tail_std_string_dtor_009111B9(uint32_t a0);
uint32_t tail_007729D0_009111E8(uint32_t a0);
uint32_t tail_std_string_dtor_009111F3(uint32_t a0);
uint32_t tail_007729D0_00911222(uint32_t a0);
uint32_t tail_std_string_dtor_0091122D(uint32_t a0);
uint32_t tail_007729D0_0091125C(uint32_t a0);
uint32_t tail_std_string_dtor_00911267(uint32_t a0);
uint32_t eh_handler_00911272(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_009112A0(uint32_t a0);
uint32_t tail_shared_ptr_decref_009112A8(uint32_t a0);
uint32_t eh_handler_009112C3(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_009112E0(uint32_t a0);
uint32_t tail_shared_ptr_decref_009112E8(uint32_t a0);
uint32_t tail_shared_ptr_decref_009112F6(uint32_t a0);
uint32_t tail_007729D0_00911328(uint32_t a0);
uint32_t tail_std_string_dtor_00911333(uint32_t a0);
uint32_t tail_007729D0_00911362(uint32_t a0);
uint32_t tail_std_string_dtor_0091136D(uint32_t a0);
uint32_t eh_handler_00911378(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_009113A0(uint32_t a0);
uint32_t tail_shared_ptr_decref_009113A8(uint32_t a0);
uint32_t tail_shared_ptr_decref_009113B6(uint32_t a0);
uint32_t tail_shared_ptr_decref_009113C4(uint32_t a0);
uint32_t eh_handler_009113DF(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00911400(uint32_t a0);
uint32_t tail_shared_ptr_decref_0091140B(uint32_t a0);
uint32_t tail_shared_ptr_decref_0091141C(uint32_t a0);
uint32_t tail_shared_ptr_decref_0091142D(uint32_t a0);
uint32_t tail_shared_ptr_decref_0091143E(uint32_t a0);
uint32_t tail_007729D0_0091147C(uint32_t a0);
uint32_t tail_std_string_dtor_0091148A(uint32_t a0);
uint32_t tail_007729D0_009114C5(uint32_t a0);
uint32_t tail_std_string_dtor_009114D3(uint32_t a0);
uint32_t tail_007729D0_0091150E(uint32_t a0);
uint32_t tail_std_string_dtor_0091151C(uint32_t a0);
uint32_t tail_007729D0_00911557(uint32_t a0);
uint32_t tail_std_string_dtor_00911565(uint32_t a0);
uint32_t tail_tail_008494d0_00433f70_00911573(uint32_t a0);
uint32_t eh_handler_0091157E(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_009115B0(uint32_t a0);
uint32_t tail_shared_ptr_decref_009115B8(uint32_t a0);
uint32_t tail_shared_ptr_decref_009115C6(uint32_t a0);
uint32_t eh_handler_009115E1(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00911600(uint32_t a0);
uint32_t tail_shared_ptr_decref_00911608(uint32_t a0);
uint32_t tail_shared_ptr_decref_00911616(uint32_t a0);
uint32_t tail_007729D0_0091168A(uint32_t a0);
uint32_t tail_std_string_dtor_00911695(uint32_t a0);
uint32_t tail_007729D0_009116C4(uint32_t a0);
uint32_t tail_std_string_dtor_009116CF(uint32_t a0);
uint32_t eh_handler_009116DA(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00911700(uint32_t a0);
uint32_t tail_shared_ptr_decref_00911708(uint32_t a0);
uint32_t tail_shared_ptr_decref_00911716(uint32_t a0);
uint32_t eh_handler_00911731(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00911750(uint32_t a0);
uint32_t tail_shared_ptr_decref_00911758(uint32_t a0);
uint32_t tail_shared_ptr_decref_00911766(uint32_t a0);
uint32_t tail_007729D0_00911798(uint32_t a0);
uint32_t tail_std_string_dtor_009117A3(uint32_t a0);
uint32_t tail_007729D0_009117D2(uint32_t a0);
uint32_t tail_std_string_dtor_009117DD(uint32_t a0);
uint32_t tail_0060D900_009117E8(uint32_t a0);
uint32_t eh_handler_009117FB(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00911820(uint32_t a0);
uint32_t tail_shared_ptr_decref_00911828(uint32_t a0);
uint32_t eh_handler_00911843(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00911860(uint32_t a0);
uint32_t tail_shared_ptr_decref_00911868(uint32_t a0);
uint32_t tail_shared_ptr_decref_00911876(uint32_t a0);
uint32_t eh_handler_009118F0(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00911920(uint32_t a0);
uint32_t tail_004BA390_00911928(uint32_t a0);
uint32_t eh_handler_00911943(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00911960(uint32_t a0);
uint32_t tail_004BA390_00911973(uint32_t a0);
uint32_t eh_handler_0091198C(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_009119B0(uint32_t a0);
uint32_t eh_handler_009119C5(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_009119E0(uint32_t a0);
uint32_t tail_004BA390_009119E8(uint32_t a0);
uint32_t eh_handler_00911A03(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00911A20(uint32_t a0);
uint32_t tail_004BA390_00911A5F(uint32_t a0);
uint32_t eh_handler_00911A6D(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00911A90(uint32_t a0);
uint32_t tail_shared_ptr_decref_00911A98(uint32_t a0);
uint32_t tail_0047BDD0_00911AA6(uint32_t a0);
uint32_t tail_0047BDD0_00911AB4(uint32_t a0);
uint32_t eh_handler_00911ACF(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00911AF0(uint32_t a0);
uint32_t tail_shared_ptr_decref_00911AFB(uint32_t a0);
uint32_t tail_shared_ptr_decref_00911B0C(uint32_t a0);
uint32_t tail_007729D0_00911B41(uint32_t a0);
uint32_t tail_std_string_dtor_00911B4C(uint32_t a0);
uint32_t tail_007729D0_00911B7B(uint32_t a0);
uint32_t tail_std_string_dtor_00911B86(uint32_t a0);
uint32_t tail_00433E00_00911B91(uint32_t a0);
uint32_t eh_handler_00911B99(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00911BD0(uint32_t a0);
uint32_t tail_shared_ptr_decref_00911BD8(uint32_t a0);
uint32_t tail_shared_ptr_decref_00911BE6(uint32_t a0);
uint32_t tail_007729D0_00911C18(uint32_t a0);
uint32_t tail_std_string_dtor_00911C23(uint32_t a0);
uint32_t tail_007729D0_00911C52(uint32_t a0);
uint32_t tail_std_string_dtor_00911C5D(uint32_t a0);
uint32_t eh_handler_00911C68(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00911C90(uint32_t a0);
uint32_t eh_handler_00911C98(uint32_t a1);
uint32_t eh_handler_00911CCD(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00911CF0(uint32_t a0);
uint32_t tail_shared_ptr_decref_00911CF8(uint32_t a0);
uint32_t tail_007729D0_00911D2A(uint32_t a0);
uint32_t tail_std_string_dtor_00911D35(uint32_t a0);
uint32_t eh_handler_00911D40(uint32_t a1);
uint32_t tail_shared_ptr_decref_00911D7D(uint32_t a0);
uint32_t tail_007CE190_00911D8E(uint32_t a0);
uint32_t tail_shared_ptr_decref_00911D9E(uint32_t a0);
uint32_t tail_tail_008494d0_00433f70_00911DA6(uint32_t a0);
uint32_t eh_handler_00911DAE(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00911DE0(uint32_t a0);
uint32_t tail_tail_008494d0_00433f70_00911DE8(uint32_t a0);
uint32_t tail_shared_ptr_decref_00911DF6(uint32_t a0);
uint32_t tail_007CE190_00911E04(uint32_t a0);
uint32_t eh_handler_00911E1E(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00911E40(uint32_t a0);
uint32_t tail_shared_ptr_decref_00911E48(uint32_t a0);
uint32_t eh_handler_00911E63(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00911E80(uint32_t a0);
uint32_t eh_handler_00911E95(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00911EB0(uint32_t a0);
uint32_t tail_shared_ptr_decref_00911EB8(uint32_t a0);
uint32_t tail_shared_ptr_decref_00911EC6(uint32_t a0);
uint32_t tail_shared_ptr_decref_00911ED4(uint32_t a0);
uint32_t tail_shared_ptr_decref_00911EE2(uint32_t a0);
uint32_t tail_shared_ptr_decref_00911EF0(uint32_t a0);
uint32_t tail_00433E00_00911EFE(uint32_t a0);
uint32_t tail_004BA390_00911F0C(uint32_t a0);
uint32_t eh_handler_00911F27(uint32_t a1);
uint32_t eh_handler_00911F5B(uint32_t a1);
uint32_t eh_handler_00911F8B(uint32_t a1);
uint32_t eh_handler_00911FC9(uint32_t a1);
uint32_t eh_handler_00912009(uint32_t a1);
uint32_t tail_0060D900_00912030(uint32_t a0);
uint32_t tail_00772A20_00912038(uint32_t a0);
uint32_t eh_handler_00912040(uint32_t a1);
uint32_t tail_0060D900_00912060(uint32_t a0);
uint32_t eh_handler_00912068(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00912090(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912098(uint32_t a0);
uint32_t tail_shared_ptr_decref_009120B5(uint32_t a0);
uint32_t tail_shared_ptr_decref_009120C3(uint32_t a0);
uint32_t tail_shared_ptr_decref_009120D1(uint32_t a0);
uint32_t eh_handler_009120FB(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00912120(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912128(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912145(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912153(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912161(uint32_t a0);
uint32_t tail_shared_ptr_decref_0091217E(uint32_t a0);
uint32_t tail_007729D0_009121B0(uint32_t a0);
uint32_t tail_std_string_dtor_009121BB(uint32_t a0);
uint32_t tail_007729D0_009121EA(uint32_t a0);
uint32_t tail_std_string_dtor_009121F5(uint32_t a0);
uint32_t tail_007729D0_00912224(uint32_t a0);
uint32_t tail_std_string_dtor_0091222F(uint32_t a0);
uint32_t tail_007729D0_0091225E(uint32_t a0);
uint32_t tail_std_string_dtor_00912269(uint32_t a0);
uint32_t tail_007729D0_00912298(uint32_t a0);
uint32_t tail_std_string_dtor_009122A3(uint32_t a0);
uint32_t eh_handler_009122AE(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_009122E0(uint32_t a0);
uint32_t tail_shared_ptr_decref_009122E8(uint32_t a0);
uint32_t tail_shared_ptr_decref_009122F6(uint32_t a0);
uint32_t eh_handler_00912311(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00912330(uint32_t a0);
uint32_t tail_shared_ptr_decref_0091237A(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912388(uint32_t a0);
uint32_t tail_007729D0_009123BA(uint32_t a0);
uint32_t tail_std_string_dtor_009123C5(uint32_t a0);
uint32_t tail_007729D0_009123F4(uint32_t a0);
uint32_t tail_std_string_dtor_009123FF(uint32_t a0);
uint32_t eh_handler_0091240A(uint32_t a1);
uint32_t tail_0060D900_00912488(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912493(uint32_t a0);
uint32_t tail_shared_ptr_decref_0091249E(uint32_t a0);
uint32_t tail_shared_ptr_decref_009124A9(uint32_t a0);
uint32_t tail_shared_ptr_decref_009124B4(uint32_t a0);
uint32_t tail_00433E00_009124BF(uint32_t a0);
uint32_t tail_0060D900_009124CA(uint32_t a0);
uint32_t tail_007729D0_009124F6(uint32_t a0);
uint32_t tail_std_string_dtor_00912501(uint32_t a0);
uint32_t tail_007729D0_00912530(uint32_t a0);
uint32_t tail_std_string_dtor_0091253B(uint32_t a0);
uint32_t tail_007729D0_0091256A(uint32_t a0);
uint32_t tail_std_string_dtor_00912575(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912580(uint32_t a0);
uint32_t eh_handler_00912588(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_009125B0(uint32_t a0);
uint32_t tail_shared_ptr_decref_009125FA(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912608(uint32_t a0);
uint32_t tail_007729D0_0091263A(uint32_t a0);
uint32_t tail_std_string_dtor_00912645(uint32_t a0);
uint32_t tail_007729D0_00912674(uint32_t a0);
uint32_t tail_std_string_dtor_0091267F(uint32_t a0);
uint32_t eh_handler_0091268A(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_009126B0(uint32_t a0);
uint32_t tail_shared_ptr_decref_009126B8(uint32_t a0);
uint32_t tail_007729D0_009126EA(uint32_t a0);
uint32_t tail_std_string_dtor_009126F5(uint32_t a0);
uint32_t eh_handler_00912700(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00912730(uint32_t a0);
uint32_t eh_handler_00912745(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00912760(uint32_t a0);
uint32_t tail_007729D0_009127A4(uint32_t a0);
uint32_t tail_std_string_dtor_009127AF(uint32_t a0);
uint32_t tail_007729D0_009127DE(uint32_t a0);
uint32_t tail_std_string_dtor_009127E9(uint32_t a0);
uint32_t tail_007729D0_00912818(uint32_t a0);
uint32_t tail_std_string_dtor_00912823(uint32_t a0);
uint32_t tail_007729D0_00912852(uint32_t a0);
uint32_t tail_std_string_dtor_0091285D(uint32_t a0);
uint32_t tail_007729D0_0091288C(uint32_t a0);
uint32_t tail_std_string_dtor_00912897(uint32_t a0);
uint32_t tail_shared_ptr_decref_009128A2(uint32_t a0);
uint32_t tail_shared_ptr_decref_009128AA(uint32_t a0);
uint32_t tail_shared_ptr_decref_009128B2(uint32_t a0);
uint32_t tail_shared_ptr_decref_009128BA(uint32_t a0);
uint32_t tail_shared_ptr_decref_009128C2(uint32_t a0);
uint32_t tail_shared_ptr_decref_009128CA(uint32_t a0);
uint32_t tail_shared_ptr_decref_009128D2(uint32_t a0);
uint32_t eh_handler_009129EF(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00912A20(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912A28(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912A36(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912A44(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912A52(uint32_t a0);
uint32_t eh_handler_00912A6D(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00912A90(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912A98(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912AA6(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912AB4(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912AC2(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912AD0(uint32_t a0);
uint32_t tail_007729D0_00912B02(uint32_t a0);
uint32_t tail_std_string_dtor_00912B0D(uint32_t a0);
uint32_t tail_007729D0_00912B3C(uint32_t a0);
uint32_t tail_std_string_dtor_00912B47(uint32_t a0);
uint32_t tail_007729D0_00912B76(uint32_t a0);
uint32_t tail_std_string_dtor_00912B81(uint32_t a0);
uint32_t tail_007729D0_00912BB0(uint32_t a0);
uint32_t tail_std_string_dtor_00912BBB(uint32_t a0);
uint32_t tail_007729D0_00912BEA(uint32_t a0);
uint32_t tail_std_string_dtor_00912BF5(uint32_t a0);
uint32_t tail_0060D900_00912C00(uint32_t a0);
uint32_t eh_handler_00912C08(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00912C30(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912C38(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912C46(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912C54(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912C62(uint32_t a0);
uint32_t eh_handler_00912C7D(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00912CA0(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912CA8(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912CB6(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912CC4(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912CD2(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912CE0(uint32_t a0);
uint32_t tail_007729D0_00912D12(uint32_t a0);
uint32_t tail_std_string_dtor_00912D1D(uint32_t a0);
uint32_t tail_007729D0_00912D4C(uint32_t a0);
uint32_t tail_std_string_dtor_00912D57(uint32_t a0);
uint32_t tail_007729D0_00912D86(uint32_t a0);
uint32_t tail_std_string_dtor_00912D91(uint32_t a0);
uint32_t tail_007729D0_00912DC0(uint32_t a0);
uint32_t tail_std_string_dtor_00912DCB(uint32_t a0);
uint32_t tail_007729D0_00912DFA(uint32_t a0);
uint32_t tail_std_string_dtor_00912E05(uint32_t a0);
uint32_t eh_handler_00912E10(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00912E40(uint32_t a0);
uint32_t tail_tail_008494d0_00433f70_00912E48(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912E56(uint32_t a0);
uint32_t eh_handler_00912E71(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00912E90(uint32_t a0);
uint32_t tail_tail_008494d0_00433f70_00912E98(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912EA6(uint32_t a0);
uint32_t tail_007729D0_00912ED8(uint32_t a0);
uint32_t tail_std_string_dtor_00912EE3(uint32_t a0);
uint32_t tail_0060D900_00912EEE(uint32_t a0);
uint32_t eh_handler_00912EF6(uint32_t a1);
uint32_t tail_00433E00_00912F20(uint32_t a0);
uint32_t eh_handler_00912F28(uint32_t a1);
uint32_t tail_0060D900_00912F50(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912F58(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912F63(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912F6E(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912F79(uint32_t a0);
uint32_t tail_00433E00_00912F84(uint32_t a0);
uint32_t tail_chandle_vtable_init_004864_00912F92(uint32_t a0);
uint32_t tail_0060D900_00912FA0(uint32_t a0);
uint32_t eh_handler_00912FA8(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00912FD0(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912FD8(uint32_t a0);
uint32_t tail_shared_ptr_decref_00912FE6(uint32_t a0);
uint32_t tail_007729D0_00913018(uint32_t a0);
uint32_t tail_std_string_dtor_00913023(uint32_t a0);
uint32_t tail_007729D0_00913052(uint32_t a0);
uint32_t tail_std_string_dtor_0091305D(uint32_t a0);
uint32_t eh_handler_00913068(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00913090(uint32_t a0);
uint32_t eh_handler_009130BD(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_009130E0(uint32_t a0);
uint32_t eh_handler_0091312C(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00913150(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913158(uint32_t a0);
uint32_t tail_007729D0_0091318A(uint32_t a0);
uint32_t tail_std_string_dtor_00913195(uint32_t a0);
uint32_t eh_handler_009131A0(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_009131D0(uint32_t a0);
uint32_t tail_shared_ptr_decref_009131D8(uint32_t a0);
uint32_t tail_shared_ptr_decref_009131E6(uint32_t a0);
uint32_t eh_handler_00913201(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00913220(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913228(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913236(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913244(uint32_t a0);
uint32_t tail_007729D0_00913276(uint32_t a0);
uint32_t tail_std_string_dtor_00913281(uint32_t a0);
uint32_t tail_007729D0_009132B0(uint32_t a0);
uint32_t tail_std_string_dtor_009132BB(uint32_t a0);
uint32_t tail_007729D0_009132EA(uint32_t a0);
uint32_t tail_std_string_dtor_009132F5(uint32_t a0);
uint32_t tail_0060D900_00913300(uint32_t a0);
uint32_t eh_handler_00913308(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00913330(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913338(uint32_t a0);
uint32_t eh_handler_00913353(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00913370(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913378(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913386(uint32_t a0);
uint32_t eh_handler_00913394(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_009133B0(uint32_t a0);
uint32_t tail_004BA390_009133D0(uint32_t a0);
uint32_t tail_004BA390_009133DE(uint32_t a0);
uint32_t tail_004BA390_009133EC(uint32_t a0);
uint32_t eh_handler_00913407(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00913430(uint32_t a0);
uint32_t tail_004BA390_0091345B(uint32_t a0);
uint32_t tail_004BA390_00913474(uint32_t a0);
uint32_t tail_004BA390_0091348D(uint32_t a0);
uint32_t tail_004B8CB0_009134A6(uint32_t a0);
uint32_t tail_007729D0_009134D8(uint32_t a0);
uint32_t tail_std_string_dtor_009134E3(uint32_t a0);
uint32_t tail_007729D0_00913512(uint32_t a0);
uint32_t tail_std_string_dtor_0091351D(uint32_t a0);
uint32_t tail_007729D0_0091354C(uint32_t a0);
uint32_t tail_std_string_dtor_00913557(uint32_t a0);
uint32_t tail_007729D0_00913586(uint32_t a0);
uint32_t tail_std_string_dtor_00913591(uint32_t a0);
uint32_t tail_007729D0_009135C0(uint32_t a0);
uint32_t tail_std_string_dtor_009135CB(uint32_t a0);
uint32_t tail_007729D0_009135FA(uint32_t a0);
uint32_t tail_std_string_dtor_00913605(uint32_t a0);
uint32_t tail_007729D0_00913634(uint32_t a0);
uint32_t tail_std_string_dtor_0091363F(uint32_t a0);
uint32_t tail_007729D0_00913673(uint32_t a0);
uint32_t tail_std_string_dtor_0091367E(uint32_t a0);
uint32_t tail_007729D0_009136B2(uint32_t a0);
uint32_t tail_std_string_dtor_009136BD(uint32_t a0);
uint32_t tail_007729D0_009136F1(uint32_t a0);
uint32_t tail_std_string_dtor_009136FC(uint32_t a0);
uint32_t tail_007729D0_00913730(uint32_t a0);
uint32_t tail_std_string_dtor_0091373B(uint32_t a0);
uint32_t eh_handler_009137C1(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_009137F0(uint32_t a0);
uint32_t tail_shared_ptr_decref_009137F8(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913806(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913814(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913822(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913830(uint32_t a0);
uint32_t tail_004BA390_0091383E(uint32_t a0);
uint32_t tail_004BA390_0091384C(uint32_t a0);
uint32_t tail_004BA390_0091385A(uint32_t a0);
uint32_t eh_handler_00913875(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00913890(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913898(uint32_t a0);
uint32_t tail_shared_ptr_decref_009138A6(uint32_t a0);
uint32_t tail_shared_ptr_decref_009138B4(uint32_t a0);
uint32_t tail_shared_ptr_decref_009138C2(uint32_t a0);
uint32_t tail_shared_ptr_decref_009138D0(uint32_t a0);
uint32_t tail_004BA390_009138E9(uint32_t a0);
uint32_t tail_004BA390_00913902(uint32_t a0);
uint32_t tail_004BA390_0091391B(uint32_t a0);
uint32_t tail_004B8CB0_00913934(uint32_t a0);
uint32_t tail_007729D0_00913966(uint32_t a0);
uint32_t tail_std_string_dtor_00913971(uint32_t a0);
uint32_t tail_007729D0_009139A0(uint32_t a0);
uint32_t tail_std_string_dtor_009139AB(uint32_t a0);
uint32_t tail_007729D0_009139DA(uint32_t a0);
uint32_t tail_std_string_dtor_009139E5(uint32_t a0);
uint32_t tail_007729D0_00913A14(uint32_t a0);
uint32_t tail_std_string_dtor_00913A1F(uint32_t a0);
uint32_t tail_007729D0_00913A4E(uint32_t a0);
uint32_t tail_std_string_dtor_00913A59(uint32_t a0);
uint32_t eh_handler_00913A64(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00913A90(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913A98(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913AA6(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913AB4(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913AC2(uint32_t a0);
uint32_t tail_00433E00_00913AE8(uint32_t a0);
uint32_t eh_handler_00913B03(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00913B20(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913B28(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913B36(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913B44(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913B52(uint32_t a0);
uint32_t tail_00433E00_00913BA4(uint32_t a0);
uint32_t tail_007729D0_00913BD6(uint32_t a0);
uint32_t tail_std_string_dtor_00913BE1(uint32_t a0);
uint32_t tail_007729D0_00913C10(uint32_t a0);
uint32_t tail_std_string_dtor_00913C1B(uint32_t a0);
uint32_t tail_007729D0_00913C4A(uint32_t a0);
uint32_t tail_std_string_dtor_00913C55(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913C60(uint32_t a0);
uint32_t eh_handler_00913C68(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00913C90(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913C98(uint32_t a0);
uint32_t eh_handler_00913CA6(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00913CD0(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913CD8(uint32_t a0);
uint32_t tail_007CE190_00913CE6(uint32_t a0);
uint32_t eh_handler_00913D00(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00913D20(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913D2B(uint32_t a0);
uint32_t tail_007CE190_00913D3C(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913D4C(uint32_t a0);
uint32_t tail_0060D900_00913D57(uint32_t a0);
uint32_t tail_tail_008494d0_00433f70_00913D62(uint32_t a0);
uint32_t eh_handler_00913D6A(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00913DA0(uint32_t a0);
uint32_t tail_0060D900_00913DA8(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913DB6(uint32_t a0);
uint32_t eh_handler_00913DD1(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00913DF0(uint32_t a0);
uint32_t tail_0060D900_00913DF8(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913E06(uint32_t a0);
uint32_t tail_0060D900_00913E14(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913E1C(uint32_t a0);
uint32_t tail_0060D900_00913E24(uint32_t a0);
uint32_t eh_handler_00913E2C(uint32_t a1);
uint32_t tail_0060D900_00913E92(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913E9D(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913EA8(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913EB3(uint32_t a0);
uint32_t tail_0060D900_00913EBE(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913EC6(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913ECE(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913ED6(uint32_t a0);
uint32_t eh_handler_00913EDE(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00913F00(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913F08(uint32_t a0);
uint32_t eh_handler_00913F23(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00913F40(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913F48(uint32_t a0);
uint32_t tail_0060D900_00913F56(uint32_t a0);
uint32_t eh_handler_00913F5E(uint32_t a1);
uint32_t tail_0060D900_00913F80(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913F8B(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913F96(uint32_t a0);
uint32_t tail_std_string_dtor_00913FA1(uint32_t a0);
uint32_t tail_0060D900_00913FAC(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913FB4(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913FBC(uint32_t a0);
uint32_t eh_handler_00913FC4(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00913FE0(uint32_t a0);
uint32_t tail_shared_ptr_decref_00913FE8(uint32_t a0);
uint32_t tail_00433E00_00913FF6(uint32_t a0);
uint32_t eh_handler_00913FFE(uint32_t a1);
uint32_t tail_std_string_dtor_00914030(uint32_t a0);
uint32_t eh_handler_00914038(uint32_t a1);
uint32_t tail_std_string_dtor_00914060(uint32_t a0);
uint32_t tail_std_string_dtor_0091406B(uint32_t a0);
uint32_t tail_std_string_dtor_00914073(uint32_t a0);
uint32_t tail_00705260_0091407B(uint32_t a0);
uint32_t eh_handler_00914086(uint32_t a1);
uint32_t tail_clsequencebase_vtable_init_009140C0(uint32_t a0);
uint32_t eh_handler_009140D5(uint32_t a1);
uint32_t tail_clsequencebase_vtable_init_009140F0(uint32_t a0);
uint32_t eh_handler_009140F8(uint32_t a1);
uint32_t tail_std_string_dtor_00914120(uint32_t a0);
uint32_t eh_handler_00914128(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00914150(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914158(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914166(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914174(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914182(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914190(uint32_t a0);
uint32_t tail_shared_ptr_decref_0091419E(uint32_t a0);
uint32_t tail_shared_ptr_decref_009141AC(uint32_t a0);
uint32_t tail_shared_ptr_decref_009141BA(uint32_t a0);
uint32_t tail_shared_ptr_decref_009141C8(uint32_t a0);
uint32_t tail_shared_ptr_decref_009141D6(uint32_t a0);
uint32_t tail_004BA390_009141E4(uint32_t a0);
uint32_t tail_004BA390_009141F2(uint32_t a0);
uint32_t tail_004BA390_00914200(uint32_t a0);
uint32_t tail_004B8CB0_0091420E(uint32_t a0);
uint32_t eh_handler_00914229(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00914250(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914258(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914266(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914274(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914282(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914290(uint32_t a0);
uint32_t tail_shared_ptr_decref_0091429E(uint32_t a0);
uint32_t tail_shared_ptr_decref_009142AC(uint32_t a0);
uint32_t tail_shared_ptr_decref_009142BA(uint32_t a0);
uint32_t tail_shared_ptr_decref_009142C8(uint32_t a0);
uint32_t tail_shared_ptr_decref_009142D6(uint32_t a0);
uint32_t tail_004BA390_009142EF(uint32_t a0);
uint32_t tail_004BA390_00914308(uint32_t a0);
uint32_t tail_004BA390_00914321(uint32_t a0);
uint32_t tail_004B8CB0_0091433A(uint32_t a0);
uint32_t tail_004B8CB0_00914353(uint32_t a0);
uint32_t tail_007729D0_00914385(uint32_t a0);
uint32_t tail_std_string_dtor_00914390(uint32_t a0);
uint32_t tail_007729D0_009143BF(uint32_t a0);
uint32_t tail_std_string_dtor_009143CA(uint32_t a0);
uint32_t tail_007729D0_009143F9(uint32_t a0);
uint32_t tail_std_string_dtor_00914404(uint32_t a0);
uint32_t tail_007729D0_00914433(uint32_t a0);
uint32_t tail_std_string_dtor_0091443E(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914449(uint32_t a0);
uint32_t tail_007729D0_00914475(uint32_t a0);
uint32_t tail_std_string_dtor_00914480(uint32_t a0);
uint32_t tail_shared_ptr_decref_0091448B(uint32_t a0);
uint32_t tail_007729D0_009144B7(uint32_t a0);
uint32_t tail_std_string_dtor_009144C2(uint32_t a0);
uint32_t tail_007729D0_009144F1(uint32_t a0);
uint32_t tail_std_string_dtor_009144FC(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914507(uint32_t a0);
uint32_t eh_handler_0091450F(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_00914540(uint32_t a0);
uint32_t tail_std_string_dtor_00914548(uint32_t a0);
uint32_t tail_007257A0_00914571(uint32_t a0);
uint32_t eh_handler_009145AC(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_009145D0(uint32_t a0);
uint32_t tail_std_string_dtor_009145D8(uint32_t a0);
uint32_t eh_handler_00914601(uint32_t a1);
uint32_t tail_clhttprequestbase_vtable_i_00914620(uint32_t a0);
uint32_t tail_clijsonserializer_vtable_i_00914628(uint32_t a0);
uint32_t tail_0046EDA0_00914636(uint32_t a0);
uint32_t eh_handler_00914644(uint32_t a1);
uint32_t tail_clhttprequestbase_vtable_i_00914660(uint32_t a0);
uint32_t tail_clijsonserializer_vtable_i_00914668(uint32_t a0);
uint32_t tail_00712320_00914676(uint32_t a0);
uint32_t eh_handler_00914684(uint32_t a1);
uint32_t tail_clhttprequestbase_vtable_i_009146A0(uint32_t a0);
uint32_t tail_clijsonserializer_vtable_i_009146A8(uint32_t a0);
uint32_t tail_std_string_dtor_009146B6(uint32_t a0);
uint32_t tail_std_string_dtor_009146C4(uint32_t a0);
uint32_t tail_std_string_dtor_009146D2(uint32_t a0);
uint32_t tail_std_string_dtor_009146E0(uint32_t a0);
uint32_t tail_std_string_dtor_009146EE(uint32_t a0);
uint32_t tail_00470410_009146FC(uint32_t a0);
uint32_t tail_0047CB60_0091470A(uint32_t a0);
uint32_t tail_0046EDA0_00914718(uint32_t a0);
uint32_t tail_0047BDD0_00914726(uint32_t a0);
uint32_t tail_0047BDD0_00914734(uint32_t a0);
uint32_t tail_0047BDD0_00914742(uint32_t a0);
uint32_t tail_0047BDD0_00914750(uint32_t a0);
uint32_t tail_0047B660_0091475E(uint32_t a0);
uint32_t tail_0047BDD0_0091476C(uint32_t a0);
uint32_t tail_0047BDD0_0091477A(uint32_t a0);
uint32_t tail_0047BDD0_00914788(uint32_t a0);
uint32_t tail_0047BDD0_00914796(uint32_t a0);
uint32_t tail_0047B660_009147A4(uint32_t a0);
uint32_t tail_0047BDD0_009147B2(uint32_t a0);
uint32_t tail_std_string_dtor_009147C0(uint32_t a0);
uint32_t tail_00706B70_009147CB(uint32_t a0);
uint32_t tail_005F4C20_009147D9(uint32_t a0);
uint32_t tail_005F4C20_009147E7(uint32_t a0);
uint32_t tail_0047BDD0_009147F5(uint32_t a0);
uint32_t tail_0047BDD0_00914803(uint32_t a0);
uint32_t tail_0047BDD0_00914811(uint32_t a0);
uint32_t tail_0047BDD0_0091481F(uint32_t a0);
uint32_t tail_0047BDD0_0091482D(uint32_t a0);
uint32_t eh_handler_0091483B(uint32_t a1);
uint32_t tail_clhttprequestbase_vtable_i_00914860(uint32_t a0);
uint32_t tail_clijsonserializer_vtable_i_00914868(uint32_t a0);
uint32_t tail_std_string_dtor_00914876(uint32_t a0);
uint32_t tail_std_string_dtor_00914881(uint32_t a0);
uint32_t tail_std_string_dtor_0091488C(uint32_t a0);
uint32_t tail_00705260_00914897(uint32_t a0);
uint32_t tail_0047BDD0_009148A5(uint32_t a0);
uint32_t tail_005F4C20_009148B3(uint32_t a0);
uint32_t tail_007068E0_009148C1(uint32_t a0);
uint32_t eh_handler_009148CF(uint32_t a1);
uint32_t tail_clhttprequestbase_vtable_i_009148F0(uint32_t a0);
uint32_t tail_clijsonserializer_vtable_i_009148F8(uint32_t a0);
uint32_t tail_006FE940_00914906(uint32_t a0);
uint32_t tail_006D32D0_00914914(uint32_t a0);
uint32_t tail_006D32D0_00914922(uint32_t a0);
uint32_t tail_0046F630_00914930(uint32_t a0);
uint32_t tail_std_string_dtor_0091493E(uint32_t a0);
uint32_t tail_std_string_dtor_0091494C(uint32_t a0);
uint32_t tail_std_string_dtor_0091495A(uint32_t a0);
uint32_t tail_std_string_dtor_00914968(uint32_t a0);
uint32_t tail_std_string_dtor_00914976(uint32_t a0);
uint32_t eh_handler_00914984(uint32_t a1);
uint32_t tail_std_string_dtor_009149A0(uint32_t a0);
uint32_t eh_handler_009149A8(uint32_t a1);
uint32_t tail_clhttprequestbase_vtable_i_009149D0(uint32_t a0);
uint32_t tail_clijsonserializer_vtable_i_009149D8(uint32_t a0);
uint32_t tail_std_string_dtor_009149E6(uint32_t a0);
uint32_t tail_std_string_dtor_009149F4(uint32_t a0);
uint32_t tail_0047BDD0_00914A02(uint32_t a0);
uint32_t eh_handler_00914A10(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00914A30(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914A38(uint32_t a0);
uint32_t tail_007729D0_00914A6A(uint32_t a0);
uint32_t tail_std_string_dtor_00914A75(uint32_t a0);
uint32_t eh_handler_00914A80(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00914AB0(uint32_t a0);
uint32_t tail_0060D900_00914AC7(uint32_t a0);
uint32_t tail_00786D70_00914AE4(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914AF1(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914AFF(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914B0D(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914B1B(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914B29(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914B37(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914B45(uint32_t a0);
uint32_t tail_004BA390_00914B53(uint32_t a0);
uint32_t tail_004BA390_00914B61(uint32_t a0);
uint32_t eh_handler_00914B89(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00914BB0(uint32_t a0);
uint32_t tail_0060D900_00914BC7(uint32_t a0);
uint32_t tail_clmenuanimationbase_vtable_00914BD5(uint32_t a0);
uint32_t tail_00786D70_00914BF6(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914C03(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914C11(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914C1F(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914C2D(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914C3B(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914C49(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914C57(uint32_t a0);
uint32_t tail_004BA390_00914C70(uint32_t a0);
uint32_t tail_004BA390_00914C89(uint32_t a0);
uint32_t tail_0060D900_00914CC3(uint32_t a0);
uint32_t tail_007729D0_00914CEF(uint32_t a0);
uint32_t tail_std_string_dtor_00914CFA(uint32_t a0);
uint32_t tail_007729D0_00914D29(uint32_t a0);
uint32_t tail_std_string_dtor_00914D34(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914D3F(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914D47(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914D4F(uint32_t a0);
uint32_t tail_007729D0_00914D7B(uint32_t a0);
uint32_t tail_std_string_dtor_00914D86(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914D91(uint32_t a0);
uint32_t eh_handler_00914D99(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00914DC0(uint32_t a0);
uint32_t tail_00433E00_00914DC8(uint32_t a0);
uint32_t eh_handler_00914DD0(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00914E0A(uint32_t a0);
uint32_t eh_handler_00914E2C(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00914E50(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914E58(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914E66(uint32_t a0);
uint32_t eh_handler_00914E81(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00914EA0(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914EA8(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914EB6(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914EC4(uint32_t a0);
uint32_t tail_007729D0_00914EF6(uint32_t a0);
uint32_t tail_std_string_dtor_00914F01(uint32_t a0);
uint32_t tail_007729D0_00914F30(uint32_t a0);
uint32_t tail_std_string_dtor_00914F3B(uint32_t a0);
uint32_t tail_007729D0_00914F6A(uint32_t a0);
uint32_t tail_std_string_dtor_00914F75(uint32_t a0);
uint32_t eh_handler_00914F80(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00914FB0(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914FB8(uint32_t a0);
uint32_t tail_shared_ptr_decref_00914FC6(uint32_t a0);
uint32_t tail_chandle_vtable_init_004864_00914FD4(uint32_t a0);
uint32_t tail_0060D900_00914FEF(uint32_t a0);
uint32_t eh_handler_00914FFD(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_00915020(uint32_t a0);
uint32_t tail_00772A20_00915028(uint32_t a0);
uint32_t eh_handler_00915033(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00915050(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915058(uint32_t a0);
uint32_t tail_chandle_vtable_init_004864_00915066(uint32_t a0);
uint32_t tail_0060D900_00915081(uint32_t a0);
uint32_t eh_handler_0091508F(uint32_t a1);
uint32_t tail_0060D900_009150BD(uint32_t a0);
uint32_t tail_clmenuanimationbase_vtable_009150CB(uint32_t a0);
uint32_t tail_shared_ptr_decref_009150D3(uint32_t a0);
uint32_t tail_chandle_vtable_init_004864_009150E1(uint32_t a0);
uint32_t tail_0060D900_009150EF(uint32_t a0);
uint32_t tail_007729D0_0091511B(uint32_t a0);
uint32_t tail_std_string_dtor_00915126(uint32_t a0);
uint32_t tail_fileresource_vtable_init_0_00915131(uint32_t a0);
uint32_t tail_008887B0_00915139(uint32_t a0);
uint32_t tail_packageresource_vtable_ini_00915144(uint32_t a0);
uint32_t tail_textureresourcelocal_vtabl_0091514C(uint32_t a0);
uint32_t tail_0060D900_0091515F(uint32_t a0);
uint32_t tail_0060D900_00915167(uint32_t a0);
uint32_t eh_handler_0091516F(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_009151A0(uint32_t a0);
uint32_t eh_handler_009151B5(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_009151D0(uint32_t a0);
uint32_t tail_0060D900_009151D8(uint32_t a0);
uint32_t eh_handler_009151E0(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00915200(uint32_t a0);
uint32_t tail_chandle_vtable_init_004864_00915208(uint32_t a0);
uint32_t tail_0060D900_00915223(uint32_t a0);
uint32_t eh_handler_00915231(uint32_t a1);
uint32_t tail_0060D900_0091525D(uint32_t a0);
uint32_t tail_clmenuanimationbase_vtable_0091526B(uint32_t a0);
uint32_t tail_chandle_vtable_init_004864_00915273(uint32_t a0);
uint32_t tail_0060D900_00915281(uint32_t a0);
uint32_t eh_handler_00915289(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_009152B0(uint32_t a0);
uint32_t tail_shared_ptr_decref_009152B8(uint32_t a0);
uint32_t tail_shared_ptr_decref_009152C6(uint32_t a0);
uint32_t tail_shared_ptr_decref_009152D4(uint32_t a0);
uint32_t tail_shared_ptr_decref_009152E2(uint32_t a0);
uint32_t tail_shared_ptr_decref_009152F0(uint32_t a0);
uint32_t eh_handler_0091530B(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00915330(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915338(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915346(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915354(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915362(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915370(uint32_t a0);
uint32_t tail_0060D900_0091537E(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915386(uint32_t a0);
uint32_t tail_shared_ptr_decref_0091538E(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915396(uint32_t a0);
uint32_t tail_shared_ptr_decref_0091539E(uint32_t a0);
uint32_t tail_shared_ptr_decref_009153A6(uint32_t a0);
uint32_t eh_handler_009153AE(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_009153D0(uint32_t a0);
uint32_t tail_shared_ptr_decref_009153D8(uint32_t a0);
uint32_t tail_shared_ptr_decref_009153E6(uint32_t a0);
uint32_t eh_handler_00915401(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00915420(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915428(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915436(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915444(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915452(uint32_t a0);
uint32_t tail_shared_ptr_decref_0091545A(uint32_t a0);
uint32_t tail_007729D0_00915486(uint32_t a0);
uint32_t tail_std_string_dtor_00915491(uint32_t a0);
uint32_t eh_handler_0091549C(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_009154D0(uint32_t a0);
uint32_t tail_shared_ptr_decref_009154D8(uint32_t a0);
uint32_t tail_shared_ptr_decref_009154E6(uint32_t a0);
uint32_t tail_004BA390_009154F4(uint32_t a0);
uint32_t eh_handler_0091550F(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00915530(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915538(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915546(uint32_t a0);
uint32_t tail_004BA390_00915575(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915583(uint32_t a0);
uint32_t tail_007729D0_009155AF(uint32_t a0);
uint32_t tail_std_string_dtor_009155BA(uint32_t a0);
uint32_t eh_handler_009155C5(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_009155F0(uint32_t a0);
uint32_t tail_shared_ptr_decref_009155F8(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915606(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915614(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915622(uint32_t a0);
uint32_t eh_handler_0091563D(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00915660(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915668(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915676(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915684(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915692(uint32_t a0);
uint32_t tail_shared_ptr_decref_009156A0(uint32_t a0);
uint32_t tail_shared_ptr_decref_009156AE(uint32_t a0);
uint32_t tail_shared_ptr_decref_009156B6(uint32_t a0);
uint32_t tail_shared_ptr_decref_009156BE(uint32_t a0);
uint32_t tail_shared_ptr_decref_009156C6(uint32_t a0);
uint32_t eh_handler_009156CE(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_009156F0(uint32_t a0);
uint32_t tail_shared_ptr_decref_009156F8(uint32_t a0);
uint32_t eh_handler_0091572B(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00915750(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915758(uint32_t a0);
uint32_t eh_handler_009157AA(uint32_t a1);
uint32_t eh_handler_009157DB(uint32_t a1);
uint32_t eh_handler_00915816(uint32_t a1);
uint32_t eh_handler_00915861(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_00915880(uint32_t a0);
uint32_t tail_std_string_dtor_00915888(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915893(uint32_t a0);
uint32_t tail_shared_ptr_decref_009158A1(uint32_t a0);
uint32_t tail_shared_ptr_decref_009158AF(uint32_t a0);
uint32_t tail_shared_ptr_decref_009158BD(uint32_t a0);
uint32_t tail_shared_ptr_decref_009158CB(uint32_t a0);
uint32_t tail_shared_ptr_decref_009158D9(uint32_t a0);
uint32_t tail_004BA390_00915905(uint32_t a0);
uint32_t tail_004BA390_00915913(uint32_t a0);
uint32_t tail_004B8CB0_00915921(uint32_t a0);
uint32_t tail_00405BA0_0091592F(uint32_t a0);
uint32_t tail_00405BA0_00915969(uint32_t a0);
uint32_t eh_handler_009159A3(uint32_t a1);
uint32_t tail_0060D900_009159C0(uint32_t a0);
uint32_t eh_handler_009159C8(uint32_t a1);
uint32_t eh_handler_009159FB(uint32_t a1);
uint32_t tail_00469670_00915A20(uint32_t a0);
uint32_t tail_std_wstring_dtor_00915A28(uint32_t a0);
uint32_t eh_handler_00915A30(uint32_t a1);
uint32_t eh_handler_00915A60(uint32_t a1);
uint32_t tail_00469670_00915A90(uint32_t a0);
uint32_t eh_handler_00915A9B(uint32_t a1);
uint32_t tail_00469670_00915AD0(uint32_t a0);
uint32_t eh_handler_00915ADB(uint32_t a1);
uint32_t tail_00469670_00915B10(uint32_t a0);
uint32_t eh_handler_00915B1B(uint32_t a1);
uint32_t tail_std_string_dtor_00915B50(uint32_t a0);
uint32_t tail_std_string_dtor_00915B5B(uint32_t a0);
uint32_t eh_handler_00915B66(uint32_t a1);
uint32_t tail_00712320_00915BA0(uint32_t a0);
uint32_t tail_00712320_00915BAB(uint32_t a0);
uint32_t eh_handler_00915BB6(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_00915BF0(uint32_t a0);
uint32_t tail_std_string_dtor_00915BF8(uint32_t a0);
uint32_t tail_tail_008494d0_00433f70_00915C03(uint32_t a0);
uint32_t eh_handler_00915C39(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_00915C60(uint32_t a0);
uint32_t tail_std_string_dtor_00915C68(uint32_t a0);
uint32_t tail_00786D70_00915CA0(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915D16(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915D24(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915D32(uint32_t a0);
uint32_t eh_handler_00915DA8(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_00915DD0(uint32_t a0);
uint32_t tail_std_string_dtor_00915DD8(uint32_t a0);
uint32_t tail_clmenuanimationbase_vtable_00915DE3(uint32_t a0);
uint32_t tail_clmenuanimationbase_vtable_00915DFA(uint32_t a0);
uint32_t tail_clmenuanimationbase_vtable_00915E11(uint32_t a0);
uint32_t tail_00786D70_00915E32(uint32_t a0);
uint32_t tail_clmenuanimationbase_vtable_00915E4E(uint32_t a0);
uint32_t tail_clmenuanimationbase_vtable_00915E74(uint32_t a0);
uint32_t tail_clmenuanimationbase_vtable_00915EA9(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915EC0(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915ECE(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915EDC(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915EF5(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915EFD(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915F05(uint32_t a0);
uint32_t eh_handler_00915F0D(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00915F30(uint32_t a0);
uint32_t tail_std_string_dtor_00915F38(uint32_t a0);
uint32_t tail_clmenuanimationbase_vtable_00915F8D(uint32_t a0);
uint32_t tail_shared_ptr_decref_00915F95(uint32_t a0);
uint32_t eh_handler_00915FB0(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00915FD0(uint32_t a0);
uint32_t tail_std_string_dtor_00915FD8(uint32_t a0);
uint32_t eh_handler_0091602D(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00916050(uint32_t a0);
uint32_t tail_std_string_dtor_00916058(uint32_t a0);
uint32_t tail_clmenuanimationbase_vtable_00916075(uint32_t a0);
uint32_t eh_handler_0091608A(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_009160B0(uint32_t a0);
uint32_t tail_std_string_dtor_009160B8(uint32_t a0);
uint32_t eh_handler_009160C6(uint32_t a1);
uint32_t tail_std_string_dtor_009160FA(uint32_t a0);
uint32_t tail_007F0AB0_0091613E(uint32_t a0);
uint32_t tail_007F0AC0_00916163(uint32_t a0);
uint32_t eh_handler_00916189(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_009161B0(uint32_t a0);
uint32_t tail_std_string_dtor_009161B8(uint32_t a0);
uint32_t tail_00786D70_009161D5(uint32_t a0);
uint32_t eh_handler_009161FE(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00916220(uint32_t a0);
uint32_t tail_std_string_dtor_00916228(uint32_t a0);
uint32_t tail_clmenuanimationbase_vtable_00916236(uint32_t a0);
uint32_t eh_handler_0091624B(uint32_t a1);
uint32_t tail_std_string_dtor_0091627A(uint32_t a0);
uint32_t tail_tail_008494d0_00433f70_00916297(uint32_t a0);
uint32_t eh_handler_009162B4(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_009162D0(uint32_t a0);
uint32_t tail_std_string_dtor_009162D8(uint32_t a0);
uint32_t eh_handler_0091630F(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00916330(uint32_t a0);
uint32_t tail_std_string_dtor_00916338(uint32_t a0);
uint32_t eh_handler_00916355(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00916370(uint32_t a0);
uint32_t tail_std_string_dtor_00916378(uint32_t a0);
uint32_t eh_handler_00916393(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_009163B0(uint32_t a0);
uint32_t tail_std_string_dtor_009163B8(uint32_t a0);
uint32_t tail_shared_ptr_decref_009163D5(uint32_t a0);
uint32_t eh_handler_009163E3(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00916400(uint32_t a0);
uint32_t tail_std_string_dtor_00916408(uint32_t a0);
uint32_t tail_shared_ptr_decref_00916425(uint32_t a0);
uint32_t eh_handler_00916433(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00916450(uint32_t a0);
uint32_t tail_std_string_dtor_00916458(uint32_t a0);
uint32_t eh_handler_009164A0(uint32_t a1);
uint32_t tail_std_string_dtor_009164CA(uint32_t a0);
uint32_t tail_tail_008494d0_00433f70_009164F6(uint32_t a0);
uint32_t eh_handler_00916504(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00916520(uint32_t a0);
uint32_t tail_std_string_dtor_00916528(uint32_t a0);
uint32_t eh_handler_00916543(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00916560(uint32_t a0);
uint32_t tail_std_string_dtor_00916568(uint32_t a0);
uint32_t tail_clmenuanimationbase_vtable_00916585(uint32_t a0);
uint32_t eh_handler_0091659A(uint32_t a1);
uint32_t tail_007CE190_009165C0(uint32_t a0);
uint32_t tail_007CD580_009165FA(uint32_t a0);
uint32_t tail_0066ED40_00916607();
uint32_t eh_handler_00916622(uint32_t a1);
uint32_t tail_clendingrollobjbase_vtable_00916640(uint32_t a0);
uint32_t eh_handler_00916655(uint32_t a1);
uint32_t tail_clendingrollobjbase_vtable_00916670(uint32_t a0);
uint32_t eh_handler_00916685(uint32_t a1);
uint32_t tail_std_string_dtor_009166A0(uint32_t a0);
uint32_t eh_handler_009166A8(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_009166D0(uint32_t a0);
uint32_t tail_std_string_dtor_009166D8(uint32_t a0);
uint32_t tail_std_string_dtor_009166FF(uint32_t a0);
uint32_t eh_handler_0091671A(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_00916740(uint32_t a0);
uint32_t tail_std_string_dtor_00916748(uint32_t a0);
uint32_t tail_clmenuanimationbase_vtable_00916760(uint32_t a0);
uint32_t tail_std_string_dtor_00916777(uint32_t a0);
uint32_t eh_handler_00916785(uint32_t a1);
uint32_t tail_0060D900_009167E2(uint32_t a0);
uint32_t tail_shared_ptr_decref_009167ED(uint32_t a0);
uint32_t tail_shared_ptr_decref_009167FB(uint32_t a0);
uint32_t tail_0060D900_00916818(uint32_t a0);
uint32_t tail_shared_ptr_decref_00916820(uint32_t a0);
uint32_t tail_shared_ptr_decref_00916828(uint32_t a0);
uint32_t eh_handler_00916830(uint32_t a1);
uint32_t tail_0060D900_009168A8(uint32_t a0);
uint32_t tail_shared_ptr_decref_009168B3(uint32_t a0);
uint32_t tail_shared_ptr_decref_009168BE(uint32_t a0);
uint32_t tail_shared_ptr_decref_009168C9(uint32_t a0);
uint32_t tail_shared_ptr_decref_009168D4(uint32_t a0);
uint32_t tail_00433E00_009168DF(uint32_t a0);
uint32_t tail_0060D900_009168EA(uint32_t a0);
uint32_t tail_007729D0_00916916(uint32_t a0);
uint32_t tail_std_string_dtor_00916921(uint32_t a0);
uint32_t tail_007729D0_00916950(uint32_t a0);
uint32_t tail_std_string_dtor_0091695B(uint32_t a0);
uint32_t tail_007729D0_0091698A(uint32_t a0);
uint32_t tail_std_string_dtor_00916995(uint32_t a0);
uint32_t tail_shared_ptr_decref_009169A0(uint32_t a0);
uint32_t eh_handler_009169A8(uint32_t a1);
uint32_t eh_handler_009169E7(uint32_t a1);
uint32_t tail_007729D0_00916A3E(uint32_t a0);
uint32_t tail_std_string_dtor_00916A49(uint32_t a0);
uint32_t eh_handler_00916A54(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00916A80(uint32_t a0);
uint32_t tail_shared_ptr_decref_00916A8B(uint32_t a0);
uint32_t tail_0047BDD0_00916A9C(uint32_t a0);
uint32_t tail_0047BDD0_00916AAD(uint32_t a0);
uint32_t tail_007729D0_00916AE5(uint32_t a0);
uint32_t tail_std_string_dtor_00916AF3(uint32_t a0);
uint32_t tail_0060D900_00916B01(uint32_t a0);
uint32_t tail_00433E00_00916B0C(uint32_t a0);
uint32_t eh_handler_00916B14(uint32_t a1);
uint32_t tail_0060D900_00916B40(uint32_t a0);
uint32_t tail_shared_ptr_decref_00916B48(uint32_t a0);
uint32_t tail_0060D900_00916B53(uint32_t a0);
uint32_t eh_handler_00916BA3(uint32_t a1);
uint32_t tail_shared_ptr_decref_00916BDA(uint32_t a0);
uint32_t tail_007CE190_00916BE8(uint32_t a0);
uint32_t eh_handler_00916C02(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00916C20(uint32_t a0);
uint32_t tail_tail_008494d0_00433f70_00916C2B(uint32_t a0);
uint32_t tail_shared_ptr_decref_00916C3C(uint32_t a0);
uint32_t tail_007CE190_00916C4D(uint32_t a0);
uint32_t tail_shared_ptr_decref_00916C5D(uint32_t a0);
uint32_t tail_0060D900_00916C65(uint32_t a0);
uint32_t tail_tail_008494d0_00433f70_00916C70(uint32_t a0);
uint32_t eh_handler_00916C78(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00916CA0(uint32_t a0);
uint32_t tail_shared_ptr_decref_00916CA8(uint32_t a0);
uint32_t tail_0060D900_00916CB6(uint32_t a0);
uint32_t tail_00433E00_00916CBE(uint32_t a0);
uint32_t eh_handler_00916CC6(uint32_t a1);
uint32_t tail_clmenuanimationbase_vtable_00916CF0(uint32_t a0);
uint32_t tail_shared_ptr_decref_00916CF8(uint32_t a0);
uint32_t tail_shared_ptr_decref_00916D06(uint32_t a0);
uint32_t tail_shared_ptr_decref_00916D14(uint32_t a0);
uint32_t tail_shared_ptr_decref_00916D22(uint32_t a0);
uint32_t tail_shared_ptr_decref_00916D30(uint32_t a0);
uint32_t tail_00433E00_00916D3E(uint32_t a0);
uint32_t tail_004BA390_00916D83(uint32_t a0);
uint32_t tail_007729D0_00916DB5(uint32_t a0);
uint32_t tail_std_string_dtor_00916DC0(uint32_t a0);
uint32_t tail_007729D0_00916DEF(uint32_t a0);
uint32_t tail_std_string_dtor_00916DFA(uint32_t a0);
uint32_t tail_007729D0_00916E29(uint32_t a0);
uint32_t tail_std_string_dtor_00916E34(uint32_t a0);
uint32_t tail_007729D0_00916E63(uint32_t a0);
uint32_t tail_std_string_dtor_00916E6E(uint32_t a0);
uint32_t tail_007729D0_00916E9D(uint32_t a0);
uint32_t tail_std_string_dtor_00916EA8(uint32_t a0);
uint32_t tail_0060D900_00916EB3(uint32_t a0);
uint32_t eh_handler_00916EBB(uint32_t a1);
uint32_t tail_007729D0_00916F1A(uint32_t a0);
uint32_t tail_std_string_dtor_00916F25(uint32_t a0);
uint32_t tail_007729D0_00916F54(uint32_t a0);
uint32_t tail_std_string_dtor_00916F5F(uint32_t a0);
uint32_t tail_007729D0_00916F8E(uint32_t a0);
uint32_t tail_std_string_dtor_00916F99(uint32_t a0);
uint32_t tail_007729D0_00916FC8(uint32_t a0);
uint32_t tail_std_string_dtor_00916FD3(uint32_t a0);
uint32_t tail_007729D0_00917002(uint32_t a0);
uint32_t tail_std_string_dtor_0091700D(uint32_t a0);
uint32_t tail_007729D0_0091703C(uint32_t a0);
uint32_t tail_std_string_dtor_00917047(uint32_t a0);
uint32_t tail_007729D0_00917076(uint32_t a0);
uint32_t tail_std_string_dtor_00917081(uint32_t a0);
uint32_t tail_007729D0_009170CB(uint32_t a0);
uint32_t tail_std_string_dtor_009170D6(uint32_t a0);
uint32_t tail_007729D0_00917115(uint32_t a0);
uint32_t tail_std_string_dtor_00917120(uint32_t a0);
uint32_t tail_007729D0_00917154(uint32_t a0);
uint32_t tail_std_string_dtor_0091715F(uint32_t a0);
uint32_t tail_007729D0_00917193(uint32_t a0);
uint32_t tail_std_string_dtor_0091719E(uint32_t a0);
uint32_t eh_handler_00917206(uint32_t a1);
uint32_t tail_clsequencebase_vtable_init_00917230(uint32_t a0);
uint32_t eh_handler_0091724E(uint32_t a1);
uint32_t tail_std_string_dtor_00917270(uint32_t a0);
uint32_t tail_std_string_dtor_00917278(uint32_t a0);
uint32_t tail_0047BDD0_00917280(uint32_t a0);
uint32_t eh_handler_0091728B(uint32_t a1);
uint32_t tail_0046EDA0_009172C0(uint32_t a0);
uint32_t tail_0046EDA0_009172CB(uint32_t a0);
uint32_t eh_handler_009172D6(uint32_t a1);
uint32_t tail_std_string_dtor_00917310(uint32_t a0);
uint32_t tail_std_string_dtor_00917318(uint32_t a0);
uint32_t eh_handler_00917320(uint32_t a1);
uint32_t tail_std_string_dtor_00917350(uint32_t a0);
uint32_t tail_std_string_dtor_0091735B(uint32_t a0);
uint32_t eh_handler_00917366(uint32_t a1);
uint32_t tail_std_string_dtor_00917390(uint32_t a0);
uint32_t tail_std_string_dtor_0091739B(uint32_t a0);
uint32_t eh_handler_009173A6(uint32_t a1);
uint32_t tail_std_string_dtor_009173D0(uint32_t a0);
uint32_t eh_handler_009173D8(uint32_t a1);
uint32_t tail_std_string_dtor_00917400(uint32_t a0);
uint32_t tail_std_string_dtor_0091740B(uint32_t a0);
uint32_t eh_handler_00917416(uint32_t a1);
uint32_t eh_handler_0091753D(uint32_t a1);
uint32_t tail_0060D900_0091756D(uint32_t a0);
uint32_t tail_clmenuanimationbase_vtable_0091757B(uint32_t a0);
uint32_t tail_shared_ptr_decref_00917583(uint32_t a0);
uint32_t tail_shared_ptr_decref_00917591(uint32_t a0);
uint32_t tail_chandle_vtable_init_004864_0091759F(uint32_t a0);
uint32_t tail_0060D900_009175AD(uint32_t a0);
uint32_t tail_007729D0_009175D9(uint32_t a0);
uint32_t tail_std_string_dtor_009175E4(uint32_t a0);
uint32_t tail_fileresource_vtable_init_0_009175EF(uint32_t a0);
uint32_t tail_008887B0_009175F7(uint32_t a0);
uint32_t tail_packageresource_vtable_ini_00917602(uint32_t a0);
uint32_t tail_textureresourcelocal_vtabl_0091760A(uint32_t a0);
uint32_t tail_007729D0_00917636(uint32_t a0);
uint32_t tail_std_string_dtor_00917641(uint32_t a0);
uint32_t tail_fileresource_vtable_init_0_0091764C(uint32_t a0);
uint32_t tail_008887B0_00917654(uint32_t a0);
uint32_t tail_packageresource_vtable_ini_0091765F(uint32_t a0);
uint32_t tail_textureresourcelocal_vtabl_00917667(uint32_t a0);
uint32_t tail_0060D900_0091767A(uint32_t a0);
uint32_t tail_0060D900_00917682(uint32_t a0);
uint32_t eh_handler_0091768A(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_009176B0(uint32_t a0);
uint32_t tail_std_string_dtor_009176B8(uint32_t a0);
uint32_t tail_shared_ptr_decref_009176C3(uint32_t a0);
uint32_t tail_shared_ptr_decref_009176D1(uint32_t a0);
uint32_t tail_shared_ptr_decref_009176DF(uint32_t a0);
uint32_t tail_shared_ptr_decref_009176ED(uint32_t a0);
uint32_t tail_shared_ptr_decref_009176FB(uint32_t a0);
uint32_t tail_shared_ptr_decref_00917709(uint32_t a0);
uint32_t tail_004BA390_00917740(uint32_t a0);
uint32_t tail_004BA390_00917759(uint32_t a0);
uint32_t tail_004B8CB0_00917772(uint32_t a0);
uint32_t tail_00405BA0_00917780(uint32_t a0);
uint32_t tail_00405BA0_009177BA(uint32_t a0);
uint32_t tail_006A3130_009177F4();
uint32_t tail_shared_ptr_decref_009177F9(uint32_t a0);
uint32_t tail_007729D0_00917825(uint32_t a0);
uint32_t tail_std_string_dtor_00917830(uint32_t a0);
uint32_t tail_007729D0_0091785F(uint32_t a0);
uint32_t tail_std_string_dtor_0091786A(uint32_t a0);
uint32_t tail_shared_ptr_decref_00917875(uint32_t a0);
uint32_t tail_shared_ptr_decref_0091787D(uint32_t a0);
uint32_t tail_shared_ptr_decref_00917885(uint32_t a0);
uint32_t eh_handler_00917905(uint32_t a1);
uint32_t tail_std_wstring_dtor_0091793D(uint32_t a0);
uint32_t tail_00403840_00917948(uint32_t a0);
uint32_t eh_handler_00917953(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_00917980(uint32_t a0);
uint32_t tail_std_string_dtor_00917988(uint32_t a0);
uint32_t tail_tail_008494d0_00433f70_00917993(uint32_t a0);
uint32_t eh_handler_009179BC(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_009179E0(uint32_t a0);
uint32_t eh_handler_009179F3(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00917A10(uint32_t a0);
uint32_t tail_std_string_dtor_00917A18(uint32_t a0);
uint32_t tail_00786D70_00917A3F(uint32_t a0);
uint32_t eh_handler_00917A66(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00917A90(uint32_t a0);
uint32_t tail_std_string_dtor_00917A98(uint32_t a0);
uint32_t eh_handler_00917AB5(uint32_t a1);
uint32_t eh_handler_00917AF1(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00917B10(uint32_t a0);
uint32_t tail_std_string_dtor_00917B18(uint32_t a0);
uint32_t tail_007E43D0_00917B26(uint32_t a0);
uint32_t tail_007E43D0_00917B34(uint32_t a0);
uint32_t tail_007E43D0_00917B42(uint32_t a0);
uint32_t tail_clgameinput_vtable_init_00_00917B50(uint32_t a0);
uint32_t eh_handler_00917B69(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00917B90(uint32_t a0);
uint32_t tail_std_string_dtor_00917B98(uint32_t a0);
uint32_t tail_clmenuanimationbase_vtable_00917BA6(uint32_t a0);
uint32_t eh_handler_00917BBD(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00917BE0(uint32_t a0);
uint32_t tail_std_string_dtor_00917BE8(uint32_t a0);
uint32_t tail_0047BDD0_00917BF6(uint32_t a0);
uint32_t eh_handler_00917C0F(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00917C30(uint32_t a0);
uint32_t tail_std_string_dtor_00917C38(uint32_t a0);
uint32_t eh_handler_00917C67(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00917C90(uint32_t a0);
uint32_t tail_std_string_dtor_00917C98(uint32_t a0);
uint32_t eh_handler_00917CB5(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00917CD0(uint32_t a0);
uint32_t tail_std_string_dtor_00917CD8(uint32_t a0);
uint32_t eh_handler_00917CF5(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00917D10(uint32_t a0);
uint32_t tail_std_string_dtor_00917D18(uint32_t a0);
uint32_t tail_clmenuanimationbase_vtable_00917D26(uint32_t a0);
uint32_t eh_handler_00917D2E(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00917D50(uint32_t a0);
uint32_t tail_std_string_dtor_00917D58(uint32_t a0);
uint32_t eh_handler_00917D66(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00917D90(uint32_t a0);
uint32_t tail_std_string_dtor_00917D98(uint32_t a0);
uint32_t eh_handler_00917DBC(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00917DE0(uint32_t a0);
uint32_t tail_std_string_dtor_00917DE8(uint32_t a0);
uint32_t tail_shared_ptr_decref_00917E05(uint32_t a0);
uint32_t tail_shared_ptr_decref_00917E1E(uint32_t a0);
uint32_t eh_handler_00917E26(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00917E50(uint32_t a0);
uint32_t tail_std_string_dtor_00917E58(uint32_t a0);
uint32_t tail_shared_ptr_decref_00917E75(uint32_t a0);
uint32_t tail_shared_ptr_decref_00917E8E(uint32_t a0);
uint32_t eh_handler_00917E96(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00917EC0(uint32_t a0);
uint32_t tail_std_string_dtor_00917EC8(uint32_t a0);
uint32_t tail_shared_ptr_decref_00917ED6(uint32_t a0);
uint32_t tail_shared_ptr_decref_00917EE4(uint32_t a0);
uint32_t tail_007729D0_00917F2C(uint32_t a0);
uint32_t tail_std_string_dtor_00917F37(uint32_t a0);
uint32_t tail_007729D0_00917F66(uint32_t a0);
uint32_t tail_std_string_dtor_00917F71(uint32_t a0);
uint32_t eh_handler_00917F7C(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00917FB0(uint32_t a0);
uint32_t tail_std_string_dtor_00917FB8(uint32_t a0);
uint32_t eh_handler_00917FD1(uint32_t a1);
uint32_t eh_handler_00917FFB(uint32_t a1);
uint32_t eh_handler_00918020(uint32_t a1);
uint32_t tail_std_string_dtor_00918050(uint32_t a0);
uint32_t tail_std_string_dtor_0091805E(uint32_t a0);
uint32_t eh_handler_0091806C(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_0091809B(uint32_t a0);
uint32_t tail_std_string_dtor_009180A3(uint32_t a0);
uint32_t eh_handler_009180B1(uint32_t a1);
uint32_t eh_handler_009180EB(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_0091811B(uint32_t a0);
uint32_t eh_handler_0091812E(uint32_t a1);
uint32_t tail_clsequencebase_vtable_init_00918150(uint32_t a0);
uint32_t eh_handler_00918158(uint32_t a1);
uint32_t eh_handler_00918196(uint32_t a1);
uint32_t eh_handler_009181CB(uint32_t a1);
uint32_t eh_handler_009181FB(uint32_t a1);
uint32_t tail_clsequencebase_vtable_init_00918220(uint32_t a0);
uint32_t eh_handler_00918233(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_0091825B(uint32_t a0);
uint32_t tail_std_string_dtor_00918263(uint32_t a0);
uint32_t eh_handler_00918271(uint32_t a1);
uint32_t tail_0046EDA0_0091829E(uint32_t a0);
uint32_t eh_handler_009182A9(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_009182E0(uint32_t a0);
uint32_t tail_clnbgpheader_vtable_init_0_009182EB(uint32_t a0);
uint32_t tail_clnbgpheader_vtable_init_0_009182F6(uint32_t a0);
uint32_t eh_handler_00918301(uint32_t a1);
uint32_t eh_handler_00918346(uint32_t a1);
uint32_t eh_handler_00918370(uint32_t a1);
uint32_t tail_std_string_dtor_009183A0(uint32_t a0);
uint32_t tail_std_string_dtor_009183AB(uint32_t a0);
uint32_t tail_std_string_dtor_009183B6(uint32_t a0);
uint32_t tail_std_string_dtor_009183C1(uint32_t a0);
uint32_t tail_std_string_dtor_009183CC(uint32_t a0);
uint32_t tail_std_string_dtor_009183D7(uint32_t a0);
uint32_t tail_std_string_dtor_009183E2(uint32_t a0);
uint32_t tail_std_string_dtor_009183ED(uint32_t a0);
uint32_t tail_std_string_dtor_009183F8(uint32_t a0);
uint32_t tail_std_string_dtor_00918403(uint32_t a0);
uint32_t tail_std_string_dtor_0091840E(uint32_t a0);
uint32_t tail_std_string_dtor_00918419(uint32_t a0);
uint32_t eh_handler_00918432(uint32_t a1);
uint32_t tail_clmodebase_vtable_init_008_0091846B(uint32_t a0);
uint32_t eh_handler_00918489(uint32_t a1);
uint32_t tail_std_string_dtor_009184B0(uint32_t a0);
uint32_t tail_std_string_dtor_009184BB(uint32_t a0);
uint32_t tail_std_string_dtor_009184C6(uint32_t a0);
uint32_t tail_std_string_dtor_009184D1(uint32_t a0);
uint32_t tail_std_string_dtor_009184DC(uint32_t a0);
uint32_t tail_std_string_dtor_009184E7(uint32_t a0);
uint32_t eh_handler_009184F2(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00918520(uint32_t a0);
uint32_t tail_std_string_dtor_00918528(uint32_t a0);
uint32_t eh_handler_00918545(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00918560(uint32_t a0);
uint32_t tail_std_string_dtor_00918568(uint32_t a0);
uint32_t eh_handler_00918581(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_009185A0(uint32_t a0);
uint32_t tail_std_string_dtor_009185A8(uint32_t a0);
uint32_t tail_clmenuanimationbase_vtable_009185B6(uint32_t a0);
uint32_t tail_clmenuanimationbase_vtable_009185DC(uint32_t a0);
uint32_t eh_handler_009185FE(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00918620(uint32_t a0);
uint32_t tail_std_string_dtor_00918628(uint32_t a0);
uint32_t eh_handler_00918645(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00918660(uint32_t a0);
uint32_t tail_std_string_dtor_00918668(uint32_t a0);
uint32_t tail_std_string_dtor_00918680(uint32_t a0);
uint32_t tail_007F0AB0_009186C4(uint32_t a0);
uint32_t tail_007F0AC0_009186E9(uint32_t a0);
uint32_t eh_handler_009186F7(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00918720(uint32_t a0);
uint32_t tail_std_string_dtor_00918728(uint32_t a0);
uint32_t eh_handler_00918745(uint32_t a1);
uint32_t tail_clnbgpheader_vtable_init_0_00918760(uint32_t a0);
uint32_t eh_handler_00918768(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00918790(uint32_t a0);
uint32_t tail_std_string_dtor_00918798(uint32_t a0);
uint32_t tail_std_string_dtor_009187B0(uint32_t a0);
uint32_t tail_tail_008494d0_00433f70_009187CD(uint32_t a0);
uint32_t eh_handler_0091880B(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00918830(uint32_t a0);
uint32_t tail_std_string_dtor_00918838(uint32_t a0);
uint32_t tail_007E43D0_00918846(uint32_t a0);
uint32_t tail_007E43D0_00918854(uint32_t a0);
uint32_t tail_007E43D0_00918862(uint32_t a0);
uint32_t tail_clgameinput_vtable_init_00_00918870(uint32_t a0);
uint32_t tail_shared_ptr_decref_0091887E(uint32_t a0);
uint32_t tail_shared_ptr_decref_00918889(uint32_t a0);
uint32_t eh_handler_00918894(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_009188B0(uint32_t a0);
uint32_t tail_std_string_dtor_009188B8(uint32_t a0);
uint32_t eh_handler_009188D5(uint32_t a1);
uint32_t tail_00433E00_009188F0(uint32_t a0);
uint32_t eh_handler_009188F8(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00918920(uint32_t a0);
uint32_t tail_std_string_dtor_00918928(uint32_t a0);
uint32_t eh_handler_00918954(uint32_t a1);
uint32_t eh_handler_0091898C(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_009189C0(uint32_t a0);
uint32_t tail_std_string_dtor_009189CB(uint32_t a0);
uint32_t tail_0047BDD0_009189F4(uint32_t a0);
uint32_t eh_handler_00918A13(uint32_t a1);
uint32_t eh_handler_00918A4E(uint32_t a1);
uint32_t tail_007CE190_00918A80(uint32_t a0);
uint32_t tail_007CD580_00918ABA(uint32_t a0);
uint32_t tail_0066ED40_00918AC7();
uint32_t eh_handler_00918AF8(uint32_t a1);
uint32_t eh_handler_00918B36(uint32_t a1);
uint32_t eh_handler_00918B6B(uint32_t a1);
uint32_t tail_007702B0_00918BA6(uint32_t a0);
uint32_t tail_std_string_dtor_00918BAE(uint32_t a0);
uint32_t eh_handler_00918CA8(uint32_t a1);
uint32_t tail_clsequencemenunetbase_vtab_00918CD0(uint32_t a0);
uint32_t tail_00769710_00918CD8(uint32_t a0);
uint32_t eh_handler_00918CEE(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00918D1B(uint32_t a0);
uint32_t eh_handler_00918D23(uint32_t a1);
uint32_t tail_clsequencemenunetbase_vtab_00918D40(uint32_t a0);
uint32_t tail_00769710_00918D48(uint32_t a0);
uint32_t eh_handler_00918D74(uint32_t a1);
uint32_t eh_handler_00918E09(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_00918E30(uint32_t a0);
uint32_t tail_std_string_dtor_00918E38(uint32_t a0);
uint32_t eh_handler_00918E43(uint32_t a1);
uint32_t tail_0069B4C0_00918E60(uint32_t a0);
uint32_t eh_handler_00918E68(uint32_t a1);
uint32_t eh_handler_00918EAB(uint32_t a1);
uint32_t eh_handler_00918EEC(uint32_t a1);
uint32_t eh_handler_00918F33(uint32_t a1);
uint32_t eh_handler_00918F83(uint32_t a1);
uint32_t eh_handler_00918FC3(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_00918FF0(uint32_t a0);
uint32_t tail_tail_008494d0_00433f70_00919006(uint32_t a0);
uint32_t eh_handler_00919011(uint32_t a1);
uint32_t eh_handler_0091904B(uint32_t a1);
uint32_t tail_cltaskbase_vtable_init_008_00919080(uint32_t a0);
uint32_t tail_00433E00_00919096(uint32_t a0);
uint32_t eh_handler_0091909E(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_009190D0(uint32_t a0);
uint32_t tail_std_string_dtor_009190D8(uint32_t a0);
uint32_t tail_std_string_dtor_009190F0(uint32_t a0);
uint32_t tail_tail_008494d0_00433f70_0091911C(uint32_t a0);
uint32_t eh_handler_00919139(uint32_t a1);
uint32_t eh_handler_0091918C(uint32_t a1);
uint32_t tail_007C18E0_009191C0(uint32_t a0);
uint32_t tail_0060D900_00919203(uint32_t a0);
uint32_t eh_handler_0091920E(uint32_t a1);
uint32_t eh_handler_0091924B(uint32_t a1);
uint32_t eh_handler_00919296(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_009192C0(uint32_t a0);
uint32_t tail_std_string_dtor_009192C8(uint32_t a0);
uint32_t tail_chandle_vtable_init_004864_009192D6(uint32_t a0);
uint32_t tail_0047BDD0_009192E4(uint32_t a0);
uint32_t eh_handler_00919329(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00919350(uint32_t a0);
uint32_t tail_std_string_dtor_00919358(uint32_t a0);
uint32_t tail_chandle_vtable_init_004864_00919366(uint32_t a0);
uint32_t eh_handler_00919395(uint32_t a1);
uint32_t tail_007CD580_009193B0(uint32_t a0);
uint32_t eh_handler_009193C6(uint32_t a1);
uint32_t tail_0047BDD0_009193F0(uint32_t a0);
uint32_t tail_0047BDD0_009193F8(uint32_t a0);
uint32_t eh_handler_00919400(uint32_t a1);
uint32_t tail_0047BDD0_00919420(uint32_t a0);
uint32_t eh_handler_00919428(uint32_t a1);
uint32_t tail_0047BDD0_00919450(uint32_t a0);
uint32_t eh_handler_00919458(uint32_t a1);
uint32_t eh_handler_00919496(uint32_t a1);
uint32_t eh_handler_009194D6(uint32_t a1);
uint32_t tail_msg_game_end_0076ee90_0091950E();
uint32_t tail_std_string_dtor_00919513(uint32_t a0);
uint32_t tail_helper_num_get_0042a0d0_0091951E(uint32_t a0);
uint32_t tail_basic_istringstream_vtable_00919529(uint32_t a0);
uint32_t tail_std_string_dtor_00919534(uint32_t a0);
uint32_t tail_std_string_dtor_0091953F(uint32_t a0);
uint32_t tail_std_string_dtor_0091954A(uint32_t a0);
uint32_t tail_std_string_dtor_00919555(uint32_t a0);
uint32_t tail_std_string_dtor_00919560(uint32_t a0);
uint32_t tail_std_string_dtor_0091956B(uint32_t a0);
uint32_t tail_std_string_dtor_00919576(uint32_t a0);
uint32_t tail_std_string_dtor_00919581(uint32_t a0);
uint32_t tail_std_string_dtor_0091958C(uint32_t a0);
uint32_t tail_std_string_dtor_00919597(uint32_t a0);
uint32_t tail_std_string_dtor_009195A2(uint32_t a0);
uint32_t tail_std_string_dtor_009195AD(uint32_t a0);
uint32_t tail_00771FD0_009195B8(uint32_t a0);
uint32_t eh_handler_009195D1(uint32_t a1);
uint32_t eh_handler_009196E0(uint32_t a1);
uint32_t tail_004BA600_00919710(uint32_t a0);
uint32_t eh_handler_00919718(uint32_t a1);
uint32_t tail_clmakecarbase_vtable_init__00919740(uint32_t a0);
uint32_t tail_std_string_dtor_0091974B(uint32_t a0);
uint32_t tail_clcarbehaviorfactory_vtabl_0091975C(uint32_t a0);
uint32_t eh_handler_00919775(uint32_t a1);
uint32_t tail_clmakecarbase_vtable_init__009197A0(uint32_t a0);
uint32_t tail_std_string_dtor_009197AB(uint32_t a0);
uint32_t tail_clcarbehaviorfactory_vtabl_009197CA(uint32_t a0);
uint32_t eh_handler_009197E3(uint32_t a1);
uint32_t eh_handler_0091981E(uint32_t a1);
uint32_t tail_clcarmanager_vtable_init_0_00919850(uint32_t a0);
uint32_t eh_handler_00919863(uint32_t a1);
uint32_t eh_handler_0091989C(uint32_t a1);
uint32_t tail_clcarmanager_vtable_init_0_009198D0(uint32_t a0);
uint32_t eh_handler_009198E3(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_00919900(uint32_t a0);
uint32_t tail_std_string_dtor_0091990B(uint32_t a0);
uint32_t tail_clmenuanimationbase_vtable_00919940(uint32_t a0);
uint32_t eh_handler_0091996B(uint32_t a1);
uint32_t eh_handler_009199AB(uint32_t a1);
uint32_t tail_clmenuscenebase_vtable_ini_009199D0(uint32_t a0);
uint32_t tail_std_string_dtor_009199D8(uint32_t a0);
uint32_t tail_clmenuanimationbase_vtable_00919A04(uint32_t a0);
uint32_t eh_handler_00919A26(uint32_t a1);
uint32_t tail_shared_ptr_decref_00919AC0(uint32_t a0);
uint32_t tail_shared_ptr_decref_00919ACB(uint32_t a0);
uint32_t tail_shared_ptr_decref_00919AD9(uint32_t a0);
uint32_t tail_shared_ptr_decref_00919AE7(uint32_t a0);
uint32_t eh_handler_00919B3B(uint32_t a1);
uint32_t tail_00664500_00919B70(uint32_t a0);
uint32_t tail_00649830_00919B7B(uint32_t a0);
uint32_t eh_handler_00919B86(uint32_t a1);
uint32_t tail_00649830_00919BB0(uint32_t a0);
uint32_t eh_handler_00919BBB(uint32_t a1);
uint32_t tail_std_string_dtor_00919BF0(uint32_t a0);
uint32_t eh_handler_00919C03(uint32_t a1);
uint32_t eh_handler_00919C3B(uint32_t a1);
uint32_t tail_std_string_dtor_00919C60();
uint32_t tail_std_string_dtor_00919C6A();
uint32_t tail_007BF7F0_00919C74();
uint32_t tail_std_string_dtor_00919C7E();
uint32_t tail_std_string_dtor_00919C88();
uint32_t tail_007BF7F0_00919C92();
uint32_t tail_std_string_dtor_00919C9C();
uint32_t tail_std_string_dtor_00919CA6();
uint32_t tail_007BF7F0_00919CB0();
uint32_t tail_std_string_dtor_00919CBA();
uint32_t tail_std_string_dtor_00919CC4();
uint32_t tail_007BF7F0_00919CCE();
uint32_t tail_std_string_dtor_00919CD8();
uint32_t tail_std_string_dtor_00919CE2();
uint32_t tail_007BF7F0_00919CEC();
uint32_t tail_std_string_dtor_00919CF6();
uint32_t tail_std_string_dtor_00919D00();
uint32_t tail_007BF7F0_00919D0A();
uint32_t tail_std_string_dtor_00919D14();
uint32_t tail_std_string_dtor_00919D1E();
uint32_t tail_007BF7F0_00919D28();
uint32_t tail_std_string_dtor_00919D32();
uint32_t tail_std_string_dtor_00919D3C();
uint32_t tail_007BF7F0_00919D46();
uint32_t tail_std_string_dtor_00919D50();
uint32_t tail_std_string_dtor_00919D5A();
uint32_t tail_007BF7F0_00919D64();
uint32_t tail_std_string_dtor_00919D6E();
uint32_t tail_std_string_dtor_00919D78();
uint32_t tail_007BF7F0_00919D82();
uint32_t tail_std_string_dtor_00919D8C();
uint32_t tail_std_string_dtor_00919D96();
uint32_t tail_007BF7F0_00919DA0();
uint32_t tail_std_string_dtor_00919DAA();
uint32_t tail_std_string_dtor_00919DB4();
uint32_t eh_handler_00919DBE(uint32_t a1);
uint32_t eh_handler_00919DEE(uint32_t a1);
uint32_t eh_handler_00919E24(uint32_t a1);
uint32_t eh_handler_00919E4E(uint32_t a1);
uint32_t tail_00697990_00919E70();
uint32_t eh_handler_00919E75(uint32_t a1);
uint32_t static_init_0091A840();
uint32_t static_init_0091A870();
uint32_t static_init_0091B600();
uint32_t static_init_00923B30();
uint32_t static_init_00923C20();
uint32_t static_init_00923D70();
uint32_t static_init_00923DA0();
uint32_t static_init_0092F800(uint32_t in_esi, uint32_t a1);
uint32_t empty_stub_0092FFC9(...);
uint32_t static_init_00936270();
uint32_t static_init_009362A0();
uint32_t static_init_0093A4E0(uint32_t in_ebx, uint32_t in_esi, uint32_t a2);
uint32_t static_init_0093B5F0();
uint32_t static_init_0093E640();
uint32_t static_init_0093E660();
uint32_t static_init_009419F0();
uint32_t static_init_00941A90();
uint32_t static_init_00941AB0();
uint32_t static_init_00941AD0();
uint32_t static_init_00941AF0();
uint32_t static_init_00941B10();
uint32_t static_init_00941B30();
uint32_t static_init_00941B50();
uint32_t static_init_00941B70();
uint32_t static_init_00941B90();
uint32_t static_init_00941EFE(uint32_t in_esi, uint32_t in_edi);
uint32_t fnptr_static_init_0091b600_00942050();
uint32_t fnptr_static_init_0091cf80_00942090(uint32_t self, uint32_t in_edi, uint32_t a1);
uint32_t fnptr_static_init_00924080_009421C0();
uint32_t fnptr_static_init_009246b0_00942200();
uint32_t fnptr_static_init_009246c0_00942240();
uint32_t fnptr_static_init_00925080_00942280(uint32_t self, uint32_t in_esi, uint32_t a1);
uint32_t get_field_0x4_009424B0();
uint32_t fnptr_static_init_0093b5f0_00942710(uint32_t a0);
uint32_t fnptr_static_init_0093e640_00942930();
uint32_t fnptr_static_init_0093e660_00942970();
uint32_t fnptr_msg_invalid_vector_t_subscri_00942A20(uint32_t self, uint32_t a1);
uint32_t fnptr_static_init_00941a90_00942AC0();
uint32_t fnptr_static_init_00941ab0_00942B00();
uint32_t fnptr_static_init_00941ad0_00942B40();
uint32_t fnptr_static_init_00941af0_00942B80();
uint32_t fnptr_static_init_00941b10_00942BC0();
uint32_t fnptr_static_init_00941b30_00942C00();
uint32_t fnptr_static_init_00941b50_00942C40();
uint32_t fnptr_static_init_00941b70_00942C80();
uint32_t fnptr_static_init_00941b90_00942CC0();
uint32_t fnptr_static_init_00941e40_00942EA0(uint32_t in_esi);
uint32_t tail_008B2F48_00942EF9();
uint32_t tail_helper_num_get_0042a0d0_00942F03();
uint32_t tail_008B310F_00942F0D();
uint32_t tail_008B2F48_00942F17();
uint32_t tail_basic_ostream_vtable_init__00942F21();
uint32_t tail_basic_filebuf_vtable_init__00942F2B();
uint32_t tail_008B2F48_00942F5D();
uint32_t tail_008B5CCB_00942F67();
    }
}
#include <cstddef>
#include <cstdint>
namespace mkdx::rt {
// ---------------------------------------------------------------------------
// Guest string object
// ---------------------------------------------------------------------------
// MSVC std::string layout on x86: 16-byte SSO buffer at +0, size at
// +0x10, capacity at +0x14. The teardown at 0x00404710 reads exactly
// those three members (CONFIRMED by the lifted body).
struct GuestString {
    union Storage {
        char sso[16];
        char *heap;
    } storage;          // +0x00
    uint32_t size;      // +0x10
    uint32_t capacity;  // +0x14
};
// One 32-bit guest word read from the parent frame.
uint32_t Read32(const uint8_t *p);
// Address of a frame slot, computed the way the guest computes it with
// 32-bit ebp arithmetic (used by the /GS cookie checks).
inline uint32_t FrameAddress(const uint8_t *frame, int32_t offset)
{
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(frame) +
                                  static_cast<intptr_t>(offset));
}
// ---------------------------------------------------------------------------
// Shared tail-jump targets
// ---------------------------------------------------------------------------
// One declaration per distinct DCALL target of the window. `this` is passed
// in the register named in the comment (the guest does not use one uniform
// convention here). Names and notes come from the target body and the
// symbol map; a constructor/destructor body is named for the vtable it
// installs, which is what the symbol map records.
void std_string_dtor(GuestString *s);                                   // 0x00404710  this in ecx
//   MSVC basic_string teardown: frees the heap buffer when capacity >= 0x10, decrements the live allocation count [0x00EAF02C], then resets to SSO-empty (capacity 0xF, size 0)
void stream_teardown_thunk(void *self);                                 // 0x00433E00  this in ecx
//   tail-call wrapper that runs the stream teardown 0x008494D0 on its argument
void stream_teardown_alias(void *self);                                 // 0x00433F70  this in esi
//   alias of 0x008494D0 (stream/thread teardown)
void FileResource_vtable_init(void *self);                              // 0x00830F00  this in ecx
//   FileResource constructor/destructor body - installs vtable 0x00A1019C; reached here from an unwind path, so the call site is a teardown
void nus3_audio_object_dtor(void *self);                                // 0x00486450  this in ecx
//   nus3 audio object destructor: installs vtable 0x009B3700, releases [object+4], gated by [0x00EAF507]
void refcount_release_shared(void *self);                               // 0x007729D0  this in esi
//   shared_ptr-style release: decrements the control block, then releases [self] through 0x00772A50
void refcount_release_small(void *self);                                // 0x008869C0  this in esi
//   releases a refcounted 8-byte block: decrements [block+4], frees it when zero
void free_three_pointer_block(void *self);                              // 0x0047BDD0  this in esi
//   frees a 12-byte three-pointer block through the IAT free and zeroes it (decrements the CRT block counter)
void basic_ostringstream_vtable_init(void *self);                       // 0x006041A0  this in ecx
//   basic_ostringstream constructor/destructor body - installs vtable 0x009B5A9C
void PackageResource_vtable_init(void *self);                           // 0x00855250  this in ecx
//   PackageResource constructor/destructor body - installs vtable 0x00A11820
uint32_t invoke_field_0x4(void *self);                                  // 0x0042F9F0  this in eax
//   call-through helper: inner = [self]; pushes [inner+4] and dispatches through the IAT slot 0x00943180; returns the callee value (the symbol map calls it a field getter)
void list_node_unregister_dtor(void *self);                             // 0x008337B0  this in ecx
//   destructor that unlinks a node from the global list [0x00EC3740] and resets vtable 0x00A101D0
void crt_list_array_delete(void *self);                                 // 0x0042C1D0  this in eax
//   destroys one list-of-lists object: calls 0x0042BFD0 then frees the head pointer
void msg_invalid_vector_subscript(void *self);                          // 0x0042C1F0  this in eax
//   single-call wrapper around the invalid-vector-subscript message 0x0042BCD0
void crt_stl_deallocation(void *self);                                  // 0x00403840  this in eax
//   CRT/STL deallocation helper
void ParameterProducer_vtable_init(void *self);                         // 0x00402320  this in ecx
//   ParameterProducer constructor/destructor body - installs vtable 0x0099C7DC
void ArrayUnwind_alias(void *self);                                     // 0x00886980  this in edi
//   single-call wrapper around __ArrayUnwind
void shared_ptr_decref(void *self);                                     // 0x00606C50  this in ecx
//   shared_ptr control-block release
void crt_string_tidy(void *self);                                       // 0x0086F710  this in ecx
//   _Tidy of a string-like object (pointer/size/capacity at +0/+4/+8): frees the buffer and resets the three fields
void string_double_dtor(void *self);                                    // 0x005F4C20  this in esi
//   destructor/reset helper for two std::string members at +0x00 and +0x1C: frees heap buffers and restores SSO-empty state
void clFileSaveSystem_vtable_init(void *self);                          // 0x00850560  this in ecx
//   clFileSaveSystem constructor/destructor body - installs vtable 0x00A11480
void *scalar_deleting_dtor(void *self);                                 // 0x007CE190  this in eax
//   calls an object destructor, decrements the allocation counter and frees the object
void clNBGPHeader_vtable_init(void *self);                              // 0x006FA910  this in eax
//   clNBGPHeader constructor/destructor body - installs vtable 0x009ED34C
void clItemPowerUp_vtable_init(void *self);                             // 0x006D97C0  this in ecx
//   clItemPowerUp constructor/destructor body - installs vtable 0x009DF37C
void clItemFront_vtable_init(void *self);                               // 0x006D6A30  this in ecx
//   clItemFront constructor/destructor body - installs vtable 0x009DE89C
void clItemRollUp_vtable_init(void *self);                              // 0x006D9E00  this in ecx
//   clItemRollUp constructor/destructor body - installs vtable 0x009DF87C
// ---------------------------------------------------------------------------
// /GS and C++ exception dispatch
// ---------------------------------------------------------------------------
extern uint32_t g_securityCookie;               // 0x00A57ABC
void __security_check_cookie(uint32_t cookie);  // 0x008C68A1
// Tail jump into MSVCR100!__CxxFrameHandler3 through the IAT slot
// 0x00943498 with the per-handler EH descriptor in eax. The other
// arguments are inherited from the caller; the descriptor contents are
// not read in this window.
int CxxFrameHandler3_thunk(const void *ehDescriptor); // 0x008C6E56
// ---------------------------------------------------------------------------
// Per-handler EH descriptors (read-only .rdata words in 0x00A45288..)
// One per handler funclet, referenced by the funclet that dispatches with it.
// ---------------------------------------------------------------------------
extern const uint8_t g_ehDescriptor_00907E26[];             // 0x00A45288
extern const uint8_t g_ehDescriptor_00907E70[];             // 0x00A452C0
extern const uint8_t g_ehDescriptor_00907EC9[];             // 0x00A45308
extern const uint8_t g_ehDescriptor_00907F01[];             // 0x00A4536C
extern const uint8_t g_ehDescriptor_00907F20[];             // 0x00A453C4
extern const uint8_t g_ehDescriptor_00907F4B[];             // 0x00A453F0
extern const uint8_t g_ehDescriptor_00907F96[];             // 0x00A45428
extern const uint8_t g_ehDescriptor_00907FEC[];             // 0x00A45470
extern const uint8_t g_ehDescriptor_0090804C[];             // 0x00A454B8
extern const uint8_t g_ehDescriptor_00908090[];             // 0x00A454F0
extern const uint8_t g_ehDescriptor_009080CE[];             // 0x00A45530
extern const uint8_t g_ehDescriptor_0090810D[];             // 0x00A45570
extern const uint8_t g_ehDescriptor_00908159[];             // 0x00A455B0
extern const uint8_t g_ehDescriptor_00908188[];             // 0x00A455E0
extern const uint8_t g_ehDescriptor_009081DB[];             // 0x00A45630
extern const uint8_t g_ehDescriptor_00908218[];             // 0x00A45660
extern const uint8_t g_ehDescriptor_0090827C[];             // 0x00A456C8
extern const uint8_t g_ehDescriptor_009082A8[];             // 0x00A456F8
extern const uint8_t g_ehDescriptor_009082F9[];             // 0x00A45740
extern const uint8_t g_ehDescriptor_0090833E[];             // 0x00A45780
extern const uint8_t g_ehDescriptor_00908389[];             // 0x00A457C8
extern const uint8_t g_ehDescriptor_009083C3[];             // 0x00A457F8
extern const uint8_t g_ehDescriptor_0090840B[];             // 0x00A45828
extern const uint8_t g_ehDescriptor_0090844B[];             // 0x00A45858
extern const uint8_t g_ehDescriptor_00908480[];             // 0x00A45890
extern const uint8_t g_ehDescriptor_009084C0[];             // 0x00A458C8
extern const uint8_t g_ehDescriptor_0090853D[];             // 0x00A45930
extern const uint8_t g_ehDescriptor_00908578[];             // 0x00A45960
extern const uint8_t g_ehDescriptor_009085D9[];             // 0x00A459A8
extern const uint8_t g_ehDescriptor_00908608[];             // 0x00A459D8
extern const uint8_t g_ehDescriptor_00908638[];             // 0x00A45A08
extern const uint8_t g_ehDescriptor_009086AF[];             // 0x00A45A70
extern const uint8_t g_ehDescriptor_009086E8[];             // 0x00A45AA0
extern const uint8_t g_ehDescriptor_00908718[];             // 0x00A45AD0
extern const uint8_t g_ehDescriptor_00908768[];             // 0x00A45B20
extern const uint8_t g_ehDescriptor_00908798[];             // 0x00A45B50
extern const uint8_t g_ehDescriptor_009087C8[];             // 0x00A45B80
extern const uint8_t g_ehDescriptor_009087F8[];             // 0x00A45BB0
extern const uint8_t g_ehDescriptor_00908828[];             // 0x00A45BE0
extern const uint8_t g_ehDescriptor_00908858[];             // 0x00A45C10
extern const uint8_t g_ehDescriptor_00908888[];             // 0x00A45C40
extern const uint8_t g_ehDescriptor_009088B8[];             // 0x00A45C70
extern const uint8_t g_ehDescriptor_009088E8[];             // 0x00A45CA0
extern const uint8_t g_ehDescriptor_00908918[];             // 0x00A45CD0
extern const uint8_t g_ehDescriptor_00908960[];             // 0x00A45D18
extern const uint8_t g_ehDescriptor_00908998[];             // 0x00A45D48
extern const uint8_t g_ehDescriptor_009089D6[];             // 0x00A45D80
extern const uint8_t g_ehDescriptor_00908A08[];             // 0x00A45DB0
extern const uint8_t g_ehDescriptor_00908A3B[];             // 0x00A45DE0
extern const uint8_t g_ehDescriptor_00908A78[];             // 0x00A45E10
extern const uint8_t g_ehDescriptor_00908B09[];             // 0x00A45E80
extern const uint8_t g_ehDescriptor_00908B48[];             // 0x00A45EB0
extern const uint8_t g_ehDescriptor_00908B86[];             // 0x00A45EE8
extern const uint8_t g_ehDescriptor_00908C13[];             // 0x00A45F58
extern const uint8_t g_ehDescriptor_00908C60[];             // 0x00A45F90
extern const uint8_t g_ehDescriptor_00908D4B[];             // 0x00A46040
extern const uint8_t g_ehDescriptor_00908D96[];             // 0x00A46078
extern const uint8_t g_ehDescriptor_00908DE4[];             // 0x00A460B0
extern const uint8_t g_ehDescriptor_00908E23[];             // 0x00A460E8
extern const uint8_t g_ehDescriptor_00908E48[];             // 0x00A46118
}
