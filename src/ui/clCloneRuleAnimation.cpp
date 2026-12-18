// ---------------------------------------------------------------------------
// clCloneRuleAnimation.cpp - clone-rule screen animation, reconstructed from
// the lift.
//
// Every function carries the guest VA it was reconstructed from. MAPPING.tsv
// is the VA -> symbol table, SELFCHECK.md the cross-check; the immutable lift
// bodies live under lift/<VA>.c.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clCloneRuleAnimation.h"
namespace mkdx {
    namespace ui {
// 0x00782420 - MSVC scalar deleting destructor (SEH scope table 0x009119C5 is
// compiler machinery and is not reconstructed). Original ABI: this in ECX,
// one stack argument (`ret 4`).
// @lift 00782420
// @this ecx
// @class clCloneRuleAnimation
// @branches 1
// @indirect 1
// @extra 0x0C,0x84,0x94 (lea-only accesses; the checker sees rd/wr only)
// @delegatedGlobals 0x943480 (IAT slot of the CRT free),0xA57ABC (stack cookie)
uint32_t clCloneRuleAnimation::DeletingDtor(uint32_t flags)
{
    ReleaseAnimationResource(&m_texture_resource);   // 0x00606C50, [ecx+0x94]
    ReleaseSharedPtr(&m_param_map);                  // 0x0060D900, [ecx+0x84]
    DestroyParameterMapLocal(&m_local_param_map);    // 0x00402CD0, [ecx+0x0C]
    if ((flags & 1) != 0) {
        --g_liveBlockCount;                          // 0x00EAF02C
        free(this);                                  // [0x00943480] CRT free
    }
    return reinterpret_cast<uint32_t>(this);
}
// 0x00782650 - state check: once the menu is active and the step index has run
// to -1, ask the embedded parameter map for its mode and start the next step
// when it reports 2 or 4. The symbol map calls this the destructor (slot 0);
// the body is state logic, so the name is corrected (the exact vtable slot is
// not established). Original ABI: this in ECX.
// @lift 00782650
// @this edi   (edi = ecx at entry)
// @class clCloneRuleAnimation
// @branches 4
// @indirect 1
// @extra 0x0C (the embedded map is addressed through its base)
// @delegated 0x64 (map's vtable subobject),0x80 (map flag byte)
void clCloneRuleAnimation::CheckRuleState()
{
    if (m_local_param_map.flag_74 == 0)               // [edi+0x80]
        return;
    if (m_step_index != -1)                          // [edi+0x8C]
        return;
    // call [embedded dispatch table + 0x20] with 0x7A063352; the object is
    // the map's own dispatch subobject at +0x58 (edi+0x64).
    uint32_t mode = invoke(m_local_param_map.embedded_vtable[8],
                          &m_local_param_map.embedded_vtable, 0x7A063352);
    if (mode == 2)                                  // al compared with 2
        sub_00782500(this);                         // 0x00782500
    if (mode == 4)                                  // al compared with 4
        sub_00782500(this);
}
// 0x00782690 - vtable slot 2. False while the embedded parameter map is
// inactive; otherwise the texture resource's slot-1 predicate decides.
// @lift 00782690
// @this ecx
// @class clCloneRuleAnimation
// @branches 1
// @indirect 1
// @delegated 0x80 (map flag byte)
// @extra 0x0C (embedded map addressed through its base),0x00 (vtable word is the texture resource's)
bool clCloneRuleAnimation::IsTextureReady()
{
    if (m_local_param_map.flag_74 == 0)              // [ecx+0x80]
        return false;
    return invoke(m_texture_resource->vtable[1],
                  m_texture_resource) != 0;         // call [vtable+4], [ecx+0x94]
}
    }
}
