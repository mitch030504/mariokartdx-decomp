// ---------------------------------------------------------------------------
// clGameInput.cpp - input state construction, lifetime and lock tests
//
// The catalog calls several of these "vtable_init" / "helper"; the bodies show
// constructors, destructors and predicate getters, so they are named by role.
// ---------------------------------------------------------------------------
#include "mkdx/game/input/clGameInput.h"
#include "mkdx/game/input/clInputManager.h"
#include "mkdx/game/input/clGameDriveInput.h"
#include "mkdx/game/input/input.h"
#include <new>
namespace mkdx {
// ---------------------------------------------------------------------------
// 0x006CA300 - per-frame input update (very large, 1,888 bytes, 185 x86
// branches). SUMMARY, not a line-level reconstruction. It is called by both
// input constructors with 1.0f and is vtable slot 7 of clGameInput. It
// consumes the DirectInput record (devices[0]: +0x590 in-use, +0x59C button
// count, +0x5A0 mask, +0x5A4 edge mask, +0x77C wheel type) and the JVS
// snapshot, then fills the 0x48-byte InputState (axes, flags, +0x30/+0x34/
// +0x38/+0x3C/+0x40 selectors) and the clGameInput floats +0x10/+0x14/+0x18.
// The lift is the exact reference; the input documents explain the axis
// normalisation, response curve and virtual button map it implements.
// ---------------------------------------------------------------------------
void clGameInput::UpdateDrive(float value)
{
    (void)value;
}
// 0x006C9F20 - InputState constructor. The object arrives in EAX (not ECX).
// @lift 006C9F20
// @this eax
// @class InputState
// @branches 7
// @indirect 0
// @extra 0x00,0x10,0x20 (array members reached with an index register)
InputState::InputState()
{
    field_24 = 0.0f;
    field_28 = 0.0f;
    field_30 = 2;
    field_3C = 2;
    field_2C = 0;
    field_34 = 3;
    field_38 = 1;
    field_40 = 3;
    field_44 = 0;
    for (int i = 0; i < 4; ++i) {          // 0x006C9F52 loop
        axis_00[i] = 0.0f;
        axis_10[i] = 0.0f;
        flags_20[i] = 0;
    }

    InputDeviceList *list = g_inputManager->device_list; // [0xEC29F4]+0x0C
    if (list->count != 0) {
        InputDeviceRecord *device = &list->devices[0];
        if (device->in_use != 0 && device->wheel_type == 0) { // +0x590, +0x77C
            field_30 = 1;
            field_34 = 0;
            field_38 = 3;
        }
    }
    if (list->count != 0) {
        InputDeviceRecord *device = &list->devices[0];
        if (device->in_use != 0 && device->wheel_type == 2) {
            field_2C = 1;
            field_30 = 5;
            field_34 = 3;
            field_38 = 1;
            field_3C = 4;
            field_40 = 5;
        }
    }
}
// 0x006CA130 - test one bit of the first device's held-button mask.
// @lift 006CA130
// @this none
// @branches 3
// @indirect 0
bool DeviceButtonDown(int bit)
{
    InputDeviceList *list = g_inputManager->device_list;
    if (list->count == 0)
        return false;
    InputDeviceRecord *device = &list->devices[0];
    if (device->in_use == 0)              // +0x590
        return false;
    if (device->button_count <= bit)      // +0x59C, signed
        return false;
    return (device->button_mask & (1u << bit)) != 0; // +0x5A0
}
// 0x006CA210 - clGameInput constructor (object in ESI, returns it in EAX).
// @lift 006CA210
// @this esi
// @class clGameInput
// @branches 1
// @indirect 0
// @extra 0x00 (vptr store is implicit in the constructor idiom)
clGameInput::clGameInput()
{
    axis_04 = 0.0f;                       // +0x04
    axis_08 = 0.0f;                       // +0x08

    InputState *state =
        static_cast<InputState *>(GuestNew(sizeof(InputState))); // 0x006CA221
    if (state != nullptr)
        ::new (state) InputState();       // 0x006C9F20 (this in EAX)
    object_0C = state;                    // +0x0C

    field_10 = 0.0f;                      // +0x10
    field_14 = 0.0f;                      // +0x14
    field_18 = 0.0f;                      // +0x18
    flag_1C = 0;                          // +0x1C
    UpdateDrive(1.0f);                    // 0x006CA300
}
// 0x006CA260 - scalar deleting destructor (vtable slot 0, argument on stack).
// @lift 006CA260
// @this edi
// @class clGameInput
// @branches 3
// @indirect 3
// @extra 0x00 (vptr re-installed; implicit in the destructor idiom)
clGameInput *clGameInput::Release(bool deleteThis)
{
    InputState *state = object_0C;        // +0x0C
    if (state != nullptr) {
        if (state->field_44 != 0) {        // +0x44
            --g_liveBlockCount;
            GuestFree(reinterpret_cast<void *>(state->field_44));
            state->field_44 = 0;
        }
        --g_liveBlockCount;
        GuestFree(state);
    }
    if (deleteThis & 1) {
        --g_liveBlockCount;
        GuestFree(this);
    }
    return this;
}
// 0x006CA2C0 - non-deleting destructor body.
// @lift 006CA2C0
// @this ecx
// @class clGameInput
// @branches 2
// @indirect 2
// @extra 0x00 (vptr re-installed; implicit in the destructor idiom)
void clGameInput::Destroy()
{
    InputState *state = object_0C;        // +0x0C
    if (state != nullptr) {
        if (state->field_44 != 0) {        // +0x44
            --g_liveBlockCount;
            GuestFree(reinterpret_cast<void *>(state->field_44));
            state->field_44 = 0;
        }
        --g_liveBlockCount;
        GuestFree(state);
    }
}
// ---------------------------------------------------------------------------
// Drive helpers (x87-heavy; the float stack is documented per step)
// ---------------------------------------------------------------------------
// 0x006CAA60 - first drive helper. Computes a wheel ratio from the device
// configuration when the drive board is present, then blends it through the
// response curve. `self` is the stack argument ([ebp+8], ret 4); ECX is saved
// but not used as `this`.
// The x87 sequence is exact in the lift; the comparisons below are the
// fucomp/fnstsw pairs and are marked LIKELY where the stack order is not
// fully decoded.
// @lift 006CAA60
// @this none
// @branches 12
// @indirect 0
float UpdateDriveHelper1(clGameInput *self)
{
    float value = 0.0f;                     // [ebp-4]

    if (g_driveBoard != nullptr && g_driveBoard->field_20 != 0) { // [0xEC2A08]
        InputDeviceConfig *config = g_inputManager->device_config; // [0xEC29F4]+0x10
        // x = centre[2] * axisScale; value = (field_40 - x) / x
        float x = static_cast<float>(config->centre_68[2]) *
                  static_cast<float>(g_axisScale); // +0x70, [0xA177D8]
        value = (static_cast<float>(config->field_40) - x) / x; // +0x40
    }

    InputState *state = self->object_0C;     // +0x0C
    if (state == nullptr)
        return value;

    if (value == 0.0f)                       // LIKELY (fucomp)
        return value;

    InputKeyboardState *keyboard = g_inputManager->keyboard_state; // [0xEC29F4]+0x04
    float other;
    if ((keyboard->field_40 & 4) != 0) {     // +0x40 bit 2
        other = g_negOne;                  // [0x00992668]
    } else if (DeviceButtonHeld(3)) {        // 0x006CA0A0 (bit in ECX)
        other = 1.0f;
    } else {
        other = value;                      // ST0 kept
    }
    value = other;

    float response = g_inputDefault;        // [0x0098BCD8] stored over [ebp+8]
    value = ResponseScale(&value, &response); // 0x006CA180

    if (value != 0.0f) {                     // LIKELY (fucomp against 0)
        InputDeviceList *list = g_inputManager->device_list; // [0xEC29F4]+0x0C
        if (list->count != 0) {              // +0x08
            InputDeviceRecord *active = list->active; // +0x00
            if (active->in_use != 0)        // +0x590
                value = active->field_62C;  // fld [ecx+0x62C]
        }
        if (list->count == 0 || list->active->in_use == 0 ||
            list->active->wheel_type != 2) { // +0x77C
            float fallback = g_inputDefault; // [0x0098BCD8]
            value = ResponseScale(&value, &fallback); // 0x006CA180
        }
    }
    return value;
}
// 0x006CABA0 - second drive helper: blends the board ratio with the response
// curve and the axis state. Same x87 idiom as 0x006CAA60.
// @lift 006CABA0
// @this none   (self at [ebp+8], ret 4)
// @branches 8
// @indirect 0
float UpdateDriveHelper2(clGameInput *self)
{
    float response = g_inputDefault;        // [0x0098BCD8]
    float value = 0.0f;                     // [ebp-4]

    if (g_driveBoard != nullptr && g_driveBoard->field_20 != 0) { // [0xEC2A08]
        InputDeviceConfig *config = g_inputManager->device_config; // [0xEC29F4]+0x10
        if (config->centre_68[2] != 0)        // +0x68? (fidiv [eax+0x68])
            value = static_cast<float>(config->field_38) /
                    static_cast<float>(config->centre_68[0]); // +0x38 / +0x68
    }

    InputState *state = self->object_0C;     // +0x0C
    if (state == nullptr)
        return value;

    if (response == value) {                 // fucompp, LIKELY
        return value;
    }

    InputKeyboardState *keyboard = g_inputManager->keyboard_state; // [0xEC29F4]+0x04
    if ((keyboard->field_44 & 0x20) != 0) {  // +0x44 bit 5
        value = 1.0f;
        ResponseScale(&response, &value);   // 0x006CA180
    }

    if (value != 0.0f) {                     // fucomp, LIKELY
        if (DeviceButtonDown(state->field_30)) { // 0x006CA130, +0x30
            float one = 1.0f;
            ResponseScale(&response, &one); // 0x006CA180
            value = one;
        }
    }

    if (value == 0.0f)                       // fucompp, LIKELY
        return value;

    return g_inputManager->device_list->count != 0
               ? state->field_24       // [ebx+0x24]
               : value;
}
// 0x006CACA0 - third drive helper: byte-for-byte the same body as 0x006CABA0
// except that the final axis read is [ebx+0x34] instead of [ebx+0x24].
// @lift 006CACA0
// @this none   (self at [ebp+8], ret 4)
// @branches 8
// @indirect 0
float UpdateDriveHelper3(clGameInput *self)
{
    float response = g_inputDefault;        // [0x0098BCD8]
    float value = 0.0f;

    if (g_driveBoard != nullptr && g_driveBoard->field_20 != 0) { // [0xEC2A08]
        InputDeviceConfig *config = g_inputManager->device_config; // [0xEC29F4]+0x10
        if (config->centre_68[2] != 0)
            value = static_cast<float>(config->field_38) /
                    static_cast<float>(config->centre_68[0]);
    }

    InputState *state = self->object_0C;     // +0x0C
    if (state == nullptr)
        return value;

    if (response == value)
        return value;

    InputKeyboardState *keyboard = g_inputManager->keyboard_state;
    if ((keyboard->field_44 & 0x20) != 0) {
        value = 1.0f;
        ResponseScale(&response, &value);   // 0x006CA180
    }

    if (value != 0.0f) {
        if (DeviceButtonDown(state->field_30)) { // 0x006CA130
            float one = 1.0f;
            ResponseScale(&response, &one); // 0x006CA180
            value = one;
        }
    }

    if (value == 0.0f)
        return value;

    return g_inputManager->device_list->count != 0
               ? static_cast<float>(state->field_34) // [ebx+0x34]
               : value;
}
// 0x006CADA0 - return field_18.
// @lift 006CADA0
// @this ecx
// @class clGameInput
// @branches 0
// @indirect 0
float clGameInput::GetField18()
{
    return field_18;                     // +0x18
}
// 0x006CADB0 - first lock test (keyboard +0x4C bit 0x2000, button +0x38).
// @lift 006CADB0
// @this ecx
// @class clGameInput
// @branches 7
// @indirect 0
// @delegated 0x20,0x80 (ecx is reloaded with the drive-board / config object)
bool clGameInput::LockTest1()
{
    bool locked = false;
    if (object_0C == nullptr)             // +0x0C
        return false;
    if (g_inputManager->keyboard_state->field_4C & 0x2000)
        locked = true;
    else if (DeviceButtonPressed(object_0C->field_38)) // 0x006CA0E0
        locked = true;

    if (g_driveBoard != nullptr && g_driveBoard->field_20 != 0) {
        if (g_inputManager->device_config->flags_80 & 0x01)
            locked = true;
    }
    return locked;
}
// 0x006CAE10 - second lock test (keyboard +0x44 bit 0x2000, button +0x38).
// @lift 006CAE10
// @this ecx
// @class clGameInput
// @branches 7
// @indirect 0
// @delegated 0x20,0x7C (ecx is reloaded with the drive-board / config object)
bool clGameInput::LockTest2()
{
    bool locked = false;
    if (object_0C == nullptr)             // +0x0C
        return false;
    if (g_inputManager->keyboard_state->field_44 & 0x2000)
        locked = true;
    else if (DeviceButtonDown(object_0C->field_38)) // 0x006CA130
        locked = true;

    if (g_driveBoard != nullptr && g_driveBoard->field_20 != 0) {
        if (g_inputManager->device_config->flags_7C & 0x01)
            locked = true;
    }
    return locked;
}
// 0x006CAE70 - third lock test (keyboard +0x48 bit 0x80, button 0x0A).
// @lift 006CAE70
// @this ecx
// @class clGameInput
// @branches 4
// @indirect 0
bool clGameInput::LockTest3()
{
    if (object_0C == nullptr)             // +0x0C
        return false;
    if (g_inputManager->keyboard_state->field_48 & 0x80)
        return true;
    if (DeviceButtonPressed(0x0A))        // 0x006CA0E0
        return true;
    if (g_inputManager->device_config->flags_80 & 0x02)
        return true;
    return false;
}
// 0x006CB250 - clGameDriveInput constructor (object in ESI, returns it).
// The catalog files it under clGameInput, but it installs vtable 0x009DC0F4
// and initialises the two drive-input floats.
// @lift 006CB250
// @this esi
// @class clGameDriveInput
// @branches 1
// @indirect 0
// @extra 0x00 (vptr store; both the base and the final vtable are written)
clGameDriveInput::clGameDriveInput()
{
    axis_04 = 0.0f;                      // +0x04
    axis_08 = 0.0f;                      // +0x08

    InputState *state =
        static_cast<InputState *>(GuestNew(sizeof(InputState)));
    if (state != nullptr)
        ::new (state) InputState();       // 0x006C9F20
    object_0C = state;                   // +0x0C

    field_10 = 0.0f;                     // +0x10
    field_14 = 0.0f;                     // +0x14
    field_18 = 0.0f;                     // +0x18
    flag_1C = 0;                         // +0x1C
    UpdateDrive(1.0f);                   // 0x006CA300
    input_value = 0.0f;                  // +0x20
    smoothed_value = 0.0f;               // +0x24
}
}
