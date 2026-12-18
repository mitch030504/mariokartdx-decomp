// ---------------------------------------------------------------------------
// constants.h - read-only guest data read by this batch, named by VA.
//
// The interpreter folded each read to its exact value from the PE
// bytes. The value is kept here, once, and the sources reference the
// name so the guest address stays traceable.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

namespace mkdx {
namespace glue {

inline constexpr double g_00946774 = 0.0; // 0x00946774 f32
inline constexpr double g_0094677C = 3.0; // 0x0094677C f32
inline constexpr double g_00946780 = 2.0; // 0x00946780 f32
inline constexpr double g_00946784 = 0.4000000059604645; // 0x00946784 f32
inline constexpr double g_00948D5C = 1.5; // 0x00948D5C f32
inline constexpr double g_0098BCD8 = 0.30000001192092896; // 0x0098BCD8 f32
inline constexpr double g_0098BE38 = 5.0; // 0x0098BE38 f32
inline constexpr double g_0098CF10 = 30.0; // 0x0098CF10 f32
inline constexpr double g_0098FE1C = 300.0; // 0x0098FE1C f32
inline constexpr double g_00990428 = 7.5; // 0x00990428 f32
inline constexpr double g_00990F70 = 20.0; // 0x00990F70 f32
inline constexpr double g_00990F8C = 9.0; // 0x00990F8C f32
inline constexpr double g_009915B4 = 0.800000011920929; // 0x009915B4 f32
inline constexpr double g_00991618 = 120.0; // 0x00991618 f32
inline constexpr double g_00992264 = 6.0; // 0x00992264 f32
inline constexpr double g_00992304 = 200.0; // 0x00992304 f32
inline constexpr double g_00992374 = 60.0; // 0x00992374 f32
inline constexpr double g_00992668 = -1.0; // 0x00992668 f32
inline constexpr double g_00992688 = 1.2000000476837158; // 0x00992688 f32
inline constexpr double g_00992698 = 3000.0; // 0x00992698 f32
inline constexpr double g_009926E4 = 4.0; // 0x009926E4 f32
inline constexpr double g_0099318C = 0.20000000298023224; // 0x0099318C f32
inline constexpr double g_00996E80 = 180.0; // 0x00996E80 f32
inline constexpr double g_0099A710 = 0.01666666753590107; // 0x0099A710 f32
inline constexpr double g_009F5F20 = 0.029999999329447746; // 0x009F5F20 f32
inline constexpr double g_00A17688 = 4294967296.0; // 0x00A17688 f32
inline constexpr double g_00A17690 = -32768.0; // 0x00A17690 f32
inline constexpr double g_00A17694 = 32767.0; // 0x00A17694 f32
inline constexpr double g_00A176A0 = 0.0; // 0x00A176A0 f64
inline constexpr double g_00A176C0 = 10000.0; // 0x00A176C0 f64
inline constexpr double g_00A176D0 = 1.0; // 0x00A176D0 f64
inline constexpr double g_00A176D8 = 3.0; // 0x00A176D8 f64
inline constexpr double g_00A176E0 = 2.0; // 0x00A176E0 f64
inline constexpr double g_00A17724 = 1200.0; // 0x00A17724 f32
inline constexpr double g_00A17730 = 3.1415927410125732; // 0x00A17730 f64
inline constexpr double g_00A17738 = 60.0; // 0x00A17738 f64
inline constexpr double g_00A17740 = 0.10000000149011612; // 0x00A17740 f64
inline constexpr double g_00A17748 = 30.0; // 0x00A17748 f64
inline constexpr double g_00A17750 = 0.029999999329447746; // 0x00A17750 f64
inline constexpr double g_00A17758 = 4400.0; // 0x00A17758 f32
inline constexpr double g_00A17774 = 0.8999999761581421; // 0x00A17774 f32
inline constexpr double g_00A17788 = 15.0; // 0x00A17788 f32
inline constexpr double g_00A177A0 = -0.0; // 0x00A177A0 f32
inline constexpr double g_00A177CC = 0.75; // 0x00A177CC f32
inline constexpr double g_00A177D0 = -1000.0; // 0x00A177D0 f32
inline constexpr double g_00A177D8 = 0.5; // 0x00A177D8 f64
inline constexpr double g_00A177E0 = 10.0; // 0x00A177E0 f64
inline constexpr double g_00A177F0 = 0.30000001192092896; // 0x00A177F0 f64
inline constexpr double g_00A177F8 = 0.019999999552965164; // 0x00A177F8 f64
inline constexpr double g_00A17808 = 900.0; // 0x00A17808 f64
inline constexpr double g_00A17830 = 4294967295.0; // 0x00A17830 f64
inline constexpr double g_00A17838 = 4294967296.0; // 0x00A17838 f64
inline constexpr double g_00A17840 = 120.0; // 0x00A17840 f64
inline constexpr double g_00A17858 = 12.0; // 0x00A17858 f64
inline constexpr double g_00A17860 = 32.0; // 0x00A17860 f64
inline constexpr double g_00A17868 = -1.0; // 0x00A17868 f64
inline constexpr double g_00A17888 = 50.0; // 0x00A17888 f64
inline constexpr double g_00A17890 = 6.2831854820251465; // 0x00A17890 f64
inline constexpr double g_00A178B0 = -0.6000000238418579; // 0x00A178B0 f32
inline constexpr double g_00A178D0 = 100.0; // 0x00A178D0 f64
inline constexpr double g_00A178D8 = 9.0; // 0x00A178D8 f64
inline constexpr double g_00A178E8 = 0.125; // 0x00A178E8 f64
inline constexpr double g_00A178F0 = 360.0; // 0x00A178F0 f64
inline constexpr double g_00A17908 = 0.01745329238474369; // 0x00A17908 f64
inline constexpr double g_00A17910 = 20.0; // 0x00A17910 f64
inline constexpr double g_00A17928 = 16.0; // 0x00A17928 f64
inline constexpr double g_00A17950 = 2147483647.0; // 0x00A17950 f64
inline constexpr double g_00A17958 = -2147483648.0; // 0x00A17958 f64
inline constexpr double g_00A17990 = 0.4000000059604645; // 0x00A17990 f64
inline constexpr double g_00A179A8 = 0.8999999761581421; // 0x00A179A8 f64
inline constexpr double g_00A179B0 = 1000.0; // 0x00A179B0 f64
inline constexpr double g_00A179D0 = 0.0625; // 0x00A179D0 f64
inline constexpr double g_00A179D8 = 4.656612873077393e-10; // 0x00A179D8 f64
inline constexpr double g_00A17A28 = 90.0; // 0x00A17A28 f64
inline constexpr double g_00A17A50 = 0.800000011920929; // 0x00A17A50 f64
inline constexpr double g_00A17A58 = 3600.0; // 0x00A17A58 f64
inline constexpr double g_00A17A68 = 15.0; // 0x00A17A68 f64
inline constexpr double g_00A17A98 = 1.100000023841858; // 0x00A17A98 f64
inline constexpr double g_00A17AC0 = 180.0; // 0x00A17AC0 f64
inline constexpr double g_00A17AC8 = 1.5; // 0x00A17AC8 f64
inline constexpr double g_00A17AD0 = 9.800000190734863; // 0x00A17AD0 f64
inline constexpr double g_00A17AE8 = 0.6000000238418579; // 0x00A17AE8 f64
inline constexpr double g_00A17AF0 = 280.0; // 0x00A17AF0 f32
inline constexpr double g_00A17AF4 = 9000.0; // 0x00A17AF4 f32
inline constexpr double g_00A17AF8 = 7000.0; // 0x00A17AF8 f32
inline constexpr double g_00A17AFC = -40.0; // 0x00A17AFC f32
inline constexpr double g_00A17B00 = 0.9998629689216614; // 0x00A17B00 f32
inline constexpr double g_00A17B04 = 0.6283185482025146; // 0x00A17B04 f32
inline constexpr double g_00A17B08 = 9.800000190734863; // 0x00A17B08 f32
inline constexpr double g_00A17B0C = 29.400001525878906; // 0x00A17B0C f32
inline constexpr double g_00A17B10 = 98.0; // 0x00A17B10 f32
inline constexpr double g_00A17C50 = 0.949999988079071; // 0x00A17C50 f64
inline constexpr double g_00A17C60 = 5.0; // 0x00A17C60 f64
inline constexpr double g_00A17C80 = 13.0; // 0x00A17C80 f64
inline constexpr double g_00A17CB0 = 112.5; // 0x00A17CB0 f64
inline constexpr double g_00A17CD0 = 25.0; // 0x00A17CD0 f64
inline constexpr double g_00A17CD8 = 0.009999999776482582; // 0x00A17CD8 f64
inline constexpr double g_00A17D04 = 1.100000023841858; // 0x00A17D04 f32
inline constexpr double g_00A17D50 = 36.0; // 0x00A17D50 f64
inline constexpr double g_00A17D58 = 0.125; // 0x00A17D58 f32
inline constexpr double g_00A17D60 = 0.3333333432674408; // 0x00A17D60 f64
inline constexpr double g_00A17D70 = 1000000.0; // 0x00A17D70 f32
inline constexpr double g_00A17D80 = 0.10000002384185791; // 0x00A17D80 f64
inline constexpr double g_00A17DF8 = 0.9800000190734863; // 0x00A17DF8 f64
inline constexpr double g_00A17E10 = 9.999999747378752e-05; // 0x00A17E10 f64
inline constexpr double g_00A17E60 = 7.0; // 0x00A17E60 f64
inline constexpr double g_00A17E78 = 31.0; // 0x00A17E78 f64
inline constexpr double g_00A17E90 = 7200.0; // 0x00A17E90 f64
inline constexpr double g_00A17EB8 = 0.9700000286102295; // 0x00A17EB8 f64
inline constexpr double g_00A17EF8 = 23.0; // 0x00A17EF8 f32
inline constexpr double g_00A17EFC = 4.000003814697266; // 0x00A17EFC f32
inline constexpr double g_00A17F00 = 0.004999999888241291; // 0x00A17F00 f64
inline constexpr double g_00A17F18 = 0.054999999701976776; // 0x00A17F18 f64
inline constexpr double g_00A17F38 = -1000.0; // 0x00A17F38 f64
inline constexpr double g_00A17F70 = 0.5235987901687622; // 0x00A17F70 f64
inline constexpr double g_00A17F78 = -0.6981317400932312; // 0x00A17F78 f64
inline constexpr double g_00A17FC4 = -0.125; // 0x00A17FC4 f32
inline constexpr double g_00A17FD0 = 0.39269909262657166; // 0x00A17FD0 f64
inline constexpr double g_00A17FF0 = 0.10471975803375244; // 0x00A17FF0 f32
inline constexpr double g_00A18008 = 0.9200000166893005; // 0x00A18008 f64
inline constexpr double g_00A18010 = -0.4000000059604645; // 0x00A18010 f64
inline constexpr double g_00A18048 = 99.0; // 0x00A18048 f64
inline constexpr double g_00A18070 = 8.0; // 0x00A18070 f64
inline constexpr double g_00A18090 = 6.0; // 0x00A18090 f64
inline constexpr double g_00A180C0 = 0.75; // 0x00A180C0 f64
inline constexpr double g_00A180C8 = 0.09799999743700027; // 0x00A180C8 f64
inline constexpr double g_00A182B0 = -2500.0; // 0x00A182B0 f32
inline constexpr double g_00A182B4 = -4435.0; // 0x00A182B4 f32
inline constexpr double g_00A182B8 = 4200.0; // 0x00A182B8 f32
inline constexpr double g_00A182F8 = 0.008726646192371845; // 0x00A182F8 f64
inline constexpr double g_00A18300 = -0.10471975803375244; // 0x00A18300 f32
inline constexpr double g_00A18304 = -10.0; // 0x00A18304 f32
inline constexpr double g_00A18308 = 0.3490658700466156; // 0x00A18308 f64
inline constexpr double g_00A18310 = 0.07999999821186066; // 0x00A18310 f64
inline constexpr double g_00A18318 = 216000.0; // 0x00A18318 f64
inline constexpr double g_00A18320 = 0.03490658476948738; // 0x00A18320 f64
inline constexpr double g_00A18328 = 0.6499999761581421; // 0x00A18328 f64
inline constexpr double g_00A18338 = 0.06544984877109528; // 0x00A18338 f64
inline constexpr double g_00A18688 = 0.49000000953674316; // 0x00A18688 f64
inline constexpr double g_00A18690 = 1.7999999523162842; // 0x00A18690 f64
inline constexpr double g_00A187C4 = 1.0271261930465698; // 0x00A187C4 f32
inline constexpr double g_00A18808 = 0.01515151560306549; // 0x00A18808 f32
inline constexpr double g_00A18810 = 4.5; // 0x00A18810 f64
inline constexpr double g_00A18818 = 11.0; // 0x00A18818 f64

} // namespace glue
} // namespace mkdx
