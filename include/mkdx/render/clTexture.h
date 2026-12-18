// ---------------------------------------------------------------------------
// clTexture.h - xelib::clResource / xelib::clTexture (group clTexture).
//
// RTTI  : xelib::clTexture, vtable 0x0099CF98, 8 slots, 0x144 bytes;
//         base xelib::clResource, vtable 0x0099CFBC.
// Layout: docs/validation/RE/types/full-1141/mkdx_types.h (CONFIRMED;
//         ctor 0x00836AD0, copy-ctor 0x00414B90, dtor body 0x00836B40).
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace xelib {

// Abstract resource interface. Only the vtable pointer is proven.
class clResource {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
};

// Texture resource: name, one COM texture and a cached descriptor.
class clTexture : public clResource {
public:
    void RegisterName(void *root, u32 index, void *outCount);
    void LoadSlots(void *arg1, void *arg2);
public:
    clTexture();                               // 0x00836AD0
    clTexture(const clTexture &other);         // 0x00414B90 (dest EAX, src EDX)
    ~clTexture();                              // 0x00836B40
    void ReleaseInterfaces();                  // 0x00836BD0
    bool LoadFromFile(const char *fileName);    // 0x00836C50
    bool LoadFromName(const char *name);        // 0x00836CD0
    bool LoadEx(void *a, void *b, const char *name); // 0x00836D40 (ret 0xC)
    bool CreateDefault();                      // 0x00836ED0
    void LoadVirtual(char *name, bool direct);  // 0x00412310 (ret 8)
    void Load4(void *a, void *b, bool cond, const char *name); // 0x00412340 (ret 0x10)
    bool SetType(s32 type);                    // 0x004123A0 (ret 4)
    bool LoadInternal(void *data, u32 size);    // 0x00836D80 (ret 4)
    bool LoadInternal2(void *data, u32 size);   // 0x00836E10 (ret 4)
    bool IsVolumeTexture();                    // 0x00836F20 LIKELY (desc1 == 9)
    bool IsCubeTexture();                      // 0x00836F70 LIKELY (desc1 == 8)

    u32 textureType;                           // +0x04 default 5
    char name[0x104];                          // +0x08 strcpy_s buffer
    GuestPtr texture;                          // +0x10C COM texture interface
    GuestPtr resourcePtr110;                   // +0x110 COM interface (released by dtor)
    GuestPtr resourcePtr114;                   // +0x114 COM interface (released by dtor)
    u32 desc0;                                 // +0x118 24-byte descriptor block
    u32 desc1;                                 // +0x11C
    u32 desc2;                                 // +0x120
    u32 desc3;                                 // +0x124
    u32 desc4;                                 // +0x128
    u32 desc5;                                 // +0x12C
    s32 hresult;                               // +0x130 E_NOTIMPL in ctor
    u8 isValid;                                // +0x134
    u8 dirtyFlag;                              // +0x135
    u8 pad136[2];                              // +0x136
    GuestPtr resourceView;                     // +0x138
    u32 imageWidth;                            // +0x13C
    u32 imageHeight;                           // +0x140
};

// Construct `count` clTexture elements at dst from a default texture
// (0x00414C70, dst in ESI, count in EDI).
void ConstructTextureArray(clTexture *dst, u32 count);

// Destroy a heap vector of clTexture elements (0x00677620). The element
// count lives at [this-4]; `flags` bit 1 destroys the elements, bit 0 frees
// the storage.
void *DestroyTextureVector(void *elements, int flags);

} // namespace xelib
