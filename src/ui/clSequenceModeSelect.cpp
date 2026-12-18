// ---------------------------------------------------------------------------
// clSequenceModeSelect.cpp - from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceModeSelect.h"
#include "mkdx/ui/clSequenceManager.h"
namespace mkdx {
namespace {
struct VirtualObject {
    virtual void Release(int mode);
};
} // namespace
// 0x00765BE0 - deleting destructor wrapper: runs the destructor body and,
// when bit 0 of the argument is set, decrements [0x00EAF02C] and frees.
// @lift 00765BE0
// @this esi
// @class clSequenceModeSelect
// @branches 1
// @indirect 1
void clSequenceModeSelect::Release(bool deleting)
{
    this->~clSequenceModeSelect();  // 0x00765C10
    if (deleting) {
        --g_liveBlockCount;          // 0x00EAF02C
        FreeMemory(this);            // [0x00943480]
    }
}
// 0x00765C10 - destructor body (this in ECX, kept in ESI): vtable 0x009F5984,
// releases +0x30, installs 0x009F5948 and releases +0x2C (net slots) and
// +0x28 (helper + singleton [0x00EAEE74]), then installs 0x009F4D2C.
// @lift 00765C10
// @this esi
// @class clSequenceModeSelect
// @branches 3
// @indirect 2
clSequenceModeSelect::~clSequenceModeSelect()
{
    SehChain seh(0x00A57ABC);        // SEH cookie, handler 0x008F4DE8

    // vtable = 0x009F5984 (implicit)
    if (field30 != nullptr) {        // +0x30
        static_cast<VirtualObject *>(field30)->Release(1);
        field30 = nullptr;
    }
    // vtable = 0x009F5948 (menu-net base, implicit)
    if (subObject2C != nullptr) {    // +0x2C
        ReleaseSequenceNetSlots(subObject2C);  // 0x00765BA0
        subObject2C = nullptr;
    }
    if (field28 != nullptr) {        // +0x28
        --g_liveBlockCount;          // 0x00EAF02C
        g_sequenceNetState = nullptr;  // 0x00EAEE74
        FreeMemory(field28);        // [0x00943480]
        field28 = nullptr;
    }
    // vtable = 0x009F4D2C (base, implicit)
}
// 0x00765CB0 - builds the +0x30 object once (when [0x00EAD0D0] is clear):
// allocates 0x178 bytes and constructs it with 0x007E95F0; then clears
// [0x00EB90A8].
// @lift 00765CB0
// @this esi
// @class clSequenceModeSelect
// @branches 2
// @indirect 0
void clSequenceModeSelect::InitModeSelect()
{
    SehChain seh(0x00A57ABC);        // SEH cookie, handler 0x0090A4CB

    if (g_ead0d0 == 0) {             // 0x00EAD0D0
        void *block = AllocGuestBlock(0x178);  // 0x00830CA0
        if (block != nullptr)
            field30 = fn_007E95F0(block);  // 0x007E95F0, +0x30
        else
            field30 = nullptr;      // +0x30
    }
    g_eb90a8 = 0;                   // 0x00EB90A8
}
// 0x00765D30 - vtable slot 5: sets the +0x34 byte.
// @lift 00765D30
// @this ecx
// @class clSequenceModeSelect
// @branches 0
// @indirect 0
void clSequenceModeSelect::Slot5()
{
    b34 = 1;                         // +0x34
}
// 0x00765D40 - vtable slot 3: when [0x00EAD0D0] is set, forces [0x00EB8F88]
// to 6 and posts 0x007BDD30's selector; otherwise advances the [0x00EAEE6C]
// scene phase and, on phase 6, posts the next selector (0x15 when the +0x34
// flag is set and the network sync state is below 2), refreshes scene objects
// and clears the [0x00EAEE5C] selection record.
// @lift 00765D40
// @this edi
// @class clSequenceModeSelect
// @branches 18
// @indirect 0
void clSequenceModeSelect::Slot3()
{
    if (g_ead0d0 != 0) {             // 0x00EAD0D0
        g_eb8f88 = 6;               // 0x00EB8F88
        g_sequenceManager->field40 = ComputeNextSelector();  // 0x007BDD30
        return;
    }
    int32_t phase = g_sceneManager->scenePhase;  // 0x00EAEE6C, +0x10
    if (phase == -1) {
        if (phase == 6) {
            g_sceneManager->scenePhase = -1;
            return;
        }
        g_sceneManager->scenePhase = phase + 1;
        return;
    }
    if (phase != 6)
        return;

    int32_t sel = static_cast<int32_t>(
        reinterpret_cast<uintptr_t>(ComputeNextSelector()));  // 0x007BDD30
    if (b34 != 0) {                  // +0x34
        if (QueryNetworkSyncState() >= 2)  // 0x0071D870
            g_sequenceManager->field40 = reinterpret_cast<void *>(sel);
        else
            g_sequenceManager->field40 = reinterpret_cast<void *>(0x15);
    } else {
        g_sequenceManager->field40 = reinterpret_cast<void *>(sel);
    }

    int32_t p = g_sceneManager->scenePhase;   // +0x10
    if (p == 6)
        g_sceneManager->scenePhase = -1;
    else
        g_sceneManager->scenePhase = p + 1;

    if (sel == 0x1F || sel == 0x1D) {
        if (g_eaee70 != nullptr)     // 0x00EAEE70
            ReleaseSceneObject(g_eaee70, 0x64);  // 0x00800B20
        if (g_ec2a34 != nullptr) {   // 0x00EC2A34
            fn_004B7D00(0x64);       // 0x004B7D00
            if (g_ec2a34 != nullptr)
                fn_004B7AC0(g_ec2a34, 0x11, 4);   // 0x004B7AC0
        }
    }

    if (sel == 0x16 || sel == 0x1F || sel == 0x1D) {
        ModeSelectGlobal *obj = g_eaee5c;  // 0x00EAEE5C
        if (obj != nullptr && g_sceneManager != nullptr && obj->b2701 != 0) {
            g_eb8fdc = 0;           // 0x00EB8FDC
            obj->fA4 = 0;           // +0xA4
            g_eaee5c->fA8 = g_eb8fdc;    // +0xA8
            g_eaee5c->b2701 = 0;     // +0x2701
            g_eb8f9c = 0;           // 0x00EB8F9C
        }
    }
}
}
