// ---------------------------------------------------------------------------
// clLiveCameraPreview.h - xelib::clLiveCameraPreview (group
// clLiveCameraPreview, 10 functions)
//
// Corpus: RTTI xelib::clLiveCameraPreview, vtable 0x00A13A84, 6 slots, base
// IMFSourceReaderCallback. Allocation 0x0084BEC0 pushes 0x4001A8 (0x1A8
// header + 0x400000 inline frame buffer). The corpus confirms the fields up
// to +0x2C; the rest is named from the lifted accesses and marked LIKELY.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>
#include "runtime_support.h"

namespace mkdx {

// Minimal COM interface base (IMFSourceReaderCallback).
class IMFSourceReaderCallback {
public:
    virtual ~IMFSourceReaderCallback() {}   // slot 0
    virtual void Slot1() {}
    virtual void Slot2() {}
    virtual void Slot3() {}
    virtual void Slot4() {}
    virtual void Slot5() {}
};

// The frame object manipulated by 0x005DA530 / 0x005DF7D0. It is not
// proven to be clLiveCameraPreview: the offsets (+0x3C..+0x48, +0x78,
// +0x84..+0x90, +0xA0) only partially match the preview layout, so it is
// modelled separately and marked LIKELY.
class LivePreviewFrame {
public:
    void Update(/*eax*/ void *out);          // 0x005DA530
    void ComputeSize(/*eax*/ void *out);     // 0x005DF7D0

    uint8_t pad00[0x0C];
    uint32_t readFlag0C;        // +0x0C  bit 0 copied to out+0x2C
    uint8_t pad10[0x2C];
    uint32_t field3C;           // +0x3C
    uint32_t field40;           // +0x40
    uint32_t field44;           // +0x44
    uint32_t field48;           // +0x48
    uint8_t pad4C[0x2C];
    uint32_t mode78;           // +0x78
    uint8_t pad7C[0x08];
    uint32_t field84;          // +0x84
    uint32_t field88;          // +0x88
    uint32_t field8C;
    uint32_t field90;          // +0x90
    uint8_t pad94[0x0C];
    uint32_t fieldA0;          // +0xA0
};

// xelib::clLiveCameraPreview - vtable 0x00A13A84, 6 slots.
class clLiveCameraPreview : public IMFSourceReaderCallback {
public:
    clLiveCameraPreview();                 // 0x008717A0
    ~clLiveCameraPreview();                // 0x00871830

    void OnReadSample();                   // 0x00871E60
    int32_t ReadSample(int32_t flags, void *sample, uint32_t arg); // 0x00871EB0
    uint32_t AddRef();                     // 0x008720D0
    uint32_t Release();                    // 0x008720F0
    void Helper00872130(uint32_t a, uint32_t b, uint32_t d); // 0x00872130

    uint32_t vptr;             // +0x00  (COM interface pointer)
    uint8_t lock[24];          // +0x04  CRITICAL_SECTION (corpus)
    void *sourceReader;        // +0x1C  (corpus)
    void *mediaSource;         // +0x20  (corpus)
    void *mediaType;           // +0x24  (corpus)
    uint32_t refCount;         // +0x28  (corpus)
    uint8_t readPending;       // +0x2C  (corpus)
    uint8_t activeFlag;        // +0x2D
    uint8_t flushFlag;         // +0x2E
    uint8_t readDone;          // +0x2F
    uint32_t field30;          // +0x30
    uint32_t field34;          // +0x34
    uint32_t width;            // +0x38  LIKELY
    uint32_t height;           // +0x3C  LIKELY
    uint32_t stride;           // +0x40  LIKELY
    uint32_t format;           // +0x44  LIKELY
    uint32_t bufferSize;       // +0x48  LIKELY
    uint32_t field4C;          // +0x4C
    uint8_t pad50[0x13C];
    void *buffer18C;           // +0x18C
    uint8_t byte190;           // +0x190
    uint32_t field194;         // +0x194
    uint32_t field198;         // +0x198
    uint32_t field19C;         // +0x19C
    uint32_t field1A0;         // +0x1A0
    uint32_t field1A4;         // +0x1A4
    uint8_t frameBuffer[0x400000]; // +0x1A8  inline frame buffer (corpus)
};

// 0x0084BEC0 - returns the singleton, creating it (0x4001A8 bytes) on first
// use. Global slot: the pointer at EDI.
bool CreateLiveCameraPreview(clLiveCameraPreview **slot);

} // namespace mkdx
