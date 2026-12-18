// ---------------------------------------------------------------------------
// clTestModeMenuICCheck.h - TestMode menu check object
// (RTTI class clTestModeMenuICCheck; vtable 0x00A0EEA8).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Fields are the ones the reconstructed bodies touch, named by offset only.
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"

namespace mkdx {

extern void *g_screenRoot;             // 0x00EC29C0  global screen object (+0x04 width)
extern void *g_renderRoot;             // 0x00EC3734  render-state owner

// The sub-object owned at clTestModeMenuICCheck::+0x04.
struct TestModeSubObject {
    uint8_t pad00[0x04];               // +0x00
    int32_t field04;                  // +0x04
    int32_t field08;                  // +0x08
};

class clTestModeMenuICCheck {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();              // 0x00818E70 (deferred)

    bool CheckState();                 // 0x00818DC0
    void Init();                       // 0x00818DF0
    void UpdateCardState();            // 0x00818D90

    TestModeSubObject *field04;        // +0x04
    uint8_t pad08[0x08];               // +0x08
    int32_t field10;                   // +0x10
    uint8_t field14;                   // +0x14
    uint8_t pad15[0x03];               // +0x15
    int32_t field18;                   // +0x18
    int32_t field1C;                   // +0x1C
    int32_t field20;                   // +0x20
    int32_t field24;                   // +0x24
    int32_t field28;                   // +0x28
    int32_t field2C;                   // +0x2C
    int32_t field30;                   // +0x30
    int32_t field34;                   // +0x34
    int32_t field38;                   // +0x38
    int32_t field3C;                   // +0x3C
    uint8_t pad40[0x04];              // +0x40
    uint8_t field44;                   // +0x44
    uint8_t pad45[0x9F];              // +0x45
    int32_t fieldE4;                   // +0xE4
    uint8_t padE8[0x04];              // +0xE8
    uint8_t fieldEC;                   // +0xEC
};

// 0x006A0CB0 - maps an input code to a small mode number: 0x200 -> 0,
// 0x800 -> 1, any other non-zero code -> 2, zero -> 3.
int32_t MapInputCode(int32_t code);

// 0x0082A6F0 - when the card-state object's +0xFC count is below 2, sets its
// +0xF0 field to 10.
void UpdateCardStateGate();

// TestMode IC RW object (vtable not established here): the +0x04 sub-object
// and the state dwords reset by 0x0081A4A0.
class clTestModeMenuICRW {
public:
    void ResetState();                // 0x0081A4A0

    TestModeSubObject *field04;        // +0x04
    uint8_t pad08[0x08];            // +0x08
    int32_t field10;                  // +0x10
    int32_t field14;                  // +0x14
    int32_t field18;                  // +0x18
    uint8_t field1C;                  // +0x1C
    uint8_t pad1D[0x03];           // +0x1D
    int32_t field20;                  // +0x20
    int32_t field24;                  // +0x24
    int32_t field28;                  // +0x28
    int32_t field2C;                  // +0x2C
};

// TestMode RW render object reset by the deleting destructor 0x00829B30.
class clTestModeMenuRWVender {
public:
    void Release();                    // 0x00829B30

    TestModeSubObject *field04;        // +0x04
    uint8_t pad08[0x08];            // +0x08
    int32_t field10;                  // +0x10
    int32_t field14;                  // +0x14
    int32_t field18;                  // +0x18
    int32_t field1C;                  // +0x1C
    uint8_t field20;                  // +0x20
    uint8_t pad21[0x03];           // +0x21
    int32_t field24;                  // +0x24
    int32_t field28;                  // +0x28
    int32_t field2C;                  // +0x2C
    int32_t field30;                  // +0x30
    int32_t field34;                  // +0x34
};

} // namespace mkdx

// The card-state object [0x00EC3738] (g_cardState in ui_common): the fields
// this batch touches.
struct CardStateFields {
    uint32_t field00;                  // +0x00
    uint32_t field04;                  // +0x04
    uint8_t pad08[0xE8];               // +0x08
    int32_t fieldF0;                   // +0xF0
    int32_t fieldF4;                   // +0xF4
    uint8_t padF8[0x04];              // +0xF8
    int32_t fieldFC;                   // +0xFC
};

// 0x006019E0 - when the card-state +0xFC count is below 2, sets +0xF0 to 10.
void UpdateCardStateGateRW(CardStateFields *state);

// TestMode menu object constructed by 0x0082DA20 (vtable 0x00A0FE6C).
class clTestModeMenuIC {
public:
    virtual void Slot0();
    virtual void Slot1();

    float field58;                     // +0x58
    float field5C;                     // +0x5C
    float field60;                     // +0x60
};
clTestModeMenuIC *ConstructTestModeMenuIC(); // 0x0082DA20

// TestMode render object reset by 0x00604C50.
struct TestModeRenderState {
    uint32_t field04;                  // +0x04
    uint8_t pad08[0x100];             // +0x08
    uint8_t field108;                  // +0x108
    uint8_t pad109[0x07];             // +0x109
    uint8_t field110;                  // +0x110
    uint8_t pad111[0x04];             // +0x111
    uint16_t field115;                 // +0x115
    uint32_t field117;                 // +0x117
    uint16_t field11B;                 // +0x11B
    uint8_t pad11D[0x03];             // +0x11D
    uint32_t field120;                 // +0x120
};
void ResetTestModeRenderState(TestModeRenderState *state); // 0x00604C50
