// ---------------------------------------------------------------------------
// clNamCamFrameAnimation.cpp - destructor pair and scene-field getter.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clNamCamFrameAnimation.h"
#include "mkdx/camera/clQRPopupAnimation.h"  // ReleasePopup* helpers
namespace mkdx {
// 0x007A7DD0 - copy the two dwords at scene manager +0xC8/+0xCC to the
// caller's buffer (EAX is the buffer argument).
// @lift 007A7DD0
// @this none
// @branches 0
// @indirect 0
void GetSceneCameraFields(void *out)
{
    u8 *scene = reinterpret_cast<u8 *>(g_sceneManager); // 0x00EAEE6C
    u32 *dst = static_cast<u32 *>(out);
    dst[0] = *reinterpret_cast<u32 *>(scene + 0xC8);
    dst[1] = *reinterpret_cast<u32 *>(scene + 0xCC);
}
// 0x008010D0 - if the sound system singleton exists, play the sound id at
// g_namcamSoundIds[index].
// @lift 008010D0
// @this none   (ECX is the sound index argument)
// @branches 1
// @indirect 0
void PlayNamCamSound(int index)
{
    if (g_soundSystem == 0)                 // 0x00EC2A34
        return;
    PlaySoundById(g_soundSystem, g_namcamSoundIds[index]); // 0x004B75D0
}
// 0x007A80F0 - destructor body: destroy the four sub-objects. The original
// re-stamps vtable 0x009FABC4 first and 0x009DAB14 before the last call.
// Original ABI: this on the stack (`ret 4`).
// @lift 007A80F0
// @this esi   (esi = [ebp+8])
// @class clNamCamFrameAnimation
// @branches 0
// @indirect 0
// @extra 0x0C,0x84,0x8C,0x94 (sub-objects reached with lea)
clNamCamFrameAnimation::~clNamCamFrameAnimation()
{
    ReleasePopupHolder(&sub94);            // 0x00606C50
    ReleasePopupHolder(&sub8C);            // 0x00606C50
    ReleasePopupPart84(sub84);             // 0x0060D900
    ReleasePopupPart0C(sub0C);             // 0x00402CD0
}
// 0x007A80C0 - MSVC scalar deleting destructor. Runs the destructor body,
// then frees the object when the delete flag bit 0 is set.
// Original ABI: this in ECX, delete flag on the stack (`ret 4`).
// @lift 007A80C0
// @this esi   (esi = ecx at entry)
// @class clNamCamFrameAnimation
// @branches 1
// @indirect 1   (free through [0x943480])
clNamCamFrameAnimation *clNamCamFrameAnimation::Release(bool deleteThis)
{
    this->~clNamCamFrameAnimation();        // 0x007A80F0
    if (deleteThis & 1) {
        --g_liveBlockCount;                // 0x00EAF02C
        g_free(this);                      // [0x00943480]
    }
    return this;
}
}
