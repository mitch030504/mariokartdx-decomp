// ---------------------------------------------------------------------------
// pimpl.h - two pimpl-style objects whose vtables are 0x00A0F7D0 and
// 0x00A0F824, plus the descriptor getters returning 0x00A0F7AC / 0x00A0F7EC.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

// 0x00820660 / 0x00821560 - return the descriptors at 0x00A0F7AC / 0x00A0F7EC.
void *GetPimplDescriptorA();
void *GetPimplDescriptorB();

// 0x00820700 - deleting destructor of the object with vtable 0x00A0F7D0.
class PimplObjectA {
public:
    void *Release(bool deleting);  // 0x00820700 (object in ECX)
    void *vtable;                  // +0x00
};

// 0x00821600 - deleting destructor of the object with vtable 0x00A0F824.
class PimplObjectB {
public:
    void *Release(bool deleting);  // 0x00821600 (object in ECX)
    void *vtable;                  // +0x00
};

// 0x00607B20 - deleting destructor of the object with vtable 0x009BA930.
class PimplObjectC {
public:
    void *Release(bool deleting);  // 0x00607B20 (object in ECX)
    void *vtable;                  // +0x00
    u8 pad04[0x44];
    void *innerVtable48;           // +0x48
    void *handle4C;                // +0x4C
};

// 0x005F53E0 - deleting destructor of the object with vtable 0x009B4EBC.
class PimplObjectD {
public:
    void *Release(bool deleting);  // 0x005F53E0 (object in ECX)
    void *vtable;                  // +0x00
    u8 pad004[0x688];
    void *innerVtable68C;          // +0x68C
    void *handle690;               // +0x690
};

// 0x00820730 / 0x00821630 - vtable initialisers (group Pimpl, bodies pending).
void PimplVtableInitA();
void PimplVtableInitB();

} // namespace mkdx
