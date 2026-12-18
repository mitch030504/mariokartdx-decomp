// ---------------------------------------------------------------------------
// externals.h - guest functions called by this batch but reconstructed in
// another batch. Declared at the ABI boundary: the guest calling
// convention is flattened and the argument list is not established here.
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#pragma once
#include "mkdx/runtime/model.h"
namespace mkdx {
    namespace runtime {
uint32_t _CxxThrowException(...); // imported guest function
uint32_t _Getdays(...); // imported guest function
uint32_t _Getmonths(...); // imported guest function
uint32_t _Gettnames(...); // imported guest function
uint32_t _Strftime(...); // imported guest function
uint32_t _XcptFilter(...); // imported guest function
uint32_t __CxxFrameHandler3(...); // imported guest function
uint32_t ___lc_codepage_func(...); // imported guest function
uint32_t ___lc_collate_cp_func(...); // imported guest function
uint32_t ___lc_handle_func(...); // imported guest function
uint32_t ___mb_cur_max_func(...); // imported guest function
uint32_t ___mb_cur_max_l_func(...); // imported guest function
uint32_t __crtCompareStringA(...); // imported guest function
uint32_t __crtCompareStringW(...); // imported guest function
uint32_t __crtLCMapStringA(...); // imported guest function
uint32_t __crtLCMapStringW(...); // imported guest function
uint32_t __dllonexit(...); // imported guest function
uint32_t __iob_func(...); // imported guest function
uint32_t __pctype_func(...); // imported guest function
uint32_t __uncaught_exception(...); // imported guest function
uint32_t _amsg_exit(...); // imported guest function
uint32_t _calloc_crt(...); // imported guest function
uint32_t _close(...); // imported guest function
uint32_t _controlfp_s(...); // imported guest function
uint32_t _create_locale(...); // imported guest function
uint32_t _crt_debugger_hook(...); // imported guest function
uint32_t _errno(...); // imported guest function
uint32_t _except_handler4_common(...); // imported guest function
uint32_t _free_locale(...); // imported guest function
uint32_t _fsopen(...); // imported guest function
uint32_t _initterm(...); // imported guest function
uint32_t _initterm_e(...); // imported guest function
uint32_t _invoke_watson(...); // imported guest function
uint32_t _lock(...); // imported guest function
uint32_t _malloc_crt(...); // imported guest function
uint32_t _open(...); // imported guest function
uint32_t _purecall(...); // imported guest function
uint32_t _realloc_crt(...); // imported guest function
uint32_t _ui64toa_s(...); // imported guest function
uint32_t _unlock(...); // imported guest function
uint32_t _write(...); // imported guest function
uint32_t abort(...); // imported guest function
uint32_t fclose(...); // imported guest function
uint32_t fpu_set_cw(...); // imported guest function
uint32_t free(...); // imported guest function
uint32_t fseek(...); // imported guest function
uint32_t guest_memcpy(...); // imported guest function
uint32_t imp__0bad_cast_std_QAE_ABV01_Z_15fc(...); // imported guest function
uint32_t imp__0bad_cast_std_QAE_PBD_Z_7070(...); // imported guest function
uint32_t imp__0exception_std_QAE_ABQBDH_Z_96a8(...); // imported guest function
uint32_t imp__0exception_std_QAE_ABQBD_Z_5767(...); // imported guest function
uint32_t imp__0exception_std_QAE_ABV01_Z_14a9(...); // imported guest function
uint32_t imp__1bad_cast_std_UAE_XZ_0965(...); // imported guest function
uint32_t imp__1exception_std_UAE_XZ_975c(...); // imported guest function
uint32_t imp_terminate_YAXXZ_e577(...); // imported guest function
uint32_t imp_type_info_dtor_internal_method_type_info_QAEXXZ_4d90(...); // imported guest function
uint32_t imp_what_exception_std_UBEPBDXZ_2214(...); // imported guest function
uint32_t islower(...); // imported guest function
uint32_t isspace(...); // imported guest function
uint32_t isupper(...); // imported guest function
uint32_t ldexp(...); // imported guest function
uint32_t localeconv(...); // imported guest function
uint32_t memchr(...); // imported guest function
uint32_t memcmp(...); // imported guest function
uint32_t memcpy(...); // imported guest function
uint32_t memcpy_s(...); // imported guest function
uint32_t memmove(...); // imported guest function
uint32_t memmove_s(...); // imported guest function
uint32_t memset(...); // imported guest function
uint32_t rand_s(...); // imported guest function
uint32_t setlocale(...); // imported guest function
uint32_t sprintf_s(...); // imported guest function
uint32_t strcmp(...); // imported guest function
uint32_t strcspn(...); // imported guest function
uint32_t strerror(...); // imported guest function
uint32_t strlen(...); // imported guest function
uint32_t strtod(...); // imported guest function
uint32_t sub_00401360(...); // 0x00401360
uint32_t sub_00401F80(...); // 0x00401F80
uint32_t sub_00402000(...); // 0x00402000
uint32_t sub_00402100(...); // 0x00402100
uint32_t sub_004021D0(...); // 0x004021D0
uint32_t sub_00402240(...); // 0x00402240
uint32_t sub_00402360(...); // 0x00402360
uint32_t sub_004023E0(...); // 0x004023E0
uint32_t sub_00402CD0(...); // 0x00402CD0
uint32_t sub_00402DE0(...); // 0x00402DE0
uint32_t sub_004033F0(...); // 0x004033F0
uint32_t sub_00403420(...); // 0x00403420
uint32_t sub_00403470(...); // 0x00403470
uint32_t sub_00403670(...); // 0x00403670
uint32_t sub_004036E0(...); // 0x004036E0
uint32_t sub_004037F0(...); // 0x004037F0
uint32_t sub_00403860(...); // 0x00403860
uint32_t sub_004039F0(...); // 0x004039F0
uint32_t sub_00403AB0(...); // 0x00403AB0
uint32_t sub_00403BA0(...); // 0x00403BA0
uint32_t sub_00403C60(...); // 0x00403C60
uint32_t sub_00403F20(...); // 0x00403F20
uint32_t sub_00403FC0(...); // 0x00403FC0
uint32_t sub_00404020(...); // 0x00404020
uint32_t sub_00404160(...); // 0x00404160
uint32_t sub_00404270(...); // 0x00404270
uint32_t sub_00404460(...); // 0x00404460
uint32_t sub_004044C0(...); // 0x004044C0
uint32_t sub_004045C0(...); // 0x004045C0
uint32_t sub_00404672(...); // 0x00404672
uint32_t sub_00404690(...); // 0x00404690
uint32_t sub_00404710(...); // 0x00404710
uint32_t sub_00404740(...); // 0x00404740
uint32_t sub_004047D0(...); // 0x004047D0
uint32_t sub_004049ED(...); // 0x004049ED
uint32_t sub_00404A90(...); // 0x00404A90
uint32_t sub_00404AE0(...); // 0x00404AE0
uint32_t sub_00404BA0(...); // 0x00404BA0
uint32_t sub_00404CA0(...); // 0x00404CA0
uint32_t sub_00404CE0(...); // 0x00404CE0
uint32_t sub_00405100(...); // 0x00405100
uint32_t sub_00405600(...); // 0x00405600
uint32_t sub_00405660(...); // 0x00405660
uint32_t sub_004056C0(...); // 0x004056C0
uint32_t sub_00405C70(...); // 0x00405C70
uint32_t sub_00405EF0(...); // 0x00405EF0
uint32_t sub_0040FAD0(...); // 0x0040FAD0
uint32_t sub_0040FB00(...); // 0x0040FB00
uint32_t sub_0040FB20(...); // 0x0040FB20
uint32_t sub_0040FBB0(...); // 0x0040FBB0
uint32_t sub_0040FDF7(...); // 0x0040FDF7
uint32_t sub_0040FF00(...); // 0x0040FF00
uint32_t sub_0040FFC0(...); // 0x0040FFC0
uint32_t sub_00411C30(...); // 0x00411C30
uint32_t sub_00411FD0(...); // 0x00411FD0
uint32_t sub_00412250(...); // 0x00412250
uint32_t sub_00414090(...); // 0x00414090
uint32_t sub_004146B0(...); // 0x004146B0
uint32_t sub_004147C0(...); // 0x004147C0
uint32_t sub_004147E0(...); // 0x004147E0
uint32_t sub_004148F0(...); // 0x004148F0
uint32_t sub_004153F0(...); // 0x004153F0
uint32_t sub_00415430(...); // 0x00415430
uint32_t sub_00415470(...); // 0x00415470
uint32_t sub_0041DFC0(...); // 0x0041DFC0
uint32_t sub_00427780(...); // 0x00427780
uint32_t sub_00427820(...); // 0x00427820
uint32_t sub_00428320(...); // 0x00428320
uint32_t sub_00428400(...); // 0x00428400
uint32_t sub_00428480(...); // 0x00428480
uint32_t sub_0042873A(...); // 0x0042873A
uint32_t sub_004287A0(...); // 0x004287A0
uint32_t sub_00428800(...); // 0x00428800
uint32_t sub_00428880(...); // 0x00428880
uint32_t sub_00428980(...); // 0x00428980
uint32_t sub_00428A20(...); // 0x00428A20
uint32_t sub_00428B60(...); // 0x00428B60
uint32_t sub_00428D70(...); // 0x00428D70
uint32_t sub_00428DB0(...); // 0x00428DB0
uint32_t sub_00428E10(...); // 0x00428E10
uint32_t sub_00428F40(...); // 0x00428F40
uint32_t sub_00429020(...); // 0x00429020
uint32_t sub_00429070(...); // 0x00429070
uint32_t sub_00429300(...); // 0x00429300
uint32_t sub_004293B5(...); // 0x004293B5
uint32_t sub_004293E0(...); // 0x004293E0
uint32_t sub_00429430(...); // 0x00429430
uint32_t sub_004294B9(...); // 0x004294B9
uint32_t sub_00429510(...); // 0x00429510
uint32_t sub_004295A0(...); // 0x004295A0
uint32_t sub_004295F0(...); // 0x004295F0
uint32_t sub_00429670(...); // 0x00429670
uint32_t sub_00429700(...); // 0x00429700
uint32_t sub_00429740(...); // 0x00429740
uint32_t sub_00429780(...); // 0x00429780
uint32_t sub_00429940(...); // 0x00429940
uint32_t sub_00429A40(...); // 0x00429A40
uint32_t sub_00429A60(...); // 0x00429A60
uint32_t sub_00429B10(...); // 0x00429B10
uint32_t sub_00429BC0(...); // 0x00429BC0
uint32_t sub_00429BF0(...); // 0x00429BF0
uint32_t sub_00429D30(...); // 0x00429D30
uint32_t sub_00429DB0(...); // 0x00429DB0
uint32_t sub_0042A0C0(...); // 0x0042A0C0
uint32_t sub_0042A0D0(...); // 0x0042A0D0
uint32_t sub_0042A3B0(...); // 0x0042A3B0
uint32_t sub_0042AAA0(...); // 0x0042AAA0
uint32_t sub_0042AB20(...); // 0x0042AB20
uint32_t sub_0042B3F0(...); // 0x0042B3F0
uint32_t sub_0042B4B0(...); // 0x0042B4B0
uint32_t sub_0042BAF0(...); // 0x0042BAF0
uint32_t sub_0042BBD0(...); // 0x0042BBD0
uint32_t sub_0042BCD0(...); // 0x0042BCD0
uint32_t sub_0042BDE0(...); // 0x0042BDE0
uint32_t sub_0042BFD0(...); // 0x0042BFD0
uint32_t sub_0042C210(...); // 0x0042C210
uint32_t sub_0042C280(...); // 0x0042C280
uint32_t sub_0042D290(...); // 0x0042D290
uint32_t sub_0042F9F0(...); // 0x0042F9F0
uint32_t sub_0042FA60(...); // 0x0042FA60
uint32_t sub_0042FAB0(...); // 0x0042FAB0
uint32_t sub_0042FAF0(...); // 0x0042FAF0
uint32_t sub_0042FB90(...); // 0x0042FB90
uint32_t sub_00431990(...); // 0x00431990
uint32_t sub_00433AC0(...); // 0x00433AC0
uint32_t sub_00433B30(...); // 0x00433B30
uint32_t sub_00433E10(...); // 0x00433E10
uint32_t sub_00433F80(...); // 0x00433F80
uint32_t sub_004601E0(...); // 0x004601E0
uint32_t sub_004607B0(...); // 0x004607B0
uint32_t sub_00460BD0(...); // 0x00460BD0
uint32_t sub_00460FC0(...); // 0x00460FC0
uint32_t sub_00461020(...); // 0x00461020
uint32_t sub_00461080(...); // 0x00461080
uint32_t sub_004611E0(...); // 0x004611E0
uint32_t sub_00461390(...); // 0x00461390
uint32_t sub_00462A90(...); // 0x00462A90
uint32_t sub_00462AF0(...); // 0x00462AF0
uint32_t sub_00462E60(...); // 0x00462E60
uint32_t sub_00467C30(...); // 0x00467C30
uint32_t sub_00468520(...); // 0x00468520
uint32_t sub_004696C0(...); // 0x004696C0
uint32_t sub_00469800(...); // 0x00469800
uint32_t sub_00469B00(...); // 0x00469B00
uint32_t sub_00469B70(...); // 0x00469B70
uint32_t sub_00469C50(...); // 0x00469C50
uint32_t sub_00469D70(...); // 0x00469D70
uint32_t sub_0046A0A0(...); // 0x0046A0A0
uint32_t sub_0046A1D0(...); // 0x0046A1D0
uint32_t sub_0046A4D0(...); // 0x0046A4D0
uint32_t sub_0046B398(...); // 0x0046B398
uint32_t sub_0046B410(...); // 0x0046B410
uint32_t sub_0046B490(...); // 0x0046B490
uint32_t sub_0046B51C(...); // 0x0046B51C
uint32_t sub_0046B530(...); // 0x0046B530
uint32_t sub_0046B5A0(...); // 0x0046B5A0
uint32_t sub_0046BA10(...); // 0x0046BA10
uint32_t sub_0046C410(...); // 0x0046C410
uint32_t sub_00471760(...); // 0x00471760
uint32_t sub_00474F90(...); // 0x00474F90
uint32_t sub_004750C0(...); // 0x004750C0
uint32_t sub_0047B1E0(...); // 0x0047B1E0
uint32_t sub_0047B310(...); // 0x0047B310
uint32_t sub_0047B370(...); // 0x0047B370
uint32_t sub_0047B450(...); // 0x0047B450
uint32_t sub_0047B6B0(...); // 0x0047B6B0
uint32_t sub_0047BCE0(...); // 0x0047BCE0
uint32_t sub_0047BD90(...); // 0x0047BD90
uint32_t sub_0047BDD0(...); // 0x0047BDD0
uint32_t sub_0047C060(...); // 0x0047C060
uint32_t sub_0047C210(...); // 0x0047C210
uint32_t sub_0047C4E0(...); // 0x0047C4E0
uint32_t sub_0047C5C0(...); // 0x0047C5C0
uint32_t sub_0047C6B0(...); // 0x0047C6B0
uint32_t sub_0047C7C0(...); // 0x0047C7C0
uint32_t sub_0047C880(...); // 0x0047C880
uint32_t sub_0047C930(...); // 0x0047C930
uint32_t sub_0047CA10(...); // 0x0047CA10
uint32_t sub_0047CA40(...); // 0x0047CA40
uint32_t sub_0047CB20(...); // 0x0047CB20
uint32_t sub_0047CB60(...); // 0x0047CB60
uint32_t sub_0047CBC0(...); // 0x0047CBC0
uint32_t sub_0047CC5C(...); // 0x0047CC5C
uint32_t sub_0047D450(...); // 0x0047D450
uint32_t sub_0048111E(...); // 0x0048111E
uint32_t sub_00482D30(...); // 0x00482D30
uint32_t sub_00483110(...); // 0x00483110
uint32_t sub_004831F0(...); // 0x004831F0
uint32_t sub_00483320(...); // 0x00483320
uint32_t sub_00484360(...); // 0x00484360
uint32_t sub_00484AB0(...); // 0x00484AB0
uint32_t sub_00485DD0(...); // 0x00485DD0
uint32_t sub_00485E10(...); // 0x00485E10
uint32_t sub_00486450(...); // 0x00486450
uint32_t sub_0048A8F0(...); // 0x0048A8F0
uint32_t sub_0048A980(...); // 0x0048A980
uint32_t sub_0048A9A0(...); // 0x0048A9A0
uint32_t sub_0048B1F0(...); // 0x0048B1F0
uint32_t sub_0048B4B0(...); // 0x0048B4B0
uint32_t sub_004956F0(...); // 0x004956F0
uint32_t sub_004958F0(...); // 0x004958F0
uint32_t sub_00495970(...); // 0x00495970
uint32_t sub_00495BB0(...); // 0x00495BB0
uint32_t sub_00495C50(...); // 0x00495C50
uint32_t sub_00495E30(...); // 0x00495E30
uint32_t sub_004966C0(...); // 0x004966C0
uint32_t sub_00496700(...); // 0x00496700
uint32_t sub_004967A0(...); // 0x004967A0
uint32_t sub_00496BB0(...); // 0x00496BB0
uint32_t sub_004B5B00(...); // 0x004B5B00
uint32_t sub_004B5CD0(...); // 0x004B5CD0
uint32_t sub_004B5D40(...); // 0x004B5D40
uint32_t sub_004B5D70(...); // 0x004B5D70
uint32_t sub_004B5F60(...); // 0x004B5F60
uint32_t sub_004B6000(...); // 0x004B6000
uint32_t sub_004B6080(...); // 0x004B6080
uint32_t sub_004B61E0(...); // 0x004B61E0
uint32_t sub_004B6740(...); // 0x004B6740
uint32_t sub_004B6817(...); // 0x004B6817
uint32_t sub_004B6819(...); // 0x004B6819
uint32_t sub_004B6870(...); // 0x004B6870
uint32_t sub_004B75D0(...); // 0x004B75D0
uint32_t sub_004B7DD0(...); // 0x004B7DD0
uint32_t sub_004B8000(...); // 0x004B8000
uint32_t sub_004B86A0(...); // 0x004B86A0
uint32_t sub_004B9DF0(...); // 0x004B9DF0
uint32_t sub_004BA303(...); // 0x004BA303
uint32_t sub_004BA600(...); // 0x004BA600
uint32_t sub_004BAB10(...); // 0x004BAB10
uint32_t sub_004BABA0(...); // 0x004BABA0
uint32_t sub_004BAFC0(...); // 0x004BAFC0
uint32_t sub_004BB880(...); // 0x004BB880
uint32_t sub_004BCF90(...); // 0x004BCF90
uint32_t sub_004BD000(...); // 0x004BD000
uint32_t sub_004BD220(...); // 0x004BD220
uint32_t sub_004BD310(...); // 0x004BD310
uint32_t sub_004BD630(...); // 0x004BD630
uint32_t sub_004BD720(...); // 0x004BD720
uint32_t sub_004BD7BD(...); // 0x004BD7BD
uint32_t sub_004BDA20(...); // 0x004BDA20
uint32_t sub_004BDE10(...); // 0x004BDE10
uint32_t sub_004BDE50(...); // 0x004BDE50
uint32_t sub_004C1AE0(...); // 0x004C1AE0
uint32_t sub_004DEC10(...); // 0x004DEC10
uint32_t sub_005054C0(...); // 0x005054C0
uint32_t sub_0050A340(...); // 0x0050A340
uint32_t sub_0050F1C0(...); // 0x0050F1C0
uint32_t sub_005E1FD0(...); // 0x005E1FD0
uint32_t sub_005E2420(...); // 0x005E2420
uint32_t sub_005E3860(...); // 0x005E3860
uint32_t sub_005E3880(...); // 0x005E3880
uint32_t sub_005E3A80(...); // 0x005E3A80
uint32_t sub_005E3E60(...); // 0x005E3E60
uint32_t sub_005E49C0(...); // 0x005E49C0
uint32_t sub_005E5CB0(...); // 0x005E5CB0
uint32_t sub_005E5D70(...); // 0x005E5D70
uint32_t sub_005E6E60(...); // 0x005E6E60
uint32_t sub_005E7200(...); // 0x005E7200
uint32_t sub_005E7590(...); // 0x005E7590
uint32_t sub_005E7690(...); // 0x005E7690
uint32_t sub_005F43E0(...); // 0x005F43E0
uint32_t sub_005F4440(...); // 0x005F4440
uint32_t sub_005F4C20(...); // 0x005F4C20
uint32_t sub_005F9C70(...); // 0x005F9C70
uint32_t sub_005F9CC0(...); // 0x005F9CC0
uint32_t sub_005FDEA0(...); // 0x005FDEA0
uint32_t sub_005FDEE0(...); // 0x005FDEE0
uint32_t sub_005FDFA0(...); // 0x005FDFA0
uint32_t sub_005FE020(...); // 0x005FE020
uint32_t sub_005FF330(...); // 0x005FF330
uint32_t sub_005FF400(...); // 0x005FF400
uint32_t sub_005FF4C0(...); // 0x005FF4C0
uint32_t sub_005FF6E0(...); // 0x005FF6E0
uint32_t sub_005FF790(...); // 0x005FF790
uint32_t sub_005FF800(...); // 0x005FF800
uint32_t sub_005FFCB0(...); // 0x005FFCB0
uint32_t sub_006041A0(...); // 0x006041A0
uint32_t sub_006049F0(...); // 0x006049F0
uint32_t sub_00604AD0(...); // 0x00604AD0
uint32_t sub_00604AF0(...); // 0x00604AF0
uint32_t sub_00605250(...); // 0x00605250
uint32_t sub_006053C4(...); // 0x006053C4
uint32_t sub_00605465(...); // 0x00605465
uint32_t sub_00605570(...); // 0x00605570
uint32_t sub_00605710(...); // 0x00605710
uint32_t sub_00605750(...); // 0x00605750
uint32_t sub_00606870(...); // 0x00606870
uint32_t sub_006068A0(...); // 0x006068A0
uint32_t sub_00606A80(...); // 0x00606A80
uint32_t sub_00606C50(...); // 0x00606C50
uint32_t sub_00606DB0(...); // 0x00606DB0
uint32_t sub_00606F29(...); // 0x00606F29
uint32_t sub_00607A30(...); // 0x00607A30
uint32_t sub_006086C0(...); // 0x006086C0
uint32_t sub_006088C0(...); // 0x006088C0
uint32_t sub_006095C0(...); // 0x006095C0
uint32_t sub_006098E0(...); // 0x006098E0
uint32_t sub_0060D900(...); // 0x0060D900
uint32_t sub_00611570(...); // 0x00611570
uint32_t sub_00611760(...); // 0x00611760
uint32_t sub_00612420(...); // 0x00612420
uint32_t sub_00613330(...); // 0x00613330
uint32_t sub_0061A600(...); // 0x0061A600
uint32_t sub_0061AD30(...); // 0x0061AD30
uint32_t sub_0061B040(...); // 0x0061B040
uint32_t sub_0061B0A0(...); // 0x0061B0A0
uint32_t sub_0061B100(...); // 0x0061B100
uint32_t sub_0061B280(...); // 0x0061B280
uint32_t sub_0061B750(...); // 0x0061B750
uint32_t sub_0061F960(...); // 0x0061F960
uint32_t sub_00625D90(...); // 0x00625D90
uint32_t sub_00625E90(...); // 0x00625E90
uint32_t sub_00627460(...); // 0x00627460
uint32_t sub_006363D0(...); // 0x006363D0
uint32_t sub_0063D3CF(...); // 0x0063D3CF
uint32_t sub_0063D47B(...); // 0x0063D47B
uint32_t sub_0063D505(...); // 0x0063D505
uint32_t sub_006416E0(...); // 0x006416E0
uint32_t sub_00641850(...); // 0x00641850
uint32_t sub_00641D90(...); // 0x00641D90
uint32_t sub_0064B040(...); // 0x0064B040
uint32_t sub_0064DEC0(...); // 0x0064DEC0
uint32_t sub_0064F6B6(...); // 0x0064F6B6
uint32_t sub_00652A33(...); // 0x00652A33
uint32_t sub_00658DE0(...); // 0x00658DE0
uint32_t sub_00660EC5(...); // 0x00660EC5
uint32_t sub_00660F25(...); // 0x00660F25
uint32_t sub_00660F2C(...); // 0x00660F2C
uint32_t sub_00660F8B(...); // 0x00660F8B
uint32_t sub_00660FAB(...); // 0x00660FAB
uint32_t sub_00660FD0(...); // 0x00660FD0
uint32_t sub_006649D0(...); // 0x006649D0
uint32_t sub_00676030(...); // 0x00676030
uint32_t sub_00676090(...); // 0x00676090
uint32_t sub_00676430(...); // 0x00676430
uint32_t sub_006785C0(...); // 0x006785C0
uint32_t sub_00687D80(...); // 0x00687D80
uint32_t sub_00687D84(...); // 0x00687D84
uint32_t sub_0068C940(...); // 0x0068C940
uint32_t sub_0068CC30(...); // 0x0068CC30
uint32_t sub_00691F10(...); // 0x00691F10
uint32_t sub_00692C00(...); // 0x00692C00
uint32_t sub_006954C0(...); // 0x006954C0
uint32_t sub_00695560(...); // 0x00695560
uint32_t sub_00697780(...); // 0x00697780
uint32_t sub_0069ACD0(...); // 0x0069ACD0
uint32_t sub_0069CE80(...); // 0x0069CE80
uint32_t sub_0069E490(...); // 0x0069E490
uint32_t sub_0069EDC0(...); // 0x0069EDC0
uint32_t sub_0069F8D0(...); // 0x0069F8D0
uint32_t sub_0069F9E0(...); // 0x0069F9E0
uint32_t sub_0069FA10(...); // 0x0069FA10
uint32_t sub_0069FA70(...); // 0x0069FA70
uint32_t sub_0069FAC0(...); // 0x0069FAC0
uint32_t sub_0069FB20(...); // 0x0069FB20
uint32_t sub_0069FB80(...); // 0x0069FB80
uint32_t sub_0069FBC0(...); // 0x0069FBC0
uint32_t sub_0069FCA0(...); // 0x0069FCA0
uint32_t sub_0069FE40(...); // 0x0069FE40
uint32_t sub_006A04F0(...); // 0x006A04F0
uint32_t sub_006A0610(...); // 0x006A0610
uint32_t sub_006A06E0(...); // 0x006A06E0
uint32_t sub_006A0740(...); // 0x006A0740
uint32_t sub_006A0860(...); // 0x006A0860
uint32_t sub_006A0980(...); // 0x006A0980
uint32_t sub_006A0AA0(...); // 0x006A0AA0
uint32_t sub_006A0CB0(...); // 0x006A0CB0
uint32_t sub_006A0CD0(...); // 0x006A0CD0
uint32_t sub_006A4730(...); // 0x006A4730
uint32_t sub_006ABF50(...); // 0x006ABF50
uint32_t sub_006B3080(...); // 0x006B3080
uint32_t sub_006B3820(...); // 0x006B3820
uint32_t sub_006CB250(...); // 0x006CB250
uint32_t sub_006D1370(...); // 0x006D1370
uint32_t sub_006D2890(...); // 0x006D2890
uint32_t sub_006D32A0(...); // 0x006D32A0
uint32_t sub_006D6A00(...); // 0x006D6A00
uint32_t sub_006D7CB0(...); // 0x006D7CB0
uint32_t sub_006D9910(...); // 0x006D9910
uint32_t sub_006D9D60(...); // 0x006D9D60
uint32_t sub_006D9DC0(...); // 0x006D9DC0
uint32_t sub_006DA0D0(...); // 0x006DA0D0
uint32_t sub_006DA510(...); // 0x006DA510
uint32_t sub_006DADF0(...); // 0x006DADF0
uint32_t sub_006DB1C0(...); // 0x006DB1C0
uint32_t sub_006DB590(...); // 0x006DB590
uint32_t sub_006DB810(...); // 0x006DB810
uint32_t sub_006DC130(...); // 0x006DC130
uint32_t sub_006DC2D0(...); // 0x006DC2D0
uint32_t sub_006DD340(...); // 0x006DD340
uint32_t sub_006DD3B0(...); // 0x006DD3B0
uint32_t sub_006DD520(...); // 0x006DD520
uint32_t sub_006DDA80(...); // 0x006DDA80
uint32_t sub_006DE0C0(...); // 0x006DE0C0
uint32_t sub_006DE410(...); // 0x006DE410
uint32_t sub_006DEE80(...); // 0x006DEE80
uint32_t sub_006E0000(...); // 0x006E0000
uint32_t sub_006E08D0(...); // 0x006E08D0
uint32_t sub_006E1400(...); // 0x006E1400
uint32_t sub_006E17B0(...); // 0x006E17B0
uint32_t sub_006E1990(...); // 0x006E1990
uint32_t sub_006E1D50(...); // 0x006E1D50
uint32_t sub_006E1EF0(...); // 0x006E1EF0
uint32_t sub_006E2380(...); // 0x006E2380
uint32_t sub_006E2B70(...); // 0x006E2B70
uint32_t sub_006E37F0(...); // 0x006E37F0
uint32_t sub_006E3BB0(...); // 0x006E3BB0
uint32_t sub_006E3DC0(...); // 0x006E3DC0
uint32_t sub_006E41F0(...); // 0x006E41F0
uint32_t sub_006E5E00(...); // 0x006E5E00
uint32_t sub_006E67D0(...); // 0x006E67D0
uint32_t sub_006E7E50(...); // 0x006E7E50
uint32_t sub_006E8320(...); // 0x006E8320
uint32_t sub_006E8770(...); // 0x006E8770
uint32_t sub_006E9E90(...); // 0x006E9E90
uint32_t sub_006EA3C0(...); // 0x006EA3C0
uint32_t sub_006EAE50(...); // 0x006EAE50
uint32_t sub_006EB780(...); // 0x006EB780
uint32_t sub_006EB900(...); // 0x006EB900
uint32_t sub_006EC490(...); // 0x006EC490
uint32_t sub_006ECB30(...); // 0x006ECB30
uint32_t sub_006ED2C0(...); // 0x006ED2C0
uint32_t sub_006ED3E0(...); // 0x006ED3E0
uint32_t sub_006EE970(...); // 0x006EE970
uint32_t sub_006EEB00(...); // 0x006EEB00
uint32_t sub_006EF510(...); // 0x006EF510
uint32_t sub_006F01B0(...); // 0x006F01B0
uint32_t sub_006F1180(...); // 0x006F1180
uint32_t sub_006F1280(...); // 0x006F1280
uint32_t sub_006F1BF0(...); // 0x006F1BF0
uint32_t sub_006F2210(...); // 0x006F2210
uint32_t sub_006F3030(...); // 0x006F3030
uint32_t sub_006F3340(...); // 0x006F3340
uint32_t sub_006F4680(...); // 0x006F4680
uint32_t sub_006F7345(...); // 0x006F7345
uint32_t sub_006FA910(...); // 0x006FA910
uint32_t sub_006FD9F0(...); // 0x006FD9F0
uint32_t sub_006FDB50(...); // 0x006FDB50
uint32_t sub_00701A60(...); // 0x00701A60
uint32_t sub_00701CE0(...); // 0x00701CE0
uint32_t sub_00705080(...); // 0x00705080
uint32_t sub_00706B10(...); // 0x00706B10
uint32_t sub_00707380(...); // 0x00707380
uint32_t sub_00712320(...); // 0x00712320
uint32_t sub_007125A0(...); // 0x007125A0
uint32_t sub_00712600(...); // 0x00712600
uint32_t sub_007131D0(...); // 0x007131D0
uint32_t sub_007132A0(...); // 0x007132A0
uint32_t sub_007165E0(...); // 0x007165E0
uint32_t sub_00716D00(...); // 0x00716D00
uint32_t sub_00718BE0(...); // 0x00718BE0
uint32_t sub_0071B090(...); // 0x0071B090
uint32_t sub_0071BD1B(...); // 0x0071BD1B
uint32_t sub_0071BE49(...); // 0x0071BE49
uint32_t sub_0071BE7C(...); // 0x0071BE7C
uint32_t sub_0071C0D0(...); // 0x0071C0D0
uint32_t sub_0071D760(...); // 0x0071D760
uint32_t sub_0071FB40(...); // 0x0071FB40
uint32_t sub_00720340(...); // 0x00720340
uint32_t sub_00724180(...); // 0x00724180
uint32_t sub_00724210(...); // 0x00724210
uint32_t sub_00724240(...); // 0x00724240
uint32_t sub_0072E9A0(...); // 0x0072E9A0
uint32_t sub_0072F1C0(...); // 0x0072F1C0
uint32_t sub_0072F6B0(...); // 0x0072F6B0
uint32_t sub_0073A400(...); // 0x0073A400
uint32_t sub_00744D30(...); // 0x00744D30
uint32_t sub_00744F00(...); // 0x00744F00
uint32_t sub_00746EA0(...); // 0x00746EA0
uint32_t sub_00747760(...); // 0x00747760
uint32_t sub_0074CB10(...); // 0x0074CB10
uint32_t sub_0074D3B2(...); // 0x0074D3B2
uint32_t sub_0074EBB0(...); // 0x0074EBB0
uint32_t sub_0074F210(...); // 0x0074F210
uint32_t sub_0074F790(...); // 0x0074F790
uint32_t sub_0074FC60(...); // 0x0074FC60
uint32_t sub_00755D60(...); // 0x00755D60
uint32_t sub_00755D80(...); // 0x00755D80
uint32_t sub_00758920(...); // 0x00758920
uint32_t sub_0075E470(...); // 0x0075E470
uint32_t sub_00762830(...); // 0x00762830
uint32_t sub_00765B00(...); // 0x00765B00
uint32_t sub_0076A420(...); // 0x0076A420
uint32_t sub_0076A540(...); // 0x0076A540
uint32_t sub_0076A6F0(...); // 0x0076A6F0
uint32_t sub_0076B2C0(...); // 0x0076B2C0
uint32_t sub_0076EEE0(...); // 0x0076EEE0
uint32_t sub_0076F900(...); // 0x0076F900
uint32_t sub_007702E0(...); // 0x007702E0
uint32_t sub_00770770(...); // 0x00770770
uint32_t sub_00770970(...); // 0x00770970
uint32_t sub_007722D0(...); // 0x007722D0
uint32_t sub_00772920(...); // 0x00772920
uint32_t sub_00772970(...); // 0x00772970
uint32_t sub_00772A50(...); // 0x00772A50
uint32_t sub_00773320(...); // 0x00773320
uint32_t sub_00773940(...); // 0x00773940
uint32_t sub_00774910(...); // 0x00774910
uint32_t sub_00785740(...); // 0x00785740
uint32_t sub_00786F30(...); // 0x00786F30
uint32_t sub_00796CA0(...); // 0x00796CA0
uint32_t sub_0079A6A0(...); // 0x0079A6A0
uint32_t sub_0079A6F0(...); // 0x0079A6F0
uint32_t sub_0079A7D0(...); // 0x0079A7D0
uint32_t sub_0079A890(...); // 0x0079A890
uint32_t sub_0079A8F0(...); // 0x0079A8F0
uint32_t sub_007AFAF0(...); // 0x007AFAF0
uint32_t sub_007B5690(...); // 0x007B5690
uint32_t sub_007B56C0(...); // 0x007B56C0
uint32_t sub_007B62C0(...); // 0x007B62C0
uint32_t sub_007B65C0(...); // 0x007B65C0
uint32_t sub_007B8240(...); // 0x007B8240
uint32_t sub_007BF870(...); // 0x007BF870
uint32_t sub_007C0D10(...); // 0x007C0D10
uint32_t sub_007C18E0(...); // 0x007C18E0
uint32_t sub_007C8415(...); // 0x007C8415
uint32_t sub_007C8493(...); // 0x007C8493
uint32_t sub_007C8567(...); // 0x007C8567
uint32_t sub_007C8580(...); // 0x007C8580
uint32_t sub_007CE190(...); // 0x007CE190
uint32_t sub_007CE8F0(...); // 0x007CE8F0
uint32_t sub_007D58F0(...); // 0x007D58F0
uint32_t sub_007D5930(...); // 0x007D5930
uint32_t sub_007D5970(...); // 0x007D5970
uint32_t sub_007D8720(...); // 0x007D8720
uint32_t sub_007E8F40(...); // 0x007E8F40
uint32_t sub_007F0980(...); // 0x007F0980
uint32_t sub_007F0D00(...); // 0x007F0D00
uint32_t sub_007F1340(...); // 0x007F1340
uint32_t sub_007F1400(...); // 0x007F1400
uint32_t sub_007F1680(...); // 0x007F1680
uint32_t sub_007F9E30(...); // 0x007F9E30
uint32_t sub_007FB820(...); // 0x007FB820
uint32_t sub_007FC220(...); // 0x007FC220
uint32_t sub_007FC410(...); // 0x007FC410
uint32_t sub_007FC470(...); // 0x007FC470
uint32_t sub_007FFCE0(...); // 0x007FFCE0
uint32_t sub_00800750(...); // 0x00800750
uint32_t sub_008010F0(...); // 0x008010F0
uint32_t sub_00803280(...); // 0x00803280
uint32_t sub_008043E0(...); // 0x008043E0
uint32_t sub_00805840(...); // 0x00805840
uint32_t sub_00805B90(...); // 0x00805B90
uint32_t sub_00805D30(...); // 0x00805D30
uint32_t sub_00805F20(...); // 0x00805F20
uint32_t sub_00805FF0(...); // 0x00805FF0
uint32_t sub_00806010(...); // 0x00806010
uint32_t sub_008060B0(...); // 0x008060B0
uint32_t sub_00806BD0(...); // 0x00806BD0
uint32_t sub_008076FA(...); // 0x008076FA
uint32_t sub_00807BF0(...); // 0x00807BF0
uint32_t sub_008143E2(...); // 0x008143E2
uint32_t sub_0082FEE5(...); // 0x0082FEE5
uint32_t sub_0082FEE6(...); // 0x0082FEE6
uint32_t sub_00830CA0(...); // 0x00830CA0
uint32_t sub_00830D00(...); // 0x00830D00
uint32_t sub_00830D10(...); // 0x00830D10
uint32_t sub_00830D70(...); // 0x00830D70
uint32_t sub_00830E90(...); // 0x00830E90
uint32_t sub_00830F00(...); // 0x00830F00
uint32_t sub_00831230(...); // 0x00831230
uint32_t sub_008314E0(...); // 0x008314E0
uint32_t sub_008337B0(...); // 0x008337B0
uint32_t sub_00834440(...); // 0x00834440
uint32_t sub_00834E00(...); // 0x00834E00
uint32_t sub_00834ED0(...); // 0x00834ED0
uint32_t sub_00835320(...); // 0x00835320
uint32_t sub_00835430(...); // 0x00835430
uint32_t sub_00835480(...); // 0x00835480
uint32_t sub_00835500(...); // 0x00835500
uint32_t sub_00835550(...); // 0x00835550
uint32_t sub_008355A0(...); // 0x008355A0
uint32_t sub_00835760(...); // 0x00835760
uint32_t sub_00835810(...); // 0x00835810
uint32_t sub_008358B0(...); // 0x008358B0
uint32_t sub_00836AD0(...); // 0x00836AD0
uint32_t sub_00836B40(...); // 0x00836B40
uint32_t sub_00838BB0(...); // 0x00838BB0
uint32_t sub_00838BC0(...); // 0x00838BC0
uint32_t sub_00838CC0(...); // 0x00838CC0
uint32_t sub_00839800(...); // 0x00839800
uint32_t sub_008398C0(...); // 0x008398C0
uint32_t sub_0083A210(...); // 0x0083A210
uint32_t sub_0083A390(...); // 0x0083A390
uint32_t sub_0083A410(...); // 0x0083A410
uint32_t sub_0083A490(...); // 0x0083A490
uint32_t sub_0083A550(...); // 0x0083A550
uint32_t sub_0083A610(...); // 0x0083A610
uint32_t sub_0083A690(...); // 0x0083A690
uint32_t sub_0083A910(...); // 0x0083A910
uint32_t sub_0083A950(...); // 0x0083A950
uint32_t sub_0083A990(...); // 0x0083A990
uint32_t sub_0083A9D0(...); // 0x0083A9D0
uint32_t sub_0083AA10(...); // 0x0083AA10
uint32_t sub_0083AC10(...); // 0x0083AC10
uint32_t sub_0083AC50(...); // 0x0083AC50
uint32_t sub_0083AC90(...); // 0x0083AC90
uint32_t sub_0083AE90(...); // 0x0083AE90
uint32_t sub_0083AF10(...); // 0x0083AF10
uint32_t sub_0083AFA0(...); // 0x0083AFA0
uint32_t sub_0083B1A0(...); // 0x0083B1A0
uint32_t sub_0083B290(...); // 0x0083B290
uint32_t sub_0083B370(...); // 0x0083B370
uint32_t sub_0083B5A0(...); // 0x0083B5A0
uint32_t sub_0083B620(...); // 0x0083B620
uint32_t sub_0083B730(...); // 0x0083B730
uint32_t sub_0083B7B0(...); // 0x0083B7B0
uint32_t sub_0083B830(...); // 0x0083B830
uint32_t sub_0083B8B0(...); // 0x0083B8B0
uint32_t sub_0083B930(...); // 0x0083B930
uint32_t sub_0083B9B0(...); // 0x0083B9B0
uint32_t sub_0083BAC0(...); // 0x0083BAC0
uint32_t sub_0083C870(...); // 0x0083C870
uint32_t sub_0083D630(...); // 0x0083D630
uint32_t sub_0083DF20(...); // 0x0083DF20
uint32_t sub_0083ECF0(...); // 0x0083ECF0
uint32_t sub_0083F300(...); // 0x0083F300
uint32_t sub_0083F400(...); // 0x0083F400
uint32_t sub_008443C0(...); // 0x008443C0
uint32_t sub_008456F0(...); // 0x008456F0
uint32_t sub_008458E0(...); // 0x008458E0
uint32_t sub_00846320(...); // 0x00846320
uint32_t sub_00846580(...); // 0x00846580
uint32_t sub_00847640(...); // 0x00847640
uint32_t sub_00847AC0(...); // 0x00847AC0
uint32_t sub_00847CA0(...); // 0x00847CA0
uint32_t sub_00849420(...); // 0x00849420
uint32_t sub_008494D0(...); // 0x008494D0
uint32_t sub_00849560(...); // 0x00849560
uint32_t sub_00849910(...); // 0x00849910
uint32_t sub_00849AB0(...); // 0x00849AB0
uint32_t sub_0084ABA0(...); // 0x0084ABA0
uint32_t sub_0084AD00(...); // 0x0084AD00
uint32_t sub_0084B640(...); // 0x0084B640
uint32_t sub_0084BD70(...); // 0x0084BD70
uint32_t sub_0084BDC0(...); // 0x0084BDC0
uint32_t sub_0084C0D0(...); // 0x0084C0D0
uint32_t sub_0084D1B0(...); // 0x0084D1B0
uint32_t sub_00853790(...); // 0x00853790
uint32_t sub_008544C0(...); // 0x008544C0
uint32_t sub_00854600(...); // 0x00854600
uint32_t sub_00854810(...); // 0x00854810
uint32_t sub_00854AD0(...); // 0x00854AD0
uint32_t sub_00855220(...); // 0x00855220
uint32_t sub_00856EE0(...); // 0x00856EE0
uint32_t sub_00856F60(...); // 0x00856F60
uint32_t sub_00857100(...); // 0x00857100
uint32_t sub_00857340(...); // 0x00857340
uint32_t sub_00857570(...); // 0x00857570
uint32_t sub_00857E90(...); // 0x00857E90
uint32_t sub_008592D0(...); // 0x008592D0
uint32_t sub_00859B30(...); // 0x00859B30
uint32_t sub_0085A6B0(...); // 0x0085A6B0
uint32_t sub_0085BC20(...); // 0x0085BC20
uint32_t sub_0085D960(...); // 0x0085D960
uint32_t sub_00862180(...); // 0x00862180
uint32_t sub_008665C0(...); // 0x008665C0
uint32_t sub_00866620(...); // 0x00866620
uint32_t sub_00866AB0(...); // 0x00866AB0
uint32_t sub_00867A60(...); // 0x00867A60
uint32_t sub_00867BE0(...); // 0x00867BE0
uint32_t sub_00867D60(...); // 0x00867D60
uint32_t sub_00868020(...); // 0x00868020
uint32_t sub_00868070(...); // 0x00868070
uint32_t sub_00868190(...); // 0x00868190
uint32_t sub_00868460(...); // 0x00868460
uint32_t sub_008689F2(...); // 0x008689F2
uint32_t sub_00868B30(...); // 0x00868B30
uint32_t sub_00868CB0(...); // 0x00868CB0
uint32_t sub_00868D60(...); // 0x00868D60
uint32_t sub_008699D0(...); // 0x008699D0
uint32_t sub_00869C80(...); // 0x00869C80
uint32_t sub_0086A710(...); // 0x0086A710
uint32_t sub_0086AD70(...); // 0x0086AD70
uint32_t sub_0086AFB0(...); // 0x0086AFB0
uint32_t sub_0086B040(...); // 0x0086B040
uint32_t sub_0086B120(...); // 0x0086B120
uint32_t sub_0086B340(...); // 0x0086B340
uint32_t sub_0086C7B2(...); // 0x0086C7B2
uint32_t sub_0086CA00(...); // 0x0086CA00
uint32_t sub_0086D1A0(...); // 0x0086D1A0
uint32_t sub_0086DE90(...); // 0x0086DE90
uint32_t sub_0086E010(...); // 0x0086E010
uint32_t sub_0086E070(...); // 0x0086E070
uint32_t sub_0086F490(...); // 0x0086F490
uint32_t sub_0086F620(...); // 0x0086F620
uint32_t sub_0086F710(...); // 0x0086F710
uint32_t sub_0086F8A0(...); // 0x0086F8A0
uint32_t sub_0086FA00(...); // 0x0086FA00
uint32_t sub_0086FC20(...); // 0x0086FC20
uint32_t sub_00870000(...); // 0x00870000
uint32_t sub_008705A0(...); // 0x008705A0
uint32_t sub_00871830(...); // 0x00871830
uint32_t sub_00871DF0(...); // 0x00871DF0
uint32_t sub_00872690(...); // 0x00872690
uint32_t sub_008727F0(...); // 0x008727F0
uint32_t sub_00872850(...); // 0x00872850
uint32_t sub_008728A0(...); // 0x008728A0
uint32_t sub_00873720(...); // 0x00873720
uint32_t sub_008737E0(...); // 0x008737E0
uint32_t sub_008739E0(...); // 0x008739E0
uint32_t sub_00873A20(...); // 0x00873A20
uint32_t sub_0087FDA0(...); // 0x0087FDA0
uint32_t sub_00882EF0(...); // 0x00882EF0
uint32_t sub_00883F10(...); // 0x00883F10
uint32_t sub_008843A0(...); // 0x008843A0
uint32_t sub_00884F90(...); // 0x00884F90
uint32_t sub_00885BA0(...); // 0x00885BA0
uint32_t sub_008869C0(...); // 0x008869C0
uint32_t sub_00886E70(...); // 0x00886E70
uint32_t sub_00887980(...); // 0x00887980
uint32_t sub_00887CB0(...); // 0x00887CB0
uint32_t sub_00888280(...); // 0x00888280
uint32_t sub_00888320(...); // 0x00888320
uint32_t sub_008887B0(...); // 0x008887B0
uint32_t sub_00889A50(...); // 0x00889A50
uint32_t sub_0088D310(...); // 0x0088D310
uint32_t sub_0088D3A0(...); // 0x0088D3A0
uint32_t sub_0088ECC0(...); // 0x0088ECC0
uint32_t sub_0088EE00(...); // 0x0088EE00
uint32_t sub_0088EF30(...); // 0x0088EF30
uint32_t sub_008911B0(...); // 0x008911B0
uint32_t sub_00891470(...); // 0x00891470
uint32_t sub_008915C0(...); // 0x008915C0
uint32_t sub_00893470(...); // 0x00893470
uint32_t sub_00893580(...); // 0x00893580
uint32_t sub_008936A0(...); // 0x008936A0
uint32_t sub_00893740(...); // 0x00893740
uint32_t sub_008937B0(...); // 0x008937B0
uint32_t sub_00893AD0(...); // 0x00893AD0
uint32_t sub_00893D10(...); // 0x00893D10
uint32_t sub_00893DB0(...); // 0x00893DB0
uint32_t sub_00893F40(...); // 0x00893F40
uint32_t sub_008944A0(...); // 0x008944A0
uint32_t sub_00894F70(...); // 0x00894F70
uint32_t sub_00894FB0(...); // 0x00894FB0
uint32_t sub_00895030(...); // 0x00895030
uint32_t sub_008950A0(...); // 0x008950A0
uint32_t sub_008951D0(...); // 0x008951D0
uint32_t sub_00895220(...); // 0x00895220
uint32_t sub_008956B0(...); // 0x008956B0
uint32_t sub_00896D81(...); // 0x00896D81
uint32_t sub_008979FB(...); // 0x008979FB
uint32_t sub_00897F00(...); // 0x00897F00
uint32_t sub_00897FB0(...); // 0x00897FB0
uint32_t sub_008982D0(...); // 0x008982D0
uint32_t sub_0089A230(...); // 0x0089A230
uint32_t sub_0089A2A0(...); // 0x0089A2A0
uint32_t sub_0089A330(...); // 0x0089A330
uint32_t sub_0089A390(...); // 0x0089A390
uint32_t sub_0089E770(...); // 0x0089E770
uint32_t sub_0089E9F0(...); // 0x0089E9F0
uint32_t sub_0089EC20(...); // 0x0089EC20
uint32_t sub_0089EE50(...); // 0x0089EE50
uint32_t sub_0089F000(...); // 0x0089F000
uint32_t sub_0089F240(...); // 0x0089F240
uint32_t sub_008A70E0(...); // 0x008A70E0
uint32_t sub_008A8850(...); // 0x008A8850
uint32_t sub_008A8A50(...); // 0x008A8A50
uint32_t sub_008A8F70(...); // 0x008A8F70
uint32_t sub_008A9050(...); // 0x008A9050
uint32_t sub_008A9840(...); // 0x008A9840
uint32_t sub_008AACD0(...); // 0x008AACD0
uint32_t sub_008ABDE6(...); // 0x008ABDE6
uint32_t sub_008AC390(...); // 0x008AC390
uint32_t sub_008AD580(...); // 0x008AD580
uint32_t sub_008AF960(...); // 0x008AF960
uint32_t sub_008AFBF0(...); // 0x008AFBF0
uint32_t sub_008B2B79(...); // 0x008B2B79
uint32_t sub_008B2BC6(...); // 0x008B2BC6
uint32_t sub_008B2C13(...); // 0x008B2C13
uint32_t sub_008B2DDB(...); // 0x008B2DDB
uint32_t sub_008B2E96(...); // 0x008B2E96
uint32_t sub_008B2F71(...); // 0x008B2F71
uint32_t sub_008B2F99(...); // 0x008B2F99
uint32_t sub_008B2FB0(...); // 0x008B2FB0
uint32_t sub_008B2FCA(...); // 0x008B2FCA
uint32_t sub_008B2FE1(...); // 0x008B2FE1
uint32_t sub_008B2FEA(...); // 0x008B2FEA
uint32_t sub_008B3008(...); // 0x008B3008
uint32_t sub_008B307F(...); // 0x008B307F
uint32_t sub_008B315D(...); // 0x008B315D
uint32_t sub_008B3178(...); // 0x008B3178
uint32_t sub_008B31C5(...); // 0x008B31C5
uint32_t sub_008B34D3(...); // 0x008B34D3
uint32_t sub_008B34F2(...); // 0x008B34F2
uint32_t sub_008B353D(...); // 0x008B353D
uint32_t sub_008B359A(...); // 0x008B359A
uint32_t sub_008B35A5(...); // 0x008B35A5
uint32_t sub_008B3631(...); // 0x008B3631
uint32_t sub_008B3647(...); // 0x008B3647
uint32_t sub_008B3689(...); // 0x008B3689
uint32_t sub_008B3A13(...); // 0x008B3A13
uint32_t sub_008B3AA6(...); // 0x008B3AA6
uint32_t sub_008B5C59(...); // 0x008B5C59
uint32_t sub_008B5C69(...); // 0x008B5C69
uint32_t sub_008B5CF6(...); // 0x008B5CF6
uint32_t sub_008B5F43(...); // 0x008B5F43
uint32_t sub_008B6011(...); // 0x008B6011
uint32_t sub_008B603A(...); // 0x008B603A
uint32_t sub_008B6064(...); // 0x008B6064
uint32_t sub_008B6CC8(...); // 0x008B6CC8
uint32_t sub_008B6F05(...); // 0x008B6F05
uint32_t sub_008B6F37(...); // 0x008B6F37
uint32_t sub_008B798D(...); // 0x008B798D
uint32_t sub_008B7B3C(...); // 0x008B7B3C
uint32_t sub_008B87EF(...); // 0x008B87EF
uint32_t sub_008B8A2E(...); // 0x008B8A2E
uint32_t sub_008B8B10(...); // 0x008B8B10
uint32_t sub_008B8F69(...); // 0x008B8F69
uint32_t sub_008B8F82(...); // 0x008B8F82
uint32_t sub_008B8F9B(...); // 0x008B8F9B
uint32_t sub_008BB7A0(...); // 0x008BB7A0
uint32_t sub_008BB7CE(...); // 0x008BB7CE
uint32_t sub_008BBD20(...); // 0x008BBD20
uint32_t sub_008BBD4E(...); // 0x008BBD4E
uint32_t sub_008C3148(...); // 0x008C3148
uint32_t sub_008C327B(...); // 0x008C327B
uint32_t sub_008C32AD(...); // 0x008C32AD
uint32_t sub_008C3419(...); // 0x008C3419
uint32_t sub_008C3498(...); // 0x008C3498
uint32_t sub_008C3522(...); // 0x008C3522
uint32_t sub_008C35AC(...); // 0x008C35AC
uint32_t sub_008C391F(...); // 0x008C391F
uint32_t sub_008C39B4(...); // 0x008C39B4
uint32_t sub_008C3A4B(...); // 0x008C3A4B
uint32_t sub_008C3AAB(...); // 0x008C3AAB
uint32_t sub_008C3B2D(...); // 0x008C3B2D
uint32_t sub_008C3C2D(...); // 0x008C3C2D
uint32_t sub_008C3D9D(...); // 0x008C3D9D
uint32_t sub_008C3E3A(...); // 0x008C3E3A
uint32_t sub_008C459A(...); // 0x008C459A
uint32_t sub_008C4636(...); // 0x008C4636
uint32_t sub_008C4664(...); // 0x008C4664
uint32_t sub_008C49A5(...); // 0x008C49A5
uint32_t sub_008C5002(...); // 0x008C5002
uint32_t sub_008C524A(...); // 0x008C524A
uint32_t sub_008C5252(...); // 0x008C5252
uint32_t sub_008C5736(...); // 0x008C5736
uint32_t sub_008C6212(...); // 0x008C6212
uint32_t sub_008C64CB(...); // 0x008C64CB
uint32_t sub_008C6850(...); // 0x008C6850
uint32_t sub_008C68A1(...); // 0x008C68A1
uint32_t sub_008C6908(...); // 0x008C6908
uint32_t sub_008C6920(...); // 0x008C6920
uint32_t sub_008C696D(...); // 0x008C696D
uint32_t sub_008C6985(...); // 0x008C6985
uint32_t sub_008C69D4(...); // 0x008C69D4
uint32_t sub_008C69E3(...); // 0x008C69E3
uint32_t sub_008C6A2E(...); // 0x008C6A2E
uint32_t sub_008C6A4C(...); // 0x008C6A4C
uint32_t sub_008C6AE4(...); // 0x008C6AE4
uint32_t sub_008C6AED(...); // 0x008C6AED
uint32_t sub_008C6B16(...); // 0x008C6B16
uint32_t sub_008C6B1C(...); // 0x008C6B1C
uint32_t sub_008C6B22(...); // 0x008C6B22
uint32_t sub_008C6B34(...); // 0x008C6B34
uint32_t sub_008C6B4C(...); // 0x008C6B4C
uint32_t sub_008C6B52(...); // 0x008C6B52
uint32_t sub_008C6B58(...); // 0x008C6B58
uint32_t sub_008C6BAF(...); // 0x008C6BAF
uint32_t sub_008C6D60(...); // 0x008C6D60
uint32_t sub_008C6D7A(...); // 0x008C6D7A
uint32_t sub_008C6E44(...); // 0x008C6E44
uint32_t sub_008C6E50(...); // 0x008C6E50
uint32_t sub_008C6E56(...); // 0x008C6E56
uint32_t sub_008C6E5C(...); // 0x008C6E5C
uint32_t sub_008C6E8F(...); // 0x008C6E8F
uint32_t sub_008C6EC5(...); // 0x008C6EC5
uint32_t sub_008C6EFB(...); // 0x008C6EFB
uint32_t sub_008C6F0F(...); // 0x008C6F0F
uint32_t sub_008C6F24(...); // 0x008C6F24
uint32_t sub_008C6F2A(...); // 0x008C6F2A
uint32_t sub_008C6F36(...); // 0x008C6F36
uint32_t sub_008C6F3C(...); // 0x008C6F3C
uint32_t sub_008C6F42(...); // 0x008C6F42
uint32_t sub_008C6F54(...); // 0x008C6F54
uint32_t sub_008C6F5A(...); // 0x008C6F5A
uint32_t sub_008C6F60(...); // 0x008C6F60
uint32_t sub_008C6F66(...); // 0x008C6F66
uint32_t sub_008C6F6C(...); // 0x008C6F6C
uint32_t sub_008C6F72(...); // 0x008C6F72
uint32_t sub_008C6F78(...); // 0x008C6F78
uint32_t sub_008C6F90(...); // 0x008C6F90
uint32_t sub_008C6FB4(...); // 0x008C6FB4
uint32_t sub_008C6FCC(...); // 0x008C6FCC
uint32_t sub_008C6FD2(...); // 0x008C6FD2
uint32_t sub_008C7084(...); // 0x008C7084
uint32_t sub_008C708A(...); // 0x008C708A
uint32_t sub_008C7090(...); // 0x008C7090
uint32_t sub_008C7096(...); // 0x008C7096
uint32_t sub_008C70A0(...); // 0x008C70A0
uint32_t sub_008C713C(...); // 0x008C713C
uint32_t sub_008C7250(...); // 0x008C7250
uint32_t sub_008C7295(...); // 0x008C7295
uint32_t sub_008C72AA(...); // 0x008C72AA
uint32_t sub_008C72B0(...); // 0x008C72B0
uint32_t sub_008C72B6(...); // 0x008C72B6
uint32_t sub_008C72BC(...); // 0x008C72BC
uint32_t sub_008C7312(...); // 0x008C7312
uint32_t sub_008C7318(...); // 0x008C7318
uint32_t sub_008C7364(...); // 0x008C7364
uint32_t sub_008C7370(...); // 0x008C7370
uint32_t sub_008C73B0(...); // 0x008C73B0
uint32_t sub_008C7400(...); // 0x008C7400
uint32_t sub_008C74A1(...); // 0x008C74A1
uint32_t sub_008C74BC(...); // 0x008C74BC
uint32_t sub_008C74C2(...); // 0x008C74C2
uint32_t sub_008C74C8(...); // 0x008C74C8
uint32_t sub_008C74F0(...); // 0x008C74F0
uint32_t sub_008C74F3(...); // 0x008C74F3
uint32_t sub_008C758E(...); // 0x008C758E
uint32_t sub_008C7594(...); // 0x008C7594
uint32_t sub_008C759A(...); // 0x008C759A
uint32_t sub_008C75A0(...); // 0x008C75A0
uint32_t sub_008C75A6(...); // 0x008C75A6
uint32_t sub_008C7C10(...); // 0x008C7C10
uint32_t sub_008C7D60(...); // 0x008C7D60
uint32_t sub_008C7F70(...); // 0x008C7F70
uint32_t sub_008C813A(...); // 0x008C813A
uint32_t sub_008CDCF0(...); // 0x008CDCF0
uint32_t sub_008D6660(...); // 0x008D6660
uint32_t sub_008DB3B0(...); // 0x008DB3B0
uint32_t sub_008DED80(...); // 0x008DED80
uint32_t sub_008DEE60(...); // 0x008DEE60
uint32_t sub_008E1880(...); // 0x008E1880
uint32_t sub_008E25E0(...); // 0x008E25E0
uint32_t sub_008E3590(...); // 0x008E3590
uint32_t sub_008E4D00(...); // 0x008E4D00
uint32_t sub_008E5720(...); // 0x008E5720
uint32_t sub_008ED470(...); // 0x008ED470
uint32_t sub_008EFA20(...); // 0x008EFA20
uint32_t sub_008F1A20(...); // 0x008F1A20
uint32_t sub_008F1A29(...); // 0x008F1A29
uint32_t sub_008F1A56(...); // 0x008F1A56
uint32_t sub_008F1ACC(...); // 0x008F1ACC
uint32_t tolower(...); // imported guest function
uint32_t wcslen(...); // imported guest function
uint32_t AdjustWindowRect(...); // imported guest function
uint32_t CM_Get_Child(...); // imported guest function
uint32_t CallNextHookEx(...); // imported guest function
uint32_t ChangeDisplaySettingsW(...); // imported guest function
uint32_t CloseHandle(...); // imported guest function
uint32_t CoCreateInstance(...); // imported guest function
uint32_t CoInitialize(...); // imported guest function
uint32_t CoTaskMemFree(...); // imported guest function
uint32_t CoUninitialize(...); // imported guest function
uint32_t CreateDirectoryA(...); // imported guest function
uint32_t CreateFileA(...); // imported guest function
uint32_t CreateMutexA(...); // imported guest function
uint32_t CreateMutexW(...); // imported guest function
uint32_t CreateWindowExW(...); // imported guest function
uint32_t D3DX10CreateEffectFromFileW(...); // imported guest function
uint32_t D3DXMatrixOrthoOffCenterLH(...); // imported guest function
uint32_t D3DXVec3Normalize(...); // imported guest function
uint32_t DecodePointer(...); // imported guest function
uint32_t DeleteCriticalSection(...); // imported guest function
uint32_t DeleteIpForwardEntry(...); // imported guest function
uint32_t DeviceIoControl(...); // imported guest function
uint32_t EncodePointer(...); // imported guest function
uint32_t EnterCriticalSection(...); // imported guest function
uint32_t EnumDisplaySettingsW(...); // imported guest function
uint32_t EnumProcessModules(...); // imported guest function
uint32_t ExpandEnvironmentStringsW(...); // imported guest function
uint32_t FindClose(...); // imported guest function
uint32_t FindFirstFileW(...); // imported guest function
uint32_t FindNextFileW(...); // imported guest function
uint32_t GetAdaptersInfo(...); // imported guest function
uint32_t GetCommState(...); // imported guest function
uint32_t GetCommTimeouts(...); // imported guest function
uint32_t GetCurrentProcess(...); // imported guest function
uint32_t GetCurrentProcessId(...); // imported guest function
uint32_t GetCurrentThreadId(...); // imported guest function
uint32_t GetFileAttributesW(...); // imported guest function
uint32_t GetIpForwardTable(...); // imported guest function
uint32_t GetLastError(...); // imported guest function
uint32_t GetLocaleInfoW(...); // imported guest function
uint32_t GetModuleInformation(...); // imported guest function
uint32_t GetMonitorInfoW(...); // imported guest function
uint32_t GetPriorityClass(...); // imported guest function
uint32_t GetProcessHeap(...); // imported guest function
uint32_t GetStartupInfoW(...); // imported guest function
uint32_t GetStockObject(...); // imported guest function
uint32_t GetSystemMetrics(...); // imported guest function
uint32_t GetSystemTimeAsFileTime(...); // imported guest function
uint32_t GetTickCount(...); // imported guest function
uint32_t GetWindowLongW(...); // imported guest function
uint32_t HeapLock(...); // imported guest function
uint32_t HeapSetInformation(...); // imported guest function
uint32_t HeapUnlock(...); // imported guest function
uint32_t HeapWalk(...); // imported guest function
uint32_t IcmpCloseHandle(...); // imported guest function
uint32_t IcmpCreateFile(...); // imported guest function
uint32_t IcmpSendEcho(...); // imported guest function
uint32_t InitializeCriticalSection(...); // imported guest function
uint32_t InterlockedCompareExchange(...); // imported guest function
uint32_t InterlockedDecrement(...); // imported guest function
uint32_t InterlockedExchange(...); // imported guest function
uint32_t IsDebuggerPresent(...); // imported guest function
uint32_t LeaveCriticalSection(...); // imported guest function
uint32_t LoadCursorW(...); // imported guest function
uint32_t LoadLibraryW(...); // imported guest function
uint32_t MFShutdown(...); // imported guest function
uint32_t MessageBoxA(...); // imported guest function
uint32_t MessageBoxW(...); // imported guest function
uint32_t MultiByteToWideChar(...); // imported guest function
uint32_t OpenProcess(...); // imported guest function
uint32_t PathIsDirectoryA(...); // imported guest function
uint32_t QueryPerformanceCounter(...); // imported guest function
uint32_t RegisterClassExW(...); // imported guest function
uint32_t RegisterDeviceNotificationW(...); // imported guest function
uint32_t ReleaseMutex(...); // imported guest function
uint32_t SetCommState(...); // imported guest function
uint32_t SetCommTimeouts(...); // imported guest function
uint32_t SetEvent(...); // imported guest function
uint32_t SetIpForwardEntry(...); // imported guest function
uint32_t SetPriorityClass(...); // imported guest function
uint32_t SetUnhandledExceptionFilter(...); // imported guest function
uint32_t ShellExecuteW(...); // imported guest function
uint32_t ShowWindow(...); // imported guest function
uint32_t Sleep(...); // imported guest function
uint32_t TerminateProcess(...); // imported guest function
uint32_t UnhandledExceptionFilter(...); // imported guest function
uint32_t UpdateWindow(...); // imported guest function
uint32_t ValidateRect(...); // imported guest function
uint32_t WSAGetLastError(...); // imported guest function
uint32_t WSAIoctl(...); // imported guest function
uint32_t WSASocketW(...); // imported guest function
uint32_t WSAStartup(...); // imported guest function
uint32_t WaitForSingleObject(...); // imported guest function
uint32_t WideCharToMultiByte(...); // imported guest function
uint32_t __set_app_type(...); // imported guest function
uint32_t __setusermatherr(...); // imported guest function
uint32_t __wgetmainargs(...); // imported guest function
uint32_t _beginthreadex(...); // imported guest function
uint32_t _cexit(...); // imported guest function
uint32_t _configthreadlocale(...); // imported guest function
uint32_t _exit(...); // imported guest function
uint32_t _fseeki64(...); // imported guest function
uint32_t _ftime64_s(...); // imported guest function
uint32_t _localtime64(...); // imported guest function
uint32_t _localtime64_s(...); // imported guest function
uint32_t _mktime64(...); // imported guest function
uint32_t _snprintf(...); // imported guest function
uint32_t _splitpath_s(...); // imported guest function
uint32_t _time64(...); // imported guest function
uint32_t _vsnprintf(...); // imported guest function
uint32_t _vsnwprintf(...); // imported guest function
uint32_t _wcsicmp(...); // imported guest function
uint32_t _wcsnicmp(...); // imported guest function
uint32_t _wtoi(...); // imported guest function
uint32_t _wtoi64(...); // imported guest function
uint32_t atoi(...); // imported guest function
uint32_t calloc(...); // imported guest function
uint32_t ceil(...); // imported guest function
uint32_t closesocket(...); // imported guest function
uint32_t exit(...); // imported guest function
uint32_t fgetc(...); // imported guest function
uint32_t fgetpos(...); // imported guest function
uint32_t fopen(...); // imported guest function
uint32_t fopen_s(...); // imported guest function
uint32_t fputc(...); // imported guest function
uint32_t fread(...); // imported guest function
uint32_t fsetpos(...); // imported guest function
uint32_t ftell(...); // imported guest function
uint32_t fwrite(...); // imported guest function
uint32_t gethostbyname(...); // imported guest function
uint32_t guest_rep_movs(...); // imported guest function
uint32_t guest_rep_stos(...); // imported guest function
uint32_t imp_nbamQrConvertYUVtoRGB_YA_AW4nbamQr_retval_t_PBEIW4nbamQr_yuv_t_IIPAE_Z_8768(...); // imported guest function
uint32_t imp_nbamQrDecode_YA_AW4nbamQr_retval_t_PAXPAUnbamQr_imaging_param_t_PAUnbamQr_decode_info_t_Z_21af(...); // imported guest function
uint32_t imp_nbamQrEncode_YA_AW4nbamQr_retval_t_PAXPAUnbamQr_encode_info_t_Z_fdb9(...); // imported guest function
uint32_t imp_nbamQrGetQrImageSize_YA_AW4nbamQr_retval_t_PAXPAUnbamQr_encode_info_t_Z_e540(...); // imported guest function
uint32_t inet_addr(...); // imported guest function
uint32_t inet_ntoa(...); // imported guest function
uint32_t iswupper(...); // imported guest function
uint32_t lstrlenA(...); // imported guest function
uint32_t lstrlenW(...); // imported guest function
uint32_t malloc(...); // imported guest function
uint32_t mbstowcs(...); // imported guest function
uint32_t mbstowcs_s(...); // imported guest function
uint32_t rand(...); // imported guest function
uint32_t realloc(...); // imported guest function
uint32_t remove(...); // imported guest function
uint32_t rename(...); // imported guest function
uint32_t setvbuf(...); // imported guest function
uint32_t sprintf(...); // imported guest function
uint32_t strchr(...); // imported guest function
uint32_t strcpy_s(...); // imported guest function
uint32_t strncmp(...); // imported guest function
uint32_t strncpy(...); // imported guest function
uint32_t strnlen(...); // imported guest function
uint32_t strpbrk(...); // imported guest function
uint32_t strstr(...); // imported guest function
uint32_t swprintf_s(...); // imported guest function
uint32_t timeBeginPeriod(...); // imported guest function
uint32_t timeEndPeriod(...); // imported guest function
uint32_t towupper(...); // imported guest function
uint32_t ungetc(...); // imported guest function
uint32_t vsprintf_s(...); // imported guest function
uint32_t vswprintf_s(...); // imported guest function
uint32_t wcscpy_s(...); // imported guest function
uint32_t wcsncpy(...); // imported guest function
uint32_t wcsncpy_s(...); // imported guest function
uint32_t wcsstr(...); // imported guest function
uint32_t wcstombs(...); // imported guest function
uint32_t wcstombs_s(...); // imported guest function
uint32_t wsprintfW(...); // imported guest function
uint32_t _CIacos(...); // imported guest function
uint32_t _CIatan(...); // imported guest function
uint32_t _CIatan2(...); // imported guest function
uint32_t _CIcos(...); // imported guest function
uint32_t _CIexp(...); // imported guest function
uint32_t _CIfmod(...); // imported guest function
uint32_t _CIlog10(...); // imported guest function
uint32_t _CIsin(...); // imported guest function
uint32_t _CIsqrt(...); // imported guest function
uint32_t __RTDynamicCast(...); // imported guest function
uint32_t _except_handler3(...); // imported guest function
uint32_t sub_00402320(...); // 0x00402320
uint32_t sub_00403730(...); // 0x00403730
uint32_t sub_00403790(...); // 0x00403790
uint32_t sub_00403840(...); // 0x00403840
uint32_t sub_00405950(...); // 0x00405950
uint32_t sub_00405BA0(...); // 0x00405BA0
uint32_t sub_00410120(...); // 0x00410120
uint32_t sub_00411ED0(...); // 0x00411ED0
uint32_t sub_004141A0(...); // 0x004141A0
uint32_t sub_00415560(...); // 0x00415560
uint32_t sub_004275A0(...); // 0x004275A0
uint32_t sub_004277A0(...); // 0x004277A0
uint32_t sub_004279E0(...); // 0x004279E0
uint32_t sub_0042A120(...); // 0x0042A120
uint32_t sub_0042A390(...); // 0x0042A390
uint32_t sub_0042A3A0(...); // 0x0042A3A0
uint32_t sub_0042C1D0(...); // 0x0042C1D0
uint32_t sub_0042C1F0(...); // 0x0042C1F0
uint32_t sub_0042F9D0(...); // 0x0042F9D0
uint32_t sub_00433F70(...); // 0x00433F70
uint32_t sub_00469670(...); // 0x00469670
uint32_t sub_0046BF00(...); // 0x0046BF00
uint32_t sub_0046BFD0(...); // 0x0046BFD0
uint32_t sub_0046EDA0(...); // 0x0046EDA0
uint32_t sub_0046F630(...); // 0x0046F630
uint32_t sub_0047DEB0(...); // 0x0047DEB0
uint32_t sub_00483650(...); // 0x00483650
uint32_t sub_00485730(...); // 0x00485730
uint32_t sub_00487D20(...); // 0x00487D20
uint32_t sub_0048A960(...); // 0x0048A960
uint32_t sub_0048B170(...); // 0x0048B170
uint32_t sub_0048B180(...); // 0x0048B180
uint32_t sub_004B8CB0(...); // 0x004B8CB0
uint32_t sub_004BA390(...); // 0x004BA390
uint32_t sub_004BA980(...); // 0x004BA980
uint32_t sub_004BAE50(...); // 0x004BAE50
uint32_t sub_004BB2F0(...); // 0x004BB2F0
uint32_t sub_004BDFC0(...); // 0x004BDFC0
uint32_t sub_004BDFD0(...); // 0x004BDFD0
uint32_t sub_004BE460(...); // 0x004BE460
uint32_t sub_004BE560(...); // 0x004BE560
uint32_t sub_004BE650(...); // 0x004BE650
uint32_t sub_004BFDB0(...); // 0x004BFDB0
uint32_t sub_004C1E70(...); // 0x004C1E70
uint32_t sub_004C1FC0(...); // 0x004C1FC0
uint32_t sub_004C20B0(...); // 0x004C20B0
uint32_t sub_004C2B10(...); // 0x004C2B10
uint32_t sub_004C3FD0(...); // 0x004C3FD0
uint32_t sub_004DB0C0(...); // 0x004DB0C0
uint32_t sub_004DCA30(...); // 0x004DCA30
uint32_t sub_004F605C(...); // 0x004F605C
uint32_t sub_004F7878(...); // 0x004F7878
uint32_t sub_004F7E2C(...); // 0x004F7E2C
uint32_t sub_004FC14C(...); // 0x004FC14C
uint32_t sub_004FC4AF(...); // 0x004FC4AF
uint32_t sub_005D2AC0(...); // 0x005D2AC0
uint32_t sub_005D4060(...); // 0x005D4060
uint32_t sub_005D4520(...); // 0x005D4520
uint32_t sub_005D4AB0(...); // 0x005D4AB0
uint32_t sub_005DBBF0(...); // 0x005DBBF0
uint32_t sub_005DC810(...); // 0x005DC810
uint32_t sub_005DD430(...); // 0x005DD430
uint32_t sub_005DDF90(...); // 0x005DDF90
uint32_t sub_005DF850(...); // 0x005DF850
uint32_t sub_005DFDB0(...); // 0x005DFDB0
uint32_t sub_005E0310(...); // 0x005E0310
uint32_t sub_005E0870(...); // 0x005E0870
uint32_t sub_005E0DD0(...); // 0x005E0DD0
uint32_t sub_005E0E80(...); // 0x005E0E80
uint32_t sub_005E0F40(...); // 0x005E0F40
uint32_t sub_005E0F90(...); // 0x005E0F90
uint32_t sub_005E1070(...); // 0x005E1070
uint32_t sub_005E1120(...); // 0x005E1120
uint32_t sub_005E11E0(...); // 0x005E11E0
uint32_t sub_005E1230(...); // 0x005E1230
uint32_t sub_005E1310(...); // 0x005E1310
uint32_t sub_005E13C0(...); // 0x005E13C0
uint32_t sub_005E1480(...); // 0x005E1480
uint32_t sub_005E14D0(...); // 0x005E14D0
uint32_t sub_005E15B0(...); // 0x005E15B0
uint32_t sub_005E1660(...); // 0x005E1660
uint32_t sub_005E1720(...); // 0x005E1720
uint32_t sub_005E1770(...); // 0x005E1770
uint32_t sub_005E1850(...); // 0x005E1850
uint32_t sub_005E1900(...); // 0x005E1900
uint32_t sub_005E1980(...); // 0x005E1980
uint32_t sub_005E1A30(...); // 0x005E1A30
uint32_t sub_005E1AB0(...); // 0x005E1AB0
uint32_t sub_005E1B60(...); // 0x005E1B60
uint32_t sub_005E1BE0(...); // 0x005E1BE0
uint32_t sub_005E1C90(...); // 0x005E1C90
uint32_t sub_005E1D10(...); // 0x005E1D10
uint32_t sub_005E1DA0(...); // 0x005E1DA0
uint32_t sub_005E1E30(...); // 0x005E1E30
uint32_t sub_005E1EC0(...); // 0x005E1EC0
uint32_t sub_005E3D20(...); // 0x005E3D20
uint32_t sub_005E5040(...); // 0x005E5040
uint32_t sub_005E7240(...); // 0x005E7240
uint32_t sub_005E7600(...); // 0x005E7600
uint32_t sub_005E77D0(...); // 0x005E77D0
uint32_t sub_005E7D60(...); // 0x005E7D60
uint32_t sub_005E84C0(...); // 0x005E84C0
uint32_t sub_005E9260(...); // 0x005E9260
uint32_t sub_005F3CB0(...); // 0x005F3CB0
uint32_t sub_005F42F0(...); // 0x005F42F0
uint32_t sub_005F4580(...); // 0x005F4580
uint32_t sub_005F4BA0(...); // 0x005F4BA0
uint32_t sub_005F7170(...); // 0x005F7170
uint32_t sub_005FD360(...); // 0x005FD360
uint32_t sub_006002A0(...); // 0x006002A0
uint32_t sub_00600F00(...); // 0x00600F00
uint32_t sub_0061C6B0(...); // 0x0061C6B0
uint32_t sub_006280A0(...); // 0x006280A0
uint32_t sub_00628160(...); // 0x00628160
uint32_t sub_00628BC0(...); // 0x00628BC0
uint32_t sub_00636300(...); // 0x00636300
uint32_t sub_006384A0(...); // 0x006384A0
uint32_t sub_0064DEF0(...); // 0x0064DEF0
uint32_t sub_0064DF00(...); // 0x0064DF00
uint32_t sub_0067C530(...); // 0x0067C530
uint32_t sub_0068CB00(...); // 0x0068CB00
uint32_t sub_0068DDF0(...); // 0x0068DDF0
uint32_t sub_0069B4C0(...); // 0x0069B4C0
uint32_t sub_006A0200(...); // 0x006A0200
uint32_t sub_006AE8D0(...); // 0x006AE8D0
uint32_t sub_006D32D0(...); // 0x006D32D0
uint32_t sub_006D3300(...); // 0x006D3300
uint32_t sub_006D6A30(...); // 0x006D6A30
uint32_t sub_006D83A0(...); // 0x006D83A0
uint32_t sub_006D97C0(...); // 0x006D97C0
uint32_t sub_006D9DA0(...); // 0x006D9DA0
uint32_t sub_006D9E00(...); // 0x006D9E00
uint32_t sub_006F8460(...); // 0x006F8460
uint32_t sub_00713070(...); // 0x00713070
uint32_t sub_00716690(...); // 0x00716690
uint32_t sub_00719C60(...); // 0x00719C60
uint32_t sub_00723A70(...); // 0x00723A70
uint32_t sub_0072DA40(...); // 0x0072DA40
uint32_t sub_0072E4E0(...); // 0x0072E4E0
uint32_t sub_00733160(...); // 0x00733160
uint32_t sub_00739C70(...); // 0x00739C70
uint32_t sub_007466D0(...); // 0x007466D0
uint32_t sub_007469F0(...); // 0x007469F0
uint32_t sub_007655C0(...); // 0x007655C0
uint32_t sub_00769710(...); // 0x00769710
uint32_t sub_0076A0A0(...); // 0x0076A0A0
uint32_t sub_0076BB50(...); // 0x0076BB50
uint32_t sub_0076C750(...); // 0x0076C750
uint32_t sub_00771BB0(...); // 0x00771BB0
uint32_t sub_00772910(...); // 0x00772910
uint32_t sub_007729D0(...); // 0x007729D0
uint32_t sub_00772A20(...); // 0x00772A20
uint32_t sub_0077FA70(...); // 0x0077FA70
uint32_t sub_007CD580(...); // 0x007CD580
uint32_t sub_00834630(...); // 0x00834630
uint32_t sub_0084C3A0(...); // 0x0084C3A0
uint32_t sub_0084D1A0(...); // 0x0084D1A0
uint32_t sub_00850560(...); // 0x00850560
uint32_t sub_00850780(...); // 0x00850780
uint32_t sub_00850BE0(...); // 0x00850BE0
uint32_t sub_00853550(...); // 0x00853550
uint32_t sub_00853C10(...); // 0x00853C10
uint32_t sub_008591F0(...); // 0x008591F0
uint32_t sub_00859250(...); // 0x00859250
uint32_t sub_0085B560(...); // 0x0085B560
uint32_t sub_0085D400(...); // 0x0085D400
uint32_t sub_00865C90(...); // 0x00865C90
uint32_t sub_00882EA0(...); // 0x00882EA0
uint32_t sub_00882EB0(...); // 0x00882EB0
uint32_t sub_008832D0(...); // 0x008832D0
uint32_t sub_00883FC0(...); // 0x00883FC0
uint32_t sub_00886720(...); // 0x00886720
uint32_t sub_00886980(...); // 0x00886980
uint32_t sub_00886A70(...); // 0x00886A70
uint32_t sub_00886CD0(...); // 0x00886CD0
uint32_t sub_00887170(...); // 0x00887170
uint32_t sub_0088A1D0(...); // 0x0088A1D0
uint32_t sub_0088CA50(...); // 0x0088CA50
uint32_t sub_0088CCE0(...); // 0x0088CCE0
uint32_t sub_0088D2B0(...); // 0x0088D2B0
uint32_t sub_0088F040(...); // 0x0088F040
uint32_t sub_0088F1D0(...); // 0x0088F1D0
uint32_t sub_0088FD90(...); // 0x0088FD90
uint32_t sub_00890480(...); // 0x00890480
uint32_t sub_00891160(...); // 0x00891160
uint32_t sub_008922B0(...); // 0x008922B0
uint32_t sub_00892EB0(...); // 0x00892EB0
uint32_t sub_0089A410(...); // 0x0089A410
uint32_t sub_008A5520(...); // 0x008A5520
uint32_t sub_008A6380(...); // 0x008A6380
uint32_t sub_008A6560(...); // 0x008A6560
uint32_t sub_008A7130(...); // 0x008A7130
uint32_t sub_008A8F55(...); // 0x008A8F55
uint32_t sub_008AA850(...); // 0x008AA850
uint32_t sub_008AAE10(...); // 0x008AAE10
uint32_t sub_008AAEE0(...); // 0x008AAEE0
uint32_t sub_008B2820(...); // 0x008B2820
uint32_t sub_008C6F7E(...); // 0x008C6F7E
uint32_t sub_008F1BD6(...); // 0x008F1BD6
uint32_t sub_008F1C00(...); // 0x008F1C00
uint32_t sub_008F1C06(...); // 0x008F1C06
uint32_t FrameBufferPlatformDependency__vtable_init(...); // 0x008AA840
uint32_t __CxxFrameHandler3_thunk(...); // 0x008C6E56
uint32_t __security_check_cookie(...); // 0x008C68A1
uint32_t basic_ifstream__vtable_init(...); // 0x004277A0
uint32_t basic_istream__vtable_init(...); // 0x0042A390
uint32_t basic_streambuf__vtable_init(...); // 0x0042A120
uint32_t clFileSaveSystem__vtable_init(...); // 0x00850560
uint32_t clIJsonSerializer__vtable_init(...); // 0x00485730
uint32_t clPlayData_PlayerAmid__destroy(...); // 0x0046EDA0
uint32_t delete_singleton(...); // 0x00482D30
uint32_t four_string_members_dtor(...); // 0x00470410
uint32_t free_three_pointer_block(...); // 0x0047BDD0
uint32_t ios_base__vtable_init(...); // 0x004BAE50
uint32_t std_string_dtor(...); // 0x00404710
uint32_t std_string_reset(...); // 0x0047CB60
uint32_t std_vector_dtor(...); // 0x0047B660
uint32_t std_wstring_dtor(...); // 0x0040FAD0
uint32_t stream_teardown_alias(...); // 0x00433F70
uint32_t string_double_dtor(...); // 0x005F4C20
uint32_t sub_00433E00(...); // 0x00433E00
uint32_t sub_00470410(...); // 0x00470410
uint32_t sub_00471740(...); // 0x00471740
uint32_t sub_00473ED0(...); // 0x00473ED0
uint32_t sub_0047A1C0(...); // 0x0047A1C0
uint32_t sub_0047B660(...); // 0x0047B660
uint32_t sub_0047BB30(...); // 0x0047BB30
uint32_t sub_004836A0(...); // 0x004836A0
uint32_t sub_00485AC0(...); // 0x00485AC0
uint32_t sub_004B5FE0(...); // 0x004B5FE0
uint32_t sub_004BF2D0(...); // 0x004BF2D0
uint32_t sub_005F5BF0(...); // 0x005F5BF0
uint32_t sub_005F60F0(...); // 0x005F60F0
uint32_t sub_00648D60(...); // 0x00648D60
uint32_t sub_006A1200(...); // 0x006A1200
uint32_t sub_006D7BC0(...); // 0x006D7BC0
uint32_t sub_006D8290(...); // 0x006D8290
uint32_t sub_006DA100(...); // 0x006DA100
uint32_t sub_006ED890(...); // 0x006ED890
uint32_t sub_006F2900(...); // 0x006F2900
uint32_t sub_007122C0(...); // 0x007122C0
uint32_t sub_00712EF0(...); // 0x00712EF0
uint32_t sub_0071FD70(...); // 0x0071FD70
uint32_t sub_007239A0(...); // 0x007239A0
uint32_t sub_00724540(...); // 0x00724540
uint32_t sub_00747F30(...); // 0x00747F30
uint32_t sub_00807250(...); // 0x00807250
uint32_t sub_00886A10(...); // 0x00886A10
uint32_t sub_00886A50(...); // 0x00886A50
uint32_t sub_00886AB0(...); // 0x00886AB0
uint32_t sub_00893280(...); // 0x00893280
uint32_t sub_00893A20(...); // 0x00893A20
uint32_t sub_008AA840(...); // 0x008AA840
uint32_t sub_004289D0(...); // 0x004289D0
uint32_t sub_00428CF0(...); // 0x00428CF0
uint32_t sub_00483BF0(...); // 0x00483BF0
uint32_t sub_004BDFA0(...); // 0x004BDFA0
uint32_t sub_00649830(...); // 0x00649830
uint32_t sub_006602F0(...); // 0x006602F0
uint32_t sub_00664500(...); // 0x00664500
uint32_t sub_0066ED40(...); // 0x0066ED40
uint32_t sub_00697990(...); // 0x00697990
uint32_t sub_006979B0(...); // 0x006979B0
uint32_t sub_006A20F0(...); // 0x006A20F0
uint32_t sub_006A3130(...); // 0x006A3130
uint32_t sub_006B4970(...); // 0x006B4970
uint32_t sub_006CA2C0(...); // 0x006CA2C0
uint32_t sub_006FE940(...); // 0x006FE940
uint32_t sub_00705260(...); // 0x00705260
uint32_t sub_007068E0(...); // 0x007068E0
uint32_t sub_00706B70(...); // 0x00706B70
uint32_t sub_007257A0(...); // 0x007257A0
uint32_t sub_0076EE90(...); // 0x0076EE90
uint32_t sub_007702B0(...); // 0x007702B0
uint32_t sub_00771FD0(...); // 0x00771FD0
uint32_t sub_00786D70(...); // 0x00786D70
uint32_t sub_007BF7F0(...); // 0x007BF7F0
uint32_t sub_007C3B50(...); // 0x007C3B50
uint32_t sub_007C4C50(...); // 0x007C4C50
uint32_t sub_007E43D0(...); // 0x007E43D0
uint32_t sub_007F0AB0(...); // 0x007F0AB0
uint32_t sub_007F0AC0(...); // 0x007F0AC0
uint32_t sub_008338F0(...); // 0x008338F0
uint32_t sub_00834B90(...); // 0x00834B90
uint32_t sub_00855250(...); // 0x00855250
uint32_t sub_00889A90(...); // 0x00889A90
uint32_t sub_008B2F48(...); // 0x008B2F48
uint32_t sub_008B310F(...); // 0x008B310F
uint32_t sub_008B5CCB(...); // 0x008B5CCB
uint32_t sub_008C6B28(...); // 0x008C6B28
    }
}
