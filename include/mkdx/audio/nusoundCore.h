// ---------------------------------------------------------------------------
// nusoundCore.h - NuSound3 engine core: pool lists, allocator wrappers,
// readiness gates and matrix globals reached by the small helpers.
//
// Layouts are guest byte layouts read from the lifted bodies (CONFIRMED) or
// inferred from use (LIKELY). Every offset comment is 1-based evidence for
// tools/selfcheck.py.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

#include "mkdx/audio/audio.h"

namespace mkdx {

// ---------------------------------------------------------------------------
// Globals of this cluster (file-scope objects of the process)
// ---------------------------------------------------------------------------
extern void *g_allocatorLock;           // 0x00EABBA8  semaphore around the engine allocator
extern void *g_engineAllocator;          // 0x00EAFB24  allocator object (this of 0x008D5C10)
extern float g_dbFloor;                 // 0x00EC22D4  returned by LinearToDb for non-positive input
extern float g_dbScale;                 // 0x00990F70  log10 result multiplier
extern float (*g_logFunction)(float);    // 0x00A58AB8  log function pointer (indirect call)
extern void *g_menuManager;             // 0x00EAD0C8  menu object registry (LIKELY)
extern float g_menuSoundDefaultPitch;    // 0x00A17800
extern uint32_t g_soundCommandSource;    // 0x00EAFABC  source word of the "koyf" command

// Win32 imports reached indirectly in this cluster.
void *WaitForSingleObject(void *handle, uint32_t milliseconds);
bool ReleaseSemaphore(void *semaphore, uint32_t count, uint32_t *previous);

// ---------------------------------------------------------------------------
// Pool list node (0x008D57B0)
// ---------------------------------------------------------------------------
struct NuPoolNode {
    uint32_t field00;                   // +0x00
    NuPoolNode *next;                   // +0x04 CONFIRMED forward link
    NuPoolNode *prev;                   // +0x08 CONFIRMED back link written on insert
    uint32_t field0C;                   // +0x0C
    uint32_t field10;                   // +0x10
    uint32_t bytes;                     // +0x14 CONFIRMED accumulated byte count
};

// 0x008D57B0: splice `source` after `node` and accumulate its byte count.
// ABI: node in ECX, source in EDX.
void LinkPoolNode(NuPoolNode *node, NuPoolNode *source);

// ---------------------------------------------------------------------------
// Node header with the "NSVO" magic (0x008D6F70)
// ---------------------------------------------------------------------------
struct NuVoiceNode {
    uint32_t magic;                     // +0x00 CONFIRMED 0x4F56534E ("NSVO")
    uint32_t field04;                   // +0x04
    uint32_t field08;                   // +0x08
    uint32_t field0C;                   // +0x0C
    void *owner;                        // +0x10 CONFIRMED released after the node itself
};

// 0x008D6F30: free one engine block (hook if installed, else locked).
uint32_t FreeNodeLocked(void *block);
// 0x008D6FC0: release entry alias of 0x008D5D90 under the allocator lock.
uint32_t ReleaseNodeAlias(void *node);
// 0x008D6F70: destroy one "NSVO" node and its owner.
uint32_t ReleaseVoiceNode(NuVoiceNode *node);

// 0x008D5C10: allocator free (this in ECX, block in EAX).
void AllocatorFreeBlock(void *allocator, void *block);
// 0x008D5D90: allocator release helper (outside this batch).
uint32_t ReleaseNodeBlock(void *allocator, void *node, uint32_t argument);

// ---------------------------------------------------------------------------
// Readiness-gated publish helpers (0x008EFA80)
// ---------------------------------------------------------------------------
// 0x008EE9D0: binds a buffer/object to the sound interface.
int32_t SoundInterfaceBind(void *buffer);

// ---------------------------------------------------------------------------
// CHandle release guard (0x008EFB40)
// ---------------------------------------------------------------------------
// True when the handle may be released: magic 0x876500, refcount gate on,
// matching type id, not yet valid, target present, and the target's virtual
// slot +0x08 returns false.
bool CanReleaseHandle(nus3::CHandle *handle);

// ---------------------------------------------------------------------------
// Sound interface object (ctor 0x008F05B0), 0x178 bytes, vtable 0x00A14E50
// ---------------------------------------------------------------------------
class SoundInterface {
public:
    SoundInterface();                   // 0x008F05B0

    uint32_t vtable;                    // +0x00 CONFIRMED 0x00A14E50
    uint32_t field04;                   // +0x04 CONFIRMED cached interface pointer
    uint32_t field08;                   // +0x08 CONFIRMED cached interface pointer
    uint32_t field30;                   // +0x30 CONFIRMED pointer to the +0x38 subobject
    uint32_t field38;                   // +0x38 CONFIRMED embedded vtable subobject
    uint32_t field138;                  // +0x138 CONFIRMED zeroed by the ctor
    uint32_t field13C;                  // +0x13C CONFIRMED 0x00A15A88
    uint32_t field140;                  // +0x140 CONFIRMED zeroed by the ctor
    uint32_t field144;                  // +0x144 CONFIRMED zeroed by the ctor
    uint32_t field148;                  // +0x148 CONFIRMED zeroed by the ctor
    uint32_t field14C;                  // +0x14C CONFIRMED zeroed by the ctor
    uint32_t field150;                  // +0x150 CONFIRMED zeroed by the ctor
    uint32_t field154;                  // +0x154 CONFIRMED zeroed by the ctor
    uint32_t field158;                  // +0x158 CONFIRMED zeroed by the ctor
    uint32_t field15C;                  // +0x15C CONFIRMED zeroed by the ctor
    uint32_t field160;                  // +0x160 CONFIRMED zeroed by the ctor
    uint32_t field164;                  // +0x164 CONFIRMED zeroed by the ctor
    uint32_t field168;                  // +0x168 CONFIRMED zeroed by the ctor
    uint32_t field16C;                  // +0x16C CONFIRMED zeroed by the ctor
    uint32_t field170;                  // +0x170 CONFIRMED zeroed by the ctor
    uint32_t field174;                  // +0x174 CONFIRMED zeroed by the ctor
};

// 0x008E9690: base constructor of the sound interface object (outside batch).
void SoundInterfaceBaseConstruct(SoundInterface *object);

// Slots reached through the target vtables of the interface binders.
uint32_t CallVirtual1(void *object, uint32_t slotOffset, void *argument);

// 0x008F0200 / 0x008F04A0: bind the subobject at +0x38 / +0x13C and cache the
// two interface pointers it resolves (into +0x04/+0x08).
void BindPrimaryInterface(SoundInterface *self, uint32_t a, uint32_t b);
void BindSecondaryInterface(SoundInterface *self, uint32_t a, uint32_t b);

// 0x008F0900: query the current time of a sound node. The node's target
// provides two 32-bit values (slots +0x98/+0x9C); out = first * 1000 / second.
int32_t GetSoundPositionMs(nus3::CHandle *handle, uint32_t *outMilliseconds);

// 0x008F0EE0: queue the "koyf" command for one CHandle with an argument.
int32_t ReleaseHandleCommand(nus3::CHandle *handle, uint32_t argument);

// ---------------------------------------------------------------------------
// Sound buffer object (ctor 0x008D5BA0), 0xE04 bytes
// ---------------------------------------------------------------------------
// The 0x18-byte view handed to the buffer constructor (fields written by it).
struct SoundBufferView {
    uint32_t field00;                   // +0x00
    uint32_t field04;                   // +0x04 CONFIRMED zeroed
    uint32_t field08;                   // +0x08 CONFIRMED zeroed
    uint32_t field0C;                   // +0x0C CONFIRMED zeroed
    uint32_t field10;                   // +0x10 CONFIRMED zeroed
    uint32_t field14;                   // +0x14 CONFIRMED remaining size (argument - 0x20)
    uint32_t field18;                   // +0x18 CONFIRMED zeroed
};

class SoundBuffer {
public:
    SoundBuffer(SoundBufferView *view, uint32_t size); // 0x008D5BA0: this in ECX, view in EAX

    uint32_t field00;                   // +0x00 CONFIRMED view pointer
    uint32_t field04;                   // +0x04 CONFIRMED size argument
    uint32_t field08;                   // +0x08 CONFIRMED zeroed
    uint8_t data0C[0xD80];               // +0x0C CONFIRMED zeroed block
    uint32_t fieldD8C;                  // +0xD8C CONFIRMED zeroed
    uint8_t dataD90[0x6C];               // +0xD90 CONFIRMED zeroed block
    uint32_t fieldDFC;                  // +0xDFC CONFIRMED zeroed
    uint32_t fieldE00;                  // +0xE00 CONFIRMED view pointer stored at the end
};

// 0x008D5B10: initialises the buffer's engine-side queue (outside batch).
void SoundBufferInit(SoundBuffer *buffer);

// ---------------------------------------------------------------------------
// Sound output object (0x008D9560), PARTIAL layout
// ---------------------------------------------------------------------------
struct SoundOutputObject {
    uint32_t field18;                   // +0x18 CONFIRMED optional handle closed last
    uint32_t field1C;                   // +0x1C CONFIRMED event handle
    uint32_t field20;                   // +0x20 CONFIRMED worker thread handle
    uint8_t field30;                    // +0x30 CONFIRMED stop flag set to 1
};

extern uint32_t g_outputObject;         // 0x00EAFB20  current output object
extern uint32_t g_currentOutput;        // 0x00EAFA6C  registered output object
bool SetEvent(void *event);

// 0x008D9560: stop and close the current output object.
int32_t ShutdownOutput();

// ---------------------------------------------------------------------------
// Sound group descriptor (ctor 0x008DAA20), 0x84 bytes, vtables at +0/+4
// ---------------------------------------------------------------------------
struct SoundGroupDescriptor {
    uint32_t vtable0;                   // +0x00 CONFIRMED 0x00A15FF8
    uint32_t vtable4;                   // +0x04 CONFIRMED 0x00A15ED8
    float field18;                      // +0x18 CONFIRMED default gain from 0x0094679C
    uint32_t field50;                   // +0x50 CONFIRMED initialized to -1
    uint8_t field80;                    // +0x80 CONFIRMED zeroed byte
};

extern float g_soundGroupDefaultGain;   // 0x0094679C

// ---------------------------------------------------------------------------
// Command queue (0x008ECDF0)
// ---------------------------------------------------------------------------
extern void *g_commandLock;            // 0x00EABAC8  semaphore around the command queue
extern uint32_t g_commandQueue;         // 0x00EAFA64  engine-side queue object

// 0x008D8570: submits a command record to the engine queue (queue in ESI,
// record on the stack, size in EDX; outside batch).
uint32_t SubmitCommandToEngine(void *queue, HandleCommand *command, uint32_t size);

// ---------------------------------------------------------------------------
// SEH continuation (0x008351DC) - no prologue: it reuses the frame of the
// function that falls through into it (LIKELY 0x00835080).
// ---------------------------------------------------------------------------
void WriteFsDword(uint32_t offset, uint32_t value);
// 0x0042A240: reports an audio error with the flag word.
void AudioErrorReport(uint32_t flags, uint32_t reserved);
int32_t AudioObjectNotifyTail();



// ---------------------------------------------------------------------------
// clTestModeMenuSound - vtable 0x00A0FE54. PARTIAL: only the members reached
// by the factory below are named here; the group's other bodies extend it.
// ---------------------------------------------------------------------------
class clTestModeMenuSound {
public:
    static void CreateInstance(void *owner); // 0x0082D9D0, owner in EDI
    void Start();                            // 0x0082A710, this in ESI
    void Update();                           // 0x0082BB30, this in ECX

    uint32_t vtable;                    // +0x00 CONFIRMED 0x00A0FE54
    uint32_t field04;                   // +0x04 CONFIRMED subobject pointer
    uint32_t field10;                   // +0x10 CONFIRMED set to 3 by Start
    uint32_t field14;                   // +0x14 CONFIRMED set to 3 by Start
    uint32_t field18;                   // +0x18 CONFIRMED zeroed by Start
    uint32_t field1C;                   // +0x1C CONFIRMED set to -1 by Start
    uint32_t field20;                   // +0x20 CONFIRMED zeroed by Start
    uint16_t field24;                   // +0x24 CONFIRMED zeroed word
    uint32_t field28;                   // +0x28 CONFIRMED copied from the menu context
    uint32_t field2C;                   // +0x2C CONFIRMED copied from the menu context
    uint32_t field30;                   // +0x30 CONFIRMED zeroed by Start
    uint32_t field34;                   // +0x34 CONFIRMED zeroed by Start
    float field38;                      // +0x38 CONFIRMED zeroed by the factory
    uint32_t field44;                   // +0x44 CONFIRMED set to 5 by Start
    float field3C;                      // +0x3C CONFIRMED default pitch
    float field40;                      // +0x40 CONFIRMED default pitch
};

// 0x008071F0: base constructor of the menu object (outside batch).
void MenuObjectConstruct(void *object, void *owner);
// 0x00806B50: registers a menu object with the menu manager (outside batch).
void MenuObjectRegister(void *object);

// ---------------------------------------------------------------------------
// Source matrix object (0x008EDB60)
// ---------------------------------------------------------------------------
// 0x28-byte block allocated once and filled from g_sourceMatrixConstants.
struct NuSourceObject {
    uint64_t word00;                    // +0x00 CONFIRMED
    uint64_t word08;                    // +0x08 CONFIRMED
    uint64_t word10;                    // +0x10 CONFIRMED
    uint64_t word18;                    // +0x18 CONFIRMED
    uint64_t word20;                    // +0x20 CONFIRMED
};

// 0x008ED5A0: allocates the source object block (outside batch).
NuSourceObject *AllocSourceObject(uint32_t size);

// 0x008EDB60: lazily create the source object, copy the constant matrix into
// it, store `value` at base+0xEC22D0 and mark the source committed.
void InitSourceObject(void *base, float value);

// 0x008ECDF0 overload: the record pointer arrives in EDI and the record size
// on the stack.
int32_t QueueHandleCommand(HandleCommand *command, uint32_t size);

// 0x008EF870: queue the "koyf" command with the global source word.
int32_t SendKoyfCommand();

// ---------------------------------------------------------------------------
// Engine helper batch: source voice, buffer pool, group base, bank queue
// ---------------------------------------------------------------------------
extern uint32_t g_sourceVoice;          // 0x00EAD080  active source voice
extern uint32_t g_soundCommandCount;    // 0x00EAFA04  commands issued counter
extern uint32_t g_menuResource;         // 0x00EC29C0  menu sound resource
extern uint32_t g_menuContext;          // 0x00EC2A08  menu sound context

// 0x008B2710: create and start the XAudio2 source voice.
int32_t StartSourceVoice();

// 0x008F0140: align a buffer to 0x40, clear it and construct the 0xE04-byte
// sound buffer at aligned+0xE40.
uint32_t InitSoundBufferPool(SoundBuffer *buffer, uint32_t size);

// 0xA0-byte group base object (ctor 0x008DB310), vtable 0x00A15F70.
struct SoundGroupBase {
    uint32_t vtable0;                   // +0x00 CONFIRMED 0x00A15F70
    uint32_t body[0x27];                // +0x04..0xA0 zeroed
};
void SoundGroupBaseConstruct(SoundGroupBase *object);

// Queue owner walked by 0x004B64C0.
struct SoundBankQueue {
    uint32_t field00;                   // +0x00
    uint32_t field04;                   // +0x04
    void *pending;                      // +0x08 CONFIRMED list entry with a virtual release at +8
    uint8_t reserved0C[0x20];            // +0x0C..0x2C
    void *buffer;                       // +0x2C CONFIRMED freed and cleared
    uint8_t reserved30[0x1C];            // +0x30..0x4C
    uint32_t field4C;                   // +0x4C CONFIRMED cleared
};
void FlushSoundBank(SoundBankQueue *queue); // 0x004B64C0, this in ESI

// 0x008F0810: validate a CHandle, call target slot +0x90 (out, argument) and
// assign the result into the destination handle.
bool HandleGuardFailed(nus3::CHandle *handle);
int32_t InitBankCommand(nus3::CHandle *handle, uint32_t argument,
                        nus3::CHandle *destination);

// 0x004B7BD0: resolve a bank name through the name provider and attach it.
uint32_t ResolveBankSlot(void *manager, uint32_t source, uint32_t *index);

// 0x008EE030: emits a command through the sound interface (three arguments).
int32_t SoundInterfaceEmit(uint32_t a, uint32_t b, uint32_t *c);
// 0x004B6A20: looks up a bank name by index (outside batch).
uint32_t BankNameLookup(uint32_t index);
// 0x00807100: menu resource accessor used by the test-mode menu sound.
void MenuResourceNotify(void *resource);
// 0x00807290: menu object indexed setter (object, index).
void MenuObjectSetIndex(void *object, uint32_t index);
// 0x008B2710 source voice creation through the XAudio2 IAT.
int32_t CreateSourceVoice(const void *format, uint32_t flags,
                          uint32_t maxFrequencyRatio, const void *callback,
                          uint32_t *outVoice);

// ---------------------------------------------------------------------------
// Voice pool and listener state (0x008D5A60, 0x007D4A30)
// ---------------------------------------------------------------------------
// Voice pool object; the caller's frame carries the voice table and the
// occupancy bitmaps at +0xD8C/+0xD90.
struct VoicePool {
    uint32_t field00;                   // +0x00
    uint32_t field04;                   // +0x04
    uint32_t field08;                   // +0x08
    uint32_t field0C;                   // +0x0C CONFIRMED free-list entry
    uint32_t field10;                   // +0x10 CONFIRMED free-list head
    uint32_t mask14;                    // +0x14 CONFIRMED occupancy/available mask
    uint32_t field18;                   // +0x18 CONFIRMED cleared on release
};
void ReleaseVoiceSlot(VoicePool *pool, int32_t index, uint32_t field,
                      void *frameBase); // 0x008D5A60

// 0x007D4A30: initialises the 0x118-byte listener state with 0.0/1.0 defaults.
void InitListenerState(void *object);

// ---------------------------------------------------------------------------
// Bank container parser (0x008D8850)
// ---------------------------------------------------------------------------
struct BankInfo {
    uint32_t field00;                   // +0x00
    uint32_t field04;                   // +0x04 CONFIRMED chunk count << 10
    uint32_t field08;                   // +0x08 CONFIRMED sub index
    uint32_t field0C;                   // +0x0C CONFIRMED type table value
    uint32_t field10;                   // +0x10 CONFIRMED zeroed
    uint32_t field14;                   // +0x14 CONFIRMED zeroed
};
extern uint32_t g_bankTypeTable[16];     // 0x00A172F8  bank type-name table

// 0x008D8850: walks the big-endian chunk list of a NUS3 bank container.
int32_t ParseBankContainer(const uint8_t *bank, uint32_t size, BankInfo *out);

// ---------------------------------------------------------------------------
// Source command dispatch (0x008EDBE0) and its timing globals
// ---------------------------------------------------------------------------
struct NuSourceCommand {
    uint32_t tag;                       // +0x00 CONFIRMED 4-char tag
    uint32_t reserved04[3];             // +0x04..0x10
    uint32_t source;                    // +0x10 CONFIRMED
    float value;                        // +0x14 CONFIRMED
};
extern uint32_t g_timingSampleA;        // 0x00EAFA14
extern uint32_t g_timingSampleB;        // 0x00EAFA10
extern float g_timingAverage;           // 0x00EAFA18
extern float g_negativeBias;            // 0x00A17688  added when a sample is negative
void PublishSourceObject(uint32_t source, uint32_t value); // 0x008EDAE0

// 0x008EDBE0: handles the "sipf"/"sipu"/"rvin"/"fenc" commands of the source.
int32_t DispatchSourceCommand(NuSourceCommand *command);

// 0x008F1770 with a CHandle receiver (three-argument overload).
int32_t SendSoundCommand(nus3::CHandle *handle, uint32_t value, uint32_t extra);
// ---------------------------------------------------------------------------
// Engine helper batch 3: node owners, ring buffer, bank name tables
// ---------------------------------------------------------------------------
// Owner of a sound node (0x008D70C0): only the resolver pointer is read.
struct SoundNodeOwner {
    uint32_t field0C;                   // +0x0C CONFIRMED resolver function pointer
};
extern uint32_t g_soundNodeList;        // 0x00EABBC4  sound node list object
extern uint32_t g_ringCount;            // 0x00EABBB4  ring buffer element count
extern uint32_t g_ringBase;             // 0x00EABBB0  ring buffer base
extern const char *g_bankNameTable0[];  // 0x00A91B7C  bank name part table 0
extern const char *g_bankNameTable1[];  // 0x00A91B90  bank name part table 1
extern float g_volumeTable[];           // 0x00EBD658  linear volume table

// 0x008D70C0: allocate and link one sound node (self in ECX, owner in EDI,
// out pointer on the stack).
uint32_t CreateSoundNode(uint32_t self, SoundNodeOwner *owner, uint32_t *out);
// 0x008CD520: registers the node with its owner (owner in EAX, node in ECX).
int32_t RegisterSoundNode(void *owner, void *node);

// 0x008CEE00: initialises the ring buffer (base, count; channels in EDI).
int32_t InitRingBuffer(uint32_t base, uint32_t count, uint32_t channels);

// 0x008DBE60: loads one bank entry into a 0x7C-byte block and publishes it.
int32_t LoadSoundBankEntry(void *manager, uint32_t index);
// 0x008DAAF0: parses a sound group descriptor (outside batch).
int32_t ParseSoundGroupDescriptor(void *descriptor);

// 0x00403860: appends a character range to a guest string.
void StringAppend(GuestString *s, const char *text, uint32_t length);

// ---------------------------------------------------------------------------
// Volume helpers on the sound manager (0x004B8xxx)
// ---------------------------------------------------------------------------
// Owner of a dB volume field (0x004B8320): only the float at +0x24 is named.
struct SoundVolumeOwner {
    uint32_t field24;                   // +0x24 CONFIRMED dB volume (float)
};
// 0x004B8320: clamp a linear volume to [0,1], convert to dB and push it to the
// five volume handles at +0x678 (stride 0x14).
void ApplyClampedVolume(SoundVolumeOwner *owner, float value);
// 0x004B8390: writes four 3-float vectors (z negated) to the node at +0x28.
void SetPlayerNodeVectors(void *object, const float *a, const float *b,
                          const float *c, const float *d);

// 3D node vector setters (SoundManagerNu.cpp): node in EAX, x/y/z on stack.
int32_t SetNodeUp(nus3::CHandle *handle, float x, float y, float z);
int32_t SetNodeTarget(nus3::CHandle *handle, float x, float y, float z);
int32_t SetNodeVelocity(nus3::CHandle *handle, float x, float y, float z);
int32_t SetNodePosition(nus3::CHandle *handle, float x, float y, float z);

// 0x004B7F00 as a free call (member of the sound manager object).
void SetVolumeDb(void *object, float db);
// 0x004B8130: secondary volume setter (index in ECX, manager in EDI).
void SetVolumeSecondary(void *object, float value);
// 0x004B8230: initialises the volume handle of the sound manager.
void SoundManagerInitVolume(void *object, float value);
// 0x00600F20: notifies the menu sound subobject.
void MenuSoundNotify(void *object);

// ---------------------------------------------------------------------------
// Engine helper batch 4
// ---------------------------------------------------------------------------
extern uint32_t g_appManagerObject;     // 0x00EAEE6C  object with a byte at +0x6B
extern float g_carVolumeA;              // 0x00992374  default volume of slot 0
extern float g_carVolumeB;              // 0x0098C108  default volume of slot 1
extern float g_carVolumeC;              // 0x00A183A8  default volume of slots 2 and 3
extern uint32_t g_menuObject;           // 0x00EAEE70  object with a pointer at +0x98
extern double g_menuThreshold;          // 0x00A17748  comparison threshold
extern void (*g_releaseHook)(uint32_t); // 0x00EAFAD4  engine release hook
extern void *g_soundLock;               // 0x00EABACC  lock around the sound object array
extern void *g_arrayAllocator;          // 0x00EAFA1C  allocator of the sound object array

int32_t AttachSoundHandle(void *handle); // 0x008EF8D0, handle in EDI

// Queue processing object (0x007D12E0).
struct SoundQueue {
    uint32_t field00;                   // +0x00
    uint32_t field04;                   // +0x04
    uint32_t field08;                   // +0x08
    uint32_t field0C;                   // +0x0C
    uint8_t reserved10[0x2C];            // +0x10..0x3C
    uint32_t field3C;                   // +0x3C CONFIRMED copied into the record
    uint32_t field40;                   // +0x40
    uint32_t field44;                   // +0x44 CONFIRMED copied into the record
    uint8_t reserved48[0x180];           // +0x48..0x1C8
    uint32_t field1C8;                  // +0x1C8 CONFIRMED argument of the two calls
    uint8_t reserved1CC[0x48C];          // +0x1CC..0x658
    uint32_t field658;                  // +0x658 CONFIRMED table begin
    uint32_t field65C;                  // +0x65C CONFIRMED table end
    uint32_t field660;                  // +0x660
    uint32_t field664;                  // +0x664
    uint32_t field668;                  // +0x668 CONFIRMED cursor
};
void ProcessSoundQueue(SoundQueue *queue); // 0x007D12E0, this in ESI

// 0x00620540: submits one pending queue record (record in ECX, argument pushed).
uint32_t QueueSubmit(void *record, uint32_t argument);
// 0x00620940: acquires the queue for a consumer (argument, returns in EAX).
uint32_t QueueAcquire(uint32_t argument);

// Sound object array (destructor 0x008E25E0).
struct SoundObjectArray {
    uint32_t vtable;                    // +0x00 CONFIRMED 0x00A15C80 then 0x00A15CAC
    uint8_t reserved04[0x0C];            // +0x04..0x10
    uint32_t count;                     // +0x10 CONFIRMED element count
    uint32_t elements;                  // +0x14 CONFIRMED element pointer array
};
void DestroySoundObjectArray(SoundObjectArray *array); // 0x008E25E0, this in ECX

// Offset view of clCarSoundManager used by the slot initialiser 0x00730670.
struct clCarSoundManagerInitView {
    uint32_t field00;                   // +0x00
    uint32_t field04;                   // +0x04
    uint32_t field08;                   // +0x08 CONFIRMED engine object pointer
    uint8_t reserved0C[0xC8];            // +0x0C..0xD4
    uint32_t fieldD4;                   // +0xD4 CONFIRMED
    uint32_t fieldD8;                   // +0xD8
    uint32_t fieldDC;                   // +0xDC CONFIRMED
    uint8_t reservedE0[0x2C];            // +0xE0..0x10C
    uint8_t field10C;                   // +0x10C CONFIRMED set to 1
    uint8_t pad10D[3];                   // +0x10D..0x110
    uint32_t field110;                  // +0x110
    uint32_t field114;                  // +0x114 CONFIRMED set to 1
    uint8_t reserved118[0xC];            // +0x118..0x124
    float field124;                     // +0x124 CONFIRMED 1.0
    uint32_t field128;                  // +0x128
    uint32_t field12C;                  // +0x12C CONFIRMED 0x698
    uint32_t field130;                  // +0x130
    uint32_t field134;                  // +0x134 CONFIRMED id
    uint8_t reserved138[0x44];           // +0x138..0x17C
    float field17C;                     // +0x17C CONFIRMED
    uint32_t field180;                  // +0x180
    uint32_t field184;                  // +0x184 CONFIRMED 0x69A
    uint32_t field188;                  // +0x188
    uint32_t field18C;                  // +0x18C CONFIRMED id
    uint8_t reserved190[0x44];           // +0x190..0x1D4
    float field1D4;                     // +0x1D4 CONFIRMED
    uint32_t field1D8;                  // +0x1D8
    uint32_t field1DC;                  // +0x1DC CONFIRMED 0x69B
    uint32_t field1E0;                  // +0x1E0
    uint32_t field1E4;                  // +0x1E4 CONFIRMED id
    uint8_t reserved1E8[0x44];           // +0x1E8..0x22C
    float field22C;                     // +0x22C CONFIRMED
    uint32_t field230;                  // +0x230
    uint32_t field234;                  // +0x234 CONFIRMED 0x699
    uint32_t field238;                  // +0x238
    uint32_t field23C;                  // +0x23C CONFIRMED id
};
void InitCarSoundSlots(clCarSoundManagerInitView *manager); // 0x00730670, this in ESI

// Sound group source object (0x008DB210): table pointer at +0x70.
struct SoundGroupSource {
    uint8_t reserved00[0x70];           // +0x00..0x70
    uint32_t field70;                   // +0x70 CONFIRMED descriptor table
};

// Decoded sound group descriptor written by 0x008DB210.
struct GroupDescriptor {
    uint32_t field00;                   // +0x00 CONFIRMED sub-block pointer
    uint32_t field04;                   // +0x04 CONFIRMED entry index
    uint32_t field08;                   // +0x08 CONFIRMED fixed size 0x38
    uint32_t field0C;                   // +0x0C CONFIRMED
    uint32_t field10;                   // +0x10 CONFIRMED
    uint32_t field14;                   // +0x14 CONFIRMED
    uint32_t field18;                   // +0x18 CONFIRMED
    uint32_t field1C;                   // +0x1C CONFIRMED
    uint32_t field20;                   // +0x20 CONFIRMED
    uint32_t field24;                   // +0x24 CONFIRMED
    uint32_t field28;                   // +0x28 CONFIRMED
    uint32_t field2C;                   // +0x2C CONFIRMED
    uint32_t field30;                   // +0x30 CONFIRMED
    uint32_t field34;                   // +0x34 CONFIRMED
    uint8_t field35;                    // +0x35 CONFIRMED boolean
};

// Menu sound dispatch object (0x007A42C0).
struct MenuSoundDispatch {
    uint32_t field00;                   // +0x00
    float field04;                      // +0x04 CONFIRMED fade value (float only)
    uint32_t field08;                   // +0x08 CONFIRMED flag set on reset
    uint8_t reserved0C[0x58];            // +0x0C..0x64
    uint32_t field64;                   // +0x64 CONFIRMED command object pointer
    uint8_t reserved68[0x24];            // +0x68..0x8C
    uint32_t field8C;                   // +0x8C CONFIRMED set to 3 on reset
    uint32_t field90;                   // +0x90 CONFIRMED signed amount
    uint8_t reserved94[0x2C];            // +0x94..0xC0
    uint32_t fieldC0;                   // +0xC0 CONFIRMED cleared on reset
    uint8_t reservedC4[0x8];             // +0xC4..0xCC
    uint8_t fieldCC;                    // +0xCC CONFIRMED one-shot flag
    uint8_t padCD[3];                   // +0xCD..0xD0
    uint32_t fieldD0;                   // +0xD0
    uint32_t fieldD4;                   // +0xD4 CONFIRMED accumulated amount
};
void MenuSoundDispatchUpdate(MenuSoundDispatch *self); // 0x007A42C0, this in ECX/EDI

} // namespace mkdx
