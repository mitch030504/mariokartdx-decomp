// ---------------------------------------------------------------------------
// d3d10.cpp - d3d10 group (continuation pass cont-backend2-res).
// ---------------------------------------------------------------------------
#include "mkdx/render/d3d10.h"
#include "mkdx/render/clTexture.h"
namespace render {
using mkdx::g_liveBlockCount;
using mkdx::g_securityCookie;
// Critical-section state shared by the render subsystem.
u8 g_lockInitialized;                          // 0x00A5C33F
u8 g_criticalSection[0x18];                     // 0x00EABAAC
void (*g_initCriticalSection)(void *, u32);     // 0x00943164 (import slot)
f32 g_renderStateDefaultValue;                 // 0x00992668
// D3D10 device globals (0x00EABAA8 is also declared in Common.h).
GuestPtr g_d3d10Device;                         // 0x00EABAA8
GuestPtr g_d3d10DeviceAux;                      // 0x00EAB89C
GuestPtr g_d3d10DeviceAux2;                     // 0x00EABAA4
// Imports used by the texture loaders.
extern s32 (*g_createTextureFromMemory)(void *, void *, u32, void *,
                                        void *, void *, void *); // 0x00943770
extern s32 (*g_getImageInfo)(void *, u32, void *, void *,
                             void *);                           // 0x00943774
// 0x00838CC0 - initialise the 0x1E88-byte render state.
// Original ABI: `this` in ESI, no stack arguments.
// @lift 00838CC0
// @this esi
// @class RenderState
// @branches 0
// @indirect 1   (InitializeCriticalSectionAndSpinCount through [0x943164])
// @delegated 0x1F4..0x234   (18 identical float stores through the array)
// @delegatedGlobals 0xA57ABC
void RenderStateInit(RenderState *state)
{
    g_initCriticalSection(g_criticalSection, 1000); // [0x00943164]
    g_lockInitialized = 1;                          // 0x00A5C33F

    mkdx::Memset(state, 0, 0x1E88);                  // 0x008C6F7E

    f32 value = g_renderStateDefaultValue;           // 0x00992668
    for (int i = 0; i < 0x12; ++i)
        state->field_1F0[i] = value;

    state->flags_2F7 = 0x01010101;                   // unaligned dword write
    state->flag_2C9 = 1;
    state->flag_2CB = 1;
    state->flag_305 = 1;
    state->flag_316 = 1;
    state->flag_367 = 1;
    state->field_32C = 0xFFFFFFFF;
    state->field_330 = 0xFFFFFFFF;
    state->field_338 = 0xFFFFFFFF;
    state->field_340 = 0xFFFFFFFF;
    state->field_344 = 0xFFFFFFFF;
    state->field_360 = 0xFFFFFFFF;
}
// 0x0076FA80 - when the device is gone, clear the D3D10 globals.
// @lift 0076FA80
// @this none
// @branches 1
// @indirect 0
void ClearD3D10Globals(u32 deviceGone)
{
    if (deviceGone != 0) {
        g_d3d10Device = 0;                          // 0x00EABAA8
        g_d3d10DeviceAux = 0;                       // 0x00EAB89C
        g_d3d10DeviceAux2 = 0;                      // 0x00EABAA4
    }
}
// 0x0086C81C - initialise the render state, then continue in the middle of the
// 0x0086C000 D3D10 setup routine (0x0086C77F is an interior label).
// Original ABI: no stack arguments; the state pointer arrives in ESI.
// @lift 0086C81C
// @this none
// @branches 0
// @indirect 0
void D3D10InitThenContinue(RenderState *state)
{
    RenderStateInit(state);                        // 0x00838CC0
    D3D10SetupContinuation();                       // 0x0086C77F
}
}
namespace xelib {
using namespace render;
// 0x00836D80 - load the texture behind +0x10C from a memory image and cache
// its descriptor. Original ABI: `this` in ESI, the image pointer in EDI, the
// size as the only stack argument (ret 4).
// @lift 00836D80
// @this esi
// @class clTexture
// @branches 2
// @indirect 2   (D3DX10 texture/info imports through [0x943770]/[0x943774])
// @extra 0x10C   (the texture pointer is only reached through lea)
// @delegatedGlobals 0xA57ABC
bool clTexture::LoadInternal(void *data, u32 size)
{
    if (g_d3d10Device == 0)                      // 0x00EABAA8
        return false;

    s32 hr = g_createTextureFromMemory(           // [0x00943770]
        AsPointer(g_d3d10Device), data, size,
        nullptr, nullptr, &texture, nullptr);
    hresult = hr;                                // +0x130
    if (hr < 0)
        return false;

    u32 info[0xA];                               // [ebp-0x28]: image info
    hr = g_getImageInfo(data, size, nullptr, info, nullptr); // [0x00943774]
    hresult = hr;                                // +0x130 (re-stored by the original)
    if (hr < 0)
        return false;

    imageWidth = info[0];                        // +0x13C
    imageHeight = info[1];                       // +0x140
    return true;
}
// 0x00836E10 - load the texture through the thread pump when one is
// installed, else synchronously. Original ABI: `this` in ECX, the image
// pointer in EDX, the size as the only stack argument (ret 4).
// @lift 00836E10
// @this esi   (this arrives in ECX and is moved to ESI)
// @class clTexture
// @branches 3
// @indirect 2   (D3DX10 texture/info imports through [0x943770]/[0x943774])
// @extra 0x10C,0x130   (texture/hresult are only reached through lea)
// @delegatedGlobals 0xA57ABC
bool clTexture::LoadInternal2(void *data, u32 size)
{
    void *pump = *reinterpret_cast<void **>(AsPointer(g_threadPumpHolder)); // [0x00EC374C]
    if (pump == nullptr)
        return LoadInternal(data, size);          // 0x00836D80

    s32 hr = g_createTextureFromMemory(           // [0x00943770]
        AsPointer(g_d3d10Device), data, size,
        nullptr, pump, &texture, &hresult);
    if (hr < 0)
        return false;

    u32 info[0xA];                               // [ebp-0x28]: image info
    hr = g_getImageInfo(data, size, nullptr, info, nullptr); // [0x00943774]
    if (hr < 0)
        return false;

    imageWidth = info[0];                        // +0x13C
    imageHeight = info[1];                       // +0x140
    isValid = 1;                                 // +0x134
    return true;
}
}
namespace d3d10 {
// 0x008454D0 - query the monitor info for the handle argument, walk the
// monitor list, and return the +0x04 value of the first entry whose object
// matches the handle. Returns S_OK (0) on a match and E_FAIL (0x80004005)
// otherwise.
// Original ABI: handle at [ebp+8], out pointer in ECX (ret 4); /GS frame.
// @lift 008454D0
// @this none   (no object register: the arguments are the handle and ECX)
// @branches 5
// @indirect 1   (vtable +0x1C on the entry object)
// @delegatedGlobals 0xA57ABC   (/GS cookie read in the prologue)
u32 FindMonitorEntry(u32 handle, u32 *out)
{
    MonitorFrame frame;
    frame.size = 0x68;                         // +0x08 (MONITORINFOEXW cbSize)
    GetMonitorInfoW(&frame.size, handle);       // 0x00870740
    MonitorList *list = EnumerateMonitors();    // 0x0086CA00
    list = reinterpret_cast<MonitorList *>(
        reinterpret_cast<u8 *>(list) + 0x38);
    for (s32 i = 0; i < static_cast<s32>(list->count4); ++i) { // +0x04
        MonitorItem *item =
            reinterpret_cast<MonitorItem *>(
                AsPointer(reinterpret_cast<GuestPtr *>(AsPointer(list->array0))[i])); // +0x00
        for (s32 j = 0; j < static_cast<s32>(item->count230); ++j) { // +0x230
            MonitorEntry *entry = reinterpret_cast<MonitorEntry *>(
                AsPointer(reinterpret_cast<GuestPtr *>(
                    AsPointer(item->array22C))[j])); // +0x22C
            void *object = AsPointer(entry->field8); // +0x08
            void **vtable = *reinterpret_cast<void ***>(object);
            u32 value = 0;
            reinterpret_cast<void (*)(void *, u32 *)>(
                vtable[0x1C / 4])(object, &value);
            if (handle == frame.compared) {      // +0x00
                *out = entry->field4;            // +0x04
                return 0;
            }
        }
    }
    return 0x80004005;
}
}
