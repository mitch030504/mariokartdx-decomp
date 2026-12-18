// ---------------------------------------------------------------------------
// d3d10.h - d3d10 group (continuation pass cont-backend2-res).
//
// Window/monitor code around the D3D10 device: structures and bodies lifted
// from the render band. Field offsets are guest byte offsets.
// ---------------------------------------------------------------------------
#pragma once
#include "Common.h"
namespace render {
// D3D10-related globals cleared when the device goes away (0x0076FA80).
extern GuestPtr g_d3d10Device;                 // 0x00EABAA8 (shared with Common.h)
extern GuestPtr g_d3d10DeviceAux;              // 0x00EAB89C
extern GuestPtr g_d3d10DeviceAux2;             // 0x00EABAA4
// Double-indirected thread-pump holder read by the texture loader 0x00836E10.
extern GuestPtr g_threadPumpHolder;           // 0x00EC374C
// Critical-section state initialised by 0x00838CC0.
extern u8 g_lockInitialized;                  // 0x00A5C33F
extern u8 g_criticalSection[0x18];             // 0x00EABAAC
extern void (*g_initCriticalSection)(void *, u32); // 0x00943164 (import slot)
extern f32 g_renderStateDefaultValue;          // 0x00992668
// 0x0086C77F - interior label of the D3D10 setup routine at 0x0086C000
// (the symbol map lists it as mid_entry_of_0086C000_0086C77F).
void D3D10SetupContinuation();
// The 0x1E88-byte render-state object initialised by 0x00838CC0 (this in ESI).
// Only the offsets touched by the lifted bodies are named; everything else is
// padding. The object is zeroed as a whole first, so the padding is exact.
struct RenderState {
    u8 pad000[0x1F0];                          // +0x000..+0x1F0
    f32 field_1F0[0x12];                       // +0x1F0..+0x238 18 floats from [0x992668]
    u8 pad238[0x91];                           // +0x238..+0x2C9
    u8 flag_2C9;                              // +0x2C9 set to 1 by init
    u8 pad2CA;                                // +0x2CA
    u8 flag_2CB;                              // +0x2CB set to 1 by init
    u8 pad2CC[0x2B];                           // +0x2CC..+0x2F7
    u32 flags_2F7;                            // +0x2F7 written as dword 0x01010101
    u8 pad2FB[0xA];                           // +0x2FB..+0x305
    u8 flag_305;                              // +0x305 set to 1 by init
    u8 pad306[0x10];                           // +0x306..+0x316
    u8 flag_316;                              // +0x316 set to 1 by init
    u8 pad317[0x15];                           // +0x317..+0x32C
    u32 field_32C;                            // +0x32C set to -1 by init
    u32 field_330;                            // +0x330 set to -1 by init
    u8 pad334[4];                             // +0x334..+0x338
    u32 field_338;                            // +0x338 set to -1 by init
    u8 pad33C[4];                             // +0x33C..+0x340
    u32 field_340;                            // +0x340 set to -1 by init
    u32 field_344;                            // +0x344 set to -1 by init
    u8 pad348[0x18];                          // +0x348..+0x360
    u32 field_360;                            // +0x360 set to -1 by init
    u8 pad364[3];                             // +0x364..+0x367
    u8 flag_367;                              // +0x367 set to 1 by init
};
// 0x00838CC0 - initialise the render state: lock section, zero 0x1E88 bytes,
// reset every mode array to [0x992668] and every "invalid" id to -1.
void RenderStateInit(RenderState *state);     // this in ESI
// 0x0086C81C - call the render-state init then continue in the middle of the
// 0x0086C000 D3D10 setup routine (interior label 0x0086C77F).
void D3D10InitThenContinue();
// 0x0076FA80 - clear the D3D10 device globals when the device is gone.
void ClearD3D10Globals(u32 deviceGone);
}
namespace d3d10 {
// /GS cookie (compiler global, read in the prologue).
extern u32 g_securityCookie;                  // 0x00A57ABC
// List returned by 0x0086CA00: pointer array at +0x00, count at +0x04; the
// caller offsets the result by +0x38.
struct MonitorList {
    GuestPtr array0;                         // +0x00
    u32 count4;                               // +0x04
};
// One monitor record: an 8-byte entry array at +0x22C and its count at +0x230.
struct MonitorItem {
    u8 pad000[0x22C];                         // +0x000..+0x22C
    GuestPtr array22C;                       // +0x22C
    u32 count230;                             // +0x230
};
struct MonitorEntry {
    u32 field0;                               // +0x00
    u32 field4;                               // +0x04 copied out on a match
    u8 pad008[4];                             // +0x08
    GuestPtr field8;                         // +0x08 object with a vtable
};
// Local monitor-query frame: the compared dword at +0x00 sits just before the
// MONITORINFOEXW-shaped record whose cbSize is the +0x08 dword (0x68).
struct MonitorFrame {
    u32 compared;                             // +0x00 written by the query
    u8 pad004[4];                             // +0x04
    u32 size;                                 // +0x08 cbSize = 0x68
    u8 info[0x64];                            // +0x0C rest of MONITORINFOEXW
};
// 0x00870740 - GetMonitorInfoW-shaped query (symbol map: msg_getmonitorinfow).
void GetMonitorInfoW(void *monitorInfo, u32 handle);
// 0x0086CA00 - monitor list access (symbol map: no name).
MonitorList *EnumerateMonitors();
// 0x008C68A1 - __security_check_cookie (/GS epilogue).
void SecurityCheckCookie();
// 0x008454D0 - walk the monitor list and return the entry whose object equals
// the handle argument; S_OK with the +0x04 value stored through the out
// pointer, E_FAIL (0x80004005) when nothing matches.
u32 FindMonitorEntry(u32 handle, u32 *out);    // ret 4
}
