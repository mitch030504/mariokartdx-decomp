// ---------------------------------------------------------------------------
// clMakeCarBaseGiant.cpp - structure-first reconstruction of the giant
// clMakeCarBase bodies of the B21-race cont-kart2-giant slice.
// Target: MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86).
//
// What is reconstructed: the entry/ABI, the join and loop state graph,
// every direct call edge (as a named helper), every constant-offset field
// access of the guest object register, and every guest global.
// What is NOT: per-instruction semantics, exact branch conditions, x87
// value flow and the SEH handler bodies. Regions that only do arithmetic
// are marked as unsupported sub-blocks instead of being invented.
//
// @lift <VA> @this <reg> @class <view> @branches/@indirect are measured from
// lift/<VA>.c with the same rules as tools/selfcheck_giant.py.
// ---------------------------------------------------------------------------
#include "mkdx/race/clMakeCarBaseGiant.h"
namespace mkdx {
// ===== structure ===========================================================
// lift 11523 lines, 678 labels; @branches 559, @indirect 20.
// ABI: ret 0xC (3 stack dwords), 2 guest argument dword(s) beside the object.
// Frame: full prologue (push ebp / mov ebp,esp / aligned esp).
// Family: one of the 20 entries into the shared car body that ends at 0x00655400 (same code, different entry states).
// First join/state head: L_0064EE5A (lift line 33).
// Loop heads (labels with a back edge): 32: L_0064EE5A, L_0064EE6A, L_0064EE7A, L_0064EEE1, L_0064F427, L_0064F5D1, L_0064F5DE, L_0064FFD1, L_0065049F, L_0065055A, L_00650879, L_00650907 ...
// Exit: 00655400.
//
// @lift 0064EE00
// @this ebx
// @class clMakeCarBaseGiant
// @branches 559
// @indirect 20
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_0064EE5A (0x0064EE5A): <- L_0064EF45  [loop back: L_0064EF45]
//   L_0064EE6A (0x0064EE6A): <- L_0064EF45, L_0064EF63  [loop back: L_0064EF45,L_0064EF63]
//   L_0064EE7A (0x0064EE7A): <- L_0064EE5A, L_0064EF63  [loop back: L_0064EF63]
//   L_0064EEE1 (0x0064EEE1): <- L_0064EE6A, L_0064EE7A, L_0064EF81  [loop back: L_0064EF81]
//   L_0064F2C6 (0x0064F2C6): <- L_0064F1F5, L_0064F20F
//   L_0064F2CC (0x0064F2CC): <- L_0064F1A6, L_0064F1DB, L_0064F25E, L_0064F290
//   L_0064F3C7 (0x0064F3C7): <- L_0064F351, L_0064F38B
//   L_0064F427 (0x0064F427): <- L_0064F44D, L_0064F472  [loop back: L_0064F44D,L_0064F472]
//   L_0064F571 (0x0064F571): <- L_0064F4FB, L_0064F535
//   L_0064F5D1 (0x0064F5D1): <- L_0064F5E4, L_0064F609  [loop back: L_0064F5E4,L_0064F609]
//   L_0064F5DE (0x0064F5DE): <- L_0064F617  [loop back: L_0064F617]
//   L_0064F6B6 (0x0064F6B6): <- L_0064F427, L_0064F480, L_0064F4A4, L_0064F62C, L_0064F642, L_0064F680
//   L_0064F84F (0x0064F84F): <- L_0064F7AA, L_0064F83C
//   L_0064F90B (0x0064F90B): <- L_0064F8A9, L_0064F8DD
//   L_0064F987 (0x0064F987): <- L_0064F90B, L_0064F954
//   L_0064FB91 (0x0064FB91): <- L_0064FA1F, L_0064FA5C, L_0064FA95, L_0064FAC7, L_0064FB04, L_0064FB3E
//   L_0064FCB3 (0x0064FCB3): <- L_0064FC49, L_0064FC7B
//   L_0064FD21 (0x0064FD21): <- L_0064FCE5, L_0064FD10
//   L_0064FD32 (0x0064FD32): <- L_0064FB91, L_0064FBE1
//   L_0064FEAA (0x0064FEAA): <- L_0064FE48, L_0064FE74
//   L_0064FFD1 (0x0064FFD1): <- L_00650027  [loop back: L_00650027]
//   L_00650039 (0x00650039): <- L_0064FD8F, L_0064FDAB, L_0064FDF2, L_0064FE14, L_0064FFB8, L_0065001A
//   L_00650239 (0x00650239): <- L_006501CA, L_00650228
//   L_00650280 (0x00650280): <- L_00650239, L_00650271
//   L_00650331 (0x00650331): <- L_006502FB, L_00650316
//   L_006503AC (0x006503AC): <- L_0065034A, L_00650376
//   L_00650408 (0x00650408): <- L_006503DE, L_006503FC
//   L_0065049F (0x0065049F): <- L_006504F3  [loop back: L_006504F3]
//   L_0065055A (0x0065055A): <- L_0065058C  [loop back: L_0065058C]
//   L_006506E5 (0x006506E5): <- L_006506B5, L_006506D6
//   L_00650758 (0x00650758): <- L_00650728, L_0065074B
//   L_00650795 (0x00650795): <- L_00650758, L_00650786
//   L_006507D1 (0x006507D1): <- L_00650795, L_006507B6
//   L_00650858 (0x00650858): <- L_00650808, L_0065084B
//   L_00650879 (0x00650879): <- L_00650879  [loop back: L_00650879]
//   L_00650907 (0x00650907): <- L_0065093B  [loop back: L_0065093B]
//   L_00650947 (0x00650947): <- L_006508D3, L_00650907, L_0065091C
//   L_006509F2 (0x006509F2): <- L_006509AC, L_006509D9
//   L_00650B50 (0x00650B50): <- L_00650B50  [loop back: L_00650B50]
//   L_00650D53 (0x00650D53): <- L_00650B67, L_00650D40
//   L_00650F58 (0x00650F58): <- L_00650F28, L_00650F3F
//   L_00650F9F (0x00650F9F): <- L_00650F58, L_00650F8C
//   L_00650FEC (0x00650FEC): <- L_00650F9F, L_00650FD1
//   L_006511F7 (0x006511F7): <- L_006511BB, L_006511E4
//   L_0065120E (0x0065120E): <- L_00651237  [loop back: L_00651237]
//   L_00651210 (0x00651210): <- L_00651237  [loop back: L_00651237]
//   L_00651265 (0x00651265): <- L_00651210, L_00651246
//   L_00651317 (0x00651317): <- L_00651265, L_00651300
//   L_006513F9 (0x006513F9): <- L_006513AC, L_006513DC
//   L_006513FD (0x006513FD): <- L_006513AC, L_006513DC
//   L_0065144E (0x0065144E): <- L_006514A6  [loop back: L_006514A6]
//   L_00651458 (0x00651458): <- L_006513FD, L_006514A6  [loop back: L_006514A6]
//   L_00651559 (0x00651559): <- L_00651526, L_00651542
//   L_00651561 (0x00651561): <- L_006514C5, L_006514F4
//   L_0065156F (0x0065156F): <- L_00651491, L_00651514
//   L_00652342 (0x00652342): <- L_00652235, L_00652297, L_006522A9
//   L_0065241D (0x0065241D): <- L_0065239B, L_006523DB
//   L_00652465 (0x00652465): <- L_0065241D, L_0065244A
//   L_00652556 (0x00652556): <- L_00652488, L_00652517, L_0065253E
//   L_0065261A (0x0065261A): <- L_006525B1, L_00652601
//   L_00652666 (0x00652666): <- L_00652697  [loop back: L_00652697]
//   L_00652668 (0x00652668): <- L_00652697  [loop back: L_00652697]
//   L_00652826 (0x00652826): <- L_006527DD, L_0065280E
//   L_0065295A (0x0065295A): <- L_00652913, L_0065294B
//   L_006529B1 (0x006529B1): <- L_0065295A, L_0065298F
//   L_006529B3 (0x006529B3): <- L_006528A0, L_006528F4, L_0065299B
//   L_00652A33 (0x00652A33): <- L_006529E0, L_00652AC2  [loop back: L_00652AC2]
//   L_00652BCB (0x00652BCB): <- L_00652A72, L_00652AE4, L_00652B34
//   L_00652C13 (0x00652C13): <- L_00652BCB, L_00652C02
//   L_00652C67 (0x00652C67): <- L_00652C13, L_00652C50
//   L_00652CBB (0x00652CBB): <- L_00652CF2  [loop back: L_00652CF2]
//   L_00652CBD (0x00652CBD): <- L_00652C67, L_00652C93, L_00652CF2  [loop back: L_00652CF2]
//   L_00652D12 (0x00652D12): <- L_00652CBD, L_00652D01
//   L_00652D61 (0x00652D61): <- L_00652D8F  [loop back: L_00652D8F]
//   L_00652D63 (0x00652D63): <- L_00652D8F  [loop back: L_00652D8F]
//   L_00652E7D (0x00652E7D): <- L_00652E3B, L_00652E66
//   L_00652F50 (0x00652F50): <- L_0065302B  [loop back: L_0065302B]
//   L_00652F52 (0x00652F52): <- L_0065302B  [loop back: L_0065302B]
//   L_00652F6A (0x00652F6A): <- L_00652EC0, L_00652F0C
//   L_00653079 (0x00653079): <- L_00652F6A, L_00653041, L_0065305E
//   L_0065315A (0x0065315A): <- L_00653079, L_006530C8, L_00653145
//   L_006531D5 (0x006531D5): <- L_006531AD, L_006531BB
//   L_006531F7 (0x006531F7): <- L_00653229  [loop back: L_00653229]
//   L_006532DA (0x006532DA): <- L_00653262, L_00653288, L_006532C2
//   L_006532E0 (0x006532E0): <- L_006531F7, L_00653262, L_00653288
//   L_00653331 (0x00653331): <- L_006532E0, L_006532F9, L_00653316
//   L_0065342B (0x0065342B): <- L_006533E1, L_0065341C
//   L_006534FA (0x006534FA): <- L_006534C5, L_006534E5
//   L_0065355B (0x0065355B): <- L_00653510, L_00653548
//   L_00653583 (0x00653583): <- L_00651936, L_006519F7, L_00651A1B
//   L_0065367A (0x0065367A): <- L_0065362B, L_00653765  [loop back: L_00653765]
//   L_006537BB (0x006537BB): <- L_00653733, L_00653781
//   L_006537F3 (0x006537F3): <- L_006537BB, L_006537E6
//   L_00653854 (0x00653854): <- L_006537F3, L_00653847
//   L_006538A4 (0x006538A4): <- L_00653865, L_006538CF  [loop back: L_006538CF]
//   L_00653917 (0x00653917): <- L_006538D7, L_006538FE
//   L_00653985 (0x00653985): <- L_0065395B, L_00653978
//   L_006539A2 (0x006539A2): <- L_006539AC  [loop back: L_006539AC]
//   L_006539CB (0x006539CB): <- L_0065367A, L_006536BC, L_006539C5
//   L_006539E5 (0x006539E5): <- L_006539A2, L_006539AC
//   L_00653BC5 (0x00653BC5): <- L_00653AE4, L_00653BB4
//   L_00653BD5 (0x00653BD5): <- L_006516BD, L_006517A0, L_006517C2
//   L_006543B7 (0x006543B7): <- L_00654293, L_00654397
//   L_00654547 (0x00654547): <- L_006545DC  [loop back: L_006545DC]
//   L_00654549 (0x00654549): <- L_006545DC  [loop back: L_006545DC]
//   L_0065465B (0x0065465B): <- L_00654549, L_006545F2
//   L_006548D5 (0x006548D5): <- L_00654863, L_006548A1, L_006548AB
//   L_00654B4A (0x00654B4A): <- L_0065493B, L_0065497C, L_00654A41
//   L_00654D32 (0x00654D32): <- L_006548D5, L_00654C6B
//   L_00654E6D (0x00654E6D): <- L_00654E37, L_00654E5C
//   L_00654F01 (0x00654F01): <- L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//   L_00655042 (0x00655042): <- L_00654F01, L_00654FA8
//   L_00655272 (0x00655272): <- L_00655235, L_00655250, L_0065525E
//   L_00655274 (0x00655274): <- L_00655235, L_00655250, L_0065525E
//   L_0065527B (0x0065527B): <- L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
// ===== loops (head, back edges, span of the loop region) ===================
//   L_0064EE5A (0x0064EE5A): head line 33, back from L_0064EF45, span 33-117
//   L_0064EE6A (0x0064EE6A): head line 38, back from L_0064EF45,L_0064EF63, span 38-126
//   L_0064EE7A (0x0064EE7A): head line 44, back from L_0064EF63, span 44-126
//   L_0064EEE1 (0x0064EEE1): head line 83, back from L_0064EF81, span 83-135
//   L_0064F427 (0x0064F427): head line 771, back from L_0064F44D,L_0064F472, span 771-816
//   L_0064F5D1 (0x0064F5D1): head line 1027, back from L_0064F5E4,L_0064F609, span 1027-1074
//   L_0064F5DE (0x0064F5DE): head line 1042, back from L_0064F617, span 1042-1081
//   L_0064FFD1 (0x0064FFD1): head line 2661, back from L_00650027, span 2661-2714
//   L_0065049F (0x0065049F): head line 3213, back from L_006504F3, span 3213-3248
//   L_0065055A (0x0065055A): head line 3289, back from L_0065058C, span 3289-3321
//   L_00650879 (0x00650879): head line 3772, back from L_00650879, span 3772-3772
//   L_00650907 (0x00650907): head line 3844, back from L_0065093B, span 3844-3878
//   L_00650B50 (0x00650B50): head line 4128, back from L_00650B50, span 4128-4128
//   L_0065120E (0x0065120E): head line 4712, back from L_00651237, span 4712-4741
//   L_00651210 (0x00651210): head line 4718, back from L_00651237, span 4718-4741
//   L_0065144E (0x0065144E): head line 5000, back from L_006514A6, span 5000-5045
//   L_00651458 (0x00651458): head line 5002, back from L_006514A6, span 5002-5045
//   L_00652666 (0x00652666): head line 6599, back from L_00652697, span 6599-6628
//   L_00652668 (0x00652668): head line 6605, back from L_00652697, span 6605-6628
//   L_00652A33 (0x00652A33): head line 7225, back from L_00652AC2, span 7225-7299
//   L_00652CBB (0x00652CBB): head line 7617, back from L_00652CF2, span 7617-7651
//   L_00652CBD (0x00652CBD): head line 7623, back from L_00652CF2, span 7623-7651
//   L_00652D61 (0x00652D61): head line 7727, back from L_00652D8F, span 7727-7761
//   L_00652D63 (0x00652D63): head line 7732, back from L_00652D8F, span 7732-7761
//   L_00652F50 (0x00652F50): head line 7998, back from L_0065302B, span 7998-8074
//   L_00652F52 (0x00652F52): head line 8004, back from L_0065302B, span 8004-8074
//   L_006531F7 (0x006531F7): head line 8321, back from L_00653229, span 8321-8343
//   L_0065367A (0x0065367A): head line 8921, back from L_00653765, span 8921-9051
//   L_006538A4 (0x006538A4): head line 9293, back from L_006538CF, span 9293-9322
//   L_006539A2 (0x006539A2): head line 9471, back from L_006539AC, span 9471-9478
//   L_00654547 (0x00654547): head line 10340, back from L_006545DC, span 10340-10385
//   L_00654549 (0x00654549): head line 10345, back from L_006545DC, span 10345-10385
uint32_t SharedCarBodyEntry_0064EE00(clMakeCarBaseGiant *self, ...)
{
    (void)self;
// ---- entry region (0x0064EE00, lift 1-32)
//      goto exits: L_0064EE6A, L_0064EF45
//      reconstructed below at the structural level.
//      @this ebx fields: +0x38C
    (void)self->m_038C;
//      globals: 0xA57ABC 0xA90960 0xEAEE80 0xEAF9F8
    (void)g_A57ABC; (void)g_A90960; (void)g_EAEE80; (void)g_EAF9F8;
//      calls (guest VA order):
    sub_008C70A0(); // 0x008C70A0

// ---- region L_0064EE5A (0x0064EE5A, lift 33-37) LOOP HEAD (back edge from L_0064EF45)
//      preds: L_0064EF45
//      goto exits: L_0064EE7A, L_0064EF63
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0064EE6A (0x0064EE6A, lift 38-43) join LOOP HEAD (back edge from L_0064EF45,L_0064EF63)
//      preds: L_0064EF45, L_0064EF63
//      goto exits: L_0064EEE1, L_0064EF81
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0064EE7A (0x0064EE7A, lift 44-82) join LOOP HEAD (back edge from L_0064EF63)
//      preds: L_0064EE5A, L_0064EF63
//      goto exits: L_0064EED1, L_0064EED5, L_0064EEE1
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x814
    (void)self->m_00CC; (void)self->m_0814;
//      globals: 0xA17738 0xA187B0 0xA187B8
    (void)g_A17738; (void)g_A187B0; (void)g_A187B8;

// ---- region L_0064EEE1 (0x0064EEE1, lift 83-557) join LOOP HEAD (back edge from L_0064EF81)
//      preds: L_0064EE6A, L_0064EE7A, L_0064EF81
//      goto exits: L_0064EE5A, L_0064EE6A, L_0064EE7A, L_0064EEE1, L_0064EF89, L_0064EF8B, L_0064EFD6, L_0064EFEB, L_0064EFF4, L_0064F009, L_0064F012, L_0064F027, L_0064F0CE, L_0064F11D, L_0064F19E, L_0064F1A6, L_0064F1C0, L_0064F1D3, L_0064F1DB, L_0064F1F5 ...
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xEC +0xF0 +0x3A4 +0xC24 +0xC3C
    (void)self->m_00CC; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_03A4; (void)self->m_0C24; (void)self->m_0C3C;
//      globals: 0xA176A0 0xA17740 0xA177E0 0xA178D0 0xA18378 0xEAEDF0 0xEAEE80
    (void)g_A176A0; (void)g_A17740; (void)g_A177E0; (void)g_A178D0; (void)g_A18378; (void)g_EAEDF0; (void)g_EAEE80;
//      calls (guest VA order):
    copy_vec3_from_nested(); // 0x00430150
    sub_00649270(); // 0x00649270
    sub_00648BD0(); // 0x00648BD0
    sub_00873F00(); // 0x00873F00
    sub_0040FA40(); // 0x0040FA40 x2
    sub_00874130(); // 0x00874130
    sub_004315A0(); // 0x004315A0 x3
    IndexToEntry(); // 0x006495A0

// ---- region L_0064F2C6 (0x0064F2C6, lift 558-567) join
//      preds: L_0064F1F5, L_0064F20F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0064F2CC (0x0064F2CC, lift 568-739) join
//      preds: L_0064F1A6, L_0064F1DB, L_0064F25E, L_0064F290
//      goto exits: L_0064F2F6, L_0064F30D, L_0064F349, L_0064F351, L_0064F370, L_0064F383, L_0064F38B, L_0064F3AA, L_0064F3B9, L_0064F3C7, L_0064F44D, L_0064F4BB
//      reconstructed below at the structural level.
//      globals: 0xA177F0 0xA17B18 0xA17CD8
    (void)g_A177F0; (void)g_A17B18; (void)g_A17CD8;

// ---- region L_0064F3C7 (0x0064F3C7, lift 740-770) join
//      preds: L_0064F351, L_0064F38B
//      goto exits: L_0064F413
//      reconstructed below at the structural level.
//      @this ebx fields: +0xF8
    (void)self->m_00F8;
//      globals: 0xA17738 0xA17740 0xA177F0 0xA17CD8
    (void)g_A17738; (void)g_A17740; (void)g_A177F0; (void)g_A17CD8;
//      calls (guest VA order):
    sub_0066E890(); // 0x0066E890

// ---- region L_0064F427 (0x0064F427, lift 771-995) join LOOP HEAD (back edge from L_0064F44D,L_0064F472)
//      preds: L_0064F44D, L_0064F472
//      goto exits: L_0064F427, L_0064F472, L_0064F480, L_0064F4A4, L_0064F4F3, L_0064F4FB, L_0064F51A, L_0064F52D, L_0064F535, L_0064F554, L_0064F563, L_0064F571, L_0064F5E4, L_0064F642, L_0064F6B6
//      reconstructed below at the structural level.
//      globals: 0x992668 0xA176A0 0xA17CD8 0xA187A8
    (void)g_992668; (void)g_A176A0; (void)g_A17CD8; (void)g_A187A8;

// ---- region L_0064F571 (0x0064F571, lift 996-1026) join
//      preds: L_0064F4FB, L_0064F535
//      goto exits: L_0064F5BD
//      reconstructed below at the structural level.
//      @this ebx fields: +0xF8
    (void)self->m_00F8;
//      globals: 0xA17738 0xA17740 0xA177F0 0xA17CD8
    (void)g_A17738; (void)g_A17740; (void)g_A177F0; (void)g_A17CD8;
//      calls (guest VA order):
    sub_0066E8C0(); // 0x0066E8C0

// ---- region L_0064F5D1 (0x0064F5D1, lift 1027-1041) join LOOP HEAD (back edge from L_0064F5E4,L_0064F609)
//      preds: L_0064F5E4, L_0064F609
//      goto exits: L_0064F617
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0064F5DE (0x0064F5DE, lift 1042-1174) LOOP HEAD (back edge from L_0064F617)
//      preds: L_0064F617
//      goto exits: L_0064F5D1, L_0064F5DE, L_0064F609, L_0064F62C, L_0064F680, L_0064F6B6
//      reconstructed below at the structural level.
//      globals: 0xA176A0 0xA17750 0xA17CD8
    (void)g_A176A0; (void)g_A17750; (void)g_A17CD8;

// ---- region L_0064F6B6 (0x0064F6B6, first insn 0x0064F6B8, lift 1175-1405) join
//      preds: L_0064F427, L_0064F480, L_0064F4A4, L_0064F62C, L_0064F642, L_0064F680
//      goto exits: L_0064F6D3, L_0064F6E6, L_0064F6F0, L_0064F6F2, L_0064F715, L_0064F722, L_0064F724, L_0064F72A, L_0064F774, L_0064F77B, L_0064F78D, L_0064F7A1, L_0064F7A8, L_0064F7AA, L_0064F83C, L_0064F84D, L_0064F84F, L_0064FDAB, L_0064FE29, L_0065002B
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C +0xCC +0x464 +0x46D +0xAA8
    (void)self->m_009C; (void)self->m_00CC; (void)self->m_0464; (void)self->m_046D; (void)self->m_0AA8;
//      globals: 0x946780 0x99265C 0xA176D8 0xA17750 0xA17880 0xA178C0 0xA17F40
    (void)g_946780; (void)g_99265C; (void)g_A176D8; (void)g_A17750; (void)g_A17880; (void)g_A178C0; (void)g_A17F40;

// ---- region L_0064F84F (0x0064F84F, lift 1406-1542) join
//      preds: L_0064F7AA, L_0064F83C
//      goto exits: L_0064F882, L_0064F88A, L_0064F8A5, L_0064F8A9, L_0064F8C4, L_0064F8D9, L_0064F8DD, L_0064F8F4, L_0064F8FF, L_0064F90B
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      calls (guest VA order):
    IndexToEntry(); // 0x006495A0 x3

// ---- region L_0064F90B (0x0064F90B, lift 1543-1606) join
//      preds: L_0064F8A9, L_0064F8DD
//      goto exits: L_0064F954, L_0064F964, L_0064F979, L_0064F97F, L_0064F987, L_0064F98D
//      reconstructed below at the structural level.
//      globals: 0x98BCBC 0xA177D8 0xA177E0 0xA17D5C 0xA18258
    (void)g_98BCBC; (void)g_A177D8; (void)g_A177E0; (void)g_A17D5C; (void)g_A18258;

// ---- region L_0064F987 (0x0064F987, lift 1607-1938) join
//      preds: L_0064F90B, L_0064F954
//      goto exits: L_0064F9CE, L_0064F9DE, L_0064F9E5, L_0064F9F3, L_0064FA1F, L_0064FA4D, L_0064FA5C, L_0064FA86, L_0064FA95, L_0064FAB8, L_0064FAC7, L_0064FAF5, L_0064FB04, L_0064FB2F, L_0064FB3E, L_0064FB5E, L_0064FB7B, L_0064FB81, L_0064FB91, L_0064FBF5
//      reconstructed below at the structural level.
//      @this ebx fields: +0x810
    (void)self->m_0810;
//      globals: 0x996C30 0xA176F0 0xA17B18 0xA17F00 0xA187A0
    (void)g_996C30; (void)g_A176F0; (void)g_A17B18; (void)g_A17F00; (void)g_A187A0;

// ---- region L_0064FB91 (0x0064FB91, lift 1939-2115) join
//      preds: L_0064FA1F, L_0064FA5C, L_0064FA95, L_0064FAC7, L_0064FB04, L_0064FB3E
//      goto exits: L_0064FBCC, L_0064FBE1, L_0064FC1E, L_0064FC2A, L_0064FC49, L_0064FC6A, L_0064FC7B, L_0064FC94, L_0064FCA7, L_0064FCB3, L_0064FD32
//      reconstructed below at the structural level.
//      globals: 0x9F5F20 0xA17750 0xA17CD8 0xA17F00 0xA181E4 0xA18540
    (void)g_9F5F20; (void)g_A17750; (void)g_A17CD8; (void)g_A17F00; (void)g_A181E4; (void)g_A18540;

// ---- region L_0064FCB3 (0x0064FCB3, first insn 0x0064FCB5, lift 2116-2217) join
//      preds: L_0064FC49, L_0064FC7B
//      goto exits: L_0064FCD0, L_0064FCE1, L_0064FCE3, L_0064FCE5, L_0064FD10, L_0064FD1F, L_0064FD21
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0064FD21 (0x0064FD21, lift 2218-2229) join
//      preds: L_0064FCE5, L_0064FD10
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0064FD32 (0x0064FD32, lift 2230-2439) join
//      preds: L_0064FB91, L_0064FBE1
//      goto exits: L_0064FD61, L_0064FD63, L_0064FD8F, L_0064FDF2, L_0064FE14, L_0064FE48, L_0064FE5F, L_0064FE74, L_0064FE8B, L_0064FEA2, L_0064FEAA, L_00650039
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x992668
    (void)g_992668;

// ---- region L_0064FEAA (0x0064FEAA, lift 2440-2660) join
//      preds: L_0064FE48, L_0064FE74
//      goto exits: L_0064FEC5, L_0064FEE9, L_0064FF2B, L_0064FF54, L_0064FF65, L_0064FF80, L_0064FF8F, L_0064FF99, L_0064FF9B, L_0064FFB8, L_0064FFC5, L_0064FFCB, L_0064FFCD, L_00650027, L_00650039
//      reconstructed below at the structural level.
//      globals: 0xA177E0
    (void)g_A177E0;

// ---- region L_0064FFD1 (0x0064FFD1, lift 2661-2738) LOOP HEAD (back edge from L_00650027)
//      preds: L_00650027
//      goto exits: L_0064FFD1, L_0064FFE0, L_0065001A, L_00650035, L_00650039
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650039 (0x00650039, lift 2739-2920) join
//      preds: L_0064FD8F, L_0064FDAB, L_0064FDF2, L_0064FE14, L_0064FFB8, L_0065001A
//      goto exits: L_00650078, L_00650088, L_00650120, L_00650144, L_00650188, L_00650198, L_006501CA, L_00650228, L_00650239, L_00651057
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xEC +0xF0 +0x3A4 +0x848 +0x854 +0x858 +0x85C +0xBEC +0xBF4
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_03A4; (void)self->m_0848;
    (void)self->m_0854; (void)self->m_0858; (void)self->m_085C; (void)self->m_0BEC; (void)self->m_0BF4;
//      globals: 0xEAED9C
    (void)g_EAED9C;
//      calls (guest VA order):
    sub_0065E010(); // 0x0065E010
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_00658FA0(); // 0x00658FA0
    sub_0065D870(); // 0x0065D870
    sub_00648E60(); // 0x00648E60
    SyncFromGlobal(); // 0x00648B70
    sub_006417F0(); // 0x006417F0
    sub_00642920(); // 0x00642920
    CopyTargetVec3(); // 0x00874140
    sub_00649180(); // 0x00649180
    sub_0064A3D0(); // 0x0064A3D0
    sub_00620AD0(); // 0x00620AD0
    CipowThunk(); // 0x008F1C0C

// ---- region L_00650239 (0x00650239, first insn 0x0065023B, lift 2921-2972) join
//      preds: L_006501CA, L_00650228
//      goto exits: L_00650271, L_00650280
//      reconstructed below at the structural level.
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C

// ---- region L_00650280 (0x00650280, lift 2973-3031) join
//      preds: L_00650239, L_00650271
//      goto exits: L_006502FB, L_00650316, L_00650331
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x94677C 0x996C30 0xA17740
    (void)g_94677C; (void)g_996C30; (void)g_A17740;

// ---- region L_00650331 (0x00650331, lift 3032-3105) join
//      preds: L_006502FB, L_00650316
//      goto exits: L_0065034A, L_00650376, L_006503A8, L_006503AA, L_006503AC
//      reconstructed below at the structural level.
//      @this ebx fields: +0x814
    (void)self->m_0814;
//      globals: 0x992264 0xA176D8
    (void)g_992264; (void)g_A176D8;

// ---- region L_006503AC (0x006503AC, lift 3106-3151) join
//      preds: L_0065034A, L_00650376
//      goto exits: L_006503D4, L_006503DE, L_006503FC, L_00650406, L_00650408
//      reconstructed below at the structural level.
//      @this ebx fields: +0x810
    (void)self->m_0810;
//      globals: 0xA17738
    (void)g_A17738;

// ---- region L_00650408 (0x00650408, lift 3152-3212) join
//      preds: L_006503DE, L_006503FC
//      goto exits: L_00650437, L_0065043A, L_0065048E, L_0065049D, L_006504F3
//      reconstructed below at the structural level.
//      indirect call site(s): 00650424, 0065043A
//      @this ebx fields: +0x484 +0xAEC
    (void)self->m_0484; (void)self->m_0AEC;
//      globals: 0xA17748 0xA178C0 0xA179B0
    (void)g_A17748; (void)g_A178C0; (void)g_A179B0;
//      calls (guest VA order):
    __ftol2(); // 0x008F1A20

// ---- region L_0065049F (0x0065049F, lift 3213-3288) LOOP HEAD (back edge from L_006504F3)
//      preds: L_006504F3
//      goto exits: L_0065049F, L_006504D5, L_006504FC, L_006504FF, L_00650556, L_00650588, L_0065058C
//      reconstructed below at the structural level.
//      indirect call site(s): 006504BB, 006504E8
//      @this ebx fields: +0xAEC +0xAED +0xC44
    (void)self->m_0AEC; (void)self->m_0AED; (void)self->m_0C44;
//      globals: 0xA178C0 0xA179B0
    (void)g_A178C0; (void)g_A179B0;
//      calls (guest VA order):
    CarIdToIndex(); // 0x00672B00
    GetCarTableEntry(); // 0x00625970
    __ftol2(); // 0x008F1A20

// ---- region L_0065055A (0x0065055A, lift 3289-3500) LOOP HEAD (back edge from L_0065058C)
//      preds: L_0065058C
//      goto exits: L_0065055A, L_00650595, L_00650598, L_006505DB, L_00650623, L_00650626, L_00650667, L_00650669, L_0065066D, L_00650687, L_0065068C, L_006506AA, L_006506B5, L_006506D6, L_006506E5
//      reconstructed below at the structural level.
//      indirect call site(s): 00650572, 0065057D, 0065060D, 00650618
//      @this ebx fields: +0xCC +0x848 +0x85C +0xAED
    (void)self->m_00CC; (void)self->m_0848; (void)self->m_085C; (void)self->m_0AED;
//      globals: 0xA17880 0xA178C0 0xA17990 0xA179B0
    (void)g_A17880; (void)g_A178C0; (void)g_A17990; (void)g_A179B0;
//      calls (guest VA order):
    __ftol2(); // 0x008F1A20 x2
    helper_clItemObsess_0064B720(); // 0x0064B720 x2

// ---- region L_006506E5 (0x006506E5, lift 3501-3590) join
//      preds: L_006506B5, L_006506D6
//      goto exits: L_00650715, L_00650726, L_00650728, L_0065074B, L_00650758, L_006507EC
//      reconstructed below at the structural level.
//      globals: 0xA176D8 0xA17D60 0xA17F58
    (void)g_A176D8; (void)g_A17D60; (void)g_A17F58;

// ---- region L_00650758 (0x00650758, lift 3591-3638) join
//      preds: L_00650728, L_0065074B
//      goto exits: L_00650786, L_00650795
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650795 (0x00650795, lift 3639-3681) join
//      preds: L_00650758, L_00650786
//      goto exits: L_006507B6, L_006507CF, L_006507D1
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006507D1 (0x006507D1, lift 3682-3755) join
//      preds: L_00650795, L_006507B6
//      goto exits: L_00650808, L_0065084B, L_00650858
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA17738 0xA177E0
    (void)g_A17738; (void)g_A177E0;

// ---- region L_00650858 (0x00650858, lift 3756-3771) join
//      preds: L_00650808, L_0065084B
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBF4
    (void)self->m_0BF4;
//      globals: 0x996C70
    (void)g_996C70;

// ---- region L_00650879 (0x00650879, lift 3772-3843) LOOP HEAD (back edge from L_00650879)
//      preds: L_00650879
//      goto exits: L_00650879, L_0065088A, L_006508A5, L_006508D3, L_006508FF, L_0065091C, L_00650947
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C
    (void)self->m_048C;
//      globals: 0x996C74 0x996CDC 0xA17C30 0xA187B0 0xEAEF50
    (void)g_996C74; (void)g_996CDC; (void)g_A17C30; (void)g_A187B0; (void)g_EAEF50;

// ---- region L_00650907 (0x00650907, lift 3844-3890) LOOP HEAD (back edge from L_0065093B)
//      preds: L_0065093B
//      goto exits: L_00650907, L_0065093B, L_00650945, L_00650947
//      reconstructed below at the structural level.
//      globals: 0x99265C 0xA17F40
    (void)g_99265C; (void)g_A17F40;

// ---- region L_00650947 (0x00650947, lift 3891-4013) join
//      preds: L_006508D3, L_00650907, L_0065091C
//      goto exits: L_00650986, L_00650988, L_006509A6, L_006509A8, L_006509AA, L_006509AC, L_006509D9, L_006509F0, L_006509F2
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x996C30 0xA17740
    (void)g_94677C; (void)g_996C30; (void)g_A17740;

// ---- region L_006509F2 (0x006509F2, lift 4014-4127) join
//      preds: L_006509AC, L_006509D9
//      goto exits: L_00650A18, L_00650A29, L_00650A2B, L_00650AB1, L_00650AB3, L_00650AE1, L_00650B02, L_00650B67, L_00651002
//      reconstructed below at the structural level.
//      indirect call site(s): 00650AD9
//      @this ebx fields: +0xCC +0xEC +0xF0 +0x810 +0x848
    (void)self->m_00CC; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0810; (void)self->m_0848;
//      globals: 0x64ED00 0xEAEDF4 0xEAEF40
    (void)g_64ED00; (void)g_EAEDF4; (void)g_EAEF40;
//      calls (guest VA order):
    sub_0087CB40(); // 0x0087CB40

// ---- region L_00650B50 (0x00650B50, lift 4128-4271) LOOP HEAD (back edge from L_00650B50)
//      preds: L_00650B50
//      goto exits: L_00650B50, L_00650D40, L_00650D51, L_00650D53, L_00650EB0
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x46D
    (void)self->m_00CC; (void)self->m_046D;
//      globals: 0xA177D8 0xA17868
    (void)g_A177D8; (void)g_A17868;
//      calls (guest VA order):
    sub_0087CB40(); // 0x0087CB40

// ---- region L_00650D53 (0x00650D53, lift 4272-4449) join
//      preds: L_00650B67, L_00650D40
//      goto exits: L_00650EB2, L_00650EDB, L_00650EDD, L_00650EE9, L_00650EEC, L_00650F11, L_00650F26, L_00650F28, L_00650F3F, L_00650F58
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0x390 +0x810 +0x910 +0x914 +0x918 +0x950 +0x954 +0x958
    (void)self->m_00D0; (void)self->m_0390; (void)self->m_0810; (void)self->m_0910; (void)self->m_0914; (void)self->m_0918;
    (void)self->m_0950; (void)self->m_0954; (void)self->m_0958;
//      globals: 0xEAEDA0
    (void)g_EAEDA0;
//      calls (guest VA order):
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    StoreSubValue(); // 0x00676BF0

// ---- region L_00650F58 (0x00650F58, lift 4450-4485) join
//      preds: L_00650F28, L_00650F3F
//      goto exits: L_00650F8C, L_00650F9F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650F9F (0x00650F9F, lift 4486-4525) join
//      preds: L_00650F58, L_00650F8C
//      goto exits: L_00650FD1, L_00650FEA, L_00650FEC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650FEC (0x00650FEC, lift 4526-4694) join
//      preds: L_00650F9F, L_00650FD1
//      goto exits: L_00651022, L_0065104A, L_00651088, L_00651099, L_006510B6, L_006511BB, L_006511E4, L_006511F7, L_006517D9, L_00653BE7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xAAC +0xBF0
    (void)self->m_00CC; (void)self->m_0AAC; (void)self->m_0BF0;
//      globals: 0xA5C384 0xEAED9C 0xEAFF00 0xEAFF44
    (void)g_A5C384; (void)g_EAED9C; (void)g_EAFF00; (void)g_EAFF44;
//      calls (guest VA order):
    ResetTransformFloats(); // 0x00881BB0
    ForwardFloatToSlot1(); // 0x0065DF70
    sub_00633E70(); // 0x00633E70
    sub_0065B120(); // 0x0065B120
    clCarActDamageInSky__update(); // 0x00648AB0 x2
    clMakeCarBase__test_lock_bits(); // 0x00655410
    AbsFloat(); // 0x0041F220
    CipowThunk(); // 0x008F1C0C

// ---- region L_006511F7 (0x006511F7, lift 4695-4711) join
//      preds: L_006511BB, L_006511E4
//      goto exits: L_00651237
//      reconstructed below at the structural level.
//      globals: 0xA177F0
    (void)g_A177F0;

// ---- region L_0065120E (0x0065120E, lift 4712-4717) LOOP HEAD (back edge from L_00651237)
//      preds: L_00651237
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651210 (0x00651210, lift 4718-4772) LOOP HEAD (back edge from L_00651237)
//      preds: L_00651237
//      goto exits: L_0065120E, L_00651210, L_00651246, L_0065125B, L_00651265
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651265 (0x00651265, lift 4773-4852) join
//      preds: L_00651210, L_00651246
//      goto exits: L_00651300, L_00651315, L_00651317
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0x992668
    (void)g_992668;
//      calls (guest VA order):
    sub_0040FA40(); // 0x0040FA40 x2

// ---- region L_00651317 (0x00651317, lift 4853-4963) join
//      preds: L_00651265, L_00651300
//      goto exits: L_00651348, L_00651357, L_006513AC, L_006513DC, L_006513F9, L_006513FD
//      reconstructed below at the structural level.
//      indirect call site(s): 00651385, 006513A2
//      globals: 0x9434CC 0x943658 0x9BE4A0 0xA102E0 0xA10334 0xA17D20 0xA18208
    (void)g_9434CC; (void)g_943658; (void)g_9BE4A0; (void)g_A102E0; (void)g_A10334; (void)g_A17D20; (void)g_A18208;
//      calls (guest VA order):
    sub_00412300(); // 0x00412300
    sub_008F1BD6(); // 0x008F1BD6 x2

// ---- region L_006513F9 (0x006513F9, lift 4964-4971) join
//      preds: L_006513AC, L_006513DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006513FD (0x006513FD, lift 4972-4999) join
//      preds: L_006513AC, L_006513DC
//      goto exits: L_00651458, L_006514A6
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;
//      globals: 0xA17C60 0xA17F10
    (void)g_A17C60; (void)g_A17F10;
//      calls (guest VA order):
    sub_008F1C06(); // 0x008F1C06

// ---- region L_0065144E (0x0065144E, lift 5000-5001) LOOP HEAD (back edge from L_006514A6)
//      preds: L_006514A6
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;

// ---- region L_00651458 (0x00651458, lift 5002-5148) join LOOP HEAD (back edge from L_006514A6)
//      preds: L_006513FD, L_006514A6
//      goto exits: L_0065144E, L_00651458, L_00651491, L_006514C5, L_006514F1, L_006514F4, L_006514FE, L_00651514, L_00651526, L_00651542, L_00651559, L_00651561, L_0065156F
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;
//      globals: 0x9915B4 0xA17A50 0xA18480
    (void)g_9915B4; (void)g_A17A50; (void)g_A18480;

// ---- region L_00651559 (0x00651559, lift 5149-5154) join
//      preds: L_00651526, L_00651542
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651561 (0x00651561, lift 5155-5164) join
//      preds: L_006514C5, L_006514F4
//      reconstructed below at the structural level.
//      globals: 0xA17740
    (void)g_A17740;

// ---- region L_0065156F (0x0065156F, lift 5165-6199) join
//      preds: L_00651491, L_00651514
//      goto exits: L_00651662, L_00651664, L_006516BB, L_006516BD, L_006517A0, L_006517C2, L_00651862, L_006518CF, L_00651902, L_00651906, L_0065191C, L_0065192C, L_00651932, L_00651936, L_006519F7, L_00651A1B, L_00651A32, L_006521AD, L_006521B3, L_006521F4 ...
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x3E0 +0x5E8 +0x5EC +0x5F0 +0x608 +0x60C +0x610
    (void)self->m_00CC; (void)self->m_03E0; (void)self->m_05E8; (void)self->m_05EC; (void)self->m_05F0; (void)self->m_0608;
    (void)self->m_060C; (void)self->m_0610;
//      globals: 0x94677C 0x946784 0x94679C 0x948D5C 0x98BCBC 0x98BCD8 0x98BEE8 0x98C624 0x990F70 0x992374 0x99265C 0x9BE4A0 0xA176A0 0xA176E0 0xA17740 0xA17748 0xA17788 0xA177D8 0xA177F0 0xA178D0 0xA17C60 0xA17CD8 0xA17E10 0xA17EA8 0xA17F40 0xA18708 0xA18790 0xA18798 0xA8CFE4 0xEAED9C 0xEB8FA4 0xEB8FA8
    (void)g_94677C; (void)g_946784; (void)g_94679C; (void)g_948D5C; (void)g_98BCBC; (void)g_98BCD8; (void)g_98BEE8; (void)g_98C624; (void)g_990F70; (void)g_992374; (void)g_99265C; (void)g_9BE4A0; (void)g_A176A0; (void)g_A176E0; (void)g_A17740; (void)g_A17748; (void)g_A17788; (void)g_A177D8; (void)g_A177F0; (void)g_A178D0; (void)g_A17C60; (void)g_A17CD8; (void)g_A17E10; (void)g_A17EA8; (void)g_A17F40; (void)g_A18708; (void)g_A18790; (void)g_A18798; (void)g_A8CFE4; (void)g_EAED9C; (void)g_EB8FA4; (void)g_EB8FA8;
//      calls (guest VA order):
    sub_00833030(); // 0x00833030 x2
    CipowThunk(); // 0x008F1C0C x6
    sub_0040FA40(); // 0x0040FA40 x2
    sub_00874130(); // 0x00874130
    sub_00838840(); // 0x00838840 x2
    CarScaleRatio(); // 0x00873EC0

// ---- region L_00652342 (0x00652342, lift 6200-6312) join
//      preds: L_00652235, L_00652297, L_006522A9
//      goto exits: L_0065239B, L_006523C0, L_006523DB, L_006523F2, L_0065241D
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA177F0 0xA17AD8
    (void)g_A177F0; (void)g_A17AD8;
//      calls (guest VA order):
    CarScaleRatio(); // 0x00873EC0

// ---- region L_0065241D (0x0065241D, lift 6313-6363) join
//      preds: L_0065239B, L_006523DB
//      goto exits: L_0065244A, L_0065245F, L_00652465
//      reconstructed below at the structural level.
//      globals: 0x98BCD8
    (void)g_98BCD8;

// ---- region L_00652465 (0x00652465, lift 6364-6457) join
//      preds: L_0065241D, L_0065244A
//      goto exits: L_00652488, L_00652517, L_0065253E, L_00652554, L_00652556
//      reconstructed below at the structural level.
//      @this ebx fields: +0x46D
    (void)self->m_046D;
//      globals: 0x948D5C 0x992374 0xA17840 0xA17F30
    (void)g_948D5C; (void)g_992374; (void)g_A17840; (void)g_A17F30;

// ---- region L_00652556 (0x00652556, lift 6458-6555) join
//      preds: L_00652488, L_00652517, L_0065253E
//      goto exits: L_00652573, L_0065257F, L_006525A6, L_006525B1, L_00652601, L_00652618, L_0065261A
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0xEAEE80
    (void)g_EAEE80;
//      calls (guest VA order):
    EntryForValue(); // 0x00431240 x2

// ---- region L_0065261A (0x0065261A, lift 6556-6598) join
//      preds: L_006525B1, L_00652601
//      goto exits: L_00652637, L_00652697
//      reconstructed below at the structural level.
//      globals: 0xA17988 0xA17C68
    (void)g_A17988; (void)g_A17C68;

// ---- region L_00652666 (0x00652666, lift 6599-6604) LOOP HEAD (back edge from L_00652697)
//      preds: L_00652697
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652668 (0x00652668, lift 6605-6835) LOOP HEAD (back edge from L_00652697)
//      preds: L_00652697
//      goto exits: L_00652666, L_00652668, L_006526A6, L_006526A8, L_00652709, L_0065271C, L_0065271E, L_00652724, L_0065275B, L_00652763, L_00652771, L_006527CB, L_006527CD, L_006527DD, L_0065280E, L_00652824, L_00652826
//      reconstructed below at the structural level.
//      @this ebx fields: +0x810
    (void)self->m_0810;
//      globals: 0x94677C 0x98BCD8 0x99265C 0xA17740 0xA18788
    (void)g_94677C; (void)g_98BCD8; (void)g_99265C; (void)g_A17740; (void)g_A18788;

// ---- region L_00652826 (0x00652826, lift 6836-7050) join
//      preds: L_006527DD, L_0065280E
//      goto exits: L_00652839, L_00652845, L_0065289A, L_0065289C, L_006528A0, L_006528E3, L_006528F4, L_00652907, L_00652913, L_0065294B, L_00652958, L_0065295A, L_0065299B, L_006529A5, L_006529B3
//      reconstructed below at the structural level.
//      @this ebx fields: +0x464
    (void)self->m_0464;
//      globals: 0x98BCBC 0x99265C 0xA176A0 0xA177F0
    (void)g_98BCBC; (void)g_99265C; (void)g_A176A0; (void)g_A177F0;

// ---- region L_0065295A (0x0065295A, lift 7051-7142) join
//      preds: L_00652913, L_0065294B
//      goto exits: L_0065297E, L_0065298F, L_006529AB, L_006529AF, L_006529B1, L_006529B3
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006529B1 (0x006529B1, first insn 0x0064EE00, lift 7143-7148) join
//      preds: L_0065295A, L_0065298F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006529B3 (0x006529B3, lift 7149-7224) join
//      preds: L_006528A0, L_006528F4, L_0065299B
//      goto exits: L_006529E0, L_006529FF, L_00652A16, L_00652A33, L_00652AAD, L_00652F0C
//      reconstructed below at the structural level.
//      globals: 0xA177E0
    (void)g_A177E0;

// ---- region L_00652A33 (0x00652A33, lift 7225-7452) join LOOP HEAD (back edge from L_00652AC2)
//      preds: L_006529E0, L_00652AC2
//      goto exits: L_00652A33, L_00652A72, L_00652AC2, L_00652AD1, L_00652AE4, L_00652B21, L_00652B34, L_00652B5F, L_00652B74, L_00652BAD, L_00652BAF, L_00652BCB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x464
    (void)self->m_0464;
//      globals: 0xA177F0 0xA17CE8
    (void)g_A177F0; (void)g_A17CE8;
//      calls (guest VA order):
    sub_008F1C06(); // 0x008F1C06 x3

// ---- region L_00652BCB (0x00652BCB, lift 7453-7506) join
//      preds: L_00652A72, L_00652AE4, L_00652B34
//      goto exits: L_00652C02, L_00652C11, L_00652C13
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652C13 (0x00652C13, lift 7507-7556) join
//      preds: L_00652BCB, L_00652C02
//      goto exits: L_00652C50, L_00652C65, L_00652C67
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA17880 0xA17898
    (void)g_A17880; (void)g_A17898;

// ---- region L_00652C67 (0x00652C67, lift 7557-7616) join
//      preds: L_00652C13, L_00652C50
//      goto exits: L_00652C93, L_00652CA4, L_00652CBD, L_00652CF2
//      reconstructed below at the structural level.
//      globals: 0xA177D8 0xA17868
    (void)g_A177D8; (void)g_A17868;

// ---- region L_00652CBB (0x00652CBB, lift 7617-7622) LOOP HEAD (back edge from L_00652CF2)
//      preds: L_00652CF2
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652CBD (0x00652CBD, lift 7623-7688) join LOOP HEAD (back edge from L_00652CF2)
//      preds: L_00652C67, L_00652C93, L_00652CF2
//      goto exits: L_00652CBB, L_00652CBD, L_00652D01, L_00652D10, L_00652D12
//      reconstructed below at the structural level.
//      globals: 0xA17A50 0xA17F10 0xA18230
    (void)g_A17A50; (void)g_A17F10; (void)g_A18230;

// ---- region L_00652D12 (0x00652D12, lift 7689-7726) join
//      preds: L_00652CBD, L_00652D01
//      goto exits: L_00652D8F
//      reconstructed below at the structural level.
//      globals: 0xA176E0 0xA17E48
    (void)g_A176E0; (void)g_A17E48;
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C

// ---- region L_00652D61 (0x00652D61, lift 7727-7731) LOOP HEAD (back edge from L_00652D8F)
//      preds: L_00652D8F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652D63 (0x00652D63, lift 7732-7907) LOOP HEAD (back edge from L_00652D8F)
//      preds: L_00652D8F
//      goto exits: L_00652D61, L_00652D63, L_00652D9E, L_00652DA0, L_00652E12, L_00652E14, L_00652E37, L_00652E3B, L_00652E66, L_00652E7B, L_00652E7D
//      reconstructed below at the structural level.
//      globals: 0x98BE38 0xA176E0 0xA17A50 0xA17CD8 0xA18230
    (void)g_98BE38; (void)g_A176E0; (void)g_A17A50; (void)g_A17CD8; (void)g_A18230;
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C x2

// ---- region L_00652E7D (0x00652E7D, lift 7908-7997) join
//      preds: L_00652E3B, L_00652E66
//      goto exits: L_00652EC0, L_00652F6A, L_0065302B
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x464
    (void)self->m_00CC; (void)self->m_0464;
//      globals: 0xA176A0 0xA176E0 0xA177D8
    (void)g_A176A0; (void)g_A176E0; (void)g_A177D8;
//      calls (guest VA order):
    sub_0040F960(); // 0x0040F960
    sub_0040F9C0(); // 0x0040F9C0
    CipowThunk(); // 0x008F1C0C

// ---- region L_00652F50 (0x00652F50, lift 7998-8003) LOOP HEAD (back edge from L_0065302B)
//      preds: L_0065302B
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652F52 (0x00652F52, lift 8004-8013) LOOP HEAD (back edge from L_0065302B)
//      preds: L_0065302B
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652F6A (0x00652F6A, lift 8014-8106) join
//      preds: L_00652EC0, L_00652F0C
//      goto exits: L_00652F50, L_00652F52, L_00653041, L_0065305E, L_00653079, L_006533D5
//      reconstructed below at the structural level.
//      globals: 0xEAED9C 0xEB8FA8
    (void)g_EAED9C; (void)g_EB8FA8;
//      calls (guest VA order):
    IsStateGateOpen(); // 0x0064B6E0

// ---- region L_00653079 (0x00653079, lift 8107-8242) join
//      preds: L_00652F6A, L_00653041, L_0065305E
//      goto exits: L_006530C8, L_006530FC, L_0065310F, L_0065312A, L_0065313B, L_00653145, L_00653158, L_0065315A
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C
    (void)self->m_009C;
//      globals: 0xA176D8 0xA177F0
    (void)g_A176D8; (void)g_A177F0;

// ---- region L_0065315A (0x0065315A, lift 8243-8300) join
//      preds: L_00653079, L_006530C8, L_00653145
//      goto exits: L_00653175, L_006531AD, L_006531BB, L_006531C9, L_006531D5, L_006531E1, L_006531E3, L_00653225, L_00653229
//      reconstructed below at the structural level.
//      indirect call site(s): 00653195
//      @this ebx fields: +0xCC
    (void)self->m_00CC;

// ---- region L_006531D5 (0x006531D5, lift 8301-8320) join
//      preds: L_006531AD, L_006531BB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0
    (void)g_A176D0;

// ---- region L_006531F7 (0x006531F7, lift 8321-8401) LOOP HEAD (back edge from L_00653229)
//      preds: L_00653229
//      goto exits: L_006531F7, L_00653262, L_00653288, L_006532B8, L_006532C2, L_006532CB, L_006532DA, L_006532E0
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0 0xA17738 0xA177E0
    (void)g_A176D0; (void)g_A17738; (void)g_A177E0;

// ---- region L_006532DA (0x006532DA, lift 8402-8403) join
//      preds: L_00653262, L_00653288, L_006532C2
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;

// ---- region L_006532E0 (0x006532E0, lift 8404-8428) join
//      preds: L_006531F7, L_00653262, L_00653288
//      goto exits: L_006532F9, L_00653316, L_00653331
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00653331 (0x00653331, lift 8429-8564) join
//      preds: L_006532E0, L_006532F9, L_00653316
//      goto exits: L_00653361, L_0065337C, L_00653389, L_0065338A, L_00653398, L_006533DD, L_006533E1, L_0065341C, L_00653429, L_0065342B, L_00653510
//      reconstructed below at the structural level.
//      @this ebx fields: +0x348 +0x41C +0x810
    (void)self->m_0348; (void)self->m_041C; (void)self->m_0810;
//      globals: 0xA17738
    (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420 x2

// ---- region L_0065342B (0x0065342B, lift 8565-8704) join
//      preds: L_006533E1, L_0065341C
//      goto exits: L_0065345C, L_00653460, L_00653487, L_0065349C, L_006534A0, L_006534BD, L_006534C3, L_006534C5, L_006534E5, L_006534F8, L_006534FA
//      reconstructed below at the structural level.
//      globals: 0xA17740 0xA177D8 0xA177F0 0xA180C0
    (void)g_A17740; (void)g_A177D8; (void)g_A177F0; (void)g_A180C0;

// ---- region L_006534FA (0x006534FA, lift 8705-8763) join
//      preds: L_006534C5, L_006534E5
//      goto exits: L_00653548, L_00653559, L_0065355B, L_00653571
//      reconstructed below at the structural level.
//      globals: 0xA177F0
    (void)g_A177F0;

// ---- region L_0065355B (0x0065355B, lift 8764-8781) join
//      preds: L_00653510, L_00653548
//      reconstructed below at the structural level.
//      globals: 0xA17740
    (void)g_A17740;

// ---- region L_00653583 (0x00653583, lift 8782-8920) join
//      preds: L_00651936, L_006519F7, L_00651A1B
//      goto exits: L_006535AC, L_006535D4, L_0065360D, L_0065362B, L_0065364C, L_0065365B, L_0065367A, L_00653758
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x420
    (void)self->m_00CC; (void)self->m_0420;
//      globals: 0xA176D0 0xA17740 0xA17750 0xA17AD8 0xA17CE8 0xA17E00 0xA18780
    (void)g_A176D0; (void)g_A17740; (void)g_A17750; (void)g_A17AD8; (void)g_A17CE8; (void)g_A17E00; (void)g_A18780;

// ---- region L_0065367A (0x0065367A, lift 8921-9130) join LOOP HEAD (back edge from L_00653765)
//      preds: L_0065362B, L_00653765
//      goto exits: L_0065367A, L_006536BC, L_006536FE, L_00653733, L_00653765, L_00653770, L_00653781, L_0065379E, L_006537AD, L_006537BB, L_006539C5, L_006539C9, L_006539CB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C
    (void)self->m_048C;
//      globals: 0xA18778
    (void)g_A18778;

// ---- region L_006537BB (0x006537BB, lift 9131-9168) join
//      preds: L_00653733, L_00653781
//      goto exits: L_006537E6, L_006537F3
//      reconstructed below at the structural level.
//      globals: 0xA177E0 0xA17F10
    (void)g_A177E0; (void)g_A17F10;

// ---- region L_006537F3 (0x006537F3, lift 9169-9222) join
//      preds: L_006537BB, L_006537E6
//      goto exits: L_00653847, L_00653854, L_006538D5
//      reconstructed below at the structural level.
//      globals: 0xA17AD8
    (void)g_A17AD8;

// ---- region L_00653854 (0x00653854, first insn 0x00653856, lift 9223-9292) join
//      preds: L_006537F3, L_00653847
//      goto exits: L_00653865, L_0065387E, L_0065388D, L_006538A4, L_006538BC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006538A4 (0x006538A4, first insn 0x006538A6, lift 9293-9381) join LOOP HEAD (back edge from L_006538CF)
//      preds: L_00653865, L_006538CF
//      goto exits: L_006538A4, L_006538CF, L_006538D7, L_006538FE, L_00653915, L_00653917
//      reconstructed below at the structural level.
//      globals: 0xA17CD8 0xA18708
    (void)g_A17CD8; (void)g_A18708;

// ---- region L_00653917 (0x00653917, lift 9382-9448) join
//      preds: L_006538D7, L_006538FE
//      goto exits: L_00653953, L_0065395B, L_00653978, L_00653985
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0xA177E0
    (void)g_A177E0;
//      calls (guest VA order):
    IndexToEntry(); // 0x006495A0 x3

// ---- region L_00653985 (0x00653985, lift 9449-9470) join
//      preds: L_0065395B, L_00653978
//      goto exits: L_006539AC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539A2 (0x006539A2, lift 9471-9510) LOOP HEAD (back edge from L_006539AC)
//      preds: L_006539AC
//      goto exits: L_006539A2, L_006539CB, L_006539E5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539CB (0x006539CB, lift 9511-9525) join
//      preds: L_0065367A, L_006536BC, L_006539C5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539E5 (0x006539E5, lift 9526-9739) join
//      preds: L_006539A2, L_006539AC
//      goto exits: L_00653A89, L_00653A8B, L_00653AE2, L_00653AE4, L_00653BB4, L_00653BC3, L_00653BC5
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x992374 0xA176E0 0xA17740 0xA17748 0xA177D8 0xA178D0 0xA17E10 0xA17EA8 0xA18790
    (void)g_94677C; (void)g_992374; (void)g_A176E0; (void)g_A17740; (void)g_A17748; (void)g_A177D8; (void)g_A178D0; (void)g_A17E10; (void)g_A17EA8; (void)g_A18790;
//      calls (guest VA order):
    sub_00655480(); // 0x00655480
    sub_00833030(); // 0x00833030 x2
    CipowThunk(); // 0x008F1C0C x3

// ---- region L_00653BC5 (0x00653BC5, lift 9740-9748) join
//      preds: L_00653AE4, L_00653BB4
//      reconstructed below at the structural level.
//      globals: 0xA17CD8 0xA18708
    (void)g_A17CD8; (void)g_A18708;

// ---- region L_00653BD5 (0x00653BD5, lift 9749-10213) join
//      preds: L_006516BD, L_006517A0, L_006517C2
//      goto exits: L_00653DED, L_00653EF1, L_00653EF3, L_00653F28, L_00653F2A, L_00653FA8, L_0065400E, L_00654010, L_00654045, L_00654047, L_006540C0, L_0065423C, L_00654243, L_00654258, L_00654285, L_00654293, L_00654395, L_00654397, L_006543B3, L_006543B7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xF8 +0x558 +0x810 +0x844 +0x89C +0xBE8 +0xC3C
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00F8; (void)self->m_0558; (void)self->m_0810; (void)self->m_0844;
    (void)self->m_089C; (void)self->m_0BE8; (void)self->m_0C3C;
//      globals: 0x625D90 0x98BCBC 0xA176A0 0xA17CE8 0xA90960
    (void)g_625D90; (void)g_98BCBC; (void)g_A176A0; (void)g_A17CE8; (void)g_A90960;
//      calls (guest VA order):
    sub_00837FE0(); // 0x00837FE0
    sub_005E3EB0(); // 0x005E3EB0 x4
    sub_00838050(); // 0x00838050
    sub_008380C0(); // 0x008380C0 x2
    sub_0040F9C0(); // 0x0040F9C0 x2
    sub_0040F960(); // 0x0040F960 x2
    DestroySequenceVector(); // 0x008C69E3
    sub_0061EE60(); // 0x0061EE60
    sub_00837CA0(); // 0x00837CA0
    sub_004188E0(); // 0x004188E0 x12
    sub_006499A0(); // 0x006499A0
    sub_0065FC90(); // 0x0065FC90

// ---- region L_006543B7 (0x006543B7, lift 10214-10339) join
//      preds: L_00654293, L_00654397
//      goto exits: L_006544E4, L_0065451E, L_006545DC, L_006545F2
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBEC
    (void)self->m_0BEC;
//      globals: 0xA177F0 0xA17840 0xA17A98
    (void)g_A177F0; (void)g_A17840; (void)g_A17A98;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0
    sub_008F1BFA(); // 0x008F1BFA x2

// ---- region L_00654547 (0x00654547, lift 10340-10344) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00654549 (0x00654549, lift 10345-10428) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      goto exits: L_00654547, L_00654549, L_0065465B
//      reconstructed below at the structural level.
//      @this ebx fields: +0x628 +0x62C +0x630 +0x634 +0x638 +0x63C
    (void)self->m_0628; (void)self->m_062C; (void)self->m_0630; (void)self->m_0634; (void)self->m_0638; (void)self->m_063C;
//      globals: 0xA176A0 0xA179A8
    (void)g_A176A0; (void)g_A179A8;
//      calls (guest VA order):
    Vec3Subtract(); // 0x00410140
    sub_0040F960(); // 0x0040F960

// ---- region L_0065465B (0x0065465B, lift 10429-10606) join
//      preds: L_00654549, L_006545F2
//      goto exits: L_00654738, L_00654763, L_0065477C, L_0065478D, L_006547A2, L_006547C0, L_006547CF, L_006547EE, L_00654861, L_00654863, L_0065488A, L_006548A1, L_006548AB, L_006548D5, L_006550C5
//      reconstructed below at the structural level.
//      indirect call site(s): 006547DD, 006547EC, 006547F5
//      @this ebx fields: +0x9C +0xEC +0xF0 +0x348 +0x844 +0xBF4
    (void)self->m_009C; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0348; (void)self->m_0844; (void)self->m_0BF4;
//      globals: 0xA17738 0xA17A68 0xA17DA4
    (void)g_A17738; (void)g_A17A68; (void)g_A17DA4;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0 x4
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_0076A420(); // 0x0076A420
    sub_0065E110(); // 0x0065E110

// ---- region L_006548D5 (0x006548D5, lift 10607-10761) join
//      preds: L_00654863, L_006548A1, L_006548AB
//      goto exits: L_0065493B, L_0065497C, L_00654A41, L_00654A9A, L_00654B4A, L_00654D32, L_00654EB8
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C +0xCC +0xFC +0x38C +0x48C +0x810
    (void)self->m_009C; (void)self->m_00CC; (void)self->m_00FC; (void)self->m_038C; (void)self->m_048C; (void)self->m_0810;
//      globals: 0x98CF10 0x99A784 0x9BE4A0 0xA17738
    (void)g_98CF10; (void)g_99A784; (void)g_9BE4A0; (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420
    sub_0076A1C0(); // 0x0076A1C0
    sub_00672660(); // 0x00672660
    sub_00833030(); // 0x00833030
    sub_00668C90(); // 0x00668C90
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    sub_008386E0(); // 0x008386E0 x2
    sub_00690940(); // 0x00690940 x2
    sub_0041D9C0(); // 0x0041D9C0
    sub_00837BC0(); // 0x00837BC0
    sub_008379F0(); // 0x008379F0
    sub_004122B0(); // 0x004122B0
    sub_00617C60(); // 0x00617C60

// ---- region L_00654B4A (0x00654B4A, lift 10762-10922) join
//      preds: L_0065493B, L_0065497C, L_00654A41
//      goto exits: L_00654BC7, L_00654BFD, L_00654C2B, L_00654C2D, L_00654C6B, L_00654D32
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x348 +0x810 +0xBE8
    (void)self->m_00CC; (void)self->m_0348; (void)self->m_0810; (void)self->m_0BE8;
//      globals: 0x992374 0x9BE4A0 0xA177E0 0xA18748 0xEAEEA8
    (void)g_992374; (void)g_9BE4A0; (void)g_A177E0; (void)g_A18748; (void)g_EAEEA8;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90
    sub_00412300(); // 0x00412300
    sub_008388D0(); // 0x008388D0
    ApplyIndexedValue(); // 0x0076B750
    sub_0065F250(); // 0x0065F250
    sub_00433D40(); // 0x00433D40
    sub_00433D20(); // 0x00433D20
    sub_0040F960(); // 0x0040F960

// ---- region L_00654D32 (0x00654D32, lift 10923-11042) join
//      preds: L_006548D5, L_00654C6B
//      goto exits: L_00654DED, L_00654E37, L_00654E5C, L_00654E6D, L_00654EA7
//      reconstructed below at the structural level.
//      indirect call site(s): 00654D3E
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x946774 0xA177E0
    (void)g_946774; (void)g_A177E0;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90 x6

// ---- region L_00654E6D (0x00654E6D, lift 11043-11103) join
//      preds: L_00654E37, L_00654E5C
//      goto exits: L_00654EF1, L_00654EFB, L_00654F01
//      reconstructed below at the structural level.
//      indirect call site(s): 00654EBF
//      globals: 0xA176A0 0xA17740 0xA17AE8
    (void)g_A176A0; (void)g_A17740; (void)g_A17AE8;

// ---- region L_00654F01 (0x00654F01, lift 11104-11185) join
//      preds: L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//      goto exits: L_00654F8F, L_00654FA8, L_00655029, L_00655042
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xFC +0x100
    (void)self->m_00CC; (void)self->m_00FC; (void)self->m_0100;
//      calls (guest VA order):
    sub_00658EB0(); // 0x00658EB0 x2
    sub_004188E0(); // 0x004188E0 x2
    sub_004C1920(); // 0x004C1920 x2
    sub_004C1B30(); // 0x004C1B30 x2
    sub_0041D9C0(); // 0x0041D9C0 x2

// ---- region L_00655042 (0x00655042, lift 11186-11379) join
//      preds: L_00654F01, L_00654FA8
//      goto exits: L_00655068, L_0065506B, L_0065508F, L_006550B0, L_006550B2, L_00655100, L_0065510A, L_0065513C, L_00655183, L_00655185, L_0065519A, L_006551B5, L_006551B7, L_006551CC, L_006551F6, L_00655206, L_00655221, L_00655223, L_00655235, L_00655250 ...
//      reconstructed below at the structural level.
//      indirect call site(s): 006550E4, 006550FE, 0065512E
//      @this ebx fields: +0xD0 +0x34C +0x810 +0x848 +0x85C +0x9E4 +0xC1C
    (void)self->m_00D0; (void)self->m_034C; (void)self->m_0810; (void)self->m_0848; (void)self->m_085C; (void)self->m_09E4;
    (void)self->m_0C1C;
//      globals: 0xA176A0
    (void)g_A176A0;
//      calls (guest VA order):
    sub_00642B30(); // 0x00642B30
    sub_00642870(); // 0x00642870

// ---- region L_00655272 (0x00655272, lift 11380-11381) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00655274 (0x00655274, lift 11382-11383) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0065527B (0x0065527B, lift 11384-11523) join
//      preds: L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
//      goto exits: L_006552A9, L_00655312, L_0065532E, L_0065534A, L_0065537F, L_006553B4, L_006553B6
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0xEC +0xF0 +0x890 +0x894 +0x898 +0xC3C +0xC78
    (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0890; (void)self->m_0894; (void)self->m_0898;
    (void)self->m_0C3C; (void)self->m_0C78;
//      calls (guest VA order):
    sub_0064BBF0(); // 0x0064BBF0
    DispatchListNodes(); // 0x00677210
    sub_0066EB40(); // 0x0066EB40
    sub_0066EC40(); // 0x0066EC40
    sub_0066ED70(); // 0x0066ED70
    sub_00671940(); // 0x00671940
    sub_00405B40(); // 0x00405B40
    sub_008C68A1(); // 0x008C68A1 x2

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 9158 lines, 523 labels; @branches 438, @indirect 20.
// ABI: ret 0xC (3 stack dwords), 2 guest argument dword(s) beside the object.
// Frame: no prologue - this is a mid-body entry point; it runs on the frame of the caller-side path and returns through the shared epilogue.
// Family: one of the 20 entries into the shared car body that ends at 0x00655400 (same code, different entry states).
// First join/state head: L_0064FEAA (lift line 100).
// Loop heads (labels with a back edge): 25: L_0064FFD1, L_0065049F, L_0065055A, L_00650879, L_00650907, L_00650B50, L_0065120E, L_00651210, L_0065144E, L_00651458, L_00652666, L_00652668 ...
// Exit: 006553E7.
//
// @lift 0064FE29
// @this ebx
// @class clMakeCarBaseGiant
// @branches 438
// @indirect 20
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_0064FEAA (0x0064FEAA): <- L_0064FE48, L_0064FE74
//   L_0064FFD1 (0x0064FFD1): <- L_00650027  [loop back: L_00650027]
//   L_00650039 (0x00650039): <- L_0064FFB8, L_0065001A
//   L_00650239 (0x00650239): <- L_006501CA, L_00650228
//   L_00650280 (0x00650280): <- L_00650239, L_00650271
//   L_00650331 (0x00650331): <- L_006502FB, L_00650316
//   L_006503AC (0x006503AC): <- L_0065034A, L_00650376
//   L_00650408 (0x00650408): <- L_006503DE, L_006503FC
//   L_0065049F (0x0065049F): <- L_006504F3  [loop back: L_006504F3]
//   L_0065055A (0x0065055A): <- L_0065058C  [loop back: L_0065058C]
//   L_006506E5 (0x006506E5): <- L_006506B5, L_006506D6
//   L_00650758 (0x00650758): <- L_00650728, L_0065074B
//   L_00650795 (0x00650795): <- L_00650758, L_00650786
//   L_006507D1 (0x006507D1): <- L_00650795, L_006507B6
//   L_00650858 (0x00650858): <- L_00650808, L_0065084B
//   L_00650879 (0x00650879): <- L_00650879  [loop back: L_00650879]
//   L_00650907 (0x00650907): <- L_0065093B  [loop back: L_0065093B]
//   L_00650947 (0x00650947): <- L_006508D3, L_00650907, L_0065091C
//   L_006509F2 (0x006509F2): <- L_006509AC, L_006509D9
//   L_00650B50 (0x00650B50): <- L_00650B50  [loop back: L_00650B50]
//   L_00650D53 (0x00650D53): <- L_00650B67, L_00650D40
//   L_00650F58 (0x00650F58): <- L_00650F28, L_00650F3F
//   L_00650F9F (0x00650F9F): <- L_00650F58, L_00650F8C
//   L_00650FEC (0x00650FEC): <- L_00650F9F, L_00650FD1
//   L_006511F7 (0x006511F7): <- L_006511BB, L_006511E4
//   L_0065120E (0x0065120E): <- L_00651237  [loop back: L_00651237]
//   L_00651210 (0x00651210): <- L_00651237  [loop back: L_00651237]
//   L_00651265 (0x00651265): <- L_00651210, L_00651246
//   L_00651317 (0x00651317): <- L_00651265, L_00651300
//   L_006513F9 (0x006513F9): <- L_006513AC, L_006513DC
//   L_006513FD (0x006513FD): <- L_006513AC, L_006513DC
//   L_0065144E (0x0065144E): <- L_006514A6  [loop back: L_006514A6]
//   L_00651458 (0x00651458): <- L_006513FD, L_006514A6  [loop back: L_006514A6]
//   L_00651559 (0x00651559): <- L_00651526, L_00651542
//   L_00651561 (0x00651561): <- L_006514C5, L_006514F4
//   L_0065156F (0x0065156F): <- L_00651491, L_00651514
//   L_00652342 (0x00652342): <- L_00652235, L_00652297, L_006522A9
//   L_0065241D (0x0065241D): <- L_0065239B, L_006523DB
//   L_00652465 (0x00652465): <- L_0065241D, L_0065244A
//   L_00652556 (0x00652556): <- L_00652488, L_00652517, L_0065253E
//   L_0065261A (0x0065261A): <- L_006525B1, L_00652601
//   L_00652666 (0x00652666): <- L_00652697  [loop back: L_00652697]
//   L_00652668 (0x00652668): <- L_00652697  [loop back: L_00652697]
//   L_00652826 (0x00652826): <- L_006527DD, L_0065280E
//   L_0065295A (0x0065295A): <- L_00652913, L_0065294B
//   L_006529B1 (0x006529B1): <- L_0065295A, L_0065298F
//   L_006529B3 (0x006529B3): <- L_006528A0, L_006528F4, L_0065299B
//   L_00652A33 (0x00652A33): <- L_006529E0, L_00652AC2  [loop back: L_00652AC2]
//   L_00652BCB (0x00652BCB): <- L_00652A72, L_00652AE4, L_00652B34
//   L_00652C13 (0x00652C13): <- L_00652BCB, L_00652C02
//   L_00652C67 (0x00652C67): <- L_00652C13, L_00652C50
//   L_00652CBB (0x00652CBB): <- L_00652CF2  [loop back: L_00652CF2]
//   L_00652CBD (0x00652CBD): <- L_00652C67, L_00652C93, L_00652CF2  [loop back: L_00652CF2]
//   L_00652D12 (0x00652D12): <- L_00652CBD, L_00652D01
//   L_00652D61 (0x00652D61): <- L_00652D8F  [loop back: L_00652D8F]
//   L_00652D63 (0x00652D63): <- L_00652D8F  [loop back: L_00652D8F]
//   L_00652E7D (0x00652E7D): <- L_00652E3B, L_00652E66
//   L_00652F50 (0x00652F50): <- L_0065302B  [loop back: L_0065302B]
//   L_00652F52 (0x00652F52): <- L_0065302B  [loop back: L_0065302B]
//   L_00652F6A (0x00652F6A): <- L_00652EC0, L_00652F0C
//   L_00653079 (0x00653079): <- L_00652F6A, L_00653041, L_0065305E
//   L_0065315A (0x0065315A): <- L_00653079, L_006530C8, L_00653145
//   L_006531D5 (0x006531D5): <- L_006531AD, L_006531BB
//   L_006531F7 (0x006531F7): <- L_00653229  [loop back: L_00653229]
//   L_006532DA (0x006532DA): <- L_00653262, L_00653288, L_006532C2
//   L_006532E0 (0x006532E0): <- L_006531F7, L_00653262, L_00653288
//   L_00653331 (0x00653331): <- L_006532E0, L_006532F9, L_00653316
//   L_0065342B (0x0065342B): <- L_006533E1, L_0065341C
//   L_006534FA (0x006534FA): <- L_006534C5, L_006534E5
//   L_0065355B (0x0065355B): <- L_00653510, L_00653548
//   L_00653583 (0x00653583): <- L_00651936, L_006519F7, L_00651A1B
//   L_0065367A (0x0065367A): <- L_0065362B, L_00653765  [loop back: L_00653765]
//   L_006537BB (0x006537BB): <- L_00653733, L_00653781
//   L_006537F3 (0x006537F3): <- L_006537BB, L_006537E6
//   L_00653854 (0x00653854): <- L_006537F3, L_00653847
//   L_006538A4 (0x006538A4): <- L_00653865, L_006538CF  [loop back: L_006538CF]
//   L_00653917 (0x00653917): <- L_006538D7, L_006538FE
//   L_00653985 (0x00653985): <- L_0065395B, L_00653978
//   L_006539A2 (0x006539A2): <- L_006539AC  [loop back: L_006539AC]
//   L_006539CB (0x006539CB): <- L_0065367A, L_006536BC, L_006539C5
//   L_006539E5 (0x006539E5): <- L_006539A2, L_006539AC
//   L_00653BC5 (0x00653BC5): <- L_00653AE4, L_00653BB4
//   L_00653BD5 (0x00653BD5): <- L_006516BD, L_006517A0, L_006517C2
//   L_006543B7 (0x006543B7): <- L_00654293, L_00654397
//   L_00654547 (0x00654547): <- L_006545DC  [loop back: L_006545DC]
//   L_00654549 (0x00654549): <- L_006545DC  [loop back: L_006545DC]
//   L_0065465B (0x0065465B): <- L_00654549, L_006545F2
//   L_006548D5 (0x006548D5): <- L_00654863, L_006548A1, L_006548AB
//   L_00654B4A (0x00654B4A): <- L_0065493B, L_0065497C, L_00654A41
//   L_00654D32 (0x00654D32): <- L_006548D5, L_00654C6B
//   L_00654E6D (0x00654E6D): <- L_00654E37, L_00654E5C
//   L_00654F01 (0x00654F01): <- L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//   L_00655042 (0x00655042): <- L_00654F01, L_00654FA8
//   L_00655272 (0x00655272): <- L_00655235, L_00655250, L_0065525E
//   L_00655274 (0x00655274): <- L_00655235, L_00655250, L_0065525E
//   L_0065527B (0x0065527B): <- L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
// ===== loops (head, back edges, span of the loop region) ===================
//   L_0064FFD1 (0x0064FFD1): head line 321, back from L_00650027, span 321-374
//   L_0065049F (0x0065049F): head line 862, back from L_006504F3, span 862-897
//   L_0065055A (0x0065055A): head line 938, back from L_0065058C, span 938-970
//   L_00650879 (0x00650879): head line 1421, back from L_00650879, span 1421-1421
//   L_00650907 (0x00650907): head line 1493, back from L_0065093B, span 1493-1527
//   L_00650B50 (0x00650B50): head line 1777, back from L_00650B50, span 1777-1777
//   L_0065120E (0x0065120E): head line 2361, back from L_00651237, span 2361-2390
//   L_00651210 (0x00651210): head line 2367, back from L_00651237, span 2367-2390
//   L_0065144E (0x0065144E): head line 2649, back from L_006514A6, span 2649-2694
//   L_00651458 (0x00651458): head line 2651, back from L_006514A6, span 2651-2694
//   L_00652666 (0x00652666): head line 4248, back from L_00652697, span 4248-4277
//   L_00652668 (0x00652668): head line 4254, back from L_00652697, span 4254-4277
//   L_00652A33 (0x00652A33): head line 4874, back from L_00652AC2, span 4874-4948
//   L_00652CBB (0x00652CBB): head line 5266, back from L_00652CF2, span 5266-5300
//   L_00652CBD (0x00652CBD): head line 5272, back from L_00652CF2, span 5272-5300
//   L_00652D61 (0x00652D61): head line 5376, back from L_00652D8F, span 5376-5410
//   L_00652D63 (0x00652D63): head line 5381, back from L_00652D8F, span 5381-5410
//   L_00652F50 (0x00652F50): head line 5647, back from L_0065302B, span 5647-5723
//   L_00652F52 (0x00652F52): head line 5653, back from L_0065302B, span 5653-5723
//   L_006531F7 (0x006531F7): head line 5970, back from L_00653229, span 5970-5992
//   L_0065367A (0x0065367A): head line 6570, back from L_00653765, span 6570-6700
//   L_006538A4 (0x006538A4): head line 6942, back from L_006538CF, span 6942-6971
//   L_006539A2 (0x006539A2): head line 7120, back from L_006539AC, span 7120-7127
//   L_00654547 (0x00654547): head line 7989, back from L_006545DC, span 7989-8034
//   L_00654549 (0x00654549): head line 7994, back from L_006545DC, span 7994-8034
uint32_t SharedCarBodyEntry_0064FE29(clMakeCarBaseGiant *self, ...)
{
    (void)self;
// ---- entry region (0x0064FE29, lift 1-99)
//      goto exits: L_0064FE48, L_0064FE5F, L_0064FE74, L_0064FE8B, L_0064FEA2, L_0064FEAA
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0064FEAA (0x0064FEAA, lift 100-320) join
//      preds: L_0064FE48, L_0064FE74
//      goto exits: L_0064FEC5, L_0064FEE9, L_0064FF2B, L_0064FF54, L_0064FF65, L_0064FF80, L_0064FF8F, L_0064FF99, L_0064FF9B, L_0064FFB8, L_0064FFC5, L_0064FFCB, L_0064FFCD, L_00650027, L_00650039
//      reconstructed below at the structural level.
//      globals: 0xA177E0
    (void)g_A177E0;

// ---- region L_0064FFD1 (0x0064FFD1, lift 321-387) LOOP HEAD (back edge from L_00650027)
//      preds: L_00650027
//      goto exits: L_0064FFD1, L_0064FFE0, L_0065001A, L_00650035, L_00650039
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650039 (0x00650039, lift 388-569) join
//      preds: L_0064FFB8, L_0065001A
//      goto exits: L_00650078, L_00650088, L_00650120, L_00650144, L_00650188, L_00650198, L_006501CA, L_00650228, L_00650239, L_00651057
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xEC +0xF0 +0x3A4 +0x848 +0x854 +0x858 +0x85C +0xBEC +0xBF4
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_03A4; (void)self->m_0848;
    (void)self->m_0854; (void)self->m_0858; (void)self->m_085C; (void)self->m_0BEC; (void)self->m_0BF4;
//      globals: 0xEAED9C
    (void)g_EAED9C;
//      calls (guest VA order):
    sub_0065E010(); // 0x0065E010
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_00658FA0(); // 0x00658FA0
    sub_0065D870(); // 0x0065D870
    sub_00648E60(); // 0x00648E60
    SyncFromGlobal(); // 0x00648B70
    sub_006417F0(); // 0x006417F0
    sub_00642920(); // 0x00642920
    CopyTargetVec3(); // 0x00874140
    sub_00649180(); // 0x00649180
    sub_0064A3D0(); // 0x0064A3D0
    sub_00620AD0(); // 0x00620AD0
    CipowThunk(); // 0x008F1C0C

// ---- region L_00650239 (0x00650239, first insn 0x0065023B, lift 570-621) join
//      preds: L_006501CA, L_00650228
//      goto exits: L_00650271, L_00650280
//      reconstructed below at the structural level.
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C

// ---- region L_00650280 (0x00650280, lift 622-680) join
//      preds: L_00650239, L_00650271
//      goto exits: L_006502FB, L_00650316, L_00650331
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x94677C 0x996C30 0xA17740
    (void)g_94677C; (void)g_996C30; (void)g_A17740;

// ---- region L_00650331 (0x00650331, lift 681-754) join
//      preds: L_006502FB, L_00650316
//      goto exits: L_0065034A, L_00650376, L_006503A8, L_006503AA, L_006503AC
//      reconstructed below at the structural level.
//      @this ebx fields: +0x814
    (void)self->m_0814;
//      globals: 0x992264 0xA176D8
    (void)g_992264; (void)g_A176D8;

// ---- region L_006503AC (0x006503AC, lift 755-800) join
//      preds: L_0065034A, L_00650376
//      goto exits: L_006503D4, L_006503DE, L_006503FC, L_00650406, L_00650408
//      reconstructed below at the structural level.
//      @this ebx fields: +0x810
    (void)self->m_0810;
//      globals: 0xA17738
    (void)g_A17738;

// ---- region L_00650408 (0x00650408, lift 801-861) join
//      preds: L_006503DE, L_006503FC
//      goto exits: L_00650437, L_0065043A, L_0065048E, L_0065049D, L_006504F3
//      reconstructed below at the structural level.
//      indirect call site(s): 00650424, 0065043A
//      @this ebx fields: +0x484 +0xAEC
    (void)self->m_0484; (void)self->m_0AEC;
//      globals: 0xA17748 0xA178C0 0xA179B0
    (void)g_A17748; (void)g_A178C0; (void)g_A179B0;
//      calls (guest VA order):
    __ftol2(); // 0x008F1A20

// ---- region L_0065049F (0x0065049F, lift 862-937) LOOP HEAD (back edge from L_006504F3)
//      preds: L_006504F3
//      goto exits: L_0065049F, L_006504D5, L_006504FC, L_006504FF, L_00650556, L_00650588, L_0065058C
//      reconstructed below at the structural level.
//      indirect call site(s): 006504BB, 006504E8
//      @this ebx fields: +0xAEC +0xAED +0xC44
    (void)self->m_0AEC; (void)self->m_0AED; (void)self->m_0C44;
//      globals: 0xA178C0 0xA179B0
    (void)g_A178C0; (void)g_A179B0;
//      calls (guest VA order):
    CarIdToIndex(); // 0x00672B00
    GetCarTableEntry(); // 0x00625970
    __ftol2(); // 0x008F1A20

// ---- region L_0065055A (0x0065055A, lift 938-1149) LOOP HEAD (back edge from L_0065058C)
//      preds: L_0065058C
//      goto exits: L_0065055A, L_00650595, L_00650598, L_006505DB, L_00650623, L_00650626, L_00650667, L_00650669, L_0065066D, L_00650687, L_0065068C, L_006506AA, L_006506B5, L_006506D6, L_006506E5
//      reconstructed below at the structural level.
//      indirect call site(s): 00650572, 0065057D, 0065060D, 00650618
//      @this ebx fields: +0xCC +0x848 +0x85C +0xAED
    (void)self->m_00CC; (void)self->m_0848; (void)self->m_085C; (void)self->m_0AED;
//      globals: 0xA17880 0xA178C0 0xA17990 0xA179B0
    (void)g_A17880; (void)g_A178C0; (void)g_A17990; (void)g_A179B0;
//      calls (guest VA order):
    __ftol2(); // 0x008F1A20 x2
    helper_clItemObsess_0064B720(); // 0x0064B720 x2

// ---- region L_006506E5 (0x006506E5, lift 1150-1239) join
//      preds: L_006506B5, L_006506D6
//      goto exits: L_00650715, L_00650726, L_00650728, L_0065074B, L_00650758, L_006507EC
//      reconstructed below at the structural level.
//      globals: 0xA176D8 0xA17D60 0xA17F58
    (void)g_A176D8; (void)g_A17D60; (void)g_A17F58;

// ---- region L_00650758 (0x00650758, lift 1240-1287) join
//      preds: L_00650728, L_0065074B
//      goto exits: L_00650786, L_00650795
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650795 (0x00650795, lift 1288-1330) join
//      preds: L_00650758, L_00650786
//      goto exits: L_006507B6, L_006507CF, L_006507D1
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006507D1 (0x006507D1, lift 1331-1404) join
//      preds: L_00650795, L_006507B6
//      goto exits: L_00650808, L_0065084B, L_00650858
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA17738 0xA177E0
    (void)g_A17738; (void)g_A177E0;

// ---- region L_00650858 (0x00650858, lift 1405-1420) join
//      preds: L_00650808, L_0065084B
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBF4
    (void)self->m_0BF4;
//      globals: 0x996C70
    (void)g_996C70;

// ---- region L_00650879 (0x00650879, lift 1421-1492) LOOP HEAD (back edge from L_00650879)
//      preds: L_00650879
//      goto exits: L_00650879, L_0065088A, L_006508A5, L_006508D3, L_006508FF, L_0065091C, L_00650947
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C
    (void)self->m_048C;
//      globals: 0x996C74 0x996CDC 0xA17C30 0xA187B0 0xEAEF50
    (void)g_996C74; (void)g_996CDC; (void)g_A17C30; (void)g_A187B0; (void)g_EAEF50;

// ---- region L_00650907 (0x00650907, lift 1493-1539) LOOP HEAD (back edge from L_0065093B)
//      preds: L_0065093B
//      goto exits: L_00650907, L_0065093B, L_00650945, L_00650947
//      reconstructed below at the structural level.
//      globals: 0x99265C 0xA17F40
    (void)g_99265C; (void)g_A17F40;

// ---- region L_00650947 (0x00650947, lift 1540-1662) join
//      preds: L_006508D3, L_00650907, L_0065091C
//      goto exits: L_00650986, L_00650988, L_006509A6, L_006509A8, L_006509AA, L_006509AC, L_006509D9, L_006509F0, L_006509F2
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x996C30 0xA17740
    (void)g_94677C; (void)g_996C30; (void)g_A17740;

// ---- region L_006509F2 (0x006509F2, lift 1663-1776) join
//      preds: L_006509AC, L_006509D9
//      goto exits: L_00650A18, L_00650A29, L_00650A2B, L_00650AB1, L_00650AB3, L_00650AE1, L_00650B02, L_00650B67, L_00651002
//      reconstructed below at the structural level.
//      indirect call site(s): 00650AD9
//      @this ebx fields: +0xCC +0xEC +0xF0 +0x810 +0x848
    (void)self->m_00CC; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0810; (void)self->m_0848;
//      globals: 0x64ED00 0xEAEDF4 0xEAEF40
    (void)g_64ED00; (void)g_EAEDF4; (void)g_EAEF40;
//      calls (guest VA order):
    sub_0087CB40(); // 0x0087CB40

// ---- region L_00650B50 (0x00650B50, lift 1777-1920) LOOP HEAD (back edge from L_00650B50)
//      preds: L_00650B50
//      goto exits: L_00650B50, L_00650D40, L_00650D51, L_00650D53, L_00650EB0
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x46D
    (void)self->m_00CC; (void)self->m_046D;
//      globals: 0xA177D8 0xA17868
    (void)g_A177D8; (void)g_A17868;
//      calls (guest VA order):
    sub_0087CB40(); // 0x0087CB40

// ---- region L_00650D53 (0x00650D53, lift 1921-2098) join
//      preds: L_00650B67, L_00650D40
//      goto exits: L_00650EB2, L_00650EDB, L_00650EDD, L_00650EE9, L_00650EEC, L_00650F11, L_00650F26, L_00650F28, L_00650F3F, L_00650F58
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0x390 +0x810 +0x910 +0x914 +0x918 +0x950 +0x954 +0x958
    (void)self->m_00D0; (void)self->m_0390; (void)self->m_0810; (void)self->m_0910; (void)self->m_0914; (void)self->m_0918;
    (void)self->m_0950; (void)self->m_0954; (void)self->m_0958;
//      globals: 0xEAEDA0
    (void)g_EAEDA0;
//      calls (guest VA order):
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    StoreSubValue(); // 0x00676BF0

// ---- region L_00650F58 (0x00650F58, lift 2099-2134) join
//      preds: L_00650F28, L_00650F3F
//      goto exits: L_00650F8C, L_00650F9F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650F9F (0x00650F9F, lift 2135-2174) join
//      preds: L_00650F58, L_00650F8C
//      goto exits: L_00650FD1, L_00650FEA, L_00650FEC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650FEC (0x00650FEC, lift 2175-2343) join
//      preds: L_00650F9F, L_00650FD1
//      goto exits: L_00651022, L_0065104A, L_00651088, L_00651099, L_006510B6, L_006511BB, L_006511E4, L_006511F7, L_006517D9, L_00653BE7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xAAC +0xBF0
    (void)self->m_00CC; (void)self->m_0AAC; (void)self->m_0BF0;
//      globals: 0xA5C384 0xEAED9C 0xEAFF00 0xEAFF44
    (void)g_A5C384; (void)g_EAED9C; (void)g_EAFF00; (void)g_EAFF44;
//      calls (guest VA order):
    ResetTransformFloats(); // 0x00881BB0
    ForwardFloatToSlot1(); // 0x0065DF70
    sub_00633E70(); // 0x00633E70
    sub_0065B120(); // 0x0065B120
    clCarActDamageInSky__update(); // 0x00648AB0 x2
    clMakeCarBase__test_lock_bits(); // 0x00655410
    AbsFloat(); // 0x0041F220
    CipowThunk(); // 0x008F1C0C

// ---- region L_006511F7 (0x006511F7, lift 2344-2360) join
//      preds: L_006511BB, L_006511E4
//      goto exits: L_00651237
//      reconstructed below at the structural level.
//      globals: 0xA177F0
    (void)g_A177F0;

// ---- region L_0065120E (0x0065120E, lift 2361-2366) LOOP HEAD (back edge from L_00651237)
//      preds: L_00651237
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651210 (0x00651210, lift 2367-2421) LOOP HEAD (back edge from L_00651237)
//      preds: L_00651237
//      goto exits: L_0065120E, L_00651210, L_00651246, L_0065125B, L_00651265
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651265 (0x00651265, lift 2422-2501) join
//      preds: L_00651210, L_00651246
//      goto exits: L_00651300, L_00651315, L_00651317
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0x992668
    (void)g_992668;
//      calls (guest VA order):
    sub_0040FA40(); // 0x0040FA40 x2

// ---- region L_00651317 (0x00651317, lift 2502-2612) join
//      preds: L_00651265, L_00651300
//      goto exits: L_00651348, L_00651357, L_006513AC, L_006513DC, L_006513F9, L_006513FD
//      reconstructed below at the structural level.
//      indirect call site(s): 00651385, 006513A2
//      globals: 0x9434CC 0x943658 0x9BE4A0 0xA102E0 0xA10334 0xA17D20 0xA18208
    (void)g_9434CC; (void)g_943658; (void)g_9BE4A0; (void)g_A102E0; (void)g_A10334; (void)g_A17D20; (void)g_A18208;
//      calls (guest VA order):
    sub_00412300(); // 0x00412300
    sub_008F1BD6(); // 0x008F1BD6 x2

// ---- region L_006513F9 (0x006513F9, lift 2613-2620) join
//      preds: L_006513AC, L_006513DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006513FD (0x006513FD, lift 2621-2648) join
//      preds: L_006513AC, L_006513DC
//      goto exits: L_00651458, L_006514A6
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;
//      globals: 0xA17C60 0xA17F10
    (void)g_A17C60; (void)g_A17F10;
//      calls (guest VA order):
    sub_008F1C06(); // 0x008F1C06

// ---- region L_0065144E (0x0065144E, lift 2649-2650) LOOP HEAD (back edge from L_006514A6)
//      preds: L_006514A6
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;

// ---- region L_00651458 (0x00651458, lift 2651-2797) join LOOP HEAD (back edge from L_006514A6)
//      preds: L_006513FD, L_006514A6
//      goto exits: L_0065144E, L_00651458, L_00651491, L_006514C5, L_006514F1, L_006514F4, L_006514FE, L_00651514, L_00651526, L_00651542, L_00651559, L_00651561, L_0065156F
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;
//      globals: 0x9915B4 0xA17A50 0xA18480
    (void)g_9915B4; (void)g_A17A50; (void)g_A18480;

// ---- region L_00651559 (0x00651559, lift 2798-2803) join
//      preds: L_00651526, L_00651542
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651561 (0x00651561, lift 2804-2813) join
//      preds: L_006514C5, L_006514F4
//      reconstructed below at the structural level.
//      globals: 0xA17740
    (void)g_A17740;

// ---- region L_0065156F (0x0065156F, lift 2814-3848) join
//      preds: L_00651491, L_00651514
//      goto exits: L_00651662, L_00651664, L_006516BB, L_006516BD, L_006517A0, L_006517C2, L_00651862, L_006518CF, L_00651902, L_00651906, L_0065191C, L_0065192C, L_00651932, L_00651936, L_006519F7, L_00651A1B, L_00651A32, L_006521AD, L_006521B3, L_006521F4 ...
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x3E0 +0x5E8 +0x5EC +0x5F0 +0x608 +0x60C +0x610
    (void)self->m_00CC; (void)self->m_03E0; (void)self->m_05E8; (void)self->m_05EC; (void)self->m_05F0; (void)self->m_0608;
    (void)self->m_060C; (void)self->m_0610;
//      globals: 0x94677C 0x946784 0x94679C 0x948D5C 0x98BCBC 0x98BCD8 0x98BEE8 0x98C624 0x990F70 0x992374 0x99265C 0x9BE4A0 0xA176A0 0xA176E0 0xA17740 0xA17748 0xA17788 0xA177D8 0xA177F0 0xA178D0 0xA17C60 0xA17CD8 0xA17E10 0xA17EA8 0xA17F40 0xA18708 0xA18790 0xA18798 0xA8CFE4 0xEAED9C 0xEB8FA4 0xEB8FA8
    (void)g_94677C; (void)g_946784; (void)g_94679C; (void)g_948D5C; (void)g_98BCBC; (void)g_98BCD8; (void)g_98BEE8; (void)g_98C624; (void)g_990F70; (void)g_992374; (void)g_99265C; (void)g_9BE4A0; (void)g_A176A0; (void)g_A176E0; (void)g_A17740; (void)g_A17748; (void)g_A17788; (void)g_A177D8; (void)g_A177F0; (void)g_A178D0; (void)g_A17C60; (void)g_A17CD8; (void)g_A17E10; (void)g_A17EA8; (void)g_A17F40; (void)g_A18708; (void)g_A18790; (void)g_A18798; (void)g_A8CFE4; (void)g_EAED9C; (void)g_EB8FA4; (void)g_EB8FA8;
//      calls (guest VA order):
    sub_00833030(); // 0x00833030 x2
    CipowThunk(); // 0x008F1C0C x6
    sub_0040FA40(); // 0x0040FA40 x2
    sub_00874130(); // 0x00874130
    sub_00838840(); // 0x00838840 x2
    CarScaleRatio(); // 0x00873EC0

// ---- region L_00652342 (0x00652342, lift 3849-3961) join
//      preds: L_00652235, L_00652297, L_006522A9
//      goto exits: L_0065239B, L_006523C0, L_006523DB, L_006523F2, L_0065241D
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA177F0 0xA17AD8
    (void)g_A177F0; (void)g_A17AD8;
//      calls (guest VA order):
    CarScaleRatio(); // 0x00873EC0

// ---- region L_0065241D (0x0065241D, lift 3962-4012) join
//      preds: L_0065239B, L_006523DB
//      goto exits: L_0065244A, L_0065245F, L_00652465
//      reconstructed below at the structural level.
//      globals: 0x98BCD8
    (void)g_98BCD8;

// ---- region L_00652465 (0x00652465, lift 4013-4106) join
//      preds: L_0065241D, L_0065244A
//      goto exits: L_00652488, L_00652517, L_0065253E, L_00652554, L_00652556
//      reconstructed below at the structural level.
//      @this ebx fields: +0x46D
    (void)self->m_046D;
//      globals: 0x948D5C 0x992374 0xA17840 0xA17F30
    (void)g_948D5C; (void)g_992374; (void)g_A17840; (void)g_A17F30;

// ---- region L_00652556 (0x00652556, lift 4107-4204) join
//      preds: L_00652488, L_00652517, L_0065253E
//      goto exits: L_00652573, L_0065257F, L_006525A6, L_006525B1, L_00652601, L_00652618, L_0065261A
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0xEAEE80
    (void)g_EAEE80;
//      calls (guest VA order):
    EntryForValue(); // 0x00431240 x2

// ---- region L_0065261A (0x0065261A, lift 4205-4247) join
//      preds: L_006525B1, L_00652601
//      goto exits: L_00652637, L_00652697
//      reconstructed below at the structural level.
//      globals: 0xA17988 0xA17C68
    (void)g_A17988; (void)g_A17C68;

// ---- region L_00652666 (0x00652666, lift 4248-4253) LOOP HEAD (back edge from L_00652697)
//      preds: L_00652697
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652668 (0x00652668, lift 4254-4484) LOOP HEAD (back edge from L_00652697)
//      preds: L_00652697
//      goto exits: L_00652666, L_00652668, L_006526A6, L_006526A8, L_00652709, L_0065271C, L_0065271E, L_00652724, L_0065275B, L_00652763, L_00652771, L_006527CB, L_006527CD, L_006527DD, L_0065280E, L_00652824, L_00652826
//      reconstructed below at the structural level.
//      @this ebx fields: +0x810
    (void)self->m_0810;
//      globals: 0x94677C 0x98BCD8 0x99265C 0xA17740 0xA18788
    (void)g_94677C; (void)g_98BCD8; (void)g_99265C; (void)g_A17740; (void)g_A18788;

// ---- region L_00652826 (0x00652826, lift 4485-4699) join
//      preds: L_006527DD, L_0065280E
//      goto exits: L_00652839, L_00652845, L_0065289A, L_0065289C, L_006528A0, L_006528E3, L_006528F4, L_00652907, L_00652913, L_0065294B, L_00652958, L_0065295A, L_0065299B, L_006529A5, L_006529B3
//      reconstructed below at the structural level.
//      @this ebx fields: +0x464
    (void)self->m_0464;
//      globals: 0x98BCBC 0x99265C 0xA176A0 0xA177F0
    (void)g_98BCBC; (void)g_99265C; (void)g_A176A0; (void)g_A177F0;

// ---- region L_0065295A (0x0065295A, lift 4700-4791) join
//      preds: L_00652913, L_0065294B
//      goto exits: L_0065297E, L_0065298F, L_006529AB, L_006529AF, L_006529B1, L_006529B3
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006529B1 (0x006529B1, first insn 0x0064FE29, lift 4792-4797) join
//      preds: L_0065295A, L_0065298F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006529B3 (0x006529B3, lift 4798-4873) join
//      preds: L_006528A0, L_006528F4, L_0065299B
//      goto exits: L_006529E0, L_006529FF, L_00652A16, L_00652A33, L_00652AAD, L_00652F0C
//      reconstructed below at the structural level.
//      globals: 0xA177E0
    (void)g_A177E0;

// ---- region L_00652A33 (0x00652A33, lift 4874-5101) join LOOP HEAD (back edge from L_00652AC2)
//      preds: L_006529E0, L_00652AC2
//      goto exits: L_00652A33, L_00652A72, L_00652AC2, L_00652AD1, L_00652AE4, L_00652B21, L_00652B34, L_00652B5F, L_00652B74, L_00652BAD, L_00652BAF, L_00652BCB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x464
    (void)self->m_0464;
//      globals: 0xA177F0 0xA17CE8
    (void)g_A177F0; (void)g_A17CE8;
//      calls (guest VA order):
    sub_008F1C06(); // 0x008F1C06 x3

// ---- region L_00652BCB (0x00652BCB, lift 5102-5155) join
//      preds: L_00652A72, L_00652AE4, L_00652B34
//      goto exits: L_00652C02, L_00652C11, L_00652C13
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652C13 (0x00652C13, lift 5156-5205) join
//      preds: L_00652BCB, L_00652C02
//      goto exits: L_00652C50, L_00652C65, L_00652C67
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA17880 0xA17898
    (void)g_A17880; (void)g_A17898;

// ---- region L_00652C67 (0x00652C67, lift 5206-5265) join
//      preds: L_00652C13, L_00652C50
//      goto exits: L_00652C93, L_00652CA4, L_00652CBD, L_00652CF2
//      reconstructed below at the structural level.
//      globals: 0xA177D8 0xA17868
    (void)g_A177D8; (void)g_A17868;

// ---- region L_00652CBB (0x00652CBB, lift 5266-5271) LOOP HEAD (back edge from L_00652CF2)
//      preds: L_00652CF2
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652CBD (0x00652CBD, lift 5272-5337) join LOOP HEAD (back edge from L_00652CF2)
//      preds: L_00652C67, L_00652C93, L_00652CF2
//      goto exits: L_00652CBB, L_00652CBD, L_00652D01, L_00652D10, L_00652D12
//      reconstructed below at the structural level.
//      globals: 0xA17A50 0xA17F10 0xA18230
    (void)g_A17A50; (void)g_A17F10; (void)g_A18230;

// ---- region L_00652D12 (0x00652D12, lift 5338-5375) join
//      preds: L_00652CBD, L_00652D01
//      goto exits: L_00652D8F
//      reconstructed below at the structural level.
//      globals: 0xA176E0 0xA17E48
    (void)g_A176E0; (void)g_A17E48;
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C

// ---- region L_00652D61 (0x00652D61, lift 5376-5380) LOOP HEAD (back edge from L_00652D8F)
//      preds: L_00652D8F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652D63 (0x00652D63, lift 5381-5556) LOOP HEAD (back edge from L_00652D8F)
//      preds: L_00652D8F
//      goto exits: L_00652D61, L_00652D63, L_00652D9E, L_00652DA0, L_00652E12, L_00652E14, L_00652E37, L_00652E3B, L_00652E66, L_00652E7B, L_00652E7D
//      reconstructed below at the structural level.
//      globals: 0x98BE38 0xA176E0 0xA17A50 0xA17CD8 0xA18230
    (void)g_98BE38; (void)g_A176E0; (void)g_A17A50; (void)g_A17CD8; (void)g_A18230;
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C x2

// ---- region L_00652E7D (0x00652E7D, lift 5557-5646) join
//      preds: L_00652E3B, L_00652E66
//      goto exits: L_00652EC0, L_00652F6A, L_0065302B
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x464
    (void)self->m_00CC; (void)self->m_0464;
//      globals: 0xA176A0 0xA176E0 0xA177D8
    (void)g_A176A0; (void)g_A176E0; (void)g_A177D8;
//      calls (guest VA order):
    sub_0040F960(); // 0x0040F960
    sub_0040F9C0(); // 0x0040F9C0
    CipowThunk(); // 0x008F1C0C

// ---- region L_00652F50 (0x00652F50, lift 5647-5652) LOOP HEAD (back edge from L_0065302B)
//      preds: L_0065302B
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652F52 (0x00652F52, lift 5653-5662) LOOP HEAD (back edge from L_0065302B)
//      preds: L_0065302B
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652F6A (0x00652F6A, lift 5663-5755) join
//      preds: L_00652EC0, L_00652F0C
//      goto exits: L_00652F50, L_00652F52, L_00653041, L_0065305E, L_00653079, L_006533D5
//      reconstructed below at the structural level.
//      globals: 0xEAED9C 0xEB8FA8
    (void)g_EAED9C; (void)g_EB8FA8;
//      calls (guest VA order):
    IsStateGateOpen(); // 0x0064B6E0

// ---- region L_00653079 (0x00653079, lift 5756-5891) join
//      preds: L_00652F6A, L_00653041, L_0065305E
//      goto exits: L_006530C8, L_006530FC, L_0065310F, L_0065312A, L_0065313B, L_00653145, L_00653158, L_0065315A
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C
    (void)self->m_009C;
//      globals: 0xA176D8 0xA177F0
    (void)g_A176D8; (void)g_A177F0;

// ---- region L_0065315A (0x0065315A, lift 5892-5949) join
//      preds: L_00653079, L_006530C8, L_00653145
//      goto exits: L_00653175, L_006531AD, L_006531BB, L_006531C9, L_006531D5, L_006531E1, L_006531E3, L_00653225, L_00653229
//      reconstructed below at the structural level.
//      indirect call site(s): 00653195
//      @this ebx fields: +0xCC
    (void)self->m_00CC;

// ---- region L_006531D5 (0x006531D5, lift 5950-5969) join
//      preds: L_006531AD, L_006531BB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0
    (void)g_A176D0;

// ---- region L_006531F7 (0x006531F7, lift 5970-6050) LOOP HEAD (back edge from L_00653229)
//      preds: L_00653229
//      goto exits: L_006531F7, L_00653262, L_00653288, L_006532B8, L_006532C2, L_006532CB, L_006532DA, L_006532E0
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0 0xA17738 0xA177E0
    (void)g_A176D0; (void)g_A17738; (void)g_A177E0;

// ---- region L_006532DA (0x006532DA, lift 6051-6052) join
//      preds: L_00653262, L_00653288, L_006532C2
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;

// ---- region L_006532E0 (0x006532E0, lift 6053-6077) join
//      preds: L_006531F7, L_00653262, L_00653288
//      goto exits: L_006532F9, L_00653316, L_00653331
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00653331 (0x00653331, lift 6078-6213) join
//      preds: L_006532E0, L_006532F9, L_00653316
//      goto exits: L_00653361, L_0065337C, L_00653389, L_0065338A, L_00653398, L_006533DD, L_006533E1, L_0065341C, L_00653429, L_0065342B, L_00653510
//      reconstructed below at the structural level.
//      @this ebx fields: +0x348 +0x41C +0x810
    (void)self->m_0348; (void)self->m_041C; (void)self->m_0810;
//      globals: 0xA17738
    (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420 x2

// ---- region L_0065342B (0x0065342B, lift 6214-6353) join
//      preds: L_006533E1, L_0065341C
//      goto exits: L_0065345C, L_00653460, L_00653487, L_0065349C, L_006534A0, L_006534BD, L_006534C3, L_006534C5, L_006534E5, L_006534F8, L_006534FA
//      reconstructed below at the structural level.
//      globals: 0xA17740 0xA177D8 0xA177F0 0xA180C0
    (void)g_A17740; (void)g_A177D8; (void)g_A177F0; (void)g_A180C0;

// ---- region L_006534FA (0x006534FA, lift 6354-6412) join
//      preds: L_006534C5, L_006534E5
//      goto exits: L_00653548, L_00653559, L_0065355B, L_00653571
//      reconstructed below at the structural level.
//      globals: 0xA177F0
    (void)g_A177F0;

// ---- region L_0065355B (0x0065355B, lift 6413-6430) join
//      preds: L_00653510, L_00653548
//      reconstructed below at the structural level.
//      globals: 0xA17740
    (void)g_A17740;

// ---- region L_00653583 (0x00653583, lift 6431-6569) join
//      preds: L_00651936, L_006519F7, L_00651A1B
//      goto exits: L_006535AC, L_006535D4, L_0065360D, L_0065362B, L_0065364C, L_0065365B, L_0065367A, L_00653758
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x420
    (void)self->m_00CC; (void)self->m_0420;
//      globals: 0xA176D0 0xA17740 0xA17750 0xA17AD8 0xA17CE8 0xA17E00 0xA18780
    (void)g_A176D0; (void)g_A17740; (void)g_A17750; (void)g_A17AD8; (void)g_A17CE8; (void)g_A17E00; (void)g_A18780;

// ---- region L_0065367A (0x0065367A, lift 6570-6779) join LOOP HEAD (back edge from L_00653765)
//      preds: L_0065362B, L_00653765
//      goto exits: L_0065367A, L_006536BC, L_006536FE, L_00653733, L_00653765, L_00653770, L_00653781, L_0065379E, L_006537AD, L_006537BB, L_006539C5, L_006539C9, L_006539CB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C
    (void)self->m_048C;
//      globals: 0xA18778
    (void)g_A18778;

// ---- region L_006537BB (0x006537BB, lift 6780-6817) join
//      preds: L_00653733, L_00653781
//      goto exits: L_006537E6, L_006537F3
//      reconstructed below at the structural level.
//      globals: 0xA177E0 0xA17F10
    (void)g_A177E0; (void)g_A17F10;

// ---- region L_006537F3 (0x006537F3, lift 6818-6871) join
//      preds: L_006537BB, L_006537E6
//      goto exits: L_00653847, L_00653854, L_006538D5
//      reconstructed below at the structural level.
//      globals: 0xA17AD8
    (void)g_A17AD8;

// ---- region L_00653854 (0x00653854, first insn 0x00653856, lift 6872-6941) join
//      preds: L_006537F3, L_00653847
//      goto exits: L_00653865, L_0065387E, L_0065388D, L_006538A4, L_006538BC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006538A4 (0x006538A4, first insn 0x006538A6, lift 6942-7030) join LOOP HEAD (back edge from L_006538CF)
//      preds: L_00653865, L_006538CF
//      goto exits: L_006538A4, L_006538CF, L_006538D7, L_006538FE, L_00653915, L_00653917
//      reconstructed below at the structural level.
//      globals: 0xA17CD8 0xA18708
    (void)g_A17CD8; (void)g_A18708;

// ---- region L_00653917 (0x00653917, lift 7031-7097) join
//      preds: L_006538D7, L_006538FE
//      goto exits: L_00653953, L_0065395B, L_00653978, L_00653985
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0xA177E0
    (void)g_A177E0;
//      calls (guest VA order):
    IndexToEntry(); // 0x006495A0 x3

// ---- region L_00653985 (0x00653985, lift 7098-7119) join
//      preds: L_0065395B, L_00653978
//      goto exits: L_006539AC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539A2 (0x006539A2, lift 7120-7159) LOOP HEAD (back edge from L_006539AC)
//      preds: L_006539AC
//      goto exits: L_006539A2, L_006539CB, L_006539E5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539CB (0x006539CB, lift 7160-7174) join
//      preds: L_0065367A, L_006536BC, L_006539C5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539E5 (0x006539E5, lift 7175-7388) join
//      preds: L_006539A2, L_006539AC
//      goto exits: L_00653A89, L_00653A8B, L_00653AE2, L_00653AE4, L_00653BB4, L_00653BC3, L_00653BC5
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x992374 0xA176E0 0xA17740 0xA17748 0xA177D8 0xA178D0 0xA17E10 0xA17EA8 0xA18790
    (void)g_94677C; (void)g_992374; (void)g_A176E0; (void)g_A17740; (void)g_A17748; (void)g_A177D8; (void)g_A178D0; (void)g_A17E10; (void)g_A17EA8; (void)g_A18790;
//      calls (guest VA order):
    sub_00655480(); // 0x00655480
    sub_00833030(); // 0x00833030 x2
    CipowThunk(); // 0x008F1C0C x3

// ---- region L_00653BC5 (0x00653BC5, lift 7389-7397) join
//      preds: L_00653AE4, L_00653BB4
//      reconstructed below at the structural level.
//      globals: 0xA17CD8 0xA18708
    (void)g_A17CD8; (void)g_A18708;

// ---- region L_00653BD5 (0x00653BD5, lift 7398-7862) join
//      preds: L_006516BD, L_006517A0, L_006517C2
//      goto exits: L_00653DED, L_00653EF1, L_00653EF3, L_00653F28, L_00653F2A, L_00653FA8, L_0065400E, L_00654010, L_00654045, L_00654047, L_006540C0, L_0065423C, L_00654243, L_00654258, L_00654285, L_00654293, L_00654395, L_00654397, L_006543B3, L_006543B7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xF8 +0x558 +0x810 +0x844 +0x89C +0xBE8 +0xC3C
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00F8; (void)self->m_0558; (void)self->m_0810; (void)self->m_0844;
    (void)self->m_089C; (void)self->m_0BE8; (void)self->m_0C3C;
//      globals: 0x625D90 0x98BCBC 0xA176A0 0xA17CE8 0xA90960
    (void)g_625D90; (void)g_98BCBC; (void)g_A176A0; (void)g_A17CE8; (void)g_A90960;
//      calls (guest VA order):
    sub_00837FE0(); // 0x00837FE0
    sub_005E3EB0(); // 0x005E3EB0 x4
    sub_00838050(); // 0x00838050
    sub_008380C0(); // 0x008380C0 x2
    sub_0040F9C0(); // 0x0040F9C0 x2
    sub_0040F960(); // 0x0040F960 x2
    DestroySequenceVector(); // 0x008C69E3
    sub_0061EE60(); // 0x0061EE60
    sub_00837CA0(); // 0x00837CA0
    sub_004188E0(); // 0x004188E0 x12
    sub_006499A0(); // 0x006499A0
    sub_0065FC90(); // 0x0065FC90

// ---- region L_006543B7 (0x006543B7, lift 7863-7988) join
//      preds: L_00654293, L_00654397
//      goto exits: L_006544E4, L_0065451E, L_006545DC, L_006545F2
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBEC
    (void)self->m_0BEC;
//      globals: 0xA177F0 0xA17840 0xA17A98
    (void)g_A177F0; (void)g_A17840; (void)g_A17A98;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0
    sub_008F1BFA(); // 0x008F1BFA x2

// ---- region L_00654547 (0x00654547, lift 7989-7993) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00654549 (0x00654549, lift 7994-8077) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      goto exits: L_00654547, L_00654549, L_0065465B
//      reconstructed below at the structural level.
//      @this ebx fields: +0x628 +0x62C +0x630 +0x634 +0x638 +0x63C
    (void)self->m_0628; (void)self->m_062C; (void)self->m_0630; (void)self->m_0634; (void)self->m_0638; (void)self->m_063C;
//      globals: 0xA176A0 0xA179A8
    (void)g_A176A0; (void)g_A179A8;
//      calls (guest VA order):
    Vec3Subtract(); // 0x00410140
    sub_0040F960(); // 0x0040F960

// ---- region L_0065465B (0x0065465B, lift 8078-8255) join
//      preds: L_00654549, L_006545F2
//      goto exits: L_00654738, L_00654763, L_0065477C, L_0065478D, L_006547A2, L_006547C0, L_006547CF, L_006547EE, L_00654861, L_00654863, L_0065488A, L_006548A1, L_006548AB, L_006548D5, L_006550C5
//      reconstructed below at the structural level.
//      indirect call site(s): 006547DD, 006547EC, 006547F5
//      @this ebx fields: +0x9C +0xEC +0xF0 +0x348 +0x844 +0xBF4
    (void)self->m_009C; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0348; (void)self->m_0844; (void)self->m_0BF4;
//      globals: 0xA17738 0xA17A68 0xA17DA4
    (void)g_A17738; (void)g_A17A68; (void)g_A17DA4;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0 x4
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_0076A420(); // 0x0076A420
    sub_0065E110(); // 0x0065E110

// ---- region L_006548D5 (0x006548D5, lift 8256-8410) join
//      preds: L_00654863, L_006548A1, L_006548AB
//      goto exits: L_0065493B, L_0065497C, L_00654A41, L_00654A9A, L_00654B4A, L_00654D32, L_00654EB8
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C +0xCC +0xFC +0x38C +0x48C +0x810
    (void)self->m_009C; (void)self->m_00CC; (void)self->m_00FC; (void)self->m_038C; (void)self->m_048C; (void)self->m_0810;
//      globals: 0x98CF10 0x99A784 0x9BE4A0 0xA17738
    (void)g_98CF10; (void)g_99A784; (void)g_9BE4A0; (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420
    sub_0076A1C0(); // 0x0076A1C0
    sub_00672660(); // 0x00672660
    sub_00833030(); // 0x00833030
    sub_00668C90(); // 0x00668C90
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    sub_008386E0(); // 0x008386E0 x2
    sub_00690940(); // 0x00690940 x2
    sub_0041D9C0(); // 0x0041D9C0
    sub_00837BC0(); // 0x00837BC0
    sub_008379F0(); // 0x008379F0
    sub_004122B0(); // 0x004122B0
    sub_00617C60(); // 0x00617C60

// ---- region L_00654B4A (0x00654B4A, lift 8411-8571) join
//      preds: L_0065493B, L_0065497C, L_00654A41
//      goto exits: L_00654BC7, L_00654BFD, L_00654C2B, L_00654C2D, L_00654C6B, L_00654D32
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x348 +0x810 +0xBE8
    (void)self->m_00CC; (void)self->m_0348; (void)self->m_0810; (void)self->m_0BE8;
//      globals: 0x992374 0x9BE4A0 0xA177E0 0xA18748 0xEAEEA8
    (void)g_992374; (void)g_9BE4A0; (void)g_A177E0; (void)g_A18748; (void)g_EAEEA8;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90
    sub_00412300(); // 0x00412300
    sub_008388D0(); // 0x008388D0
    ApplyIndexedValue(); // 0x0076B750
    sub_0065F250(); // 0x0065F250
    sub_00433D40(); // 0x00433D40
    sub_00433D20(); // 0x00433D20
    sub_0040F960(); // 0x0040F960

// ---- region L_00654D32 (0x00654D32, lift 8572-8691) join
//      preds: L_006548D5, L_00654C6B
//      goto exits: L_00654DED, L_00654E37, L_00654E5C, L_00654E6D, L_00654EA7
//      reconstructed below at the structural level.
//      indirect call site(s): 00654D3E
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x946774 0xA177E0
    (void)g_946774; (void)g_A177E0;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90 x6

// ---- region L_00654E6D (0x00654E6D, lift 8692-8752) join
//      preds: L_00654E37, L_00654E5C
//      goto exits: L_00654EF1, L_00654EFB, L_00654F01
//      reconstructed below at the structural level.
//      indirect call site(s): 00654EBF
//      globals: 0xA176A0 0xA17740 0xA17AE8
    (void)g_A176A0; (void)g_A17740; (void)g_A17AE8;

// ---- region L_00654F01 (0x00654F01, lift 8753-8834) join
//      preds: L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//      goto exits: L_00654F8F, L_00654FA8, L_00655029, L_00655042
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xFC +0x100
    (void)self->m_00CC; (void)self->m_00FC; (void)self->m_0100;
//      calls (guest VA order):
    sub_00658EB0(); // 0x00658EB0 x2
    sub_004188E0(); // 0x004188E0 x2
    sub_004C1920(); // 0x004C1920 x2
    sub_004C1B30(); // 0x004C1B30 x2
    sub_0041D9C0(); // 0x0041D9C0 x2

// ---- region L_00655042 (0x00655042, lift 8835-9028) join
//      preds: L_00654F01, L_00654FA8
//      goto exits: L_00655068, L_0065506B, L_0065508F, L_006550B0, L_006550B2, L_00655100, L_0065510A, L_0065513C, L_00655183, L_00655185, L_0065519A, L_006551B5, L_006551B7, L_006551CC, L_006551F6, L_00655206, L_00655221, L_00655223, L_00655235, L_00655250 ...
//      reconstructed below at the structural level.
//      indirect call site(s): 006550E4, 006550FE, 0065512E
//      @this ebx fields: +0xD0 +0x34C +0x810 +0x848 +0x85C +0x9E4 +0xC1C
    (void)self->m_00D0; (void)self->m_034C; (void)self->m_0810; (void)self->m_0848; (void)self->m_085C; (void)self->m_09E4;
    (void)self->m_0C1C;
//      globals: 0xA176A0
    (void)g_A176A0;
//      calls (guest VA order):
    sub_00642B30(); // 0x00642B30
    sub_00642870(); // 0x00642870

// ---- region L_00655272 (0x00655272, lift 9029-9030) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00655274 (0x00655274, lift 9031-9032) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0065527B (0x0065527B, lift 9033-9158) join
//      preds: L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
//      goto exits: L_006552A9, L_00655312, L_0065532E, L_0065534A, L_0065537F, L_006553B4, L_006553B6
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0xEC +0xF0 +0x890 +0x894 +0x898 +0xC3C +0xC78
    (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0890; (void)self->m_0894; (void)self->m_0898;
    (void)self->m_0C3C; (void)self->m_0C78;
//      calls (guest VA order):
    sub_0064BBF0(); // 0x0064BBF0
    DispatchListNodes(); // 0x00677210
    sub_0066EB40(); // 0x0066EB40
    sub_0066EC40(); // 0x0066EC40
    sub_0066ED70(); // 0x0066ED70
    sub_00671940(); // 0x00671940
    sub_00405B40(); // 0x00405B40
    sub_008C68A1(); // 0x008C68A1

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 9075 lines, 517 labels; @branches 431, @indirect 20.
// ABI: ret 0xC (3 stack dwords), 2 guest argument dword(s) beside the object.
// Frame: no prologue - this is a mid-body entry point; it runs on the frame of the caller-side path and returns through the shared epilogue.
// Family: one of the 20 entries into the shared car body that ends at 0x00655400 (same code, different entry states).
// First join/state head: L_0064FCB3 (lift line 141).
// Loop heads (labels with a back edge): 24: L_0065049F, L_0065055A, L_00650879, L_00650907, L_00650B50, L_0065120E, L_00651210, L_0065144E, L_00651458, L_00652666, L_00652668, L_00652A33 ...
// Exit: 006553E7.
//
// @lift 0064FBF5
// @this ebx
// @class clMakeCarBaseGiant
// @branches 431
// @indirect 20
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_0064FCB3 (0x0064FCB3): <- L_0064FC49, L_0064FC7B
//   L_0064FD21 (0x0064FD21): <- L_0064FCE5, L_0064FD10
//   L_00650239 (0x00650239): <- L_006501CA, L_00650228
//   L_00650280 (0x00650280): <- L_00650239, L_00650271
//   L_00650331 (0x00650331): <- L_006502FB, L_00650316
//   L_006503AC (0x006503AC): <- L_0065034A, L_00650376
//   L_00650408 (0x00650408): <- L_006503DE, L_006503FC
//   L_0065049F (0x0065049F): <- L_006504F3  [loop back: L_006504F3]
//   L_0065055A (0x0065055A): <- L_0065058C  [loop back: L_0065058C]
//   L_006506E5 (0x006506E5): <- L_006506B5, L_006506D6
//   L_00650758 (0x00650758): <- L_00650728, L_0065074B
//   L_00650795 (0x00650795): <- L_00650758, L_00650786
//   L_006507D1 (0x006507D1): <- L_00650795, L_006507B6
//   L_00650858 (0x00650858): <- L_00650808, L_0065084B
//   L_00650879 (0x00650879): <- L_00650879  [loop back: L_00650879]
//   L_00650907 (0x00650907): <- L_0065093B  [loop back: L_0065093B]
//   L_00650947 (0x00650947): <- L_006508D3, L_00650907, L_0065091C
//   L_006509F2 (0x006509F2): <- L_006509AC, L_006509D9
//   L_00650B50 (0x00650B50): <- L_00650B50  [loop back: L_00650B50]
//   L_00650D53 (0x00650D53): <- L_00650B67, L_00650D40
//   L_00650F58 (0x00650F58): <- L_00650F28, L_00650F3F
//   L_00650F9F (0x00650F9F): <- L_00650F58, L_00650F8C
//   L_00650FEC (0x00650FEC): <- L_00650F9F, L_00650FD1
//   L_006511F7 (0x006511F7): <- L_006511BB, L_006511E4
//   L_0065120E (0x0065120E): <- L_00651237  [loop back: L_00651237]
//   L_00651210 (0x00651210): <- L_00651237  [loop back: L_00651237]
//   L_00651265 (0x00651265): <- L_00651210, L_00651246
//   L_00651317 (0x00651317): <- L_00651265, L_00651300
//   L_006513F9 (0x006513F9): <- L_006513AC, L_006513DC
//   L_006513FD (0x006513FD): <- L_006513AC, L_006513DC
//   L_0065144E (0x0065144E): <- L_006514A6  [loop back: L_006514A6]
//   L_00651458 (0x00651458): <- L_006513FD, L_006514A6  [loop back: L_006514A6]
//   L_00651559 (0x00651559): <- L_00651526, L_00651542
//   L_00651561 (0x00651561): <- L_006514C5, L_006514F4
//   L_0065156F (0x0065156F): <- L_00651491, L_00651514
//   L_00652342 (0x00652342): <- L_00652235, L_00652297, L_006522A9
//   L_0065241D (0x0065241D): <- L_0065239B, L_006523DB
//   L_00652465 (0x00652465): <- L_0065241D, L_0065244A
//   L_00652556 (0x00652556): <- L_00652488, L_00652517, L_0065253E
//   L_0065261A (0x0065261A): <- L_006525B1, L_00652601
//   L_00652666 (0x00652666): <- L_00652697  [loop back: L_00652697]
//   L_00652668 (0x00652668): <- L_00652697  [loop back: L_00652697]
//   L_00652826 (0x00652826): <- L_006527DD, L_0065280E
//   L_0065295A (0x0065295A): <- L_00652913, L_0065294B
//   L_006529B1 (0x006529B1): <- L_0065295A, L_0065298F
//   L_006529B3 (0x006529B3): <- L_006528A0, L_006528F4, L_0065299B
//   L_00652A33 (0x00652A33): <- L_006529E0, L_00652AC2  [loop back: L_00652AC2]
//   L_00652BCB (0x00652BCB): <- L_00652A72, L_00652AE4, L_00652B34
//   L_00652C13 (0x00652C13): <- L_00652BCB, L_00652C02
//   L_00652C67 (0x00652C67): <- L_00652C13, L_00652C50
//   L_00652CBB (0x00652CBB): <- L_00652CF2  [loop back: L_00652CF2]
//   L_00652CBD (0x00652CBD): <- L_00652C67, L_00652C93, L_00652CF2  [loop back: L_00652CF2]
//   L_00652D12 (0x00652D12): <- L_00652CBD, L_00652D01
//   L_00652D61 (0x00652D61): <- L_00652D8F  [loop back: L_00652D8F]
//   L_00652D63 (0x00652D63): <- L_00652D8F  [loop back: L_00652D8F]
//   L_00652E7D (0x00652E7D): <- L_00652E3B, L_00652E66
//   L_00652F50 (0x00652F50): <- L_0065302B  [loop back: L_0065302B]
//   L_00652F52 (0x00652F52): <- L_0065302B  [loop back: L_0065302B]
//   L_00652F6A (0x00652F6A): <- L_00652EC0, L_00652F0C
//   L_00653079 (0x00653079): <- L_00652F6A, L_00653041, L_0065305E
//   L_0065315A (0x0065315A): <- L_00653079, L_006530C8, L_00653145
//   L_006531D5 (0x006531D5): <- L_006531AD, L_006531BB
//   L_006531F7 (0x006531F7): <- L_00653229  [loop back: L_00653229]
//   L_006532DA (0x006532DA): <- L_00653262, L_00653288, L_006532C2
//   L_006532E0 (0x006532E0): <- L_006531F7, L_00653262, L_00653288
//   L_00653331 (0x00653331): <- L_006532E0, L_006532F9, L_00653316
//   L_0065342B (0x0065342B): <- L_006533E1, L_0065341C
//   L_006534FA (0x006534FA): <- L_006534C5, L_006534E5
//   L_0065355B (0x0065355B): <- L_00653510, L_00653548
//   L_00653583 (0x00653583): <- L_00651936, L_006519F7, L_00651A1B
//   L_0065367A (0x0065367A): <- L_0065362B, L_00653765  [loop back: L_00653765]
//   L_006537BB (0x006537BB): <- L_00653733, L_00653781
//   L_006537F3 (0x006537F3): <- L_006537BB, L_006537E6
//   L_00653854 (0x00653854): <- L_006537F3, L_00653847
//   L_006538A4 (0x006538A4): <- L_00653865, L_006538CF  [loop back: L_006538CF]
//   L_00653917 (0x00653917): <- L_006538D7, L_006538FE
//   L_00653985 (0x00653985): <- L_0065395B, L_00653978
//   L_006539A2 (0x006539A2): <- L_006539AC  [loop back: L_006539AC]
//   L_006539CB (0x006539CB): <- L_0065367A, L_006536BC, L_006539C5
//   L_006539E5 (0x006539E5): <- L_006539A2, L_006539AC
//   L_00653BC5 (0x00653BC5): <- L_00653AE4, L_00653BB4
//   L_00653BD5 (0x00653BD5): <- L_006516BD, L_006517A0, L_006517C2
//   L_006543B7 (0x006543B7): <- L_00654293, L_00654397
//   L_00654547 (0x00654547): <- L_006545DC  [loop back: L_006545DC]
//   L_00654549 (0x00654549): <- L_006545DC  [loop back: L_006545DC]
//   L_0065465B (0x0065465B): <- L_00654549, L_006545F2
//   L_006548D5 (0x006548D5): <- L_00654863, L_006548A1, L_006548AB
//   L_00654B4A (0x00654B4A): <- L_0065493B, L_0065497C, L_00654A41
//   L_00654D32 (0x00654D32): <- L_006548D5, L_00654C6B
//   L_00654E6D (0x00654E6D): <- L_00654E37, L_00654E5C
//   L_00654F01 (0x00654F01): <- L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//   L_00655042 (0x00655042): <- L_00654F01, L_00654FA8
//   L_00655272 (0x00655272): <- L_00655235, L_00655250, L_0065525E
//   L_00655274 (0x00655274): <- L_00655235, L_00655250, L_0065525E
//   L_0065527B (0x0065527B): <- L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
// ===== loops (head, back edges, span of the loop region) ===================
//   L_0065049F (0x0065049F): head line 779, back from L_006504F3, span 779-814
//   L_0065055A (0x0065055A): head line 855, back from L_0065058C, span 855-887
//   L_00650879 (0x00650879): head line 1338, back from L_00650879, span 1338-1338
//   L_00650907 (0x00650907): head line 1410, back from L_0065093B, span 1410-1444
//   L_00650B50 (0x00650B50): head line 1694, back from L_00650B50, span 1694-1694
//   L_0065120E (0x0065120E): head line 2278, back from L_00651237, span 2278-2307
//   L_00651210 (0x00651210): head line 2284, back from L_00651237, span 2284-2307
//   L_0065144E (0x0065144E): head line 2566, back from L_006514A6, span 2566-2611
//   L_00651458 (0x00651458): head line 2568, back from L_006514A6, span 2568-2611
//   L_00652666 (0x00652666): head line 4165, back from L_00652697, span 4165-4194
//   L_00652668 (0x00652668): head line 4171, back from L_00652697, span 4171-4194
//   L_00652A33 (0x00652A33): head line 4791, back from L_00652AC2, span 4791-4865
//   L_00652CBB (0x00652CBB): head line 5183, back from L_00652CF2, span 5183-5217
//   L_00652CBD (0x00652CBD): head line 5189, back from L_00652CF2, span 5189-5217
//   L_00652D61 (0x00652D61): head line 5293, back from L_00652D8F, span 5293-5327
//   L_00652D63 (0x00652D63): head line 5298, back from L_00652D8F, span 5298-5327
//   L_00652F50 (0x00652F50): head line 5564, back from L_0065302B, span 5564-5640
//   L_00652F52 (0x00652F52): head line 5570, back from L_0065302B, span 5570-5640
//   L_006531F7 (0x006531F7): head line 5887, back from L_00653229, span 5887-5909
//   L_0065367A (0x0065367A): head line 6487, back from L_00653765, span 6487-6617
//   L_006538A4 (0x006538A4): head line 6859, back from L_006538CF, span 6859-6888
//   L_006539A2 (0x006539A2): head line 7037, back from L_006539AC, span 7037-7044
//   L_00654547 (0x00654547): head line 7906, back from L_006545DC, span 7906-7951
//   L_00654549 (0x00654549): head line 7911, back from L_006545DC, span 7911-7951
uint32_t SharedCarBodyEntry_0064FBF5(clMakeCarBaseGiant *self, ...)
{
    (void)self;
// ---- entry region (0x0064FBF5, lift 1-140)
//      goto exits: L_0064FC1E, L_0064FC2A, L_0064FC49, L_0064FC6A, L_0064FC7B, L_0064FC94, L_0064FCA7, L_0064FCB3
//      reconstructed below at the structural level.
//      globals: 0xA17CD8 0xA17F00
    (void)g_A17CD8; (void)g_A17F00;

// ---- region L_0064FCB3 (0x0064FCB3, first insn 0x0064FCB5, lift 141-242) join
//      preds: L_0064FC49, L_0064FC7B
//      goto exits: L_0064FCD0, L_0064FCE1, L_0064FCE3, L_0064FCE5, L_0064FD10, L_0064FD1F, L_0064FD21
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0064FD21 (0x0064FD21, lift 243-486) join
//      preds: L_0064FCE5, L_0064FD10
//      goto exits: L_0064FD61, L_0064FD63, L_0064FD8F, L_00650039, L_00650078, L_00650088, L_00650120, L_00650144, L_00650188, L_00650198, L_006501CA, L_00650228, L_00650239, L_00651057
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xEC +0xF0 +0x3A4 +0x848 +0x854 +0x858 +0x85C +0xBEC +0xBF4
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_03A4; (void)self->m_0848;
    (void)self->m_0854; (void)self->m_0858; (void)self->m_085C; (void)self->m_0BEC; (void)self->m_0BF4;
//      globals: 0x992668 0xEAED9C
    (void)g_992668; (void)g_EAED9C;
//      calls (guest VA order):
    sub_0065E010(); // 0x0065E010
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_00658FA0(); // 0x00658FA0
    sub_0065D870(); // 0x0065D870
    sub_00648E60(); // 0x00648E60
    SyncFromGlobal(); // 0x00648B70
    sub_006417F0(); // 0x006417F0
    sub_00642920(); // 0x00642920
    CopyTargetVec3(); // 0x00874140
    sub_00649180(); // 0x00649180
    sub_0064A3D0(); // 0x0064A3D0
    sub_00620AD0(); // 0x00620AD0
    CipowThunk(); // 0x008F1C0C

// ---- region L_00650239 (0x00650239, first insn 0x0065023B, lift 487-538) join
//      preds: L_006501CA, L_00650228
//      goto exits: L_00650271, L_00650280
//      reconstructed below at the structural level.
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C

// ---- region L_00650280 (0x00650280, lift 539-597) join
//      preds: L_00650239, L_00650271
//      goto exits: L_006502FB, L_00650316, L_00650331
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x94677C 0x996C30 0xA17740
    (void)g_94677C; (void)g_996C30; (void)g_A17740;

// ---- region L_00650331 (0x00650331, lift 598-671) join
//      preds: L_006502FB, L_00650316
//      goto exits: L_0065034A, L_00650376, L_006503A8, L_006503AA, L_006503AC
//      reconstructed below at the structural level.
//      @this ebx fields: +0x814
    (void)self->m_0814;
//      globals: 0x992264 0xA176D8
    (void)g_992264; (void)g_A176D8;

// ---- region L_006503AC (0x006503AC, lift 672-717) join
//      preds: L_0065034A, L_00650376
//      goto exits: L_006503D4, L_006503DE, L_006503FC, L_00650406, L_00650408
//      reconstructed below at the structural level.
//      @this ebx fields: +0x810
    (void)self->m_0810;
//      globals: 0xA17738
    (void)g_A17738;

// ---- region L_00650408 (0x00650408, lift 718-778) join
//      preds: L_006503DE, L_006503FC
//      goto exits: L_00650437, L_0065043A, L_0065048E, L_0065049D, L_006504F3
//      reconstructed below at the structural level.
//      indirect call site(s): 00650424, 0065043A
//      @this ebx fields: +0x484 +0xAEC
    (void)self->m_0484; (void)self->m_0AEC;
//      globals: 0xA17748 0xA178C0 0xA179B0
    (void)g_A17748; (void)g_A178C0; (void)g_A179B0;
//      calls (guest VA order):
    __ftol2(); // 0x008F1A20

// ---- region L_0065049F (0x0065049F, lift 779-854) LOOP HEAD (back edge from L_006504F3)
//      preds: L_006504F3
//      goto exits: L_0065049F, L_006504D5, L_006504FC, L_006504FF, L_00650556, L_00650588, L_0065058C
//      reconstructed below at the structural level.
//      indirect call site(s): 006504BB, 006504E8
//      @this ebx fields: +0xAEC +0xAED +0xC44
    (void)self->m_0AEC; (void)self->m_0AED; (void)self->m_0C44;
//      globals: 0xA178C0 0xA179B0
    (void)g_A178C0; (void)g_A179B0;
//      calls (guest VA order):
    CarIdToIndex(); // 0x00672B00
    GetCarTableEntry(); // 0x00625970
    __ftol2(); // 0x008F1A20

// ---- region L_0065055A (0x0065055A, lift 855-1066) LOOP HEAD (back edge from L_0065058C)
//      preds: L_0065058C
//      goto exits: L_0065055A, L_00650595, L_00650598, L_006505DB, L_00650623, L_00650626, L_00650667, L_00650669, L_0065066D, L_00650687, L_0065068C, L_006506AA, L_006506B5, L_006506D6, L_006506E5
//      reconstructed below at the structural level.
//      indirect call site(s): 00650572, 0065057D, 0065060D, 00650618
//      @this ebx fields: +0xCC +0x848 +0x85C +0xAED
    (void)self->m_00CC; (void)self->m_0848; (void)self->m_085C; (void)self->m_0AED;
//      globals: 0xA17880 0xA178C0 0xA17990 0xA179B0
    (void)g_A17880; (void)g_A178C0; (void)g_A17990; (void)g_A179B0;
//      calls (guest VA order):
    __ftol2(); // 0x008F1A20 x2
    helper_clItemObsess_0064B720(); // 0x0064B720 x2

// ---- region L_006506E5 (0x006506E5, lift 1067-1156) join
//      preds: L_006506B5, L_006506D6
//      goto exits: L_00650715, L_00650726, L_00650728, L_0065074B, L_00650758, L_006507EC
//      reconstructed below at the structural level.
//      globals: 0xA176D8 0xA17D60 0xA17F58
    (void)g_A176D8; (void)g_A17D60; (void)g_A17F58;

// ---- region L_00650758 (0x00650758, lift 1157-1204) join
//      preds: L_00650728, L_0065074B
//      goto exits: L_00650786, L_00650795
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650795 (0x00650795, lift 1205-1247) join
//      preds: L_00650758, L_00650786
//      goto exits: L_006507B6, L_006507CF, L_006507D1
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006507D1 (0x006507D1, lift 1248-1321) join
//      preds: L_00650795, L_006507B6
//      goto exits: L_00650808, L_0065084B, L_00650858
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA17738 0xA177E0
    (void)g_A17738; (void)g_A177E0;

// ---- region L_00650858 (0x00650858, lift 1322-1337) join
//      preds: L_00650808, L_0065084B
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBF4
    (void)self->m_0BF4;
//      globals: 0x996C70
    (void)g_996C70;

// ---- region L_00650879 (0x00650879, lift 1338-1409) LOOP HEAD (back edge from L_00650879)
//      preds: L_00650879
//      goto exits: L_00650879, L_0065088A, L_006508A5, L_006508D3, L_006508FF, L_0065091C, L_00650947
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C
    (void)self->m_048C;
//      globals: 0x996C74 0x996CDC 0xA17C30 0xA187B0 0xEAEF50
    (void)g_996C74; (void)g_996CDC; (void)g_A17C30; (void)g_A187B0; (void)g_EAEF50;

// ---- region L_00650907 (0x00650907, lift 1410-1456) LOOP HEAD (back edge from L_0065093B)
//      preds: L_0065093B
//      goto exits: L_00650907, L_0065093B, L_00650945, L_00650947
//      reconstructed below at the structural level.
//      globals: 0x99265C 0xA17F40
    (void)g_99265C; (void)g_A17F40;

// ---- region L_00650947 (0x00650947, lift 1457-1579) join
//      preds: L_006508D3, L_00650907, L_0065091C
//      goto exits: L_00650986, L_00650988, L_006509A6, L_006509A8, L_006509AA, L_006509AC, L_006509D9, L_006509F0, L_006509F2
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x996C30 0xA17740
    (void)g_94677C; (void)g_996C30; (void)g_A17740;

// ---- region L_006509F2 (0x006509F2, lift 1580-1693) join
//      preds: L_006509AC, L_006509D9
//      goto exits: L_00650A18, L_00650A29, L_00650A2B, L_00650AB1, L_00650AB3, L_00650AE1, L_00650B02, L_00650B67, L_00651002
//      reconstructed below at the structural level.
//      indirect call site(s): 00650AD9
//      @this ebx fields: +0xCC +0xEC +0xF0 +0x810 +0x848
    (void)self->m_00CC; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0810; (void)self->m_0848;
//      globals: 0x64ED00 0xEAEDF4 0xEAEF40
    (void)g_64ED00; (void)g_EAEDF4; (void)g_EAEF40;
//      calls (guest VA order):
    sub_0087CB40(); // 0x0087CB40

// ---- region L_00650B50 (0x00650B50, lift 1694-1837) LOOP HEAD (back edge from L_00650B50)
//      preds: L_00650B50
//      goto exits: L_00650B50, L_00650D40, L_00650D51, L_00650D53, L_00650EB0
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x46D
    (void)self->m_00CC; (void)self->m_046D;
//      globals: 0xA177D8 0xA17868
    (void)g_A177D8; (void)g_A17868;
//      calls (guest VA order):
    sub_0087CB40(); // 0x0087CB40

// ---- region L_00650D53 (0x00650D53, lift 1838-2015) join
//      preds: L_00650B67, L_00650D40
//      goto exits: L_00650EB2, L_00650EDB, L_00650EDD, L_00650EE9, L_00650EEC, L_00650F11, L_00650F26, L_00650F28, L_00650F3F, L_00650F58
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0x390 +0x810 +0x910 +0x914 +0x918 +0x950 +0x954 +0x958
    (void)self->m_00D0; (void)self->m_0390; (void)self->m_0810; (void)self->m_0910; (void)self->m_0914; (void)self->m_0918;
    (void)self->m_0950; (void)self->m_0954; (void)self->m_0958;
//      globals: 0xEAEDA0
    (void)g_EAEDA0;
//      calls (guest VA order):
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    StoreSubValue(); // 0x00676BF0

// ---- region L_00650F58 (0x00650F58, lift 2016-2051) join
//      preds: L_00650F28, L_00650F3F
//      goto exits: L_00650F8C, L_00650F9F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650F9F (0x00650F9F, lift 2052-2091) join
//      preds: L_00650F58, L_00650F8C
//      goto exits: L_00650FD1, L_00650FEA, L_00650FEC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650FEC (0x00650FEC, lift 2092-2260) join
//      preds: L_00650F9F, L_00650FD1
//      goto exits: L_00651022, L_0065104A, L_00651088, L_00651099, L_006510B6, L_006511BB, L_006511E4, L_006511F7, L_006517D9, L_00653BE7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xAAC +0xBF0
    (void)self->m_00CC; (void)self->m_0AAC; (void)self->m_0BF0;
//      globals: 0xA5C384 0xEAED9C 0xEAFF00 0xEAFF44
    (void)g_A5C384; (void)g_EAED9C; (void)g_EAFF00; (void)g_EAFF44;
//      calls (guest VA order):
    ResetTransformFloats(); // 0x00881BB0
    ForwardFloatToSlot1(); // 0x0065DF70
    sub_00633E70(); // 0x00633E70
    sub_0065B120(); // 0x0065B120
    clCarActDamageInSky__update(); // 0x00648AB0 x2
    clMakeCarBase__test_lock_bits(); // 0x00655410
    AbsFloat(); // 0x0041F220
    CipowThunk(); // 0x008F1C0C

// ---- region L_006511F7 (0x006511F7, lift 2261-2277) join
//      preds: L_006511BB, L_006511E4
//      goto exits: L_00651237
//      reconstructed below at the structural level.
//      globals: 0xA177F0
    (void)g_A177F0;

// ---- region L_0065120E (0x0065120E, lift 2278-2283) LOOP HEAD (back edge from L_00651237)
//      preds: L_00651237
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651210 (0x00651210, lift 2284-2338) LOOP HEAD (back edge from L_00651237)
//      preds: L_00651237
//      goto exits: L_0065120E, L_00651210, L_00651246, L_0065125B, L_00651265
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651265 (0x00651265, lift 2339-2418) join
//      preds: L_00651210, L_00651246
//      goto exits: L_00651300, L_00651315, L_00651317
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0x992668
    (void)g_992668;
//      calls (guest VA order):
    sub_0040FA40(); // 0x0040FA40 x2

// ---- region L_00651317 (0x00651317, lift 2419-2529) join
//      preds: L_00651265, L_00651300
//      goto exits: L_00651348, L_00651357, L_006513AC, L_006513DC, L_006513F9, L_006513FD
//      reconstructed below at the structural level.
//      indirect call site(s): 00651385, 006513A2
//      globals: 0x9434CC 0x943658 0x9BE4A0 0xA102E0 0xA10334 0xA17D20 0xA18208
    (void)g_9434CC; (void)g_943658; (void)g_9BE4A0; (void)g_A102E0; (void)g_A10334; (void)g_A17D20; (void)g_A18208;
//      calls (guest VA order):
    sub_00412300(); // 0x00412300
    sub_008F1BD6(); // 0x008F1BD6 x2

// ---- region L_006513F9 (0x006513F9, lift 2530-2537) join
//      preds: L_006513AC, L_006513DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006513FD (0x006513FD, lift 2538-2565) join
//      preds: L_006513AC, L_006513DC
//      goto exits: L_00651458, L_006514A6
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;
//      globals: 0xA17C60 0xA17F10
    (void)g_A17C60; (void)g_A17F10;
//      calls (guest VA order):
    sub_008F1C06(); // 0x008F1C06

// ---- region L_0065144E (0x0065144E, lift 2566-2567) LOOP HEAD (back edge from L_006514A6)
//      preds: L_006514A6
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;

// ---- region L_00651458 (0x00651458, lift 2568-2714) join LOOP HEAD (back edge from L_006514A6)
//      preds: L_006513FD, L_006514A6
//      goto exits: L_0065144E, L_00651458, L_00651491, L_006514C5, L_006514F1, L_006514F4, L_006514FE, L_00651514, L_00651526, L_00651542, L_00651559, L_00651561, L_0065156F
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;
//      globals: 0x9915B4 0xA17A50 0xA18480
    (void)g_9915B4; (void)g_A17A50; (void)g_A18480;

// ---- region L_00651559 (0x00651559, lift 2715-2720) join
//      preds: L_00651526, L_00651542
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651561 (0x00651561, lift 2721-2730) join
//      preds: L_006514C5, L_006514F4
//      reconstructed below at the structural level.
//      globals: 0xA17740
    (void)g_A17740;

// ---- region L_0065156F (0x0065156F, lift 2731-3765) join
//      preds: L_00651491, L_00651514
//      goto exits: L_00651662, L_00651664, L_006516BB, L_006516BD, L_006517A0, L_006517C2, L_00651862, L_006518CF, L_00651902, L_00651906, L_0065191C, L_0065192C, L_00651932, L_00651936, L_006519F7, L_00651A1B, L_00651A32, L_006521AD, L_006521B3, L_006521F4 ...
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x3E0 +0x5E8 +0x5EC +0x5F0 +0x608 +0x60C +0x610
    (void)self->m_00CC; (void)self->m_03E0; (void)self->m_05E8; (void)self->m_05EC; (void)self->m_05F0; (void)self->m_0608;
    (void)self->m_060C; (void)self->m_0610;
//      globals: 0x94677C 0x946784 0x94679C 0x948D5C 0x98BCBC 0x98BCD8 0x98BEE8 0x98C624 0x990F70 0x992374 0x99265C 0x9BE4A0 0xA176A0 0xA176E0 0xA17740 0xA17748 0xA17788 0xA177D8 0xA177F0 0xA178D0 0xA17C60 0xA17CD8 0xA17E10 0xA17EA8 0xA17F40 0xA18708 0xA18790 0xA18798 0xA8CFE4 0xEAED9C 0xEB8FA4 0xEB8FA8
    (void)g_94677C; (void)g_946784; (void)g_94679C; (void)g_948D5C; (void)g_98BCBC; (void)g_98BCD8; (void)g_98BEE8; (void)g_98C624; (void)g_990F70; (void)g_992374; (void)g_99265C; (void)g_9BE4A0; (void)g_A176A0; (void)g_A176E0; (void)g_A17740; (void)g_A17748; (void)g_A17788; (void)g_A177D8; (void)g_A177F0; (void)g_A178D0; (void)g_A17C60; (void)g_A17CD8; (void)g_A17E10; (void)g_A17EA8; (void)g_A17F40; (void)g_A18708; (void)g_A18790; (void)g_A18798; (void)g_A8CFE4; (void)g_EAED9C; (void)g_EB8FA4; (void)g_EB8FA8;
//      calls (guest VA order):
    sub_00833030(); // 0x00833030 x2
    CipowThunk(); // 0x008F1C0C x6
    sub_0040FA40(); // 0x0040FA40 x2
    sub_00874130(); // 0x00874130
    sub_00838840(); // 0x00838840 x2
    CarScaleRatio(); // 0x00873EC0

// ---- region L_00652342 (0x00652342, lift 3766-3878) join
//      preds: L_00652235, L_00652297, L_006522A9
//      goto exits: L_0065239B, L_006523C0, L_006523DB, L_006523F2, L_0065241D
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA177F0 0xA17AD8
    (void)g_A177F0; (void)g_A17AD8;
//      calls (guest VA order):
    CarScaleRatio(); // 0x00873EC0

// ---- region L_0065241D (0x0065241D, lift 3879-3929) join
//      preds: L_0065239B, L_006523DB
//      goto exits: L_0065244A, L_0065245F, L_00652465
//      reconstructed below at the structural level.
//      globals: 0x98BCD8
    (void)g_98BCD8;

// ---- region L_00652465 (0x00652465, lift 3930-4023) join
//      preds: L_0065241D, L_0065244A
//      goto exits: L_00652488, L_00652517, L_0065253E, L_00652554, L_00652556
//      reconstructed below at the structural level.
//      @this ebx fields: +0x46D
    (void)self->m_046D;
//      globals: 0x948D5C 0x992374 0xA17840 0xA17F30
    (void)g_948D5C; (void)g_992374; (void)g_A17840; (void)g_A17F30;

// ---- region L_00652556 (0x00652556, lift 4024-4121) join
//      preds: L_00652488, L_00652517, L_0065253E
//      goto exits: L_00652573, L_0065257F, L_006525A6, L_006525B1, L_00652601, L_00652618, L_0065261A
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0xEAEE80
    (void)g_EAEE80;
//      calls (guest VA order):
    EntryForValue(); // 0x00431240 x2

// ---- region L_0065261A (0x0065261A, lift 4122-4164) join
//      preds: L_006525B1, L_00652601
//      goto exits: L_00652637, L_00652697
//      reconstructed below at the structural level.
//      globals: 0xA17988 0xA17C68
    (void)g_A17988; (void)g_A17C68;

// ---- region L_00652666 (0x00652666, lift 4165-4170) LOOP HEAD (back edge from L_00652697)
//      preds: L_00652697
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652668 (0x00652668, lift 4171-4401) LOOP HEAD (back edge from L_00652697)
//      preds: L_00652697
//      goto exits: L_00652666, L_00652668, L_006526A6, L_006526A8, L_00652709, L_0065271C, L_0065271E, L_00652724, L_0065275B, L_00652763, L_00652771, L_006527CB, L_006527CD, L_006527DD, L_0065280E, L_00652824, L_00652826
//      reconstructed below at the structural level.
//      @this ebx fields: +0x810
    (void)self->m_0810;
//      globals: 0x94677C 0x98BCD8 0x99265C 0xA17740 0xA18788
    (void)g_94677C; (void)g_98BCD8; (void)g_99265C; (void)g_A17740; (void)g_A18788;

// ---- region L_00652826 (0x00652826, lift 4402-4616) join
//      preds: L_006527DD, L_0065280E
//      goto exits: L_00652839, L_00652845, L_0065289A, L_0065289C, L_006528A0, L_006528E3, L_006528F4, L_00652907, L_00652913, L_0065294B, L_00652958, L_0065295A, L_0065299B, L_006529A5, L_006529B3
//      reconstructed below at the structural level.
//      @this ebx fields: +0x464
    (void)self->m_0464;
//      globals: 0x98BCBC 0x99265C 0xA176A0 0xA177F0
    (void)g_98BCBC; (void)g_99265C; (void)g_A176A0; (void)g_A177F0;

// ---- region L_0065295A (0x0065295A, lift 4617-4708) join
//      preds: L_00652913, L_0065294B
//      goto exits: L_0065297E, L_0065298F, L_006529AB, L_006529AF, L_006529B1, L_006529B3
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006529B1 (0x006529B1, first insn 0x0064FBF5, lift 4709-4714) join
//      preds: L_0065295A, L_0065298F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006529B3 (0x006529B3, lift 4715-4790) join
//      preds: L_006528A0, L_006528F4, L_0065299B
//      goto exits: L_006529E0, L_006529FF, L_00652A16, L_00652A33, L_00652AAD, L_00652F0C
//      reconstructed below at the structural level.
//      globals: 0xA177E0
    (void)g_A177E0;

// ---- region L_00652A33 (0x00652A33, lift 4791-5018) join LOOP HEAD (back edge from L_00652AC2)
//      preds: L_006529E0, L_00652AC2
//      goto exits: L_00652A33, L_00652A72, L_00652AC2, L_00652AD1, L_00652AE4, L_00652B21, L_00652B34, L_00652B5F, L_00652B74, L_00652BAD, L_00652BAF, L_00652BCB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x464
    (void)self->m_0464;
//      globals: 0xA177F0 0xA17CE8
    (void)g_A177F0; (void)g_A17CE8;
//      calls (guest VA order):
    sub_008F1C06(); // 0x008F1C06 x3

// ---- region L_00652BCB (0x00652BCB, lift 5019-5072) join
//      preds: L_00652A72, L_00652AE4, L_00652B34
//      goto exits: L_00652C02, L_00652C11, L_00652C13
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652C13 (0x00652C13, lift 5073-5122) join
//      preds: L_00652BCB, L_00652C02
//      goto exits: L_00652C50, L_00652C65, L_00652C67
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA17880 0xA17898
    (void)g_A17880; (void)g_A17898;

// ---- region L_00652C67 (0x00652C67, lift 5123-5182) join
//      preds: L_00652C13, L_00652C50
//      goto exits: L_00652C93, L_00652CA4, L_00652CBD, L_00652CF2
//      reconstructed below at the structural level.
//      globals: 0xA177D8 0xA17868
    (void)g_A177D8; (void)g_A17868;

// ---- region L_00652CBB (0x00652CBB, lift 5183-5188) LOOP HEAD (back edge from L_00652CF2)
//      preds: L_00652CF2
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652CBD (0x00652CBD, lift 5189-5254) join LOOP HEAD (back edge from L_00652CF2)
//      preds: L_00652C67, L_00652C93, L_00652CF2
//      goto exits: L_00652CBB, L_00652CBD, L_00652D01, L_00652D10, L_00652D12
//      reconstructed below at the structural level.
//      globals: 0xA17A50 0xA17F10 0xA18230
    (void)g_A17A50; (void)g_A17F10; (void)g_A18230;

// ---- region L_00652D12 (0x00652D12, lift 5255-5292) join
//      preds: L_00652CBD, L_00652D01
//      goto exits: L_00652D8F
//      reconstructed below at the structural level.
//      globals: 0xA176E0 0xA17E48
    (void)g_A176E0; (void)g_A17E48;
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C

// ---- region L_00652D61 (0x00652D61, lift 5293-5297) LOOP HEAD (back edge from L_00652D8F)
//      preds: L_00652D8F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652D63 (0x00652D63, lift 5298-5473) LOOP HEAD (back edge from L_00652D8F)
//      preds: L_00652D8F
//      goto exits: L_00652D61, L_00652D63, L_00652D9E, L_00652DA0, L_00652E12, L_00652E14, L_00652E37, L_00652E3B, L_00652E66, L_00652E7B, L_00652E7D
//      reconstructed below at the structural level.
//      globals: 0x98BE38 0xA176E0 0xA17A50 0xA17CD8 0xA18230
    (void)g_98BE38; (void)g_A176E0; (void)g_A17A50; (void)g_A17CD8; (void)g_A18230;
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C x2

// ---- region L_00652E7D (0x00652E7D, lift 5474-5563) join
//      preds: L_00652E3B, L_00652E66
//      goto exits: L_00652EC0, L_00652F6A, L_0065302B
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x464
    (void)self->m_00CC; (void)self->m_0464;
//      globals: 0xA176A0 0xA176E0 0xA177D8
    (void)g_A176A0; (void)g_A176E0; (void)g_A177D8;
//      calls (guest VA order):
    sub_0040F960(); // 0x0040F960
    sub_0040F9C0(); // 0x0040F9C0
    CipowThunk(); // 0x008F1C0C

// ---- region L_00652F50 (0x00652F50, lift 5564-5569) LOOP HEAD (back edge from L_0065302B)
//      preds: L_0065302B
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652F52 (0x00652F52, lift 5570-5579) LOOP HEAD (back edge from L_0065302B)
//      preds: L_0065302B
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652F6A (0x00652F6A, lift 5580-5672) join
//      preds: L_00652EC0, L_00652F0C
//      goto exits: L_00652F50, L_00652F52, L_00653041, L_0065305E, L_00653079, L_006533D5
//      reconstructed below at the structural level.
//      globals: 0xEAED9C 0xEB8FA8
    (void)g_EAED9C; (void)g_EB8FA8;
//      calls (guest VA order):
    IsStateGateOpen(); // 0x0064B6E0

// ---- region L_00653079 (0x00653079, lift 5673-5808) join
//      preds: L_00652F6A, L_00653041, L_0065305E
//      goto exits: L_006530C8, L_006530FC, L_0065310F, L_0065312A, L_0065313B, L_00653145, L_00653158, L_0065315A
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C
    (void)self->m_009C;
//      globals: 0xA176D8 0xA177F0
    (void)g_A176D8; (void)g_A177F0;

// ---- region L_0065315A (0x0065315A, lift 5809-5866) join
//      preds: L_00653079, L_006530C8, L_00653145
//      goto exits: L_00653175, L_006531AD, L_006531BB, L_006531C9, L_006531D5, L_006531E1, L_006531E3, L_00653225, L_00653229
//      reconstructed below at the structural level.
//      indirect call site(s): 00653195
//      @this ebx fields: +0xCC
    (void)self->m_00CC;

// ---- region L_006531D5 (0x006531D5, lift 5867-5886) join
//      preds: L_006531AD, L_006531BB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0
    (void)g_A176D0;

// ---- region L_006531F7 (0x006531F7, lift 5887-5967) LOOP HEAD (back edge from L_00653229)
//      preds: L_00653229
//      goto exits: L_006531F7, L_00653262, L_00653288, L_006532B8, L_006532C2, L_006532CB, L_006532DA, L_006532E0
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0 0xA17738 0xA177E0
    (void)g_A176D0; (void)g_A17738; (void)g_A177E0;

// ---- region L_006532DA (0x006532DA, lift 5968-5969) join
//      preds: L_00653262, L_00653288, L_006532C2
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;

// ---- region L_006532E0 (0x006532E0, lift 5970-5994) join
//      preds: L_006531F7, L_00653262, L_00653288
//      goto exits: L_006532F9, L_00653316, L_00653331
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00653331 (0x00653331, lift 5995-6130) join
//      preds: L_006532E0, L_006532F9, L_00653316
//      goto exits: L_00653361, L_0065337C, L_00653389, L_0065338A, L_00653398, L_006533DD, L_006533E1, L_0065341C, L_00653429, L_0065342B, L_00653510
//      reconstructed below at the structural level.
//      @this ebx fields: +0x348 +0x41C +0x810
    (void)self->m_0348; (void)self->m_041C; (void)self->m_0810;
//      globals: 0xA17738
    (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420 x2

// ---- region L_0065342B (0x0065342B, lift 6131-6270) join
//      preds: L_006533E1, L_0065341C
//      goto exits: L_0065345C, L_00653460, L_00653487, L_0065349C, L_006534A0, L_006534BD, L_006534C3, L_006534C5, L_006534E5, L_006534F8, L_006534FA
//      reconstructed below at the structural level.
//      globals: 0xA17740 0xA177D8 0xA177F0 0xA180C0
    (void)g_A17740; (void)g_A177D8; (void)g_A177F0; (void)g_A180C0;

// ---- region L_006534FA (0x006534FA, lift 6271-6329) join
//      preds: L_006534C5, L_006534E5
//      goto exits: L_00653548, L_00653559, L_0065355B, L_00653571
//      reconstructed below at the structural level.
//      globals: 0xA177F0
    (void)g_A177F0;

// ---- region L_0065355B (0x0065355B, lift 6330-6347) join
//      preds: L_00653510, L_00653548
//      reconstructed below at the structural level.
//      globals: 0xA17740
    (void)g_A17740;

// ---- region L_00653583 (0x00653583, lift 6348-6486) join
//      preds: L_00651936, L_006519F7, L_00651A1B
//      goto exits: L_006535AC, L_006535D4, L_0065360D, L_0065362B, L_0065364C, L_0065365B, L_0065367A, L_00653758
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x420
    (void)self->m_00CC; (void)self->m_0420;
//      globals: 0xA176D0 0xA17740 0xA17750 0xA17AD8 0xA17CE8 0xA17E00 0xA18780
    (void)g_A176D0; (void)g_A17740; (void)g_A17750; (void)g_A17AD8; (void)g_A17CE8; (void)g_A17E00; (void)g_A18780;

// ---- region L_0065367A (0x0065367A, lift 6487-6696) join LOOP HEAD (back edge from L_00653765)
//      preds: L_0065362B, L_00653765
//      goto exits: L_0065367A, L_006536BC, L_006536FE, L_00653733, L_00653765, L_00653770, L_00653781, L_0065379E, L_006537AD, L_006537BB, L_006539C5, L_006539C9, L_006539CB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C
    (void)self->m_048C;
//      globals: 0xA18778
    (void)g_A18778;

// ---- region L_006537BB (0x006537BB, lift 6697-6734) join
//      preds: L_00653733, L_00653781
//      goto exits: L_006537E6, L_006537F3
//      reconstructed below at the structural level.
//      globals: 0xA177E0 0xA17F10
    (void)g_A177E0; (void)g_A17F10;

// ---- region L_006537F3 (0x006537F3, lift 6735-6788) join
//      preds: L_006537BB, L_006537E6
//      goto exits: L_00653847, L_00653854, L_006538D5
//      reconstructed below at the structural level.
//      globals: 0xA17AD8
    (void)g_A17AD8;

// ---- region L_00653854 (0x00653854, first insn 0x00653856, lift 6789-6858) join
//      preds: L_006537F3, L_00653847
//      goto exits: L_00653865, L_0065387E, L_0065388D, L_006538A4, L_006538BC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006538A4 (0x006538A4, first insn 0x006538A6, lift 6859-6947) join LOOP HEAD (back edge from L_006538CF)
//      preds: L_00653865, L_006538CF
//      goto exits: L_006538A4, L_006538CF, L_006538D7, L_006538FE, L_00653915, L_00653917
//      reconstructed below at the structural level.
//      globals: 0xA17CD8 0xA18708
    (void)g_A17CD8; (void)g_A18708;

// ---- region L_00653917 (0x00653917, lift 6948-7014) join
//      preds: L_006538D7, L_006538FE
//      goto exits: L_00653953, L_0065395B, L_00653978, L_00653985
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0xA177E0
    (void)g_A177E0;
//      calls (guest VA order):
    IndexToEntry(); // 0x006495A0 x3

// ---- region L_00653985 (0x00653985, lift 7015-7036) join
//      preds: L_0065395B, L_00653978
//      goto exits: L_006539AC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539A2 (0x006539A2, lift 7037-7076) LOOP HEAD (back edge from L_006539AC)
//      preds: L_006539AC
//      goto exits: L_006539A2, L_006539CB, L_006539E5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539CB (0x006539CB, lift 7077-7091) join
//      preds: L_0065367A, L_006536BC, L_006539C5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539E5 (0x006539E5, lift 7092-7305) join
//      preds: L_006539A2, L_006539AC
//      goto exits: L_00653A89, L_00653A8B, L_00653AE2, L_00653AE4, L_00653BB4, L_00653BC3, L_00653BC5
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x992374 0xA176E0 0xA17740 0xA17748 0xA177D8 0xA178D0 0xA17E10 0xA17EA8 0xA18790
    (void)g_94677C; (void)g_992374; (void)g_A176E0; (void)g_A17740; (void)g_A17748; (void)g_A177D8; (void)g_A178D0; (void)g_A17E10; (void)g_A17EA8; (void)g_A18790;
//      calls (guest VA order):
    sub_00655480(); // 0x00655480
    sub_00833030(); // 0x00833030 x2
    CipowThunk(); // 0x008F1C0C x3

// ---- region L_00653BC5 (0x00653BC5, lift 7306-7314) join
//      preds: L_00653AE4, L_00653BB4
//      reconstructed below at the structural level.
//      globals: 0xA17CD8 0xA18708
    (void)g_A17CD8; (void)g_A18708;

// ---- region L_00653BD5 (0x00653BD5, lift 7315-7779) join
//      preds: L_006516BD, L_006517A0, L_006517C2
//      goto exits: L_00653DED, L_00653EF1, L_00653EF3, L_00653F28, L_00653F2A, L_00653FA8, L_0065400E, L_00654010, L_00654045, L_00654047, L_006540C0, L_0065423C, L_00654243, L_00654258, L_00654285, L_00654293, L_00654395, L_00654397, L_006543B3, L_006543B7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xF8 +0x558 +0x810 +0x844 +0x89C +0xBE8 +0xC3C
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00F8; (void)self->m_0558; (void)self->m_0810; (void)self->m_0844;
    (void)self->m_089C; (void)self->m_0BE8; (void)self->m_0C3C;
//      globals: 0x625D90 0x98BCBC 0xA176A0 0xA17CE8 0xA90960
    (void)g_625D90; (void)g_98BCBC; (void)g_A176A0; (void)g_A17CE8; (void)g_A90960;
//      calls (guest VA order):
    sub_00837FE0(); // 0x00837FE0
    sub_005E3EB0(); // 0x005E3EB0 x4
    sub_00838050(); // 0x00838050
    sub_008380C0(); // 0x008380C0 x2
    sub_0040F9C0(); // 0x0040F9C0 x2
    sub_0040F960(); // 0x0040F960 x2
    DestroySequenceVector(); // 0x008C69E3
    sub_0061EE60(); // 0x0061EE60
    sub_00837CA0(); // 0x00837CA0
    sub_004188E0(); // 0x004188E0 x12
    sub_006499A0(); // 0x006499A0
    sub_0065FC90(); // 0x0065FC90

// ---- region L_006543B7 (0x006543B7, lift 7780-7905) join
//      preds: L_00654293, L_00654397
//      goto exits: L_006544E4, L_0065451E, L_006545DC, L_006545F2
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBEC
    (void)self->m_0BEC;
//      globals: 0xA177F0 0xA17840 0xA17A98
    (void)g_A177F0; (void)g_A17840; (void)g_A17A98;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0
    sub_008F1BFA(); // 0x008F1BFA x2

// ---- region L_00654547 (0x00654547, lift 7906-7910) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00654549 (0x00654549, lift 7911-7994) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      goto exits: L_00654547, L_00654549, L_0065465B
//      reconstructed below at the structural level.
//      @this ebx fields: +0x628 +0x62C +0x630 +0x634 +0x638 +0x63C
    (void)self->m_0628; (void)self->m_062C; (void)self->m_0630; (void)self->m_0634; (void)self->m_0638; (void)self->m_063C;
//      globals: 0xA176A0 0xA179A8
    (void)g_A176A0; (void)g_A179A8;
//      calls (guest VA order):
    Vec3Subtract(); // 0x00410140
    sub_0040F960(); // 0x0040F960

// ---- region L_0065465B (0x0065465B, lift 7995-8172) join
//      preds: L_00654549, L_006545F2
//      goto exits: L_00654738, L_00654763, L_0065477C, L_0065478D, L_006547A2, L_006547C0, L_006547CF, L_006547EE, L_00654861, L_00654863, L_0065488A, L_006548A1, L_006548AB, L_006548D5, L_006550C5
//      reconstructed below at the structural level.
//      indirect call site(s): 006547DD, 006547EC, 006547F5
//      @this ebx fields: +0x9C +0xEC +0xF0 +0x348 +0x844 +0xBF4
    (void)self->m_009C; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0348; (void)self->m_0844; (void)self->m_0BF4;
//      globals: 0xA17738 0xA17A68 0xA17DA4
    (void)g_A17738; (void)g_A17A68; (void)g_A17DA4;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0 x4
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_0076A420(); // 0x0076A420
    sub_0065E110(); // 0x0065E110

// ---- region L_006548D5 (0x006548D5, lift 8173-8327) join
//      preds: L_00654863, L_006548A1, L_006548AB
//      goto exits: L_0065493B, L_0065497C, L_00654A41, L_00654A9A, L_00654B4A, L_00654D32, L_00654EB8
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C +0xCC +0xFC +0x38C +0x48C +0x810
    (void)self->m_009C; (void)self->m_00CC; (void)self->m_00FC; (void)self->m_038C; (void)self->m_048C; (void)self->m_0810;
//      globals: 0x98CF10 0x99A784 0x9BE4A0 0xA17738
    (void)g_98CF10; (void)g_99A784; (void)g_9BE4A0; (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420
    sub_0076A1C0(); // 0x0076A1C0
    sub_00672660(); // 0x00672660
    sub_00833030(); // 0x00833030
    sub_00668C90(); // 0x00668C90
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    sub_008386E0(); // 0x008386E0 x2
    sub_00690940(); // 0x00690940 x2
    sub_0041D9C0(); // 0x0041D9C0
    sub_00837BC0(); // 0x00837BC0
    sub_008379F0(); // 0x008379F0
    sub_004122B0(); // 0x004122B0
    sub_00617C60(); // 0x00617C60

// ---- region L_00654B4A (0x00654B4A, lift 8328-8488) join
//      preds: L_0065493B, L_0065497C, L_00654A41
//      goto exits: L_00654BC7, L_00654BFD, L_00654C2B, L_00654C2D, L_00654C6B, L_00654D32
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x348 +0x810 +0xBE8
    (void)self->m_00CC; (void)self->m_0348; (void)self->m_0810; (void)self->m_0BE8;
//      globals: 0x992374 0x9BE4A0 0xA177E0 0xA18748 0xEAEEA8
    (void)g_992374; (void)g_9BE4A0; (void)g_A177E0; (void)g_A18748; (void)g_EAEEA8;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90
    sub_00412300(); // 0x00412300
    sub_008388D0(); // 0x008388D0
    ApplyIndexedValue(); // 0x0076B750
    sub_0065F250(); // 0x0065F250
    sub_00433D40(); // 0x00433D40
    sub_00433D20(); // 0x00433D20
    sub_0040F960(); // 0x0040F960

// ---- region L_00654D32 (0x00654D32, lift 8489-8608) join
//      preds: L_006548D5, L_00654C6B
//      goto exits: L_00654DED, L_00654E37, L_00654E5C, L_00654E6D, L_00654EA7
//      reconstructed below at the structural level.
//      indirect call site(s): 00654D3E
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x946774 0xA177E0
    (void)g_946774; (void)g_A177E0;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90 x6

// ---- region L_00654E6D (0x00654E6D, lift 8609-8669) join
//      preds: L_00654E37, L_00654E5C
//      goto exits: L_00654EF1, L_00654EFB, L_00654F01
//      reconstructed below at the structural level.
//      indirect call site(s): 00654EBF
//      globals: 0xA176A0 0xA17740 0xA17AE8
    (void)g_A176A0; (void)g_A17740; (void)g_A17AE8;

// ---- region L_00654F01 (0x00654F01, lift 8670-8751) join
//      preds: L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//      goto exits: L_00654F8F, L_00654FA8, L_00655029, L_00655042
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xFC +0x100
    (void)self->m_00CC; (void)self->m_00FC; (void)self->m_0100;
//      calls (guest VA order):
    sub_00658EB0(); // 0x00658EB0 x2
    sub_004188E0(); // 0x004188E0 x2
    sub_004C1920(); // 0x004C1920 x2
    sub_004C1B30(); // 0x004C1B30 x2
    sub_0041D9C0(); // 0x0041D9C0 x2

// ---- region L_00655042 (0x00655042, lift 8752-8945) join
//      preds: L_00654F01, L_00654FA8
//      goto exits: L_00655068, L_0065506B, L_0065508F, L_006550B0, L_006550B2, L_00655100, L_0065510A, L_0065513C, L_00655183, L_00655185, L_0065519A, L_006551B5, L_006551B7, L_006551CC, L_006551F6, L_00655206, L_00655221, L_00655223, L_00655235, L_00655250 ...
//      reconstructed below at the structural level.
//      indirect call site(s): 006550E4, 006550FE, 0065512E
//      @this ebx fields: +0xD0 +0x34C +0x810 +0x848 +0x85C +0x9E4 +0xC1C
    (void)self->m_00D0; (void)self->m_034C; (void)self->m_0810; (void)self->m_0848; (void)self->m_085C; (void)self->m_09E4;
    (void)self->m_0C1C;
//      globals: 0xA176A0
    (void)g_A176A0;
//      calls (guest VA order):
    sub_00642B30(); // 0x00642B30
    sub_00642870(); // 0x00642870

// ---- region L_00655272 (0x00655272, lift 8946-8947) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00655274 (0x00655274, lift 8948-8949) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0065527B (0x0065527B, lift 8950-9075) join
//      preds: L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
//      goto exits: L_006552A9, L_00655312, L_0065532E, L_0065534A, L_0065537F, L_006553B4, L_006553B6
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0xEC +0xF0 +0x890 +0x894 +0x898 +0xC3C +0xC78
    (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0890; (void)self->m_0894; (void)self->m_0898;
    (void)self->m_0C3C; (void)self->m_0C78;
//      calls (guest VA order):
    sub_0064BBF0(); // 0x0064BBF0
    DispatchListNodes(); // 0x00677210
    sub_0066EB40(); // 0x0066EB40
    sub_0066EC40(); // 0x0066EC40
    sub_0066ED70(); // 0x0066ED70
    sub_00671940(); // 0x00671940
    sub_00405B40(); // 0x00405B40
    sub_008C68A1(); // 0x008C68A1

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 8873 lines, 505 labels; @branches 423, @indirect 20.
// ABI: ret 0xC (3 stack dwords), 2 guest argument dword(s) beside the object.
// Frame: no prologue - this is a mid-body entry point; it runs on the frame of the caller-side path and returns through the shared epilogue.
// Family: one of the 20 entries into the shared car body that ends at 0x00655400 (same code, different entry states).
// First join/state head: L_00650239 (lift line 285).
// Loop heads (labels with a back edge): 24: L_0065049F, L_0065055A, L_00650879, L_00650907, L_00650B50, L_0065120E, L_00651210, L_0065144E, L_00651458, L_00652666, L_00652668, L_00652A33 ...
// Exit: 006553E7.
//
// @lift 0064FB91
// @this ebx
// @class clMakeCarBaseGiant
// @branches 423
// @indirect 20
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_00650239 (0x00650239): <- L_006501CA, L_00650228
//   L_00650280 (0x00650280): <- L_00650239, L_00650271
//   L_00650331 (0x00650331): <- L_006502FB, L_00650316
//   L_006503AC (0x006503AC): <- L_0065034A, L_00650376
//   L_00650408 (0x00650408): <- L_006503DE, L_006503FC
//   L_0065049F (0x0065049F): <- L_006504F3  [loop back: L_006504F3]
//   L_0065055A (0x0065055A): <- L_0065058C  [loop back: L_0065058C]
//   L_006506E5 (0x006506E5): <- L_006506B5, L_006506D6
//   L_00650758 (0x00650758): <- L_00650728, L_0065074B
//   L_00650795 (0x00650795): <- L_00650758, L_00650786
//   L_006507D1 (0x006507D1): <- L_00650795, L_006507B6
//   L_00650858 (0x00650858): <- L_00650808, L_0065084B
//   L_00650879 (0x00650879): <- L_00650879  [loop back: L_00650879]
//   L_00650907 (0x00650907): <- L_0065093B  [loop back: L_0065093B]
//   L_00650947 (0x00650947): <- L_006508D3, L_00650907, L_0065091C
//   L_006509F2 (0x006509F2): <- L_006509AC, L_006509D9
//   L_00650B50 (0x00650B50): <- L_00650B50  [loop back: L_00650B50]
//   L_00650D53 (0x00650D53): <- L_00650B67, L_00650D40
//   L_00650F58 (0x00650F58): <- L_00650F28, L_00650F3F
//   L_00650F9F (0x00650F9F): <- L_00650F58, L_00650F8C
//   L_00650FEC (0x00650FEC): <- L_00650F9F, L_00650FD1
//   L_006511F7 (0x006511F7): <- L_006511BB, L_006511E4
//   L_0065120E (0x0065120E): <- L_00651237  [loop back: L_00651237]
//   L_00651210 (0x00651210): <- L_00651237  [loop back: L_00651237]
//   L_00651265 (0x00651265): <- L_00651210, L_00651246
//   L_00651317 (0x00651317): <- L_00651265, L_00651300
//   L_006513F9 (0x006513F9): <- L_006513AC, L_006513DC
//   L_006513FD (0x006513FD): <- L_006513AC, L_006513DC
//   L_0065144E (0x0065144E): <- L_006514A6  [loop back: L_006514A6]
//   L_00651458 (0x00651458): <- L_006513FD, L_006514A6  [loop back: L_006514A6]
//   L_00651559 (0x00651559): <- L_00651526, L_00651542
//   L_00651561 (0x00651561): <- L_006514C5, L_006514F4
//   L_0065156F (0x0065156F): <- L_00651491, L_00651514
//   L_00652342 (0x00652342): <- L_00652235, L_00652297, L_006522A9
//   L_0065241D (0x0065241D): <- L_0065239B, L_006523DB
//   L_00652465 (0x00652465): <- L_0065241D, L_0065244A
//   L_00652556 (0x00652556): <- L_00652488, L_00652517, L_0065253E
//   L_0065261A (0x0065261A): <- L_006525B1, L_00652601
//   L_00652666 (0x00652666): <- L_00652697  [loop back: L_00652697]
//   L_00652668 (0x00652668): <- L_00652697  [loop back: L_00652697]
//   L_00652826 (0x00652826): <- L_006527DD, L_0065280E
//   L_0065295A (0x0065295A): <- L_00652913, L_0065294B
//   L_006529B1 (0x006529B1): <- L_0065295A, L_0065298F
//   L_006529B3 (0x006529B3): <- L_006528A0, L_006528F4, L_0065299B
//   L_00652A33 (0x00652A33): <- L_006529E0, L_00652AC2  [loop back: L_00652AC2]
//   L_00652BCB (0x00652BCB): <- L_00652A72, L_00652AE4, L_00652B34
//   L_00652C13 (0x00652C13): <- L_00652BCB, L_00652C02
//   L_00652C67 (0x00652C67): <- L_00652C13, L_00652C50
//   L_00652CBB (0x00652CBB): <- L_00652CF2  [loop back: L_00652CF2]
//   L_00652CBD (0x00652CBD): <- L_00652C67, L_00652C93, L_00652CF2  [loop back: L_00652CF2]
//   L_00652D12 (0x00652D12): <- L_00652CBD, L_00652D01
//   L_00652D61 (0x00652D61): <- L_00652D8F  [loop back: L_00652D8F]
//   L_00652D63 (0x00652D63): <- L_00652D8F  [loop back: L_00652D8F]
//   L_00652E7D (0x00652E7D): <- L_00652E3B, L_00652E66
//   L_00652F50 (0x00652F50): <- L_0065302B  [loop back: L_0065302B]
//   L_00652F52 (0x00652F52): <- L_0065302B  [loop back: L_0065302B]
//   L_00652F6A (0x00652F6A): <- L_00652EC0, L_00652F0C
//   L_00653079 (0x00653079): <- L_00652F6A, L_00653041, L_0065305E
//   L_0065315A (0x0065315A): <- L_00653079, L_006530C8, L_00653145
//   L_006531D5 (0x006531D5): <- L_006531AD, L_006531BB
//   L_006531F7 (0x006531F7): <- L_00653229  [loop back: L_00653229]
//   L_006532DA (0x006532DA): <- L_00653262, L_00653288, L_006532C2
//   L_006532E0 (0x006532E0): <- L_006531F7, L_00653262, L_00653288
//   L_00653331 (0x00653331): <- L_006532E0, L_006532F9, L_00653316
//   L_0065342B (0x0065342B): <- L_006533E1, L_0065341C
//   L_006534FA (0x006534FA): <- L_006534C5, L_006534E5
//   L_0065355B (0x0065355B): <- L_00653510, L_00653548
//   L_00653583 (0x00653583): <- L_00651936, L_006519F7, L_00651A1B
//   L_0065367A (0x0065367A): <- L_0065362B, L_00653765  [loop back: L_00653765]
//   L_006537BB (0x006537BB): <- L_00653733, L_00653781
//   L_006537F3 (0x006537F3): <- L_006537BB, L_006537E6
//   L_00653854 (0x00653854): <- L_006537F3, L_00653847
//   L_006538A4 (0x006538A4): <- L_00653865, L_006538CF  [loop back: L_006538CF]
//   L_00653917 (0x00653917): <- L_006538D7, L_006538FE
//   L_00653985 (0x00653985): <- L_0065395B, L_00653978
//   L_006539A2 (0x006539A2): <- L_006539AC  [loop back: L_006539AC]
//   L_006539CB (0x006539CB): <- L_0065367A, L_006536BC, L_006539C5
//   L_006539E5 (0x006539E5): <- L_006539A2, L_006539AC
//   L_00653BC5 (0x00653BC5): <- L_00653AE4, L_00653BB4
//   L_00653BD5 (0x00653BD5): <- L_006516BD, L_006517A0, L_006517C2
//   L_006543B7 (0x006543B7): <- L_00654293, L_00654397
//   L_00654547 (0x00654547): <- L_006545DC  [loop back: L_006545DC]
//   L_00654549 (0x00654549): <- L_006545DC  [loop back: L_006545DC]
//   L_0065465B (0x0065465B): <- L_00654549, L_006545F2
//   L_006548D5 (0x006548D5): <- L_00654863, L_006548A1, L_006548AB
//   L_00654B4A (0x00654B4A): <- L_0065493B, L_0065497C, L_00654A41
//   L_00654D32 (0x00654D32): <- L_006548D5, L_00654C6B
//   L_00654E6D (0x00654E6D): <- L_00654E37, L_00654E5C
//   L_00654F01 (0x00654F01): <- L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//   L_00655042 (0x00655042): <- L_00654F01, L_00654FA8
//   L_00655272 (0x00655272): <- L_00655235, L_00655250, L_0065525E
//   L_00655274 (0x00655274): <- L_00655235, L_00655250, L_0065525E
//   L_0065527B (0x0065527B): <- L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
// ===== loops (head, back edges, span of the loop region) ===================
//   L_0065049F (0x0065049F): head line 577, back from L_006504F3, span 577-612
//   L_0065055A (0x0065055A): head line 653, back from L_0065058C, span 653-685
//   L_00650879 (0x00650879): head line 1136, back from L_00650879, span 1136-1136
//   L_00650907 (0x00650907): head line 1208, back from L_0065093B, span 1208-1242
//   L_00650B50 (0x00650B50): head line 1492, back from L_00650B50, span 1492-1492
//   L_0065120E (0x0065120E): head line 2076, back from L_00651237, span 2076-2105
//   L_00651210 (0x00651210): head line 2082, back from L_00651237, span 2082-2105
//   L_0065144E (0x0065144E): head line 2364, back from L_006514A6, span 2364-2409
//   L_00651458 (0x00651458): head line 2366, back from L_006514A6, span 2366-2409
//   L_00652666 (0x00652666): head line 3963, back from L_00652697, span 3963-3992
//   L_00652668 (0x00652668): head line 3969, back from L_00652697, span 3969-3992
//   L_00652A33 (0x00652A33): head line 4589, back from L_00652AC2, span 4589-4663
//   L_00652CBB (0x00652CBB): head line 4981, back from L_00652CF2, span 4981-5015
//   L_00652CBD (0x00652CBD): head line 4987, back from L_00652CF2, span 4987-5015
//   L_00652D61 (0x00652D61): head line 5091, back from L_00652D8F, span 5091-5125
//   L_00652D63 (0x00652D63): head line 5096, back from L_00652D8F, span 5096-5125
//   L_00652F50 (0x00652F50): head line 5362, back from L_0065302B, span 5362-5438
//   L_00652F52 (0x00652F52): head line 5368, back from L_0065302B, span 5368-5438
//   L_006531F7 (0x006531F7): head line 5685, back from L_00653229, span 5685-5707
//   L_0065367A (0x0065367A): head line 6285, back from L_00653765, span 6285-6415
//   L_006538A4 (0x006538A4): head line 6657, back from L_006538CF, span 6657-6686
//   L_006539A2 (0x006539A2): head line 6835, back from L_006539AC, span 6835-6842
//   L_00654547 (0x00654547): head line 7704, back from L_006545DC, span 7704-7749
//   L_00654549 (0x00654549): head line 7709, back from L_006545DC, span 7709-7749
uint32_t SharedCarBodyEntry_0064FB91(clMakeCarBaseGiant *self, ...)
{
    (void)self;
// ---- entry region (0x0064FB91, lift 1-284)
//      goto exits: L_0064FBCC, L_0064FBE1, L_0064FD32, L_0064FD61, L_0064FD63, L_0064FD8F, L_00650039, L_00650078, L_00650088, L_00650120, L_00650144, L_00650188, L_00650198, L_006501CA, L_00650228, L_00650239, L_00651057
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xEC +0xF0 +0x3A4 +0x848 +0x854 +0x858 +0x85C +0xBEC +0xBF4
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_03A4; (void)self->m_0848;
    (void)self->m_0854; (void)self->m_0858; (void)self->m_085C; (void)self->m_0BEC; (void)self->m_0BF4;
//      globals: 0x992668 0x9F5F20 0xA17750 0xA181E4 0xA18540 0xEAED9C
    (void)g_992668; (void)g_9F5F20; (void)g_A17750; (void)g_A181E4; (void)g_A18540; (void)g_EAED9C;
//      calls (guest VA order):
    sub_0065E010(); // 0x0065E010
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_00658FA0(); // 0x00658FA0
    sub_0065D870(); // 0x0065D870
    sub_00648E60(); // 0x00648E60
    SyncFromGlobal(); // 0x00648B70
    sub_006417F0(); // 0x006417F0
    sub_00642920(); // 0x00642920
    CopyTargetVec3(); // 0x00874140
    sub_00649180(); // 0x00649180
    sub_0064A3D0(); // 0x0064A3D0
    sub_00620AD0(); // 0x00620AD0
    CipowThunk(); // 0x008F1C0C

// ---- region L_00650239 (0x00650239, first insn 0x0065023B, lift 285-336) join
//      preds: L_006501CA, L_00650228
//      goto exits: L_00650271, L_00650280
//      reconstructed below at the structural level.
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C

// ---- region L_00650280 (0x00650280, lift 337-395) join
//      preds: L_00650239, L_00650271
//      goto exits: L_006502FB, L_00650316, L_00650331
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x94677C 0x996C30 0xA17740
    (void)g_94677C; (void)g_996C30; (void)g_A17740;

// ---- region L_00650331 (0x00650331, lift 396-469) join
//      preds: L_006502FB, L_00650316
//      goto exits: L_0065034A, L_00650376, L_006503A8, L_006503AA, L_006503AC
//      reconstructed below at the structural level.
//      @this ebx fields: +0x814
    (void)self->m_0814;
//      globals: 0x992264 0xA176D8
    (void)g_992264; (void)g_A176D8;

// ---- region L_006503AC (0x006503AC, lift 470-515) join
//      preds: L_0065034A, L_00650376
//      goto exits: L_006503D4, L_006503DE, L_006503FC, L_00650406, L_00650408
//      reconstructed below at the structural level.
//      @this ebx fields: +0x810
    (void)self->m_0810;
//      globals: 0xA17738
    (void)g_A17738;

// ---- region L_00650408 (0x00650408, lift 516-576) join
//      preds: L_006503DE, L_006503FC
//      goto exits: L_00650437, L_0065043A, L_0065048E, L_0065049D, L_006504F3
//      reconstructed below at the structural level.
//      indirect call site(s): 00650424, 0065043A
//      @this ebx fields: +0x484 +0xAEC
    (void)self->m_0484; (void)self->m_0AEC;
//      globals: 0xA17748 0xA178C0 0xA179B0
    (void)g_A17748; (void)g_A178C0; (void)g_A179B0;
//      calls (guest VA order):
    __ftol2(); // 0x008F1A20

// ---- region L_0065049F (0x0065049F, lift 577-652) LOOP HEAD (back edge from L_006504F3)
//      preds: L_006504F3
//      goto exits: L_0065049F, L_006504D5, L_006504FC, L_006504FF, L_00650556, L_00650588, L_0065058C
//      reconstructed below at the structural level.
//      indirect call site(s): 006504BB, 006504E8
//      @this ebx fields: +0xAEC +0xAED +0xC44
    (void)self->m_0AEC; (void)self->m_0AED; (void)self->m_0C44;
//      globals: 0xA178C0 0xA179B0
    (void)g_A178C0; (void)g_A179B0;
//      calls (guest VA order):
    CarIdToIndex(); // 0x00672B00
    GetCarTableEntry(); // 0x00625970
    __ftol2(); // 0x008F1A20

// ---- region L_0065055A (0x0065055A, lift 653-864) LOOP HEAD (back edge from L_0065058C)
//      preds: L_0065058C
//      goto exits: L_0065055A, L_00650595, L_00650598, L_006505DB, L_00650623, L_00650626, L_00650667, L_00650669, L_0065066D, L_00650687, L_0065068C, L_006506AA, L_006506B5, L_006506D6, L_006506E5
//      reconstructed below at the structural level.
//      indirect call site(s): 00650572, 0065057D, 0065060D, 00650618
//      @this ebx fields: +0xCC +0x848 +0x85C +0xAED
    (void)self->m_00CC; (void)self->m_0848; (void)self->m_085C; (void)self->m_0AED;
//      globals: 0xA17880 0xA178C0 0xA17990 0xA179B0
    (void)g_A17880; (void)g_A178C0; (void)g_A17990; (void)g_A179B0;
//      calls (guest VA order):
    __ftol2(); // 0x008F1A20 x2
    helper_clItemObsess_0064B720(); // 0x0064B720 x2

// ---- region L_006506E5 (0x006506E5, lift 865-954) join
//      preds: L_006506B5, L_006506D6
//      goto exits: L_00650715, L_00650726, L_00650728, L_0065074B, L_00650758, L_006507EC
//      reconstructed below at the structural level.
//      globals: 0xA176D8 0xA17D60 0xA17F58
    (void)g_A176D8; (void)g_A17D60; (void)g_A17F58;

// ---- region L_00650758 (0x00650758, lift 955-1002) join
//      preds: L_00650728, L_0065074B
//      goto exits: L_00650786, L_00650795
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650795 (0x00650795, lift 1003-1045) join
//      preds: L_00650758, L_00650786
//      goto exits: L_006507B6, L_006507CF, L_006507D1
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006507D1 (0x006507D1, lift 1046-1119) join
//      preds: L_00650795, L_006507B6
//      goto exits: L_00650808, L_0065084B, L_00650858
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA17738 0xA177E0
    (void)g_A17738; (void)g_A177E0;

// ---- region L_00650858 (0x00650858, lift 1120-1135) join
//      preds: L_00650808, L_0065084B
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBF4
    (void)self->m_0BF4;
//      globals: 0x996C70
    (void)g_996C70;

// ---- region L_00650879 (0x00650879, lift 1136-1207) LOOP HEAD (back edge from L_00650879)
//      preds: L_00650879
//      goto exits: L_00650879, L_0065088A, L_006508A5, L_006508D3, L_006508FF, L_0065091C, L_00650947
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C
    (void)self->m_048C;
//      globals: 0x996C74 0x996CDC 0xA17C30 0xA187B0 0xEAEF50
    (void)g_996C74; (void)g_996CDC; (void)g_A17C30; (void)g_A187B0; (void)g_EAEF50;

// ---- region L_00650907 (0x00650907, lift 1208-1254) LOOP HEAD (back edge from L_0065093B)
//      preds: L_0065093B
//      goto exits: L_00650907, L_0065093B, L_00650945, L_00650947
//      reconstructed below at the structural level.
//      globals: 0x99265C 0xA17F40
    (void)g_99265C; (void)g_A17F40;

// ---- region L_00650947 (0x00650947, lift 1255-1377) join
//      preds: L_006508D3, L_00650907, L_0065091C
//      goto exits: L_00650986, L_00650988, L_006509A6, L_006509A8, L_006509AA, L_006509AC, L_006509D9, L_006509F0, L_006509F2
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x996C30 0xA17740
    (void)g_94677C; (void)g_996C30; (void)g_A17740;

// ---- region L_006509F2 (0x006509F2, lift 1378-1491) join
//      preds: L_006509AC, L_006509D9
//      goto exits: L_00650A18, L_00650A29, L_00650A2B, L_00650AB1, L_00650AB3, L_00650AE1, L_00650B02, L_00650B67, L_00651002
//      reconstructed below at the structural level.
//      indirect call site(s): 00650AD9
//      @this ebx fields: +0xCC +0xEC +0xF0 +0x810 +0x848
    (void)self->m_00CC; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0810; (void)self->m_0848;
//      globals: 0x64ED00 0xEAEDF4 0xEAEF40
    (void)g_64ED00; (void)g_EAEDF4; (void)g_EAEF40;
//      calls (guest VA order):
    sub_0087CB40(); // 0x0087CB40

// ---- region L_00650B50 (0x00650B50, lift 1492-1635) LOOP HEAD (back edge from L_00650B50)
//      preds: L_00650B50
//      goto exits: L_00650B50, L_00650D40, L_00650D51, L_00650D53, L_00650EB0
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x46D
    (void)self->m_00CC; (void)self->m_046D;
//      globals: 0xA177D8 0xA17868
    (void)g_A177D8; (void)g_A17868;
//      calls (guest VA order):
    sub_0087CB40(); // 0x0087CB40

// ---- region L_00650D53 (0x00650D53, lift 1636-1813) join
//      preds: L_00650B67, L_00650D40
//      goto exits: L_00650EB2, L_00650EDB, L_00650EDD, L_00650EE9, L_00650EEC, L_00650F11, L_00650F26, L_00650F28, L_00650F3F, L_00650F58
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0x390 +0x810 +0x910 +0x914 +0x918 +0x950 +0x954 +0x958
    (void)self->m_00D0; (void)self->m_0390; (void)self->m_0810; (void)self->m_0910; (void)self->m_0914; (void)self->m_0918;
    (void)self->m_0950; (void)self->m_0954; (void)self->m_0958;
//      globals: 0xEAEDA0
    (void)g_EAEDA0;
//      calls (guest VA order):
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    StoreSubValue(); // 0x00676BF0

// ---- region L_00650F58 (0x00650F58, lift 1814-1849) join
//      preds: L_00650F28, L_00650F3F
//      goto exits: L_00650F8C, L_00650F9F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650F9F (0x00650F9F, lift 1850-1889) join
//      preds: L_00650F58, L_00650F8C
//      goto exits: L_00650FD1, L_00650FEA, L_00650FEC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650FEC (0x00650FEC, lift 1890-2058) join
//      preds: L_00650F9F, L_00650FD1
//      goto exits: L_00651022, L_0065104A, L_00651088, L_00651099, L_006510B6, L_006511BB, L_006511E4, L_006511F7, L_006517D9, L_00653BE7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xAAC +0xBF0
    (void)self->m_00CC; (void)self->m_0AAC; (void)self->m_0BF0;
//      globals: 0xA5C384 0xEAED9C 0xEAFF00 0xEAFF44
    (void)g_A5C384; (void)g_EAED9C; (void)g_EAFF00; (void)g_EAFF44;
//      calls (guest VA order):
    ResetTransformFloats(); // 0x00881BB0
    ForwardFloatToSlot1(); // 0x0065DF70
    sub_00633E70(); // 0x00633E70
    sub_0065B120(); // 0x0065B120
    clCarActDamageInSky__update(); // 0x00648AB0 x2
    clMakeCarBase__test_lock_bits(); // 0x00655410
    AbsFloat(); // 0x0041F220
    CipowThunk(); // 0x008F1C0C

// ---- region L_006511F7 (0x006511F7, lift 2059-2075) join
//      preds: L_006511BB, L_006511E4
//      goto exits: L_00651237
//      reconstructed below at the structural level.
//      globals: 0xA177F0
    (void)g_A177F0;

// ---- region L_0065120E (0x0065120E, lift 2076-2081) LOOP HEAD (back edge from L_00651237)
//      preds: L_00651237
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651210 (0x00651210, lift 2082-2136) LOOP HEAD (back edge from L_00651237)
//      preds: L_00651237
//      goto exits: L_0065120E, L_00651210, L_00651246, L_0065125B, L_00651265
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651265 (0x00651265, lift 2137-2216) join
//      preds: L_00651210, L_00651246
//      goto exits: L_00651300, L_00651315, L_00651317
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0x992668
    (void)g_992668;
//      calls (guest VA order):
    sub_0040FA40(); // 0x0040FA40 x2

// ---- region L_00651317 (0x00651317, lift 2217-2327) join
//      preds: L_00651265, L_00651300
//      goto exits: L_00651348, L_00651357, L_006513AC, L_006513DC, L_006513F9, L_006513FD
//      reconstructed below at the structural level.
//      indirect call site(s): 00651385, 006513A2
//      globals: 0x9434CC 0x943658 0x9BE4A0 0xA102E0 0xA10334 0xA17D20 0xA18208
    (void)g_9434CC; (void)g_943658; (void)g_9BE4A0; (void)g_A102E0; (void)g_A10334; (void)g_A17D20; (void)g_A18208;
//      calls (guest VA order):
    sub_00412300(); // 0x00412300
    sub_008F1BD6(); // 0x008F1BD6 x2

// ---- region L_006513F9 (0x006513F9, lift 2328-2335) join
//      preds: L_006513AC, L_006513DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006513FD (0x006513FD, lift 2336-2363) join
//      preds: L_006513AC, L_006513DC
//      goto exits: L_00651458, L_006514A6
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;
//      globals: 0xA17C60 0xA17F10
    (void)g_A17C60; (void)g_A17F10;
//      calls (guest VA order):
    sub_008F1C06(); // 0x008F1C06

// ---- region L_0065144E (0x0065144E, lift 2364-2365) LOOP HEAD (back edge from L_006514A6)
//      preds: L_006514A6
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;

// ---- region L_00651458 (0x00651458, lift 2366-2512) join LOOP HEAD (back edge from L_006514A6)
//      preds: L_006513FD, L_006514A6
//      goto exits: L_0065144E, L_00651458, L_00651491, L_006514C5, L_006514F1, L_006514F4, L_006514FE, L_00651514, L_00651526, L_00651542, L_00651559, L_00651561, L_0065156F
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;
//      globals: 0x9915B4 0xA17A50 0xA18480
    (void)g_9915B4; (void)g_A17A50; (void)g_A18480;

// ---- region L_00651559 (0x00651559, lift 2513-2518) join
//      preds: L_00651526, L_00651542
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651561 (0x00651561, lift 2519-2528) join
//      preds: L_006514C5, L_006514F4
//      reconstructed below at the structural level.
//      globals: 0xA17740
    (void)g_A17740;

// ---- region L_0065156F (0x0065156F, lift 2529-3563) join
//      preds: L_00651491, L_00651514
//      goto exits: L_00651662, L_00651664, L_006516BB, L_006516BD, L_006517A0, L_006517C2, L_00651862, L_006518CF, L_00651902, L_00651906, L_0065191C, L_0065192C, L_00651932, L_00651936, L_006519F7, L_00651A1B, L_00651A32, L_006521AD, L_006521B3, L_006521F4 ...
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x3E0 +0x5E8 +0x5EC +0x5F0 +0x608 +0x60C +0x610
    (void)self->m_00CC; (void)self->m_03E0; (void)self->m_05E8; (void)self->m_05EC; (void)self->m_05F0; (void)self->m_0608;
    (void)self->m_060C; (void)self->m_0610;
//      globals: 0x94677C 0x946784 0x94679C 0x948D5C 0x98BCBC 0x98BCD8 0x98BEE8 0x98C624 0x990F70 0x992374 0x99265C 0x9BE4A0 0xA176A0 0xA176E0 0xA17740 0xA17748 0xA17788 0xA177D8 0xA177F0 0xA178D0 0xA17C60 0xA17CD8 0xA17E10 0xA17EA8 0xA17F40 0xA18708 0xA18790 0xA18798 0xA8CFE4 0xEAED9C 0xEB8FA4 0xEB8FA8
    (void)g_94677C; (void)g_946784; (void)g_94679C; (void)g_948D5C; (void)g_98BCBC; (void)g_98BCD8; (void)g_98BEE8; (void)g_98C624; (void)g_990F70; (void)g_992374; (void)g_99265C; (void)g_9BE4A0; (void)g_A176A0; (void)g_A176E0; (void)g_A17740; (void)g_A17748; (void)g_A17788; (void)g_A177D8; (void)g_A177F0; (void)g_A178D0; (void)g_A17C60; (void)g_A17CD8; (void)g_A17E10; (void)g_A17EA8; (void)g_A17F40; (void)g_A18708; (void)g_A18790; (void)g_A18798; (void)g_A8CFE4; (void)g_EAED9C; (void)g_EB8FA4; (void)g_EB8FA8;
//      calls (guest VA order):
    sub_00833030(); // 0x00833030 x2
    CipowThunk(); // 0x008F1C0C x6
    sub_0040FA40(); // 0x0040FA40 x2
    sub_00874130(); // 0x00874130
    sub_00838840(); // 0x00838840 x2
    CarScaleRatio(); // 0x00873EC0

// ---- region L_00652342 (0x00652342, lift 3564-3676) join
//      preds: L_00652235, L_00652297, L_006522A9
//      goto exits: L_0065239B, L_006523C0, L_006523DB, L_006523F2, L_0065241D
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA177F0 0xA17AD8
    (void)g_A177F0; (void)g_A17AD8;
//      calls (guest VA order):
    CarScaleRatio(); // 0x00873EC0

// ---- region L_0065241D (0x0065241D, lift 3677-3727) join
//      preds: L_0065239B, L_006523DB
//      goto exits: L_0065244A, L_0065245F, L_00652465
//      reconstructed below at the structural level.
//      globals: 0x98BCD8
    (void)g_98BCD8;

// ---- region L_00652465 (0x00652465, lift 3728-3821) join
//      preds: L_0065241D, L_0065244A
//      goto exits: L_00652488, L_00652517, L_0065253E, L_00652554, L_00652556
//      reconstructed below at the structural level.
//      @this ebx fields: +0x46D
    (void)self->m_046D;
//      globals: 0x948D5C 0x992374 0xA17840 0xA17F30
    (void)g_948D5C; (void)g_992374; (void)g_A17840; (void)g_A17F30;

// ---- region L_00652556 (0x00652556, lift 3822-3919) join
//      preds: L_00652488, L_00652517, L_0065253E
//      goto exits: L_00652573, L_0065257F, L_006525A6, L_006525B1, L_00652601, L_00652618, L_0065261A
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0xEAEE80
    (void)g_EAEE80;
//      calls (guest VA order):
    EntryForValue(); // 0x00431240 x2

// ---- region L_0065261A (0x0065261A, lift 3920-3962) join
//      preds: L_006525B1, L_00652601
//      goto exits: L_00652637, L_00652697
//      reconstructed below at the structural level.
//      globals: 0xA17988 0xA17C68
    (void)g_A17988; (void)g_A17C68;

// ---- region L_00652666 (0x00652666, lift 3963-3968) LOOP HEAD (back edge from L_00652697)
//      preds: L_00652697
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652668 (0x00652668, lift 3969-4199) LOOP HEAD (back edge from L_00652697)
//      preds: L_00652697
//      goto exits: L_00652666, L_00652668, L_006526A6, L_006526A8, L_00652709, L_0065271C, L_0065271E, L_00652724, L_0065275B, L_00652763, L_00652771, L_006527CB, L_006527CD, L_006527DD, L_0065280E, L_00652824, L_00652826
//      reconstructed below at the structural level.
//      @this ebx fields: +0x810
    (void)self->m_0810;
//      globals: 0x94677C 0x98BCD8 0x99265C 0xA17740 0xA18788
    (void)g_94677C; (void)g_98BCD8; (void)g_99265C; (void)g_A17740; (void)g_A18788;

// ---- region L_00652826 (0x00652826, lift 4200-4414) join
//      preds: L_006527DD, L_0065280E
//      goto exits: L_00652839, L_00652845, L_0065289A, L_0065289C, L_006528A0, L_006528E3, L_006528F4, L_00652907, L_00652913, L_0065294B, L_00652958, L_0065295A, L_0065299B, L_006529A5, L_006529B3
//      reconstructed below at the structural level.
//      @this ebx fields: +0x464
    (void)self->m_0464;
//      globals: 0x98BCBC 0x99265C 0xA176A0 0xA177F0
    (void)g_98BCBC; (void)g_99265C; (void)g_A176A0; (void)g_A177F0;

// ---- region L_0065295A (0x0065295A, lift 4415-4506) join
//      preds: L_00652913, L_0065294B
//      goto exits: L_0065297E, L_0065298F, L_006529AB, L_006529AF, L_006529B1, L_006529B3
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006529B1 (0x006529B1, first insn 0x0064FB91, lift 4507-4512) join
//      preds: L_0065295A, L_0065298F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006529B3 (0x006529B3, lift 4513-4588) join
//      preds: L_006528A0, L_006528F4, L_0065299B
//      goto exits: L_006529E0, L_006529FF, L_00652A16, L_00652A33, L_00652AAD, L_00652F0C
//      reconstructed below at the structural level.
//      globals: 0xA177E0
    (void)g_A177E0;

// ---- region L_00652A33 (0x00652A33, lift 4589-4816) join LOOP HEAD (back edge from L_00652AC2)
//      preds: L_006529E0, L_00652AC2
//      goto exits: L_00652A33, L_00652A72, L_00652AC2, L_00652AD1, L_00652AE4, L_00652B21, L_00652B34, L_00652B5F, L_00652B74, L_00652BAD, L_00652BAF, L_00652BCB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x464
    (void)self->m_0464;
//      globals: 0xA177F0 0xA17CE8
    (void)g_A177F0; (void)g_A17CE8;
//      calls (guest VA order):
    sub_008F1C06(); // 0x008F1C06 x3

// ---- region L_00652BCB (0x00652BCB, lift 4817-4870) join
//      preds: L_00652A72, L_00652AE4, L_00652B34
//      goto exits: L_00652C02, L_00652C11, L_00652C13
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652C13 (0x00652C13, lift 4871-4920) join
//      preds: L_00652BCB, L_00652C02
//      goto exits: L_00652C50, L_00652C65, L_00652C67
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA17880 0xA17898
    (void)g_A17880; (void)g_A17898;

// ---- region L_00652C67 (0x00652C67, lift 4921-4980) join
//      preds: L_00652C13, L_00652C50
//      goto exits: L_00652C93, L_00652CA4, L_00652CBD, L_00652CF2
//      reconstructed below at the structural level.
//      globals: 0xA177D8 0xA17868
    (void)g_A177D8; (void)g_A17868;

// ---- region L_00652CBB (0x00652CBB, lift 4981-4986) LOOP HEAD (back edge from L_00652CF2)
//      preds: L_00652CF2
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652CBD (0x00652CBD, lift 4987-5052) join LOOP HEAD (back edge from L_00652CF2)
//      preds: L_00652C67, L_00652C93, L_00652CF2
//      goto exits: L_00652CBB, L_00652CBD, L_00652D01, L_00652D10, L_00652D12
//      reconstructed below at the structural level.
//      globals: 0xA17A50 0xA17F10 0xA18230
    (void)g_A17A50; (void)g_A17F10; (void)g_A18230;

// ---- region L_00652D12 (0x00652D12, lift 5053-5090) join
//      preds: L_00652CBD, L_00652D01
//      goto exits: L_00652D8F
//      reconstructed below at the structural level.
//      globals: 0xA176E0 0xA17E48
    (void)g_A176E0; (void)g_A17E48;
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C

// ---- region L_00652D61 (0x00652D61, lift 5091-5095) LOOP HEAD (back edge from L_00652D8F)
//      preds: L_00652D8F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652D63 (0x00652D63, lift 5096-5271) LOOP HEAD (back edge from L_00652D8F)
//      preds: L_00652D8F
//      goto exits: L_00652D61, L_00652D63, L_00652D9E, L_00652DA0, L_00652E12, L_00652E14, L_00652E37, L_00652E3B, L_00652E66, L_00652E7B, L_00652E7D
//      reconstructed below at the structural level.
//      globals: 0x98BE38 0xA176E0 0xA17A50 0xA17CD8 0xA18230
    (void)g_98BE38; (void)g_A176E0; (void)g_A17A50; (void)g_A17CD8; (void)g_A18230;
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C x2

// ---- region L_00652E7D (0x00652E7D, lift 5272-5361) join
//      preds: L_00652E3B, L_00652E66
//      goto exits: L_00652EC0, L_00652F6A, L_0065302B
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x464
    (void)self->m_00CC; (void)self->m_0464;
//      globals: 0xA176A0 0xA176E0 0xA177D8
    (void)g_A176A0; (void)g_A176E0; (void)g_A177D8;
//      calls (guest VA order):
    sub_0040F960(); // 0x0040F960
    sub_0040F9C0(); // 0x0040F9C0
    CipowThunk(); // 0x008F1C0C

// ---- region L_00652F50 (0x00652F50, lift 5362-5367) LOOP HEAD (back edge from L_0065302B)
//      preds: L_0065302B
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652F52 (0x00652F52, lift 5368-5377) LOOP HEAD (back edge from L_0065302B)
//      preds: L_0065302B
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652F6A (0x00652F6A, lift 5378-5470) join
//      preds: L_00652EC0, L_00652F0C
//      goto exits: L_00652F50, L_00652F52, L_00653041, L_0065305E, L_00653079, L_006533D5
//      reconstructed below at the structural level.
//      globals: 0xEAED9C 0xEB8FA8
    (void)g_EAED9C; (void)g_EB8FA8;
//      calls (guest VA order):
    IsStateGateOpen(); // 0x0064B6E0

// ---- region L_00653079 (0x00653079, lift 5471-5606) join
//      preds: L_00652F6A, L_00653041, L_0065305E
//      goto exits: L_006530C8, L_006530FC, L_0065310F, L_0065312A, L_0065313B, L_00653145, L_00653158, L_0065315A
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C
    (void)self->m_009C;
//      globals: 0xA176D8 0xA177F0
    (void)g_A176D8; (void)g_A177F0;

// ---- region L_0065315A (0x0065315A, lift 5607-5664) join
//      preds: L_00653079, L_006530C8, L_00653145
//      goto exits: L_00653175, L_006531AD, L_006531BB, L_006531C9, L_006531D5, L_006531E1, L_006531E3, L_00653225, L_00653229
//      reconstructed below at the structural level.
//      indirect call site(s): 00653195
//      @this ebx fields: +0xCC
    (void)self->m_00CC;

// ---- region L_006531D5 (0x006531D5, lift 5665-5684) join
//      preds: L_006531AD, L_006531BB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0
    (void)g_A176D0;

// ---- region L_006531F7 (0x006531F7, lift 5685-5765) LOOP HEAD (back edge from L_00653229)
//      preds: L_00653229
//      goto exits: L_006531F7, L_00653262, L_00653288, L_006532B8, L_006532C2, L_006532CB, L_006532DA, L_006532E0
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0 0xA17738 0xA177E0
    (void)g_A176D0; (void)g_A17738; (void)g_A177E0;

// ---- region L_006532DA (0x006532DA, lift 5766-5767) join
//      preds: L_00653262, L_00653288, L_006532C2
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;

// ---- region L_006532E0 (0x006532E0, lift 5768-5792) join
//      preds: L_006531F7, L_00653262, L_00653288
//      goto exits: L_006532F9, L_00653316, L_00653331
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00653331 (0x00653331, lift 5793-5928) join
//      preds: L_006532E0, L_006532F9, L_00653316
//      goto exits: L_00653361, L_0065337C, L_00653389, L_0065338A, L_00653398, L_006533DD, L_006533E1, L_0065341C, L_00653429, L_0065342B, L_00653510
//      reconstructed below at the structural level.
//      @this ebx fields: +0x348 +0x41C +0x810
    (void)self->m_0348; (void)self->m_041C; (void)self->m_0810;
//      globals: 0xA17738
    (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420 x2

// ---- region L_0065342B (0x0065342B, lift 5929-6068) join
//      preds: L_006533E1, L_0065341C
//      goto exits: L_0065345C, L_00653460, L_00653487, L_0065349C, L_006534A0, L_006534BD, L_006534C3, L_006534C5, L_006534E5, L_006534F8, L_006534FA
//      reconstructed below at the structural level.
//      globals: 0xA17740 0xA177D8 0xA177F0 0xA180C0
    (void)g_A17740; (void)g_A177D8; (void)g_A177F0; (void)g_A180C0;

// ---- region L_006534FA (0x006534FA, lift 6069-6127) join
//      preds: L_006534C5, L_006534E5
//      goto exits: L_00653548, L_00653559, L_0065355B, L_00653571
//      reconstructed below at the structural level.
//      globals: 0xA177F0
    (void)g_A177F0;

// ---- region L_0065355B (0x0065355B, lift 6128-6145) join
//      preds: L_00653510, L_00653548
//      reconstructed below at the structural level.
//      globals: 0xA17740
    (void)g_A17740;

// ---- region L_00653583 (0x00653583, lift 6146-6284) join
//      preds: L_00651936, L_006519F7, L_00651A1B
//      goto exits: L_006535AC, L_006535D4, L_0065360D, L_0065362B, L_0065364C, L_0065365B, L_0065367A, L_00653758
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x420
    (void)self->m_00CC; (void)self->m_0420;
//      globals: 0xA176D0 0xA17740 0xA17750 0xA17AD8 0xA17CE8 0xA17E00 0xA18780
    (void)g_A176D0; (void)g_A17740; (void)g_A17750; (void)g_A17AD8; (void)g_A17CE8; (void)g_A17E00; (void)g_A18780;

// ---- region L_0065367A (0x0065367A, lift 6285-6494) join LOOP HEAD (back edge from L_00653765)
//      preds: L_0065362B, L_00653765
//      goto exits: L_0065367A, L_006536BC, L_006536FE, L_00653733, L_00653765, L_00653770, L_00653781, L_0065379E, L_006537AD, L_006537BB, L_006539C5, L_006539C9, L_006539CB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C
    (void)self->m_048C;
//      globals: 0xA18778
    (void)g_A18778;

// ---- region L_006537BB (0x006537BB, lift 6495-6532) join
//      preds: L_00653733, L_00653781
//      goto exits: L_006537E6, L_006537F3
//      reconstructed below at the structural level.
//      globals: 0xA177E0 0xA17F10
    (void)g_A177E0; (void)g_A17F10;

// ---- region L_006537F3 (0x006537F3, lift 6533-6586) join
//      preds: L_006537BB, L_006537E6
//      goto exits: L_00653847, L_00653854, L_006538D5
//      reconstructed below at the structural level.
//      globals: 0xA17AD8
    (void)g_A17AD8;

// ---- region L_00653854 (0x00653854, first insn 0x00653856, lift 6587-6656) join
//      preds: L_006537F3, L_00653847
//      goto exits: L_00653865, L_0065387E, L_0065388D, L_006538A4, L_006538BC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006538A4 (0x006538A4, first insn 0x006538A6, lift 6657-6745) join LOOP HEAD (back edge from L_006538CF)
//      preds: L_00653865, L_006538CF
//      goto exits: L_006538A4, L_006538CF, L_006538D7, L_006538FE, L_00653915, L_00653917
//      reconstructed below at the structural level.
//      globals: 0xA17CD8 0xA18708
    (void)g_A17CD8; (void)g_A18708;

// ---- region L_00653917 (0x00653917, lift 6746-6812) join
//      preds: L_006538D7, L_006538FE
//      goto exits: L_00653953, L_0065395B, L_00653978, L_00653985
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0xA177E0
    (void)g_A177E0;
//      calls (guest VA order):
    IndexToEntry(); // 0x006495A0 x3

// ---- region L_00653985 (0x00653985, lift 6813-6834) join
//      preds: L_0065395B, L_00653978
//      goto exits: L_006539AC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539A2 (0x006539A2, lift 6835-6874) LOOP HEAD (back edge from L_006539AC)
//      preds: L_006539AC
//      goto exits: L_006539A2, L_006539CB, L_006539E5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539CB (0x006539CB, lift 6875-6889) join
//      preds: L_0065367A, L_006536BC, L_006539C5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539E5 (0x006539E5, lift 6890-7103) join
//      preds: L_006539A2, L_006539AC
//      goto exits: L_00653A89, L_00653A8B, L_00653AE2, L_00653AE4, L_00653BB4, L_00653BC3, L_00653BC5
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x992374 0xA176E0 0xA17740 0xA17748 0xA177D8 0xA178D0 0xA17E10 0xA17EA8 0xA18790
    (void)g_94677C; (void)g_992374; (void)g_A176E0; (void)g_A17740; (void)g_A17748; (void)g_A177D8; (void)g_A178D0; (void)g_A17E10; (void)g_A17EA8; (void)g_A18790;
//      calls (guest VA order):
    sub_00655480(); // 0x00655480
    sub_00833030(); // 0x00833030 x2
    CipowThunk(); // 0x008F1C0C x3

// ---- region L_00653BC5 (0x00653BC5, lift 7104-7112) join
//      preds: L_00653AE4, L_00653BB4
//      reconstructed below at the structural level.
//      globals: 0xA17CD8 0xA18708
    (void)g_A17CD8; (void)g_A18708;

// ---- region L_00653BD5 (0x00653BD5, lift 7113-7577) join
//      preds: L_006516BD, L_006517A0, L_006517C2
//      goto exits: L_00653DED, L_00653EF1, L_00653EF3, L_00653F28, L_00653F2A, L_00653FA8, L_0065400E, L_00654010, L_00654045, L_00654047, L_006540C0, L_0065423C, L_00654243, L_00654258, L_00654285, L_00654293, L_00654395, L_00654397, L_006543B3, L_006543B7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xF8 +0x558 +0x810 +0x844 +0x89C +0xBE8 +0xC3C
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00F8; (void)self->m_0558; (void)self->m_0810; (void)self->m_0844;
    (void)self->m_089C; (void)self->m_0BE8; (void)self->m_0C3C;
//      globals: 0x625D90 0x98BCBC 0xA176A0 0xA17CE8 0xA90960
    (void)g_625D90; (void)g_98BCBC; (void)g_A176A0; (void)g_A17CE8; (void)g_A90960;
//      calls (guest VA order):
    sub_00837FE0(); // 0x00837FE0
    sub_005E3EB0(); // 0x005E3EB0 x4
    sub_00838050(); // 0x00838050
    sub_008380C0(); // 0x008380C0 x2
    sub_0040F9C0(); // 0x0040F9C0 x2
    sub_0040F960(); // 0x0040F960 x2
    DestroySequenceVector(); // 0x008C69E3
    sub_0061EE60(); // 0x0061EE60
    sub_00837CA0(); // 0x00837CA0
    sub_004188E0(); // 0x004188E0 x12
    sub_006499A0(); // 0x006499A0
    sub_0065FC90(); // 0x0065FC90

// ---- region L_006543B7 (0x006543B7, lift 7578-7703) join
//      preds: L_00654293, L_00654397
//      goto exits: L_006544E4, L_0065451E, L_006545DC, L_006545F2
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBEC
    (void)self->m_0BEC;
//      globals: 0xA177F0 0xA17840 0xA17A98
    (void)g_A177F0; (void)g_A17840; (void)g_A17A98;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0
    sub_008F1BFA(); // 0x008F1BFA x2

// ---- region L_00654547 (0x00654547, lift 7704-7708) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00654549 (0x00654549, lift 7709-7792) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      goto exits: L_00654547, L_00654549, L_0065465B
//      reconstructed below at the structural level.
//      @this ebx fields: +0x628 +0x62C +0x630 +0x634 +0x638 +0x63C
    (void)self->m_0628; (void)self->m_062C; (void)self->m_0630; (void)self->m_0634; (void)self->m_0638; (void)self->m_063C;
//      globals: 0xA176A0 0xA179A8
    (void)g_A176A0; (void)g_A179A8;
//      calls (guest VA order):
    Vec3Subtract(); // 0x00410140
    sub_0040F960(); // 0x0040F960

// ---- region L_0065465B (0x0065465B, lift 7793-7970) join
//      preds: L_00654549, L_006545F2
//      goto exits: L_00654738, L_00654763, L_0065477C, L_0065478D, L_006547A2, L_006547C0, L_006547CF, L_006547EE, L_00654861, L_00654863, L_0065488A, L_006548A1, L_006548AB, L_006548D5, L_006550C5
//      reconstructed below at the structural level.
//      indirect call site(s): 006547DD, 006547EC, 006547F5
//      @this ebx fields: +0x9C +0xEC +0xF0 +0x348 +0x844 +0xBF4
    (void)self->m_009C; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0348; (void)self->m_0844; (void)self->m_0BF4;
//      globals: 0xA17738 0xA17A68 0xA17DA4
    (void)g_A17738; (void)g_A17A68; (void)g_A17DA4;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0 x4
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_0076A420(); // 0x0076A420
    sub_0065E110(); // 0x0065E110

// ---- region L_006548D5 (0x006548D5, lift 7971-8125) join
//      preds: L_00654863, L_006548A1, L_006548AB
//      goto exits: L_0065493B, L_0065497C, L_00654A41, L_00654A9A, L_00654B4A, L_00654D32, L_00654EB8
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C +0xCC +0xFC +0x38C +0x48C +0x810
    (void)self->m_009C; (void)self->m_00CC; (void)self->m_00FC; (void)self->m_038C; (void)self->m_048C; (void)self->m_0810;
//      globals: 0x98CF10 0x99A784 0x9BE4A0 0xA17738
    (void)g_98CF10; (void)g_99A784; (void)g_9BE4A0; (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420
    sub_0076A1C0(); // 0x0076A1C0
    sub_00672660(); // 0x00672660
    sub_00833030(); // 0x00833030
    sub_00668C90(); // 0x00668C90
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    sub_008386E0(); // 0x008386E0 x2
    sub_00690940(); // 0x00690940 x2
    sub_0041D9C0(); // 0x0041D9C0
    sub_00837BC0(); // 0x00837BC0
    sub_008379F0(); // 0x008379F0
    sub_004122B0(); // 0x004122B0
    sub_00617C60(); // 0x00617C60

// ---- region L_00654B4A (0x00654B4A, lift 8126-8286) join
//      preds: L_0065493B, L_0065497C, L_00654A41
//      goto exits: L_00654BC7, L_00654BFD, L_00654C2B, L_00654C2D, L_00654C6B, L_00654D32
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x348 +0x810 +0xBE8
    (void)self->m_00CC; (void)self->m_0348; (void)self->m_0810; (void)self->m_0BE8;
//      globals: 0x992374 0x9BE4A0 0xA177E0 0xA18748 0xEAEEA8
    (void)g_992374; (void)g_9BE4A0; (void)g_A177E0; (void)g_A18748; (void)g_EAEEA8;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90
    sub_00412300(); // 0x00412300
    sub_008388D0(); // 0x008388D0
    ApplyIndexedValue(); // 0x0076B750
    sub_0065F250(); // 0x0065F250
    sub_00433D40(); // 0x00433D40
    sub_00433D20(); // 0x00433D20
    sub_0040F960(); // 0x0040F960

// ---- region L_00654D32 (0x00654D32, lift 8287-8406) join
//      preds: L_006548D5, L_00654C6B
//      goto exits: L_00654DED, L_00654E37, L_00654E5C, L_00654E6D, L_00654EA7
//      reconstructed below at the structural level.
//      indirect call site(s): 00654D3E
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x946774 0xA177E0
    (void)g_946774; (void)g_A177E0;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90 x6

// ---- region L_00654E6D (0x00654E6D, lift 8407-8467) join
//      preds: L_00654E37, L_00654E5C
//      goto exits: L_00654EF1, L_00654EFB, L_00654F01
//      reconstructed below at the structural level.
//      indirect call site(s): 00654EBF
//      globals: 0xA176A0 0xA17740 0xA17AE8
    (void)g_A176A0; (void)g_A17740; (void)g_A17AE8;

// ---- region L_00654F01 (0x00654F01, lift 8468-8549) join
//      preds: L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//      goto exits: L_00654F8F, L_00654FA8, L_00655029, L_00655042
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xFC +0x100
    (void)self->m_00CC; (void)self->m_00FC; (void)self->m_0100;
//      calls (guest VA order):
    sub_00658EB0(); // 0x00658EB0 x2
    sub_004188E0(); // 0x004188E0 x2
    sub_004C1920(); // 0x004C1920 x2
    sub_004C1B30(); // 0x004C1B30 x2
    sub_0041D9C0(); // 0x0041D9C0 x2

// ---- region L_00655042 (0x00655042, lift 8550-8743) join
//      preds: L_00654F01, L_00654FA8
//      goto exits: L_00655068, L_0065506B, L_0065508F, L_006550B0, L_006550B2, L_00655100, L_0065510A, L_0065513C, L_00655183, L_00655185, L_0065519A, L_006551B5, L_006551B7, L_006551CC, L_006551F6, L_00655206, L_00655221, L_00655223, L_00655235, L_00655250 ...
//      reconstructed below at the structural level.
//      indirect call site(s): 006550E4, 006550FE, 0065512E
//      @this ebx fields: +0xD0 +0x34C +0x810 +0x848 +0x85C +0x9E4 +0xC1C
    (void)self->m_00D0; (void)self->m_034C; (void)self->m_0810; (void)self->m_0848; (void)self->m_085C; (void)self->m_09E4;
    (void)self->m_0C1C;
//      globals: 0xA176A0
    (void)g_A176A0;
//      calls (guest VA order):
    sub_00642B30(); // 0x00642B30
    sub_00642870(); // 0x00642870

// ---- region L_00655272 (0x00655272, lift 8744-8745) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00655274 (0x00655274, lift 8746-8747) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0065527B (0x0065527B, lift 8748-8873) join
//      preds: L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
//      goto exits: L_006552A9, L_00655312, L_0065532E, L_0065534A, L_0065537F, L_006553B4, L_006553B6
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0xEC +0xF0 +0x890 +0x894 +0x898 +0xC3C +0xC78
    (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0890; (void)self->m_0894; (void)self->m_0898;
    (void)self->m_0C3C; (void)self->m_0C78;
//      calls (guest VA order):
    sub_0064BBF0(); // 0x0064BBF0
    DispatchListNodes(); // 0x00677210
    sub_0066EB40(); // 0x0066EB40
    sub_0066EC40(); // 0x0066EC40
    sub_0066ED70(); // 0x0066ED70
    sub_00671940(); // 0x00671940
    sub_00405B40(); // 0x00405B40
    sub_008C68A1(); // 0x008C68A1

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 8837 lines, 501 labels; @branches 420, @indirect 20.
// ABI: ret 0xC (3 stack dwords), 2 guest argument dword(s) beside the object.
// Frame: no prologue - this is a mid-body entry point; it runs on the frame of the caller-side path and returns through the shared epilogue.
// Family: one of the 20 entries into the shared car body that ends at 0x00655400 (same code, different entry states).
// First join/state head: L_00650039 (lift line 67).
// Loop heads (labels with a back edge): 24: L_0065049F, L_0065055A, L_00650879, L_00650907, L_00650B50, L_0065120E, L_00651210, L_0065144E, L_00651458, L_00652666, L_00652668, L_00652A33 ...
// Exit: 006553E7.
//
// @lift 0064FDAB
// @this ebx
// @class clMakeCarBaseGiant
// @branches 420
// @indirect 20
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_00650039 (0x00650039): <- L_0064FDF2, L_0064FE14
//   L_00650239 (0x00650239): <- L_006501CA, L_00650228
//   L_00650280 (0x00650280): <- L_00650239, L_00650271
//   L_00650331 (0x00650331): <- L_006502FB, L_00650316
//   L_006503AC (0x006503AC): <- L_0065034A, L_00650376
//   L_00650408 (0x00650408): <- L_006503DE, L_006503FC
//   L_0065049F (0x0065049F): <- L_006504F3  [loop back: L_006504F3]
//   L_0065055A (0x0065055A): <- L_0065058C  [loop back: L_0065058C]
//   L_006506E5 (0x006506E5): <- L_006506B5, L_006506D6
//   L_00650758 (0x00650758): <- L_00650728, L_0065074B
//   L_00650795 (0x00650795): <- L_00650758, L_00650786
//   L_006507D1 (0x006507D1): <- L_00650795, L_006507B6
//   L_00650858 (0x00650858): <- L_00650808, L_0065084B
//   L_00650879 (0x00650879): <- L_00650879  [loop back: L_00650879]
//   L_00650907 (0x00650907): <- L_0065093B  [loop back: L_0065093B]
//   L_00650947 (0x00650947): <- L_006508D3, L_00650907, L_0065091C
//   L_006509F2 (0x006509F2): <- L_006509AC, L_006509D9
//   L_00650B50 (0x00650B50): <- L_00650B50  [loop back: L_00650B50]
//   L_00650D53 (0x00650D53): <- L_00650B67, L_00650D40
//   L_00650F58 (0x00650F58): <- L_00650F28, L_00650F3F
//   L_00650F9F (0x00650F9F): <- L_00650F58, L_00650F8C
//   L_00650FEC (0x00650FEC): <- L_00650F9F, L_00650FD1
//   L_006511F7 (0x006511F7): <- L_006511BB, L_006511E4
//   L_0065120E (0x0065120E): <- L_00651237  [loop back: L_00651237]
//   L_00651210 (0x00651210): <- L_00651237  [loop back: L_00651237]
//   L_00651265 (0x00651265): <- L_00651210, L_00651246
//   L_00651317 (0x00651317): <- L_00651265, L_00651300
//   L_006513F9 (0x006513F9): <- L_006513AC, L_006513DC
//   L_006513FD (0x006513FD): <- L_006513AC, L_006513DC
//   L_0065144E (0x0065144E): <- L_006514A6  [loop back: L_006514A6]
//   L_00651458 (0x00651458): <- L_006513FD, L_006514A6  [loop back: L_006514A6]
//   L_00651559 (0x00651559): <- L_00651526, L_00651542
//   L_00651561 (0x00651561): <- L_006514C5, L_006514F4
//   L_0065156F (0x0065156F): <- L_00651491, L_00651514
//   L_00652342 (0x00652342): <- L_00652235, L_00652297, L_006522A9
//   L_0065241D (0x0065241D): <- L_0065239B, L_006523DB
//   L_00652465 (0x00652465): <- L_0065241D, L_0065244A
//   L_00652556 (0x00652556): <- L_00652488, L_00652517, L_0065253E
//   L_0065261A (0x0065261A): <- L_006525B1, L_00652601
//   L_00652666 (0x00652666): <- L_00652697  [loop back: L_00652697]
//   L_00652668 (0x00652668): <- L_00652697  [loop back: L_00652697]
//   L_00652826 (0x00652826): <- L_006527DD, L_0065280E
//   L_0065295A (0x0065295A): <- L_00652913, L_0065294B
//   L_006529B1 (0x006529B1): <- L_0065295A, L_0065298F
//   L_006529B3 (0x006529B3): <- L_006528A0, L_006528F4, L_0065299B
//   L_00652A33 (0x00652A33): <- L_006529E0, L_00652AC2  [loop back: L_00652AC2]
//   L_00652BCB (0x00652BCB): <- L_00652A72, L_00652AE4, L_00652B34
//   L_00652C13 (0x00652C13): <- L_00652BCB, L_00652C02
//   L_00652C67 (0x00652C67): <- L_00652C13, L_00652C50
//   L_00652CBB (0x00652CBB): <- L_00652CF2  [loop back: L_00652CF2]
//   L_00652CBD (0x00652CBD): <- L_00652C67, L_00652C93, L_00652CF2  [loop back: L_00652CF2]
//   L_00652D12 (0x00652D12): <- L_00652CBD, L_00652D01
//   L_00652D61 (0x00652D61): <- L_00652D8F  [loop back: L_00652D8F]
//   L_00652D63 (0x00652D63): <- L_00652D8F  [loop back: L_00652D8F]
//   L_00652E7D (0x00652E7D): <- L_00652E3B, L_00652E66
//   L_00652F50 (0x00652F50): <- L_0065302B  [loop back: L_0065302B]
//   L_00652F52 (0x00652F52): <- L_0065302B  [loop back: L_0065302B]
//   L_00652F6A (0x00652F6A): <- L_00652EC0, L_00652F0C
//   L_00653079 (0x00653079): <- L_00652F6A, L_00653041, L_0065305E
//   L_0065315A (0x0065315A): <- L_00653079, L_006530C8, L_00653145
//   L_006531D5 (0x006531D5): <- L_006531AD, L_006531BB
//   L_006531F7 (0x006531F7): <- L_00653229  [loop back: L_00653229]
//   L_006532DA (0x006532DA): <- L_00653262, L_00653288, L_006532C2
//   L_006532E0 (0x006532E0): <- L_006531F7, L_00653262, L_00653288
//   L_00653331 (0x00653331): <- L_006532E0, L_006532F9, L_00653316
//   L_0065342B (0x0065342B): <- L_006533E1, L_0065341C
//   L_006534FA (0x006534FA): <- L_006534C5, L_006534E5
//   L_0065355B (0x0065355B): <- L_00653510, L_00653548
//   L_00653583 (0x00653583): <- L_00651936, L_006519F7, L_00651A1B
//   L_0065367A (0x0065367A): <- L_0065362B, L_00653765  [loop back: L_00653765]
//   L_006537BB (0x006537BB): <- L_00653733, L_00653781
//   L_006537F3 (0x006537F3): <- L_006537BB, L_006537E6
//   L_00653854 (0x00653854): <- L_006537F3, L_00653847
//   L_006538A4 (0x006538A4): <- L_00653865, L_006538CF  [loop back: L_006538CF]
//   L_00653917 (0x00653917): <- L_006538D7, L_006538FE
//   L_00653985 (0x00653985): <- L_0065395B, L_00653978
//   L_006539A2 (0x006539A2): <- L_006539AC  [loop back: L_006539AC]
//   L_006539CB (0x006539CB): <- L_0065367A, L_006536BC, L_006539C5
//   L_006539E5 (0x006539E5): <- L_006539A2, L_006539AC
//   L_00653BC5 (0x00653BC5): <- L_00653AE4, L_00653BB4
//   L_00653BD5 (0x00653BD5): <- L_006516BD, L_006517A0, L_006517C2
//   L_006543B7 (0x006543B7): <- L_00654293, L_00654397
//   L_00654547 (0x00654547): <- L_006545DC  [loop back: L_006545DC]
//   L_00654549 (0x00654549): <- L_006545DC  [loop back: L_006545DC]
//   L_0065465B (0x0065465B): <- L_00654549, L_006545F2
//   L_006548D5 (0x006548D5): <- L_00654863, L_006548A1, L_006548AB
//   L_00654B4A (0x00654B4A): <- L_0065493B, L_0065497C, L_00654A41
//   L_00654D32 (0x00654D32): <- L_006548D5, L_00654C6B
//   L_00654E6D (0x00654E6D): <- L_00654E37, L_00654E5C
//   L_00654F01 (0x00654F01): <- L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//   L_00655042 (0x00655042): <- L_00654F01, L_00654FA8
//   L_00655272 (0x00655272): <- L_00655235, L_00655250, L_0065525E
//   L_00655274 (0x00655274): <- L_00655235, L_00655250, L_0065525E
//   L_0065527B (0x0065527B): <- L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
// ===== loops (head, back edges, span of the loop region) ===================
//   L_0065049F (0x0065049F): head line 541, back from L_006504F3, span 541-576
//   L_0065055A (0x0065055A): head line 617, back from L_0065058C, span 617-649
//   L_00650879 (0x00650879): head line 1100, back from L_00650879, span 1100-1100
//   L_00650907 (0x00650907): head line 1172, back from L_0065093B, span 1172-1206
//   L_00650B50 (0x00650B50): head line 1456, back from L_00650B50, span 1456-1456
//   L_0065120E (0x0065120E): head line 2040, back from L_00651237, span 2040-2069
//   L_00651210 (0x00651210): head line 2046, back from L_00651237, span 2046-2069
//   L_0065144E (0x0065144E): head line 2328, back from L_006514A6, span 2328-2373
//   L_00651458 (0x00651458): head line 2330, back from L_006514A6, span 2330-2373
//   L_00652666 (0x00652666): head line 3927, back from L_00652697, span 3927-3956
//   L_00652668 (0x00652668): head line 3933, back from L_00652697, span 3933-3956
//   L_00652A33 (0x00652A33): head line 4553, back from L_00652AC2, span 4553-4627
//   L_00652CBB (0x00652CBB): head line 4945, back from L_00652CF2, span 4945-4979
//   L_00652CBD (0x00652CBD): head line 4951, back from L_00652CF2, span 4951-4979
//   L_00652D61 (0x00652D61): head line 5055, back from L_00652D8F, span 5055-5089
//   L_00652D63 (0x00652D63): head line 5060, back from L_00652D8F, span 5060-5089
//   L_00652F50 (0x00652F50): head line 5326, back from L_0065302B, span 5326-5402
//   L_00652F52 (0x00652F52): head line 5332, back from L_0065302B, span 5332-5402
//   L_006531F7 (0x006531F7): head line 5649, back from L_00653229, span 5649-5671
//   L_0065367A (0x0065367A): head line 6249, back from L_00653765, span 6249-6379
//   L_006538A4 (0x006538A4): head line 6621, back from L_006538CF, span 6621-6650
//   L_006539A2 (0x006539A2): head line 6799, back from L_006539AC, span 6799-6806
//   L_00654547 (0x00654547): head line 7668, back from L_006545DC, span 7668-7713
//   L_00654549 (0x00654549): head line 7673, back from L_006545DC, span 7673-7713
uint32_t SharedCarBodyEntry_0064FDAB(clMakeCarBaseGiant *self, ...)
{
    (void)self;
// ---- entry region (0x0064FDAB, lift 1-66)
//      goto exits: L_0064FDF2, L_0064FE14, L_00650039
//      reconstructed below at the structural level.
//      globals: 0x992668
    (void)g_992668;

// ---- region L_00650039 (0x00650039, lift 67-248) join
//      preds: L_0064FDF2, L_0064FE14
//      goto exits: L_00650078, L_00650088, L_00650120, L_00650144, L_00650188, L_00650198, L_006501CA, L_00650228, L_00650239, L_00651057
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xEC +0xF0 +0x3A4 +0x848 +0x854 +0x858 +0x85C +0xBEC +0xBF4
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_03A4; (void)self->m_0848;
    (void)self->m_0854; (void)self->m_0858; (void)self->m_085C; (void)self->m_0BEC; (void)self->m_0BF4;
//      globals: 0xEAED9C
    (void)g_EAED9C;
//      calls (guest VA order):
    sub_0065E010(); // 0x0065E010
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_00658FA0(); // 0x00658FA0
    sub_0065D870(); // 0x0065D870
    sub_00648E60(); // 0x00648E60
    SyncFromGlobal(); // 0x00648B70
    sub_006417F0(); // 0x006417F0
    sub_00642920(); // 0x00642920
    CopyTargetVec3(); // 0x00874140
    sub_00649180(); // 0x00649180
    sub_0064A3D0(); // 0x0064A3D0
    sub_00620AD0(); // 0x00620AD0
    CipowThunk(); // 0x008F1C0C

// ---- region L_00650239 (0x00650239, first insn 0x0065023B, lift 249-300) join
//      preds: L_006501CA, L_00650228
//      goto exits: L_00650271, L_00650280
//      reconstructed below at the structural level.
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C

// ---- region L_00650280 (0x00650280, lift 301-359) join
//      preds: L_00650239, L_00650271
//      goto exits: L_006502FB, L_00650316, L_00650331
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x94677C 0x996C30 0xA17740
    (void)g_94677C; (void)g_996C30; (void)g_A17740;

// ---- region L_00650331 (0x00650331, lift 360-433) join
//      preds: L_006502FB, L_00650316
//      goto exits: L_0065034A, L_00650376, L_006503A8, L_006503AA, L_006503AC
//      reconstructed below at the structural level.
//      @this ebx fields: +0x814
    (void)self->m_0814;
//      globals: 0x992264 0xA176D8
    (void)g_992264; (void)g_A176D8;

// ---- region L_006503AC (0x006503AC, lift 434-479) join
//      preds: L_0065034A, L_00650376
//      goto exits: L_006503D4, L_006503DE, L_006503FC, L_00650406, L_00650408
//      reconstructed below at the structural level.
//      @this ebx fields: +0x810
    (void)self->m_0810;
//      globals: 0xA17738
    (void)g_A17738;

// ---- region L_00650408 (0x00650408, lift 480-540) join
//      preds: L_006503DE, L_006503FC
//      goto exits: L_00650437, L_0065043A, L_0065048E, L_0065049D, L_006504F3
//      reconstructed below at the structural level.
//      indirect call site(s): 00650424, 0065043A
//      @this ebx fields: +0x484 +0xAEC
    (void)self->m_0484; (void)self->m_0AEC;
//      globals: 0xA17748 0xA178C0 0xA179B0
    (void)g_A17748; (void)g_A178C0; (void)g_A179B0;
//      calls (guest VA order):
    __ftol2(); // 0x008F1A20

// ---- region L_0065049F (0x0065049F, lift 541-616) LOOP HEAD (back edge from L_006504F3)
//      preds: L_006504F3
//      goto exits: L_0065049F, L_006504D5, L_006504FC, L_006504FF, L_00650556, L_00650588, L_0065058C
//      reconstructed below at the structural level.
//      indirect call site(s): 006504BB, 006504E8
//      @this ebx fields: +0xAEC +0xAED +0xC44
    (void)self->m_0AEC; (void)self->m_0AED; (void)self->m_0C44;
//      globals: 0xA178C0 0xA179B0
    (void)g_A178C0; (void)g_A179B0;
//      calls (guest VA order):
    CarIdToIndex(); // 0x00672B00
    GetCarTableEntry(); // 0x00625970
    __ftol2(); // 0x008F1A20

// ---- region L_0065055A (0x0065055A, lift 617-828) LOOP HEAD (back edge from L_0065058C)
//      preds: L_0065058C
//      goto exits: L_0065055A, L_00650595, L_00650598, L_006505DB, L_00650623, L_00650626, L_00650667, L_00650669, L_0065066D, L_00650687, L_0065068C, L_006506AA, L_006506B5, L_006506D6, L_006506E5
//      reconstructed below at the structural level.
//      indirect call site(s): 00650572, 0065057D, 0065060D, 00650618
//      @this ebx fields: +0xCC +0x848 +0x85C +0xAED
    (void)self->m_00CC; (void)self->m_0848; (void)self->m_085C; (void)self->m_0AED;
//      globals: 0xA17880 0xA178C0 0xA17990 0xA179B0
    (void)g_A17880; (void)g_A178C0; (void)g_A17990; (void)g_A179B0;
//      calls (guest VA order):
    __ftol2(); // 0x008F1A20 x2
    helper_clItemObsess_0064B720(); // 0x0064B720 x2

// ---- region L_006506E5 (0x006506E5, lift 829-918) join
//      preds: L_006506B5, L_006506D6
//      goto exits: L_00650715, L_00650726, L_00650728, L_0065074B, L_00650758, L_006507EC
//      reconstructed below at the structural level.
//      globals: 0xA176D8 0xA17D60 0xA17F58
    (void)g_A176D8; (void)g_A17D60; (void)g_A17F58;

// ---- region L_00650758 (0x00650758, lift 919-966) join
//      preds: L_00650728, L_0065074B
//      goto exits: L_00650786, L_00650795
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650795 (0x00650795, lift 967-1009) join
//      preds: L_00650758, L_00650786
//      goto exits: L_006507B6, L_006507CF, L_006507D1
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006507D1 (0x006507D1, lift 1010-1083) join
//      preds: L_00650795, L_006507B6
//      goto exits: L_00650808, L_0065084B, L_00650858
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA17738 0xA177E0
    (void)g_A17738; (void)g_A177E0;

// ---- region L_00650858 (0x00650858, lift 1084-1099) join
//      preds: L_00650808, L_0065084B
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBF4
    (void)self->m_0BF4;
//      globals: 0x996C70
    (void)g_996C70;

// ---- region L_00650879 (0x00650879, lift 1100-1171) LOOP HEAD (back edge from L_00650879)
//      preds: L_00650879
//      goto exits: L_00650879, L_0065088A, L_006508A5, L_006508D3, L_006508FF, L_0065091C, L_00650947
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C
    (void)self->m_048C;
//      globals: 0x996C74 0x996CDC 0xA17C30 0xA187B0 0xEAEF50
    (void)g_996C74; (void)g_996CDC; (void)g_A17C30; (void)g_A187B0; (void)g_EAEF50;

// ---- region L_00650907 (0x00650907, lift 1172-1218) LOOP HEAD (back edge from L_0065093B)
//      preds: L_0065093B
//      goto exits: L_00650907, L_0065093B, L_00650945, L_00650947
//      reconstructed below at the structural level.
//      globals: 0x99265C 0xA17F40
    (void)g_99265C; (void)g_A17F40;

// ---- region L_00650947 (0x00650947, lift 1219-1341) join
//      preds: L_006508D3, L_00650907, L_0065091C
//      goto exits: L_00650986, L_00650988, L_006509A6, L_006509A8, L_006509AA, L_006509AC, L_006509D9, L_006509F0, L_006509F2
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x996C30 0xA17740
    (void)g_94677C; (void)g_996C30; (void)g_A17740;

// ---- region L_006509F2 (0x006509F2, lift 1342-1455) join
//      preds: L_006509AC, L_006509D9
//      goto exits: L_00650A18, L_00650A29, L_00650A2B, L_00650AB1, L_00650AB3, L_00650AE1, L_00650B02, L_00650B67, L_00651002
//      reconstructed below at the structural level.
//      indirect call site(s): 00650AD9
//      @this ebx fields: +0xCC +0xEC +0xF0 +0x810 +0x848
    (void)self->m_00CC; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0810; (void)self->m_0848;
//      globals: 0x64ED00 0xEAEDF4 0xEAEF40
    (void)g_64ED00; (void)g_EAEDF4; (void)g_EAEF40;
//      calls (guest VA order):
    sub_0087CB40(); // 0x0087CB40

// ---- region L_00650B50 (0x00650B50, lift 1456-1599) LOOP HEAD (back edge from L_00650B50)
//      preds: L_00650B50
//      goto exits: L_00650B50, L_00650D40, L_00650D51, L_00650D53, L_00650EB0
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x46D
    (void)self->m_00CC; (void)self->m_046D;
//      globals: 0xA177D8 0xA17868
    (void)g_A177D8; (void)g_A17868;
//      calls (guest VA order):
    sub_0087CB40(); // 0x0087CB40

// ---- region L_00650D53 (0x00650D53, lift 1600-1777) join
//      preds: L_00650B67, L_00650D40
//      goto exits: L_00650EB2, L_00650EDB, L_00650EDD, L_00650EE9, L_00650EEC, L_00650F11, L_00650F26, L_00650F28, L_00650F3F, L_00650F58
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0x390 +0x810 +0x910 +0x914 +0x918 +0x950 +0x954 +0x958
    (void)self->m_00D0; (void)self->m_0390; (void)self->m_0810; (void)self->m_0910; (void)self->m_0914; (void)self->m_0918;
    (void)self->m_0950; (void)self->m_0954; (void)self->m_0958;
//      globals: 0xEAEDA0
    (void)g_EAEDA0;
//      calls (guest VA order):
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    StoreSubValue(); // 0x00676BF0

// ---- region L_00650F58 (0x00650F58, lift 1778-1813) join
//      preds: L_00650F28, L_00650F3F
//      goto exits: L_00650F8C, L_00650F9F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650F9F (0x00650F9F, lift 1814-1853) join
//      preds: L_00650F58, L_00650F8C
//      goto exits: L_00650FD1, L_00650FEA, L_00650FEC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650FEC (0x00650FEC, lift 1854-2022) join
//      preds: L_00650F9F, L_00650FD1
//      goto exits: L_00651022, L_0065104A, L_00651088, L_00651099, L_006510B6, L_006511BB, L_006511E4, L_006511F7, L_006517D9, L_00653BE7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xAAC +0xBF0
    (void)self->m_00CC; (void)self->m_0AAC; (void)self->m_0BF0;
//      globals: 0xA5C384 0xEAED9C 0xEAFF00 0xEAFF44
    (void)g_A5C384; (void)g_EAED9C; (void)g_EAFF00; (void)g_EAFF44;
//      calls (guest VA order):
    ResetTransformFloats(); // 0x00881BB0
    ForwardFloatToSlot1(); // 0x0065DF70
    sub_00633E70(); // 0x00633E70
    sub_0065B120(); // 0x0065B120
    clCarActDamageInSky__update(); // 0x00648AB0 x2
    clMakeCarBase__test_lock_bits(); // 0x00655410
    AbsFloat(); // 0x0041F220
    CipowThunk(); // 0x008F1C0C

// ---- region L_006511F7 (0x006511F7, lift 2023-2039) join
//      preds: L_006511BB, L_006511E4
//      goto exits: L_00651237
//      reconstructed below at the structural level.
//      globals: 0xA177F0
    (void)g_A177F0;

// ---- region L_0065120E (0x0065120E, lift 2040-2045) LOOP HEAD (back edge from L_00651237)
//      preds: L_00651237
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651210 (0x00651210, lift 2046-2100) LOOP HEAD (back edge from L_00651237)
//      preds: L_00651237
//      goto exits: L_0065120E, L_00651210, L_00651246, L_0065125B, L_00651265
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651265 (0x00651265, lift 2101-2180) join
//      preds: L_00651210, L_00651246
//      goto exits: L_00651300, L_00651315, L_00651317
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0x992668
    (void)g_992668;
//      calls (guest VA order):
    sub_0040FA40(); // 0x0040FA40 x2

// ---- region L_00651317 (0x00651317, lift 2181-2291) join
//      preds: L_00651265, L_00651300
//      goto exits: L_00651348, L_00651357, L_006513AC, L_006513DC, L_006513F9, L_006513FD
//      reconstructed below at the structural level.
//      indirect call site(s): 00651385, 006513A2
//      globals: 0x9434CC 0x943658 0x9BE4A0 0xA102E0 0xA10334 0xA17D20 0xA18208
    (void)g_9434CC; (void)g_943658; (void)g_9BE4A0; (void)g_A102E0; (void)g_A10334; (void)g_A17D20; (void)g_A18208;
//      calls (guest VA order):
    sub_00412300(); // 0x00412300
    sub_008F1BD6(); // 0x008F1BD6 x2

// ---- region L_006513F9 (0x006513F9, lift 2292-2299) join
//      preds: L_006513AC, L_006513DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006513FD (0x006513FD, lift 2300-2327) join
//      preds: L_006513AC, L_006513DC
//      goto exits: L_00651458, L_006514A6
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;
//      globals: 0xA17C60 0xA17F10
    (void)g_A17C60; (void)g_A17F10;
//      calls (guest VA order):
    sub_008F1C06(); // 0x008F1C06

// ---- region L_0065144E (0x0065144E, lift 2328-2329) LOOP HEAD (back edge from L_006514A6)
//      preds: L_006514A6
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;

// ---- region L_00651458 (0x00651458, lift 2330-2476) join LOOP HEAD (back edge from L_006514A6)
//      preds: L_006513FD, L_006514A6
//      goto exits: L_0065144E, L_00651458, L_00651491, L_006514C5, L_006514F1, L_006514F4, L_006514FE, L_00651514, L_00651526, L_00651542, L_00651559, L_00651561, L_0065156F
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;
//      globals: 0x9915B4 0xA17A50 0xA18480
    (void)g_9915B4; (void)g_A17A50; (void)g_A18480;

// ---- region L_00651559 (0x00651559, lift 2477-2482) join
//      preds: L_00651526, L_00651542
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651561 (0x00651561, lift 2483-2492) join
//      preds: L_006514C5, L_006514F4
//      reconstructed below at the structural level.
//      globals: 0xA17740
    (void)g_A17740;

// ---- region L_0065156F (0x0065156F, lift 2493-3527) join
//      preds: L_00651491, L_00651514
//      goto exits: L_00651662, L_00651664, L_006516BB, L_006516BD, L_006517A0, L_006517C2, L_00651862, L_006518CF, L_00651902, L_00651906, L_0065191C, L_0065192C, L_00651932, L_00651936, L_006519F7, L_00651A1B, L_00651A32, L_006521AD, L_006521B3, L_006521F4 ...
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x3E0 +0x5E8 +0x5EC +0x5F0 +0x608 +0x60C +0x610
    (void)self->m_00CC; (void)self->m_03E0; (void)self->m_05E8; (void)self->m_05EC; (void)self->m_05F0; (void)self->m_0608;
    (void)self->m_060C; (void)self->m_0610;
//      globals: 0x94677C 0x946784 0x94679C 0x948D5C 0x98BCBC 0x98BCD8 0x98BEE8 0x98C624 0x990F70 0x992374 0x99265C 0x9BE4A0 0xA176A0 0xA176E0 0xA17740 0xA17748 0xA17788 0xA177D8 0xA177F0 0xA178D0 0xA17C60 0xA17CD8 0xA17E10 0xA17EA8 0xA17F40 0xA18708 0xA18790 0xA18798 0xA8CFE4 0xEAED9C 0xEB8FA4 0xEB8FA8
    (void)g_94677C; (void)g_946784; (void)g_94679C; (void)g_948D5C; (void)g_98BCBC; (void)g_98BCD8; (void)g_98BEE8; (void)g_98C624; (void)g_990F70; (void)g_992374; (void)g_99265C; (void)g_9BE4A0; (void)g_A176A0; (void)g_A176E0; (void)g_A17740; (void)g_A17748; (void)g_A17788; (void)g_A177D8; (void)g_A177F0; (void)g_A178D0; (void)g_A17C60; (void)g_A17CD8; (void)g_A17E10; (void)g_A17EA8; (void)g_A17F40; (void)g_A18708; (void)g_A18790; (void)g_A18798; (void)g_A8CFE4; (void)g_EAED9C; (void)g_EB8FA4; (void)g_EB8FA8;
//      calls (guest VA order):
    sub_00833030(); // 0x00833030 x2
    CipowThunk(); // 0x008F1C0C x6
    sub_0040FA40(); // 0x0040FA40 x2
    sub_00874130(); // 0x00874130
    sub_00838840(); // 0x00838840 x2
    CarScaleRatio(); // 0x00873EC0

// ---- region L_00652342 (0x00652342, lift 3528-3640) join
//      preds: L_00652235, L_00652297, L_006522A9
//      goto exits: L_0065239B, L_006523C0, L_006523DB, L_006523F2, L_0065241D
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA177F0 0xA17AD8
    (void)g_A177F0; (void)g_A17AD8;
//      calls (guest VA order):
    CarScaleRatio(); // 0x00873EC0

// ---- region L_0065241D (0x0065241D, lift 3641-3691) join
//      preds: L_0065239B, L_006523DB
//      goto exits: L_0065244A, L_0065245F, L_00652465
//      reconstructed below at the structural level.
//      globals: 0x98BCD8
    (void)g_98BCD8;

// ---- region L_00652465 (0x00652465, lift 3692-3785) join
//      preds: L_0065241D, L_0065244A
//      goto exits: L_00652488, L_00652517, L_0065253E, L_00652554, L_00652556
//      reconstructed below at the structural level.
//      @this ebx fields: +0x46D
    (void)self->m_046D;
//      globals: 0x948D5C 0x992374 0xA17840 0xA17F30
    (void)g_948D5C; (void)g_992374; (void)g_A17840; (void)g_A17F30;

// ---- region L_00652556 (0x00652556, lift 3786-3883) join
//      preds: L_00652488, L_00652517, L_0065253E
//      goto exits: L_00652573, L_0065257F, L_006525A6, L_006525B1, L_00652601, L_00652618, L_0065261A
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0xEAEE80
    (void)g_EAEE80;
//      calls (guest VA order):
    EntryForValue(); // 0x00431240 x2

// ---- region L_0065261A (0x0065261A, lift 3884-3926) join
//      preds: L_006525B1, L_00652601
//      goto exits: L_00652637, L_00652697
//      reconstructed below at the structural level.
//      globals: 0xA17988 0xA17C68
    (void)g_A17988; (void)g_A17C68;

// ---- region L_00652666 (0x00652666, lift 3927-3932) LOOP HEAD (back edge from L_00652697)
//      preds: L_00652697
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652668 (0x00652668, lift 3933-4163) LOOP HEAD (back edge from L_00652697)
//      preds: L_00652697
//      goto exits: L_00652666, L_00652668, L_006526A6, L_006526A8, L_00652709, L_0065271C, L_0065271E, L_00652724, L_0065275B, L_00652763, L_00652771, L_006527CB, L_006527CD, L_006527DD, L_0065280E, L_00652824, L_00652826
//      reconstructed below at the structural level.
//      @this ebx fields: +0x810
    (void)self->m_0810;
//      globals: 0x94677C 0x98BCD8 0x99265C 0xA17740 0xA18788
    (void)g_94677C; (void)g_98BCD8; (void)g_99265C; (void)g_A17740; (void)g_A18788;

// ---- region L_00652826 (0x00652826, lift 4164-4378) join
//      preds: L_006527DD, L_0065280E
//      goto exits: L_00652839, L_00652845, L_0065289A, L_0065289C, L_006528A0, L_006528E3, L_006528F4, L_00652907, L_00652913, L_0065294B, L_00652958, L_0065295A, L_0065299B, L_006529A5, L_006529B3
//      reconstructed below at the structural level.
//      @this ebx fields: +0x464
    (void)self->m_0464;
//      globals: 0x98BCBC 0x99265C 0xA176A0 0xA177F0
    (void)g_98BCBC; (void)g_99265C; (void)g_A176A0; (void)g_A177F0;

// ---- region L_0065295A (0x0065295A, lift 4379-4470) join
//      preds: L_00652913, L_0065294B
//      goto exits: L_0065297E, L_0065298F, L_006529AB, L_006529AF, L_006529B1, L_006529B3
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006529B1 (0x006529B1, first insn 0x0064FDAB, lift 4471-4476) join
//      preds: L_0065295A, L_0065298F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006529B3 (0x006529B3, lift 4477-4552) join
//      preds: L_006528A0, L_006528F4, L_0065299B
//      goto exits: L_006529E0, L_006529FF, L_00652A16, L_00652A33, L_00652AAD, L_00652F0C
//      reconstructed below at the structural level.
//      globals: 0xA177E0
    (void)g_A177E0;

// ---- region L_00652A33 (0x00652A33, lift 4553-4780) join LOOP HEAD (back edge from L_00652AC2)
//      preds: L_006529E0, L_00652AC2
//      goto exits: L_00652A33, L_00652A72, L_00652AC2, L_00652AD1, L_00652AE4, L_00652B21, L_00652B34, L_00652B5F, L_00652B74, L_00652BAD, L_00652BAF, L_00652BCB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x464
    (void)self->m_0464;
//      globals: 0xA177F0 0xA17CE8
    (void)g_A177F0; (void)g_A17CE8;
//      calls (guest VA order):
    sub_008F1C06(); // 0x008F1C06 x3

// ---- region L_00652BCB (0x00652BCB, lift 4781-4834) join
//      preds: L_00652A72, L_00652AE4, L_00652B34
//      goto exits: L_00652C02, L_00652C11, L_00652C13
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652C13 (0x00652C13, lift 4835-4884) join
//      preds: L_00652BCB, L_00652C02
//      goto exits: L_00652C50, L_00652C65, L_00652C67
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA17880 0xA17898
    (void)g_A17880; (void)g_A17898;

// ---- region L_00652C67 (0x00652C67, lift 4885-4944) join
//      preds: L_00652C13, L_00652C50
//      goto exits: L_00652C93, L_00652CA4, L_00652CBD, L_00652CF2
//      reconstructed below at the structural level.
//      globals: 0xA177D8 0xA17868
    (void)g_A177D8; (void)g_A17868;

// ---- region L_00652CBB (0x00652CBB, lift 4945-4950) LOOP HEAD (back edge from L_00652CF2)
//      preds: L_00652CF2
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652CBD (0x00652CBD, lift 4951-5016) join LOOP HEAD (back edge from L_00652CF2)
//      preds: L_00652C67, L_00652C93, L_00652CF2
//      goto exits: L_00652CBB, L_00652CBD, L_00652D01, L_00652D10, L_00652D12
//      reconstructed below at the structural level.
//      globals: 0xA17A50 0xA17F10 0xA18230
    (void)g_A17A50; (void)g_A17F10; (void)g_A18230;

// ---- region L_00652D12 (0x00652D12, lift 5017-5054) join
//      preds: L_00652CBD, L_00652D01
//      goto exits: L_00652D8F
//      reconstructed below at the structural level.
//      globals: 0xA176E0 0xA17E48
    (void)g_A176E0; (void)g_A17E48;
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C

// ---- region L_00652D61 (0x00652D61, lift 5055-5059) LOOP HEAD (back edge from L_00652D8F)
//      preds: L_00652D8F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652D63 (0x00652D63, lift 5060-5235) LOOP HEAD (back edge from L_00652D8F)
//      preds: L_00652D8F
//      goto exits: L_00652D61, L_00652D63, L_00652D9E, L_00652DA0, L_00652E12, L_00652E14, L_00652E37, L_00652E3B, L_00652E66, L_00652E7B, L_00652E7D
//      reconstructed below at the structural level.
//      globals: 0x98BE38 0xA176E0 0xA17A50 0xA17CD8 0xA18230
    (void)g_98BE38; (void)g_A176E0; (void)g_A17A50; (void)g_A17CD8; (void)g_A18230;
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C x2

// ---- region L_00652E7D (0x00652E7D, lift 5236-5325) join
//      preds: L_00652E3B, L_00652E66
//      goto exits: L_00652EC0, L_00652F6A, L_0065302B
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x464
    (void)self->m_00CC; (void)self->m_0464;
//      globals: 0xA176A0 0xA176E0 0xA177D8
    (void)g_A176A0; (void)g_A176E0; (void)g_A177D8;
//      calls (guest VA order):
    sub_0040F960(); // 0x0040F960
    sub_0040F9C0(); // 0x0040F9C0
    CipowThunk(); // 0x008F1C0C

// ---- region L_00652F50 (0x00652F50, lift 5326-5331) LOOP HEAD (back edge from L_0065302B)
//      preds: L_0065302B
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652F52 (0x00652F52, lift 5332-5341) LOOP HEAD (back edge from L_0065302B)
//      preds: L_0065302B
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652F6A (0x00652F6A, lift 5342-5434) join
//      preds: L_00652EC0, L_00652F0C
//      goto exits: L_00652F50, L_00652F52, L_00653041, L_0065305E, L_00653079, L_006533D5
//      reconstructed below at the structural level.
//      globals: 0xEAED9C 0xEB8FA8
    (void)g_EAED9C; (void)g_EB8FA8;
//      calls (guest VA order):
    IsStateGateOpen(); // 0x0064B6E0

// ---- region L_00653079 (0x00653079, lift 5435-5570) join
//      preds: L_00652F6A, L_00653041, L_0065305E
//      goto exits: L_006530C8, L_006530FC, L_0065310F, L_0065312A, L_0065313B, L_00653145, L_00653158, L_0065315A
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C
    (void)self->m_009C;
//      globals: 0xA176D8 0xA177F0
    (void)g_A176D8; (void)g_A177F0;

// ---- region L_0065315A (0x0065315A, lift 5571-5628) join
//      preds: L_00653079, L_006530C8, L_00653145
//      goto exits: L_00653175, L_006531AD, L_006531BB, L_006531C9, L_006531D5, L_006531E1, L_006531E3, L_00653225, L_00653229
//      reconstructed below at the structural level.
//      indirect call site(s): 00653195
//      @this ebx fields: +0xCC
    (void)self->m_00CC;

// ---- region L_006531D5 (0x006531D5, lift 5629-5648) join
//      preds: L_006531AD, L_006531BB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0
    (void)g_A176D0;

// ---- region L_006531F7 (0x006531F7, lift 5649-5729) LOOP HEAD (back edge from L_00653229)
//      preds: L_00653229
//      goto exits: L_006531F7, L_00653262, L_00653288, L_006532B8, L_006532C2, L_006532CB, L_006532DA, L_006532E0
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0 0xA17738 0xA177E0
    (void)g_A176D0; (void)g_A17738; (void)g_A177E0;

// ---- region L_006532DA (0x006532DA, lift 5730-5731) join
//      preds: L_00653262, L_00653288, L_006532C2
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;

// ---- region L_006532E0 (0x006532E0, lift 5732-5756) join
//      preds: L_006531F7, L_00653262, L_00653288
//      goto exits: L_006532F9, L_00653316, L_00653331
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00653331 (0x00653331, lift 5757-5892) join
//      preds: L_006532E0, L_006532F9, L_00653316
//      goto exits: L_00653361, L_0065337C, L_00653389, L_0065338A, L_00653398, L_006533DD, L_006533E1, L_0065341C, L_00653429, L_0065342B, L_00653510
//      reconstructed below at the structural level.
//      @this ebx fields: +0x348 +0x41C +0x810
    (void)self->m_0348; (void)self->m_041C; (void)self->m_0810;
//      globals: 0xA17738
    (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420 x2

// ---- region L_0065342B (0x0065342B, lift 5893-6032) join
//      preds: L_006533E1, L_0065341C
//      goto exits: L_0065345C, L_00653460, L_00653487, L_0065349C, L_006534A0, L_006534BD, L_006534C3, L_006534C5, L_006534E5, L_006534F8, L_006534FA
//      reconstructed below at the structural level.
//      globals: 0xA17740 0xA177D8 0xA177F0 0xA180C0
    (void)g_A17740; (void)g_A177D8; (void)g_A177F0; (void)g_A180C0;

// ---- region L_006534FA (0x006534FA, lift 6033-6091) join
//      preds: L_006534C5, L_006534E5
//      goto exits: L_00653548, L_00653559, L_0065355B, L_00653571
//      reconstructed below at the structural level.
//      globals: 0xA177F0
    (void)g_A177F0;

// ---- region L_0065355B (0x0065355B, lift 6092-6109) join
//      preds: L_00653510, L_00653548
//      reconstructed below at the structural level.
//      globals: 0xA17740
    (void)g_A17740;

// ---- region L_00653583 (0x00653583, lift 6110-6248) join
//      preds: L_00651936, L_006519F7, L_00651A1B
//      goto exits: L_006535AC, L_006535D4, L_0065360D, L_0065362B, L_0065364C, L_0065365B, L_0065367A, L_00653758
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x420
    (void)self->m_00CC; (void)self->m_0420;
//      globals: 0xA176D0 0xA17740 0xA17750 0xA17AD8 0xA17CE8 0xA17E00 0xA18780
    (void)g_A176D0; (void)g_A17740; (void)g_A17750; (void)g_A17AD8; (void)g_A17CE8; (void)g_A17E00; (void)g_A18780;

// ---- region L_0065367A (0x0065367A, lift 6249-6458) join LOOP HEAD (back edge from L_00653765)
//      preds: L_0065362B, L_00653765
//      goto exits: L_0065367A, L_006536BC, L_006536FE, L_00653733, L_00653765, L_00653770, L_00653781, L_0065379E, L_006537AD, L_006537BB, L_006539C5, L_006539C9, L_006539CB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C
    (void)self->m_048C;
//      globals: 0xA18778
    (void)g_A18778;

// ---- region L_006537BB (0x006537BB, lift 6459-6496) join
//      preds: L_00653733, L_00653781
//      goto exits: L_006537E6, L_006537F3
//      reconstructed below at the structural level.
//      globals: 0xA177E0 0xA17F10
    (void)g_A177E0; (void)g_A17F10;

// ---- region L_006537F3 (0x006537F3, lift 6497-6550) join
//      preds: L_006537BB, L_006537E6
//      goto exits: L_00653847, L_00653854, L_006538D5
//      reconstructed below at the structural level.
//      globals: 0xA17AD8
    (void)g_A17AD8;

// ---- region L_00653854 (0x00653854, first insn 0x00653856, lift 6551-6620) join
//      preds: L_006537F3, L_00653847
//      goto exits: L_00653865, L_0065387E, L_0065388D, L_006538A4, L_006538BC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006538A4 (0x006538A4, first insn 0x006538A6, lift 6621-6709) join LOOP HEAD (back edge from L_006538CF)
//      preds: L_00653865, L_006538CF
//      goto exits: L_006538A4, L_006538CF, L_006538D7, L_006538FE, L_00653915, L_00653917
//      reconstructed below at the structural level.
//      globals: 0xA17CD8 0xA18708
    (void)g_A17CD8; (void)g_A18708;

// ---- region L_00653917 (0x00653917, lift 6710-6776) join
//      preds: L_006538D7, L_006538FE
//      goto exits: L_00653953, L_0065395B, L_00653978, L_00653985
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0xA177E0
    (void)g_A177E0;
//      calls (guest VA order):
    IndexToEntry(); // 0x006495A0 x3

// ---- region L_00653985 (0x00653985, lift 6777-6798) join
//      preds: L_0065395B, L_00653978
//      goto exits: L_006539AC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539A2 (0x006539A2, lift 6799-6838) LOOP HEAD (back edge from L_006539AC)
//      preds: L_006539AC
//      goto exits: L_006539A2, L_006539CB, L_006539E5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539CB (0x006539CB, lift 6839-6853) join
//      preds: L_0065367A, L_006536BC, L_006539C5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539E5 (0x006539E5, lift 6854-7067) join
//      preds: L_006539A2, L_006539AC
//      goto exits: L_00653A89, L_00653A8B, L_00653AE2, L_00653AE4, L_00653BB4, L_00653BC3, L_00653BC5
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x992374 0xA176E0 0xA17740 0xA17748 0xA177D8 0xA178D0 0xA17E10 0xA17EA8 0xA18790
    (void)g_94677C; (void)g_992374; (void)g_A176E0; (void)g_A17740; (void)g_A17748; (void)g_A177D8; (void)g_A178D0; (void)g_A17E10; (void)g_A17EA8; (void)g_A18790;
//      calls (guest VA order):
    sub_00655480(); // 0x00655480
    sub_00833030(); // 0x00833030 x2
    CipowThunk(); // 0x008F1C0C x3

// ---- region L_00653BC5 (0x00653BC5, lift 7068-7076) join
//      preds: L_00653AE4, L_00653BB4
//      reconstructed below at the structural level.
//      globals: 0xA17CD8 0xA18708
    (void)g_A17CD8; (void)g_A18708;

// ---- region L_00653BD5 (0x00653BD5, lift 7077-7541) join
//      preds: L_006516BD, L_006517A0, L_006517C2
//      goto exits: L_00653DED, L_00653EF1, L_00653EF3, L_00653F28, L_00653F2A, L_00653FA8, L_0065400E, L_00654010, L_00654045, L_00654047, L_006540C0, L_0065423C, L_00654243, L_00654258, L_00654285, L_00654293, L_00654395, L_00654397, L_006543B3, L_006543B7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xF8 +0x558 +0x810 +0x844 +0x89C +0xBE8 +0xC3C
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00F8; (void)self->m_0558; (void)self->m_0810; (void)self->m_0844;
    (void)self->m_089C; (void)self->m_0BE8; (void)self->m_0C3C;
//      globals: 0x625D90 0x98BCBC 0xA176A0 0xA17CE8 0xA90960
    (void)g_625D90; (void)g_98BCBC; (void)g_A176A0; (void)g_A17CE8; (void)g_A90960;
//      calls (guest VA order):
    sub_00837FE0(); // 0x00837FE0
    sub_005E3EB0(); // 0x005E3EB0 x4
    sub_00838050(); // 0x00838050
    sub_008380C0(); // 0x008380C0 x2
    sub_0040F9C0(); // 0x0040F9C0 x2
    sub_0040F960(); // 0x0040F960 x2
    DestroySequenceVector(); // 0x008C69E3
    sub_0061EE60(); // 0x0061EE60
    sub_00837CA0(); // 0x00837CA0
    sub_004188E0(); // 0x004188E0 x12
    sub_006499A0(); // 0x006499A0
    sub_0065FC90(); // 0x0065FC90

// ---- region L_006543B7 (0x006543B7, lift 7542-7667) join
//      preds: L_00654293, L_00654397
//      goto exits: L_006544E4, L_0065451E, L_006545DC, L_006545F2
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBEC
    (void)self->m_0BEC;
//      globals: 0xA177F0 0xA17840 0xA17A98
    (void)g_A177F0; (void)g_A17840; (void)g_A17A98;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0
    sub_008F1BFA(); // 0x008F1BFA x2

// ---- region L_00654547 (0x00654547, lift 7668-7672) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00654549 (0x00654549, lift 7673-7756) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      goto exits: L_00654547, L_00654549, L_0065465B
//      reconstructed below at the structural level.
//      @this ebx fields: +0x628 +0x62C +0x630 +0x634 +0x638 +0x63C
    (void)self->m_0628; (void)self->m_062C; (void)self->m_0630; (void)self->m_0634; (void)self->m_0638; (void)self->m_063C;
//      globals: 0xA176A0 0xA179A8
    (void)g_A176A0; (void)g_A179A8;
//      calls (guest VA order):
    Vec3Subtract(); // 0x00410140
    sub_0040F960(); // 0x0040F960

// ---- region L_0065465B (0x0065465B, lift 7757-7934) join
//      preds: L_00654549, L_006545F2
//      goto exits: L_00654738, L_00654763, L_0065477C, L_0065478D, L_006547A2, L_006547C0, L_006547CF, L_006547EE, L_00654861, L_00654863, L_0065488A, L_006548A1, L_006548AB, L_006548D5, L_006550C5
//      reconstructed below at the structural level.
//      indirect call site(s): 006547DD, 006547EC, 006547F5
//      @this ebx fields: +0x9C +0xEC +0xF0 +0x348 +0x844 +0xBF4
    (void)self->m_009C; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0348; (void)self->m_0844; (void)self->m_0BF4;
//      globals: 0xA17738 0xA17A68 0xA17DA4
    (void)g_A17738; (void)g_A17A68; (void)g_A17DA4;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0 x4
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_0076A420(); // 0x0076A420
    sub_0065E110(); // 0x0065E110

// ---- region L_006548D5 (0x006548D5, lift 7935-8089) join
//      preds: L_00654863, L_006548A1, L_006548AB
//      goto exits: L_0065493B, L_0065497C, L_00654A41, L_00654A9A, L_00654B4A, L_00654D32, L_00654EB8
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C +0xCC +0xFC +0x38C +0x48C +0x810
    (void)self->m_009C; (void)self->m_00CC; (void)self->m_00FC; (void)self->m_038C; (void)self->m_048C; (void)self->m_0810;
//      globals: 0x98CF10 0x99A784 0x9BE4A0 0xA17738
    (void)g_98CF10; (void)g_99A784; (void)g_9BE4A0; (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420
    sub_0076A1C0(); // 0x0076A1C0
    sub_00672660(); // 0x00672660
    sub_00833030(); // 0x00833030
    sub_00668C90(); // 0x00668C90
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    sub_008386E0(); // 0x008386E0 x2
    sub_00690940(); // 0x00690940 x2
    sub_0041D9C0(); // 0x0041D9C0
    sub_00837BC0(); // 0x00837BC0
    sub_008379F0(); // 0x008379F0
    sub_004122B0(); // 0x004122B0
    sub_00617C60(); // 0x00617C60

// ---- region L_00654B4A (0x00654B4A, lift 8090-8250) join
//      preds: L_0065493B, L_0065497C, L_00654A41
//      goto exits: L_00654BC7, L_00654BFD, L_00654C2B, L_00654C2D, L_00654C6B, L_00654D32
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x348 +0x810 +0xBE8
    (void)self->m_00CC; (void)self->m_0348; (void)self->m_0810; (void)self->m_0BE8;
//      globals: 0x992374 0x9BE4A0 0xA177E0 0xA18748 0xEAEEA8
    (void)g_992374; (void)g_9BE4A0; (void)g_A177E0; (void)g_A18748; (void)g_EAEEA8;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90
    sub_00412300(); // 0x00412300
    sub_008388D0(); // 0x008388D0
    ApplyIndexedValue(); // 0x0076B750
    sub_0065F250(); // 0x0065F250
    sub_00433D40(); // 0x00433D40
    sub_00433D20(); // 0x00433D20
    sub_0040F960(); // 0x0040F960

// ---- region L_00654D32 (0x00654D32, lift 8251-8370) join
//      preds: L_006548D5, L_00654C6B
//      goto exits: L_00654DED, L_00654E37, L_00654E5C, L_00654E6D, L_00654EA7
//      reconstructed below at the structural level.
//      indirect call site(s): 00654D3E
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x946774 0xA177E0
    (void)g_946774; (void)g_A177E0;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90 x6

// ---- region L_00654E6D (0x00654E6D, lift 8371-8431) join
//      preds: L_00654E37, L_00654E5C
//      goto exits: L_00654EF1, L_00654EFB, L_00654F01
//      reconstructed below at the structural level.
//      indirect call site(s): 00654EBF
//      globals: 0xA176A0 0xA17740 0xA17AE8
    (void)g_A176A0; (void)g_A17740; (void)g_A17AE8;

// ---- region L_00654F01 (0x00654F01, lift 8432-8513) join
//      preds: L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//      goto exits: L_00654F8F, L_00654FA8, L_00655029, L_00655042
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xFC +0x100
    (void)self->m_00CC; (void)self->m_00FC; (void)self->m_0100;
//      calls (guest VA order):
    sub_00658EB0(); // 0x00658EB0 x2
    sub_004188E0(); // 0x004188E0 x2
    sub_004C1920(); // 0x004C1920 x2
    sub_004C1B30(); // 0x004C1B30 x2
    sub_0041D9C0(); // 0x0041D9C0 x2

// ---- region L_00655042 (0x00655042, lift 8514-8707) join
//      preds: L_00654F01, L_00654FA8
//      goto exits: L_00655068, L_0065506B, L_0065508F, L_006550B0, L_006550B2, L_00655100, L_0065510A, L_0065513C, L_00655183, L_00655185, L_0065519A, L_006551B5, L_006551B7, L_006551CC, L_006551F6, L_00655206, L_00655221, L_00655223, L_00655235, L_00655250 ...
//      reconstructed below at the structural level.
//      indirect call site(s): 006550E4, 006550FE, 0065512E
//      @this ebx fields: +0xD0 +0x34C +0x810 +0x848 +0x85C +0x9E4 +0xC1C
    (void)self->m_00D0; (void)self->m_034C; (void)self->m_0810; (void)self->m_0848; (void)self->m_085C; (void)self->m_09E4;
    (void)self->m_0C1C;
//      globals: 0xA176A0
    (void)g_A176A0;
//      calls (guest VA order):
    sub_00642B30(); // 0x00642B30
    sub_00642870(); // 0x00642870

// ---- region L_00655272 (0x00655272, lift 8708-8709) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00655274 (0x00655274, lift 8710-8711) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0065527B (0x0065527B, lift 8712-8837) join
//      preds: L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
//      goto exits: L_006552A9, L_00655312, L_0065532E, L_0065534A, L_0065537F, L_006553B4, L_006553B6
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0xEC +0xF0 +0x890 +0x894 +0x898 +0xC3C +0xC78
    (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0890; (void)self->m_0894; (void)self->m_0898;
    (void)self->m_0C3C; (void)self->m_0C78;
//      calls (guest VA order):
    sub_0064BBF0(); // 0x0064BBF0
    DispatchListNodes(); // 0x00677210
    sub_0066EB40(); // 0x0066EB40
    sub_0066EC40(); // 0x0066EC40
    sub_0066ED70(); // 0x0066ED70
    sub_00671940(); // 0x00671940
    sub_00405B40(); // 0x00405B40
    sub_008C68A1(); // 0x008C68A1

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 8790 lines, 498 labels; @branches 418, @indirect 20.
// ABI: ret 0xC (3 stack dwords), 2 guest argument dword(s) beside the object.
// Frame: no prologue - this is a mid-body entry point; it runs on the frame of the caller-side path and returns through the shared epilogue.
// Family: one of the 20 entries into the shared car body that ends at 0x00655400 (same code, different entry states).
// First join/state head: L_00650239 (lift line 202).
// Loop heads (labels with a back edge): 24: L_0065049F, L_0065055A, L_00650879, L_00650907, L_00650B50, L_0065120E, L_00651210, L_0065144E, L_00651458, L_00652666, L_00652668, L_00652A33 ...
// Exit: 006553E7.
//
// @lift 0065002B
// @this ebx
// @class clMakeCarBaseGiant
// @branches 418
// @indirect 20
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_00650239 (0x00650239): <- L_006501CA, L_00650228
//   L_00650280 (0x00650280): <- L_00650239, L_00650271
//   L_00650331 (0x00650331): <- L_006502FB, L_00650316
//   L_006503AC (0x006503AC): <- L_0065034A, L_00650376
//   L_00650408 (0x00650408): <- L_006503DE, L_006503FC
//   L_0065049F (0x0065049F): <- L_006504F3  [loop back: L_006504F3]
//   L_0065055A (0x0065055A): <- L_0065058C  [loop back: L_0065058C]
//   L_006506E5 (0x006506E5): <- L_006506B5, L_006506D6
//   L_00650758 (0x00650758): <- L_00650728, L_0065074B
//   L_00650795 (0x00650795): <- L_00650758, L_00650786
//   L_006507D1 (0x006507D1): <- L_00650795, L_006507B6
//   L_00650858 (0x00650858): <- L_00650808, L_0065084B
//   L_00650879 (0x00650879): <- L_00650879  [loop back: L_00650879]
//   L_00650907 (0x00650907): <- L_0065093B  [loop back: L_0065093B]
//   L_00650947 (0x00650947): <- L_006508D3, L_00650907, L_0065091C
//   L_006509F2 (0x006509F2): <- L_006509AC, L_006509D9
//   L_00650B50 (0x00650B50): <- L_00650B50  [loop back: L_00650B50]
//   L_00650D53 (0x00650D53): <- L_00650B67, L_00650D40
//   L_00650F58 (0x00650F58): <- L_00650F28, L_00650F3F
//   L_00650F9F (0x00650F9F): <- L_00650F58, L_00650F8C
//   L_00650FEC (0x00650FEC): <- L_00650F9F, L_00650FD1
//   L_006511F7 (0x006511F7): <- L_006511BB, L_006511E4
//   L_0065120E (0x0065120E): <- L_00651237  [loop back: L_00651237]
//   L_00651210 (0x00651210): <- L_00651237  [loop back: L_00651237]
//   L_00651265 (0x00651265): <- L_00651210, L_00651246
//   L_00651317 (0x00651317): <- L_00651265, L_00651300
//   L_006513F9 (0x006513F9): <- L_006513AC, L_006513DC
//   L_006513FD (0x006513FD): <- L_006513AC, L_006513DC
//   L_0065144E (0x0065144E): <- L_006514A6  [loop back: L_006514A6]
//   L_00651458 (0x00651458): <- L_006513FD, L_006514A6  [loop back: L_006514A6]
//   L_00651559 (0x00651559): <- L_00651526, L_00651542
//   L_00651561 (0x00651561): <- L_006514C5, L_006514F4
//   L_0065156F (0x0065156F): <- L_00651491, L_00651514
//   L_00652342 (0x00652342): <- L_00652235, L_00652297, L_006522A9
//   L_0065241D (0x0065241D): <- L_0065239B, L_006523DB
//   L_00652465 (0x00652465): <- L_0065241D, L_0065244A
//   L_00652556 (0x00652556): <- L_00652488, L_00652517, L_0065253E
//   L_0065261A (0x0065261A): <- L_006525B1, L_00652601
//   L_00652666 (0x00652666): <- L_00652697  [loop back: L_00652697]
//   L_00652668 (0x00652668): <- L_00652697  [loop back: L_00652697]
//   L_00652826 (0x00652826): <- L_006527DD, L_0065280E
//   L_0065295A (0x0065295A): <- L_00652913, L_0065294B
//   L_006529B1 (0x006529B1): <- L_0065295A, L_0065298F
//   L_006529B3 (0x006529B3): <- L_006528A0, L_006528F4, L_0065299B
//   L_00652A33 (0x00652A33): <- L_006529E0, L_00652AC2  [loop back: L_00652AC2]
//   L_00652BCB (0x00652BCB): <- L_00652A72, L_00652AE4, L_00652B34
//   L_00652C13 (0x00652C13): <- L_00652BCB, L_00652C02
//   L_00652C67 (0x00652C67): <- L_00652C13, L_00652C50
//   L_00652CBB (0x00652CBB): <- L_00652CF2  [loop back: L_00652CF2]
//   L_00652CBD (0x00652CBD): <- L_00652C67, L_00652C93, L_00652CF2  [loop back: L_00652CF2]
//   L_00652D12 (0x00652D12): <- L_00652CBD, L_00652D01
//   L_00652D61 (0x00652D61): <- L_00652D8F  [loop back: L_00652D8F]
//   L_00652D63 (0x00652D63): <- L_00652D8F  [loop back: L_00652D8F]
//   L_00652E7D (0x00652E7D): <- L_00652E3B, L_00652E66
//   L_00652F50 (0x00652F50): <- L_0065302B  [loop back: L_0065302B]
//   L_00652F52 (0x00652F52): <- L_0065302B  [loop back: L_0065302B]
//   L_00652F6A (0x00652F6A): <- L_00652EC0, L_00652F0C
//   L_00653079 (0x00653079): <- L_00652F6A, L_00653041, L_0065305E
//   L_0065315A (0x0065315A): <- L_00653079, L_006530C8, L_00653145
//   L_006531D5 (0x006531D5): <- L_006531AD, L_006531BB
//   L_006531F7 (0x006531F7): <- L_00653229  [loop back: L_00653229]
//   L_006532DA (0x006532DA): <- L_00653262, L_00653288, L_006532C2
//   L_006532E0 (0x006532E0): <- L_006531F7, L_00653262, L_00653288
//   L_00653331 (0x00653331): <- L_006532E0, L_006532F9, L_00653316
//   L_0065342B (0x0065342B): <- L_006533E1, L_0065341C
//   L_006534FA (0x006534FA): <- L_006534C5, L_006534E5
//   L_0065355B (0x0065355B): <- L_00653510, L_00653548
//   L_00653583 (0x00653583): <- L_00651936, L_006519F7, L_00651A1B
//   L_0065367A (0x0065367A): <- L_0065362B, L_00653765  [loop back: L_00653765]
//   L_006537BB (0x006537BB): <- L_00653733, L_00653781
//   L_006537F3 (0x006537F3): <- L_006537BB, L_006537E6
//   L_00653854 (0x00653854): <- L_006537F3, L_00653847
//   L_006538A4 (0x006538A4): <- L_00653865, L_006538CF  [loop back: L_006538CF]
//   L_00653917 (0x00653917): <- L_006538D7, L_006538FE
//   L_00653985 (0x00653985): <- L_0065395B, L_00653978
//   L_006539A2 (0x006539A2): <- L_006539AC  [loop back: L_006539AC]
//   L_006539CB (0x006539CB): <- L_0065367A, L_006536BC, L_006539C5
//   L_006539E5 (0x006539E5): <- L_006539A2, L_006539AC
//   L_00653BC5 (0x00653BC5): <- L_00653AE4, L_00653BB4
//   L_00653BD5 (0x00653BD5): <- L_006516BD, L_006517A0, L_006517C2
//   L_006543B7 (0x006543B7): <- L_00654293, L_00654397
//   L_00654547 (0x00654547): <- L_006545DC  [loop back: L_006545DC]
//   L_00654549 (0x00654549): <- L_006545DC  [loop back: L_006545DC]
//   L_0065465B (0x0065465B): <- L_00654549, L_006545F2
//   L_006548D5 (0x006548D5): <- L_00654863, L_006548A1, L_006548AB
//   L_00654B4A (0x00654B4A): <- L_0065493B, L_0065497C, L_00654A41
//   L_00654D32 (0x00654D32): <- L_006548D5, L_00654C6B
//   L_00654E6D (0x00654E6D): <- L_00654E37, L_00654E5C
//   L_00654F01 (0x00654F01): <- L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//   L_00655042 (0x00655042): <- L_00654F01, L_00654FA8
//   L_00655272 (0x00655272): <- L_00655235, L_00655250, L_0065525E
//   L_00655274 (0x00655274): <- L_00655235, L_00655250, L_0065525E
//   L_0065527B (0x0065527B): <- L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
// ===== loops (head, back edges, span of the loop region) ===================
//   L_0065049F (0x0065049F): head line 494, back from L_006504F3, span 494-529
//   L_0065055A (0x0065055A): head line 570, back from L_0065058C, span 570-602
//   L_00650879 (0x00650879): head line 1053, back from L_00650879, span 1053-1053
//   L_00650907 (0x00650907): head line 1125, back from L_0065093B, span 1125-1159
//   L_00650B50 (0x00650B50): head line 1409, back from L_00650B50, span 1409-1409
//   L_0065120E (0x0065120E): head line 1993, back from L_00651237, span 1993-2022
//   L_00651210 (0x00651210): head line 1999, back from L_00651237, span 1999-2022
//   L_0065144E (0x0065144E): head line 2281, back from L_006514A6, span 2281-2326
//   L_00651458 (0x00651458): head line 2283, back from L_006514A6, span 2283-2326
//   L_00652666 (0x00652666): head line 3880, back from L_00652697, span 3880-3909
//   L_00652668 (0x00652668): head line 3886, back from L_00652697, span 3886-3909
//   L_00652A33 (0x00652A33): head line 4506, back from L_00652AC2, span 4506-4580
//   L_00652CBB (0x00652CBB): head line 4898, back from L_00652CF2, span 4898-4932
//   L_00652CBD (0x00652CBD): head line 4904, back from L_00652CF2, span 4904-4932
//   L_00652D61 (0x00652D61): head line 5008, back from L_00652D8F, span 5008-5042
//   L_00652D63 (0x00652D63): head line 5013, back from L_00652D8F, span 5013-5042
//   L_00652F50 (0x00652F50): head line 5279, back from L_0065302B, span 5279-5355
//   L_00652F52 (0x00652F52): head line 5285, back from L_0065302B, span 5285-5355
//   L_006531F7 (0x006531F7): head line 5602, back from L_00653229, span 5602-5624
//   L_0065367A (0x0065367A): head line 6202, back from L_00653765, span 6202-6332
//   L_006538A4 (0x006538A4): head line 6574, back from L_006538CF, span 6574-6603
//   L_006539A2 (0x006539A2): head line 6752, back from L_006539AC, span 6752-6759
//   L_00654547 (0x00654547): head line 7621, back from L_006545DC, span 7621-7666
//   L_00654549 (0x00654549): head line 7626, back from L_006545DC, span 7626-7666
uint32_t SharedCarBodyEntry_0065002B(clMakeCarBaseGiant *self, ...)
{
    (void)self;
// ---- entry region (0x0065002B, lift 1-201)
//      goto exits: L_00650078, L_00650088, L_00650120, L_00650144, L_00650188, L_00650198, L_006501CA, L_00650228, L_00650239, L_00651057
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xEC +0xF0 +0x3A4 +0x848 +0x854 +0x858 +0x85C +0xBEC +0xBF4
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_03A4; (void)self->m_0848;
    (void)self->m_0854; (void)self->m_0858; (void)self->m_085C; (void)self->m_0BEC; (void)self->m_0BF4;
//      globals: 0xEAED9C
    (void)g_EAED9C;
//      calls (guest VA order):
    sub_0065E010(); // 0x0065E010
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_00658FA0(); // 0x00658FA0
    sub_0065D870(); // 0x0065D870
    sub_00648E60(); // 0x00648E60
    SyncFromGlobal(); // 0x00648B70
    sub_006417F0(); // 0x006417F0
    sub_00642920(); // 0x00642920
    CopyTargetVec3(); // 0x00874140
    sub_00649180(); // 0x00649180
    sub_0064A3D0(); // 0x0064A3D0
    sub_00620AD0(); // 0x00620AD0
    CipowThunk(); // 0x008F1C0C

// ---- region L_00650239 (0x00650239, first insn 0x0065023B, lift 202-253) join
//      preds: L_006501CA, L_00650228
//      goto exits: L_00650271, L_00650280
//      reconstructed below at the structural level.
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C

// ---- region L_00650280 (0x00650280, lift 254-312) join
//      preds: L_00650239, L_00650271
//      goto exits: L_006502FB, L_00650316, L_00650331
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x94677C 0x996C30 0xA17740
    (void)g_94677C; (void)g_996C30; (void)g_A17740;

// ---- region L_00650331 (0x00650331, lift 313-386) join
//      preds: L_006502FB, L_00650316
//      goto exits: L_0065034A, L_00650376, L_006503A8, L_006503AA, L_006503AC
//      reconstructed below at the structural level.
//      @this ebx fields: +0x814
    (void)self->m_0814;
//      globals: 0x992264 0xA176D8
    (void)g_992264; (void)g_A176D8;

// ---- region L_006503AC (0x006503AC, lift 387-432) join
//      preds: L_0065034A, L_00650376
//      goto exits: L_006503D4, L_006503DE, L_006503FC, L_00650406, L_00650408
//      reconstructed below at the structural level.
//      @this ebx fields: +0x810
    (void)self->m_0810;
//      globals: 0xA17738
    (void)g_A17738;

// ---- region L_00650408 (0x00650408, lift 433-493) join
//      preds: L_006503DE, L_006503FC
//      goto exits: L_00650437, L_0065043A, L_0065048E, L_0065049D, L_006504F3
//      reconstructed below at the structural level.
//      indirect call site(s): 00650424, 0065043A
//      @this ebx fields: +0x484 +0xAEC
    (void)self->m_0484; (void)self->m_0AEC;
//      globals: 0xA17748 0xA178C0 0xA179B0
    (void)g_A17748; (void)g_A178C0; (void)g_A179B0;
//      calls (guest VA order):
    __ftol2(); // 0x008F1A20

// ---- region L_0065049F (0x0065049F, lift 494-569) LOOP HEAD (back edge from L_006504F3)
//      preds: L_006504F3
//      goto exits: L_0065049F, L_006504D5, L_006504FC, L_006504FF, L_00650556, L_00650588, L_0065058C
//      reconstructed below at the structural level.
//      indirect call site(s): 006504BB, 006504E8
//      @this ebx fields: +0xAEC +0xAED +0xC44
    (void)self->m_0AEC; (void)self->m_0AED; (void)self->m_0C44;
//      globals: 0xA178C0 0xA179B0
    (void)g_A178C0; (void)g_A179B0;
//      calls (guest VA order):
    CarIdToIndex(); // 0x00672B00
    GetCarTableEntry(); // 0x00625970
    __ftol2(); // 0x008F1A20

// ---- region L_0065055A (0x0065055A, lift 570-781) LOOP HEAD (back edge from L_0065058C)
//      preds: L_0065058C
//      goto exits: L_0065055A, L_00650595, L_00650598, L_006505DB, L_00650623, L_00650626, L_00650667, L_00650669, L_0065066D, L_00650687, L_0065068C, L_006506AA, L_006506B5, L_006506D6, L_006506E5
//      reconstructed below at the structural level.
//      indirect call site(s): 00650572, 0065057D, 0065060D, 00650618
//      @this ebx fields: +0xCC +0x848 +0x85C +0xAED
    (void)self->m_00CC; (void)self->m_0848; (void)self->m_085C; (void)self->m_0AED;
//      globals: 0xA17880 0xA178C0 0xA17990 0xA179B0
    (void)g_A17880; (void)g_A178C0; (void)g_A17990; (void)g_A179B0;
//      calls (guest VA order):
    __ftol2(); // 0x008F1A20 x2
    helper_clItemObsess_0064B720(); // 0x0064B720 x2

// ---- region L_006506E5 (0x006506E5, lift 782-871) join
//      preds: L_006506B5, L_006506D6
//      goto exits: L_00650715, L_00650726, L_00650728, L_0065074B, L_00650758, L_006507EC
//      reconstructed below at the structural level.
//      globals: 0xA176D8 0xA17D60 0xA17F58
    (void)g_A176D8; (void)g_A17D60; (void)g_A17F58;

// ---- region L_00650758 (0x00650758, lift 872-919) join
//      preds: L_00650728, L_0065074B
//      goto exits: L_00650786, L_00650795
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650795 (0x00650795, lift 920-962) join
//      preds: L_00650758, L_00650786
//      goto exits: L_006507B6, L_006507CF, L_006507D1
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006507D1 (0x006507D1, lift 963-1036) join
//      preds: L_00650795, L_006507B6
//      goto exits: L_00650808, L_0065084B, L_00650858
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA17738 0xA177E0
    (void)g_A17738; (void)g_A177E0;

// ---- region L_00650858 (0x00650858, lift 1037-1052) join
//      preds: L_00650808, L_0065084B
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBF4
    (void)self->m_0BF4;
//      globals: 0x996C70
    (void)g_996C70;

// ---- region L_00650879 (0x00650879, lift 1053-1124) LOOP HEAD (back edge from L_00650879)
//      preds: L_00650879
//      goto exits: L_00650879, L_0065088A, L_006508A5, L_006508D3, L_006508FF, L_0065091C, L_00650947
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C
    (void)self->m_048C;
//      globals: 0x996C74 0x996CDC 0xA17C30 0xA187B0 0xEAEF50
    (void)g_996C74; (void)g_996CDC; (void)g_A17C30; (void)g_A187B0; (void)g_EAEF50;

// ---- region L_00650907 (0x00650907, lift 1125-1171) LOOP HEAD (back edge from L_0065093B)
//      preds: L_0065093B
//      goto exits: L_00650907, L_0065093B, L_00650945, L_00650947
//      reconstructed below at the structural level.
//      globals: 0x99265C 0xA17F40
    (void)g_99265C; (void)g_A17F40;

// ---- region L_00650947 (0x00650947, lift 1172-1294) join
//      preds: L_006508D3, L_00650907, L_0065091C
//      goto exits: L_00650986, L_00650988, L_006509A6, L_006509A8, L_006509AA, L_006509AC, L_006509D9, L_006509F0, L_006509F2
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x996C30 0xA17740
    (void)g_94677C; (void)g_996C30; (void)g_A17740;

// ---- region L_006509F2 (0x006509F2, lift 1295-1408) join
//      preds: L_006509AC, L_006509D9
//      goto exits: L_00650A18, L_00650A29, L_00650A2B, L_00650AB1, L_00650AB3, L_00650AE1, L_00650B02, L_00650B67, L_00651002
//      reconstructed below at the structural level.
//      indirect call site(s): 00650AD9
//      @this ebx fields: +0xCC +0xEC +0xF0 +0x810 +0x848
    (void)self->m_00CC; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0810; (void)self->m_0848;
//      globals: 0x64ED00 0xEAEDF4 0xEAEF40
    (void)g_64ED00; (void)g_EAEDF4; (void)g_EAEF40;
//      calls (guest VA order):
    sub_0087CB40(); // 0x0087CB40

// ---- region L_00650B50 (0x00650B50, lift 1409-1552) LOOP HEAD (back edge from L_00650B50)
//      preds: L_00650B50
//      goto exits: L_00650B50, L_00650D40, L_00650D51, L_00650D53, L_00650EB0
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x46D
    (void)self->m_00CC; (void)self->m_046D;
//      globals: 0xA177D8 0xA17868
    (void)g_A177D8; (void)g_A17868;
//      calls (guest VA order):
    sub_0087CB40(); // 0x0087CB40

// ---- region L_00650D53 (0x00650D53, lift 1553-1730) join
//      preds: L_00650B67, L_00650D40
//      goto exits: L_00650EB2, L_00650EDB, L_00650EDD, L_00650EE9, L_00650EEC, L_00650F11, L_00650F26, L_00650F28, L_00650F3F, L_00650F58
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0x390 +0x810 +0x910 +0x914 +0x918 +0x950 +0x954 +0x958
    (void)self->m_00D0; (void)self->m_0390; (void)self->m_0810; (void)self->m_0910; (void)self->m_0914; (void)self->m_0918;
    (void)self->m_0950; (void)self->m_0954; (void)self->m_0958;
//      globals: 0xEAEDA0
    (void)g_EAEDA0;
//      calls (guest VA order):
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    StoreSubValue(); // 0x00676BF0

// ---- region L_00650F58 (0x00650F58, lift 1731-1766) join
//      preds: L_00650F28, L_00650F3F
//      goto exits: L_00650F8C, L_00650F9F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650F9F (0x00650F9F, lift 1767-1806) join
//      preds: L_00650F58, L_00650F8C
//      goto exits: L_00650FD1, L_00650FEA, L_00650FEC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650FEC (0x00650FEC, lift 1807-1975) join
//      preds: L_00650F9F, L_00650FD1
//      goto exits: L_00651022, L_0065104A, L_00651088, L_00651099, L_006510B6, L_006511BB, L_006511E4, L_006511F7, L_006517D9, L_00653BE7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xAAC +0xBF0
    (void)self->m_00CC; (void)self->m_0AAC; (void)self->m_0BF0;
//      globals: 0xA5C384 0xEAED9C 0xEAFF00 0xEAFF44
    (void)g_A5C384; (void)g_EAED9C; (void)g_EAFF00; (void)g_EAFF44;
//      calls (guest VA order):
    ResetTransformFloats(); // 0x00881BB0
    ForwardFloatToSlot1(); // 0x0065DF70
    sub_00633E70(); // 0x00633E70
    sub_0065B120(); // 0x0065B120
    clCarActDamageInSky__update(); // 0x00648AB0 x2
    clMakeCarBase__test_lock_bits(); // 0x00655410
    AbsFloat(); // 0x0041F220
    CipowThunk(); // 0x008F1C0C

// ---- region L_006511F7 (0x006511F7, lift 1976-1992) join
//      preds: L_006511BB, L_006511E4
//      goto exits: L_00651237
//      reconstructed below at the structural level.
//      globals: 0xA177F0
    (void)g_A177F0;

// ---- region L_0065120E (0x0065120E, lift 1993-1998) LOOP HEAD (back edge from L_00651237)
//      preds: L_00651237
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651210 (0x00651210, lift 1999-2053) LOOP HEAD (back edge from L_00651237)
//      preds: L_00651237
//      goto exits: L_0065120E, L_00651210, L_00651246, L_0065125B, L_00651265
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651265 (0x00651265, lift 2054-2133) join
//      preds: L_00651210, L_00651246
//      goto exits: L_00651300, L_00651315, L_00651317
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0x992668
    (void)g_992668;
//      calls (guest VA order):
    sub_0040FA40(); // 0x0040FA40 x2

// ---- region L_00651317 (0x00651317, lift 2134-2244) join
//      preds: L_00651265, L_00651300
//      goto exits: L_00651348, L_00651357, L_006513AC, L_006513DC, L_006513F9, L_006513FD
//      reconstructed below at the structural level.
//      indirect call site(s): 00651385, 006513A2
//      globals: 0x9434CC 0x943658 0x9BE4A0 0xA102E0 0xA10334 0xA17D20 0xA18208
    (void)g_9434CC; (void)g_943658; (void)g_9BE4A0; (void)g_A102E0; (void)g_A10334; (void)g_A17D20; (void)g_A18208;
//      calls (guest VA order):
    sub_00412300(); // 0x00412300
    sub_008F1BD6(); // 0x008F1BD6 x2

// ---- region L_006513F9 (0x006513F9, lift 2245-2252) join
//      preds: L_006513AC, L_006513DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006513FD (0x006513FD, lift 2253-2280) join
//      preds: L_006513AC, L_006513DC
//      goto exits: L_00651458, L_006514A6
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;
//      globals: 0xA17C60 0xA17F10
    (void)g_A17C60; (void)g_A17F10;
//      calls (guest VA order):
    sub_008F1C06(); // 0x008F1C06

// ---- region L_0065144E (0x0065144E, lift 2281-2282) LOOP HEAD (back edge from L_006514A6)
//      preds: L_006514A6
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;

// ---- region L_00651458 (0x00651458, lift 2283-2429) join LOOP HEAD (back edge from L_006514A6)
//      preds: L_006513FD, L_006514A6
//      goto exits: L_0065144E, L_00651458, L_00651491, L_006514C5, L_006514F1, L_006514F4, L_006514FE, L_00651514, L_00651526, L_00651542, L_00651559, L_00651561, L_0065156F
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;
//      globals: 0x9915B4 0xA17A50 0xA18480
    (void)g_9915B4; (void)g_A17A50; (void)g_A18480;

// ---- region L_00651559 (0x00651559, lift 2430-2435) join
//      preds: L_00651526, L_00651542
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651561 (0x00651561, lift 2436-2445) join
//      preds: L_006514C5, L_006514F4
//      reconstructed below at the structural level.
//      globals: 0xA17740
    (void)g_A17740;

// ---- region L_0065156F (0x0065156F, lift 2446-3480) join
//      preds: L_00651491, L_00651514
//      goto exits: L_00651662, L_00651664, L_006516BB, L_006516BD, L_006517A0, L_006517C2, L_00651862, L_006518CF, L_00651902, L_00651906, L_0065191C, L_0065192C, L_00651932, L_00651936, L_006519F7, L_00651A1B, L_00651A32, L_006521AD, L_006521B3, L_006521F4 ...
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x3E0 +0x5E8 +0x5EC +0x5F0 +0x608 +0x60C +0x610
    (void)self->m_00CC; (void)self->m_03E0; (void)self->m_05E8; (void)self->m_05EC; (void)self->m_05F0; (void)self->m_0608;
    (void)self->m_060C; (void)self->m_0610;
//      globals: 0x94677C 0x946784 0x94679C 0x948D5C 0x98BCBC 0x98BCD8 0x98BEE8 0x98C624 0x990F70 0x992374 0x99265C 0x9BE4A0 0xA176A0 0xA176E0 0xA17740 0xA17748 0xA17788 0xA177D8 0xA177F0 0xA178D0 0xA17C60 0xA17CD8 0xA17E10 0xA17EA8 0xA17F40 0xA18708 0xA18790 0xA18798 0xA8CFE4 0xEAED9C 0xEB8FA4 0xEB8FA8
    (void)g_94677C; (void)g_946784; (void)g_94679C; (void)g_948D5C; (void)g_98BCBC; (void)g_98BCD8; (void)g_98BEE8; (void)g_98C624; (void)g_990F70; (void)g_992374; (void)g_99265C; (void)g_9BE4A0; (void)g_A176A0; (void)g_A176E0; (void)g_A17740; (void)g_A17748; (void)g_A17788; (void)g_A177D8; (void)g_A177F0; (void)g_A178D0; (void)g_A17C60; (void)g_A17CD8; (void)g_A17E10; (void)g_A17EA8; (void)g_A17F40; (void)g_A18708; (void)g_A18790; (void)g_A18798; (void)g_A8CFE4; (void)g_EAED9C; (void)g_EB8FA4; (void)g_EB8FA8;
//      calls (guest VA order):
    sub_00833030(); // 0x00833030 x2
    CipowThunk(); // 0x008F1C0C x6
    sub_0040FA40(); // 0x0040FA40 x2
    sub_00874130(); // 0x00874130
    sub_00838840(); // 0x00838840 x2
    CarScaleRatio(); // 0x00873EC0

// ---- region L_00652342 (0x00652342, lift 3481-3593) join
//      preds: L_00652235, L_00652297, L_006522A9
//      goto exits: L_0065239B, L_006523C0, L_006523DB, L_006523F2, L_0065241D
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA177F0 0xA17AD8
    (void)g_A177F0; (void)g_A17AD8;
//      calls (guest VA order):
    CarScaleRatio(); // 0x00873EC0

// ---- region L_0065241D (0x0065241D, lift 3594-3644) join
//      preds: L_0065239B, L_006523DB
//      goto exits: L_0065244A, L_0065245F, L_00652465
//      reconstructed below at the structural level.
//      globals: 0x98BCD8
    (void)g_98BCD8;

// ---- region L_00652465 (0x00652465, lift 3645-3738) join
//      preds: L_0065241D, L_0065244A
//      goto exits: L_00652488, L_00652517, L_0065253E, L_00652554, L_00652556
//      reconstructed below at the structural level.
//      @this ebx fields: +0x46D
    (void)self->m_046D;
//      globals: 0x948D5C 0x992374 0xA17840 0xA17F30
    (void)g_948D5C; (void)g_992374; (void)g_A17840; (void)g_A17F30;

// ---- region L_00652556 (0x00652556, lift 3739-3836) join
//      preds: L_00652488, L_00652517, L_0065253E
//      goto exits: L_00652573, L_0065257F, L_006525A6, L_006525B1, L_00652601, L_00652618, L_0065261A
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0xEAEE80
    (void)g_EAEE80;
//      calls (guest VA order):
    EntryForValue(); // 0x00431240 x2

// ---- region L_0065261A (0x0065261A, lift 3837-3879) join
//      preds: L_006525B1, L_00652601
//      goto exits: L_00652637, L_00652697
//      reconstructed below at the structural level.
//      globals: 0xA17988 0xA17C68
    (void)g_A17988; (void)g_A17C68;

// ---- region L_00652666 (0x00652666, lift 3880-3885) LOOP HEAD (back edge from L_00652697)
//      preds: L_00652697
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652668 (0x00652668, lift 3886-4116) LOOP HEAD (back edge from L_00652697)
//      preds: L_00652697
//      goto exits: L_00652666, L_00652668, L_006526A6, L_006526A8, L_00652709, L_0065271C, L_0065271E, L_00652724, L_0065275B, L_00652763, L_00652771, L_006527CB, L_006527CD, L_006527DD, L_0065280E, L_00652824, L_00652826
//      reconstructed below at the structural level.
//      @this ebx fields: +0x810
    (void)self->m_0810;
//      globals: 0x94677C 0x98BCD8 0x99265C 0xA17740 0xA18788
    (void)g_94677C; (void)g_98BCD8; (void)g_99265C; (void)g_A17740; (void)g_A18788;

// ---- region L_00652826 (0x00652826, lift 4117-4331) join
//      preds: L_006527DD, L_0065280E
//      goto exits: L_00652839, L_00652845, L_0065289A, L_0065289C, L_006528A0, L_006528E3, L_006528F4, L_00652907, L_00652913, L_0065294B, L_00652958, L_0065295A, L_0065299B, L_006529A5, L_006529B3
//      reconstructed below at the structural level.
//      @this ebx fields: +0x464
    (void)self->m_0464;
//      globals: 0x98BCBC 0x99265C 0xA176A0 0xA177F0
    (void)g_98BCBC; (void)g_99265C; (void)g_A176A0; (void)g_A177F0;

// ---- region L_0065295A (0x0065295A, lift 4332-4423) join
//      preds: L_00652913, L_0065294B
//      goto exits: L_0065297E, L_0065298F, L_006529AB, L_006529AF, L_006529B1, L_006529B3
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006529B1 (0x006529B1, first insn 0x0065002B, lift 4424-4429) join
//      preds: L_0065295A, L_0065298F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006529B3 (0x006529B3, lift 4430-4505) join
//      preds: L_006528A0, L_006528F4, L_0065299B
//      goto exits: L_006529E0, L_006529FF, L_00652A16, L_00652A33, L_00652AAD, L_00652F0C
//      reconstructed below at the structural level.
//      globals: 0xA177E0
    (void)g_A177E0;

// ---- region L_00652A33 (0x00652A33, lift 4506-4733) join LOOP HEAD (back edge from L_00652AC2)
//      preds: L_006529E0, L_00652AC2
//      goto exits: L_00652A33, L_00652A72, L_00652AC2, L_00652AD1, L_00652AE4, L_00652B21, L_00652B34, L_00652B5F, L_00652B74, L_00652BAD, L_00652BAF, L_00652BCB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x464
    (void)self->m_0464;
//      globals: 0xA177F0 0xA17CE8
    (void)g_A177F0; (void)g_A17CE8;
//      calls (guest VA order):
    sub_008F1C06(); // 0x008F1C06 x3

// ---- region L_00652BCB (0x00652BCB, lift 4734-4787) join
//      preds: L_00652A72, L_00652AE4, L_00652B34
//      goto exits: L_00652C02, L_00652C11, L_00652C13
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652C13 (0x00652C13, lift 4788-4837) join
//      preds: L_00652BCB, L_00652C02
//      goto exits: L_00652C50, L_00652C65, L_00652C67
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA17880 0xA17898
    (void)g_A17880; (void)g_A17898;

// ---- region L_00652C67 (0x00652C67, lift 4838-4897) join
//      preds: L_00652C13, L_00652C50
//      goto exits: L_00652C93, L_00652CA4, L_00652CBD, L_00652CF2
//      reconstructed below at the structural level.
//      globals: 0xA177D8 0xA17868
    (void)g_A177D8; (void)g_A17868;

// ---- region L_00652CBB (0x00652CBB, lift 4898-4903) LOOP HEAD (back edge from L_00652CF2)
//      preds: L_00652CF2
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652CBD (0x00652CBD, lift 4904-4969) join LOOP HEAD (back edge from L_00652CF2)
//      preds: L_00652C67, L_00652C93, L_00652CF2
//      goto exits: L_00652CBB, L_00652CBD, L_00652D01, L_00652D10, L_00652D12
//      reconstructed below at the structural level.
//      globals: 0xA17A50 0xA17F10 0xA18230
    (void)g_A17A50; (void)g_A17F10; (void)g_A18230;

// ---- region L_00652D12 (0x00652D12, lift 4970-5007) join
//      preds: L_00652CBD, L_00652D01
//      goto exits: L_00652D8F
//      reconstructed below at the structural level.
//      globals: 0xA176E0 0xA17E48
    (void)g_A176E0; (void)g_A17E48;
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C

// ---- region L_00652D61 (0x00652D61, lift 5008-5012) LOOP HEAD (back edge from L_00652D8F)
//      preds: L_00652D8F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652D63 (0x00652D63, lift 5013-5188) LOOP HEAD (back edge from L_00652D8F)
//      preds: L_00652D8F
//      goto exits: L_00652D61, L_00652D63, L_00652D9E, L_00652DA0, L_00652E12, L_00652E14, L_00652E37, L_00652E3B, L_00652E66, L_00652E7B, L_00652E7D
//      reconstructed below at the structural level.
//      globals: 0x98BE38 0xA176E0 0xA17A50 0xA17CD8 0xA18230
    (void)g_98BE38; (void)g_A176E0; (void)g_A17A50; (void)g_A17CD8; (void)g_A18230;
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C x2

// ---- region L_00652E7D (0x00652E7D, lift 5189-5278) join
//      preds: L_00652E3B, L_00652E66
//      goto exits: L_00652EC0, L_00652F6A, L_0065302B
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x464
    (void)self->m_00CC; (void)self->m_0464;
//      globals: 0xA176A0 0xA176E0 0xA177D8
    (void)g_A176A0; (void)g_A176E0; (void)g_A177D8;
//      calls (guest VA order):
    sub_0040F960(); // 0x0040F960
    sub_0040F9C0(); // 0x0040F9C0
    CipowThunk(); // 0x008F1C0C

// ---- region L_00652F50 (0x00652F50, lift 5279-5284) LOOP HEAD (back edge from L_0065302B)
//      preds: L_0065302B
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652F52 (0x00652F52, lift 5285-5294) LOOP HEAD (back edge from L_0065302B)
//      preds: L_0065302B
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652F6A (0x00652F6A, lift 5295-5387) join
//      preds: L_00652EC0, L_00652F0C
//      goto exits: L_00652F50, L_00652F52, L_00653041, L_0065305E, L_00653079, L_006533D5
//      reconstructed below at the structural level.
//      globals: 0xEAED9C 0xEB8FA8
    (void)g_EAED9C; (void)g_EB8FA8;
//      calls (guest VA order):
    IsStateGateOpen(); // 0x0064B6E0

// ---- region L_00653079 (0x00653079, lift 5388-5523) join
//      preds: L_00652F6A, L_00653041, L_0065305E
//      goto exits: L_006530C8, L_006530FC, L_0065310F, L_0065312A, L_0065313B, L_00653145, L_00653158, L_0065315A
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C
    (void)self->m_009C;
//      globals: 0xA176D8 0xA177F0
    (void)g_A176D8; (void)g_A177F0;

// ---- region L_0065315A (0x0065315A, lift 5524-5581) join
//      preds: L_00653079, L_006530C8, L_00653145
//      goto exits: L_00653175, L_006531AD, L_006531BB, L_006531C9, L_006531D5, L_006531E1, L_006531E3, L_00653225, L_00653229
//      reconstructed below at the structural level.
//      indirect call site(s): 00653195
//      @this ebx fields: +0xCC
    (void)self->m_00CC;

// ---- region L_006531D5 (0x006531D5, lift 5582-5601) join
//      preds: L_006531AD, L_006531BB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0
    (void)g_A176D0;

// ---- region L_006531F7 (0x006531F7, lift 5602-5682) LOOP HEAD (back edge from L_00653229)
//      preds: L_00653229
//      goto exits: L_006531F7, L_00653262, L_00653288, L_006532B8, L_006532C2, L_006532CB, L_006532DA, L_006532E0
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0 0xA17738 0xA177E0
    (void)g_A176D0; (void)g_A17738; (void)g_A177E0;

// ---- region L_006532DA (0x006532DA, lift 5683-5684) join
//      preds: L_00653262, L_00653288, L_006532C2
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;

// ---- region L_006532E0 (0x006532E0, lift 5685-5709) join
//      preds: L_006531F7, L_00653262, L_00653288
//      goto exits: L_006532F9, L_00653316, L_00653331
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00653331 (0x00653331, lift 5710-5845) join
//      preds: L_006532E0, L_006532F9, L_00653316
//      goto exits: L_00653361, L_0065337C, L_00653389, L_0065338A, L_00653398, L_006533DD, L_006533E1, L_0065341C, L_00653429, L_0065342B, L_00653510
//      reconstructed below at the structural level.
//      @this ebx fields: +0x348 +0x41C +0x810
    (void)self->m_0348; (void)self->m_041C; (void)self->m_0810;
//      globals: 0xA17738
    (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420 x2

// ---- region L_0065342B (0x0065342B, lift 5846-5985) join
//      preds: L_006533E1, L_0065341C
//      goto exits: L_0065345C, L_00653460, L_00653487, L_0065349C, L_006534A0, L_006534BD, L_006534C3, L_006534C5, L_006534E5, L_006534F8, L_006534FA
//      reconstructed below at the structural level.
//      globals: 0xA17740 0xA177D8 0xA177F0 0xA180C0
    (void)g_A17740; (void)g_A177D8; (void)g_A177F0; (void)g_A180C0;

// ---- region L_006534FA (0x006534FA, lift 5986-6044) join
//      preds: L_006534C5, L_006534E5
//      goto exits: L_00653548, L_00653559, L_0065355B, L_00653571
//      reconstructed below at the structural level.
//      globals: 0xA177F0
    (void)g_A177F0;

// ---- region L_0065355B (0x0065355B, lift 6045-6062) join
//      preds: L_00653510, L_00653548
//      reconstructed below at the structural level.
//      globals: 0xA17740
    (void)g_A17740;

// ---- region L_00653583 (0x00653583, lift 6063-6201) join
//      preds: L_00651936, L_006519F7, L_00651A1B
//      goto exits: L_006535AC, L_006535D4, L_0065360D, L_0065362B, L_0065364C, L_0065365B, L_0065367A, L_00653758
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x420
    (void)self->m_00CC; (void)self->m_0420;
//      globals: 0xA176D0 0xA17740 0xA17750 0xA17AD8 0xA17CE8 0xA17E00 0xA18780
    (void)g_A176D0; (void)g_A17740; (void)g_A17750; (void)g_A17AD8; (void)g_A17CE8; (void)g_A17E00; (void)g_A18780;

// ---- region L_0065367A (0x0065367A, lift 6202-6411) join LOOP HEAD (back edge from L_00653765)
//      preds: L_0065362B, L_00653765
//      goto exits: L_0065367A, L_006536BC, L_006536FE, L_00653733, L_00653765, L_00653770, L_00653781, L_0065379E, L_006537AD, L_006537BB, L_006539C5, L_006539C9, L_006539CB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C
    (void)self->m_048C;
//      globals: 0xA18778
    (void)g_A18778;

// ---- region L_006537BB (0x006537BB, lift 6412-6449) join
//      preds: L_00653733, L_00653781
//      goto exits: L_006537E6, L_006537F3
//      reconstructed below at the structural level.
//      globals: 0xA177E0 0xA17F10
    (void)g_A177E0; (void)g_A17F10;

// ---- region L_006537F3 (0x006537F3, lift 6450-6503) join
//      preds: L_006537BB, L_006537E6
//      goto exits: L_00653847, L_00653854, L_006538D5
//      reconstructed below at the structural level.
//      globals: 0xA17AD8
    (void)g_A17AD8;

// ---- region L_00653854 (0x00653854, first insn 0x00653856, lift 6504-6573) join
//      preds: L_006537F3, L_00653847
//      goto exits: L_00653865, L_0065387E, L_0065388D, L_006538A4, L_006538BC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006538A4 (0x006538A4, first insn 0x006538A6, lift 6574-6662) join LOOP HEAD (back edge from L_006538CF)
//      preds: L_00653865, L_006538CF
//      goto exits: L_006538A4, L_006538CF, L_006538D7, L_006538FE, L_00653915, L_00653917
//      reconstructed below at the structural level.
//      globals: 0xA17CD8 0xA18708
    (void)g_A17CD8; (void)g_A18708;

// ---- region L_00653917 (0x00653917, lift 6663-6729) join
//      preds: L_006538D7, L_006538FE
//      goto exits: L_00653953, L_0065395B, L_00653978, L_00653985
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0xA177E0
    (void)g_A177E0;
//      calls (guest VA order):
    IndexToEntry(); // 0x006495A0 x3

// ---- region L_00653985 (0x00653985, lift 6730-6751) join
//      preds: L_0065395B, L_00653978
//      goto exits: L_006539AC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539A2 (0x006539A2, lift 6752-6791) LOOP HEAD (back edge from L_006539AC)
//      preds: L_006539AC
//      goto exits: L_006539A2, L_006539CB, L_006539E5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539CB (0x006539CB, lift 6792-6806) join
//      preds: L_0065367A, L_006536BC, L_006539C5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539E5 (0x006539E5, lift 6807-7020) join
//      preds: L_006539A2, L_006539AC
//      goto exits: L_00653A89, L_00653A8B, L_00653AE2, L_00653AE4, L_00653BB4, L_00653BC3, L_00653BC5
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x992374 0xA176E0 0xA17740 0xA17748 0xA177D8 0xA178D0 0xA17E10 0xA17EA8 0xA18790
    (void)g_94677C; (void)g_992374; (void)g_A176E0; (void)g_A17740; (void)g_A17748; (void)g_A177D8; (void)g_A178D0; (void)g_A17E10; (void)g_A17EA8; (void)g_A18790;
//      calls (guest VA order):
    sub_00655480(); // 0x00655480
    sub_00833030(); // 0x00833030 x2
    CipowThunk(); // 0x008F1C0C x3

// ---- region L_00653BC5 (0x00653BC5, lift 7021-7029) join
//      preds: L_00653AE4, L_00653BB4
//      reconstructed below at the structural level.
//      globals: 0xA17CD8 0xA18708
    (void)g_A17CD8; (void)g_A18708;

// ---- region L_00653BD5 (0x00653BD5, lift 7030-7494) join
//      preds: L_006516BD, L_006517A0, L_006517C2
//      goto exits: L_00653DED, L_00653EF1, L_00653EF3, L_00653F28, L_00653F2A, L_00653FA8, L_0065400E, L_00654010, L_00654045, L_00654047, L_006540C0, L_0065423C, L_00654243, L_00654258, L_00654285, L_00654293, L_00654395, L_00654397, L_006543B3, L_006543B7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xF8 +0x558 +0x810 +0x844 +0x89C +0xBE8 +0xC3C
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00F8; (void)self->m_0558; (void)self->m_0810; (void)self->m_0844;
    (void)self->m_089C; (void)self->m_0BE8; (void)self->m_0C3C;
//      globals: 0x625D90 0x98BCBC 0xA176A0 0xA17CE8 0xA90960
    (void)g_625D90; (void)g_98BCBC; (void)g_A176A0; (void)g_A17CE8; (void)g_A90960;
//      calls (guest VA order):
    sub_00837FE0(); // 0x00837FE0
    sub_005E3EB0(); // 0x005E3EB0 x4
    sub_00838050(); // 0x00838050
    sub_008380C0(); // 0x008380C0 x2
    sub_0040F9C0(); // 0x0040F9C0 x2
    sub_0040F960(); // 0x0040F960 x2
    DestroySequenceVector(); // 0x008C69E3
    sub_0061EE60(); // 0x0061EE60
    sub_00837CA0(); // 0x00837CA0
    sub_004188E0(); // 0x004188E0 x12
    sub_006499A0(); // 0x006499A0
    sub_0065FC90(); // 0x0065FC90

// ---- region L_006543B7 (0x006543B7, lift 7495-7620) join
//      preds: L_00654293, L_00654397
//      goto exits: L_006544E4, L_0065451E, L_006545DC, L_006545F2
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBEC
    (void)self->m_0BEC;
//      globals: 0xA177F0 0xA17840 0xA17A98
    (void)g_A177F0; (void)g_A17840; (void)g_A17A98;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0
    sub_008F1BFA(); // 0x008F1BFA x2

// ---- region L_00654547 (0x00654547, lift 7621-7625) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00654549 (0x00654549, lift 7626-7709) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      goto exits: L_00654547, L_00654549, L_0065465B
//      reconstructed below at the structural level.
//      @this ebx fields: +0x628 +0x62C +0x630 +0x634 +0x638 +0x63C
    (void)self->m_0628; (void)self->m_062C; (void)self->m_0630; (void)self->m_0634; (void)self->m_0638; (void)self->m_063C;
//      globals: 0xA176A0 0xA179A8
    (void)g_A176A0; (void)g_A179A8;
//      calls (guest VA order):
    Vec3Subtract(); // 0x00410140
    sub_0040F960(); // 0x0040F960

// ---- region L_0065465B (0x0065465B, lift 7710-7887) join
//      preds: L_00654549, L_006545F2
//      goto exits: L_00654738, L_00654763, L_0065477C, L_0065478D, L_006547A2, L_006547C0, L_006547CF, L_006547EE, L_00654861, L_00654863, L_0065488A, L_006548A1, L_006548AB, L_006548D5, L_006550C5
//      reconstructed below at the structural level.
//      indirect call site(s): 006547DD, 006547EC, 006547F5
//      @this ebx fields: +0x9C +0xEC +0xF0 +0x348 +0x844 +0xBF4
    (void)self->m_009C; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0348; (void)self->m_0844; (void)self->m_0BF4;
//      globals: 0xA17738 0xA17A68 0xA17DA4
    (void)g_A17738; (void)g_A17A68; (void)g_A17DA4;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0 x4
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_0076A420(); // 0x0076A420
    sub_0065E110(); // 0x0065E110

// ---- region L_006548D5 (0x006548D5, lift 7888-8042) join
//      preds: L_00654863, L_006548A1, L_006548AB
//      goto exits: L_0065493B, L_0065497C, L_00654A41, L_00654A9A, L_00654B4A, L_00654D32, L_00654EB8
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C +0xCC +0xFC +0x38C +0x48C +0x810
    (void)self->m_009C; (void)self->m_00CC; (void)self->m_00FC; (void)self->m_038C; (void)self->m_048C; (void)self->m_0810;
//      globals: 0x98CF10 0x99A784 0x9BE4A0 0xA17738
    (void)g_98CF10; (void)g_99A784; (void)g_9BE4A0; (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420
    sub_0076A1C0(); // 0x0076A1C0
    sub_00672660(); // 0x00672660
    sub_00833030(); // 0x00833030
    sub_00668C90(); // 0x00668C90
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    sub_008386E0(); // 0x008386E0 x2
    sub_00690940(); // 0x00690940 x2
    sub_0041D9C0(); // 0x0041D9C0
    sub_00837BC0(); // 0x00837BC0
    sub_008379F0(); // 0x008379F0
    sub_004122B0(); // 0x004122B0
    sub_00617C60(); // 0x00617C60

// ---- region L_00654B4A (0x00654B4A, lift 8043-8203) join
//      preds: L_0065493B, L_0065497C, L_00654A41
//      goto exits: L_00654BC7, L_00654BFD, L_00654C2B, L_00654C2D, L_00654C6B, L_00654D32
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x348 +0x810 +0xBE8
    (void)self->m_00CC; (void)self->m_0348; (void)self->m_0810; (void)self->m_0BE8;
//      globals: 0x992374 0x9BE4A0 0xA177E0 0xA18748 0xEAEEA8
    (void)g_992374; (void)g_9BE4A0; (void)g_A177E0; (void)g_A18748; (void)g_EAEEA8;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90
    sub_00412300(); // 0x00412300
    sub_008388D0(); // 0x008388D0
    ApplyIndexedValue(); // 0x0076B750
    sub_0065F250(); // 0x0065F250
    sub_00433D40(); // 0x00433D40
    sub_00433D20(); // 0x00433D20
    sub_0040F960(); // 0x0040F960

// ---- region L_00654D32 (0x00654D32, lift 8204-8323) join
//      preds: L_006548D5, L_00654C6B
//      goto exits: L_00654DED, L_00654E37, L_00654E5C, L_00654E6D, L_00654EA7
//      reconstructed below at the structural level.
//      indirect call site(s): 00654D3E
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x946774 0xA177E0
    (void)g_946774; (void)g_A177E0;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90 x6

// ---- region L_00654E6D (0x00654E6D, lift 8324-8384) join
//      preds: L_00654E37, L_00654E5C
//      goto exits: L_00654EF1, L_00654EFB, L_00654F01
//      reconstructed below at the structural level.
//      indirect call site(s): 00654EBF
//      globals: 0xA176A0 0xA17740 0xA17AE8
    (void)g_A176A0; (void)g_A17740; (void)g_A17AE8;

// ---- region L_00654F01 (0x00654F01, lift 8385-8466) join
//      preds: L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//      goto exits: L_00654F8F, L_00654FA8, L_00655029, L_00655042
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xFC +0x100
    (void)self->m_00CC; (void)self->m_00FC; (void)self->m_0100;
//      calls (guest VA order):
    sub_00658EB0(); // 0x00658EB0 x2
    sub_004188E0(); // 0x004188E0 x2
    sub_004C1920(); // 0x004C1920 x2
    sub_004C1B30(); // 0x004C1B30 x2
    sub_0041D9C0(); // 0x0041D9C0 x2

// ---- region L_00655042 (0x00655042, lift 8467-8660) join
//      preds: L_00654F01, L_00654FA8
//      goto exits: L_00655068, L_0065506B, L_0065508F, L_006550B0, L_006550B2, L_00655100, L_0065510A, L_0065513C, L_00655183, L_00655185, L_0065519A, L_006551B5, L_006551B7, L_006551CC, L_006551F6, L_00655206, L_00655221, L_00655223, L_00655235, L_00655250 ...
//      reconstructed below at the structural level.
//      indirect call site(s): 006550E4, 006550FE, 0065512E
//      @this ebx fields: +0xD0 +0x34C +0x810 +0x848 +0x85C +0x9E4 +0xC1C
    (void)self->m_00D0; (void)self->m_034C; (void)self->m_0810; (void)self->m_0848; (void)self->m_085C; (void)self->m_09E4;
    (void)self->m_0C1C;
//      globals: 0xA176A0
    (void)g_A176A0;
//      calls (guest VA order):
    sub_00642B30(); // 0x00642B30
    sub_00642870(); // 0x00642870

// ---- region L_00655272 (0x00655272, lift 8661-8662) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00655274 (0x00655274, lift 8663-8664) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0065527B (0x0065527B, lift 8665-8790) join
//      preds: L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
//      goto exits: L_006552A9, L_00655312, L_0065532E, L_0065534A, L_0065537F, L_006553B4, L_006553B6
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0xEC +0xF0 +0x890 +0x894 +0x898 +0xC3C +0xC78
    (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0890; (void)self->m_0894; (void)self->m_0898;
    (void)self->m_0C3C; (void)self->m_0C78;
//      calls (guest VA order):
    sub_0064BBF0(); // 0x0064BBF0
    DispatchListNodes(); // 0x00677210
    sub_0066EB40(); // 0x0066EB40
    sub_0066EC40(); // 0x0066EC40
    sub_0066ED70(); // 0x0066ED70
    sub_00671940(); // 0x00671940
    sub_00405B40(); // 0x00405B40
    sub_008C68A1(); // 0x008C68A1

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 6097 lines, 338 labels; @branches 292, @indirect 9.
// ABI: ret 0xC (3 stack dwords), 2 guest argument dword(s) beside the object.
// Frame: no prologue - this is a mid-body entry point; it runs on the frame of the caller-side path and returns through the shared epilogue.
// Family: one of the 20 entries into the shared car body that ends at 0x00655400 (same code, different entry states).
// First join/state head: L_00652342 (lift line 800).
// Loop heads (labels with a back edge): 15: L_00652666, L_00652668, L_00652A33, L_00652CBB, L_00652CBD, L_00652D61, L_00652D63, L_00652F50, L_00652F52, L_006531F7, L_0065367A, L_006538A4 ...
// Exit: 006553E7.
//
// @lift 006517D9
// @this ebx
// @class clMakeCarBaseGiant
// @branches 292
// @indirect 9
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_00652342 (0x00652342): <- L_00652235, L_00652297, L_006522A9
//   L_0065241D (0x0065241D): <- L_0065239B, L_006523DB
//   L_00652465 (0x00652465): <- L_0065241D, L_0065244A
//   L_00652556 (0x00652556): <- L_00652488, L_00652517, L_0065253E
//   L_0065261A (0x0065261A): <- L_006525B1, L_00652601
//   L_00652666 (0x00652666): <- L_00652697  [loop back: L_00652697]
//   L_00652668 (0x00652668): <- L_00652697  [loop back: L_00652697]
//   L_00652826 (0x00652826): <- L_006527DD, L_0065280E
//   L_0065295A (0x0065295A): <- L_00652913, L_0065294B
//   L_006529B1 (0x006529B1): <- L_0065295A, L_0065298F
//   L_006529B3 (0x006529B3): <- L_006528A0, L_006528F4, L_0065299B
//   L_00652A33 (0x00652A33): <- L_006529E0, L_00652AC2  [loop back: L_00652AC2]
//   L_00652BCB (0x00652BCB): <- L_00652A72, L_00652AE4, L_00652B34
//   L_00652C13 (0x00652C13): <- L_00652BCB, L_00652C02
//   L_00652C67 (0x00652C67): <- L_00652C13, L_00652C50
//   L_00652CBB (0x00652CBB): <- L_00652CF2  [loop back: L_00652CF2]
//   L_00652CBD (0x00652CBD): <- L_00652C67, L_00652C93, L_00652CF2  [loop back: L_00652CF2]
//   L_00652D12 (0x00652D12): <- L_00652CBD, L_00652D01
//   L_00652D61 (0x00652D61): <- L_00652D8F  [loop back: L_00652D8F]
//   L_00652D63 (0x00652D63): <- L_00652D8F  [loop back: L_00652D8F]
//   L_00652E7D (0x00652E7D): <- L_00652E3B, L_00652E66
//   L_00652F50 (0x00652F50): <- L_0065302B  [loop back: L_0065302B]
//   L_00652F52 (0x00652F52): <- L_0065302B  [loop back: L_0065302B]
//   L_00652F6A (0x00652F6A): <- L_00652EC0, L_00652F0C
//   L_00653079 (0x00653079): <- L_00652F6A, L_00653041, L_0065305E
//   L_0065315A (0x0065315A): <- L_00653079, L_006530C8, L_00653145
//   L_006531D5 (0x006531D5): <- L_006531AD, L_006531BB
//   L_006531F7 (0x006531F7): <- L_00653229  [loop back: L_00653229]
//   L_006532DA (0x006532DA): <- L_00653262, L_00653288, L_006532C2
//   L_006532E0 (0x006532E0): <- L_006531F7, L_00653262, L_00653288
//   L_00653331 (0x00653331): <- L_006532E0, L_006532F9, L_00653316
//   L_0065342B (0x0065342B): <- L_006533E1, L_0065341C
//   L_006534FA (0x006534FA): <- L_006534C5, L_006534E5
//   L_0065355B (0x0065355B): <- L_00653510, L_00653548
//   L_00653583 (0x00653583): <- L_00651936, L_006519F7, L_00651A1B
//   L_0065367A (0x0065367A): <- L_0065362B, L_00653765  [loop back: L_00653765]
//   L_006537BB (0x006537BB): <- L_00653733, L_00653781
//   L_006537F3 (0x006537F3): <- L_006537BB, L_006537E6
//   L_00653854 (0x00653854): <- L_006537F3, L_00653847
//   L_006538A4 (0x006538A4): <- L_00653865, L_006538CF  [loop back: L_006538CF]
//   L_00653917 (0x00653917): <- L_006538D7, L_006538FE
//   L_00653985 (0x00653985): <- L_0065395B, L_00653978
//   L_006539A2 (0x006539A2): <- L_006539AC  [loop back: L_006539AC]
//   L_006539CB (0x006539CB): <- L_0065367A, L_006536BC, L_006539C5
//   L_006539E5 (0x006539E5): <- L_006539A2, L_006539AC
//   L_00653BC5 (0x00653BC5): <- L_00653AE4, L_00653BB4
//   L_006543B7 (0x006543B7): <- L_00654293, L_00654397
//   L_00654547 (0x00654547): <- L_006545DC  [loop back: L_006545DC]
//   L_00654549 (0x00654549): <- L_006545DC  [loop back: L_006545DC]
//   L_0065465B (0x0065465B): <- L_00654549, L_006545F2
//   L_006548D5 (0x006548D5): <- L_00654863, L_006548A1, L_006548AB
//   L_00654B4A (0x00654B4A): <- L_0065493B, L_0065497C, L_00654A41
//   L_00654D32 (0x00654D32): <- L_006548D5, L_00654C6B
//   L_00654E6D (0x00654E6D): <- L_00654E37, L_00654E5C
//   L_00654F01 (0x00654F01): <- L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//   L_00655042 (0x00655042): <- L_00654F01, L_00654FA8
//   L_00655272 (0x00655272): <- L_00655235, L_00655250, L_0065525E
//   L_00655274 (0x00655274): <- L_00655235, L_00655250, L_0065525E
//   L_0065527B (0x0065527B): <- L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
// ===== loops (head, back edges, span of the loop region) ===================
//   L_00652666 (0x00652666): head line 1199, back from L_00652697, span 1199-1228
//   L_00652668 (0x00652668): head line 1205, back from L_00652697, span 1205-1228
//   L_00652A33 (0x00652A33): head line 1825, back from L_00652AC2, span 1825-1899
//   L_00652CBB (0x00652CBB): head line 2217, back from L_00652CF2, span 2217-2251
//   L_00652CBD (0x00652CBD): head line 2223, back from L_00652CF2, span 2223-2251
//   L_00652D61 (0x00652D61): head line 2327, back from L_00652D8F, span 2327-2361
//   L_00652D63 (0x00652D63): head line 2332, back from L_00652D8F, span 2332-2361
//   L_00652F50 (0x00652F50): head line 2598, back from L_0065302B, span 2598-2674
//   L_00652F52 (0x00652F52): head line 2604, back from L_0065302B, span 2604-2674
//   L_006531F7 (0x006531F7): head line 2921, back from L_00653229, span 2921-2943
//   L_0065367A (0x0065367A): head line 3521, back from L_00653765, span 3521-3651
//   L_006538A4 (0x006538A4): head line 3893, back from L_006538CF, span 3893-3922
//   L_006539A2 (0x006539A2): head line 4071, back from L_006539AC, span 4071-4078
//   L_00654547 (0x00654547): head line 4928, back from L_006545DC, span 4928-4973
//   L_00654549 (0x00654549): head line 4933, back from L_006545DC, span 4933-4973
uint32_t SharedCarBodyEntry_006517D9(clMakeCarBaseGiant *self, ...)
{
    (void)self;
// ---- entry region (0x006517D9, lift 1-799)
//      goto exits: L_00651862, L_006518CF, L_00651902, L_00651906, L_0065191C, L_0065192C, L_00651932, L_00651936, L_006519F7, L_00651A1B, L_00651A32, L_006521AD, L_006521B3, L_006521F4, L_00652205, L_00652207, L_0065220B, L_00652235, L_00652297, L_006522A9 ...
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x3E0 +0x5E8 +0x5EC +0x5F0 +0x608 +0x60C +0x610
    (void)self->m_00CC; (void)self->m_03E0; (void)self->m_05E8; (void)self->m_05EC; (void)self->m_05F0; (void)self->m_0608;
    (void)self->m_060C; (void)self->m_0610;
//      globals: 0x946784 0x94679C 0x948D5C 0x98BCBC 0x98BCD8 0x98BEE8 0x98C624 0x990F70 0x99265C 0x9BE4A0 0xA176A0 0xA17740 0xA17788 0xA177D8 0xA177F0 0xA17C60 0xA17F40 0xA8CFE4 0xEAED9C 0xEB8FA4 0xEB8FA8
    (void)g_946784; (void)g_94679C; (void)g_948D5C; (void)g_98BCBC; (void)g_98BCD8; (void)g_98BEE8; (void)g_98C624; (void)g_990F70; (void)g_99265C; (void)g_9BE4A0; (void)g_A176A0; (void)g_A17740; (void)g_A17788; (void)g_A177D8; (void)g_A177F0; (void)g_A17C60; (void)g_A17F40; (void)g_A8CFE4; (void)g_EAED9C; (void)g_EB8FA4; (void)g_EB8FA8;
//      calls (guest VA order):
    sub_0040FA40(); // 0x0040FA40 x2
    sub_00874130(); // 0x00874130
    sub_00838840(); // 0x00838840 x2
    CipowThunk(); // 0x008F1C0C x3
    CarScaleRatio(); // 0x00873EC0

// ---- region L_00652342 (0x00652342, lift 800-912) join
//      preds: L_00652235, L_00652297, L_006522A9
//      goto exits: L_0065239B, L_006523C0, L_006523DB, L_006523F2, L_0065241D
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA177F0 0xA17AD8
    (void)g_A177F0; (void)g_A17AD8;
//      calls (guest VA order):
    CarScaleRatio(); // 0x00873EC0

// ---- region L_0065241D (0x0065241D, lift 913-963) join
//      preds: L_0065239B, L_006523DB
//      goto exits: L_0065244A, L_0065245F, L_00652465
//      reconstructed below at the structural level.
//      globals: 0x98BCD8
    (void)g_98BCD8;

// ---- region L_00652465 (0x00652465, lift 964-1057) join
//      preds: L_0065241D, L_0065244A
//      goto exits: L_00652488, L_00652517, L_0065253E, L_00652554, L_00652556
//      reconstructed below at the structural level.
//      @this ebx fields: +0x46D
    (void)self->m_046D;
//      globals: 0x948D5C 0x992374 0xA17840 0xA17F30
    (void)g_948D5C; (void)g_992374; (void)g_A17840; (void)g_A17F30;

// ---- region L_00652556 (0x00652556, lift 1058-1155) join
//      preds: L_00652488, L_00652517, L_0065253E
//      goto exits: L_00652573, L_0065257F, L_006525A6, L_006525B1, L_00652601, L_00652618, L_0065261A
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0xEAEE80
    (void)g_EAEE80;
//      calls (guest VA order):
    EntryForValue(); // 0x00431240 x2

// ---- region L_0065261A (0x0065261A, lift 1156-1198) join
//      preds: L_006525B1, L_00652601
//      goto exits: L_00652637, L_00652697
//      reconstructed below at the structural level.
//      globals: 0xA17988 0xA17C68
    (void)g_A17988; (void)g_A17C68;

// ---- region L_00652666 (0x00652666, lift 1199-1204) LOOP HEAD (back edge from L_00652697)
//      preds: L_00652697
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652668 (0x00652668, lift 1205-1435) LOOP HEAD (back edge from L_00652697)
//      preds: L_00652697
//      goto exits: L_00652666, L_00652668, L_006526A6, L_006526A8, L_00652709, L_0065271C, L_0065271E, L_00652724, L_0065275B, L_00652763, L_00652771, L_006527CB, L_006527CD, L_006527DD, L_0065280E, L_00652824, L_00652826
//      reconstructed below at the structural level.
//      @this ebx fields: +0x810
    (void)self->m_0810;
//      globals: 0x94677C 0x98BCD8 0x99265C 0xA17740 0xA18788
    (void)g_94677C; (void)g_98BCD8; (void)g_99265C; (void)g_A17740; (void)g_A18788;

// ---- region L_00652826 (0x00652826, lift 1436-1650) join
//      preds: L_006527DD, L_0065280E
//      goto exits: L_00652839, L_00652845, L_0065289A, L_0065289C, L_006528A0, L_006528E3, L_006528F4, L_00652907, L_00652913, L_0065294B, L_00652958, L_0065295A, L_0065299B, L_006529A5, L_006529B3
//      reconstructed below at the structural level.
//      @this ebx fields: +0x464
    (void)self->m_0464;
//      globals: 0x98BCBC 0x99265C 0xA176A0 0xA177F0
    (void)g_98BCBC; (void)g_99265C; (void)g_A176A0; (void)g_A177F0;

// ---- region L_0065295A (0x0065295A, lift 1651-1742) join
//      preds: L_00652913, L_0065294B
//      goto exits: L_0065297E, L_0065298F, L_006529AB, L_006529AF, L_006529B1, L_006529B3
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006529B1 (0x006529B1, first insn 0x006517D9, lift 1743-1748) join
//      preds: L_0065295A, L_0065298F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006529B3 (0x006529B3, lift 1749-1824) join
//      preds: L_006528A0, L_006528F4, L_0065299B
//      goto exits: L_006529E0, L_006529FF, L_00652A16, L_00652A33, L_00652AAD, L_00652F0C
//      reconstructed below at the structural level.
//      globals: 0xA177E0
    (void)g_A177E0;

// ---- region L_00652A33 (0x00652A33, lift 1825-2052) join LOOP HEAD (back edge from L_00652AC2)
//      preds: L_006529E0, L_00652AC2
//      goto exits: L_00652A33, L_00652A72, L_00652AC2, L_00652AD1, L_00652AE4, L_00652B21, L_00652B34, L_00652B5F, L_00652B74, L_00652BAD, L_00652BAF, L_00652BCB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x464
    (void)self->m_0464;
//      globals: 0xA177F0 0xA17CE8
    (void)g_A177F0; (void)g_A17CE8;
//      calls (guest VA order):
    sub_008F1C06(); // 0x008F1C06 x3

// ---- region L_00652BCB (0x00652BCB, lift 2053-2106) join
//      preds: L_00652A72, L_00652AE4, L_00652B34
//      goto exits: L_00652C02, L_00652C11, L_00652C13
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652C13 (0x00652C13, lift 2107-2156) join
//      preds: L_00652BCB, L_00652C02
//      goto exits: L_00652C50, L_00652C65, L_00652C67
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA17880 0xA17898
    (void)g_A17880; (void)g_A17898;

// ---- region L_00652C67 (0x00652C67, lift 2157-2216) join
//      preds: L_00652C13, L_00652C50
//      goto exits: L_00652C93, L_00652CA4, L_00652CBD, L_00652CF2
//      reconstructed below at the structural level.
//      globals: 0xA177D8 0xA17868
    (void)g_A177D8; (void)g_A17868;

// ---- region L_00652CBB (0x00652CBB, lift 2217-2222) LOOP HEAD (back edge from L_00652CF2)
//      preds: L_00652CF2
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652CBD (0x00652CBD, lift 2223-2288) join LOOP HEAD (back edge from L_00652CF2)
//      preds: L_00652C67, L_00652C93, L_00652CF2
//      goto exits: L_00652CBB, L_00652CBD, L_00652D01, L_00652D10, L_00652D12
//      reconstructed below at the structural level.
//      globals: 0xA17A50 0xA17F10 0xA18230
    (void)g_A17A50; (void)g_A17F10; (void)g_A18230;

// ---- region L_00652D12 (0x00652D12, lift 2289-2326) join
//      preds: L_00652CBD, L_00652D01
//      goto exits: L_00652D8F
//      reconstructed below at the structural level.
//      globals: 0xA176E0 0xA17E48
    (void)g_A176E0; (void)g_A17E48;
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C

// ---- region L_00652D61 (0x00652D61, lift 2327-2331) LOOP HEAD (back edge from L_00652D8F)
//      preds: L_00652D8F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652D63 (0x00652D63, lift 2332-2507) LOOP HEAD (back edge from L_00652D8F)
//      preds: L_00652D8F
//      goto exits: L_00652D61, L_00652D63, L_00652D9E, L_00652DA0, L_00652E12, L_00652E14, L_00652E37, L_00652E3B, L_00652E66, L_00652E7B, L_00652E7D
//      reconstructed below at the structural level.
//      globals: 0x98BE38 0xA176E0 0xA17A50 0xA17CD8 0xA18230
    (void)g_98BE38; (void)g_A176E0; (void)g_A17A50; (void)g_A17CD8; (void)g_A18230;
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C x2

// ---- region L_00652E7D (0x00652E7D, lift 2508-2597) join
//      preds: L_00652E3B, L_00652E66
//      goto exits: L_00652EC0, L_00652F6A, L_0065302B
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x464
    (void)self->m_00CC; (void)self->m_0464;
//      globals: 0xA176A0 0xA176E0 0xA177D8
    (void)g_A176A0; (void)g_A176E0; (void)g_A177D8;
//      calls (guest VA order):
    sub_0040F960(); // 0x0040F960
    sub_0040F9C0(); // 0x0040F9C0
    CipowThunk(); // 0x008F1C0C

// ---- region L_00652F50 (0x00652F50, lift 2598-2603) LOOP HEAD (back edge from L_0065302B)
//      preds: L_0065302B
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652F52 (0x00652F52, lift 2604-2613) LOOP HEAD (back edge from L_0065302B)
//      preds: L_0065302B
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652F6A (0x00652F6A, lift 2614-2706) join
//      preds: L_00652EC0, L_00652F0C
//      goto exits: L_00652F50, L_00652F52, L_00653041, L_0065305E, L_00653079, L_006533D5
//      reconstructed below at the structural level.
//      globals: 0xEAED9C 0xEB8FA8
    (void)g_EAED9C; (void)g_EB8FA8;
//      calls (guest VA order):
    IsStateGateOpen(); // 0x0064B6E0

// ---- region L_00653079 (0x00653079, lift 2707-2842) join
//      preds: L_00652F6A, L_00653041, L_0065305E
//      goto exits: L_006530C8, L_006530FC, L_0065310F, L_0065312A, L_0065313B, L_00653145, L_00653158, L_0065315A
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C
    (void)self->m_009C;
//      globals: 0xA176D8 0xA177F0
    (void)g_A176D8; (void)g_A177F0;

// ---- region L_0065315A (0x0065315A, lift 2843-2900) join
//      preds: L_00653079, L_006530C8, L_00653145
//      goto exits: L_00653175, L_006531AD, L_006531BB, L_006531C9, L_006531D5, L_006531E1, L_006531E3, L_00653225, L_00653229
//      reconstructed below at the structural level.
//      indirect call site(s): 00653195
//      @this ebx fields: +0xCC
    (void)self->m_00CC;

// ---- region L_006531D5 (0x006531D5, lift 2901-2920) join
//      preds: L_006531AD, L_006531BB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0
    (void)g_A176D0;

// ---- region L_006531F7 (0x006531F7, lift 2921-3001) LOOP HEAD (back edge from L_00653229)
//      preds: L_00653229
//      goto exits: L_006531F7, L_00653262, L_00653288, L_006532B8, L_006532C2, L_006532CB, L_006532DA, L_006532E0
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0 0xA17738 0xA177E0
    (void)g_A176D0; (void)g_A17738; (void)g_A177E0;

// ---- region L_006532DA (0x006532DA, lift 3002-3003) join
//      preds: L_00653262, L_00653288, L_006532C2
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;

// ---- region L_006532E0 (0x006532E0, lift 3004-3028) join
//      preds: L_006531F7, L_00653262, L_00653288
//      goto exits: L_006532F9, L_00653316, L_00653331
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00653331 (0x00653331, lift 3029-3164) join
//      preds: L_006532E0, L_006532F9, L_00653316
//      goto exits: L_00653361, L_0065337C, L_00653389, L_0065338A, L_00653398, L_006533DD, L_006533E1, L_0065341C, L_00653429, L_0065342B, L_00653510
//      reconstructed below at the structural level.
//      @this ebx fields: +0x348 +0x41C +0x810
    (void)self->m_0348; (void)self->m_041C; (void)self->m_0810;
//      globals: 0xA17738
    (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420 x2

// ---- region L_0065342B (0x0065342B, lift 3165-3304) join
//      preds: L_006533E1, L_0065341C
//      goto exits: L_0065345C, L_00653460, L_00653487, L_0065349C, L_006534A0, L_006534BD, L_006534C3, L_006534C5, L_006534E5, L_006534F8, L_006534FA
//      reconstructed below at the structural level.
//      globals: 0xA17740 0xA177D8 0xA177F0 0xA180C0
    (void)g_A17740; (void)g_A177D8; (void)g_A177F0; (void)g_A180C0;

// ---- region L_006534FA (0x006534FA, lift 3305-3363) join
//      preds: L_006534C5, L_006534E5
//      goto exits: L_00653548, L_00653559, L_0065355B, L_00653571
//      reconstructed below at the structural level.
//      globals: 0xA177F0
    (void)g_A177F0;

// ---- region L_0065355B (0x0065355B, lift 3364-3381) join
//      preds: L_00653510, L_00653548
//      reconstructed below at the structural level.
//      globals: 0xA17740
    (void)g_A17740;

// ---- region L_00653583 (0x00653583, lift 3382-3520) join
//      preds: L_00651936, L_006519F7, L_00651A1B
//      goto exits: L_006535AC, L_006535D4, L_0065360D, L_0065362B, L_0065364C, L_0065365B, L_0065367A, L_00653758
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x420
    (void)self->m_00CC; (void)self->m_0420;
//      globals: 0xA176D0 0xA17740 0xA17750 0xA17AD8 0xA17CE8 0xA17E00 0xA18780
    (void)g_A176D0; (void)g_A17740; (void)g_A17750; (void)g_A17AD8; (void)g_A17CE8; (void)g_A17E00; (void)g_A18780;

// ---- region L_0065367A (0x0065367A, lift 3521-3730) join LOOP HEAD (back edge from L_00653765)
//      preds: L_0065362B, L_00653765
//      goto exits: L_0065367A, L_006536BC, L_006536FE, L_00653733, L_00653765, L_00653770, L_00653781, L_0065379E, L_006537AD, L_006537BB, L_006539C5, L_006539C9, L_006539CB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C
    (void)self->m_048C;
//      globals: 0xA18778
    (void)g_A18778;

// ---- region L_006537BB (0x006537BB, lift 3731-3768) join
//      preds: L_00653733, L_00653781
//      goto exits: L_006537E6, L_006537F3
//      reconstructed below at the structural level.
//      globals: 0xA177E0 0xA17F10
    (void)g_A177E0; (void)g_A17F10;

// ---- region L_006537F3 (0x006537F3, lift 3769-3822) join
//      preds: L_006537BB, L_006537E6
//      goto exits: L_00653847, L_00653854, L_006538D5
//      reconstructed below at the structural level.
//      globals: 0xA17AD8
    (void)g_A17AD8;

// ---- region L_00653854 (0x00653854, first insn 0x00653856, lift 3823-3892) join
//      preds: L_006537F3, L_00653847
//      goto exits: L_00653865, L_0065387E, L_0065388D, L_006538A4, L_006538BC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006538A4 (0x006538A4, first insn 0x006538A6, lift 3893-3981) join LOOP HEAD (back edge from L_006538CF)
//      preds: L_00653865, L_006538CF
//      goto exits: L_006538A4, L_006538CF, L_006538D7, L_006538FE, L_00653915, L_00653917
//      reconstructed below at the structural level.
//      globals: 0xA17CD8 0xA18708
    (void)g_A17CD8; (void)g_A18708;

// ---- region L_00653917 (0x00653917, lift 3982-4048) join
//      preds: L_006538D7, L_006538FE
//      goto exits: L_00653953, L_0065395B, L_00653978, L_00653985
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0xA177E0
    (void)g_A177E0;
//      calls (guest VA order):
    IndexToEntry(); // 0x006495A0 x3

// ---- region L_00653985 (0x00653985, lift 4049-4070) join
//      preds: L_0065395B, L_00653978
//      goto exits: L_006539AC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539A2 (0x006539A2, lift 4071-4110) LOOP HEAD (back edge from L_006539AC)
//      preds: L_006539AC
//      goto exits: L_006539A2, L_006539CB, L_006539E5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539CB (0x006539CB, lift 4111-4125) join
//      preds: L_0065367A, L_006536BC, L_006539C5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539E5 (0x006539E5, lift 4126-4339) join
//      preds: L_006539A2, L_006539AC
//      goto exits: L_00653A89, L_00653A8B, L_00653AE2, L_00653AE4, L_00653BB4, L_00653BC3, L_00653BC5
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x992374 0xA176E0 0xA17740 0xA17748 0xA177D8 0xA178D0 0xA17E10 0xA17EA8 0xA18790
    (void)g_94677C; (void)g_992374; (void)g_A176E0; (void)g_A17740; (void)g_A17748; (void)g_A177D8; (void)g_A178D0; (void)g_A17E10; (void)g_A17EA8; (void)g_A18790;
//      calls (guest VA order):
    sub_00655480(); // 0x00655480
    sub_00833030(); // 0x00833030 x2
    CipowThunk(); // 0x008F1C0C x3

// ---- region L_00653BC5 (0x00653BC5, lift 4340-4801) join
//      preds: L_00653AE4, L_00653BB4
//      goto exits: L_00653DED, L_00653EF1, L_00653EF3, L_00653F28, L_00653F2A, L_00653FA8, L_0065400E, L_00654010, L_00654045, L_00654047, L_006540C0, L_0065423C, L_00654243, L_00654258, L_00654285, L_00654293, L_00654395, L_00654397, L_006543B3, L_006543B7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xF8 +0x558 +0x810 +0x844 +0x89C +0xBE8 +0xC3C
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00F8; (void)self->m_0558; (void)self->m_0810; (void)self->m_0844;
    (void)self->m_089C; (void)self->m_0BE8; (void)self->m_0C3C;
//      globals: 0x625D90 0x98BCBC 0xA176A0 0xA17CD8 0xA17CE8 0xA18708 0xA90960
    (void)g_625D90; (void)g_98BCBC; (void)g_A176A0; (void)g_A17CD8; (void)g_A17CE8; (void)g_A18708; (void)g_A90960;
//      calls (guest VA order):
    sub_00837FE0(); // 0x00837FE0
    sub_005E3EB0(); // 0x005E3EB0 x4
    sub_00838050(); // 0x00838050
    sub_008380C0(); // 0x008380C0 x2
    sub_0040F9C0(); // 0x0040F9C0 x2
    sub_0040F960(); // 0x0040F960 x2
    DestroySequenceVector(); // 0x008C69E3
    sub_0061EE60(); // 0x0061EE60
    sub_00837CA0(); // 0x00837CA0
    sub_004188E0(); // 0x004188E0 x12
    sub_006499A0(); // 0x006499A0
    sub_0065FC90(); // 0x0065FC90

// ---- region L_006543B7 (0x006543B7, lift 4802-4927) join
//      preds: L_00654293, L_00654397
//      goto exits: L_006544E4, L_0065451E, L_006545DC, L_006545F2
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBEC
    (void)self->m_0BEC;
//      globals: 0xA177F0 0xA17840 0xA17A98
    (void)g_A177F0; (void)g_A17840; (void)g_A17A98;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0
    sub_008F1BFA(); // 0x008F1BFA x2

// ---- region L_00654547 (0x00654547, lift 4928-4932) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00654549 (0x00654549, lift 4933-5016) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      goto exits: L_00654547, L_00654549, L_0065465B
//      reconstructed below at the structural level.
//      @this ebx fields: +0x628 +0x62C +0x630 +0x634 +0x638 +0x63C
    (void)self->m_0628; (void)self->m_062C; (void)self->m_0630; (void)self->m_0634; (void)self->m_0638; (void)self->m_063C;
//      globals: 0xA176A0 0xA179A8
    (void)g_A176A0; (void)g_A179A8;
//      calls (guest VA order):
    Vec3Subtract(); // 0x00410140
    sub_0040F960(); // 0x0040F960

// ---- region L_0065465B (0x0065465B, lift 5017-5194) join
//      preds: L_00654549, L_006545F2
//      goto exits: L_00654738, L_00654763, L_0065477C, L_0065478D, L_006547A2, L_006547C0, L_006547CF, L_006547EE, L_00654861, L_00654863, L_0065488A, L_006548A1, L_006548AB, L_006548D5, L_006550C5
//      reconstructed below at the structural level.
//      indirect call site(s): 006547DD, 006547EC, 006547F5
//      @this ebx fields: +0x9C +0xEC +0xF0 +0x348 +0x844 +0xBF4
    (void)self->m_009C; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0348; (void)self->m_0844; (void)self->m_0BF4;
//      globals: 0xA17738 0xA17A68 0xA17DA4
    (void)g_A17738; (void)g_A17A68; (void)g_A17DA4;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0 x4
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_0076A420(); // 0x0076A420
    sub_0065E110(); // 0x0065E110

// ---- region L_006548D5 (0x006548D5, lift 5195-5349) join
//      preds: L_00654863, L_006548A1, L_006548AB
//      goto exits: L_0065493B, L_0065497C, L_00654A41, L_00654A9A, L_00654B4A, L_00654D32, L_00654EB8
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C +0xCC +0xFC +0x38C +0x48C +0x810
    (void)self->m_009C; (void)self->m_00CC; (void)self->m_00FC; (void)self->m_038C; (void)self->m_048C; (void)self->m_0810;
//      globals: 0x98CF10 0x99A784 0x9BE4A0 0xA17738
    (void)g_98CF10; (void)g_99A784; (void)g_9BE4A0; (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420
    sub_0076A1C0(); // 0x0076A1C0
    sub_00672660(); // 0x00672660
    sub_00833030(); // 0x00833030
    sub_00668C90(); // 0x00668C90
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    sub_008386E0(); // 0x008386E0 x2
    sub_00690940(); // 0x00690940 x2
    sub_0041D9C0(); // 0x0041D9C0
    sub_00837BC0(); // 0x00837BC0
    sub_008379F0(); // 0x008379F0
    sub_004122B0(); // 0x004122B0
    sub_00617C60(); // 0x00617C60

// ---- region L_00654B4A (0x00654B4A, lift 5350-5510) join
//      preds: L_0065493B, L_0065497C, L_00654A41
//      goto exits: L_00654BC7, L_00654BFD, L_00654C2B, L_00654C2D, L_00654C6B, L_00654D32
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x348 +0x810 +0xBE8
    (void)self->m_00CC; (void)self->m_0348; (void)self->m_0810; (void)self->m_0BE8;
//      globals: 0x992374 0x9BE4A0 0xA177E0 0xA18748 0xEAEEA8
    (void)g_992374; (void)g_9BE4A0; (void)g_A177E0; (void)g_A18748; (void)g_EAEEA8;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90
    sub_00412300(); // 0x00412300
    sub_008388D0(); // 0x008388D0
    ApplyIndexedValue(); // 0x0076B750
    sub_0065F250(); // 0x0065F250
    sub_00433D40(); // 0x00433D40
    sub_00433D20(); // 0x00433D20
    sub_0040F960(); // 0x0040F960

// ---- region L_00654D32 (0x00654D32, lift 5511-5630) join
//      preds: L_006548D5, L_00654C6B
//      goto exits: L_00654DED, L_00654E37, L_00654E5C, L_00654E6D, L_00654EA7
//      reconstructed below at the structural level.
//      indirect call site(s): 00654D3E
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x946774 0xA177E0
    (void)g_946774; (void)g_A177E0;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90 x6

// ---- region L_00654E6D (0x00654E6D, lift 5631-5691) join
//      preds: L_00654E37, L_00654E5C
//      goto exits: L_00654EF1, L_00654EFB, L_00654F01
//      reconstructed below at the structural level.
//      indirect call site(s): 00654EBF
//      globals: 0xA176A0 0xA17740 0xA17AE8
    (void)g_A176A0; (void)g_A17740; (void)g_A17AE8;

// ---- region L_00654F01 (0x00654F01, lift 5692-5773) join
//      preds: L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//      goto exits: L_00654F8F, L_00654FA8, L_00655029, L_00655042
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xFC +0x100
    (void)self->m_00CC; (void)self->m_00FC; (void)self->m_0100;
//      calls (guest VA order):
    sub_00658EB0(); // 0x00658EB0 x2
    sub_004188E0(); // 0x004188E0 x2
    sub_004C1920(); // 0x004C1920 x2
    sub_004C1B30(); // 0x004C1B30 x2
    sub_0041D9C0(); // 0x0041D9C0 x2

// ---- region L_00655042 (0x00655042, lift 5774-5967) join
//      preds: L_00654F01, L_00654FA8
//      goto exits: L_00655068, L_0065506B, L_0065508F, L_006550B0, L_006550B2, L_00655100, L_0065510A, L_0065513C, L_00655183, L_00655185, L_0065519A, L_006551B5, L_006551B7, L_006551CC, L_006551F6, L_00655206, L_00655221, L_00655223, L_00655235, L_00655250 ...
//      reconstructed below at the structural level.
//      indirect call site(s): 006550E4, 006550FE, 0065512E
//      @this ebx fields: +0xD0 +0x34C +0x810 +0x848 +0x85C +0x9E4 +0xC1C
    (void)self->m_00D0; (void)self->m_034C; (void)self->m_0810; (void)self->m_0848; (void)self->m_085C; (void)self->m_09E4;
    (void)self->m_0C1C;
//      globals: 0xA176A0
    (void)g_A176A0;
//      calls (guest VA order):
    sub_00642B30(); // 0x00642B30
    sub_00642870(); // 0x00642870

// ---- region L_00655272 (0x00655272, lift 5968-5969) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00655274 (0x00655274, lift 5970-5971) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0065527B (0x0065527B, lift 5972-6097) join
//      preds: L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
//      goto exits: L_006552A9, L_00655312, L_0065532E, L_0065534A, L_0065537F, L_006553B4, L_006553B6
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0xEC +0xF0 +0x890 +0x894 +0x898 +0xC3C +0xC78
    (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0890; (void)self->m_0894; (void)self->m_0898;
    (void)self->m_0C3C; (void)self->m_0C78;
//      calls (guest VA order):
    sub_0064BBF0(); // 0x0064BBF0
    DispatchListNodes(); // 0x00677210
    sub_0066EB40(); // 0x0066EB40
    sub_0066EC40(); // 0x0066EC40
    sub_0066ED70(); // 0x0066ED70
    sub_00671940(); // 0x00671940
    sub_00405B40(); // 0x00405B40
    sub_008C68A1(); // 0x008C68A1

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 5288 lines, 311 labels; @branches 270, @indirect 9.
// ABI: ret 0xC (3 stack dwords), 2 guest argument dword(s) beside the object.
// Frame: no prologue - this is a mid-body entry point; it runs on the frame of the caller-side path and returns through the shared epilogue.
// Family: one of the 20 entries into the shared car body that ends at 0x00655400 (same code, different entry states).
// First join/state head: L_0065241D (lift line 119).
// Loop heads (labels with a back edge): 15: L_00652666, L_00652668, L_00652A33, L_00652CBB, L_00652CBD, L_00652D61, L_00652D63, L_00652F50, L_00652F52, L_006531F7, L_0065367A, L_006538A4 ...
// Exit: 006553E7.
//
// @lift 00652342
// @this ebx
// @class clMakeCarBaseGiant
// @branches 270
// @indirect 9
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_0065241D (0x0065241D): <- L_0065239B, L_006523DB
//   L_00652465 (0x00652465): <- L_0065241D, L_0065244A
//   L_00652556 (0x00652556): <- L_00652488, L_00652517, L_0065253E
//   L_0065261A (0x0065261A): <- L_006525B1, L_00652601
//   L_00652666 (0x00652666): <- L_00652697  [loop back: L_00652697]
//   L_00652668 (0x00652668): <- L_00652697  [loop back: L_00652697]
//   L_00652826 (0x00652826): <- L_006527DD, L_0065280E
//   L_0065295A (0x0065295A): <- L_00652913, L_0065294B
//   L_006529B1 (0x006529B1): <- L_0065295A, L_0065298F
//   L_006529B3 (0x006529B3): <- L_006528A0, L_006528F4, L_0065299B
//   L_00652A33 (0x00652A33): <- L_006529E0, L_00652AC2  [loop back: L_00652AC2]
//   L_00652BCB (0x00652BCB): <- L_00652A72, L_00652AE4, L_00652B34
//   L_00652C13 (0x00652C13): <- L_00652BCB, L_00652C02
//   L_00652C67 (0x00652C67): <- L_00652C13, L_00652C50
//   L_00652CBB (0x00652CBB): <- L_00652CF2  [loop back: L_00652CF2]
//   L_00652CBD (0x00652CBD): <- L_00652C67, L_00652C93, L_00652CF2  [loop back: L_00652CF2]
//   L_00652D12 (0x00652D12): <- L_00652CBD, L_00652D01
//   L_00652D61 (0x00652D61): <- L_00652D8F  [loop back: L_00652D8F]
//   L_00652D63 (0x00652D63): <- L_00652D8F  [loop back: L_00652D8F]
//   L_00652E7D (0x00652E7D): <- L_00652E3B, L_00652E66
//   L_00652F50 (0x00652F50): <- L_0065302B  [loop back: L_0065302B]
//   L_00652F52 (0x00652F52): <- L_0065302B  [loop back: L_0065302B]
//   L_00652F6A (0x00652F6A): <- L_00652EC0, L_00652F0C
//   L_00653079 (0x00653079): <- L_00652F6A, L_00653041, L_0065305E
//   L_0065315A (0x0065315A): <- L_00653079, L_006530C8, L_00653145
//   L_006531D5 (0x006531D5): <- L_006531AD, L_006531BB
//   L_006531F7 (0x006531F7): <- L_00653229  [loop back: L_00653229]
//   L_006532DA (0x006532DA): <- L_00653262, L_00653288, L_006532C2
//   L_006532E0 (0x006532E0): <- L_006531F7, L_00653262, L_00653288
//   L_00653331 (0x00653331): <- L_006532E0, L_006532F9, L_00653316
//   L_0065342B (0x0065342B): <- L_006533E1, L_0065341C
//   L_006534FA (0x006534FA): <- L_006534C5, L_006534E5
//   L_0065355B (0x0065355B): <- L_00653510, L_00653548
//   L_0065367A (0x0065367A): <- L_0065362B, L_00653765  [loop back: L_00653765]
//   L_006537BB (0x006537BB): <- L_00653733, L_00653781
//   L_006537F3 (0x006537F3): <- L_006537BB, L_006537E6
//   L_00653854 (0x00653854): <- L_006537F3, L_00653847
//   L_006538A4 (0x006538A4): <- L_00653865, L_006538CF  [loop back: L_006538CF]
//   L_00653917 (0x00653917): <- L_006538D7, L_006538FE
//   L_00653985 (0x00653985): <- L_0065395B, L_00653978
//   L_006539A2 (0x006539A2): <- L_006539AC  [loop back: L_006539AC]
//   L_006539CB (0x006539CB): <- L_0065367A, L_006536BC, L_006539C5
//   L_006539E5 (0x006539E5): <- L_006539A2, L_006539AC
//   L_00653BC5 (0x00653BC5): <- L_00653AE4, L_00653BB4
//   L_006543B7 (0x006543B7): <- L_00654293, L_00654397
//   L_00654547 (0x00654547): <- L_006545DC  [loop back: L_006545DC]
//   L_00654549 (0x00654549): <- L_006545DC  [loop back: L_006545DC]
//   L_0065465B (0x0065465B): <- L_00654549, L_006545F2
//   L_006548D5 (0x006548D5): <- L_00654863, L_006548A1, L_006548AB
//   L_00654B4A (0x00654B4A): <- L_0065493B, L_0065497C, L_00654A41
//   L_00654D32 (0x00654D32): <- L_006548D5, L_00654C6B
//   L_00654E6D (0x00654E6D): <- L_00654E37, L_00654E5C
//   L_00654F01 (0x00654F01): <- L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//   L_00655042 (0x00655042): <- L_00654F01, L_00654FA8
//   L_00655272 (0x00655272): <- L_00655235, L_00655250, L_0065525E
//   L_00655274 (0x00655274): <- L_00655235, L_00655250, L_0065525E
//   L_0065527B (0x0065527B): <- L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
// ===== loops (head, back edges, span of the loop region) ===================
//   L_00652666 (0x00652666): head line 405, back from L_00652697, span 405-434
//   L_00652668 (0x00652668): head line 411, back from L_00652697, span 411-434
//   L_00652A33 (0x00652A33): head line 1031, back from L_00652AC2, span 1031-1105
//   L_00652CBB (0x00652CBB): head line 1423, back from L_00652CF2, span 1423-1457
//   L_00652CBD (0x00652CBD): head line 1429, back from L_00652CF2, span 1429-1457
//   L_00652D61 (0x00652D61): head line 1533, back from L_00652D8F, span 1533-1567
//   L_00652D63 (0x00652D63): head line 1538, back from L_00652D8F, span 1538-1567
//   L_00652F50 (0x00652F50): head line 1804, back from L_0065302B, span 1804-1880
//   L_00652F52 (0x00652F52): head line 1810, back from L_0065302B, span 1810-1880
//   L_006531F7 (0x006531F7): head line 2127, back from L_00653229, span 2127-2149
//   L_0065367A (0x0065367A): head line 2712, back from L_00653765, span 2712-2842
//   L_006538A4 (0x006538A4): head line 3084, back from L_006538CF, span 3084-3113
//   L_006539A2 (0x006539A2): head line 3262, back from L_006539AC, span 3262-3269
//   L_00654547 (0x00654547): head line 4119, back from L_006545DC, span 4119-4164
//   L_00654549 (0x00654549): head line 4124, back from L_006545DC, span 4124-4164
uint32_t SharedCarBodyEntry_00652342(clMakeCarBaseGiant *self, ...)
{
    (void)self;
// ---- entry region (0x00652342, lift 1-118)
//      goto exits: L_0065239B, L_006523C0, L_006523DB, L_006523F2, L_0065241D
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA177F0 0xA17AD8
    (void)g_A177F0; (void)g_A17AD8;
//      calls (guest VA order):
    CarScaleRatio(); // 0x00873EC0

// ---- region L_0065241D (0x0065241D, lift 119-169) join
//      preds: L_0065239B, L_006523DB
//      goto exits: L_0065244A, L_0065245F, L_00652465
//      reconstructed below at the structural level.
//      globals: 0x98BCD8
    (void)g_98BCD8;

// ---- region L_00652465 (0x00652465, lift 170-263) join
//      preds: L_0065241D, L_0065244A
//      goto exits: L_00652488, L_00652517, L_0065253E, L_00652554, L_00652556
//      reconstructed below at the structural level.
//      @this ebx fields: +0x46D
    (void)self->m_046D;
//      globals: 0x948D5C 0x992374 0xA17840 0xA17F30
    (void)g_948D5C; (void)g_992374; (void)g_A17840; (void)g_A17F30;

// ---- region L_00652556 (0x00652556, lift 264-361) join
//      preds: L_00652488, L_00652517, L_0065253E
//      goto exits: L_00652573, L_0065257F, L_006525A6, L_006525B1, L_00652601, L_00652618, L_0065261A
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0xEAEE80
    (void)g_EAEE80;
//      calls (guest VA order):
    EntryForValue(); // 0x00431240 x2

// ---- region L_0065261A (0x0065261A, lift 362-404) join
//      preds: L_006525B1, L_00652601
//      goto exits: L_00652637, L_00652697
//      reconstructed below at the structural level.
//      globals: 0xA17988 0xA17C68
    (void)g_A17988; (void)g_A17C68;

// ---- region L_00652666 (0x00652666, lift 405-410) LOOP HEAD (back edge from L_00652697)
//      preds: L_00652697
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652668 (0x00652668, lift 411-641) LOOP HEAD (back edge from L_00652697)
//      preds: L_00652697
//      goto exits: L_00652666, L_00652668, L_006526A6, L_006526A8, L_00652709, L_0065271C, L_0065271E, L_00652724, L_0065275B, L_00652763, L_00652771, L_006527CB, L_006527CD, L_006527DD, L_0065280E, L_00652824, L_00652826
//      reconstructed below at the structural level.
//      @this ebx fields: +0x810
    (void)self->m_0810;
//      globals: 0x94677C 0x98BCD8 0x99265C 0xA17740 0xA18788
    (void)g_94677C; (void)g_98BCD8; (void)g_99265C; (void)g_A17740; (void)g_A18788;

// ---- region L_00652826 (0x00652826, lift 642-856) join
//      preds: L_006527DD, L_0065280E
//      goto exits: L_00652839, L_00652845, L_0065289A, L_0065289C, L_006528A0, L_006528E3, L_006528F4, L_00652907, L_00652913, L_0065294B, L_00652958, L_0065295A, L_0065299B, L_006529A5, L_006529B3
//      reconstructed below at the structural level.
//      @this ebx fields: +0x464
    (void)self->m_0464;
//      globals: 0x98BCBC 0x99265C 0xA176A0 0xA177F0
    (void)g_98BCBC; (void)g_99265C; (void)g_A176A0; (void)g_A177F0;

// ---- region L_0065295A (0x0065295A, lift 857-948) join
//      preds: L_00652913, L_0065294B
//      goto exits: L_0065297E, L_0065298F, L_006529AB, L_006529AF, L_006529B1, L_006529B3
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006529B1 (0x006529B1, first insn 0x00652342, lift 949-954) join
//      preds: L_0065295A, L_0065298F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006529B3 (0x006529B3, lift 955-1030) join
//      preds: L_006528A0, L_006528F4, L_0065299B
//      goto exits: L_006529E0, L_006529FF, L_00652A16, L_00652A33, L_00652AAD, L_00652F0C
//      reconstructed below at the structural level.
//      globals: 0xA177E0
    (void)g_A177E0;

// ---- region L_00652A33 (0x00652A33, lift 1031-1258) join LOOP HEAD (back edge from L_00652AC2)
//      preds: L_006529E0, L_00652AC2
//      goto exits: L_00652A33, L_00652A72, L_00652AC2, L_00652AD1, L_00652AE4, L_00652B21, L_00652B34, L_00652B5F, L_00652B74, L_00652BAD, L_00652BAF, L_00652BCB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x464
    (void)self->m_0464;
//      globals: 0xA177F0 0xA17CE8
    (void)g_A177F0; (void)g_A17CE8;
//      calls (guest VA order):
    sub_008F1C06(); // 0x008F1C06 x3

// ---- region L_00652BCB (0x00652BCB, lift 1259-1312) join
//      preds: L_00652A72, L_00652AE4, L_00652B34
//      goto exits: L_00652C02, L_00652C11, L_00652C13
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652C13 (0x00652C13, lift 1313-1362) join
//      preds: L_00652BCB, L_00652C02
//      goto exits: L_00652C50, L_00652C65, L_00652C67
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA17880 0xA17898
    (void)g_A17880; (void)g_A17898;

// ---- region L_00652C67 (0x00652C67, lift 1363-1422) join
//      preds: L_00652C13, L_00652C50
//      goto exits: L_00652C93, L_00652CA4, L_00652CBD, L_00652CF2
//      reconstructed below at the structural level.
//      globals: 0xA177D8 0xA17868
    (void)g_A177D8; (void)g_A17868;

// ---- region L_00652CBB (0x00652CBB, lift 1423-1428) LOOP HEAD (back edge from L_00652CF2)
//      preds: L_00652CF2
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652CBD (0x00652CBD, lift 1429-1494) join LOOP HEAD (back edge from L_00652CF2)
//      preds: L_00652C67, L_00652C93, L_00652CF2
//      goto exits: L_00652CBB, L_00652CBD, L_00652D01, L_00652D10, L_00652D12
//      reconstructed below at the structural level.
//      globals: 0xA17A50 0xA17F10 0xA18230
    (void)g_A17A50; (void)g_A17F10; (void)g_A18230;

// ---- region L_00652D12 (0x00652D12, lift 1495-1532) join
//      preds: L_00652CBD, L_00652D01
//      goto exits: L_00652D8F
//      reconstructed below at the structural level.
//      globals: 0xA176E0 0xA17E48
    (void)g_A176E0; (void)g_A17E48;
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C

// ---- region L_00652D61 (0x00652D61, lift 1533-1537) LOOP HEAD (back edge from L_00652D8F)
//      preds: L_00652D8F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652D63 (0x00652D63, lift 1538-1713) LOOP HEAD (back edge from L_00652D8F)
//      preds: L_00652D8F
//      goto exits: L_00652D61, L_00652D63, L_00652D9E, L_00652DA0, L_00652E12, L_00652E14, L_00652E37, L_00652E3B, L_00652E66, L_00652E7B, L_00652E7D
//      reconstructed below at the structural level.
//      globals: 0x98BE38 0xA176E0 0xA17A50 0xA17CD8 0xA18230
    (void)g_98BE38; (void)g_A176E0; (void)g_A17A50; (void)g_A17CD8; (void)g_A18230;
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C x2

// ---- region L_00652E7D (0x00652E7D, lift 1714-1803) join
//      preds: L_00652E3B, L_00652E66
//      goto exits: L_00652EC0, L_00652F6A, L_0065302B
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x464
    (void)self->m_00CC; (void)self->m_0464;
//      globals: 0xA176A0 0xA176E0 0xA177D8
    (void)g_A176A0; (void)g_A176E0; (void)g_A177D8;
//      calls (guest VA order):
    sub_0040F960(); // 0x0040F960
    sub_0040F9C0(); // 0x0040F9C0
    CipowThunk(); // 0x008F1C0C

// ---- region L_00652F50 (0x00652F50, lift 1804-1809) LOOP HEAD (back edge from L_0065302B)
//      preds: L_0065302B
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652F52 (0x00652F52, lift 1810-1819) LOOP HEAD (back edge from L_0065302B)
//      preds: L_0065302B
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652F6A (0x00652F6A, lift 1820-1912) join
//      preds: L_00652EC0, L_00652F0C
//      goto exits: L_00652F50, L_00652F52, L_00653041, L_0065305E, L_00653079, L_006533D5
//      reconstructed below at the structural level.
//      globals: 0xEAED9C 0xEB8FA8
    (void)g_EAED9C; (void)g_EB8FA8;
//      calls (guest VA order):
    IsStateGateOpen(); // 0x0064B6E0

// ---- region L_00653079 (0x00653079, lift 1913-2048) join
//      preds: L_00652F6A, L_00653041, L_0065305E
//      goto exits: L_006530C8, L_006530FC, L_0065310F, L_0065312A, L_0065313B, L_00653145, L_00653158, L_0065315A
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C
    (void)self->m_009C;
//      globals: 0xA176D8 0xA177F0
    (void)g_A176D8; (void)g_A177F0;

// ---- region L_0065315A (0x0065315A, lift 2049-2106) join
//      preds: L_00653079, L_006530C8, L_00653145
//      goto exits: L_00653175, L_006531AD, L_006531BB, L_006531C9, L_006531D5, L_006531E1, L_006531E3, L_00653225, L_00653229
//      reconstructed below at the structural level.
//      indirect call site(s): 00653195
//      @this ebx fields: +0xCC
    (void)self->m_00CC;

// ---- region L_006531D5 (0x006531D5, lift 2107-2126) join
//      preds: L_006531AD, L_006531BB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0
    (void)g_A176D0;

// ---- region L_006531F7 (0x006531F7, lift 2127-2207) LOOP HEAD (back edge from L_00653229)
//      preds: L_00653229
//      goto exits: L_006531F7, L_00653262, L_00653288, L_006532B8, L_006532C2, L_006532CB, L_006532DA, L_006532E0
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0 0xA17738 0xA177E0
    (void)g_A176D0; (void)g_A17738; (void)g_A177E0;

// ---- region L_006532DA (0x006532DA, lift 2208-2209) join
//      preds: L_00653262, L_00653288, L_006532C2
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;

// ---- region L_006532E0 (0x006532E0, lift 2210-2234) join
//      preds: L_006531F7, L_00653262, L_00653288
//      goto exits: L_006532F9, L_00653316, L_00653331
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00653331 (0x00653331, lift 2235-2370) join
//      preds: L_006532E0, L_006532F9, L_00653316
//      goto exits: L_00653361, L_0065337C, L_00653389, L_0065338A, L_00653398, L_006533DD, L_006533E1, L_0065341C, L_00653429, L_0065342B, L_00653510
//      reconstructed below at the structural level.
//      @this ebx fields: +0x348 +0x41C +0x810
    (void)self->m_0348; (void)self->m_041C; (void)self->m_0810;
//      globals: 0xA17738
    (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420 x2

// ---- region L_0065342B (0x0065342B, lift 2371-2510) join
//      preds: L_006533E1, L_0065341C
//      goto exits: L_0065345C, L_00653460, L_00653487, L_0065349C, L_006534A0, L_006534BD, L_006534C3, L_006534C5, L_006534E5, L_006534F8, L_006534FA
//      reconstructed below at the structural level.
//      globals: 0xA17740 0xA177D8 0xA177F0 0xA180C0
    (void)g_A17740; (void)g_A177D8; (void)g_A177F0; (void)g_A180C0;

// ---- region L_006534FA (0x006534FA, lift 2511-2569) join
//      preds: L_006534C5, L_006534E5
//      goto exits: L_00653548, L_00653559, L_0065355B, L_00653571
//      reconstructed below at the structural level.
//      globals: 0xA177F0
    (void)g_A177F0;

// ---- region L_0065355B (0x0065355B, lift 2570-2711) join
//      preds: L_00653510, L_00653548
//      goto exits: L_006535AC, L_006535D4, L_0065360D, L_0065362B, L_0065364C, L_0065365B, L_0065367A, L_00653758
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x420
    (void)self->m_00CC; (void)self->m_0420;
//      globals: 0xA176D0 0xA17740 0xA17750 0xA17AD8 0xA17CE8 0xA17E00 0xA18780
    (void)g_A176D0; (void)g_A17740; (void)g_A17750; (void)g_A17AD8; (void)g_A17CE8; (void)g_A17E00; (void)g_A18780;

// ---- region L_0065367A (0x0065367A, lift 2712-2921) join LOOP HEAD (back edge from L_00653765)
//      preds: L_0065362B, L_00653765
//      goto exits: L_0065367A, L_006536BC, L_006536FE, L_00653733, L_00653765, L_00653770, L_00653781, L_0065379E, L_006537AD, L_006537BB, L_006539C5, L_006539C9, L_006539CB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C
    (void)self->m_048C;
//      globals: 0xA18778
    (void)g_A18778;

// ---- region L_006537BB (0x006537BB, lift 2922-2959) join
//      preds: L_00653733, L_00653781
//      goto exits: L_006537E6, L_006537F3
//      reconstructed below at the structural level.
//      globals: 0xA177E0 0xA17F10
    (void)g_A177E0; (void)g_A17F10;

// ---- region L_006537F3 (0x006537F3, lift 2960-3013) join
//      preds: L_006537BB, L_006537E6
//      goto exits: L_00653847, L_00653854, L_006538D5
//      reconstructed below at the structural level.
//      globals: 0xA17AD8
    (void)g_A17AD8;

// ---- region L_00653854 (0x00653854, first insn 0x00653856, lift 3014-3083) join
//      preds: L_006537F3, L_00653847
//      goto exits: L_00653865, L_0065387E, L_0065388D, L_006538A4, L_006538BC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006538A4 (0x006538A4, first insn 0x006538A6, lift 3084-3172) join LOOP HEAD (back edge from L_006538CF)
//      preds: L_00653865, L_006538CF
//      goto exits: L_006538A4, L_006538CF, L_006538D7, L_006538FE, L_00653915, L_00653917
//      reconstructed below at the structural level.
//      globals: 0xA17CD8 0xA18708
    (void)g_A17CD8; (void)g_A18708;

// ---- region L_00653917 (0x00653917, lift 3173-3239) join
//      preds: L_006538D7, L_006538FE
//      goto exits: L_00653953, L_0065395B, L_00653978, L_00653985
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0xA177E0
    (void)g_A177E0;
//      calls (guest VA order):
    IndexToEntry(); // 0x006495A0 x3

// ---- region L_00653985 (0x00653985, lift 3240-3261) join
//      preds: L_0065395B, L_00653978
//      goto exits: L_006539AC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539A2 (0x006539A2, lift 3262-3301) LOOP HEAD (back edge from L_006539AC)
//      preds: L_006539AC
//      goto exits: L_006539A2, L_006539CB, L_006539E5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539CB (0x006539CB, lift 3302-3316) join
//      preds: L_0065367A, L_006536BC, L_006539C5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539E5 (0x006539E5, lift 3317-3530) join
//      preds: L_006539A2, L_006539AC
//      goto exits: L_00653A89, L_00653A8B, L_00653AE2, L_00653AE4, L_00653BB4, L_00653BC3, L_00653BC5
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x992374 0xA176E0 0xA17740 0xA17748 0xA177D8 0xA178D0 0xA17E10 0xA17EA8 0xA18790
    (void)g_94677C; (void)g_992374; (void)g_A176E0; (void)g_A17740; (void)g_A17748; (void)g_A177D8; (void)g_A178D0; (void)g_A17E10; (void)g_A17EA8; (void)g_A18790;
//      calls (guest VA order):
    sub_00655480(); // 0x00655480
    sub_00833030(); // 0x00833030 x2
    CipowThunk(); // 0x008F1C0C x3

// ---- region L_00653BC5 (0x00653BC5, lift 3531-3992) join
//      preds: L_00653AE4, L_00653BB4
//      goto exits: L_00653DED, L_00653EF1, L_00653EF3, L_00653F28, L_00653F2A, L_00653FA8, L_0065400E, L_00654010, L_00654045, L_00654047, L_006540C0, L_0065423C, L_00654243, L_00654258, L_00654285, L_00654293, L_00654395, L_00654397, L_006543B3, L_006543B7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xF8 +0x558 +0x810 +0x844 +0x89C +0xBE8 +0xC3C
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00F8; (void)self->m_0558; (void)self->m_0810; (void)self->m_0844;
    (void)self->m_089C; (void)self->m_0BE8; (void)self->m_0C3C;
//      globals: 0x625D90 0x98BCBC 0xA176A0 0xA17CD8 0xA17CE8 0xA18708 0xA90960
    (void)g_625D90; (void)g_98BCBC; (void)g_A176A0; (void)g_A17CD8; (void)g_A17CE8; (void)g_A18708; (void)g_A90960;
//      calls (guest VA order):
    sub_00837FE0(); // 0x00837FE0
    sub_005E3EB0(); // 0x005E3EB0 x4
    sub_00838050(); // 0x00838050
    sub_008380C0(); // 0x008380C0 x2
    sub_0040F9C0(); // 0x0040F9C0 x2
    sub_0040F960(); // 0x0040F960 x2
    DestroySequenceVector(); // 0x008C69E3
    sub_0061EE60(); // 0x0061EE60
    sub_00837CA0(); // 0x00837CA0
    sub_004188E0(); // 0x004188E0 x12
    sub_006499A0(); // 0x006499A0
    sub_0065FC90(); // 0x0065FC90

// ---- region L_006543B7 (0x006543B7, lift 3993-4118) join
//      preds: L_00654293, L_00654397
//      goto exits: L_006544E4, L_0065451E, L_006545DC, L_006545F2
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBEC
    (void)self->m_0BEC;
//      globals: 0xA177F0 0xA17840 0xA17A98
    (void)g_A177F0; (void)g_A17840; (void)g_A17A98;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0
    sub_008F1BFA(); // 0x008F1BFA x2

// ---- region L_00654547 (0x00654547, lift 4119-4123) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00654549 (0x00654549, lift 4124-4207) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      goto exits: L_00654547, L_00654549, L_0065465B
//      reconstructed below at the structural level.
//      @this ebx fields: +0x628 +0x62C +0x630 +0x634 +0x638 +0x63C
    (void)self->m_0628; (void)self->m_062C; (void)self->m_0630; (void)self->m_0634; (void)self->m_0638; (void)self->m_063C;
//      globals: 0xA176A0 0xA179A8
    (void)g_A176A0; (void)g_A179A8;
//      calls (guest VA order):
    Vec3Subtract(); // 0x00410140
    sub_0040F960(); // 0x0040F960

// ---- region L_0065465B (0x0065465B, lift 4208-4385) join
//      preds: L_00654549, L_006545F2
//      goto exits: L_00654738, L_00654763, L_0065477C, L_0065478D, L_006547A2, L_006547C0, L_006547CF, L_006547EE, L_00654861, L_00654863, L_0065488A, L_006548A1, L_006548AB, L_006548D5, L_006550C5
//      reconstructed below at the structural level.
//      indirect call site(s): 006547DD, 006547EC, 006547F5
//      @this ebx fields: +0x9C +0xEC +0xF0 +0x348 +0x844 +0xBF4
    (void)self->m_009C; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0348; (void)self->m_0844; (void)self->m_0BF4;
//      globals: 0xA17738 0xA17A68 0xA17DA4
    (void)g_A17738; (void)g_A17A68; (void)g_A17DA4;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0 x4
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_0076A420(); // 0x0076A420
    sub_0065E110(); // 0x0065E110

// ---- region L_006548D5 (0x006548D5, lift 4386-4540) join
//      preds: L_00654863, L_006548A1, L_006548AB
//      goto exits: L_0065493B, L_0065497C, L_00654A41, L_00654A9A, L_00654B4A, L_00654D32, L_00654EB8
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C +0xCC +0xFC +0x38C +0x48C +0x810
    (void)self->m_009C; (void)self->m_00CC; (void)self->m_00FC; (void)self->m_038C; (void)self->m_048C; (void)self->m_0810;
//      globals: 0x98CF10 0x99A784 0x9BE4A0 0xA17738
    (void)g_98CF10; (void)g_99A784; (void)g_9BE4A0; (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420
    sub_0076A1C0(); // 0x0076A1C0
    sub_00672660(); // 0x00672660
    sub_00833030(); // 0x00833030
    sub_00668C90(); // 0x00668C90
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    sub_008386E0(); // 0x008386E0 x2
    sub_00690940(); // 0x00690940 x2
    sub_0041D9C0(); // 0x0041D9C0
    sub_00837BC0(); // 0x00837BC0
    sub_008379F0(); // 0x008379F0
    sub_004122B0(); // 0x004122B0
    sub_00617C60(); // 0x00617C60

// ---- region L_00654B4A (0x00654B4A, lift 4541-4701) join
//      preds: L_0065493B, L_0065497C, L_00654A41
//      goto exits: L_00654BC7, L_00654BFD, L_00654C2B, L_00654C2D, L_00654C6B, L_00654D32
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x348 +0x810 +0xBE8
    (void)self->m_00CC; (void)self->m_0348; (void)self->m_0810; (void)self->m_0BE8;
//      globals: 0x992374 0x9BE4A0 0xA177E0 0xA18748 0xEAEEA8
    (void)g_992374; (void)g_9BE4A0; (void)g_A177E0; (void)g_A18748; (void)g_EAEEA8;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90
    sub_00412300(); // 0x00412300
    sub_008388D0(); // 0x008388D0
    ApplyIndexedValue(); // 0x0076B750
    sub_0065F250(); // 0x0065F250
    sub_00433D40(); // 0x00433D40
    sub_00433D20(); // 0x00433D20
    sub_0040F960(); // 0x0040F960

// ---- region L_00654D32 (0x00654D32, lift 4702-4821) join
//      preds: L_006548D5, L_00654C6B
//      goto exits: L_00654DED, L_00654E37, L_00654E5C, L_00654E6D, L_00654EA7
//      reconstructed below at the structural level.
//      indirect call site(s): 00654D3E
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x946774 0xA177E0
    (void)g_946774; (void)g_A177E0;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90 x6

// ---- region L_00654E6D (0x00654E6D, lift 4822-4882) join
//      preds: L_00654E37, L_00654E5C
//      goto exits: L_00654EF1, L_00654EFB, L_00654F01
//      reconstructed below at the structural level.
//      indirect call site(s): 00654EBF
//      globals: 0xA176A0 0xA17740 0xA17AE8
    (void)g_A176A0; (void)g_A17740; (void)g_A17AE8;

// ---- region L_00654F01 (0x00654F01, lift 4883-4964) join
//      preds: L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//      goto exits: L_00654F8F, L_00654FA8, L_00655029, L_00655042
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xFC +0x100
    (void)self->m_00CC; (void)self->m_00FC; (void)self->m_0100;
//      calls (guest VA order):
    sub_00658EB0(); // 0x00658EB0 x2
    sub_004188E0(); // 0x004188E0 x2
    sub_004C1920(); // 0x004C1920 x2
    sub_004C1B30(); // 0x004C1B30 x2
    sub_0041D9C0(); // 0x0041D9C0 x2

// ---- region L_00655042 (0x00655042, lift 4965-5158) join
//      preds: L_00654F01, L_00654FA8
//      goto exits: L_00655068, L_0065506B, L_0065508F, L_006550B0, L_006550B2, L_00655100, L_0065510A, L_0065513C, L_00655183, L_00655185, L_0065519A, L_006551B5, L_006551B7, L_006551CC, L_006551F6, L_00655206, L_00655221, L_00655223, L_00655235, L_00655250 ...
//      reconstructed below at the structural level.
//      indirect call site(s): 006550E4, 006550FE, 0065512E
//      @this ebx fields: +0xD0 +0x34C +0x810 +0x848 +0x85C +0x9E4 +0xC1C
    (void)self->m_00D0; (void)self->m_034C; (void)self->m_0810; (void)self->m_0848; (void)self->m_085C; (void)self->m_09E4;
    (void)self->m_0C1C;
//      globals: 0xA176A0
    (void)g_A176A0;
//      calls (guest VA order):
    sub_00642B30(); // 0x00642B30
    sub_00642870(); // 0x00642870

// ---- region L_00655272 (0x00655272, lift 5159-5160) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00655274 (0x00655274, lift 5161-5162) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0065527B (0x0065527B, lift 5163-5288) join
//      preds: L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
//      goto exits: L_006552A9, L_00655312, L_0065532E, L_0065534A, L_0065537F, L_006553B4, L_006553B6
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0xEC +0xF0 +0x890 +0x894 +0x898 +0xC3C +0xC78
    (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0890; (void)self->m_0894; (void)self->m_0898;
    (void)self->m_0C3C; (void)self->m_0C78;
//      calls (guest VA order):
    sub_0064BBF0(); // 0x0064BBF0
    DispatchListNodes(); // 0x00677210
    sub_0066EB40(); // 0x0066EB40
    sub_0066EC40(); // 0x0066EC40
    sub_0066ED70(); // 0x0066ED70
    sub_00671940(); // 0x00671940
    sub_00405B40(); // 0x00405B40
    sub_008C68A1(); // 0x008C68A1

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 4874 lines, 289 labels; @branches 253, @indirect 9.
// ABI: ret 0xC (3 stack dwords), 2 guest argument dword(s) beside the object.
// Frame: no prologue - this is a mid-body entry point; it runs on the frame of the caller-side path and returns through the shared epilogue.
// Family: one of the 20 entries into the shared car body that ends at 0x00655400 (same code, different entry states).
// First join/state head: L_00652826 (lift line 228).
// Loop heads (labels with a back edge): 13: L_00652A33, L_00652CBB, L_00652CBD, L_00652D61, L_00652D63, L_00652F50, L_00652F52, L_006531F7, L_0065367A, L_006538A4, L_006539A2, L_00654547 ...
// Exit: 006553E7.
//
// @lift 00652666
// @this ebx
// @class clMakeCarBaseGiant
// @branches 253
// @indirect 9
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_00652826 (0x00652826): <- L_006527DD, L_0065280E
//   L_0065295A (0x0065295A): <- L_00652913, L_0065294B
//   L_006529B1 (0x006529B1): <- L_0065295A, L_0065298F
//   L_006529B3 (0x006529B3): <- L_006528A0, L_006528F4, L_0065299B
//   L_00652A33 (0x00652A33): <- L_006529E0, L_00652AC2  [loop back: L_00652AC2]
//   L_00652BCB (0x00652BCB): <- L_00652A72, L_00652AE4, L_00652B34
//   L_00652C13 (0x00652C13): <- L_00652BCB, L_00652C02
//   L_00652C67 (0x00652C67): <- L_00652C13, L_00652C50
//   L_00652CBB (0x00652CBB): <- L_00652CF2  [loop back: L_00652CF2]
//   L_00652CBD (0x00652CBD): <- L_00652C67, L_00652C93, L_00652CF2  [loop back: L_00652CF2]
//   L_00652D12 (0x00652D12): <- L_00652CBD, L_00652D01
//   L_00652D61 (0x00652D61): <- L_00652D8F  [loop back: L_00652D8F]
//   L_00652D63 (0x00652D63): <- L_00652D8F  [loop back: L_00652D8F]
//   L_00652E7D (0x00652E7D): <- L_00652E3B, L_00652E66
//   L_00652F50 (0x00652F50): <- L_0065302B  [loop back: L_0065302B]
//   L_00652F52 (0x00652F52): <- L_0065302B  [loop back: L_0065302B]
//   L_00652F6A (0x00652F6A): <- L_00652EC0, L_00652F0C
//   L_00653079 (0x00653079): <- L_00652F6A, L_00653041, L_0065305E
//   L_0065315A (0x0065315A): <- L_00653079, L_006530C8, L_00653145
//   L_006531D5 (0x006531D5): <- L_006531AD, L_006531BB
//   L_006531F7 (0x006531F7): <- L_00653229  [loop back: L_00653229]
//   L_006532DA (0x006532DA): <- L_00653262, L_00653288, L_006532C2
//   L_006532E0 (0x006532E0): <- L_006531F7, L_00653262, L_00653288
//   L_00653331 (0x00653331): <- L_006532E0, L_006532F9, L_00653316
//   L_0065342B (0x0065342B): <- L_006533E1, L_0065341C
//   L_006534FA (0x006534FA): <- L_006534C5, L_006534E5
//   L_0065355B (0x0065355B): <- L_00653510, L_00653548
//   L_0065367A (0x0065367A): <- L_0065362B, L_00653765  [loop back: L_00653765]
//   L_006537BB (0x006537BB): <- L_00653733, L_00653781
//   L_006537F3 (0x006537F3): <- L_006537BB, L_006537E6
//   L_00653854 (0x00653854): <- L_006537F3, L_00653847
//   L_006538A4 (0x006538A4): <- L_00653865, L_006538CF  [loop back: L_006538CF]
//   L_00653917 (0x00653917): <- L_006538D7, L_006538FE
//   L_00653985 (0x00653985): <- L_0065395B, L_00653978
//   L_006539A2 (0x006539A2): <- L_006539AC  [loop back: L_006539AC]
//   L_006539CB (0x006539CB): <- L_0065367A, L_006536BC, L_006539C5
//   L_006539E5 (0x006539E5): <- L_006539A2, L_006539AC
//   L_00653BC5 (0x00653BC5): <- L_00653AE4, L_00653BB4
//   L_006543B7 (0x006543B7): <- L_00654293, L_00654397
//   L_00654547 (0x00654547): <- L_006545DC  [loop back: L_006545DC]
//   L_00654549 (0x00654549): <- L_006545DC  [loop back: L_006545DC]
//   L_0065465B (0x0065465B): <- L_00654549, L_006545F2
//   L_006548D5 (0x006548D5): <- L_00654863, L_006548A1, L_006548AB
//   L_00654B4A (0x00654B4A): <- L_0065493B, L_0065497C, L_00654A41
//   L_00654D32 (0x00654D32): <- L_006548D5, L_00654C6B
//   L_00654E6D (0x00654E6D): <- L_00654E37, L_00654E5C
//   L_00654F01 (0x00654F01): <- L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//   L_00655042 (0x00655042): <- L_00654F01, L_00654FA8
//   L_00655272 (0x00655272): <- L_00655235, L_00655250, L_0065525E
//   L_00655274 (0x00655274): <- L_00655235, L_00655250, L_0065525E
//   L_0065527B (0x0065527B): <- L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
// ===== loops (head, back edges, span of the loop region) ===================
//   L_00652A33 (0x00652A33): head line 617, back from L_00652AC2, span 617-691
//   L_00652CBB (0x00652CBB): head line 1009, back from L_00652CF2, span 1009-1043
//   L_00652CBD (0x00652CBD): head line 1015, back from L_00652CF2, span 1015-1043
//   L_00652D61 (0x00652D61): head line 1119, back from L_00652D8F, span 1119-1153
//   L_00652D63 (0x00652D63): head line 1124, back from L_00652D8F, span 1124-1153
//   L_00652F50 (0x00652F50): head line 1390, back from L_0065302B, span 1390-1466
//   L_00652F52 (0x00652F52): head line 1396, back from L_0065302B, span 1396-1466
//   L_006531F7 (0x006531F7): head line 1713, back from L_00653229, span 1713-1735
//   L_0065367A (0x0065367A): head line 2298, back from L_00653765, span 2298-2428
//   L_006538A4 (0x006538A4): head line 2670, back from L_006538CF, span 2670-2699
//   L_006539A2 (0x006539A2): head line 2848, back from L_006539AC, span 2848-2855
//   L_00654547 (0x00654547): head line 3705, back from L_006545DC, span 3705-3750
//   L_00654549 (0x00654549): head line 3710, back from L_006545DC, span 3710-3750
uint32_t SharedCarBodyEntry_00652666(clMakeCarBaseGiant *self, ...)
{
    (void)self;
// ---- entry region (0x00652666, lift 1-227)
//      goto exits: L_006526A6, L_006526A8, L_00652709, L_0065271C, L_0065271E, L_00652724, L_0065275B, L_00652763, L_00652771, L_006527CB, L_006527CD, L_006527DD, L_0065280E, L_00652824, L_00652826
//      reconstructed below at the structural level.
//      @this ebx fields: +0x810
    (void)self->m_0810;
//      globals: 0x94677C 0x98BCD8 0x99265C 0xA17740 0xA18788
    (void)g_94677C; (void)g_98BCD8; (void)g_99265C; (void)g_A17740; (void)g_A18788;

// ---- region L_00652826 (0x00652826, lift 228-442) join
//      preds: L_006527DD, L_0065280E
//      goto exits: L_00652839, L_00652845, L_0065289A, L_0065289C, L_006528A0, L_006528E3, L_006528F4, L_00652907, L_00652913, L_0065294B, L_00652958, L_0065295A, L_0065299B, L_006529A5, L_006529B3
//      reconstructed below at the structural level.
//      @this ebx fields: +0x464
    (void)self->m_0464;
//      globals: 0x98BCBC 0x99265C 0xA176A0 0xA177F0
    (void)g_98BCBC; (void)g_99265C; (void)g_A176A0; (void)g_A177F0;

// ---- region L_0065295A (0x0065295A, lift 443-534) join
//      preds: L_00652913, L_0065294B
//      goto exits: L_0065297E, L_0065298F, L_006529AB, L_006529AF, L_006529B1, L_006529B3
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006529B1 (0x006529B1, first insn 0x00652666, lift 535-540) join
//      preds: L_0065295A, L_0065298F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006529B3 (0x006529B3, lift 541-616) join
//      preds: L_006528A0, L_006528F4, L_0065299B
//      goto exits: L_006529E0, L_006529FF, L_00652A16, L_00652A33, L_00652AAD, L_00652F0C
//      reconstructed below at the structural level.
//      globals: 0xA177E0
    (void)g_A177E0;

// ---- region L_00652A33 (0x00652A33, lift 617-844) join LOOP HEAD (back edge from L_00652AC2)
//      preds: L_006529E0, L_00652AC2
//      goto exits: L_00652A33, L_00652A72, L_00652AC2, L_00652AD1, L_00652AE4, L_00652B21, L_00652B34, L_00652B5F, L_00652B74, L_00652BAD, L_00652BAF, L_00652BCB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x464
    (void)self->m_0464;
//      globals: 0xA177F0 0xA17CE8
    (void)g_A177F0; (void)g_A17CE8;
//      calls (guest VA order):
    sub_008F1C06(); // 0x008F1C06 x3

// ---- region L_00652BCB (0x00652BCB, lift 845-898) join
//      preds: L_00652A72, L_00652AE4, L_00652B34
//      goto exits: L_00652C02, L_00652C11, L_00652C13
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652C13 (0x00652C13, lift 899-948) join
//      preds: L_00652BCB, L_00652C02
//      goto exits: L_00652C50, L_00652C65, L_00652C67
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA17880 0xA17898
    (void)g_A17880; (void)g_A17898;

// ---- region L_00652C67 (0x00652C67, lift 949-1008) join
//      preds: L_00652C13, L_00652C50
//      goto exits: L_00652C93, L_00652CA4, L_00652CBD, L_00652CF2
//      reconstructed below at the structural level.
//      globals: 0xA177D8 0xA17868
    (void)g_A177D8; (void)g_A17868;

// ---- region L_00652CBB (0x00652CBB, lift 1009-1014) LOOP HEAD (back edge from L_00652CF2)
//      preds: L_00652CF2
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652CBD (0x00652CBD, lift 1015-1080) join LOOP HEAD (back edge from L_00652CF2)
//      preds: L_00652C67, L_00652C93, L_00652CF2
//      goto exits: L_00652CBB, L_00652CBD, L_00652D01, L_00652D10, L_00652D12
//      reconstructed below at the structural level.
//      globals: 0xA17A50 0xA17F10 0xA18230
    (void)g_A17A50; (void)g_A17F10; (void)g_A18230;

// ---- region L_00652D12 (0x00652D12, lift 1081-1118) join
//      preds: L_00652CBD, L_00652D01
//      goto exits: L_00652D8F
//      reconstructed below at the structural level.
//      globals: 0xA176E0 0xA17E48
    (void)g_A176E0; (void)g_A17E48;
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C

// ---- region L_00652D61 (0x00652D61, lift 1119-1123) LOOP HEAD (back edge from L_00652D8F)
//      preds: L_00652D8F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652D63 (0x00652D63, lift 1124-1299) LOOP HEAD (back edge from L_00652D8F)
//      preds: L_00652D8F
//      goto exits: L_00652D61, L_00652D63, L_00652D9E, L_00652DA0, L_00652E12, L_00652E14, L_00652E37, L_00652E3B, L_00652E66, L_00652E7B, L_00652E7D
//      reconstructed below at the structural level.
//      globals: 0x98BE38 0xA176E0 0xA17A50 0xA17CD8 0xA18230
    (void)g_98BE38; (void)g_A176E0; (void)g_A17A50; (void)g_A17CD8; (void)g_A18230;
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C x2

// ---- region L_00652E7D (0x00652E7D, lift 1300-1389) join
//      preds: L_00652E3B, L_00652E66
//      goto exits: L_00652EC0, L_00652F6A, L_0065302B
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x464
    (void)self->m_00CC; (void)self->m_0464;
//      globals: 0xA176A0 0xA176E0 0xA177D8
    (void)g_A176A0; (void)g_A176E0; (void)g_A177D8;
//      calls (guest VA order):
    sub_0040F960(); // 0x0040F960
    sub_0040F9C0(); // 0x0040F9C0
    CipowThunk(); // 0x008F1C0C

// ---- region L_00652F50 (0x00652F50, lift 1390-1395) LOOP HEAD (back edge from L_0065302B)
//      preds: L_0065302B
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652F52 (0x00652F52, lift 1396-1405) LOOP HEAD (back edge from L_0065302B)
//      preds: L_0065302B
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652F6A (0x00652F6A, lift 1406-1498) join
//      preds: L_00652EC0, L_00652F0C
//      goto exits: L_00652F50, L_00652F52, L_00653041, L_0065305E, L_00653079, L_006533D5
//      reconstructed below at the structural level.
//      globals: 0xEAED9C 0xEB8FA8
    (void)g_EAED9C; (void)g_EB8FA8;
//      calls (guest VA order):
    IsStateGateOpen(); // 0x0064B6E0

// ---- region L_00653079 (0x00653079, lift 1499-1634) join
//      preds: L_00652F6A, L_00653041, L_0065305E
//      goto exits: L_006530C8, L_006530FC, L_0065310F, L_0065312A, L_0065313B, L_00653145, L_00653158, L_0065315A
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C
    (void)self->m_009C;
//      globals: 0xA176D8 0xA177F0
    (void)g_A176D8; (void)g_A177F0;

// ---- region L_0065315A (0x0065315A, lift 1635-1692) join
//      preds: L_00653079, L_006530C8, L_00653145
//      goto exits: L_00653175, L_006531AD, L_006531BB, L_006531C9, L_006531D5, L_006531E1, L_006531E3, L_00653225, L_00653229
//      reconstructed below at the structural level.
//      indirect call site(s): 00653195
//      @this ebx fields: +0xCC
    (void)self->m_00CC;

// ---- region L_006531D5 (0x006531D5, lift 1693-1712) join
//      preds: L_006531AD, L_006531BB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0
    (void)g_A176D0;

// ---- region L_006531F7 (0x006531F7, lift 1713-1793) LOOP HEAD (back edge from L_00653229)
//      preds: L_00653229
//      goto exits: L_006531F7, L_00653262, L_00653288, L_006532B8, L_006532C2, L_006532CB, L_006532DA, L_006532E0
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0 0xA17738 0xA177E0
    (void)g_A176D0; (void)g_A17738; (void)g_A177E0;

// ---- region L_006532DA (0x006532DA, lift 1794-1795) join
//      preds: L_00653262, L_00653288, L_006532C2
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;

// ---- region L_006532E0 (0x006532E0, lift 1796-1820) join
//      preds: L_006531F7, L_00653262, L_00653288
//      goto exits: L_006532F9, L_00653316, L_00653331
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00653331 (0x00653331, lift 1821-1956) join
//      preds: L_006532E0, L_006532F9, L_00653316
//      goto exits: L_00653361, L_0065337C, L_00653389, L_0065338A, L_00653398, L_006533DD, L_006533E1, L_0065341C, L_00653429, L_0065342B, L_00653510
//      reconstructed below at the structural level.
//      @this ebx fields: +0x348 +0x41C +0x810
    (void)self->m_0348; (void)self->m_041C; (void)self->m_0810;
//      globals: 0xA17738
    (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420 x2

// ---- region L_0065342B (0x0065342B, lift 1957-2096) join
//      preds: L_006533E1, L_0065341C
//      goto exits: L_0065345C, L_00653460, L_00653487, L_0065349C, L_006534A0, L_006534BD, L_006534C3, L_006534C5, L_006534E5, L_006534F8, L_006534FA
//      reconstructed below at the structural level.
//      globals: 0xA17740 0xA177D8 0xA177F0 0xA180C0
    (void)g_A17740; (void)g_A177D8; (void)g_A177F0; (void)g_A180C0;

// ---- region L_006534FA (0x006534FA, lift 2097-2155) join
//      preds: L_006534C5, L_006534E5
//      goto exits: L_00653548, L_00653559, L_0065355B, L_00653571
//      reconstructed below at the structural level.
//      globals: 0xA177F0
    (void)g_A177F0;

// ---- region L_0065355B (0x0065355B, lift 2156-2297) join
//      preds: L_00653510, L_00653548
//      goto exits: L_006535AC, L_006535D4, L_0065360D, L_0065362B, L_0065364C, L_0065365B, L_0065367A, L_00653758
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x420
    (void)self->m_00CC; (void)self->m_0420;
//      globals: 0xA176D0 0xA17740 0xA17750 0xA17AD8 0xA17CE8 0xA17E00 0xA18780
    (void)g_A176D0; (void)g_A17740; (void)g_A17750; (void)g_A17AD8; (void)g_A17CE8; (void)g_A17E00; (void)g_A18780;

// ---- region L_0065367A (0x0065367A, lift 2298-2507) join LOOP HEAD (back edge from L_00653765)
//      preds: L_0065362B, L_00653765
//      goto exits: L_0065367A, L_006536BC, L_006536FE, L_00653733, L_00653765, L_00653770, L_00653781, L_0065379E, L_006537AD, L_006537BB, L_006539C5, L_006539C9, L_006539CB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C
    (void)self->m_048C;
//      globals: 0xA18778
    (void)g_A18778;

// ---- region L_006537BB (0x006537BB, lift 2508-2545) join
//      preds: L_00653733, L_00653781
//      goto exits: L_006537E6, L_006537F3
//      reconstructed below at the structural level.
//      globals: 0xA177E0 0xA17F10
    (void)g_A177E0; (void)g_A17F10;

// ---- region L_006537F3 (0x006537F3, lift 2546-2599) join
//      preds: L_006537BB, L_006537E6
//      goto exits: L_00653847, L_00653854, L_006538D5
//      reconstructed below at the structural level.
//      globals: 0xA17AD8
    (void)g_A17AD8;

// ---- region L_00653854 (0x00653854, first insn 0x00653856, lift 2600-2669) join
//      preds: L_006537F3, L_00653847
//      goto exits: L_00653865, L_0065387E, L_0065388D, L_006538A4, L_006538BC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006538A4 (0x006538A4, first insn 0x006538A6, lift 2670-2758) join LOOP HEAD (back edge from L_006538CF)
//      preds: L_00653865, L_006538CF
//      goto exits: L_006538A4, L_006538CF, L_006538D7, L_006538FE, L_00653915, L_00653917
//      reconstructed below at the structural level.
//      globals: 0xA17CD8 0xA18708
    (void)g_A17CD8; (void)g_A18708;

// ---- region L_00653917 (0x00653917, lift 2759-2825) join
//      preds: L_006538D7, L_006538FE
//      goto exits: L_00653953, L_0065395B, L_00653978, L_00653985
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0xA177E0
    (void)g_A177E0;
//      calls (guest VA order):
    IndexToEntry(); // 0x006495A0 x3

// ---- region L_00653985 (0x00653985, lift 2826-2847) join
//      preds: L_0065395B, L_00653978
//      goto exits: L_006539AC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539A2 (0x006539A2, lift 2848-2887) LOOP HEAD (back edge from L_006539AC)
//      preds: L_006539AC
//      goto exits: L_006539A2, L_006539CB, L_006539E5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539CB (0x006539CB, lift 2888-2902) join
//      preds: L_0065367A, L_006536BC, L_006539C5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539E5 (0x006539E5, lift 2903-3116) join
//      preds: L_006539A2, L_006539AC
//      goto exits: L_00653A89, L_00653A8B, L_00653AE2, L_00653AE4, L_00653BB4, L_00653BC3, L_00653BC5
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x992374 0xA176E0 0xA17740 0xA17748 0xA177D8 0xA178D0 0xA17E10 0xA17EA8 0xA18790
    (void)g_94677C; (void)g_992374; (void)g_A176E0; (void)g_A17740; (void)g_A17748; (void)g_A177D8; (void)g_A178D0; (void)g_A17E10; (void)g_A17EA8; (void)g_A18790;
//      calls (guest VA order):
    sub_00655480(); // 0x00655480
    sub_00833030(); // 0x00833030 x2
    CipowThunk(); // 0x008F1C0C x3

// ---- region L_00653BC5 (0x00653BC5, lift 3117-3578) join
//      preds: L_00653AE4, L_00653BB4
//      goto exits: L_00653DED, L_00653EF1, L_00653EF3, L_00653F28, L_00653F2A, L_00653FA8, L_0065400E, L_00654010, L_00654045, L_00654047, L_006540C0, L_0065423C, L_00654243, L_00654258, L_00654285, L_00654293, L_00654395, L_00654397, L_006543B3, L_006543B7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xF8 +0x558 +0x810 +0x844 +0x89C +0xBE8 +0xC3C
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00F8; (void)self->m_0558; (void)self->m_0810; (void)self->m_0844;
    (void)self->m_089C; (void)self->m_0BE8; (void)self->m_0C3C;
//      globals: 0x625D90 0x98BCBC 0xA176A0 0xA17CD8 0xA17CE8 0xA18708 0xA90960
    (void)g_625D90; (void)g_98BCBC; (void)g_A176A0; (void)g_A17CD8; (void)g_A17CE8; (void)g_A18708; (void)g_A90960;
//      calls (guest VA order):
    sub_00837FE0(); // 0x00837FE0
    sub_005E3EB0(); // 0x005E3EB0 x4
    sub_00838050(); // 0x00838050
    sub_008380C0(); // 0x008380C0 x2
    sub_0040F9C0(); // 0x0040F9C0 x2
    sub_0040F960(); // 0x0040F960 x2
    DestroySequenceVector(); // 0x008C69E3
    sub_0061EE60(); // 0x0061EE60
    sub_00837CA0(); // 0x00837CA0
    sub_004188E0(); // 0x004188E0 x12
    sub_006499A0(); // 0x006499A0
    sub_0065FC90(); // 0x0065FC90

// ---- region L_006543B7 (0x006543B7, lift 3579-3704) join
//      preds: L_00654293, L_00654397
//      goto exits: L_006544E4, L_0065451E, L_006545DC, L_006545F2
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBEC
    (void)self->m_0BEC;
//      globals: 0xA177F0 0xA17840 0xA17A98
    (void)g_A177F0; (void)g_A17840; (void)g_A17A98;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0
    sub_008F1BFA(); // 0x008F1BFA x2

// ---- region L_00654547 (0x00654547, lift 3705-3709) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00654549 (0x00654549, lift 3710-3793) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      goto exits: L_00654547, L_00654549, L_0065465B
//      reconstructed below at the structural level.
//      @this ebx fields: +0x628 +0x62C +0x630 +0x634 +0x638 +0x63C
    (void)self->m_0628; (void)self->m_062C; (void)self->m_0630; (void)self->m_0634; (void)self->m_0638; (void)self->m_063C;
//      globals: 0xA176A0 0xA179A8
    (void)g_A176A0; (void)g_A179A8;
//      calls (guest VA order):
    Vec3Subtract(); // 0x00410140
    sub_0040F960(); // 0x0040F960

// ---- region L_0065465B (0x0065465B, lift 3794-3971) join
//      preds: L_00654549, L_006545F2
//      goto exits: L_00654738, L_00654763, L_0065477C, L_0065478D, L_006547A2, L_006547C0, L_006547CF, L_006547EE, L_00654861, L_00654863, L_0065488A, L_006548A1, L_006548AB, L_006548D5, L_006550C5
//      reconstructed below at the structural level.
//      indirect call site(s): 006547DD, 006547EC, 006547F5
//      @this ebx fields: +0x9C +0xEC +0xF0 +0x348 +0x844 +0xBF4
    (void)self->m_009C; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0348; (void)self->m_0844; (void)self->m_0BF4;
//      globals: 0xA17738 0xA17A68 0xA17DA4
    (void)g_A17738; (void)g_A17A68; (void)g_A17DA4;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0 x4
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_0076A420(); // 0x0076A420
    sub_0065E110(); // 0x0065E110

// ---- region L_006548D5 (0x006548D5, lift 3972-4126) join
//      preds: L_00654863, L_006548A1, L_006548AB
//      goto exits: L_0065493B, L_0065497C, L_00654A41, L_00654A9A, L_00654B4A, L_00654D32, L_00654EB8
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C +0xCC +0xFC +0x38C +0x48C +0x810
    (void)self->m_009C; (void)self->m_00CC; (void)self->m_00FC; (void)self->m_038C; (void)self->m_048C; (void)self->m_0810;
//      globals: 0x98CF10 0x99A784 0x9BE4A0 0xA17738
    (void)g_98CF10; (void)g_99A784; (void)g_9BE4A0; (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420
    sub_0076A1C0(); // 0x0076A1C0
    sub_00672660(); // 0x00672660
    sub_00833030(); // 0x00833030
    sub_00668C90(); // 0x00668C90
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    sub_008386E0(); // 0x008386E0 x2
    sub_00690940(); // 0x00690940 x2
    sub_0041D9C0(); // 0x0041D9C0
    sub_00837BC0(); // 0x00837BC0
    sub_008379F0(); // 0x008379F0
    sub_004122B0(); // 0x004122B0
    sub_00617C60(); // 0x00617C60

// ---- region L_00654B4A (0x00654B4A, lift 4127-4287) join
//      preds: L_0065493B, L_0065497C, L_00654A41
//      goto exits: L_00654BC7, L_00654BFD, L_00654C2B, L_00654C2D, L_00654C6B, L_00654D32
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x348 +0x810 +0xBE8
    (void)self->m_00CC; (void)self->m_0348; (void)self->m_0810; (void)self->m_0BE8;
//      globals: 0x992374 0x9BE4A0 0xA177E0 0xA18748 0xEAEEA8
    (void)g_992374; (void)g_9BE4A0; (void)g_A177E0; (void)g_A18748; (void)g_EAEEA8;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90
    sub_00412300(); // 0x00412300
    sub_008388D0(); // 0x008388D0
    ApplyIndexedValue(); // 0x0076B750
    sub_0065F250(); // 0x0065F250
    sub_00433D40(); // 0x00433D40
    sub_00433D20(); // 0x00433D20
    sub_0040F960(); // 0x0040F960

// ---- region L_00654D32 (0x00654D32, lift 4288-4407) join
//      preds: L_006548D5, L_00654C6B
//      goto exits: L_00654DED, L_00654E37, L_00654E5C, L_00654E6D, L_00654EA7
//      reconstructed below at the structural level.
//      indirect call site(s): 00654D3E
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x946774 0xA177E0
    (void)g_946774; (void)g_A177E0;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90 x6

// ---- region L_00654E6D (0x00654E6D, lift 4408-4468) join
//      preds: L_00654E37, L_00654E5C
//      goto exits: L_00654EF1, L_00654EFB, L_00654F01
//      reconstructed below at the structural level.
//      indirect call site(s): 00654EBF
//      globals: 0xA176A0 0xA17740 0xA17AE8
    (void)g_A176A0; (void)g_A17740; (void)g_A17AE8;

// ---- region L_00654F01 (0x00654F01, lift 4469-4550) join
//      preds: L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//      goto exits: L_00654F8F, L_00654FA8, L_00655029, L_00655042
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xFC +0x100
    (void)self->m_00CC; (void)self->m_00FC; (void)self->m_0100;
//      calls (guest VA order):
    sub_00658EB0(); // 0x00658EB0 x2
    sub_004188E0(); // 0x004188E0 x2
    sub_004C1920(); // 0x004C1920 x2
    sub_004C1B30(); // 0x004C1B30 x2
    sub_0041D9C0(); // 0x0041D9C0 x2

// ---- region L_00655042 (0x00655042, lift 4551-4744) join
//      preds: L_00654F01, L_00654FA8
//      goto exits: L_00655068, L_0065506B, L_0065508F, L_006550B0, L_006550B2, L_00655100, L_0065510A, L_0065513C, L_00655183, L_00655185, L_0065519A, L_006551B5, L_006551B7, L_006551CC, L_006551F6, L_00655206, L_00655221, L_00655223, L_00655235, L_00655250 ...
//      reconstructed below at the structural level.
//      indirect call site(s): 006550E4, 006550FE, 0065512E
//      @this ebx fields: +0xD0 +0x34C +0x810 +0x848 +0x85C +0x9E4 +0xC1C
    (void)self->m_00D0; (void)self->m_034C; (void)self->m_0810; (void)self->m_0848; (void)self->m_085C; (void)self->m_09E4;
    (void)self->m_0C1C;
//      globals: 0xA176A0
    (void)g_A176A0;
//      calls (guest VA order):
    sub_00642B30(); // 0x00642B30
    sub_00642870(); // 0x00642870

// ---- region L_00655272 (0x00655272, lift 4745-4746) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00655274 (0x00655274, lift 4747-4748) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0065527B (0x0065527B, lift 4749-4874) join
//      preds: L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
//      goto exits: L_006552A9, L_00655312, L_0065532E, L_0065534A, L_0065537F, L_006553B4, L_006553B6
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0xEC +0xF0 +0x890 +0x894 +0x898 +0xC3C +0xC78
    (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0890; (void)self->m_0894; (void)self->m_0898;
    (void)self->m_0C3C; (void)self->m_0C78;
//      calls (guest VA order):
    sub_0064BBF0(); // 0x0064BBF0
    DispatchListNodes(); // 0x00677210
    sub_0066EB40(); // 0x0066EB40
    sub_0066EC40(); // 0x0066EC40
    sub_0066ED70(); // 0x0066ED70
    sub_00671940(); // 0x00671940
    sub_00405B40(); // 0x00405B40
    sub_008C68A1(); // 0x008C68A1

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 4170 lines, 243 labels; @branches 219, @indirect 9.
// ABI: ret 0xC (3 stack dwords), 2 guest argument dword(s) beside the object.
// Frame: no prologue - this is a mid-body entry point; it runs on the frame of the caller-side path and returns through the shared epilogue.
// Family: one of the 20 entries into the shared car body that ends at 0x00655400 (same code, different entry states).
// First join/state head: L_00652BCB (lift line 211).
// Loop heads (labels with a back edge): 10: L_00652CBB, L_00652CBD, L_00652D61, L_00652D63, L_006531F7, L_0065367A, L_006538A4, L_006539A2, L_00654547, L_00654549
// Exit: 006553E7.
//
// @lift 00652A33
// @this ebx
// @class clMakeCarBaseGiant
// @branches 219
// @indirect 9
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_00652BCB (0x00652BCB): <- L_00652A72, L_00652AE4, L_00652B34
//   L_00652C13 (0x00652C13): <- L_00652BCB, L_00652C02
//   L_00652C67 (0x00652C67): <- L_00652C13, L_00652C50
//   L_00652CBB (0x00652CBB): <- L_00652CF2  [loop back: L_00652CF2]
//   L_00652CBD (0x00652CBD): <- L_00652C67, L_00652C93, L_00652CF2  [loop back: L_00652CF2]
//   L_00652D12 (0x00652D12): <- L_00652CBD, L_00652D01
//   L_00652D61 (0x00652D61): <- L_00652D8F  [loop back: L_00652D8F]
//   L_00652D63 (0x00652D63): <- L_00652D8F  [loop back: L_00652D8F]
//   L_00652E7D (0x00652E7D): <- L_00652E3B, L_00652E66
//   L_00653079 (0x00653079): <- L_00652F6A, L_00653041, L_0065305E
//   L_0065315A (0x0065315A): <- L_00653079, L_006530C8, L_00653145
//   L_006531D5 (0x006531D5): <- L_006531AD, L_006531BB
//   L_006531F7 (0x006531F7): <- L_00653229  [loop back: L_00653229]
//   L_006532DA (0x006532DA): <- L_00653262, L_00653288, L_006532C2
//   L_006532E0 (0x006532E0): <- L_006531F7, L_00653262, L_00653288
//   L_00653331 (0x00653331): <- L_006532E0, L_006532F9, L_00653316
//   L_0065342B (0x0065342B): <- L_006533E1, L_0065341C
//   L_006534FA (0x006534FA): <- L_006534C5, L_006534E5
//   L_0065355B (0x0065355B): <- L_00653510, L_00653548
//   L_0065367A (0x0065367A): <- L_0065362B, L_00653765  [loop back: L_00653765]
//   L_006537BB (0x006537BB): <- L_00653733, L_00653781
//   L_006537F3 (0x006537F3): <- L_006537BB, L_006537E6
//   L_00653854 (0x00653854): <- L_006537F3, L_00653847
//   L_006538A4 (0x006538A4): <- L_00653865, L_006538CF  [loop back: L_006538CF]
//   L_00653917 (0x00653917): <- L_006538D7, L_006538FE
//   L_00653985 (0x00653985): <- L_0065395B, L_00653978
//   L_006539A2 (0x006539A2): <- L_006539AC  [loop back: L_006539AC]
//   L_006539CB (0x006539CB): <- L_0065367A, L_006536BC, L_006539C5
//   L_006539E5 (0x006539E5): <- L_006539A2, L_006539AC
//   L_00653BC5 (0x00653BC5): <- L_00653AE4, L_00653BB4
//   L_006543B7 (0x006543B7): <- L_00654293, L_00654397
//   L_00654547 (0x00654547): <- L_006545DC  [loop back: L_006545DC]
//   L_00654549 (0x00654549): <- L_006545DC  [loop back: L_006545DC]
//   L_0065465B (0x0065465B): <- L_00654549, L_006545F2
//   L_006548D5 (0x006548D5): <- L_00654863, L_006548A1, L_006548AB
//   L_00654B4A (0x00654B4A): <- L_0065493B, L_0065497C, L_00654A41
//   L_00654D32 (0x00654D32): <- L_006548D5, L_00654C6B
//   L_00654E6D (0x00654E6D): <- L_00654E37, L_00654E5C
//   L_00654F01 (0x00654F01): <- L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//   L_00655042 (0x00655042): <- L_00654F01, L_00654FA8
//   L_00655272 (0x00655272): <- L_00655235, L_00655250, L_0065525E
//   L_00655274 (0x00655274): <- L_00655235, L_00655250, L_0065525E
//   L_0065527B (0x0065527B): <- L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
// ===== loops (head, back edges, span of the loop region) ===================
//   L_00652CBB (0x00652CBB): head line 375, back from L_00652CF2, span 375-409
//   L_00652CBD (0x00652CBD): head line 381, back from L_00652CF2, span 381-409
//   L_00652D61 (0x00652D61): head line 485, back from L_00652D8F, span 485-519
//   L_00652D63 (0x00652D63): head line 490, back from L_00652D8F, span 490-519
//   L_006531F7 (0x006531F7): head line 1009, back from L_00653229, span 1009-1031
//   L_0065367A (0x0065367A): head line 1594, back from L_00653765, span 1594-1724
//   L_006538A4 (0x006538A4): head line 1966, back from L_006538CF, span 1966-1995
//   L_006539A2 (0x006539A2): head line 2144, back from L_006539AC, span 2144-2151
//   L_00654547 (0x00654547): head line 3001, back from L_006545DC, span 3001-3046
//   L_00654549 (0x00654549): head line 3006, back from L_006545DC, span 3006-3046
uint32_t SharedCarBodyEntry_00652A33(clMakeCarBaseGiant *self, ...)
{
    (void)self;
// ---- entry region (0x00652A33, lift 1-210)
//      goto exits: L_00652A72, L_00652AD1, L_00652AE4, L_00652B21, L_00652B34, L_00652B5F, L_00652B74, L_00652BAD, L_00652BAF, L_00652BCB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x464
    (void)self->m_0464;
//      globals: 0xA177F0 0xA17CE8
    (void)g_A177F0; (void)g_A17CE8;
//      calls (guest VA order):
    sub_008F1C06(); // 0x008F1C06 x3

// ---- region L_00652BCB (0x00652BCB, lift 211-264) join
//      preds: L_00652A72, L_00652AE4, L_00652B34
//      goto exits: L_00652C02, L_00652C11, L_00652C13
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652C13 (0x00652C13, lift 265-314) join
//      preds: L_00652BCB, L_00652C02
//      goto exits: L_00652C50, L_00652C65, L_00652C67
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA17880 0xA17898
    (void)g_A17880; (void)g_A17898;

// ---- region L_00652C67 (0x00652C67, lift 315-374) join
//      preds: L_00652C13, L_00652C50
//      goto exits: L_00652C93, L_00652CA4, L_00652CBD, L_00652CF2
//      reconstructed below at the structural level.
//      globals: 0xA177D8 0xA17868
    (void)g_A177D8; (void)g_A17868;

// ---- region L_00652CBB (0x00652CBB, lift 375-380) LOOP HEAD (back edge from L_00652CF2)
//      preds: L_00652CF2
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652CBD (0x00652CBD, lift 381-446) join LOOP HEAD (back edge from L_00652CF2)
//      preds: L_00652C67, L_00652C93, L_00652CF2
//      goto exits: L_00652CBB, L_00652CBD, L_00652D01, L_00652D10, L_00652D12
//      reconstructed below at the structural level.
//      globals: 0xA17A50 0xA17F10 0xA18230
    (void)g_A17A50; (void)g_A17F10; (void)g_A18230;

// ---- region L_00652D12 (0x00652D12, lift 447-484) join
//      preds: L_00652CBD, L_00652D01
//      goto exits: L_00652D8F
//      reconstructed below at the structural level.
//      globals: 0xA176E0 0xA17E48
    (void)g_A176E0; (void)g_A17E48;
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C

// ---- region L_00652D61 (0x00652D61, lift 485-489) LOOP HEAD (back edge from L_00652D8F)
//      preds: L_00652D8F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652D63 (0x00652D63, lift 490-665) LOOP HEAD (back edge from L_00652D8F)
//      preds: L_00652D8F
//      goto exits: L_00652D61, L_00652D63, L_00652D9E, L_00652DA0, L_00652E12, L_00652E14, L_00652E37, L_00652E3B, L_00652E66, L_00652E7B, L_00652E7D
//      reconstructed below at the structural level.
//      globals: 0x98BE38 0xA176E0 0xA17A50 0xA17CD8 0xA18230
    (void)g_98BE38; (void)g_A176E0; (void)g_A17A50; (void)g_A17CD8; (void)g_A18230;
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C x2

// ---- region L_00652E7D (0x00652E7D, lift 666-794) join
//      preds: L_00652E3B, L_00652E66
//      goto exits: L_00652EC0, L_00652F6A, L_00653041, L_0065305E, L_00653079, L_006533D5
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA176A0 0xEAED9C 0xEB8FA8
    (void)g_A176A0; (void)g_EAED9C; (void)g_EB8FA8;
//      calls (guest VA order):
    sub_0040F960(); // 0x0040F960
    sub_0040F9C0(); // 0x0040F9C0
    IsStateGateOpen(); // 0x0064B6E0

// ---- region L_00653079 (0x00653079, lift 795-930) join
//      preds: L_00652F6A, L_00653041, L_0065305E
//      goto exits: L_006530C8, L_006530FC, L_0065310F, L_0065312A, L_0065313B, L_00653145, L_00653158, L_0065315A
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C
    (void)self->m_009C;
//      globals: 0xA176D8 0xA177F0
    (void)g_A176D8; (void)g_A177F0;

// ---- region L_0065315A (0x0065315A, lift 931-988) join
//      preds: L_00653079, L_006530C8, L_00653145
//      goto exits: L_00653175, L_006531AD, L_006531BB, L_006531C9, L_006531D5, L_006531E1, L_006531E3, L_00653225, L_00653229
//      reconstructed below at the structural level.
//      indirect call site(s): 00653195
//      @this ebx fields: +0xCC
    (void)self->m_00CC;

// ---- region L_006531D5 (0x006531D5, lift 989-1008) join
//      preds: L_006531AD, L_006531BB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0
    (void)g_A176D0;

// ---- region L_006531F7 (0x006531F7, lift 1009-1089) LOOP HEAD (back edge from L_00653229)
//      preds: L_00653229
//      goto exits: L_006531F7, L_00653262, L_00653288, L_006532B8, L_006532C2, L_006532CB, L_006532DA, L_006532E0
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0 0xA17738 0xA177E0
    (void)g_A176D0; (void)g_A17738; (void)g_A177E0;

// ---- region L_006532DA (0x006532DA, lift 1090-1091) join
//      preds: L_00653262, L_00653288, L_006532C2
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;

// ---- region L_006532E0 (0x006532E0, lift 1092-1116) join
//      preds: L_006531F7, L_00653262, L_00653288
//      goto exits: L_006532F9, L_00653316, L_00653331
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00653331 (0x00653331, lift 1117-1252) join
//      preds: L_006532E0, L_006532F9, L_00653316
//      goto exits: L_00653361, L_0065337C, L_00653389, L_0065338A, L_00653398, L_006533DD, L_006533E1, L_0065341C, L_00653429, L_0065342B, L_00653510
//      reconstructed below at the structural level.
//      @this ebx fields: +0x348 +0x41C +0x810
    (void)self->m_0348; (void)self->m_041C; (void)self->m_0810;
//      globals: 0xA17738
    (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420 x2

// ---- region L_0065342B (0x0065342B, lift 1253-1392) join
//      preds: L_006533E1, L_0065341C
//      goto exits: L_0065345C, L_00653460, L_00653487, L_0065349C, L_006534A0, L_006534BD, L_006534C3, L_006534C5, L_006534E5, L_006534F8, L_006534FA
//      reconstructed below at the structural level.
//      globals: 0xA17740 0xA177D8 0xA177F0 0xA180C0
    (void)g_A17740; (void)g_A177D8; (void)g_A177F0; (void)g_A180C0;

// ---- region L_006534FA (0x006534FA, lift 1393-1451) join
//      preds: L_006534C5, L_006534E5
//      goto exits: L_00653548, L_00653559, L_0065355B, L_00653571
//      reconstructed below at the structural level.
//      globals: 0xA177F0
    (void)g_A177F0;

// ---- region L_0065355B (0x0065355B, lift 1452-1593) join
//      preds: L_00653510, L_00653548
//      goto exits: L_006535AC, L_006535D4, L_0065360D, L_0065362B, L_0065364C, L_0065365B, L_0065367A, L_00653758
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x420
    (void)self->m_00CC; (void)self->m_0420;
//      globals: 0xA176D0 0xA17740 0xA17750 0xA17AD8 0xA17CE8 0xA17E00 0xA18780
    (void)g_A176D0; (void)g_A17740; (void)g_A17750; (void)g_A17AD8; (void)g_A17CE8; (void)g_A17E00; (void)g_A18780;

// ---- region L_0065367A (0x0065367A, lift 1594-1803) join LOOP HEAD (back edge from L_00653765)
//      preds: L_0065362B, L_00653765
//      goto exits: L_0065367A, L_006536BC, L_006536FE, L_00653733, L_00653765, L_00653770, L_00653781, L_0065379E, L_006537AD, L_006537BB, L_006539C5, L_006539C9, L_006539CB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C
    (void)self->m_048C;
//      globals: 0xA18778
    (void)g_A18778;

// ---- region L_006537BB (0x006537BB, lift 1804-1841) join
//      preds: L_00653733, L_00653781
//      goto exits: L_006537E6, L_006537F3
//      reconstructed below at the structural level.
//      globals: 0xA177E0 0xA17F10
    (void)g_A177E0; (void)g_A17F10;

// ---- region L_006537F3 (0x006537F3, lift 1842-1895) join
//      preds: L_006537BB, L_006537E6
//      goto exits: L_00653847, L_00653854, L_006538D5
//      reconstructed below at the structural level.
//      globals: 0xA17AD8
    (void)g_A17AD8;

// ---- region L_00653854 (0x00653854, first insn 0x00653856, lift 1896-1965) join
//      preds: L_006537F3, L_00653847
//      goto exits: L_00653865, L_0065387E, L_0065388D, L_006538A4, L_006538BC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006538A4 (0x006538A4, first insn 0x006538A6, lift 1966-2054) join LOOP HEAD (back edge from L_006538CF)
//      preds: L_00653865, L_006538CF
//      goto exits: L_006538A4, L_006538CF, L_006538D7, L_006538FE, L_00653915, L_00653917
//      reconstructed below at the structural level.
//      globals: 0xA17CD8 0xA18708
    (void)g_A17CD8; (void)g_A18708;

// ---- region L_00653917 (0x00653917, lift 2055-2121) join
//      preds: L_006538D7, L_006538FE
//      goto exits: L_00653953, L_0065395B, L_00653978, L_00653985
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0xA177E0
    (void)g_A177E0;
//      calls (guest VA order):
    IndexToEntry(); // 0x006495A0 x3

// ---- region L_00653985 (0x00653985, lift 2122-2143) join
//      preds: L_0065395B, L_00653978
//      goto exits: L_006539AC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539A2 (0x006539A2, lift 2144-2183) LOOP HEAD (back edge from L_006539AC)
//      preds: L_006539AC
//      goto exits: L_006539A2, L_006539CB, L_006539E5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539CB (0x006539CB, lift 2184-2198) join
//      preds: L_0065367A, L_006536BC, L_006539C5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539E5 (0x006539E5, lift 2199-2412) join
//      preds: L_006539A2, L_006539AC
//      goto exits: L_00653A89, L_00653A8B, L_00653AE2, L_00653AE4, L_00653BB4, L_00653BC3, L_00653BC5
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x992374 0xA176E0 0xA17740 0xA17748 0xA177D8 0xA178D0 0xA17E10 0xA17EA8 0xA18790
    (void)g_94677C; (void)g_992374; (void)g_A176E0; (void)g_A17740; (void)g_A17748; (void)g_A177D8; (void)g_A178D0; (void)g_A17E10; (void)g_A17EA8; (void)g_A18790;
//      calls (guest VA order):
    sub_00655480(); // 0x00655480
    sub_00833030(); // 0x00833030 x2
    CipowThunk(); // 0x008F1C0C x3

// ---- region L_00653BC5 (0x00653BC5, lift 2413-2874) join
//      preds: L_00653AE4, L_00653BB4
//      goto exits: L_00653DED, L_00653EF1, L_00653EF3, L_00653F28, L_00653F2A, L_00653FA8, L_0065400E, L_00654010, L_00654045, L_00654047, L_006540C0, L_0065423C, L_00654243, L_00654258, L_00654285, L_00654293, L_00654395, L_00654397, L_006543B3, L_006543B7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xF8 +0x558 +0x810 +0x844 +0x89C +0xBE8 +0xC3C
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00F8; (void)self->m_0558; (void)self->m_0810; (void)self->m_0844;
    (void)self->m_089C; (void)self->m_0BE8; (void)self->m_0C3C;
//      globals: 0x625D90 0x98BCBC 0xA176A0 0xA17CD8 0xA17CE8 0xA18708 0xA90960
    (void)g_625D90; (void)g_98BCBC; (void)g_A176A0; (void)g_A17CD8; (void)g_A17CE8; (void)g_A18708; (void)g_A90960;
//      calls (guest VA order):
    sub_00837FE0(); // 0x00837FE0
    sub_005E3EB0(); // 0x005E3EB0 x4
    sub_00838050(); // 0x00838050
    sub_008380C0(); // 0x008380C0 x2
    sub_0040F9C0(); // 0x0040F9C0 x2
    sub_0040F960(); // 0x0040F960 x2
    DestroySequenceVector(); // 0x008C69E3
    sub_0061EE60(); // 0x0061EE60
    sub_00837CA0(); // 0x00837CA0
    sub_004188E0(); // 0x004188E0 x12
    sub_006499A0(); // 0x006499A0
    sub_0065FC90(); // 0x0065FC90

// ---- region L_006543B7 (0x006543B7, lift 2875-3000) join
//      preds: L_00654293, L_00654397
//      goto exits: L_006544E4, L_0065451E, L_006545DC, L_006545F2
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBEC
    (void)self->m_0BEC;
//      globals: 0xA177F0 0xA17840 0xA17A98
    (void)g_A177F0; (void)g_A17840; (void)g_A17A98;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0
    sub_008F1BFA(); // 0x008F1BFA x2

// ---- region L_00654547 (0x00654547, lift 3001-3005) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00654549 (0x00654549, lift 3006-3089) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      goto exits: L_00654547, L_00654549, L_0065465B
//      reconstructed below at the structural level.
//      @this ebx fields: +0x628 +0x62C +0x630 +0x634 +0x638 +0x63C
    (void)self->m_0628; (void)self->m_062C; (void)self->m_0630; (void)self->m_0634; (void)self->m_0638; (void)self->m_063C;
//      globals: 0xA176A0 0xA179A8
    (void)g_A176A0; (void)g_A179A8;
//      calls (guest VA order):
    Vec3Subtract(); // 0x00410140
    sub_0040F960(); // 0x0040F960

// ---- region L_0065465B (0x0065465B, lift 3090-3267) join
//      preds: L_00654549, L_006545F2
//      goto exits: L_00654738, L_00654763, L_0065477C, L_0065478D, L_006547A2, L_006547C0, L_006547CF, L_006547EE, L_00654861, L_00654863, L_0065488A, L_006548A1, L_006548AB, L_006548D5, L_006550C5
//      reconstructed below at the structural level.
//      indirect call site(s): 006547DD, 006547EC, 006547F5
//      @this ebx fields: +0x9C +0xEC +0xF0 +0x348 +0x844 +0xBF4
    (void)self->m_009C; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0348; (void)self->m_0844; (void)self->m_0BF4;
//      globals: 0xA17738 0xA17A68 0xA17DA4
    (void)g_A17738; (void)g_A17A68; (void)g_A17DA4;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0 x4
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_0076A420(); // 0x0076A420
    sub_0065E110(); // 0x0065E110

// ---- region L_006548D5 (0x006548D5, lift 3268-3422) join
//      preds: L_00654863, L_006548A1, L_006548AB
//      goto exits: L_0065493B, L_0065497C, L_00654A41, L_00654A9A, L_00654B4A, L_00654D32, L_00654EB8
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C +0xCC +0xFC +0x38C +0x48C +0x810
    (void)self->m_009C; (void)self->m_00CC; (void)self->m_00FC; (void)self->m_038C; (void)self->m_048C; (void)self->m_0810;
//      globals: 0x98CF10 0x99A784 0x9BE4A0 0xA17738
    (void)g_98CF10; (void)g_99A784; (void)g_9BE4A0; (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420
    sub_0076A1C0(); // 0x0076A1C0
    sub_00672660(); // 0x00672660
    sub_00833030(); // 0x00833030
    sub_00668C90(); // 0x00668C90
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    sub_008386E0(); // 0x008386E0 x2
    sub_00690940(); // 0x00690940 x2
    sub_0041D9C0(); // 0x0041D9C0
    sub_00837BC0(); // 0x00837BC0
    sub_008379F0(); // 0x008379F0
    sub_004122B0(); // 0x004122B0
    sub_00617C60(); // 0x00617C60

// ---- region L_00654B4A (0x00654B4A, lift 3423-3583) join
//      preds: L_0065493B, L_0065497C, L_00654A41
//      goto exits: L_00654BC7, L_00654BFD, L_00654C2B, L_00654C2D, L_00654C6B, L_00654D32
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x348 +0x810 +0xBE8
    (void)self->m_00CC; (void)self->m_0348; (void)self->m_0810; (void)self->m_0BE8;
//      globals: 0x992374 0x9BE4A0 0xA177E0 0xA18748 0xEAEEA8
    (void)g_992374; (void)g_9BE4A0; (void)g_A177E0; (void)g_A18748; (void)g_EAEEA8;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90
    sub_00412300(); // 0x00412300
    sub_008388D0(); // 0x008388D0
    ApplyIndexedValue(); // 0x0076B750
    sub_0065F250(); // 0x0065F250
    sub_00433D40(); // 0x00433D40
    sub_00433D20(); // 0x00433D20
    sub_0040F960(); // 0x0040F960

// ---- region L_00654D32 (0x00654D32, lift 3584-3703) join
//      preds: L_006548D5, L_00654C6B
//      goto exits: L_00654DED, L_00654E37, L_00654E5C, L_00654E6D, L_00654EA7
//      reconstructed below at the structural level.
//      indirect call site(s): 00654D3E
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x946774 0xA177E0
    (void)g_946774; (void)g_A177E0;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90 x6

// ---- region L_00654E6D (0x00654E6D, lift 3704-3764) join
//      preds: L_00654E37, L_00654E5C
//      goto exits: L_00654EF1, L_00654EFB, L_00654F01
//      reconstructed below at the structural level.
//      indirect call site(s): 00654EBF
//      globals: 0xA176A0 0xA17740 0xA17AE8
    (void)g_A176A0; (void)g_A17740; (void)g_A17AE8;

// ---- region L_00654F01 (0x00654F01, lift 3765-3846) join
//      preds: L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//      goto exits: L_00654F8F, L_00654FA8, L_00655029, L_00655042
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xFC +0x100
    (void)self->m_00CC; (void)self->m_00FC; (void)self->m_0100;
//      calls (guest VA order):
    sub_00658EB0(); // 0x00658EB0 x2
    sub_004188E0(); // 0x004188E0 x2
    sub_004C1920(); // 0x004C1920 x2
    sub_004C1B30(); // 0x004C1B30 x2
    sub_0041D9C0(); // 0x0041D9C0 x2

// ---- region L_00655042 (0x00655042, lift 3847-4040) join
//      preds: L_00654F01, L_00654FA8
//      goto exits: L_00655068, L_0065506B, L_0065508F, L_006550B0, L_006550B2, L_00655100, L_0065510A, L_0065513C, L_00655183, L_00655185, L_0065519A, L_006551B5, L_006551B7, L_006551CC, L_006551F6, L_00655206, L_00655221, L_00655223, L_00655235, L_00655250 ...
//      reconstructed below at the structural level.
//      indirect call site(s): 006550E4, 006550FE, 0065512E
//      @this ebx fields: +0xD0 +0x34C +0x810 +0x848 +0x85C +0x9E4 +0xC1C
    (void)self->m_00D0; (void)self->m_034C; (void)self->m_0810; (void)self->m_0848; (void)self->m_085C; (void)self->m_09E4;
    (void)self->m_0C1C;
//      globals: 0xA176A0
    (void)g_A176A0;
//      calls (guest VA order):
    sub_00642B30(); // 0x00642B30
    sub_00642870(); // 0x00642870

// ---- region L_00655272 (0x00655272, lift 4041-4042) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00655274 (0x00655274, lift 4043-4044) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0065527B (0x0065527B, lift 4045-4170) join
//      preds: L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
//      goto exits: L_006552A9, L_00655312, L_0065532E, L_0065534A, L_0065537F, L_006553B4, L_006553B6
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0xEC +0xF0 +0x890 +0x894 +0x898 +0xC3C +0xC78
    (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0890; (void)self->m_0894; (void)self->m_0898;
    (void)self->m_0C3C; (void)self->m_0C78;
//      calls (guest VA order):
    sub_0064BBF0(); // 0x0064BBF0
    DispatchListNodes(); // 0x00677210
    sub_0066EB40(); // 0x0066EB40
    sub_0066EC40(); // 0x0066EC40
    sub_0066ED70(); // 0x0066ED70
    sub_00671940(); // 0x00671940
    sub_00405B40(); // 0x00405B40
    sub_008C68A1(); // 0x008C68A1

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 3676 lines, 217 labels; @branches 197, @indirect 9.
// ABI: ret 0xC (3 stack dwords), 2 guest argument dword(s) beside the object.
// Frame: no prologue - this is a mid-body entry point; it runs on the frame of the caller-side path and returns through the shared epilogue.
// Family: one of the 20 entries into the shared car body that ends at 0x00655400 (same code, different entry states).
// First join/state head: L_00652E7D (lift line 172).
// Loop heads (labels with a back edge): 6: L_006531F7, L_0065367A, L_006538A4, L_006539A2, L_00654547, L_00654549
// Exit: 006553E7.
//
// @lift 00652D61
// @this ebx
// @class clMakeCarBaseGiant
// @branches 197
// @indirect 9
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_00652E7D (0x00652E7D): <- L_00652E3B, L_00652E66
//   L_00653079 (0x00653079): <- L_00652F6A, L_00653041, L_0065305E
//   L_0065315A (0x0065315A): <- L_00653079, L_006530C8, L_00653145
//   L_006531D5 (0x006531D5): <- L_006531AD, L_006531BB
//   L_006531F7 (0x006531F7): <- L_00653229  [loop back: L_00653229]
//   L_006532DA (0x006532DA): <- L_00653262, L_00653288, L_006532C2
//   L_006532E0 (0x006532E0): <- L_006531F7, L_00653262, L_00653288
//   L_00653331 (0x00653331): <- L_006532E0, L_006532F9, L_00653316
//   L_0065342B (0x0065342B): <- L_006533E1, L_0065341C
//   L_006534FA (0x006534FA): <- L_006534C5, L_006534E5
//   L_0065355B (0x0065355B): <- L_00653510, L_00653548
//   L_0065367A (0x0065367A): <- L_0065362B, L_00653765  [loop back: L_00653765]
//   L_006537BB (0x006537BB): <- L_00653733, L_00653781
//   L_006537F3 (0x006537F3): <- L_006537BB, L_006537E6
//   L_00653854 (0x00653854): <- L_006537F3, L_00653847
//   L_006538A4 (0x006538A4): <- L_00653865, L_006538CF  [loop back: L_006538CF]
//   L_00653917 (0x00653917): <- L_006538D7, L_006538FE
//   L_00653985 (0x00653985): <- L_0065395B, L_00653978
//   L_006539A2 (0x006539A2): <- L_006539AC  [loop back: L_006539AC]
//   L_006539CB (0x006539CB): <- L_0065367A, L_006536BC, L_006539C5
//   L_006539E5 (0x006539E5): <- L_006539A2, L_006539AC
//   L_00653BC5 (0x00653BC5): <- L_00653AE4, L_00653BB4
//   L_006543B7 (0x006543B7): <- L_00654293, L_00654397
//   L_00654547 (0x00654547): <- L_006545DC  [loop back: L_006545DC]
//   L_00654549 (0x00654549): <- L_006545DC  [loop back: L_006545DC]
//   L_0065465B (0x0065465B): <- L_00654549, L_006545F2
//   L_006548D5 (0x006548D5): <- L_00654863, L_006548A1, L_006548AB
//   L_00654B4A (0x00654B4A): <- L_0065493B, L_0065497C, L_00654A41
//   L_00654D32 (0x00654D32): <- L_006548D5, L_00654C6B
//   L_00654E6D (0x00654E6D): <- L_00654E37, L_00654E5C
//   L_00654F01 (0x00654F01): <- L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//   L_00655042 (0x00655042): <- L_00654F01, L_00654FA8
//   L_00655272 (0x00655272): <- L_00655235, L_00655250, L_0065525E
//   L_00655274 (0x00655274): <- L_00655235, L_00655250, L_0065525E
//   L_0065527B (0x0065527B): <- L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
// ===== loops (head, back edges, span of the loop region) ===================
//   L_006531F7 (0x006531F7): head line 515, back from L_00653229, span 515-537
//   L_0065367A (0x0065367A): head line 1100, back from L_00653765, span 1100-1230
//   L_006538A4 (0x006538A4): head line 1472, back from L_006538CF, span 1472-1501
//   L_006539A2 (0x006539A2): head line 1650, back from L_006539AC, span 1650-1657
//   L_00654547 (0x00654547): head line 2507, back from L_006545DC, span 2507-2552
//   L_00654549 (0x00654549): head line 2512, back from L_006545DC, span 2512-2552
uint32_t SharedCarBodyEntry_00652D61(clMakeCarBaseGiant *self, ...)
{
    (void)self;
// ---- entry region (0x00652D61, lift 1-171)
//      goto exits: L_00652D9E, L_00652DA0, L_00652E12, L_00652E14, L_00652E37, L_00652E3B, L_00652E66, L_00652E7B, L_00652E7D
//      reconstructed below at the structural level.
//      globals: 0x98BE38 0xA176E0 0xA17A50 0xA17CD8 0xA18230
    (void)g_98BE38; (void)g_A176E0; (void)g_A17A50; (void)g_A17CD8; (void)g_A18230;
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C x2

// ---- region L_00652E7D (0x00652E7D, lift 172-300) join
//      preds: L_00652E3B, L_00652E66
//      goto exits: L_00652EC0, L_00652F6A, L_00653041, L_0065305E, L_00653079, L_006533D5
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA176A0 0xEAED9C 0xEB8FA8
    (void)g_A176A0; (void)g_EAED9C; (void)g_EB8FA8;
//      calls (guest VA order):
    sub_0040F960(); // 0x0040F960
    sub_0040F9C0(); // 0x0040F9C0
    IsStateGateOpen(); // 0x0064B6E0

// ---- region L_00653079 (0x00653079, lift 301-436) join
//      preds: L_00652F6A, L_00653041, L_0065305E
//      goto exits: L_006530C8, L_006530FC, L_0065310F, L_0065312A, L_0065313B, L_00653145, L_00653158, L_0065315A
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C
    (void)self->m_009C;
//      globals: 0xA176D8 0xA177F0
    (void)g_A176D8; (void)g_A177F0;

// ---- region L_0065315A (0x0065315A, lift 437-494) join
//      preds: L_00653079, L_006530C8, L_00653145
//      goto exits: L_00653175, L_006531AD, L_006531BB, L_006531C9, L_006531D5, L_006531E1, L_006531E3, L_00653225, L_00653229
//      reconstructed below at the structural level.
//      indirect call site(s): 00653195
//      @this ebx fields: +0xCC
    (void)self->m_00CC;

// ---- region L_006531D5 (0x006531D5, lift 495-514) join
//      preds: L_006531AD, L_006531BB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0
    (void)g_A176D0;

// ---- region L_006531F7 (0x006531F7, lift 515-595) LOOP HEAD (back edge from L_00653229)
//      preds: L_00653229
//      goto exits: L_006531F7, L_00653262, L_00653288, L_006532B8, L_006532C2, L_006532CB, L_006532DA, L_006532E0
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0 0xA17738 0xA177E0
    (void)g_A176D0; (void)g_A17738; (void)g_A177E0;

// ---- region L_006532DA (0x006532DA, lift 596-597) join
//      preds: L_00653262, L_00653288, L_006532C2
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;

// ---- region L_006532E0 (0x006532E0, lift 598-622) join
//      preds: L_006531F7, L_00653262, L_00653288
//      goto exits: L_006532F9, L_00653316, L_00653331
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00653331 (0x00653331, lift 623-758) join
//      preds: L_006532E0, L_006532F9, L_00653316
//      goto exits: L_00653361, L_0065337C, L_00653389, L_0065338A, L_00653398, L_006533DD, L_006533E1, L_0065341C, L_00653429, L_0065342B, L_00653510
//      reconstructed below at the structural level.
//      @this ebx fields: +0x348 +0x41C +0x810
    (void)self->m_0348; (void)self->m_041C; (void)self->m_0810;
//      globals: 0xA17738
    (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420 x2

// ---- region L_0065342B (0x0065342B, lift 759-898) join
//      preds: L_006533E1, L_0065341C
//      goto exits: L_0065345C, L_00653460, L_00653487, L_0065349C, L_006534A0, L_006534BD, L_006534C3, L_006534C5, L_006534E5, L_006534F8, L_006534FA
//      reconstructed below at the structural level.
//      globals: 0xA17740 0xA177D8 0xA177F0 0xA180C0
    (void)g_A17740; (void)g_A177D8; (void)g_A177F0; (void)g_A180C0;

// ---- region L_006534FA (0x006534FA, lift 899-957) join
//      preds: L_006534C5, L_006534E5
//      goto exits: L_00653548, L_00653559, L_0065355B, L_00653571
//      reconstructed below at the structural level.
//      globals: 0xA177F0
    (void)g_A177F0;

// ---- region L_0065355B (0x0065355B, lift 958-1099) join
//      preds: L_00653510, L_00653548
//      goto exits: L_006535AC, L_006535D4, L_0065360D, L_0065362B, L_0065364C, L_0065365B, L_0065367A, L_00653758
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x420
    (void)self->m_00CC; (void)self->m_0420;
//      globals: 0xA176D0 0xA17740 0xA17750 0xA17AD8 0xA17CE8 0xA17E00 0xA18780
    (void)g_A176D0; (void)g_A17740; (void)g_A17750; (void)g_A17AD8; (void)g_A17CE8; (void)g_A17E00; (void)g_A18780;

// ---- region L_0065367A (0x0065367A, lift 1100-1309) join LOOP HEAD (back edge from L_00653765)
//      preds: L_0065362B, L_00653765
//      goto exits: L_0065367A, L_006536BC, L_006536FE, L_00653733, L_00653765, L_00653770, L_00653781, L_0065379E, L_006537AD, L_006537BB, L_006539C5, L_006539C9, L_006539CB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C
    (void)self->m_048C;
//      globals: 0xA18778
    (void)g_A18778;

// ---- region L_006537BB (0x006537BB, lift 1310-1347) join
//      preds: L_00653733, L_00653781
//      goto exits: L_006537E6, L_006537F3
//      reconstructed below at the structural level.
//      globals: 0xA177E0 0xA17F10
    (void)g_A177E0; (void)g_A17F10;

// ---- region L_006537F3 (0x006537F3, lift 1348-1401) join
//      preds: L_006537BB, L_006537E6
//      goto exits: L_00653847, L_00653854, L_006538D5
//      reconstructed below at the structural level.
//      globals: 0xA17AD8
    (void)g_A17AD8;

// ---- region L_00653854 (0x00653854, first insn 0x00653856, lift 1402-1471) join
//      preds: L_006537F3, L_00653847
//      goto exits: L_00653865, L_0065387E, L_0065388D, L_006538A4, L_006538BC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006538A4 (0x006538A4, first insn 0x006538A6, lift 1472-1560) join LOOP HEAD (back edge from L_006538CF)
//      preds: L_00653865, L_006538CF
//      goto exits: L_006538A4, L_006538CF, L_006538D7, L_006538FE, L_00653915, L_00653917
//      reconstructed below at the structural level.
//      globals: 0xA17CD8 0xA18708
    (void)g_A17CD8; (void)g_A18708;

// ---- region L_00653917 (0x00653917, lift 1561-1627) join
//      preds: L_006538D7, L_006538FE
//      goto exits: L_00653953, L_0065395B, L_00653978, L_00653985
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0xA177E0
    (void)g_A177E0;
//      calls (guest VA order):
    IndexToEntry(); // 0x006495A0 x3

// ---- region L_00653985 (0x00653985, lift 1628-1649) join
//      preds: L_0065395B, L_00653978
//      goto exits: L_006539AC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539A2 (0x006539A2, lift 1650-1689) LOOP HEAD (back edge from L_006539AC)
//      preds: L_006539AC
//      goto exits: L_006539A2, L_006539CB, L_006539E5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539CB (0x006539CB, lift 1690-1704) join
//      preds: L_0065367A, L_006536BC, L_006539C5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539E5 (0x006539E5, lift 1705-1918) join
//      preds: L_006539A2, L_006539AC
//      goto exits: L_00653A89, L_00653A8B, L_00653AE2, L_00653AE4, L_00653BB4, L_00653BC3, L_00653BC5
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x992374 0xA176E0 0xA17740 0xA17748 0xA177D8 0xA178D0 0xA17E10 0xA17EA8 0xA18790
    (void)g_94677C; (void)g_992374; (void)g_A176E0; (void)g_A17740; (void)g_A17748; (void)g_A177D8; (void)g_A178D0; (void)g_A17E10; (void)g_A17EA8; (void)g_A18790;
//      calls (guest VA order):
    sub_00655480(); // 0x00655480
    sub_00833030(); // 0x00833030 x2
    CipowThunk(); // 0x008F1C0C x3

// ---- region L_00653BC5 (0x00653BC5, lift 1919-2380) join
//      preds: L_00653AE4, L_00653BB4
//      goto exits: L_00653DED, L_00653EF1, L_00653EF3, L_00653F28, L_00653F2A, L_00653FA8, L_0065400E, L_00654010, L_00654045, L_00654047, L_006540C0, L_0065423C, L_00654243, L_00654258, L_00654285, L_00654293, L_00654395, L_00654397, L_006543B3, L_006543B7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xF8 +0x558 +0x810 +0x844 +0x89C +0xBE8 +0xC3C
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00F8; (void)self->m_0558; (void)self->m_0810; (void)self->m_0844;
    (void)self->m_089C; (void)self->m_0BE8; (void)self->m_0C3C;
//      globals: 0x625D90 0x98BCBC 0xA176A0 0xA17CD8 0xA17CE8 0xA18708 0xA90960
    (void)g_625D90; (void)g_98BCBC; (void)g_A176A0; (void)g_A17CD8; (void)g_A17CE8; (void)g_A18708; (void)g_A90960;
//      calls (guest VA order):
    sub_00837FE0(); // 0x00837FE0
    sub_005E3EB0(); // 0x005E3EB0 x4
    sub_00838050(); // 0x00838050
    sub_008380C0(); // 0x008380C0 x2
    sub_0040F9C0(); // 0x0040F9C0 x2
    sub_0040F960(); // 0x0040F960 x2
    DestroySequenceVector(); // 0x008C69E3
    sub_0061EE60(); // 0x0061EE60
    sub_00837CA0(); // 0x00837CA0
    sub_004188E0(); // 0x004188E0 x12
    sub_006499A0(); // 0x006499A0
    sub_0065FC90(); // 0x0065FC90

// ---- region L_006543B7 (0x006543B7, lift 2381-2506) join
//      preds: L_00654293, L_00654397
//      goto exits: L_006544E4, L_0065451E, L_006545DC, L_006545F2
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBEC
    (void)self->m_0BEC;
//      globals: 0xA177F0 0xA17840 0xA17A98
    (void)g_A177F0; (void)g_A17840; (void)g_A17A98;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0
    sub_008F1BFA(); // 0x008F1BFA x2

// ---- region L_00654547 (0x00654547, lift 2507-2511) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00654549 (0x00654549, lift 2512-2595) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      goto exits: L_00654547, L_00654549, L_0065465B
//      reconstructed below at the structural level.
//      @this ebx fields: +0x628 +0x62C +0x630 +0x634 +0x638 +0x63C
    (void)self->m_0628; (void)self->m_062C; (void)self->m_0630; (void)self->m_0634; (void)self->m_0638; (void)self->m_063C;
//      globals: 0xA176A0 0xA179A8
    (void)g_A176A0; (void)g_A179A8;
//      calls (guest VA order):
    Vec3Subtract(); // 0x00410140
    sub_0040F960(); // 0x0040F960

// ---- region L_0065465B (0x0065465B, lift 2596-2773) join
//      preds: L_00654549, L_006545F2
//      goto exits: L_00654738, L_00654763, L_0065477C, L_0065478D, L_006547A2, L_006547C0, L_006547CF, L_006547EE, L_00654861, L_00654863, L_0065488A, L_006548A1, L_006548AB, L_006548D5, L_006550C5
//      reconstructed below at the structural level.
//      indirect call site(s): 006547DD, 006547EC, 006547F5
//      @this ebx fields: +0x9C +0xEC +0xF0 +0x348 +0x844 +0xBF4
    (void)self->m_009C; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0348; (void)self->m_0844; (void)self->m_0BF4;
//      globals: 0xA17738 0xA17A68 0xA17DA4
    (void)g_A17738; (void)g_A17A68; (void)g_A17DA4;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0 x4
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_0076A420(); // 0x0076A420
    sub_0065E110(); // 0x0065E110

// ---- region L_006548D5 (0x006548D5, lift 2774-2928) join
//      preds: L_00654863, L_006548A1, L_006548AB
//      goto exits: L_0065493B, L_0065497C, L_00654A41, L_00654A9A, L_00654B4A, L_00654D32, L_00654EB8
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C +0xCC +0xFC +0x38C +0x48C +0x810
    (void)self->m_009C; (void)self->m_00CC; (void)self->m_00FC; (void)self->m_038C; (void)self->m_048C; (void)self->m_0810;
//      globals: 0x98CF10 0x99A784 0x9BE4A0 0xA17738
    (void)g_98CF10; (void)g_99A784; (void)g_9BE4A0; (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420
    sub_0076A1C0(); // 0x0076A1C0
    sub_00672660(); // 0x00672660
    sub_00833030(); // 0x00833030
    sub_00668C90(); // 0x00668C90
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    sub_008386E0(); // 0x008386E0 x2
    sub_00690940(); // 0x00690940 x2
    sub_0041D9C0(); // 0x0041D9C0
    sub_00837BC0(); // 0x00837BC0
    sub_008379F0(); // 0x008379F0
    sub_004122B0(); // 0x004122B0
    sub_00617C60(); // 0x00617C60

// ---- region L_00654B4A (0x00654B4A, lift 2929-3089) join
//      preds: L_0065493B, L_0065497C, L_00654A41
//      goto exits: L_00654BC7, L_00654BFD, L_00654C2B, L_00654C2D, L_00654C6B, L_00654D32
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x348 +0x810 +0xBE8
    (void)self->m_00CC; (void)self->m_0348; (void)self->m_0810; (void)self->m_0BE8;
//      globals: 0x992374 0x9BE4A0 0xA177E0 0xA18748 0xEAEEA8
    (void)g_992374; (void)g_9BE4A0; (void)g_A177E0; (void)g_A18748; (void)g_EAEEA8;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90
    sub_00412300(); // 0x00412300
    sub_008388D0(); // 0x008388D0
    ApplyIndexedValue(); // 0x0076B750
    sub_0065F250(); // 0x0065F250
    sub_00433D40(); // 0x00433D40
    sub_00433D20(); // 0x00433D20
    sub_0040F960(); // 0x0040F960

// ---- region L_00654D32 (0x00654D32, lift 3090-3209) join
//      preds: L_006548D5, L_00654C6B
//      goto exits: L_00654DED, L_00654E37, L_00654E5C, L_00654E6D, L_00654EA7
//      reconstructed below at the structural level.
//      indirect call site(s): 00654D3E
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x946774 0xA177E0
    (void)g_946774; (void)g_A177E0;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90 x6

// ---- region L_00654E6D (0x00654E6D, lift 3210-3270) join
//      preds: L_00654E37, L_00654E5C
//      goto exits: L_00654EF1, L_00654EFB, L_00654F01
//      reconstructed below at the structural level.
//      indirect call site(s): 00654EBF
//      globals: 0xA176A0 0xA17740 0xA17AE8
    (void)g_A176A0; (void)g_A17740; (void)g_A17AE8;

// ---- region L_00654F01 (0x00654F01, lift 3271-3352) join
//      preds: L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//      goto exits: L_00654F8F, L_00654FA8, L_00655029, L_00655042
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xFC +0x100
    (void)self->m_00CC; (void)self->m_00FC; (void)self->m_0100;
//      calls (guest VA order):
    sub_00658EB0(); // 0x00658EB0 x2
    sub_004188E0(); // 0x004188E0 x2
    sub_004C1920(); // 0x004C1920 x2
    sub_004C1B30(); // 0x004C1B30 x2
    sub_0041D9C0(); // 0x0041D9C0 x2

// ---- region L_00655042 (0x00655042, lift 3353-3546) join
//      preds: L_00654F01, L_00654FA8
//      goto exits: L_00655068, L_0065506B, L_0065508F, L_006550B0, L_006550B2, L_00655100, L_0065510A, L_0065513C, L_00655183, L_00655185, L_0065519A, L_006551B5, L_006551B7, L_006551CC, L_006551F6, L_00655206, L_00655221, L_00655223, L_00655235, L_00655250 ...
//      reconstructed below at the structural level.
//      indirect call site(s): 006550E4, 006550FE, 0065512E
//      @this ebx fields: +0xD0 +0x34C +0x810 +0x848 +0x85C +0x9E4 +0xC1C
    (void)self->m_00D0; (void)self->m_034C; (void)self->m_0810; (void)self->m_0848; (void)self->m_085C; (void)self->m_09E4;
    (void)self->m_0C1C;
//      globals: 0xA176A0
    (void)g_A176A0;
//      calls (guest VA order):
    sub_00642B30(); // 0x00642B30
    sub_00642870(); // 0x00642870

// ---- region L_00655272 (0x00655272, lift 3547-3548) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00655274 (0x00655274, lift 3549-3550) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0065527B (0x0065527B, lift 3551-3676) join
//      preds: L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
//      goto exits: L_006552A9, L_00655312, L_0065532E, L_0065534A, L_0065537F, L_006553B4, L_006553B6
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0xEC +0xF0 +0x890 +0x894 +0x898 +0xC3C +0xC78
    (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0890; (void)self->m_0894; (void)self->m_0898;
    (void)self->m_0C3C; (void)self->m_0C78;
//      calls (guest VA order):
    sub_0064BBF0(); // 0x0064BBF0
    DispatchListNodes(); // 0x00677210
    sub_0066EB40(); // 0x0066EB40
    sub_0066EC40(); // 0x0066EC40
    sub_0066ED70(); // 0x0066ED70
    sub_00671940(); // 0x00671940
    sub_00405B40(); // 0x00405B40
    sub_008C68A1(); // 0x008C68A1

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 3528 lines, 208 labels; @branches 192, @indirect 9.
// ABI: ret 0xC (3 stack dwords), 2 guest argument dword(s) beside the object.
// Frame: no prologue - this is a mid-body entry point; it runs on the frame of the caller-side path and returns through the shared epilogue.
// Family: one of the 20 entries into the shared car body that ends at 0x00655400 (same code, different entry states).
// First join/state head: L_00652F50 (lift line 44).
// Loop heads (labels with a back edge): 8: L_00652F50, L_00652F52, L_006531F7, L_0065367A, L_006538A4, L_006539A2, L_00654547, L_00654549
// Exit: 006553E7.
//
// @lift 00652F0C
// @this ebx
// @class clMakeCarBaseGiant
// @branches 192
// @indirect 9
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_00652F50 (0x00652F50): <- L_0065302B  [loop back: L_0065302B]
//   L_00652F52 (0x00652F52): <- L_0065302B  [loop back: L_0065302B]
//   L_00653079 (0x00653079): <- L_00652F6A, L_00653041, L_0065305E
//   L_0065315A (0x0065315A): <- L_00653079, L_006530C8, L_00653145
//   L_006531D5 (0x006531D5): <- L_006531AD, L_006531BB
//   L_006531F7 (0x006531F7): <- L_00653229  [loop back: L_00653229]
//   L_006532DA (0x006532DA): <- L_00653262, L_00653288, L_006532C2
//   L_006532E0 (0x006532E0): <- L_006531F7, L_00653262, L_00653288
//   L_00653331 (0x00653331): <- L_006532E0, L_006532F9, L_00653316
//   L_0065342B (0x0065342B): <- L_006533E1, L_0065341C
//   L_006534FA (0x006534FA): <- L_006534C5, L_006534E5
//   L_0065355B (0x0065355B): <- L_00653510, L_00653548
//   L_0065367A (0x0065367A): <- L_0065362B, L_00653765  [loop back: L_00653765]
//   L_006537BB (0x006537BB): <- L_00653733, L_00653781
//   L_006537F3 (0x006537F3): <- L_006537BB, L_006537E6
//   L_00653854 (0x00653854): <- L_006537F3, L_00653847
//   L_006538A4 (0x006538A4): <- L_00653865, L_006538CF  [loop back: L_006538CF]
//   L_00653917 (0x00653917): <- L_006538D7, L_006538FE
//   L_00653985 (0x00653985): <- L_0065395B, L_00653978
//   L_006539A2 (0x006539A2): <- L_006539AC  [loop back: L_006539AC]
//   L_006539CB (0x006539CB): <- L_0065367A, L_006536BC, L_006539C5
//   L_006539E5 (0x006539E5): <- L_006539A2, L_006539AC
//   L_00653BC5 (0x00653BC5): <- L_00653AE4, L_00653BB4
//   L_006543B7 (0x006543B7): <- L_00654293, L_00654397
//   L_00654547 (0x00654547): <- L_006545DC  [loop back: L_006545DC]
//   L_00654549 (0x00654549): <- L_006545DC  [loop back: L_006545DC]
//   L_0065465B (0x0065465B): <- L_00654549, L_006545F2
//   L_006548D5 (0x006548D5): <- L_00654863, L_006548A1, L_006548AB
//   L_00654B4A (0x00654B4A): <- L_0065493B, L_0065497C, L_00654A41
//   L_00654D32 (0x00654D32): <- L_006548D5, L_00654C6B
//   L_00654E6D (0x00654E6D): <- L_00654E37, L_00654E5C
//   L_00654F01 (0x00654F01): <- L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//   L_00655042 (0x00655042): <- L_00654F01, L_00654FA8
//   L_00655272 (0x00655272): <- L_00655235, L_00655250, L_0065525E
//   L_00655274 (0x00655274): <- L_00655235, L_00655250, L_0065525E
//   L_0065527B (0x0065527B): <- L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
// ===== loops (head, back edges, span of the loop region) ===================
//   L_00652F50 (0x00652F50): head line 44, back from L_0065302B, span 44-120
//   L_00652F52 (0x00652F52): head line 50, back from L_0065302B, span 50-120
//   L_006531F7 (0x006531F7): head line 367, back from L_00653229, span 367-389
//   L_0065367A (0x0065367A): head line 952, back from L_00653765, span 952-1082
//   L_006538A4 (0x006538A4): head line 1324, back from L_006538CF, span 1324-1353
//   L_006539A2 (0x006539A2): head line 1502, back from L_006539AC, span 1502-1509
//   L_00654547 (0x00654547): head line 2359, back from L_006545DC, span 2359-2404
//   L_00654549 (0x00654549): head line 2364, back from L_006545DC, span 2364-2404
uint32_t SharedCarBodyEntry_00652F0C(clMakeCarBaseGiant *self, ...)
{
    (void)self;
// ---- entry region (0x00652F0C, lift 1-43)
//      goto exits: L_00652F6A, L_0065302B
//      reconstructed below at the structural level.
//      @this ebx fields: +0x464
    (void)self->m_0464;
//      globals: 0xA176E0 0xA177D8
    (void)g_A176E0; (void)g_A177D8;
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C

// ---- region L_00652F50 (0x00652F50, lift 44-49) LOOP HEAD (back edge from L_0065302B)
//      preds: L_0065302B
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00652F52 (0x00652F52, lift 50-152) LOOP HEAD (back edge from L_0065302B)
//      preds: L_0065302B
//      goto exits: L_00652F50, L_00652F52, L_00653041, L_0065305E, L_00653079, L_006533D5
//      reconstructed below at the structural level.
//      globals: 0xEAED9C 0xEB8FA8
    (void)g_EAED9C; (void)g_EB8FA8;
//      calls (guest VA order):
    IsStateGateOpen(); // 0x0064B6E0

// ---- region L_00653079 (0x00653079, lift 153-288) join
//      preds: L_00652F6A, L_00653041, L_0065305E
//      goto exits: L_006530C8, L_006530FC, L_0065310F, L_0065312A, L_0065313B, L_00653145, L_00653158, L_0065315A
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C
    (void)self->m_009C;
//      globals: 0xA176D8 0xA177F0
    (void)g_A176D8; (void)g_A177F0;

// ---- region L_0065315A (0x0065315A, lift 289-346) join
//      preds: L_00653079, L_006530C8, L_00653145
//      goto exits: L_00653175, L_006531AD, L_006531BB, L_006531C9, L_006531D5, L_006531E1, L_006531E3, L_00653225, L_00653229
//      reconstructed below at the structural level.
//      indirect call site(s): 00653195
//      @this ebx fields: +0xCC
    (void)self->m_00CC;

// ---- region L_006531D5 (0x006531D5, lift 347-366) join
//      preds: L_006531AD, L_006531BB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0
    (void)g_A176D0;

// ---- region L_006531F7 (0x006531F7, lift 367-447) LOOP HEAD (back edge from L_00653229)
//      preds: L_00653229
//      goto exits: L_006531F7, L_00653262, L_00653288, L_006532B8, L_006532C2, L_006532CB, L_006532DA, L_006532E0
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0 0xA17738 0xA177E0
    (void)g_A176D0; (void)g_A17738; (void)g_A177E0;

// ---- region L_006532DA (0x006532DA, lift 448-449) join
//      preds: L_00653262, L_00653288, L_006532C2
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;

// ---- region L_006532E0 (0x006532E0, lift 450-474) join
//      preds: L_006531F7, L_00653262, L_00653288
//      goto exits: L_006532F9, L_00653316, L_00653331
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00653331 (0x00653331, lift 475-610) join
//      preds: L_006532E0, L_006532F9, L_00653316
//      goto exits: L_00653361, L_0065337C, L_00653389, L_0065338A, L_00653398, L_006533DD, L_006533E1, L_0065341C, L_00653429, L_0065342B, L_00653510
//      reconstructed below at the structural level.
//      @this ebx fields: +0x348 +0x41C +0x810
    (void)self->m_0348; (void)self->m_041C; (void)self->m_0810;
//      globals: 0xA17738
    (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420 x2

// ---- region L_0065342B (0x0065342B, lift 611-750) join
//      preds: L_006533E1, L_0065341C
//      goto exits: L_0065345C, L_00653460, L_00653487, L_0065349C, L_006534A0, L_006534BD, L_006534C3, L_006534C5, L_006534E5, L_006534F8, L_006534FA
//      reconstructed below at the structural level.
//      globals: 0xA17740 0xA177D8 0xA177F0 0xA180C0
    (void)g_A17740; (void)g_A177D8; (void)g_A177F0; (void)g_A180C0;

// ---- region L_006534FA (0x006534FA, lift 751-809) join
//      preds: L_006534C5, L_006534E5
//      goto exits: L_00653548, L_00653559, L_0065355B, L_00653571
//      reconstructed below at the structural level.
//      globals: 0xA177F0
    (void)g_A177F0;

// ---- region L_0065355B (0x0065355B, lift 810-951) join
//      preds: L_00653510, L_00653548
//      goto exits: L_006535AC, L_006535D4, L_0065360D, L_0065362B, L_0065364C, L_0065365B, L_0065367A, L_00653758
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x420
    (void)self->m_00CC; (void)self->m_0420;
//      globals: 0xA176D0 0xA17740 0xA17750 0xA17AD8 0xA17CE8 0xA17E00 0xA18780
    (void)g_A176D0; (void)g_A17740; (void)g_A17750; (void)g_A17AD8; (void)g_A17CE8; (void)g_A17E00; (void)g_A18780;

// ---- region L_0065367A (0x0065367A, lift 952-1161) join LOOP HEAD (back edge from L_00653765)
//      preds: L_0065362B, L_00653765
//      goto exits: L_0065367A, L_006536BC, L_006536FE, L_00653733, L_00653765, L_00653770, L_00653781, L_0065379E, L_006537AD, L_006537BB, L_006539C5, L_006539C9, L_006539CB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C
    (void)self->m_048C;
//      globals: 0xA18778
    (void)g_A18778;

// ---- region L_006537BB (0x006537BB, lift 1162-1199) join
//      preds: L_00653733, L_00653781
//      goto exits: L_006537E6, L_006537F3
//      reconstructed below at the structural level.
//      globals: 0xA177E0 0xA17F10
    (void)g_A177E0; (void)g_A17F10;

// ---- region L_006537F3 (0x006537F3, lift 1200-1253) join
//      preds: L_006537BB, L_006537E6
//      goto exits: L_00653847, L_00653854, L_006538D5
//      reconstructed below at the structural level.
//      globals: 0xA17AD8
    (void)g_A17AD8;

// ---- region L_00653854 (0x00653854, first insn 0x00653856, lift 1254-1323) join
//      preds: L_006537F3, L_00653847
//      goto exits: L_00653865, L_0065387E, L_0065388D, L_006538A4, L_006538BC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006538A4 (0x006538A4, first insn 0x006538A6, lift 1324-1412) join LOOP HEAD (back edge from L_006538CF)
//      preds: L_00653865, L_006538CF
//      goto exits: L_006538A4, L_006538CF, L_006538D7, L_006538FE, L_00653915, L_00653917
//      reconstructed below at the structural level.
//      globals: 0xA17CD8 0xA18708
    (void)g_A17CD8; (void)g_A18708;

// ---- region L_00653917 (0x00653917, lift 1413-1479) join
//      preds: L_006538D7, L_006538FE
//      goto exits: L_00653953, L_0065395B, L_00653978, L_00653985
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0xA177E0
    (void)g_A177E0;
//      calls (guest VA order):
    IndexToEntry(); // 0x006495A0 x3

// ---- region L_00653985 (0x00653985, lift 1480-1501) join
//      preds: L_0065395B, L_00653978
//      goto exits: L_006539AC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539A2 (0x006539A2, lift 1502-1541) LOOP HEAD (back edge from L_006539AC)
//      preds: L_006539AC
//      goto exits: L_006539A2, L_006539CB, L_006539E5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539CB (0x006539CB, lift 1542-1556) join
//      preds: L_0065367A, L_006536BC, L_006539C5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539E5 (0x006539E5, lift 1557-1770) join
//      preds: L_006539A2, L_006539AC
//      goto exits: L_00653A89, L_00653A8B, L_00653AE2, L_00653AE4, L_00653BB4, L_00653BC3, L_00653BC5
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x992374 0xA176E0 0xA17740 0xA17748 0xA177D8 0xA178D0 0xA17E10 0xA17EA8 0xA18790
    (void)g_94677C; (void)g_992374; (void)g_A176E0; (void)g_A17740; (void)g_A17748; (void)g_A177D8; (void)g_A178D0; (void)g_A17E10; (void)g_A17EA8; (void)g_A18790;
//      calls (guest VA order):
    sub_00655480(); // 0x00655480
    sub_00833030(); // 0x00833030 x2
    CipowThunk(); // 0x008F1C0C x3

// ---- region L_00653BC5 (0x00653BC5, lift 1771-2232) join
//      preds: L_00653AE4, L_00653BB4
//      goto exits: L_00653DED, L_00653EF1, L_00653EF3, L_00653F28, L_00653F2A, L_00653FA8, L_0065400E, L_00654010, L_00654045, L_00654047, L_006540C0, L_0065423C, L_00654243, L_00654258, L_00654285, L_00654293, L_00654395, L_00654397, L_006543B3, L_006543B7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xF8 +0x558 +0x810 +0x844 +0x89C +0xBE8 +0xC3C
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00F8; (void)self->m_0558; (void)self->m_0810; (void)self->m_0844;
    (void)self->m_089C; (void)self->m_0BE8; (void)self->m_0C3C;
//      globals: 0x625D90 0x98BCBC 0xA176A0 0xA17CD8 0xA17CE8 0xA18708 0xA90960
    (void)g_625D90; (void)g_98BCBC; (void)g_A176A0; (void)g_A17CD8; (void)g_A17CE8; (void)g_A18708; (void)g_A90960;
//      calls (guest VA order):
    sub_00837FE0(); // 0x00837FE0
    sub_005E3EB0(); // 0x005E3EB0 x4
    sub_00838050(); // 0x00838050
    sub_008380C0(); // 0x008380C0 x2
    sub_0040F9C0(); // 0x0040F9C0 x2
    sub_0040F960(); // 0x0040F960 x2
    DestroySequenceVector(); // 0x008C69E3
    sub_0061EE60(); // 0x0061EE60
    sub_00837CA0(); // 0x00837CA0
    sub_004188E0(); // 0x004188E0 x12
    sub_006499A0(); // 0x006499A0
    sub_0065FC90(); // 0x0065FC90

// ---- region L_006543B7 (0x006543B7, lift 2233-2358) join
//      preds: L_00654293, L_00654397
//      goto exits: L_006544E4, L_0065451E, L_006545DC, L_006545F2
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBEC
    (void)self->m_0BEC;
//      globals: 0xA177F0 0xA17840 0xA17A98
    (void)g_A177F0; (void)g_A17840; (void)g_A17A98;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0
    sub_008F1BFA(); // 0x008F1BFA x2

// ---- region L_00654547 (0x00654547, lift 2359-2363) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00654549 (0x00654549, lift 2364-2447) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      goto exits: L_00654547, L_00654549, L_0065465B
//      reconstructed below at the structural level.
//      @this ebx fields: +0x628 +0x62C +0x630 +0x634 +0x638 +0x63C
    (void)self->m_0628; (void)self->m_062C; (void)self->m_0630; (void)self->m_0634; (void)self->m_0638; (void)self->m_063C;
//      globals: 0xA176A0 0xA179A8
    (void)g_A176A0; (void)g_A179A8;
//      calls (guest VA order):
    Vec3Subtract(); // 0x00410140
    sub_0040F960(); // 0x0040F960

// ---- region L_0065465B (0x0065465B, lift 2448-2625) join
//      preds: L_00654549, L_006545F2
//      goto exits: L_00654738, L_00654763, L_0065477C, L_0065478D, L_006547A2, L_006547C0, L_006547CF, L_006547EE, L_00654861, L_00654863, L_0065488A, L_006548A1, L_006548AB, L_006548D5, L_006550C5
//      reconstructed below at the structural level.
//      indirect call site(s): 006547DD, 006547EC, 006547F5
//      @this ebx fields: +0x9C +0xEC +0xF0 +0x348 +0x844 +0xBF4
    (void)self->m_009C; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0348; (void)self->m_0844; (void)self->m_0BF4;
//      globals: 0xA17738 0xA17A68 0xA17DA4
    (void)g_A17738; (void)g_A17A68; (void)g_A17DA4;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0 x4
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_0076A420(); // 0x0076A420
    sub_0065E110(); // 0x0065E110

// ---- region L_006548D5 (0x006548D5, lift 2626-2780) join
//      preds: L_00654863, L_006548A1, L_006548AB
//      goto exits: L_0065493B, L_0065497C, L_00654A41, L_00654A9A, L_00654B4A, L_00654D32, L_00654EB8
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C +0xCC +0xFC +0x38C +0x48C +0x810
    (void)self->m_009C; (void)self->m_00CC; (void)self->m_00FC; (void)self->m_038C; (void)self->m_048C; (void)self->m_0810;
//      globals: 0x98CF10 0x99A784 0x9BE4A0 0xA17738
    (void)g_98CF10; (void)g_99A784; (void)g_9BE4A0; (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420
    sub_0076A1C0(); // 0x0076A1C0
    sub_00672660(); // 0x00672660
    sub_00833030(); // 0x00833030
    sub_00668C90(); // 0x00668C90
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    sub_008386E0(); // 0x008386E0 x2
    sub_00690940(); // 0x00690940 x2
    sub_0041D9C0(); // 0x0041D9C0
    sub_00837BC0(); // 0x00837BC0
    sub_008379F0(); // 0x008379F0
    sub_004122B0(); // 0x004122B0
    sub_00617C60(); // 0x00617C60

// ---- region L_00654B4A (0x00654B4A, lift 2781-2941) join
//      preds: L_0065493B, L_0065497C, L_00654A41
//      goto exits: L_00654BC7, L_00654BFD, L_00654C2B, L_00654C2D, L_00654C6B, L_00654D32
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x348 +0x810 +0xBE8
    (void)self->m_00CC; (void)self->m_0348; (void)self->m_0810; (void)self->m_0BE8;
//      globals: 0x992374 0x9BE4A0 0xA177E0 0xA18748 0xEAEEA8
    (void)g_992374; (void)g_9BE4A0; (void)g_A177E0; (void)g_A18748; (void)g_EAEEA8;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90
    sub_00412300(); // 0x00412300
    sub_008388D0(); // 0x008388D0
    ApplyIndexedValue(); // 0x0076B750
    sub_0065F250(); // 0x0065F250
    sub_00433D40(); // 0x00433D40
    sub_00433D20(); // 0x00433D20
    sub_0040F960(); // 0x0040F960

// ---- region L_00654D32 (0x00654D32, lift 2942-3061) join
//      preds: L_006548D5, L_00654C6B
//      goto exits: L_00654DED, L_00654E37, L_00654E5C, L_00654E6D, L_00654EA7
//      reconstructed below at the structural level.
//      indirect call site(s): 00654D3E
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x946774 0xA177E0
    (void)g_946774; (void)g_A177E0;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90 x6

// ---- region L_00654E6D (0x00654E6D, lift 3062-3122) join
//      preds: L_00654E37, L_00654E5C
//      goto exits: L_00654EF1, L_00654EFB, L_00654F01
//      reconstructed below at the structural level.
//      indirect call site(s): 00654EBF
//      globals: 0xA176A0 0xA17740 0xA17AE8
    (void)g_A176A0; (void)g_A17740; (void)g_A17AE8;

// ---- region L_00654F01 (0x00654F01, lift 3123-3204) join
//      preds: L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//      goto exits: L_00654F8F, L_00654FA8, L_00655029, L_00655042
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xFC +0x100
    (void)self->m_00CC; (void)self->m_00FC; (void)self->m_0100;
//      calls (guest VA order):
    sub_00658EB0(); // 0x00658EB0 x2
    sub_004188E0(); // 0x004188E0 x2
    sub_004C1920(); // 0x004C1920 x2
    sub_004C1B30(); // 0x004C1B30 x2
    sub_0041D9C0(); // 0x0041D9C0 x2

// ---- region L_00655042 (0x00655042, lift 3205-3398) join
//      preds: L_00654F01, L_00654FA8
//      goto exits: L_00655068, L_0065506B, L_0065508F, L_006550B0, L_006550B2, L_00655100, L_0065510A, L_0065513C, L_00655183, L_00655185, L_0065519A, L_006551B5, L_006551B7, L_006551CC, L_006551F6, L_00655206, L_00655221, L_00655223, L_00655235, L_00655250 ...
//      reconstructed below at the structural level.
//      indirect call site(s): 006550E4, 006550FE, 0065512E
//      @this ebx fields: +0xD0 +0x34C +0x810 +0x848 +0x85C +0x9E4 +0xC1C
    (void)self->m_00D0; (void)self->m_034C; (void)self->m_0810; (void)self->m_0848; (void)self->m_085C; (void)self->m_09E4;
    (void)self->m_0C1C;
//      globals: 0xA176A0
    (void)g_A176A0;
//      calls (guest VA order):
    sub_00642B30(); // 0x00642B30
    sub_00642870(); // 0x00642870

// ---- region L_00655272 (0x00655272, lift 3399-3400) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00655274 (0x00655274, lift 3401-3402) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0065527B (0x0065527B, lift 3403-3528) join
//      preds: L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
//      goto exits: L_006552A9, L_00655312, L_0065532E, L_0065534A, L_0065537F, L_006553B4, L_006553B6
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0xEC +0xF0 +0x890 +0x894 +0x898 +0xC3C +0xC78
    (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0890; (void)self->m_0894; (void)self->m_0898;
    (void)self->m_0C3C; (void)self->m_0C78;
//      calls (guest VA order):
    sub_0064BBF0(); // 0x0064BBF0
    DispatchListNodes(); // 0x00677210
    sub_0066EB40(); // 0x0066EB40
    sub_0066EC40(); // 0x0066EC40
    sub_0066ED70(); // 0x0066ED70
    sub_00671940(); // 0x00671940
    sub_00405B40(); // 0x00405B40
    sub_008C68A1(); // 0x008C68A1

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 3474 lines, 206 labels; @branches 189, @indirect 9.
// ABI: ret 0xC (3 stack dwords), 2 guest argument dword(s) beside the object.
// Frame: no prologue - this is a mid-body entry point; it runs on the frame of the caller-side path and returns through the shared epilogue.
// Family: one of the 20 entries into the shared car body that ends at 0x00655400 (same code, different entry states).
// First join/state head: L_00653079 (lift line 99).
// Loop heads (labels with a back edge): 6: L_006531F7, L_0065367A, L_006538A4, L_006539A2, L_00654547, L_00654549
// Exit: 006553E7.
//
// @lift 00652F50
// @this ebx
// @class clMakeCarBaseGiant
// @branches 189
// @indirect 9
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_00653079 (0x00653079): <- L_00652F52, L_00653041, L_0065305E
//   L_0065315A (0x0065315A): <- L_00653079, L_006530C8, L_00653145
//   L_006531D5 (0x006531D5): <- L_006531AD, L_006531BB
//   L_006531F7 (0x006531F7): <- L_00653229  [loop back: L_00653229]
//   L_006532DA (0x006532DA): <- L_00653262, L_00653288, L_006532C2
//   L_006532E0 (0x006532E0): <- L_006531F7, L_00653262, L_00653288
//   L_00653331 (0x00653331): <- L_006532E0, L_006532F9, L_00653316
//   L_0065342B (0x0065342B): <- L_006533E1, L_0065341C
//   L_006534FA (0x006534FA): <- L_006534C5, L_006534E5
//   L_0065355B (0x0065355B): <- L_00653510, L_00653548
//   L_0065367A (0x0065367A): <- L_0065362B, L_00653765  [loop back: L_00653765]
//   L_006537BB (0x006537BB): <- L_00653733, L_00653781
//   L_006537F3 (0x006537F3): <- L_006537BB, L_006537E6
//   L_00653854 (0x00653854): <- L_006537F3, L_00653847
//   L_006538A4 (0x006538A4): <- L_00653865, L_006538CF  [loop back: L_006538CF]
//   L_00653917 (0x00653917): <- L_006538D7, L_006538FE
//   L_00653985 (0x00653985): <- L_0065395B, L_00653978
//   L_006539A2 (0x006539A2): <- L_006539AC  [loop back: L_006539AC]
//   L_006539CB (0x006539CB): <- L_0065367A, L_006536BC, L_006539C5
//   L_006539E5 (0x006539E5): <- L_006539A2, L_006539AC
//   L_00653BC5 (0x00653BC5): <- L_00653AE4, L_00653BB4
//   L_006543B7 (0x006543B7): <- L_00654293, L_00654397
//   L_00654547 (0x00654547): <- L_006545DC  [loop back: L_006545DC]
//   L_00654549 (0x00654549): <- L_006545DC  [loop back: L_006545DC]
//   L_0065465B (0x0065465B): <- L_00654549, L_006545F2
//   L_006548D5 (0x006548D5): <- L_00654863, L_006548A1, L_006548AB
//   L_00654B4A (0x00654B4A): <- L_0065493B, L_0065497C, L_00654A41
//   L_00654D32 (0x00654D32): <- L_006548D5, L_00654C6B
//   L_00654E6D (0x00654E6D): <- L_00654E37, L_00654E5C
//   L_00654F01 (0x00654F01): <- L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//   L_00655042 (0x00655042): <- L_00654F01, L_00654FA8
//   L_00655272 (0x00655272): <- L_00655235, L_00655250, L_0065525E
//   L_00655274 (0x00655274): <- L_00655235, L_00655250, L_0065525E
//   L_0065527B (0x0065527B): <- L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
// ===== loops (head, back edges, span of the loop region) ===================
//   L_006531F7 (0x006531F7): head line 313, back from L_00653229, span 313-335
//   L_0065367A (0x0065367A): head line 898, back from L_00653765, span 898-1028
//   L_006538A4 (0x006538A4): head line 1270, back from L_006538CF, span 1270-1299
//   L_006539A2 (0x006539A2): head line 1448, back from L_006539AC, span 1448-1455
//   L_00654547 (0x00654547): head line 2305, back from L_006545DC, span 2305-2350
//   L_00654549 (0x00654549): head line 2310, back from L_006545DC, span 2310-2350
uint32_t SharedCarBodyEntry_00652F50(clMakeCarBaseGiant *self, ...)
{
    (void)self;
// ---- entry region (0x00652F50, lift 1-98)
//      goto exits: L_00653041, L_0065305E, L_00653079, L_006533D5
//      reconstructed below at the structural level.
//      globals: 0xEAED9C 0xEB8FA8
    (void)g_EAED9C; (void)g_EB8FA8;
//      calls (guest VA order):
    IsStateGateOpen(); // 0x0064B6E0

// ---- region L_00653079 (0x00653079, lift 99-234) join
//      preds: L_00652F52, L_00653041, L_0065305E
//      goto exits: L_006530C8, L_006530FC, L_0065310F, L_0065312A, L_0065313B, L_00653145, L_00653158, L_0065315A
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C
    (void)self->m_009C;
//      globals: 0xA176D8 0xA177F0
    (void)g_A176D8; (void)g_A177F0;

// ---- region L_0065315A (0x0065315A, lift 235-292) join
//      preds: L_00653079, L_006530C8, L_00653145
//      goto exits: L_00653175, L_006531AD, L_006531BB, L_006531C9, L_006531D5, L_006531E1, L_006531E3, L_00653225, L_00653229
//      reconstructed below at the structural level.
//      indirect call site(s): 00653195
//      @this ebx fields: +0xCC
    (void)self->m_00CC;

// ---- region L_006531D5 (0x006531D5, lift 293-312) join
//      preds: L_006531AD, L_006531BB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0
    (void)g_A176D0;

// ---- region L_006531F7 (0x006531F7, lift 313-393) LOOP HEAD (back edge from L_00653229)
//      preds: L_00653229
//      goto exits: L_006531F7, L_00653262, L_00653288, L_006532B8, L_006532C2, L_006532CB, L_006532DA, L_006532E0
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0 0xA17738 0xA177E0
    (void)g_A176D0; (void)g_A17738; (void)g_A177E0;

// ---- region L_006532DA (0x006532DA, lift 394-395) join
//      preds: L_00653262, L_00653288, L_006532C2
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;

// ---- region L_006532E0 (0x006532E0, lift 396-420) join
//      preds: L_006531F7, L_00653262, L_00653288
//      goto exits: L_006532F9, L_00653316, L_00653331
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00653331 (0x00653331, lift 421-556) join
//      preds: L_006532E0, L_006532F9, L_00653316
//      goto exits: L_00653361, L_0065337C, L_00653389, L_0065338A, L_00653398, L_006533DD, L_006533E1, L_0065341C, L_00653429, L_0065342B, L_00653510
//      reconstructed below at the structural level.
//      @this ebx fields: +0x348 +0x41C +0x810
    (void)self->m_0348; (void)self->m_041C; (void)self->m_0810;
//      globals: 0xA17738
    (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420 x2

// ---- region L_0065342B (0x0065342B, lift 557-696) join
//      preds: L_006533E1, L_0065341C
//      goto exits: L_0065345C, L_00653460, L_00653487, L_0065349C, L_006534A0, L_006534BD, L_006534C3, L_006534C5, L_006534E5, L_006534F8, L_006534FA
//      reconstructed below at the structural level.
//      globals: 0xA17740 0xA177D8 0xA177F0 0xA180C0
    (void)g_A17740; (void)g_A177D8; (void)g_A177F0; (void)g_A180C0;

// ---- region L_006534FA (0x006534FA, lift 697-755) join
//      preds: L_006534C5, L_006534E5
//      goto exits: L_00653548, L_00653559, L_0065355B, L_00653571
//      reconstructed below at the structural level.
//      globals: 0xA177F0
    (void)g_A177F0;

// ---- region L_0065355B (0x0065355B, lift 756-897) join
//      preds: L_00653510, L_00653548
//      goto exits: L_006535AC, L_006535D4, L_0065360D, L_0065362B, L_0065364C, L_0065365B, L_0065367A, L_00653758
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x420
    (void)self->m_00CC; (void)self->m_0420;
//      globals: 0xA176D0 0xA17740 0xA17750 0xA17AD8 0xA17CE8 0xA17E00 0xA18780
    (void)g_A176D0; (void)g_A17740; (void)g_A17750; (void)g_A17AD8; (void)g_A17CE8; (void)g_A17E00; (void)g_A18780;

// ---- region L_0065367A (0x0065367A, lift 898-1107) join LOOP HEAD (back edge from L_00653765)
//      preds: L_0065362B, L_00653765
//      goto exits: L_0065367A, L_006536BC, L_006536FE, L_00653733, L_00653765, L_00653770, L_00653781, L_0065379E, L_006537AD, L_006537BB, L_006539C5, L_006539C9, L_006539CB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C
    (void)self->m_048C;
//      globals: 0xA18778
    (void)g_A18778;

// ---- region L_006537BB (0x006537BB, lift 1108-1145) join
//      preds: L_00653733, L_00653781
//      goto exits: L_006537E6, L_006537F3
//      reconstructed below at the structural level.
//      globals: 0xA177E0 0xA17F10
    (void)g_A177E0; (void)g_A17F10;

// ---- region L_006537F3 (0x006537F3, lift 1146-1199) join
//      preds: L_006537BB, L_006537E6
//      goto exits: L_00653847, L_00653854, L_006538D5
//      reconstructed below at the structural level.
//      globals: 0xA17AD8
    (void)g_A17AD8;

// ---- region L_00653854 (0x00653854, first insn 0x00653856, lift 1200-1269) join
//      preds: L_006537F3, L_00653847
//      goto exits: L_00653865, L_0065387E, L_0065388D, L_006538A4, L_006538BC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006538A4 (0x006538A4, first insn 0x006538A6, lift 1270-1358) join LOOP HEAD (back edge from L_006538CF)
//      preds: L_00653865, L_006538CF
//      goto exits: L_006538A4, L_006538CF, L_006538D7, L_006538FE, L_00653915, L_00653917
//      reconstructed below at the structural level.
//      globals: 0xA17CD8 0xA18708
    (void)g_A17CD8; (void)g_A18708;

// ---- region L_00653917 (0x00653917, lift 1359-1425) join
//      preds: L_006538D7, L_006538FE
//      goto exits: L_00653953, L_0065395B, L_00653978, L_00653985
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0xA177E0
    (void)g_A177E0;
//      calls (guest VA order):
    IndexToEntry(); // 0x006495A0 x3

// ---- region L_00653985 (0x00653985, lift 1426-1447) join
//      preds: L_0065395B, L_00653978
//      goto exits: L_006539AC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539A2 (0x006539A2, lift 1448-1487) LOOP HEAD (back edge from L_006539AC)
//      preds: L_006539AC
//      goto exits: L_006539A2, L_006539CB, L_006539E5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539CB (0x006539CB, lift 1488-1502) join
//      preds: L_0065367A, L_006536BC, L_006539C5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539E5 (0x006539E5, lift 1503-1716) join
//      preds: L_006539A2, L_006539AC
//      goto exits: L_00653A89, L_00653A8B, L_00653AE2, L_00653AE4, L_00653BB4, L_00653BC3, L_00653BC5
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x992374 0xA176E0 0xA17740 0xA17748 0xA177D8 0xA178D0 0xA17E10 0xA17EA8 0xA18790
    (void)g_94677C; (void)g_992374; (void)g_A176E0; (void)g_A17740; (void)g_A17748; (void)g_A177D8; (void)g_A178D0; (void)g_A17E10; (void)g_A17EA8; (void)g_A18790;
//      calls (guest VA order):
    sub_00655480(); // 0x00655480
    sub_00833030(); // 0x00833030 x2
    CipowThunk(); // 0x008F1C0C x3

// ---- region L_00653BC5 (0x00653BC5, lift 1717-2178) join
//      preds: L_00653AE4, L_00653BB4
//      goto exits: L_00653DED, L_00653EF1, L_00653EF3, L_00653F28, L_00653F2A, L_00653FA8, L_0065400E, L_00654010, L_00654045, L_00654047, L_006540C0, L_0065423C, L_00654243, L_00654258, L_00654285, L_00654293, L_00654395, L_00654397, L_006543B3, L_006543B7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xF8 +0x558 +0x810 +0x844 +0x89C +0xBE8 +0xC3C
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00F8; (void)self->m_0558; (void)self->m_0810; (void)self->m_0844;
    (void)self->m_089C; (void)self->m_0BE8; (void)self->m_0C3C;
//      globals: 0x625D90 0x98BCBC 0xA176A0 0xA17CD8 0xA17CE8 0xA18708 0xA90960
    (void)g_625D90; (void)g_98BCBC; (void)g_A176A0; (void)g_A17CD8; (void)g_A17CE8; (void)g_A18708; (void)g_A90960;
//      calls (guest VA order):
    sub_00837FE0(); // 0x00837FE0
    sub_005E3EB0(); // 0x005E3EB0 x4
    sub_00838050(); // 0x00838050
    sub_008380C0(); // 0x008380C0 x2
    sub_0040F9C0(); // 0x0040F9C0 x2
    sub_0040F960(); // 0x0040F960 x2
    DestroySequenceVector(); // 0x008C69E3
    sub_0061EE60(); // 0x0061EE60
    sub_00837CA0(); // 0x00837CA0
    sub_004188E0(); // 0x004188E0 x12
    sub_006499A0(); // 0x006499A0
    sub_0065FC90(); // 0x0065FC90

// ---- region L_006543B7 (0x006543B7, lift 2179-2304) join
//      preds: L_00654293, L_00654397
//      goto exits: L_006544E4, L_0065451E, L_006545DC, L_006545F2
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBEC
    (void)self->m_0BEC;
//      globals: 0xA177F0 0xA17840 0xA17A98
    (void)g_A177F0; (void)g_A17840; (void)g_A17A98;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0
    sub_008F1BFA(); // 0x008F1BFA x2

// ---- region L_00654547 (0x00654547, lift 2305-2309) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00654549 (0x00654549, lift 2310-2393) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      goto exits: L_00654547, L_00654549, L_0065465B
//      reconstructed below at the structural level.
//      @this ebx fields: +0x628 +0x62C +0x630 +0x634 +0x638 +0x63C
    (void)self->m_0628; (void)self->m_062C; (void)self->m_0630; (void)self->m_0634; (void)self->m_0638; (void)self->m_063C;
//      globals: 0xA176A0 0xA179A8
    (void)g_A176A0; (void)g_A179A8;
//      calls (guest VA order):
    Vec3Subtract(); // 0x00410140
    sub_0040F960(); // 0x0040F960

// ---- region L_0065465B (0x0065465B, lift 2394-2571) join
//      preds: L_00654549, L_006545F2
//      goto exits: L_00654738, L_00654763, L_0065477C, L_0065478D, L_006547A2, L_006547C0, L_006547CF, L_006547EE, L_00654861, L_00654863, L_0065488A, L_006548A1, L_006548AB, L_006548D5, L_006550C5
//      reconstructed below at the structural level.
//      indirect call site(s): 006547DD, 006547EC, 006547F5
//      @this ebx fields: +0x9C +0xEC +0xF0 +0x348 +0x844 +0xBF4
    (void)self->m_009C; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0348; (void)self->m_0844; (void)self->m_0BF4;
//      globals: 0xA17738 0xA17A68 0xA17DA4
    (void)g_A17738; (void)g_A17A68; (void)g_A17DA4;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0 x4
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_0076A420(); // 0x0076A420
    sub_0065E110(); // 0x0065E110

// ---- region L_006548D5 (0x006548D5, lift 2572-2726) join
//      preds: L_00654863, L_006548A1, L_006548AB
//      goto exits: L_0065493B, L_0065497C, L_00654A41, L_00654A9A, L_00654B4A, L_00654D32, L_00654EB8
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C +0xCC +0xFC +0x38C +0x48C +0x810
    (void)self->m_009C; (void)self->m_00CC; (void)self->m_00FC; (void)self->m_038C; (void)self->m_048C; (void)self->m_0810;
//      globals: 0x98CF10 0x99A784 0x9BE4A0 0xA17738
    (void)g_98CF10; (void)g_99A784; (void)g_9BE4A0; (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420
    sub_0076A1C0(); // 0x0076A1C0
    sub_00672660(); // 0x00672660
    sub_00833030(); // 0x00833030
    sub_00668C90(); // 0x00668C90
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    sub_008386E0(); // 0x008386E0 x2
    sub_00690940(); // 0x00690940 x2
    sub_0041D9C0(); // 0x0041D9C0
    sub_00837BC0(); // 0x00837BC0
    sub_008379F0(); // 0x008379F0
    sub_004122B0(); // 0x004122B0
    sub_00617C60(); // 0x00617C60

// ---- region L_00654B4A (0x00654B4A, lift 2727-2887) join
//      preds: L_0065493B, L_0065497C, L_00654A41
//      goto exits: L_00654BC7, L_00654BFD, L_00654C2B, L_00654C2D, L_00654C6B, L_00654D32
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x348 +0x810 +0xBE8
    (void)self->m_00CC; (void)self->m_0348; (void)self->m_0810; (void)self->m_0BE8;
//      globals: 0x992374 0x9BE4A0 0xA177E0 0xA18748 0xEAEEA8
    (void)g_992374; (void)g_9BE4A0; (void)g_A177E0; (void)g_A18748; (void)g_EAEEA8;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90
    sub_00412300(); // 0x00412300
    sub_008388D0(); // 0x008388D0
    ApplyIndexedValue(); // 0x0076B750
    sub_0065F250(); // 0x0065F250
    sub_00433D40(); // 0x00433D40
    sub_00433D20(); // 0x00433D20
    sub_0040F960(); // 0x0040F960

// ---- region L_00654D32 (0x00654D32, lift 2888-3007) join
//      preds: L_006548D5, L_00654C6B
//      goto exits: L_00654DED, L_00654E37, L_00654E5C, L_00654E6D, L_00654EA7
//      reconstructed below at the structural level.
//      indirect call site(s): 00654D3E
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x946774 0xA177E0
    (void)g_946774; (void)g_A177E0;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90 x6

// ---- region L_00654E6D (0x00654E6D, lift 3008-3068) join
//      preds: L_00654E37, L_00654E5C
//      goto exits: L_00654EF1, L_00654EFB, L_00654F01
//      reconstructed below at the structural level.
//      indirect call site(s): 00654EBF
//      globals: 0xA176A0 0xA17740 0xA17AE8
    (void)g_A176A0; (void)g_A17740; (void)g_A17AE8;

// ---- region L_00654F01 (0x00654F01, lift 3069-3150) join
//      preds: L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//      goto exits: L_00654F8F, L_00654FA8, L_00655029, L_00655042
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xFC +0x100
    (void)self->m_00CC; (void)self->m_00FC; (void)self->m_0100;
//      calls (guest VA order):
    sub_00658EB0(); // 0x00658EB0 x2
    sub_004188E0(); // 0x004188E0 x2
    sub_004C1920(); // 0x004C1920 x2
    sub_004C1B30(); // 0x004C1B30 x2
    sub_0041D9C0(); // 0x0041D9C0 x2

// ---- region L_00655042 (0x00655042, lift 3151-3344) join
//      preds: L_00654F01, L_00654FA8
//      goto exits: L_00655068, L_0065506B, L_0065508F, L_006550B0, L_006550B2, L_00655100, L_0065510A, L_0065513C, L_00655183, L_00655185, L_0065519A, L_006551B5, L_006551B7, L_006551CC, L_006551F6, L_00655206, L_00655221, L_00655223, L_00655235, L_00655250 ...
//      reconstructed below at the structural level.
//      indirect call site(s): 006550E4, 006550FE, 0065512E
//      @this ebx fields: +0xD0 +0x34C +0x810 +0x848 +0x85C +0x9E4 +0xC1C
    (void)self->m_00D0; (void)self->m_034C; (void)self->m_0810; (void)self->m_0848; (void)self->m_085C; (void)self->m_09E4;
    (void)self->m_0C1C;
//      globals: 0xA176A0
    (void)g_A176A0;
//      calls (guest VA order):
    sub_00642B30(); // 0x00642B30
    sub_00642870(); // 0x00642870

// ---- region L_00655272 (0x00655272, lift 3345-3346) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00655274 (0x00655274, lift 3347-3348) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0065527B (0x0065527B, lift 3349-3474) join
//      preds: L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
//      goto exits: L_006552A9, L_00655312, L_0065532E, L_0065534A, L_0065537F, L_006553B4, L_006553B6
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0xEC +0xF0 +0x890 +0x894 +0x898 +0xC3C +0xC78
    (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0890; (void)self->m_0894; (void)self->m_0898;
    (void)self->m_0C3C; (void)self->m_0C78;
//      calls (guest VA order):
    sub_0064BBF0(); // 0x0064BBF0
    DispatchListNodes(); // 0x00677210
    sub_0066EB40(); // 0x0066EB40
    sub_0066EC40(); // 0x0066EC40
    sub_0066ED70(); // 0x0066ED70
    sub_00671940(); // 0x00671940
    sub_00405B40(); // 0x00405B40
    sub_008C68A1(); // 0x008C68A1

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 3458 lines, 204 labels; @branches 189, @indirect 9.
// ABI: ret 0xC (3 stack dwords), 2 guest argument dword(s) beside the object.
// Frame: no prologue - this is a mid-body entry point; it runs on the frame of the caller-side path and returns through the shared epilogue.
// Family: one of the 20 entries into the shared car body that ends at 0x00655400 (same code, different entry states).
// First join/state head: L_00653079 (lift line 83).
// Loop heads (labels with a back edge): 6: L_006531F7, L_0065367A, L_006538A4, L_006539A2, L_00654547, L_00654549
// Exit: 006553E7.
//
// @lift 00652F6A
// @this ebx
// @class clMakeCarBaseGiant
// @branches 189
// @indirect 9
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_00653079 (0x00653079): <- L_00653041, L_0065305E
//   L_0065315A (0x0065315A): <- L_00653079, L_006530C8, L_00653145
//   L_006531D5 (0x006531D5): <- L_006531AD, L_006531BB
//   L_006531F7 (0x006531F7): <- L_00653229  [loop back: L_00653229]
//   L_006532DA (0x006532DA): <- L_00653262, L_00653288, L_006532C2
//   L_006532E0 (0x006532E0): <- L_006531F7, L_00653262, L_00653288
//   L_00653331 (0x00653331): <- L_006532E0, L_006532F9, L_00653316
//   L_0065342B (0x0065342B): <- L_006533E1, L_0065341C
//   L_006534FA (0x006534FA): <- L_006534C5, L_006534E5
//   L_0065355B (0x0065355B): <- L_00653510, L_00653548
//   L_0065367A (0x0065367A): <- L_0065362B, L_00653765  [loop back: L_00653765]
//   L_006537BB (0x006537BB): <- L_00653733, L_00653781
//   L_006537F3 (0x006537F3): <- L_006537BB, L_006537E6
//   L_00653854 (0x00653854): <- L_006537F3, L_00653847
//   L_006538A4 (0x006538A4): <- L_00653865, L_006538CF  [loop back: L_006538CF]
//   L_00653917 (0x00653917): <- L_006538D7, L_006538FE
//   L_00653985 (0x00653985): <- L_0065395B, L_00653978
//   L_006539A2 (0x006539A2): <- L_006539AC  [loop back: L_006539AC]
//   L_006539CB (0x006539CB): <- L_0065367A, L_006536BC, L_006539C5
//   L_006539E5 (0x006539E5): <- L_006539A2, L_006539AC
//   L_00653BC5 (0x00653BC5): <- L_00653AE4, L_00653BB4
//   L_006543B7 (0x006543B7): <- L_00654293, L_00654397
//   L_00654547 (0x00654547): <- L_006545DC  [loop back: L_006545DC]
//   L_00654549 (0x00654549): <- L_006545DC  [loop back: L_006545DC]
//   L_0065465B (0x0065465B): <- L_00654549, L_006545F2
//   L_006548D5 (0x006548D5): <- L_00654863, L_006548A1, L_006548AB
//   L_00654B4A (0x00654B4A): <- L_0065493B, L_0065497C, L_00654A41
//   L_00654D32 (0x00654D32): <- L_006548D5, L_00654C6B
//   L_00654E6D (0x00654E6D): <- L_00654E37, L_00654E5C
//   L_00654F01 (0x00654F01): <- L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//   L_00655042 (0x00655042): <- L_00654F01, L_00654FA8
//   L_00655272 (0x00655272): <- L_00655235, L_00655250, L_0065525E
//   L_00655274 (0x00655274): <- L_00655235, L_00655250, L_0065525E
//   L_0065527B (0x0065527B): <- L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
// ===== loops (head, back edges, span of the loop region) ===================
//   L_006531F7 (0x006531F7): head line 297, back from L_00653229, span 297-319
//   L_0065367A (0x0065367A): head line 882, back from L_00653765, span 882-1012
//   L_006538A4 (0x006538A4): head line 1254, back from L_006538CF, span 1254-1283
//   L_006539A2 (0x006539A2): head line 1432, back from L_006539AC, span 1432-1439
//   L_00654547 (0x00654547): head line 2289, back from L_006545DC, span 2289-2334
//   L_00654549 (0x00654549): head line 2294, back from L_006545DC, span 2294-2334
uint32_t SharedCarBodyEntry_00652F6A(clMakeCarBaseGiant *self, ...)
{
    (void)self;
// ---- entry region (0x00652F6A, lift 1-82)
//      goto exits: L_00653041, L_0065305E, L_00653079, L_006533D5
//      reconstructed below at the structural level.
//      globals: 0xEAED9C 0xEB8FA8
    (void)g_EAED9C; (void)g_EB8FA8;
//      calls (guest VA order):
    IsStateGateOpen(); // 0x0064B6E0

// ---- region L_00653079 (0x00653079, lift 83-218) join
//      preds: L_00653041, L_0065305E
//      goto exits: L_006530C8, L_006530FC, L_0065310F, L_0065312A, L_0065313B, L_00653145, L_00653158, L_0065315A
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C
    (void)self->m_009C;
//      globals: 0xA176D8 0xA177F0
    (void)g_A176D8; (void)g_A177F0;

// ---- region L_0065315A (0x0065315A, lift 219-276) join
//      preds: L_00653079, L_006530C8, L_00653145
//      goto exits: L_00653175, L_006531AD, L_006531BB, L_006531C9, L_006531D5, L_006531E1, L_006531E3, L_00653225, L_00653229
//      reconstructed below at the structural level.
//      indirect call site(s): 00653195
//      @this ebx fields: +0xCC
    (void)self->m_00CC;

// ---- region L_006531D5 (0x006531D5, lift 277-296) join
//      preds: L_006531AD, L_006531BB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0
    (void)g_A176D0;

// ---- region L_006531F7 (0x006531F7, lift 297-377) LOOP HEAD (back edge from L_00653229)
//      preds: L_00653229
//      goto exits: L_006531F7, L_00653262, L_00653288, L_006532B8, L_006532C2, L_006532CB, L_006532DA, L_006532E0
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;
//      globals: 0xA176D0 0xA17738 0xA177E0
    (void)g_A176D0; (void)g_A17738; (void)g_A177E0;

// ---- region L_006532DA (0x006532DA, lift 378-379) join
//      preds: L_00653262, L_00653288, L_006532C2
//      reconstructed below at the structural level.
//      @this ebx fields: +0x45C
    (void)self->m_045C;

// ---- region L_006532E0 (0x006532E0, lift 380-404) join
//      preds: L_006531F7, L_00653262, L_00653288
//      goto exits: L_006532F9, L_00653316, L_00653331
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00653331 (0x00653331, lift 405-540) join
//      preds: L_006532E0, L_006532F9, L_00653316
//      goto exits: L_00653361, L_0065337C, L_00653389, L_0065338A, L_00653398, L_006533DD, L_006533E1, L_0065341C, L_00653429, L_0065342B, L_00653510
//      reconstructed below at the structural level.
//      @this ebx fields: +0x348 +0x41C +0x810
    (void)self->m_0348; (void)self->m_041C; (void)self->m_0810;
//      globals: 0xA17738
    (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420 x2

// ---- region L_0065342B (0x0065342B, lift 541-680) join
//      preds: L_006533E1, L_0065341C
//      goto exits: L_0065345C, L_00653460, L_00653487, L_0065349C, L_006534A0, L_006534BD, L_006534C3, L_006534C5, L_006534E5, L_006534F8, L_006534FA
//      reconstructed below at the structural level.
//      globals: 0xA17740 0xA177D8 0xA177F0 0xA180C0
    (void)g_A17740; (void)g_A177D8; (void)g_A177F0; (void)g_A180C0;

// ---- region L_006534FA (0x006534FA, lift 681-739) join
//      preds: L_006534C5, L_006534E5
//      goto exits: L_00653548, L_00653559, L_0065355B, L_00653571
//      reconstructed below at the structural level.
//      globals: 0xA177F0
    (void)g_A177F0;

// ---- region L_0065355B (0x0065355B, lift 740-881) join
//      preds: L_00653510, L_00653548
//      goto exits: L_006535AC, L_006535D4, L_0065360D, L_0065362B, L_0065364C, L_0065365B, L_0065367A, L_00653758
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x420
    (void)self->m_00CC; (void)self->m_0420;
//      globals: 0xA176D0 0xA17740 0xA17750 0xA17AD8 0xA17CE8 0xA17E00 0xA18780
    (void)g_A176D0; (void)g_A17740; (void)g_A17750; (void)g_A17AD8; (void)g_A17CE8; (void)g_A17E00; (void)g_A18780;

// ---- region L_0065367A (0x0065367A, lift 882-1091) join LOOP HEAD (back edge from L_00653765)
//      preds: L_0065362B, L_00653765
//      goto exits: L_0065367A, L_006536BC, L_006536FE, L_00653733, L_00653765, L_00653770, L_00653781, L_0065379E, L_006537AD, L_006537BB, L_006539C5, L_006539C9, L_006539CB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C
    (void)self->m_048C;
//      globals: 0xA18778
    (void)g_A18778;

// ---- region L_006537BB (0x006537BB, lift 1092-1129) join
//      preds: L_00653733, L_00653781
//      goto exits: L_006537E6, L_006537F3
//      reconstructed below at the structural level.
//      globals: 0xA177E0 0xA17F10
    (void)g_A177E0; (void)g_A17F10;

// ---- region L_006537F3 (0x006537F3, lift 1130-1183) join
//      preds: L_006537BB, L_006537E6
//      goto exits: L_00653847, L_00653854, L_006538D5
//      reconstructed below at the structural level.
//      globals: 0xA17AD8
    (void)g_A17AD8;

// ---- region L_00653854 (0x00653854, first insn 0x00653856, lift 1184-1253) join
//      preds: L_006537F3, L_00653847
//      goto exits: L_00653865, L_0065387E, L_0065388D, L_006538A4, L_006538BC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006538A4 (0x006538A4, first insn 0x006538A6, lift 1254-1342) join LOOP HEAD (back edge from L_006538CF)
//      preds: L_00653865, L_006538CF
//      goto exits: L_006538A4, L_006538CF, L_006538D7, L_006538FE, L_00653915, L_00653917
//      reconstructed below at the structural level.
//      globals: 0xA17CD8 0xA18708
    (void)g_A17CD8; (void)g_A18708;

// ---- region L_00653917 (0x00653917, lift 1343-1409) join
//      preds: L_006538D7, L_006538FE
//      goto exits: L_00653953, L_0065395B, L_00653978, L_00653985
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0xA177E0
    (void)g_A177E0;
//      calls (guest VA order):
    IndexToEntry(); // 0x006495A0 x3

// ---- region L_00653985 (0x00653985, lift 1410-1431) join
//      preds: L_0065395B, L_00653978
//      goto exits: L_006539AC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539A2 (0x006539A2, lift 1432-1471) LOOP HEAD (back edge from L_006539AC)
//      preds: L_006539AC
//      goto exits: L_006539A2, L_006539CB, L_006539E5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539CB (0x006539CB, lift 1472-1486) join
//      preds: L_0065367A, L_006536BC, L_006539C5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539E5 (0x006539E5, lift 1487-1700) join
//      preds: L_006539A2, L_006539AC
//      goto exits: L_00653A89, L_00653A8B, L_00653AE2, L_00653AE4, L_00653BB4, L_00653BC3, L_00653BC5
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x992374 0xA176E0 0xA17740 0xA17748 0xA177D8 0xA178D0 0xA17E10 0xA17EA8 0xA18790
    (void)g_94677C; (void)g_992374; (void)g_A176E0; (void)g_A17740; (void)g_A17748; (void)g_A177D8; (void)g_A178D0; (void)g_A17E10; (void)g_A17EA8; (void)g_A18790;
//      calls (guest VA order):
    sub_00655480(); // 0x00655480
    sub_00833030(); // 0x00833030 x2
    CipowThunk(); // 0x008F1C0C x3

// ---- region L_00653BC5 (0x00653BC5, lift 1701-2162) join
//      preds: L_00653AE4, L_00653BB4
//      goto exits: L_00653DED, L_00653EF1, L_00653EF3, L_00653F28, L_00653F2A, L_00653FA8, L_0065400E, L_00654010, L_00654045, L_00654047, L_006540C0, L_0065423C, L_00654243, L_00654258, L_00654285, L_00654293, L_00654395, L_00654397, L_006543B3, L_006543B7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xF8 +0x558 +0x810 +0x844 +0x89C +0xBE8 +0xC3C
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00F8; (void)self->m_0558; (void)self->m_0810; (void)self->m_0844;
    (void)self->m_089C; (void)self->m_0BE8; (void)self->m_0C3C;
//      globals: 0x625D90 0x98BCBC 0xA176A0 0xA17CD8 0xA17CE8 0xA18708 0xA90960
    (void)g_625D90; (void)g_98BCBC; (void)g_A176A0; (void)g_A17CD8; (void)g_A17CE8; (void)g_A18708; (void)g_A90960;
//      calls (guest VA order):
    sub_00837FE0(); // 0x00837FE0
    sub_005E3EB0(); // 0x005E3EB0 x4
    sub_00838050(); // 0x00838050
    sub_008380C0(); // 0x008380C0 x2
    sub_0040F9C0(); // 0x0040F9C0 x2
    sub_0040F960(); // 0x0040F960 x2
    DestroySequenceVector(); // 0x008C69E3
    sub_0061EE60(); // 0x0061EE60
    sub_00837CA0(); // 0x00837CA0
    sub_004188E0(); // 0x004188E0 x12
    sub_006499A0(); // 0x006499A0
    sub_0065FC90(); // 0x0065FC90

// ---- region L_006543B7 (0x006543B7, lift 2163-2288) join
//      preds: L_00654293, L_00654397
//      goto exits: L_006544E4, L_0065451E, L_006545DC, L_006545F2
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBEC
    (void)self->m_0BEC;
//      globals: 0xA177F0 0xA17840 0xA17A98
    (void)g_A177F0; (void)g_A17840; (void)g_A17A98;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0
    sub_008F1BFA(); // 0x008F1BFA x2

// ---- region L_00654547 (0x00654547, lift 2289-2293) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00654549 (0x00654549, lift 2294-2377) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      goto exits: L_00654547, L_00654549, L_0065465B
//      reconstructed below at the structural level.
//      @this ebx fields: +0x628 +0x62C +0x630 +0x634 +0x638 +0x63C
    (void)self->m_0628; (void)self->m_062C; (void)self->m_0630; (void)self->m_0634; (void)self->m_0638; (void)self->m_063C;
//      globals: 0xA176A0 0xA179A8
    (void)g_A176A0; (void)g_A179A8;
//      calls (guest VA order):
    Vec3Subtract(); // 0x00410140
    sub_0040F960(); // 0x0040F960

// ---- region L_0065465B (0x0065465B, lift 2378-2555) join
//      preds: L_00654549, L_006545F2
//      goto exits: L_00654738, L_00654763, L_0065477C, L_0065478D, L_006547A2, L_006547C0, L_006547CF, L_006547EE, L_00654861, L_00654863, L_0065488A, L_006548A1, L_006548AB, L_006548D5, L_006550C5
//      reconstructed below at the structural level.
//      indirect call site(s): 006547DD, 006547EC, 006547F5
//      @this ebx fields: +0x9C +0xEC +0xF0 +0x348 +0x844 +0xBF4
    (void)self->m_009C; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0348; (void)self->m_0844; (void)self->m_0BF4;
//      globals: 0xA17738 0xA17A68 0xA17DA4
    (void)g_A17738; (void)g_A17A68; (void)g_A17DA4;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0 x4
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_0076A420(); // 0x0076A420
    sub_0065E110(); // 0x0065E110

// ---- region L_006548D5 (0x006548D5, lift 2556-2710) join
//      preds: L_00654863, L_006548A1, L_006548AB
//      goto exits: L_0065493B, L_0065497C, L_00654A41, L_00654A9A, L_00654B4A, L_00654D32, L_00654EB8
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C +0xCC +0xFC +0x38C +0x48C +0x810
    (void)self->m_009C; (void)self->m_00CC; (void)self->m_00FC; (void)self->m_038C; (void)self->m_048C; (void)self->m_0810;
//      globals: 0x98CF10 0x99A784 0x9BE4A0 0xA17738
    (void)g_98CF10; (void)g_99A784; (void)g_9BE4A0; (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420
    sub_0076A1C0(); // 0x0076A1C0
    sub_00672660(); // 0x00672660
    sub_00833030(); // 0x00833030
    sub_00668C90(); // 0x00668C90
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    sub_008386E0(); // 0x008386E0 x2
    sub_00690940(); // 0x00690940 x2
    sub_0041D9C0(); // 0x0041D9C0
    sub_00837BC0(); // 0x00837BC0
    sub_008379F0(); // 0x008379F0
    sub_004122B0(); // 0x004122B0
    sub_00617C60(); // 0x00617C60

// ---- region L_00654B4A (0x00654B4A, lift 2711-2871) join
//      preds: L_0065493B, L_0065497C, L_00654A41
//      goto exits: L_00654BC7, L_00654BFD, L_00654C2B, L_00654C2D, L_00654C6B, L_00654D32
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x348 +0x810 +0xBE8
    (void)self->m_00CC; (void)self->m_0348; (void)self->m_0810; (void)self->m_0BE8;
//      globals: 0x992374 0x9BE4A0 0xA177E0 0xA18748 0xEAEEA8
    (void)g_992374; (void)g_9BE4A0; (void)g_A177E0; (void)g_A18748; (void)g_EAEEA8;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90
    sub_00412300(); // 0x00412300
    sub_008388D0(); // 0x008388D0
    ApplyIndexedValue(); // 0x0076B750
    sub_0065F250(); // 0x0065F250
    sub_00433D40(); // 0x00433D40
    sub_00433D20(); // 0x00433D20
    sub_0040F960(); // 0x0040F960

// ---- region L_00654D32 (0x00654D32, lift 2872-2991) join
//      preds: L_006548D5, L_00654C6B
//      goto exits: L_00654DED, L_00654E37, L_00654E5C, L_00654E6D, L_00654EA7
//      reconstructed below at the structural level.
//      indirect call site(s): 00654D3E
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x946774 0xA177E0
    (void)g_946774; (void)g_A177E0;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90 x6

// ---- region L_00654E6D (0x00654E6D, lift 2992-3052) join
//      preds: L_00654E37, L_00654E5C
//      goto exits: L_00654EF1, L_00654EFB, L_00654F01
//      reconstructed below at the structural level.
//      indirect call site(s): 00654EBF
//      globals: 0xA176A0 0xA17740 0xA17AE8
    (void)g_A176A0; (void)g_A17740; (void)g_A17AE8;

// ---- region L_00654F01 (0x00654F01, lift 3053-3134) join
//      preds: L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//      goto exits: L_00654F8F, L_00654FA8, L_00655029, L_00655042
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xFC +0x100
    (void)self->m_00CC; (void)self->m_00FC; (void)self->m_0100;
//      calls (guest VA order):
    sub_00658EB0(); // 0x00658EB0 x2
    sub_004188E0(); // 0x004188E0 x2
    sub_004C1920(); // 0x004C1920 x2
    sub_004C1B30(); // 0x004C1B30 x2
    sub_0041D9C0(); // 0x0041D9C0 x2

// ---- region L_00655042 (0x00655042, lift 3135-3328) join
//      preds: L_00654F01, L_00654FA8
//      goto exits: L_00655068, L_0065506B, L_0065508F, L_006550B0, L_006550B2, L_00655100, L_0065510A, L_0065513C, L_00655183, L_00655185, L_0065519A, L_006551B5, L_006551B7, L_006551CC, L_006551F6, L_00655206, L_00655221, L_00655223, L_00655235, L_00655250 ...
//      reconstructed below at the structural level.
//      indirect call site(s): 006550E4, 006550FE, 0065512E
//      @this ebx fields: +0xD0 +0x34C +0x810 +0x848 +0x85C +0x9E4 +0xC1C
    (void)self->m_00D0; (void)self->m_034C; (void)self->m_0810; (void)self->m_0848; (void)self->m_085C; (void)self->m_09E4;
    (void)self->m_0C1C;
//      globals: 0xA176A0
    (void)g_A176A0;
//      calls (guest VA order):
    sub_00642B30(); // 0x00642B30
    sub_00642870(); // 0x00642870

// ---- region L_00655272 (0x00655272, lift 3329-3330) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00655274 (0x00655274, lift 3331-3332) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0065527B (0x0065527B, lift 3333-3458) join
//      preds: L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
//      goto exits: L_006552A9, L_00655312, L_0065532E, L_0065534A, L_0065537F, L_006553B4, L_006553B6
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0xEC +0xF0 +0x890 +0x894 +0x898 +0xC3C +0xC78
    (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0890; (void)self->m_0894; (void)self->m_0898;
    (void)self->m_0C3C; (void)self->m_0C78;
//      calls (guest VA order):
    sub_0064BBF0(); // 0x0064BBF0
    DispatchListNodes(); // 0x00677210
    sub_0066EB40(); // 0x0066EB40
    sub_0066EC40(); // 0x0066EC40
    sub_0066ED70(); // 0x0066ED70
    sub_00671940(); // 0x00671940
    sub_00405B40(); // 0x00405B40
    sub_008C68A1(); // 0x008C68A1

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 2976 lines, 165 labels; @branches 152, @indirect 8.
// ABI: ret 0xC (3 stack dwords), 2 guest argument dword(s) beside the object.
// Frame: no prologue - this is a mid-body entry point; it runs on the frame of the caller-side path and returns through the shared epilogue.
// Family: one of the 20 entries into the shared car body that ends at 0x00655400 (same code, different entry states).
// First join/state head: L_006534FA (lift line 199).
// Loop heads (labels with a back edge): 5: L_0065367A, L_006538A4, L_006539A2, L_00654547, L_00654549
// Exit: 006553E7.
//
// @lift 006533D5
// @this ebx
// @class clMakeCarBaseGiant
// @branches 152
// @indirect 8
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_006534FA (0x006534FA): <- L_006534C5, L_006534E5
//   L_0065355B (0x0065355B): <- L_00653510, L_00653548
//   L_0065367A (0x0065367A): <- L_0065362B, L_00653765  [loop back: L_00653765]
//   L_006537BB (0x006537BB): <- L_00653733, L_00653781
//   L_006537F3 (0x006537F3): <- L_006537BB, L_006537E6
//   L_00653854 (0x00653854): <- L_006537F3, L_00653847
//   L_006538A4 (0x006538A4): <- L_00653865, L_006538CF  [loop back: L_006538CF]
//   L_00653917 (0x00653917): <- L_006538D7, L_006538FE
//   L_00653985 (0x00653985): <- L_0065395B, L_00653978
//   L_006539A2 (0x006539A2): <- L_006539AC  [loop back: L_006539AC]
//   L_006539CB (0x006539CB): <- L_0065367A, L_006536BC, L_006539C5
//   L_006539E5 (0x006539E5): <- L_006539A2, L_006539AC
//   L_00653BC5 (0x00653BC5): <- L_00653AE4, L_00653BB4
//   L_006543B7 (0x006543B7): <- L_00654293, L_00654397
//   L_00654547 (0x00654547): <- L_006545DC  [loop back: L_006545DC]
//   L_00654549 (0x00654549): <- L_006545DC  [loop back: L_006545DC]
//   L_0065465B (0x0065465B): <- L_00654549, L_006545F2
//   L_006548D5 (0x006548D5): <- L_00654863, L_006548A1, L_006548AB
//   L_00654B4A (0x00654B4A): <- L_0065493B, L_0065497C, L_00654A41
//   L_00654D32 (0x00654D32): <- L_006548D5, L_00654C6B
//   L_00654E6D (0x00654E6D): <- L_00654E37, L_00654E5C
//   L_00654F01 (0x00654F01): <- L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//   L_00655042 (0x00655042): <- L_00654F01, L_00654FA8
//   L_00655272 (0x00655272): <- L_00655235, L_00655250, L_0065525E
//   L_00655274 (0x00655274): <- L_00655235, L_00655250, L_0065525E
//   L_0065527B (0x0065527B): <- L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
// ===== loops (head, back edges, span of the loop region) ===================
//   L_0065367A (0x0065367A): head line 400, back from L_00653765, span 400-530
//   L_006538A4 (0x006538A4): head line 772, back from L_006538CF, span 772-801
//   L_006539A2 (0x006539A2): head line 950, back from L_006539AC, span 950-957
//   L_00654547 (0x00654547): head line 1807, back from L_006545DC, span 1807-1852
//   L_00654549 (0x00654549): head line 1812, back from L_006545DC, span 1812-1852
uint32_t SharedCarBodyEntry_006533D5(clMakeCarBaseGiant *self, ...)
{
    (void)self;
// ---- entry region (0x006533D5, lift 1-198)
//      goto exits: L_0065341C, L_00653429, L_0065342B, L_0065345C, L_00653460, L_00653487, L_0065349C, L_006534A0, L_006534BD, L_006534C3, L_006534C5, L_006534E5, L_006534F8, L_006534FA, L_00653510
//      reconstructed below at the structural level.
//      @this ebx fields: +0x810
    (void)self->m_0810;
//      globals: 0xA17738 0xA17740 0xA177D8 0xA177F0 0xA180C0
    (void)g_A17738; (void)g_A17740; (void)g_A177D8; (void)g_A177F0; (void)g_A180C0;

// ---- region L_006534FA (0x006534FA, lift 199-257) join
//      preds: L_006534C5, L_006534E5
//      goto exits: L_00653548, L_00653559, L_0065355B, L_00653571
//      reconstructed below at the structural level.
//      globals: 0xA177F0
    (void)g_A177F0;

// ---- region L_0065355B (0x0065355B, lift 258-399) join
//      preds: L_00653510, L_00653548
//      goto exits: L_006535AC, L_006535D4, L_0065360D, L_0065362B, L_0065364C, L_0065365B, L_0065367A, L_00653758
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x420
    (void)self->m_00CC; (void)self->m_0420;
//      globals: 0xA176D0 0xA17740 0xA17750 0xA17AD8 0xA17CE8 0xA17E00 0xA18780
    (void)g_A176D0; (void)g_A17740; (void)g_A17750; (void)g_A17AD8; (void)g_A17CE8; (void)g_A17E00; (void)g_A18780;

// ---- region L_0065367A (0x0065367A, lift 400-609) join LOOP HEAD (back edge from L_00653765)
//      preds: L_0065362B, L_00653765
//      goto exits: L_0065367A, L_006536BC, L_006536FE, L_00653733, L_00653765, L_00653770, L_00653781, L_0065379E, L_006537AD, L_006537BB, L_006539C5, L_006539C9, L_006539CB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C
    (void)self->m_048C;
//      globals: 0xA18778
    (void)g_A18778;

// ---- region L_006537BB (0x006537BB, lift 610-647) join
//      preds: L_00653733, L_00653781
//      goto exits: L_006537E6, L_006537F3
//      reconstructed below at the structural level.
//      globals: 0xA177E0 0xA17F10
    (void)g_A177E0; (void)g_A17F10;

// ---- region L_006537F3 (0x006537F3, lift 648-701) join
//      preds: L_006537BB, L_006537E6
//      goto exits: L_00653847, L_00653854, L_006538D5
//      reconstructed below at the structural level.
//      globals: 0xA17AD8
    (void)g_A17AD8;

// ---- region L_00653854 (0x00653854, first insn 0x00653856, lift 702-771) join
//      preds: L_006537F3, L_00653847
//      goto exits: L_00653865, L_0065387E, L_0065388D, L_006538A4, L_006538BC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006538A4 (0x006538A4, first insn 0x006538A6, lift 772-860) join LOOP HEAD (back edge from L_006538CF)
//      preds: L_00653865, L_006538CF
//      goto exits: L_006538A4, L_006538CF, L_006538D7, L_006538FE, L_00653915, L_00653917
//      reconstructed below at the structural level.
//      globals: 0xA17CD8 0xA18708
    (void)g_A17CD8; (void)g_A18708;

// ---- region L_00653917 (0x00653917, lift 861-927) join
//      preds: L_006538D7, L_006538FE
//      goto exits: L_00653953, L_0065395B, L_00653978, L_00653985
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0xA177E0
    (void)g_A177E0;
//      calls (guest VA order):
    IndexToEntry(); // 0x006495A0 x3

// ---- region L_00653985 (0x00653985, lift 928-949) join
//      preds: L_0065395B, L_00653978
//      goto exits: L_006539AC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539A2 (0x006539A2, lift 950-989) LOOP HEAD (back edge from L_006539AC)
//      preds: L_006539AC
//      goto exits: L_006539A2, L_006539CB, L_006539E5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539CB (0x006539CB, lift 990-1004) join
//      preds: L_0065367A, L_006536BC, L_006539C5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539E5 (0x006539E5, lift 1005-1218) join
//      preds: L_006539A2, L_006539AC
//      goto exits: L_00653A89, L_00653A8B, L_00653AE2, L_00653AE4, L_00653BB4, L_00653BC3, L_00653BC5
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x992374 0xA176E0 0xA17740 0xA17748 0xA177D8 0xA178D0 0xA17E10 0xA17EA8 0xA18790
    (void)g_94677C; (void)g_992374; (void)g_A176E0; (void)g_A17740; (void)g_A17748; (void)g_A177D8; (void)g_A178D0; (void)g_A17E10; (void)g_A17EA8; (void)g_A18790;
//      calls (guest VA order):
    sub_00655480(); // 0x00655480
    sub_00833030(); // 0x00833030 x2
    CipowThunk(); // 0x008F1C0C x3

// ---- region L_00653BC5 (0x00653BC5, lift 1219-1680) join
//      preds: L_00653AE4, L_00653BB4
//      goto exits: L_00653DED, L_00653EF1, L_00653EF3, L_00653F28, L_00653F2A, L_00653FA8, L_0065400E, L_00654010, L_00654045, L_00654047, L_006540C0, L_0065423C, L_00654243, L_00654258, L_00654285, L_00654293, L_00654395, L_00654397, L_006543B3, L_006543B7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xF8 +0x558 +0x810 +0x844 +0x89C +0xBE8 +0xC3C
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00F8; (void)self->m_0558; (void)self->m_0810; (void)self->m_0844;
    (void)self->m_089C; (void)self->m_0BE8; (void)self->m_0C3C;
//      globals: 0x625D90 0x98BCBC 0xA176A0 0xA17CD8 0xA17CE8 0xA18708 0xA90960
    (void)g_625D90; (void)g_98BCBC; (void)g_A176A0; (void)g_A17CD8; (void)g_A17CE8; (void)g_A18708; (void)g_A90960;
//      calls (guest VA order):
    sub_00837FE0(); // 0x00837FE0
    sub_005E3EB0(); // 0x005E3EB0 x4
    sub_00838050(); // 0x00838050
    sub_008380C0(); // 0x008380C0 x2
    sub_0040F9C0(); // 0x0040F9C0 x2
    sub_0040F960(); // 0x0040F960 x2
    DestroySequenceVector(); // 0x008C69E3
    sub_0061EE60(); // 0x0061EE60
    sub_00837CA0(); // 0x00837CA0
    sub_004188E0(); // 0x004188E0 x12
    sub_006499A0(); // 0x006499A0
    sub_0065FC90(); // 0x0065FC90

// ---- region L_006543B7 (0x006543B7, lift 1681-1806) join
//      preds: L_00654293, L_00654397
//      goto exits: L_006544E4, L_0065451E, L_006545DC, L_006545F2
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBEC
    (void)self->m_0BEC;
//      globals: 0xA177F0 0xA17840 0xA17A98
    (void)g_A177F0; (void)g_A17840; (void)g_A17A98;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0
    sub_008F1BFA(); // 0x008F1BFA x2

// ---- region L_00654547 (0x00654547, lift 1807-1811) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00654549 (0x00654549, lift 1812-1895) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      goto exits: L_00654547, L_00654549, L_0065465B
//      reconstructed below at the structural level.
//      @this ebx fields: +0x628 +0x62C +0x630 +0x634 +0x638 +0x63C
    (void)self->m_0628; (void)self->m_062C; (void)self->m_0630; (void)self->m_0634; (void)self->m_0638; (void)self->m_063C;
//      globals: 0xA176A0 0xA179A8
    (void)g_A176A0; (void)g_A179A8;
//      calls (guest VA order):
    Vec3Subtract(); // 0x00410140
    sub_0040F960(); // 0x0040F960

// ---- region L_0065465B (0x0065465B, lift 1896-2073) join
//      preds: L_00654549, L_006545F2
//      goto exits: L_00654738, L_00654763, L_0065477C, L_0065478D, L_006547A2, L_006547C0, L_006547CF, L_006547EE, L_00654861, L_00654863, L_0065488A, L_006548A1, L_006548AB, L_006548D5, L_006550C5
//      reconstructed below at the structural level.
//      indirect call site(s): 006547DD, 006547EC, 006547F5
//      @this ebx fields: +0x9C +0xEC +0xF0 +0x348 +0x844 +0xBF4
    (void)self->m_009C; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0348; (void)self->m_0844; (void)self->m_0BF4;
//      globals: 0xA17738 0xA17A68 0xA17DA4
    (void)g_A17738; (void)g_A17A68; (void)g_A17DA4;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0 x4
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_0076A420(); // 0x0076A420
    sub_0065E110(); // 0x0065E110

// ---- region L_006548D5 (0x006548D5, lift 2074-2228) join
//      preds: L_00654863, L_006548A1, L_006548AB
//      goto exits: L_0065493B, L_0065497C, L_00654A41, L_00654A9A, L_00654B4A, L_00654D32, L_00654EB8
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C +0xCC +0xFC +0x38C +0x48C +0x810
    (void)self->m_009C; (void)self->m_00CC; (void)self->m_00FC; (void)self->m_038C; (void)self->m_048C; (void)self->m_0810;
//      globals: 0x98CF10 0x99A784 0x9BE4A0 0xA17738
    (void)g_98CF10; (void)g_99A784; (void)g_9BE4A0; (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420
    sub_0076A1C0(); // 0x0076A1C0
    sub_00672660(); // 0x00672660
    sub_00833030(); // 0x00833030
    sub_00668C90(); // 0x00668C90
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    sub_008386E0(); // 0x008386E0 x2
    sub_00690940(); // 0x00690940 x2
    sub_0041D9C0(); // 0x0041D9C0
    sub_00837BC0(); // 0x00837BC0
    sub_008379F0(); // 0x008379F0
    sub_004122B0(); // 0x004122B0
    sub_00617C60(); // 0x00617C60

// ---- region L_00654B4A (0x00654B4A, lift 2229-2389) join
//      preds: L_0065493B, L_0065497C, L_00654A41
//      goto exits: L_00654BC7, L_00654BFD, L_00654C2B, L_00654C2D, L_00654C6B, L_00654D32
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x348 +0x810 +0xBE8
    (void)self->m_00CC; (void)self->m_0348; (void)self->m_0810; (void)self->m_0BE8;
//      globals: 0x992374 0x9BE4A0 0xA177E0 0xA18748 0xEAEEA8
    (void)g_992374; (void)g_9BE4A0; (void)g_A177E0; (void)g_A18748; (void)g_EAEEA8;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90
    sub_00412300(); // 0x00412300
    sub_008388D0(); // 0x008388D0
    ApplyIndexedValue(); // 0x0076B750
    sub_0065F250(); // 0x0065F250
    sub_00433D40(); // 0x00433D40
    sub_00433D20(); // 0x00433D20
    sub_0040F960(); // 0x0040F960

// ---- region L_00654D32 (0x00654D32, lift 2390-2509) join
//      preds: L_006548D5, L_00654C6B
//      goto exits: L_00654DED, L_00654E37, L_00654E5C, L_00654E6D, L_00654EA7
//      reconstructed below at the structural level.
//      indirect call site(s): 00654D3E
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x946774 0xA177E0
    (void)g_946774; (void)g_A177E0;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90 x6

// ---- region L_00654E6D (0x00654E6D, lift 2510-2570) join
//      preds: L_00654E37, L_00654E5C
//      goto exits: L_00654EF1, L_00654EFB, L_00654F01
//      reconstructed below at the structural level.
//      indirect call site(s): 00654EBF
//      globals: 0xA176A0 0xA17740 0xA17AE8
    (void)g_A176A0; (void)g_A17740; (void)g_A17AE8;

// ---- region L_00654F01 (0x00654F01, lift 2571-2652) join
//      preds: L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//      goto exits: L_00654F8F, L_00654FA8, L_00655029, L_00655042
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xFC +0x100
    (void)self->m_00CC; (void)self->m_00FC; (void)self->m_0100;
//      calls (guest VA order):
    sub_00658EB0(); // 0x00658EB0 x2
    sub_004188E0(); // 0x004188E0 x2
    sub_004C1920(); // 0x004C1920 x2
    sub_004C1B30(); // 0x004C1B30 x2
    sub_0041D9C0(); // 0x0041D9C0 x2

// ---- region L_00655042 (0x00655042, lift 2653-2846) join
//      preds: L_00654F01, L_00654FA8
//      goto exits: L_00655068, L_0065506B, L_0065508F, L_006550B0, L_006550B2, L_00655100, L_0065510A, L_0065513C, L_00655183, L_00655185, L_0065519A, L_006551B5, L_006551B7, L_006551CC, L_006551F6, L_00655206, L_00655221, L_00655223, L_00655235, L_00655250 ...
//      reconstructed below at the structural level.
//      indirect call site(s): 006550E4, 006550FE, 0065512E
//      @this ebx fields: +0xD0 +0x34C +0x810 +0x848 +0x85C +0x9E4 +0xC1C
    (void)self->m_00D0; (void)self->m_034C; (void)self->m_0810; (void)self->m_0848; (void)self->m_085C; (void)self->m_09E4;
    (void)self->m_0C1C;
//      globals: 0xA176A0
    (void)g_A176A0;
//      calls (guest VA order):
    sub_00642B30(); // 0x00642B30
    sub_00642870(); // 0x00642870

// ---- region L_00655272 (0x00655272, lift 2847-2848) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00655274 (0x00655274, lift 2849-2850) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0065527B (0x0065527B, lift 2851-2976) join
//      preds: L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
//      goto exits: L_006552A9, L_00655312, L_0065532E, L_0065534A, L_0065537F, L_006553B4, L_006553B6
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0xEC +0xF0 +0x890 +0x894 +0x898 +0xC3C +0xC78
    (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0890; (void)self->m_0894; (void)self->m_0898;
    (void)self->m_0C3C; (void)self->m_0C78;
//      calls (guest VA order):
    sub_0064BBF0(); // 0x0064BBF0
    DispatchListNodes(); // 0x00677210
    sub_0066EB40(); // 0x0066EB40
    sub_0066EC40(); // 0x0066EC40
    sub_0066ED70(); // 0x0066ED70
    sub_00671940(); // 0x00671940
    sub_00405B40(); // 0x00405B40
    sub_008C68A1(); // 0x008C68A1

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 2712 lines, 146 labels; @branches 141, @indirect 8.
// ABI: ret 0xC (3 stack dwords), 2 guest argument dword(s) beside the object.
// Frame: no prologue - this is a mid-body entry point; it runs on the frame of the caller-side path and returns through the shared epilogue.
// Family: one of the 20 entries into the shared car body that ends at 0x00655400 (same code, different entry states).
// First join/state head: L_0065367A (lift line 136).
// Loop heads (labels with a back edge): 5: L_0065367A, L_006538A4, L_006539A2, L_00654547, L_00654549
// Exit: 006553E7.
//
// @lift 00653583
// @this ebx
// @class clMakeCarBaseGiant
// @branches 141
// @indirect 8
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_0065367A (0x0065367A): <- L_0065362B, L_00653765  [loop back: L_00653765]
//   L_006537BB (0x006537BB): <- L_00653733, L_00653781
//   L_006537F3 (0x006537F3): <- L_006537BB, L_006537E6
//   L_00653854 (0x00653854): <- L_006537F3, L_00653847
//   L_006538A4 (0x006538A4): <- L_00653865, L_006538CF  [loop back: L_006538CF]
//   L_00653917 (0x00653917): <- L_006538D7, L_006538FE
//   L_00653985 (0x00653985): <- L_0065395B, L_00653978
//   L_006539A2 (0x006539A2): <- L_006539AC  [loop back: L_006539AC]
//   L_006539CB (0x006539CB): <- L_0065367A, L_006536BC, L_006539C5
//   L_006539E5 (0x006539E5): <- L_006539A2, L_006539AC
//   L_00653BC5 (0x00653BC5): <- L_00653AE4, L_00653BB4
//   L_006543B7 (0x006543B7): <- L_00654293, L_00654397
//   L_00654547 (0x00654547): <- L_006545DC  [loop back: L_006545DC]
//   L_00654549 (0x00654549): <- L_006545DC  [loop back: L_006545DC]
//   L_0065465B (0x0065465B): <- L_00654549, L_006545F2
//   L_006548D5 (0x006548D5): <- L_00654863, L_006548A1, L_006548AB
//   L_00654B4A (0x00654B4A): <- L_0065493B, L_0065497C, L_00654A41
//   L_00654D32 (0x00654D32): <- L_006548D5, L_00654C6B
//   L_00654E6D (0x00654E6D): <- L_00654E37, L_00654E5C
//   L_00654F01 (0x00654F01): <- L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//   L_00655042 (0x00655042): <- L_00654F01, L_00654FA8
//   L_00655272 (0x00655272): <- L_00655235, L_00655250, L_0065525E
//   L_00655274 (0x00655274): <- L_00655235, L_00655250, L_0065525E
//   L_0065527B (0x0065527B): <- L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
// ===== loops (head, back edges, span of the loop region) ===================
//   L_0065367A (0x0065367A): head line 136, back from L_00653765, span 136-266
//   L_006538A4 (0x006538A4): head line 508, back from L_006538CF, span 508-537
//   L_006539A2 (0x006539A2): head line 686, back from L_006539AC, span 686-693
//   L_00654547 (0x00654547): head line 1543, back from L_006545DC, span 1543-1588
//   L_00654549 (0x00654549): head line 1548, back from L_006545DC, span 1548-1588
uint32_t SharedCarBodyEntry_00653583(clMakeCarBaseGiant *self, ...)
{
    (void)self;
// ---- entry region (0x00653583, lift 1-135)
//      goto exits: L_006535AC, L_006535D4, L_0065360D, L_0065362B, L_0065364C, L_0065365B, L_0065367A, L_00653758
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x420
    (void)self->m_00CC; (void)self->m_0420;
//      globals: 0xA176D0 0xA17750 0xA17AD8 0xA17CE8 0xA17E00 0xA18780
    (void)g_A176D0; (void)g_A17750; (void)g_A17AD8; (void)g_A17CE8; (void)g_A17E00; (void)g_A18780;

// ---- region L_0065367A (0x0065367A, lift 136-345) join LOOP HEAD (back edge from L_00653765)
//      preds: L_0065362B, L_00653765
//      goto exits: L_0065367A, L_006536BC, L_006536FE, L_00653733, L_00653765, L_00653770, L_00653781, L_0065379E, L_006537AD, L_006537BB, L_006539C5, L_006539C9, L_006539CB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C
    (void)self->m_048C;
//      globals: 0xA18778
    (void)g_A18778;

// ---- region L_006537BB (0x006537BB, lift 346-383) join
//      preds: L_00653733, L_00653781
//      goto exits: L_006537E6, L_006537F3
//      reconstructed below at the structural level.
//      globals: 0xA177E0 0xA17F10
    (void)g_A177E0; (void)g_A17F10;

// ---- region L_006537F3 (0x006537F3, lift 384-437) join
//      preds: L_006537BB, L_006537E6
//      goto exits: L_00653847, L_00653854, L_006538D5
//      reconstructed below at the structural level.
//      globals: 0xA17AD8
    (void)g_A17AD8;

// ---- region L_00653854 (0x00653854, first insn 0x00653856, lift 438-507) join
//      preds: L_006537F3, L_00653847
//      goto exits: L_00653865, L_0065387E, L_0065388D, L_006538A4, L_006538BC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006538A4 (0x006538A4, first insn 0x006538A6, lift 508-596) join LOOP HEAD (back edge from L_006538CF)
//      preds: L_00653865, L_006538CF
//      goto exits: L_006538A4, L_006538CF, L_006538D7, L_006538FE, L_00653915, L_00653917
//      reconstructed below at the structural level.
//      globals: 0xA17CD8 0xA18708
    (void)g_A17CD8; (void)g_A18708;

// ---- region L_00653917 (0x00653917, lift 597-663) join
//      preds: L_006538D7, L_006538FE
//      goto exits: L_00653953, L_0065395B, L_00653978, L_00653985
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0xA177E0
    (void)g_A177E0;
//      calls (guest VA order):
    IndexToEntry(); // 0x006495A0 x3

// ---- region L_00653985 (0x00653985, lift 664-685) join
//      preds: L_0065395B, L_00653978
//      goto exits: L_006539AC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539A2 (0x006539A2, lift 686-725) LOOP HEAD (back edge from L_006539AC)
//      preds: L_006539AC
//      goto exits: L_006539A2, L_006539CB, L_006539E5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539CB (0x006539CB, lift 726-740) join
//      preds: L_0065367A, L_006536BC, L_006539C5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539E5 (0x006539E5, lift 741-954) join
//      preds: L_006539A2, L_006539AC
//      goto exits: L_00653A89, L_00653A8B, L_00653AE2, L_00653AE4, L_00653BB4, L_00653BC3, L_00653BC5
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x992374 0xA176E0 0xA17740 0xA17748 0xA177D8 0xA178D0 0xA17E10 0xA17EA8 0xA18790
    (void)g_94677C; (void)g_992374; (void)g_A176E0; (void)g_A17740; (void)g_A17748; (void)g_A177D8; (void)g_A178D0; (void)g_A17E10; (void)g_A17EA8; (void)g_A18790;
//      calls (guest VA order):
    sub_00655480(); // 0x00655480
    sub_00833030(); // 0x00833030 x2
    CipowThunk(); // 0x008F1C0C x3

// ---- region L_00653BC5 (0x00653BC5, lift 955-1416) join
//      preds: L_00653AE4, L_00653BB4
//      goto exits: L_00653DED, L_00653EF1, L_00653EF3, L_00653F28, L_00653F2A, L_00653FA8, L_0065400E, L_00654010, L_00654045, L_00654047, L_006540C0, L_0065423C, L_00654243, L_00654258, L_00654285, L_00654293, L_00654395, L_00654397, L_006543B3, L_006543B7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xF8 +0x558 +0x810 +0x844 +0x89C +0xBE8 +0xC3C
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00F8; (void)self->m_0558; (void)self->m_0810; (void)self->m_0844;
    (void)self->m_089C; (void)self->m_0BE8; (void)self->m_0C3C;
//      globals: 0x625D90 0x98BCBC 0xA176A0 0xA17CD8 0xA17CE8 0xA18708 0xA90960
    (void)g_625D90; (void)g_98BCBC; (void)g_A176A0; (void)g_A17CD8; (void)g_A17CE8; (void)g_A18708; (void)g_A90960;
//      calls (guest VA order):
    sub_00837FE0(); // 0x00837FE0
    sub_005E3EB0(); // 0x005E3EB0 x4
    sub_00838050(); // 0x00838050
    sub_008380C0(); // 0x008380C0 x2
    sub_0040F9C0(); // 0x0040F9C0 x2
    sub_0040F960(); // 0x0040F960 x2
    DestroySequenceVector(); // 0x008C69E3
    sub_0061EE60(); // 0x0061EE60
    sub_00837CA0(); // 0x00837CA0
    sub_004188E0(); // 0x004188E0 x12
    sub_006499A0(); // 0x006499A0
    sub_0065FC90(); // 0x0065FC90

// ---- region L_006543B7 (0x006543B7, lift 1417-1542) join
//      preds: L_00654293, L_00654397
//      goto exits: L_006544E4, L_0065451E, L_006545DC, L_006545F2
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBEC
    (void)self->m_0BEC;
//      globals: 0xA177F0 0xA17840 0xA17A98
    (void)g_A177F0; (void)g_A17840; (void)g_A17A98;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0
    sub_008F1BFA(); // 0x008F1BFA x2

// ---- region L_00654547 (0x00654547, lift 1543-1547) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00654549 (0x00654549, lift 1548-1631) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      goto exits: L_00654547, L_00654549, L_0065465B
//      reconstructed below at the structural level.
//      @this ebx fields: +0x628 +0x62C +0x630 +0x634 +0x638 +0x63C
    (void)self->m_0628; (void)self->m_062C; (void)self->m_0630; (void)self->m_0634; (void)self->m_0638; (void)self->m_063C;
//      globals: 0xA176A0 0xA179A8
    (void)g_A176A0; (void)g_A179A8;
//      calls (guest VA order):
    Vec3Subtract(); // 0x00410140
    sub_0040F960(); // 0x0040F960

// ---- region L_0065465B (0x0065465B, lift 1632-1809) join
//      preds: L_00654549, L_006545F2
//      goto exits: L_00654738, L_00654763, L_0065477C, L_0065478D, L_006547A2, L_006547C0, L_006547CF, L_006547EE, L_00654861, L_00654863, L_0065488A, L_006548A1, L_006548AB, L_006548D5, L_006550C5
//      reconstructed below at the structural level.
//      indirect call site(s): 006547DD, 006547EC, 006547F5
//      @this ebx fields: +0x9C +0xEC +0xF0 +0x348 +0x844 +0xBF4
    (void)self->m_009C; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0348; (void)self->m_0844; (void)self->m_0BF4;
//      globals: 0xA17738 0xA17A68 0xA17DA4
    (void)g_A17738; (void)g_A17A68; (void)g_A17DA4;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0 x4
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_0076A420(); // 0x0076A420
    sub_0065E110(); // 0x0065E110

// ---- region L_006548D5 (0x006548D5, lift 1810-1964) join
//      preds: L_00654863, L_006548A1, L_006548AB
//      goto exits: L_0065493B, L_0065497C, L_00654A41, L_00654A9A, L_00654B4A, L_00654D32, L_00654EB8
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C +0xCC +0xFC +0x38C +0x48C +0x810
    (void)self->m_009C; (void)self->m_00CC; (void)self->m_00FC; (void)self->m_038C; (void)self->m_048C; (void)self->m_0810;
//      globals: 0x98CF10 0x99A784 0x9BE4A0 0xA17738
    (void)g_98CF10; (void)g_99A784; (void)g_9BE4A0; (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420
    sub_0076A1C0(); // 0x0076A1C0
    sub_00672660(); // 0x00672660
    sub_00833030(); // 0x00833030
    sub_00668C90(); // 0x00668C90
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    sub_008386E0(); // 0x008386E0 x2
    sub_00690940(); // 0x00690940 x2
    sub_0041D9C0(); // 0x0041D9C0
    sub_00837BC0(); // 0x00837BC0
    sub_008379F0(); // 0x008379F0
    sub_004122B0(); // 0x004122B0
    sub_00617C60(); // 0x00617C60

// ---- region L_00654B4A (0x00654B4A, lift 1965-2125) join
//      preds: L_0065493B, L_0065497C, L_00654A41
//      goto exits: L_00654BC7, L_00654BFD, L_00654C2B, L_00654C2D, L_00654C6B, L_00654D32
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x348 +0x810 +0xBE8
    (void)self->m_00CC; (void)self->m_0348; (void)self->m_0810; (void)self->m_0BE8;
//      globals: 0x992374 0x9BE4A0 0xA177E0 0xA18748 0xEAEEA8
    (void)g_992374; (void)g_9BE4A0; (void)g_A177E0; (void)g_A18748; (void)g_EAEEA8;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90
    sub_00412300(); // 0x00412300
    sub_008388D0(); // 0x008388D0
    ApplyIndexedValue(); // 0x0076B750
    sub_0065F250(); // 0x0065F250
    sub_00433D40(); // 0x00433D40
    sub_00433D20(); // 0x00433D20
    sub_0040F960(); // 0x0040F960

// ---- region L_00654D32 (0x00654D32, lift 2126-2245) join
//      preds: L_006548D5, L_00654C6B
//      goto exits: L_00654DED, L_00654E37, L_00654E5C, L_00654E6D, L_00654EA7
//      reconstructed below at the structural level.
//      indirect call site(s): 00654D3E
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x946774 0xA177E0
    (void)g_946774; (void)g_A177E0;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90 x6

// ---- region L_00654E6D (0x00654E6D, lift 2246-2306) join
//      preds: L_00654E37, L_00654E5C
//      goto exits: L_00654EF1, L_00654EFB, L_00654F01
//      reconstructed below at the structural level.
//      indirect call site(s): 00654EBF
//      globals: 0xA176A0 0xA17740 0xA17AE8
    (void)g_A176A0; (void)g_A17740; (void)g_A17AE8;

// ---- region L_00654F01 (0x00654F01, lift 2307-2388) join
//      preds: L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//      goto exits: L_00654F8F, L_00654FA8, L_00655029, L_00655042
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xFC +0x100
    (void)self->m_00CC; (void)self->m_00FC; (void)self->m_0100;
//      calls (guest VA order):
    sub_00658EB0(); // 0x00658EB0 x2
    sub_004188E0(); // 0x004188E0 x2
    sub_004C1920(); // 0x004C1920 x2
    sub_004C1B30(); // 0x004C1B30 x2
    sub_0041D9C0(); // 0x0041D9C0 x2

// ---- region L_00655042 (0x00655042, lift 2389-2582) join
//      preds: L_00654F01, L_00654FA8
//      goto exits: L_00655068, L_0065506B, L_0065508F, L_006550B0, L_006550B2, L_00655100, L_0065510A, L_0065513C, L_00655183, L_00655185, L_0065519A, L_006551B5, L_006551B7, L_006551CC, L_006551F6, L_00655206, L_00655221, L_00655223, L_00655235, L_00655250 ...
//      reconstructed below at the structural level.
//      indirect call site(s): 006550E4, 006550FE, 0065512E
//      @this ebx fields: +0xD0 +0x34C +0x810 +0x848 +0x85C +0x9E4 +0xC1C
    (void)self->m_00D0; (void)self->m_034C; (void)self->m_0810; (void)self->m_0848; (void)self->m_085C; (void)self->m_09E4;
    (void)self->m_0C1C;
//      globals: 0xA176A0
    (void)g_A176A0;
//      calls (guest VA order):
    sub_00642B30(); // 0x00642B30
    sub_00642870(); // 0x00642870

// ---- region L_00655272 (0x00655272, lift 2583-2584) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00655274 (0x00655274, lift 2585-2586) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0065527B (0x0065527B, lift 2587-2712) join
//      preds: L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
//      goto exits: L_006552A9, L_00655312, L_0065532E, L_0065534A, L_0065537F, L_006553B4, L_006553B6
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0xEC +0xF0 +0x890 +0x894 +0x898 +0xC3C +0xC78
    (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0890; (void)self->m_0894; (void)self->m_0898;
    (void)self->m_0C3C; (void)self->m_0C78;
//      calls (guest VA order):
    sub_0064BBF0(); // 0x0064BBF0
    DispatchListNodes(); // 0x00677210
    sub_0066EB40(); // 0x0066EB40
    sub_0066EC40(); // 0x0066EC40
    sub_0066ED70(); // 0x0066ED70
    sub_00671940(); // 0x00671940
    sub_00405B40(); // 0x00405B40
    sub_008C68A1(); // 0x008C68A1

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 2687 lines, 144 labels; @branches 139, @indirect 8.
// ABI: ret 0xC (3 stack dwords), 2 guest argument dword(s) beside the object.
// Frame: no prologue - this is a mid-body entry point; it runs on the frame of the caller-side path and returns through the shared epilogue.
// Family: one of the 20 entries into the shared car body that ends at 0x00655400 (same code, different entry states).
// First join/state head: L_0065367A (lift line 111).
// Loop heads (labels with a back edge): 5: L_0065367A, L_006538A4, L_006539A2, L_00654547, L_00654549
// Exit: 006553E7.
//
// @lift 006535CA
// @this ebx
// @class clMakeCarBaseGiant
// @branches 139
// @indirect 8
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_0065367A (0x0065367A): <- L_0065362B, L_00653765  [loop back: L_00653765]
//   L_006537BB (0x006537BB): <- L_00653733, L_00653781
//   L_006537F3 (0x006537F3): <- L_006537BB, L_006537E6
//   L_00653854 (0x00653854): <- L_006537F3, L_00653847
//   L_006538A4 (0x006538A4): <- L_00653865, L_006538CF  [loop back: L_006538CF]
//   L_00653917 (0x00653917): <- L_006538D7, L_006538FE
//   L_00653985 (0x00653985): <- L_0065395B, L_00653978
//   L_006539A2 (0x006539A2): <- L_006539AC  [loop back: L_006539AC]
//   L_006539CB (0x006539CB): <- L_0065367A, L_006536BC, L_006539C5
//   L_006539E5 (0x006539E5): <- L_006539A2, L_006539AC
//   L_00653BC5 (0x00653BC5): <- L_00653AE4, L_00653BB4
//   L_006543B7 (0x006543B7): <- L_00654293, L_00654397
//   L_00654547 (0x00654547): <- L_006545DC  [loop back: L_006545DC]
//   L_00654549 (0x00654549): <- L_006545DC  [loop back: L_006545DC]
//   L_0065465B (0x0065465B): <- L_00654549, L_006545F2
//   L_006548D5 (0x006548D5): <- L_00654863, L_006548A1, L_006548AB
//   L_00654B4A (0x00654B4A): <- L_0065493B, L_0065497C, L_00654A41
//   L_00654D32 (0x00654D32): <- L_006548D5, L_00654C6B
//   L_00654E6D (0x00654E6D): <- L_00654E37, L_00654E5C
//   L_00654F01 (0x00654F01): <- L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//   L_00655042 (0x00655042): <- L_00654F01, L_00654FA8
//   L_00655272 (0x00655272): <- L_00655235, L_00655250, L_0065525E
//   L_00655274 (0x00655274): <- L_00655235, L_00655250, L_0065525E
//   L_0065527B (0x0065527B): <- L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
// ===== loops (head, back edges, span of the loop region) ===================
//   L_0065367A (0x0065367A): head line 111, back from L_00653765, span 111-241
//   L_006538A4 (0x006538A4): head line 483, back from L_006538CF, span 483-512
//   L_006539A2 (0x006539A2): head line 661, back from L_006539AC, span 661-668
//   L_00654547 (0x00654547): head line 1518, back from L_006545DC, span 1518-1563
//   L_00654549 (0x00654549): head line 1523, back from L_006545DC, span 1523-1563
uint32_t SharedCarBodyEntry_006535CA(clMakeCarBaseGiant *self, ...)
{
    (void)self;
// ---- entry region (0x006535CA, lift 1-110)
//      goto exits: L_0065360D, L_0065362B, L_0065364C, L_0065365B, L_0065367A, L_00653758
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA17740 0xA17750 0xA17AD8 0xA17CE8 0xA17E00 0xA18780
    (void)g_A17740; (void)g_A17750; (void)g_A17AD8; (void)g_A17CE8; (void)g_A17E00; (void)g_A18780;

// ---- region L_0065367A (0x0065367A, lift 111-320) join LOOP HEAD (back edge from L_00653765)
//      preds: L_0065362B, L_00653765
//      goto exits: L_0065367A, L_006536BC, L_006536FE, L_00653733, L_00653765, L_00653770, L_00653781, L_0065379E, L_006537AD, L_006537BB, L_006539C5, L_006539C9, L_006539CB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C
    (void)self->m_048C;
//      globals: 0xA18778
    (void)g_A18778;

// ---- region L_006537BB (0x006537BB, lift 321-358) join
//      preds: L_00653733, L_00653781
//      goto exits: L_006537E6, L_006537F3
//      reconstructed below at the structural level.
//      globals: 0xA177E0 0xA17F10
    (void)g_A177E0; (void)g_A17F10;

// ---- region L_006537F3 (0x006537F3, lift 359-412) join
//      preds: L_006537BB, L_006537E6
//      goto exits: L_00653847, L_00653854, L_006538D5
//      reconstructed below at the structural level.
//      globals: 0xA17AD8
    (void)g_A17AD8;

// ---- region L_00653854 (0x00653854, first insn 0x00653856, lift 413-482) join
//      preds: L_006537F3, L_00653847
//      goto exits: L_00653865, L_0065387E, L_0065388D, L_006538A4, L_006538BC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006538A4 (0x006538A4, first insn 0x006538A6, lift 483-571) join LOOP HEAD (back edge from L_006538CF)
//      preds: L_00653865, L_006538CF
//      goto exits: L_006538A4, L_006538CF, L_006538D7, L_006538FE, L_00653915, L_00653917
//      reconstructed below at the structural level.
//      globals: 0xA17CD8 0xA18708
    (void)g_A17CD8; (void)g_A18708;

// ---- region L_00653917 (0x00653917, lift 572-638) join
//      preds: L_006538D7, L_006538FE
//      goto exits: L_00653953, L_0065395B, L_00653978, L_00653985
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0xA177E0
    (void)g_A177E0;
//      calls (guest VA order):
    IndexToEntry(); // 0x006495A0 x3

// ---- region L_00653985 (0x00653985, lift 639-660) join
//      preds: L_0065395B, L_00653978
//      goto exits: L_006539AC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539A2 (0x006539A2, lift 661-700) LOOP HEAD (back edge from L_006539AC)
//      preds: L_006539AC
//      goto exits: L_006539A2, L_006539CB, L_006539E5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539CB (0x006539CB, lift 701-715) join
//      preds: L_0065367A, L_006536BC, L_006539C5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006539E5 (0x006539E5, lift 716-929) join
//      preds: L_006539A2, L_006539AC
//      goto exits: L_00653A89, L_00653A8B, L_00653AE2, L_00653AE4, L_00653BB4, L_00653BC3, L_00653BC5
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x992374 0xA176E0 0xA17740 0xA17748 0xA177D8 0xA178D0 0xA17E10 0xA17EA8 0xA18790
    (void)g_94677C; (void)g_992374; (void)g_A176E0; (void)g_A17740; (void)g_A17748; (void)g_A177D8; (void)g_A178D0; (void)g_A17E10; (void)g_A17EA8; (void)g_A18790;
//      calls (guest VA order):
    sub_00655480(); // 0x00655480
    sub_00833030(); // 0x00833030 x2
    CipowThunk(); // 0x008F1C0C x3

// ---- region L_00653BC5 (0x00653BC5, lift 930-1391) join
//      preds: L_00653AE4, L_00653BB4
//      goto exits: L_00653DED, L_00653EF1, L_00653EF3, L_00653F28, L_00653F2A, L_00653FA8, L_0065400E, L_00654010, L_00654045, L_00654047, L_006540C0, L_0065423C, L_00654243, L_00654258, L_00654285, L_00654293, L_00654395, L_00654397, L_006543B3, L_006543B7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xF8 +0x558 +0x810 +0x844 +0x89C +0xBE8 +0xC3C
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00F8; (void)self->m_0558; (void)self->m_0810; (void)self->m_0844;
    (void)self->m_089C; (void)self->m_0BE8; (void)self->m_0C3C;
//      globals: 0x625D90 0x98BCBC 0xA176A0 0xA17CD8 0xA17CE8 0xA18708 0xA90960
    (void)g_625D90; (void)g_98BCBC; (void)g_A176A0; (void)g_A17CD8; (void)g_A17CE8; (void)g_A18708; (void)g_A90960;
//      calls (guest VA order):
    sub_00837FE0(); // 0x00837FE0
    sub_005E3EB0(); // 0x005E3EB0 x4
    sub_00838050(); // 0x00838050
    sub_008380C0(); // 0x008380C0 x2
    sub_0040F9C0(); // 0x0040F9C0 x2
    sub_0040F960(); // 0x0040F960 x2
    DestroySequenceVector(); // 0x008C69E3
    sub_0061EE60(); // 0x0061EE60
    sub_00837CA0(); // 0x00837CA0
    sub_004188E0(); // 0x004188E0 x12
    sub_006499A0(); // 0x006499A0
    sub_0065FC90(); // 0x0065FC90

// ---- region L_006543B7 (0x006543B7, lift 1392-1517) join
//      preds: L_00654293, L_00654397
//      goto exits: L_006544E4, L_0065451E, L_006545DC, L_006545F2
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBEC
    (void)self->m_0BEC;
//      globals: 0xA177F0 0xA17840 0xA17A98
    (void)g_A177F0; (void)g_A17840; (void)g_A17A98;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0
    sub_008F1BFA(); // 0x008F1BFA x2

// ---- region L_00654547 (0x00654547, lift 1518-1522) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00654549 (0x00654549, lift 1523-1606) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      goto exits: L_00654547, L_00654549, L_0065465B
//      reconstructed below at the structural level.
//      @this ebx fields: +0x628 +0x62C +0x630 +0x634 +0x638 +0x63C
    (void)self->m_0628; (void)self->m_062C; (void)self->m_0630; (void)self->m_0634; (void)self->m_0638; (void)self->m_063C;
//      globals: 0xA176A0 0xA179A8
    (void)g_A176A0; (void)g_A179A8;
//      calls (guest VA order):
    Vec3Subtract(); // 0x00410140
    sub_0040F960(); // 0x0040F960

// ---- region L_0065465B (0x0065465B, lift 1607-1784) join
//      preds: L_00654549, L_006545F2
//      goto exits: L_00654738, L_00654763, L_0065477C, L_0065478D, L_006547A2, L_006547C0, L_006547CF, L_006547EE, L_00654861, L_00654863, L_0065488A, L_006548A1, L_006548AB, L_006548D5, L_006550C5
//      reconstructed below at the structural level.
//      indirect call site(s): 006547DD, 006547EC, 006547F5
//      @this ebx fields: +0x9C +0xEC +0xF0 +0x348 +0x844 +0xBF4
    (void)self->m_009C; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0348; (void)self->m_0844; (void)self->m_0BF4;
//      globals: 0xA17738 0xA17A68 0xA17DA4
    (void)g_A17738; (void)g_A17A68; (void)g_A17DA4;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0 x4
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_0076A420(); // 0x0076A420
    sub_0065E110(); // 0x0065E110

// ---- region L_006548D5 (0x006548D5, lift 1785-1939) join
//      preds: L_00654863, L_006548A1, L_006548AB
//      goto exits: L_0065493B, L_0065497C, L_00654A41, L_00654A9A, L_00654B4A, L_00654D32, L_00654EB8
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C +0xCC +0xFC +0x38C +0x48C +0x810
    (void)self->m_009C; (void)self->m_00CC; (void)self->m_00FC; (void)self->m_038C; (void)self->m_048C; (void)self->m_0810;
//      globals: 0x98CF10 0x99A784 0x9BE4A0 0xA17738
    (void)g_98CF10; (void)g_99A784; (void)g_9BE4A0; (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420
    sub_0076A1C0(); // 0x0076A1C0
    sub_00672660(); // 0x00672660
    sub_00833030(); // 0x00833030
    sub_00668C90(); // 0x00668C90
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    sub_008386E0(); // 0x008386E0 x2
    sub_00690940(); // 0x00690940 x2
    sub_0041D9C0(); // 0x0041D9C0
    sub_00837BC0(); // 0x00837BC0
    sub_008379F0(); // 0x008379F0
    sub_004122B0(); // 0x004122B0
    sub_00617C60(); // 0x00617C60

// ---- region L_00654B4A (0x00654B4A, lift 1940-2100) join
//      preds: L_0065493B, L_0065497C, L_00654A41
//      goto exits: L_00654BC7, L_00654BFD, L_00654C2B, L_00654C2D, L_00654C6B, L_00654D32
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x348 +0x810 +0xBE8
    (void)self->m_00CC; (void)self->m_0348; (void)self->m_0810; (void)self->m_0BE8;
//      globals: 0x992374 0x9BE4A0 0xA177E0 0xA18748 0xEAEEA8
    (void)g_992374; (void)g_9BE4A0; (void)g_A177E0; (void)g_A18748; (void)g_EAEEA8;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90
    sub_00412300(); // 0x00412300
    sub_008388D0(); // 0x008388D0
    ApplyIndexedValue(); // 0x0076B750
    sub_0065F250(); // 0x0065F250
    sub_00433D40(); // 0x00433D40
    sub_00433D20(); // 0x00433D20
    sub_0040F960(); // 0x0040F960

// ---- region L_00654D32 (0x00654D32, lift 2101-2220) join
//      preds: L_006548D5, L_00654C6B
//      goto exits: L_00654DED, L_00654E37, L_00654E5C, L_00654E6D, L_00654EA7
//      reconstructed below at the structural level.
//      indirect call site(s): 00654D3E
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x946774 0xA177E0
    (void)g_946774; (void)g_A177E0;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90 x6

// ---- region L_00654E6D (0x00654E6D, lift 2221-2281) join
//      preds: L_00654E37, L_00654E5C
//      goto exits: L_00654EF1, L_00654EFB, L_00654F01
//      reconstructed below at the structural level.
//      indirect call site(s): 00654EBF
//      globals: 0xA176A0 0xA17740 0xA17AE8
    (void)g_A176A0; (void)g_A17740; (void)g_A17AE8;

// ---- region L_00654F01 (0x00654F01, lift 2282-2363) join
//      preds: L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//      goto exits: L_00654F8F, L_00654FA8, L_00655029, L_00655042
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xFC +0x100
    (void)self->m_00CC; (void)self->m_00FC; (void)self->m_0100;
//      calls (guest VA order):
    sub_00658EB0(); // 0x00658EB0 x2
    sub_004188E0(); // 0x004188E0 x2
    sub_004C1920(); // 0x004C1920 x2
    sub_004C1B30(); // 0x004C1B30 x2
    sub_0041D9C0(); // 0x0041D9C0 x2

// ---- region L_00655042 (0x00655042, lift 2364-2557) join
//      preds: L_00654F01, L_00654FA8
//      goto exits: L_00655068, L_0065506B, L_0065508F, L_006550B0, L_006550B2, L_00655100, L_0065510A, L_0065513C, L_00655183, L_00655185, L_0065519A, L_006551B5, L_006551B7, L_006551CC, L_006551F6, L_00655206, L_00655221, L_00655223, L_00655235, L_00655250 ...
//      reconstructed below at the structural level.
//      indirect call site(s): 006550E4, 006550FE, 0065512E
//      @this ebx fields: +0xD0 +0x34C +0x810 +0x848 +0x85C +0x9E4 +0xC1C
    (void)self->m_00D0; (void)self->m_034C; (void)self->m_0810; (void)self->m_0848; (void)self->m_085C; (void)self->m_09E4;
    (void)self->m_0C1C;
//      globals: 0xA176A0
    (void)g_A176A0;
//      calls (guest VA order):
    sub_00642B30(); // 0x00642B30
    sub_00642870(); // 0x00642870

// ---- region L_00655272 (0x00655272, lift 2558-2559) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00655274 (0x00655274, lift 2560-2561) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0065527B (0x0065527B, lift 2562-2687) join
//      preds: L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
//      goto exits: L_006552A9, L_00655312, L_0065532E, L_0065534A, L_0065537F, L_006553B4, L_006553B6
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0xEC +0xF0 +0x890 +0x894 +0x898 +0xC3C +0xC78
    (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0890; (void)self->m_0894; (void)self->m_0898;
    (void)self->m_0C3C; (void)self->m_0C78;
//      calls (guest VA order):
    sub_0064BBF0(); // 0x0064BBF0
    DispatchListNodes(); // 0x00677210
    sub_0066EB40(); // 0x0066EB40
    sub_0066EC40(); // 0x0066EC40
    sub_0066ED70(); // 0x0066ED70
    sub_00671940(); // 0x00671940
    sub_00405B40(); // 0x00405B40
    sub_008C68A1(); // 0x008C68A1

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 2440 lines, 132 labels; @branches 125, @indirect 10.
// ABI: ret 0xC (3 stack dwords), 2 guest argument dword(s) beside the object.
// Frame: no prologue - this is a mid-body entry point; it runs on the frame of the caller-side path and returns through the shared epilogue.
// Family: one of the 20 entries into the shared car body that ends at 0x00655400 (same code, different entry states).
// First join/state head: L_00651265 (lift line 52).
// Loop heads (labels with a back edge): 4: L_0065144E, L_00651458, L_00654547, L_00654549
// Exit: 006553E7.
//
// @lift 0065120E
// @this ebx
// @class clMakeCarBaseGiant
// @branches 125
// @indirect 10
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_00651265 (0x00651265): <- L_00651210, L_00651246
//   L_00651317 (0x00651317): <- L_00651265, L_00651300
//   L_006513F9 (0x006513F9): <- L_006513AC, L_006513DC
//   L_006513FD (0x006513FD): <- L_006513AC, L_006513DC
//   L_0065144E (0x0065144E): <- L_006514A6  [loop back: L_006514A6]
//   L_00651458 (0x00651458): <- L_006513FD, L_006514A6  [loop back: L_006514A6]
//   L_00651559 (0x00651559): <- L_00651526, L_00651542
//   L_00651561 (0x00651561): <- L_006514C5, L_006514F4
//   L_0065156F (0x0065156F): <- L_00651491, L_00651514
//   L_00653BD5 (0x00653BD5): <- L_006516BD, L_006517A0, L_006517C2
//   L_006543B7 (0x006543B7): <- L_00654293, L_00654397
//   L_00654547 (0x00654547): <- L_006545DC  [loop back: L_006545DC]
//   L_00654549 (0x00654549): <- L_006545DC  [loop back: L_006545DC]
//   L_0065465B (0x0065465B): <- L_00654549, L_006545F2
//   L_006548D5 (0x006548D5): <- L_00654863, L_006548A1, L_006548AB
//   L_00654B4A (0x00654B4A): <- L_0065493B, L_0065497C, L_00654A41
//   L_00654D32 (0x00654D32): <- L_006548D5, L_00654C6B
//   L_00654E6D (0x00654E6D): <- L_00654E37, L_00654E5C
//   L_00654F01 (0x00654F01): <- L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//   L_00655042 (0x00655042): <- L_00654F01, L_00654FA8
//   L_00655272 (0x00655272): <- L_00655235, L_00655250, L_0065525E
//   L_00655274 (0x00655274): <- L_00655235, L_00655250, L_0065525E
//   L_0065527B (0x0065527B): <- L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
// ===== loops (head, back edges, span of the loop region) ===================
//   L_0065144E (0x0065144E): head line 279, back from L_006514A6, span 279-324
//   L_00651458 (0x00651458): head line 281, back from L_006514A6, span 281-324
//   L_00654547 (0x00654547): head line 1271, back from L_006545DC, span 1271-1316
//   L_00654549 (0x00654549): head line 1276, back from L_006545DC, span 1276-1316
uint32_t SharedCarBodyEntry_0065120E(clMakeCarBaseGiant *self, ...)
{
    (void)self;
// ---- entry region (0x0065120E, lift 1-51)
//      goto exits: L_00651246, L_0065125B, L_00651265
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651265 (0x00651265, lift 52-131) join
//      preds: L_00651210, L_00651246
//      goto exits: L_00651300, L_00651315, L_00651317
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0x992668
    (void)g_992668;
//      calls (guest VA order):
    sub_0040FA40(); // 0x0040FA40 x2

// ---- region L_00651317 (0x00651317, lift 132-242) join
//      preds: L_00651265, L_00651300
//      goto exits: L_00651348, L_00651357, L_006513AC, L_006513DC, L_006513F9, L_006513FD
//      reconstructed below at the structural level.
//      indirect call site(s): 00651385, 006513A2
//      globals: 0x9434CC 0x943658 0x9BE4A0 0xA102E0 0xA10334 0xA17D20 0xA18208
    (void)g_9434CC; (void)g_943658; (void)g_9BE4A0; (void)g_A102E0; (void)g_A10334; (void)g_A17D20; (void)g_A18208;
//      calls (guest VA order):
    sub_00412300(); // 0x00412300
    sub_008F1BD6(); // 0x008F1BD6 x2

// ---- region L_006513F9 (0x006513F9, lift 243-250) join
//      preds: L_006513AC, L_006513DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006513FD (0x006513FD, lift 251-278) join
//      preds: L_006513AC, L_006513DC
//      goto exits: L_00651458, L_006514A6
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;
//      globals: 0xA17C60 0xA17F10
    (void)g_A17C60; (void)g_A17F10;
//      calls (guest VA order):
    sub_008F1C06(); // 0x008F1C06

// ---- region L_0065144E (0x0065144E, lift 279-280) LOOP HEAD (back edge from L_006514A6)
//      preds: L_006514A6
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;

// ---- region L_00651458 (0x00651458, lift 281-427) join LOOP HEAD (back edge from L_006514A6)
//      preds: L_006513FD, L_006514A6
//      goto exits: L_0065144E, L_00651458, L_00651491, L_006514C5, L_006514F1, L_006514F4, L_006514FE, L_00651514, L_00651526, L_00651542, L_00651559, L_00651561, L_0065156F
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;
//      globals: 0x9915B4 0xA17A50 0xA18480
    (void)g_9915B4; (void)g_A17A50; (void)g_A18480;

// ---- region L_00651559 (0x00651559, lift 428-433) join
//      preds: L_00651526, L_00651542
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651561 (0x00651561, lift 434-443) join
//      preds: L_006514C5, L_006514F4
//      reconstructed below at the structural level.
//      globals: 0xA17740
    (void)g_A17740;

// ---- region L_0065156F (0x0065156F, lift 444-684) join
//      preds: L_00651491, L_00651514
//      goto exits: L_00651662, L_00651664, L_006516BB, L_006516BD, L_006517A0, L_006517C2, L_00653BD5
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x992374 0xA176E0 0xA17740 0xA17748 0xA177D8 0xA178D0 0xA17CD8 0xA17E10 0xA17EA8 0xA18708 0xA18790 0xA18798
    (void)g_94677C; (void)g_992374; (void)g_A176E0; (void)g_A17740; (void)g_A17748; (void)g_A177D8; (void)g_A178D0; (void)g_A17CD8; (void)g_A17E10; (void)g_A17EA8; (void)g_A18708; (void)g_A18790; (void)g_A18798;
//      calls (guest VA order):
    sub_00833030(); // 0x00833030 x2
    CipowThunk(); // 0x008F1C0C x3

// ---- region L_00653BD5 (0x00653BD5, lift 685-1144) join
//      preds: L_006516BD, L_006517A0, L_006517C2
//      goto exits: L_00653DED, L_00653EF1, L_00653EF3, L_00653F28, L_00653F2A, L_00653FA8, L_0065400E, L_00654010, L_00654045, L_00654047, L_006540C0, L_0065423C, L_00654243, L_00654258, L_00654285, L_00654293, L_00654395, L_00654397, L_006543B3, L_006543B7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xF8 +0x558 +0x810 +0x844 +0x89C +0xBE8 +0xC3C
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00F8; (void)self->m_0558; (void)self->m_0810; (void)self->m_0844;
    (void)self->m_089C; (void)self->m_0BE8; (void)self->m_0C3C;
//      globals: 0x625D90 0x98BCBC 0xA176A0 0xA17CE8 0xA90960
    (void)g_625D90; (void)g_98BCBC; (void)g_A176A0; (void)g_A17CE8; (void)g_A90960;
//      calls (guest VA order):
    sub_00837FE0(); // 0x00837FE0
    sub_005E3EB0(); // 0x005E3EB0 x4
    sub_00838050(); // 0x00838050
    sub_008380C0(); // 0x008380C0 x2
    sub_0040F9C0(); // 0x0040F9C0 x2
    sub_0040F960(); // 0x0040F960 x2
    DestroySequenceVector(); // 0x008C69E3
    sub_0061EE60(); // 0x0061EE60
    sub_00837CA0(); // 0x00837CA0
    sub_004188E0(); // 0x004188E0 x12
    sub_006499A0(); // 0x006499A0
    sub_0065FC90(); // 0x0065FC90

// ---- region L_006543B7 (0x006543B7, lift 1145-1270) join
//      preds: L_00654293, L_00654397
//      goto exits: L_006544E4, L_0065451E, L_006545DC, L_006545F2
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBEC
    (void)self->m_0BEC;
//      globals: 0xA177F0 0xA17840 0xA17A98
    (void)g_A177F0; (void)g_A17840; (void)g_A17A98;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0
    sub_008F1BFA(); // 0x008F1BFA x2

// ---- region L_00654547 (0x00654547, lift 1271-1275) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00654549 (0x00654549, lift 1276-1359) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      goto exits: L_00654547, L_00654549, L_0065465B
//      reconstructed below at the structural level.
//      @this ebx fields: +0x628 +0x62C +0x630 +0x634 +0x638 +0x63C
    (void)self->m_0628; (void)self->m_062C; (void)self->m_0630; (void)self->m_0634; (void)self->m_0638; (void)self->m_063C;
//      globals: 0xA176A0 0xA179A8
    (void)g_A176A0; (void)g_A179A8;
//      calls (guest VA order):
    Vec3Subtract(); // 0x00410140
    sub_0040F960(); // 0x0040F960

// ---- region L_0065465B (0x0065465B, lift 1360-1537) join
//      preds: L_00654549, L_006545F2
//      goto exits: L_00654738, L_00654763, L_0065477C, L_0065478D, L_006547A2, L_006547C0, L_006547CF, L_006547EE, L_00654861, L_00654863, L_0065488A, L_006548A1, L_006548AB, L_006548D5, L_006550C5
//      reconstructed below at the structural level.
//      indirect call site(s): 006547DD, 006547EC, 006547F5
//      @this ebx fields: +0x9C +0xEC +0xF0 +0x348 +0x844 +0xBF4
    (void)self->m_009C; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0348; (void)self->m_0844; (void)self->m_0BF4;
//      globals: 0xA17738 0xA17A68 0xA17DA4
    (void)g_A17738; (void)g_A17A68; (void)g_A17DA4;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0 x4
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_0076A420(); // 0x0076A420
    sub_0065E110(); // 0x0065E110

// ---- region L_006548D5 (0x006548D5, lift 1538-1692) join
//      preds: L_00654863, L_006548A1, L_006548AB
//      goto exits: L_0065493B, L_0065497C, L_00654A41, L_00654A9A, L_00654B4A, L_00654D32, L_00654EB8
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C +0xCC +0xFC +0x38C +0x48C +0x810
    (void)self->m_009C; (void)self->m_00CC; (void)self->m_00FC; (void)self->m_038C; (void)self->m_048C; (void)self->m_0810;
//      globals: 0x98CF10 0x99A784 0x9BE4A0 0xA17738
    (void)g_98CF10; (void)g_99A784; (void)g_9BE4A0; (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420
    sub_0076A1C0(); // 0x0076A1C0
    sub_00672660(); // 0x00672660
    sub_00833030(); // 0x00833030
    sub_00668C90(); // 0x00668C90
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    sub_008386E0(); // 0x008386E0 x2
    sub_00690940(); // 0x00690940 x2
    sub_0041D9C0(); // 0x0041D9C0
    sub_00837BC0(); // 0x00837BC0
    sub_008379F0(); // 0x008379F0
    sub_004122B0(); // 0x004122B0
    sub_00617C60(); // 0x00617C60

// ---- region L_00654B4A (0x00654B4A, lift 1693-1853) join
//      preds: L_0065493B, L_0065497C, L_00654A41
//      goto exits: L_00654BC7, L_00654BFD, L_00654C2B, L_00654C2D, L_00654C6B, L_00654D32
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x348 +0x810 +0xBE8
    (void)self->m_00CC; (void)self->m_0348; (void)self->m_0810; (void)self->m_0BE8;
//      globals: 0x992374 0x9BE4A0 0xA177E0 0xA18748 0xEAEEA8
    (void)g_992374; (void)g_9BE4A0; (void)g_A177E0; (void)g_A18748; (void)g_EAEEA8;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90
    sub_00412300(); // 0x00412300
    sub_008388D0(); // 0x008388D0
    ApplyIndexedValue(); // 0x0076B750
    sub_0065F250(); // 0x0065F250
    sub_00433D40(); // 0x00433D40
    sub_00433D20(); // 0x00433D20
    sub_0040F960(); // 0x0040F960

// ---- region L_00654D32 (0x00654D32, lift 1854-1973) join
//      preds: L_006548D5, L_00654C6B
//      goto exits: L_00654DED, L_00654E37, L_00654E5C, L_00654E6D, L_00654EA7
//      reconstructed below at the structural level.
//      indirect call site(s): 00654D3E
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x946774 0xA177E0
    (void)g_946774; (void)g_A177E0;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90 x6

// ---- region L_00654E6D (0x00654E6D, lift 1974-2034) join
//      preds: L_00654E37, L_00654E5C
//      goto exits: L_00654EF1, L_00654EFB, L_00654F01
//      reconstructed below at the structural level.
//      indirect call site(s): 00654EBF
//      globals: 0xA176A0 0xA17740 0xA17AE8
    (void)g_A176A0; (void)g_A17740; (void)g_A17AE8;

// ---- region L_00654F01 (0x00654F01, lift 2035-2116) join
//      preds: L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//      goto exits: L_00654F8F, L_00654FA8, L_00655029, L_00655042
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xFC +0x100
    (void)self->m_00CC; (void)self->m_00FC; (void)self->m_0100;
//      calls (guest VA order):
    sub_00658EB0(); // 0x00658EB0 x2
    sub_004188E0(); // 0x004188E0 x2
    sub_004C1920(); // 0x004C1920 x2
    sub_004C1B30(); // 0x004C1B30 x2
    sub_0041D9C0(); // 0x0041D9C0 x2

// ---- region L_00655042 (0x00655042, lift 2117-2310) join
//      preds: L_00654F01, L_00654FA8
//      goto exits: L_00655068, L_0065506B, L_0065508F, L_006550B0, L_006550B2, L_00655100, L_0065510A, L_0065513C, L_00655183, L_00655185, L_0065519A, L_006551B5, L_006551B7, L_006551CC, L_006551F6, L_00655206, L_00655221, L_00655223, L_00655235, L_00655250 ...
//      reconstructed below at the structural level.
//      indirect call site(s): 006550E4, 006550FE, 0065512E
//      @this ebx fields: +0xD0 +0x34C +0x810 +0x848 +0x85C +0x9E4 +0xC1C
    (void)self->m_00D0; (void)self->m_034C; (void)self->m_0810; (void)self->m_0848; (void)self->m_085C; (void)self->m_09E4;
    (void)self->m_0C1C;
//      globals: 0xA176A0
    (void)g_A176A0;
//      calls (guest VA order):
    sub_00642B30(); // 0x00642B30
    sub_00642870(); // 0x00642870

// ---- region L_00655272 (0x00655272, lift 2311-2312) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00655274 (0x00655274, lift 2313-2314) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0065527B (0x0065527B, lift 2315-2440) join
//      preds: L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
//      goto exits: L_006552A9, L_00655312, L_0065532E, L_0065534A, L_0065537F, L_006553B4, L_006553B6
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0xEC +0xF0 +0x890 +0x894 +0x898 +0xC3C +0xC78
    (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0890; (void)self->m_0894; (void)self->m_0898;
    (void)self->m_0C3C; (void)self->m_0C78;
//      calls (guest VA order):
    sub_0064BBF0(); // 0x0064BBF0
    DispatchListNodes(); // 0x00677210
    sub_0066EB40(); // 0x0066EB40
    sub_0066EC40(); // 0x0066EC40
    sub_0066ED70(); // 0x0066ED70
    sub_00671940(); // 0x00671940
    sub_00405B40(); // 0x00405B40
    sub_008C68A1(); // 0x008C68A1

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 2435 lines, 150 labels; @branches 118, @indirect 11.
// ABI: no epilogue in this extent - the body tail-jumps into 0x0065156F (shared-body entry); the stack cleanup belongs to that path.
// Frame: no prologue - this is a mid-body entry point; it runs on the frame of the caller-side path and returns through the shared epilogue.
// First join/state head: L_00650239 (lift line 188).
// Loop heads (labels with a back edge): 9: L_0065049F, L_0065055A, L_00650879, L_00650907, L_00650B50, L_0065120E, L_00651210, L_0065144E, L_00651458
// Exit: 00651161.
//
// @lift 00650039
// @this ebx
// @class clMakeCarBaseGiant
// @branches 118
// @indirect 11
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_00650239 (0x00650239): <- L_006501CA, L_00650228
//   L_00650280 (0x00650280): <- L_00650239, L_00650271
//   L_00650331 (0x00650331): <- L_006502FB, L_00650316
//   L_006503AC (0x006503AC): <- L_0065034A, L_00650376
//   L_00650408 (0x00650408): <- L_006503DE, L_006503FC
//   L_0065049F (0x0065049F): <- L_006504F3  [loop back: L_006504F3]
//   L_0065055A (0x0065055A): <- L_0065058C  [loop back: L_0065058C]
//   L_006506E5 (0x006506E5): <- L_006506B5, L_006506D6
//   L_00650758 (0x00650758): <- L_00650728, L_0065074B
//   L_00650795 (0x00650795): <- L_00650758, L_00650786
//   L_006507D1 (0x006507D1): <- L_00650795, L_006507B6
//   L_00650858 (0x00650858): <- L_00650808, L_0065084B
//   L_00650879 (0x00650879): <- L_00650879  [loop back: L_00650879]
//   L_00650907 (0x00650907): <- L_0065093B  [loop back: L_0065093B]
//   L_00650947 (0x00650947): <- L_006508D3, L_00650907, L_0065091C
//   L_006509F2 (0x006509F2): <- L_006509AC, L_006509D9
//   L_00650B50 (0x00650B50): <- L_00650B50  [loop back: L_00650B50]
//   L_00650D53 (0x00650D53): <- L_00650B67, L_00650D40
//   L_00650F58 (0x00650F58): <- L_00650F28, L_00650F3F
//   L_00650F9F (0x00650F9F): <- L_00650F58, L_00650F8C
//   L_00650FEC (0x00650FEC): <- L_00650F9F, L_00650FD1
//   L_006511F7 (0x006511F7): <- L_006511BB, L_006511E4
//   L_0065120E (0x0065120E): <- L_00651237  [loop back: L_00651237]
//   L_00651210 (0x00651210): <- L_00651237  [loop back: L_00651237]
//   L_00651265 (0x00651265): <- L_00651210, L_00651246
//   L_00651317 (0x00651317): <- L_00651265, L_00651300
//   L_006513F9 (0x006513F9): <- L_006513AC, L_006513DC
//   L_006513FD (0x006513FD): <- L_006513AC, L_006513DC
//   L_0065144E (0x0065144E): <- L_006514A6  [loop back: L_006514A6]
//   L_00651458 (0x00651458): <- L_006513FD, L_006514A6  [loop back: L_006514A6]
//   L_00651559 (0x00651559): <- L_00651526, L_00651542
//   L_00651561 (0x00651561): <- L_006514C5, L_006514F4
// ===== loops (head, back edges, span of the loop region) ===================
//   L_0065049F (0x0065049F): head line 480, back from L_006504F3, span 480-515
//   L_0065055A (0x0065055A): head line 556, back from L_0065058C, span 556-588
//   L_00650879 (0x00650879): head line 1039, back from L_00650879, span 1039-1039
//   L_00650907 (0x00650907): head line 1111, back from L_0065093B, span 1111-1145
//   L_00650B50 (0x00650B50): head line 1395, back from L_00650B50, span 1395-1395
//   L_0065120E (0x0065120E): head line 1979, back from L_00651237, span 1979-2008
//   L_00651210 (0x00651210): head line 1985, back from L_00651237, span 1985-2008
//   L_0065144E (0x0065144E): head line 2267, back from L_006514A6, span 2267-2312
//   L_00651458 (0x00651458): head line 2269, back from L_006514A6, span 2269-2312
uint32_t CarBodyEntry_00650039(clMakeCarBaseGiant *self, ...)
{
    (void)self;
// ---- entry region (0x00650039, lift 1-187)
//      goto exits: L_00650078, L_00650088, L_00650120, L_00650144, L_00650188, L_00650198, L_006501CA, L_00650228, L_00650239, L_00651057
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xEC +0xF0 +0x3A4 +0x848 +0x854 +0x858 +0x85C +0xBEC +0xBF4
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_03A4; (void)self->m_0848;
    (void)self->m_0854; (void)self->m_0858; (void)self->m_085C; (void)self->m_0BEC; (void)self->m_0BF4;
//      globals: 0xEAED9C
    (void)g_EAED9C;
//      calls (guest VA order):
    sub_0065E010(); // 0x0065E010
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_00658FA0(); // 0x00658FA0
    sub_0065D870(); // 0x0065D870
    sub_00648E60(); // 0x00648E60
    SyncFromGlobal(); // 0x00648B70
    sub_006417F0(); // 0x006417F0
    sub_00642920(); // 0x00642920
    CopyTargetVec3(); // 0x00874140
    sub_00649180(); // 0x00649180
    sub_0064A3D0(); // 0x0064A3D0
    sub_00620AD0(); // 0x00620AD0
    CipowThunk(); // 0x008F1C0C

// ---- region L_00650239 (0x00650239, first insn 0x0065023B, lift 188-239) join
//      preds: L_006501CA, L_00650228
//      goto exits: L_00650271, L_00650280
//      reconstructed below at the structural level.
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C

// ---- region L_00650280 (0x00650280, lift 240-298) join
//      preds: L_00650239, L_00650271
//      goto exits: L_006502FB, L_00650316, L_00650331
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x94677C 0x996C30 0xA17740
    (void)g_94677C; (void)g_996C30; (void)g_A17740;

// ---- region L_00650331 (0x00650331, lift 299-372) join
//      preds: L_006502FB, L_00650316
//      goto exits: L_0065034A, L_00650376, L_006503A8, L_006503AA, L_006503AC
//      reconstructed below at the structural level.
//      @this ebx fields: +0x814
    (void)self->m_0814;
//      globals: 0x992264 0xA176D8
    (void)g_992264; (void)g_A176D8;

// ---- region L_006503AC (0x006503AC, lift 373-418) join
//      preds: L_0065034A, L_00650376
//      goto exits: L_006503D4, L_006503DE, L_006503FC, L_00650406, L_00650408
//      reconstructed below at the structural level.
//      @this ebx fields: +0x810
    (void)self->m_0810;
//      globals: 0xA17738
    (void)g_A17738;

// ---- region L_00650408 (0x00650408, lift 419-479) join
//      preds: L_006503DE, L_006503FC
//      goto exits: L_00650437, L_0065043A, L_0065048E, L_0065049D, L_006504F3
//      reconstructed below at the structural level.
//      indirect call site(s): 00650424, 0065043A
//      @this ebx fields: +0x484 +0xAEC
    (void)self->m_0484; (void)self->m_0AEC;
//      globals: 0xA17748 0xA178C0 0xA179B0
    (void)g_A17748; (void)g_A178C0; (void)g_A179B0;
//      calls (guest VA order):
    __ftol2(); // 0x008F1A20

// ---- region L_0065049F (0x0065049F, lift 480-555) LOOP HEAD (back edge from L_006504F3)
//      preds: L_006504F3
//      goto exits: L_0065049F, L_006504D5, L_006504FC, L_006504FF, L_00650556, L_00650588, L_0065058C
//      reconstructed below at the structural level.
//      indirect call site(s): 006504BB, 006504E8
//      @this ebx fields: +0xAEC +0xAED +0xC44
    (void)self->m_0AEC; (void)self->m_0AED; (void)self->m_0C44;
//      globals: 0xA178C0 0xA179B0
    (void)g_A178C0; (void)g_A179B0;
//      calls (guest VA order):
    CarIdToIndex(); // 0x00672B00
    GetCarTableEntry(); // 0x00625970
    __ftol2(); // 0x008F1A20

// ---- region L_0065055A (0x0065055A, lift 556-767) LOOP HEAD (back edge from L_0065058C)
//      preds: L_0065058C
//      goto exits: L_0065055A, L_00650595, L_00650598, L_006505DB, L_00650623, L_00650626, L_00650667, L_00650669, L_0065066D, L_00650687, L_0065068C, L_006506AA, L_006506B5, L_006506D6, L_006506E5
//      reconstructed below at the structural level.
//      indirect call site(s): 00650572, 0065057D, 0065060D, 00650618
//      @this ebx fields: +0xCC +0x848 +0x85C +0xAED
    (void)self->m_00CC; (void)self->m_0848; (void)self->m_085C; (void)self->m_0AED;
//      globals: 0xA17880 0xA178C0 0xA17990 0xA179B0
    (void)g_A17880; (void)g_A178C0; (void)g_A17990; (void)g_A179B0;
//      calls (guest VA order):
    __ftol2(); // 0x008F1A20 x2
    helper_clItemObsess_0064B720(); // 0x0064B720 x2

// ---- region L_006506E5 (0x006506E5, lift 768-857) join
//      preds: L_006506B5, L_006506D6
//      goto exits: L_00650715, L_00650726, L_00650728, L_0065074B, L_00650758, L_006507EC
//      reconstructed below at the structural level.
//      globals: 0xA176D8 0xA17D60 0xA17F58
    (void)g_A176D8; (void)g_A17D60; (void)g_A17F58;

// ---- region L_00650758 (0x00650758, lift 858-905) join
//      preds: L_00650728, L_0065074B
//      goto exits: L_00650786, L_00650795
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650795 (0x00650795, lift 906-948) join
//      preds: L_00650758, L_00650786
//      goto exits: L_006507B6, L_006507CF, L_006507D1
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006507D1 (0x006507D1, lift 949-1022) join
//      preds: L_00650795, L_006507B6
//      goto exits: L_00650808, L_0065084B, L_00650858
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA17738 0xA177E0
    (void)g_A17738; (void)g_A177E0;

// ---- region L_00650858 (0x00650858, lift 1023-1038) join
//      preds: L_00650808, L_0065084B
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBF4
    (void)self->m_0BF4;
//      globals: 0x996C70
    (void)g_996C70;

// ---- region L_00650879 (0x00650879, lift 1039-1110) LOOP HEAD (back edge from L_00650879)
//      preds: L_00650879
//      goto exits: L_00650879, L_0065088A, L_006508A5, L_006508D3, L_006508FF, L_0065091C, L_00650947
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C
    (void)self->m_048C;
//      globals: 0x996C74 0x996CDC 0xA17C30 0xA187B0 0xEAEF50
    (void)g_996C74; (void)g_996CDC; (void)g_A17C30; (void)g_A187B0; (void)g_EAEF50;

// ---- region L_00650907 (0x00650907, lift 1111-1157) LOOP HEAD (back edge from L_0065093B)
//      preds: L_0065093B
//      goto exits: L_00650907, L_0065093B, L_00650945, L_00650947
//      reconstructed below at the structural level.
//      globals: 0x99265C 0xA17F40
    (void)g_99265C; (void)g_A17F40;

// ---- region L_00650947 (0x00650947, lift 1158-1280) join
//      preds: L_006508D3, L_00650907, L_0065091C
//      goto exits: L_00650986, L_00650988, L_006509A6, L_006509A8, L_006509AA, L_006509AC, L_006509D9, L_006509F0, L_006509F2
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x996C30 0xA17740
    (void)g_94677C; (void)g_996C30; (void)g_A17740;

// ---- region L_006509F2 (0x006509F2, lift 1281-1394) join
//      preds: L_006509AC, L_006509D9
//      goto exits: L_00650A18, L_00650A29, L_00650A2B, L_00650AB1, L_00650AB3, L_00650AE1, L_00650B02, L_00650B67, L_00651002
//      reconstructed below at the structural level.
//      indirect call site(s): 00650AD9
//      @this ebx fields: +0xCC +0xEC +0xF0 +0x810 +0x848
    (void)self->m_00CC; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0810; (void)self->m_0848;
//      globals: 0x64ED00 0xEAEDF4 0xEAEF40
    (void)g_64ED00; (void)g_EAEDF4; (void)g_EAEF40;
//      calls (guest VA order):
    sub_0087CB40(); // 0x0087CB40

// ---- region L_00650B50 (0x00650B50, lift 1395-1538) LOOP HEAD (back edge from L_00650B50)
//      preds: L_00650B50
//      goto exits: L_00650B50, L_00650D40, L_00650D51, L_00650D53, L_00650EB0
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x46D
    (void)self->m_00CC; (void)self->m_046D;
//      globals: 0xA177D8 0xA17868
    (void)g_A177D8; (void)g_A17868;
//      calls (guest VA order):
    sub_0087CB40(); // 0x0087CB40

// ---- region L_00650D53 (0x00650D53, lift 1539-1716) join
//      preds: L_00650B67, L_00650D40
//      goto exits: L_00650EB2, L_00650EDB, L_00650EDD, L_00650EE9, L_00650EEC, L_00650F11, L_00650F26, L_00650F28, L_00650F3F, L_00650F58
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0x390 +0x810 +0x910 +0x914 +0x918 +0x950 +0x954 +0x958
    (void)self->m_00D0; (void)self->m_0390; (void)self->m_0810; (void)self->m_0910; (void)self->m_0914; (void)self->m_0918;
    (void)self->m_0950; (void)self->m_0954; (void)self->m_0958;
//      globals: 0xEAEDA0
    (void)g_EAEDA0;
//      calls (guest VA order):
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    StoreSubValue(); // 0x00676BF0

// ---- region L_00650F58 (0x00650F58, lift 1717-1752) join
//      preds: L_00650F28, L_00650F3F
//      goto exits: L_00650F8C, L_00650F9F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650F9F (0x00650F9F, lift 1753-1792) join
//      preds: L_00650F58, L_00650F8C
//      goto exits: L_00650FD1, L_00650FEA, L_00650FEC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650FEC (0x00650FEC, lift 1793-1961) join
//      preds: L_00650F9F, L_00650FD1
//      goto exits: L_00651022, L_0065104A, L_00651088, L_00651099, L_006510B6, L_006511BB, L_006511E4, L_006511F7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xAAC +0xBF0
    (void)self->m_00CC; (void)self->m_0AAC; (void)self->m_0BF0;
//      globals: 0xA5C384 0xEAED9C 0xEAFF00 0xEAFF44
    (void)g_A5C384; (void)g_EAED9C; (void)g_EAFF00; (void)g_EAFF44;
//      calls (guest VA order):
    ResetTransformFloats(); // 0x00881BB0
    ForwardFloatToSlot1(); // 0x0065DF70
    sub_00633E70(); // 0x00633E70
    sub_0065B120(); // 0x0065B120
    clCarActDamageInSky__update(); // 0x00648AB0 x2
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_00653BE7(); // 0x00653BE7
    sub_006517D9(); // 0x006517D9
    AbsFloat(); // 0x0041F220
    CipowThunk(); // 0x008F1C0C

// ---- region L_006511F7 (0x006511F7, lift 1962-1978) join
//      preds: L_006511BB, L_006511E4
//      goto exits: L_00651237
//      reconstructed below at the structural level.
//      globals: 0xA177F0
    (void)g_A177F0;

// ---- region L_0065120E (0x0065120E, lift 1979-1984) LOOP HEAD (back edge from L_00651237)
//      preds: L_00651237
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651210 (0x00651210, lift 1985-2039) LOOP HEAD (back edge from L_00651237)
//      preds: L_00651237
//      goto exits: L_0065120E, L_00651210, L_00651246, L_0065125B, L_00651265
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651265 (0x00651265, lift 2040-2119) join
//      preds: L_00651210, L_00651246
//      goto exits: L_00651300, L_00651315, L_00651317
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0x992668
    (void)g_992668;
//      calls (guest VA order):
    sub_0040FA40(); // 0x0040FA40 x2

// ---- region L_00651317 (0x00651317, lift 2120-2230) join
//      preds: L_00651265, L_00651300
//      goto exits: L_00651348, L_00651357, L_006513AC, L_006513DC, L_006513F9, L_006513FD
//      reconstructed below at the structural level.
//      indirect call site(s): 00651385, 006513A2
//      globals: 0x9434CC 0x943658 0x9BE4A0 0xA102E0 0xA10334 0xA17D20 0xA18208
    (void)g_9434CC; (void)g_943658; (void)g_9BE4A0; (void)g_A102E0; (void)g_A10334; (void)g_A17D20; (void)g_A18208;
//      calls (guest VA order):
    sub_00412300(); // 0x00412300
    sub_008F1BD6(); // 0x008F1BD6 x2

// ---- region L_006513F9 (0x006513F9, lift 2231-2238) join
//      preds: L_006513AC, L_006513DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006513FD (0x006513FD, lift 2239-2266) join
//      preds: L_006513AC, L_006513DC
//      goto exits: L_00651458, L_006514A6
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;
//      globals: 0xA17C60 0xA17F10
    (void)g_A17C60; (void)g_A17F10;
//      calls (guest VA order):
    sub_008F1C06(); // 0x008F1C06

// ---- region L_0065144E (0x0065144E, lift 2267-2268) LOOP HEAD (back edge from L_006514A6)
//      preds: L_006514A6
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;

// ---- region L_00651458 (0x00651458, lift 2269-2415) join LOOP HEAD (back edge from L_006514A6)
//      preds: L_006513FD, L_006514A6
//      goto exits: L_0065144E, L_00651458, L_00651491, L_006514C5, L_006514F1, L_006514F4, L_006514FE, L_00651514, L_00651526, L_00651542, L_00651559, L_00651561
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;
//      globals: 0x9915B4 0xA17A50 0xA18480
    (void)g_9915B4; (void)g_A17A50; (void)g_A18480;
//      calls (guest VA order):
    sub_0065156F(); // 0x0065156F x2

// ---- region L_00651559 (0x00651559, lift 2416-2421) join
//      preds: L_00651526, L_00651542
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651561 (0x00651561, lift 2422-2435) join
//      preds: L_006514C5, L_006514F4
//      reconstructed below at the structural level.
//      globals: 0xA17740
    (void)g_A17740;
//      calls (guest VA order):
    sub_0065156F(); // 0x0065156F

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 1958 lines, 120 labels; @branches 93, @indirect 9.
// ABI: no epilogue in this extent - the body tail-jumps into 0x0065156F (shared-body entry); the stack cleanup belongs to that path.
// Frame: no prologue - this is a mid-body entry point; it runs on the frame of the caller-side path and returns through the shared epilogue.
// First join/state head: L_0065055A (lift line 80).
// Loop heads (labels with a back edge): 8: L_0065055A, L_00650879, L_00650907, L_00650B50, L_0065120E, L_00651210, L_0065144E, L_00651458
// Exit: 00651161.
//
// @lift 0065049F
// @this ebx
// @class clMakeCarBaseGiant
// @branches 93
// @indirect 9
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_0065055A (0x0065055A): <- L_0065058C  [loop back: L_0065058C]
//   L_006506E5 (0x006506E5): <- L_006506B5, L_006506D6
//   L_00650758 (0x00650758): <- L_00650728, L_0065074B
//   L_00650795 (0x00650795): <- L_00650758, L_00650786
//   L_006507D1 (0x006507D1): <- L_00650795, L_006507B6
//   L_00650858 (0x00650858): <- L_00650808, L_0065084B
//   L_00650879 (0x00650879): <- L_00650879  [loop back: L_00650879]
//   L_00650907 (0x00650907): <- L_0065093B  [loop back: L_0065093B]
//   L_00650947 (0x00650947): <- L_006508D3, L_00650907, L_0065091C
//   L_006509F2 (0x006509F2): <- L_006509AC, L_006509D9
//   L_00650B50 (0x00650B50): <- L_00650B50  [loop back: L_00650B50]
//   L_00650D53 (0x00650D53): <- L_00650B67, L_00650D40
//   L_00650F58 (0x00650F58): <- L_00650F28, L_00650F3F
//   L_00650F9F (0x00650F9F): <- L_00650F58, L_00650F8C
//   L_00650FEC (0x00650FEC): <- L_00650F9F, L_00650FD1
//   L_006511F7 (0x006511F7): <- L_006511BB, L_006511E4
//   L_0065120E (0x0065120E): <- L_00651237  [loop back: L_00651237]
//   L_00651210 (0x00651210): <- L_00651237  [loop back: L_00651237]
//   L_00651265 (0x00651265): <- L_00651210, L_00651246
//   L_00651317 (0x00651317): <- L_00651265, L_00651300
//   L_006513F9 (0x006513F9): <- L_006513AC, L_006513DC
//   L_006513FD (0x006513FD): <- L_006513AC, L_006513DC
//   L_0065144E (0x0065144E): <- L_006514A6  [loop back: L_006514A6]
//   L_00651458 (0x00651458): <- L_006513FD, L_006514A6  [loop back: L_006514A6]
//   L_00651559 (0x00651559): <- L_00651526, L_00651542
//   L_00651561 (0x00651561): <- L_006514C5, L_006514F4
// ===== loops (head, back edges, span of the loop region) ===================
//   L_0065055A (0x0065055A): head line 80, back from L_0065058C, span 80-112
//   L_00650879 (0x00650879): head line 563, back from L_00650879, span 563-563
//   L_00650907 (0x00650907): head line 635, back from L_0065093B, span 635-669
//   L_00650B50 (0x00650B50): head line 919, back from L_00650B50, span 919-919
//   L_0065120E (0x0065120E): head line 1502, back from L_00651237, span 1502-1531
//   L_00651210 (0x00651210): head line 1508, back from L_00651237, span 1508-1531
//   L_0065144E (0x0065144E): head line 1790, back from L_006514A6, span 1790-1835
//   L_00651458 (0x00651458): head line 1792, back from L_006514A6, span 1792-1835
uint32_t CarBodyEntry_0065049F(clMakeCarBaseGiant *self, ...)
{
    (void)self;
// ---- entry region (0x0065049F, lift 1-79)
//      goto exits: L_006504D5, L_006504FC, L_006504FF, L_00650556, L_00650588, L_0065058C
//      reconstructed below at the structural level.
//      indirect call site(s): 006504BB, 006504E8
//      @this ebx fields: +0xAED +0xC44
    (void)self->m_0AED; (void)self->m_0C44;
//      globals: 0xA178C0 0xA179B0
    (void)g_A178C0; (void)g_A179B0;
//      calls (guest VA order):
    CarIdToIndex(); // 0x00672B00
    GetCarTableEntry(); // 0x00625970
    __ftol2(); // 0x008F1A20

// ---- region L_0065055A (0x0065055A, lift 80-291) LOOP HEAD (back edge from L_0065058C)
//      preds: L_0065058C
//      goto exits: L_0065055A, L_00650595, L_00650598, L_006505DB, L_00650623, L_00650626, L_00650667, L_00650669, L_0065066D, L_00650687, L_0065068C, L_006506AA, L_006506B5, L_006506D6, L_006506E5
//      reconstructed below at the structural level.
//      indirect call site(s): 00650572, 0065057D, 0065060D, 00650618
//      @this ebx fields: +0xCC +0x848 +0x85C +0xAED
    (void)self->m_00CC; (void)self->m_0848; (void)self->m_085C; (void)self->m_0AED;
//      globals: 0xA17880 0xA178C0 0xA17990 0xA179B0
    (void)g_A17880; (void)g_A178C0; (void)g_A17990; (void)g_A179B0;
//      calls (guest VA order):
    __ftol2(); // 0x008F1A20 x2
    helper_clItemObsess_0064B720(); // 0x0064B720 x2

// ---- region L_006506E5 (0x006506E5, lift 292-381) join
//      preds: L_006506B5, L_006506D6
//      goto exits: L_00650715, L_00650726, L_00650728, L_0065074B, L_00650758, L_006507EC
//      reconstructed below at the structural level.
//      globals: 0xA176D8 0xA17D60 0xA17F58
    (void)g_A176D8; (void)g_A17D60; (void)g_A17F58;

// ---- region L_00650758 (0x00650758, lift 382-429) join
//      preds: L_00650728, L_0065074B
//      goto exits: L_00650786, L_00650795
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650795 (0x00650795, lift 430-472) join
//      preds: L_00650758, L_00650786
//      goto exits: L_006507B6, L_006507CF, L_006507D1
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006507D1 (0x006507D1, lift 473-546) join
//      preds: L_00650795, L_006507B6
//      goto exits: L_00650808, L_0065084B, L_00650858
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA17738 0xA177E0
    (void)g_A17738; (void)g_A177E0;

// ---- region L_00650858 (0x00650858, lift 547-562) join
//      preds: L_00650808, L_0065084B
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBF4
    (void)self->m_0BF4;
//      globals: 0x996C70
    (void)g_996C70;

// ---- region L_00650879 (0x00650879, lift 563-634) LOOP HEAD (back edge from L_00650879)
//      preds: L_00650879
//      goto exits: L_00650879, L_0065088A, L_006508A5, L_006508D3, L_006508FF, L_0065091C, L_00650947
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C
    (void)self->m_048C;
//      globals: 0x996C74 0x996CDC 0xA17C30 0xA187B0 0xEAEF50
    (void)g_996C74; (void)g_996CDC; (void)g_A17C30; (void)g_A187B0; (void)g_EAEF50;

// ---- region L_00650907 (0x00650907, lift 635-681) LOOP HEAD (back edge from L_0065093B)
//      preds: L_0065093B
//      goto exits: L_00650907, L_0065093B, L_00650945, L_00650947
//      reconstructed below at the structural level.
//      globals: 0x99265C 0xA17F40
    (void)g_99265C; (void)g_A17F40;

// ---- region L_00650947 (0x00650947, lift 682-804) join
//      preds: L_006508D3, L_00650907, L_0065091C
//      goto exits: L_00650986, L_00650988, L_006509A6, L_006509A8, L_006509AA, L_006509AC, L_006509D9, L_006509F0, L_006509F2
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x996C30 0xA17740
    (void)g_94677C; (void)g_996C30; (void)g_A17740;

// ---- region L_006509F2 (0x006509F2, lift 805-918) join
//      preds: L_006509AC, L_006509D9
//      goto exits: L_00650A18, L_00650A29, L_00650A2B, L_00650AB1, L_00650AB3, L_00650AE1, L_00650B02, L_00650B67, L_00651002
//      reconstructed below at the structural level.
//      indirect call site(s): 00650AD9
//      @this ebx fields: +0xCC +0xEC +0xF0 +0x810 +0x848
    (void)self->m_00CC; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0810; (void)self->m_0848;
//      globals: 0x64ED00 0xEAEDF4 0xEAEF40
    (void)g_64ED00; (void)g_EAEDF4; (void)g_EAEF40;
//      calls (guest VA order):
    sub_0087CB40(); // 0x0087CB40

// ---- region L_00650B50 (0x00650B50, lift 919-1062) LOOP HEAD (back edge from L_00650B50)
//      preds: L_00650B50
//      goto exits: L_00650B50, L_00650D40, L_00650D51, L_00650D53, L_00650EB0
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x46D
    (void)self->m_00CC; (void)self->m_046D;
//      globals: 0xA177D8 0xA17868
    (void)g_A177D8; (void)g_A17868;
//      calls (guest VA order):
    sub_0087CB40(); // 0x0087CB40

// ---- region L_00650D53 (0x00650D53, lift 1063-1240) join
//      preds: L_00650B67, L_00650D40
//      goto exits: L_00650EB2, L_00650EDB, L_00650EDD, L_00650EE9, L_00650EEC, L_00650F11, L_00650F26, L_00650F28, L_00650F3F, L_00650F58
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0x390 +0x810 +0x910 +0x914 +0x918 +0x950 +0x954 +0x958
    (void)self->m_00D0; (void)self->m_0390; (void)self->m_0810; (void)self->m_0910; (void)self->m_0914; (void)self->m_0918;
    (void)self->m_0950; (void)self->m_0954; (void)self->m_0958;
//      globals: 0xEAEDA0
    (void)g_EAEDA0;
//      calls (guest VA order):
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    StoreSubValue(); // 0x00676BF0

// ---- region L_00650F58 (0x00650F58, lift 1241-1276) join
//      preds: L_00650F28, L_00650F3F
//      goto exits: L_00650F8C, L_00650F9F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650F9F (0x00650F9F, lift 1277-1316) join
//      preds: L_00650F58, L_00650F8C
//      goto exits: L_00650FD1, L_00650FEA, L_00650FEC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650FEC (0x00650FEC, lift 1317-1484) join
//      preds: L_00650F9F, L_00650FD1
//      goto exits: L_00651022, L_0065104A, L_00651088, L_00651099, L_006510B6, L_006511BB, L_006511E4, L_006511F7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xAAC +0xBF0
    (void)self->m_00CC; (void)self->m_0AAC; (void)self->m_0BF0;
//      globals: 0xA5C384 0xEAED9C 0xEAFF00 0xEAFF44
    (void)g_A5C384; (void)g_EAED9C; (void)g_EAFF00; (void)g_EAFF44;
//      calls (guest VA order):
    ResetTransformFloats(); // 0x00881BB0
    ForwardFloatToSlot1(); // 0x0065DF70
    sub_00633E70(); // 0x00633E70
    sub_0065B120(); // 0x0065B120
    clCarActDamageInSky__update(); // 0x00648AB0 x2
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_00653BE7(); // 0x00653BE7
    sub_006517D9(); // 0x006517D9
    AbsFloat(); // 0x0041F220
    CipowThunk(); // 0x008F1C0C

// ---- region L_006511F7 (0x006511F7, lift 1485-1501) join
//      preds: L_006511BB, L_006511E4
//      goto exits: L_00651237
//      reconstructed below at the structural level.
//      globals: 0xA177F0
    (void)g_A177F0;

// ---- region L_0065120E (0x0065120E, lift 1502-1507) LOOP HEAD (back edge from L_00651237)
//      preds: L_00651237
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651210 (0x00651210, lift 1508-1562) LOOP HEAD (back edge from L_00651237)
//      preds: L_00651237
//      goto exits: L_0065120E, L_00651210, L_00651246, L_0065125B, L_00651265
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651265 (0x00651265, lift 1563-1642) join
//      preds: L_00651210, L_00651246
//      goto exits: L_00651300, L_00651315, L_00651317
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0x992668
    (void)g_992668;
//      calls (guest VA order):
    sub_0040FA40(); // 0x0040FA40 x2

// ---- region L_00651317 (0x00651317, lift 1643-1753) join
//      preds: L_00651265, L_00651300
//      goto exits: L_00651348, L_00651357, L_006513AC, L_006513DC, L_006513F9, L_006513FD
//      reconstructed below at the structural level.
//      indirect call site(s): 00651385, 006513A2
//      globals: 0x9434CC 0x943658 0x9BE4A0 0xA102E0 0xA10334 0xA17D20 0xA18208
    (void)g_9434CC; (void)g_943658; (void)g_9BE4A0; (void)g_A102E0; (void)g_A10334; (void)g_A17D20; (void)g_A18208;
//      calls (guest VA order):
    sub_00412300(); // 0x00412300
    sub_008F1BD6(); // 0x008F1BD6 x2

// ---- region L_006513F9 (0x006513F9, lift 1754-1761) join
//      preds: L_006513AC, L_006513DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006513FD (0x006513FD, lift 1762-1789) join
//      preds: L_006513AC, L_006513DC
//      goto exits: L_00651458, L_006514A6
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;
//      globals: 0xA17C60 0xA17F10
    (void)g_A17C60; (void)g_A17F10;
//      calls (guest VA order):
    sub_008F1C06(); // 0x008F1C06

// ---- region L_0065144E (0x0065144E, lift 1790-1791) LOOP HEAD (back edge from L_006514A6)
//      preds: L_006514A6
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;

// ---- region L_00651458 (0x00651458, lift 1792-1938) join LOOP HEAD (back edge from L_006514A6)
//      preds: L_006513FD, L_006514A6
//      goto exits: L_0065144E, L_00651458, L_00651491, L_006514C5, L_006514F1, L_006514F4, L_006514FE, L_00651514, L_00651526, L_00651542, L_00651559, L_00651561
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;
//      globals: 0x9915B4 0xA17A50 0xA18480
    (void)g_9915B4; (void)g_A17A50; (void)g_A18480;
//      calls (guest VA order):
    sub_0065156F(); // 0x0065156F x2

// ---- region L_00651559 (0x00651559, lift 1939-1944) join
//      preds: L_00651526, L_00651542
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651561 (0x00651561, lift 1945-1958) join
//      preds: L_006514C5, L_006514F4
//      reconstructed below at the structural level.
//      globals: 0xA17740
    (void)g_A17740;
//      calls (guest VA order):
    sub_0065156F(); // 0x0065156F

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 1875 lines, 113 labels; @branches 88, @indirect 7.
// ABI: no epilogue in this extent - the body tail-jumps into 0x0065156F (shared-body entry); the stack cleanup belongs to that path.
// Frame: no prologue - this is a mid-body entry point; it runs on the frame of the caller-side path and returns through the shared epilogue.
// First join/state head: L_006506E5 (lift line 209).
// Loop heads (labels with a back edge): 7: L_00650879, L_00650907, L_00650B50, L_0065120E, L_00651210, L_0065144E, L_00651458
// Exit: 00651161.
//
// @lift 0065055A
// @this ebx
// @class clMakeCarBaseGiant
// @branches 88
// @indirect 7
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_006506E5 (0x006506E5): <- L_006506B5, L_006506D6
//   L_00650758 (0x00650758): <- L_00650728, L_0065074B
//   L_00650795 (0x00650795): <- L_00650758, L_00650786
//   L_006507D1 (0x006507D1): <- L_00650795, L_006507B6
//   L_00650858 (0x00650858): <- L_00650808, L_0065084B
//   L_00650879 (0x00650879): <- L_00650879  [loop back: L_00650879]
//   L_00650907 (0x00650907): <- L_0065093B  [loop back: L_0065093B]
//   L_00650947 (0x00650947): <- L_006508D3, L_00650907, L_0065091C
//   L_006509F2 (0x006509F2): <- L_006509AC, L_006509D9
//   L_00650B50 (0x00650B50): <- L_00650B50  [loop back: L_00650B50]
//   L_00650D53 (0x00650D53): <- L_00650B67, L_00650D40
//   L_00650F58 (0x00650F58): <- L_00650F28, L_00650F3F
//   L_00650F9F (0x00650F9F): <- L_00650F58, L_00650F8C
//   L_00650FEC (0x00650FEC): <- L_00650F9F, L_00650FD1
//   L_006511F7 (0x006511F7): <- L_006511BB, L_006511E4
//   L_0065120E (0x0065120E): <- L_00651237  [loop back: L_00651237]
//   L_00651210 (0x00651210): <- L_00651237  [loop back: L_00651237]
//   L_00651265 (0x00651265): <- L_00651210, L_00651246
//   L_00651317 (0x00651317): <- L_00651265, L_00651300
//   L_006513F9 (0x006513F9): <- L_006513AC, L_006513DC
//   L_006513FD (0x006513FD): <- L_006513AC, L_006513DC
//   L_0065144E (0x0065144E): <- L_006514A6  [loop back: L_006514A6]
//   L_00651458 (0x00651458): <- L_006513FD, L_006514A6  [loop back: L_006514A6]
//   L_00651559 (0x00651559): <- L_00651526, L_00651542
//   L_00651561 (0x00651561): <- L_006514C5, L_006514F4
// ===== loops (head, back edges, span of the loop region) ===================
//   L_00650879 (0x00650879): head line 480, back from L_00650879, span 480-480
//   L_00650907 (0x00650907): head line 552, back from L_0065093B, span 552-586
//   L_00650B50 (0x00650B50): head line 836, back from L_00650B50, span 836-836
//   L_0065120E (0x0065120E): head line 1419, back from L_00651237, span 1419-1448
//   L_00651210 (0x00651210): head line 1425, back from L_00651237, span 1425-1448
//   L_0065144E (0x0065144E): head line 1707, back from L_006514A6, span 1707-1752
//   L_00651458 (0x00651458): head line 1709, back from L_006514A6, span 1709-1752
uint32_t CarBodyEntry_0065055A(clMakeCarBaseGiant *self, ...)
{
    (void)self;
// ---- entry region (0x0065055A, lift 1-208)
//      goto exits: L_00650595, L_00650598, L_006505DB, L_00650623, L_00650626, L_00650667, L_00650669, L_0065066D, L_00650687, L_0065068C, L_006506AA, L_006506B5, L_006506D6, L_006506E5
//      reconstructed below at the structural level.
//      indirect call site(s): 00650572, 0065057D, 0065060D, 00650618
//      @this ebx fields: +0xCC +0x848 +0x85C
    (void)self->m_00CC; (void)self->m_0848; (void)self->m_085C;
//      globals: 0xA17880 0xA178C0 0xA17990 0xA179B0
    (void)g_A17880; (void)g_A178C0; (void)g_A17990; (void)g_A179B0;
//      calls (guest VA order):
    __ftol2(); // 0x008F1A20 x2
    helper_clItemObsess_0064B720(); // 0x0064B720 x2

// ---- region L_006506E5 (0x006506E5, lift 209-298) join
//      preds: L_006506B5, L_006506D6
//      goto exits: L_00650715, L_00650726, L_00650728, L_0065074B, L_00650758, L_006507EC
//      reconstructed below at the structural level.
//      globals: 0xA176D8 0xA17D60 0xA17F58
    (void)g_A176D8; (void)g_A17D60; (void)g_A17F58;

// ---- region L_00650758 (0x00650758, lift 299-346) join
//      preds: L_00650728, L_0065074B
//      goto exits: L_00650786, L_00650795
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650795 (0x00650795, lift 347-389) join
//      preds: L_00650758, L_00650786
//      goto exits: L_006507B6, L_006507CF, L_006507D1
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006507D1 (0x006507D1, lift 390-463) join
//      preds: L_00650795, L_006507B6
//      goto exits: L_00650808, L_0065084B, L_00650858
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA17738 0xA177E0
    (void)g_A17738; (void)g_A177E0;

// ---- region L_00650858 (0x00650858, lift 464-479) join
//      preds: L_00650808, L_0065084B
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBF4
    (void)self->m_0BF4;
//      globals: 0x996C70
    (void)g_996C70;

// ---- region L_00650879 (0x00650879, lift 480-551) LOOP HEAD (back edge from L_00650879)
//      preds: L_00650879
//      goto exits: L_00650879, L_0065088A, L_006508A5, L_006508D3, L_006508FF, L_0065091C, L_00650947
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C
    (void)self->m_048C;
//      globals: 0x996C74 0x996CDC 0xA17C30 0xA187B0 0xEAEF50
    (void)g_996C74; (void)g_996CDC; (void)g_A17C30; (void)g_A187B0; (void)g_EAEF50;

// ---- region L_00650907 (0x00650907, lift 552-598) LOOP HEAD (back edge from L_0065093B)
//      preds: L_0065093B
//      goto exits: L_00650907, L_0065093B, L_00650945, L_00650947
//      reconstructed below at the structural level.
//      globals: 0x99265C 0xA17F40
    (void)g_99265C; (void)g_A17F40;

// ---- region L_00650947 (0x00650947, lift 599-721) join
//      preds: L_006508D3, L_00650907, L_0065091C
//      goto exits: L_00650986, L_00650988, L_006509A6, L_006509A8, L_006509AA, L_006509AC, L_006509D9, L_006509F0, L_006509F2
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x996C30 0xA17740
    (void)g_94677C; (void)g_996C30; (void)g_A17740;

// ---- region L_006509F2 (0x006509F2, lift 722-835) join
//      preds: L_006509AC, L_006509D9
//      goto exits: L_00650A18, L_00650A29, L_00650A2B, L_00650AB1, L_00650AB3, L_00650AE1, L_00650B02, L_00650B67, L_00651002
//      reconstructed below at the structural level.
//      indirect call site(s): 00650AD9
//      @this ebx fields: +0xCC +0xEC +0xF0 +0x810 +0x848
    (void)self->m_00CC; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0810; (void)self->m_0848;
//      globals: 0x64ED00 0xEAEDF4 0xEAEF40
    (void)g_64ED00; (void)g_EAEDF4; (void)g_EAEF40;
//      calls (guest VA order):
    sub_0087CB40(); // 0x0087CB40

// ---- region L_00650B50 (0x00650B50, lift 836-979) LOOP HEAD (back edge from L_00650B50)
//      preds: L_00650B50
//      goto exits: L_00650B50, L_00650D40, L_00650D51, L_00650D53, L_00650EB0
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x46D
    (void)self->m_00CC; (void)self->m_046D;
//      globals: 0xA177D8 0xA17868
    (void)g_A177D8; (void)g_A17868;
//      calls (guest VA order):
    sub_0087CB40(); // 0x0087CB40

// ---- region L_00650D53 (0x00650D53, lift 980-1157) join
//      preds: L_00650B67, L_00650D40
//      goto exits: L_00650EB2, L_00650EDB, L_00650EDD, L_00650EE9, L_00650EEC, L_00650F11, L_00650F26, L_00650F28, L_00650F3F, L_00650F58
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0x390 +0x810 +0x910 +0x914 +0x918 +0x950 +0x954 +0x958
    (void)self->m_00D0; (void)self->m_0390; (void)self->m_0810; (void)self->m_0910; (void)self->m_0914; (void)self->m_0918;
    (void)self->m_0950; (void)self->m_0954; (void)self->m_0958;
//      globals: 0xEAEDA0
    (void)g_EAEDA0;
//      calls (guest VA order):
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    StoreSubValue(); // 0x00676BF0

// ---- region L_00650F58 (0x00650F58, lift 1158-1193) join
//      preds: L_00650F28, L_00650F3F
//      goto exits: L_00650F8C, L_00650F9F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650F9F (0x00650F9F, lift 1194-1233) join
//      preds: L_00650F58, L_00650F8C
//      goto exits: L_00650FD1, L_00650FEA, L_00650FEC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650FEC (0x00650FEC, lift 1234-1401) join
//      preds: L_00650F9F, L_00650FD1
//      goto exits: L_00651022, L_0065104A, L_00651088, L_00651099, L_006510B6, L_006511BB, L_006511E4, L_006511F7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xAAC +0xBF0
    (void)self->m_00CC; (void)self->m_0AAC; (void)self->m_0BF0;
//      globals: 0xA5C384 0xEAED9C 0xEAFF00 0xEAFF44
    (void)g_A5C384; (void)g_EAED9C; (void)g_EAFF00; (void)g_EAFF44;
//      calls (guest VA order):
    ResetTransformFloats(); // 0x00881BB0
    ForwardFloatToSlot1(); // 0x0065DF70
    sub_00633E70(); // 0x00633E70
    sub_0065B120(); // 0x0065B120
    clCarActDamageInSky__update(); // 0x00648AB0 x2
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_00653BE7(); // 0x00653BE7
    sub_006517D9(); // 0x006517D9
    AbsFloat(); // 0x0041F220
    CipowThunk(); // 0x008F1C0C

// ---- region L_006511F7 (0x006511F7, lift 1402-1418) join
//      preds: L_006511BB, L_006511E4
//      goto exits: L_00651237
//      reconstructed below at the structural level.
//      globals: 0xA177F0
    (void)g_A177F0;

// ---- region L_0065120E (0x0065120E, lift 1419-1424) LOOP HEAD (back edge from L_00651237)
//      preds: L_00651237
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651210 (0x00651210, lift 1425-1479) LOOP HEAD (back edge from L_00651237)
//      preds: L_00651237
//      goto exits: L_0065120E, L_00651210, L_00651246, L_0065125B, L_00651265
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651265 (0x00651265, lift 1480-1559) join
//      preds: L_00651210, L_00651246
//      goto exits: L_00651300, L_00651315, L_00651317
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0x992668
    (void)g_992668;
//      calls (guest VA order):
    sub_0040FA40(); // 0x0040FA40 x2

// ---- region L_00651317 (0x00651317, lift 1560-1670) join
//      preds: L_00651265, L_00651300
//      goto exits: L_00651348, L_00651357, L_006513AC, L_006513DC, L_006513F9, L_006513FD
//      reconstructed below at the structural level.
//      indirect call site(s): 00651385, 006513A2
//      globals: 0x9434CC 0x943658 0x9BE4A0 0xA102E0 0xA10334 0xA17D20 0xA18208
    (void)g_9434CC; (void)g_943658; (void)g_9BE4A0; (void)g_A102E0; (void)g_A10334; (void)g_A17D20; (void)g_A18208;
//      calls (guest VA order):
    sub_00412300(); // 0x00412300
    sub_008F1BD6(); // 0x008F1BD6 x2

// ---- region L_006513F9 (0x006513F9, lift 1671-1678) join
//      preds: L_006513AC, L_006513DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006513FD (0x006513FD, lift 1679-1706) join
//      preds: L_006513AC, L_006513DC
//      goto exits: L_00651458, L_006514A6
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;
//      globals: 0xA17C60 0xA17F10
    (void)g_A17C60; (void)g_A17F10;
//      calls (guest VA order):
    sub_008F1C06(); // 0x008F1C06

// ---- region L_0065144E (0x0065144E, lift 1707-1708) LOOP HEAD (back edge from L_006514A6)
//      preds: L_006514A6
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;

// ---- region L_00651458 (0x00651458, lift 1709-1855) join LOOP HEAD (back edge from L_006514A6)
//      preds: L_006513FD, L_006514A6
//      goto exits: L_0065144E, L_00651458, L_00651491, L_006514C5, L_006514F1, L_006514F4, L_006514FE, L_00651514, L_00651526, L_00651542, L_00651559, L_00651561
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;
//      globals: 0x9915B4 0xA17A50 0xA18480
    (void)g_9915B4; (void)g_A17A50; (void)g_A18480;
//      calls (guest VA order):
    sub_0065156F(); // 0x0065156F x2

// ---- region L_00651559 (0x00651559, lift 1856-1861) join
//      preds: L_00651526, L_00651542
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651561 (0x00651561, lift 1862-1875) join
//      preds: L_006514C5, L_006514F4
//      reconstructed below at the structural level.
//      globals: 0xA17740
    (void)g_A17740;
//      calls (guest VA order):
    sub_0065156F(); // 0x0065156F

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 1761 lines, 97 labels; @branches 98, @indirect 8.
// ABI: ret 0xC (3 stack dwords), 2 guest argument dword(s) beside the object.
// Frame: no prologue - this is a mid-body entry point; it runs on the frame of the caller-side path and returns through the shared epilogue.
// Family: one of the 20 entries into the shared car body that ends at 0x00655400 (same code, different entry states).
// First join/state head: L_006543B7 (lift line 466).
// Loop heads (labels with a back edge): 2: L_00654547, L_00654549
// Exit: 006553E7.
//
// @lift 00653BD5
// @this ebx
// @class clMakeCarBaseGiant
// @branches 98
// @indirect 8
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_006543B7 (0x006543B7): <- L_00654293, L_00654397
//   L_00654547 (0x00654547): <- L_006545DC  [loop back: L_006545DC]
//   L_00654549 (0x00654549): <- L_006545DC  [loop back: L_006545DC]
//   L_0065465B (0x0065465B): <- L_00654549, L_006545F2
//   L_006548D5 (0x006548D5): <- L_00654863, L_006548A1, L_006548AB
//   L_00654B4A (0x00654B4A): <- L_0065493B, L_0065497C, L_00654A41
//   L_00654D32 (0x00654D32): <- L_006548D5, L_00654C6B
//   L_00654E6D (0x00654E6D): <- L_00654E37, L_00654E5C
//   L_00654F01 (0x00654F01): <- L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//   L_00655042 (0x00655042): <- L_00654F01, L_00654FA8
//   L_00655272 (0x00655272): <- L_00655235, L_00655250, L_0065525E
//   L_00655274 (0x00655274): <- L_00655235, L_00655250, L_0065525E
//   L_0065527B (0x0065527B): <- L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
// ===== loops (head, back edges, span of the loop region) ===================
//   L_00654547 (0x00654547): head line 592, back from L_006545DC, span 592-637
//   L_00654549 (0x00654549): head line 597, back from L_006545DC, span 597-637
uint32_t SharedCarBodyEntry_00653BD5(clMakeCarBaseGiant *self, ...)
{
    (void)self;
// ---- entry region (0x00653BD5, lift 1-465)
//      goto exits: L_00653DED, L_00653EF1, L_00653EF3, L_00653F28, L_00653F2A, L_00653FA8, L_0065400E, L_00654010, L_00654045, L_00654047, L_006540C0, L_0065423C, L_00654243, L_00654258, L_00654285, L_00654293, L_00654395, L_00654397, L_006543B3, L_006543B7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xF8 +0x558 +0x810 +0x844 +0x89C +0xBE8 +0xC3C
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00F8; (void)self->m_0558; (void)self->m_0810; (void)self->m_0844;
    (void)self->m_089C; (void)self->m_0BE8; (void)self->m_0C3C;
//      globals: 0x625D90 0x98BCBC 0xA176A0 0xA17CE8 0xA90960
    (void)g_625D90; (void)g_98BCBC; (void)g_A176A0; (void)g_A17CE8; (void)g_A90960;
//      calls (guest VA order):
    sub_00837FE0(); // 0x00837FE0
    sub_005E3EB0(); // 0x005E3EB0 x4
    sub_00838050(); // 0x00838050
    sub_008380C0(); // 0x008380C0 x2
    sub_0040F9C0(); // 0x0040F9C0 x2
    sub_0040F960(); // 0x0040F960 x2
    DestroySequenceVector(); // 0x008C69E3
    sub_0061EE60(); // 0x0061EE60
    sub_00837CA0(); // 0x00837CA0
    sub_004188E0(); // 0x004188E0 x12
    sub_006499A0(); // 0x006499A0
    sub_0065FC90(); // 0x0065FC90

// ---- region L_006543B7 (0x006543B7, lift 466-591) join
//      preds: L_00654293, L_00654397
//      goto exits: L_006544E4, L_0065451E, L_006545DC, L_006545F2
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBEC
    (void)self->m_0BEC;
//      globals: 0xA177F0 0xA17840 0xA17A98
    (void)g_A177F0; (void)g_A17840; (void)g_A17A98;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0
    sub_008F1BFA(); // 0x008F1BFA x2

// ---- region L_00654547 (0x00654547, lift 592-596) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00654549 (0x00654549, lift 597-680) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      goto exits: L_00654547, L_00654549, L_0065465B
//      reconstructed below at the structural level.
//      @this ebx fields: +0x628 +0x62C +0x630 +0x634 +0x638 +0x63C
    (void)self->m_0628; (void)self->m_062C; (void)self->m_0630; (void)self->m_0634; (void)self->m_0638; (void)self->m_063C;
//      globals: 0xA176A0 0xA179A8
    (void)g_A176A0; (void)g_A179A8;
//      calls (guest VA order):
    Vec3Subtract(); // 0x00410140
    sub_0040F960(); // 0x0040F960

// ---- region L_0065465B (0x0065465B, lift 681-858) join
//      preds: L_00654549, L_006545F2
//      goto exits: L_00654738, L_00654763, L_0065477C, L_0065478D, L_006547A2, L_006547C0, L_006547CF, L_006547EE, L_00654861, L_00654863, L_0065488A, L_006548A1, L_006548AB, L_006548D5, L_006550C5
//      reconstructed below at the structural level.
//      indirect call site(s): 006547DD, 006547EC, 006547F5
//      @this ebx fields: +0x9C +0xEC +0xF0 +0x348 +0x844 +0xBF4
    (void)self->m_009C; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0348; (void)self->m_0844; (void)self->m_0BF4;
//      globals: 0xA17738 0xA17A68 0xA17DA4
    (void)g_A17738; (void)g_A17A68; (void)g_A17DA4;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0 x4
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_0076A420(); // 0x0076A420
    sub_0065E110(); // 0x0065E110

// ---- region L_006548D5 (0x006548D5, lift 859-1013) join
//      preds: L_00654863, L_006548A1, L_006548AB
//      goto exits: L_0065493B, L_0065497C, L_00654A41, L_00654A9A, L_00654B4A, L_00654D32, L_00654EB8
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C +0xCC +0xFC +0x38C +0x48C +0x810
    (void)self->m_009C; (void)self->m_00CC; (void)self->m_00FC; (void)self->m_038C; (void)self->m_048C; (void)self->m_0810;
//      globals: 0x98CF10 0x99A784 0x9BE4A0 0xA17738
    (void)g_98CF10; (void)g_99A784; (void)g_9BE4A0; (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420
    sub_0076A1C0(); // 0x0076A1C0
    sub_00672660(); // 0x00672660
    sub_00833030(); // 0x00833030
    sub_00668C90(); // 0x00668C90
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    sub_008386E0(); // 0x008386E0 x2
    sub_00690940(); // 0x00690940 x2
    sub_0041D9C0(); // 0x0041D9C0
    sub_00837BC0(); // 0x00837BC0
    sub_008379F0(); // 0x008379F0
    sub_004122B0(); // 0x004122B0
    sub_00617C60(); // 0x00617C60

// ---- region L_00654B4A (0x00654B4A, lift 1014-1174) join
//      preds: L_0065493B, L_0065497C, L_00654A41
//      goto exits: L_00654BC7, L_00654BFD, L_00654C2B, L_00654C2D, L_00654C6B, L_00654D32
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x348 +0x810 +0xBE8
    (void)self->m_00CC; (void)self->m_0348; (void)self->m_0810; (void)self->m_0BE8;
//      globals: 0x992374 0x9BE4A0 0xA177E0 0xA18748 0xEAEEA8
    (void)g_992374; (void)g_9BE4A0; (void)g_A177E0; (void)g_A18748; (void)g_EAEEA8;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90
    sub_00412300(); // 0x00412300
    sub_008388D0(); // 0x008388D0
    ApplyIndexedValue(); // 0x0076B750
    sub_0065F250(); // 0x0065F250
    sub_00433D40(); // 0x00433D40
    sub_00433D20(); // 0x00433D20
    sub_0040F960(); // 0x0040F960

// ---- region L_00654D32 (0x00654D32, lift 1175-1294) join
//      preds: L_006548D5, L_00654C6B
//      goto exits: L_00654DED, L_00654E37, L_00654E5C, L_00654E6D, L_00654EA7
//      reconstructed below at the structural level.
//      indirect call site(s): 00654D3E
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x946774 0xA177E0
    (void)g_946774; (void)g_A177E0;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90 x6

// ---- region L_00654E6D (0x00654E6D, lift 1295-1355) join
//      preds: L_00654E37, L_00654E5C
//      goto exits: L_00654EF1, L_00654EFB, L_00654F01
//      reconstructed below at the structural level.
//      indirect call site(s): 00654EBF
//      globals: 0xA176A0 0xA17740 0xA17AE8
    (void)g_A176A0; (void)g_A17740; (void)g_A17AE8;

// ---- region L_00654F01 (0x00654F01, lift 1356-1437) join
//      preds: L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//      goto exits: L_00654F8F, L_00654FA8, L_00655029, L_00655042
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xFC +0x100
    (void)self->m_00CC; (void)self->m_00FC; (void)self->m_0100;
//      calls (guest VA order):
    sub_00658EB0(); // 0x00658EB0 x2
    sub_004188E0(); // 0x004188E0 x2
    sub_004C1920(); // 0x004C1920 x2
    sub_004C1B30(); // 0x004C1B30 x2
    sub_0041D9C0(); // 0x0041D9C0 x2

// ---- region L_00655042 (0x00655042, lift 1438-1631) join
//      preds: L_00654F01, L_00654FA8
//      goto exits: L_00655068, L_0065506B, L_0065508F, L_006550B0, L_006550B2, L_00655100, L_0065510A, L_0065513C, L_00655183, L_00655185, L_0065519A, L_006551B5, L_006551B7, L_006551CC, L_006551F6, L_00655206, L_00655221, L_00655223, L_00655235, L_00655250 ...
//      reconstructed below at the structural level.
//      indirect call site(s): 006550E4, 006550FE, 0065512E
//      @this ebx fields: +0xD0 +0x34C +0x810 +0x848 +0x85C +0x9E4 +0xC1C
    (void)self->m_00D0; (void)self->m_034C; (void)self->m_0810; (void)self->m_0848; (void)self->m_085C; (void)self->m_09E4;
    (void)self->m_0C1C;
//      globals: 0xA176A0
    (void)g_A176A0;
//      calls (guest VA order):
    sub_00642B30(); // 0x00642B30
    sub_00642870(); // 0x00642870

// ---- region L_00655272 (0x00655272, lift 1632-1633) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00655274 (0x00655274, lift 1634-1635) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0065527B (0x0065527B, lift 1636-1761) join
//      preds: L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
//      goto exits: L_006552A9, L_00655312, L_0065532E, L_0065534A, L_0065537F, L_006553B4, L_006553B6
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0xEC +0xF0 +0x890 +0x894 +0x898 +0xC3C +0xC78
    (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0890; (void)self->m_0894; (void)self->m_0898;
    (void)self->m_0C3C; (void)self->m_0C78;
//      calls (guest VA order):
    sub_0064BBF0(); // 0x0064BBF0
    DispatchListNodes(); // 0x00677210
    sub_0066EB40(); // 0x0066EB40
    sub_0066EC40(); // 0x0066EC40
    sub_0066ED70(); // 0x0066ED70
    sub_00671940(); // 0x00671940
    sub_00405B40(); // 0x00405B40
    sub_008C68A1(); // 0x008C68A1

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 1753 lines, 97 labels; @branches 98, @indirect 8.
// ABI: ret 0xC (3 stack dwords), 2 guest argument dword(s) beside the object.
// Frame: no prologue - this is a mid-body entry point; it runs on the frame of the caller-side path and returns through the shared epilogue.
// Family: one of the 20 entries into the shared car body that ends at 0x00655400 (same code, different entry states).
// First join/state head: L_006543B7 (lift line 458).
// Loop heads (labels with a back edge): 2: L_00654547, L_00654549
// Exit: 006553E7.
//
// @lift 00653BE7
// @this ebx
// @class clMakeCarBaseGiant
// @branches 98
// @indirect 8
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_006543B7 (0x006543B7): <- L_00654293, L_00654397
//   L_00654547 (0x00654547): <- L_006545DC  [loop back: L_006545DC]
//   L_00654549 (0x00654549): <- L_006545DC  [loop back: L_006545DC]
//   L_0065465B (0x0065465B): <- L_00654549, L_006545F2
//   L_006548D5 (0x006548D5): <- L_00654863, L_006548A1, L_006548AB
//   L_00654B4A (0x00654B4A): <- L_0065493B, L_0065497C, L_00654A41
//   L_00654D32 (0x00654D32): <- L_006548D5, L_00654C6B
//   L_00654E6D (0x00654E6D): <- L_00654E37, L_00654E5C
//   L_00654F01 (0x00654F01): <- L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//   L_00655042 (0x00655042): <- L_00654F01, L_00654FA8
//   L_00655272 (0x00655272): <- L_00655235, L_00655250, L_0065525E
//   L_00655274 (0x00655274): <- L_00655235, L_00655250, L_0065525E
//   L_0065527B (0x0065527B): <- L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
// ===== loops (head, back edges, span of the loop region) ===================
//   L_00654547 (0x00654547): head line 584, back from L_006545DC, span 584-629
//   L_00654549 (0x00654549): head line 589, back from L_006545DC, span 589-629
uint32_t SharedCarBodyEntry_00653BE7(clMakeCarBaseGiant *self, ...)
{
    (void)self;
// ---- entry region (0x00653BE7, lift 1-457)
//      goto exits: L_00653DED, L_00653EF1, L_00653EF3, L_00653F28, L_00653F2A, L_00653FA8, L_0065400E, L_00654010, L_00654045, L_00654047, L_006540C0, L_0065423C, L_00654243, L_00654258, L_00654285, L_00654293, L_00654395, L_00654397, L_006543B3, L_006543B7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xD0 +0xF8 +0x558 +0x810 +0x844 +0x89C +0xBE8 +0xC3C
    (void)self->m_00CC; (void)self->m_00D0; (void)self->m_00F8; (void)self->m_0558; (void)self->m_0810; (void)self->m_0844;
    (void)self->m_089C; (void)self->m_0BE8; (void)self->m_0C3C;
//      globals: 0x625D90 0x98BCBC 0xA176A0 0xA17CE8 0xA90960
    (void)g_625D90; (void)g_98BCBC; (void)g_A176A0; (void)g_A17CE8; (void)g_A90960;
//      calls (guest VA order):
    sub_00837FE0(); // 0x00837FE0
    sub_005E3EB0(); // 0x005E3EB0 x4
    sub_00838050(); // 0x00838050
    sub_008380C0(); // 0x008380C0 x2
    sub_0040F9C0(); // 0x0040F9C0 x2
    sub_0040F960(); // 0x0040F960 x2
    DestroySequenceVector(); // 0x008C69E3
    sub_0061EE60(); // 0x0061EE60
    sub_00837CA0(); // 0x00837CA0
    sub_004188E0(); // 0x004188E0 x12
    sub_006499A0(); // 0x006499A0
    sub_0065FC90(); // 0x0065FC90

// ---- region L_006543B7 (0x006543B7, lift 458-583) join
//      preds: L_00654293, L_00654397
//      goto exits: L_006544E4, L_0065451E, L_006545DC, L_006545F2
//      reconstructed below at the structural level.
//      @this ebx fields: +0xBEC
    (void)self->m_0BEC;
//      globals: 0xA177F0 0xA17840 0xA17A98
    (void)g_A177F0; (void)g_A17840; (void)g_A17A98;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0
    sub_008F1BFA(); // 0x008F1BFA x2

// ---- region L_00654547 (0x00654547, lift 584-588) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00654549 (0x00654549, lift 589-672) LOOP HEAD (back edge from L_006545DC)
//      preds: L_006545DC
//      goto exits: L_00654547, L_00654549, L_0065465B
//      reconstructed below at the structural level.
//      @this ebx fields: +0x628 +0x62C +0x630 +0x634 +0x638 +0x63C
    (void)self->m_0628; (void)self->m_062C; (void)self->m_0630; (void)self->m_0634; (void)self->m_0638; (void)self->m_063C;
//      globals: 0xA176A0 0xA179A8
    (void)g_A176A0; (void)g_A179A8;
//      calls (guest VA order):
    Vec3Subtract(); // 0x00410140
    sub_0040F960(); // 0x0040F960

// ---- region L_0065465B (0x0065465B, lift 673-850) join
//      preds: L_00654549, L_006545F2
//      goto exits: L_00654738, L_00654763, L_0065477C, L_0065478D, L_006547A2, L_006547C0, L_006547CF, L_006547EE, L_00654861, L_00654863, L_0065488A, L_006548A1, L_006548AB, L_006548D5, L_006550C5
//      reconstructed below at the structural level.
//      indirect call site(s): 006547DD, 006547EC, 006547F5
//      @this ebx fields: +0x9C +0xEC +0xF0 +0x348 +0x844 +0xBF4
    (void)self->m_009C; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0348; (void)self->m_0844; (void)self->m_0BF4;
//      globals: 0xA17738 0xA17A68 0xA17DA4
    (void)g_A17738; (void)g_A17A68; (void)g_A17DA4;
//      calls (guest VA order):
    sub_004188E0(); // 0x004188E0 x4
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_0076A420(); // 0x0076A420
    sub_0065E110(); // 0x0065E110

// ---- region L_006548D5 (0x006548D5, lift 851-1005) join
//      preds: L_00654863, L_006548A1, L_006548AB
//      goto exits: L_0065493B, L_0065497C, L_00654A41, L_00654A9A, L_00654B4A, L_00654D32, L_00654EB8
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C +0xCC +0xFC +0x38C +0x48C +0x810
    (void)self->m_009C; (void)self->m_00CC; (void)self->m_00FC; (void)self->m_038C; (void)self->m_048C; (void)self->m_0810;
//      globals: 0x98CF10 0x99A784 0x9BE4A0 0xA17738
    (void)g_98CF10; (void)g_99A784; (void)g_9BE4A0; (void)g_A17738;
//      calls (guest VA order):
    sub_0076A420(); // 0x0076A420
    sub_0076A1C0(); // 0x0076A1C0
    sub_00672660(); // 0x00672660
    sub_00833030(); // 0x00833030
    sub_00668C90(); // 0x00668C90
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    sub_008386E0(); // 0x008386E0 x2
    sub_00690940(); // 0x00690940 x2
    sub_0041D9C0(); // 0x0041D9C0
    sub_00837BC0(); // 0x00837BC0
    sub_008379F0(); // 0x008379F0
    sub_004122B0(); // 0x004122B0
    sub_00617C60(); // 0x00617C60

// ---- region L_00654B4A (0x00654B4A, lift 1006-1166) join
//      preds: L_0065493B, L_0065497C, L_00654A41
//      goto exits: L_00654BC7, L_00654BFD, L_00654C2B, L_00654C2D, L_00654C6B, L_00654D32
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x348 +0x810 +0xBE8
    (void)self->m_00CC; (void)self->m_0348; (void)self->m_0810; (void)self->m_0BE8;
//      globals: 0x992374 0x9BE4A0 0xA177E0 0xA18748 0xEAEEA8
    (void)g_992374; (void)g_9BE4A0; (void)g_A177E0; (void)g_A18748; (void)g_EAEEA8;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90
    sub_00412300(); // 0x00412300
    sub_008388D0(); // 0x008388D0
    ApplyIndexedValue(); // 0x0076B750
    sub_0065F250(); // 0x0065F250
    sub_00433D40(); // 0x00433D40
    sub_00433D20(); // 0x00433D20
    sub_0040F960(); // 0x0040F960

// ---- region L_00654D32 (0x00654D32, lift 1167-1286) join
//      preds: L_006548D5, L_00654C6B
//      goto exits: L_00654DED, L_00654E37, L_00654E5C, L_00654E6D, L_00654EA7
//      reconstructed below at the structural level.
//      indirect call site(s): 00654D3E
//      @this ebx fields: +0xCC
    (void)self->m_00CC;
//      globals: 0x946774 0xA177E0
    (void)g_946774; (void)g_A177E0;
//      calls (guest VA order):
    sub_00849C90(); // 0x00849C90 x6

// ---- region L_00654E6D (0x00654E6D, lift 1287-1347) join
//      preds: L_00654E37, L_00654E5C
//      goto exits: L_00654EF1, L_00654EFB, L_00654F01
//      reconstructed below at the structural level.
//      indirect call site(s): 00654EBF
//      globals: 0xA176A0 0xA17740 0xA17AE8
    (void)g_A176A0; (void)g_A17740; (void)g_A17AE8;

// ---- region L_00654F01 (0x00654F01, lift 1348-1429) join
//      preds: L_00654E6D, L_00654EA7, L_00654EB8, L_00654EF1
//      goto exits: L_00654F8F, L_00654FA8, L_00655029, L_00655042
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xFC +0x100
    (void)self->m_00CC; (void)self->m_00FC; (void)self->m_0100;
//      calls (guest VA order):
    sub_00658EB0(); // 0x00658EB0 x2
    sub_004188E0(); // 0x004188E0 x2
    sub_004C1920(); // 0x004C1920 x2
    sub_004C1B30(); // 0x004C1B30 x2
    sub_0041D9C0(); // 0x0041D9C0 x2

// ---- region L_00655042 (0x00655042, lift 1430-1623) join
//      preds: L_00654F01, L_00654FA8
//      goto exits: L_00655068, L_0065506B, L_0065508F, L_006550B0, L_006550B2, L_00655100, L_0065510A, L_0065513C, L_00655183, L_00655185, L_0065519A, L_006551B5, L_006551B7, L_006551CC, L_006551F6, L_00655206, L_00655221, L_00655223, L_00655235, L_00655250 ...
//      reconstructed below at the structural level.
//      indirect call site(s): 006550E4, 006550FE, 0065512E
//      @this ebx fields: +0xD0 +0x34C +0x810 +0x848 +0x85C +0x9E4 +0xC1C
    (void)self->m_00D0; (void)self->m_034C; (void)self->m_0810; (void)self->m_0848; (void)self->m_085C; (void)self->m_09E4;
    (void)self->m_0C1C;
//      globals: 0xA176A0
    (void)g_A176A0;
//      calls (guest VA order):
    sub_00642B30(); // 0x00642B30
    sub_00642870(); // 0x00642870

// ---- region L_00655272 (0x00655272, lift 1624-1625) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00655274 (0x00655274, lift 1626-1627) join
//      preds: L_00655235, L_00655250, L_0065525E
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0065527B (0x0065527B, lift 1628-1753) join
//      preds: L_00655185, L_006551B7, L_006551CC, L_006551F6, L_00655223
//      goto exits: L_006552A9, L_00655312, L_0065532E, L_0065534A, L_0065537F, L_006553B4, L_006553B6
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0xEC +0xF0 +0x890 +0x894 +0x898 +0xC3C +0xC78
    (void)self->m_00D0; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0890; (void)self->m_0894; (void)self->m_0898;
    (void)self->m_0C3C; (void)self->m_0C78;
//      calls (guest VA order):
    sub_0064BBF0(); // 0x0064BBF0
    DispatchListNodes(); // 0x00677210
    sub_0066EB40(); // 0x0066EB40
    sub_0066EC40(); // 0x0066EC40
    sub_0066ED70(); // 0x0066ED70
    sub_00671940(); // 0x00671940
    sub_00405B40(); // 0x00405B40
    sub_008C68A1(); // 0x008C68A1

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 1529 lines, 143 labels; @branches 266, @indirect 18.
// ABI: ret 0x8 (2 stack dwords), 1 guest argument dword(s) beside the object.
// Frame: full prologue (push ebp / mov ebp,esp / aligned esp).
// First join/state head: L_0066F367 (lift line 28).
// Loop heads (labels with a back edge): 13: L_0066F367, L_0066F5FC, L_0066F980, L_0066FB20, L_0066FC80, L_00670050, L_006701B0, L_00670342, L_006704C0, L_006705F8, L_00670727, L_00670798 ...
// Exit: 006709C1.
//
// @lift 0066F320
// @this ebx
// @class clMakeCarBaseGiant
// @branches 266
// @indirect 18
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_0066F367 (0x0066F367): <- L_0066F380, L_0066F493, L_0066F5B9  [loop back: L_0066F380,L_0066F493,L_0066F5B9]
//   L_0066F47C (0x0066F47C): <- L_0066F3D7, L_0066F44A
//   L_0066F5DA (0x0066F5DA): <- L_0066F564, L_0066F5B9
//   L_0066F5FC (0x0066F5FC): <- L_0066F6E0, L_0066F6FD, L_0066F72D, L_0066F779, L_0066F7A6, L_0066F7B2, L_0066F7D3  [loop back: L_0066F6E0,L_0066F6FD,L_0066F72D,L_0066F779,L_0066F7A6,L_0066F7B2,L_0066F7D3]
//   L_0066F669 (0x0066F669): <- L_0066F5FC, L_0066F638
//   L_0066F682 (0x0066F682): <- L_0066F5FC, L_0066F638
//   L_0066F692 (0x0066F692): <- L_0066F5FC, L_0066F638
//   L_0066F69F (0x0066F69F): <- L_0066F669, L_0066F682
//   L_0066F6A4 (0x0066F6A4): <- L_0066F5FC, L_0066F638
//   L_0066F8A5 (0x0066F8A5): <- L_0066F85D, L_0066F892
//   L_0066F980 (0x0066F980): <- L_0066F8B8, L_0066F980  [loop back: L_0066F980]
//   L_0066F993 (0x0066F993): <- L_0066F85D, L_0066F8A7
//   L_0066FA4D (0x0066FA4D): <- L_0066FA05, L_0066FA3A
//   L_0066FB20 (0x0066FB20): <- L_0066FB20  [loop back: L_0066FB20]
//   L_0066FB33 (0x0066FB33): <- L_0066FA05, L_0066FA4F
//   L_0066FBA9 (0x0066FBA9): <- L_0066FB61, L_0066FB96
//   L_0066FC80 (0x0066FC80): <- L_0066FC80  [loop back: L_0066FC80]
//   L_0066FC93 (0x0066FC93): <- L_0066FB61, L_0066FBAB
//   L_0066FF7A (0x0066FF7A): <- L_0066FF32, L_0066FF67
//   L_00670050 (0x00670050): <- L_00670050  [loop back: L_00670050]
//   L_00670063 (0x00670063): <- L_0066FF32, L_0066FF7C
//   L_006700D9 (0x006700D9): <- L_00670091, L_006700C6
//   L_006701B0 (0x006701B0): <- L_006701B0  [loop back: L_006701B0]
//   L_006701BF (0x006701BF): <- L_00670091, L_006700DB
//   L_006701E4 (0x006701E4): <- L_006701B0, L_006701D6
//   L_0067026F (0x0067026F): <- L_00670212, L_0067025C
//   L_00670342 (0x00670342): <- L_00670342  [loop back: L_00670342]
//   L_00670355 (0x00670355): <- L_00670212, L_00670271
//   L_006703E4 (0x006703E4): <- L_0067039F, L_006703D1
//   L_006704C0 (0x006704C0): <- L_006704C0  [loop back: L_006704C0]
//   L_006704CF (0x006704CF): <- L_0067039F, L_006703E6
//   L_006704EA (0x006704EA): <- L_0066F5FC, L_0066F808, L_0066F819, L_0066F82A, L_0066F83B, L_0066F84C, L_0066F980, L_0066F9AA, L_0066F9C1, L_0066F9D2, L_0066F9E3, L_0066F9F4, L_0066FB20, L_0066FB4A, L_0066FC80, L_0066FCAA, L_0066FDC3, L_00670050, L_0067007A, L_006701FD, L_00670342, L_0067036C, L_00670383, L_006704C0, L_006704CF
//   L_0067054B (0x0067054B): <- L_006704EA, L_00670518, L_0067053C
//   L_006705D9 (0x006705D9): <- L_0067054B, L_00670589, L_00670594
//   L_006705F8 (0x006705F8): <- L_00670601  [loop back: L_00670601]
//   L_00670622 (0x00670622): <- L_0067054B, L_00670599, L_006705D9
//   L_00670628 (0x00670628): <- L_00670601, L_0067060C
//   L_006706C7 (0x006706C7): <- L_00670652, L_0067068E, L_006706BB
//   L_00670727 (0x00670727): <- L_00670730  [loop back: L_00670730]
//   L_00670798 (0x00670798): <- L_006707A5  [loop back: L_006707A5]
//   L_0067086F (0x0067086F): <- L_006707B3, L_006707E1, L_006707FB, L_00670812, L_0067084D
//   L_0067094B (0x0067094B): <- L_006708F5, L_00670927
//   L_00670981 (0x00670981): <- L_0067098A  [loop back: L_0067098A]
//   L_00670995 (0x00670995): <- L_00670798, L_00670981
//   L_006709AB (0x006709AB): <- L_0066F493, L_0066F4DE, L_00670628, L_006706E0, L_00670730, L_0067074C, L_006707A5, L_0067094B, L_0067098A, L_0067099E
// ===== loops (head, back edges, span of the loop region) ===================
//   L_0066F367 (0x0066F367): head line 28, back from L_0066F380,L_0066F493,L_0066F5B9, span 28-202
//   L_0066F5FC (0x0066F5FC): head line 227, back from L_0066F6E0,L_0066F6FD,L_0066F72D,L_0066F779,L_0066F7A6,L_0066F7B2,L_0066F7D3, span 227-398
//   L_0066F980 (0x0066F980): head line 497, back from L_0066F980, span 497-497
//   L_0066FB20 (0x0066FB20): head line 587, back from L_0066FB20, span 587-587
//   L_0066FC80 (0x0066FC80): head line 658, back from L_0066FC80, span 658-658
//   L_00670050 (0x00670050): head line 893, back from L_00670050, span 893-893
//   L_006701B0 (0x006701B0): head line 964, back from L_006701B0, span 964-964
//   L_00670342 (0x00670342): head line 1051, back from L_00670342, span 1051-1051
//   L_006704C0 (0x006704C0): head line 1127, back from L_006704C0, span 1127-1127
//   L_006705F8 (0x006705F8): head line 1228, back from L_00670601, span 1228-1233
//   L_00670727 (0x00670727): head line 1327, back from L_00670730, span 1327-1332
//   L_00670798 (0x00670798): head line 1358, back from L_006707A5, span 1358-1363
//   L_00670981 (0x00670981): head line 1497, back from L_0067098A, span 1497-1502
uint32_t CarBodyEntry_0066F320(clMakeCarBaseGiant *self, ...)
{
    (void)self;
// ---- entry region (0x0066F320, lift 1-27)
//      goto exits: L_0066F367, L_0066F380
//      reconstructed below at the structural level.
//      @this ebx fields: +0xF8 +0x814
    (void)self->m_00F8; (void)self->m_0814;
//      globals: 0xA57ABC 0xEB90A8
    (void)g_A57ABC; (void)g_EB90A8;
//      calls (guest VA order):
    sub_0066EA50(); // 0x0066EA50

// ---- region L_0066F367 (0x0066F367, lift 28-101) join LOOP HEAD (back edge from L_0066F380,L_0066F493,L_0066F5B9)
//      preds: L_0066F380, L_0066F493, L_0066F5B9
//      goto exits: L_0066F367, L_0066F3D7, L_0066F41B, L_0066F44A, L_0066F47C
//      reconstructed below at the structural level.
//      indirect call site(s): 0066F3B1, 0066F3C7
//      @this ebx fields: +0x348 +0x9E4 +0xC79
    (void)self->m_0348; (void)self->m_09E4; (void)self->m_0C79;
//      globals: 0xAA1FA4 0xAA1FC8 0xEAEE5C 0xEAEE9C 0xEAEEA4
    (void)g_AA1FA4; (void)g_AA1FC8; (void)g_EAEE5C; (void)g_EAEE9C; (void)g_EAEEA4;
//      calls (guest VA order):
    sub_008C68A1(); // 0x008C68A1
    thunk_rtdynamiccast_008F1CD2(); // 0x008F1CD2

// ---- region L_0066F47C (0x0066F47C, lift 102-213) join
//      preds: L_0066F3D7, L_0066F44A
//      goto exits: L_0066F367, L_0066F48D, L_0066F493, L_0066F4DE, L_0066F505, L_0066F564, L_0066F5B9, L_0066F5DA, L_0066F613, L_006706E0, L_0067074C, L_006707B3, L_006709AB
//      reconstructed below at the structural level.
//      indirect call site(s): 0066F4D3, 0066F4EA, 0066F4F7, 0066F553, 0066F575, 0066F58A, 0066F5C0
//      @this ebx fields: +0x2C8 +0x78C +0x810 +0x848
    (void)self->m_02C8; (void)self->m_078C; (void)self->m_0810; (void)self->m_0848;
//      globals: 0xEAEE90 0xEB8F88
    (void)g_EAEE90; (void)g_EB8F88;
//      calls (guest VA order):
    sub_0048A7D0(); // 0x0048A7D0
    sub_0064B370(); // 0x0064B370
    State24Is2EOr4F(); // 0x0065E330 x2
    sub_008C68A1(); // 0x008C68A1
    State24Is2F(); // 0x0065E350 x2

// ---- region L_0066F5DA (0x0066F5DA, lift 214-226) join
//      preds: L_0066F564, L_0066F5B9
//      reconstructed below at the structural level.
//      indirect call site(s): 0066F5FA
//      calls (guest VA order):
    sub_00668C90(); // 0x00668C90

// ---- region L_0066F5FC (0x0066F5FC, lift 227-283) join LOOP HEAD (back edge from L_0066F6E0,L_0066F6FD,L_0066F72D,L_0066F779,L_0066F7A6,L_0066F7B2,L_0066F7D3)
//      preds: L_0066F6E0, L_0066F6FD, L_0066F72D, L_0066F779, L_0066F7A6, L_0066F7B2, L_0066F7D3
//      goto exits: L_0066F61E, L_0066F638, L_0066F669, L_0066F682, L_0066F692, L_0066F6A4, L_0066F808, L_0066F819, L_0066F82A, L_0066F83B, L_0066F84C, L_0066F85D, L_0066F9C1, L_0066F9D2, L_0066F9E3, L_0066F9F4, L_0066FA05, L_0066FB61, L_0066FCC1, L_0066FF32 ...
//      reconstructed below at the structural level.
//      @this ebx fields: +0x9C +0x48C +0x78C +0x7FC +0x800 +0x804
    (void)self->m_009C; (void)self->m_048C; (void)self->m_078C; (void)self->m_07FC; (void)self->m_0800; (void)self->m_0804;
//      globals: 0x66F669 0x66F682 0x66F692 0x66F6A4 0x66F808 0x66F819 0x66F82A 0x66F83B 0x66F84C 0x66F85D 0x66F9C1 0x66F9D2 0x66F9E3 0x66F9F4 0x66FA05 0x66FB61 0x66FCC1 0x66FF32 0x670091 0x670212 0x67039F 0x6704EA 0x6709C4 0x670A2C 0x670A40
    (void)g_66F669; (void)g_66F682; (void)g_66F692; (void)g_66F6A4; (void)g_66F808; (void)g_66F819; (void)g_66F82A; (void)g_66F83B; (void)g_66F84C; (void)g_66F85D; (void)g_66F9C1; (void)g_66F9D2; (void)g_66F9E3; (void)g_66F9F4; (void)g_66FA05; (void)g_66FB61; (void)g_66FCC1; (void)g_66FF32; (void)g_670091; (void)g_670212; (void)g_67039F; (void)g_6704EA; (void)g_6709C4; (void)g_670A2C; (void)g_670A40;

// ---- region L_0066F669 (0x0066F669, lift 284-291) join
//      preds: L_0066F5FC, L_0066F638
//      goto exits: L_0066F69A, L_0066F69F
//      reconstructed below at the structural level.
//      @this ebx fields: +0x348
    (void)self->m_0348;

// ---- region L_0066F682 (0x0066F682, lift 292-297) join
//      preds: L_0066F5FC, L_0066F638
//      goto exits: L_0066F69F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0066F692 (0x0066F692, lift 298-303) join
//      preds: L_0066F5FC, L_0066F638
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0066F69F (0x0066F69F, lift 304-305) join
//      preds: L_0066F669, L_0066F682
//      reconstructed below at the structural level.
//      calls (guest VA order):
    sub_00668C90(); // 0x00668C90

// ---- region L_0066F6A4 (0x0066F6A4, lift 306-468) join
//      preds: L_0066F5FC, L_0066F638
//      goto exits: L_0066F5FC, L_0066F6D9, L_0066F6E0, L_0066F6FD, L_0066F72D, L_0066F753, L_0066F779, L_0066F7A6, L_0066F7B2, L_0066F7D3, L_0066F892, L_0066F8A5, L_0066F8A7, L_0066F993, L_006704EA
//      reconstructed below at the structural level.
//      indirect call site(s): 0066F6B0, 0066F714, 0066F7ED
//      @this ebx fields: +0xD0 +0xD4 +0x2C8 +0x348 +0x490 +0x78C +0xC23 +0xC3C +0xC40 +0xC84
    (void)self->m_00D0; (void)self->m_00D4; (void)self->m_02C8; (void)self->m_0348; (void)self->m_0490; (void)self->m_078C;
    (void)self->m_0C23; (void)self->m_0C3C; (void)self->m_0C40; (void)self->m_0C84;
//      globals: 0x66F5FC 0x66F6FD 0x66F72D 0x66F753 0x66F7B2 0x66F7D3 0x670AB4 0x670ACC
    (void)g_66F5FC; (void)g_66F6FD; (void)g_66F72D; (void)g_66F753; (void)g_66F7B2; (void)g_66F7D3; (void)g_670AB4; (void)g_670ACC;
//      calls (guest VA order):
    sub_0065FF70(); // 0x0065FF70
    sub_00660090(); // 0x00660090
    sub_0065FEA0(); // 0x0065FEA0
    sub_006DEFD0(); // 0x006DEFD0
    CheckB0BCB4(); // 0x006CF520
    sub_006CF6B0(); // 0x006CF6B0
    sub_00672640(); // 0x00672640
    sub_0061E9C0(); // 0x0061E9C0
    sub_008C68A1(); // 0x008C68A1
    sub_0065D690(); // 0x0065D690 x5

// ---- region L_0066F8A5 (0x0066F8A5, lift 469-496) join
//      preds: L_0066F85D, L_0066F892
//      goto exits: L_0066F8B8, L_0066F980, L_0066F993
//      reconstructed below at the structural level.
//      globals: 0xEB90A8
    (void)g_EB90A8;

// ---- region L_0066F980 (0x0066F980, lift 497-501) join LOOP HEAD (back edge from L_0066F980)
//      preds: L_0066F8B8, L_0066F980
//      goto exits: L_0066F980, L_006704EA
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0066F993 (0x0066F993, lift 502-559) join
//      preds: L_0066F85D, L_0066F8A7
//      goto exits: L_0066F9AA, L_0066FA3A, L_0066FA4D, L_0066FA4F, L_0066FB33, L_006704EA
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C +0x490 +0x810
    (void)self->m_048C; (void)self->m_0490; (void)self->m_0810;
//      calls (guest VA order):
    sub_0065D690(); // 0x0065D690 x4

// ---- region L_0066FA4D (0x0066FA4D, lift 560-586) join
//      preds: L_0066FA05, L_0066FA3A
//      goto exits: L_0066FA60, L_0066FB33
//      reconstructed below at the structural level.
//      globals: 0xEB90A8
    (void)g_EB90A8;

// ---- region L_0066FB20 (0x0066FB20, lift 587-591) LOOP HEAD (back edge from L_0066FB20)
//      preds: L_0066FB20
//      goto exits: L_0066FB20, L_006704EA
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0066FB33 (0x0066FB33, lift 592-629) join
//      preds: L_0066FA05, L_0066FA4F
//      goto exits: L_0066FB4A, L_0066FB96, L_0066FBA9, L_0066FBAB, L_0066FC93, L_006704EA
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C +0x490 +0x810
    (void)self->m_048C; (void)self->m_0490; (void)self->m_0810;

// ---- region L_0066FBA9 (0x0066FBA9, lift 630-657) join
//      preds: L_0066FB61, L_0066FB96
//      goto exits: L_0066FBBC, L_0066FC93
//      reconstructed below at the structural level.
//      globals: 0xEB90A8
    (void)g_EB90A8;

// ---- region L_0066FC80 (0x0066FC80, lift 658-662) LOOP HEAD (back edge from L_0066FC80)
//      preds: L_0066FC80
//      goto exits: L_0066FC80, L_006704EA
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0066FC93 (0x0066FC93, lift 663-864) join
//      preds: L_0066FB61, L_0066FBAB
//      goto exits: L_0066FCAA, L_0066FDC3, L_0066FF67, L_0066FF7A, L_0066FF7C, L_00670063, L_006704EA
//      reconstructed below at the structural level.
//      indirect call site(s): 0066FF10, 0066FF2B
//      @this ebx fields: +0xCC +0x48C +0x490 +0x760 +0x764 +0x768 +0x778 +0x77C +0x780 +0x810 +0x848
    (void)self->m_00CC; (void)self->m_048C; (void)self->m_0490; (void)self->m_0760; (void)self->m_0764; (void)self->m_0768;
    (void)self->m_0778; (void)self->m_077C; (void)self->m_0780; (void)self->m_0810; (void)self->m_0848;
//      globals: 0x946774 0xA17868 0xEAED9C
    (void)g_946774; (void)g_A17868; (void)g_EAED9C;
//      calls (guest VA order):
    sub_00658EB0(); // 0x00658EB0 x2
    sub_0061EE60(); // 0x0061EE60
    sub_008F1C00(); // 0x008F1C00
    sub_008F1BFA(); // 0x008F1BFA
    sub_00837CA0(); // 0x00837CA0
    sub_00874100(); // 0x00874100
    sub_004122B0(); // 0x004122B0 x2
    sub_00617C60(); // 0x00617C60
    sub_00690940(); // 0x00690940
    sub_00668C90(); // 0x00668C90

// ---- region L_0066FF7A (0x0066FF7A, lift 865-892) join
//      preds: L_0066FF32, L_0066FF67
//      goto exits: L_0066FF8D, L_00670063
//      reconstructed below at the structural level.
//      globals: 0xEB90A8
    (void)g_EB90A8;

// ---- region L_00670050 (0x00670050, lift 893-897) LOOP HEAD (back edge from L_00670050)
//      preds: L_00670050
//      goto exits: L_00670050, L_006704EA
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00670063 (0x00670063, lift 898-935) join
//      preds: L_0066FF32, L_0066FF7C
//      goto exits: L_0067007A, L_006700C6, L_006700D9, L_006700DB, L_006701BF, L_006704EA
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C +0x490 +0x810
    (void)self->m_048C; (void)self->m_0490; (void)self->m_0810;

// ---- region L_006700D9 (0x006700D9, lift 936-963) join
//      preds: L_00670091, L_006700C6
//      goto exits: L_006700EC, L_006701BF
//      reconstructed below at the structural level.
//      globals: 0xEB90A8
    (void)g_EB90A8;

// ---- region L_006701B0 (0x006701B0, lift 964-968) LOOP HEAD (back edge from L_006701B0)
//      preds: L_006701B0
//      goto exits: L_006701B0, L_006701E4
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006701BF (0x006701BF, lift 969-978) join
//      preds: L_00670091, L_006700DB
//      goto exits: L_006701D6, L_006701E4
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C +0x490 +0x810
    (void)self->m_048C; (void)self->m_0490; (void)self->m_0810;

// ---- region L_006701E4 (0x006701E4, lift 979-1023) join
//      preds: L_006701B0, L_006701D6
//      goto exits: L_006701FD, L_0067025C, L_0067026F, L_00670271, L_00670355, L_00670383, L_006704EA
//      reconstructed below at the structural level.
//      @this ebx fields: +0x490
    (void)self->m_0490;
//      globals: 0xA17738 0xEAEE9C
    (void)g_A17738; (void)g_EAEE9C;

// ---- region L_0067026F (0x0067026F, lift 1024-1050) join
//      preds: L_00670212, L_0067025C
//      goto exits: L_00670282, L_00670355
//      reconstructed below at the structural level.
//      globals: 0xEB90A8
    (void)g_EB90A8;

// ---- region L_00670342 (0x00670342, lift 1051-1055) LOOP HEAD (back edge from L_00670342)
//      preds: L_00670342
//      goto exits: L_00670342, L_006704EA
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00670355 (0x00670355, lift 1056-1097) join
//      preds: L_00670212, L_00670271
//      goto exits: L_0067036C, L_006703D1, L_006703E4, L_006703E6, L_006704CF, L_006704EA
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C +0x490 +0x810 +0xC8C
    (void)self->m_048C; (void)self->m_0490; (void)self->m_0810; (void)self->m_0C8C;

// ---- region L_006703E4 (0x006703E4, lift 1098-1126) join
//      preds: L_0067039F, L_006703D1
//      goto exits: L_006703F7, L_006704CF
//      reconstructed below at the structural level.
//      globals: 0xEB90A8
    (void)g_EB90A8;

// ---- region L_006704C0 (0x006704C0, lift 1127-1132) LOOP HEAD (back edge from L_006704C0)
//      preds: L_006704C0
//      goto exits: L_006704C0, L_006704EA
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006704CF (0x006704CF, lift 1133-1138) join
//      preds: L_0067039F, L_006703E6
//      goto exits: L_006704EA
//      reconstructed below at the structural level.
//      @this ebx fields: +0x48C +0x490 +0x810
    (void)self->m_048C; (void)self->m_0490; (void)self->m_0810;

// ---- region L_006704EA (0x006704EA, lift 1139-1172) join
//      preds: L_0066F5FC, L_0066F808, L_0066F819, L_0066F82A, L_0066F83B, L_0066F84C, L_0066F980, L_0066F9AA, L_0066F9C1, L_0066F9D2, L_0066F9E3, L_0066F9F4, L_0066FB20, L_0066FB4A, L_0066FC80, L_0066FCAA, L_0066FDC3, L_00670050, L_0067007A, L_006701FD, L_00670342, L_0067036C, L_00670383, L_006704C0, L_006704CF
//      goto exits: L_00670518, L_0067053C, L_00670547, L_0067054B
//      reconstructed below at the structural level.
//      @this ebx fields: +0x808 +0x80C
    (void)self->m_0808; (void)self->m_080C;
//      globals: 0xEAEE80
    (void)g_EAEE80;
//      calls (guest VA order):
    sub_006A9DA0(); // 0x006A9DA0

// ---- region L_0067054B (0x0067054B, lift 1173-1219) join
//      preds: L_006704EA, L_00670518, L_0067053C
//      goto exits: L_00670589, L_00670594, L_00670599, L_006705D9, L_00670622
//      reconstructed below at the structural level.
//      indirect call site(s): 006705A4, 006705B1, 006705C3
//      @this ebx fields: +0x348
    (void)self->m_0348;
//      globals: 0x996AD0
    (void)g_996AD0;

// ---- region L_006705D9 (0x006705D9, lift 1220-1227) join
//      preds: L_0067054B, L_00670589, L_00670594
//      goto exits: L_00670622
//      reconstructed below at the structural level.
//      globals: 0xEAEE5C
    (void)g_EAEE5C;
//      calls (guest VA order):
    sub_006CECD0(); // 0x006CECD0

// ---- region L_006705F8 (0x006705F8, lift 1228-1244) LOOP HEAD (back edge from L_00670601)
//      preds: L_00670601
//      goto exits: L_006705F8, L_00670601, L_0067060C, L_00670628
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00670622 (0x00670622, lift 1245-1246) join
//      preds: L_0067054B, L_00670599, L_006705D9
//      reconstructed below at the structural level.
//      globals: 0xEAEE5C
    (void)g_EAEE5C;

// ---- region L_00670628 (0x00670628, lift 1247-1299) join
//      preds: L_00670601, L_0067060C
//      goto exits: L_0067068E, L_006706BB, L_006706C7, L_006709AB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x4 +0xD0 +0x348
    (void)self->m_0004; (void)self->m_00D0; (void)self->m_0348;
//      calls (guest VA order):
    sub_00832FB0(); // 0x00832FB0
    sub_0067BC10(); // 0x0067BC10
    sub_008C68A1(); // 0x008C68A1 x2
    sub_0067BCA0(); // 0x0067BCA0
    sub_0067BDD0(); // 0x0067BDD0

// ---- region L_006706C7 (0x006706C7, lift 1300-1326) join
//      preds: L_00670652, L_0067068E, L_006706BB
//      goto exits: L_006709AB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x348 +0x484 +0xC40
    (void)self->m_0348; (void)self->m_0484; (void)self->m_0C40;
//      globals: 0x996AD0 0xEAEE5C
    (void)g_996AD0; (void)g_EAEE5C;
//      calls (guest VA order):
    sub_008C68A1(); // 0x008C68A1
    CallSubObjects(); // 0x0066F300
    sub_006CECD0(); // 0x006CECD0

// ---- region L_00670727 (0x00670727, lift 1327-1357) LOOP HEAD (back edge from L_00670730)
//      preds: L_00670730
//      goto exits: L_00670727, L_00670730, L_0067073E, L_0067099E, L_006709AB
//      reconstructed below at the structural level.
//      @this ebx fields: +0xF8 +0x348 +0x484 +0xC40
    (void)self->m_00F8; (void)self->m_0348; (void)self->m_0484; (void)self->m_0C40;
//      globals: 0x996AD0 0xEAEE5C
    (void)g_996AD0; (void)g_EAEE5C;
//      calls (guest VA order):
    clmakecarbase_effect__0066E8F0(); // 0x0066E8F0
    sub_006CECD0(); // 0x006CECD0

// ---- region L_00670798 (0x00670798, lift 1358-1416) LOOP HEAD (back edge from L_006707A5)
//      preds: L_006707A5
//      goto exits: L_00670798, L_006707A5, L_006707E1, L_006707FB, L_00670812, L_0067084D, L_0067086F, L_00670995, L_006709AB
//      reconstructed below at the structural level.
//      @this ebx fields: +0xF8 +0x348 +0x3A8 +0x9E4 +0x9E8
    (void)self->m_00F8; (void)self->m_0348; (void)self->m_03A8; (void)self->m_09E4; (void)self->m_09E8;
//      globals: 0xA176A0 0xA17748 0xEAEE5C
    (void)g_A176A0; (void)g_A17748; (void)g_EAEE5C;
//      calls (guest VA order):
    CallSubObjects(); // 0x0066F300
    clmakecarbase_effect__0066E8F0(); // 0x0066E8F0

// ---- region L_0067086F (0x0067086F, lift 1417-1483) join
//      preds: L_006707B3, L_006707E1, L_006707FB, L_00670812, L_0067084D
//      goto exits: L_006708D2, L_006708DD, L_006708F5, L_00670927, L_00670949, L_0067094B
//      reconstructed below at the structural level.
//      @this ebx fields: +0xF8 +0x9E4 +0x9F0
    (void)self->m_00F8; (void)self->m_09E4; (void)self->m_09F0;
//      globals: 0xEAEE9C
    (void)g_EAEE9C;
//      calls (guest VA order):
    clmakecarbase_effect__0066E8F0(); // 0x0066E8F0
    sub_0076A420(); // 0x0076A420

// ---- region L_0067094B (0x0067094B, lift 1484-1496) join
//      preds: L_006708F5, L_00670927
//      goto exits: L_006709AB
//      reconstructed below at the structural level.
//      @this ebx fields: +0x348 +0x484 +0xC40
    (void)self->m_0348; (void)self->m_0484; (void)self->m_0C40;
//      globals: 0x996AD0 0xEAEE5C
    (void)g_996AD0; (void)g_EAEE5C;
//      calls (guest VA order):
    sub_006CECD0(); // 0x006CECD0

// ---- region L_00670981 (0x00670981, lift 1497-1507) LOOP HEAD (back edge from L_0067098A)
//      preds: L_0067098A
//      goto exits: L_00670981, L_0067098A, L_00670995, L_006709AB
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00670995 (0x00670995, lift 1508-1516) join
//      preds: L_00670798, L_00670981
//      goto exits: L_006709AB
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006709AB (0x006709AB, lift 1517-1529) join
//      preds: L_0066F493, L_0066F4DE, L_00670628, L_006706E0, L_00670730, L_0067074C, L_006707A5, L_0067094B, L_0067098A, L_0067099E
//      reconstructed below at the structural level.
//      calls (guest VA order):
    sub_008C68A1(); // 0x008C68A1

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 1303 lines, 77 labels; @branches 60, @indirect 3.
// ABI: no epilogue in this extent - the body tail-jumps into 0x0065156F (shared-body entry); the stack cleanup belongs to that path.
// Frame: no prologue - this is a mid-body entry point; it runs on the frame of the caller-side path and returns through the shared epilogue.
// First join/state head: L_006509F2 (lift line 150).
// Loop heads (labels with a back edge): 5: L_00650B50, L_0065120E, L_00651210, L_0065144E, L_00651458
// Exit: 00651161.
//
// @lift 00650907
// @this ebx
// @class clMakeCarBaseGiant
// @branches 60
// @indirect 3
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_006509F2 (0x006509F2): <- L_006509AC, L_006509D9
//   L_00650B50 (0x00650B50): <- L_00650B50  [loop back: L_00650B50]
//   L_00650D53 (0x00650D53): <- L_00650B67, L_00650D40
//   L_00650F58 (0x00650F58): <- L_00650F28, L_00650F3F
//   L_00650F9F (0x00650F9F): <- L_00650F58, L_00650F8C
//   L_00650FEC (0x00650FEC): <- L_00650F9F, L_00650FD1
//   L_006511F7 (0x006511F7): <- L_006511BB, L_006511E4
//   L_0065120E (0x0065120E): <- L_00651237  [loop back: L_00651237]
//   L_00651210 (0x00651210): <- L_00651237  [loop back: L_00651237]
//   L_00651265 (0x00651265): <- L_00651210, L_00651246
//   L_00651317 (0x00651317): <- L_00651265, L_00651300
//   L_006513F9 (0x006513F9): <- L_006513AC, L_006513DC
//   L_006513FD (0x006513FD): <- L_006513AC, L_006513DC
//   L_0065144E (0x0065144E): <- L_006514A6  [loop back: L_006514A6]
//   L_00651458 (0x00651458): <- L_006513FD, L_006514A6  [loop back: L_006514A6]
//   L_00651559 (0x00651559): <- L_00651526, L_00651542
//   L_00651561 (0x00651561): <- L_006514C5, L_006514F4
// ===== loops (head, back edges, span of the loop region) ===================
//   L_00650B50 (0x00650B50): head line 264, back from L_00650B50, span 264-264
//   L_0065120E (0x0065120E): head line 847, back from L_00651237, span 847-876
//   L_00651210 (0x00651210): head line 853, back from L_00651237, span 853-876
//   L_0065144E (0x0065144E): head line 1135, back from L_006514A6, span 1135-1180
//   L_00651458 (0x00651458): head line 1137, back from L_006514A6, span 1137-1180
uint32_t CarBodyEntry_00650907(clMakeCarBaseGiant *self, ...)
{
    (void)self;
// ---- entry region (0x00650907, lift 1-149)
//      goto exits: L_00650945, L_00650947, L_00650986, L_00650988, L_006509A6, L_006509A8, L_006509AA, L_006509AC, L_006509D9, L_006509F0, L_006509F2
//      reconstructed below at the structural level.
//      globals: 0x94677C 0x996C30 0xA17740
    (void)g_94677C; (void)g_996C30; (void)g_A17740;

// ---- region L_006509F2 (0x006509F2, lift 150-263) join
//      preds: L_006509AC, L_006509D9
//      goto exits: L_00650A18, L_00650A29, L_00650A2B, L_00650AB1, L_00650AB3, L_00650AE1, L_00650B02, L_00650B67, L_00651002
//      reconstructed below at the structural level.
//      indirect call site(s): 00650AD9
//      @this ebx fields: +0xCC +0xEC +0xF0 +0x810 +0x848
    (void)self->m_00CC; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0810; (void)self->m_0848;
//      globals: 0x64ED00 0xEAEDF4 0xEAEF40
    (void)g_64ED00; (void)g_EAEDF4; (void)g_EAEF40;
//      calls (guest VA order):
    sub_0087CB40(); // 0x0087CB40

// ---- region L_00650B50 (0x00650B50, lift 264-407) LOOP HEAD (back edge from L_00650B50)
//      preds: L_00650B50
//      goto exits: L_00650B50, L_00650D40, L_00650D51, L_00650D53, L_00650EB0
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x46D
    (void)self->m_00CC; (void)self->m_046D;
//      globals: 0xA177D8 0xA17868
    (void)g_A177D8; (void)g_A17868;
//      calls (guest VA order):
    sub_0087CB40(); // 0x0087CB40

// ---- region L_00650D53 (0x00650D53, lift 408-585) join
//      preds: L_00650B67, L_00650D40
//      goto exits: L_00650EB2, L_00650EDB, L_00650EDD, L_00650EE9, L_00650EEC, L_00650F11, L_00650F26, L_00650F28, L_00650F3F, L_00650F58
//      reconstructed below at the structural level.
//      @this ebx fields: +0xD0 +0x390 +0x810 +0x910 +0x914 +0x918 +0x950 +0x954 +0x958
    (void)self->m_00D0; (void)self->m_0390; (void)self->m_0810; (void)self->m_0910; (void)self->m_0914; (void)self->m_0918;
    (void)self->m_0950; (void)self->m_0954; (void)self->m_0958;
//      globals: 0xEAEDA0
    (void)g_EAEDA0;
//      calls (guest VA order):
    sub_00838050(); // 0x00838050
    sub_005E3EB0(); // 0x005E3EB0
    StoreSubValue(); // 0x00676BF0

// ---- region L_00650F58 (0x00650F58, lift 586-621) join
//      preds: L_00650F28, L_00650F3F
//      goto exits: L_00650F8C, L_00650F9F
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650F9F (0x00650F9F, lift 622-661) join
//      preds: L_00650F58, L_00650F8C
//      goto exits: L_00650FD1, L_00650FEA, L_00650FEC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00650FEC (0x00650FEC, lift 662-829) join
//      preds: L_00650F9F, L_00650FD1
//      goto exits: L_00651022, L_0065104A, L_00651088, L_00651099, L_006510B6, L_006511BB, L_006511E4, L_006511F7
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xAAC +0xBF0
    (void)self->m_00CC; (void)self->m_0AAC; (void)self->m_0BF0;
//      globals: 0xA5C384 0xEAED9C 0xEAFF00 0xEAFF44
    (void)g_A5C384; (void)g_EAED9C; (void)g_EAFF00; (void)g_EAFF44;
//      calls (guest VA order):
    ResetTransformFloats(); // 0x00881BB0
    ForwardFloatToSlot1(); // 0x0065DF70
    sub_00633E70(); // 0x00633E70
    sub_0065B120(); // 0x0065B120
    clCarActDamageInSky__update(); // 0x00648AB0 x2
    clMakeCarBase__test_lock_bits(); // 0x00655410
    sub_00653BE7(); // 0x00653BE7
    sub_006517D9(); // 0x006517D9
    AbsFloat(); // 0x0041F220
    CipowThunk(); // 0x008F1C0C

// ---- region L_006511F7 (0x006511F7, lift 830-846) join
//      preds: L_006511BB, L_006511E4
//      goto exits: L_00651237
//      reconstructed below at the structural level.
//      globals: 0xA177F0
    (void)g_A177F0;

// ---- region L_0065120E (0x0065120E, lift 847-852) LOOP HEAD (back edge from L_00651237)
//      preds: L_00651237
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651210 (0x00651210, lift 853-907) LOOP HEAD (back edge from L_00651237)
//      preds: L_00651237
//      goto exits: L_0065120E, L_00651210, L_00651246, L_0065125B, L_00651265
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651265 (0x00651265, lift 908-987) join
//      preds: L_00651210, L_00651246
//      goto exits: L_00651300, L_00651315, L_00651317
//      reconstructed below at the structural level.
//      @this ebx fields: +0x3A4
    (void)self->m_03A4;
//      globals: 0x992668
    (void)g_992668;
//      calls (guest VA order):
    sub_0040FA40(); // 0x0040FA40 x2

// ---- region L_00651317 (0x00651317, lift 988-1098) join
//      preds: L_00651265, L_00651300
//      goto exits: L_00651348, L_00651357, L_006513AC, L_006513DC, L_006513F9, L_006513FD
//      reconstructed below at the structural level.
//      indirect call site(s): 00651385, 006513A2
//      globals: 0x9434CC 0x943658 0x9BE4A0 0xA102E0 0xA10334 0xA17D20 0xA18208
    (void)g_9434CC; (void)g_943658; (void)g_9BE4A0; (void)g_A102E0; (void)g_A10334; (void)g_A17D20; (void)g_A18208;
//      calls (guest VA order):
    sub_00412300(); // 0x00412300
    sub_008F1BD6(); // 0x008F1BD6 x2

// ---- region L_006513F9 (0x006513F9, lift 1099-1106) join
//      preds: L_006513AC, L_006513DC
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006513FD (0x006513FD, lift 1107-1134) join
//      preds: L_006513AC, L_006513DC
//      goto exits: L_00651458, L_006514A6
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;
//      globals: 0xA17C60 0xA17F10
    (void)g_A17C60; (void)g_A17F10;
//      calls (guest VA order):
    sub_008F1C06(); // 0x008F1C06

// ---- region L_0065144E (0x0065144E, lift 1135-1136) LOOP HEAD (back edge from L_006514A6)
//      preds: L_006514A6
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;

// ---- region L_00651458 (0x00651458, lift 1137-1283) join LOOP HEAD (back edge from L_006514A6)
//      preds: L_006513FD, L_006514A6
//      goto exits: L_0065144E, L_00651458, L_00651491, L_006514C5, L_006514F1, L_006514F4, L_006514FE, L_00651514, L_00651526, L_00651542, L_00651559, L_00651561
//      reconstructed below at the structural level.
//      @this ebx fields: +0x8A0
    (void)self->m_08A0;
//      globals: 0x9915B4 0xA17A50 0xA18480
    (void)g_9915B4; (void)g_A17A50; (void)g_A18480;
//      calls (guest VA order):
    sub_0065156F(); // 0x0065156F x2

// ---- region L_00651559 (0x00651559, lift 1284-1289) join
//      preds: L_00651526, L_00651542
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00651561 (0x00651561, lift 1290-1303) join
//      preds: L_006514C5, L_006514F4
//      reconstructed below at the structural level.
//      globals: 0xA17740
    (void)g_A17740;
//      calls (guest VA order):
    sub_0065156F(); // 0x0065156F

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 1255 lines, 107 labels; @branches 100, @indirect 5.
// ABI: ret 0x4 (1 stack dwords), 0 guest argument dword(s) beside the object.
// Frame: full prologue (push ebp / mov ebp,esp / aligned esp).
// First join/state head: L_0066AA8D (lift line 281).
// Loop heads (labels with a back edge): 4: L_0066AFF8, L_0066B020, L_0066B065, L_0066B0C0
// Exit: 0066B52A.
//
// @lift 0066A730
// @this ecx
// @class clMakeCarBaseGiant
// @branches 100
// @indirect 5
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_0066AA8D (0x0066AA8D): <- L_0066A878, L_0066AA63
//   L_0066AAB0 (0x0066AAB0): <- L_0066A7D2, L_0066AA63
//   L_0066ABAB (0x0066ABAB): <- L_0066AAB0, L_0066AB41, L_0066AB75
//   L_0066AC89 (0x0066AC89): <- L_0066ABAB, L_0066AC81
//   L_0066ACF6 (0x0066ACF6): <- L_0066AC89, L_0066ACEE
//   L_0066AD63 (0x0066AD63): <- L_0066ACF6, L_0066AD5B
//   L_0066AF48 (0x0066AF48): <- L_0066AF18, L_0066AF2A
//   L_0066AFB0 (0x0066AFB0): <- L_0066AF86, L_0066AF97
//   L_0066AFF8 (0x0066AFF8): <- L_0066B089  [loop back: L_0066B089]
//   L_0066B020 (0x0066B020): <- L_0066B09E  [loop back: L_0066B09E]
//   L_0066B065 (0x0066B065): <- L_0066B0E4  [loop back: L_0066B0E4]
//   L_0066B0C0 (0x0066B0C0): <- L_0066B0F9  [loop back: L_0066B0F9]
//   L_0066B10A (0x0066B10A): <- L_0066AE24, L_0066AE70
//   L_0066B19A (0x0066B19A): <- L_0066B172, L_0066B181
//   L_0066B1FA (0x0066B1FA): <- L_0066B1D0, L_0066B1DF
//   L_0066B326 (0x0066B326): <- L_0066B2FC, L_0066B30B
//   L_0066B386 (0x0066B386): <- L_0066B35C, L_0066B36D
//   L_0066B42F (0x0066B42F): <- L_0066B3CC, L_0066B427
//   L_0066B43C (0x0066B43C): <- L_0066B240, L_0066B2AC, L_0066B2C0
//   L_0066B4CF (0x0066B4CF): <- L_0066AE70, L_0066AF64, L_0066AFB0, L_0066B03F, L_0066B065, L_0066B0C0, L_0066B11E, L_0066B240, L_0066B3CC, L_0066B43C
// ===== loops (head, back edges, span of the loop region) ===================
//   L_0066AFF8 (0x0066AFF8): head line 769, back from L_0066B089, span 769-819
//   L_0066B020 (0x0066B020): head line 784, back from L_0066B09E, span 784-827
//   L_0066B065 (0x0066B065): head line 808, back from L_0066B0E4, span 808-851
//   L_0066B0C0 (0x0066B0C0): head line 840, back from L_0066B0F9, span 840-859
uint32_t CarBodyEntry_0066A730(clMakeCarBaseGiant *self, ...)
{
    (void)self;
// ---- entry region (0x0066A730, lift 1-280)
//      goto exits: L_0066A792, L_0066A7B8, L_0066A7C8, L_0066A7D2, L_0066A878, L_0066A8AF, L_0066A8EE, L_0066A92B, L_0066A945, L_0066A952, L_0066A9C4, L_0066A9C7, L_0066A9D2, L_0066AA44, L_0066AA47, L_0066AA52, L_0066AA63, L_0066AA8D, L_0066AAB0
//      reconstructed below at the structural level.
//      @this ecx fields: +0x9C +0x48C +0x814
    (void)self->m_009C; (void)self->m_048C; (void)self->m_0814;
//      globals: 0x66A8AF 0x66A8EE 0x66B530 0x66B538 0x9BE9E8 0xA178B8 0xA178C0 0xA57ABC
    (void)g_66A8AF; (void)g_66A8EE; (void)g_66B530; (void)g_66B538; (void)g_9BE9E8; (void)g_A178B8; (void)g_A178C0; (void)g_A57ABC;
//      calls (guest VA order):
    sub_0065E3E0(); // 0x0065E3E0
    sub_00669830(); // 0x00669830 x14
    sub_004C1AE0(); // 0x004C1AE0
    sub_008386E0(); // 0x008386E0 x8
    sub_00690940(); // 0x00690940 x3
    sub_00668BD0(); // 0x00668BD0 x3

// ---- region L_0066AA8D (0x0066AA8D, lift 281-291) join
//      preds: L_0066A878, L_0066AA63
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_0066AAB0 (0x0066AAB0, lift 292-381) join
//      preds: L_0066A7D2, L_0066AA63
//      goto exits: L_0066AB41, L_0066AB75, L_0066ABAB, L_0066B519
//      reconstructed below at the structural level.
//      globals: 0xEAED9C 0xEB8FA8
    (void)g_EAED9C; (void)g_EB8FA8;

// ---- region L_0066ABAB (0x0066ABAB, lift 382-458) join
//      preds: L_0066AAB0, L_0066AB41, L_0066AB75
//      goto exits: L_0066AC81, L_0066AC87, L_0066AC89
//      reconstructed below at the structural level.
//      indirect call site(s): 0066AC7B
//      @this ecx fields: +0xC +0xD0 +0x108 +0x348 +0x8A4 +0xC3C
    (void)self->m_000C; (void)self->m_00D0; (void)self->m_0108; (void)self->m_0348; (void)self->m_08A4; (void)self->m_0C3C;
//      calls (guest VA order):
    sub_0065E8F0(); // 0x0065E8F0

// ---- region L_0066AC89 (0x0066AC89, lift 459-496) join
//      preds: L_0066ABAB, L_0066AC81
//      goto exits: L_0066ACEE, L_0066ACF4, L_0066ACF6
//      reconstructed below at the structural level.
//      indirect call site(s): 0066ACE8
//      @this ecx fields: +0xD0 +0x108 +0x8A4 +0xC3C
    (void)self->m_00D0; (void)self->m_0108; (void)self->m_08A4; (void)self->m_0C3C;
//      calls (guest VA order):
    sub_0066B550(); // 0x0066B550
    sub_0065E8F0(); // 0x0065E8F0

// ---- region L_0066ACF6 (0x0066ACF6, lift 497-534) join
//      preds: L_0066AC89, L_0066ACEE
//      goto exits: L_0066AD5B, L_0066AD61, L_0066AD63
//      reconstructed below at the structural level.
//      indirect call site(s): 0066AD55
//      @this ecx fields: +0xD0 +0x108 +0x8A4 +0xC3C
    (void)self->m_00D0; (void)self->m_0108; (void)self->m_08A4; (void)self->m_0C3C;
//      calls (guest VA order):
    sub_0066B550(); // 0x0066B550
    sub_0065E8F0(); // 0x0065E8F0

// ---- region L_0066AD63 (0x0066AD63, lift 535-704) join
//      preds: L_0066ACF6, L_0066AD5B
//      goto exits: L_0066AE0B, L_0066AE20, L_0066AE24, L_0066AE4F, L_0066AE51, L_0066AE6E, L_0066AE70, L_0066AF18, L_0066AF2A, L_0066AF3E, L_0066AF47, L_0066AF48, L_0066AF64, L_0066AFD6, L_0066B108, L_0066B10A, L_0066B4CF
//      reconstructed below at the structural level.
//      globals: 0xA17740 0xA178B8 0xA178C0 0xA17B18
    (void)g_A17740; (void)g_A178B8; (void)g_A178C0; (void)g_A17B18;
//      calls (guest VA order):
    sub_0066B550(); // 0x0066B550
    sub_00873E80(); // 0x00873E80
    sub_00849C90(); // 0x00849C90 x2
    sub_00669830(); // 0x00669830 x8
    sub_0066A710(); // 0x0066A710

// ---- region L_0066AF48 (0x0066AF48, lift 705-744) join
//      preds: L_0066AF18, L_0066AF2A
//      goto exits: L_0066AF86, L_0066AF97, L_0066AFA6, L_0066AFAF, L_0066AFB0, L_0066B4CF
//      reconstructed below at the structural level.
//      calls (guest VA order):
    sub_006697D0(); // 0x006697D0
    sub_00658F50(); // 0x00658F50
    sub_006696C0(); // 0x006696C0
    sub_0066A6F0(); // 0x0066A6F0

// ---- region L_0066AFB0 (0x0066AFB0, lift 745-768) join
//      preds: L_0066AF86, L_0066AF97
//      goto exits: L_0066B010, L_0066B03F, L_0066B4CF
//      reconstructed below at the structural level.
//      calls (guest VA order):
    sub_006697D0(); // 0x006697D0
    sub_00658F50(); // 0x00658F50
    sub_006696C0(); // 0x006696C0
    sub_0066A710(); // 0x0066A710

// ---- region L_0066AFF8 (0x0066AFF8, lift 769-783) LOOP HEAD (back edge from L_0066B089)
//      preds: L_0066B089
//      goto exits: L_0066B036, L_0066B089
//      reconstructed below at the structural level.
//      calls (guest VA order):
    sub_006697D0(); // 0x006697D0
    sub_00658F50(); // 0x00658F50

// ---- region L_0066B020 (0x0066B020, lift 784-807) LOOP HEAD (back edge from L_0066B09E)
//      preds: L_0066B09E
//      goto exits: L_0066B0B0, L_0066B4CF
//      reconstructed below at the structural level.
//      calls (guest VA order):
    sub_006697D0(); // 0x006697D0
    sub_00658F50(); // 0x00658F50
    sub_006696C0(); // 0x006696C0
    sub_0066A6F0(); // 0x0066A6F0

// ---- region L_0066B065 (0x0066B065, lift 808-839) LOOP HEAD (back edge from L_0066B0E4)
//      preds: L_0066B0E4
//      goto exits: L_0066AFF8, L_0066B020, L_0066B09E, L_0066B0E4, L_0066B4CF
//      reconstructed below at the structural level.
//      calls (guest VA order):
    sub_006697D0(); // 0x006697D0
    sub_00658F50(); // 0x00658F50
    sub_006696C0(); // 0x006696C0

// ---- region L_0066B0C0 (0x0066B0C0, lift 840-869) LOOP HEAD (back edge from L_0066B0F9)
//      preds: L_0066B0F9
//      goto exits: L_0066B065, L_0066B0C0, L_0066B0F9, L_0066B4CF
//      reconstructed below at the structural level.
//      calls (guest VA order):
    sub_006697D0(); // 0x006697D0
    sub_00658F50(); // 0x00658F50
    sub_006696C0(); // 0x006696C0

// ---- region L_0066B10A (0x0066B10A, lift 870-919) join
//      preds: L_0066AE24, L_0066AE70
//      goto exits: L_0066B11C, L_0066B11E, L_0066B172, L_0066B181, L_0066B190, L_0066B199, L_0066B19A, L_0066B1A6, L_0066B2D2, L_0066B463, L_0066B4CF
//      reconstructed below at the structural level.
//      globals: 0xA178B8
    (void)g_A178B8;

// ---- region L_0066B19A (0x0066B19A, lift 920-955) join
//      preds: L_0066B172, L_0066B181
//      goto exits: L_0066B1D0, L_0066B1DF, L_0066B1F0, L_0066B1F9, L_0066B1FA, L_0066B206
//      reconstructed below at the structural level.
//      globals: 0xA178C0
    (void)g_A178C0;
//      calls (guest VA order):
    sub_006697D0(); // 0x006697D0

// ---- region L_0066B1FA (0x0066B1FA, lift 956-1057) join
//      preds: L_0066B1D0, L_0066B1DF
//      goto exits: L_0066B240, L_0066B2AC, L_0066B2C0, L_0066B2FC, L_0066B30B, L_0066B31C, L_0066B325, L_0066B326, L_0066B332, L_0066B43C, L_0066B4CF
//      reconstructed below at the structural level.
//      indirect call site(s): 0066B296
//      @this ecx fields: +0xC +0xD0 +0x108 +0x810 +0x8A4 +0xC3C
    (void)self->m_000C; (void)self->m_00D0; (void)self->m_0108; (void)self->m_0810; (void)self->m_08A4; (void)self->m_0C3C;
//      globals: 0xA178B8
    (void)g_A178B8;
//      calls (guest VA order):
    sub_006697D0(); // 0x006697D0
    IsSlotFree(); // 0x0066C380
    sub_00669830(); // 0x00669830 x4
    sub_006696F0(); // 0x006696F0
    sub_0065E8F0(); // 0x0065E8F0

// ---- region L_0066B326 (0x0066B326, lift 1058-1093) join
//      preds: L_0066B2FC, L_0066B30B
//      goto exits: L_0066B35C, L_0066B36D, L_0066B37C, L_0066B385, L_0066B386, L_0066B392
//      reconstructed below at the structural level.
//      globals: 0xA178C0
    (void)g_A178C0;
//      calls (guest VA order):
    sub_006697D0(); // 0x006697D0

// ---- region L_0066B386 (0x0066B386, lift 1094-1151) join
//      preds: L_0066B35C, L_0066B36D
//      goto exits: L_0066B3CC, L_0066B427, L_0066B42D, L_0066B42F, L_0066B4CF
//      reconstructed below at the structural level.
//      indirect call site(s): 0066B421
//      @this ecx fields: +0xC +0xD0 +0x108 +0x810 +0x8A4 +0xC3C
    (void)self->m_000C; (void)self->m_00D0; (void)self->m_0108; (void)self->m_0810; (void)self->m_08A4; (void)self->m_0C3C;
//      calls (guest VA order):
    sub_006697D0(); // 0x006697D0
    IsSlotFree(); // 0x0066C380
    sub_00669830(); // 0x00669830
    sub_006696F0(); // 0x006696F0
    sub_0065E8F0(); // 0x0065E8F0

// ---- region L_0066B42F (0x0066B42F, lift 1152-1156) join
//      preds: L_0066B3CC, L_0066B427
//      reconstructed below at the structural level.
//      calls (guest VA order):
    sub_00669830(); // 0x00669830

// ---- region L_0066B43C (0x0066B43C, lift 1157-1211) join
//      preds: L_0066B240, L_0066B2AC, L_0066B2C0
//      goto exits: L_0066B487, L_0066B4CF
//      reconstructed below at the structural level.
//      calls (guest VA order):
    sub_006696F0(); // 0x006696F0
    sub_00669830(); // 0x00669830 x11
    sub_004C1AE0(); // 0x004C1AE0

// ---- region L_0066B4CF (0x0066B4CF, lift 1212-1255) join
//      preds: L_0066AE70, L_0066AF64, L_0066AFB0, L_0066B03F, L_0066B065, L_0066B0C0, L_0066B11E, L_0066B240, L_0066B3CC, L_0066B43C
//      goto exits: L_0066B4F8, L_0066B4FA, L_0066B511, L_0066B513
//      reconstructed below at the structural level.
//      globals: 0xA178B8 0xA178C0
    (void)g_A178B8; (void)g_A178C0;
//      calls (guest VA order):
    sub_008C68A1(); // 0x008C68A1

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
}
