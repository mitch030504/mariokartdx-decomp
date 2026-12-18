// ---------------------------------------------------------------------------
// clInputManager.h - process-wide input manager and the DirectInput records
//
// RTTI clInputManager, vtable 0x009A0108, base xelib::clInputManagerInterface
// (vtable 0x00A11320). Size 0x14: four owned state blocks.
// Layout from the full-1141 corpus entry mkdx_cl_input_manager; the device
// record fields come from input-directinput.md.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

#include "mkdx/game/input/clInputManagerInterface.h"
#include "mkdx/game/input/common.h"

namespace mkdx {

// 0x158-byte keyboard state block ([manager+0x04]).
struct InputKeyboardState {
    uint8_t dik_table[0x40];       // +0x00  scancode -> DIK table
    uint32_t field_40;            // +0x40
    uint32_t field_44;            // +0x44
    uint32_t field_48;            // +0x48
    uint32_t field_4C;            // +0x4C
    uint32_t field_50;            // +0x50
    uint32_t field_54;            // +0x54
    uint32_t field_58[0x40];       // +0x58..0x158
};

// 0x44-byte pad/axis state block ([manager+0x08]).
struct InputPadState {
    uint32_t field_00[9];           // +0x00..0x24
    float axis_24[8];              // +0x24..0x44
};

// One 0x780-byte DirectInput device record (input-directinput.md §2).
struct InputDeviceRecord {
    uint8_t pad_0000[0x48];         // +0x0000
    uint32_t field_48;             // +0x0048
    uint8_t pad_004C[0x44C - 0x4C]; // +0x004C
    guest_ptr dinput_device;       // +0x044C  IDirectInputDevice8W *
    uint8_t didevcaps[0x2C];        // +0x0450
    uint8_t di_joystate2[0x110];    // +0x047C
    uint32_t device_class;         // +0x058C
    uint32_t in_use;               // +0x0590
    float axis_state[6];           // +0x0594
    int32_t button_count;          // +0x059C
    uint32_t button_mask;          // +0x05A0
    uint32_t button_pressed;       // +0x05A4
    uint32_t button_released;      // +0x05A8
    uint8_t pad_05AC[0x69C - 0x5AC]; // +0x05AC
    uint32_t field_69C;            // +0x069C
    uint8_t pad_06A0[0x77C - 0x6A0]; // +0x06A0
    uint32_t wheel_type;          // +0x077C  0..2 recognised wheel, 3 = none
    float axis_block[0x20];        // +0x05AC..0x62C  axis accumulators  // recovered from batch variant
    float field_62C;               // +0x062C  axis value read by 0x006CAA60  // recovered from batch variant
    uint32_t field_698;            // +0x0698  // recovered from batch variant
    uint32_t field_6A0;            // +0x06A0  // recovered from batch variant
    uint16_t name_230[0x100];      // +0x0230  UTF-16 product name  // recovered from batch variant
};

// 0x3C-byte device list ([manager+0x0C]): active record at +0x00, the
// 0x1E00-byte record array at +0x04 and the record count at +0x08
// (input-directinput.md §2; 0x0084E210 selects the active record).
struct InputDeviceList {
    InputDeviceRecord *active;     // +0x00
    InputDeviceRecord *devices;    // +0x04
    int32_t count;                 // +0x08
    uint32_t pad_0C;               // +0x0C
    uint32_t pad_10;               // +0x10
    int32_t field_14;              // +0x14
    int32_t field_18;              // +0x18
    int32_t field_1C;              // +0x1C
    int32_t field_20;              // +0x20
    int32_t field_24;              // +0x24
    uint8_t field_28;              // +0x28
    uint8_t pad_29[0x3];            // +0x29..0x2C
    int32_t field_2C;              // +0x2C
    float field_30;                // +0x30
    float field_34;                // +0x34
    float field_38;                // +0x38
    int32_t field_40;              // +0x40
    int32_t field_44;              // +0x44
    int32_t field_48;              // +0x48
    int32_t field_4C;              // +0x4C
    int32_t field_50;              // +0x50
    int32_t field_54;              // +0x54
    int32_t field_58[0x40];         // +0x58
    uint32_t field_10;             // +0x10  set when a device was accepted  // recovered from batch variant
};

// 0xB4-byte device configuration block ([manager+0x10]).
// +0x48/+0x4C/+0x50 are the minimums of axes 0..2, +0x58/+0x5C/+0x60 the
// maximums and +0x68/+0x6C/+0x70 the centres (input-steering.md §2).
struct InputDeviceConfig {
    uint16_t word_00;              // +0x00  set to 1
    uint8_t pad_0002[0x36];         // +0x02..0x38
    union { float field_38f; int32_t field_38; }; // +0x38
    uint8_t pad_003C[0x4];          // +0x3C..0x40
    int32_t field_40;              // +0x40  = 0x7001
    int32_t pad_44;                // +0x44
    int32_t min_48[3];              // +0x48, +0x4C, +0x50
    int32_t pad_54;                // +0x54
    int32_t max_58[3];              // +0x58, +0x5C, +0x60
    int32_t pad_64;                // +0x64
    int32_t centre_68[3];          // +0x68, +0x6C, +0x70
    int32_t pad_74;                // +0x74
    int32_t dword_78;              // +0x78
    uint32_t flags_7C;            // +0x7C
    uint32_t flags_80;            // +0x80 (bit-tested as byte and as dword 0x100)
    int32_t field_84;              // +0x84
    uint8_t pad_88[0xB4 - 0x88];    // +0x88..0xB4
};

class clInputManager : public clInputManagerInterface {
public:
    clInputManager();                     // 0x0042FE90 (object in EDI)

    // 0x0042FF00 - scalar deleting destructor wrapper (calls 0x0042FF30).
    clInputManager *Release(bool deleteThis) override;

    // 0x0042FF30 - destructor body.
    ~clInputManager();

    // 0x0042FFD9 (entry also at 0x0042FFD0) - build the DirectInput objects.
    bool CreateDeviceObjects();

    // 0x00430080 - release the device list and DirectInput object.
    void DestroyDeviceObjects();

    // 0x004300C0 - per-frame update.
    void Update();

    // vtable slot 1 call in the failed CreateDeviceObjects path.
    virtual void DetachDeviceObjects();

    InputKeyboardState *keyboard_state; // +0x04
    InputPadState *pad_state;           // +0x08
    InputDeviceList *device_list;       // +0x0C
    InputDeviceConfig *device_config;   // +0x10
};

// Operator settings block read by the input update ([0xEC29C8]).
struct OperatorSettings {
    uint8_t pad_00[2];             // +0x00
    uint8_t option_pcWheel;        // +0x02
    uint8_t option_secondPad;      // +0x03
};
extern OperatorSettings *g_operatorSettings; // 0x00EC29C8

// Free helpers of the clInputManager group.
void BuildKeyboardTable(uint8_t *out);           // 0x0084E000
int32_t InitPadState(InputPadState *state);      // 0x0084E0D0
int32_t MatchWheelName(const uint16_t *name);    // 0x0084E140
InputDeviceList *InitDeviceList(InputDeviceList *list); // 0x0084E1A0
void DestroyDeviceList(InputDeviceList *list);   // 0x0084E6B0
bool DeviceListButtonDown(InputDeviceList *list, int bit); // 0x0084F410
void InitDeviceConfig(InputDeviceConfig *config); // 0x0084F510
int32_t EnumerateDevices(InputDeviceList *list); // 0x0084E210 (summary)
void UpdateDirectInput(InputDeviceList *list);   // 0x0084E710 (summary)
void UpdateWheelInput(InputDeviceConfig *config); // 0x0084F6E0 (summary)

// Recognised wheel names ({name pointer, type}) at 0x00A113CC.
struct WheelNameEntry {
    const uint16_t *name;
    int32_t type;
};
extern WheelNameEntry g_wheelNameTable[3]; // 0x00A113CC

extern clInputManager *g_inputManager; // 0x00EC29F4

// The device objects published after a successful CreateDeviceObjects.
extern InputKeyboardState *g_keyboardState; // 0x00EAF498
extern InputPadState *g_padState;           // 0x00EAF494
extern InputDeviceList *g_deviceList;       // 0x00EAF490

// Drive-board / cabinet output object (input-steering.md). Only the fields
// touched by this batch are named.
struct DriveBoard {
    uint8_t pad_0000[0x20];        // +0x00
    uint8_t field_20;             // +0x20
    uint8_t pad_0021[0x48 - 0x21];
    uint32_t field_48;            // +0x48
    uint8_t pad_004C[0x80 - 0x4C];
    uint32_t field_80;            // +0x80
    void *field_190;             // +0x190  // recovered from batch variant
    void *field_188;             // +0x188  // recovered from batch variant
};

extern DriveBoard *g_driveBoard; // 0x00EC2A08

// Recovered from the B15-input-cont variant of this header.
struct InputCalibration {
    uint8_t enable;              // +0x00
    uint8_t flag_01;             // +0x01  calibration request
    uint8_t pad_02[2];            // +0x02
    int32_t raw_04;              // +0x04
    int32_t axis_08;             // +0x08
    int32_t axis_0C;             // +0x0C
    int32_t axis_10;             // +0x10
    int32_t axis_14;             // +0x14
    int32_t centre_18;           // +0x18
    int32_t centre_1C;           // +0x1C
    int32_t centre_20;           // +0x20
    int32_t centre_24;           // +0x24
    int32_t out_28;              // +0x28
    int32_t out_2C;              // +0x2C
    int32_t out_30;              // +0x30
    int32_t out_34;              // +0x34
    int32_t range_38;            // +0x38
    int32_t range_3C;            // +0x3C
    int32_t range_40;            // +0x40
    int32_t range_44;            // +0x44
    int32_t min_48;              // +0x48
    int32_t min_4C;              // +0x4C
    int32_t min_50;              // +0x50
    int32_t min_54;              // +0x54
    int32_t max_58;              // +0x58
    int32_t max_5C;              // +0x5C
    int32_t max_60;              // +0x60
    int32_t max_64;              // +0x64
    int32_t scale_68;            // +0x68
    int32_t scale_6C;            // +0x6C
    int32_t scale_70;            // +0x70
    int32_t pad_74;              // +0x74
    uint32_t previous_78;        // +0x78
    uint32_t current_7C;         // +0x7C
    uint32_t pressed_80;         // +0x80
    uint32_t released_84;        // +0x84
    float accumulator_88[11];    // +0x88..0xB4
};
extern const double g_calibrationHigh;   // [0x00A179C8]
extern const double g_calibrationLow;    // [0x00A179C0]
int32_t GuestStringCompare(sso_string_18 *text, const void *other); // 0x00469B00
extern const uint8_t g_dataFormat[];  // [0x0094534C] SetDataFormat argument
extern const void *g_defaultDeviceName; // [0x00A113E8]
int32_t EnumDeviceCallback(void *instance, void *list); // 0x0084E110
int32_t EnumObjectCallback(void *object, void *record); // 0x0084E130
void GuestStringCtor(sso_string_18 *text, const uint16_t *name, uint32_t length); // 0x0040FFC0

} // namespace mkdx
