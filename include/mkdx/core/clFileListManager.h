// ---------------------------------------------------------------------------
// clFileListManager.h - file list manager (vtable 0x009BAD48).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

// MSVC std::string layout (SSO threshold 0x10).
struct GuestString {
    union Storage {
        char sso[0x10];
        char *heap;
    } data;                             // +0x00
    u32 size;                           // +0x10
    u32 capacity;                       // +0x14
};

class clFileListManager {
public:
    clFileListManager();                // 0x006097D0 (this on the stack, ret 4)
    ~clFileListManager();               // 0x006098E0

    void *vtable;                       // +0x00
    GuestString name04;                 // +0x04
    GuestString name20;                 // +0x20
    GuestString name3C;                 // +0x3C
    GuestString name58;                 // +0x58
    u32 buffer74[0x82];                 // +0x74 (zeroed by the ctor)
};


} // namespace mkdx
