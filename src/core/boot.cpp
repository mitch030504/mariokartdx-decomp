// boot.cpp - see include/mkdx/core/boot.h.
//
// Group boot of the B09-core partition: IO state predicates, the sequence
// gate and the board task callback.
#include "mkdx/core/boot.h"
#include "mkdx/core/SystemImpl.h"
namespace mkdx {
u8 g_ioFlag;
u32 g_ioState;
void *g_bootObject;
void *g_renderContext;
void *g_sequenceManager;
// ---------------------------------------------------------------------------
// Continuation: boot dispatch, bucket list and state update.
// ---------------------------------------------------------------------------
void *g_bootHookTable;
void *g_bootHook;
u32 g_bootModuleBase;
void *g_bootContext;
void (*g_releaseHook)(u32, u32);
void (*g_releaseHook2)(u32);
long long (*g_clockRead)(u32);
void *g_renderOwner;
void *g_renderClockOwner;
void *g_itemManager;
void *g_taskBase;
u8 g_offlineMode;
u32 g_logFlags;
void *g_logObject;
void *g_bootRecord;
void *g_sceneManager;
// Bit scan reverse written as the lift's mask loop (0x1F down to the highest
// set bit); 0 for a zero value.
static u32 HighestSetBit(u32 value)
{
    u32 isolated = (0u - value) & value;                // lowest set bit
    if (isolated == 0)
        return 0;
    u32 mask = 0x80000000u;
    u32 bit = 0x1F;
    while ((isolated & mask) == 0) {
        mask >>= 1;
        --bit;
    }
    return bit;
}
// x86 shift count is masked to five bits; kept explicit so the C++ shift is
// defined for count 32.
static u32 ShiftOne(u32 count)
{
    return 1u << (count & 31);
}
void *g_errorQueue;
void *g_committedScene;
void *(*g_localtime)(const void *time);
void *g_sequenceState;
// 0x008ED540 - if a boot hook is installed, tail-jump to it; otherwise
// release the module base through [0x009431C0], forward the two stack
// arguments to 0x008D5D90 (ctx in ECX, arg1 in EDX, arg2 in ESI) and release
// again through [0x00943180].
// @lift 008ED540
// @branches 3
// @indirect 2
u32 DispatchBootHook(u32 a, u32 b)
{
    if (g_bootHookTable != 0)                            // [0x00EAFAD0]
        return ((u32 (*)())g_bootHookTable)();           // tail jmp
    if (g_bootModuleBase != 0)                           // [0x00EABACC]
        g_releaseHook(g_bootModuleBase, 0xFFFFFFFFu);   // [0x009431C0]
    u32 result = AllocateBootBlock((BootListOwner *)g_bootContext, a, b);    // [0x00EAFA1C], 0x008D5D90
    if (g_bootModuleBase != 0)
        g_releaseHook2(g_bootModuleBase);               // [0x00943180]
    return result;
}
// 0x008ED5A0 - same protocol as 0x008ED540 but through [0x00EAFACC] and with
// one stack argument (arg1 in EAX for the 0x008D5D90 call).
// @lift 008ED5A0
// @branches 3
// @indirect 3
u32 DispatchBootHook2(u32 a)
{
    if (g_bootHook != 0) {                              // [0x00EAFACC]
        // the argument is passed on the stack and in ECX
        return ((u32 (*)(u32))g_bootHook)(a);
    }
    if (g_bootModuleBase != 0)
        g_releaseHook(g_bootModuleBase, 0xFFFFFFFFu);   // [0x009431C0]
    u32 result = AllocateBootBlock((BootListOwner *)g_bootContext, a, 0);    // [0x00EAFA1C], 0x008D5D90
    if (g_bootModuleBase != 0)
        g_releaseHook2(g_bootModuleBase);               // [0x00943180]
    return result;
}
// 0x008D59F0 - two-level bit bucket: rounds the value up to a multiple of 32,
// finds the highest set bit, derives the coarse bucket (bit - 5), rounds the
// value down to that bucket's granularity, recomputes the bit and writes
// (bit - 5, (value >> (bit - 5)) & 0x1F). Returns the rounded value (EAX at
// exit). Value arrives in EAX, the two out pointers on the stack; no
// prologue, ret.
// @lift 008D59F0
// @branches 6
// @indirect 0
u32 BitBucket(u32 value, u32 *bucketOut, u32 *indexOut)
{
    u32 x = (value + 0x1F) & 0xFFFFFFE0u;
    u32 bit;
    if (x == 0) {
        bit = 0;
    } else {
        u32 mask = 0x80000000u;
        bit = 0x1F;
        while ((x & mask) == 0) {
            mask >>= 1;
            --bit;
        }
    }
    u32 shift = (bit - 5) & 0x1F;
    u32 low = (1u << shift) - 1;
    u32 rounded = (x + low) & ~low;
    if (rounded == 0) {
        bit = 0;
    } else {
        u32 mask = 0x80000000u;
        bit = 0x1F;
        while ((rounded & mask) == 0) {
            mask >>= 1;
            --bit;
        }
    }
    u32 bucket = bit - 5;
    *bucketOut = bucket;
    *indexOut = (rounded >> (bucket & 0x1F)) & 0x1F;
    return rounded;
}
// 0x008D5B10 - links the node into the owner's bucket list: computes the
// two-level bucket of node->+0x14, takes the slot at owner+0x0C +
// (bucket*32+index)*4, sets the node's +0x0C back link and +0x10 (cleared),
// relinks the forward chain, sets the owner's bucket bitmap (+0xD8C) and
// per-bucket mask (+0xD90), marks the node (+0x18) and accounts its size
// (+0x14) in owner+0x08. this in ESI, owner in EDI.
// @lift 008D5B10
// @this esi
// @class BootNode
// @branches 4
// @indirect 0
void LinkBootNode(BootNode *node, BootListOwner *owner)
{
    u32 x = node->field14;                               // +0x14
    u32 bit;
    if (x == 0) {
        bit = 0;
    } else {
        u32 mask = 0x80000000u;
        bit = 0x1F;
        while ((x & mask) == 0) {
            mask >>= 1;
            --bit;
        }
    }
    u32 bucket = bit - 5;
    u32 index = (x >> (bucket & 0x1F)) & 0x1F;
    node->field10 = 0;                                   // +0x10
    u32 slot = bucket * 32 + index;
    BootNode *head = (BootNode *)owner->slots0C[slot];   // owner +0x0C
    node->field0C = (u32)head;                           // +0x0C
    if (head != nullptr)
        head->field10 = (u32)node;                       // +0x10
    owner->slots0C[slot] = (u32)node;
    owner->bucketBitmap |= 1u << (bucket & 0x1F);        // +0xD8C
    owner->bucketsD90[bucket] |= 1u << (index & 0x1F);   // +0xD90
    owner->totalSize08 += node->field14;                 // +0x08, +0x14
    node->field18 = 1;                                   // +0x18
}
// 0x004684B0 - reads the 64-bit clock ([0x009433AC]), subtracts the saved pair
// at +0xDC0/+0xDC4, takes the absolute value and returns true when it is at
// least 0x1EC30 ticks (or its high word is positive). The high word is also
// written into the caller's stack slot at [esp+0xC] (kept as a local here).
// this arrives in EAX.
// @lift 004684B0
// @this eax
// @class BootObject
// @branches 4
// @indirect 1
bool CheckElapsed(BootObject *self)
{
    if (self->fieldDB0 == 0)                             // +0xDB0
        return false;
    long long now = g_clockRead(0);                      // [0x009433AC]
    u32 lo = (u32)now - self->fieldDC0;                  // +0xDC0
    u32 hi = (u32)(now >> 32) - self->fieldDC4 - (lo > (u32)now ? 1 : 0);  // +0xDC4
    if ((s32)hi < 0) {                                   // cdq / xor negate
        lo = ~lo + 1;
        hi = ~hi + ((lo == 0) ? 1 : 0);
    }
    u32 hiOut = hi;                                     // [esp+0xC] in the lift
    (void)hiOut;
    if ((s32)hi < 0)
        return false;
    if ((s32)hi > 0)
        return true;
    return lo >= 0x1EC30;
}
// 0x004646C0 - per-frame boot state update of the 0x00A65xxx object: promotes
// the +0xDB0 flag when the render owner's +0xCDC byte is set, and when +0xDAE
// is clear runs the boot chain (0x00465BC0, 0x00466FC0, 0x004675D0,
// 0x004676E0, 0x00467750, 0x00467A00, 0x00467B30) and the render readiness
// checks before incrementing the +0xD9C counter. this arrives in EAX.
// @lift 004646C0
// @this edi   (edi = eax at entry)
// @class BootObject
// @branches 8
// @indirect 0
// @delegated 0xCDC
void UpdateBootObject(BootObject *self)
{
    if (g_renderOwner != 0) {                            // [0x00EC2A04]
        void *owner = *(void **)g_renderOwner;
        if (*(u8 *)((u8 *)owner + 0xCDC) != 0)
            self->fieldDB0 = 1;                         // +0xDB0
    }
    if (self->fieldDAE == 0) {                           // +0xDAE
        Sub465BC0(self);                                // 0x00465BC0
        Sub466FC0(self);                                // 0x00466FC0
        Sub4675D0(self);                                // 0x004675D0
        Sub4676E0(self);                                // 0x004676E0
        Sub467750();                                    // 0x00467750
        Sub467A00(self);                                // 0x00467A00
        Sub467B30(self);                                // 0x00467B30
        if (g_rendererImpl != nullptr && ((u8 *)g_rendererImpl)[0x35] != 0) {  // [0x00EC29C8]
            bool blocked = false;
            if (g_renderOwner != 0) {                    // [0x00EC2A04]
                void *owner = *(void **)g_renderOwner;
                blocked = *(u8 *)((u8 *)owner + 0xCDC) != 0;
            }
            if (!blocked && Sub802B80() && SequenceReady()) {  // 0x00802B80, 0x00464690
                self->fieldDBC = 0;                     // +0xDBC
                self->fieldDB0 = 1;                     // +0xDB0
            }
        }
        ++self->fieldD9C;                               // +0xD9C
    }
}
// 0x00468430 - window predicate on the 64-bit clock: while the clock is
// before the deadline pair at [0x00EC2A00]+0x38/+0x3C it returns true, and
// otherwise it reports whether the delta to the saved pair at +0xDC0/+0xDC4
// reaches 0x1FA40 ticks. The high word of the delta is written to [ebp-4]
// (kept as a local here). this arrives in EAX.
// @lift 00468430
// @this edi   (edi = eax at entry)
// @class BootObject
// @branches 7
// @indirect 2
// @delegated 0x38, 0x3C
bool BootObject::CheckWindow()
{
    long long now = g_clockRead(0);                      // [0x009433AC]
    u32 lo = (u32)now;
    u32 hi = (u32)(now >> 32);
    void *owner = g_renderClockOwner;                    // [0x00EC2A00]
    if (owner != nullptr) {
        u32 deadlineHi = *(u32 *)((u8 *)owner + 0x3C);   // +0x3C
        u32 deadlineLo = *(u32 *)((u8 *)owner + 0x38);   // +0x38
        if ((s32)hi > (s32)deadlineHi)
            goto elapsed;
        if ((s32)hi < (s32)deadlineHi)
            return true;
        if (lo >= deadlineLo)
            goto elapsed;
        return true;
    }
elapsed:
    {
        u32 savedLo = fieldDC0;                          // +0xDC0
        u32 savedHi = fieldDC4;                          // +0xDC4
        long long now2 = g_clockRead(0);
        u32 dlo = (u32)now2 - savedLo;
        u32 dhi = (u32)(now2 >> 32) - savedHi - (dlo > (u32)now2 ? 1 : 0);
        if ((s32)dhi < 0) {                              // cdq / xor negate
            dlo = ~dlo + 1;
            dhi = ~dhi + ((dlo == 0) ? 1 : 0);
        }
        u32 hiOut = dhi;                                // [ebp-4] in the lift
        (void)hiOut;
        if ((s32)dhi < 0)
            return false;
        if ((s32)dhi > 0)
            return true;
        return dlo >= 0x1FA40;
    }
}
// 0x004647A0 - per-frame sequence window update: clamps [0x00A7AF18] to
// 0..3, derives a 0x15180-scaled window, promotes +0xDB1 when the clock owner
// says so or when the saved clock delta reaches the window, and returns
// whether +0xDB1 is set. this = [ebp+8], ret 4.
// @lift 004647A0
// @this edi   (edi = [ebp+8])
// @class BootObject
// @branches 6
// @extra 0xDB1
// @indirect 1
bool BootObject::UpdateSequenceWindow()
{
    u32 n = *(u32 *)0x00A7AF18;                          // [0x00A7AF18]
    if ((s32)n > 3)
        n = 3;
    else if ((s32)n < 0)
        n = 0;
    u32 window = n * 5 + 0x15180;                        // seconds of the day
    void *owner = g_renderClockOwner;                    // [0x00EC2A00]
    if (*(u8 *)((u8 *)owner + 0x60) != 0)                 // +0x60
        fieldDB1 = 1;  // +0xDB1
    u32 savedLo = *(u32 *)((u8 *)owner + 0x58);          // +0x58
    u32 savedHi = *(u32 *)((u8 *)owner + 0x5C);          // +0x5C
    long long now = g_clockRead(0);                      // [0x009433AC]
    u32 dlo = (u32)now - savedLo;
    u32 dhi = (u32)(now >> 32) - savedHi - (dlo > (u32)now ? 1 : 0);
    if ((s32)dhi < 0) {
        dlo = ~dlo + 1;
        dhi = ~dhi + ((dlo == 0) ? 1 : 0);
    }
    bool large = ((s32)dhi > 0) || ((s32)dhi == 0 && dlo >= window);
    if (large)
        fieldDB1 = 1;  // +0xDB1
    return fieldDB1 != 0;                               // +0xDB1
}
// 0x0046A2E0 - SEH-wrapped message builder. It constructs a wide
// ostringstream on the stack (0x0046A5D0, the basic_ios vtable init),
// inserts the C string at *text (0x0046B0A0), hands the stream to a method of
// the object in ESI (0x0046A670, this in ECX, stream in EAX), re-inits the
// stream vtable (0x0046A4D0) and returns the object in EAX. The fs:[0]
// registration, the -1 state scope and the security-cookie xor are MSVC SEH
// scaffolding and are not reconstructed. The stack argument at [ebp+8] is
// unused; text comes at [ebp+0xC]. The exact stream lifecycle roles are
// LIKELY (the vtable names come from the symbol map).
// @lift 0046A2E0
// @this esi
// @branches 0
// @indirect 0
u32 FormatWideMessage(void *self, u32 *text)
{
    u8 stream[0x94];                                   // wide ostringstream
    StreamIosInit(stream);                             // 0x0046A5D0
    StreamInsertCStr(stream, (const char *)*text);      // 0x0046B0A0
    NetworkHelper(self, stream);                       // 0x0046A670
    OStringStreamInit(stream);                         // 0x0046A4D0
    return (u32)self;                                  // eax = esi
}
// 0x00762590 - boot notice gate (symbol map: boot_notice_gate_a, hooked by
// ES3_SKIP_NOTICE). It initialises a 0x44-byte notice block (0x0075F540) and
// applies it (0x00849910 with ECX = 0x1C8, EDX = 0x300 and four 1.0f floats on
// the stack), then decides the next sequence request of the DataStay state:
// an active download entry ([clItemManager+0x5C9]) or task mode 3 holds the
// sequence; offline mode 1 requests Title (5), otherwise Notice (2) or Logo
// (3) depending on the byte at [render+0x198]. Request = [sequence+0x40].
// ESI is loaded from [0x00EAF4A4] and never used in the body.
// @lift 00762590
// @branches 3
// @indirect 0
void BootNoticeGate()
{
    u32 notice[0x10];                                  // 0x40-byte notice block
    NoticeInit(notice, 0x009B0F98, 0x009F5458);        // 0x0075F540 (out in EDX)
    NoticeApply(notice, 0, 1.0f, 1.0f, 1.0f, 1.0f);     // 0x00849910 (ECX 0x1C8, EDX 0x300)
    if (((ItemManagerMirror *)g_itemManager)->downloadActive != 0)  // +0x5C9
        return;
    if (((TaskBaseMirror *)g_taskBase)->mode == 3)                  // +0x1C
        return;
    SequenceManagerMirror *seq = (SequenceManagerMirror *)g_sequenceManager;  // [0xEAEE58]
    if (g_offlineMode != 1) {                           // [0xEAD0D0]
        seq->pending = 5;                              // +0x40
        return;
    }
    u32 flag = (((u8 *)g_renderGlobal)[0x198] != 0) ? 1u : 0u;  // [0xEC2A08]+0x198
    seq->pending = flag * 2 + 2;                        // +0x40
    CookieCheck(0);                                    // 0x008C68A1 /GS epilogue
}
// 0x007B8240 - boot record clear. Lazily initialises the log (flag bit 0 at
// [0xEC3858], object at [0xEC3860], exit handler 0x00942600), emits the log
// line, then resets the request state: if the request (+0x40) is not 6/5/1 it
// becomes 5 with code 0xE at +0x4C and the object at [this+0x5C]+0x58 is
// notified through vtable +0x14; the big global record at [0xEC3738] has two
// ranges zeroed and its timer fields reset; the whole-scene dispatcher at
// [0xEAEE6C] -> +0x14 -> +0x450 is notified and its two words cleared. The
// tail writes 0x15 to +0x130 and clears +0x184 / +0x17E. this arrives in EDI.
// @lift 007B8240
// @this edi
// @class BootRecord
// @branches 8
// @indirect 2
void BootRecord::Clear()
{
    if ((g_logFlags & 1) == 0) {                        // [0xEC3858]
        g_logFlags |= 1;
        g_logObject = nullptr;                         // [0xEC3860]
        RegisterExitHandler((void *)0x00942600);       // 0x008C6AED
    }
    LogEmit(g_logObject, 3, (void *)0x009FC4EC, 0x13);  // 0x00868D60 (this in ESI)
    u32 state = request;                               // +0x40
    if (state != 6 && state != 5 && state != 1) {
        field4C = 0xE;  // +0x4C
        request = 5;                                   // +0x40
        if (flag59 != 0) {                             // +0x59
            BootDispatchable *d = *(BootDispatchable **)(field5C + 0x58);  // +0x5C
            flag59 = 0;
            d->Notify(2, 0x5C76F347);                   // vtable +0x14
        }
    }
    u8 *record = (u8 *)g_bootRecord;                    // [0xEC3738]
    Memset(record + 0x20, 0, 0xD0);                     // 0x008C6F7E
    Memset(record + 0x10C, 0, 0x64);
    *(u32 *)(record + 0x10) = 0;
    *(u32 *)(record + 0x14) = 0;
    if (*(s32 *)(record + 0xFC) < 2)
        *(u32 *)(record + 0xF0) = 0xA;
    WholeSceneMirror *scene = (WholeSceneMirror *)((SceneManagerMirror *)g_sceneManager)->wholeScene;  // [0xEAEE6C] + 0x14
    if (scene != nullptr && scene->field482 != 0) {     // +0x482
        BootDispatchable *d = (BootDispatchable *)scene->dispatcher;  // +0x450
        d->Notify(2, 0x7EAE8651);                       // vtable +0x14
        scene->field480 = 0;                           // +0x480 (word)
        scene->field482 = 0;                           // +0x482 (byte)
    }
    field130 = 0x15;  // +0x130
    field184 = 0;  // +0x184
    field17E = 0;  // +0x17E
}
// 0x008D5890 - splits the head block of the owner's free list to hand out
// `size` bytes. With fromStart == 0 the allocation is carved from the tail:
// a header is built at node + size + 0x20, the old header is copied there and
// the head block shrinks. With fromStart != 0 the header is copied to the tail
// and the returned block is the head itself; the neighbour links, the bucket
// tail at owner+0xE00 and the size at +0x14 are updated in both cases.
// out arrives in EAX, size in EDX, owner/node/flag on the stack (ret 0xC).
// @lift 008D5890
// @this none
// @branches 4
// @indirect 0
void SplitBootBlock(BootListOwner *owner, u32 *out, u32 size, u32 fromStart)
{
    BootNode *node = (BootNode *)owner->head;           // +0x00
    u32 saved04 = node->field04;                        // +0x04
    if (fromStart == 0) {
        // carve from the tail: the new header sits after the block
        BootNode *tail = (BootNode *)((u8 *)node - size + node->field14);  // +0x14
        tail->field04 = saved04;                        // +0x04
        u32 next = tail->field04;
        *out = (u32)tail;
        if (next != 0)
            ((BootNode *)next)->field08 = (u32)tail;    // +0x08
        tail->field08 = (u32)node;                      // +0x08
        tail->field0C = 0;                              // +0x0C
        tail->field10 = 0;                              // +0x10
        tail->field14 = size;                          // +0x14
        tail->field18 = 0;                              // +0x18
        node->field04 = (u32)tail;                      // +0x04
        node->field14 -= size + 0x20;                   // +0x14
        return;
    }
    // carve from the head: copy the header to the tail, return the head
    BootNode *tail = (BootNode *)((u8 *)node + size + 0x20);
    tail->field00 = node->field00;                      // +0x00
    tail->field04 = saved04;                            // +0x04
    tail->field08 = node->field08;                      // +0x08
    tail->field0C = node->field0C;                      // +0x0C
    tail->field10 = node->field10;                      // +0x10
    tail->field14 = node->field14;                      // +0x14
    tail->field18 = node->field18;                      // +0x18
    tail->field1C = node->field1C;                      // +0x1C
    *out = (u32)node;
    owner->head = (u32)tail;                            // +0x00
    node->field04 = (u32)tail;                          // +0x04
    u32 next = tail->field08;                           // +0x08
    node->field08 = next;                              // +0x08
    if (next == 0) {
        owner->fieldE00 = (u32)node;                    // +0xE00
    } else {
        ((BootNode *)next)->field04 = (u32)node;        // +0x04
    }
    node->field0C = 0;                                  // +0x0C
    node->field10 = 0;                                  // +0x10
    node->field14 = size;                              // +0x14
    node->field18 = 0;                                  // +0x18
    tail->field08 = (u32)node;                          // +0x08
    tail->field14 -= size + 0x20;                       // +0x14
    u32 prev = tail->field04;                           // +0x04
    if (prev != 0)
        ((BootNode *)prev)->field08 = (u32)tail;        // +0x08
}
// 0x008D5C90 - finds a free block of the rounded `size`. The two-level bucket
// of the size is computed by 0x008D59F0 (out pointer gets its rounded value),
// then the owner's bucket bitmap (+0xD8C) and masks (+0xD90) are scanned from
// (bucket,index), wrapping once to the next marked bucket, and the found node
// is unlinked through 0x008D5A60 and returned. Returns 0 when nothing is
// marked. owner/size/out arrive on the stack (ret 0xC).
// @lift 008D5C90
// @this none
// @branches 11
// @indirect 0
u32 FindBootBlock(BootListOwner *owner, u32 size, u32 *sizeOut)
{
    u32 bucket, index;
    u32 rounded = BitBucket(size, &bucket, &index);     // 0x008D59F0
    *sizeOut = rounded;
    u32 bitmap = owner->bucketBitmap;                   // +0xD8C
    u32 tries = 0;
    for (;;) {
        u32 mask = owner->bucketsD90[bucket];           // +0xD90
        if ((bitmap & ShiftOne(bucket)) != 0 &&
            (mask & ShiftOne(index)) != 0)
            break;                                     // marked at (bucket,index)
        mask &= ~(ShiftOne(index) - 1);
        if (mask != 0) {
            index = HighestSetBit(mask);
            break;
        }
        u32 rest = bitmap & ~(ShiftOne(bucket + 1) - 1);
        if (rest == 0)
            return 0;
        bucket = HighestSetBit(rest);
        index = 0;
        if (++tries >= 2)
            return 0;
    }
    BootNode *node = (BootNode *)owner->slots0C[bucket * 32 + index];  // +0x0C
    UnlinkBootNode(node, owner);                       // 0x008D5A60
    return (u32)node;
}
// 0x008D5D90 - allocates `size` bytes aligned to `align` from the owner's
// block pool. The size is rounded to 32 (then to the alignment), a block is
// taken by 0x008D5C90, the payload at node+0x20 is aligned by carving a
// padding block off the head (0x008D5890 with flag 1) or handing the whole
// block back and retrying with a bigger request (0x008D5B10 + 0x008D5C90),
// the excess tail is split off (0x008D5890 with flag 0) and relinked, and the
// node is marked in-use (+0x18 = 2, +0x10/+0x0C cleared). A misaligned result
// is reported through the debug print at [0x009434C8] ("unko %p %d" at
// 0x009480EC). Returns node+0x20 or 0. owner in ECX, size in EAX, align at
// [ebp+8] (ret 4); @this records the block node held in ESI.
// @lift 008D5D90
// @this esi
// @class BootNode
// @branches 15
// @indirect 1
// @extra 0x08
u32 AllocateBootBlock(BootListOwner *owner, u32 size, u32 align)
{
    if (size == 0)
        return 0;
    if (size >= 0xFFFFFFDE)
        return 0;
    size = (size + 0x1F) & 0xFFFFFFE0u;
    if (align > 0x20)
        size = (size + align - 1) / align * align;
    u32 base = 0;                                      // [esp+0x10]
    u32 scratch = 0;                                   // [esp+0x14]: rounded size, then split node
    BootNode *node = (BootNode *)FindBootBlock(owner, size, &scratch);  // 0x008D5C90
    BootNode *nodeSlot = node;                          // [esp+0xC]
    if (node == 0)
        return 0;
    for (;;) {
        if (base == 0)
            base = scratch;
        u32 data = (u32)node + 0x20;
        if (align <= 0x20)
            break;
        u32 rem = data % align;
        if (rem == 0)
            break;
        u32 padding = (data + align - 1) / align * align - data;
        if (padding < 0x40)
            padding = (data + align + 0x3F) / align * align - data;
        u32 needed = padding + base;
        if (needed > node->field14) {                   // +0x14
            LinkBootNode(node, owner);                 // 0x008D5B10
            node = (BootNode *)FindBootBlock(owner, scratch + align, &scratch);  // 0x008D5C90
            if (node != 0)
                continue;
            return 0;
        }
        // the block fits: carve the padding off the head
        SplitBootBlock(owner, &scratch, padding - 0x20, 1);  // 0x008D5890
        BootNode *split = (BootNode *)scratch;
        if (split->field14 != 0) {                      // +0x14
            LinkBootNode(split, owner);                // 0x008D5B10
        } else {
            RelinkBootNode((BootNode *)split->field08, split);  // +0x08, 0x008D57B0
        }
        node = nodeSlot;                               // reloaded from [esp+0xC]
        goto after;
    }
    {
after:
        u32 capacity = node->field14;                   // +0x14
        if (capacity >= base && capacity - base >= 0x40) {
            SplitBootBlock(owner, &scratch, capacity - base - 0x20, 0);  // 0x008D5890
            LinkBootNode((BootNode *)scratch, owner);   // 0x008D5B10
            node = nodeSlot;                           // reloaded from [esp+0xC]
        }
    }
    node->field18 = 2;                                 // +0x18
    node->field10 = 0;                                 // +0x10
    node->field0C = 0;                                 // +0x0C
    u32 data = (u32)node + 0x20;
    if (align > 0 && data % align != 0)
        g_debugPrint("unko %p %d", (void *)data, align);  // [0x009434C8]
    return data;
}
// 0x008026F0 - constructor of the 0x1644-byte BootContent object. It clears
// the 0x60-byte head, sets the sentinels (-1 at +0x44 and +0x13E4), sets the
// four field words, initialises the twelve 0x1C-byte blocks at +0x1420
// (each: byte 0, dword +0x10 = 0, dword +0x14 = 0xF), zeroes the tail and the
// two 0x24-byte ranges at +0x1620, then reads the clock (0x00854810 /
// 0x00854600) and stores the day-of-month field at +0x44. The fs:[0] frame
// and cookie xor are MSVC SEH scaffolding and are not reconstructed.
// @lift 008026F0
// @this edi   (this arrives at [ebp+8] and is held in EDI; ret 4)
// @class BootContent
// @branches 0
// @indirect 0
// @extra 0x00, 0x13E4
void BootContent::Initialize()
{
    field44 = 0xFFFFFFFFu;  // +0x44
    field0 = 0;  // +0x0
    field4 = 0;  // +0x4
    field30 = 0;  // +0x30
    field34 = 0;  // +0x34
    field38 = 0;  // +0x38
    field3C = 0;  // +0x3C
    field40 = 0;  // +0x40
    field4C = 0;  // +0x4C
    field50 = 0;  // +0x50
    field54 = 0;  // +0x54
    field58 = 0;  // +0x58
    field5C = 0;  // +0x5C
    field5E = 0;  // +0x5E
    field13E4 = 0xFFFFFFFFu;  // +0x13E4
    SetObjectField4((u8 *)this + 0x60, 0x1571);       // 0x00738F00
    Memset((u8 *)this + 0x13E8, 0, 0x38);          // 0x008C6F7E
    block0_14 = 0xF;                     // +0x1434
    block0_10 = 0;                       // +0x1430
    block0_00 = 0;                       // +0x1420
    block1_14 = 0xF;                     // +0x1450
    block1_10 = 0;                       // +0x144C
    block1_00 = 0;                       // +0x143C
    block2_14 = 0xF;                     // +0x146C
    block2_10 = 0;                       // +0x1468
    block2_00 = 0;                       // +0x1458
    block3_14 = 0xF;                     // +0x1488
    block3_10 = 0;                       // +0x1484
    block3_00 = 0;                       // +0x1474
    block4_14 = 0xF;                     // +0x14A4
    block4_10 = 0;                       // +0x14A0
    block4_00 = 0;                       // +0x1490
    block5_14 = 0xF;                     // +0x14C0
    block5_10 = 0;                       // +0x14BC
    block5_00 = 0;                       // +0x14AC
    block6_14 = 0xF;                     // +0x14DC
    block6_10 = 0;                       // +0x14D8
    block6_00 = 0;                       // +0x14C8
    block7_14 = 0xF;                     // +0x14F8
    block7_10 = 0;                       // +0x14F4
    block7_00 = 0;                       // +0x14E4
    block8_14 = 0xF;                     // +0x1514
    block8_10 = 0;                       // +0x1510
    block8_00 = 0;                       // +0x1500
    block9_14 = 0xF;                     // +0x1530
    block9_10 = 0;                       // +0x152C
    block9_00 = 0;                       // +0x151C
    block10_14 = 0xF;                     // +0x154C
    block10_10 = 0;                       // +0x1548
    block10_00 = 0;                       // +0x1538
    block11_14 = 0xF;                     // +0x1568
    block11_10 = 0;                       // +0x1564
    block11_00 = 0;                       // +0x1554
    field1570 = 0;  // +0x1570
    field157C = 0;  // +0x157C
    field15AC = 0;  // +0x15AC
    field1620 = 0;  // +0x1620
    AuthResultMessageId(g_amcusService);           // [0x00EC29FC], 0x004018A0
    field1624 = 0;  // +0x1624
    field1628 = 0;  // +0x1628
    field162C = 0;  // +0x162C
    field1630 = 0;  // +0x1630
    field1634 = 0;  // +0x1634
    field1638 = 0;  // +0x1638
    field163C = 0;  // +0x163C
    field1640 = 0;  // +0x1640
    GuestTm now;
    u8 clockState[0x0C];
    ClockRead(clockState, &now, 0);                // 0x00854810
    ClockNormalize();                              // 0x00854600
    field44 = now.mday;  // +0x44
    field8 = 0;  // +0x8
    fieldC = 0;  // +0xC
    field10 = 0;  // +0x10
    field14 = 0;  // +0x14
    field18 = 0;  // +0x18
    field1C = 0;  // +0x1C
    field20 = 0;  // +0x20
    field24 = 0;  // +0x24
    field28 = 0;  // +0x28
    field2C = 0;  // +0x2C
}
// 0x006043A0 - clock validator. It fills a calendar record through the CRT
// (0x00854810, this in ECX with the record and a zero flag on the stack) and
// normalises it (0x00854600), then marks it invalid when: the year is outside
// 2013..2037, the year is 2038 with a positive isdst, the month is outside
// 0..11, the day outside 1..31, the hour is negative or the month (sic - the
// second compare really uses the month) is above 23, the minute or the second
// outside 0..59. On an invalid record it queues E-code 0x0C and resets the
// clock to 2013-01-01 00:00:00 (0x008544C0 then 0x00854890). The receiver of
// 0x00854810 is a 0xC-byte stack local whose role is not established; the
// calendar record overlaps it in the reset path, as in the lift.
// @lift 006043A0
// @branches 15
// @indirect 0
void ClockValidator()
{
    u8 clockState[0x0C];
    GuestTm now;
    ClockRead(clockState, &now, 0);                     // 0x00854810
    ClockNormalize();                                  // 0x00854600
    bool bad = false;
    s32 year = now.year + 0x76C;                        // +0x14
    if (year < 0x7DD || year > 0x7F5)
        bad = true;
    if (year == 0x7F6 && now.yday > 0)                  // +0x1C (read as isdst slot +0x1C)
        bad = true;
    if (now.mon < 0 || now.mon > 0xB)                    // +0x10
        bad = true;
    if (now.mday < 1 || now.mday > 0x1F)                 // +0x0C
        bad = true;
    if (now.hour < 0 || now.mon > 0x17)                  // +0x08, +0x10 (month compared again)
        bad = true;
    if (now.min < 0 || now.min > 0x3B)                   // +0x04
        bad = true;
    if (now.sec < 0 || now.sec > 0x3B)                   // +0x00
        bad = true;
    if (bad) {
        ErrorQueueEmit((ErrorQueue *)g_errorQueue, 0xC);  // 0x006095C0 (this in ECX)
        u8 date[0x1C];
        ClockTimeArithmetic(date, 0x7DD, 1, 1, 0, 0);   // 0x008544C0 (out in EDI, year in EAX)
        ClockSetLocalTime(date);                        // 0x00854890
    }
}
// 0x006095C0 - E-code queue. Suppresses code 0x39 while the render owner is
// present and its byte +0xCDC is set; returns true (already queued) when the
// code is in the five-entry recent ring at +0x3C; otherwise, unless the render
// global's +0x1A1 is set, the committed scene is in phase 4 or the code's
// 12-byte table entry at 0x00998470 is not 1, it packs { code, year+1900,
// month+1, day, hour, minute, 64-bit time, zero byte } and hands the record to
// 0x006000D0 / 0x005FD3A0; finally it advances the cursor at +0x38 modulo 5
// and stores the code. this arrives in EDI, the code in EBX.
// @lift 006095C0
// @this edi
// @class ErrorQueue
// @branches 9
// @indirect 2
// @extra 0x3C
bool ErrorQueue::Emit(u32 code)
{
    RenderGlobalMirror *render = (RenderGlobalMirror *)g_renderGlobal;  // [0xEC2A08]
    if (g_renderOwner != nullptr &&
        *(u8 *)(*(u32 *)g_renderOwner + 0xCDC) != 0 && code == 0x39)
        return false;
    for (u32 i = 0; i < 5; ++i)
        if (recent[i] == code)                           // +0x3C
            return true;
    if (render->flag1A1 == 0 &&                          // +0x1A1
        *(u32 *)((u8 *)g_committedScene + 8) != 4 &&     // [0xEC372C]+8
        *(u8 *)(code * 12 + 0x00998470) == 1) {
        u32 packed[10];
        u32 time[2] = { 0, 0 };                          // the 8-byte local at [esp+8]
        g_clockRead((u32)time);                         // [0x009433AC]
        GuestTm *tm = (GuestTm *)g_localtime(&time[1]);  // [0x009433A0] (lift passes [esp+0xC])
        packed[0] = code;
        packed[1] = tm->year + 0x76C;                    // +0x14
        packed[2] = tm->mon + 1;                         // +0x10
        packed[3] = tm->mday;                            // +0x0C
        packed[4] = tm->hour;                            // +0x08
        packed[5] = tm->min;                             // +0x04
        packed[6] = time[0];
        packed[7] = time[1];
        ((u8 *)packed)[0x20] = 0;
        TimestampRecordInsert(packed, *(u32 *)((u8 *)render->owner190 + 0x3C));  // 0x006000D0
        BookkeepingSave((u8 *)render->owner190 + 0x38);  // 0x005FD3A0
    }
    cursor = (cursor + 1) % 5;                           // +0x38
    recent[cursor] = code;                              // +0x3C
    return true;
}
// 0x004681D0 - boot-object update step (self at [ebp+8] in EBX, arg1 byte at
// [ebp+0xC], arg2 byte at [ebp+0x10], ret 0xC). With arg1 == 0 and arg2 != 0
// it latches the 64-bit clock into +0xDC0/+0xDC4 and builds/releases two
// temporary path strings. With arg1 != 0 it either runs the file-save
// sub-system (string temporaries, 0x008504D0/0x00850650/0x00404710/
// 0x00850560) or - when +0xDB0 is set - checks the window clock
// (0x00468430), enables the log and queues E-code 0x37 when the sequence
// state byte at [0xEC29C8]+3 is set. It finally stores arg1 at +0xDB0,
// clears +0xDBC when arg1 is set and notifies 0x00464670. The exact string
// objects and the file-save state machine are not reconstructed (the
// sub-blocks below keep every call and every field write in order).
// @lift 004681D0
// @this ebx   (self arrives at [ebp+8] and is held in EBX)
// @class BootObject
// @branches 9
// @indirect 2
void BootObject::UpdateStep(u8 arg1, u8 arg2)
{
    if (arg1 == 0) {
        if (arg2 != 0) {
            long long now = g_clockRead(0);             // [0x009433AC]
            fieldDC0 = (u32)now;                        // +0xDC0
            fieldDC4 = (u32)(now >> 32);                // +0xDC4
            // temporary path strings at 0x9B0EEC / 0x9B0C88 and the
            // three-string frame released by 0x00850B00
            u32 string1[8] = { 0 };
            u32 string2[8] = { 0 };
            StringAssign(string1, (const char *)0x009B0EEC, 0xE);  // 0x00404BA0
            StringAssign(string2, (const char *)0x009B0C88, 0xA);  // 0x00404BA0
            u32 triple[3] = { 0, 0, 0xFFFFFFFFu };
            StringTripleDtor(triple);                   // 0x00850B00
        }
        goto common;
    }
    if (fieldDB0 == 0) {                               // +0xDB0
        u32 saveState[0x40] = { 0 };                    // file-save object at [esp+0x54]
        FileSaveInit(saveState);                       // 0x008504D0
        u32 string3[8] = { 0 };
        u32 string4[8] = { 0 };
        StringAssign(string3, (const char *)0x009B0EEC, 0xE);  // 0x00404BA0
        StringAssign(string4, (const char *)0x009B0C88, 0xA);  // 0x00404BA0
        u32 ok = StringResetSmall(string4);            // 0x00850650
        StringDtor(string3);                           // 0x00404710
        StringDtor(string4);                           // 0x00404710
        if (ok == 0) {
            long long now = g_clockRead(0);             // [0x009433AC]
            fieldDC0 = (u32)now;                        // +0xDC0
            fieldDC4 = (u32)(now >> 32);                // +0xDC4
            AssetBootLimitLoad((void *)0x009B0EEC, (void *)0x009B0C88,
                               fieldDC0, 3, 8);         // 0x0071DDF0
        }
        FileSaveFinalize(saveState);                   // 0x00850560
    } else {
        if (g_renderOwner != nullptr &&
            *(u8 *)(*(u32 *)g_renderOwner + 0xCDC) != 0)  // [0x00EC2A04]
            goto done;
        if (!CheckWindow())                            // 0x00468430 (this in EAX)
            goto done;
        LogEnabled((void *)0x009B10F4, 1);              // 0x00830D10
        Sub464670(0x009B1130, 0);                       // 0x00464670
        if (*(u8 *)((u8 *)g_sequenceState + 3) != 0)    // [0x00EC29C8]
            ErrorQueueEmit((ErrorQueue *)g_errorQueue, 0x37);  // 0x006095C0
    }
common:
    fieldDB0 = arg1;                                   // +0xDB0
    if (arg1 != 0)
        fieldDBC = 0;                                  // +0xDBC
    Sub464670(0x009B2208, arg1);                        // 0x00464670
done:
    CookieCheck(0);                                    // 0x008C68A1 /GS epilogue
}
// 0x00405740 - initializes the screenshot/system-config object. It seeds the
// "ScreenShot" name string at +0xC (SSO: size 0, capacity 0xF), a
// 0x550 x 0x300 capture request (LIKELY width/height), then loads two CSV
// files (DefaultConfig.csv, then config.csv) into clCSVObject temporaries
// (vtable 0x00A10210 + a 0x48-byte block). When DefaultConfig.csv loaded, it
// looks up the "Value" column and reads the LAGUAGE_ID cell into +4, then
// releases both temporaries. this arrives on the stack (stdcall, ret 4) and is
// held in EBX. The SEH frame (handler 0x00911033, state byte at [ebp-4]) is
// compiler scaffolding; the temporary destruction it protects is mirrored
// explicitly on the normal path.
// @lift 00405740
// @this ebx
// @class ScreenshotConfig
// @extra 0x00
// @branches 7
// @indirect 3
void ScreenshotConfig::Init()
{
    const u32 csvVtable = 0x00A10210;                   // clCSVObject vftable
    GuestString *name = (GuestString *)((u8 *)this + 0x0C);
    name->buffer[0] = 0;                                // mov byte ptr [ecx], 0
    name->size = 0;                                    // [ecx+0x10]
    name->capacity = 0x0F;                              // [ecx+0x14]
    flags00 = 0x01010101;                               // [ebx]
    languageId04 = 0;                                  // [ebx+4]
    field08 = 0;                                       // [ebx+8]
    StringAssign(name, "ScreenShot", 10);               // 0x00404BA0, [0x99C918]
    field28 = 0x550;                                   // [ebx+0x28]
    field2C = 0x300;                                   // [ebx+0x2C]
    field30 = 1;                                       // [ebx+0x30]
    field34 = 0x01010100;                              // [ebx+0x34]
    field38 = 0;                                       // [ebx+0x38]

    CsvObject defaultCsv;                              // [ebp-0x34]
    defaultCsv.vtable = (void *)csvVtable;
    defaultCsv.block = (CsvBlock *)OperatorNew(0x48);   // 0x00830CA0
    if (defaultCsv.block != nullptr) {
        defaultCsv.block->field18 = 0x0F;               // +0x18
        defaultCsv.block->field14 = 0;                  // +0x14
        defaultCsv.block->field04 = 0;                  // +0x04
        defaultCsv.block->field20 = 0;                  // +0x20
        defaultCsv.block->field24 = 0;                  // +0x24
        defaultCsv.block->field28 = 0;                  // +0x28
    }
    CsvObjectLoad(&defaultCsv, "Data/System/Config/DefaultConfig.csv");  // 0x00833920, [0x99C924]

    CsvObject configCsv;                               // [ebp-0x3C]
    configCsv.vtable = (void *)csvVtable;
    configCsv.block = (CsvBlock *)OperatorNew(0x48);    // 0x00830CA0
    if (configCsv.block != nullptr) {
        configCsv.block->field18 = 0x0F;                // +0x18
        configCsv.block->field14 = 0;                   // +0x14
        configCsv.block->field04 = 0;                   // +0x04
        configCsv.block->field20 = 0;                   // +0x20
        configCsv.block->field24 = 0;                   // +0x24
        configCsv.block->field28 = 0;                   // +0x28
    }
    CsvObjectLoad(&configCsv, "Data/System/Config/config.csv");  // 0x00833920, [0x99C94C]

    if (defaultCsv.block->flag00 != 0) {                // cmp byte ptr [eax], 0
        GuestString key;                               // [ebp-0x2C]
        key.buffer[0] = 0;
        key.size = 0;
        key.capacity = 0x0F;
        StringAssign(&key, "Value", 5);                 // 0x00404BA0, [0x99C96C]
        s32 column = CsvColumnIndex(&defaultCsv, &key); // 0x008342B0 (ECX = &key, stack = &defaultCsv)
        if (key.capacity >= 0x10) {                     // cmp [ebp-0x18], 0x10
            --g_liveBlockCount;                        // [0xEAF02C]
            g_free(key.buffer);                        // [0x943480]
        }
        if (column >= 0)
            CsvGetIntCell((s32 *)&languageId04, column);  // 0x008359A0 (ECX = "LAGUAGE_ID", [0x99C974])
    }

    if (configCsv.block != nullptr) {
        StringBufferRelease(configCsv.block);          // 0x00834E00 (block in ESI)
        --g_liveBlockCount;                            // [0xEAF02C]
        g_free(configCsv.block);                       // [0x943480]
    }
    if (defaultCsv.block != nullptr) {
        StringBufferRelease(defaultCsv.block);         // 0x00834E00 (block in ESI)
        --g_liveBlockCount;                            // [0xEAF02C]
        g_free(defaultCsv.block);                      // [0x943480]
    }
    CookieCheck(0);                                    // 0x008C68A1 /GS epilogue
}
// 0x008EA880 - one dispatch step of a table-driven boot object. this arrives
// in ECX (held in ESI), the argument object is at [ebp+8] (held in EBX) and
// the function returns an HRESULT-style code (ret 4). The one-shot +0x3E init
// resolves +0x74 from the table owner; the step then calls dispatch object A
// (slot +4), sizes three buffers from the table's 0x1C-byte records, and for
// modes 2/3 copies the selected record into the object while for modes 0/1
// copies it into the +0x60 buffer. The shared tail calls A's +0x18 slot when
// the argument has a +0x1C value, otherwise B's +0x38/+0x3C float slots and
// A's +0x0C slot, whose result is returned. All indirect targets are fields
// of the two dispatch objects; slot roles are not established.
// @lift 008EA880
// @this esi
// @class TableDispatch
// @extra 0x50
// @branches 19
// @indirect 6
u32 TableDispatch::DispatchStep(TableDispatchArg *arg)
{
    typedef u32 (*Slot1)(void *self, u32 arg);
    typedef void (*Slot2)(void *self, u32 a, u32 b);
    typedef u32 (*SlotR)(void *self, u32 a, u32 b);
    typedef void (*SlotFloat)(void *self, float value);

    if (flag3E == 0) {                                 // +0x3E
        flag3E = 1;
        u32 table = field30;                           // +0x30
        field74 = *(u32 *)(table + 0x0C);               // +0x74
        if (field74 == 0)
            field74 = *(u32 *)(*(u32 *)(table + 0x14) + arg->index00 * 0x1C + 0x0C);
    }

    u32 item = field74;                                // +0x74
    if (item == 0)
        return 0x80000013;

    // call 1: ECX = &field34, [esp] = item, target = [[field34]+0x04]
    u32 status = ((Slot1)(*(u32 *)(field34 + 0x04)))(&field34, item);
    if (status != 0)
        return status;

    u32 table = field30;                               // +0x30
    u32 count = *(u32 *)(table + 0x10);
    if (count != 0) {
        u32 max = 0;
        u32 *scan = (u32 *)(*(u32 *)(table + 0x14) + 4);
        for (u32 i = count; i != 0; --i) {
            if (max < *scan)
                max = *scan;
            scan += 7;                                 // 0x1C-byte records
        }
        u32 bytes = max * 4;
        field60 = DispatchBootHook2(bytes);            // +0x60, 0x008ED5A0
        field64 = DispatchBootHook2(bytes);            // +0x64
        field68 = DispatchBootHook2(bytes);            // +0x68
    }

    u32 mode = arg->mode0C;                             // [ebx+0x0C]
    if (mode < 1 || mode > 3)
        return 0x80000006;

    table = field30;                                   // +0x30 (reloaded)
    if (*(u32 *)(table + 0x10) == 0)
        return 0;

    u32 record = *(u32 *)(table + 0x14);
    u32 size = *(u32 *)(record + arg->index00 * 0x1C + 4) * 4;  // [esp+0x1C]
    // [esp+0x20] ints followed by [esp+0x30] floats; the callee receives the
    // address of the int array, the float array is its adjacent scratch.
    struct { u32 ints[4]; float floats[4]; } local = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f}};

    if (mode > 1) {
        field4C = mode;                                // +0x4C
        for (u32 i = 0; i < mode; ++i) {
            u32 key = ((u32 *)arg)[i];                  // [eax], eax = arg + 4i
            if (key >= *(u32 *)(table + 0x10))
                return 0x80000011;
            field40[i] = key;                          // [esi+0x40+4i]
            float value = *(float *)((u8 *)arg + 4 * i + 0x10);  // [eax+0x10]
            field50[i] = value;                        // [esi+0x50+4i]
            local.ints[i] = *(u32 *)(record + key * 0x1C + 8);
            local.floats[i] = value;
        }
        for (u32 j = mode; j < 4; ++j) {                // L_008EAA10
            local.ints[j] = 0;
            local.floats[j] = 0.0f;
        }
        // call 2: ECX = &field34, args (field60, &local20), target [[field34]+0x1C]
        ((Slot2)(*(u32 *)(field34 + 0x1C)))(&field34, field60, (u32)(void *)local.ints);
    } else {
        u32 value = field60;                           // +0x60
        field40[0] = arg->index00;                      // +0x40
        field50[0] = g_dispatchOne;                     // +0x50, [0x94679C] = 1.0f
        field4C = 1;                                   // +0x4C
        if (value == 0)
            return 0x80000013;
        u32 src = *(u32 *)(record + arg->index00 * 0x1C + 8);
        MemoryCopy((void *)value, (void *)src, size);   // 0x008C6E50
    }

    // shared tail (L_008EAA34)
    if (arg->field1C != 0) {                            // [ebx+0x1C]
        // call 3: ECX = &field34, [esp] = field64, target [[field34]+0x18]
        ((Slot1)(*(u32 *)(field34 + 0x18)))(&field34, field64);
        field6C = arg->field1C;                         // +0x6C
        field70 = 0;                                   // +0x70
        return 0;
    }

    u32 owner = field78;                               // +0x78
    field6C = 0;                                       // +0x6C
    field70 = 0;                                       // +0x70
    if (owner != 0) {
        u32 index = arg->index00;
        u32 tableRec = *(u32 *)(field30 + 0x14);        // [edi+0x14]
        // call 4: ECX = owner, [esp] = float, target [[owner]+0x38]
        float f38 = *(float *)(tableRec + index * 0x1C + 0x14);
        ((SlotFloat)(*(u32 *)(*(u32 *)owner + 0x38)))((void *)owner, f38);
        // call 5: ECX = owner, [esp] = float, target [[owner]+0x3C]
        float f3C = *(float *)(tableRec + index * 0x1C + 0x18);
        ((SlotFloat)(*(u32 *)(*(u32 *)owner + 0x3C)))((void *)owner, f3C);
    }

    // L_008EAB13: call 6: ECX = &field34, args (field60, size), target
    // [[field34]+0x0C]; its result is returned.
    return ((SlotR)(*(u32 *)(field34 + 0x0C)))(&field34, field60, size);
}
// 0x005F6E90 - IO ready predicate. With the flag clear, the state selects
// through the table at 0x005F6EB0: states 0/1 -> false, 2..4 -> true;
// a set flag or a state above 4 is false.
// @lift 005F6E90
// @this none
// @branches 4
// @indirect 0
bool IoReadyPredicate()
{
    if (g_ioFlag != 0)                                  // [0x00EC2488]
        return false;
    u32 state = g_ioState;                              // [0x00EC2470]
    if (state > 4)
        return false;
    switch (state) {
    case 0:
    case 1:
        return false;
    case 2:
    case 3:
    case 4:
        return true;
    }
    return false;
}
// 0x005F6ED0 - IO fail predicate. With the flag clear, the state selects
// through the table at 0x005F6EF0: state 0 -> true, 1..4 -> false; a set flag
// or a state above 4 is true.
// @lift 005F6ED0
// @this none
// @branches 4
// @indirect 0
bool IoFailPredicate()
{
    if (g_ioFlag != 0)                                  // [0x00EC2488]
        return true;
    u32 state = g_ioState;                              // [0x00EC2470]
    if (state > 4)
        return true;
    switch (state) {
    case 0:
        return true;
    case 1:
    case 2:
    case 3:
    case 4:
        return false;
    }
    return true;
}
// 0x00464690 - true when the sequence manager exists and its state (+0x3C)
// is 4..8 or 0x39.
// @lift 00464690
// @this none
// @branches 4
// @indirect 0
bool SequenceReady()
{
    u32 manager = (u32)g_sequenceManager;                // [0x00EAEE58]
    if (manager == 0)
        return false;
    u32 state = *(u32 *)(manager + 0x3C);
    if (state >= 4 && state <= 8)
        return true;
    return state == 0x39;
}
// 0x00766F80 - when the gate object is absent, or its +0x154 state is 6,
// writes 4 to the sequence manager's +0x40.
// @lift 00766F80
// @this ecx
// @class SequenceGate
// @branches 4
// @indirect 0
void SequenceGate::Update()
{
    u32 value = field28;                                // +0x28
    bool matched = false;
    if (value != 0 && *(u32 *)(value + 0x154) == 6)
        matched = true;
    if (value == 0 || matched) {
        u32 manager = (u32)g_sequenceManager;            // [0x00EAEE58]
        *(u32 *)(manager + 0x40) = 4;
    }
}
// 0x00604920 - board task callback: bumps the per-object counter, forwards
// the boot object through its vtable slot at +0x2C, then resets the list node
// at +0xB84 after handing it to 0x008885D0. this arrives in ECX.
// @lift 00604920
// @this esi   (esi = ecx at entry)
// @class BoardTask
// @branches 1
// @indirect 1
void BoardTask::Run()
{
    void *object = g_bootObject;                         // [0x00EABAA8]
    ++field70;                                          // +0x70
    if (object != nullptr) {
        u32 context = (u32)g_renderContext;              // [0x00EC29C4]
        void *arg = *(void **)(context + 0x44);
        void *vt = *(void **)object;
        void (*slot)(void *, void *) = (void (*)(void *, void *))((void **)vt)[0xB];
        slot(object, arg);                              // vtable +0x2C
    }
    u32 list = fieldB84;                                // +0xB84
    u32 node = *(u32 *)list;
    Sub8885D0(node, g_renderContext, 0, *(u32 *)(node + 4));  // 0x008885D0
    node = *(u32 *)fieldB84;                             // +0xB84 (reloaded)
    *(u32 *)(node + 4) = 0;
    *(u32 *)(node + 8) = 0;
    *(u8 *)(node + 0x29) = 1;
}
}
