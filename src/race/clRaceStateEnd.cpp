// ---------------------------------------------------------------------------
// clRaceStateEnd.cpp - race state 8 (end/teardown).
// RTTI clRaceStateEnd, vtable 0x009F42D4 (from the PE):
//   [0] 0x00754D80 (interface deleting dtor)  [1] 0x0074FC70 (Init)
//   [2] 0x0074FCD0 (Leave)                    [3] 0x006D2990 (empty)
//   [4] 0x00625D90 (empty)
// ---------------------------------------------------------------------------
#include "clRaceStateCommon.h"
#include "clRaceManager.h"
namespace mkdx {
// ctor - inlined in the factory 0x00749870 case 8 (allocates 0x10 bytes).
// @lift-none: part of 00749870
clRaceStateEnd::clRaceStateEnd(clRaceManager *owner, int32_t id)
{
    this->owner = owner;                               // +0x04
    raceBlock = reinterpret_cast<char *>(owner) + 0x48; // +0x08
    stateId = id;                                      // +0x0C
    // vtable store 0x009F42D4 - not modelled
}
// 0x0074FC70 - Init (slot 1): run the end helper unless the mode object is in
// the (2, 2) configuration, then flag the player's gate byte.
// @lift 0074FC70
// @this esi   (esi = ecx at entry)
// @class clRaceStateEnd
// @branches 5
// @indirect 1
void clRaceStateEnd::Init()
{
    if (!(g_raceGlobalB4 != nullptr &&                  // 0x00EAEEB4
          *reinterpret_cast<int32_t *>(static_cast<char *>(g_raceGlobalB4) + 0x20) == 2 &&
          *reinterpret_cast<int32_t *>(static_cast<char *>(g_raceGlobalB4) + 0x24) == 2))
        race_end_helper_0074AE70();                    // 0x0074AE70
    if (g_racerSlot != nullptr) {                       // 0x00EC2A40
        void *scene = *reinterpret_cast<void **>(raceBlock); // +0x08 -> +0x00
        void *car = reinterpret_cast<clRaceScene *>(scene)->PlayerCar(); // vtable +0x20
        int32_t gate = *reinterpret_cast<int32_t *>(static_cast<char *>(car) + 0x344);
        if (gate >= 0) {
            void *racer = *g_racerSlot;
            *reinterpret_cast<uint8_t *>(static_cast<char *>(racer) + 0x350 + gate) = 1;
        }
    }
}
// 0x0074FCD0 - Leave (slot 2): ask the sound sub-object at [0xEC2A34]+0xBE0 to
// leave; on refusal raise the guest's error path (0x00830E90 with (-1 or the
// 0x008F1230 result, 0x009B3B34, 2)).
// @lift 0074FCD0
// @this none
// @branches 4
// @indirect 1
void clRaceStateEnd::Leave()
{
    char *sound = static_cast<char *>(g_soundManager);  // 0x00EC2A34
    if (*reinterpret_cast<int32_t *>(sound + 0xBE0) == 0)
        return;
    void *object = *reinterpret_cast<void **>(sound + 0xBE0);
    void **vtable = *reinterpret_cast<void ***>(object);
    uint8_t ok = reinterpret_cast<uint8_t (*)(void *)>(vtable[2])(object); // slot 2
    if (ok != 0)
        return;
    int32_t code = -1;
    if (*reinterpret_cast<uint8_t *>(sound + 0xC1F) != 0) {
        code = helper_008F1230();                      // 0x008F1230
        *reinterpret_cast<uint8_t *>(sound + 0xC1F) = 0;
        if (code == 0)
            return;
    }
    // eax = 2, stack args (0x009B3B34, code)
    helper_00830E90(reinterpret_cast<void *>(0x009B3B34), code, 2); // 0x00830E90
}
}
