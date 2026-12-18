// ---------------------------------------------------------------------------
// input.h - cabinet switch debounce, input-bit tests and window thread start
//
// Group `input` of the B15 partition: free functions and helpers that sit
// between the JVS board and the game input objects.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

#include "mkdx/game/input/clGameInput.h"
#include "mkdx/game/input/clInputManager.h"
#include "mkdx/game/input/common.h"

namespace mkdx {

#ifndef MKDX_G_SCENEROOT_DECLARED
#define MKDX_G_SCENEROOT_DECLARED
extern void *g_sceneRoot;      // 0x00AAAC3C  scene table [scene]->+0x38 index, +0x3C entries
#endif
extern clGameInput *g_gameInput; // 0x00EAEE60

// Objects created by the input system initialisation (0x00770770). Roles are
// from its call sequence; most are opaque to this batch.
extern void *g_inputSettings;   // 0x00EC29BC  input settings object
extern float g_inputSettingGain; // 0x00996C30
extern void *g_inputEarlyObject; // 0x00EAF49C
extern void *g_inputManagerObject; // 0x00EAEE70 (0xC4-byte object)
extern void *g_rivalData;       // 0x00EAEEA4 (0x35C-byte object)
extern void *g_launcherHandle;  // 0x00EAFA00
extern void *g_sceneObjectA;   // 0x00EC3728
extern void *g_sceneObjectB;   // 0x00EC372C
extern void *g_d3dDeviceObject; // 0x00EC375C
extern void *g_handleObject;   // 0x00EC2A34
extern void *g_cameraPreview;   // 0x00EC29EC
extern void * g_inputWindow;            // 0x00EC29F0
extern void *g_comErrorObject; // 0x00EC2A18

// Menu state machine object of 0x00773AF0 (fields from the lift).
struct InputMenuEntry;
struct InputMenuState {
    float value;                  // +0x00
    uint8_t field_04;             // +0x04
    uint8_t pad_05[3];             // +0x05
    int32_t field_08;             // +0x08
    uint8_t pad_0C[0x18 - 0x0C];   // +0x0C
    int32_t field_18;             // +0x18  navigation selector
    uint8_t pad_1C[0x20 - 0x1C];   // +0x1C
    uint8_t active;               // +0x20
    uint8_t pad_21[3];             // +0x21
    InputMenuEntry *entries;      // +0x24
};
struct InputMenuEntry {
    uint8_t pad_00[0x58];          // +0x00
    void *field_58;               // +0x58  vtable pointer of the entry
};
extern double g_menuEndValue;   // 0x00A17748

// Input settings object ([0xEC29BC]) touched by 0x00770770.
struct InputSettings {
    float field_00;               // +0x00
    float field_04;               // +0x04
    uint8_t pad_08[0x10 - 0x08];   // +0x08
    uint32_t field_10;            // +0x10
    uint32_t field_14;            // +0x14
    uint8_t pad_18[0x50 - 0x18];   // +0x18
    uint32_t field_50;            // +0x50
};

// Caller object of 0x00770770 ([ebp+8], ret 4).
struct InputSystemSelf {
    uint8_t pad_00[0x0C];          // +0x00
    void *field_0C;               // +0x0C
};

// Subsystem entry points called by 0x00770770 (roles from its summary; each
// is outside this batch).
int32_t ErrorHandler_008467B0();            // 0x008467B0
void D3D9DeviceCreate(void *object);        // 0x00857240
void CHandleInit(void *handle);             // 0x004B6E50 (ECX = handle)
void *ObjectInit_008007C0(void *object);    // 0x008007C0
void RenderSubsystemInit();                // 0x00404F80
void NetworkConfigInit();                  // 0x0071BAB0
void ComErrorVtableInit(void *object);      // 0x0047E7D0 (ECX = object)
void TestmodeSettingsInit();               // 0x005F8CA0
void DriveBoardThreadInit1();              // 0x005F5100
void DriveBoardThreadInit2();              // 0x005F56F0
void *RivalDataCtor(void *object);          // 0x00672E00
void AiInit();                             // 0x00673190
void RankParameterLoad();                  // 0x006732A0
void MessageErrorInit(void *object);        // 0x00608A40
void LiveCameraPreviewCreate(void *object); // 0x0084BEC0
void HandleUpdate(void *handle, uint32_t value); // 0x004B75D0
int32_t ReadSystemTime(uint64_t *out);       // [0x0094318C]

// 0x00EC29F4 is the live clInputManager (see clInputManager.h).

// Per-player JVS/switch snapshot consumed by the debounce
// (offset chain from input-testmode.md §1.3).
struct CabinetSwitch {
    uint8_t pad_0000[0x15E];       // +0x0000
    uint8_t raw;                  // +0x015E  sampled switch bit
    uint8_t pad_015F[0x199 - 0x15F];
    uint8_t ring[8];              // +0x0199  eight-sample debounce ring
    uint8_t committed;            // +0x01A1  debounced value
    uint8_t enable;               // +0x01A2
    uint8_t pad_01A3;
    uint32_t ring_index;          // +0x01A4
};

// Window/thread owner used by the input window thread start.
struct InputWindow {
    uint8_t pad_0000[0xCF4];       // +0x0000
    void *thread_handle;          // +0x0CF4
    uint8_t pad_0CF8[0xD14 - 0xCF8];
    uint16_t thread_started;      // +0x0D14  set to 1 before the thread exists
};

// Object reached through clGameInput::object_0C (+0x0C).
struct InputObject {
    uint8_t pad_0000[0x3C];        // +0x0000
    int32_t selector_3C;          // +0x003C
    int32_t field_40;             // +0x0040
};

// 0x005F8E00 - eight-sample debounce of one cabinet switch.
void SwitchDebounce(CabinetSwitch *sw);

// 0x006C9FD0 - test a bit of the first device's +0x69C word.
bool InputBitPressed(int bit);

// 0x006CA0E0 - test a bit of the first device's pressed-edge mask (+0x5A4).
bool DeviceButtonPressed(int bit);

// 0x006CA0A0 - test a bit of the first device's held-button mask (bit in ECX;
// role LIKELY, the same record fields as 0x006CA130).
bool DeviceButtonHeld(int bit);


// 0x0042E4B0 - start the input window thread once.
void InputWindowThreadStart(InputWindow *window);

// 0x0042E830 - thread body (outside this batch, declared only).
unsigned MKDX_STDCALL InputWindowThreadProc(void *arg);

// 0x00867430 - window creation helper used by the input system init.
int32_t CreateGuestWindow(); // outside this batch (declared for the summary)

// ---------------------------------------------------------------------------
// Functions of this group that are documented summaries (see MAPPING.tsv):
// 0x00770770 input system creation, 0x00773AF0 input menu state machine.
// The lift is the reference for their exact instruction order.
// ---------------------------------------------------------------------------
void InputSystemCreate(void *self);   // 0x00770770
void InputMenuStateUpdate(void *self); // 0x00773AF0

} // namespace mkdx
