// ---------------------------------------------------------------------------
// nusoundCore.cpp - NuSound3 engine core helpers
//
// Reconstructed from the lifted bodies (lift/<VA>.c). Every function carries
// `// @lift <VA>`; MAPPING.tsv is the VA -> symbol table.
// ---------------------------------------------------------------------------
#include "mkdx/audio/nusoundCore.h"
namespace mkdx {
// ===========================================================================
// Pool links and allocator wrappers (0x008D5xxx)
// ===========================================================================
// 0x008D57B0 - splice one pool node after another. ABI: node in ECX,
// source in EDX. The source's forward link becomes the node's, the new
// neighbour points back at the node, and the node's byte count grows by the
// source's size plus the 0x20-byte node header.
// @lift 008D57B0
// @branches 1
// @indirect 0
void LinkPoolNode(NuPoolNode *node, NuPoolNode *source)
{
    node->next = source->next;
    if (node->next)
        node->next->prev = node;
    node->bytes += source->bytes + 0x20;
}
// 0x008D6F30 - free one engine block. When the installed hook table entry is
// non-null the block is handed to it; otherwise the allocator lock is taken,
// the block is freed through 0x008D5C10 and the lock is released.
// @lift 008D6F30
// @branches 1
// @indirect 3
uint32_t FreeNodeLocked(void *block)
{
    if (g_hookTableC)
        return reinterpret_cast<uint32_t (*)(void *)>(g_hookTableC)(block);
    WaitForSingleObject(g_allocatorLock, 0xFFFFFFFF);
    AllocatorFreeBlock(g_engineAllocator, block);
    ReleaseSemaphore(g_allocatorLock, 1, nullptr);
    return 0;
}
// 0x008D6FC0 - release entry alias of 0x008D5D90. Same lock protocol as
// FreeNodeLocked but with the hook table entry at 0x00EAFB44 and a zero
// argument for the allocator helper.
// @lift 008D6FC0
// @branches 1
// @indirect 3
uint32_t ReleaseNodeAlias(void *node)
{
    if (g_hookTableA)
        return reinterpret_cast<uint32_t (*)(void *)>(g_hookTableA)(node);
    WaitForSingleObject(g_allocatorLock, 0xFFFFFFFF);
    uint32_t result = ReleaseNodeBlock(g_engineAllocator, node, 0);
    ReleaseSemaphore(g_allocatorLock, 1, nullptr);
    return result;
}
// 0x008D6F70 - destroy one "NSVO" node. The node's owner is detached, the
// node is freed, the owner's virtual teardown (slot at +0x30) runs on its
// +0x60 subobject, then the owner is freed as well. Returns 0, or the two
// HRESULT-style failures for a null node / bad magic.
// @lift 008D6F70
// @this esi
// @class NuVoiceNode
// @branches 2
// @indirect 1
uint32_t ReleaseVoiceNode(NuVoiceNode *node)
{
    if (!node)
        return 0x80000015;
    if (node->magic != 0x4F56534E)               // "NSVO"
        return 0x8000001A;
    void *owner = node->owner;
    node->magic = 0;
    FreeNodeLocked(node);
    uint32_t teardown = *reinterpret_cast<uint32_t *>(
        reinterpret_cast<uintptr_t>(owner) + 0x30);
    reinterpret_cast<void (*)(void *)>(teardown)(
        reinterpret_cast<void *>(reinterpret_cast<uintptr_t>(owner) + 0x60));
    *reinterpret_cast<uint32_t *>(owner) = 0;
    FreeNodeLocked(owner);
    return 0;
}
// ===========================================================================
// Readiness-gated engine entry points (0x008EFxxx)
// ===========================================================================
// 0x008EFA80 - publish a sound config buffer. The buffer arrives in ECX.
// The two readiness bytes gate the call; the failures are HRESULT-style.
// @lift 008EFA80
// @branches 3
// @indirect 0
int32_t PublishSoundConfig(void *buffer, uint32_t)
{
    if (g_soundReadyB)
        return 0x80000002;
    if (!g_soundReadyA)
        return 0x80000003;
    if (!buffer)
        return 0x80000005;
    return SoundInterfaceBind(buffer);
}
// 0x008EFB40 - CHandle release guard. Returns true when the release must be
// skipped: bad magic, refcount gate off, foreign type id, already valid,
// missing target, or the target's virtual slot +0x08 reports it is busy.
// The handle arrives in EAX.
// @lift 008EFB40
// @this eax
// @class CHandle
// @branches 6
// @indirect 1
// @delegated 0x0 (offset 0 is the target vtable load after EAX is reloaded with handle->target - register aliasing, not a handle field)
bool CanReleaseHandle(nus3::CHandle *handle)
{
    if (handle->magic != 0x876500)
        return true;
    if (!g_handleRefcountGate)
        return true;
    if (handle->targetType != g_handleTypeId)
        return true;
    if (handle->valid)
        return true;
    if (!handle->target)
        return true;
    void *target = handle->target;
    uint32_t vtable = *reinterpret_cast<uint32_t *>(target);
    uint32_t slot = *reinterpret_cast<uint32_t *>(vtable + 0x08);
    if (reinterpret_cast<uint32_t (*)(void *)>(slot)(target) != 0)
        return true;
    return false;
}
// 0x008EF680 - linear volume to dB. Non-positive input returns the floor
// constant; otherwise the log function pointer is applied and scaled.
// @lift 008EF680
// @branches 1
// @indirect 1
float LinearToDb(float linear)
{
    if (!(linear > 0.0f))
        return g_dbFloor;
    return g_logFunction(linear) * g_dbScale;
}
// ===========================================================================
// Sound interface object (0x008F05B0)
// ===========================================================================
// 0x008F05B0 - constructor of the 0x178-byte sound interface object. Calls
// the base constructor (0x008E9690), then installs vtable 0x00A14E50, a
// second vtable at +0x13C, and clears the fourteen dwords at +0x138..+0x174.
// The object arrives in EAX.
// @lift 008F05B0
// @this edi
// @class SoundInterface
// @branches 0
// @indirect 0
SoundInterface::SoundInterface()
{
    SoundInterfaceBaseConstruct(this);          // 0x008E9690
    vtable = 0x00A14E50;
    field138 = 0;
    field13C = 0x00A15A88;
    field140 = 0;
    field144 = 0;
    field148 = 0;
    field14C = 0;
    field150 = 0;
    field154 = 0;
    field158 = 0;
    field15C = 0;
    field160 = 0;
    field164 = 0;
    field168 = 0;
    field16C = 0;
    field170 = 0;
    field174 = 0;
}
// ===========================================================================
// Menu sound factory (0x0082D9D0)
// ===========================================================================
// 0x0082D9D0 - allocate the 0x48-byte test-mode menu sound object, run the
// menu base constructor with the owner argument (in EDI), install vtable
// 0x00A0FE54, set the three float fields and register it when the menu
// manager exists.
// @lift 0082D9D0
// @branches 2
// @indirect 0
// @extra 0x38,0x3C,0x40 (float stores are not rd/wr32 accesses)
void clTestModeMenuSound::CreateInstance(void *owner)
{
    clTestModeMenuSound *object =
        static_cast<clTestModeMenuSound *>(operator_new(0x48));
    if (!object)
        return;
    MenuObjectConstruct(object, owner);         // 0x008071F0
    object->vtable = 0x00A0FE54;
    object->field38 = 0.0f;
    object->field3C = g_menuSoundDefaultPitch;
    object->field40 = g_menuSoundDefaultPitch;
    if (g_menuManager)
        MenuObjectRegister(object);             // 0x00806B50
}
// ===========================================================================
// Command and source-matrix helpers (0x008EDB60, 0x008EF870)
// ===========================================================================
// 0x008EDB60 - lazily create the 0x28-byte source object, seed it with the
// five qwords of the constant matrix at 0x00EC22D0..0x00EC22F0, store the
// float argument at base+0xEC22D0 and mark the source committed.
// @lift 008EDB60
// @branches 2
// @indirect 0
void InitSourceObject(void *base, float value)
{
    if (!g_sourceObject) {
        NuSourceObject *object = AllocSourceObject(0x28);
        g_sourceObject = reinterpret_cast<uint32_t>(object);
        if (!object)
            return;
        object->word00 = g_sourceMatrixConstants[0];
        object->word08 = g_sourceMatrixConstants[1];
        object->word10 = g_sourceMatrixConstants[2];
        object->word18 = g_sourceMatrixConstants[3];
        object->word20 = g_sourceMatrixConstants[4];
    }
    *reinterpret_cast<float *>(
        reinterpret_cast<uintptr_t>(base) + 0xEC22D0) = value;
    g_sourceCommitted = 1;
}
// 0x008EF870 - queue the "koyf" command. The record (in EDI at the guest
// level) is 0x14 bytes: tag, payload size 4, the global source word, an
// untouched dword and a zero value; the size is also the stack argument.
// @lift 008EF870
// @branches 2
// @indirect 0
int32_t SendKoyfCommand()
{
    if (g_soundReadyB)
        return 0x80000002;
    if (!g_soundReadyA)
        return 0x80000003;
    struct {
        uint32_t tag;                           // +0x00
        uint32_t size;                          // +0x04
        uint32_t source;                        // +0x08
        uint32_t field0C;                       // +0x0C untouched
        uint32_t value;                         // +0x10
    } command;
    command.tag = 0x666F796B;                    // "koyf"
    command.size = 4;
    command.source = g_soundCommandSource;
    command.value = 0;
    return QueueHandleCommand(
        reinterpret_cast<HandleCommand *>(&command), 0x14);
}
// 0x008ECDF0 - queue one command record. The lift's two lock guards compare
// zero with the *address* of the semaphore, so they never skip: the wait and
// both releases are unconditional. The record pointer arrives in EDI and the
// record size on the stack; the engine queue is read from 0x00EAFA64.
// @lift 008ECDF0
// @this edi
// @class HandleCommand
// @branches 5
// @indirect 3
int32_t QueueHandleCommand(HandleCommand *command, uint32_t recordSize)
{
    WaitForSingleObject(g_commandLock, 0xFFFFFFFF);
    uint32_t result = SubmitCommandToEngine(
        reinterpret_cast<void *>(static_cast<uintptr_t>(g_commandQueue)),
        command, recordSize);
    if (result == 0) {
        void *target = reinterpret_cast<void *>(
            static_cast<uintptr_t>(command->target));
        if (target)
            ++*reinterpret_cast<uint32_t *>(
                reinterpret_cast<uintptr_t>(target) + 0x20);
        ReleaseSemaphore(g_commandLock, 1, nullptr);
        return 0;
    }
    ReleaseSemaphore(g_commandLock, 1, nullptr);
    return 0x80000007;
}
}
