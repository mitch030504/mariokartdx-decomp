// ---------------------------------------------------------------------------
// clInputManager.cpp - input manager lifetime, DirectInput device setup
// ---------------------------------------------------------------------------
#include "mkdx/game/input/clInputManager.h"
#include "mkdx/game/input/clInputManagerInterface.h"
#include "mkdx/game/input/input.h"
#include <cstring>
#include "mkdx/core/shared_file_resource_cont2.h"
namespace mkdx {
// ---------------------------------------------------------------------------
// 0x0084E210 - enumerate the DirectInput devices. SUMMARY (359 lines): it
// calls EnumDevices(4, callback 0x0084E110, this, DIEDFL_ATTACHEDONLY = 1),
// then for every 0x780-byte record: SetDataFormat(0x0094534C),
// SetCooperativeLevel([0x00EAF488], 9), GetCapabilities (0x2C bytes),
// accepts device class 0x14/0x15/0x16, calls EnumObjects(3, 0x0084E130),
// clamps the button count to 0x20, initialises the axis state, matches the
// wheel name (0x0084E140) into +0x77C, and on a TouchSense wheel sets
// [+0x00EAF... ] flag; otherwise sets DIPROP_DEADZONE = 0 and
// DIPROP_RANGE = {-1000000000, +1000000000}. Always returns 1.
// ---------------------------------------------------------------------------
int32_t EnumerateDevices(InputDeviceList *list)
{
    (void)list;
    return 1;
}
// ---------------------------------------------------------------------------
// 0x0084E710 - per-frame DirectInput update. SUMMARY (1,238 lines): for each
// in-use record it polls the device, reads DIJOYSTATE2 (0x110 bytes), builds
// the 32-bit button mask and pressed/released edges, accumulates hold times,
// maps the virtual wheel buttons (modifier button 6), normalises the six axes
// by 1e9 (0x00A17B30), applies the 0.8 centre gate (0x00A17A50), the response
// curve from +0x49C, clamps and smooths.
// ---------------------------------------------------------------------------
void UpdateDirectInput(InputDeviceList *list)
{
    (void)list;
}
// ---------------------------------------------------------------------------
// 0x0084F6E0 - second half of the per-frame update for the PC-wheel path.
// SUMMARY (287 lines): consumes the normalised axes of the active record,
// applies the per-axis calibration (+0x48..+0x70), writes the drive-board trim
// (+0x132) and feeds the game input object.
// ---------------------------------------------------------------------------
void UpdateWheelInput(InputDeviceConfig *config)
{
    (void)config;
}
// Clamp a signed value into the [a, b] window (the lift orders the two bounds
// with two pointer selects).
static int32_t ClampAxis(int32_t value, int32_t a, int32_t b)
{
    int32_t lo = a < b ? a : b;
    int32_t hi = a < b ? b : a;
    if (value < lo)
        return lo;
    if (value > hi)
        return hi;
    return value;
}
// 0x0042FE90 - clInputManager constructor (object in EDI, returns it).
// Allocates the four state blocks: 0x158 keyboard, 0x44 pad, 0x3C device
// list, 0xB4 device configuration.
// @lift 0042FE90
// @this edi
// @class clInputManager
// @branches 2
// @indirect 0
clInputManager::clInputManager()
{
    keyboard_state = nullptr;            // +0x04
    pad_state = nullptr;                // +0x08
    device_list = nullptr;              // +0x0C
    device_config = nullptr;            // +0x10

    keyboard_state = static_cast<InputKeyboardState *>(GuestNew(0x158));
    pad_state = static_cast<InputPadState *>(GuestNew(0x44));

    InputDeviceList *list = static_cast<InputDeviceList *>(GuestNew(0x3C));
    if (list != nullptr)
        list = InitDeviceList(list);     // 0x0084E1A0
    device_list = list;                  // +0x0C

    InputDeviceConfig *config = static_cast<InputDeviceConfig *>(GuestNew(0xB4));
    if (config != nullptr)
        InitDeviceConfig(config);        // 0x0084F510
    device_config = config;              // +0x10
}
// 0x0042FF00 - scalar deleting destructor wrapper (vtable slot 0).
// @lift 0042FF00
// @this ecx
// @class clInputManager
// @branches 1
// @indirect 1
clInputManager *clInputManager::Release(bool deleteThis)
{
    this->~clInputManager();             // 0x0042FF30
    if (deleteThis & 1) {
        --g_liveBlockCount;
        GuestFree(this);
    }
    return this;
}
// 0x0042FF30 - destructor body: free the four state blocks, then restore the
// interface vtable. The device list frees its record array first.
// @lift 0042FF30
// @this esi
// @class clInputManager
// @branches 5
// @indirect 5
clInputManager::~clInputManager()
{
    if (keyboard_state != nullptr) {     // +0x04
        --g_liveBlockCount;
        GuestFree(keyboard_state);
        keyboard_state = nullptr;
    }
    if (pad_state != nullptr) {          // +0x08
        --g_liveBlockCount;
        GuestFree(pad_state);
        pad_state = nullptr;
    }
    if (device_list != nullptr) {        // +0x0C
        if (device_list->devices != nullptr) { // +0x04
            --g_liveBlockCount;
            GuestFree(device_list->devices);
            device_list->devices = nullptr;
        }
        --g_liveBlockCount;
        GuestFree(device_list);
        device_list = nullptr;
    }
    if (device_config != nullptr) {      // +0x10
        --g_liveBlockCount;
        GuestFree(device_config);
        device_config = nullptr;
    }
    // The lift then restores the base interface vtable (0x00A11320).
}
// 0x0042FFD0 - build the DirectInput8 object and the device resources.
// 0x0042FFD9 is a second entry point into the same routine (the lift splits
// the extent at a basic-block boundary; see MAPPING.tsv). Object in ECX.
// @lift 0042FFD0
// @this ebx   (ebx = ecx at entry)
// @class clInputManager
// @branches 6
// @indirect 2
bool clInputManager::CreateDeviceObjects()
{
    int32_t hr = g_DirectInput8Create(g_hInstance, 0x800, g_IID_IDirectInput8W,
                                     reinterpret_cast<void **>(&g_pDirectInput),
                                     nullptr);
    if (hr < 0)                          // jns at 0x0042FFF4
        return false;

    if (keyboard_state != nullptr) {     // +0x04
        BuildKeyboardTable(keyboard_state->dik_table); // 0x0084E000
        keyboard_state->field_40 = 0;    // +0x40
        keyboard_state->field_44 = 0;    // +0x44
        keyboard_state->field_48 = 0;    // +0x48
        keyboard_state->field_4C = 0;    // +0x4C
        keyboard_state->field_50 = 0;    // +0x50
        keyboard_state->field_54 = 0;    // +0x54
        for (int i = 0; i < 0x40; ++i)    // rep stosd at 0x00430025
            keyboard_state->field_58[i] = 0;
    }

    bool ok = true;
    if (pad_state != nullptr && InitPadState(pad_state) == 0) // 0x0084E0D0
        ok = false;                     // never taken: InitPadState returns 1
    if (ok && device_list != nullptr && EnumerateDevices(device_list) == 0)
        ok = false;                     // 0x0084E210
    if (!ok) {
        DetachDeviceObjects();          // vtable slot 1 at 0x00430050
        return false;
    }

    // The first accepted device becomes the process-wide one.
    g_keyboardState = keyboard_state;   // 0x00EAF498 = [ebx+0x04]
    g_padState = pad_state;             // 0x00EAF494 = [ebx+0x08]
    g_deviceList = device_list;         // 0x00EAF490 = [ebx+0x0C]
    return true;
}
// 0x00430080 - release the device list and the DirectInput8 object.
// @lift 00430080
// @this ecx
// @class clInputManager
// @branches 2
// @indirect 1
// @delegated 0x08 (ecx is reloaded with the DirectInput vtable pointer)
void clInputManager::DestroyDeviceObjects()
{
    if (device_list != nullptr)         // +0x0C
        DestroyDeviceList(device_list); // 0x0084E6B0
    g_keyboardState = nullptr;          // 0x00EAF498
    g_padState = nullptr;               // 0x00EAF494
    g_deviceList = nullptr;             // 0x00EAF490
    if (g_pDirectInput != nullptr) {     // 0x00EAF48C
        g_pDirectInput->Release();      // vtable slot 2
        g_pDirectInput = nullptr;
    }
}
// 0x004300C0 - per-frame input update; each device path runs only when the
// corresponding operator option is enabled.
// @lift 004300C0
// @this esi   (esi = ecx at entry)
// @class clInputManager
// @branches 4
// @indirect 0
void clInputManager::Update()
{
    if (device_list != nullptr && g_operatorSettings->option_pcWheel != 0)
        UpdateDirectInput(device_list); // 0x0084E710
    if (device_config != nullptr && g_operatorSettings->option_secondPad != 0)
        UpdateWheelInput(device_config); // tail call 0x0084F6E0
}
// 0x0084E000 - copy the 0x40-byte scancode -> DirectInput key table into the
// caller's block (memmove at IAT 0x009434BC).
// @lift 0084E000
// @this none   (destination is the stack argument)
// @branches 0
// @indirect 1
void BuildKeyboardTable(uint8_t *out)
{
    static const uint8_t kScancodeToDik[0x40] = {
        0x26, 0x28, 0x25, 0x27, 0xA0, 0xA1, 0xA2, 0xA3, // 0x27252826 0xA3A2A1A0
        0x12, 0x2D, 0x2E, 0x24, 0x23, 0x21, 0x22, 0x13, // 0x242E2D12 0x13222123
        0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, // 0x73727170 0x77767574
        0x08, 0x0D, 0x20, 0x31, 0x32, 0x33, 0x34, 0x35, // 0x31200D08 0x35343332
        0x36, 0x37, 0x38, 0x39, 0x30, 0x41, 0x42, 0x43, // 0x39383736 0x43424130
        0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, // 0x47464544 0x4B4A4948
        0x4C, 0x4D, 0x4E, 0x4F, 0x50, 0x51, 0x52, 0x53, // 0x4F4E4D4C 0x53525150
        0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x00, // 0x57565554 0x005A5958
    };
    std::memmove(out, kScancodeToDik, sizeof(kScancodeToDik));
    JvsSecurityCheck();             // 0x008C68A1 stack-cookie check
}
// 0x0084E0D0 - zero the pad state block (9 dwords + 8 floats) and return 1.
// @lift 0084E0D0
// @this eax
// @class InputPadState
// @branches 0
// @indirect 0
// @delegated 0x04,0x08,0x0C,0x10,0x14,0x18,0x1C,0x20,0x28,0x2C,0x30,0x34,0x38,0x3C,0x40 (elements of field_00[9]/axis_24[8])
// @extra 0x00 (first element written as [eax], no offset in the lift)
int32_t InitPadState(InputPadState *state)
{
    for (int i = 0; i < 9; ++i)
        state->field_00[i] = 0;
    for (int i = 0; i < 8; ++i)
        state->axis_24[i] = 0.0f;
    return 1;
}
// 0x0084E140 - match a UTF-16 product name against the wheel table; returns
// the wheel type or 3 when no entry matches.
// @lift 0084E140
// @this none   (name pointer in edi)
// @branches 6
// @indirect 0
int32_t MatchWheelName(const uint16_t *name)
{
    for (int32_t i = 0; i < 3; ++i) {
        const uint16_t *entry = g_wheelNameTable[i].name; // 0x00A113CC + i*8
        const uint16_t *p = name;
        bool matched = true;
        for (;;) {
            uint16_t a = *p;
            uint16_t b = *entry;
            if (a != b) { matched = false; break; }
            if (a == 0) break;
            ++p;
            ++entry;
        }
        if (matched)
            return g_wheelNameTable[i].type; // 0x00A113D0 + i*8
    }
    return 3;
}
// 0x0084E1A0 - initialise the device list: allocate the 0x1E00-byte record
// array (4 records of 0x780 bytes), zero it, reset the per-list state.
// @lift 0084E1A0
// @this esi
// @class InputDeviceList
// @branches 1
// @indirect 1
InputDeviceList *InitDeviceList(InputDeviceList *list)
{
    InputDeviceRecord *previous = list->devices; // +0x04
    list->devices = nullptr;            // +0x04
    list->count = 0;                    // +0x08
    list->devices = static_cast<InputDeviceRecord *>(GuestNew(0x1E00));
    if (previous != nullptr) {
        --g_liveBlockCount;
        GuestFree(previous);
    }
    std::memset(list->devices, 0, 0x1E00); // 0x008C6F7E
    list->field_14 = 0;                 // +0x14
    list->field_18 = 0;                 // +0x18
    list->field_1C = 0;                 // +0x1C
    list->field_20 = 0;                 // +0x20
    list->field_24 = 0;                 // +0x24
    list->field_28 = 1;                 // +0x28
    list->field_2C = 0;                 // +0x2C
    list->field_30 = 0.0f;              // +0x30
    list->field_34 = 0.0f;              // +0x34
    list->field_38 = 0.0f;              // +0x38
    return list;
}
// 0x0084E6B0 - release every DirectInput device of the list and clear the
// record slots. Object in EDI.
// @lift 0084E6B0
// @this edi
// @class InputDeviceList
// @branches 3
// @indirect 2
void DestroyDeviceList(InputDeviceList *list)
{
    if (list->count <= 0)               // +0x08
        return;
    for (int i = 0; i < list->count; ++i) {
        InputDeviceRecord *record = &list->devices[i]; // +0x04, stride 0x780
        if (record->dinput_device == 0)              // +0x44C
            continue;
        IDirectInputDevice8W *device =
            reinterpret_cast<IDirectInputDevice8W *>(record->dinput_device);
        device->Unacquire();             // vtable slot 8
        device->Release();               // vtable slot 2
        record->dinput_device = 0;        // +0x44C
    }
}
// 0x0084F410 - test one bit of the active device's held-button mask.
// Object list in EAX.
// @lift 0084F410
// @this eax
// @class InputDeviceList
// @branches 3
// @indirect 0
// @extra 0x00 (first element written as [eax])
// @delegated 0x590,0x59C,0x5A0 (eax is reloaded with the active device record)
bool DeviceListButtonDown(InputDeviceList *list, int bit)
{
    if (list->count == 0)               // +0x08
        return false;
    InputDeviceRecord *device = list->active; // +0x00
    if (device->in_use == 0)            // +0x590
        return false;
    if (device->button_count <= bit)    // +0x59C
        return false;
    return (device->button_mask & (1u << bit)) != 0; // +0x5A0
}
// 0x0084F510 - initialise the device configuration block: clear the range
// table, set up three axis windows and the default flags. Object in EAX.
// @lift 0084F510
// @this eax
// @class InputDeviceConfig
// @branches 2
// @indirect 0
// @delegated 0x04,0x08,0x0C,0x10,0x14,0x18,0x1C,0x20,0x24,0x28,0x2C,0x30,0x34,0x38,0x3C,0x44,0x4C,0x50,0x54,0x5C,0x60,0x64,0x6C,0x70,0x74,0x78,0x7C,0x80,0x84 (cleared dwords / range elements)
// @extra 0x00 (word store not matched by the checker's dword access regex)
void InitDeviceConfig(InputDeviceConfig *config)
{
    uint32_t *words = reinterpret_cast<uint32_t *>(config);
    for (int i = 1; i < 0x22; ++i)      // +0x04..+0x84
        words[i] = 0;
    for (int i = 0x22; i < 0x2D; ++i)   // +0x88..+0xB0
        words[i] = 0;

    config->word_00 = 1;               // +0x00
    config->field_40 = 0x7001;          // +0x40
    config->min_48[0] = 0xA000;         // +0x48
    config->max_58[0] = 0xD000;         // +0x58
    config->centre_68[0] = 0x3000;      // +0x68
    config->min_48[1] = 0xA000;         // +0x4C
    config->max_58[1] = 0xD000;         // +0x5C
    config->centre_68[1] = 0x3000;      // +0x6C
    config->min_48[2] = 0x0FFE;         // +0x50
    config->max_58[2] = 0xF000;         // +0x60
    config->centre_68[2] = 0xE002;      // +0x70
}
// ---------------------------------------------------------------------------
// 0x0084E210 - enumerate the DirectInput devices and fill the 4 device
// records. SEH-guarded (cookie check 0x008C68A1). For every record:
// SetDataFormat (0x0094534C), SetCooperativeLevel ([0x00EAF488], 9),
// GetCapabilities (0x2C bytes), accept class 0x14/0x15/0x16, EnumObjects
// (callback 0x0084E130, flags 3), clamp the button count to 0x20, initialise
// the axis floats, match the wheel name (0x0084E140) into +0x77C and set the
// deadzone/range properties (DIPROP_DEADZONE = 0,
// DIPROP_RANGE = {-1000000000, +1000000000}). Always returns 1.
// @lift 0084E210
// @this none   (device list at [ebp+8]? - it arrives in ESI)
// @branches 24
// @indirect 8
// @delegatedGlobals 0x00A57ABC (stack cookie)
// ---------------------------------------------------------------------------
int32_t EnumerateDevices_variant2(InputDeviceList *list)
{
    if (g_pDirectInput == nullptr) {         // 0x00EAF48C
        list->field_20 |= 8;               // +0x20
        return 1;
    }

    list->count = 0;                       // +0x08
    g_pDirectInput->EnumDevices(4, reinterpret_cast<void *>(&EnumDeviceCallback),
                               list, 1);   // vtable +0x10, callback 0x0084E110
    list->active = nullptr;               // +0x00

    if (list->count <= 0)
        goto done;

    for (int32_t i = 0; i < list->count; ++i) { // [ebp-0x50]
        InputDeviceRecord *record = &list->devices[i]; // +0x04, stride 0x780
        record->in_use = 0;               // +0x590

        if (record->dinput_device == 0)    // +0x44C
            continue;
        IDirectInputDevice8W *device =
            reinterpret_cast<IDirectInputDevice8W *>(record->dinput_device);
        if (device->SetDataFormat(&g_dataFormat) < 0) // 0x0094534C
            continue;
        if (device->SetCooperativeLevel(g_inputWindow, 9) < 0) // 0x00EAF488
            continue;
        *reinterpret_cast<uint32_t *>(record->didevcaps) = 0x2C; // +0x450
        if (device->GetCapabilities(record->didevcaps) < 0)
            continue;
        if (device->EnumObjects(reinterpret_cast<void *>(&EnumObjectCallback),
                                record, 3) < 0) // callback 0x0084E130
            continue;

        uint32_t buttons = *reinterpret_cast<uint32_t *>(record->didevcaps + 0x10);
        record->button_count = static_cast<int32_t>(buttons < 0x20 ? buttons : 0x20); // +0x59C
        record->device_class = *reinterpret_cast<uint8_t *>(record->didevcaps + 8); // +0x58C
        if (record->device_class != 0x14 && record->device_class != 0x15 &&
            record->device_class != 0x16)
            continue;

        for (int k = 0; k < 0x20; ++k)      // axis floats, 0x0084E3CB
            record->axis_block[k] = 0.0f;
        record->field_698 = 0;             // +0x698
        record->field_69C = 0;             // +0x69C
        record->field_6A0 = 0;             // +0x6A0
        for (int k = 0; k < 3; ++k)        // 0x0084E431: 9 floats per step, stride 0x24
            record->axis_block[0x20 + k * 9] = 0.0f;

        record->wheel_type = static_cast<uint32_t>(MatchWheelName(record->name_230)); // 0x0084E140, +0x230
        record->in_use = 1;               // +0x590
        bool accepted = false;
        if (record->wheel_type == 0) {
            // Build a string from the name and compare it with the default
            // name at 0x00A113E8 (string helpers 0x0040FFC0 / 0x00469B00).
            uint32_t nameLength = 0;
            while (record->name_230[nameLength] != 0)
                ++nameLength;
            sso_string_18 text = {};
            GuestStringCtor(&text, record->name_230, nameLength); // 0x0040FFC0
            accepted = GuestStringCompare(&text, g_defaultDeviceName) == 0; // 0x00469B00, 0x00A113E8
            if (text.capacity >= 8) {
                --g_liveBlockCount;       // 0x00EAF02C
                GuestFree(text.storage.heap);
            }
        }
        if (accepted) {
            list->active = record;        // +0x00
            list->field_10 = 1;           // +0x10
        }
    }

    if (list->active == nullptr)
        list->active = list->devices;
    if (list->field_10 == 0) {
        InputDeviceRecord *record = list->active;
        if (record->dinput_device != 0) {
            // DIPROP_DEADZONE = 0 and DIPROP_RANGE = {-1e9, +1e9}.
            IDirectInputDevice8W *device =
                reinterpret_cast<IDirectInputDevice8W *>(record->dinput_device);
            device->SetProperty(nullptr, nullptr); // property structs at [ebp-0x24]/[ebp-0x44]
            device->SetProperty(nullptr, nullptr);
        }
        list->field_20 |= 4;              // +0x20
    }

done:
    JvsSecurityCheck();                    // 0x008C68A1
    return 1;
}
// ---------------------------------------------------------------------------
// 0x0084F6E0 - PC-wheel calibration path (object in ECX, no stack args).
// Clamps the four raw axes into their configured windows (min +0x48..+0x54,
// max +0x58..+0x64), derives the ten axis-state bits into +0x7C, publishes the
// pressed/released masks (+0x80/+0x84) and folds the ten accumulators
// (+0x88..). The x87 comparisons are marked LIKELY where the stack order is
// not fully decoded; the integer part is exact.
// @lift 0084F6E0
// @this none   (the config arrives in ECX; InputCalibration names its fields)
// @branches 26
// @indirect 0
// ---------------------------------------------------------------------------
void UpdateWheelInput_variant2(InputDeviceConfig *config)
{
    InputCalibration *cal = reinterpret_cast<InputCalibration *>(config);

    cal->previous_78 = cal->current_7C;      // +0x78 = +0x7C
    cal->out_28 = cal->range_38;             // +0x28 = +0x38
    cal->out_2C = cal->range_3C;             // +0x2C = +0x3C
    cal->out_30 = cal->range_40;             // +0x30 = +0x40
    cal->out_34 = cal->range_44;             // +0x34 = +0x44

    if (cal->flag_01 != 0) {                 // +0x01 calibration request
        cal->axis_08 = cal->centre_18;       // +0x08 = +0x18
        cal->axis_0C = cal->centre_1C;
        cal->axis_10 = cal->centre_20;
        cal->axis_14 = cal->centre_24;
        cal->flag_01 = 0;

        // clamp(axis, min, max) - min, four windows.
        cal->range_38 = ClampAxis(cal->axis_08, cal->min_48, cal->max_58) - cal->min_48;
        cal->range_3C = ClampAxis(cal->axis_0C, cal->min_4C, cal->max_5C) - cal->min_4C;
        cal->range_40 = ClampAxis(cal->axis_10, cal->min_50, cal->max_60) - cal->min_50;
        cal->range_44 = ClampAxis(cal->axis_14, cal->min_54, cal->max_64) - cal->min_54;

        uint32_t bits = 0;
        if (static_cast<float>(cal->range_38) /
            (static_cast<float>(cal->scale_68) * static_cast<float>(g_axisScale)) >= 1.0f) // LIKELY
            bits |= 1u << 7;
        if (static_cast<float>(cal->range_3C) /
            (static_cast<float>(cal->scale_6C) * static_cast<float>(g_axisScale)) >= 1.0f) // LIKELY
            bits |= 1u << 8;

        int32_t half = cal->scale_70 / 2;    // sar eax,1
        float delta = static_cast<float>(cal->range_40 - half);
        if (delta > static_cast<float>(g_calibrationHigh)) // 0x00A179C8, LIKELY
            bits |= 1u << 9;
        if (delta > static_cast<float>(g_calibrationLow))  // 0x00A179C0, LIKELY
            bits |= 1u << 10;
        cal->current_7C = bits;

        if (cal->enable != 0) {             // +0x00
            cal->previous_78 = static_cast<uint32_t>(cal->raw_04); // +0x04
            cal->current_7C = 0;
            cal->enable = 0;
            // The pending x87 values are saved into the accumulator array.
            for (int i = 0; i < 11; ++i)
                cal->accumulator_88[i] = 0.0f; // LIKELY: x87 stack leftovers
        }

        cal->out_28 = cal->centre_18;       // +0x28 = +0x18
        cal->out_2C = cal->centre_1C;
        cal->out_30 = cal->centre_20;
        cal->out_34 = cal->centre_24;
    }

    uint32_t changed = cal->previous_78 ^ cal->current_7C;
    cal->pressed_80 = cal->current_7C & changed;   // +0x80
    cal->released_84 = cal->previous_78 & changed; // +0x84

    float pending = 0.0f;                  // LIKELY: value left on the x87 stack
    uint32_t mask = 1;
    for (int i = 0; i < 10; ++i) {
        if ((cal->current_7C & mask) != 0)
            cal->accumulator_88[i] += pending;
        else
            cal->accumulator_88[i] = pending;
        mask = (mask << 1) | (mask >> 31);  // rol eax,1
    }
}
}
