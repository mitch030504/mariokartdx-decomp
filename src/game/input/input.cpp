// ---------------------------------------------------------------------------
// input.cpp - cabinet debounce, device bit tests, input window thread
// ---------------------------------------------------------------------------
#include "mkdx/game/input/input.h"
namespace mkdx {
// Win32 thread helpers (IAT slots 0x00943478 / 0x009431B8 / 0x009431BC).
extern "C" uintptr_t _beginthreadex(void *security, unsigned stack_size,
                                   unsigned (MKDX_STDCALL *start)(void *),
                                   void *arg, unsigned flags,
                                   unsigned *thread_id);
extern "C" int MKDX_STDCALL SetThreadPriority(void *handle, int priority);
extern "C" unsigned MKDX_STDCALL ResumeThread(void *handle);
// Thread creation flag: start suspended so the priority can be set first.
constexpr unsigned kCreateSuspended = 0x4;
// ---------------------------------------------------------------------------
// 0x00770770 - input system creation. SUMMARY, not a line-level
// reconstruction: it installs a SEH frame, re-initialises the input settings
// object at [0xEC29BC], creates the game window (0x00867430), then builds the
// manager, the D3D9 device and the JVS/drive-board objects:
//   0x008467B0  bad_alloc / error path
//   0x00857240  D3D9 device creation
//   0x004B6E50  CHandle init
//   0x00830CA0  operator new (0xC4) for the manager object at [0xEAEE70]
//   0x008007C0  clTaskBase init
//   0x00404F80  render subsystem init
//   0x0071BAB0  network config init (only when [0xEC29C8]+3 == 0)
//   0x0047E7D0  _com_error vtable init
//   0x005F8CA0  testmode settings -> [0xEC2A08]
//   0x005F5100  thread object init (drive board +0x190 / scene object)
//   0x005F56F0  thread object init (drive board +0x188)
//   0x00830CA0  operator new (0x35C) for the rival data at [0xEAEEA4]
//   0x00672E00  rival data ctor
//   0x00673190  AI init
//   0x006732A0  rank parameter load
//   0x00608A40  message error init
//   0x0084BEC0  live camera preview create
//   0x0042E4B0  input window thread start
// It returns 1 and stores [0xEAFA00] into self+0x0C. The exact argument
// registers are preserved in lift/00770770.c.
// ---------------------------------------------------------------------------
void InputSystemCreate(void *self)
{
    // [0xEC29BC] input settings: +0x04 = 1.0f, +0x50 = 0, +0x10/+0x14 copied
    // from the first returned display mode; [0x00996C30] stored at +0x00.
    // Then the window/manager/device objects listed above are created; the
    // caller's object receives the launcher handle at +0x0C.
    (void)self;
}
// ---------------------------------------------------------------------------
// 0x00773AF0 - input menu state machine. SUMMARY. Fields: +0x00 float,
// +0x04 byte, +0x08 dword state, +0x18 dword index, +0x20 byte active,
// +0x24 pointer to a 0x58-byte-strided menu list. It transitions
//   active == 0: probe clGameInput::IsInputLocked (0x006CAF80) and
//   LockInputMenu (0x006CAFE0), then drive vtable calls on each list entry
//   with packed keys (0x52665F99, 0x995BCEF3, 0x4DFB91DF, 0x6B01EEC2,
//   0xF06AEDEA, 0x24CAB2C6); the active state exits when +0x00 equals the
//   double at 0x00A17748.
// ---------------------------------------------------------------------------
void InputMenuStateUpdate(void *self)
{
    (void)self;
}
// 0x0042E4B0 - start the input window thread exactly once.
// The object is in ESI; +0xD14 is a word flag, +0xCF4 the thread handle.
// @lift 0042E4B0
// @this esi
// @class InputWindow
// @branches 1
// @indirect 3
void InputWindowThreadStart(InputWindow *window)
{
    if (window->thread_started != 0)      // cmp byte [esi+0xD14], 0
        return;
    window->thread_started = 1;           // mov word [esi+0xD14], 1
    uintptr_t thread = _beginthreadex(nullptr, 0, &InputWindowThreadProc,
                                     window, kCreateSuspended, nullptr);
    window->thread_handle = reinterpret_cast<void *>(thread); // +0xCF4
    SetThreadPriority(window->thread_handle, 0);
    ResumeThread(window->thread_handle);
}
// 0x005F8E00 - eight-sample debounce.
// The committed bit flips only when all eight ring entries differ from it.
// The lift also clears the bit when the scene index is outside 0..4 or when
// the scene table entry is 0x6F; input-testmode.md only documents the latter.
// @lift 005F8E00
// @this eax
// @class CabinetSwitch
// @branches 7
// @indirect 0
// @extra 0x199 (ring base reached with an index register)
void SwitchDebounce(CabinetSwitch *sw)
{
    if (sw->enable == 0) {                // +0x1A2
        sw->committed = 0;               // +0x1A1
        return;
    }

    // [0xAAAC3C] holds a pointer P; P+0x38 is the current scene index and
    // P+0x3C is the scene table.
    uint8_t *sceneTable = *reinterpret_cast<uint8_t **>(g_sceneRoot);
    int32_t scene = *reinterpret_cast<int32_t *>(sceneTable + 0x38);
    if (scene < 0 || scene >= 5 ||
        *reinterpret_cast<uint32_t *>(sceneTable + 0x3C + scene * 4) == 0x6F) {
        sw->committed = 0;
        return;
    }

    sw->ring[sw->ring_index] = sw->raw;   // ring +0x199, raw +0x15E
    uint8_t committed = sw->committed;
    int i = 0;
    while (i < 8 && sw->ring[i] != committed)
        ++i;
    if (i == 8)
        sw->committed = committed ^ 1;
    if (++sw->ring_index == 8)            // +0x1A4
        sw->ring_index = 0;
}
// 0x006C9FD0 - test one bit of the first device's +0x69C word.
// @lift 006C9FD0
// @this none
// @branches 3
// @indirect 0
bool InputBitPressed(int bit)
{
    InputDeviceList *list = g_inputManager->device_list; // [0xEC29F4]+0x0C
    if (list->count == 0)                 // +0x08
        return false;
    InputDeviceRecord *device = list->active; // +0x00
    if (device->in_use == 0)              // +0x590
        return false;
    return (device->field_69C & (1u << bit)) != 0; // +0x69C
}
// 0x006CA0E0 - test one bit of the first device's pressed-edge mask.
// @lift 006CA0E0
// @this none
// @branches 3
// @indirect 0
bool DeviceButtonPressed(int bit)
{
    InputDeviceList *list = g_inputManager->device_list;
    if (list->count == 0)
        return false;
    InputDeviceRecord *device = list->active;
    if (device->in_use == 0)              // +0x590
        return false;
    if (device->button_count <= bit)      // +0x59C, signed
        return false;
    return (device->button_pressed & (1u << bit)) != 0; // +0x5A4
}
// 0x006CAF10 - extra lock test of a clGameInput.
// @lift 006CAF10
// @this ecx
// @class clGameInput
// @branches 4
// @indirect 0
bool clGameInput::ExtraLockTest()
{
    if (object_0C == 0)                  // +0x0C
        return false;
    if (g_inputManager->keyboard_state->field_48 & 0x20) // [0xEC29F4]+4 -> +0x48
        return true;
    if (DeviceButtonPressed(1))           // 0x006CA0E0
        return true;
    if (g_inputManager->device_config->flags_80 & 0x01) // +0x10 -> +0x80
        return true;
    return false;
}
// 0x006CAF80 - full lock test of a clGameInput (object in EDI).
// @lift 006CAF80
// @this edi
// @class clGameInput
// @branches 6
// @indirect 0
bool clGameInput::IsInputLocked()
{
    if (object_0C == 0)                  // +0x0C
        return false;
    InputObject *object = reinterpret_cast<InputObject *>(object_0C);
    if (g_inputManager->keyboard_state->field_48 & 0x2000000)
        return true;
    if (DeviceButtonPressed(object->selector_3C)) // 0x006CA0E0, object +0x3C
        return true;
    if (InputBitPressed(0x1A))            // 0x006C9FD0
        return true;
    if (g_inputManager->device_config->flags_80 & 0x80)
        return true;
    if (ExtraLockTest())                 // 0x006CAF10
        return true;
    return false;
}
// 0x006CAFE0 - combined input check: keyboard bit 0x1000000, object button,
// config bit 0x100, then vtable slot 4. Object in EDI.
// @lift 006CAFE0
// @this edi
// @class clGameInput
// @branches 6
// @indirect 1
bool clGameInput::CheckInput()
{
    if (object_0C == 0)                  // +0x0C
        return false;
    if (g_inputManager->keyboard_state->field_48 & 0x1000000)
        return true;
    InputObject *object = reinterpret_cast<InputObject *>(object_0C);
    if (DeviceButtonPressed(object->field_40)) // 0x006CA0E0, object +0x40
        return true;
    if (InputBitPressed(0x19))            // 0x006C9FD0
        return true;
    if (g_inputManager->device_config->flags_80 & 0x100)
        return true;
    if (Slot4())                         // vtable slot 4
        return true;
    return false;
}
// ---------------------------------------------------------------------------
// 0x00770770 - input system creation. SEH-guarded (frame at fs:[0], cookie
// 0x00A57ABC checked with 0x008C68A1); `self` is at [ebp+8] (ret 4).
// The summary's call roles are kept; every call is in the body.
// @lift 00770770
// @this none
// @branches 14
// @indirect 2
// @delegatedGlobals 0x00A57ABC (stack cookie)
// ---------------------------------------------------------------------------
int32_t InputSystemCreate(InputSystemSelf *self)
{
    if (g_inputSettings != nullptr) {       // 0x00EC29BC
        InputSettings *settings = static_cast<InputSettings *>(g_inputSettings);
        settings->field_04 = 1.0f;          // +0x04
        settings->field_50 = 0;             // +0x50
        uint64_t time = 0;
        if (ReadSystemTime(&time) != 0) {   // [0x0094318C]
            settings->field_10 = static_cast<uint32_t>(time);      // +0x10
            settings->field_14 = static_cast<uint32_t>(time >> 32); // +0x14
        }
        if (g_inputSettings != nullptr)
            settings->field_00 = g_inputSettingGain; // 0x00996C30
    }

    void *earlyObject = g_inputEarlyObject; // 0x00EAF49C
    clInputManager *manager = g_inputManager; // 0x00EC29F4
    void *scene = g_sceneObjectB;           // 0x00EC372C
    void *d3dObject = g_d3dDeviceObject;    // 0x00EC375C
    void *handleObject = g_handleObject;    // 0x00EC2A34

    if (CreateGuestWindow() == 0)           // 0x00867430
        return 0;
    if (earlyObject != nullptr && ErrorHandler_008467B0() == 0) // 0x008467B0
        return 0;
    void **managerVtable = *reinterpret_cast<void ***>(manager);
    int32_t (*managerSlot0)() = reinterpret_cast<int32_t (*)()>(managerVtable[0]);
    if (managerSlot0() == 0)                // virtual slot 0
        return 0;

    // Initialise the scene object and create the device objects.
    uint8_t *sceneBytes = static_cast<uint8_t *>(scene);
    *reinterpret_cast<uint32_t *>(sceneBytes + 0x00) = 0;
    *reinterpret_cast<uint32_t *>(sceneBytes + 0x04) = 0;
    *reinterpret_cast<uint32_t *>(sceneBytes + 0x08) = 0;
    *reinterpret_cast<uint32_t *>(sceneBytes + 0x10) = 0;
    *reinterpret_cast<uint32_t *>(sceneBytes + 0x14) = 0;
    *reinterpret_cast<uint32_t *>(sceneBytes + 0x0C) = 8;
    *reinterpret_cast<uint32_t *>(sceneBytes + 0x18) = 0xFFFFFFFF;
    D3D9DeviceCreate(d3dObject);           // 0x00857240
    CHandleInit(handleObject);             // 0x004B6E50 (ECX = handleObject)

    void *managerObject = GuestNew(0xC4);   // 0x00830CA0
    if (managerObject != nullptr)
        managerObject = ObjectInit_008007C0(managerObject); // 0x008007C0
    else
        managerObject = nullptr;
    g_inputManagerObject = managerObject;   // 0x00EAEE70

    RenderSubsystemInit();                 // 0x00404F80
    if (g_operatorSettings->option_secondPad == 0) // 0x00EC29C8 + 3
        NetworkConfigInit();               // 0x0071BAB0
    ComErrorVtableInit(g_comErrorObject);   // 0x0047E7D0 (ECX = 0x00EC2A18)
    TestmodeSettingsInit();                // 0x005F8CA0
    if (g_driveBoard->field_190 != 0)       // 0x00EC2A08
        DriveBoardThreadInit1();           // 0x005F5100
    if (g_driveBoard->field_188 != 0)
        DriveBoardThreadInit2();           // 0x005F56F0
    if (g_sceneObjectA != nullptr &&
        *reinterpret_cast<uint32_t *>(g_sceneObjectA) != 0)
        DriveBoardThreadInit1();           // 0x005F5100

    void *rival = GuestNew(0x35C);          // 0x00830CA0
    if (rival != nullptr)
        rival = RivalDataCtor(rival);       // 0x00672E00
    else
        rival = nullptr;
    g_rivalData = rival;                   // 0x00EAEEA4
    AiInit();                              // 0x00673190
    RankParameterLoad();                   // 0x006732A0
    MessageErrorInit(g_sceneRoot);         // 0x00608A40, 0x00AAAC3C
    LiveCameraPreviewCreate(g_cameraPreview); // 0x0084BEC0, 0x00EC29EC
    if (g_inputWindow != nullptr)          // 0x00EC29F0
        InputWindowThreadStart(static_cast<InputWindow *>(g_inputWindow)); // 0x0042E4B0

    self->field_0C = g_launcherHandle;      // +0x0C, 0x00EAFA00
    return 1;
}
// ---------------------------------------------------------------------------
// 0x00773AF0 - input menu state machine (object in ECX, moved to EBX).
// While inactive it probes clGameInput::IsInputLocked (0x006CAF80) and
// CheckInput (0x006CAFE0); once active it sends six packed keys to vtable
// slot 5 (+0x14) of the current menu entry (stride 0x58) and then resets the
// entry value. The active state ends when +0x00 equals the double at
// 0x00A17748.
// @lift 00773AF0
// @this ebx   (ebx = ecx at entry)
// @class InputMenuState
// @branches 6
// @indirect 6
// @extra 0x00 (float reached as [ebx])
// ---------------------------------------------------------------------------
void InputMenuStateUpdate(InputMenuState *self)
{
    if (self->active != 0) {                // +0x20
        if (self->value == static_cast<float>(g_menuEndValue)) { // fcomp [0xA17748]
            self->field_04 = 0;            // +0x04
            self->value = 0.0f;            // +0x00
            self->field_08 = 5;            // +0x08
        }
        return;
    }

    clGameInput *input = g_gameInput;       // 0x00EAEE60
    if (input->IsInputLocked() != 0) {      // 0x006CAF80
        self->field_18 = 0;                // +0x18
        self->active = 1;
    } else if (input->CheckInput() != 0) {  // 0x006CAFE0
        self->field_18 = 2;
        self->active = 1;
    }

    if (self->active == 1) {                // L_00773B25
        if (g_handleObject != nullptr)      // 0x00EC2A34
            HandleUpdate(g_handleObject,
                         reinterpret_cast<uint32_t>(g_inputManagerObject) + 0x90); // 0x004B75D0

        InputMenuEntry *entry = self->entries; // +0x24
        auto sendKey = [&entry](uint32_t key, int32_t arg) {
            using KeyFn = void (*)(InputMenuEntry *, uint32_t, int32_t);
            KeyFn fn = *reinterpret_cast<KeyFn *>(
                reinterpret_cast<uint8_t *>(entry->field_58) + 0x14); // vtable slot 5
            fn(entry, key, arg);
            entry = reinterpret_cast<InputMenuEntry *>(
                reinterpret_cast<uint8_t *>(entry) + 0x58);
        };

        int32_t selector = 2;              // EDI
        sendKey(0x52665F99, self->field_18 == 0 ? 3 : 0);
        sendKey(0x995BCEF3, self->field_18 != 0 ? 1 : 0);
        sendKey(0x4DFB91DF, self->field_18 == 0 ? 3 : 0);
        sendKey(0x6B01EEC2, self->field_18 == selector ? 3 : 0);
        sendKey(0xF06AEDEA, self->field_18 != selector ? 1 : 0);
        sendKey(0x24CAB2C6, self->field_18 == selector ? 3 : 0);

        self->value = 0.0f;                // +0x00
        self->field_04 = 1;                // +0x04
    }
}
}
