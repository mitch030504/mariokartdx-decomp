// ---------------------------------------------------------------------------
// wide.cpp - reconstructed glue sources, group "wide" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/wide.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00870000 - wide_string_find_00870000
// symbol-map: confirmed
// Wide-string search helper built on wcsstr/lstrlenW.
// @lift 00870000
// @branches 89
// @indirect 3
uint32_t wide_string_find_00870000(uint32_t in_eax, uint32_t in_esi)
{
    uint32_t _jt;
    uint32_t esi_unk = guest_undefined();
    uint32_t r11;
    uint32_t r12;
    (void)in_esi;
    if (in_eax - 1 > 0x56) {
        _jt = gmem<uint32_t>((in_eax - 1) * 4 + 0x870370);
        if (_jt != 0x870012) {
            if (_jt == 0x87001C) goto L_0087001C;
            if (_jt == 0x870026) goto L_00870026;
            if (_jt == 0x870030) goto L_00870030;
            if (_jt == 0x87003A) goto L_0087003A;
            if (_jt == 0x870044) goto L_00870044;
            if (_jt == 0x87004E) goto L_0087004E;
            if (_jt == 0x870058) goto L_00870058;
            if (_jt == 0x870062) goto L_00870062;
            if (_jt == 0x87006C) goto L_0087006C;
            if (_jt == 0x870076) goto L_00870076;
            if (_jt == 0x870080) goto L_00870080;
            if (_jt == 0x87008A) goto L_0087008A;
            if (_jt == 0x870094) goto L_00870094;
            if (_jt == 0x87009E) goto L_0087009E;
            if (_jt == 0x8700A8) goto L_008700A8;
            if (_jt == 0x8700B2) goto L_008700B2;
            if (_jt == 0x8700BC) goto L_008700BC;
            if (_jt == 0x8700C6) goto L_008700C6;
            if (_jt == 0x8700D0) goto L_008700D0;
            if (_jt == 0x8700DA) goto L_008700DA;
            if (_jt == 0x8700E4) goto L_008700E4;
            if (_jt == 0x8700EE) goto L_008700EE;
            if (_jt == 0x8700F8) goto L_008700F8;
            if (_jt == 0x870102) goto L_00870102;
            if (_jt == 0x87010C) goto L_0087010C;
            if (_jt == 0x870116) goto L_00870116;
            if (_jt == 0x870120) goto L_00870120;
            if (_jt == 0x87012A) goto L_0087012A;
            if (_jt == 0x870134) goto L_00870134;
            if (_jt == 0x87013E) goto L_0087013E;
            if (_jt == 0x870148) goto L_00870148;
            if (_jt == 0x870152) goto L_00870152;
            if (_jt == 0x87015C) goto L_0087015C;
            if (_jt == 0x870166) goto L_00870166;
            if (_jt == 0x870170) goto L_00870170;
            if (_jt == 0x87017A) goto L_0087017A;
            if (_jt == 0x870184) goto L_00870184;
            if (_jt == 0x87018E) goto L_0087018E;
            if (_jt == 0x870198) goto L_00870198;
            if (_jt == 0x8701A2) goto L_008701A2;
            if (_jt == 0x8701AC) goto L_008701AC;
            if (_jt == 0x8701B6) goto L_008701B6;
            if (_jt == 0x8701C0) goto L_008701C0;
            if (_jt == 0x8701CA) goto L_008701CA;
            if (_jt == 0x8701D4) goto L_008701D4;
            if (_jt == 0x8701DE) goto L_008701DE;
            if (_jt == 0x8701E8) goto L_008701E8;
            if (_jt == 0x8701F2) goto L_008701F2;
            if (_jt == 0x8701FC) goto L_008701FC;
            if (_jt == 0x870206) goto L_00870206;
            if (_jt == 0x870210) goto L_00870210;
            if (_jt == 0x87021A) goto L_0087021A;
            if (_jt == 0x870224) goto L_00870224;
            if (_jt == 0x87022E) goto L_0087022E;
            if (_jt == 0x870238) goto L_00870238;
            if (_jt == 0x870242) goto L_00870242;
            if (_jt == 0x87024C) goto L_0087024C;
            if (_jt == 0x870256) goto L_00870256;
            if (_jt == 0x870260) goto L_00870260;
            if (_jt == 0x87026A) goto L_0087026A;
            if (_jt == 0x870274) goto L_00870274;
            if (_jt == 0x87027E) goto L_0087027E;
            if (_jt == 0x870288) goto L_00870288;
            if (_jt == 0x870292) goto L_00870292;
            if (_jt == 0x87029C) goto L_0087029C;
            if (_jt == 0x8702A6) goto L_008702A6;
            if (_jt == 0x8702B0) goto L_008702B0;
            if (_jt == 0x8702BA) goto L_008702BA;
            if (_jt == 0x8702C4) goto L_008702C4;
            if (_jt == 0x8702CB) goto L_008702CB;
            if (_jt == 0x8702D2) goto L_008702D2;
            if (_jt == 0x8702D9) goto L_008702D9;
            if (_jt == 0x8702E0) goto L_008702E0;
            if (_jt == 0x8702E7) goto L_008702E7;
            if (_jt == 0x8702EE) goto L_008702EE;
            if (_jt == 0x8702F5) goto L_008702F5;
            if (_jt == 0x8702FC) goto L_008702FC;
            if (_jt == 0x870303) goto L_00870303;
            if (_jt == 0x87030A) goto L_0087030A;
            if (_jt == 0x870311) goto L_00870311;
            if (_jt == 0x870318) goto L_00870318;
            if (_jt == 0x87031F) goto L_0087031F;
            if (_jt == 0x870326) goto L_00870326;
            if (_jt == 0x87032D) goto L_0087032D;
            if (_jt == 0x870334) goto L_00870334;
            if (_jt == 0x87033B) goto L_0087033B;
    return invoke(_jt);
        }
        goto L_00870347;
        L_0087001C:;
        goto L_00870347;
        L_00870026:;
        goto L_00870347;
        L_00870030:;
        goto L_00870347;
        L_0087003A:;
        goto L_00870347;
        L_00870044:;
        goto L_00870347;
        L_0087004E:;
        goto L_00870347;
        L_00870058:;
        goto L_00870347;
        L_00870062:;
        goto L_00870347;
        L_0087006C:;
        goto L_00870347;
        L_00870076:;
        goto L_00870347;
        L_00870080:;
        goto L_00870347;
        L_0087008A:;
        goto L_00870347;
        L_00870094:;
        goto L_00870347;
        L_0087009E:;
        goto L_00870347;
        L_008700A8:;
        goto L_00870347;
        L_008700B2:;
        goto L_00870347;
        L_008700BC:;
        goto L_00870347;
        L_008700C6:;
        goto L_00870347;
        L_008700D0:;
        goto L_00870347;
        L_008700DA:;
        goto L_00870347;
        L_008700E4:;
        goto L_00870347;
        L_008700EE:;
        goto L_00870347;
        L_008700F8:;
        goto L_00870347;
        L_00870102:;
        goto L_00870347;
        L_0087010C:;
        goto L_00870347;
        L_00870116:;
        goto L_00870347;
        L_00870120:;
        goto L_00870347;
        L_0087012A:;
        goto L_00870347;
        L_00870134:;
        goto L_00870347;
        L_0087013E:;
        goto L_00870347;
        L_00870148:;
        goto L_00870347;
        L_00870152:;
        goto L_00870347;
        L_0087015C:;
        goto L_00870347;
        L_00870166:;
        goto L_00870347;
        L_00870170:;
        goto L_00870347;
        L_0087017A:;
        goto L_00870347;
        L_00870184:;
        goto L_00870347;
        L_0087018E:;
        goto L_00870347;
        L_00870198:;
        goto L_00870347;
        L_008701A2:;
        goto L_00870347;
        L_008701AC:;
        goto L_00870347;
        L_008701B6:;
        goto L_00870347;
        L_008701C0:;
        goto L_00870347;
        L_008701CA:;
        goto L_00870347;
        L_008701D4:;
        goto L_00870347;
        L_008701DE:;
        goto L_00870347;
        L_008701E8:;
        goto L_00870347;
        L_008701F2:;
        goto L_00870347;
        L_008701FC:;
        goto L_00870347;
        L_00870206:;
        goto L_00870347;
        L_00870210:;
        goto L_00870347;
        L_0087021A:;
        goto L_00870347;
        L_00870224:;
        goto L_00870347;
        L_0087022E:;
        goto L_00870347;
        L_00870238:;
        goto L_00870347;
        L_00870242:;
        goto L_00870347;
        L_0087024C:;
        goto L_00870347;
        L_00870256:;
        goto L_00870347;
        L_00870260:;
        goto L_00870347;
        L_0087026A:;
        goto L_00870347;
        L_00870274:;
        goto L_00870347;
        L_0087027E:;
        goto L_00870347;
        L_00870288:;
        goto L_00870347;
        L_00870292:;
        goto L_00870347;
        L_0087029C:;
        goto L_00870347;
        L_008702A6:;
        goto L_00870347;
        L_008702B0:;
        goto L_00870347;
        L_008702BA:;
        goto L_00870347;
        L_008702C4:;
        goto L_00870347;
        L_008702CB:;
        goto L_00870347;
        L_008702D2:;
        goto L_00870347;
        L_008702D9:;
        goto L_00870347;
        L_008702E0:;
        goto L_00870347;
        L_008702E7:;
        goto L_00870347;
        L_008702EE:;
        goto L_00870347;
        L_008702F5:;
        goto L_00870347;
        L_008702FC:;
        goto L_00870347;
        L_00870303:;
        goto L_00870347;
        L_0087030A:;
        goto L_00870347;
        L_00870311:;
        goto L_00870347;
        L_00870318:;
        goto L_00870347;
        L_0087031F:;
        goto L_00870347;
        L_00870326:;
        goto L_00870347;
        L_0087032D:;
        goto L_00870347;
        L_00870334:;
        goto L_00870347;
        L_0087033B:;
    }
    r11 = wcsstr(esi_unk, 0xA13710);
    if (r11 != 0) {
        r12 = lstrlenW(0xA13710);
        return esi_unk + r12 * 2;
    }
    return esi_unk;
    L_00870347:;
}
// 0x00871DF0 - wide_string_compare_locked_00871DF0
// symbol-map: likely
// Compares wide strings case-insensitively under the media critical section.
// @lift 00871DF0
// @branches 5
// @indirect 3
uint32_t wide_string_compare_locked_00871DF0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1)
{
    uint32_t arg0 = guest_undefined();
    uint32_t r11;
    (void)in_ebx;
    (void)in_esi;
    (void)a3;
    if (a1 == 0) {
        return 0x80004003;
    }
    gmem<uint32_t>(a1) = 0;
    if (a0 != 0) {
        if (field<uint32_t>(a0, 0x4) != 5) goto L_00871E4D;
        EnterCriticalSection(arg0);
        if (field<uint32_t>(in_edi, 0x20) != 0) {
            r11 = _wcsicmp(a0 + 0x1C);
            if (r11 != 0) goto L_00871E45;
            gmem<uint32_t>(a1) = 1;
        }
        LeaveCriticalSection(arg0);
    }
    return 0;
    L_00871E45:;
    L_00871E4D:;
}
    }
}
