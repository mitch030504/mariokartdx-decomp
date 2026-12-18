// ---------------------------------------------------------------------------
// d3d9.cpp - projection builder, singleton accessors, texture creation.
// ---------------------------------------------------------------------------
#include "mkdx/render/d3d9.h"
namespace render {
using mkdx::g_liveBlockCount;
using mkdx::g_free;
using mkdx::g_securityCookie;
u8 g_lockInitialized;                         // 0x00A5C33F
u8 g_criticalSection[0x18];                    // 0x00EABAAC
void (*g_enterCriticalSection)(void *);        // 0x00943170
void (*g_leaveCriticalSection)(void *);        // 0x0094316C
void *g_singletonFactory;                     // 0x00EAF990
void *g_deviceDescriptorSource;               // 0x00EAF488
// Import slots used by these bodies.
extern void (*g_d3dxMatrixPerspectiveOffCenter)(float *, float, float,
                                                float, float, float, float); // 0x00943794
extern s32 (*g_createDevice)(u32, void *);     // 0x00943764
extern void *g_appSingleton;                   // returned by 0x0083AFA0
// 0x008704D0 - predicate consulted before the singleton is created.
bool CanCreateSingleton();                    // 0x008704D0
void *GetProcessSingleton();                  // 0x0083AFA0
// 0x00838670 - build an off-centre perspective projection and copy it to the
// caller's matrix. Original ABI: six float arguments plus the destination on
// the stack; the import at 0x943794 does the math.
// @lift 00838670
// @this none
// @branches 0
// @indirect 1   (D3DX projection import through [0x943794])
// @delegatedGlobals 0xA57ABC,0x943794
void BuildProjectionOffCenter(float *out, float l, float r, float b,
                              float t, float zn, float zf)
{
    float matrix[16];
    g_d3dxMatrixPerspectiveOffCenter(matrix, l, r, b, t, zn, zf); // [0x943794]
    for (int i = 0; i < 16; ++i)
        out[i] = matrix[i];
}
// 0x0083B490 - return [singleton] with the lock held around the read.
// @lift 0083B490
// @this none
// @branches 2
// @indirect 2   (enter/leave through the import slots)
// @delegatedGlobals 0xA5C33F,0xEABAAC,0x943170,0x94316C
void *GetSingletonValue()
{
    GetOrCreateSingleton();                  // 0x0083EE10
    void *object = GetProcessSingleton();     // 0x0083AFA0
    if (g_lockInitialized)
        g_enterCriticalSection(g_criticalSection); // [0x00943170]
    void *value = *reinterpret_cast<void **>(object);
    if (g_lockInitialized)
        g_leaveCriticalSection(g_criticalSection); // [0x0094316C]
    return value;
}
// 0x0083EE10 - get the singleton object, creating it when the predicate says
// so; returns null when creation is not possible.
// @lift 0083EE10
// @this none
// @branches 8
// @indirect 5   (enter/leave through import slots, factory call)
// @delegatedGlobals 0xA5C33F,0xEABAAC,0x943170,0x94316C,0xEAF990
void *GetOrCreateSingleton()
{
    void *object = GetProcessSingleton();     // 0x0083AFA0
    if (g_lockInitialized)
        g_enterCriticalSection(g_criticalSection);
    void *value = *reinterpret_cast<void **>(object);
    if (g_lockInitialized)
        g_leaveCriticalSection(g_criticalSection);
    if (value != nullptr)
        return value;

    if (!CanCreateSingleton())               // 0x008704D0
        return reinterpret_cast<void *>(0x80040901); // E_OUTOFMEMORY-ish
    void *factory = g_singletonFactory;       // 0x00EAF990
    if (factory == nullptr)
        return reinterpret_cast<void *>(0x80040901);
    value = reinterpret_cast<void *(*)(u32)>(factory)(0x20);
    if (value == nullptr)
        return reinterpret_cast<void *>(0x80040901);

    if (g_lockInitialized)
        g_enterCriticalSection(g_criticalSection);
    *reinterpret_cast<void **>(object) = value;
    if (g_lockInitialized)
        g_leaveCriticalSection(g_criticalSection);
    return value;
}
// 0x00857240 - create the texture behind this+0x28: fill a 0x38-byte
// descriptor and submit it through device slot 0x14 (CreateTexture2D).
// Original ABI: the device/owner in EAX; returns 0 on success or the HRESULT.
// @lift 00857240
// @this eax
// @branches 1
// @indirect 2   (D3D10 device creation import, device vtable call)
// @delegated 0x28 (the texture pointer stored at this+0x28)
// @delegatedGlobals 0x943764,0xEAF488
s32 CreateDeviceTexture(void *device)
{
    u8 desc[0x38];
    void *textureSlot = static_cast<u8 *>(device) + 0x28;
    s32 hr = g_createDevice(0x20, textureSlot); // [0x00943764]
    if (hr < 0)
        return hr;

    mkdx::Memset(desc, 0, sizeof(desc));      // 0x008C6F7E
    void *deviceObject = *reinterpret_cast<void **>(textureSlot);
    void **objectVtable = *reinterpret_cast<void ***>(deviceObject);
    void *source = g_deviceDescriptorSource; // 0x00EAF488
    // Descriptor fields written by the original (D3D10_TEXTURE2D_DESC-ish).
    *reinterpret_cast<u32 *>(desc + 0x10) = 0x15;         // format-like
    *reinterpret_cast<u32 *>(desc + 0x24) = 1;
    *reinterpret_cast<u32 *>(desc + 0x28) = 1;
    *reinterpret_cast<u32 *>(desc + 0x2C) = reinterpret_cast<u32>(source);
    *reinterpret_cast<u32 *>(desc + 0x3C) = 0x80000000;

    s32 result = reinterpret_cast<s32 (*)(void *, u32, u8 *, void *, u32,
                                          u32, void *)>(objectVtable[0x14])(
        deviceObject, 0x44, desc, static_cast<u8 *>(device) + 0x2C,
        0, 1, nullptr);                      // 0x008572AE
    return result >= 0 ? 0 : result;
}
}
