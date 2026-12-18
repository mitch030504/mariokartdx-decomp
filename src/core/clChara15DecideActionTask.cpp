// clChara15DecideActionTask.cpp - see include/mkdx/core/clChara15DecideActionTask.h.
#include "mkdx/core/clChara15DecideActionTask.h"
namespace mkdx {
// 0x007CEBB0 - vtable slot 2. When the current action chain exposes a face
// accessor and its angle passes 52 degrees, blend the three named face
// parameters into the two face slots, then drop the action.
// @lift 007CEBB0
// @this ecx
// @class clChara15DecideActionTask
// @branches 15
// @indirect 7
// @delegated 0x08,0x108 (members of the chain objects reached from +0x1C)
void clChara15DecideActionTask::Update()
{
    ActionSource *source = slot1C;                 // +0x1C
    if (source == nullptr)
        return;
    ActionContext *context = source->context04;    // +0x04
    if (context == nullptr)
        return;
    if (context->field08 == nullptr)               // +0x08
        return;

    ActionContext *chain = context->field08;
    FaceAccessor *face = chain->faceAccessor108;   // +0x108
    ActionOwner *owner = chain->field114;           // +0x114
    ActionTarget *target = owner != nullptr ? owner->field04 : nullptr;

    if (face == nullptr)
        return;
    if (target == nullptr)
        return;
    float angle = target->GetAngle();               // call [vtable + 0x34]
    if (angle < 52.0)                              // double constant 0x00A179E8
        return;

    u32 normal = 0xFFFFFFFFu;
    u32 smile = 0xFFFFFFFFu;
    u32 cry = 0xFFFFFFFFu;
    if (face != nullptr)
        normal = face->GetParam("face_normal");     // 0x009BF288, [vtable + 0x58]
    if (face != nullptr)
        smile = face->GetParam("face_smile");       // 0x009BF294
    if (face != nullptr)
        cry = face->GetParam("face_cry");           // 0x009BF2A0

    if (face != nullptr)
        face->SetParam(0, normal);             // [vtable + 0x7C]
    if (face != nullptr)
        face->SetParam(1, smile);
    if (face != nullptr)
        face->SetParam(0, cry);

    slot1C = nullptr;                              // +0x1C
}
}
