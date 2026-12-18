// ---------------------------------------------------------------------------
// device_removed.cpp - 0x00841970, the DXUT device-removed handler
// (group scene-graph).
//
// Structure-first: the lift's call order, its critical-section guards and its
// HRESULT switch are kept; the SEH frame is documented, not modelled. Every
// helper name below is LIKELY - the roles are inferred from the call site and
// the address, not from RTTI.
// ---------------------------------------------------------------------------
#include "mkdx/render/scene_graph.h"
namespace render {
// --- helpers of the application-side object (all LIKELY names) -------------
void *GetProcessSingleton();                                  // 0x0083AFA0
void SetObjectField2C0(void *object, u32 value);               // 0x00839740
u32 GetObjectField2C0(void *object);                           // 0x00839780
u8 GetObjectByte2FE(void *object);                             // 0x00839B10
u32 GetObjectField35C(void *object);                           // 0x0083A790
u32 GetObjectField370(void *object);                           // 0x0083A8D0
f32 GetTimeAccumulator(void *object);                          // 0x00839B50
u8 IsDevicePresent(void *object);                             // 0x0083A050
void *GetDevicePointer(void *object);                          // 0x0083AB50
void *GetDevicePointer2(void *object);                         // 0x0083ABD0
void BuildDeviceDesc(void *object);                            // 0x0083ADD0
const char *BuildDeviceMessage(void *statusWord);              // 0x0083B1A0 result
void *CreateDeviceResource(void *object);                      // 0x0083B0E0
void FormatDeviceMessage(void *object, const char *message);   // 0x0083B1A0
f32 GetFrameDelta(void);                                      // 0x0083B2D0
u16 *GetDeviceStatus(void *object);                            // 0x0083B370
bool IsRenderingActive(void *object);                          // 0x0083B3B0
bool IsRenderingPaused(void *object);                          // 0x0083B3F0
s32 ShowMessageBox(u32 flags, const char *caption, const char *text, u32 type); // 0x0083DF20
s32 ResetDevice();                                            // 0x00841720
void ResetRenderState();                                      // 0x00842D30
void ReleaseRenderTarget();                                   // 0x00843180
void ReleaseDepthStencil();                                   // 0x008435D0
void ReleaseSwapChain();                                      // 0x00844280
void ReportDeviceError(u32 error);                            // 0x008443C0
s32 QueryDeviceStatus();                                      // 0x008455B0
void ResetPipeline();                                         // 0x00845D00
void RaiseFatalError();                                       // 0x00846580
void InitTimer();                                             // 0x0086FAE0
void QueryTimer(double *a, double *b, f32 *c);                       // 0x0086FB90
void *GetDeviceInfo(void *object);                             // 0x00838E30
void SetDeviceError(void *object);                             // 0x00839040
bool IsDeviceReady(void *object);                              // 0x00839080
// Read-only import slots used indirectly (not named globals).
static void *const kMsgSlot = reinterpret_cast<void *>(0x009431C4);
static void *const kStatsSlot = reinterpret_cast<void *>(0x009435B8);
static void *const kAssertFormatSlot = reinterpret_cast<void *>(0x009434CC);
static void *const kAssertFailSlot = reinterpret_cast<void *>(0x00943658);
static void *const kErrorFormatSlot = reinterpret_cast<void *>(0x009434D4);
// Application state bits.
static u32 &ApplicationStateFlags()
{
    return *reinterpret_cast<u32 *>(0x00EC50F8);
}
// ---------------------------------------------------------------------------
// 0x00841970 - per-frame device-lost check.
//
// Order of the lift: read the app's +0x174/+0x17C under the critical
// section; query the rendering predicates; sample the timer into
// +0x298/+0x2A0/+0x2A8; reset the pipeline; query the device and interpret
// the HRESULT (0x87A0001, 0x887A0007 device reset, 0x887A0005 device
// removed, 0x80040908/0x80040903 DDERR codes); finally compare the
// +0x35C counter and raise on overflow.
// @lift 00841970
// @this stack
// @branches 42
// @indirect 21
// @delegatedGlobals 0x9431C4 0x9434CC 0x9434D4 0x9435B8 0x9A0140 0xA10C68 0xA10CAC 0xA57ABC 0xEC50D0 0xEC50F8
// ---------------------------------------------------------------------------
void HandleDeviceRemoved()
{
    // --- SEH prologue: /GS cookie and an SEH record (elided) ----------------
    void *app = GetProcessSingleton();          // 0x0083AFA0
    u32 child;
    if (g_lockInitialized != 0)                 // cmp byte ptr [0xA5C33F],0
        g_enterCriticalSection(g_criticalSection); // call [0x943170]
    child = *reinterpret_cast<u32 *>(static_cast<u8 *>(app) + 0x174);
    if (g_lockInitialized != 0)
        g_leaveCriticalSection(g_criticalSection); // call [0x94316C]
    if (child == 0)
        return;
    app = GetProcessSingleton();
    if (g_lockInitialized != 0)
        g_enterCriticalSection(g_criticalSection);
    void *device = *reinterpret_cast<void **>(static_cast<u8 *>(app) + 0x17C);
    if (g_lockInitialized != 0)
        g_leaveCriticalSection(g_criticalSection);
    if (device == nullptr)
        return;

    // Rendering predicates: active, else paused -> wake-up message.
    if (!IsRenderingActive(device) && IsRenderingPaused(device)) {
        void *singleton = GetProcessSingleton();
        if (IsDeviceReady(singleton)) {
            reinterpret_cast<void (*)(u32)>(*reinterpret_cast<void **>(kMsgSlot))(0x32);
        }
    }

    // Lazy timer initialisation.
    if ((ApplicationStateFlags() & 1) == 0) {
        ApplicationStateFlags() |= 1;
        InitTimer();                            // 0x0086FAE0
    }

    // Sample the frame timer.
    double timeA = 0.0;
    double timeB = 0.0;
    f32 timeC = 0.0f;
    QueryTimer(&timeA, &timeB, &timeC);          // 0x0086FB90

    void *singleton = GetProcessSingleton();
    if (GetObjectByte2FE(singleton) != 0) {      // 0x00839B10
        singleton = GetProcessSingleton();
        f32 delta = GetTimeAccumulator(singleton) + GetFrameDelta(); // 0x00839B50 + 0x0083B2D0
        timeA += delta;
    }

    // Store the sampled values under the lock.
    singleton = GetProcessSingleton();
    if (g_lockInitialized != 0)
        g_enterCriticalSection(g_criticalSection);
    *reinterpret_cast<double *>(static_cast<u8 *>(singleton) + 0x298) = timeA;
    if (g_lockInitialized != 0)
        g_leaveCriticalSection(g_criticalSection);

    singleton = GetProcessSingleton();
    if (g_lockInitialized != 0)
        g_enterCriticalSection(g_criticalSection);
    *reinterpret_cast<double *>(static_cast<u8 *>(singleton) + 0x2A0) = timeB;
    if (g_lockInitialized != 0)
        g_leaveCriticalSection(g_criticalSection);

    singleton = GetProcessSingleton();
    if (g_lockInitialized != 0)
        g_enterCriticalSection(g_criticalSection);
    *reinterpret_cast<f32 *>(static_cast<u8 *>(singleton) + 0x2A8) = timeC;
    if (g_lockInitialized != 0)
        g_leaveCriticalSection(g_criticalSection);

    // Reset the pipeline.
    ResetRenderState();                         // 0x00842D30
    ResetPipeline();                            // 0x00845D00
    ReleaseSwapChain();                         // 0x00844280

    // Device query and notification.
    singleton = GetProcessSingleton();
    void *deviceObject = reinterpret_cast<void *>(GetObjectField370(singleton)); // 0x0083A8D0
    if (deviceObject != nullptr) {
        GetProcessSingleton();
        void *desc = GetDevicePointer2(singleton); // 0x0083ABD0
        if (GetObjectByte2FE(deviceObject) != 0) {  // 0x0083A050 style predicate
            void *resource = CreateDeviceResource(desc); // 0x0083B0E0
            if (resource != nullptr) {
                // virtual call: slot at [resource] with (double, float)
                void **vtable = *reinterpret_cast<void ***>(resource);
                reinterpret_cast<void (*)(void *, double, f32)>(
                    vtable[0])(resource, timeA, timeC);
                if (CreateDeviceResource(desc) == nullptr)
                    return;
            }
        }
    }

    singleton = GetProcessSingleton();
    if (!IsDevicePresent(singleton)) {           // 0x0083A050
        singleton = GetProcessSingleton();
        void *target = GetDevicePointer(singleton); // 0x0083AB50
        if (target != nullptr) {
            void *desc = GetDevicePointer2(singleton); // 0x0083ABD0
            BuildDeviceDesc(GetDeviceInfo(GetProcessSingleton())); // 0x0083ADD0
            void **vtable = *reinterpret_cast<void ***>(target);
            reinterpret_cast<void (*)(void *, double, f32)>(
                vtable[0])(target, timeA, timeC);
            if (CreateDeviceResource(desc) == nullptr)
                return;
        }
    }

    // --- device status and HRESULT handling --------------------------------
    s32 status;
    if (IsDeviceReady(GetProcessSingleton()))    // 0x00839080
        status = 1;
    else
        status = *reinterpret_cast<s32 *>(
            static_cast<u8 *>(GetDeviceInfo(GetProcessSingleton())) + 0x54);

    singleton = GetProcessSingleton();
    void *info = GetDeviceInfo(singleton);        // 0x00838E30
    u32 context = *reinterpret_cast<u32 *>(static_cast<u8 *>(info) + 0x50);
    void *owner = *reinterpret_cast<void **>(device);
    s32 (*query)(void *, u32, s32) =
        reinterpret_cast<s32 (*)(void *, u32, s32)>(
            *reinterpret_cast<void **>(static_cast<u8 *>(owner) + 0x20));
    s32 result = query(device, context, status);

    switch (result) {
    case static_cast<s32>(0x087A0001u):           // not the error case
        SetDeviceError(GetProcessSingleton());   // 0x00839040 (push 0 first)
        break;
    case static_cast<s32>(0x887A0007u):           // DXGI_ERROR_DEVICE_RESET
        result = ResetDevice();                  // 0x00841720
        if (result < 0) {
            if (result == static_cast<s32>(0x80040908) ||
                result == static_cast<s32>(0x80040903)) {
                ReportDeviceError(static_cast<u32>(result)); // 0x008443C0
                break;
            }
            // generic failure path: message box with (0, 1, 0, 0, eax)
            ShowMessageBox(0, nullptr, nullptr, 1); // 0x0083DF20
            break;
        }
        break;
    case static_cast<s32>(0x887A0005u): {         // DXGI_ERROR_DEVICE_REMOVED
        result = QueryDeviceStatus();            // 0x008455B0
        if (result < 0) {
            // Format the reason into the local buffer and show the message.
            reinterpret_cast<int (*)(char *, unsigned, const char *)>(
                *reinterpret_cast<void **>(kErrorFormatSlot))(
                reinterpret_cast<char *>(static_cast<void *>(&timeC)), 0x200,
                reinterpret_cast<const char *>(0x00A10C68));
            singleton = GetProcessSingleton();
            if (g_lockInitialized != 0)
                g_enterCriticalSection(g_criticalSection);
            *reinterpret_cast<u32 *>(static_cast<u8 *>(singleton) + 0x308) = 0xB;
            if (g_lockInitialized != 0)
                g_leaveCriticalSection(g_criticalSection);
            u16 *statusWord = GetDeviceStatus(GetProcessSingleton()); // 0x0083B370
            if (*statusWord != 0) {
                const char *message = BuildDeviceMessage(statusWord);
                reinterpret_cast<void (*)(const char *)>(
                    *reinterpret_cast<void **>(kStatsSlot))(message);
            } else {
                const char *message = BuildDeviceMessage(statusWord);
                reinterpret_cast<void (*)(const char *)>(
                    *reinterpret_cast<void **>(kStatsSlot))(message);
            }
            break;
        }
        break;
    }
    default:
        if (result < 0) {
            // negative DDERR-style result
            break;
        }
        break;
    }

    // --- final bookkeeping --------------------------------------------------
    singleton = GetProcessSingleton();
    SetObjectField2C0(singleton, GetObjectField2C0(singleton) + 1); // 0x00839780 then 0x00839740
    ReleaseRenderTarget();                      // 0x00843180
    ReleaseDepthStencil();                      // 0x008435D0
    singleton = GetProcessSingleton();
    if (GetObjectField35C(singleton) != 0) {      // 0x0083A790
        singleton = GetProcessSingleton();
        if (GetObjectField35C(singleton) <
            static_cast<u32>(reinterpret_cast<uintptr_t>(device)))
            RaiseFatalError();                  // 0x00846580
    }
}
}
