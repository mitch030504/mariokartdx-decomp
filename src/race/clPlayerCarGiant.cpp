// ---------------------------------------------------------------------------
// clPlayerCarGiant.cpp - structure-first reconstruction of the giant
// clPlayerCar bodies of the B21-race cont-kart2-giant slice.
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
#include "mkdx/race/clPlayerCarGiant.h"
namespace mkdx {
// ===== structure ===========================================================
// lift 1301 lines, 87 labels; @branches 109, @indirect 9.
// ABI: ret 0x4 (1 stack dwords), 0 guest argument dword(s) beside the object.
// Frame: full prologue (push ebp / mov ebp,esp / aligned esp).
// First join/state head: L_00663512 (lift line 89).
// Loop heads (labels with a back edge): 4: L_00663896, L_00663898, L_00663A10, L_00663BCC
// Exit: 00663FE5.
//
// @lift 00663400
// @this esi
// @class clPlayerCarGiant
// @branches 109
// @indirect 9
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_00663512 (0x00663512): <- L_006634D7, L_006634FF
//   L_00663527 (0x00663527): <- L_006634D7, L_00663512
//   L_006635D1 (0x006635D1): <- L_00663565, L_00663583
//   L_00663797 (0x00663797): <- L_00663620, L_0066369A, L_0066371E
//   L_00663809 (0x00663809): <- L_00663797, L_006637F7
//   L_00663896 (0x00663896): <- L_0066386A, L_006638D0  [loop back: L_006638D0]
//   L_00663898 (0x00663898): <- L_006638FE, L_0066390A  [loop back: L_006638FE,L_0066390A]
//   L_006639D0 (0x006639D0): <- L_00663990, L_006639B5
//   L_006639E6 (0x006639E6): <- L_00663898, L_0066394C
//   L_00663A10 (0x00663A10): <- L_00663A1A  [loop back: L_00663A1A]
//   L_00663A33 (0x00663A33): <- L_00663A10, L_00663A1A
//   L_00663B8D (0x00663B8D): <- L_00663B4D, L_00663B72
//   L_00663BA3 (0x00663BA3): <- L_00663ACB, L_00663B09
//   L_00663BCC (0x00663BCC): <- L_00663BD6  [loop back: L_00663BD6]
//   L_00663BEF (0x00663BEF): <- L_00663BCC, L_00663BD6
//   L_00663C1F (0x00663C1F): <- L_00663BEF, L_00663C10
//   L_00663C93 (0x00663C93): <- L_00663797, L_00663809, L_00663A6B, L_00663ABD, L_00663C1F, L_00663C66, L_00663C70
//   L_00663D73 (0x00663D73): <- L_00663D2B, L_00663D59
//   L_00663ED6 (0x00663ED6): <- L_00663E78, L_00663EC5
//   L_00663FDF (0x00663FDF): <- L_00663ED6, L_00663F8B
// ===== loops (head, back edges, span of the loop region) ===================
//   L_00663896 (0x00663896): head line 395, back from L_006638D0, span 395-421
//   L_00663898 (0x00663898): head line 400, back from L_006638FE,L_0066390A, span 400-447
//   L_00663A10 (0x00663A10): head line 588, back from L_00663A1A, span 588-596
//   L_00663BCC (0x00663BCC): head line 824, back from L_00663BD6, span 824-832
uint32_t PlayerCarBodyEntry_00663400(clPlayerCarGiant *self, ...)
{
    (void)self;
// ---- entry region (0x00663400, lift 1-88)
//      goto exits: L_006634D5, L_006634D7, L_006634FF, L_00663512, L_00663527, L_00663620
//      reconstructed below at the structural level.
//      indirect call site(s): 00663504
//      @this esi fields: +0xCC +0xEC +0xF0 +0xCE4 +0xCE8 +0xCEC +0xD6D
    (void)self->m_00CC; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0CE4; (void)self->m_0CE8; (void)self->m_0CEC;
    (void)self->m_0D6D;
//      globals: 0xEAEEB4
    (void)g_EAEEB4;
//      calls (guest VA order):
    sub_0065B290(); // 0x0065B290
    sub_005F70B0(); // 0x005F70B0

// ---- region L_00663512 (0x00663512, lift 89-93) join
//      preds: L_006634D7, L_006634FF
//      goto exits: L_00663527
//      reconstructed below at the structural level.
//      @this esi fields: +0x348
    (void)self->m_0348;
//      globals: 0xEC2A08
    (void)g_EC2A08;

// ---- region L_00663527 (0x00663527, lift 94-150) join
//      preds: L_006634D7, L_00663512
//      goto exits: L_00663544, L_00663563, L_00663565, L_00663583, L_006635D1, L_006635DA, L_006635E0
//      reconstructed below at the structural level.
//      indirect call site(s): 006635BC
//      @this esi fields: +0x99 +0x490
    (void)self->m_0099; (void)self->m_0490;
//      globals: 0xA17740 0xA17C50 0xEAED9C
    (void)g_A17740; (void)g_A17C50; (void)g_EAED9C;

// ---- region L_006635D1 (0x006635D1, lift 151-303) join
//      preds: L_00663565, L_00663583
//      goto exits: L_0066361E, L_00663620, L_0066369A, L_0066371C, L_0066371E, L_0066372A, L_0066378D, L_00663797
//      reconstructed below at the structural level.
//      indirect call site(s): 0066376C
//      @this esi fields: +0xCC +0xEC +0xF0 +0x348 +0x48C +0xCBC
    (void)self->m_00CC; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0348; (void)self->m_048C; (void)self->m_0CBC;
//      globals: 0xA17880 0xA17990 0xA17F48 0xEAED9C 0xEAEE5C 0xEAEE80 0xEAEEA4 0xEB8FA8
    (void)g_A17880; (void)g_A17990; (void)g_A17F48; (void)g_EAED9C; (void)g_EAEE5C; (void)g_EAEE80; (void)g_EAEEA4; (void)g_EB8FA8;
//      calls (guest VA order):
    sub_006258F0(); // 0x006258F0

// ---- region L_00663797 (0x00663797, lift 304-335) join
//      preds: L_00663620, L_0066369A, L_0066371E
//      goto exits: L_006637F7, L_00663809, L_00663C93
//      reconstructed below at the structural level.
//      @this esi fields: +0xEC +0xF0 +0xCE4 +0xCE8 +0xCEC +0xD6C
    (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0CE4; (void)self->m_0CE8; (void)self->m_0CEC; (void)self->m_0D6C;

// ---- region L_00663809 (0x00663809, lift 336-394) join
//      preds: L_00663797, L_006637F7
//      goto exits: L_00663848, L_0066384A, L_00663868, L_0066386A, L_00663896, L_006638D0, L_00663C93
//      reconstructed below at the structural level.
//      indirect call site(s): 00663835, 00663851
//      @this esi fields: +0x99 +0x9A +0xCC
    (void)self->m_0099; (void)self->m_009A; (void)self->m_00CC;
//      globals: 0x98BCD8 0xA17740 0xA178D0 0xA8CFE4
    (void)g_98BCD8; (void)g_A17740; (void)g_A178D0; (void)g_A8CFE4;

// ---- region L_00663896 (0x00663896, lift 395-399) join LOOP HEAD (back edge from L_006638D0)
//      preds: L_0066386A, L_006638D0
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00663898 (0x00663898, lift 400-546) join LOOP HEAD (back edge from L_006638FE,L_0066390A)
//      preds: L_006638FE, L_0066390A
//      goto exits: L_00663896, L_00663898, L_006638FE, L_00663908, L_0066390A, L_0066394C, L_00663990, L_006639B5, L_006639CA, L_006639D0, L_006639E6, L_00663ACB
//      reconstructed below at the structural level.
//      @this esi fields: +0x99 +0x9A +0xCC +0x810
    (void)self->m_0099; (void)self->m_009A; (void)self->m_00CC; (void)self->m_0810;
//      globals: 0xA177E0 0xA17888 0xA17910 0xEAED9C
    (void)g_A177E0; (void)g_A17888; (void)g_A17910; (void)g_EAED9C;

// ---- region L_006639D0 (0x006639D0, lift 547-560) join
//      preds: L_00663990, L_006639B5
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_006639E6 (0x006639E6, lift 561-587) join
//      preds: L_00663898, L_0066394C
//      goto exits: L_00663A1A, L_00663A2F
//      reconstructed below at the structural level.
//      @this esi fields: +0x48C
    (void)self->m_048C;

// ---- region L_00663A10 (0x00663A10, lift 588-620) LOOP HEAD (back edge from L_00663A1A)
//      preds: L_00663A1A
//      goto exits: L_00663A10, L_00663A33
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00663A33 (0x00663A33, lift 621-784) join
//      preds: L_00663A10, L_00663A1A
//      goto exits: L_00663A4D, L_00663A4F, L_00663A69, L_00663A6B, L_00663ABD, L_00663B09, L_00663B4D, L_00663B72, L_00663B87, L_00663B8D, L_00663BA3, L_00663C70, L_00663C93
//      reconstructed below at the structural level.
//      indirect call site(s): 00663A3A, 00663A56
//      @this esi fields: +0x99 +0xCC
    (void)self->m_0099; (void)self->m_00CC;
//      globals: 0xA17740 0xA177E0 0xA17910 0xA179A8 0xEAED9C
    (void)g_A17740; (void)g_A177E0; (void)g_A17910; (void)g_A179A8; (void)g_EAED9C;

// ---- region L_00663B8D (0x00663B8D, lift 785-798) join
//      preds: L_00663B4D, L_00663B72
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00663BA3 (0x00663BA3, lift 799-823) join
//      preds: L_00663ACB, L_00663B09
//      goto exits: L_00663BD6, L_00663BEB
//      reconstructed below at the structural level.
//      @this esi fields: +0x48C
    (void)self->m_048C;

// ---- region L_00663BCC (0x00663BCC, lift 824-856) LOOP HEAD (back edge from L_00663BD6)
//      preds: L_00663BD6
//      goto exits: L_00663BCC, L_00663BEF
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00663BEF (0x00663BEF, lift 857-869) join
//      preds: L_00663BCC, L_00663BD6
//      goto exits: L_00663C10, L_00663C1F
//      reconstructed below at the structural level.
//      @this esi fields: +0x348
    (void)self->m_0348;
//      globals: 0xEAEE5C
    (void)g_EAEE5C;

// ---- region L_00663C1F (0x00663C1F, lift 870-908) join
//      preds: L_00663BEF, L_00663C10
//      goto exits: L_00663C66, L_00663C93
//      reconstructed below at the structural level.
//      indirect call site(s): 00663C26
//      @this esi fields: +0x99 +0x348
    (void)self->m_0099; (void)self->m_0348;
//      globals: 0x946780 0xA17738 0xA17DF8 0xEAEE5C
    (void)g_946780; (void)g_A17738; (void)g_A17DF8; (void)g_EAEE5C;

// ---- region L_00663C93 (0x00663C93, lift 909-1018) join
//      preds: L_00663797, L_00663809, L_00663A6B, L_00663ABD, L_00663C1F, L_00663C66, L_00663C70
//      goto exits: L_00663CC1, L_00663CC4, L_00663CF6, L_00663CFF, L_00663D23, L_00663D2B, L_00663D59, L_00663D71, L_00663D73, L_00663E51, L_00663E78
//      reconstructed below at the structural level.
//      @this esi fields: +0x3A4 +0x48C +0x810 +0xCEC
    (void)self->m_03A4; (void)self->m_048C; (void)self->m_0810; (void)self->m_0CEC;
//      globals: 0x946784 0x99265C 0xA17740 0xA17F40 0xEAEE80
    (void)g_946784; (void)g_99265C; (void)g_A17740; (void)g_A17F40; (void)g_EAEE80;
//      calls (guest VA order):
    IndexToEntry(); // 0x006495A0 x2

// ---- region L_00663D73 (0x00663D73, lift 1019-1191) join
//      preds: L_00663D2B, L_00663D59
//      goto exits: L_00663D98, L_00663DA7, L_00663DA9, L_00663DAC, L_00663E38, L_00663E44, L_00663E6D, L_00663EC5, L_00663ECF, L_00663ED6
//      reconstructed below at the structural level.
//      @this esi fields: +0xCC +0x348 +0x810
    (void)self->m_00CC; (void)self->m_0348; (void)self->m_0810;
//      globals: 0xA17AD8 0xA17CD8 0xEAEE80 0xEC2A34
    (void)g_A17AD8; (void)g_A17CD8; (void)g_EAEE80; (void)g_EC2A34;
//      calls (guest VA order):
    CarScaleRatio(); // 0x00873EC0 x3
    sub_004B75D0(); // 0x004B75D0

// ---- region L_00663ED6 (0x00663ED6, lift 1192-1292) join
//      preds: L_00663E78, L_00663EC5
//      goto exits: L_00663F8B, L_00663FDD, L_00663FDF
//      reconstructed below at the structural level.
//      indirect call site(s): 00663FC6
//      globals: 0x992308 0xA17738 0xEAED9C 0xEB8FA8
    (void)g_992308; (void)g_A17738; (void)g_EAED9C; (void)g_EB8FA8;

// ---- region L_00663FDF (0x00663FDF, lift 1293-1301) join
//      preds: L_00663ED6, L_00663F8B
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 1209 lines, 72 labels; @branches 100, @indirect 9.
// ABI: ret 0x4 (1 stack dwords), 0 guest argument dword(s) beside the object.
// Frame: full prologue (push ebp / mov ebp,esp / aligned esp, SEH handler chain).
// First join/state head: L_00661284 (lift line 49).
// Loop heads (labels with a back edge): 4: L_00661284, L_00661649, L_00661EFD, L_00661FB0
// Exit: 00662089.
//
// @lift 00661200
// @this ebx
// @class clPlayerCarGiant
// @branches 100
// @indirect 9
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_00661284 (0x00661284): <- L_00662021  [loop back: L_00662021]
//   L_0066134A (0x0066134A): <- L_00661284, L_00661315
//   L_00661354 (0x00661354): <- L_00661315, L_0066133A
//   L_006613F6 (0x006613F6): <- L_00661354, L_006613B5
//   L_0066145B (0x0066145B): <- L_006613F6, L_0066144B
//   L_006614A2 (0x006614A2): <- L_0066145B, L_0066148F
//   L_006614C7 (0x006614C7): <- L_006613F6, L_0066145B
//   L_0066160F (0x0066160F): <- L_006614CB, L_006615B2, L_006615C3, L_006615F8
//   L_00661649 (0x00661649): <- L_00661684  [loop back: L_00661684]
//   L_00661684 (0x00661684): <- L_00661649, L_0066165A
//   L_00661711 (0x00661711): <- L_0066160F, L_00661684
//   L_00661920 (0x00661920): <- L_00661849, L_006618EB, L_00661910
//   L_006619FC (0x006619FC): <- L_006619CA, L_006619EB
//   L_00661A48 (0x00661A48): <- L_006619FC, L_00661A39
//   L_00661B4C (0x00661B4C): <- L_00661A48, L_00661B1C
//   L_00661EFD (0x00661EFD): <- L_00661CE2, L_00661F2A  [loop back: L_00661F2A]
//   L_00661F64 (0x00661F64): <- L_00661F31, L_00661F52
//   L_00661FB0 (0x00661FB0): <- L_00661FE6  [loop back: L_00661FE6]
//   L_00662021 (0x00662021): <- L_00661F64, L_00661FD5, L_00661FE6, L_00661FEE
// ===== loops (head, back edges, span of the loop region) ===================
//   L_00661284 (0x00661284): head line 49, back from L_00662021, span 49-1176
//   L_00661649 (0x00661649): head line 364, back from L_00661684, span 364-387
//   L_00661EFD (0x00661EFD): head line 1054, back from L_00661F2A, span 1054-1074
//   L_00661FB0 (0x00661FB0): head line 1131, back from L_00661FE6, span 1131-1155
uint32_t PlayerCarBodyEntry_00661200(clPlayerCarGiant *self, ...)
{
    (void)self;
// ---- entry region (0x00661200, lift 1-48)
//      goto exits: L_00661272, L_00662041
//      reconstructed below at the structural level.
//      globals: 0x919BBB 0xA57ABC
    (void)g_919BBB; (void)g_A57ABC;
//      calls (guest VA order):
    __ftol2(); // 0x008F1A20

// ---- region L_00661284 (0x00661284, lift 49-97) LOOP HEAD (back edge from L_00662021)
//      preds: L_00662021
//      goto exits: L_00661315, L_0066133A, L_0066134A, L_00661354
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x3A4
    (void)self->m_00CC; (void)self->m_03A4;
//      globals: 0xEAEF40 0xEB8F8C 0xEB8FA4
    (void)g_EAEF40; (void)g_EB8F8C; (void)g_EB8FA4;
//      calls (guest VA order):
    sub_0061CE60(); // 0x0061CE60
    sub_008C6F7E(); // 0x008C6F7E
    sub_006383A0(); // 0x006383A0 x2

// ---- region L_0066134A (0x0066134A, lift 98-100) join
//      preds: L_00661284, L_00661315
//      reconstructed below at the structural level.
//      globals: 0xEAEF40
    (void)g_EAEF40;

// ---- region L_00661354 (0x00661354, lift 101-148) join
//      preds: L_00661315, L_0066133A
//      goto exits: L_006613B5, L_006613F6
//      reconstructed below at the structural level.
//      indirect call site(s): 006613F4
//      @this ebx fields: +0xCC +0xCE4 +0xCE8
    (void)self->m_00CC; (void)self->m_0CE4; (void)self->m_0CE8;
//      globals: 0x992308 0x9BE6CC 0xA182AC 0xEC2A40
    (void)g_992308; (void)g_9BE6CC; (void)g_A182AC; (void)g_EC2A40;
//      calls (guest VA order):
    sub_00648530(); // 0x00648530
    sub_006074B0(); // 0x006074B0

// ---- region L_006613F6 (0x006613F6, lift 149-177) join
//      preds: L_00661354, L_006613B5
//      goto exits: L_0066144B, L_0066145B, L_006614C7, L_00661A61
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xEC +0xF0 +0xCE4 +0xCE8 +0xCEC
    (void)self->m_00CC; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0CE4; (void)self->m_0CE8; (void)self->m_0CEC;
//      globals: 0xEAEEB4
    (void)g_EAEEB4;

// ---- region L_0066145B (0x0066145B, lift 178-227) join
//      preds: L_006613F6, L_0066144B
//      goto exits: L_0066148F, L_006614A0, L_006614A2, L_006614C7
//      reconstructed below at the structural level.
//      indirect call site(s): 0066146B
//      @this ebx fields: +0x350
    (void)self->m_0350;
//      globals: 0x992668
    (void)g_992668;

// ---- region L_006614A2 (0x006614A2, lift 228-251) join
//      preds: L_0066145B, L_0066148F
//      goto exits: L_006614CB
//      reconstructed below at the structural level.
//      indirect call site(s): 006614B4, 006614C0

// ---- region L_006614C7 (0x006614C7, lift 252-348) join
//      preds: L_006613F6, L_0066145B
//      goto exits: L_006615B2, L_006615C3, L_006615F8, L_0066160D, L_0066160F
//      reconstructed below at the structural level.
//      indirect call site(s): 006615B7
//      @this ebx fields: +0xEC +0xF0 +0x350 +0xC40
    (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0350; (void)self->m_0C40;
//      calls (guest VA order):
    sub_00672080(); // 0x00672080

// ---- region L_0066160F (0x0066160F, lift 349-363) join
//      preds: L_006614CB, L_006615B2, L_006615C3, L_006615F8
//      goto exits: L_00661711, L_00661849
//      reconstructed below at the structural level.
//      @this ebx fields: +0x348 +0xBF4
    (void)self->m_0348; (void)self->m_0BF4;
//      globals: 0x996C74 0xA17748 0xEAEEA8
    (void)g_996C74; (void)g_A17748; (void)g_EAEEA8;

// ---- region L_00661649 (0x00661649, lift 364-386) LOOP HEAD (back edge from L_00661684)
//      preds: L_00661684
//      goto exits: L_0066165A, L_00661679, L_00661684, L_00661694
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x810
    (void)self->m_00CC; (void)self->m_0810;

// ---- region L_00661684 (0x00661684, lift 387-447) join
//      preds: L_00661649, L_0066165A
//      goto exits: L_00661649, L_006616F2, L_006616F4, L_00661711
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x3A4
    (void)self->m_00CC; (void)self->m_03A4;
//      globals: 0x946774 0x992668 0x996C74 0x996CE0
    (void)g_946774; (void)g_992668; (void)g_996C74; (void)g_996CE0;
//      calls (guest VA order):
    sub_0076B6A0(); // 0x0076B6A0

// ---- region L_00661711 (0x00661711, lift 448-583) join
//      preds: L_0066160F, L_00661684
//      goto exits: L_00661784, L_00661839, L_0066183D, L_006618EB, L_00661910, L_00661920
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0xEC +0xF0 +0x348 +0x350 +0xCE0
    (void)self->m_00CC; (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0348; (void)self->m_0350; (void)self->m_0CE0;
//      globals: 0x9BC49C 0xEAEE5C 0xEAEEA4 0xEAEEB8 0xEC2A08 0xEC2A3C
    (void)g_9BC49C; (void)g_EAEE5C; (void)g_EAEEA4; (void)g_EAEEB8; (void)g_EC2A08; (void)g_EC2A3C;
//      calls (guest VA order):
    IsBusy(); // 0x0076B910
    ResetBlock74(); // 0x0076B8B0
    sub_0076B460(); // 0x0076B460
    sub_00494DA0(); // 0x00494DA0

// ---- region L_00661920 (0x00661920, lift 584-675) join
//      preds: L_00661849, L_006618EB, L_00661910
//      goto exits: L_0066194C, L_0066197B, L_0066197D, L_00661983, L_006619CA, L_006619EB, L_006619FC, L_00661A46
//      reconstructed below at the structural level.
//      @this ebx fields: +0xCC +0x878
    (void)self->m_00CC; (void)self->m_0878;
//      globals: 0x990F8C 0x9915B4 0x992658 0xA176D0 0xA179A8 0xA17A50 0xA17AE8 0xEAED9C
    (void)g_990F8C; (void)g_9915B4; (void)g_992658; (void)g_A176D0; (void)g_A179A8; (void)g_A17A50; (void)g_A17AE8; (void)g_EAED9C;
//      calls (guest VA order):
    sub_00663400(); // 0x00663400

// ---- region L_006619FC (0x006619FC, lift 676-719) join
//      preds: L_006619CA, L_006619EB
//      goto exits: L_00661A36, L_00661A39, L_00661A48
//      reconstructed below at the structural level.
//      globals: 0x996C30 0xA17740
    (void)g_996C30; (void)g_A17740;

// ---- region L_00661A48 (0x00661A48, lift 720-788) join
//      preds: L_006619FC, L_00661A39
//      goto exits: L_00661B1C, L_00661B4C
//      reconstructed below at the structural level.
//      @this ebx fields: +0xEC +0xF0 +0x348 +0x9E4 +0x9E8
    (void)self->m_00EC; (void)self->m_00F0; (void)self->m_0348; (void)self->m_09E4; (void)self->m_09E8;
//      globals: 0xEAEEA8 0xEC2A08
    (void)g_EAEEA8; (void)g_EC2A08;
//      calls (guest VA order):
    IsBusy(); // 0x0076B910
    ResetBlock74(); // 0x0076B8B0

// ---- region L_00661B4C (0x00661B4C, lift 789-1053) join
//      preds: L_00661A48, L_00661B1C
//      goto exits: L_00661B6F, L_00661BC3, L_00661C62, L_00661CDE, L_00661CE2, L_00661EFD, L_00661F2A, L_00661F5E
//      reconstructed below at the structural level.
//      indirect call site(s): 00661BC1
//      @this ebx fields: +0xCC +0xF8 +0x348 +0xC40
    (void)self->m_00CC; (void)self->m_00F8; (void)self->m_0348; (void)self->m_0C40;
//      globals: 0x98BE38 0xA177D8 0xA187F0 0xEAD0B0 0xEAEE80 0xEAF4B0 0xEB8FA4
    (void)g_98BE38; (void)g_A177D8; (void)g_A187F0; (void)g_EAD0B0; (void)g_EAEE80; (void)g_EAF4B0; (void)g_EB8FA4;
//      calls (guest VA order):
    sub_006CE820(); // 0x006CE820
    sub_00671970(); // 0x00671970
    sub_0064EE00(); // 0x0064EE00
    sub_00656490(); // 0x00656490
    sub_00662C30(); // 0x00662C30
    sub_006571C0(); // 0x006571C0
    sub_00655750(); // 0x00655750
    sub_00662090(); // 0x00662090
    sub_00656750(); // 0x00656750
    sub_0066E750(); // 0x0066E750
    sub_00662F30(); // 0x00662F30
    sub_00837D20(); // 0x00837D20 x2
    AbsFloat(); // 0x0041F220 x2
    Vec3Subtract(); // 0x00410140
    sub_0040FA40(); // 0x0040FA40
    sub_0040F960(); // 0x0040F960

// ---- region L_00661EFD (0x00661EFD, lift 1054-1109) join LOOP HEAD (back edge from L_00661F2A)
//      preds: L_00661CE2, L_00661F2A
//      goto exits: L_00661EFD, L_00661F2F, L_00661F31, L_00661F52, L_00661F58, L_00661F64
//      reconstructed below at the structural level.
//      globals: 0xA17F00 0xA18304 0xEAEE80
    (void)g_A17F00; (void)g_A18304; (void)g_EAEE80;
//      calls (guest VA order):
    AbsFloat(); // 0x0041F220

// ---- region L_00661F64 (0x00661F64, lift 1110-1130) join
//      preds: L_00661F31, L_00661F52
//      goto exits: L_00661FD5, L_00662021
//      reconstructed below at the structural level.
//      @this ebx fields: +0x348
    (void)self->m_0348;
//      globals: 0xEAEE5C 0xEAEE90
    (void)g_EAEE5C; (void)g_EAEE90;
//      calls (guest VA order):
    sub_0065F0C0(); // 0x0065F0C0

// ---- region L_00661FB0 (0x00661FB0, lift 1131-1175) LOOP HEAD (back edge from L_00661FE6)
//      preds: L_00661FE6
//      goto exits: L_00661FB0, L_00661FDA, L_00661FE0, L_00661FE6, L_00661FEE, L_00662017, L_00662021
//      reconstructed below at the structural level.
//      indirect call site(s): 00661FB8
//      calls (guest VA order):
    sub_00672CF0(); // 0x00672CF0

// ---- region L_00662021 (0x00662021, lift 1176-1209) join
//      preds: L_00661F64, L_00661FD5, L_00661FE6, L_00661FEE
//      goto exits: L_00661284, L_0066205D
//      reconstructed below at the structural level.
//      indirect call site(s): 0066205B, 00662064
//      @this ebx fields: +0x348
    (void)self->m_0348;
//      globals: 0xEAEF40
    (void)g_EAEF40;
//      calls (guest VA order):
    sub_008C68A1(); // 0x008C68A1

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
// ===== structure ===========================================================
// lift 1112 lines, 55 labels; @branches 43, @indirect 12.
// ABI: ret 0x4 (1 stack dwords), 0 guest argument dword(s) beside the object.
// Frame: full prologue (push ebp / mov ebp,esp / aligned esp).
// First join/state head: L_006622B0 (lift line 166).
// Loop heads (labels with a back edge): 0.
// Exit: 00662C11.
//
// @lift 006621C0
// @this edi
// @class clPlayerCarGiant
// @branches 43
// @indirect 12
// ===== state graph (join heads; predecessors from goto edges) ==============
//   L_006622B0 (0x006622B0): <- L_0066226B, L_006622A2
//   L_006624D4 (0x006624D4): <- L_00662345, L_00662385, L_006623C5, L_00662405
//   L_00662537 (0x00662537): <- L_006624F7, L_0066251E
//   L_0066299C (0x0066299C): <- L_00662968, L_00662989
//   L_00662A72 (0x00662A72): <- L_0066276A, L_006627C3
//   L_00662B13 (0x00662B13): <- L_0066264A, L_00662A72
// ===== loops (head, back edges, span of the loop region) ===================
//   none
uint32_t PlayerCarBodyEntry_006621C0(clPlayerCarGiant *self, ...)
{
    (void)self;
// ---- entry region (0x006621C0, lift 1-165)
//      goto exits: L_00662250, L_00662261, L_0066226B, L_00662295, L_006622A2, L_006622A8, L_006622B0, L_006622B6, L_00662B5C
//      reconstructed below at the structural level.
//      @this edi fields: +0xD4 +0x46D
    (void)self->m_00D4; (void)self->m_046D;
//      globals: 0xA17868 0xEAED9C
    (void)g_A17868; (void)g_EAED9C;

// ---- region L_006622B0 (0x006622B0, first insn 0x006622B6, lift 166-349) join
//      preds: L_0066226B, L_006622A2
//      goto exits: L_006622F0, L_006622FE, L_00662345, L_00662385, L_006623C5, L_00662405, L_00662445, L_006624B2, L_006624BC, L_006624D4, L_006626EE
//      reconstructed below at the structural level.
//      @this edi fields: +0xD4 +0x3A4 +0x878
    (void)self->m_00D4; (void)self->m_03A4; (void)self->m_0878;
//      globals: 0x662345 0x662385 0x6623C5 0x662405 0x662445 0x662C14 0xA17CD8 0xA17F00 0xEAED9C 0xEB8FA4
    (void)g_662345; (void)g_662385; (void)g_6623C5; (void)g_662405; (void)g_662445; (void)g_662C14; (void)g_A17CD8; (void)g_A17F00; (void)g_EAED9C; (void)g_EB8FA4;

// ---- region L_006624D4 (0x006624D4, lift 350-413) join
//      preds: L_00662345, L_00662385, L_006623C5, L_00662405
//      goto exits: L_006624F3, L_006624F7, L_0066251E, L_00662537
//      unsupported sub-block: x87/flag arithmetic only; no named helper or this-field in this range.

// ---- region L_00662537 (0x00662537, lift 414-918) join
//      preds: L_006624F7, L_0066251E
//      goto exits: L_00662574, L_0066258C, L_006625B9, L_006625D1, L_00662602, L_0066261A, L_00662644, L_00662648, L_0066264A, L_0066276A, L_006627C3, L_006627DC, L_00662829, L_0066286B, L_00662877, L_006628B8, L_006628D2, L_00662901, L_0066291B, L_0066294E ...
//      reconstructed below at the structural level.
//      indirect call site(s): 0066255C, 00662574, 006625A1, 006625B9, 006625EA, 00662602, 0066289E, 006628B8, 006628E7, 00662901, 00662934, 0066294E
//      @this edi fields: +0xCC +0xBF4
    (void)self->m_00CC; (void)self->m_0BF4;
//      globals: 0x9434D0 0x99318C 0xA176A0 0xA17738 0xA17740 0xA177D8 0xA177E0 0xA177F8 0xA17840 0xA179A8 0xA17AC8 0xA17CD8 0xA17F00
    (void)g_9434D0; (void)g_99318C; (void)g_A176A0; (void)g_A17738; (void)g_A17740; (void)g_A177D8; (void)g_A177E0; (void)g_A177F8; (void)g_A17840; (void)g_A179A8; (void)g_A17AC8; (void)g_A17CD8; (void)g_A17F00;
//      calls (guest VA order):
    CipowThunk(); // 0x008F1C0C
    Vec3Subtract(); // 0x00410140
    sub_0040F960(); // 0x0040F960
    CarScaleRatio(); // 0x00873EC0 x6

// ---- region L_0066299C (0x0066299C, lift 919-996) join
//      preds: L_00662968, L_00662989
//      goto exits: L_00662A1B
//      reconstructed below at the structural level.
//      @this edi fields: +0xCC
    (void)self->m_00CC;
//      globals: 0xA17740 0xA177E0
    (void)g_A17740; (void)g_A177E0;
//      calls (guest VA order):
    CarScaleRatio(); // 0x00873EC0 x3
    Vec3Subtract(); // 0x00410140
    sub_0040F960(); // 0x0040F960

// ---- region L_00662A72 (0x00662A72, lift 997-1049) join
//      preds: L_0066276A, L_006627C3
//      goto exits: L_00662AD9, L_00662ADD, L_00662B13
//      reconstructed below at the structural level.
//      globals: 0xA17CD8 0xA17F00 0xA17F30
    (void)g_A17CD8; (void)g_A17F00; (void)g_A17F30;

// ---- region L_00662B13 (0x00662B13, lift 1050-1112) join
//      preds: L_0066264A, L_00662A72
//      goto exits: L_00662BF6
//      reconstructed below at the structural level.
//      @this edi fields: +0xD4 +0xD08 +0xD0C +0xD10
    (void)self->m_00D4; (void)self->m_0D08; (void)self->m_0D0C; (void)self->m_0D10;
//      calls (guest VA order):
    sub_00662D30(); // 0x00662D30
    sub_006560C0(); // 0x006560C0

    // skeleton: the guest returns EAX; the value is not reconstructed.
    return 0;
}
}
