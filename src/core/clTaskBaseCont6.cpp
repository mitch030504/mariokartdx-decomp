// clTaskBaseCont6.cpp - see include/mkdx/core/clTaskBaseCont6.h.
//
// Continuation of the clTaskBase group (cont-task6-cltask, B09-core). Each
// function carries its @lift VA and the measured shape annotations; the
// reconstruction keeps the guest's exact compare signedness, field widths and
// uninitialised values.
#include "mkdx/core/clTaskBaseCont6.h"
namespace mkdx {
// Clamp with the guest's NaN behaviour (the x87 selects keep the input when
// the comparison is unordered): NaN passes through unchanged.
static float ClampValue(float v, float lo, float hi)
{
    if (v < lo)
        return lo;
    if (v > hi)
        return hi;
    return v;
}
// ---------------------------------------------------------------------------
// 00854BE0 - distributes a fractional scale step over the scale list.
//
// The accumulator at +0x10 gains (delta - 1.0f); the step count at +0x0C is
// derived from it by consuming 1.0 while the remainder stays above the 0.5f
// threshold (0x98BCBC), then clamped to 10. Every live element (skip byte +8
// clear) is walked twice: nodes whose +0x18 byte is set get vtable slot 0
// called with 1, and every node gets +0x14 set to the step count (0 when its
// +0x19 byte is set) and, when +0x19 is clear, vtable slot 1 called with the
// original delta.
//
// The x87 gate at 0x854C33 is `jp` after `fcom`: an unordered compare (the
// accumulator is NaN) skips the step loop, reproduced as `v == v`.
// ---------------------------------------------------------------------------
// @lift 00854BE0
// @this edi
// @class ScaleList
// @branches 12
// @indirect 2
// @extra 0x10 (float accumulator, read/written only through x87)
void ScaleList::Distribute(float delta)
{
    float accumulated = delta + field10f;
    field0C = 1;
    accumulated -= 1.0f;
    field10f = accumulated;

    if (accumulated == accumulated) {  // jp: NaN skips the loop
        u32 steps = 1;
        do {
            accumulated -= 1.0f;
            ++steps;
        } while (accumulated > g_scaleStepThreshold);
        field0C = steps;
        field10f = accumulated;
    }
    if ((s32)field0C > 10)
        field0C = 10;

    if ((s32)field04 <= 0)
        return;
    for (s32 i = 0; i < (s32)field04; ++i) {
        u32 *element = (u32 *)(field08 + i * 0xC);
        if (*(u8 *)((u8 *)element + 8) != 0)
            continue;

        u32 node = element[0];
        while (node != 0) {
            if (*(u8 *)(node + 0x18) != 0)
                (*(void (**)(u32)) * (u32 *)node)(1);
            node = *(u32 *)(node + 0x10);
        }

        node = element[0];
        while (node != 0) {
            if (*(u8 *)(node + 0x19) == 0) {
                *(u32 *)(node + 0x14) = field0C;
                ((void (*)(u32, float)) * (void **)(*(u32 *)node + 4))(node, delta);
            } else {
                *(u32 *)(node + 0x14) = 0;
            }
            node = *(u32 *)(node + 0x10);
        }
    }
}
// ---------------------------------------------------------------------------
// 008EE890 - nus3 stream/file handle creation (symbol map: stream/file update
// wrapper, LIKELY; the exact operation is not established).
//
// The descriptor in eax is validated ({+1,+2,+3,+4} == {2,1,0,0}). Each path
// asks the global hook dispatcher for a block (0x10A4 valid / 0x10CC other),
// obtains a handle and opens the stream through a wrapper taking the out
// pointer, the descriptor and the handle. A non-zero open result releases the
// handle and reports the error; on success the handle is inserted into the
// audio registry (index 0xE), configured through vtable slots 0xB0/0xD8/0xC0
// and stored in *out. Returns 0x80000004 when no object can be obtained.
//
// The wrappers 0x8F1890 / 0x8F1930 both forward to the same Font member
// (symbol map), so the handle type behind them is not established here.
// ---------------------------------------------------------------------------
// @lift 008EE890
// @this none (descriptor in eax, out pointer on the stack)
// @branches 9
// @indirect 4
u32 Nus3StreamUpdate(StreamDescriptor *desc, void **out)
{
    u32 handle = 0;
    u32 result = 0;
    bool opened = false;

    if (desc->field01 == 2 && desc->field02 == 1 && desc->field03 == 0 &&
        desc->field04 == 0) {
        if (GlobalHookDispatch(0x10A4) != 0) {
            handle = (u32)Sub8F18E0();
            if (handle != 0) {
                result = Sub8F1890(out, desc, (void *)handle);
                opened = true;
            }
        }
    } else {
        if (GlobalHookDispatch(0x10CC) != 0) {
            handle = (u32)CreateObjectA14EF8();
            if (handle != 0) {
                result = Sub8F1930(out, desc, (void *)handle);
                opened = true;
            }
        }
    }

    if (!opened) {
        *out = 0;
        return 0x80000004;
    }

    if (result != 0) {
        (*(void (**)(u32)) * (u32 *)handle)(0);
        Sub8ED470((void *)handle);
        *out = 0;
        return result;
    }

    AudioRegistryInsert(0xE);

    u32 local14 = 0;
    ((void (*)(u32, void *)) * (void **)(*(u32 *)handle + 0xB0))(handle, &local14);
    u32 count = ((u32 (*)(u32)) * (void **)(*(u32 *)handle + 0xD8))(handle);
    g_streamStat += count;

    u32 local18[4] = {0, 0, 0, 0};
    ((void (*)(u32, void *)) * (void **)(*(u32 *)handle + 0xC0))(handle, local18);

    *out = (void *)handle;
    return 0;
}
// ---------------------------------------------------------------------------
// 0060AF90 - constructor of the clTaskBase-derived node with vtable 0x9BADE4.
//
// Installs the clTaskBase base vtable 0xA101D0 with kind 3, links the node into
// the task-manager list ([0xEC3740]+8: head +0x24, tail +0x28), installs the
// 0x9BADE4 vtable and registers a 0x1C-byte update record (kind 0x23, owner =
// this, handler 0x0060B270) in the +0x1180/+0x1184 list of the update-queue
// root. Two optional boot hooks follow: a display-state request (state 2, one
// virtual call with (g_argA9C6D0, 1)) and, when the boot objects agree, a
// 0x10-byte buffer filled by 0x00421770 and handed to 0x0060AF30 with 0.0f.
//
// The guest repeats the null check of [0xEAEE58] between the +0x44 compares;
// they are folded here (the register cannot change). The /GS + SEH prologue is
// compiler-inserted and omitted.
// ---------------------------------------------------------------------------
// @lift 0060AF90
// @this none ([ebp+8] is the object under construction)
// @branches 18
// @indirect 1
void *Init_9BADE4(void *mem)
{
    clTaskBase *self = (clTaskBase *)mem;
    u32 *manager = (u32 *)g_taskManager;

    self->vtable = (void *)0x00A101D0;
    self->kind = 3;
    self->field08 = 0;
    self->listPrev = nullptr;
    self->listNext = nullptr;
    self->field18w = 0;
    self->field14 = 0;

    u32 *list = (u32 *)*(u32 *)((u8 *)manager + 8);
    if (*(u32 *)((u8 *)list + 0x24) == 0)
        *(u32 *)((u8 *)list + 0x24) = (u32)self;
    u32 tail = *(u32 *)((u8 *)list + 0x28);
    if (tail != 0) {
        *(u32 *)(tail + 0x10) = (u32)self;
        tail = *(u32 *)((u8 *)list + 0x28);
        self->listPrev = (void *)tail;
    }
    *(u32 *)((u8 *)list + 0x28) = (u32)self;

    self->vtable = (void *)0x009BADE4;
    *(u32 *)((u8 *)self + 0x1C) = 0;
    *(u32 *)((u8 *)self + 0x20) = 0;
    *(u32 *)((u8 *)self + 0x24) = 0;

    u32 record = (u32)OperatorNew(0x1C);
    if (record != 0) {
        u32 queueRoot = g_updateQueueRoot;
        *(u32 *)(record + 0x00) = 0x23;
        *(u32 *)(record + 0x04) = 0;
        *(u32 *)(record + 0x08) = 0;
        *(u32 *)(record + 0x0C) = 0;
        *(u32 *)(record + 0x10) = (u32)self;
        *(u32 *)(record + 0x14) = 0x0060B270;
        *(u32 *)(record + 0x18) = 0;
        if (queueRoot != 0) {
            u32 *queue = (u32 *)*(u32 *)(queueRoot + 4);
            if (*(u32 *)((u8 *)queue + 0x1180) == 0)
                *(u32 *)((u8 *)queue + 0x1180) = record;
            u32 queueTail = *(u32 *)((u8 *)queue + 0x1184);
            if (queueTail != 0) {
                *(u32 *)(queueTail + 0x0C) = record;
                queueTail = *(u32 *)((u8 *)queue + 0x1184);
                *(u32 *)(record + 0x08) = queueTail;
            }
            *(u32 *)((u8 *)queue + 0x1184) = record;
        }
    }
    *(u32 *)((u8 *)self + 0x28) = record;

    u32 displayOwner = g_ownerEC3834;
    if (displayOwner != 0) {
        u32 display = *(u32 *)(displayOwner + 4);
        if (display != 0 && *(u8 *)(display + 0x80) != 0 &&
            *(u8 *)(display + 0x8C) == 0) {
            *(u32 *)(display + 0x90) = 2;
            u32 sub = *(u32 *)(display + 0x64);
            u32 slot = *(u32 *)(sub + 0x14);
            // thiscall on the +0x64 sub-object: (g_argA9C6D0, 1)
            ((void (*)(void *, u32, u32))slot)((void *)(display + 0x64),
                                               g_argA9C6D0, 1);
            *(u8 *)(display + 0x8C) = 1;
        }
    }

    if (g_flagEAEE70 != 0) {
        u32 bootOwner = g_bootManagerC;
        if (bootOwner != 0 && *(u32 *)(bootOwner + 0x44) != 0x38 &&
            *(u32 *)(bootOwner + 0x44) != 0xA &&
            *(u8 *)(bootOwner + 0x50) == 0 && g_updateOwnerEAF4BC != 0) {
            u8 buffer[0x10];
            Sub421770(buffer, 0);
            Sub60AF30((void *)g_updateOwnerEAF4BC, 0.0f);
        }
    }
    return mem;
}
// ---------------------------------------------------------------------------
// 006034D0 - per-frame mode processing of the task node.
//
// Mode 3 fills the next 0x14-byte effect record at +0x7C (the index at +0xA7C
// is incremented without a bounds check; the record is {vtable 0x9B5840,
// 0x3F, 0x1F4, 0x1BA, 0xFFFF0000}) and reports true. Mode 2 with an expired
// +0x38 timer reports the 0x1BA message (0x1F4 in edx, 0x9B598C, 0x44, -1)
// through 0x00604470 and reports true. Mode 1 drives the platform handshake
// through +0xB94 (first call only arms it) and, on the second, either starts
// the platform task or re-arms the timer, then resets the [0xEC2A00] device
// object through its [0xEC29FC] sub-object. Any other mode just decrements
// the +0x38 timer. Returns false in every path that falls through.
// ---------------------------------------------------------------------------
// @lift 006034D0
// @this esi
// @class clTaskBase
// @branches 24
// @indirect 3
// @delegated 0x04,0x08,0x0A,0x0C,0x10,0x14,0x1C,0x20,0x24,0x2C,0x30 (tail reuses esi for the device object)
bool clTaskBase::ProcessModeState()
{
    if (field5C == 3) {
        ++fieldA7C;
        u32 index = fieldA7C * 5;
        *(u32 *)((u8 *)this + index * 4 + 0x84) = 0x1F4;
        *(u32 *)((u8 *)this + index * 4 + 0x88) = 0x1BA;
        *(u32 *)((u8 *)this + index * 4 + 0x7C) = 0x009B5840;
        *(u32 *)((u8 *)this + index * 4 + 0x80) = 0x3F;
        *(u32 *)((u8 *)this + index * 4 + 0x8C) = 0xFFFF0000;
        return true;
    }

    if (field5C == 2 && (s32)field38 <= 0) {
        // edx = 0x1F4 (not part of the provisional callee signature)
        Sub604470(this, 0x1BA, 0x9B598C, 0x44, 0xFFFFFFFF);
        return true;
    }

    if (field5C != 1) {
        --field38;
        Sub602190(this, 0x11);
        return false;
    }

    Sub602190(this, 0x11);
    if (fieldB94 == 0) {
        fieldB94 = 1;
        return false;
    }
    if (fieldB94 != 1)
        return false;

    if (*(u8 *)(g_deviceStatus + 3) == 0)
        return false;

    if (*(u8 *)(g_deviceContext + 0x198) == 0) {
        Sub71C130();
        Sub71BAB0();
        field38 = 0x258;
        if (!StartPlatformTask()) {
            field5C = 3;
            field60 = 1;
            field70 = 0;
        }
    } else {
        field38 = 0x258;
        Sub71C130();
        if (g_devicePending != 0 && *(u8 *)(g_devicePending + 0xDB8) != 0)
            *(u8 *)(g_devicePending + 0xDB8) = 0;
        if (g_deviceCache == 0xFFFFFFFF || g_deviceFlagC == 0)
            Sub71BAB0();
        if (!StartPlatformTask()) {
            field5C = 3;
            field60 = 1;
            field70 = 0;
        }
    }

    u32 object = g_deviceObject;
    if (object == 0)
        return false;

    u32 eax = g_deviceSub;
    if (*(u8 *)(g_deviceContext + 0x198) == 0)
        goto init;
    if (eax == 0)
        goto init;
    if (*(u8 *)eax == 0)
        goto init;
    eax = *(u32 *)(eax + 4);
    ((void (*)(u32)) * (u32 *)(*(u32 *)eax + 0x34))(eax);

    eax = g_deviceSub;
    if (*(u8 *)eax == 0)
        goto init;
    eax = *(u32 *)(eax + 4);
    ((void (*)(u32)) * (u32 *)(*(u32 *)eax + 0x30))(eax);

init:
    *(u8 *)(object + 0x0A) = 0;
    *(u32 *)(object + 0x00) = 0;
    *(u32 *)(object + 0x0C) = 0;
    *(u32 *)(object + 0x10) = 0;
    *(u32 *)(object + 0x14) = 0;
    *(u32 *)(object + 0x1C) = 0;
    *(u32 *)(object + 0x20) = 0;
    if (eax != 0) {
        Sub401660((void *)eax);
        *(u32 *)(object + 0x24) = eax;
    }
    *(u32 *)(object + 0x2C) = 0;
    *(u32 *)(object + 0x30) = 0x67;
    *(u32 *)(object + 0x04) = 0;
    *(u8 *)(object + 0x08) = 1;
    *(u32 *)(object + 0x00) = 1;
    return false;
}
// ---------------------------------------------------------------------------
// 006136B0 - constructor of the clTaskBase-derived node with vtable 0x9BB5CC.
//
// Installs the base vtable 0xA101D0 with kind 3 and links the node into the
// task-manager list at [0xEC3740]+8 (+0x24 head, +0x28 tail), then installs
// the 0x9BB5CC vtable, clears the 0x2C..0x6C band (+0x30 = 0xF, byte +0x1C,
// float +0x40) and registers four 0x1C-byte update records in the update-queue
// root's lists at +0x200, +0x480, +0x680 and +0x280 (records at +0x58, +0x5C,
// +0x60, +0x64; kinds 4, 9, 0xD, 5; handlers 0x6ABF90, 0x613EF0, 0x61A650,
// 0x613F00). Returns the node.
// ---------------------------------------------------------------------------
// @lift 006136B0
// @this esi
// @class clTaskBase
// @branches 18
// @indirect 0
// @extra 0x00 (zero-offset vtable stores have no offset literal in the lift), 0x40 (float store through x87 only)
clTaskBase *clTaskBase::Init_9BB5CC()
{
    TaskListSet *lists = (TaskListSet *)*(u32 *)(g_taskManager + 8);

    vtable = (void *)0x00A101D0;
    kind = 3;
    field08 = 0;
    listPrev = nullptr;
    listNext = nullptr;
    field18w = 0;
    field14 = 0;

    if (lists->head24 == 0)
        lists->head24 = (u32)this;
    if (lists->tail28 != 0) {
        *(u32 *)(lists->tail28 + 0x10) = (u32)this;
        listPrev = (void *)lists->tail28;
    }
    lists->tail28 = (u32)this;

    vtable = (void *)0x009BB5CC;
    field30 = 0xF;
    field2C = 0;
    field1Cb = 0;
    field40f = 0.0f;
    field38 = 0;
    field3C = 0;
    field44 = 0;
    field48 = 0;
    field4C = 0;
    field50 = 0;
    field54 = 0;
    field58 = 0;
    field5C = 0;
    field60 = 0;
    field64 = 0;
    field68 = 0;
    field6C = 0;

    auto registerRecord = [](u32 owner, u32 kind, u32 handler, u32 tailFlag,
                             u32 headOffset) -> u32 {
        u32 record = (u32)OperatorNew(0x1C);
        if (record == 0)
            return 0;
        u32 queueRoot = g_updateQueueRoot;
        *(u32 *)(record + 0x00) = kind;
        *(u32 *)(record + 0x04) = 0;
        *(u32 *)(record + 0x08) = 0;
        *(u32 *)(record + 0x0C) = 0;
        *(u32 *)(record + 0x10) = owner;
        *(u32 *)(record + 0x14) = handler;
        *(u32 *)(record + 0x18) = tailFlag;
        if (queueRoot != 0) {
            u32 list = *(u32 *)(queueRoot + 4);
            if (*(u32 *)(list + headOffset) == 0)
                *(u32 *)(list + headOffset) = record;
            u32 tail = *(u32 *)(list + headOffset + 4);
            if (tail != 0) {
                *(u32 *)(tail + 0x0C) = record;
                tail = *(u32 *)(list + headOffset + 4);
                *(u32 *)(record + 0x08) = tail;
            }
            *(u32 *)(list + headOffset + 4) = record;
        }
        return record;
    };

    field58 = registerRecord((u32)this, 0x4, 0x006ABF90, 1, 0x200);
    field5C = registerRecord((u32)this, 0x9, 0x00613EF0, 1, 0x480);
    field60 = registerRecord((u32)this, 0xD, 0x0061A650, 1, 0x680);
    field64 = registerRecord((u32)this, 0x5, 0x00613F00, 0, 0x280);

    return this;
}
// ---------------------------------------------------------------------------
// 006C19A0 - constructor of the clTaskBase-derived node with vtable 0x9DB7AC.
//
// Installs the base vtable 0xA101D0 with kind 0 and links the node into the
// task-manager list at [0xEC3740]+8 (+0x00 head, +0x04 tail), then installs
// the 0x9DB7AC vtable and clears +0x1C..+0x34 (0x44 is the sub-object address
// kept in esi for 0x006C1540). It builds the SSO string
// "Data/MenuParam/data/ResultGPRewardDispParam.bin" (0x009DB594, 0x2F bytes)
// and looks it up in the [0xEC29D0] registry: when the node is found, its
// +0x04 tag is tested by IsGpRewardsTag and the matching state is copied into
// this + 0x44 by CopyNodeState. Three update records follow (kinds 0x1F, 0x23,
// 0xD; handlers 0x6C1CB0, 0x6C1E70, 0x6C1C90) in the update-queue lists at
// +0xF80, +0x1180 and +0x680, stored at +0x38, +0x3C and +0x40. Returns the
// node.
//
// The register-only arguments of 0x006C1940 / 0x006C1F60 are not tracked by
// the lift; the reconstruction passes the registers as they stand (esi =
// this + 0x44, edi = the looked-up tag) and marks that reading LIKELY.
// ---------------------------------------------------------------------------
// @lift 006C19A0
// @this ebx ([ebp+8] object)
// @class clTaskBase
// @branches 16
// @indirect 0
// @extra 0x00 (zero-offset vtable stores have no offset literal in the lift)
void *clTaskBase::Init_9DB7AC(void *mem)
{
    TaskListSet *lists = (TaskListSet *)*(u32 *)(g_taskManager + 8);
    clTaskBase *self = (clTaskBase *)mem;

    self->vtable = (void *)0x00A101D0;
    self->kind = 0;
    self->field08 = 0;
    self->listPrev = nullptr;
    self->listNext = nullptr;
    self->field18w = 0;
    self->field14 = 0;

    if (lists->head00 == 0)
        lists->head00 = (u32)self;
    if (lists->tail04 != 0) {
        *(u32 *)(lists->tail04 + 0x10) = (u32)self;
        self->listPrev = (void *)lists->tail04;
    }
    lists->tail04 = (u32)self;

    self->vtable = (void *)0x009DB7AC;
    self->field1C = 0;
    self->field20 = 0;
    self->field24 = 0;
    self->field28 = 0;
    self->field2C = 0;
    *(u16 *)&self->field30 = 0;
    self->field34 = 0;
    Sub6C1540();

    GuestString name;
    name.size10 = 0;
    name.capacity14 = 0xF;
    name.buffer00[0] = 0;
    StringAssign(&name, (const char *)0x009DB594, 0x2F);

    u32 registry = g_registryEC29D0;
    u32 found = Sub460400((void *)registry, &name);
    if (found != 0) {
        const char *tag = (const char *)*(u32 *)(found + 4);
        mem = (void *)tag;   // the guest reuses the [ebp+8] argument slot
        if (IsGpRewardsTag(tag))
            CopyNodeState((clTaskBase *)((u8 *)self + 0x44),
                          (const clTaskBase *)tag);
    }

    auto registerRecord = [](u32 owner, u32 kind, u32 handler, u32 tailFlag,
                             u32 headOffset) -> u32 {
        u32 record = (u32)OperatorNew(0x1C);
        if (record == 0)
            return 0;
        u32 queueRoot = g_updateQueueRoot;
        *(u32 *)(record + 0x00) = kind;
        *(u32 *)(record + 0x04) = 0;
        *(u32 *)(record + 0x08) = 0;
        *(u32 *)(record + 0x0C) = 0;
        *(u32 *)(record + 0x10) = owner;
        *(u32 *)(record + 0x14) = handler;
        *(u32 *)(record + 0x18) = tailFlag;
        if (queueRoot != 0) {
            u32 list = *(u32 *)(queueRoot + 4);
            if (*(u32 *)(list + headOffset) == 0)
                *(u32 *)(list + headOffset) = record;
            u32 tail = *(u32 *)(list + headOffset + 4);
            if (tail != 0) {
                *(u32 *)(tail + 0x0C) = record;
                tail = *(u32 *)(list + headOffset + 4);
                *(u32 *)(record + 0x08) = tail;
            }
            *(u32 *)(list + headOffset + 4) = record;
        }
        return record;
    };

    field38 = registerRecord((u32)self, 0x1F, 0x006C1CB0, 0, 0xF80);
    field3C = registerRecord((u32)self, 0x23, 0x006C1E70, 0, 0x1180);
    field40 = registerRecord((u32)self, 0xD, 0x006C1C90, 1, 0x680);

    return self;
}
// ---------------------------------------------------------------------------
// 007B5720 - constructor of the clTaskBase-derived node with vtable 0x9FB540.
//
// Base init (kind 0) and task-manager linking at [0xEC3740]+8 (+0x00/+0x04),
// then the 0x9FB540 vtable and the +0x1C..+0x30 header. The +0x38 sub-object
// is constructed by 0x00402A20; two heap children are created (0x60 bytes
// through 0x004B84E0 at +0xB0, 0x58 bytes through 0x004B9C80 at +0xB4) and the
// +0xB8..+0x10C band is programmed (+0xD0/+0xEC = 7, +0xF8 = 0x20, +0x100 =
// -1, the 0xF4 array initialised by 0x004BA630). Three setup calls follow
// (0x007B5AA0 with 0x9FB500/0x9FB4F8, 0x007B5BD0 with 0, 0x007B5F40).
// Returns the node.
// ---------------------------------------------------------------------------
// @lift 007B5720
// @this ebx ([ebp+8] object)
// @class clTaskBase
// @branches 4
// @indirect 0
// @extra 0x00 (zero-offset vtable stores have no offset literal in the lift)
void *clTaskBase::Init_9FB540(void *mem)
{
    TaskListSet *lists = (TaskListSet *)*(u32 *)(g_taskManager + 8);
    clTaskBase *self = (clTaskBase *)mem;

    self->vtable = (void *)0x00A101D0;
    self->kind = 0;
    self->field08 = 0;
    self->listPrev = nullptr;
    self->listNext = nullptr;
    self->field18w = 0;
    self->field14 = 0;

    if (lists->head00 == 0)
        lists->head00 = (u32)self;
    if (lists->tail04 != 0) {
        *(u32 *)(lists->tail04 + 0x10) = (u32)self;
        self->listPrev = (void *)lists->tail04;
    }
    lists->tail04 = (u32)self;

    self->vtable = (void *)0x009FB540;
    self->field30 = 0xF;
    self->field2C = 0;
    self->field1Cb = 0;
    Sub402A20((u8 *)self + 0x38);

    u32 child = (u32)OperatorNew(0x60);
    self->fieldB0 = child != 0 ? (u32)Sub4B84E0((void *)child) : 0;
    child = (u32)OperatorNew(0x58);
    self->fieldB4 = child != 0 ? (u32)Sub4B9C80((void *)child) : 0;

    self->fieldB8 = 0;
    self->fieldD0 = 7;
    self->fieldCC = 0;
    *(u16 *)&self->fieldBC = 0;
    self->fieldEC = 7;
    self->fieldE8 = 0;
    *(u16 *)&self->fieldD8 = 0;
    self->fieldF4 = 0;
    self->fieldFC = 0;
    self->fieldF8 = 0x20;
    Sub4BA630((u8 *)self + 0xF4);
    self->field100 = 0xFFFFFFFF;
    self->field104 = 0;
    self->field108 = 0;
    self->field10C = 0;

    Sub7B5AA0((void *)0x009FB500, (void *)0x009FB4F8, (u32)self);
    Sub7B5BD0(0);
    Sub7B5F40();
    return self;
}
// ---------------------------------------------------------------------------
// 0085A970 - relocates every pointer of a PointerGraph by delta.
//
// For each (count, base) pair: the base itself is relocated, then each
// non-null element (stride 0xB4 with the slot at +0x9C for the first pair,
// stride 4 for the second, two words per entry at strides 8, 0xC and 8 for the
// rest) is relocated. The +0x18 list is walked slot by slot until a null
// slot; every relocated pointer is passed to clTaskBase::RelocatePointers
// with the owner at [ebp+8] as `this` and delta as the second argument.
// ---------------------------------------------------------------------------
// @lift 0085A970
// @this esi
// @class PointerGraph
// @branches 27
// @indirect 0
// @extra 0x00 (zero-offset count read has no offset literal in the lift)
void RelocatePointerGraph(PointerGraph *self, void *owner, u32 delta)
{
    u32 base = self->base04;
    if (base != 0) {
        self->base04 = base + delta;
        if ((s32)self->count00 > 0) {
            for (s32 i = 0; i < (s32)self->count00; ++i) {
                u32 *slot = (u32 *)(base + i * 0xB4 + 0x9C);
                if (*slot != 0)
                    *slot += delta;
            }
        }
    }

    base = self->base0C;
    if (base != 0) {
        self->base0C = base + delta;
        for (s32 i = 0; i < (s32)self->count08; ++i) {
            u32 *slot = (u32 *)(base + i * 4);
            if (*slot != 0)
                *slot += delta;
        }
    }

    base = self->base14;
    if (base != 0) {
        self->base14 = base + delta;
        for (s32 i = 0; i < (s32)self->count10; ++i) {
            u32 *entry = (u32 *)(base + i * 8);
            if (entry[0] != 0)
                entry[0] += delta;
            if (entry[1] != 0)
                entry[1] += delta;
        }
    }

    base = self->base20;
    if (base != 0) {
        self->base20 = base + delta;
        for (s32 i = 0; i < (s32)self->count1C; ++i) {
            u32 *entry = (u32 *)(base + i * 0xC);
            if (entry[0] != 0)
                entry[0] += delta;
            if (entry[1] != 0)
                entry[1] += delta;
        }
    }

    base = self->base28;
    if (base != 0) {
        self->base28 = base + delta;
        for (s32 i = 0; i < (s32)self->count24; ++i) {
            u32 *entry = (u32 *)(base + i * 8);
            if (entry[0] != 0)
                entry[0] += delta;
            if (entry[1] != 0)
                entry[1] += delta;
        }
    }

    u32 list = self->base18;
    if (list != 0) {
        self->base18 = list + delta;
        if (*(u32 *)list != 0) {
            u32 index = 0;
            do {
                u32 *slot = (u32 *)(self->base18 + index * 4);
                u32 node = *slot;
                if (node != 0)
                    node += delta;
                *slot = node;
                ((clTaskBase *)owner)->RelocatePointers(node, delta);
                ++index;
            } while (*(u32 *)(self->base18 + index * 4) != 0);
        }
    }
}
// ---------------------------------------------------------------------------
// 00877340 - weighted gate test.
//
// The +0x70 sub-object holds four float thresholds (+0x128, +0x134, +0x140,
// +0x14C); each contributes its matching weight (+0x578, +0x57C, +0x580,
// +0x584) to a running sum when the threshold is non-zero and not NaN (the
// x87 `jnp` after `fcom` selects 0 for both cases). The sum starts with the
// double 0.0 at 0xA176A0 added. Returns true when the sum is positive; a NaN
// sum returns false (the final `test ah,5 / jp`).
// ---------------------------------------------------------------------------
// @lift 00877340
// @this edx
// @class clTaskBase
// @branches 5
// @indirect 0
// @extra 0x578,0x57C,0x580,0x584 (float-only reads through x87)
bool clTaskBase::TestGateWeights()
{
    u32 gate = field70;

    float threshold = *(float *)(gate + 0x128);
    float factor = (threshold != 0.0f && threshold == threshold) ? 1.0f : 0.0f;
    float sum = field578f * factor + (float)g_zeroDoubleA176A0;

    threshold = *(float *)(gate + 0x134);
    factor = (threshold != 0.0f && threshold == threshold) ? 1.0f : 0.0f;
    sum += field57Cf * factor;

    threshold = *(float *)(gate + 0x140);
    factor = (threshold != 0.0f && threshold == threshold) ? 1.0f : 0.0f;
    sum += field580f * factor;

    threshold = *(float *)(gate + 0x14C);
    factor = (threshold != 0.0f && threshold == threshold) ? 1.0f : 0.0f;
    sum += field584f * factor;

    return sum > 0.0f;
}
// ---------------------------------------------------------------------------
// 00721300 - packs the state of the source object into the destination.
//
// The low 31 bits of the destination word are first made equal to the
// source's (xor of the difference, masked), then three float fields are
// clamped and scaled into bytes: +0x04 into [-1,1] x 120 (converted through
// the 0x8F1A20 float-to-int helper), +0x08 and +0x0C into [0,1] x 255
// (truncating fistp with the control word forced to round-to-zero). Nine flag
// bytes at +0x10..+0x18 of the source become the bits of byte +0x07
// (0x10->1, 0x12->2, 0x13->4, 0x14->8, 0x15->0x10, 0x16->0x20, 0x11->0x40,
// 0x17->0x80) and the sign bit of the destination word is set from +0x18.
//
// The role of the packed value is not established; the 120/255 scales are the
// only hint (angle/byte ranges).
// ---------------------------------------------------------------------------
// @lift 00721300
// @this none (source in esi, destination in edi)
// @branches 6
// @indirect 0
void CopyPackedState(PackedSource *src, PackedState *dst)
{
    dst->packed00 ^= (src->bits00 ^ dst->packed00) & 0x7FFFFFFF;

    float x = ClampValue(src->value04, g_const992668, 1.0f);
    dst->byte04 = (u8)Sub8F1A20((double)x * g_angleScale120);

    x = ClampValue(src->value08, 0.0f, 1.0f);
    dst->byte05 = (u8)(s32)((double)x * g_byteScale255);

    x = ClampValue(src->value0C, 0.0f, 1.0f);
    dst->byte06 = (u8)(s32)((double)x * g_byteScale255);

    u8 mask = 0;
    if (src->b17 != 0)
        mask |= 0x80;
    if (src->b11 != 0)
        mask |= 0x40;
    if (src->b16 != 0)
        mask |= 0x20;
    if (src->b15 != 0)
        mask |= 0x10;
    if (src->b14 != 0)
        mask |= 0x08;
    if (src->b13 != 0)
        mask |= 0x04;
    if (src->b12 != 0)
        mask |= 0x02;
    if (src->b10 != 0)
        mask |= 0x01;
    dst->byte07 = mask;

    u32 packed = dst->packed00 & 0x7FFFFFFF;
    if (src->b18 != 0)
        packed |= 0x80000000;
    dst->packed00 = packed;
}
}
