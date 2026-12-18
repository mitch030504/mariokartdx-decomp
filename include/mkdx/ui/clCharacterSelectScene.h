// ---------------------------------------------------------------------------
// clCharacterSelectScene.h - character-select scene
// (RTTI vtable 0x00A0586C, 0x3F4+ bytes).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Only the members proven by the reconstructed bodies are declared; the
// object is far larger and its constructor (0x007D6EB0) is deferred. The
// embedded objects at +0xC0/+0xEC/+0x264 start with their own vtable pointer
// (the guest calls through [field+0xNN]); they are modelled as vptr words.
// ---------------------------------------------------------------------------
#pragma once
#include "ui_common.h"
namespace mkdx {
// 0x00833670 - string assignment helper; destination in ESI, text on the
// stack (the symbol catalog calls it assert_fail, the pilot established the
// assignment role from the Name() idiom).
void assign(void *buffer, const char *text);
// 0x00620940 - kart draw helper (symbol map); called with the object at
// scene+0x1A0 in ECX and -1 in EAX.
int32_t QueryKartDrawState(void *object, int32_t arg);
extern void *g_characterSelectState;   // 0x00EAF4BC  object with a byte at +0x18
// The scene name literal assigned by Name() (content not decoded here).
extern const char kCharacterSelectSceneName[]; // 0x00A05810
// [0x00EC2A08] menu root words written by the two flag setters.
struct MenuRootFlags {
    uint8_t pad00[0x168];               // +0x00
    uint32_t field168;                 // +0x168
    uint32_t field16C;                 // +0x16C
};
class clCharacterSelectScene {
public:
    virtual ~clCharacterSelectScene(); // 0x007D7080 (destructor body)
    clCharacterSelectScene *Release(bool deleteThis); // 0x007D7050 (slot 0)

    const char *Name();                // 0x007D6E70
    void SetMenuRootFlags();           // 0x007D72C0
    void ClearMenuRootFlags();         // 0x007D72E0
    bool CheckSelectionState();        // 0x007D7300
    int32_t CurrentSlotValue();        // 0x007D7370
    void DispatchSub28();              // 0x007BE600
    bool QueryCharacterGate();         // 0x007CFF90
    void ForwardState();               // 0x007D8480

    void *field28;                     // +0x28  dispatched by DispatchSub28
    uint8_t pad2C[0x94];               // +0x2C
    void *fieldC0;                     // +0xC0  embedded object (vptr)
    uint8_t padC4[0x0C];              // +0xC4
    char nameBuffer[0x10];             // +0xD0  task name storage
    uint32_t nameSize;                 // +0xE0
    uint32_t nameCapacity;             // +0xE4
    uint8_t padE8[0x04];               // +0xE8
    void *fieldEC;                     // +0xEC  embedded object (vptr)
    uint8_t padF0[0x90];               // +0xF0
    int32_t field180;                  // +0x180  ring index
    uint8_t pad184[0x04];              // +0x184
    void *field188[1];                 // +0x188  ring (bound not established)
    uint8_t pad18C[0x14];              // +0x18C
    void *field1A0;                    // +0x1A0  object passed to QueryKartDrawState
    uint8_t pad1A4[0xA6];              // +0x1A4
    uint8_t field24A;                  // +0x24A
    uint8_t pad24B[0x19];              // +0x24B
    void *field264;                    // +0x264  embedded object (vptr)
    uint8_t pad268[0x8D4];             // +0x268
    int32_t fieldB3C;                  // +0xB3C
};
}
