// ---------------------------------------------------------------------------
// allocator.cpp - engine-side buffer, output and group objects
//
// Reconstructed from the lifted bodies (lift/<VA>.c). Sizes and offsets are
// guest byte offsets read from the stores; where a block is only zero-filled
// it is kept as a byte array rather than inventing sub-fields.
// ---------------------------------------------------------------------------
#include "mkdx/audio/nusoundCore.h"
#include <cstring>
namespace mkdx {
// ===========================================================================
// Sound buffer (0x008D5BA0), 0xE04 bytes
// ===========================================================================
// 0x008D5BA0 - constructor. ABI: this in ECX, view in EAX, size on the stack
// (`ret 4`). Zeroes the two internal blocks, links the view, and initialises
// the engine-side queue (0x008D5B10). The view gets a 0x18-byte header whose
// +0x14 field is the remaining size (size - 0x20).
// @lift 008D5BA0
// @this edi
// @class SoundBuffer
// @extra 0xC,0xD90 (the two memset targets are passed by lea, not read as fields)
// @branches 0
// @indirect 0
SoundBuffer::SoundBuffer(SoundBufferView *view, uint32_t size)
{
    field08 = 0;
    memset(data0C, 0, 0xD80);                    // 0x008C6F7E
    fieldD8C = 0;
    memset(dataD90, 0, 0x6C);                    // 0x008C6F7E
    fieldDFC = 0;
    fieldE00 = 0;
    field00 = reinterpret_cast<uint32_t>(view);
    field04 = size;
    view->field04 = 0;
    view->field08 = 0;
    view->field0C = 0;
    view->field10 = 0;
    view->field14 = size - 0x20;
    view->field18 = 0;
    SoundBufferInit(this);                      // 0x008D5B10
    fieldE00 = reinterpret_cast<uint32_t>(view);
}
// ===========================================================================
// Sound output object (0x008D9560)
// ===========================================================================
// 0x008D9560 - shut the current output object down. Only valid when the
// registered object at 0x00EAFB20 exists and matches the one at 0x00EAFA6C.
// Signals and closes the two handles, joins the worker thread, closes the
// optional third handle and clears the global. Returns 0x80000001 when there
// is no matching object.
// @lift 008D9560
// @this esi
// @class SoundOutputObject
// @extra 0x18 (reached through lea before the last CloseHandle)
// @branches 3
// @indirect 5
int32_t ShutdownOutput()
{
    SoundOutputObject *output =
        reinterpret_cast<SoundOutputObject *>(static_cast<uintptr_t>(g_outputObject));
    if (!output)
        return 0x80000001;
    if (reinterpret_cast<uint32_t>(output) != g_currentOutput)
        return 0x80000001;
    SetEvent(reinterpret_cast<void *>(static_cast<uintptr_t>(output->field1C)));
    output->field30 = 1;
    WaitForSingleObject(
        reinterpret_cast<void *>(static_cast<uintptr_t>(output->field20)),
        0xFFFFFFFF);
    CloseHandle(reinterpret_cast<void *>(static_cast<uintptr_t>(output->field20)));
    CloseHandle(reinterpret_cast<void *>(static_cast<uintptr_t>(output->field1C)));
    if (output->field18)
        CloseHandle(reinterpret_cast<void *>(static_cast<uintptr_t>(output->field18)));
    g_outputObject = 0;
    return 0;
}
// ===========================================================================
// Sound group descriptor (0x008DAA20), 0x84 bytes
// ===========================================================================
// 0x008DAA20 - constructor. Installs the two vtables, zeroes every dword of
// the body, then sets the default gain, the -1 at +0x50 and the final byte.
// The object arrives in EAX.
// @lift 008DAA20
// @branches 0
// @indirect 0
void SoundGroupDescriptorConstruct(SoundGroupDescriptor *object)
{
    object->vtable0 = 0x00A15FF8;
    object->vtable4 = 0x00A15ED8;
    uint32_t *words = reinterpret_cast<uint32_t *>(
        reinterpret_cast<uint8_t *>(object) + 0x08);
    for (int i = 0; i < (0x84 - 0x08) / 4; ++i)  // +0x08..+0x84
        words[i] = 0;
    object->field18 = g_soundGroupDefaultGain;
    object->field50 = 0xFFFFFFFF;
    object->field80 = 0;
}
// ===========================================================================
// Allocator free (0x008D5C10)
// ===========================================================================
// 0x008D5C10 - free one engine block. The header at block-8 must carry the
// value 2; the 0x20 bytes before the block are a pool node. A neighbour is
// merged when it is in use (state 1) and exactly adjacent: its slot is
// released and the pool links are spliced. The merged node is then
// re-initialised. ABI: allocator in ECX, block in EAX, frame in EDI.
// @lift 008D5C10
// @branches 8
// @indirect 0
void AllocatorFreeBlock(void *allocator, void *block)
{
    if (!block)
        return;
    uint8_t *header = static_cast<uint8_t *>(block);
    if (*reinterpret_cast<uint32_t *>(header - 0x08) != 2)
        return;
    uint8_t *node = header - 0x20;
    uint8_t *neighbour = *reinterpret_cast<uint8_t **>(node + 0x08);
    if (neighbour &&
        *reinterpret_cast<uint32_t *>(neighbour + 0x18) == 1 &&
        *reinterpret_cast<uint32_t *>(neighbour + 0x14) +
                reinterpret_cast<uintptr_t>(neighbour) + 0x20 ==
            reinterpret_cast<uintptr_t>(node)) {
        ReleaseVoiceSlot(reinterpret_cast<VoicePool *>(neighbour),
                         -1, 0xFFFFFFFF, allocator);
        LinkPoolNode(reinterpret_cast<NuPoolNode *>(neighbour),
                     reinterpret_cast<NuPoolNode *>(node));
        node = neighbour;
    }
    neighbour = *reinterpret_cast<uint8_t **>(node + 0x04);
    if (neighbour &&
        *reinterpret_cast<uint32_t *>(neighbour + 0x18) == 1 &&
        *reinterpret_cast<uint32_t *>(node + 0x14) +
                reinterpret_cast<uintptr_t>(node) + 0x20 ==
            reinterpret_cast<uintptr_t>(neighbour)) {
        ReleaseVoiceSlot(reinterpret_cast<VoicePool *>(neighbour),
                         -1, 0xFFFFFFFF, allocator);
        LinkPoolNode(reinterpret_cast<NuPoolNode *>(node),
                     reinterpret_cast<NuPoolNode *>(neighbour));
    }
    SoundBufferInit(reinterpret_cast<SoundBuffer *>(node));
}
// ===========================================================================
// Sound node creation (0x008D70C0)
// ===========================================================================
// 0x008D70C0 - allocate a node through the owner's resolver and link it into
// the list at 0x00EABBC4 (doubly linked through +0x08/+0x0C). ABI: self in
// ECX, owner in EDI, out pointer on the stack; the resolver is called with
// the self slot and may update it before +0x50 is added.
// @lift 008D70C0
// @this edi
// @class SoundNodeOwner
// @branches 5
// @indirect 1
uint32_t CreateSoundNode(uint32_t self, SoundNodeOwner *owner, uint32_t *out)
{
    if (!owner)
        return 0x80000015;
    uint32_t object = self;
    uint32_t resolve = owner->field0C;
    reinterpret_cast<uint32_t (*)(uint32_t *)>(resolve)(&object);
    uint32_t node = ReleaseNodeAlias(
        reinterpret_cast<void *>(static_cast<uintptr_t>(object + 0x50)));
    if (!node)
        return 0x80000005;
    if (RegisterSoundNode(owner, reinterpret_cast<void *>(
                                      static_cast<uintptr_t>(node))) < 0) {
        FreeNodeLocked(reinterpret_cast<void *>(static_cast<uintptr_t>(node)));
        return 0x8000000F;
    }
    uint32_t list = g_soundNodeList;
    uint32_t head = *reinterpret_cast<uint32_t *>(list + 0x08);
    if (head) {
        *reinterpret_cast<uint32_t *>(head + 0x0C) = node;
        head = *reinterpret_cast<uint32_t *>(list + 0x08);
        *reinterpret_cast<uint32_t *>(node + 0x08) = head;
    }
    *reinterpret_cast<uint32_t *>(list + 0x08) = node;
    *reinterpret_cast<uint32_t *>(node + 0x0C) = list;
    if (out)
        *out = *reinterpret_cast<uint32_t *>(node + 0x18);
    return 0;
}
// ===========================================================================
// Request record allocation (0x008D7230)
// ===========================================================================
// 0x008D7230 - allocate the request record: size (count+3)*channels*4+0x40,
// from the hook if installed, otherwise under the allocator lock. Then the
// ring buffer is initialised; on failure the block is freed and
// 0x8000000A returned. The block is written to the out slot.
// @lift 008D7230
// @branches 3
// @indirect 3
int32_t InitRequestStub(NuRequestSlot *request)
{
    uint32_t size = (g_ringCount + 3) * g_engineOutputB;
    size = size * 4 + 0x40;
    uint32_t block;
    if (g_hookTableA) {
        block = reinterpret_cast<uint32_t (*)(uint32_t)>(g_hookTableA)(size);
    } else {
        WaitForSingleObject(g_allocatorLock, 0xFFFFFFFF);
        block = ReleaseNodeBlock(g_engineAllocator,
                                 reinterpret_cast<void *>(
                                     static_cast<uintptr_t>(size)), 0);
        ReleaseSemaphore(g_allocatorLock, 1, nullptr);
    }
    if (!block)
        return 0x80000005;
    int32_t result = InitRingBuffer(g_ringBase, g_ringCount, g_engineOutputB);
    if (result < 0) {
        FreeNodeLocked(reinterpret_cast<void *>(static_cast<uintptr_t>(block)));
        return 0x8000000A;
    }
    request->field00 = block;
    return 0;
}
}
