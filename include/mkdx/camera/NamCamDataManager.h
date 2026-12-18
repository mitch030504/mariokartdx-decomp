// ---------------------------------------------------------------------------
// NamCamDataManager.h - the NamCam capture/upload data singleton.
//
// RTTI NamCamDataManager, vtable 0x00A0DFFC, 1 slot. 0xDC0-byte object
// (size floored from the +0xDBC byte). Layout: type corpus (CONFIRMED) -
//   +0x04 data buffer (0x36EB0)     +0x08 entries_a[4] (0x14 each)
//   +0x58 textures_a[4] (0x144)     +0x568 texture_a
//   +0x6AC texture buffer (0x4150)  +0x6B0 entries_b[4]
//   +0x700 textures_b[4]           +0xC10 texture_b
//   +0xD54 active index (-1)       +0xD58 0x50-byte state buffer
//   +0xDA8/+0xDAC/+0xDB8 counters  +0xDBC flag
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace mkdx {

// 0x144-byte xelib texture object (ctor 0x00836AD0, dtor 0x00836B40).
class clTexture {
public:
    virtual void Slot0();
    virtual void Release();                // slot 1 (+0x04)
    u8 pad04[0x140];                       // +0x04..0x144
};

// 0x14-byte element of the two namcam entry arrays (ctor 0x00892D20).
struct NamcamEntry14 {
    u32 field00;                           // +0x00
    u8 reserved04[0x10];                    // +0x04
};

// Array helper element signatures.
typedef void (*ArrayElemFn)(void *);

void ConstructArray(void *dst, std::size_t elemSize, u32 count,
                    ArrayElemFn ctor);     // 0x008C6920
void DestroyArray(void *first, std::size_t elemSize, u32 count,
                  ArrayElemFn dtor);       // 0x008C69E3
void clTextureCtor(void *texture);          // 0x00836AD0
void clTextureDtor(void *texture);          // 0x00836B40
void EntryCtor(void *entry);                // 0x00892D20
void EntryDtor(void *entry);                // 0x00889C90

class NamCamDataManager {
public:
    NamCamDataManager();                   // 0x00804290 (ctor)
    ~NamCamDataManager();                  // 0x008043E0 (dtor body)
    void Reset();                          // 0x00804500

    void *data_buffer;                     // +0x0004
    NamcamEntry14 entries_a[4];            // +0x0008
    clTexture textures_a[4];               // +0x0058
    clTexture texture_a;                   // +0x0568
    void *texture_buffer;                  // +0x06AC
    NamcamEntry14 entries_b[4];            // +0x06B0
    clTexture textures_b[4];               // +0x0700
    clTexture texture_b;                   // +0x0C10
    s32 active_index;                      // +0x0D54
    u8 buffer_0xd58[0x50];                  // +0x0D58
    u32 counter_a;                         // +0x0DA8
    u32 counter_b;                         // +0x0DAC
    u8 reserved_0DB0[8];                   // +0x0DB0
    u32 counter_c;                         // +0x0DB8
    u8 flag_d;                             // +0x0DBC
    u8 reserved_0DBD[3];                   // +0x0DBD
};

} // namespace mkdx
