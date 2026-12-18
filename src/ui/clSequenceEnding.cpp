// ---------------------------------------------------------------------------
// clSequenceEnding.cpp - ending selector (RTTI clSequenceEnding).
// The ctor 0x00762660 is reconstructed with the clSequenceBase group.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
#include "mkdx/ui/clSequenceManager.h"
namespace mkdx {
// 0x007E1A80: destructor of the embedded ending scene at +0x28.
void DestroyEndingSub28(void *sub);
// 0x0075F540: formats a label into the caller's buffer.  Custom ABI:
// owner in ESI, output buffer in EDX, two literals pushed.
void BuildLabel(void *owner, char *out, const char *kind, const char *name);
// 0x00849910: appends a screen label.  Register/stack split is inferred from
// the two call sites: x in ECX, y in EDX, then four floats, text and a flag.
void screen_label_append(int x, int y, float r, float g, float b, float a,
                         const char *text, int flags);
// 0x008C68A1: /GS stack cookie check.
extern "C" void __security_check_cookie(uintptr_t cookie);
// @lift 007626D0
// @this esi
// @class clSequenceEnding
// @branches 1
// @indirect 1
// @extra 0x28
void clSequenceEnding::Release(int freeFlag)
{
    // Scalar deleting destructor (slot 0): destroy the embedded scene, then
    // free when the flag's low bit is set.
    DestroyEndingSub28(&sub_28);
    if (freeFlag & 1) {
        --g_crtBlockCount;
        FreeGuestBlock(this);
    }
}
// @lift 00762750
// @this ecx
// @class clSequenceEnding
// @branches 2
// @indirect 0
// @delegated 0x40
void clSequenceEnding::Update()
{
    // [0xEAEE60] g_pGameInput, [0xEC29F4] g_camera_state,
    // [0xEAEE58] g_pSequenceManager, [0xEAF4A4] text/label owner.
    if (static_cast<clGameInputView *>(g_pGameInput)->field_0C != 0) {
        // Computed from the camera state and then dropped; the lift never
        // uses the value (dead code kept in the original build).
        uint8_t *camera = static_cast<clCameraState *>(g_cameraState)->field_10;
        (void)((*reinterpret_cast<uint32_t *>(camera + 0x80) >> 10) & 1);
    }
    if (field_100 == 10)
        static_cast<clSequenceManager *>(g_pSequenceManager)->pending = 0x2D;

    void *textOwner = *reinterpret_cast<void **>(0x00EAF4A4);
    char text[0x44];
    BuildLabel(textOwner, text, reinterpret_cast<const char *>(0x009B0F98),
               reinterpret_cast<const char *>(0x009F54B4));
    screen_label_append(0x64, 0x14, 1.0f, 1.0f, 1.0f, 1.0f, text, 0);
    // /GS epilogue: [ebp-4] ^ ebp then the runtime check.
    __security_check_cookie(0);
}
}
