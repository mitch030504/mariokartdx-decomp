// ---------------------------------------------------------------------------
// clSequenceLogo.cpp - from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceLogo.h"
#include "mkdx/ui/clSequenceManager.h"
namespace mkdx {
namespace {
struct VirtualObject {
    virtual void Release(int mode);
};
} // namespace
// 0x00763FE0 - deleting destructor (this in ECX, kept in ESI): vtable
// 0x009F5748, releases +0x28, installs the base vtable 0x009F4D2C and, when
// bit 0 of the argument is set, decrements [0x00EAF02C] and frees the object.
// @lift 00763FE0
// @this esi
// @class clSequenceLogo
// @branches 2
// @indirect 2
void clSequenceLogo::Release(bool deleting)
{
    SehChain seh(0x00A57ABC);        // SEH cookie, handler 0x008F3068

    // vtable = 0x009F5748 (implicit)
    if (field28 != nullptr) {        // +0x28
        static_cast<VirtualObject *>(field28)->Release(1);
        field28 = nullptr;
    }
    // vtable = 0x009F4D2C (base, implicit)
    if (deleting) {
        --g_liveBlockCount;          // 0x00EAF02C
        FreeMemory(this);            // [0x00943480]
    }
}
// 0x00764060 - builds the +0x28 object: allocates 0x168 bytes, constructs it
// with 0x007E74F0 and stores the result (or null on allocation failure).
// @lift 00764060
// @this esi
// @class clSequenceLogo
// @branches 1
// @indirect 0
void clSequenceLogo::InitLogo()
{
    SehChain seh(0x00A57ABC);        // SEH cookie, handler 0x008F2F4B

    void *block = AllocGuestBlock(0x168);  // 0x00830CA0
    if (block != nullptr) {
        field28 = fn_007E74F0(block);  // 0x007E74F0, +0x28
    } else {
        field28 = nullptr;          // +0x28
    }
}
// 0x007640D0 - vtable slot 3: advances the [0x00EAEE6C] scene phase (storing
// 0x007BDD30's result into [0x00EAEE58]+0x40 when the phase reaches 6), then
// runs the fixed draw/transform tail: 0x0075F540 fills the [ebp-0x44] scratch,
// and 0x00849910 is called with ecx = 0x64, edx = 0x14 and a 4-float (all 1.0)
// matrix argument. The security cookie closes the frame.
// @lift 007640D0
// @this none
// @branches 4
// @indirect 0
void clSequenceLogo::Slot3()
{
    SehChain seh(0x00A57ABC);        // SEH cookie

    int32_t state = g_sceneManager->scenePhase;  // 0x00EAEE6C, +0x10
    if (state == -1) {
        if (state == 6) {
            g_sceneManager->scenePhase = -1;
        } else {
            g_sceneManager->scenePhase = state + 1;
        }
    } else if (state == 6) {
        g_sequenceManager->field40 = ComputeNextSelector();  // 0x00EAEE58 +0x40
        int32_t phase = g_sceneManager->scenePhase;          // +0x10
        if (phase == 6)
            g_sceneManager->scenePhase = -1;
        else
            g_sceneManager->scenePhase = phase + 1;
    }

    void *owner = *reinterpret_cast<void **>(0x00EAF4A4);  // [0x00EAF4A4]
    (void)owner;
    float scratch[0x11] = {};        // [ebp-0x44]
    fn_0075F540(scratch, 0x009B0F98, 0x009F5734);  // 0x0075F540 (EDX = scratch)

    float ones[4] = {1.0f, 1.0f, 1.0f, 1.0f};      // four fld1 stores
    fn_00849910(0x64, 0x14, scratch, 0, ones);     // 0x00849910 (ECX=0x64, EDX=0x14)

    fn_008C68A1(seh.saved ^ reinterpret_cast<uint32_t>(&seh));  // 0x008C68A1
}
}
