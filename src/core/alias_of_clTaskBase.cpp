// alias_of_clTaskBase.cpp - see include/mkdx/core/alias_of_clTaskBase.h.
#include "mkdx/core/alias_of_clTaskBase.h"
namespace mkdx {
// 0x00671EF0 - forwards to 0x00671C30, then marks the resource when it is in
// state 0x30.
// @lift 00671EF0
// @this esi   (esi = ecx at entry)
// @class AliasTaskA
// @branches 2
// @indirect 0
void AliasTaskA::Attach(void *arg)
{
    Sub671C30(this, arg);               // 0x00671C30 (arg arrives in EAX)
    AliasResource *r = resource;        // +0x484
    if (r != nullptr && r->field24 == 0x30)
        r->field10 |= 1;
}
// 0x0076F990 - forwards a float to the target when it has not been set yet.
// @lift 0076F990
// @this none
// @branches 2
// @indirect 0
void AliasTaskB::Set(void *, void *, float value, AliasTargetB *target)
{
    if (target != nullptr && target->flag04 == 0)
        Sub770D80(target, value);       // 0x00770D80
}
// 0x0085A8B0 - runs the target when the count is positive, then clears its
// busy flag; always returns true.
// @lift 0085A8B0
// @this esi   (esi = [ebp+0x10]: the target)
// @class AliasTargetC
// @branches 1
// @indirect 0
bool AliasTaskC::Run(void *, int count, AliasTargetC *target)
{
    if (count > 0) {
        Sub85A8E0(target);              // 0x0085A8E0
        target->flag37 = 0;             // +0x37
    } else {
        target->flag37 = 0;             // +0x37
    }
    return true;
}
// 0x00871080 - resolves `value` through 0x00870F30 and stores the result on
// the target; false when the count is zero or the lookup fails.
// @lift 00871080
// @this esi   (esi = [ebp+0x10]: the target)
// @class AliasTargetD
// @branches 2
// @indirect 0
bool AliasTaskD::Resolve(void *value, int count, AliasTargetD *target)
{
    struct Pair { u32 input; u32 output; } pair;
    target->field34 = 0;                // +0x34
    if (count == 0)
        return false;
    pair.input = (u32)value;
    if (!Sub870F30(&pair))              // 0x00870F30
        return false;
    target->field30 = pair.output;      // +0x30
    return true;
}
}
