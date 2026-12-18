// B12-render continuation 4: D3D10 module/proc loading and the DXGI factory.
#include <cstdint>
#include "mkdx/render/D3d10Init.h"
namespace render {
// @lift 008705A0
// @branches 8
// @indirect 15  (three LoadLibraryW and twelve GetProcAddress calls through the
//                runtime-resolved pointers at 0x94315C / 0x943158)
// @cc cdecl 0
//
// Resolves d3d10.dll, dxgi.dll and d3d10_1.dll and stores the exports the
// renderer later calls. Every string address below was read from the PE and is
// the literal shown. Quirk kept exactly: if ANY of the three module handles is
// already set the function reports success without loading the others.
bool D3d10LoadModules()
{
    if (g_hD3D10 != nullptr || g_hDXGI != nullptr || g_hD3D10_1 != nullptr) {
        return true;                                          // 0x008705F5
    }
    void* module = g_pfnLoadLibraryW(L"d3d10.dll");             // 0x00A137E4
    g_hD3D10 = module;                                         // 0x008705DC
    if (module != nullptr) {                                   // 0x008705E3
        g_pfnD3D10CreateStateBlock = g_pfnGetProcAddress(module, "D3D10CreateStateBlock"); // 0xA137F8
        g_pfnD3D10CreateDevice = g_pfnGetProcAddress(module, "D3D10CreateDevice");         // 0xA13810
        g_pfnD3D10StateBlockMaskUnion = g_pfnGetProcAddress(module, "D3D10StateBlockMaskUnion"); // 0xA13824
        g_pfnD3D10StateBlockMaskIntersect = g_pfnGetProcAddress(module, "D3D10StateBlockMaskIntersect"); // 0xA13840
        g_pfnD3D10StateBlockMaskDifference = g_pfnGetProcAddress(module, "D3D10StateBlockMaskDifference"); // 0xA13860
        g_pfnD3D10StateBlockMaskEnableCapture = g_pfnGetProcAddress(module, "D3D10StateBlockMaskEnableCapture"); // 0xA13880
        g_pfnD3D10StateBlockMaskDisableCapture = g_pfnGetProcAddress(module, "D3D10StateBlockMaskDisableCapture"); // 0xA138A4
        g_pfnD3D10StateBlockMaskEnableAll = g_pfnGetProcAddress(module, "D3D10StateBlockMaskEnableAll"); // 0xA138C8
        g_pfnD3D10StateBlockMaskDisableAll = g_pfnGetProcAddress(module, "D3D10StateBlockMaskDisableAll"); // 0xA138E8
        g_pfnD3D10StateBlockMaskGetSetting = g_pfnGetProcAddress(module, "D3D10StateBlockMaskGetSetting"); // 0xA13908
    }
    module = g_pfnLoadLibraryW(L"dxgi.dll");                    // 0x00A13928
    g_hDXGI = module;                                          // 0x008706A5
    if (module != nullptr) {                                   // 0x008706AC
        g_pfnCreateDXGIFactory = reinterpret_cast<int32_t (*)(const void*, void**)>(
            g_pfnGetProcAddress(module, "CreateDXGIFactory"));  // 0xA1393C
    }
    module = g_pfnLoadLibraryW(L"d3d10_1.dll");                 // 0x00A13950
    g_hD3D10_1 = module;                                       // 0x008706C2
    if (module != nullptr) {                                   // 0x008706C9
        g_pfnD3D10CreateDevice1 = g_pfnGetProcAddress(module, "D3D10CreateDevice1"); // 0xA13968
    }
    return g_hDXGI != nullptr && g_hD3D10 != nullptr;           // 0x008706D8
}
// @lift 0083ECF0
// @branches 12
// @indirect 9   (EnterCriticalSection x4, LeaveCriticalSection x3,
//                CreateDXGIFactory x1, LeaveCriticalSection reloaded x1)
// @cc cdecl 0
//
// Ensures the process singleton owns an IDXGIFactory: loads the D3D10 modules
// first if needed, calls CreateDXGIFactory(IID_IDXGIFactory) when the factory
// pointer is still null, publishes the result at singleton+0x164 and records
// availability at +0x160. Returns S_OK (0) or 0x80040901 on failure.
int32_t EnsureDxgiFactory()
{
    ProcessSingleton* app = GetProcessSingleton();          // 0x0083ECF7
    if (g_lockEnabled) {                                    // 0x0083ECFC
        g_pfnEnterCriticalSection(g_d3d10Lock);              // [0x943170]
    }
    void* factory = app->dxgiFactory;                       // 0x0083ED1B
    if (g_lockEnabled) {                                    // 0x0083ED14
        g_pfnLeaveCriticalSection(g_d3d10Lock);              // [0x94316C]
    }
    if (factory != nullptr) {                               // 0x0083ED33
        return 0;                                           // 0x0083EDFA
    }
    if (D3d10LoadModules()) {                               // 0x0083ED39
        if (g_pfnCreateDXGIFactory != nullptr) {             // 0x0083ED49
            g_pfnCreateDXGIFactory(&g_iidIDXGIFactory, &factory); // 0x0083ED54
        }
    }
    app = GetProcessSingleton();                            // 0x0083ED59
    if (g_lockEnabled) {                                    // 0x0083ED5E
        g_pfnEnterCriticalSection(g_d3d10Lock);
    }
    app->dxgiFactory = factory;                             // 0x0083ED77
    void (*leave)(void*) = g_pfnLeaveCriticalSection;       // 0x0083ED7D
    if (g_lockEnabled) {                                    // 0x0083ED83
        leave(g_d3d10Lock);
    }
    if (factory != nullptr) {                               // 0x0083ED90
        app = GetProcessSingleton();                        // 0x0083ED92
        if (g_lockEnabled) {                                // 0x0083ED97
            g_pfnEnterCriticalSection(g_d3d10Lock);
        }
        app->factoryReady = 1;                              // 0x0083EDB0
        if (g_lockEnabled) {                                // 0x0083EDB7
            leave(g_d3d10Lock);                             // [0x94316C]
        }
        return 0;                                           // 0x0083EDC0
    }
    app = GetProcessSingleton();                            // 0x0083EDCC
    if (g_lockEnabled) {                                    // 0x0083EDD1
        g_pfnEnterCriticalSection(g_d3d10Lock);
    }
    app->factoryReady = 0;                                  // 0x0083EDEA
    if (g_lockEnabled) {                                    // 0x0083EDF1
        leave(g_d3d10Lock);
    }
    return static_cast<int32_t>(0x80040901u);               // 0x0083EDC2
}
}
