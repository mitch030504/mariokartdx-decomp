// ---------------------------------------------------------------------------
// engineHelpers.cpp - XAudio2 voice, buffer pool, group base, bank queue and
// the handle-slot entry points of the nusound engine.
//
// Reconstructed from the lifted bodies (lift/<VA>.c). Calls through guest
// vtables keep their byte slot; the shared CHandle guard is factored into
// HandleGuardFailed() and each site keeps its own post-guard logic.
// ---------------------------------------------------------------------------
#include "mkdx/audio/nusoundCore.h"
#include <cstring>
namespace mkdx {
// The CHandle guard inlined by the entry points below: magic, refcount gate,
// type id, valid flag, target and the target's slot +0x08 busy check.
bool HandleGuardFailed(nus3::CHandle *handle)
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
    return false;
}
// 0x008B2710 - create and start the XAudio2 source voice. The create call is
// reached through the IAT; on success the voice is started through vtable slot
// +0x14 and published at 0x00EAD080. A failed start releases the voice through
// slot +0x08 and returns the error.
// @lift 008B2710
// @branches 2
// @indirect 3
int32_t StartSourceVoice()
{
    uint32_t voice = 0;
    int32_t result = CreateSourceVoice(
        reinterpret_cast<const void *>(static_cast<uintptr_t>(0x00A17634)),
        0, 1,
        reinterpret_cast<const void *>(static_cast<uintptr_t>(0x00A17644)),
        &voice);
    if (result < 0)
        return result;
    uint32_t vtable = *reinterpret_cast<uint32_t *>(voice);
    uint32_t start = *reinterpret_cast<uint32_t *>(vtable + 0x14);
    int32_t startResult = reinterpret_cast<int32_t (*)(void *, uint32_t,
                                                       uint32_t)>(start)(
        reinterpret_cast<void *>(voice), 0, 0xFFFFFFFF);
    if (startResult >= 0) {
        g_sourceVoice = voice;
        return startResult;
    }
    uint32_t destroy = *reinterpret_cast<uint32_t *>(vtable + 0x08);
    reinterpret_cast<int32_t (*)(void *)>(destroy)(reinterpret_cast<void *>(voice));
    return startResult;
}
// 0x008F0140 - initialise a 0xE04-byte sound buffer inside a caller-provided
// region. The buffer start is aligned up to 0x40; the 0xE04-byte object is
// constructed at aligned+0xE40 with the remaining size. Returns 0.
// @lift 008F0140
// @this esi
// @class SoundBuffer
// @extra 0xC,0xD90 (the two memset targets are passed by lea, not read as fields)
// @branches 1
// @indirect 0
uint32_t InitSoundBufferPool(SoundBuffer *buffer, uint32_t size)
{
    uintptr_t aligned = (reinterpret_cast<uintptr_t>(buffer) + 0x3F) &
                        ~static_cast<uintptr_t>(0x3F);
    if (buffer) {
        buffer->field00 = 0;
        buffer->field04 = 0;
        buffer->field08 = 0;
        memset(buffer->data0C, 0, 0xD80);        // 0x008C6F7E
        memset(buffer->dataD90, 0, 0x6C);        // 0x008C6F7E
        buffer->fieldD8C = 0;
        buffer->fieldDFC = 0;
        buffer->fieldE00 = 0;
    }
    uint32_t remaining = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(buffer) - aligned) + size - 0xE40;
    SoundBufferView *view =
        reinterpret_cast<SoundBufferView *>(aligned + 0xE40);
    // ABI of 0x008D5BA0: this in ECX (= buffer), view in EAX, size on stack.
    new (static_cast<void *>(buffer)) SoundBuffer(view, remaining);
    return 0;
}
// 0x008DB310 - constructor of the 0xA0-byte group base object. Installs the
// vtable and clears every dword of the body. The object arrives in EAX.
// @lift 008DB310
// @branches 0
// @indirect 0
void SoundGroupBaseConstruct(SoundGroupBase *object)
{
    object->vtable0 = 0x00A15F70;
    for (uint32_t i = 0; i < 0x27; ++i)          // +0x04..+0xA0
        object->body[i] = 0;
}
// 0x004B64C0 - flush the pending list. Each entry's virtual slot +0x08 is
// called; a true result stops the walk. When the sound system is ready a
// "fenc" (fence) command is queued for every entry. Finally the buffer at
// +0x2C is freed and the field at +0x4C cleared.
// @lift 004B64C0
// @this esi
// @class SoundBankQueue
// @branches 5
// @indirect 2
void FlushSoundBank(SoundBankQueue *queue)
{
    for (;;) {
        if (!queue->pending)
            break;
        void *entry = queue->pending;
        uint32_t vtable = *reinterpret_cast<uint32_t *>(entry);
        uint32_t release = *reinterpret_cast<uint32_t *>(vtable + 0x08);
        if (reinterpret_cast<uint32_t (*)(void *)>(release)(entry) != 0)
            break;
        if (g_soundReadyB)
            continue;
        if (!g_soundReadyA)
            continue;
        ++g_soundCommandCount;                  // 0x00EAFA04
        struct {
            uint32_t tag;                       // +0x00
            uint32_t size;                      // +0x04
            uint32_t field08;                   // +0x08
            uint32_t field0C;                   // +0x0C untouched
        } command;
        command.tag = 0x636E6566;                // "fenc"
        command.size = 0;
        command.field08 = 0;
        QueueHandleCommand(reinterpret_cast<HandleCommand *>(&command), 0x10);
    }
    void *buffer = queue->buffer;
    if (buffer) {
        --g_liveBlockCount;                     // 0x00EAF02C
        operator_free(buffer);
        queue->buffer = nullptr;
    }
    queue->field4C = 0;
}
// 0x0082A710 - start the test-mode menu sound. Adjusts the object behind
// +0x04 (a count derived from the menu resource: a signed /13 magic then a
// halving), notifies the menu, then copies two values out of the menu context
// and initialises the state fields.
// @lift 0082A710
// @this esi
// @class clTestModeMenuSound
// @branches 0
// @indirect 0
void clTestModeMenuSound::Start()
{
    void *resource = reinterpret_cast<void *>(static_cast<uintptr_t>(g_menuResource));
    uint32_t sub = field04;
    void *holder = *reinterpret_cast<void **>(
        reinterpret_cast<uintptr_t>(resource) + 0x04);
    MenuResourceNotify(reinterpret_cast<void *>(static_cast<uintptr_t>(sub)));
    uint32_t edi = reinterpret_cast<uint32_t>(holder);

    // Signed division by 13 (magic 0x4EC4EC4F) then halving, as emitted.
    int32_t high = static_cast<int32_t>(
        (static_cast<int64_t>(0x4EC4EC4Fu) * static_cast<int32_t>(edi)) >> 32);
    high >>= 3;
    int32_t quotient = high + (static_cast<uint32_t>(high) >> 31);
    quotient -= quotient >> 31;                  // cdq; sub
    quotient >>= 1;

    uint32_t subObject = field04;
    *reinterpret_cast<int32_t *>(
        reinterpret_cast<uintptr_t>(subObject) + 0x04) = quotient;
    *reinterpret_cast<uint32_t *>(
        reinterpret_cast<uintptr_t>(subObject) + 0x08) = 2;
    MenuObjectSetIndex(this, 0xD5);

    uint8_t *context = reinterpret_cast<uint8_t *>(
        static_cast<uintptr_t>(g_menuContext));
    uint8_t *inner = *reinterpret_cast<uint8_t **>(context + 0x190);
    uint8_t *entry = *reinterpret_cast<uint8_t **>(inner + 0x34);
    uint32_t value20 = *reinterpret_cast<uint32_t *>(entry + 0x20);
    uint32_t value24 = *reinterpret_cast<uint32_t *>(entry + 0x24);

    field10 = 3;
    field14 = 3;
    field44 = 5;
    field18 = 0;
    field1C = 0xFFFFFFFF;
    field20 = 0;
    field24 = 0;
    field28 = value20;
    field2C = value24;
    field30 = 0;
    field34 = 0;
}
// 0x008F0810 - validate a CHandle, call the target's vtable slot +0x90 with
// (out, argument) and assign the out value into the destination handle.
// ABI: handle in ESI, destination handle in EDI, argument on the stack.
// @lift 008F0810
// @this esi
// @class CHandle
// @delegated 0x4,0x8,0xC,0x10 (the shared guard is written as HandleGuardFailed())
// @delegatedGlobals 0xEAF507,0xEAFA0C (read by the guard)
// @branches 8
// @indirect 2
int32_t InitBankCommand(nus3::CHandle *handle, uint32_t argument,
                        nus3::CHandle *destination)
{
    if (HandleGuardFailed(handle))
        return 0x80000019;
    void *target = handle->target;
    uint32_t targetVtable = *reinterpret_cast<uint32_t *>(target);
    uint32_t slot = *reinterpret_cast<uint32_t *>(targetVtable + 0x90);
    uint32_t out = 0;
    int32_t result = reinterpret_cast<int32_t (*)(void *, uint32_t *,
                                                 uint32_t)>(slot)(
        target, &out, argument);
    if (result != 0 || !destination)
        return result;
    return destination->assign(reinterpret_cast<void *>(
        static_cast<uintptr_t>(out)));         // this in EAX, source in ESI
}
// 0x004B7BD0 - resolve a bank name and attach it to the handle at
// manager+0x678. The name provider is 0x00EC3744; the provider call receives
// the resolved index in a register. Returns the destination handle.
// @lift 004B7BD0
// @branches 5
// @indirect 0
uint32_t ResolveBankSlot(void *manager, uint32_t source, uint32_t *index)
{
    uint32_t resolved = 0;
    if (g_bankNameSource) {
        resolved = BankNameLookup(*index);
        resolved = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(
            ResolveBankName(g_bankNameSource, 0,
                reinterpret_cast<const char *>(static_cast<uintptr_t>(resolved)))));
    }
    nus3::CHandle *destination = reinterpret_cast<nus3::CHandle *>(
        reinterpret_cast<uintptr_t>(manager) + 0x678);
    if (!g_soundReadyB && g_soundReadyA) {
        if (SoundInterfaceEmit(resolved, source, index) == 0 && destination)
            destination->assign(reinterpret_cast<void *>(
                static_cast<uintptr_t>(*index))); // this in EAX, source in ESI
    }
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(destination));
}
// 0x004B8390 is in this cluster; see below.
// 0x008F1670 - set the volume of a sound node. After the CHandle guard the
// target's slot +0x90 is called with (out, dB value); on success a "volu"
// command carrying the target and the value is queued.
// @lift 008F1670
// @this esi
// @class CHandle
// @delegated 0x4,0x8,0xC,0x10 (the shared guard is written as HandleGuardFailed())
// @delegatedGlobals 0xEAF507,0xEAFA0C (read by the guard)
// @branches 6
// @indirect 1
int32_t SetNodeVolume(nus3::CHandle *handle, float value)
{
    if (HandleGuardFailed(handle))
        return 0x80000019;
    void *target = handle->target;
    uint32_t targetVtable = *reinterpret_cast<uint32_t *>(target);
    uint32_t slot = *reinterpret_cast<uint32_t *>(targetVtable + 0x90);
    uint32_t out = 0;
    if (reinterpret_cast<int32_t (*)(void *, uint32_t *, float)>(slot)(
            target, &out, value) != 0)
        return 0;
    struct {
        uint32_t tag;                           // +0x00
        uint32_t size;                          // +0x04
        uint32_t source;                        // +0x08
        uint32_t field0C;                       // +0x0C untouched
        float value;                            // +0x10
    } command;
    command.tag = 0x756C6F76;                    // "volu"
    command.size = 4;
    command.source = reinterpret_cast<uint32_t>(target);
    command.value = value;
    return QueueHandleCommand(reinterpret_cast<HandleCommand *>(&command), 0x14);
}
// ===========================================================================
// Volume application (0x004B8320, 0x004B8390)
// ===========================================================================
// 0x004B8320 - clamp a linear volume to [0,1] (x87 compare semantics: above 1
// becomes 1, at or below 0 becomes 0), convert to dB and store it at +0x24,
// then push the dB value to the five handles at +0x678 with stride 0x14.
// @lift 004B8320
// @this edi
// @class SoundVolumeOwner
// @extra 0x24 (the dB field is only read/written as a float)
// @branches 3
// @indirect 0
void ApplyClampedVolume(SoundVolumeOwner *owner, float value)
{
    if (value > 1.0f)
        value = 1.0f;
    if (value <= 0.0f)
        value = 0.0f;
    float db = LinearToDb(value);
    owner->field24 = *reinterpret_cast<uint32_t *>(&db);
    uint8_t *handle = reinterpret_cast<uint8_t *>(owner) + 0x678;
    for (int i = 0; i < 5; ++i) {
        nus3::SetVolume(reinterpret_cast<nus3::CHandle *>(handle), db, 0);
        handle += 0x14;
    }
}
// 0x004B8390 - write four 3-float vectors to the sound node at object+0x28.
// Every vector is validated first (file name 0x009B3B94, lines 0x4BC-0x4BF)
// and the z component is negated on the way to the engine setters.
// @lift 004B8390
// @branches 0
// @indirect 0
void SetPlayerNodeVectors(void *object, const float *a, const float *b,
                          const float *c, const float *d)
{
    const char *file = reinterpret_cast<const char *>(0x009B3B94);
    AssertVector3Finite(file, a, 0x4BC);
    AssertVector3Finite(file, b, 0x4BD);
    AssertVector3Finite(file, c, 0x4BE);
    AssertVector3Finite(file, d, 0x4BF);
    nus3::CHandle *node = reinterpret_cast<nus3::CHandle *>(
        reinterpret_cast<uintptr_t>(object) + 0x28);
    SetNodeVelocity(node, a[0], a[1], -a[2]);
    SetNodePosition(node, b[0], b[1], -b[2]);
    SetNodeUp(node, c[0], c[1], -c[2]);
    SetNodeTarget(node, d[0], d[1], -d[2]);
}
// 0x004B8230 - initialise the volume handle of the sound manager. A stack
// CHandle (vtable 0x009B3700, later 0x009B3AF0) is built, the argument stored
// at object+0x20 as float, and when the sound system is ready the named object
// 0x009B3B80 (index 8) is assigned into the handle. The volume is then applied
// through 0x008F1670 and the handle's target reference dropped.
// @lift 004B8230
// @branches 7
// @indirect 0
void SoundManagerInitVolume(void *object, float value)
{
    nus3::CHandle local;
    local.vtable = 0x009B3700;
    local.target = nullptr;
    local.targetType = 0;
    local.magic = 0x876500;
    local.valid = 0;
    *reinterpret_cast<float *>(
        reinterpret_cast<uintptr_t>(object) + 0x20) = value;
    if (g_soundReadyB == 0 && g_soundReadyA != 0) {
        void *found = nus3::FindNamedObject(
            8, reinterpret_cast<const char *>(0x009B3B80));
        if (found)
            local.assign(found);
    }
    SetNodeVolume(&local, value);
    local.vtable = 0x009B3700;
    void *target = local.target;
    if (target && g_handleRefcountGate &&
        local.targetType == g_handleTypeId) {
        uint32_t *count = reinterpret_cast<uint32_t *>(
            reinterpret_cast<uintptr_t>(target) + 0x1C);
        if (*count)
            --*count;
    }
    local.target = nullptr;
    local.valid = 0;
}
}
namespace mkdx::nus3 {
// 0x008F0890 - resolve one bus handle. After the CHandle guard the target's
// slot +0x34 is called; a zero result means the interface is not available
// (0x80000011). A nonzero result is assigned into the destination handle when
// one was supplied.
// @lift 008F0890
// @this esi
// @class CHandle
// @delegated 0x4,0x8,0xC,0x10 (the shared guard is written as HandleGuardFailed())
// @delegatedGlobals 0xEAF507,0xEAFA0C (read by the guard)
// @branches 9
// @indirect 2
int32_t ResolveBusHandle(void *source, void *busHandle)
{
    CHandle *handle = static_cast<CHandle *>(source);
    CHandle *destination = static_cast<CHandle *>(busHandle);
    if (mkdx::HandleGuardFailed(handle))
        return 0x80000019;
    void *target = handle->target;
    if (!target)
        return 0x80000011;
    uint32_t targetVtable = *reinterpret_cast<uint32_t *>(target);
    uint32_t slot = *reinterpret_cast<uint32_t *>(targetVtable + 0x34);
    uint32_t result = reinterpret_cast<uint32_t (*)(void *)>(slot)(target);
    if (result == 0)
        return 0x80000011;
    if (!destination)
        return 0;
    return destination->assign(reinterpret_cast<void *>(
        static_cast<uintptr_t>(result)));     // this in EAX, source in ESI
}
}
