// ---------------------------------------------------------------------------
// clInputManagerInterface.h - COM-ish interface at the root of clInputManager
//
// RTTI xelib::clInputManagerInterface, vtable 0x00A11320, 1 slot.
// clInputManager (+0x04 keyboard state, +0x08 pad state, +0x0C device list,
// +0x10 device config) derives from it.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

namespace mkdx {

// Minimal view of IDirectInput8W: only the IUnknown slots are used here.
class IDirectInput8W {
public:
    virtual int32_t QueryInterface(const void *iid, void **out); // slot 0
    virtual uint32_t AddRef();                                    // slot 1
    virtual uint32_t Release();                                   // slot 2
    virtual int32_t EnumDevices(uint32_t flags, void *callback,
                                void *ref, uint32_t devType);      // slot 3 (called at +0x10)
};

// DirectInput device interface: only the IUnknown + poll slots used by this
// batch are named.
class IDirectInputDevice8W {
public:
    virtual int32_t QueryInterface(const void *iid, void **out); // slot 0
    virtual uint32_t AddRef();                                    // slot 1
    virtual uint32_t Release();                                   // slot 2
    virtual int32_t GetCapabilities(void *caps);                  // slot 3
    virtual int32_t EnumObjects(void *cb, void *ref, uint32_t flags); // slot 4
    virtual int32_t SetProperty(const void *prop, const void *value); // slot 6
    virtual int32_t Acquire();                                    // slot 7
    virtual int32_t Unacquire();                                  // slot 8
    virtual int32_t GetDeviceState(uint32_t size, void *data);    // slot 9
    virtual int32_t SetDataFormat(const void *format);            // slot 11
    virtual int32_t SetCooperativeLevel(void *hwnd, uint32_t flags); // slot 13
    virtual int32_t Poll();                                      // slot 25
};

class clInputManagerInterface {
public:
    virtual ~clInputManagerInterface();                           // slot 0
    virtual clInputManagerInterface *Release(bool deleteThis);   // slot 1? (order not established)
};

// 0x0084DFB0 - DirectInput8Create(hInstance, 0x800, IID_IDirectInput8W,
//                                &g_pDirectInput, NULL). Returns success.
bool CreateDirectInput8();

// 0x0084DFE0 - release g_pDirectInput if it exists.
void ReleaseDirectInput8();

extern IDirectInput8W *g_pDirectInput;   // 0x00EAF48C
extern void *g_hInstance;               // 0x00EAF484

// DirectInput8Create import and the IID constant used by both copies of the
// creation routine (0x0042FFD0 and 0x0084DFB0).
extern int32_t (*g_DirectInput8Create)(void *hinst, uint32_t version,
                                       const void *iid, void **out,
                                       void *outer); // 0x00943018
extern const uint8_t g_IID_IDirectInput8W[16];    // 0x009450D0

} // namespace mkdx
