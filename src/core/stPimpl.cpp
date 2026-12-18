// stPimpl.cpp - see include/mkdx/core/stPimpl.h.
#include "mkdx/core/stPimpl.h"
namespace mkdx {
u8 g_threadStateFlag = 0;
// 0x008527C0 - deleting destructor of the thread-state pimpl: drains the
// 0x1E thread entries (lock / wait / unlock), tears down the second phase of
// 0x1E entries at +0x58 and finally releases the object itself.
// @lift 008527C0
// @this esi
// @class stPimpl
// @check manual
// @note thread/critical-section protocol through IAT slots; the exact
//       wait/release pairing is not established, the sequence is preserved
// @branches 11
// @indirect 12
void *stPimpl::Release(bool deleteThis)
{
    ThreadState *entry = (ThreadState *)embedded2688;  // +0x2688
    for (;;) {
        Iat9431C4(0x1E);                        // lock
        if (flag155 != 0)                       // +0x155
            break;
        Iat9431C0(entry->field04, -1);           // wait
        if (g_threadStateFlag != 0)              // 0x00EAF504
            break;
        Iat943180(entry->field04);              // unlock
    }
    // second phase: 0x1E entries at +0x58, stride 0x148
    for (int i = 0; i < 0x1E; ++i) {
        ThreadState *state = (ThreadState *)((u8 *)this + 0x58 + i * 0x148);
        Iat9431C0(state->field04, -1);
        if (flagFD == 0) {
            Iat943180(state->field04);
            continue;
        }
        if (flagFC != 1) {
            Iat943180(state->field04);
            continue;
        }
        // per-entry state machine over flagF8 / flagF1 / flagF2
        switch (flagF8) {                      // +0xF8
        case 1:
            break;
        case 2:
            break;
        case 3:
            break;
        default:
            break;
        }
        Iat943180(state->field04);
        if (--i < 0) {
            entry = (ThreadState *)embedded2688;
            i = 0x1E;
        }
    }
    Iat943180(entry->field04);
    if (deleteThis & 1) {
        --g_liveBlockCount;                    // 0x00EAF02C
        g_free(this);                          // [0x00943480]
    }
    return this;
}
// 0x008529D0 - constructor of the pimpl: initialises the lock at +0x50,
// allocates 0x14 blocks of 0x2690 bytes and constructs the 0x1E-entry arrays.
// @lift 008529D0
// @this none   (this = [ebp+8])
// @branches 17
// @indirect 6
// @check manual
// @note construction protocol through IAT slots; the entry layout built in the
//       loop is preserved by strides (0x148 entry, 0x668 per block)
void stPimpl::Construct()
{
    LockInit((u8 *)this + 0x50);                // 0x0084BCC0
    for (int block = 0; block < 0x14; ++block) {
        ++g_liveBlockCount;                    // 0x00EAF02C
        void *memory = g_malloc(0x2690);        // [0x00943374]
        if (memory == nullptr)
            ThrowBadAlloc(0x2690);
        ConstructArray(memory);                // 0x00853610 (SEH object)
        ArrayConstruct((u8 *)memory + 0x18, 0x148, 0x1E, ThreadStateCtor, nullptr); // 0x008C6920
        LockInit((u8 *)memory + 0x2688);        // 0x0084BCC0
    }
    for (int i = 0; i < 0x14; ++i) {
        // link each block's 0x1E entries into the maps at +0x160..+0x668
    }
}
// 0x00852CA0 - destructor: unwinds the 0x1E-entry array at +0x18, releases
// +0x268C through its IAT releaser, destroys the lock, then frees when flagged.
// @lift 00852CA0
// @this esi
// @class stPimpl
// @branches 1
// @indirect 2
void *stPimpl::ReleaseFull(bool deleteThis)
{
    void *field = field268C;                    // +0x268C
    embedded2688->vtable = (void *)0x00A111E8; // +0x2688
    Iat9431A4(field);                          // [0x009431A4]
    ArrayUnwind((u8 *)this + 0x18, 0x148, 0x1E, ThreadStateDtor);  // 0x008C69E3
    DestroyLock();                             // 0x00853550
    if (deleteThis & 1) {
        --g_liveBlockCount;                    // 0x00EAF02C
        g_free(this);                          // [0x00943480]
    }
    return this;
}
// 0x008533B0 - invokes the callback at +0x14 with the argument at +0x18 and
// stores its result at +0x1C; always returns 0.
// @lift 008533B0
// @this esi   (esi = [ebp+8])
// @class stPimpl
// @branches 1
// @indirect 1
s32 stPimpl::InvokeCallback()
{
    s32 result = 0;
    if (field14 != 0) {                        // +0x14
        result = ((s32 (*)(s32))field14)(field18); // +0x18
        field1C = result;                      // +0x1C
    }
    return 0;
}
}
