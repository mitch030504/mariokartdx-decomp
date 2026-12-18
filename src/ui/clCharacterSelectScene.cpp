// ---------------------------------------------------------------------------
// clCharacterSelectScene.cpp - character-select scene members.
//
// Reconstructed in chunk 3: the name getter, the deleting destructor, the
// destructor body, the two menu-root flag setters, the selection-state
// predicate, the ring-index getter, the +0x28 thunk, the kart-draw gate and
// the state forwarder. The constructor (0x007D6EB0) and the large slot bodies
// are recorded as deferred in REPORT.md.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clCharacterSelectScene.h"
namespace mkdx {
void *g_characterSelectState;          // 0x00EAF4BC
const char kCharacterSelectSceneName[] = ""; // 0x00A05810 (content not decoded)
void DestroyCharacterSelectPart400(void *object);   // 0x007CF6C0
void DestroyCharacterSelectPart398(void *object);   // 0x008494D0
void DestroyCharacterSelectPart264(void *object);   // 0x00785CD0
void DestroyCharacterSelectPartEC(void *object);    // 0x00778560
void FinalizeCharacterSelect(clCharacterSelectScene *scene); // 0x007F6100
// 0x007D6E70 - name getter: when the size at +0xE0 is zero, assigns the scene
// name literal at 0x00A05810 into the buffer at +0xD0; returns the heap
// pointer when the capacity at +0xE4 is >= 0x10, else the inline buffer.
// @lift 007D6E70
// @this edi
// @class clCharacterSelectScene
// @branches 2
// @indirect 0
// @extra 0xD0 (the buffer is addressed with lea)
const char *clCharacterSelectScene::Name()
{
    if (nameSize == 0)                                     // +0xE0
        assign(nameBuffer, kCharacterSelectSceneName);      // 0x00833670
    return nameCapacity >= 0x10                            // +0xE4
        ? *reinterpret_cast<const char **>(nameBuffer)
        : nameBuffer;
}
// 0x007D7050 - MSVC scalar deleting destructor (slot 0, `ret 4`).
// @lift 007D7050
// @this esi   (esi = ecx at entry)
// @class clCharacterSelectScene
// @branches 1
// @indirect 1
clCharacterSelectScene *clCharacterSelectScene::Release(bool deleteThis)
{
    this->~clCharacterSelectScene();   // 0x007D7080
    if (deleteThis & 1) {
        --g_liveBlockCount;            // 0x00EAF02C
        ::operator delete(this);       // [0x00943480]
    }
    return this;
}
// 0x007D7080 - destructor body: installs vtable 0x00A0586C, destroys the
// parts at +0x400/+0x398/+0x264/+0xEC, frees the name buffer when it owns heap
// storage, resets it to the empty SSO state and finalizes the scene.
// @lift 007D7080
// @this edi   (object arrives on the stack)
// @class clCharacterSelectScene
// @branches 1
// @indirect 1
clCharacterSelectScene::~clCharacterSelectScene()
{
    DestroyCharacterSelectPart400(reinterpret_cast<uint8_t *>(this) + 0x400); // 0x007CF6C0
    DestroyCharacterSelectPart398(reinterpret_cast<uint8_t *>(this) + 0x398); // 0x008494D0
    DestroyCharacterSelectPart264(reinterpret_cast<uint8_t *>(this) + 0x264); // 0x00785CD0
    DestroyCharacterSelectPartEC(reinterpret_cast<uint8_t *>(this) + 0xEC);   // 0x00778560
    if (nameCapacity >= 0x10) {                            // +0xE4
        --g_liveBlockCount;                                // 0x00EAF02C
        ::operator delete(*reinterpret_cast<void **>(nameBuffer)); // [0x00943480]
    }
    nameCapacity = 0xF;                                    // +0xE4
    nameSize = 0;                                          // +0xE0
    nameBuffer[0] = 0;                                     // +0xD0
    FinalizeCharacterSelect(this);                         // 0x007F6100
}
// 0x007D72C0 - stores 1 at [0xEC2A08]+0x16C and +0x168.
// @lift 007D72C0
// @this none
// @class clCharacterSelectScene
// @branches 0
// @indirect 0
void clCharacterSelectScene::SetMenuRootFlags()
{
    MenuRootFlags *root = static_cast<MenuRootFlags *>(g_menuRoot); // 0x00EC2A08
    root->field16C = 1;                // +0x16C
    root->field168 = 1;                // +0x168
}
// 0x007D72E0 - clears [0xEC2A08]+0x16C and +0x168.
// @lift 007D72E0
// @this none
// @class clCharacterSelectScene
// @branches 0
// @indirect 0
void clCharacterSelectScene::ClearMenuRootFlags()
{
    MenuRootFlags *root = static_cast<MenuRootFlags *>(g_menuRoot); // 0x00EC2A08
    root->field16C = 0;                // +0x16C
    root->field168 = 0;                // +0x168
}
// 0x007D7300 - true when the +0xEC object accepts, the +0x264 object accepts,
// the global state's +0x18 byte is clear, and the +0xC0 object (when present)
// accepts.
// @lift 007D7300
// @this esi   (esi = ecx at entry)
// @class clCharacterSelectScene
// @branches 5
// @indirect 3
bool clCharacterSelectScene::CheckSelectionState()
{
    uint8_t *globalState = static_cast<uint8_t *>(g_characterSelectState); // 0x00EAF4BC
    uint8_t globalFlag = globalState[0x18];                 // +0x18
    if (!CallVtableSlotBool(&fieldEC, 2))  // +0xEC, [vtable+0x08]
        return false;
    if (!CallVtableSlotBool(&field264, 2)) // +0x264, [vtable+0x08]
        return false;
    if (globalFlag != 0)
        return false;
    if (fieldC0 != nullptr && !CallVtableSlotBool(fieldC0, 2)) // +0xC0, [vtable+0x08]
        return false;
    return true;
}
// 0x007D7370 - returns the ring entry selected by +0x180, or -1 when the
// +0x24A byte is set.
// @lift 007D7370
// @this ecx
// @class clCharacterSelectScene
// @branches 1
// @indirect 0
// @extra 0x188 (indexed ring access)
int32_t clCharacterSelectScene::CurrentSlotValue()
{
    if (field24A != 0)                 // +0x24A
        return -1;
    int32_t index = field180;          // +0x180
    return static_cast<int32_t>(reinterpret_cast<intptr_t>(field188[index])); // +0x188
}
// 0x007BE600 - thunk: calls slot 3 of the +0x28 object, then tail-jumps to its
// slot 0.
// @lift 007BE600
// @this esi   (custom ABI: this in esi)
// @class clCharacterSelectScene
// @branches 0
// @indirect 2
void clCharacterSelectScene::DispatchSub28()
{
    CallVtableSlot(field28, 3);        // +0x28, [vtable+0x0C]
    CallVtableSlot(field28, 0);        // [vtable+0x00] (tail jump)
}
// 0x007CFF90 - asks the kart draw helper whether the +0x1A0 object is idle:
// the helper is called with -1 in EAX and the object in ECX; returns true when
// it reports zero.
// @lift 007CFF90
// @this eax   (custom ABI: object arrives in eax)
// @class clCharacterSelectScene
// @branches 0
// @indirect 0
bool clCharacterSelectScene::QueryCharacterGate()
{
    int32_t result = QueryKartDrawState(field1A0, -1);      // 0x00620940, +0x1A0
    return result == 0;
}
// 0x007D8480 - forwards to slot 4 of the +0x264 embedded object when +0xB3C
// is >= 5, else to slot 4 of the +0xEC one. Both calls pass &field as `this`.
// @lift 007D8480
// @this ecx
// @class clCharacterSelectScene
// @branches 1
// @indirect 2
void clCharacterSelectScene::ForwardState()
{
    if (fieldB3C >= 5) {              // +0xB3C (signed)
        CallVtableSlot(&field264, 4); // +0x264, [vtable+0x10]
        return;
    }
    CallVtableSlot(&fieldEC, 4);      // +0xEC, [vtable+0x10]
}
}
