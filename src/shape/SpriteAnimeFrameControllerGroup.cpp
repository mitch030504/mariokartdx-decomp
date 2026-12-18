// ---------------------------------------------------------------------------
// SpriteAnimeFrameControllerGroup.cpp - composite frame controller.
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// The constructor and the deleting destructor carry MSVC SEH scaffolding
// (fs:[0] exception frame, xor cookie); it is compiler-generated and omitted,
// the guest body is reproduced. Every x87 instruction here is a single-
// operand load/store, so no operand order had to be resolved.
// ---------------------------------------------------------------------------
#include "mkdx/shape/SpriteAnimeFrameControllerGroup.h"
#include "mkdx/shape/shape_common.h"
namespace mkdx::shape {
void (*g_allocThrowHook)() = nullptr;
// ===========================================================================
// Construction / destruction
// ===========================================================================
// @lift 0088E820
// @this esi   (constructor: this is [ebp+8], source is [ebp+0xC]; ret 8)
// @class SpriteAnimeFrameControllerGroup
// @branches 2
// @indirect 1
SpriteAnimeFrameControllerGroup::SpriteAnimeFrameControllerGroup(RefPair *source)
{
    controller = static_cast<SpriteAnimeFrameController *>(source->object);
    controller_ref = source->control;
    if (controller_ref != nullptr)
        ++*static_cast<uint32_t *>(controller_ref);
    count = 0;
    GroupListNode *node = static_cast<GroupListNode *>(operator_new(0x14));
    if (node == nullptr) {
        g_allocThrowHook();                     // call dword ptr [0x9434B8]
        throw_exception_thunk();                // 0x008C6E44
    }
    frame_list = node;
    node->next = node;
    node->prev = node;
}
// @lift 0088E8D0
// @this edi   (deleting destructor: this arrives in ECX; flag at [ebp+8])
// @class SpriteAnimeFrameControllerGroup
// @branches 1
// @indirect 2
// @extra 0x4,0xC (both reached through lea)
SpriteAnimeFrameControllerGroup *SpriteAnimeFrameControllerGroup::Delete(bool deleteThis)
{
    // The vtable is restored to 0x00A14B20 at entry and to the base
    // 0x00A143AC before the free; implicit in C++.
    stl_list_node_splice(&frame_list);           // 0x0088D3A0
    void *node = *reinterpret_cast<void **>(&frame_list);
    --g_liveBlockCount;
    g_freeFunction(node);
    refcount_release_small(&controller);        // 0x008869C0
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_freeFunction(this);
    }
    return this;
}
// ===========================================================================
// Slot forwarding
// ===========================================================================
// @lift 0088E7F0
// @this ecx   (this arrives in ECX; tail jump to the controller's slot 4)
// @class SpriteAnimeFrameControllerGroup
// @branches 0
// @indirect 0
// @extra 0x4 (the lift reads c->ecx directly, which the checker does not match)
void *SpriteAnimeFrameControllerGroup::Slot4()
{
    return controller->Slot4();
}
// @lift 0088E800
// @this ecx   (tail jump to the controller's slot 1)
// @class SpriteAnimeFrameControllerGroup
// @branches 0
// @indirect 0
// @extra 0x4
float SpriteAnimeFrameControllerGroup::Slot1()
{
    return controller->Slot1();
}
// @lift 0088E810
// @this ecx   (tail jump to the controller's slot 6)
// @class SpriteAnimeFrameControllerGroup
// @branches 0
// @indirect 0
// @extra 0x4
float SpriteAnimeFrameControllerGroup::Slot6()
{
    return controller->Slot6();
}
// @lift 0088E970
// @this ecx   (float argument at [ebp+8]; ret 4)
// @class SpriteAnimeFrameControllerGroup
// @branches 0
// @indirect 1
void SpriteAnimeFrameControllerGroup::Slot3(float value)
{
    controller->Slot3(value);
}
// @lift 0088E990
// @this edi   (float value at [ebp+8], recurse byte at [ebp+0xC]; ret 8)
// @class SpriteAnimeFrameControllerGroup
// @branches 3
// @indirect 2
// @extra 0xC (frame_list reached through lea)
void SpriteAnimeFrameControllerGroup::Slot2(float value, uint8_t recurse)
{
    Slot3(value);                               // own slot 3 (forwards)
    if (recurse != 0) {
        GroupListNode *head = frame_list;
        for (GroupListNode *node = head->next; node != head; node = node->next)
            node->payload->Slot3(value);
    }
}
// @lift 0088E9E0
// @this edi   (float argument at [ebp+8]; ret 4)
// @class SpriteAnimeFrameControllerGroup
// @branches 2
// @indirect 2
void SpriteAnimeFrameControllerGroup::Slot5(float value)
{
    controller->Slot5(value);
    GroupListNode *head = frame_list;
    for (GroupListNode *node = head->next; node != head; node = node->next)
        node->payload->Slot5(value - static_cast<float>(node->frame_offset));
}
// @lift 0088EA30
// @this edi   (no stack argument)
// @class SpriteAnimeFrameControllerGroup
// @branches 6
// @indirect 3
uint32_t SpriteAnimeFrameControllerGroup::Slot7()
{
    GroupListNode *head = frame_list;
    float limit = controller->Slot1();
    for (GroupListNode *node = head->next; node != head; node = node->next) {
        if (static_cast<float>(node->frame_offset) <= limit) {
            uint32_t status = node->payload->Slot7();
            if (status == 1 || status == 3 || status == 5)
                return status;
        }
    }
    return controller->Slot7();
}
// @lift 0088EA90
// @this edi   (no stack argument)
// @class SpriteAnimeFrameControllerGroup
// @branches 2
// @indirect 2
uint32_t SpriteAnimeFrameControllerGroup::Slot8()
{
    uint8_t result = static_cast<uint8_t>(controller->Slot8());
    GroupListNode *head = frame_list;
    for (GroupListNode *node = head->next; node != head; node = node->next)
        result &= static_cast<uint8_t>(node->payload->Slot8());
    return result;
}
// @lift 0088EAD0
// @this edi   (no stack argument)
// @class SpriteAnimeFrameControllerGroup
// @branches 2
// @indirect 2
uint32_t SpriteAnimeFrameControllerGroup::Slot9()
{
    uint8_t result = static_cast<uint8_t>(controller->Slot9());
    GroupListNode *head = frame_list;
    for (GroupListNode *node = head->next; node != head; node = node->next)
        result &= static_cast<uint8_t>(node->payload->Slot9());
    return result;
}
// @lift 0088EB10
// @this edi   (no stack argument)
// @class SpriteAnimeFrameControllerGroup
// @branches 2
// @indirect 2
uint32_t SpriteAnimeFrameControllerGroup::Slot10()
{
    uint8_t result = static_cast<uint8_t>(controller->Slot10());
    GroupListNode *head = frame_list;
    for (GroupListNode *node = head->next; node != head; node = node->next)
        result &= static_cast<uint8_t>(node->payload->Slot10());
    return result;
}
// @lift 0088EB50
// @this edi   (float argument at [ebp+8]; ret 4)
// @class SpriteAnimeFrameControllerGroup
// @branches 2
// @indirect 2
void SpriteAnimeFrameControllerGroup::Slot11(float value)
{
    controller->Slot11(value);
    GroupListNode *head = frame_list;
    for (GroupListNode *node = head->next; node != head; node = node->next)
        node->payload->Slot11(value);
}
}
