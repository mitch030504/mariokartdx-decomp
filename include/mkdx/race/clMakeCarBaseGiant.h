// ---------------------------------------------------------------------------
// clMakeCarBaseGiant.h - partial layout view and entry points for the huge
// clMakeCarBase body family (tail-merged entries into one body that ends at
// 0x00655400: 20 return through its epilogue, 4 tail-jump into 0x0065156F)
// plus the other clMakeCarBase giants of this slice.
//
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Layout : a *partial view*. Every member is named after its guest byte offset
//          (m_XXXX) because the type corpus only proves the prefix; the
//          // +0xNN comments are the guest offsets and are what the self-check
//          reads. The C++ packing is best-effort (a member is uint8_t[N] when
//          the next proven offset is closer than 4 bytes), so never use it for
//          pointer arithmetic - use the offsets.
//
// @this in the source is the guest register that holds the object, not the
// C++ receiver; every entry point takes it as an explicit `self`.
// ---------------------------------------------------------------------------
#pragma once

#include <stdint.h>

namespace mkdx {

// Partial view of the clMakeCarBase object seen by the giant bodies. Offsets
// past 0xC98 are clPlayerCar members reached through the same object.
struct clMakeCarBaseGiant {
    uint8_t pad_0000[0x4]; // +0x0000..0x0004
    uint32_t m_0004; // +0x0004
    uint8_t pad_0008[0x4]; // +0x0008..0x000C
    uint32_t m_000C; // +0x000C
    uint8_t pad_0010[0x89]; // +0x0010..0x0099
    uint8_t m_0099[1]; // +0x0099
    uint8_t m_009A[2]; // +0x009A
    uint32_t m_009C; // +0x009C
    uint8_t pad_00A0[0x2C]; // +0x00A0..0x00CC
    uint32_t m_00CC; // +0x00CC
    uint32_t m_00D0; // +0x00D0
    uint32_t m_00D4; // +0x00D4
    uint8_t pad_00D8[0x14]; // +0x00D8..0x00EC
    uint32_t m_00EC; // +0x00EC
    uint32_t m_00F0; // +0x00F0
    uint8_t pad_00F4[0x4]; // +0x00F4..0x00F8
    uint32_t m_00F8; // +0x00F8
    uint32_t m_00FC; // +0x00FC
    uint32_t m_0100; // +0x0100
    uint8_t pad_0104[0x4]; // +0x0104..0x0108
    uint32_t m_0108; // +0x0108
    uint8_t pad_010C[0x1BC]; // +0x010C..0x02C8
    uint32_t m_02C8; // +0x02C8
    uint8_t pad_02CC[0x7C]; // +0x02CC..0x0348
    uint32_t m_0348; // +0x0348
    uint32_t m_034C; // +0x034C
    uint32_t m_0350; // +0x0350
    uint8_t pad_0354[0x38]; // +0x0354..0x038C
    uint32_t m_038C; // +0x038C
    uint32_t m_0390; // +0x0390
    uint8_t pad_0394[0x10]; // +0x0394..0x03A4
    uint32_t m_03A4; // +0x03A4
    uint32_t m_03A8; // +0x03A8
    uint8_t pad_03AC[0x34]; // +0x03AC..0x03E0
    uint32_t m_03E0; // +0x03E0
    uint8_t pad_03E4[0x38]; // +0x03E4..0x041C
    uint32_t m_041C; // +0x041C
    uint32_t m_0420; // +0x0420
    uint8_t pad_0424[0x38]; // +0x0424..0x045C
    uint32_t m_045C; // +0x045C
    uint8_t pad_0460[0x4]; // +0x0460..0x0464
    uint32_t m_0464; // +0x0464
    uint8_t pad_0468[0x5]; // +0x0468..0x046D
    uint32_t m_046D; // +0x046D
    uint8_t pad_0471[0x13]; // +0x0471..0x0484
    uint32_t m_0484; // +0x0484
    uint8_t pad_0488[0x4]; // +0x0488..0x048C
    uint32_t m_048C; // +0x048C
    uint32_t m_0490; // +0x0490
    uint8_t pad_0494[0xC4]; // +0x0494..0x0558
    uint32_t m_0558; // +0x0558
    uint8_t pad_055C[0x8C]; // +0x055C..0x05E8
    uint32_t m_05E8; // +0x05E8
    uint32_t m_05EC; // +0x05EC
    uint32_t m_05F0; // +0x05F0
    uint8_t pad_05F4[0x14]; // +0x05F4..0x0608
    uint32_t m_0608; // +0x0608
    uint32_t m_060C; // +0x060C
    uint32_t m_0610; // +0x0610
    uint8_t pad_0614[0x14]; // +0x0614..0x0628
    uint32_t m_0628; // +0x0628
    uint32_t m_062C; // +0x062C
    uint32_t m_0630; // +0x0630
    uint32_t m_0634; // +0x0634
    uint32_t m_0638; // +0x0638
    uint32_t m_063C; // +0x063C
    uint8_t pad_0640[0x120]; // +0x0640..0x0760
    uint32_t m_0760; // +0x0760
    uint32_t m_0764; // +0x0764
    uint32_t m_0768; // +0x0768
    uint8_t pad_076C[0xC]; // +0x076C..0x0778
    uint32_t m_0778; // +0x0778
    uint32_t m_077C; // +0x077C
    uint32_t m_0780; // +0x0780
    uint8_t pad_0784[0x8]; // +0x0784..0x078C
    uint32_t m_078C; // +0x078C
    uint8_t pad_0790[0x6C]; // +0x0790..0x07FC
    uint32_t m_07FC; // +0x07FC
    uint32_t m_0800; // +0x0800
    uint32_t m_0804; // +0x0804
    uint32_t m_0808; // +0x0808
    uint32_t m_080C; // +0x080C
    uint32_t m_0810; // +0x0810
    uint32_t m_0814; // +0x0814
    uint8_t pad_0818[0x2C]; // +0x0818..0x0844
    uint32_t m_0844; // +0x0844
    uint32_t m_0848; // +0x0848
    uint8_t pad_084C[0x8]; // +0x084C..0x0854
    uint32_t m_0854; // +0x0854
    uint32_t m_0858; // +0x0858
    uint32_t m_085C; // +0x085C
    uint8_t pad_0860[0x18]; // +0x0860..0x0878
    uint32_t m_0878; // +0x0878
    uint8_t pad_087C[0x14]; // +0x087C..0x0890
    uint32_t m_0890; // +0x0890
    uint32_t m_0894; // +0x0894
    uint32_t m_0898; // +0x0898
    uint32_t m_089C; // +0x089C
    uint32_t m_08A0; // +0x08A0
    uint32_t m_08A4; // +0x08A4
    uint8_t pad_08A8[0x68]; // +0x08A8..0x0910
    uint32_t m_0910; // +0x0910
    uint32_t m_0914; // +0x0914
    uint32_t m_0918; // +0x0918
    uint8_t pad_091C[0x34]; // +0x091C..0x0950
    uint32_t m_0950; // +0x0950
    uint32_t m_0954; // +0x0954
    uint32_t m_0958; // +0x0958
    uint8_t pad_095C[0x88]; // +0x095C..0x09E4
    uint32_t m_09E4; // +0x09E4
    uint32_t m_09E8; // +0x09E8
    uint8_t pad_09EC[0x4]; // +0x09EC..0x09F0
    uint32_t m_09F0; // +0x09F0
    uint8_t pad_09F4[0xB4]; // +0x09F4..0x0AA8
    uint32_t m_0AA8; // +0x0AA8
    uint32_t m_0AAC; // +0x0AAC
    uint8_t pad_0AB0[0x3C]; // +0x0AB0..0x0AEC
    uint8_t m_0AEC[1]; // +0x0AEC
    uint32_t m_0AED; // +0x0AED
    uint8_t pad_0AF1[0xF7]; // +0x0AF1..0x0BE8
    uint32_t m_0BE8; // +0x0BE8
    uint32_t m_0BEC; // +0x0BEC
    uint32_t m_0BF0; // +0x0BF0
    uint32_t m_0BF4; // +0x0BF4
    uint8_t pad_0BF8[0x24]; // +0x0BF8..0x0C1C
    uint32_t m_0C1C; // +0x0C1C
    uint8_t pad_0C20[0x3]; // +0x0C20..0x0C23
    uint8_t m_0C23[1]; // +0x0C23
    uint32_t m_0C24; // +0x0C24
    uint8_t pad_0C28[0x14]; // +0x0C28..0x0C3C
    uint32_t m_0C3C; // +0x0C3C
    uint32_t m_0C40; // +0x0C40
    uint32_t m_0C44; // +0x0C44
    uint8_t pad_0C48[0x30]; // +0x0C48..0x0C78
    uint8_t m_0C78[1]; // +0x0C78
    uint32_t m_0C79; // +0x0C79
    uint8_t pad_0C7D[0x7]; // +0x0C7D..0x0C84
    uint32_t m_0C84; // +0x0C84
    uint8_t pad_0C88[0x4]; // +0x0C88..0x0C8C
    uint32_t m_0C8C; // +0x0C8C
    uint8_t pad_0C90[0x2C]; // +0x0C90..0x0CBC
    uint32_t m_0CBC; // +0x0CBC
    uint8_t pad_0CC0[0x20]; // +0x0CC0..0x0CE0
    uint32_t m_0CE0; // +0x0CE0
    uint32_t m_0CE4; // +0x0CE4
    uint32_t m_0CE8; // +0x0CE8
    uint32_t m_0CEC; // +0x0CEC
    uint8_t pad_0CF0[0x18]; // +0x0CF0..0x0D08
    uint32_t m_0D08; // +0x0D08
    uint32_t m_0D0C; // +0x0D0C
    uint32_t m_0D10; // +0x0D10
    uint8_t pad_0D14[0x58]; // +0x0D14..0x0D6C
    uint8_t m_0D6C[1]; // +0x0D6C
    uint32_t m_0D6D; // +0x0D6D
};

// Address-only global views used by the giant bodies (contents not decoded).
extern uint32_t g_625D90; // 0x00625D90
extern uint32_t g_64ED00; // 0x0064ED00
extern uint32_t g_662345; // 0x00662345
extern uint32_t g_662385; // 0x00662385
extern uint32_t g_6623C5; // 0x006623C5
extern uint32_t g_662405; // 0x00662405
extern uint32_t g_662445; // 0x00662445
extern uint32_t g_662C14; // 0x00662C14
extern uint32_t g_66A8AF; // 0x0066A8AF
extern uint32_t g_66A8EE; // 0x0066A8EE
extern uint32_t g_66B530; // 0x0066B530
extern uint32_t g_66B538; // 0x0066B538
extern uint32_t g_66F5FC; // 0x0066F5FC
extern uint32_t g_66F669; // 0x0066F669
extern uint32_t g_66F682; // 0x0066F682
extern uint32_t g_66F692; // 0x0066F692
extern uint32_t g_66F6A4; // 0x0066F6A4
extern uint32_t g_66F6FD; // 0x0066F6FD
extern uint32_t g_66F72D; // 0x0066F72D
extern uint32_t g_66F753; // 0x0066F753
extern uint32_t g_66F7B2; // 0x0066F7B2
extern uint32_t g_66F7D3; // 0x0066F7D3
extern uint32_t g_66F808; // 0x0066F808
extern uint32_t g_66F819; // 0x0066F819
extern uint32_t g_66F82A; // 0x0066F82A
extern uint32_t g_66F83B; // 0x0066F83B
extern uint32_t g_66F84C; // 0x0066F84C
extern uint32_t g_66F85D; // 0x0066F85D
extern uint32_t g_66F9C1; // 0x0066F9C1
extern uint32_t g_66F9D2; // 0x0066F9D2
extern uint32_t g_66F9E3; // 0x0066F9E3
extern uint32_t g_66F9F4; // 0x0066F9F4
extern uint32_t g_66FA05; // 0x0066FA05
extern uint32_t g_66FB61; // 0x0066FB61
extern uint32_t g_66FCC1; // 0x0066FCC1
extern uint32_t g_66FF32; // 0x0066FF32
extern uint32_t g_670091; // 0x00670091
extern uint32_t g_670212; // 0x00670212
extern uint32_t g_67039F; // 0x0067039F
extern uint32_t g_6704EA; // 0x006704EA
extern uint32_t g_6709C4; // 0x006709C4
extern uint32_t g_670A2C; // 0x00670A2C
extern uint32_t g_670A40; // 0x00670A40
extern uint32_t g_670AB4; // 0x00670AB4
extern uint32_t g_670ACC; // 0x00670ACC
extern uint32_t g_919BBB; // 0x00919BBB
extern uint32_t g_9434CC; // 0x009434CC
extern uint32_t g_9434D0; // 0x009434D0
extern uint32_t g_943658; // 0x00943658
extern uint32_t g_946774; // 0x00946774
extern uint32_t g_94677C; // 0x0094677C
extern uint32_t g_946780; // 0x00946780
extern uint32_t g_946784; // 0x00946784
extern uint32_t g_94679C; // 0x0094679C
extern uint32_t g_948D5C; // 0x00948D5C
extern uint32_t g_98BCBC; // 0x0098BCBC
extern uint32_t g_98BCD8; // 0x0098BCD8
extern uint32_t g_98BE38; // 0x0098BE38
extern uint32_t g_98BEE8; // 0x0098BEE8
extern uint32_t g_98C624; // 0x0098C624
extern uint32_t g_98CF10; // 0x0098CF10
extern uint32_t g_990F70; // 0x00990F70
extern uint32_t g_990F8C; // 0x00990F8C
extern uint32_t g_9915B4; // 0x009915B4
extern uint32_t g_992264; // 0x00992264
extern uint32_t g_992308; // 0x00992308
extern uint32_t g_992374; // 0x00992374
extern uint32_t g_992658; // 0x00992658
extern uint32_t g_99265C; // 0x0099265C
extern uint32_t g_992668; // 0x00992668
extern uint32_t g_99318C; // 0x0099318C
extern uint32_t g_996AD0; // 0x00996AD0
extern uint32_t g_996C30; // 0x00996C30
extern uint32_t g_996C70; // 0x00996C70
extern uint32_t g_996C74; // 0x00996C74
extern uint32_t g_996CDC; // 0x00996CDC
extern uint32_t g_996CE0; // 0x00996CE0
extern uint32_t g_99A784; // 0x0099A784
extern uint32_t g_9BC49C; // 0x009BC49C
extern uint32_t g_9BE4A0; // 0x009BE4A0
extern uint32_t g_9BE6CC; // 0x009BE6CC
extern uint32_t g_9BE9E8; // 0x009BE9E8
extern uint32_t g_9F5F20; // 0x009F5F20
extern uint32_t g_A102E0; // 0x00A102E0
extern uint32_t g_A10334; // 0x00A10334
extern uint32_t g_A176A0; // 0x00A176A0
extern uint32_t g_A176D0; // 0x00A176D0
extern uint32_t g_A176D8; // 0x00A176D8
extern uint32_t g_A176E0; // 0x00A176E0
extern uint32_t g_A176F0; // 0x00A176F0
extern uint32_t g_A17738; // 0x00A17738
extern uint32_t g_A17740; // 0x00A17740
extern uint32_t g_A17748; // 0x00A17748
extern uint32_t g_A17750; // 0x00A17750
extern uint32_t g_A17788; // 0x00A17788
extern uint32_t g_A177D8; // 0x00A177D8
extern uint32_t g_A177E0; // 0x00A177E0
extern uint32_t g_A177F0; // 0x00A177F0
extern uint32_t g_A177F8; // 0x00A177F8
extern uint32_t g_A17840; // 0x00A17840
extern uint32_t g_A17868; // 0x00A17868
extern uint32_t g_A17880; // 0x00A17880
extern uint32_t g_A17888; // 0x00A17888
extern uint32_t g_A17898; // 0x00A17898
extern uint32_t g_A178B8; // 0x00A178B8
extern uint32_t g_A178C0; // 0x00A178C0
extern uint32_t g_A178D0; // 0x00A178D0
extern uint32_t g_A17910; // 0x00A17910
extern uint32_t g_A17988; // 0x00A17988
extern uint32_t g_A17990; // 0x00A17990
extern uint32_t g_A179A8; // 0x00A179A8
extern uint32_t g_A179B0; // 0x00A179B0
extern uint32_t g_A17A50; // 0x00A17A50
extern uint32_t g_A17A68; // 0x00A17A68
extern uint32_t g_A17A98; // 0x00A17A98
extern uint32_t g_A17AC8; // 0x00A17AC8
extern uint32_t g_A17AD8; // 0x00A17AD8
extern uint32_t g_A17AE8; // 0x00A17AE8
extern uint32_t g_A17B18; // 0x00A17B18
extern uint32_t g_A17C30; // 0x00A17C30
extern uint32_t g_A17C50; // 0x00A17C50
extern uint32_t g_A17C60; // 0x00A17C60
extern uint32_t g_A17C68; // 0x00A17C68
extern uint32_t g_A17CD8; // 0x00A17CD8
extern uint32_t g_A17CE8; // 0x00A17CE8
extern uint32_t g_A17D20; // 0x00A17D20
extern uint32_t g_A17D5C; // 0x00A17D5C
extern uint32_t g_A17D60; // 0x00A17D60
extern uint32_t g_A17DA4; // 0x00A17DA4
extern uint32_t g_A17DF8; // 0x00A17DF8
extern uint32_t g_A17E00; // 0x00A17E00
extern uint32_t g_A17E10; // 0x00A17E10
extern uint32_t g_A17E48; // 0x00A17E48
extern uint32_t g_A17EA8; // 0x00A17EA8
extern uint32_t g_A17F00; // 0x00A17F00
extern uint32_t g_A17F10; // 0x00A17F10
extern uint32_t g_A17F30; // 0x00A17F30
extern uint32_t g_A17F40; // 0x00A17F40
extern uint32_t g_A17F48; // 0x00A17F48
extern uint32_t g_A17F58; // 0x00A17F58
extern uint32_t g_A180C0; // 0x00A180C0
extern uint32_t g_A181E4; // 0x00A181E4
extern uint32_t g_A18208; // 0x00A18208
extern uint32_t g_A18230; // 0x00A18230
extern uint32_t g_A18258; // 0x00A18258
extern uint32_t g_A182AC; // 0x00A182AC
extern uint32_t g_A18304; // 0x00A18304
extern uint32_t g_A18378; // 0x00A18378
extern uint32_t g_A18480; // 0x00A18480
extern uint32_t g_A18540; // 0x00A18540
extern uint32_t g_A18708; // 0x00A18708
extern uint32_t g_A18748; // 0x00A18748
extern uint32_t g_A18778; // 0x00A18778
extern uint32_t g_A18780; // 0x00A18780
extern uint32_t g_A18788; // 0x00A18788
extern uint32_t g_A18790; // 0x00A18790
extern uint32_t g_A18798; // 0x00A18798
extern uint32_t g_A187A0; // 0x00A187A0
extern uint32_t g_A187A8; // 0x00A187A8
extern uint32_t g_A187B0; // 0x00A187B0
extern uint32_t g_A187B8; // 0x00A187B8
extern uint32_t g_A187F0; // 0x00A187F0
extern uint32_t g_A57ABC; // 0x00A57ABC
extern uint32_t g_A5C384; // 0x00A5C384
extern uint32_t g_A8CFE4; // 0x00A8CFE4
extern uint32_t g_A90960; // 0x00A90960
extern uint32_t g_AA1FA4; // 0x00AA1FA4
extern uint32_t g_AA1FC8; // 0x00AA1FC8
extern uint32_t g_EAD0B0; // 0x00EAD0B0
extern uint32_t g_EAED9C; // 0x00EAED9C
extern uint32_t g_EAEDA0; // 0x00EAEDA0
extern uint32_t g_EAEDF0; // 0x00EAEDF0
extern uint32_t g_EAEDF4; // 0x00EAEDF4
extern uint32_t g_EAEE5C; // 0x00EAEE5C
extern uint32_t g_EAEE80; // 0x00EAEE80
extern uint32_t g_EAEE90; // 0x00EAEE90
extern uint32_t g_EAEE9C; // 0x00EAEE9C
extern uint32_t g_EAEEA4; // 0x00EAEEA4
extern uint32_t g_EAEEA8; // 0x00EAEEA8
extern uint32_t g_EAEEB4; // 0x00EAEEB4
extern uint32_t g_EAEEB8; // 0x00EAEEB8
extern uint32_t g_EAEF40; // 0x00EAEF40
extern uint32_t g_EAEF50; // 0x00EAEF50
extern uint32_t g_EAF4B0; // 0x00EAF4B0
extern uint32_t g_EAF9F8; // 0x00EAF9F8
extern uint32_t g_EAFF00; // 0x00EAFF00
extern uint32_t g_EAFF44; // 0x00EAFF44
extern uint32_t g_EB8F88; // 0x00EB8F88
extern uint32_t g_EB8F8C; // 0x00EB8F8C
extern uint32_t g_EB8FA4; // 0x00EB8FA4
extern uint32_t g_EB8FA8; // 0x00EB8FA8
extern uint32_t g_EB90A8; // 0x00EB90A8
extern uint32_t g_EC2A08; // 0x00EC2A08
extern uint32_t g_EC2A34; // 0x00EC2A34
extern uint32_t g_EC2A3C; // 0x00EC2A3C
extern uint32_t g_EC2A40; // 0x00EC2A40

// Call targets of the giant bodies (names are positional when the symbol map
// has none; every name is listed in MAPPING-fragment.tsv with its VA).
void sub_00405B40(...);
void sub_0040F960(...);
void sub_0040F9C0(...);
void sub_0040FA40(...);
void Vec3Subtract(...);
void sub_004122B0(...);
void sub_00412300(...);
void sub_004188E0(...);
void sub_0041D9C0(...);
void AbsFloat(...);
void copy_vec3_from_nested(...);
void EntryForValue(...);
void sub_004315A0(...);
void sub_00433D20(...);
void sub_00433D40(...);
void sub_0048A7D0(...);
void sub_00494DA0(...);
void sub_004B75D0(...);
void sub_004C1920(...);
void sub_004C1AE0(...);
void sub_004C1B30(...);
void sub_005E3EB0(...);
void sub_005F70B0(...);
void sub_006074B0(...);
void sub_00617C60(...);
void sub_0061CE60(...);
void sub_0061E9C0(...);
void sub_0061EE60(...);
void sub_00620AD0(...);
void sub_006258F0(...);
void GetCarTableEntry(...);
void sub_00633E70(...);
void sub_006383A0(...);
void sub_006417F0(...);
void sub_00642870(...);
void sub_00642920(...);
void sub_00642B30(...);
void sub_00648530(...);
void clCarActDamageInSky__update(...);
void SyncFromGlobal(...);
void sub_00648BD0(...);
void sub_00648E60(...);
void sub_00649180(...);
void sub_00649270(...);
void IndexToEntry(...);
void sub_006499A0(...);
void sub_0064A3D0(...);
void sub_0064B370(...);
void IsStateGateOpen(...);
void helper_clItemObsess_0064B720(...);
void sub_0064BBF0(...);
void sub_0064EE00(...);
void sub_0065156F(...);
void sub_006517D9(...);
void sub_00653BE7(...);
void clMakeCarBase__test_lock_bits(...);
void sub_00655480(...);
void sub_00655750(...);
void sub_006560C0(...);
void sub_00656490(...);
void sub_00656750(...);
void sub_006571C0(...);
void sub_00658EB0(...);
void sub_00658F50(...);
void sub_00658FA0(...);
void sub_0065B120(...);
void sub_0065B290(...);
void sub_0065D690(...);
void sub_0065D870(...);
void ForwardFloatToSlot1(...);
void sub_0065E010(...);
void sub_0065E110(...);
void State24Is2EOr4F(...);
void State24Is2F(...);
void sub_0065E3E0(...);
void sub_0065E8F0(...);
void sub_0065F0C0(...);
void sub_0065F250(...);
void sub_0065FC90(...);
void sub_0065FEA0(...);
void sub_0065FF70(...);
void sub_00660090(...);
void sub_00662090(...);
void sub_00662C30(...);
void sub_00662D30(...);
void sub_00662F30(...);
void sub_00663400(...);
void sub_00668BD0(...);
void sub_00668C90(...);
void sub_006696C0(...);
void sub_006696F0(...);
void sub_006697D0(...);
void sub_00669830(...);
void sub_0066A6F0(...);
void sub_0066A710(...);
void sub_0066B550(...);
void IsSlotFree(...);
void sub_0066E750(...);
void sub_0066E890(...);
void sub_0066E8C0(...);
void clmakecarbase_effect__0066E8F0(...);
void sub_0066EA50(...);
void sub_0066EB40(...);
void sub_0066EC40(...);
void sub_0066ED70(...);
void CallSubObjects(...);
void sub_00671940(...);
void sub_00671970(...);
void sub_00672080(...);
void sub_00672640(...);
void sub_00672660(...);
void CarIdToIndex(...);
void sub_00672CF0(...);
void StoreSubValue(...);
void DispatchListNodes(...);
void sub_0067BC10(...);
void sub_0067BCA0(...);
void sub_0067BDD0(...);
void sub_00690940(...);
void sub_006A9DA0(...);
void sub_006CE820(...);
void sub_006CECD0(...);
void CheckB0BCB4(...);
void sub_006CF6B0(...);
void sub_006DEFD0(...);
void sub_0076A1C0(...);
void sub_0076A420(...);
void sub_0076B460(...);
void sub_0076B6A0(...);
void ApplyIndexedValue(...);
void ResetBlock74(...);
void IsBusy(...);
void sub_00832FB0(...);
void sub_00833030(...);
void sub_008379F0(...);
void sub_00837BC0(...);
void sub_00837CA0(...);
void sub_00837D20(...);
void sub_00837FE0(...);
void sub_00838050(...);
void sub_008380C0(...);
void sub_008386E0(...);
void sub_00838840(...);
void sub_008388D0(...);
void sub_00849C90(...);
void sub_00873E80(...);
void CarScaleRatio(...);
void sub_00873F00(...);
void sub_00874100(...);
void sub_00874130(...);
void CopyTargetVec3(...);
void sub_0087CB40(...);
void ResetTransformFloats(...);
void sub_008C68A1(...);
void DestroySequenceVector(...);
void sub_008C6F7E(...);
void sub_008C70A0(...);
void __ftol2(...);
void sub_008F1BD6(...);
void sub_008F1BFA(...);
void sub_008F1C00(...);
void sub_008F1C06(...);
void CipowThunk(...);
void thunk_rtdynamiccast_008F1CD2(...);

// Entry points reconstructed in src/race/clMakeCarBaseGiant.cpp.
uint32_t SharedCarBodyEntry_0064EE00(clMakeCarBaseGiant *self, ...);
uint32_t SharedCarBodyEntry_0064FE29(clMakeCarBaseGiant *self, ...);
uint32_t SharedCarBodyEntry_0064FBF5(clMakeCarBaseGiant *self, ...);
uint32_t SharedCarBodyEntry_0064FB91(clMakeCarBaseGiant *self, ...);
uint32_t SharedCarBodyEntry_0064FDAB(clMakeCarBaseGiant *self, ...);
uint32_t SharedCarBodyEntry_0065002B(clMakeCarBaseGiant *self, ...);
uint32_t SharedCarBodyEntry_006517D9(clMakeCarBaseGiant *self, ...);
uint32_t SharedCarBodyEntry_00652342(clMakeCarBaseGiant *self, ...);
uint32_t SharedCarBodyEntry_00652666(clMakeCarBaseGiant *self, ...);
uint32_t SharedCarBodyEntry_00652A33(clMakeCarBaseGiant *self, ...);
uint32_t SharedCarBodyEntry_00652D61(clMakeCarBaseGiant *self, ...);
uint32_t SharedCarBodyEntry_00652F0C(clMakeCarBaseGiant *self, ...);
uint32_t SharedCarBodyEntry_00652F50(clMakeCarBaseGiant *self, ...);
uint32_t SharedCarBodyEntry_00652F6A(clMakeCarBaseGiant *self, ...);
uint32_t SharedCarBodyEntry_006533D5(clMakeCarBaseGiant *self, ...);
uint32_t SharedCarBodyEntry_00653583(clMakeCarBaseGiant *self, ...);
uint32_t SharedCarBodyEntry_006535CA(clMakeCarBaseGiant *self, ...);
uint32_t SharedCarBodyEntry_0065120E(clMakeCarBaseGiant *self, ...);
uint32_t CarBodyEntry_00650039(clMakeCarBaseGiant *self, ...);
uint32_t CarBodyEntry_0065049F(clMakeCarBaseGiant *self, ...);
uint32_t CarBodyEntry_0065055A(clMakeCarBaseGiant *self, ...);
uint32_t SharedCarBodyEntry_00653BD5(clMakeCarBaseGiant *self, ...);
uint32_t SharedCarBodyEntry_00653BE7(clMakeCarBaseGiant *self, ...);
uint32_t CarBodyEntry_0066F320(clMakeCarBaseGiant *self, ...);
uint32_t CarBodyEntry_00650907(clMakeCarBaseGiant *self, ...);
uint32_t CarBodyEntry_0066A730(clMakeCarBaseGiant *self, ...);

} // namespace mkdx
