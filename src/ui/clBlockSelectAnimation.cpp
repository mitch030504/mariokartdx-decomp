// ---------------------------------------------------------------------------
// clBlockSelectAnimation.cpp - block-select menu animation, reconstructed
// from the lift.
//
// Every function carries the guest VA it was reconstructed from. MAPPING.tsv
// is the VA -> symbol table, SELFCHECK.md the cross-check; the immutable lift
// bodies live under lift/<VA>.c.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clBlockSelectAnimation.h"
namespace mkdx {
    namespace ui {
// 0x00776060 - MSVC scalar deleting destructor (vtable slot 0 of the base).
// Original ABI: this in ECX, one stack argument (`ret 4`).
// @lift 00776060
// @this ecx
// @class clBlockSelectAnimation
// @branches 1
// @indirect 1
// @delegatedGlobals 0x943480 (IAT slot of the CRT free)
uint32_t clBlockSelectAnimation::DeletingDtor(uint32_t flags)
{
    this->~clBlockSelectAnimation();          // 0x00776090
    if ((flags & 1) != 0) {
        --g_liveBlockCount;                   // 0x00EAF02C
        free(this);                          // [0x00943480] CRT free (MSVC operator delete)
    }
    return reinterpret_cast<uint32_t>(this);
}
// 0x00776090 - destructor body (the SEH frame at 0x00913DD1 is compiler
// machinery and is not reconstructed). First the animation player's current
// record is cleared, then the owned maps/resource are released, then the
// clMenuAnimationBase base (embedded parameter map at +0x0C, shared map at
// +0x84) is destroyed.
// @lift 00776090
// @this edi   (edi = [ebp+8]: the object is passed on the stack)
// @class clBlockSelectAnimation
// @branches 2
// @indirect 1
// @extra 0x00 (vtable),0x0C,0x84,0xB0 (lea-only accesses; the checker sees rd/wr only)
// @delegatedGlobals 0xA57ABC (stack cookie, compiler machinery)
clBlockSelectAnimation::~clBlockSelectAnimation()
{
    // 0x007760C8..0x0077611A: zero one 0x14-byte record of the player array.
    if (m_param_map_b != nullptr) {                       // [edi+0xA8]
        SpriteAnimePlayer *player = *reinterpret_cast<SpriteAnimePlayer **>(
            reinterpret_cast<uint8_t *>(m_param_map_b) + 0x08); // [[+0xA8]+8]
        if (player->field70 != nullptr) {                 // [player+0x70]
            // Slot 9 of the player vtable returns the record index.
            int32_t index = static_cast<int32_t>(
                invoke(player->vtable[9], player, 0x009F64C0)); // call [vtable+0x24]
            BlockAnimRecord &record = player->records[index];   // stride 0x14
            record.field00 = 0;                                 // 0x00776109
            record.field04 = 0.0f;                               // 0x0077610B
            record.field08 = 0.0f;                               // 0x00776111
            record.field0C = 0.0f;                               // 0x00776117
            record.field10 = 0.0f;                               // 0x0077611A
        }
    }
    ReleaseAnimationResource(&m_anim_resource);         // 0x00606C50, [edi+0xB0]
    ReleaseSharedPtr(&m_param_map_b);                   // 0x0060D900, [edi+0xA8]
    ReleaseSharedPtr(&m_param_map);                     // 0x0060D900, [edi+0x84]
    DestroyParameterMapLocal(&m_local_param_map);       // 0x00402CD0, [edi+0x0C]
}
// 0x00776670 - true when both the shared and the embedded parameter map carry
// their +0x74 flag byte. Original ABI: this in ECX.
// @lift 00776670
// @this ecx
// @class clBlockSelectAnimation
// @branches 0
// @indirect 0
// @delegated 0x74 (SpriteAnimeParameterMapLocal::flag_74 of both maps)
uint8_t clBlockSelectAnimation::ParamFlagAnd()
{
    return m_param_map_b->flag_74 & m_param_map->flag_74;
}
// 0x00776690 - per-frame update (vtable slot 2). Runs the base update; when it
// reports work, dispatches the state handler through the 16-entry jump table
// and clears the input event. Original ABI: this in ECX.
// @lift 00776690
// @this esi   (esi = ecx at entry)
// @class clBlockSelectAnimation
// @branches 1
// @indirect 2
// @extra 0x00 (vtable dispatch),0xA1 (write-only input flag)
void clBlockSelectAnimation::Update()
{
    if (invoke(vtable[2], this) != 0) {              // call [vtable+8]
        invoke(g_stateHandlers[m_state], this);     // call [0xA79918 + state*4]
        m_input_event = 0;                          // [esi+0xA1] = 0
    }
}
    }
}
