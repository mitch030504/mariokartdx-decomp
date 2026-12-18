// chunk4c_network_g - device interface enumeration (008B17B0).
#include "mkdx/net/chunk4c_network.h"
namespace mkdx {
    namespace net {
// ---------------------------------------------------------------------------
// @lift 008B17B0
// @branches 9
// @indirect 16
// @delegatedGlobals 0x00A57ABC
// ---------------------------------------------------------------------------
// network__member_008B17B0 (parent name; cdecl, one argument = a 0x628-byte
// output block, no ret N because the caller cleans).
//
// The import table names make the API shape CONFIRMED: build the interface
// GUID from the wide string at 0xA17268 (IIDFromString), enumerate the present
// device interfaces (SetupDiGetClassDevsW with
// DIGCF_PRESENT|DIGCF_DEVICEINTERFACE, SetupDiEnumDeviceInterfaces), get each
// interface path (SetupDiGetDeviceInterfaceDetailW twice: size probe, then
// fill), open it with CreateFileW(GENERIC_WRITE, share, OPEN_EXISTING), read
// two records with 0x8B16B0/0x8B15C0, close the handle, and on success run
// 0x8B1400 plus 0x8B12A0 into the output block. The setup list is destroyed at
// the end and the block's first dword is returned. On allocation or open
// failure it pops a MessageBoxA with a sprintf-ed message and returns 0.
uint32_t network__member_008B17B0(DeviceEnumOutput *out)
{
    GUID guid;                       // ebp-0x63C
    SpDeviceInterfaceData ifaceData; // ebp-0x658
    uint32_t interfaceIndex = 0;      // ebp-0x65C
    uint32_t requiredSize = 0;        // ebp-0x660
    uint32_t result = 0;              // ebp-0x664
    uint32_t recordA[0x80];           // ebp-0x40C second record
    uint32_t recordB[0x80];           // ebp-0x20C first record
    uint32_t recordC[0x80];           // ebp-0x60C third record
    uint32_t local62C = 0;            // ebp-0x62C index+1 handed to 0x8B12A0
    uint32_t local670 = 0;            // ebp-0x670 zero handed to 0x8B12A0
    uint8_t *detail = 0;              // malloc'ed interface detail
    void *devInfo = 0;
    void *device = 0;

    memset(out, 0, 0x628);                          // 008B17DE
    g_iidFromString((const wchar_t *)g_deviceClassGuidString,
                    &guid);                        // 008B17F2
    devInfo = g_setupDiGetClassDevs(&guid, 0, 0, 0x12); // 008B1803: DIGCF_PRESENT|DEVICEINTERFACE
    if (devInfo == (void *)0xFFFFFFFFu)             // 008B1811
        goto done;
    ifaceData.size_00 = 0x1C;                       // 008B182B: cbSize
    interfaceIndex = 0;                            // 008B1835
    if (!g_setupDiEnumDeviceInterfaces(devInfo, 0, &guid, 0,
                                      &ifaceData)) // 008B183B
        goto destroy;
    do {
        g_setupDiGetDeviceInterfaceDetail(devInfo, &ifaceData, 0, 0,
                                          &requiredSize, 0); // 008B1865
        detail = (uint8_t *)g_malloc(requiredSize);  // 008B1878
        if (detail == 0)                           // 008B1885
            goto messageBox;
        memset(detail, 0, requiredSize);            // 008B188F
        *(uint32_t *)detail = 6;                    // 008B18A0: cbSize field
        if (!g_setupDiGetDeviceInterfaceDetail(devInfo, &ifaceData, detail,
                                              requiredSize, &requiredSize,
                                              0)) { // 008B18B6
            --g_liveBlockCount;                    // 008B18C0
            g_free(detail);                        // 008B18C7
            goto next;
        }
        device = g_createFile((const wchar_t *)(detail + 4),
                              0x40000000 /* GENERIC_WRITE */, 2, 0, 3, 0,
                              0);                  // 008B18E5
        if (device == (void *)0xFFFFFFFFu) {        // 008B18ED
            --g_liveBlockCount;                    // 008B18F2
            g_free(detail);                        // 008B18F9
            goto next;
        }
        {
            uint32_t okA = uses_crt_008B16B0(
                (uint32_t)(uintptr_t)device, recordB); // 008B190C
            uint32_t okB = 0;
            if ((uint8_t)okA != 0)                  // 008B1916
                okB = uses_crt_008B15C0(
                    (uint32_t)(uintptr_t)device, recordA); // 008B1920
            g_closeHandle(device);                 // 008B1929
            if ((uint8_t)okA != 0) {                // 008B1931
                if (uses_cabinet_008B1400(recordB, recordC)) { // 008B1940
                    ++interfaceIndex;              // 008B1955
                    local62C = interfaceIndex;     // 008B196A
                    local670 = 0;                  // 008B198D
                    d3d10_resource__helper_008B12A0(
                        &result, 0, 0, 0xB9A, 0xC10, out, &local670,
                        &local62C, recordA);       // 008B1997
                }
            }
            (void)okB;
        }
        --g_liveBlockCount;                        // 008B199F
        g_free(detail);                            // 008B19A6
    next:                                          // 008B19B2
        ++interfaceIndex;                          // 008B19BB
    } while (g_setupDiEnumDeviceInterfaces(devInfo, 0, &guid, interfaceIndex,
                                          &ifaceData)); // 008B19D4
destroy:                                           // 008B19E2
    g_setupDiDestroyDeviceInfoList(devInfo);        // 008B19E3
    return result;                                 // 008B19E9
messageBox:                                        // 008B1A00
    g_changeDisplaySettings(0, 0);                  // 008B1A04
    g_sprintf((char *)g_errorBuffer, (const char *)g_errorFormat, detail,
              g_liveBlockCount);                   // 008B1A1C
    g_messageBox(0, (const char *)g_errorBuffer,
                 (const char *)g_errorCaption, 0x51000); // 008B1A36
done:                                              // 008B1A3C
    return 0;                                      // 008B1A43: xor eax, eax
}
    }
}
