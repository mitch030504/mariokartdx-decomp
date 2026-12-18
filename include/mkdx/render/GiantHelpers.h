// ---------------------------------------------------------------------------
// GiantHelpers.h - out-of-group helpers called by the giant bodies of this
// slice. Each one is named by its guest address when the role is not
// established; the MAPPING keeps the address -> name link.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace xelib {

void ReportLineA(const char *module, int line, u32 value); // 0x008386E0
void BuildStringRaw(); // 0x00404BA0
void clDrawKiteObj_ctor(); // 0x0068A6C0
void clDrawObj_ctor(); // 0x0068C940
void clDrawCarObj_ctor(); // 0x00676C50
void ConstructCarItem(); // 0x00676940

void sub_00410120();  // 00410120
void sub_00410140();  // 00410140
void sub_00410280();  // 00410280
void sub_00412FA0();  // 00412FA0
void sub_004188E0();  // 004188E0
void sub_0047BCE0();  // 0047BCE0
void sub_005E3EB0();  // 005E3EB0
void sub_00606A80();  // 00606A80
void sub_00674B30();  // 00674B30
void sub_00677690();  // 00677690
void sub_00678BD0();  // 00678BD0
void sub_00679700();  // 00679700
void sub_00679910();  // 00679910
void sub_0067A270();  // 0067A270
void sub_0067AA10();  // 0067AA10
void sub_0067AF90();  // 0067AF90
void sub_0067B020();  // 0067B020
void sub_0067C4A0();  // 0067C4A0
s32 sub_0067DF40(s32 selected);  // 0067DF40
void sub_0067FB10();  // 0067FB10
void sub_00680250();  // 00680250
void sub_006807C0();  // 006807C0
void sub_00681250();  // 00681250
void sub_00681D10();  // 00681D10
void sub_00682420();  // 00682420
void sub_00682A10();  // 00682A10
void sub_00682C50();  // 00682C50
void sub_006856A0();  // 006856A0
void sub_006867C0();  // 006867C0
void sub_00688B30();  // 00688B30
void sub_00689B70();  // 00689B70
void sub_0068A4F0();  // 0068A4F0
void sub_0068B0D0();  // 0068B0D0
void sub_0068CE10();  // 0068CE10
void sub_0068D2A0();  // 0068D2A0
void sub_0068D510();  // 0068D510
void sub_0068D860();  // 0068D860
void sub_007180D0();  // 007180D0
void sub_0071D700();  // 0071D700
void sub_00727100();  // 00727100
void sub_00728740();  // 00728740
void sub_007CE8F0();  // 007CE8F0
void sub_00806010();  // 00806010
void sub_00837340();  // 00837340
void sub_00837920();  // 00837920
void sub_00837A60();  // 00837A60
void sub_00837BC0();  // 00837BC0
void sub_00837CA0();  // 00837CA0
void sub_008380C0();  // 008380C0
void sub_00838240();  // 00838240
void sub_00838840();  // 00838840
void sub_00847AC0();  // 00847AC0
void sub_00849D50();  // 00849D50
void sub_00859FC0();  // 00859FC0
void sub_0085A360();  // 0085A360
void sub_008745D0();  // 008745D0
void sub_008C6920();  // 008C6920
void sub_008F1A20();  // 008F1A20
void sub_008F1BFA();  // 008F1BFA
void sub_008F1C00();  // 008F1C00

} // namespace xelib
