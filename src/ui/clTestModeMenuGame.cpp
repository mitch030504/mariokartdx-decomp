// ---------------------------------------------------------------------------
// clTestModeMenuGame.cpp - reconstructed runtime sources, group "clTestModeMenuGame" (6 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTestModeMenuGame.h"
namespace mkdx {
    namespace ui {
// 0x00814E40 - clTestModeMenuGame__dtor_delete_00A0FE0C
// @lift 00814E40
// @this ecx
// @branches 0
// @indirect 0
// @calls 00807100, 00807290
uint32_t clTestModeMenuGame__dtor_delete_00A0FE0C(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _p;
    uint32_t t17;
    sub_00807100(field<uint32_t>(self, 0x4), field<uint32_t>(self, 0x4), in_edi, in_esi);
    _p = 0x4EC4EC4F * field<uint32_t>(g_00EC29C0, 0x4);
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x4) = (int32_t)(((int32_t)(_p >> 0x20) >> 3 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 3) - (((int32_t)(_p >> 0x20) >> 3 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 3) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1;
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x8) = 2;
    sub_00807290(0x55);
    field<uint32_t>(self, 0x10) = 5;
    field<uint32_t>(self, 0x20) = 0;
    field<uint32_t>(self, 0x24) = 0;
    field<uint32_t>(self, 0x28) = 0;
    field<uint32_t>(self, 0x2c) = 0;
    field<uint32_t>(self, 0x30) = 0;
    field<uint32_t>(self, 0x34) = 0;
    field<uint32_t>(self, 0x38) = 0;
    field<uint32_t>(self, 0x3c) = 0;
    field<uint32_t>(self, 0x40) = 0;
    field<uint32_t>(self, 0x44) = 0;
    field<uint32_t>(self, 0x48) = 0;
    field<uint32_t>(self, 0x4c) = 0;
    field<uint32_t>(self, 0x54) = 2;
    field<uint32_t>(self, 0x58) = 2;
    field<uint32_t>(self, 0x5c) = 2;
    field<uint32_t>(self, 0x60) = 2;
    field<uint32_t>(self, 0x50) = 4;
    field<uint32_t>(self, 0x64) = 1;
    t17 = field<uint32_t>(g_00EC2A08, 0x190);
    field<uint32_t>(self, 0x38) = g_00A7AF18;
    field<uint32_t>(self, 0x14) = g_00A7AF18;
    field<uint32_t>(self, 0x3c) = field<uint8_t>(field<uint32_t>(t17, 0x34), 0x19);
    field<uint32_t>(self, 0x40) = field<uint8_t>(field<uint32_t>(t17, 0x34), 0x1a);
    field<uint32_t>(self, 0x44) = field<uint8_t>(field<uint32_t>(t17, 0x34), 0x1b);
    field<uint32_t>(self, 0x48) = field<uint8_t>(field<uint32_t>(t17, 0x34), 0x1c);
    field<uint8_t>(self, 0x18) = 0;
    field<uint32_t>(self, 0x1c) = 0;
    field<uint32_t>(self, 0x74) = 0;
    field<uint32_t>(self, 0x78) = 0;
    return 0;
}
// 0x00814F20 - clTestModeMenuGame__vslot2_00A0FE0C
// @lift 00814F20
// @this ecx
// @branches 141
// @indirect 0
// @calls 00808340, 004B9240, 00849910, 00808940, 00718630, 004B9110, 00421770, 004B91C0, 008499E0, 00806BD0, 00817520, 008C68A1
uint32_t clTestModeMenuGame__vslot2_00A0FE0C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_unk = guest_undefined();
    uint32_t t1293;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t fpu_sw = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t t1299;
    uint32_t t1300;
    uint32_t t1302;
    uint32_t t1305;
    uint32_t t1307;
    uint32_t esp_after_call367 = guest_undefined();
    uint32_t esp_after_call368 = guest_undefined();
    uint32_t t1311;
    uint32_t t1312;
    uint32_t t1313;
    uint32_t t1314;
    uint32_t t1315;
    uint32_t esp_after_call369 = guest_undefined();
    uint32_t t1318;
    uint32_t t1319;
    uint32_t esp_after_call370 = guest_undefined();
    uint32_t t1322;
    uint32_t t1323;
    uint32_t t1324;
    uint32_t t1325;
    uint32_t ecx_unk = guest_undefined();
    uint32_t t1327;
    uint32_t t1272 = guest_undefined();
    uint32_t t1330;
    uint32_t t1273 = guest_undefined();
    uint32_t phi1;
    uint32_t _ct;
    uint32_t r1334;
    uint32_t esi_unk = guest_undefined();
    uint32_t esp_after_call376 = guest_undefined();
    uint32_t esp_after_call377 = guest_undefined();
    uint32_t t1338;
    uint32_t t1340;
    uint32_t t1341;
    uint32_t esp_after_call378 = guest_undefined();
    uint32_t r1344;
    uint32_t esp_after_call381 = guest_undefined();
    uint32_t r1346;
    uint32_t t1348;
    uint32_t esp_after_call385 = guest_undefined();
    uint32_t esp_after_call387 = guest_undefined();
    uint32_t esp_after_call388 = guest_undefined();
    uint32_t esp_after_call389 = guest_undefined();
    uint32_t esp_after_call390 = guest_undefined();
    uint32_t esp_after_call391 = guest_undefined();
    uint32_t esp_after_call392 = guest_undefined();
    uint32_t _n;
    uint32_t _d;
    uint32_t t1361;
    uint32_t esp_after_call394 = guest_undefined();
    uint32_t t1365;
    uint32_t t1366;
    uint32_t t1367;
    uint32_t t1368;
    uint32_t esp_after_call396 = guest_undefined();
    uint32_t t1372;
    uint32_t t1373;
    uint32_t t1374;
    uint32_t t1378;
    uint32_t t1380;
    uint32_t t1381;
    uint32_t t1385;
    uint32_t __pf__ = guest_undefined();
    uint32_t esp_after_call399 = guest_undefined();
    uint32_t esp_after_call400 = guest_undefined();
    uint32_t t1389;
    uint32_t esp_after_call401 = guest_undefined();
    uint32_t _p;
    uint32_t esp_after_call402 = guest_undefined();
    uint32_t t1395;
    uint32_t t1396;
    uint32_t t1397;
    uint32_t esp_after_call403 = guest_undefined();
    uint32_t esp_after_call404 = guest_undefined();
    uint32_t t1401;
    uint32_t t1402;
    uint32_t t1403;
    uint32_t t1405;
    uint32_t esp_after_call407 = guest_undefined();
    uint32_t t1409;
    uint32_t t1411;
    uint32_t t1412;
    uint32_t esp_after_call409 = guest_undefined();
    uint32_t esp_after_call410 = guest_undefined();
    uint32_t t1416;
    uint32_t t1418;
    uint32_t t1419;
    uint32_t t1420;
    uint32_t t1422;
    uint32_t esp_after_call413 = guest_undefined();
    uint32_t t1426;
    uint32_t t1428;
    uint32_t t1429;
    uint32_t esp_after_call415 = guest_undefined();
    uint32_t esp_after_call416 = guest_undefined();
    uint32_t t1433;
    uint32_t t1435;
    uint32_t t1436;
    uint32_t t1437;
    uint32_t t1439;
    uint32_t esp_after_call419 = guest_undefined();
    uint32_t t1443;
    uint32_t t1445;
    uint32_t t1446;
    uint32_t esp_after_call421 = guest_undefined();
    uint32_t esp_after_call422 = guest_undefined();
    uint32_t t1450;
    uint32_t t1452;
    uint32_t t1453;
    uint32_t t1454;
    uint32_t t1457;
    uint32_t t1456;
    uint32_t t1458;
    uint32_t t1460;
    uint32_t t1463;
    uint32_t t1462;
    uint32_t t1464;
    uint32_t t1466;
    uint32_t t1470;
    uint32_t esp_after_call427 = guest_undefined();
    uint32_t t1472;
    uint32_t t1475;
    uint32_t t1476;
    uint32_t t1478;
    uint32_t t1481;
    uint32_t t1480;
    uint32_t t1482;
    uint32_t t1484;
    uint32_t t1487;
    uint32_t t1486;
    uint32_t t1488;
    uint32_t t1491;
    uint32_t t1490;
    uint32_t t1492;
    uint32_t t1494;
    uint32_t t1498;
    uint32_t esp_after_call434 = guest_undefined();
    uint32_t t1500;
    uint32_t t1503;
    uint32_t t1504;
    uint32_t t1506;
    uint32_t esp_after_call437 = guest_undefined();
    uint32_t t1510;
    uint32_t t1511;
    uint32_t t1512;
    uint32_t t1515;
    uint32_t t1514;
    uint32_t t1516;
    uint32_t t1518;
    uint32_t t1521;
    uint32_t t1522;
    uint32_t t1524;
    uint32_t t1527;
    uint32_t esp_after_call442 = guest_undefined();
    uint32_t t1531;
    uint32_t t1533;
    uint32_t t1534;
    uint32_t esp_after_call444 = guest_undefined();
    uint32_t esp_after_call445 = guest_undefined();
    uint32_t t1538;
    uint32_t t1540;
    uint32_t t1541;
    uint32_t t1542;
    uint32_t t1544;
    uint32_t esp_after_call448 = guest_undefined();
    uint32_t t1548;
    uint32_t t1550;
    uint32_t t1551;
    uint32_t esp_after_call450 = guest_undefined();
    uint32_t esp_after_call451 = guest_undefined();
    uint32_t t1555;
    uint32_t t1557;
    uint32_t t1558;
    uint32_t t1559;
    uint32_t t1562;
    uint32_t t1561;
    uint32_t t1563;
    uint32_t t1565;
    uint32_t t1569;
    uint32_t esp_after_call454 = guest_undefined();
    uint32_t t1571;
    uint32_t t1574;
    uint32_t t1575;
    uint32_t t1577;
    uint32_t esp_after_call457 = guest_undefined();
    uint32_t t1581;
    uint32_t t1582;
    uint32_t t1583;
    uint32_t t1586;
    uint32_t t1585;
    uint32_t t1587;
    uint32_t t1589;
    uint32_t t1593;
    uint32_t esp_after_call460 = guest_undefined();
    uint32_t t1595;
    uint32_t t1598;
    uint32_t t1599;
    uint32_t t1601;
    uint32_t esp_after_call463 = guest_undefined();
    uint32_t t1605;
    uint32_t t1606;
    uint32_t t1607;
    uint32_t t1610;
    uint32_t t1609;
    uint32_t t1611;
    uint32_t t1613;
    uint32_t t1617;
    uint32_t esp_after_call466 = guest_undefined();
    uint32_t t1619;
    uint32_t t1622;
    uint32_t t1623;
    uint32_t t1625;
    uint32_t esp_after_call469 = guest_undefined();
    uint32_t t1629;
    uint32_t t1630;
    uint32_t t1631;
    uint32_t t1634;
    uint32_t t1633;
    uint32_t t1635;
    uint32_t t1637;
    uint32_t t1641;
    uint32_t esp_after_call472 = guest_undefined();
    uint32_t t1643;
    uint32_t t1646;
    uint32_t t1647;
    uint32_t t1649;
    uint32_t t1652;
    uint32_t t1655;
    uint32_t t1661;
    uint32_t t1662;
    uint32_t t1670;
    uint32_t t1676;
    uint32_t esp_after_call480 = guest_undefined();
    uint32_t t1683;
    uint32_t t1685;
    uint32_t t1686;
    uint32_t esp_after_call482 = guest_undefined();
    uint32_t t1690;
    uint32_t t1692;
    uint32_t t1693;
    double _fp0;
    double _fp2;
    double _fp3;
    double _fp1;
    double _fp4;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x354 + 0x350) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x354;
    if (g_00EAD0C8 == 0) goto L_008174F8;
    if (field<uint32_t>(g_00EAD0C8, 0x70) == 0) goto L_008174F8;
    if (field<uint8_t>(field<uint32_t>(field<uint32_t>(g_00EAD0C8, 0x70), 0xa0), 0x40) == 0) goto L_008174F8;
    if (field<uint32_t>(field<uint32_t>(g_00EAD0C8, 0x70), 0x94) == 0) goto L_008174F8;
    field<uint32_t>(esp_unk, 0x4c) = 0x1A;
    if (g_00EAEC58 != 0) {
        field<uint32_t>(esp_unk, 0x4c) = 15;
    }
    field<uint32_t>(esp_unk, 0x28) = g_00EAF4A4;
    field<uint32_t>(esp_unk, 0xd0) = 0xD0;
    field<uint32_t>(esp_unk, 0xdc) = 0x11E;
    field<uint32_t>(esp_unk, 0x118) = 0xD0;
    field<uint32_t>(esp_unk, 0x124) = 0x11E;
    t1293 = field<uint32_t>(self, 0x10);
    field<uint32_t>(esp_unk, 0xb0) = 0xFFFFFFFF;
    field<uint32_t>(esp_unk, 0xb4) = 0xFFFFFFFF;
    field<uint32_t>(esp_unk, 0xb8) = 0xFFFFFFFF;
    field<uint32_t>(esp_unk, 0xbc) = 0xFFFFFFFF;
    field<uint32_t>(esp_unk, 0xc0) = 0xFFFFFFFF;
    field<uint32_t>(esp_unk, 0xc4) = 0xFFFFFFFF;
    gmem<uint32_t>(esp_unk + t1293 * 4 + 0xB0) = 0xFFFF0000;
    field<uint32_t>(esp_unk, 0xcc) = 0xE8;
    field<uint32_t>(esp_unk, 0xd8) = 0xE8;
    field<uint32_t>(esp_unk, 0xe4) = 0xE8;
    field<uint32_t>(esp_unk, 0xf0) = 0xE8;
    field<uint32_t>(esp_unk, 0xfc) = 0xE8;
    field<uint32_t>(esp_unk, 0x108) = 0xE8;
    field<uint32_t>(esp_unk, 0x114) = 0xE8;
    field<uint32_t>(esp_unk, 0x120) = 0xE8;
    field<uint32_t>(esp_unk, 0x12c) = 0xE8;
    field<uint32_t>(esp_unk, 0x138) = 0xE8;
    field<uint32_t>(esp_unk, 0x144) = 0xE8;
    field<uint32_t>(esp_unk, 0x150) = 0xE8;
    gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
    gmem<uint32_t>(esp_after_call0 + -4 + 0xCC) = 0xA0EBC0;
    gmem<uint32_t>(esp_after_call0 + -4 + 0xD8) = 0xA0EBCC;
    gmem<uint32_t>(esp_after_call0 + -4 + 0xE4) = 0xA0EBE4;
    gmem<uint32_t>(esp_after_call0 + -4 + 0xEC) = 0x138;
    gmem<uint32_t>(esp_after_call0 + -4 + 0xF0) = 0xA0EC00;
    gmem<uint32_t>(esp_after_call0 + -4 + 0xF8) = 0x152;
    gmem<uint32_t>(esp_after_call0 + -4 + 0xFC) = 0xA0EC14;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x104) = 0x16C;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x108) = 0xA0EC30;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x110) = 0x2A4;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x114) = 0x59;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x120) = 0x5B;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x12C) = 0x5C;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x134) = 0x138;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x138) = 0x5D;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x140) = 0x152;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x144) = 0x5E;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x14C) = 0x16C;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x150) = 0x5F;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x158) = 0x256;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x30) = g_00EC2A08;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x64) = 0xFF00FF00;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x68) = 0xFFFFFF00;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x48) = 0xA0EA10;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x4C) = 0xA0EC38;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x40) = 0x1F7;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x44) = 0x1F6;
    sub_00808340(self + 0x68, self + 0x68);
    if (gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x20) == 0) {
        if (parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) goto L_0081518E;
        L_0081518E:;
        gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x10) * 4 + 0xB0) = edx_unk;
    }
    field<uint32_t>(esp_unk, 0x38) = esp_unk + 0xB0;
    field<uint32_t>(esp_unk, 0x30) = 0;
    goto L_008151B0;
    L_008151B0:;
    field<uint32_t>(esp_unk, 0x10) = esp_unk + field<uint32_t>(esp_unk, 0x30) * 1 + 0x118;
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_00815235;
    if ((int32_t)eax_unk >= 0) {
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        t1299 = field<uint32_t>(edi_unk, 0x94);
        t1300 = field<uint32_t>(esp_unk, 0x38);
        field<uint32_t>(edi_unk, 0x4) = eax_unk;
        sub_004B9240(gmem<uint32_t>(t1299), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1299) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)))) * 1 + 0x30) + (gmem<uint32_t>(gmem<uint32_t>(t1299) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1299) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1299) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1299), gmem<uint32_t>(gmem<uint32_t>(esp_after_call0 + -20 + 0x24) + 0xFFFFFFFC), gmem<uint32_t>(gmem<uint32_t>(esp_after_call0 + -20 + 0x24)), gmem<uint32_t>(gmem<uint32_t>(t1299) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)))) * 1 + 0x18), gmem<uint32_t>(gmem<uint32_t>(t1299) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)))) * 1 + 0x10), t1300, 0, 0);
    }
    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    t1302 = field<uint32_t>(esp_unk, 0x38);
    field<uint32_t>(esp_unk, 0x10) = (uint8_t)(field<uint32_t>(esp_unk, 0x38) >> 0x10);
    _fp0 = field<uint32_t>(esp_unk, 0x10);
    field<uint32_t>(esp_unk, 0x10) = (uint8_t)(t1302 >> 8);
    field<uint32_t>(esp_unk, 0x18) = _fp0;
    _fp2 = field<uint32_t>(esp_unk, 0x10);
    t1305 = field<uint32_t>(esp_unk, 0x18);
    field<uint32_t>(esp_unk, 0x10) = (uint8_t)t1302;
    gmem<uint32_t>(esp_unk - 0x10 + 0x2C) = _fp2;
    _fp3 = gmem<uint32_t>(esp_unk - 0x10 + 0x20);
    t1307 = gmem<uint32_t>(esp_unk - 0x10 + 0x2C);
    gmem<uint32_t>(esp_unk - 0x10 + 0x20) = t1302 >> 0x18;
    gmem<uint32_t>(esp_unk - 0xFFFFFFF0) = t1305;
    gmem<uint32_t>(esp_unk - 0x10 + 0x4) = t1307;
    gmem<uint32_t>(esp_after_call367 + -4 + 0x34) = _fp3;
    _fp4 = gmem<uint32_t>(esp_after_call367 + -4 + 0x24);
    gmem<uint32_t>(esp_unk - 0x10 + 0x8) = gmem<uint32_t>(esp_after_call367 + -4 + 0x34);
    gmem<uint32_t>(esp_after_call367 + -4 + 0x38) = _fp1;
    gmem<uint32_t>(esp_unk - 0x10 + 0xC) = gmem<uint32_t>(esp_after_call367 + -4 + 0x38);
    sub_00849910(gmem<uint32_t>(esp_after_call367 + -4 + gmem<uint32_t>(esp_after_call367 + -4 + 0x44) * 1 + 0xE4), gmem<uint32_t>(esp_after_call367 + -4 + gmem<uint32_t>(esp_after_call367 + -4 + 0x44) * 1 + 0xDC), 0);
    t1311 = gmem<uint32_t>(esp_after_call368 + 0x30);
    gmem<uint32_t>(esp_after_call368 + 0x38) += 4;
    gmem<uint32_t>(esp_after_call368 + 0x30) = t1311 + 12;
    if (t1311 + 12 < 0x48) goto L_008151B0;
    gmem<uint32_t>(esp_unk - 0x10 + 0x28) = _fp0;
    t1312 = gmem<uint32_t>(esp_unk - 0x10 + 0x28);
    gmem<uint32_t>(esp_unk - 0x10 + 0x2C) = _fp0;
    t1313 = gmem<uint32_t>(esp_unk - 0x10 + 0x2C);
    gmem<uint32_t>(esp_unk - 0x10 + 0x30) = _fp0;
    gmem<uint32_t>(esp_unk - 0xFFFFFFF0) = t1312;
    gmem<uint32_t>(esp_unk - 0x10 + 0x34) = _fp0;
    t1314 = gmem<uint32_t>(esp_unk - 0x10 + 0x30);
    gmem<uint32_t>(esp_unk - 0x10 + 0x4) = t1313;
    t1315 = gmem<uint32_t>(esp_unk - 0x10 + 0x34);
    gmem<uint32_t>(esp_unk - 0x10 + 0x8) = t1314;
    gmem<uint32_t>(esp_unk - 0x10 + 0xC) = t1315;
    sub_00849910(0x82, 0xA0EC40, 0);
    gmem<uint32_t>(esp_after_call369 + -4 + 0x24) = _fp0;
    _fp1 = gmem<uint32_t>(esp_after_call369 + -8 + 0x28);
    gmem<uint32_t>(esp_after_call369 + -8 + 0x30) = _fp1;
    gmem<uint32_t>(esp_after_call369 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call369 + -8 + 0x30);
    gmem<uint32_t>(esp_after_call369 + -8 + 0x34) = _fp2;
    t1318 = gmem<uint32_t>(esp_after_call369 + -8 + 0x34);
    gmem<uint32_t>(esp_after_call369 + -8 + 0x3C) = _fp2;
    gmem<uint32_t>(esp_after_call369 - 0x10 + 0x4) = t1318;
    t1319 = gmem<uint32_t>(esp_after_call369 + -8 + 0x3C);
    gmem<uint32_t>(esp_after_call369 + -8 + 0x38) = _fp1;
    gmem<uint32_t>(esp_after_call369 - 0x10 + 0x8) = gmem<uint32_t>(esp_after_call369 + -8 + 0x38);
    gmem<uint32_t>(esp_after_call369 - 0x10 + 0xC) = t1319;
    sub_00849910(0x82, 0xA0E980, 0);
    gmem<uint32_t>(esp_after_call370 - 0x10 + 0x28) = _fp0;
    t1322 = gmem<uint32_t>(esp_after_call370 - 0x10 + 0x28);
    gmem<uint32_t>(esp_after_call370 - 0x10 + 0x2C) = _fp0;
    t1323 = gmem<uint32_t>(esp_after_call370 - 0x10 + 0x2C);
    gmem<uint32_t>(esp_after_call370 - 0x10 + 0x30) = _fp0;
    gmem<uint32_t>(esp_after_call370 - 0x10 + 0x34) = _fp0;
    gmem<uint32_t>(esp_after_call370 - 0xFFFFFFF0) = t1322;
    t1324 = gmem<uint32_t>(esp_after_call370 - 0x10 + 0x30);
    gmem<uint32_t>(esp_after_call370 - 0x10 + 0x4) = t1323;
    t1325 = gmem<uint32_t>(esp_after_call370 - 0x10 + 0x34);
    gmem<uint32_t>(esp_after_call370 - 0x10 + 0x8) = t1324;
    gmem<uint32_t>(esp_after_call370 - 0x10 + 0xC) = t1325;
    sub_00849910(0x82, 0xA0EC4C, 0);
    if (g_00EAEC58 == 0) {
        if (field<uint8_t>(ecx_unk, 0x40) != 0) {
            t1327 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x56;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t1327) + 0xDA0), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1327) + 0xDA0) + (gmem<uint32_t>(gmem<uint32_t>(t1327) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1327) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1327) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1327), 0x1FE, 0x60, gmem<uint32_t>(gmem<uint32_t>(t1327) + 0xD88), gmem<uint32_t>(gmem<uint32_t>(t1327) + 0xD80), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0081552C;
        field<uint32_t>(edi_unk, 0x4) = 0x57;
        phi1 = gmem<uint32_t>(t1272);
    } else {
        if (field<uint8_t>(ecx_unk, 0x40) != 0) {
            t1330 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x56;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t1330) + 0xDA0), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1330) + 0xDA0) + (gmem<uint32_t>(gmem<uint32_t>(t1330) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1330) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1330) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1330), 0x230, 0x60, gmem<uint32_t>(gmem<uint32_t>(t1330) + 0xD88), gmem<uint32_t>(gmem<uint32_t>(t1330) + 0xD80), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0081552C;
        field<uint32_t>(edi_unk, 0x4) = 0x57;
        phi1 = gmem<uint32_t>(t1273);
    }
    sub_004B9240(field<uint32_t>(phi1, 0xdc8), edi_unk, field<uint32_t>(phi1, 0xdc8) + (field<uint32_t>(phi1, 0x8) + (field<uint32_t>(phi1, 0x4) + field<uint32_t>(phi1, 0x4) * 4) * 2) * 4 + 12 + phi1);
    L_0081552C:;
    if (g_00EC373C == 0) goto L_00815971;
    field<uint32_t>(esp_unk, 0x38) = g_00EC373C;
    field<uint32_t>(esp_unk, 0x30) = g_00EC373C + 0x12174;
    field<uint32_t>(esp_unk, 0x10) = 4;
    do {
        _ct = field<uint32_t>(field<uint32_t>(esp_unk, 0x30), 0x4);
        r1334 = invoke(_ct);
        if ((uint8_t)r1334 == 0) goto L_00815562;
        L_00815562:;
        field<uint32_t>(esp_unk, 0x30) += 4;
        --field<uint32_t>(esp_unk, 0x10);
    } while (field<uint32_t>(esp_unk, 0x10) - 1 != 0);
    swprintf_s(esp_after_call0 + -8 + 0x260, esp_after_call0 + -8 + 0x260, 0x80, 0xA0EC50, esi_unk);
    gmem<uint32_t>(esp_after_call376 + 0x10 + 0x18) = _fp0;
    gmem<uint32_t>(esp_after_call376 + -4 + 0x20) = _fp0;
    gmem<uint32_t>(esp_after_call376 + -8 + 0x28) = _fp0;
    gmem<uint32_t>(esp_after_call376 + -12 + 0x30) = _fp0;
    WideCharToMultiByte(0, 0, esp_after_call376 + -20 + 0x26C, 0xFFFFFFFF, esp_after_call376 + -12 + 0x164, 0x100, 0, 0);
    t1338 = gmem<uint32_t>(esp_after_call377 + 0x1C);
    gmem<uint32_t>(esp_after_call377 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call377 + 0x18);
    t1340 = gmem<uint32_t>(esp_after_call377 - 0x10 + 0x30);
    gmem<uint32_t>(esp_after_call377 - 0x10 + 0x4) = t1338;
    t1341 = gmem<uint32_t>(esp_after_call377 - 0x10 + 0x34);
    gmem<uint32_t>(esp_after_call377 - 0x10 + 0x8) = t1340;
    gmem<uint32_t>(esp_after_call377 - 0x10 + 0xC) = t1341;
    sub_00849910(0x9C, esp_after_call377 + -4 + 0x16C, 0);
    gmem<uint32_t>(esp_after_call378 + 0x30) = 0;
    gmem<uint32_t>(esp_after_call378 + 0x10) = 4;
    do {
        _ct = gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(esi_unk)) + 0x4);
        r1344 = invoke(_ct);
        if ((uint8_t)r1344 != 0) {
            ++field<uint32_t>(esp_unk, 0x30);
        }
        --field<uint32_t>(esp_unk, 0x10);
    } while (field<uint32_t>(esp_unk, 0x10) - 1 != 0);
    sub_00808940(gmem<uint32_t>(esp_after_call0 + -12 + 0x3C), esp_after_call0 + -4 + 0x25C, 1, 1);
    if (g_00EAEC58 == 0) {
        r1346 = sub_00718630();
        swprintf_s(esp_after_call381 + -8 + 0x160, 0x80, 0xA0EC74, r1346);
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t1348 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x58;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t1348) + 0xDF0), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1348) + 0xDF0) + (gmem<uint32_t>(gmem<uint32_t>(t1348) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1348) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1348) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1348), 0x1B0, 0x9C, gmem<uint32_t>(gmem<uint32_t>(t1348) + 0xDD8), gmem<uint32_t>(gmem<uint32_t>(t1348) + 0xDD0), 0xFFFFFFFF, 0, 0);
        }
        sub_004B9240(esp_after_call0 + -28 + 0x174, edi_unk, esp_after_call0 + -28 + 0x174, 0x391, 0x9C, 0, 0, 0xFFFFFFFF, field<uint32_t>(esp_unk, 0x4c), 0);
    } else {
        sub_004B9110(0x58, 0x228, 0x9C);
        sub_004B9240(edi_unk, esp_after_call385 + -28 + 0x274, 0x38C, 0x9C, 0, 0, 0xFFFFFFFF, gmem<uint32_t>(esp_after_call385 + 0x4C), 0);
    }
    WaitForSingleObject(field<uint32_t>(esi_unk, 0x34), field<uint32_t>(esi_unk, 0x34), 0xFFFFFFFF);
    gmem<uint8_t>(esp_after_call387 + 0x17) = 1;
    if (field<uint32_t>(esi_unk, 0x3c) == 0) {
        field<uint8_t>(esp_unk, 0x17) = 0;
    }
    ReleaseMutex(field<uint32_t>(esi_unk, 0x34));
    if (gmem<uint8_t>(esp_after_call388 + 0x17) != 0) goto L_0081577F;
    if (field<uint32_t>(self, 0x74) > 0) goto L_0081577F;
    if ((int32_t)field<uint32_t>(self, 0x78) <= 0) {
        field<uint32_t>(self, 0x74) = 0;
        goto L_008157C2;
    }
    --field<uint32_t>(self, 0x74);
    if ((int32_t)field<uint32_t>(self, 0x74) > 0) goto L_008157C2;
    WaitForSingleObject(field<uint32_t>(esi_unk, 0x34), 0xFFFFFFFF);
    gmem<uint8_t>(esp_after_call389 + 0x17) = 1;
    if (field<uint32_t>(esi_unk, 0x3c) == 0) {
        field<uint8_t>(esp_unk, 0x17) = 0;
    }
    ReleaseMutex(field<uint32_t>(esi_unk, 0x34), field<uint32_t>(esi_unk, 0x34));
    if (gmem<uint8_t>(esp_after_call390 + 0x17) == 0) {
        if ((int32_t)field<uint32_t>(self, 0x78) <= 0) goto L_008157C2;
    }
    field<uint32_t>(self, 0x74) = 0xB4;
    L_008157C2:;
    WaitForSingleObject(field<uint32_t>(esi_unk, 0x34), 0xFFFFFFFF);
    gmem<uint8_t>(esp_after_call391 + 0x17) = 1;
    if (field<uint32_t>(esi_unk, 0x3c) == 0) {
        field<uint8_t>(esp_unk, 0x17) = 0;
    }
    ReleaseMutex(field<uint32_t>(esi_unk, 0x34));
    if (gmem<uint8_t>(esp_after_call392 + 0x17) == 0) {
        if ((int32_t)field<uint32_t>(self, 0x78) > 0) {
            --field<uint32_t>(self, 0x78);
            goto L_0081580C;
        }
        field<uint32_t>(self, 0x78) = 0;
        goto L_0081580C;
    }
    field<uint32_t>(self, 0x78) = 0xB4;
    L_0081580C:;
    _n = (field<uint32_t>(self, 0x74) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(self, 0x74);
    if (_n % _d >= 0x36) {
        if (g_00EAEC58 == 0) {
            if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
                t1361 = field<uint32_t>(edi_unk, 0x94);
                field<uint32_t>(edi_unk, 0x4) = 0x5A;
                sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t1361) + 0xE40), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1361) + 0xE40) + (gmem<uint32_t>(gmem<uint32_t>(t1361) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1361) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1361) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1361), 0x200, 0xD0, gmem<uint32_t>(gmem<uint32_t>(t1361) + 0xE28), gmem<uint32_t>(gmem<uint32_t>(t1361) + 0xE20), 0xFFFF0000, 0, 0);
            }
            sub_00421770(0xFFFF0000);
            t1365 = gmem<uint32_t>(esp_after_call394 + 0x1C);
            gmem<uint32_t>(esp_after_call394 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call394 + 0x18);
            t1366 = gmem<uint32_t>(esp_after_call394 - 0x10 + 0x30);
            gmem<uint32_t>(esp_after_call394 - 0x10 + 0x4) = t1365;
            t1367 = gmem<uint32_t>(esp_after_call394 - 0x10 + 0x34);
            gmem<uint32_t>(esp_after_call394 - 0x10 + 0x8) = t1366;
            gmem<uint32_t>(esp_after_call394 - 0x10 + 0xC) = t1367;
        } else {
            if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
                t1368 = field<uint32_t>(edi_unk, 0x94);
                field<uint32_t>(edi_unk, 0x4) = 0x5A;
                sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t1368) + 0xE40), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1368) + 0xE40) + (gmem<uint32_t>(gmem<uint32_t>(t1368) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1368) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1368) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1368), 0x1A6, 0xD0, gmem<uint32_t>(gmem<uint32_t>(t1368) + 0xE28), gmem<uint32_t>(gmem<uint32_t>(t1368) + 0xE20), 0xFFFF0000, 0, 0);
            }
            sub_00421770(0xFFFF0000);
            t1372 = gmem<uint32_t>(esp_after_call396 + 0x74);
            gmem<uint32_t>(esp_after_call396 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call396 + 0x70);
            t1373 = gmem<uint32_t>(esp_after_call396 - 0x10 + 0x88);
            gmem<uint32_t>(esp_after_call396 - 0x10 + 0x4) = t1372;
            t1374 = gmem<uint32_t>(esp_after_call396 - 0x10 + 0x8C);
            gmem<uint32_t>(esp_after_call396 - 0x10 + 0x8) = t1373;
            gmem<uint32_t>(esp_after_call396 - 0x10 + 0xC) = t1374;
        }
        sub_00849910(0x80, 0xA0EC80, 0);
    }
    t1378 = field<uint32_t>(self, 0x40) != 1 & 0xFF;
    field<uint32_t>(esp_unk, 0xb4) = gmem<uint32_t>(esp_unk + (field<uint32_t>(self, 0x3c) != 1 & 0xFF) * 4 + 0x60);
    t1380 = field<uint32_t>(self, 0x44) != 1 & 0xFF;
    field<uint32_t>(esp_unk, 0xb8) = gmem<uint32_t>(esp_unk + t1378 * 4 + 0x60);
    t1381 = field<uint32_t>(self, 0x48) != 1 & 0xFF;
    field<uint32_t>(esp_unk, 0xbc) = gmem<uint32_t>(esp_unk + t1380 * 4 + 0x60);
    field<uint32_t>(esp_unk, 0xc0) = gmem<uint32_t>(esp_unk + t1381 * 4 + 0x60);
    t1385 = field<uint32_t>(self, 0x10);
    field<uint32_t>(esp_unk, 0xb0) = 0xFF00FF00;
    if (gmem<uint32_t>(self + t1385 * 4 + 0x20) == 1) {
        if (!__pf__) {
        }
        gmem<uint32_t>(esp_unk + ecx_unk * 4 + 0xB0) = eax_unk;
    }
    sub_00808940(edx_unk + 1, esp_after_call0 + -4 + 0x14, 1, 1);
    if (g_00EAEC58 != 0) {
    }
    sub_004B9240(edi_unk);
    swprintf_s(esp_after_call399 + -8 + 0x260, esp_after_call399 + -8 + 0x260, 0x80, 0x9B5AD0, esi_unk);
    t1389 = gmem<uint32_t>(esp_after_call400 + 0xC0);
    gmem<uint32_t>(esp_after_call400 + 0x20) = (uint8_t)(gmem<uint32_t>(esp_after_call400 + 0xC0) >> 0x10);
    _fp0 = gmem<uint32_t>(esp_after_call400 + 0x20);
    gmem<uint32_t>(esp_after_call400 + 0x20) = (uint8_t)(t1389 >> 8);
    gmem<uint32_t>(esp_after_call400 + 0x10 + 0x18) = _fp0;
    _fp2 = gmem<uint32_t>(esp_after_call400 + 0x10 + 0x10);
    gmem<uint32_t>(esp_after_call400 + -4 + 0x14) = (uint8_t)t1389;
    gmem<uint32_t>(esp_after_call400 + -8 + 0x24) = _fp2;
    _fp3 = gmem<uint32_t>(esp_after_call400 + -12 + 0x1C);
    gmem<uint32_t>(esp_after_call400 + -12 + 0x1C) = t1389 >> 0x18;
    gmem<uint32_t>(esp_after_call400 + -24 + 0x38) = _fp3;
    _fp4 = gmem<uint32_t>(esp_after_call400 + -28 + 0x2C);
    gmem<uint32_t>(esp_after_call400 + -32 + 0x44) = _fp1;
    WideCharToMultiByte(esp_after_call400 + -20 + 0x26C, 0, 0, esp_after_call400 + -20 + 0x26C, 0xFFFFFFFF, esp_after_call400 + -12 + 0x164, 0x100, 0, 0);
    if (gmem<uint32_t>(gmem<uint32_t>(esp_after_call401 + 0x28) + 0x11C04) >= 0x100) goto L_00815BCB;
    if (field<uint32_t>(g_00EC29C0, 0x4) < 0x17C) goto L_00815BCB;
    if ((int32_t)field<uint32_t>(g_00EC29C0, 0x8) >= 0x80) {
        gmem<uint32_t>(_p + esi_unk * 1 + 0x4) = 0x17C;
        _p = field<uint32_t>(esi_unk, 0x11c04) * 0x11C;
        gmem<uint32_t>(_p + esi_unk * 1 + 0x8) = 0x80;
        _p = field<uint32_t>(esi_unk, 0x11c04) * 0x11C;
        strcpy_s(_p, _p + esi_unk * 1 + 12, 0x100, esp_unk + 0x158);
        _p = field<uint32_t>(esi_unk, 0x11c04) * 0x11C;
        t1395 = gmem<uint32_t>(esp_after_call402 + 0x28);
        gmem<uint32_t>(_p + esi_unk * 1 + 0x10C) = gmem<uint32_t>(esp_after_call402 + 0x24);
        t1396 = gmem<uint32_t>(esp_after_call402 + 0x2C);
        gmem<uint32_t>(_p + esi_unk * 1 + 0x10C + 0x4) = t1395;
        t1397 = gmem<uint32_t>(esp_after_call402 + 0x30);
        gmem<uint32_t>(_p + esi_unk * 1 + 0x10C + 0x8) = t1396;
        gmem<uint32_t>(_p + esi_unk * 1 + 0x10C + 0xC) = t1397;
        _p = (field<uint32_t>(esi_unk, 0x11c04) + 1) * 0x11C;
        gmem<uint32_t>(_p + esi_unk * 1) = 0;
        ++field<uint32_t>(esi_unk, 0x11c04);
    }
    if (g_00EAEC58 != 0) {
        if (g_00EAEC58 != 0) {
            if (g_00EAEC58 != 0) {
                sub_004B91C0(gmem<uint32_t>(esp_after_call0 + -8 + field<uint32_t>(self, 0x3c) * 4 + 0x44), 0x2C4, 0x11E, field<uint32_t>(esp_unk, 0xb4), 0xFFFFFFFF);
                sub_00421770(gmem<uint32_t>(esp_after_call403 + 0xB4));
                t1401 = gmem<uint32_t>(esp_after_call404 + 0x74);
                gmem<uint32_t>(esp_after_call404 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call404 + 0x70);
                t1402 = gmem<uint32_t>(esp_after_call404 - 0x10 + 0x88);
                gmem<uint32_t>(esp_after_call404 - 0x10 + 0x4) = t1401;
                t1403 = gmem<uint32_t>(esp_after_call404 - 0x10 + 0x8C);
                gmem<uint32_t>(esp_after_call404 - 0x10 + 0x8) = t1402;
                gmem<uint32_t>(esp_after_call404 - 0x10 + 0xC) = t1403;
                sub_008499E0(gmem<uint32_t>(esp_after_call404 + -4 + 0x3C), 0x210, 0x11E, gmem<uint32_t>(esp_after_call404 - 0x10 + field<uint32_t>(self, 0x3c) * 4 + 0x54));
                if (field<uint32_t>(self, 0x3c) == 0) goto L_00815D1E;
                if (field<uint8_t>(field<uint32_t>(esp_unk, 0x2c), 0x194) == 0) {
                    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
                        t1405 = field<uint32_t>(edi_unk, 0x94);
                        field<uint32_t>(edi_unk, 0x4) = 0x62;
                        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t1405) + 0xF80), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1405) + 0xF80) + (gmem<uint32_t>(gmem<uint32_t>(t1405) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1405) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1405) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1405), 0x304, 0x11E, gmem<uint32_t>(gmem<uint32_t>(t1405) + 0xF68), gmem<uint32_t>(gmem<uint32_t>(t1405) + 0xF60), 0xFFFF0000, 0, 0);
                    }
                    sub_00421770(0xFFFF0000);
                    t1409 = gmem<uint32_t>(esp_after_call407 + 0x1C);
                    gmem<uint32_t>(esp_after_call407 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call407 + 0x18);
                    t1411 = gmem<uint32_t>(esp_after_call407 - 0x10 + 0x30);
                    gmem<uint32_t>(esp_after_call407 - 0x10 + 0x4) = t1409;
                    t1412 = gmem<uint32_t>(esp_after_call407 - 0x10 + 0x34);
                    gmem<uint32_t>(esp_after_call407 - 0x10 + 0x8) = t1411;
                    gmem<uint32_t>(esp_after_call407 - 0x10 + 0xC) = t1412;
                    sub_00849910(0x11E, 0xA0ECBC, 0);
                }
                sub_004B91C0(gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x40) * 4 + 0x3C), 0x2C4, 0x138, field<uint32_t>(esp_unk, 0xb8), 0xFFFFFFFF);
                sub_00421770(gmem<uint32_t>(esp_after_call409 + 0xB8));
                t1416 = gmem<uint32_t>(esp_after_call410 + 0x64);
                gmem<uint32_t>(esp_after_call410 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call410 + 0x60);
                t1418 = gmem<uint32_t>(esp_after_call410 - 0x10 + 0x78);
                gmem<uint32_t>(esp_after_call410 - 0x10 + 0x4) = t1416;
                t1419 = gmem<uint32_t>(esp_after_call410 - 0x10 + 0x7C);
                gmem<uint32_t>(esp_after_call410 - 0x10 + 0x8) = t1418;
                t1420 = field<uint32_t>(self, 0x40);
                gmem<uint32_t>(esp_after_call410 - 0x10 + 0xC) = t1419;
                sub_008499E0(gmem<uint32_t>(esp_after_call410 - 0x10 + 0x38), 0x210, 0x138, gmem<uint32_t>(esp_after_call410 - 0x10 + t1420 * 4 + 0x54));
                if (field<uint32_t>(self, 0x40) == 0) goto L_00815E4D;
                if (field<uint8_t>(field<uint32_t>(esp_unk, 0x2c), 0x195) == 0) {
                    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
                        t1422 = field<uint32_t>(edi_unk, 0x94);
                        field<uint32_t>(edi_unk, 0x4) = 0x62;
                        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t1422) + 0xF80), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1422) + 0xF80) + (gmem<uint32_t>(gmem<uint32_t>(t1422) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1422) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1422) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1422), 0x304, 0x138, gmem<uint32_t>(gmem<uint32_t>(t1422) + 0xF68), gmem<uint32_t>(gmem<uint32_t>(t1422) + 0xF60), 0xFFFF0000, 0, 0);
                    }
                    sub_00421770(0xFFFF0000);
                    t1426 = gmem<uint32_t>(esp_after_call413 + 0x1C);
                    gmem<uint32_t>(esp_after_call413 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call413 + 0x18);
                    t1428 = gmem<uint32_t>(esp_after_call413 - 0x10 + 0x30);
                    gmem<uint32_t>(esp_after_call413 - 0x10 + 0x4) = t1426;
                    t1429 = gmem<uint32_t>(esp_after_call413 - 0x10 + 0x34);
                    gmem<uint32_t>(esp_after_call413 - 0x10 + 0x8) = t1428;
                    gmem<uint32_t>(esp_after_call413 - 0x10 + 0xC) = t1429;
                    sub_00849910(0x138, 0xA0ECBC, 0);
                }
                sub_004B91C0(gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x44) * 4 + 0x3C), 0x2C4, 0x152, field<uint32_t>(esp_unk, 0xbc), 0xFFFFFFFF);
                sub_00421770(gmem<uint32_t>(esp_after_call415 + 0xBC));
                t1433 = gmem<uint32_t>(esp_after_call416 + 0xA4);
                gmem<uint32_t>(esp_after_call416 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call416 + 0xA0);
                t1435 = gmem<uint32_t>(esp_after_call416 - 0x10 + 0xB8);
                gmem<uint32_t>(esp_after_call416 - 0x10 + 0x4) = t1433;
                t1436 = gmem<uint32_t>(esp_after_call416 - 0x10 + 0xBC);
                gmem<uint32_t>(esp_after_call416 - 0x10 + 0x8) = t1435;
                t1437 = field<uint32_t>(self, 0x44);
                gmem<uint32_t>(esp_after_call416 - 0x10 + 0xC) = t1436;
                sub_008499E0(gmem<uint32_t>(esp_after_call416 - 0x10 + 0x38), 0x210, 0x152, gmem<uint32_t>(esp_after_call416 - 0x10 + t1437 * 4 + 0x54));
                if (field<uint32_t>(self, 0x44) == 0) goto L_00815F8B;
                if (field<uint8_t>(field<uint32_t>(esp_unk, 0x2c), 0x196) == 0) {
                    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
                        t1439 = field<uint32_t>(edi_unk, 0x94);
                        field<uint32_t>(edi_unk, 0x4) = 0x62;
                        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t1439) + 0xF80), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1439) + 0xF80) + (gmem<uint32_t>(gmem<uint32_t>(t1439) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1439) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1439) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1439), 0x304, 0x152, gmem<uint32_t>(gmem<uint32_t>(t1439) + 0xF68), gmem<uint32_t>(gmem<uint32_t>(t1439) + 0xF60), 0xFFFF0000, 0, 0);
                    }
                    sub_00421770(0xFFFF0000);
                    t1443 = gmem<uint32_t>(esp_after_call419 + 0x1C);
                    gmem<uint32_t>(esp_after_call419 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call419 + 0x18);
                    t1445 = gmem<uint32_t>(esp_after_call419 - 0x10 + 0x30);
                    gmem<uint32_t>(esp_after_call419 - 0x10 + 0x4) = t1443;
                    t1446 = gmem<uint32_t>(esp_after_call419 - 0x10 + 0x34);
                    gmem<uint32_t>(esp_after_call419 - 0x10 + 0x8) = t1445;
                    gmem<uint32_t>(esp_after_call419 - 0x10 + 0xC) = t1446;
                    sub_00849910(0x152, 0xA0ECBC, 0);
                }
                sub_004B91C0(gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x48) * 4 + 0x3C), 0x2C4, 0x16C, field<uint32_t>(esp_unk, 0xc0), 0xFFFFFFFF);
                sub_00421770(gmem<uint32_t>(esp_after_call421 + 0xC0));
                t1450 = gmem<uint32_t>(esp_after_call422 + 0x84);
                gmem<uint32_t>(esp_after_call422 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call422 + 0x80);
                t1452 = gmem<uint32_t>(esp_after_call422 - 0x10 + 0x98);
                gmem<uint32_t>(esp_after_call422 - 0x10 + 0x4) = t1450;
                t1453 = gmem<uint32_t>(esp_after_call422 - 0x10 + 0x9C);
                gmem<uint32_t>(esp_after_call422 - 0x10 + 0x8) = t1452;
                t1454 = field<uint32_t>(self, 0x48);
                gmem<uint32_t>(esp_after_call422 - 0x10 + 0xC) = t1453;
                sub_008499E0(gmem<uint32_t>(esp_after_call422 - 0x10 + 0x38), 0x210, 0x16C, gmem<uint32_t>(esp_after_call422 - 0x10 + t1454 * 4 + 0x54));
                goto L_00817023;
            }
            if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_00816078;
            if (gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x3c) * 4 + 0x3C) >= 0) {
                t1456 = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x3c) * 4 + 0x3C);
                t1457 = field<uint32_t>(edi_unk, 0x94);
                t1458 = field<uint32_t>(esp_unk, 0xb4);
                field<uint32_t>(edi_unk, 0x4) = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x3c) * 4 + 0x3C);
                sub_004B9240(gmem<uint32_t>(t1457), edi_unk, gmem<uint32_t>(t1456 + t1456 * 4 + (t1456 + t1456 * 4) + (t1456 + t1456 * 4 + (t1456 + t1456 * 4)) + (t1456 + t1456 * 4 + (t1456 + t1456 * 4) + (t1456 + t1456 * 4 + (t1456 + t1456 * 4))) + gmem<uint32_t>(t1457) * 1 + 0x30) + (gmem<uint32_t>(gmem<uint32_t>(t1457) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1457) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1457) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1457), 0x2C4, 0x11E, gmem<uint32_t>(gmem<uint32_t>(t1457) + (t1456 + t1456 * 4 + (t1456 + t1456 * 4) + (t1456 + t1456 * 4 + (t1456 + t1456 * 4)) + (t1456 + t1456 * 4 + (t1456 + t1456 * 4) + (t1456 + t1456 * 4 + (t1456 + t1456 * 4)))) * 1 + 0x18), gmem<uint32_t>(gmem<uint32_t>(t1457) + (t1456 + t1456 * 4 + (t1456 + t1456 * 4) + (t1456 + t1456 * 4 + (t1456 + t1456 * 4)) + (t1456 + t1456 * 4 + (t1456 + t1456 * 4) + (t1456 + t1456 * 4 + (t1456 + t1456 * 4)))) * 1 + 0x10), t1458, 0, 0);
            }
            if (field<uint32_t>(self, 0x3c) == 0) goto L_008160EA;
            if (field<uint8_t>(field<uint32_t>(esp_unk, 0x2c), 0x194) != 0) goto L_008160EA;
            if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
                t1460 = field<uint32_t>(edi_unk, 0x94);
                field<uint32_t>(edi_unk, 0x4) = 0x62;
                sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t1460) + 0xF80), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1460) + 0xF80) + (gmem<uint32_t>(gmem<uint32_t>(t1460) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1460) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1460) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1460), 0x304, 0x11E, gmem<uint32_t>(gmem<uint32_t>(t1460) + 0xF68), gmem<uint32_t>(gmem<uint32_t>(t1460) + 0xF60), 0xFFFF0000, 0, 0);
            }
            if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_00816156;
            if ((int32_t)gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x40) * 4 + 0x3C) >= 0) {
                t1462 = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x40) * 4 + 0x3C);
                t1463 = field<uint32_t>(edi_unk, 0x94);
                t1464 = field<uint32_t>(esp_unk, 0xb8);
                field<uint32_t>(edi_unk, 0x4) = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x40) * 4 + 0x3C);
                sub_004B9240(gmem<uint32_t>(t1463), edi_unk, gmem<uint32_t>(t1462 + t1462 * 4 + (t1462 + t1462 * 4) + (t1462 + t1462 * 4 + (t1462 + t1462 * 4)) + (t1462 + t1462 * 4 + (t1462 + t1462 * 4) + (t1462 + t1462 * 4 + (t1462 + t1462 * 4))) + gmem<uint32_t>(t1463) * 1 + 0x30) + (gmem<uint32_t>(gmem<uint32_t>(t1463) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1463) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1463) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1463), 0x2C4, 0x138, gmem<uint32_t>(gmem<uint32_t>(t1463) + (t1462 + t1462 * 4 + (t1462 + t1462 * 4) + (t1462 + t1462 * 4 + (t1462 + t1462 * 4)) + (t1462 + t1462 * 4 + (t1462 + t1462 * 4) + (t1462 + t1462 * 4 + (t1462 + t1462 * 4)))) * 1 + 0x18), gmem<uint32_t>(gmem<uint32_t>(t1463) + (t1462 + t1462 * 4 + (t1462 + t1462 * 4) + (t1462 + t1462 * 4 + (t1462 + t1462 * 4)) + (t1462 + t1462 * 4 + (t1462 + t1462 * 4) + (t1462 + t1462 * 4 + (t1462 + t1462 * 4)))) * 1 + 0x10), t1464, 0, 0);
            }
            t1466 = field<uint32_t>(esp_unk, 0xb8);
            field<uint32_t>(esp_unk, 0x10) = (uint8_t)(field<uint32_t>(esp_unk, 0xb8) >> 0x10);
            _fp0 = field<uint32_t>(esp_unk, 0x10);
            field<uint32_t>(esp_unk, 0x10) = (uint8_t)(t1466 >> 8);
            field<uint32_t>(esp_unk, 0x18) = _fp0;
            _fp2 = field<uint32_t>(esp_unk, 0x10);
            gmem<uint32_t>(esp_after_call0 + -4 + 0x14) = (uint8_t)t1466;
            gmem<uint32_t>(esp_after_call0 + -12 + 0x28) = _fp2;
            _fp3 = gmem<uint32_t>(esp_after_call0 + -12 + 0x1C);
            gmem<uint32_t>(esp_after_call0 + -16 + 0x20) = t1466 >> 0x18;
            t1470 = gmem<uint32_t>(esp_after_call0 + -16 + field<uint32_t>(self, 0x40) * 4 + 0x54);
            gmem<uint32_t>(esp_after_call0 + -24 + 0x38) = _fp3;
            _fp4 = gmem<uint32_t>(esp_after_call0 + -28 + 0x2C);
            gmem<uint32_t>(esp_after_call0 + -32 + 0x44) = _fp1;
            WideCharToMultiByte(t1470, 0, 0, gmem<uint32_t>(esp_after_call0 + -16 + field<uint32_t>(self, 0x40) * 4 + 0x54), 0xFFFFFFFF, esp_after_call0 + -12 + 0x164, 0x100, 0, 0);
            t1472 = gmem<uint32_t>(esp_after_call427 + 0x1C);
            gmem<uint32_t>(esp_after_call427 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call427 + 0x18);
            t1475 = gmem<uint32_t>(esp_after_call427 - 0x10 + 0x30);
            gmem<uint32_t>(esp_after_call427 - 0x10 + 0x4) = t1472;
            t1476 = gmem<uint32_t>(esp_after_call427 - 0x10 + 0x34);
            gmem<uint32_t>(esp_after_call427 - 0x10 + 0x8) = t1475;
            gmem<uint32_t>(esp_after_call427 - 0x10 + 0xC) = t1476;
            sub_00849910(0x138, esp_after_call427 + -4 + 0x16C, 0);
            if (field<uint32_t>(self, 0x40) == 0) goto L_00816287;
            if (field<uint8_t>(field<uint32_t>(esp_unk, 0x2c), 0x195) != 0) goto L_00816287;
            if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
                t1478 = field<uint32_t>(edi_unk, 0x94);
                field<uint32_t>(edi_unk, 0x4) = 0x62;
                sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t1478) + 0xF80), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1478) + 0xF80) + (gmem<uint32_t>(gmem<uint32_t>(t1478) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1478) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1478) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1478), 0x304, 0x138, gmem<uint32_t>(gmem<uint32_t>(t1478) + 0xF68), gmem<uint32_t>(gmem<uint32_t>(t1478) + 0xF60), 0xFFFF0000, 0, 0);
            }
            if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_008162F3;
            if (gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x44) * 4 + 0x3C) >= 0) {
                t1480 = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x44) * 4 + 0x3C);
                t1481 = field<uint32_t>(edi_unk, 0x94);
                t1482 = field<uint32_t>(esp_unk, 0xbc);
                field<uint32_t>(edi_unk, 0x4) = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x44) * 4 + 0x3C);
                sub_004B9240(gmem<uint32_t>(t1481), edi_unk, gmem<uint32_t>(t1480 + t1480 * 4 + (t1480 + t1480 * 4) + (t1480 + t1480 * 4 + (t1480 + t1480 * 4)) + (t1480 + t1480 * 4 + (t1480 + t1480 * 4) + (t1480 + t1480 * 4 + (t1480 + t1480 * 4))) + gmem<uint32_t>(t1481) * 1 + 0x30) + (gmem<uint32_t>(gmem<uint32_t>(t1481) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1481) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1481) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1481), 0x23D, 0x152, gmem<uint32_t>(gmem<uint32_t>(t1481) + (t1480 + t1480 * 4 + (t1480 + t1480 * 4) + (t1480 + t1480 * 4 + (t1480 + t1480 * 4)) + (t1480 + t1480 * 4 + (t1480 + t1480 * 4) + (t1480 + t1480 * 4 + (t1480 + t1480 * 4)))) * 1 + 0x18), gmem<uint32_t>(gmem<uint32_t>(t1481) + (t1480 + t1480 * 4 + (t1480 + t1480 * 4) + (t1480 + t1480 * 4 + (t1480 + t1480 * 4)) + (t1480 + t1480 * 4 + (t1480 + t1480 * 4) + (t1480 + t1480 * 4 + (t1480 + t1480 * 4)))) * 1 + 0x10), t1482, 0, 0);
            }
            if (field<uint32_t>(self, 0x44) == 0) goto L_00816365;
            if (field<uint8_t>(field<uint32_t>(esp_unk, 0x2c), 0x196) != 0) goto L_00816365;
            if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
                t1484 = field<uint32_t>(edi_unk, 0x94);
                field<uint32_t>(edi_unk, 0x4) = 0x62;
                sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t1484) + 0xF80), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1484) + 0xF80) + (gmem<uint32_t>(gmem<uint32_t>(t1484) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1484) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1484) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1484), 0x27D, 0x152, gmem<uint32_t>(gmem<uint32_t>(t1484) + 0xF68), gmem<uint32_t>(gmem<uint32_t>(t1484) + 0xF60), 0xFFFF0000, 0, 0);
            }
            if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_00817023;
            if (gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x48) * 4 + 0x3C) < 0) goto L_00817023;
            t1486 = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x48) * 4 + 0x3C);
            t1487 = field<uint32_t>(edi_unk, 0x94);
            t1488 = field<uint32_t>(esp_unk, 0xc0);
            field<uint32_t>(edi_unk, 0x4) = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x48) * 4 + 0x3C);
            sub_004B9240(gmem<uint32_t>(t1487), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1487) + (t1486 + t1486 * 4 + (t1486 + t1486 * 4) + (t1486 + t1486 * 4 + (t1486 + t1486 * 4)) + (t1486 + t1486 * 4 + (t1486 + t1486 * 4) + (t1486 + t1486 * 4 + (t1486 + t1486 * 4)))) * 1 + 0x30) + (gmem<uint32_t>(gmem<uint32_t>(t1487) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1487) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1487) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1487), 0x23D, 0x16C, gmem<uint32_t>(gmem<uint32_t>(t1487) + (t1486 + t1486 * 4 + (t1486 + t1486 * 4) + (t1486 + t1486 * 4 + (t1486 + t1486 * 4)) + (t1486 + t1486 * 4 + (t1486 + t1486 * 4) + (t1486 + t1486 * 4 + (t1486 + t1486 * 4)))) * 1 + 0x18), gmem<uint32_t>(gmem<uint32_t>(t1487) + (t1486 + t1486 * 4 + (t1486 + t1486 * 4) + (t1486 + t1486 * 4 + (t1486 + t1486 * 4)) + (t1486 + t1486 * 4 + (t1486 + t1486 * 4) + (t1486 + t1486 * 4 + (t1486 + t1486 * 4)))) * 1 + 0x10), t1488, 0, 0);
            goto L_00817023;
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0081644A;
        if ((int32_t)gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x3c) * 4 + 0x3C) >= 0) {
            t1490 = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x3c) * 4 + 0x3C);
            t1491 = field<uint32_t>(edi_unk, 0x94);
            t1492 = field<uint32_t>(esp_unk, 0xb4);
            field<uint32_t>(edi_unk, 0x4) = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x3c) * 4 + 0x3C);
            sub_004B9240(gmem<uint32_t>(t1491), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1491) + (t1490 + t1490 * 4 + (t1490 + t1490 * 4) + (t1490 + t1490 * 4 + (t1490 + t1490 * 4)) + (t1490 + t1490 * 4 + (t1490 + t1490 * 4) + (t1490 + t1490 * 4 + (t1490 + t1490 * 4)))) * 1 + 0x30) + (gmem<uint32_t>(gmem<uint32_t>(t1491) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1491) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1491) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1491), 0x2C4, 0x11E, gmem<uint32_t>(gmem<uint32_t>(t1491) + (t1490 + t1490 * 4 + (t1490 + t1490 * 4) + (t1490 + t1490 * 4 + (t1490 + t1490 * 4)) + (t1490 + t1490 * 4 + (t1490 + t1490 * 4) + (t1490 + t1490 * 4 + (t1490 + t1490 * 4)))) * 1 + 0x18), gmem<uint32_t>(gmem<uint32_t>(t1491) + (t1490 + t1490 * 4 + (t1490 + t1490 * 4) + (t1490 + t1490 * 4 + (t1490 + t1490 * 4)) + (t1490 + t1490 * 4 + (t1490 + t1490 * 4) + (t1490 + t1490 * 4 + (t1490 + t1490 * 4)))) * 1 + 0x10), t1492, 0, 0);
        }
        t1494 = field<uint32_t>(esp_unk, 0xb4);
        field<uint32_t>(esp_unk, 0x10) = (uint8_t)(field<uint32_t>(esp_unk, 0xb4) >> 0x10);
        _fp0 = field<uint32_t>(esp_unk, 0x10);
        field<uint32_t>(esp_unk, 0x10) = (uint8_t)(t1494 >> 8);
        field<uint32_t>(esp_unk, 0x18) = _fp0;
        _fp2 = field<uint32_t>(esp_unk, 0x10);
        gmem<uint32_t>(esp_after_call0 + -4 + 0x14) = (uint8_t)t1494;
        gmem<uint32_t>(esp_after_call0 + -12 + 0x28) = _fp2;
        _fp3 = gmem<uint32_t>(esp_after_call0 + -12 + 0x1C);
        gmem<uint32_t>(esp_after_call0 + -16 + 0x20) = t1494 >> 0x18;
        t1498 = gmem<uint32_t>(esp_after_call0 + -16 + field<uint32_t>(self, 0x3c) * 4 + 0x54);
        gmem<uint32_t>(esp_after_call0 + -24 + 0x38) = _fp3;
        _fp4 = gmem<uint32_t>(esp_after_call0 + -28 + 0x2C);
        gmem<uint32_t>(esp_after_call0 + -32 + 0x44) = _fp1;
        WideCharToMultiByte(t1498, 0, 0, gmem<uint32_t>(esp_after_call0 + -16 + field<uint32_t>(self, 0x3c) * 4 + 0x54), 0xFFFFFFFF, esp_after_call0 + -12 + 0x164, 0x100, 0, 0);
        t1500 = gmem<uint32_t>(esp_after_call434 + 0x1C);
        gmem<uint32_t>(esp_after_call434 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call434 + 0x18);
        t1503 = gmem<uint32_t>(esp_after_call434 - 0x10 + 0x30);
        gmem<uint32_t>(esp_after_call434 - 0x10 + 0x4) = t1500;
        t1504 = gmem<uint32_t>(esp_after_call434 - 0x10 + 0x34);
        gmem<uint32_t>(esp_after_call434 - 0x10 + 0x8) = t1503;
        gmem<uint32_t>(esp_after_call434 - 0x10 + 0xC) = t1504;
        sub_00849910(0x11E, esp_after_call434 + -4 + 0x16C, 0);
        if (field<uint32_t>(self, 0x3c) == 0) goto L_008165C7;
        if (field<uint8_t>(field<uint32_t>(esp_unk, 0x2c), 0x194) == 0) {
            if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
                t1506 = field<uint32_t>(edi_unk, 0x94);
                field<uint32_t>(edi_unk, 0x4) = 0x62;
                sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t1506) + 0xF80), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1506) + 0xF80) + (gmem<uint32_t>(gmem<uint32_t>(t1506) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1506) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1506) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1506), 0x304, 0x11E, gmem<uint32_t>(gmem<uint32_t>(t1506) + 0xF68), gmem<uint32_t>(gmem<uint32_t>(t1506) + 0xF60), 0xFFFF0000, 0, 0);
            }
            sub_00421770(0xFFFF0000);
            t1510 = gmem<uint32_t>(esp_after_call437 + 0x1C);
            gmem<uint32_t>(esp_after_call437 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call437 + 0x18);
            t1511 = gmem<uint32_t>(esp_after_call437 - 0x10 + 0x30);
            gmem<uint32_t>(esp_after_call437 - 0x10 + 0x4) = t1510;
            t1512 = gmem<uint32_t>(esp_after_call437 - 0x10 + 0x34);
            gmem<uint32_t>(esp_after_call437 - 0x10 + 0x8) = t1511;
            gmem<uint32_t>(esp_after_call437 - 0x10 + 0xC) = t1512;
            sub_00849910(0x11E, 0xA0ECBC, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_00816633;
        if ((int32_t)gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x40) * 4 + 0x3C) >= 0) {
            t1514 = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x40) * 4 + 0x3C);
            t1515 = field<uint32_t>(edi_unk, 0x94);
            t1516 = field<uint32_t>(esp_unk, 0xb8);
            field<uint32_t>(edi_unk, 0x4) = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x40) * 4 + 0x3C);
            sub_004B9240(gmem<uint32_t>(t1515), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1515) + (t1514 + t1514 * 4 + (t1514 + t1514 * 4) + (t1514 + t1514 * 4 + (t1514 + t1514 * 4)) + (t1514 + t1514 * 4 + (t1514 + t1514 * 4) + (t1514 + t1514 * 4 + (t1514 + t1514 * 4)))) * 1 + 0x30) + (gmem<uint32_t>(gmem<uint32_t>(t1515) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1515) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1515) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1515), 0x2C4, 0x138, gmem<uint32_t>(gmem<uint32_t>(t1515) + (t1514 + t1514 * 4 + (t1514 + t1514 * 4) + (t1514 + t1514 * 4 + (t1514 + t1514 * 4)) + (t1514 + t1514 * 4 + (t1514 + t1514 * 4) + (t1514 + t1514 * 4 + (t1514 + t1514 * 4)))) * 1 + 0x18), gmem<uint32_t>(gmem<uint32_t>(t1515) + (t1514 + t1514 * 4 + (t1514 + t1514 * 4) + (t1514 + t1514 * 4 + (t1514 + t1514 * 4)) + (t1514 + t1514 * 4 + (t1514 + t1514 * 4) + (t1514 + t1514 * 4 + (t1514 + t1514 * 4)))) * 1 + 0x10), t1516, 0, 0);
        }
        t1518 = field<uint32_t>(esp_unk, 0xb8);
        field<uint32_t>(esp_unk, 0x10) = (uint8_t)(field<uint32_t>(esp_unk, 0xb8) >> 0x10);
        _fp0 = field<uint32_t>(esp_unk, 0x10);
        field<uint32_t>(esp_unk, 0x10) = (uint8_t)(t1518 >> 8);
        field<uint32_t>(esp_unk, 0x18) = _fp0;
        _fp2 = field<uint32_t>(esp_unk, 0x10);
        t1521 = field<uint32_t>(esp_unk, 0x18);
        field<uint32_t>(esp_unk, 0x10) = (uint8_t)t1518;
        gmem<uint32_t>(esp_unk - 0x10 + 0x2C) = _fp2;
        _fp3 = gmem<uint32_t>(esp_unk - 0x10 + 0x20);
        t1522 = gmem<uint32_t>(esp_unk - 0x10 + 0x2C);
        gmem<uint32_t>(esp_unk - 0x10 + 0x20) = t1518 >> 0x18;
        gmem<uint32_t>(esp_unk - 0xFFFFFFF0) = t1521;
        gmem<uint32_t>(esp_unk - 0x10 + 0x4) = t1522;
        gmem<uint32_t>(esp_unk - 0x10 + 0x30) = _fp3;
        _fp4 = gmem<uint32_t>(esp_unk - 0x10 + 0x20);
        gmem<uint32_t>(esp_unk - 0x10 + 0x8) = gmem<uint32_t>(esp_unk - 0x10 + 0x30);
        t1524 = field<uint32_t>(self, 0x40);
        gmem<uint32_t>(esp_unk - 0x10 + 0x34) = _fp1;
        gmem<uint32_t>(esp_unk - 0x10 + 0xC) = gmem<uint32_t>(esp_unk - 0x10 + 0x34);
        sub_008499E0(gmem<uint32_t>(esp_unk - 0x10 + 0x38), 0x210, 0x138, gmem<uint32_t>(esp_unk - 0x10 + t1524 * 4 + 0x54));
        if (field<uint32_t>(self, 0x40) == 0) goto L_0081678D;
        if (field<uint8_t>(field<uint32_t>(esp_unk, 0x2c), 0x195) == 0) {
            if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
                t1527 = field<uint32_t>(edi_unk, 0x94);
                field<uint32_t>(edi_unk, 0x4) = 0x62;
                sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t1527) + 0xF80), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1527) + 0xF80) + (gmem<uint32_t>(gmem<uint32_t>(t1527) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1527) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1527) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1527), 0x304, 0x138, gmem<uint32_t>(gmem<uint32_t>(t1527) + 0xF68), gmem<uint32_t>(gmem<uint32_t>(t1527) + 0xF60), 0xFFFF0000, 0, 0);
            }
            sub_00421770(0xFFFF0000);
            t1531 = gmem<uint32_t>(esp_after_call442 + 0x1C);
            gmem<uint32_t>(esp_after_call442 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call442 + 0x18);
            t1533 = gmem<uint32_t>(esp_after_call442 - 0x10 + 0x30);
            gmem<uint32_t>(esp_after_call442 - 0x10 + 0x4) = t1531;
            t1534 = gmem<uint32_t>(esp_after_call442 - 0x10 + 0x34);
            gmem<uint32_t>(esp_after_call442 - 0x10 + 0x8) = t1533;
            gmem<uint32_t>(esp_after_call442 - 0x10 + 0xC) = t1534;
            sub_00849910(0x138, 0xA0ECBC, 0);
        }
        sub_004B91C0(gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x44) * 4 + 0x3C), 0x2C4, 0x152, field<uint32_t>(esp_unk, 0xbc), 0xFFFFFFFF);
        sub_00421770(gmem<uint32_t>(esp_after_call444 + 0xBC));
        t1538 = gmem<uint32_t>(esp_after_call445 + 0x94);
        gmem<uint32_t>(esp_after_call445 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call445 + 0x90);
        t1540 = gmem<uint32_t>(esp_after_call445 - 0x10 + 0xA8);
        gmem<uint32_t>(esp_after_call445 - 0x10 + 0x4) = t1538;
        t1541 = gmem<uint32_t>(esp_after_call445 - 0x10 + 0xAC);
        gmem<uint32_t>(esp_after_call445 - 0x10 + 0x8) = t1540;
        t1542 = field<uint32_t>(self, 0x44);
        gmem<uint32_t>(esp_after_call445 - 0x10 + 0xC) = t1541;
        sub_008499E0(gmem<uint32_t>(esp_after_call445 - 0x10 + 0x38), 0x210, 0x152, gmem<uint32_t>(esp_after_call445 - 0x10 + t1542 * 4 + 0x54));
        if (field<uint32_t>(self, 0x44) == 0) goto L_008168CB;
        if (field<uint8_t>(field<uint32_t>(esp_unk, 0x2c), 0x196) == 0) {
            if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
                t1544 = field<uint32_t>(edi_unk, 0x94);
                field<uint32_t>(edi_unk, 0x4) = 0x62;
                sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t1544) + 0xF80), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1544) + 0xF80) + (gmem<uint32_t>(gmem<uint32_t>(t1544) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1544) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1544) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1544), 0x331, 0x152, gmem<uint32_t>(gmem<uint32_t>(t1544) + 0xF68), gmem<uint32_t>(gmem<uint32_t>(t1544) + 0xF60), 0xFFFF0000, 0, 0);
            }
            sub_00421770(0xFFFF0000);
            t1548 = gmem<uint32_t>(esp_after_call448 + 0x1C);
            gmem<uint32_t>(esp_after_call448 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call448 + 0x18);
            t1550 = gmem<uint32_t>(esp_after_call448 - 0x10 + 0x30);
            gmem<uint32_t>(esp_after_call448 - 0x10 + 0x4) = t1548;
            t1551 = gmem<uint32_t>(esp_after_call448 - 0x10 + 0x34);
            gmem<uint32_t>(esp_after_call448 - 0x10 + 0x8) = t1550;
            gmem<uint32_t>(esp_after_call448 - 0x10 + 0xC) = t1551;
            sub_00849910(0x152, 0xA0ECBC, 0);
        }
        sub_004B91C0(gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x48) * 4 + 0x3C), 0x2C4, 0x16C, field<uint32_t>(esp_unk, 0xc0), 0xFFFFFFFF);
        sub_00421770(gmem<uint32_t>(esp_after_call450 + 0xC0));
        t1555 = gmem<uint32_t>(esp_after_call451 + 0x54);
        gmem<uint32_t>(esp_after_call451 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call451 + 0x50);
        t1557 = gmem<uint32_t>(esp_after_call451 - 0x10 + 0x68);
        gmem<uint32_t>(esp_after_call451 - 0x10 + 0x4) = t1555;
        t1558 = gmem<uint32_t>(esp_after_call451 - 0x10 + 0x6C);
        gmem<uint32_t>(esp_after_call451 - 0x10 + 0x8) = t1557;
        t1559 = field<uint32_t>(self, 0x48);
        gmem<uint32_t>(esp_after_call451 - 0x10 + 0xC) = t1558;
        sub_008499E0(gmem<uint32_t>(esp_after_call451 - 0x10 + 0x38), 0x210, 0x16C, gmem<uint32_t>(esp_after_call451 - 0x10 + t1559 * 4 + 0x54));
        goto L_00817023;
    }
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_008169A9;
    if ((int32_t)gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x3c) * 4 + 0x3C) >= 0) {
        t1561 = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x3c) * 4 + 0x3C);
        t1562 = field<uint32_t>(edi_unk, 0x94);
        t1563 = field<uint32_t>(esp_unk, 0xb4);
        field<uint32_t>(edi_unk, 0x4) = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x3c) * 4 + 0x3C);
        sub_004B9240(gmem<uint32_t>(t1562), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1562) + (t1561 + t1561 * 4 + (t1561 + t1561 * 4) + (t1561 + t1561 * 4 + (t1561 + t1561 * 4)) + (t1561 + t1561 * 4 + (t1561 + t1561 * 4) + (t1561 + t1561 * 4 + (t1561 + t1561 * 4)))) * 1 + 0x30) + (gmem<uint32_t>(gmem<uint32_t>(t1562) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1562) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1562) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1562), 0x210, 0x11E, gmem<uint32_t>(gmem<uint32_t>(t1562) + (t1561 + t1561 * 4 + (t1561 + t1561 * 4) + (t1561 + t1561 * 4 + (t1561 + t1561 * 4)) + (t1561 + t1561 * 4 + (t1561 + t1561 * 4) + (t1561 + t1561 * 4 + (t1561 + t1561 * 4)))) * 1 + 0x18), gmem<uint32_t>(gmem<uint32_t>(t1562) + (t1561 + t1561 * 4 + (t1561 + t1561 * 4) + (t1561 + t1561 * 4 + (t1561 + t1561 * 4)) + (t1561 + t1561 * 4 + (t1561 + t1561 * 4) + (t1561 + t1561 * 4 + (t1561 + t1561 * 4)))) * 1 + 0x10), t1563, 0, 0);
    }
    t1565 = field<uint32_t>(esp_unk, 0xb4);
    field<uint32_t>(esp_unk, 0x10) = (uint8_t)(field<uint32_t>(esp_unk, 0xb4) >> 0x10);
    _fp0 = field<uint32_t>(esp_unk, 0x10);
    field<uint32_t>(esp_unk, 0x10) = (uint8_t)(t1565 >> 8);
    field<uint32_t>(esp_unk, 0x18) = _fp0;
    _fp2 = field<uint32_t>(esp_unk, 0x10);
    gmem<uint32_t>(esp_after_call0 + -4 + 0x14) = (uint8_t)t1565;
    gmem<uint32_t>(esp_after_call0 + -12 + 0x28) = _fp2;
    _fp3 = gmem<uint32_t>(esp_after_call0 + -12 + 0x1C);
    gmem<uint32_t>(esp_after_call0 + -16 + 0x20) = t1565 >> 0x18;
    t1569 = gmem<uint32_t>(esp_after_call0 + -16 + field<uint32_t>(self, 0x3c) * 4 + 0x54);
    gmem<uint32_t>(esp_after_call0 + -24 + 0x38) = _fp3;
    _fp4 = gmem<uint32_t>(esp_after_call0 + -28 + 0x2C);
    gmem<uint32_t>(esp_after_call0 + -32 + 0x44) = _fp1;
    WideCharToMultiByte(t1569, 0, 0, gmem<uint32_t>(esp_after_call0 + -16 + field<uint32_t>(self, 0x3c) * 4 + 0x54), 0xFFFFFFFF, esp_after_call0 + -12 + 0x164, 0x100, 0, 0);
    t1571 = gmem<uint32_t>(esp_after_call454 + 0x1C);
    gmem<uint32_t>(esp_after_call454 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call454 + 0x18);
    t1574 = gmem<uint32_t>(esp_after_call454 - 0x10 + 0x30);
    gmem<uint32_t>(esp_after_call454 - 0x10 + 0x4) = t1571;
    t1575 = gmem<uint32_t>(esp_after_call454 - 0x10 + 0x34);
    gmem<uint32_t>(esp_after_call454 - 0x10 + 0x8) = t1574;
    gmem<uint32_t>(esp_after_call454 - 0x10 + 0xC) = t1575;
    sub_00849910(0x11E, esp_after_call454 + -4 + 0x16C, 0);
    if (field<uint32_t>(self, 0x3c) == 0) goto L_00816B26;
    if (field<uint8_t>(field<uint32_t>(esp_unk, 0x2c), 0x194) == 0) {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t1577 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x62;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t1577) + 0xF80), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1577) + 0xF80) + (gmem<uint32_t>(gmem<uint32_t>(t1577) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1577) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1577) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1577), 0x250, 0x11E, gmem<uint32_t>(gmem<uint32_t>(t1577) + 0xF68), gmem<uint32_t>(gmem<uint32_t>(t1577) + 0xF60), 0xFFFF0000, 0, 0);
        }
        sub_00421770(0xFFFF0000);
        t1581 = gmem<uint32_t>(esp_after_call457 + 0x1C);
        gmem<uint32_t>(esp_after_call457 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call457 + 0x18);
        t1582 = gmem<uint32_t>(esp_after_call457 - 0x10 + 0x30);
        gmem<uint32_t>(esp_after_call457 - 0x10 + 0x4) = t1581;
        t1583 = gmem<uint32_t>(esp_after_call457 - 0x10 + 0x34);
        gmem<uint32_t>(esp_after_call457 - 0x10 + 0x8) = t1582;
        gmem<uint32_t>(esp_after_call457 - 0x10 + 0xC) = t1583;
        sub_00849910(0x11E, 0xA0ECBC, 0);
    }
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_00816B92;
    if ((int32_t)gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x40) * 4 + 0x3C) >= 0) {
        t1585 = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x40) * 4 + 0x3C);
        t1586 = field<uint32_t>(edi_unk, 0x94);
        t1587 = field<uint32_t>(esp_unk, 0xb8);
        field<uint32_t>(edi_unk, 0x4) = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x40) * 4 + 0x3C);
        sub_004B9240(gmem<uint32_t>(t1586), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1586) + (t1585 + t1585 * 4 + (t1585 + t1585 * 4) + (t1585 + t1585 * 4 + (t1585 + t1585 * 4)) + (t1585 + t1585 * 4 + (t1585 + t1585 * 4) + (t1585 + t1585 * 4 + (t1585 + t1585 * 4)))) * 1 + 0x30) + (gmem<uint32_t>(gmem<uint32_t>(t1586) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1586) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1586) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1586), 0x210, 0x138, gmem<uint32_t>(gmem<uint32_t>(t1586) + (t1585 + t1585 * 4 + (t1585 + t1585 * 4) + (t1585 + t1585 * 4 + (t1585 + t1585 * 4)) + (t1585 + t1585 * 4 + (t1585 + t1585 * 4) + (t1585 + t1585 * 4 + (t1585 + t1585 * 4)))) * 1 + 0x18), gmem<uint32_t>(gmem<uint32_t>(t1586) + (t1585 + t1585 * 4 + (t1585 + t1585 * 4) + (t1585 + t1585 * 4 + (t1585 + t1585 * 4)) + (t1585 + t1585 * 4 + (t1585 + t1585 * 4) + (t1585 + t1585 * 4 + (t1585 + t1585 * 4)))) * 1 + 0x10), t1587, 0, 0);
    }
    t1589 = field<uint32_t>(esp_unk, 0xb8);
    field<uint32_t>(esp_unk, 0x10) = (uint8_t)(field<uint32_t>(esp_unk, 0xb8) >> 0x10);
    _fp0 = field<uint32_t>(esp_unk, 0x10);
    field<uint32_t>(esp_unk, 0x10) = (uint8_t)(t1589 >> 8);
    field<uint32_t>(esp_unk, 0x18) = _fp0;
    _fp2 = field<uint32_t>(esp_unk, 0x10);
    gmem<uint32_t>(esp_after_call0 + -4 + 0x14) = (uint8_t)t1589;
    gmem<uint32_t>(esp_after_call0 + -12 + 0x28) = _fp2;
    _fp3 = gmem<uint32_t>(esp_after_call0 + -12 + 0x1C);
    gmem<uint32_t>(esp_after_call0 + -16 + 0x20) = t1589 >> 0x18;
    t1593 = gmem<uint32_t>(esp_after_call0 + -16 + field<uint32_t>(self, 0x40) * 4 + 0x54);
    gmem<uint32_t>(esp_after_call0 + -24 + 0x38) = _fp3;
    _fp4 = gmem<uint32_t>(esp_after_call0 + -28 + 0x2C);
    gmem<uint32_t>(esp_after_call0 + -32 + 0x44) = _fp1;
    WideCharToMultiByte(t1593, 0, 0, gmem<uint32_t>(esp_after_call0 + -16 + field<uint32_t>(self, 0x40) * 4 + 0x54), 0xFFFFFFFF, esp_after_call0 + -12 + 0x164, 0x100, 0, 0);
    t1595 = gmem<uint32_t>(esp_after_call460 + 0x1C);
    gmem<uint32_t>(esp_after_call460 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call460 + 0x18);
    t1598 = gmem<uint32_t>(esp_after_call460 - 0x10 + 0x30);
    gmem<uint32_t>(esp_after_call460 - 0x10 + 0x4) = t1595;
    t1599 = gmem<uint32_t>(esp_after_call460 - 0x10 + 0x34);
    gmem<uint32_t>(esp_after_call460 - 0x10 + 0x8) = t1598;
    gmem<uint32_t>(esp_after_call460 - 0x10 + 0xC) = t1599;
    sub_00849910(0x138, esp_after_call460 + -4 + 0x16C, 0);
    if (field<uint32_t>(self, 0x40) == 0) goto L_00816D0F;
    if (field<uint8_t>(field<uint32_t>(esp_unk, 0x2c), 0x195) == 0) {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t1601 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x62;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t1601) + 0xF80), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1601) + 0xF80) + (gmem<uint32_t>(gmem<uint32_t>(t1601) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1601) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1601) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1601), 0x250, 0x138, gmem<uint32_t>(gmem<uint32_t>(t1601) + 0xF68), gmem<uint32_t>(gmem<uint32_t>(t1601) + 0xF60), 0xFFFF0000, 0, 0);
        }
        sub_00421770(0xFFFF0000);
        t1605 = gmem<uint32_t>(esp_after_call463 + 0x1C);
        gmem<uint32_t>(esp_after_call463 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call463 + 0x18);
        t1606 = gmem<uint32_t>(esp_after_call463 - 0x10 + 0x30);
        gmem<uint32_t>(esp_after_call463 - 0x10 + 0x4) = t1605;
        t1607 = gmem<uint32_t>(esp_after_call463 - 0x10 + 0x34);
        gmem<uint32_t>(esp_after_call463 - 0x10 + 0x8) = t1606;
        gmem<uint32_t>(esp_after_call463 - 0x10 + 0xC) = t1607;
        sub_00849910(0x138, 0xA0ECBC, 0);
    }
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_00816D7B;
    if ((int32_t)gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x44) * 4 + 0x3C) >= 0) {
        t1609 = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x44) * 4 + 0x3C);
        t1610 = field<uint32_t>(edi_unk, 0x94);
        t1611 = field<uint32_t>(esp_unk, 0xbc);
        field<uint32_t>(edi_unk, 0x4) = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x44) * 4 + 0x3C);
        sub_004B9240(gmem<uint32_t>(t1610), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1610) + (t1609 + t1609 * 4 + (t1609 + t1609 * 4) + (t1609 + t1609 * 4 + (t1609 + t1609 * 4)) + (t1609 + t1609 * 4 + (t1609 + t1609 * 4) + (t1609 + t1609 * 4 + (t1609 + t1609 * 4)))) * 1 + 0x30) + (gmem<uint32_t>(gmem<uint32_t>(t1610) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1610) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1610) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1610), 0x210, 0x152, gmem<uint32_t>(gmem<uint32_t>(t1610) + (t1609 + t1609 * 4 + (t1609 + t1609 * 4) + (t1609 + t1609 * 4 + (t1609 + t1609 * 4)) + (t1609 + t1609 * 4 + (t1609 + t1609 * 4) + (t1609 + t1609 * 4 + (t1609 + t1609 * 4)))) * 1 + 0x18), gmem<uint32_t>(gmem<uint32_t>(t1610) + (t1609 + t1609 * 4 + (t1609 + t1609 * 4) + (t1609 + t1609 * 4 + (t1609 + t1609 * 4)) + (t1609 + t1609 * 4 + (t1609 + t1609 * 4) + (t1609 + t1609 * 4 + (t1609 + t1609 * 4)))) * 1 + 0x10), t1611, 0, 0);
    }
    t1613 = field<uint32_t>(esp_unk, 0xbc);
    field<uint32_t>(esp_unk, 0x10) = (uint8_t)(field<uint32_t>(esp_unk, 0xbc) >> 0x10);
    _fp0 = field<uint32_t>(esp_unk, 0x10);
    field<uint32_t>(esp_unk, 0x10) = (uint8_t)(t1613 >> 8);
    field<uint32_t>(esp_unk, 0x18) = _fp0;
    _fp2 = field<uint32_t>(esp_unk, 0x10);
    gmem<uint32_t>(esp_after_call0 + -4 + 0x14) = (uint8_t)t1613;
    gmem<uint32_t>(esp_after_call0 + -12 + 0x28) = _fp2;
    _fp3 = gmem<uint32_t>(esp_after_call0 + -12 + 0x1C);
    gmem<uint32_t>(esp_after_call0 + -16 + 0x20) = t1613 >> 0x18;
    t1617 = gmem<uint32_t>(esp_after_call0 + -16 + field<uint32_t>(self, 0x44) * 4 + 0x54);
    gmem<uint32_t>(esp_after_call0 + -24 + 0x38) = _fp3;
    _fp4 = gmem<uint32_t>(esp_after_call0 + -28 + 0x2C);
    gmem<uint32_t>(esp_after_call0 + -32 + 0x44) = _fp1;
    WideCharToMultiByte(t1617, 0, 0, gmem<uint32_t>(esp_after_call0 + -16 + field<uint32_t>(self, 0x44) * 4 + 0x54), 0xFFFFFFFF, esp_after_call0 + -12 + 0x164, 0x100, 0, 0);
    t1619 = gmem<uint32_t>(esp_after_call466 + 0x1C);
    gmem<uint32_t>(esp_after_call466 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call466 + 0x18);
    t1622 = gmem<uint32_t>(esp_after_call466 - 0x10 + 0x30);
    gmem<uint32_t>(esp_after_call466 - 0x10 + 0x4) = t1619;
    t1623 = gmem<uint32_t>(esp_after_call466 - 0x10 + 0x34);
    gmem<uint32_t>(esp_after_call466 - 0x10 + 0x8) = t1622;
    gmem<uint32_t>(esp_after_call466 - 0x10 + 0xC) = t1623;
    sub_00849910(0x152, esp_after_call466 + -4 + 0x16C, 0);
    if (field<uint32_t>(self, 0x44) == 0) goto L_00816EF8;
    if (field<uint8_t>(field<uint32_t>(esp_unk, 0x2c), 0x196) == 0) {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t1625 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x62;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t1625) + 0xF80), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1625) + 0xF80) + (gmem<uint32_t>(gmem<uint32_t>(t1625) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1625) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1625) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1625), 0x250, 0x152, gmem<uint32_t>(gmem<uint32_t>(t1625) + 0xF68), gmem<uint32_t>(gmem<uint32_t>(t1625) + 0xF60), 0xFFFF0000, 0, 0);
        }
        sub_00421770(0xFFFF0000);
        t1629 = gmem<uint32_t>(esp_after_call469 + 0x1C);
        gmem<uint32_t>(esp_after_call469 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call469 + 0x18);
        t1630 = gmem<uint32_t>(esp_after_call469 - 0x10 + 0x30);
        gmem<uint32_t>(esp_after_call469 - 0x10 + 0x4) = t1629;
        t1631 = gmem<uint32_t>(esp_after_call469 - 0x10 + 0x34);
        gmem<uint32_t>(esp_after_call469 - 0x10 + 0x8) = t1630;
        gmem<uint32_t>(esp_after_call469 - 0x10 + 0xC) = t1631;
        sub_00849910(0x152, 0xA0ECBC, 0);
    }
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_00816F64;
    if ((int32_t)gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x48) * 4 + 0x3C) >= 0) {
        t1633 = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x48) * 4 + 0x3C);
        t1634 = field<uint32_t>(edi_unk, 0x94);
        t1635 = field<uint32_t>(esp_unk, 0xc0);
        field<uint32_t>(edi_unk, 0x4) = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x48) * 4 + 0x3C);
        sub_004B9240(gmem<uint32_t>(t1634), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1634) + (t1633 + t1633 * 4 + (t1633 + t1633 * 4) + (t1633 + t1633 * 4 + (t1633 + t1633 * 4)) + (t1633 + t1633 * 4 + (t1633 + t1633 * 4) + (t1633 + t1633 * 4 + (t1633 + t1633 * 4)))) * 1 + 0x30) + (gmem<uint32_t>(gmem<uint32_t>(t1634) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1634) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1634) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1634), 0x210, 0x16C, gmem<uint32_t>(gmem<uint32_t>(t1634) + (t1633 + t1633 * 4 + (t1633 + t1633 * 4) + (t1633 + t1633 * 4 + (t1633 + t1633 * 4)) + (t1633 + t1633 * 4 + (t1633 + t1633 * 4) + (t1633 + t1633 * 4 + (t1633 + t1633 * 4)))) * 1 + 0x18), gmem<uint32_t>(gmem<uint32_t>(t1634) + (t1633 + t1633 * 4 + (t1633 + t1633 * 4) + (t1633 + t1633 * 4 + (t1633 + t1633 * 4)) + (t1633 + t1633 * 4 + (t1633 + t1633 * 4) + (t1633 + t1633 * 4 + (t1633 + t1633 * 4)))) * 1 + 0x10), t1635, 0, 0);
    }
    t1637 = field<uint32_t>(esp_unk, 0xc0);
    field<uint32_t>(esp_unk, 0x10) = (uint8_t)(field<uint32_t>(esp_unk, 0xc0) >> 0x10);
    _fp0 = field<uint32_t>(esp_unk, 0x10);
    field<uint32_t>(esp_unk, 0x10) = (uint8_t)(t1637 >> 8);
    field<uint32_t>(esp_unk, 0x18) = _fp0;
    _fp2 = field<uint32_t>(esp_unk, 0x10);
    gmem<uint32_t>(esp_after_call0 + -4 + 0x14) = (uint8_t)t1637;
    gmem<uint32_t>(esp_after_call0 + -12 + 0x28) = _fp2;
    _fp3 = gmem<uint32_t>(esp_after_call0 + -12 + 0x1C);
    gmem<uint32_t>(esp_after_call0 + -16 + 0x20) = t1637 >> 0x18;
    t1641 = gmem<uint32_t>(esp_after_call0 + -16 + field<uint32_t>(self, 0x48) * 4 + 0x54);
    gmem<uint32_t>(esp_after_call0 + -24 + 0x38) = _fp3;
    _fp4 = gmem<uint32_t>(esp_after_call0 + -28 + 0x2C);
    gmem<uint32_t>(esp_after_call0 + -32 + 0x44) = _fp1;
    WideCharToMultiByte(t1641, 0, 0, gmem<uint32_t>(esp_after_call0 + -16 + field<uint32_t>(self, 0x48) * 4 + 0x54), 0xFFFFFFFF, esp_after_call0 + -12 + 0x164, 0x100, 0, 0);
    t1643 = gmem<uint32_t>(esp_after_call472 + 0x1C);
    gmem<uint32_t>(esp_after_call472 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call472 + 0x18);
    t1646 = gmem<uint32_t>(esp_after_call472 - 0x10 + 0x30);
    gmem<uint32_t>(esp_after_call472 - 0x10 + 0x4) = t1643;
    t1647 = gmem<uint32_t>(esp_after_call472 - 0x10 + 0x34);
    gmem<uint32_t>(esp_after_call472 - 0x10 + 0x8) = t1646;
    gmem<uint32_t>(esp_after_call472 - 0x10 + 0xC) = t1647;
    sub_00849910(0x16C, esp_after_call472 + -4 + 0x16C, 0);
    L_00817023:;
    if (g_00EAEC58 == 0) goto L_008171A3;
    if (g_00EAEC58 == 3) {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t1649 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t1649) + 0x530), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1649) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t1649) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1649) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1649) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1649), 0x163, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t1649) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t1649) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0081725B;
        field<uint32_t>(edi_unk, 0x4) = 0x21;
        L_008170DA:;
    } else {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t1652 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t1652) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t1652) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1652) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1652) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1652), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1652) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t1652) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1652) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1652) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1652), 0x145, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t1652) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t1652) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0081725B;
        field<uint32_t>(edi_unk, 0x4) = 0x21;
        goto L_008170DA;
        L_008171A3:;
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t1655 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t1655) + 0x530), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t1655) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t1655) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t1655) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t1655) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t1655), 0x190, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t1655) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t1655) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0081725B;
        field<uint32_t>(edi_unk, 0x4) = 0x21;
    }
    sub_004B9240(edi_unk);
    L_0081725B:;
    t1661 = field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80);
    field<uint32_t>(esp_unk, 0x38) = field<uint8_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(esp_unk, 0x2c), 0x190), 0x34), 0x18);
    t1662 = field<uint32_t>(self, 0x8);
    field<uint8_t>(esp_unk, 0x17) = 0;
    field<uint8_t>(esp_unk, 0x37) = 0;
    field<uint32_t>(esp_unk, 0x10) = t1661;
    if ((int32_t)t1662 > 0x14) {
        if (_n % _d == 0) goto L_008172B1;
    }
    if ((uint8_t)ecx_unk == 0) {
        L_008172B1:;
        field<uint8_t>(esp_unk, 0x17) = 1;
    } else {
        if ((int32_t)field<uint32_t>(self, 0xc) > 0x14) {
            _n = (field<uint32_t>(self, 0xc) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(self, 0xc);
            if (_n % _d == 0) goto L_008172D8;
        }
        if ((uint8_t)ecx_unk == 0) goto L_008172E8;
        L_008172D8:;
        field<uint8_t>(esp_unk, 0x37) = 1;
    }
    field<uint32_t>(self, 0x68) = _fp0;
    _fp1 = field<uint32_t>(self, 0x6c);
    field<uint32_t>(self, 0x70) = _fp1;
    L_008172E8:;
    if (field<uint8_t>(self, 0x18) != 0) goto L_0081743D;
    if (field<uint8_t>(esp_unk, 0x17) == 0) goto L_0081732E;
    if (gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x20) == 1) {
        ++gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x38);
        if (gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x38) < gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x50)) goto L_0081732E;
        gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x38) = 0;
        goto L_0081732E;
    }
    --field<uint32_t>(self, 0x10);
    if ((int32_t)gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x20) < 0) {
        field<uint32_t>(self, 0x10) = 5;
    }
    if (field<uint8_t>(esp_unk, 0x37) == 0) goto L_00817368;
    if (gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x20) == 1) {
        --gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x38);
        if (gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x38) >= 0) goto L_00817368;
        gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x38) = gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x50) - 1;
        goto L_00817368;
    }
    t1670 = field<uint32_t>(self, 0x10) + 1;
    ++field<uint32_t>(self, 0x10);
    if (t1670 >= 6) {
        field<uint32_t>(self, 0x10) = 0;
    }
    if ((field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0x10) == 0) goto L_0081743D;
    if (field<uint32_t>(self, 0x10) != 5) goto L_0081738D;
    if (g_00EAD0C8 != 0) {
        sub_00806BD0(self);
    }
    if (gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x20) != 1) goto L_008173D2;
    if (gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x38) == 0) {
        if (field<uint32_t>(self, 0x10) == 1) {
            field<uint8_t>(field<uint32_t>(esp_unk, 0x2c), 0x194) = 0;
        }
        if (field<uint32_t>(self, 0x10) == 2) {
            field<uint8_t>(ecx_unk, 0x195) = 0;
        }
        if (field<uint32_t>(self, 0x10) == 3) {
            field<uint8_t>(ecx_unk, 0x196) = 0;
        }
        if (field<uint32_t>(self, 0x10) != 4) goto L_008173D6;
        field<uint8_t>(ecx_unk, 0x197) = 0;
        goto L_008173D6;
    }
    L_008173D6:;
    ++gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x20);
    if (gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x20) >= 2) {
        if (field<uint32_t>(self, 0x10) == 0) {
            t1676 = field<uint32_t>(self, 0x38);
            field<uint32_t>(esp_unk, 0x10) = field<uint32_t>(self, 0x38);
            field<uint32_t>(esp_unk, 0x30) = 3;
            field<uint32_t>(esp_unk, 0x4c) = 0;
            if ((int32_t)t1676 > 0) goto L_00817414;
            L_00817414:;
            if ((int32_t)gmem<uint32_t>(ecx_unk) <= 3) goto L_0081741D;
            L_0081741D:;
            field<uint32_t>(field<uint32_t>(eax_unk, 0x34), 0x70) = gmem<uint32_t>(ecx_unk);
            field<uint32_t>(self, 0x74) = 0;
            field<uint32_t>(self, 0x78) = 0;
        }
        gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x20) = 0;
        sub_00817520();
    }
    if (field<uint8_t>(self, 0x18) == 1) {
        sub_00421770(0xFFFF0000);
        t1683 = gmem<uint32_t>(esp_after_call480 + 0x54);
        gmem<uint32_t>(esp_after_call480 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call480 + 0x50);
        t1685 = gmem<uint32_t>(esp_after_call480 - 0x10 + 0x68);
        gmem<uint32_t>(esp_after_call480 - 0x10 + 0x4) = t1683;
        t1686 = gmem<uint32_t>(esp_after_call480 - 0x10 + 0x6C);
        gmem<uint32_t>(esp_after_call480 - 0x10 + 0x8) = t1685;
        gmem<uint32_t>(esp_after_call480 - 0x10 + 0xC) = t1686;
        if (gmem<uint32_t>(esp_after_call480 - 0x10 + 0x48) == 1) {
        }
        sub_00849910(0x2BE);
        sub_00421770(0xFFFF0000);
        t1690 = gmem<uint32_t>(esp_after_call482 + 0x54);
        gmem<uint32_t>(esp_after_call482 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call482 + 0x50);
        t1692 = gmem<uint32_t>(esp_after_call482 - 0x10 + 0x68);
        gmem<uint32_t>(esp_after_call482 - 0x10 + 0x4) = t1690;
        t1693 = gmem<uint32_t>(esp_after_call482 - 0x10 + 0x6C);
        gmem<uint32_t>(esp_after_call482 - 0x10 + 0x8) = t1692;
        gmem<uint32_t>(esp_after_call482 - 0x10 + 0xC) = t1693;
        sub_00849910(0x2D8, 0xA0ED40, 0);
        ++field<uint32_t>(self, 0x1c);
    }
    if ((int32_t)field<uint32_t>(self, 0x1c) > 0x258) {
        exit(0);
    }
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x35c) ^ esp_after_call0 + 12);
    L_00815235:;
    L_0081577F:;
    L_00815971:;
    L_00815BCB:;
    L_00815D1E:;
    L_00815E4D:;
    L_00815F8B:;
    L_00816078:;
    L_008160EA:;
    L_00816156:;
    L_00816287:;
    L_008162F3:;
    L_00816365:;
    L_0081644A:;
    L_008165C7:;
    L_00816633:;
    L_0081678D:;
    L_008168CB:;
    L_008169A9:;
    L_00816B26:;
    L_00816B92:;
    L_00816D0F:;
    L_00816D7B:;
    L_00816EF8:;
    L_00816F64:;
    L_0081732E:;
    L_00817368:;
    L_0081738D:;
    L_008173D2:;
    L_0081743D:;
    L_008174F8:;
}
// 0x00817510 - clTestModeMenuGame__vslot3_00A0FE0C
// @lift 00817510
// @this ecx
// @branches 0
// @indirect 0
// @calls 00817520
uint32_t clTestModeMenuGame__vslot3_00A0FE0C(uint32_t self, uint32_t in_edi)
{
    return sub_00817520(self, in_edi);
}
// 0x00817520 - helper_clTestModeMenuGame_00817520
// @lift 00817520
// @this ecx
// @branches 11
// @indirect 0
// @calls 0071C070, 00600F20
uint32_t helper_clTestModeMenuGame_00817520(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0)
{
    uint32_t t65;
    uint32_t eax_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t71;
    uint32_t t72;
    uint32_t t74;
    uint32_t t75;
    uint32_t t77;
    uint32_t t78;
    uint32_t t80;
    uint32_t t83;
    uint32_t v_m18;
    uint32_t v_mC;
    uint32_t v_m14;
    uint32_t v_m10;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)a1;
    (void)a0;
    v_m18 = g_00EC2A08;
    t65 = field<uint32_t>(in_edi, 0x38);
    v_mC = field<uint32_t>(in_edi, 0x38);
    v_m14 = 3;
    v_m10 = 0;
    if ((int32_t)t65 > 0) goto L_00817552;
    L_00817552:;
    if (gmem<uint32_t>(eax_unk) <= 3) goto L_0081755A;
    L_0081755A:;
    field<uint32_t>(field<uint32_t>(esi_unk, 0x34), 0x70) = gmem<uint32_t>(eax_unk);
    g_00A7AF18 = field<uint32_t>(field<uint32_t>(esi_unk, 0x34), 0x70);
    if (field<uint32_t>(in_edi, 0x10) == 0) {
        sub_0071C070();
    }
    t71 = eax_unk & 0xFFFFFF00 | field<uint8_t>(in_edi, 0x3c) & 0xFF;
    field<uint8_t>(ebp_unk, 0xffffffff) = (uint8_t)(eax_unk & 0xFFFFFF00 | field<uint8_t>(in_edi, 0x3c) & 0xFF);
    field<uint8_t>(ebp_unk, 0xfffffffd) = (uint8_t)(ecx_unk & 0xFFFFFF00 | 1);
    field<uint8_t>(ebp_unk, 0xfffffffe) = 0;
    if ((uint8_t)t71 > 0) goto L_0081758F;
    L_0081758F:;
    if (gmem<uint8_t>(eax_unk) <= (uint8_t)(ecx_unk & 0xFFFFFF00 | 1)) goto L_00817596;
    L_00817596:;
    t72 = eax_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF;
    field<uint8_t>(field<uint32_t>(esi_unk, 0x34), 0x19) = (uint8_t)(eax_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF);
    t74 = t72 & 0xFFFFFF00 | field<uint8_t>(in_edi, 0x40) & 0xFF;
    field<uint8_t>(ebp_unk, 0xfffffffd) = (uint8_t)(t72 & 0xFFFFFF00 | field<uint8_t>(in_edi, 0x40) & 0xFF);
    field<uint8_t>(ebp_unk, 0xffffffff) = (uint8_t)(ecx_unk & 0xFFFFFF00 | 1);
    field<uint8_t>(ebp_unk, 0xfffffffe) = 0;
    if ((uint8_t)t74 > 0) goto L_008175B4;
    L_008175B4:;
    if (gmem<uint8_t>(eax_unk) <= (uint8_t)(ecx_unk & 0xFFFFFF00 | 1)) goto L_008175BB;
    L_008175BB:;
    t75 = eax_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF;
    field<uint8_t>(field<uint32_t>(esi_unk, 0x34), 0x1a) = (uint8_t)(eax_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF);
    t77 = t75 & 0xFFFFFF00 | field<uint8_t>(in_edi, 0x44) & 0xFF;
    field<uint8_t>(ebp_unk, 0xfffffffd) = (uint8_t)(t75 & 0xFFFFFF00 | field<uint8_t>(in_edi, 0x44) & 0xFF);
    field<uint8_t>(ebp_unk, 0xffffffff) = (uint8_t)(ecx_unk & 0xFFFFFF00 | 1);
    field<uint8_t>(ebp_unk, 0xfffffffe) = 0;
    if ((uint8_t)t77 > 0) goto L_008175D9;
    L_008175D9:;
    if (gmem<uint8_t>(eax_unk) <= (uint8_t)(ecx_unk & 0xFFFFFF00 | 1)) goto L_008175E0;
    L_008175E0:;
    t78 = eax_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF;
    field<uint8_t>(field<uint32_t>(esi_unk, 0x34), 0x1b) = (uint8_t)(eax_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF);
    t80 = t78 & 0xFFFFFF00 | field<uint8_t>(in_edi, 0x48) & 0xFF;
    field<uint8_t>(ebp_unk, 0xfffffffd) = (uint8_t)(t78 & 0xFFFFFF00 | field<uint8_t>(in_edi, 0x48) & 0xFF);
    field<uint8_t>(ebp_unk, 0xffffffff) = (uint8_t)(ecx_unk & 0xFFFFFF00 | 1);
    field<uint8_t>(ebp_unk, 0xfffffffe) = 0;
    if ((uint8_t)t80 > 0) goto L_008175FE;
    L_008175FE:;
    if (gmem<uint8_t>(eax_unk) <= (uint8_t)(ecx_unk & 0xFFFFFF00 | 1)) goto L_00817605;
    L_00817605:;
    t83 = field<uint32_t>(ebp_unk, 0xffffffec);
    field<uint8_t>(field<uint32_t>(esi_unk, 0x34), 0x1c) = (uint8_t)(eax_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF);
    return sub_00600F20(field<uint32_t>(t83, 0x190) + 0x30);
}
// 0x0082D830 - clTestModeMenuGame__vtable_init_0082D830
// @lift 0082D830
// @branches 2
// @indirect 0
// @calls 00830CA0, 008071F0, 00806B50
uint32_t sub_0082D830(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r10;
    uint32_t esi_unk = guest_undefined();
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    r10 = sub_00830CA0(0x7C, in_esi);
    if (r10 != 0) {
        sub_008071F0(guest_undefined(), in_edi);
        esi_unk = 0xA0FE0C;
        field<uint32_t>(esi_unk, 0x68) = _fp0;
        field<uint32_t>(esi_unk, 0x6c) = _fp1;
        field<uint32_t>(esi_unk, 0x70) = _fp1;
        if (g_00EAD0C8 != 0) {
            sub_00806B50(esi_unk);
        }
    }
    return 0;
}
// 0x008499E0 - helper_clTestModeMenuGame_008499E0
// @lift 008499E0
// @this ecx
// @branches 0
// @indirect 0
// @calls 00849910, 008C68A1
uint32_t helper_clTestModeMenuGame_008499E0(uint32_t self, uint32_t in_esi, uint32_t a8, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_after_call4 = guest_undefined();
    uint32_t v_m8;
    (void)self;
    (void)a8;
    (void)a0;
    v_m8 = g_00A57ABC ^ frame;
    WideCharToMultiByte(frame - 0x104, 0, 0, a2, 0xFFFFFFFF, frame - 0x104, 0x100, 0, 0, in_esi);
    gmem<uint32_t>(esp_after_call4 - 0xFFFFFFF0) = a3;
    gmem<uint32_t>(esp_after_call4 - 0x10 + 0x4) = a4;
    gmem<uint32_t>(esp_after_call4 - 0x10 + 0x8) = a5;
    gmem<uint32_t>(esp_after_call4 - 0x10 + 0xC) = a6;
    sub_00849910(a1, frame - 0x104, 0);
    return sub_008C68A1(g_00A57ABC);
}
    }
}
#include "mkdx/ui/clTestModeMenuTask.h"
