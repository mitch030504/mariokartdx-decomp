#pragma once
// D3D10 module loader and DXGI factory bootstrap (B12-render continuation 4).
#include <stdint.h>
namespace render {
// Partial view of the process singleton returned by GetProcessSingleton
// (0x0083AFA0): only the two fields this slice touches are established.
struct ProcessSingleton {
    uint8_t pad000[0x160]; // +0x00
    uint8_t factoryReady; // +0x160 LIKELY: DXGI factory availability flag
    uint8_t pad161[3];    // +0x161
    void*   dxgiFactory;  // +0x164 IDXGIFactory*
};
ProcessSingleton* GetProcessSingleton(); // 0x0083AFA0
// Win32 entry points resolved at runtime and kept in the table at 0x943158.
extern void* (*g_pfnLoadLibraryW)(const wchar_t* name);          // 0x0094315C
extern void* (*g_pfnGetProcAddress)(void* module, const char* name); // 0x00943158
extern void (*g_pfnLeaveCriticalSection)(void* lock);             // 0x0094316C
extern void (*g_pfnEnterCriticalSection)(void* lock);             // 0x00943170
// Nonzero when the D3D10 lock is taken around singleton reads/writes.
extern uint8_t g_lockEnabled;        // 0x00A5C33F
extern uint8_t g_d3d10Lock[0x18];    // 0x00EABAAC CRITICAL_SECTION bytes
// IID_IDXGIFactory {7B7166EC-21C7-44AE-B21A-C9AE321AE369}, read from the PE.
extern const uint8_t g_iidIDXGIFactory[16]; // 0x00A10F6C
// Loaded modules (null until the loader ran).
extern void* g_hD3D10;   // 0x00EAF9B8
extern void* g_hDXGI;    // 0x00EAF9B0
extern void* g_hD3D10_1; // 0x00EAF9BC
// Resolved exports, stored by D3d10LoadModules (0x008705A0).
extern int32_t (*g_pfnCreateDXGIFactory)(const void* iid, void** out); // 0x00EAF9B4
extern void* g_pfnD3D10CreateStateBlock;              // 0x00EAF9C0
extern void* g_pfnD3D10CreateDevice;                  // 0x00EAF9C4
extern void* g_pfnD3D10CreateDevice1;                 // 0x00EAF9C8
extern void* g_pfnD3D10StateBlockMaskUnion;           // 0x00EAF9CC
extern void* g_pfnD3D10StateBlockMaskIntersect;       // 0x00EAF9D0
extern void* g_pfnD3D10StateBlockMaskDifference;      // 0x00EAF9D4
extern void* g_pfnD3D10StateBlockMaskEnableCapture;   // 0x00EAF9D8
extern void* g_pfnD3D10StateBlockMaskDisableCapture;  // 0x00EAF9DC
extern void* g_pfnD3D10StateBlockMaskEnableAll;       // 0x00EAF9E0
extern void* g_pfnD3D10StateBlockMaskDisableAll;      // 0x00EAF9E4
extern void* g_pfnD3D10StateBlockMaskGetSetting;      // 0x00EAF9E8
}
