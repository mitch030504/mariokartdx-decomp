// ---------------------------------------------------------------------------
// clTestModeMenuSound.cpp - the test-mode menu sound object
//
// Reconstructed from the lifted bodies (lift/<VA>.c). The object is
// clTestModeMenuSound (nusoundCore.h); the menu context behind
// 0x00EC2A08 is walked with named offsets only where the lift reads them.
// ---------------------------------------------------------------------------
#include "mkdx/audio/nusoundCore.h"
namespace mkdx {
// Clamp a signed index into [0,15] exactly as the lift's three-slot select
// does: values <= 0 become 0, values above 15 become 15.
static int32_t ClampIndex(int32_t value)
{
    if (value <= 0)
        return 0;
    if (value > 15)
        return 15;
    return value;
}
// 0x0082BB30 - update the test-mode menu sound. Three volumes are pushed to
// the sound manager (the third clamped to at least index 10), then two
// indices clamped to [0,15] are stored in the menu context and the sound
// subobject at context+0x30 is notified.
// @lift 0082BB30
// @this esi
// @class clTestModeMenuSound
// @branches 5
// @indirect 0
void clTestModeMenuSound::Update()
{
    void *manager = reinterpret_cast<void *>(reinterpret_cast<uintptr_t>(g_soundManager));
    SetVolumeDb(manager, g_volumeTable[field28]);        // 0x004B7F00
    SetVolumeSecondary(manager, g_volumeTable[field2C]); // 0x004B8130
    uint32_t index = field28;
    if (static_cast<int32_t>(index) < 10)
        index = 10;
    SoundManagerInitVolume(manager, g_volumeTable[index]); // 0x004B8230

    uint8_t *context = reinterpret_cast<uint8_t *>(
        static_cast<uintptr_t>(g_menuContext));
    uint8_t *inner = *reinterpret_cast<uint8_t **>(context + 0x190);
    uint8_t *entry = *reinterpret_cast<uint8_t **>(inner + 0x34);
    *reinterpret_cast<uint32_t *>(entry + 0x20) =
        static_cast<uint32_t>(ClampIndex(static_cast<int32_t>(field28)));
    *reinterpret_cast<uint32_t *>(entry + 0x24) =
        static_cast<uint32_t>(ClampIndex(static_cast<int32_t>(field2C)));
    MenuSoundNotify(inner + 0x30);                       // 0x00600F20
}
}
