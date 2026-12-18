// ---------------------------------------------------------------------------
// clSequenceCloneAvatarResult.cpp - clone avatar result selector
// (RTTI clSequenceCloneAvatarResult).  The ctor 0x0075F360 is in the
// clSequenceBase group.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
#include "mkdx/ui/clSequenceManager.h"
namespace mkdx {
struct ReleasableDestroy {
    virtual void destroy(int freeFlag) = 0;
};
// 0x007D9850: ctor of the 0x538-byte object stored at +0x28.
void *ConstructCloneAvatarResultObject(void *object);
// 0x0075F540: formats a label (owner ESI, out EDX, two literals pushed).
void BuildLabel(void *owner, char *out, const char *kind, const char *name);
// 0x00849910: appends a screen label (x ECX, y EDX, four floats, text, flag).
void screen_label_append(int x, int y, float r, float g, float b, float a,
                         const char *text, int flags);
extern "C" void __security_check_cookie(uintptr_t cookie);
// @lift 0075F390
// @this esi
// @class clSequenceCloneAvatarResult
// @branches 2
// @indirect 2
void clSequenceCloneAvatarResult::Release(int freeFlag)
{
    // Scalar deleting destructor (slot 0).
    if (field_28) {
        static_cast<ReleasableDestroy *>(field_28)->destroy(1);
        field_28 = nullptr;
    }
    if (freeFlag & 1) {
        --g_crtBlockCount;
        FreeGuestBlock(this);
    }
}
// @lift 0075F410
// @this esi
// @class clSequenceCloneAvatarResult
// @branches 1
// @indirect 0
void clSequenceCloneAvatarResult::Init()
{
    // SEH-guarded allocation (fs:[0] chain elided).
    void *object = AllocGuestBlock(0x538);
    if (object)
        field_28 = ConstructCloneAvatarResultObject(object);
    else
        field_28 = nullptr;
}
// @lift 0075F480
// @this ecx
// @class clSequenceCloneAvatarResult
// @branches 4
// @indirect 0
// @delegated 0x10
void clSequenceCloneAvatarResult::Update()
{
    // [0xEAEE6C] g_sceneManager, [0xEAEE58] g_pSequenceManager,
    // [0xEAF4A4] text/label owner.
    uint8_t *scene = reinterpret_cast<uint8_t *>(g_sceneManager);
    int32_t phase = *reinterpret_cast<int32_t *>(scene + 0x10);
    if (phase != -1) {
        if (phase == 6) {
            static_cast<clSequenceManager *>(g_pSequenceManager)->pending = 0x3C;
            scene = reinterpret_cast<uint8_t *>(g_sceneManager);
            int32_t current = *reinterpret_cast<int32_t *>(scene + 0x10);
            if (current == 6)
                *reinterpret_cast<int32_t *>(scene + 0x10) = -1;
            else
                *reinterpret_cast<int32_t *>(scene + 0x10) = current + 1;
        }
    } else if (phase == 6) {
        *reinterpret_cast<int32_t *>(scene + 0x10) = -1;
    } else {
        *reinterpret_cast<int32_t *>(scene + 0x10) = phase + 1;
    }

    void *textOwner = *reinterpret_cast<void **>(0x00EAF4A4);
    char text[0x44];
    BuildLabel(textOwner, text, reinterpret_cast<const char *>(0x009B0F98),
               reinterpret_cast<const char *>(0x009F4ECC));
    screen_label_append(0x64, 0x14, 1.0f, 1.0f, 1.0f, 1.0f, text, 0);
    __security_check_cookie(0);
}
}
