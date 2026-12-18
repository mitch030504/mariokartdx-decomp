// ---------------------------------------------------------------------------
// externals.h - guest functions called by this batch but reconstructed in
// another batch. Declared at the ABI boundary: the guest calling
// convention is flattened and the argument list is not established here.
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#pragma once
#include "mkdx/ui/model.h"
namespace mkdx {
    namespace ui {
uint32_t AdjustWindowRect(...); // imported guest function
uint32_t CancelIoEx(...); // imported guest function
uint32_t ChangeDisplaySettingsW(...); // imported guest function
uint32_t CloseHandle(...); // imported guest function
uint32_t CoInitialize(...); // imported guest function
uint32_t CoUninitialize(...); // imported guest function
uint32_t CreateEventW(...); // imported guest function
uint32_t CreateFileA(...); // imported guest function
uint32_t CreateWindowExW(...); // imported guest function
uint32_t EnterCriticalSection(...); // imported guest function
uint32_t ExtractIconW(...); // imported guest function
uint32_t GetCommState(...); // imported guest function
uint32_t GetKeyState(...); // imported guest function
uint32_t GetLastError(...); // imported guest function
uint32_t GetModuleFileNameW(...); // imported guest function
uint32_t GetModuleHandleW(...); // imported guest function
uint32_t GetStockObject(...); // imported guest function
uint32_t GetWindowLongW(...); // imported guest function
uint32_t GetWindowTextW(...); // imported guest function
uint32_t IsDebuggerPresent(...); // imported guest function
uint32_t LeaveCriticalSection(...); // imported guest function
uint32_t LoadCursorW(...); // imported guest function
uint32_t MessageBoxA(...); // imported guest function
uint32_t OutputDebugStringA(...); // imported guest function
uint32_t OutputDebugStringW(...); // imported guest function
uint32_t PurgeComm(...); // imported guest function
uint32_t ReadFileEx(...); // imported guest function
uint32_t RegisterClassW(...); // imported guest function
uint32_t ReleaseMutex(...); // imported guest function
uint32_t ResetEvent(...); // imported guest function
uint32_t SetCommState(...); // imported guest function
uint32_t SetEvent(...); // imported guest function
uint32_t SetRect(...); // imported guest function
uint32_t SetupComm(...); // imported guest function
uint32_t ShowWindow(...); // imported guest function
uint32_t Sleep(...); // imported guest function
uint32_t WaitForSingleObject(...); // imported guest function
uint32_t WaitForSingleObjectEx(...); // imported guest function
uint32_t WideCharToMultiByte(...); // imported guest function
uint32_t WriteFileEx(...); // imported guest function
uint32_t XMM(...); // imported guest function
uint32_t __builtin_frame_address(...); // imported guest function
uint32_t _mktime64(...); // imported guest function
uint32_t _time64(...); // imported guest function
uint32_t exit(...); // imported guest function
uint32_t field(...); // imported guest function
uint32_t free(...); // imported guest function
uint32_t gmem(...); // imported guest function
uint32_t malloc(...); // imported guest function
uint32_t mbstowcs(...); // imported guest function
uint32_t memmove(...); // imported guest function
uint32_t printf(...); // imported guest function
uint32_t rand(...); // imported guest function
uint32_t sprintf(...); // imported guest function
uint32_t sprintf_s(...); // imported guest function
uint32_t strcpy_s(...); // imported guest function
uint32_t sub_004015C0(...); // 0x004015C0
uint32_t sub_00402A20(...); // 0x00402A20
uint32_t sub_00402CD0(...); // 0x00402CD0
uint32_t sub_00402DE0(...); // 0x00402DE0
uint32_t sub_00402F90(...); // 0x00402F90
uint32_t sub_004032B0(...); // 0x004032B0
uint32_t sub_004032E0(...); // 0x004032E0
uint32_t sub_00405160(...); // 0x00405160
uint32_t sub_0040F510(...); // 0x0040F510
uint32_t sub_0040F9C0(...); // 0x0040F9C0
uint32_t sub_0040FA40(...); // 0x0040FA40
uint32_t sub_0040FFC0(...); // 0x0040FFC0
uint32_t sub_00410140(...); // 0x00410140
uint32_t sub_00410280(...); // 0x00410280
uint32_t sub_00412300(...); // 0x00412300
uint32_t sub_004141B0(...); // 0x004141B0
uint32_t sub_00414260(...); // 0x00414260
uint32_t sub_00421770(...); // 0x00421770
uint32_t sub_0042FAB0(...); // 0x0042FAB0
uint32_t sub_00433F80(...); // 0x00433F80
uint32_t sub_00469890(...); // 0x00469890
uint32_t sub_00469A80(...); // 0x00469A80
uint32_t sub_0047B310(...); // 0x0047B310
uint32_t sub_0048A7D0(...); // 0x0048A7D0
uint32_t sub_004B75D0(...); // 0x004B75D0
uint32_t sub_004B7890(...); // 0x004B7890
uint32_t sub_004B7AC0(...); // 0x004B7AC0
uint32_t sub_004B7D00(...); // 0x004B7D00
uint32_t sub_004B86A0(...); // 0x004B86A0
uint32_t sub_004B8AB0(...); // 0x004B8AB0
uint32_t sub_004B8C30(...); // 0x004B8C30
uint32_t sub_004B8DE0(...); // 0x004B8DE0
uint32_t sub_004B8ED0(...); // 0x004B8ED0
uint32_t sub_004B9110(...); // 0x004B9110
uint32_t sub_004B91C0(...); // 0x004B91C0
uint32_t sub_004B9240(...); // 0x004B9240
uint32_t sub_004B9780(...); // 0x004B9780
uint32_t sub_004B9C60(...); // 0x004B9C60
uint32_t sub_004B9C80(...); // 0x004B9C80
uint32_t sub_004B9DF0(...); // 0x004B9DF0
uint32_t sub_004B9EB0(...); // 0x004B9EB0
uint32_t sub_004BAB10(...); // 0x004BAB10
uint32_t sub_004C28E0(...); // 0x004C28E0
uint32_t sub_005E3EB0(...); // 0x005E3EB0
uint32_t sub_005E5CB0(...); // 0x005E5CB0
uint32_t sub_005FD3A0(...); // 0x005FD3A0
uint32_t sub_00600140(...); // 0x00600140
uint32_t sub_006006D0(...); // 0x006006D0
uint32_t sub_00600F20(...); // 0x00600F20
uint32_t sub_00601AD0(...); // 0x00601AD0
uint32_t sub_00604C50(...); // 0x00604C50
uint32_t sub_00606B20(...); // 0x00606B20
uint32_t sub_00606C50(...); // 0x00606C50
uint32_t sub_00607A30(...); // 0x00607A30
uint32_t sub_00608740(...); // 0x00608740
uint32_t sub_006087C0(...); // 0x006087C0
uint32_t sub_00608DA0(...); // 0x00608DA0
uint32_t sub_0060AF30(...); // 0x0060AF30
uint32_t sub_0060D900(...); // 0x0060D900
uint32_t sub_00620770(...); // 0x00620770
uint32_t sub_00620940(...); // 0x00620940
uint32_t sub_006866F0(...); // 0x006866F0
uint32_t sub_00690B20(...); // 0x00690B20
uint32_t sub_0069E460(...); // 0x0069E460
uint32_t sub_0069E530(...); // 0x0069E530
uint32_t sub_006B4A00(...); // 0x006B4A00
uint32_t sub_006C9F20(...); // 0x006C9F20
uint32_t sub_006CA210(...); // 0x006CA210
uint32_t sub_006CA300(...); // 0x006CA300
uint32_t sub_006CAF80(...); // 0x006CAF80
uint32_t sub_006F41D0(...); // 0x006F41D0
uint32_t sub_006F9C80(...); // 0x006F9C80
uint32_t sub_006FB080(...); // 0x006FB080
uint32_t sub_006FB760(...); // 0x006FB760
uint32_t sub_006FDDE0(...); // 0x006FDDE0
uint32_t sub_00718120(...); // 0x00718120
uint32_t sub_00718630(...); // 0x00718630
uint32_t sub_0071C070(...); // 0x0071C070
uint32_t sub_0071D190(...); // 0x0071D190
uint32_t sub_0071D2C0(...); // 0x0071D2C0
uint32_t sub_0071D420(...); // 0x0071D420
uint32_t sub_0071D700(...); // 0x0071D700
uint32_t sub_0071D760(...); // 0x0071D760
uint32_t sub_0071D870(...); // 0x0071D870
uint32_t sub_0071DB00(...); // 0x0071DB00
uint32_t sub_0071DC60(...); // 0x0071DC60
uint32_t sub_00755CD0(...); // 0x00755CD0
uint32_t sub_00772C50(...); // 0x00772C50
uint32_t sub_00772F00(...); // 0x00772F00
uint32_t sub_007732C0(...); // 0x007732C0
uint32_t sub_00775EC0(...); // 0x00775EC0
uint32_t sub_00776090(...); // 0x00776090
uint32_t sub_00776E20(...); // 0x00776E20
uint32_t sub_00777350(...); // 0x00777350
uint32_t sub_00777940(...); // 0x00777940
uint32_t sub_00778BC0(...); // 0x00778BC0
uint32_t sub_00778F00(...); // 0x00778F00
uint32_t sub_00779F70(...); // 0x00779F70
uint32_t sub_00779FC0(...); // 0x00779FC0
uint32_t sub_0077A830(...); // 0x0077A830
uint32_t sub_0077AE10(...); // 0x0077AE10
uint32_t sub_0077CD10(...); // 0x0077CD10
uint32_t sub_0077DA80(...); // 0x0077DA80
uint32_t sub_0077F050(...); // 0x0077F050
uint32_t sub_00780320(...); // 0x00780320
uint32_t sub_007806D0(...); // 0x007806D0
uint32_t sub_00780790(...); // 0x00780790
uint32_t sub_00780DE0(...); // 0x00780DE0
uint32_t sub_00780F90(...); // 0x00780F90
uint32_t sub_00781720(...); // 0x00781720
uint32_t sub_00781A30(...); // 0x00781A30
uint32_t sub_007822A0(...); // 0x007822A0
uint32_t sub_00782500(...); // 0x00782500
uint32_t sub_007826B0(...); // 0x007826B0
uint32_t sub_00782990(...); // 0x00782990
uint32_t sub_00783020(...); // 0x00783020
uint32_t sub_00783270(...); // 0x00783270
uint32_t sub_007865E0(...); // 0x007865E0
uint32_t sub_00786DF0(...); // 0x00786DF0
uint32_t sub_00787190(...); // 0x00787190
uint32_t sub_00787650(...); // 0x00787650
uint32_t sub_00787710(...); // 0x00787710
uint32_t sub_00787AF0(...); // 0x00787AF0
uint32_t sub_00787F90(...); // 0x00787F90
uint32_t sub_00788760(...); // 0x00788760
uint32_t sub_007891A0(...); // 0x007891A0
uint32_t sub_00789A50(...); // 0x00789A50
uint32_t sub_00789F30(...); // 0x00789F30
uint32_t sub_0078BEC0(...); // 0x0078BEC0
uint32_t sub_0078BF10(...); // 0x0078BF10
uint32_t sub_0078C210(...); // 0x0078C210
uint32_t sub_0078EC70(...); // 0x0078EC70
uint32_t sub_0078FF40(...); // 0x0078FF40
uint32_t sub_00790190(...); // 0x00790190
uint32_t sub_00793330(...); // 0x00793330
uint32_t sub_0079A920(...); // 0x0079A920
uint32_t sub_0079B190(...); // 0x0079B190
uint32_t sub_0079B400(...); // 0x0079B400
uint32_t sub_0079B660(...); // 0x0079B660
uint32_t sub_0079B6F0(...); // 0x0079B6F0
uint32_t sub_0079B920(...); // 0x0079B920
uint32_t sub_0079BB90(...); // 0x0079BB90
uint32_t sub_0079C2A0(...); // 0x0079C2A0
uint32_t sub_0079C520(...); // 0x0079C520
uint32_t sub_0079C730(...); // 0x0079C730
uint32_t sub_0079CD60(...); // 0x0079CD60
uint32_t sub_0079CEC0(...); // 0x0079CEC0
uint32_t sub_0079D060(...); // 0x0079D060
uint32_t sub_0079D140(...); // 0x0079D140
uint32_t sub_0079D290(...); // 0x0079D290
uint32_t sub_0079D3C0(...); // 0x0079D3C0
uint32_t sub_0079D520(...); // 0x0079D520
uint32_t sub_0079D700(...); // 0x0079D700
uint32_t sub_0079DB80(...); // 0x0079DB80
uint32_t sub_0079DC90(...); // 0x0079DC90
uint32_t sub_0079E220(...); // 0x0079E220
uint32_t sub_0079E410(...); // 0x0079E410
uint32_t sub_0079E890(...); // 0x0079E890
uint32_t sub_0079ED10(...); // 0x0079ED10
uint32_t sub_0079EEA0(...); // 0x0079EEA0
uint32_t sub_0079EF70(...); // 0x0079EF70
uint32_t sub_0079F030(...); // 0x0079F030
uint32_t sub_0079F0C0(...); // 0x0079F0C0
uint32_t sub_0079F290(...); // 0x0079F290
uint32_t sub_007A03B0(...); // 0x007A03B0
uint32_t sub_007A1490(...); // 0x007A1490
uint32_t sub_007A1620(...); // 0x007A1620
uint32_t sub_007A2680(...); // 0x007A2680
uint32_t sub_007A27E0(...); // 0x007A27E0
uint32_t sub_007A2E00(...); // 0x007A2E00
uint32_t sub_007A2F50(...); // 0x007A2F50
uint32_t sub_007A3090(...); // 0x007A3090
uint32_t sub_007A3280(...); // 0x007A3280
uint32_t sub_007A3590(...); // 0x007A3590
uint32_t sub_007A35D0(...); // 0x007A35D0
uint32_t sub_007A7330(...); // 0x007A7330
uint32_t sub_007A75D0(...); // 0x007A75D0
uint32_t sub_007A7880(...); // 0x007A7880
uint32_t sub_007A79D0(...); // 0x007A79D0
uint32_t sub_007A7A50(...); // 0x007A7A50
uint32_t sub_007A9DC0(...); // 0x007A9DC0
uint32_t sub_007A9EF0(...); // 0x007A9EF0
uint32_t sub_007AA150(...); // 0x007AA150
uint32_t sub_007AA220(...); // 0x007AA220
uint32_t sub_007AA2D0(...); // 0x007AA2D0
uint32_t sub_007AA4C0(...); // 0x007AA4C0
uint32_t sub_007AA630(...); // 0x007AA630
uint32_t sub_007AA950(...); // 0x007AA950
uint32_t sub_007AB2C0(...); // 0x007AB2C0
uint32_t sub_007AB330(...); // 0x007AB330
uint32_t sub_007AB6C0(...); // 0x007AB6C0
uint32_t sub_007AB830(...); // 0x007AB830
uint32_t sub_007ABA90(...); // 0x007ABA90
uint32_t sub_007ABB90(...); // 0x007ABB90
uint32_t sub_007AC880(...); // 0x007AC880
uint32_t sub_007ACA50(...); // 0x007ACA50
uint32_t sub_007ADD80(...); // 0x007ADD80
uint32_t sub_007AEE00(...); // 0x007AEE00
uint32_t sub_007AFAF0(...); // 0x007AFAF0
uint32_t sub_007B0330(...); // 0x007B0330
uint32_t sub_007B0560(...); // 0x007B0560
uint32_t sub_007B0590(...); // 0x007B0590
uint32_t sub_007B0AD0(...); // 0x007B0AD0
uint32_t sub_007B0CA0(...); // 0x007B0CA0
uint32_t sub_007B0CE0(...); // 0x007B0CE0
uint32_t sub_007B1190(...); // 0x007B1190
uint32_t sub_007B1750(...); // 0x007B1750
uint32_t sub_007B1AD0(...); // 0x007B1AD0
uint32_t sub_007B1B00(...); // 0x007B1B00
uint32_t sub_007B1C90(...); // 0x007B1C90
uint32_t sub_007B2F60(...); // 0x007B2F60
uint32_t sub_007B3410(...); // 0x007B3410
uint32_t sub_007B3750(...); // 0x007B3750
uint32_t sub_007B3850(...); // 0x007B3850
uint32_t sub_007B38E0(...); // 0x007B38E0
uint32_t sub_007B3A00(...); // 0x007B3A00
uint32_t sub_007B3A70(...); // 0x007B3A70
uint32_t sub_007B3BE0(...); // 0x007B3BE0
uint32_t sub_007B4020(...); // 0x007B4020
uint32_t sub_007B4730(...); // 0x007B4730
uint32_t sub_007B4D50(...); // 0x007B4D50
uint32_t sub_007B5690(...); // 0x007B5690
uint32_t sub_007B56C0(...); // 0x007B56C0
uint32_t sub_007B5EC0(...); // 0x007B5EC0
uint32_t sub_007B62C0(...); // 0x007B62C0
uint32_t sub_007B62E0(...); // 0x007B62E0
uint32_t sub_007B6340(...); // 0x007B6340
uint32_t sub_007B63A0(...); // 0x007B63A0
uint32_t sub_007B6400(...); // 0x007B6400
uint32_t sub_007B6460(...); // 0x007B6460
uint32_t sub_007B64C0(...); // 0x007B64C0
uint32_t sub_007B6520(...); // 0x007B6520
uint32_t sub_007B65C0(...); // 0x007B65C0
uint32_t sub_007B8840(...); // 0x007B8840
uint32_t sub_007B88A0(...); // 0x007B88A0
uint32_t sub_007BC070(...); // 0x007BC070
uint32_t sub_007BC860(...); // 0x007BC860
uint32_t sub_007BC8B0(...); // 0x007BC8B0
uint32_t sub_007BCA40(...); // 0x007BCA40
uint32_t sub_007BD0A0(...); // 0x007BD0A0
uint32_t sub_007BDAA0(...); // 0x007BDAA0
uint32_t sub_007BDCF0(...); // 0x007BDCF0
uint32_t sub_007BDD30(...); // 0x007BDD30
uint32_t sub_007BF870(...); // 0x007BF870
uint32_t sub_007C0670(...); // 0x007C0670
uint32_t sub_007C0700(...); // 0x007C0700
uint32_t sub_007C1E70(...); // 0x007C1E70
uint32_t sub_007C2070(...); // 0x007C2070
uint32_t sub_007C2390(...); // 0x007C2390
uint32_t sub_007C2410(...); // 0x007C2410
uint32_t sub_007C25D0(...); // 0x007C25D0
uint32_t sub_007C2630(...); // 0x007C2630
uint32_t sub_007C27E0(...); // 0x007C27E0
uint32_t sub_007C2850(...); // 0x007C2850
uint32_t sub_007C28C0(...); // 0x007C28C0
uint32_t sub_007C2D70(...); // 0x007C2D70
uint32_t sub_007C2FF0(...); // 0x007C2FF0
uint32_t sub_007C3460(...); // 0x007C3460
uint32_t sub_007C3EA0(...); // 0x007C3EA0
uint32_t sub_007C4250(...); // 0x007C4250
uint32_t sub_007C4320(...); // 0x007C4320
uint32_t sub_007C4E00(...); // 0x007C4E00
uint32_t sub_007C5AB0(...); // 0x007C5AB0
uint32_t sub_007C5C50(...); // 0x007C5C50
uint32_t sub_007C5E10(...); // 0x007C5E10
uint32_t sub_007C6450(...); // 0x007C6450
uint32_t sub_007CDBC0(...); // 0x007CDBC0
uint32_t sub_007CE160(...); // 0x007CE160
uint32_t sub_007CFFB0(...); // 0x007CFFB0
uint32_t sub_007D12E0(...); // 0x007D12E0
uint32_t sub_007D4800(...); // 0x007D4800
uint32_t sub_007D5310(...); // 0x007D5310
uint32_t sub_007D5490(...); // 0x007D5490
uint32_t sub_007D8720(...); // 0x007D8720
uint32_t sub_007E4420(...); // 0x007E4420
uint32_t sub_007E4570(...); // 0x007E4570
uint32_t sub_007E61B0(...); // 0x007E61B0
uint32_t sub_007E69F0(...); // 0x007E69F0
uint32_t sub_007E89D0(...); // 0x007E89D0
uint32_t sub_007E8F40(...); // 0x007E8F40
uint32_t sub_007E9040(...); // 0x007E9040
uint32_t sub_007E9440(...); // 0x007E9440
uint32_t sub_007E9490(...); // 0x007E9490
uint32_t sub_007E94F0(...); // 0x007E94F0
uint32_t sub_007EA020(...); // 0x007EA020
uint32_t sub_007F41B0(...); // 0x007F41B0
uint32_t sub_007F4B30(...); // 0x007F4B30
uint32_t sub_007F88F0(...); // 0x007F88F0
uint32_t sub_007FB200(...); // 0x007FB200
uint32_t sub_007FB330(...); // 0x007FB330
uint32_t sub_007FB5B0(...); // 0x007FB5B0
uint32_t sub_007FB6A0(...); // 0x007FB6A0
uint32_t sub_007FB6C0(...); // 0x007FB6C0
uint32_t sub_007FB820(...); // 0x007FB820
uint32_t sub_007FB880(...); // 0x007FB880
uint32_t sub_007FC000(...); // 0x007FC000
uint32_t sub_007FC0C0(...); // 0x007FC0C0
uint32_t sub_00800C70(...); // 0x00800C70
uint32_t sub_00800E60(...); // 0x00800E60
uint32_t sub_008038F0(...); // 0x008038F0
uint32_t sub_00806260(...); // 0x00806260
uint32_t sub_00806760(...); // 0x00806760
uint32_t sub_00806B50(...); // 0x00806B50
uint32_t sub_00806BD0(...); // 0x00806BD0
uint32_t sub_00807100(...); // 0x00807100
uint32_t sub_008071F0(...); // 0x008071F0
uint32_t sub_00807290(...); // 0x00807290
uint32_t sub_00807300(...); // 0x00807300
uint32_t sub_00807380(...); // 0x00807380
uint32_t sub_008073B0(...); // 0x008073B0
uint32_t sub_00807BF0(...); // 0x00807BF0
uint32_t sub_00807D40(...); // 0x00807D40
uint32_t sub_008081F0(...); // 0x008081F0
uint32_t sub_00808340(...); // 0x00808340
uint32_t sub_00808390(...); // 0x00808390
uint32_t sub_008083E0(...); // 0x008083E0
uint32_t sub_00808940(...); // 0x00808940
uint32_t sub_0080BA90(...); // 0x0080BA90
uint32_t sub_0080BB90(...); // 0x0080BB90
uint32_t sub_0080C950(...); // 0x0080C950
uint32_t sub_00810440(...); // 0x00810440
uint32_t sub_00810A10(...); // 0x00810A10
uint32_t sub_008144B6(...); // 0x008144B6
uint32_t sub_00817520(...); // 0x00817520
uint32_t sub_0081EA60(...); // 0x0081EA60
uint32_t sub_00820670(...); // 0x00820670
uint32_t sub_008234F0(...); // 0x008234F0
uint32_t sub_0082FA54(...); // 0x0082FA54
uint32_t sub_00830CA0(...); // 0x00830CA0
uint32_t sub_00830E90(...); // 0x00830E90
uint32_t sub_008314E0(...); // 0x008314E0
uint32_t sub_00831650(...); // 0x00831650
uint32_t sub_00831F80(...); // 0x00831F80
uint32_t sub_00833670(...); // 0x00833670
uint32_t sub_00836240(...); // 0x00836240
uint32_t sub_008379F0(...); // 0x008379F0
uint32_t sub_00838050(...); // 0x00838050
uint32_t sub_00838CC0(...); // 0x00838CC0
uint32_t sub_00839100(...); // 0x00839100
uint32_t sub_00839140(...); // 0x00839140
uint32_t sub_00839180(...); // 0x00839180
uint32_t sub_008396C0(...); // 0x008396C0
uint32_t sub_00839BD0(...); // 0x00839BD0
uint32_t sub_00839C90(...); // 0x00839C90
uint32_t sub_00839CD0(...); // 0x00839CD0
uint32_t sub_00839DD0(...); // 0x00839DD0
uint32_t sub_0083A290(...); // 0x0083A290
uint32_t sub_0083A310(...); // 0x0083A310
uint32_t sub_0083A390(...); // 0x0083A390
uint32_t sub_0083A410(...); // 0x0083A410
uint32_t sub_0083AED0(...); // 0x0083AED0
uint32_t sub_0083AFA0(...); // 0x0083AFA0
uint32_t sub_0083B120(...); // 0x0083B120
uint32_t sub_0083B1A0(...); // 0x0083B1A0
uint32_t sub_0083B210(...); // 0x0083B210
uint32_t sub_0083BAC0(...); // 0x0083BAC0
uint32_t sub_00844880(...); // 0x00844880
uint32_t sub_00847890(...); // 0x00847890
uint32_t sub_00847CA0(...); // 0x00847CA0
uint32_t sub_00847D70(...); // 0x00847D70
uint32_t sub_008494D0(...); // 0x008494D0
uint32_t sub_00849890(...); // 0x00849890
uint32_t sub_00849910(...); // 0x00849910
uint32_t sub_008499E0(...); // 0x008499E0
uint32_t sub_00849AB0(...); // 0x00849AB0
uint32_t sub_0084F5E0(...); // 0x0084F5E0
uint32_t sub_008537D0(...); // 0x008537D0
uint32_t sub_008538A0(...); // 0x008538A0
uint32_t sub_00853AF0(...); // 0x00853AF0
uint32_t sub_00853CF0(...); // 0x00853CF0
uint32_t sub_00853F80(...); // 0x00853F80
uint32_t sub_00854010(...); // 0x00854010
uint32_t sub_008544C0(...); // 0x008544C0
uint32_t sub_00854600(...); // 0x00854600
uint32_t sub_00854810(...); // 0x00854810
uint32_t sub_00854890(...); // 0x00854890
uint32_t sub_00856EE0(...); // 0x00856EE0
uint32_t sub_00857030(...); // 0x00857030
uint32_t sub_0085A390(...); // 0x0085A390
uint32_t sub_00869910(...); // 0x00869910
uint32_t sub_00884F90(...); // 0x00884F90
uint32_t sub_00885AD0(...); // 0x00885AD0
uint32_t sub_00885CC0(...); // 0x00885CC0
uint32_t sub_00886270(...); // 0x00886270
uint32_t sub_00886490(...); // 0x00886490
uint32_t sub_008864B0(...); // 0x008864B0
uint32_t sub_008864F0(...); // 0x008864F0
uint32_t sub_00886730(...); // 0x00886730
uint32_t sub_00886790(...); // 0x00886790
uint32_t sub_008885D0(...); // 0x008885D0
uint32_t sub_008905C0(...); // 0x008905C0
uint32_t sub_00891070(...); // 0x00891070
uint32_t sub_0089E020(...); // 0x0089E020
uint32_t sub_0089FE10(...); // 0x0089FE10
uint32_t sub_008A2900(...); // 0x008A2900
uint32_t sub_008A3140(...); // 0x008A3140
uint32_t sub_008B2BC6(...); // 0x008B2BC6
uint32_t sub_008C68A1(...); // 0x008C68A1
uint32_t sub_008C6920(...); // 0x008C6920
uint32_t sub_008C69E3(...); // 0x008C69E3
uint32_t sub_008C6AED(...); // 0x008C6AED
uint32_t sub_008C6E50(...); // 0x008C6E50
uint32_t sub_008C6F7E(...); // 0x008C6F7E
uint32_t sub_008C70A0(...); // 0x008C70A0
uint32_t sub_008ECDF0(...); // 0x008ECDF0
uint32_t sub_008EFBE0(...); // 0x008EFBE0
uint32_t sub_008F0B00(...); // 0x008F0B00
uint32_t sub_008F0E60(...); // 0x008F0E60
uint32_t sub_008F0EE0(...); // 0x008F0EE0
uint32_t sub_008F1A20(...); // 0x008F1A20
uint32_t sub_008F1BDC(...); // 0x008F1BDC
uint32_t swprintf_s(...); // imported guest function
uint32_t wcscpy_s(...); // imported guest function
uint32_t wsprintfW(...); // imported guest function
uint32_t fpop(...); // imported guest function
uint32_t fpush(...); // imported guest function
uint32_t guest_rep_movs(...); // imported guest function
uint32_t guest_rep_stos(...); // imported guest function
    }
}
