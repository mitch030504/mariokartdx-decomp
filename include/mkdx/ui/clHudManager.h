// ---------------------------------------------------------------------------
// clHudManager.h - HUD manager prefix used by the B19-ui batch
//
// RTTI clHudManager; the object is large (fields past +0xDF0). It carries a
// task-name-like string at +0x1C (size +0x2C, capacity +0x30) and a row of
// embedded sub-objects whose first word is a vtable. Only the members the
// reconstructed bodies touch are modelled.
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"

namespace mkdx {

void assign(void *string, const char *text);  // 0x00833670 (string in ESI)
void ReleaseHudSubObject(void *object);       // 0x006AD120

class clHudManager {
public:
    void ReleaseSubObject();           // 0x006A5D60
    const char *Name();                // 0x006A3140
    clHudManager *Release(bool deleteThis); // 0x006A4220 (slot 0)
    ~clHudManager();                   // 0x006A4250 (not reconstructed)
    void DestroyWidgets();             // 0x006A26D0
    void ResetModeValue();             // 0x0077B7A0

    uint8_t pad00[0x18];               // +0x00..0x18
    union { uint8_t widget18[0x4]; uint32_t widget18w; };             // +0x18  embedded sub-object (vtable at +0)
    uint8_t nameBuffer[0x10];          // +0x1C  char buffer (SSO-style)
    uint32_t nameSize;                // +0x2C
    uint32_t nameCapacity;            // +0x30
    uint8_t pad34[0x48];               // +0x34..0x7C
    int32_t field7C;                  // +0x7C
    uint8_t pad80[0xC];                // +0x80..0x8C
    int32_t field8C;                  // +0x8C
    uint8_t pad90[0x18];               // +0x90..0xA8
    uint8_t widgetA8[0x4];             // +0xA8
    uint8_t padAC[0xC0];               // +0xAC..0x16C
    union { uint8_t widget16C[0x4]; uint32_t widget16Cw; };            // +0x16C
    uint8_t pad170[0x8C];              // +0x170..0x1FC
    uint8_t widget1FC[0x4];            // +0x1FC
    uint8_t pad200[0x9C];              // +0x200..0x29C
    union { uint8_t widget29C[0x4]; uint32_t widget29Cw; };            // +0x29C
    uint8_t pad2A0[0x90];              // +0x2A0..0x330
    union { uint8_t widget330[0x4]; uint32_t widget330w; }; // +0x330
    uint8_t pad334[0xABC];             // +0x334..0xDF0
    void *fieldDF0;                   // +0xDF0
    void Construct(); // recovered from clHudEffectBase.cpp
    uint32_t widget180;            // +0x180
    uint8_t pad184[0x78];              // +0x184..0x1FC
    uint32_t widget2B0;            // +0x2B0
    uint8_t pad2B4[0x7C];              // +0x2B4..0x330
    uint32_t widget344;            // +0x344
    uint8_t pad348[0xAA8];             // +0x348..0xDF0
};

} // namespace mkdx
