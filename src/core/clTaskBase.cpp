// clTaskBase.cpp - see include/mkdx/core/clTaskBase.h.
//
// Group clTaskBase of the B09-core partition. The group is the task/manager
// node family: node constructors that link themselves into the task manager's
// intrusive list, the virtual-surface state helpers, and the per-class
// constructors the symbol map files here. Each function carries its @lift VA
// and the measured shape annotations.
#include <new>
#include "mkdx/core/clTaskBase.h"
namespace mkdx {
// Clears a byte range of a guest object. The lifted constructors write long
// runs of zero stores one dword at a time; the range form keeps the source
// readable while the annotation lists every offset it covers (@delegated).
static void ClearRange(void *object, u32 offset, u32 bytes)
{
    u8 *p = (u8 *)object + offset;
    for (u32 i = 0; i < bytes; ++i)
        p[i] = 0;
}
// Appends a node to one of the manager's per-type intrusive lists: the list
// root holds (head, tail), the node links are previous at +0x0C and next at
// +0x10. The node constructors below all inline this sequence.
static void LinkTaskNode(clTaskBase *node, u32 *head, u32 *tail)
{
    if (*head == 0)
        *head = (u32)node;
    if (*tail != 0) {
        *(u32 *)(*tail + 0x10) = (u32)node;
        node->listPrev = (void *)*tail;
    }
    *tail = (u32)node;
}
// Copies the 16-byte prefix shared by the four copy helpers below.
static void CopyBlock16(void *dst, const void *src)
{
    u8 *d = (u8 *)dst;
    const u8 *s = (const u8 *)src;
    for (u32 i = 0; i < 0x10; ++i)
        d[i] = s[i];
}
// Calls vtable slot 4 (the bool-returning second slot) of an object.
static bool CallSlot4(void *obj)
{
    void *vt = *(void **)obj;
    bool (*fn)(void *) = *(bool (**)(void *))((u8 *)vt + 4);
    return fn(obj);
}
// Calls vtable slot 0x18 with one argument.
static s32 CallSlot18(void *obj, u32 tag)
{
    void *vt = *(void **)obj;
    s32 (*fn)(void *, u32) = *(s32 (**)(void *, u32))((u8 *)vt + 0x18);
    return fn(obj, tag);
}
// Calls vtable slot 0x14 with two arguments.
static void CallSlot14(void *obj, u32 tag, u32 one)
{
    void *vt = *(void **)obj;
    void (*fn)(void *, u32, u32) = *(void (**)(void *, u32, u32))((u8 *)vt + 0x14);
    fn(obj, tag, one);
}
// Releases one slot of the 10-slot array: slot 0x1C of its vtable decides,
// then slot 0x10 is called with 0.
static void ReleaseSlot(u32 node)
{
    if (node == 0)
        return;
    void *vt = *(void **)node;
    if (!((bool (*)(void *))*(void **)((u8 *)vt + 0x1C))((void *)node))
        return;
    ((void (*)(void *, u32))*(void **)((u8 *)vt + 0x10))((void *)node, 0);
}
// Mirrors the lift's `lock xadd` decrement: returns the previous value.
static u32 AtomicDecrement(u32 *counter)
{
    return __atomic_fetch_sub(counter, 1, __ATOMIC_ACQ_REL);
}
// Releases the refcounted target held in a pair's +0x04 word: when the first
// atomic counter (+0x04) reaches zero the vtable slot 0 runs, and when the
// second (+0x08) reaches zero slot 1 runs (0x006AA360/0x006AA3D0 tail).
static void ReleaseRefPair(u32 target)
{
    if (target == 0)
        return;
    u32 *object = (u32 *)target;
    if (AtomicDecrement(&object[1]) != 0)
        return;
    ((void (*)(u32 *))((u32 *)object[0])[0])(object);
    if (AtomicDecrement(&object[2]) != 0)
        return;
    ((void (*)(u32 *))((u32 *)object[0])[1])(object);
}
// Calls a vtable slot directly: `slot` is the byte offset (0x80 -> index 0x20).
static u32 CallSlot80(void *object)
{
    u32 *vtable = (u32 *)*(u32 *)object;
    return ((u32 (*)(void *))vtable[0x80 / 4])(object);
}
// The 0x88888889 multiply/shift sequence of 0x00746B00, kept as exact
// arithmetic: high = (n * 0x88888889) >> 32, result = (high + n) >> 5 with the
// sign correction. The divisor it approximates is not established.
static s32 MagicIndexCount(u32 n)
{
    long long product = (long long)(s32)0x88888889 * (s32)n;
    s32 high = (s32)((unsigned long long)product >> 32);
    s32 sum = (s32)((u32)high + n);
    s32 shifted = sum >> 5;
    return shifted + ((u32)shifted >> 31);
}
// ---------------------------------------------------------------------------
// 005E5080 - task-node constructor.
//
// The inlined base constructor installs the clTaskBase vtable 0x00A101D0,
// sets kind 0x0E and links the node into the manager list; the function then
// installs the derived vtable 0x009B42E8 and allocates the 0x3D0-byte
// sub-object at +0x38.
// ---------------------------------------------------------------------------
// @lift 005E5080
// @this esi
// @class clTaskBase
// @branches 3
// @indirect 0
// @extra 0x00
void clTaskBase::InitTaskNode()
{
    kind = 0x0E;
    field08 = 0;
    listPrev = nullptr;
    listNext = nullptr;
    field14 = 0;
    field18w = 0;

    TaskListSet *root = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    if (root->headA8 == 0)
        root->headA8 = (u32)this;
    if (root->tailAC != 0) {
        *(u32 *)(root->tailAC + 0x10) = (u32)this;
        listPrev = (void *)root->tailAC;
    }
    root->tailAC = (u32)this;

    vtable = (void *)0x009B42E8;   // derived vtable, installed over the base's
    field30 = 0x0F;
    field2C = 0;
    field1Cb = 0;
    void *mem = OperatorNew(0x3D0);
    sub38 = mem ? Sub5E44D0(mem) : mem;
    field3Cb = 0;
}
// ---------------------------------------------------------------------------
// 005FDFE0 - bumps the sub-object's work counter and clamps it.
//
// `this` is clTaskBase, the counter belongs to the object at +0x04, so that
// offset is delegated rather than mirrored here.
// ---------------------------------------------------------------------------
// @lift 005FDFE0
// @this eax
// @class clTaskBase
// @branches 1
// @indirect 0
// @delegated 0x3B8
void clTaskBase::BumpWorkCounter()
{
    u32 *counter = (u32 *)((u8 *)sub04 + 0x3B8);
    if (++*counter > 0x5F5E0FF)
        *counter = 0x5F5E0FF;
}
// ---------------------------------------------------------------------------
// 00601A50 - resets the state word and, only when the node is completely
// empty (vtable and +04 both zero, i.e. not constructed), reprograms the
// pending state pair (8, value).
// ---------------------------------------------------------------------------
// @lift 00601A50
// @this eax
// @class clTaskBase
// @branches 2
// @indirect 0
// @extra 0x00
void clTaskBase::ResetState(u32 value)
{
    fieldFC = 0;
    if (vtable == nullptr && field04 == 0) {
        fieldF0 = 8;
        fieldF4 = value;
    }
}
// ---------------------------------------------------------------------------
// 006019A0 - starts stage A through the dispatch slot [0x00943740]; on a
// result of 1 the state becomes 3 and the call reports success.
// ---------------------------------------------------------------------------
// @lift 006019A0
// @this esi
// @class clTaskBase
// @branches 2
// @indirect 1
// @extra 0x20
bool clTaskBase::TryStartStageA(u32 arg)
{
    s32 result = ((s32 (*)(u32, s32, u32, void *, void *))g_taskDispatchA)(
        arg, -1, field108, (void *)0x006012E0, &field20);
    if (result == 1) {
        field100 = 3;
        return true;
    }
    return false;
}
// ---------------------------------------------------------------------------
// 00601A00 - starts stage B through the dispatch slot [0x00943748]; on a
// result of 1 the state becomes 4.
// ---------------------------------------------------------------------------
// @lift 00601A00
// @this esi
// @class clTaskBase
// @branches 1
// @indirect 1
// @extra 0x10, 0xC8, 0x10C
s32 clTaskBase::TryStartStageB()
{
    s32 result = ((s32 (*)(u32, s32, u32, void *, void *, void *, void *, void *))g_taskDispatchB)(
        fieldFC, -1, field108, &fieldC8, &field10C, (void *)0x009B5518,
        (void *)0x00601330, &field10);
    if (result == 1)
        field100 = 4;
    return result;
}
// ---------------------------------------------------------------------------
// 006034A0 - platform gate: when the platform check passes, arms the node
// (0x5C = 2, 0x60 = 1, 0x70 = 0) and reports success.
// ---------------------------------------------------------------------------
// @lift 006034A0
// @this esi
// @class clTaskBase
// @branches 1
// @indirect 0
bool clTaskBase::StartPlatformTask()
{
    if (!Sub71CB20())
        return false;
    field5C = 2;
    field60 = 1;
    field70 = 0;
    return true;
}
// ---------------------------------------------------------------------------
// 0069F9E0 - initialises 20 records of 8 bytes starting at object + 0x5D0:
// first byte 1, the remaining seven bytes 0.
//
// The object pointer arrives in eax (custom ABI), so this is a free function
// with the object as an explicit parameter.
// ---------------------------------------------------------------------------
// @lift 0069F9E0
// @this none (object pointer arrives in eax)
// @branches 1
// @indirect 0
void InitSlotRecords(void *object)
{
    u8 *record = (u8 *)object + 0x5D0;
    for (int i = 0; i < 20; ++i) {
        record[0] = 1;
        for (int j = 1; j < 8; ++j)
            record[j] = 0;
        record += 8;
    }
}
// ---------------------------------------------------------------------------
// 006CF780 - clears seven 0x34-byte records at +0x48 (each a zeroed 0x30-byte
// body plus a zero float) and then runs the two follow-up initialisers.
// ---------------------------------------------------------------------------
// @lift 006CF780
// @this esi
// @class clTaskBase
// @branches 1
// @indirect 0
// @extra 0x48
void clTaskBase::InitRecords()
{
    u8 *record = (u8 *)&field48;
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 0x30; j += 4)
            *(u32 *)(record + j) = 0;
        *(float *)(record + 0x30) = 0.0f;
        record += 0x34;
    }
    Sub6CF7D0(this);
    Sub6CFE60(this);
}
// ---------------------------------------------------------------------------
// 00676670 - allocates the 0x1E8-byte sub-object and stores the initialised
// pointer at +0x00 (a failed allocation stores null).
// ---------------------------------------------------------------------------
// @lift 00676670
// @this esi
// @class clTaskBase
// @branches 1
// @indirect 0
// @extra 0x00
void clTaskBase::CreateSubObject()
{
    void *mem = OperatorNew(0x1E8);
    field00 = mem ? (u32)Sub675A60(mem) : 0;
}
// ---------------------------------------------------------------------------
// 00690910 - allocates the 0xC3C-byte task object, constructs it and stores
// the result through the caller's out slot.
//
// Custom ABI: argument in esi, out slot in edi; the function returns the out
// slot pointer (the guest leaves edi in eax).
// ---------------------------------------------------------------------------
// @lift 00690910
// @this none (argument in esi, out slot in edi)
// @branches 1
// @indirect 0
void **CreateTaskObject(void *arg, void **out)
{
    (void)arg;  // the guest only saves it in esi around the call; the callee reads no stack argument
    void *mem = OperatorNew(0xC3C);
    if (mem) {
        ((clTaskBase *)mem)->InitTaskPools();
        *out = mem;
    } else {
        *out = nullptr;
    }
    return out;
}
// ---------------------------------------------------------------------------
// 006AC7B0 - constructor of the small object owning a FileResource-family
// sub-object: float +0x04 = 0, byte +0x08 = 1, then the sub-object is allocated
// (0x12C bytes) and initialised.
// ---------------------------------------------------------------------------
// @lift 006AC7B0
// @this esi
// @class clTaskBase
// @branches 1
// @indirect 0
// @extra 0x00, 0x04
void clTaskBase::InitFileResource()
{
    field04f = 0.0f;
    field00 = 0;
    field08b = 1;
    void *mem = OperatorNew(0x12C);
    field00 = mem ? (u32)Sub6AC450(mem) : 0;
}
// ---------------------------------------------------------------------------
// 0072D9E0 - constructor of the 0x78-byte named block: clear the scalar
// fields, build the string at +0x68 { 0, capacity 0x20, size 0 }, clear the
// 0x44-byte region at +0x10.
// ---------------------------------------------------------------------------
// @lift 0072D9E0
// @this ebx ([ebp+8])
// @class NamedBlock
// @branches 0
// @indirect 0
// @extra 0x00, 0x10, 0x68, 0x6C, 0x70
NamedBlock::NamedBlock()
{
    field00 = 0;
    field04 = 0;
    field08 = 0;
    field0C = 0;
    field54 = 0;
    field58 = 0;
    field5C = 0;
    field60 = 0;
    field64 = 0;
    field68 = 0;
    field6C = 0x20;
    field70 = 0;
    Sub4BA630(&field68);
    field74 = 0;
    Memset(&field10, 0, 0x44);
}
// ---------------------------------------------------------------------------
// 00744CA0 - constructor of the big buffer owner: clear the front
// bookkeeping, init the three-dword sub-object at +0x414, clear the
// 0x10000-byte data area at +0x424 and the trailing flag.
// ---------------------------------------------------------------------------
// @lift 00744CA0
// @this edi ([ebp+8])
// @class BigBuffer
// @branches 0
// @indirect 0
// @extra 0x00, 0x414, 0x418, 0x41C, 0x424
BigBuffer::BigBuffer()
{
    field00 = 0;
    field04 = 0;
    field08b = 0;
    field0C = 0;
    field410 = 0;
    field414 = 0;
    field418 = 0;
    field41C = 0;
    ((GrowVector *)&field414)->GrowElements();
    Memset(&data424, 0, 0x10000);
    field10424b = 0;
}
// ---------------------------------------------------------------------------
// 00747E10 - constructor of the task parameter block: clear the front
// fields, build the string at +0x10, fill the two limit pairs (0x5B8D7F)
// and the scale read from 0x0094677C.
// ---------------------------------------------------------------------------
// @lift 00747E10
// @this ebx ([ebp+8])
// @class TaskParams
// @branches 0
// @indirect 0
// @extra 0x00, 0x10, 0x14, 0x18, 0x3C
TaskParams::TaskParams()
{
    field00 = 0;
    field04 = 0;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field14 = 0x20;
    field18 = 0;
    Sub4BA630(&field10);
    field1C = 0;
    field20 = 0;
    field28w = 0;
    field24 = 0x5B8D7F;
    field2C = 0;
    field30 = 0;
    field38w = 0;
    field34 = 0x5B8D7F;
    field3Cf = g_taskParamScale;
    field40 = 0;
    field44 = 0;
    field48 = 0;
    field4C = 0;
}
// ---------------------------------------------------------------------------
// 00605140 - lobby/registry state check: when the lobby flag is set, copy the
// 7 dwords of the active 0x638-byte registry entry (+0x114) into +0x88; then
// when the byte at +0x8C is neither 0 nor 0x30, enter state 6 and report
// true.
// ---------------------------------------------------------------------------
// @lift 00605140
// @this edi
// @class clTaskBase
// @branches 4
// @indirect 0
// @extra 0x88
bool clTaskBase::CheckLobbyState()
{
    if (g_lobbyFlag != 0) {
        u8 *entry = (u8 *)(g_lobbyTable + (u32)g_lobbyIndex * 0x638);
        if (entry != nullptr)
            Sub8B0450(&field88, 7, entry + 0x114);
    }
    if (field8Cb != 0 && field8Cb != 0x30) {
        field11Cb = 0;
        field04 = 6;
        field11Bb = 1;
        return true;
    }
    return false;
}
// ---------------------------------------------------------------------------
// 0084C3E0 - builds the mip-size chain: base dimension 1 at +0x04, and every
// following level at +0x08..+0x28 is four times the previous one. The
// sub-object at +0x4C is initialised first, the float fields are cleared.
// ---------------------------------------------------------------------------
// @lift 0084C3E0
// @this edi
// @class MipTable
// @branches 0
// @indirect 0
// @extra 0x00, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x4C
void MipTable::Init()
{
    Sub84C2F0(&field4C);
    field58 = 0;
    field2Cf = 0.0f;
    field48 = 0;
    field30f = 0.0f;
    field44 = 0;
    field34f = 0.0f;
    field00 = 0;
    field38f = 0.0f;
    field3Cf = 0.0f;
    field04 = 1;
    field40f = 0.0f;
    u32 v = field04;
    v *= 4;
    field08 = v;
    v *= 4;
    field0C = v;
    v *= 4;
    field10 = v;
    v *= 4;
    field14 = v;
    v *= 4;
    field18 = v;
    v *= 4;
    field1C = v;
    v *= 4;
    field20 = v;
    v *= 4;
    field24 = v;
    v *= 4;
    field28 = v;
}
// ---------------------------------------------------------------------------
// 008F1980 - constructs the object returned by 0x8E49D0, installs its primary
// vtable 0x00A14EF8 and the secondary vtable 0x00A15C54 at +0x68, and clears
// the tail +0x6C..+0xC8.
// ---------------------------------------------------------------------------
// @lift 008F1980
// @this eax (new object returned by 0x8E49D0)
// @class ObjectA14EF8
// @branches 0
// @indirect 0
// @extra 0x00
ObjectA14EF8 *CreateObjectA14EF8(void *owner)
{
    ObjectA14EF8 *o = (ObjectA14EF8 *)Sub8E49D0(owner);
    o->vtable = (void *)0x00A14EF8;
    o->vtable2 = (void *)0x00A15C54;
    o->field6C = 0;
    o->field70 = 0;
    o->field74 = 0;
    o->field78 = 0;
    o->field7C = 0;
    o->field80 = 0;
    o->field84 = 0;
    o->field88 = 0;
    o->field8C = 0;
    o->field90 = 0;
    o->field94 = 0;
    o->field98 = 0;
    o->field9C = 0;
    o->fieldA0 = 0;
    o->fieldA4 = 0;
    o->fieldA8 = 0;
    o->fieldAC = 0;
    o->fieldB0 = 0;
    o->fieldB4 = 0;
    o->fieldB8 = 0;
    o->fieldBC = 0;
    o->fieldC0w = 0;
    o->fieldC4 = 0;
    o->fieldC8 = 0;
    return o;
}
// ---------------------------------------------------------------------------
// The manager-node constructors below all repeat one template: install the
// clTaskBase vtable 0x00A101D0, set the type kind, zero the link words, append
// the node to its per-type list in the task manager, then install the derived
// vtable and the class-specific fields. The list append is LinkTaskNode, so
// +0x0C/+0x10 are delegated in every annotation.
// ---------------------------------------------------------------------------
// 006093D0 - node type with the derived vtable 0x009BAD28, list pair at
// manager +0x00/+0x04.
// @lift 006093D0
// @this eax
// @class clTaskBase
// @branches 2
// @indirect 0
// @delegated 0x0C, 0x10
// @extra 0x00
void clTaskBase::Init_9BAD28()
{
    TaskListSet *lists = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    kind = 0;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    LinkTaskNode(this, &lists->head00, &lists->tail04);
    vtable = (void *)0x009BAD28;
    field30 = 0x0F;
    field2C = 0;
    field1Cb = 0;
    field38 = 0xFFFFFFFF;
    field3C = 0x6F;
    field40 = 0x6F;
    field44 = 0x6F;
    field48 = 0x6F;
    field4C = 0x6F;
    field50 = 0;
    field54 = 1;
    field58b = 0;
}
// 006119D0 - node type with the derived vtable 0x009BB4E4, list pair at
// manager +0x48/+0x4C; the three limit words are -1.
// @lift 006119D0
// @this eax
// @class clTaskBase
// @branches 2
// @indirect 0
// @delegated 0x0C, 0x10
// @extra 0x00
void clTaskBase::Init_9BB4E4()
{
    TaskListSet *lists = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    kind = 6;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    LinkTaskNode(this, &lists->head48, &lists->tail4C);
    vtable = (void *)0x009BB4E4;
    field30 = 0x0F;
    field2C = 0;
    field1Cb = 0;
    field38 = 0;
    field3C = 0xFFFFFFFF;
    field40 = 0xFFFFFFFF;
    field44b = 0;
    field48 = 0;
    field4C = 0;
    field50 = 0;
    field54 = 0;
    field58 = 0;
    field5C = 0;
}
// 0061BA50 - node type with the derived vtable 0x009BC4F4, list pair at
// manager +0x24/+0x28; a float at +0x38 and a 0x32 limit at +0x30.
// @lift 0061BA50
// @this eax
// @class clTaskBase
// @branches 2
// @indirect 0
// @delegated 0x0C, 0x10
// @extra 0x00, 0x38
void clTaskBase::Init_9BC4F4()
{
    TaskListSet *lists = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    kind = 3;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    LinkTaskNode(this, &lists->head24, &lists->tail28);
    field38f = 0.0f;
    vtable = (void *)0x009BC4F4;
    field1C = 0;
    field20 = 0;
    field24 = 0;
    field28 = 0;
    field2C = 0xFFFFFFFF;
    field30 = 0x32;
    field34b = 0;
}
// 00747E80 - node type with the derived vtable 0x009F420C, list pair at
// manager +0x24/+0x28; embeds the task parameter block at +0x48.
// @lift 00747E80
// @this esi
// @class clTaskBase
// @branches 2
// @indirect 0
// @delegated 0x0C, 0x10
// @extra 0x00, 0x48
void clTaskBase::Init_9F420C()
{
    TaskListSet *lists = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    kind = 3;
    field08 = 2;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    LinkTaskNode(this, &lists->head24, &lists->tail28);
    vtable = (void *)0x009F420C;
    field30 = 0x0F;
    field2C = 0;
    field1Cb = 0;
    field38 = 0;
    field3C = 0;
    field40 = 0;
    field44 = 0;
    new (params48) TaskParams();
    field98w = 0;
    field9C = 0;
}
// 00795090 - node type with the derived vtable 0x009FA4FC, list pair at
// manager +0x00/+0x04.
// @lift 00795090
// @this eax
// @class clTaskBase
// @branches 2
// @indirect 0
// @delegated 0x0C, 0x10
// @extra 0x00
void clTaskBase::Init_9FA4FC()
{
    TaskListSet *lists = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    kind = 0;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    LinkTaskNode(this, &lists->head00, &lists->tail04);
    vtable = (void *)0x009FA4FC;
    field1C = 0;
    field20 = 0;
    field24 = 0;
}
// 0076DBA0 - node type with the derived vtable 0x009F5F94, list pair at
// manager +0x9C/+0xA0.
// @lift 0076DBA0
// @this eax
// @class clTaskBase
// @branches 2
// @indirect 0
// @delegated 0x0C, 0x10
// @extra 0x00
void clTaskBase::Init_9F5F94()
{
    TaskListSet *lists = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    kind = 0x0D;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    LinkTaskNode(this, &lists->head9C, &lists->tailA0);
    vtable = (void *)0x009F5F94;
    field30 = 0x0F;
    field2C = 0;
    field1Cb = 0;
    field38 = 0;
    field3C = 0;
    field40 = 0xFFFFFFFF;
    field44b = 0;
}
// 0076E310 - node type with the derived vtable 0x009F6024, list pair at
// manager +0x9C/+0xA0; clears the 0x80-dword block at +0x44 with rep stosd.
// @lift 0076E310
// @this edx
// @class clTaskBase
// @branches 2
// @indirect 0
// @delegated 0x0C, 0x10
// @extra 0x00, 0x44
void clTaskBase::Init_9F6024()
{
    TaskListSet *lists = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    kind = 0x0D;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    LinkTaskNode(this, &lists->head9C, &lists->tailA0);
    vtable = (void *)0x009F6024;
    field2C = 0;
    field30 = 0x0F;
    field1Cb = 0;
    field38 = 0;
    field3C = 0;
    field40 = 0;
    field244b = 0;
    u32 *p = &field44;
    for (int i = 0; i < 0x80; ++i)
        p[i] = 0;
}
// 0076E9C0 - node type with the derived vtable 0x009F60A0, list pair at
// manager +0x9C/+0xA0.
// @lift 0076E9C0
// @this eax
// @class clTaskBase
// @branches 2
// @indirect 0
// @delegated 0x0C, 0x10
// @extra 0x00
void clTaskBase::Init_9F60A0()
{
    TaskListSet *lists = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    kind = 0x0D;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    LinkTaskNode(this, &lists->head9C, &lists->tailA0);
    vtable = (void *)0x009F60A0;
    field30 = 0x0F;
    field2C = 0;
    field1Cb = 0;
    field38 = 0;
    field3C = 0;
    field40 = 0;
    field44b = 0;
}
// 007CEB50 - node type with the derived vtable 0x00A04AC4, list pair at
// manager +0x00/+0x04; the constructor argument is stored at +0x1C.
// @lift 007CEB50
// @this eax
// @class clTaskBase
// @branches 2
// @indirect 0
// @delegated 0x0C, 0x10
// @extra 0x00
void clTaskBase::Init_A04AC4(u32 arg)
{
    TaskListSet *lists = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    kind = 0;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    LinkTaskNode(this, &lists->head00, &lists->tail04);
    vtable = (void *)0x00A04AC4;
    field1C = arg;
}
// 006900E0 - node type with the derived vtable 0x009D8940, list pair at
// manager +0x60/+0x64; float block, a 4-byte heap cell at +0x68 and a
// refcounted pair at +0x6C.
// @lift 006900E0
// @this esi
// @class clTaskBase
// @branches 4
// @indirect 0
// @delegated 0x0C, 0x10
// @extra 0x00, 0x24
void clTaskBase::Init_9D8940()
{
    TaskListSet *lists = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    TaskFloatBlock *f = (TaskFloatBlock *)((u8 *)this + 0x24);
    kind = 8;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    LinkTaskNode(this, &lists->head60, &lists->tail64);
    vtable = (void *)0x009D8940;
    field1C = 0;
    field20 = 0;
    f->f5C = 0.0f;
    f->f58 = 0.0f;
    f->f54 = 0.0f;
    f->f50 = 0.0f;
    f->f48 = 0.0f;
    f->f44 = 0.0f;
    f->f40 = 0.0f;
    f->f3C = 0.0f;
    f->f34 = 0.0f;
    f->f30 = 0.0f;
    f->f2C = 0.0f;
    f->f28 = 0.0f;
    f->f60 = 1.0f;
    f->f4C = 1.0f;
    f->f38 = 1.0f;
    f->f24 = 1.0f;
    field64b = 1;
    field68 = (u32)OperatorNew(4);
    field6C = 0;
    if (field68 != 0) {
        u32 *pair = (u32 *)OperatorNew(8);
        if (pair) {
            pair[0] = 1;
            pair[1] = 0;
        }
        field6C = (u32)pair;
    }
    f->f54 = 0.0f;
    f->f58 = g_taskDefaultScale;
    f->f5C = 0.0f;
    f->f24 = 0.0f;
    f->f38 = 0.0f;
    f->f4C = 0.0f;
}
// ---------------------------------------------------------------------------
// 008AF050 - classifies one lobby entry: 3 when both the state byte (>= 0x13)
// and the stage byte (>= 0x30) are past their thresholds, otherwise 1 for
// stage < 0x20 and 2 otherwise.
// ---------------------------------------------------------------------------
// @lift 008AF050
// @this none (entry index arrives in eax)
// @branches 2
// @indirect 0
u32 ClassifyLobbyEntry(u32 raw)
{
    u32 index = (u8)raw;
    u8 *state = (u8 *)&g_lobbyState + index * 0x638;
    u8 *stage = (u8 *)&g_lobbyStage + index * 0x638;
    if (*state >= 0x13 && *stage >= 0x30)
        return 3;
    return *stage < 0x20 ? 1 : 2;
}
// ---------------------------------------------------------------------------
// 00401190 - flushes the active sub-object: only when the byte at +0x00 is
// set, and only when the sub-object's vtable slot +0x50 reports work done, is
// the owner passed on to 0x004018A0.
// ---------------------------------------------------------------------------
// @lift 00401190
// @this esi
// @class clTaskBase
// @branches 2
// @indirect 1
// @extra 0x00
void clTaskBase::FlushActiveSub()
{
    if (field00b == 0)
        return;
    void *sub = sub04;
    void *vt = *(void **)sub;
    s32 (*fn)(void *) = *(s32 (**)(void *))((u8 *)vt + 0x50);
    if (fn(sub) == 0)
        return;
    Sub4018A0(this);
}
// ---------------------------------------------------------------------------
// 00672700 - resolves the current slot: -1 when the sub-object at +0xC40 is
// absent or marked -1, when +0xC44 is null; otherwise tail-calls the +0x80
// virtual slot of the object at +0xC44.
// ---------------------------------------------------------------------------
// @lift 00672700
// @this ecx
// @class clTaskBase
// @branches 3
// @indirect 0
// @extra 0xC40, 0xC44 (the lift addresses them as c->ecx + N, not _r_ecx + N)
s32 clTaskBase::QuerySlot()
{
    u8 *sub = (u8 *)fieldC40;
    if (!sub)
        return -1;
    if (*(u32 *)(sub + 0xA8) == 0xFFFFFFFF)
        return -1;
    if (fieldC44 == 0)
        return -1;
    void *obj = (void *)fieldC44;
    void *vt = *(void **)obj;
    s32 (*fn)(void *) = *(s32 (**)(void *))((u8 *)vt + 0x80);
    return fn(obj);
}
// ---------------------------------------------------------------------------
// 00803640 - takes the first non-zero slot of the 10-slot queue at +0x08:
// moves it to +0x04, clears it and returns its index; 10 when all are zero.
// ---------------------------------------------------------------------------
// @lift 00803640
// @this edx
// @class CompactQueue
// @branches 2
// @extra 0x08
u32 CompactQueue::TakeFirst()
{
    for (u32 i = 0; i < 10; ++i) {
        if (slots[i] != 0) {
            field04 = slots[i];
            slots[i] = 0;
            return i;
        }
    }
    return 10;
}
// ---------------------------------------------------------------------------
// 006022D0 - rewrites a run of UTF-16 digits in place: every code unit in
// '0'..'9' is shifted by -0x120. Returns the number of units scanned.
// ---------------------------------------------------------------------------
// @lift 006022D0
// @this none (text in edx, count in esi)
// @branches 4
// @indirect 0
u32 ConvertDigitRun(u16 *text, s32 count)
{
    u32 i = 0;
    if (count <= 0)
        return i;
    for (; i < (u32)count; ++i) {
        u16 ch = text[i];
        if (ch >= 0x30 && ch <= 0x39)
            text[i] = (u16)(ch + 0xFFFFFEE0);
    }
    return i;
}
// ---------------------------------------------------------------------------
// 0061B0A0 - checks the 8-byte tag "PLAYDEMO" and then the u16 at +8 against
// the owner's +0x94. Returns false only for a full match; a null or
// non-matching tag returns true.
// ---------------------------------------------------------------------------
// @lift 0061B0A0
// @this ecx
// @class clTaskBase
// @branches 9
// @indirect 0
bool clTaskBase::IsPlayDemoTag(const char *tag)
{
    if (tag == nullptr)
        return true;
    if (tag[0] != 'P' || tag[1] != 'L' || tag[2] != 'A' || tag[3] != 'Y' ||
        tag[4] != 'D' || tag[5] != 'E' || tag[6] != 'M' || tag[7] != 'O')
        return true;
    return *(const u16 *)(tag + 8) != field94w;
}
// ---------------------------------------------------------------------------
// 005FFB90 - stores `value` into +0x370 and +0x08, clamping each to
// 0x157529FF (signed comparison, as the lift's jg/jle require).
// ---------------------------------------------------------------------------
// @lift 005FFB90
// @this ecx
// @class clTaskBase
// @branches 2
// @indirect 0
void clTaskBase::ClampPair(u32 value)
{
    const u32 kMax = 0x157529FF;
    field370 = value;
    field370 = (s32)value > (s32)kMax ? kMax : field370;
    field08 = value;
    if ((s32)value > (s32)kMax)
        field08 = kMax;
}
// ---------------------------------------------------------------------------
// 00832470 - node constructor for the 0x1A8-byte object: nine 0x1A8-byte
// elements are constructed (ctor 0x008314E0, arg 0x00625D90), then the tail
// fields +0xEE8..+0xF1C are set (self pointer, zeros, two float constants).
// ---------------------------------------------------------------------------
// @lift 00832470
// @this esi
// @class clTaskBase
// @branches 0
// @indirect 0
void clTaskBase::Init_832470()
{
    ArrayConstruct(this, 0x1A8, 9, (void (*)(void *))0x008314E0, (void *)0x00625D90);
    NodeTail *tail = (NodeTail *)this;
    tail->fEF0 = 0.0f;
    tail->fEF4 = 0.0f;
    fieldEEC = 0;
    fieldEF8 = 0;
    fieldEFC = 0;
    fieldF00w = 0;
    fieldEE8 = (u32)this;
    tail->fF0C = 0.0f;
    tail->fF08 = 0.0f;
    tail->fF04 = 0.0f;
    fieldF18b = 1;
    tail->fF10 = g_constA176EC;
    tail->fF14 = 0.0f;
    tail->fF1C = g_const992374;
}
// ---------------------------------------------------------------------------
// 0064B760 - constructor of the 7-element block: constructs the seven
// 0x10-byte elements (ctor 0x00418B50, arg 0x00625D90), clears the float
// block at +0x7C and runs the geometric initialiser 0x0064B7D0.
// ---------------------------------------------------------------------------
// @lift 0064B760
// @this eax
// @class Sub64B760
// @branches 0
// @indirect 0
Sub64B760::Sub64B760()
{
    ArrayConstruct(this, 0x10, 7, (void (*)(void *))0x00418B50, (void *)0x00625D90);
    FloatView64B760 *v = (FloatView64B760 *)this;
    v->f88 = 0.0f;
    v->f84 = 0.0f;
    v->f80 = 0.0f;
    v->f7C = 0.0f;
    v->f98 = 0.0f;
    v->f94 = 0.0f;
    v->f90 = 0.0f;
    v->f8C = 0.0f;
    v->fA8 = 0.0f;
    v->fA4 = 0.0f;
    v->fA0 = 0.0f;
    v->f9C = 0.0f;
    ((clTaskBase *)this)->InitVectorBlock();    // 0x0064B7D0
}
// ---------------------------------------------------------------------------
// 00608DA0 - syncs one render handle: when the handle at +0x0C is valid, the
// device exists and the handle is still live, the handle is released with a
// zero argument; then the view at +0x00 gets its fixed slot values and the
// system flag block is armed.
// ---------------------------------------------------------------------------
// @lift 00608DA0
// @this esi
// @class clTaskBase
// @branches 4
// @indirect 0
// @extra 0x00
void clTaskBase::SyncRenderState()
{
    if (field0C != 0xFFFFFFFF && g_renderDevice != 0 && Sub4B7D70((void *)field0C))
        Sub76A540((void *)field0C, 0);

    RenderView *view = (RenderView *)field00;
    view->slot3C = 0x6F;
    view->slot40 = 0x6F;
    view->slot44 = 0x6F;
    view->slot48 = 0x6F;
    view->slot4C = 0x6F;
    view->slot38 = 0xFFFFFFFF;

    u8 *flags = (u8 *)g_systemFlags;
    if (flags[0x79] == 1)
        flags[0x7B] = 1;
}
// ---------------------------------------------------------------------------
// 00725070 - starts the target when it is ready: the request's target must
// exist and have +0x114 set; then +0xF4 is armed, the sub-object at +0x84 is
// notified and the +0xD4 virtual slot is invoked with (0x2126088E, 1). The
// request flag at +0x04 is always set on the way out.
// ---------------------------------------------------------------------------
// @lift 00725070
// @this edi
// @class clTaskBase
// @branches 2
// @indirect 1
void clTaskBase::StartIfReady(void *request)
{
    StartRequest *req = (StartRequest *)request;
    clTaskBase *self = (clTaskBase *)req->target;
    if (!self)
        return;
    if (self->field114b != 0) {
        Sub885CC0((void *)self->field84);
        self->fieldF4 = 1;
        void *vt = (void *)self->fieldD4;
        void (*fn)(void *, u32, u32) = *(void (**)(void *, u32, u32))((u8 *)vt + 0x14);
        fn((void *)((u8 *)self + 0xD4), 0x2126088E, 1);
    }
    req->flag04 = 1;
}
// ---------------------------------------------------------------------------
// 00668DF0 - the task-object constructor body: stores the owner argument at
// +0x00, allocates the 0x14-byte sub-object at +0x04, builds the name buffer
// at +0x9C, constructs the four 0xC-byte elements at +0xF0, initialises the
// 0x1A4 sub-object, seeds the two limit groups (0x14 / 0x186 with -1 marks)
// and clears the rest. The object is at least 0x358 bytes.
// ---------------------------------------------------------------------------
// @lift 00668DF0
// @this ebx ([ebp+8]; the argument is at [ebp+0xC])
// @class clTaskBase
// @branches 1
// @indirect 0
// @extra 0x00
// @delegated 0x8, 0xc, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34, 0x38, 0x3c, 0x40, 0x44, 0x48, 0x4c, 0x50, 0x54, 0x58, 0x5c, 0x60, 0x64, 0x68, 0x6c, 0x70, 0x74, 0x78, 0x7c, 0x80, 0x84, 0x88, 0x8c, 0x90, 0x94, 0x98, 0x12c, 0x130, 0x134, 0x138, 0x13c, 0x140, 0x144, 0x148, 0x14c, 0x150, 0x154, 0x158, 0x15c, 0x160, 0x164, 0x168, 0x16c, 0x170, 0x174, 0x178, 0x17c, 0x180, 0x184, 0x188, 0x18c, 0x190, 0x194, 0x198, 0x19c, 0x1a0
void clTaskBase::InitTaskObject(void *arg)
{
    field00 = (u32)arg;
    u32 *cell = (u32 *)OperatorNew(0x14);
    if (cell) {
        cell[0] = 0;
        cell[1] = 0;
        cell[2] = 0;
        ((u8 *)cell)[0x10] = 0;
    }
    sub04 = cell;

    // Name buffer at +0x9C: { ptr = 0, capacity = 0x20, size = 0 }.
    u32 *name = (u32 *)((u8 *)this + 0x9C);
    name[0] = 0;
    name[1] = 0x20;
    name[2] = 0;
    Sub4BA630(name);

    // Float block +0xB4..+0x328 is zeroed by x87 stores, except the
    // 0x1A4..0x22B window, which the guest clears with a real Memset call.
    ClearRange(this, 0xB4, 0x1A4 - 0xB4);
    Memset((u8 *)this + 0x1A4, 0, 0x88);
    ClearRange(this, 0x22C, 0x328 - 0x22C + 4);
    fieldA8 = 0xFFFFFFFF;
    fieldAC = 0xFFFFFFFF;
    fieldB0 = 0;
    fieldC4 = 0;
    fieldC8 = 0;
    fieldD8 = 0;
    fieldE8 = 0x50;
    fieldEC = 0;

    // Four 0xC-byte elements at +0xF0 (ctor 0x00431230, arg 0x00625D90).
    ArrayConstruct((u8 *)this + 0xF0, 0x0C, 4, (void (*)(void *))0x00431230, (void *)0x00625D90);
    field124w = 0;
    Sub66E6E0((void *)((u8 *)this + 0x1A4));

    field32C = 0xFFFFFFFF;
    field330 = 0x14;
    field334 = 0x186;
    field338 = 0x14;
    field33C = 0x186;
    *(float *)((u8 *)this + 0x340) = 1.0f;
    field344 = 0xFFFFFFFF;
    field348 = 0x14;
    field34C = 0x186;
    field350 = 0x14;
    field354 = 0x186;
    *(float *)((u8 *)this + 0x358) = 1.0f;

    ClearRange(this, 0x08, 0x90);
    field120 = 0xFFFFFFFF;
    ClearRange(this, 0xF0, 0x30);
    field128 = 0;
}
// ---------------------------------------------------------------------------
// 00601360 - initialises the state band of a task node: clears +0x20..+0xEF
// and the 0x64-byte name buffer at +0x10C, then programs the state words
// (+0x10/+0x18 = -1, +0xF4 = 10, +0xF8 = 6, +0xFC = 2, +0x108 = 0x01000000).
// ---------------------------------------------------------------------------
// @lift 00601360
// @this esi
// @class clTaskBase
// @branches 0
// @indirect 0
// @extra 0x20, 0x10C
void clTaskBase::InitStateBand()
{
    Memset((u8 *)this + 0x20, 0, 0xD0);
    field10 = 0xFFFFFFFF;
    field14 = 0;
    field18 = 0xFFFFFFFF;
    field1C = 0;
    fieldF0 = 0;
    fieldF4 = 0xA;
    fieldF8 = 6;
    fieldFC = 2;
    field100 = 0;
    field104 = 0;
    field108 = 0x1000000;
    Memset((u8 *)this + 0x10C, 0, 0x64);
}
// ---------------------------------------------------------------------------
// 0069DB20 - dispatches vtable slot 6 (+0x18) of every registered event
// object whose bit is set. The event set comes from [0x00EAEE94]; a non-zero
// busy byte at +0x430 stops the walk. For each element the bit is
// (1 % bitCount) of the bitmap at +0x480, word index 1 / bitCount.
// ---------------------------------------------------------------------------
// @lift 0069DB20
// @this none (the EventSlotSet is the global [0x00EAEE94]; eax is scratch afterwards)
// @class EventSlotSet
// @branches 4
// @indirect 1
void EventSlotSet::DispatchSlot18()
{
    EventSlotSet *self = (EventSlotSet *)g_eventManager;
    if (self->busy430 != 0)
        return;
    for (u32 i = 0; i < self->count28; ++i) {
        EventSlotEntry *e = (EventSlotEntry *)((u32 *)self->entries2C)[i];
        u32 word = 1 / e->bitCount;         // div: quotient selects the bitmap word
        u32 mask = 1u << (1 % e->bitCount); // remainder selects the bit
        if ((e->bitmap[word] & mask) != 0) {
            void (*fn)(EventSlotEntry *) = ((void (**)(EventSlotEntry *))e->vtable)[6];
            fn(e);
        }
    }
}
// ---------------------------------------------------------------------------
// 0069DB90 - as 0069DB20 but on `this` directly and dispatching slot 7
// (+0x1C).
// ---------------------------------------------------------------------------
// @lift 0069DB90
// @this ecx
// @class EventSlotSet
// @branches 4
// @indirect 1
// @extra 0x2C
void EventSlotSet::DispatchSlot1C()
{
    if (busy430 != 0)
        return;
    for (u32 i = 0; i < count28; ++i) {
        EventSlotEntry *e = (EventSlotEntry *)((u32 *)entries2C)[i];
        u32 word = 1 / e->bitCount;
        u32 mask = 1u << (1 % e->bitCount);
        if ((e->bitmap[word] & mask) != 0) {
            void (*fn)(EventSlotEntry *) = ((void (**)(EventSlotEntry *))e->vtable)[7];
            fn(e);
        }
    }
}
// ---------------------------------------------------------------------------
// 0069DC00 - as 0069DB20 but on `this` directly and dispatching slot 8
// (+0x20).
// ---------------------------------------------------------------------------
// @lift 0069DC00
// @this ecx
// @class EventSlotSet
// @branches 4
// @indirect 1
// @extra 0x2C
void EventSlotSet::DispatchSlot20()
{
    if (busy430 != 0)
        return;
    for (u32 i = 0; i < count28; ++i) {
        EventSlotEntry *e = (EventSlotEntry *)((u32 *)entries2C)[i];
        u32 word = 1 / e->bitCount;
        u32 mask = 1u << (1 % e->bitCount);
        if ((e->bitmap[word] & mask) != 0) {
            void (*fn)(EventSlotEntry *) = ((void (**)(EventSlotEntry *))e->vtable)[8];
            fn(e);
        }
    }
}
// ---------------------------------------------------------------------------
// 0069DC70 - as 0069DB20 but on `this` directly and dispatching slot 9
// (+0x24).
// ---------------------------------------------------------------------------
// @lift 0069DC70
// @this ecx
// @class EventSlotSet
// @branches 4
// @indirect 1
// @extra 0x2C
void EventSlotSet::DispatchSlot24()
{
    if (busy430 != 0)
        return;
    for (u32 i = 0; i < count28; ++i) {
        EventSlotEntry *e = (EventSlotEntry *)((u32 *)entries2C)[i];
        u32 word = 1 / e->bitCount;
        u32 mask = 1u << (1 % e->bitCount);
        if ((e->bitmap[word] & mask) != 0) {
            void (*fn)(EventSlotEntry *) = ((void (**)(EventSlotEntry *))e->vtable)[9];
            fn(e);
        }
    }
}
// ---------------------------------------------------------------------------
// 006A0E60 - node type with the derived vtable 0x009DA024, list pair at
// manager +0x9C/+0xA0; the scene root's +0x4464 word is cleared last.
// ---------------------------------------------------------------------------
// @lift 006A0E60
// @this eax
// @class clTaskBase
// @branches 2
// @indirect 0
// @delegated 0x0C, 0x10
// @extra 0x00
void clTaskBase::Init_9DA024()
{
    TaskListSet *lists = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    kind = 0x0D;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    LinkTaskNode(this, &lists->head9C, &lists->tailA0);
    vtable = (void *)0x009DA024;
    field30 = 0x0F;
    field2C = 0;
    field1Cb = 0;
    field38 = 0;
    ((u32 *)(size_t)g_sceneRoot)[0x4464 / 4] = 0;  // render manager field +0x4464
}
// ---------------------------------------------------------------------------
// 0076B640 - programs the effect state from an id and a float: stores the id
// at +0x04, two bytes drawn from the 4-byte id table at +0x08/+0x09, the float
// at +0xA0 and a 0x1770 timeout at +0xA8 (cleared when the byte at +0x08 is
// 0), then tail-dispatches the handler registered for that byte.
// ---------------------------------------------------------------------------
// @lift 0076B640
// @this none (state object from [0x00EAEEA8]; id in eax, float at [ebp+8])
// @branches 1
// @indirect 1
void SetEffectParams(u32 id, float value)
{
    EffectState *state = (EffectState *)g_effectState;
    state->field04 = id;
    const u8 *entry = (const u8 *)(g_effectTable + id * 4);
    state->field08 = entry[0];
    state->field09 = entry[1];
    state->fieldA0 = value;
    state->fieldA8 = 0x1770;
    u8 kind = state->field08;
    if (kind == 0)
        state->fieldA8 = 0;
    void (*fn)(void *) = ((void (**)(void *))g_effectHandlers)[kind];
    fn(&state->field08);
}
// ---------------------------------------------------------------------------
// 0078BCB0 - sets the ready pair: when the device query 0x006006D0 succeeds
// and the device's +0x04 target starts with a zero byte, +0xB8 = 0, else
// +0xB8 = 1; +0xE8 = 1 in both paths.
// ---------------------------------------------------------------------------
// @lift 0078BCB0
// @this ebx ([ebp+8])
// @class ReadyNode
// @branches 2
// @indirect 0
void ReadyNode::SetReadyFlags()
{
    if (Sub6006D0((void *)g_deviceContext) != 0 &&
        *(u8 *)(*(u32 *)(g_deviceContext + 4)) == 0) {
        fieldB8 = 0;
    } else {
        fieldB8 = 1;
    }
    fieldE8b = 1;
}
// ---------------------------------------------------------------------------
// 007CF660 - copies 16 bytes, then the dwords +0x10..+0x24 and the floats
// +0x28..+0x34 from src to dst.
// ---------------------------------------------------------------------------
// @lift 007CF660
// @this none (dst in eax, src in ecx)
// @branches 1
// @indirect 0
void CopyPrefix34(void *dst, void *src)
{
    u8 *d = (u8 *)dst, *s = (u8 *)src;
    CopyBlock16(d, s);
    *(u32 *)(d + 0x10) = *(u32 *)(s + 0x10);
    *(u32 *)(d + 0x14) = *(u32 *)(s + 0x14);
    *(u32 *)(d + 0x18) = *(u32 *)(s + 0x18);
    *(u32 *)(d + 0x1C) = *(u32 *)(s + 0x1C);
    *(u32 *)(d + 0x20) = *(u32 *)(s + 0x20);
    *(u32 *)(d + 0x24) = *(u32 *)(s + 0x24);
    *(float *)(d + 0x28) = *(float *)(s + 0x28);
    *(float *)(d + 0x2C) = *(float *)(s + 0x2C);
    *(float *)(d + 0x30) = *(float *)(s + 0x30);
    *(float *)(d + 0x34) = *(float *)(s + 0x34);
}
// ---------------------------------------------------------------------------
// 007CF5C0 - copies 16 bytes, the scalar fields +0x10..+0x48, then hands the
// sub-objects at +0x4C and +0xB4 to the memberwise copy 0x0068ED40.
// ---------------------------------------------------------------------------
// @lift 007CF5C0
// @this none (dst in esi, src in edi)
// @branches 1
// @indirect 0
void CopyPrefix48(void *dst, void *src)
{
    u8 *d = (u8 *)dst, *s = (u8 *)src;
    CopyBlock16(d, s);
    *(u32 *)(d + 0x10) = *(u32 *)(s + 0x10);
    *(u32 *)(d + 0x14) = *(u32 *)(s + 0x14);
    *(u32 *)(d + 0x18) = *(u32 *)(s + 0x18);
    *(float *)(d + 0x1C) = *(float *)(s + 0x1C);
    *(u32 *)(d + 0x20) = *(u32 *)(s + 0x20);
    *(u32 *)(d + 0x24) = *(u32 *)(s + 0x24);
    *(u32 *)(d + 0x28) = *(u32 *)(s + 0x28);
    *(float *)(d + 0x2C) = *(float *)(s + 0x2C);
    *(u32 *)(d + 0x30) = *(u32 *)(s + 0x30);
    *(u32 *)(d + 0x34) = *(u32 *)(s + 0x34);
    *(u32 *)(d + 0x38) = *(u32 *)(s + 0x38);
    *(u32 *)(d + 0x3C) = *(u32 *)(s + 0x3C);
    *(u32 *)(d + 0x40) = *(u32 *)(s + 0x40);
    *(u32 *)(d + 0x44) = *(u32 *)(s + 0x44);
    *(float *)(d + 0x48) = *(float *)(s + 0x48);
    Sub68ED40(s + 0x4C, d + 0x4C);
    Sub68ED40(s + 0xB4, d + 0xB4);
}
// ---------------------------------------------------------------------------
// 007D0C10 - copies 16 bytes, the scalar fields +0x10..+0x40, then hands the
// sub-objects at +0x44 and +0xAC to the memberwise copy 0x0068ED40.
// ---------------------------------------------------------------------------
// @lift 007D0C10
// @this none (dst in esi, src in edi)
// @branches 1
// @indirect 0
void CopyPrefix40(void *dst, void *src)
{
    u8 *d = (u8 *)dst, *s = (u8 *)src;
    CopyBlock16(d, s);
    *(u32 *)(d + 0x10) = *(u32 *)(s + 0x10);
    *(u32 *)(d + 0x14) = *(u32 *)(s + 0x14);
    *(u32 *)(d + 0x18) = *(u32 *)(s + 0x18);
    *(u32 *)(d + 0x1C) = *(u32 *)(s + 0x1C);
    *(u32 *)(d + 0x20) = *(u32 *)(s + 0x20);
    *(u32 *)(d + 0x24) = *(u32 *)(s + 0x24);
    *(u32 *)(d + 0x28) = *(u32 *)(s + 0x28);
    *(u32 *)(d + 0x2C) = *(u32 *)(s + 0x2C);
    *(u32 *)(d + 0x30) = *(u32 *)(s + 0x30);
    *(u32 *)(d + 0x34) = *(u32 *)(s + 0x34);
    *(u32 *)(d + 0x38) = *(u32 *)(s + 0x38);
    *(u32 *)(d + 0x3C) = *(u32 *)(s + 0x3C);
    *(float *)(d + 0x40) = *(float *)(s + 0x40);
    Sub68ED40(s + 0x44, d + 0x44);
    Sub68ED40(s + 0xAC, d + 0xAC);
}
// ---------------------------------------------------------------------------
// 007D0CA0 - copies 16 bytes, then the dwords +0x10..+0x24 and the float
// +0x28 from src (esi) to dst (eax).
// ---------------------------------------------------------------------------
// @lift 007D0CA0
// @this none (dst in eax, src in esi)
// @branches 1
// @indirect 0
void CopyPrefix28(void *dst, void *src)
{
    u8 *d = (u8 *)dst, *s = (u8 *)src;
    CopyBlock16(d, s);
    *(u32 *)(d + 0x10) = *(u32 *)(s + 0x10);
    *(u32 *)(d + 0x14) = *(u32 *)(s + 0x14);
    *(u32 *)(d + 0x18) = *(u32 *)(s + 0x18);
    *(u32 *)(d + 0x1C) = *(u32 *)(s + 0x1C);
    *(u32 *)(d + 0x20) = *(u32 *)(s + 0x20);
    *(u32 *)(d + 0x24) = *(u32 *)(s + 0x24);
    *(float *)(d + 0x28) = *(float *)(s + 0x28);
}
// ---------------------------------------------------------------------------
// 008556F0 - walks the circular list at +0x1C and clears each element's
// +0xB0..+0xCC block, advancing the iterator with 0x00855B90 after each.
// ---------------------------------------------------------------------------
// @lift 008556F0
// @this esi
// @class TaskListOwner
// @branches 2
// @indirect 0
void TaskListOwner::ClearEntries()
{
    TaskListEntry *head = (TaskListEntry *)field1C;
    TaskListEntry *it = (TaskListEntry *)head->field00;
    if (it == head)
        return;
    do {
        it->fieldC8b = 0;
        it->fieldB0 = 0;
        it->fieldB4 = 0;
        it->fieldB8 = 0;
        it->fieldBC = 0;
        it->fieldC0 = 0;
        it->fieldC4 = 0;
        it->fieldCC = 0;
        Sub855B90((u32 *)&it);
    } while (it != (TaskListEntry *)field1C);
}
// ---------------------------------------------------------------------------
// 00872050 - copies the source object's buffer into the node while holding
// the +0x04 lock: query 0x008C6E50's parameters through vtable slot 0x28
// (dest pointer comes back in a local), memcpy (dims +0x40 * +0x3C * 4)
// bytes from +0x18C, release through slot 0x2C and mark +0x2C done.
// ---------------------------------------------------------------------------
// @lift 00872050
// @this esi
// @class DataCopyNode
// @branches 2
// @indirect 4
// @extra 0x3C
void DataCopyNode::SyncBufferCopy()
{
    if (field2Db == 0)
        return;
    void *lock = (u8 *)this + 4;
    ((void (*)(void *))g_enterLock)(lock);
    u32 src = field180;
    if (src != 0) {
        void *vt = *(void **)src;
        u32 dest = 0;
        ((void (*)(u32, u32, u32, u32, u32))*(void **)((u8 *)vt + 0x28))(src, 0, 4, 0, (u32)&dest);
        u32 size = field40 * field3C * 4;
        Memcpy((void *)dest, (void *)field18C, size);
        u32 src2 = field180;
        void *vt2 = *(void **)src2;
        ((void (*)(u32, u32))*(void **)((u8 *)vt2 + 0x2C))(src2, 0);
        field2Cb = 1;
    }
    ((void (*)(void *))g_leaveLock)(lock);
}
// ---------------------------------------------------------------------------
// 007DA000 - ticks the state machine at +0x42C through vtable slot 0x20 with
// tag 0x692E35CF; when it reports state 2 or 4, the sub-state at +0x3C
// advances (6 wraps to -1, anything else increments).
// ---------------------------------------------------------------------------
// @lift 007DA000
// @this ecx
// @class StateNodeC
// @branches 3
// @indirect 1
// @extra 0x3C, 0x42C (reached through esi in the lift, not through the this register)
void StateNodeC::TickState()
{
    u32 obj = field42C;
    s32 result = ((s32 (*)(void *, u32))*(void **)(*(u32 *)obj + 0x20))(&field42C, 0x692E35CF);
    u8 state = (u8)result;
    if (state == 2 || state == 4) {
        StateSubC *sub = (StateSubC *)field3C;
        if (sub->field10 == 6)
            sub->field10 = 0xFFFFFFFF;
        else
            sub->field10 = sub->field10 + 1;
    }
}
// ---------------------------------------------------------------------------
// 007CEA30 - true when the 11-byte tag is "CHR_SEL_PRM" (character select
// parameter table).
// ---------------------------------------------------------------------------
// @lift 007CEA30
// @this none (tag pointer in eax)
// @branches 11
// @indirect 0
bool IsChrSellTag(const char *tag)
{
    static const char kTag[] = "CHR_SEL_PRM";
    for (u32 i = 0; i < 11; ++i)
        if (tag[i] != kTag[i])
            return false;
    return true;
}
// ---------------------------------------------------------------------------
// 007D0330 - true when the 11-byte tag is "KRT_SEL_PRM" (kart select
// parameter table).
// ---------------------------------------------------------------------------
// @lift 007D0330
// @this none (tag pointer in eax)
// @branches 11
// @indirect 0
bool IsKrtSellTag(const char *tag)
{
    static const char kTag[] = "KRT_SEL_PRM";
    for (u32 i = 0; i < 11; ++i)
        if (tag[i] != kTag[i])
            return false;
    return true;
}
// ---------------------------------------------------------------------------
// 007F4120 - true when the 12-byte tag is "EGGSLT_PARAM".
// ---------------------------------------------------------------------------
// @lift 007F4120
// @this none (tag pointer in eax)
// @branches 12
// @indirect 0
bool IsEggSltTag(const char *tag)
{
    static const char kTag[] = "EGGSLT_PARAM";
    for (u32 i = 0; i < 12; ++i)
        if (tag[i] != kTag[i])
            return false;
    return true;
}
// ---------------------------------------------------------------------------
// 0071B230 - device poll: when the cached id is unset, refills it from the
// device chain status (+0x190 -> +0x34 -> +0x70) and raises both flags; when
// the status byte is clear the cache stays -1. With the second flag set and
// no pending object, runs 0x0071DF20 and tail-calls 0x00463E20 on it.
// ---------------------------------------------------------------------------
// @lift 0071B230
// @this none (no object; globals only)
// @branches 4
// @indirect 0
void PollDevice()
{
    if (g_deviceCache == 0xFFFFFFFF) {
        if (*(u8 *)(g_deviceStatus + 3) != 0) {
            u32 chain = *(u32 *)(g_deviceContext + 0x190);
            u32 sub = *(u32 *)(chain + 0x34);
            g_deviceCache = *(u32 *)(sub + 0x70);
            g_deviceFlagA = 1;
            g_deviceFlagB = 1;
        } else {
            g_deviceCache = 0xFFFFFFFF;
        }
    }
    if (g_deviceFlagB == 0)
        return;
    if (g_devicePending != 0)
        return;
    EnsureDeviceObject();
    Sub463E20((void *)g_devicePending);
}
// ---------------------------------------------------------------------------
// 006C1940 - true when the 13-byte tag is "GP_REWARDS_PRM".
// ---------------------------------------------------------------------------
// @lift 006C1940
// @this none (tag pointer in eax)
// @branches 13
// @indirect 0
bool IsGpRewardsTag(const char *tag)
{
    static const char kTag[] = "GP_REWARDS_PRM";
    for (u32 i = 0; i < 13; ++i)
        if (tag[i] != kTag[i])
            return false;
    return true;
}
// ---------------------------------------------------------------------------
// 007CE890 - true when the 13-byte tag is "KART_SIZE_PRM".
// ---------------------------------------------------------------------------
// @lift 007CE890
// @this none (tag pointer in eax)
// @branches 13
// @indirect 0
bool IsKartSizeTag(const char *tag)
{
    static const char kTag[] = "KART_SIZE_PRM";
    for (u32 i = 0; i < 13; ++i)
        if (tag[i] != kTag[i])
            return false;
    return true;
}
// ---------------------------------------------------------------------------
// 007C4D50 - true when the 14-byte tag is "CLONE_KART_PRM".
// ---------------------------------------------------------------------------
// @lift 007C4D50
// @this none (tag pointer in eax)
// @branches 14
// @indirect 0
bool IsCloneKartTag(const char *tag)
{
    static const char kTag[] = "CLONE_KART_PRM";
    for (u32 i = 0; i < 14; ++i)
        if (tag[i] != kTag[i])
            return false;
    return true;
}
// ---------------------------------------------------------------------------
// 007CEAE0 - true when the 15-byte tag is "CHR_SEL_CAM_PRM".
// ---------------------------------------------------------------------------
// @lift 007CEAE0
// @this none (tag pointer in eax)
// @branches 15
// @indirect 0
bool IsChrSelCamTag(const char *tag)
{
    static const char kTag[] = "CHR_SEL_CAM_PRM";
    for (u32 i = 0; i < 15; ++i)
        if (tag[i] != kTag[i])
            return false;
    return true;
}
// ---------------------------------------------------------------------------
// 007D0250 - true when the 15-byte tag is "KRT_SEL_CAM_PRM".
// ---------------------------------------------------------------------------
// @lift 007D0250
// @this none (tag pointer in eax)
// @branches 15
// @indirect 0
bool IsKrtSelCamTag(const char *tag)
{
    static const char kTag[] = "KRT_SEL_CAM_PRM";
    for (u32 i = 0; i < 15; ++i)
        if (tag[i] != kTag[i])
            return false;
    return true;
}
// ---------------------------------------------------------------------------
// 00605670 - lazily creates the 0x2C-byte task singleton at [0x00EC3748]:
// allocates it, constructs it with 0x0060AF90 and stores the result; a failed
// allocation stores null. The guest keeps an SEH frame, not reproduced.
// ---------------------------------------------------------------------------
// @lift 00605670
// @this none (no object argument)
// @branches 2
// @indirect 0
void EnsureTaskManager()
{
    if (g_taskManagerObj != 0)
        return;
    void *mem = OperatorNew(0x2C);
    if (mem == nullptr) {
        g_taskManagerObj = 0;
        return;
    }
    g_taskManagerObj = (u32)Init_9BADE4(mem);
}
// ---------------------------------------------------------------------------
// 00722A20 - state update: gated by the two bytes at +0xFC/+0x174, then by the
// three sub-objects at +0x70/+0x78/+0x80 (slot 4 each). When the state word at
// +0x178 is -1 the sub-machine is rebuilt through 0x00723190/0x00723600/
// 0x00723490; finally 0x007235C0's result sets the done byte at +0x44.
// ---------------------------------------------------------------------------
// @lift 00722A20
// @this esi
// @class TaskStateNode
// @branches 7
// @indirect 3
void TaskStateNode::UpdateState()
{
    if (fieldFCb == 0)
        return;
    if (field174b == 0)
        return;
    if (!CallSlot4((void *)field70))
        return;
    if (!CallSlot4((void *)field78))
        return;
    if (!CallSlot4((void *)field80))
        return;
    if (field178 == 0xFFFFFFFF) {
        Sub723190(this);
        ((clTaskBase *)this)->BuildSlotTable();
        Sub723490(this);
    }
    if (Sub7235C0(this))
        field44b = 1;
}
// ---------------------------------------------------------------------------
// 007821F0 - render update: gated by +0xB0, the +0xC0 sub-object (slot 4) and
// the +0xB4 owner's +0x74 byte; then the +0xC8 sub-object (slot 4) if any.
// With +0x105 clear it releases [owner+8], and the tail object at +0x44 is
// released through 0x00885AD0 via a tail call.
// ---------------------------------------------------------------------------
// @lift 007821F0
// @this esi (object moved from ecx at entry)
// @class RenderNodeD
// @branches 9
// @indirect 2
void RenderNodeD::UpdateRender()
{
    if (fieldB0b == 0)
        return;
    if (!CallSlot4((void *)fieldC0))
        return;
    u32 owner = fieldB4;
    if (owner != 0 && *(u8 *)(owner + 0x74) == 0)
        return;
    u32 sub = fieldC8;
    if (sub != 0 && !CallSlot4((void *)sub))
        return;
    if (field105b == 0) {
        u32 pending = *(u32 *)(fieldB4 + 8);
        if (pending != 0)
            Sub885AD0((void *)pending);
    }
    if (field44 != 0)
        Sub885AD0((void *)field44);
}
// ---------------------------------------------------------------------------
// 006725E0 - sub-state sync: when the +0xC40 object's +0xC4 is not -1, both
// floats +0xB0/+0xB4 must be NaN or <= 0.0 (the x87 compare's parity/CF test),
// the +0xBC count must be positive, 0x00672750 must succeed and then the
// +0xC40 object is finalised through 0x006CF1B0.
// ---------------------------------------------------------------------------
// @lift 006725E0
// @this esi
// @class clTaskBase
// @branches 5
// @indirect 0
bool clTaskBase::SyncSubState()
{
    u32 sub = fieldC40;
    if (*(u32 *)(sub + 0xC4) == 0xFFFFFFFF)
        return false;
    float fB0 = *(float *)(sub + 0xB0);
    if (!(fB0 != fB0 || 0.0f >= fB0))
        return false;
    if (*(s32 *)(sub + 0xBC) <= 0)
        return false;
    float fB4 = *(float *)(sub + 0xB4);
    if (!(fB4 != fB4 || 0.0f >= fB4))
        return false;
    if (!Sub672750())
        return false;
    ((clTaskBase *)fieldC40)->UpdateMenuBinding((void *)fieldC40);
    return true;
}
// ---------------------------------------------------------------------------
// 007283E0 - initialises the asset state: marks +0x3C4, clears +0x3C0,
// constructs the +0x9C pair, dispatches the +0x100 sub-object's slot 0x14
// with the selector-table entry of +0x128, clears the +0xA0 float, sets
// +0xA4/+0x1FD and marks +0x115C on each of the six slot chains at +0x378.
// ---------------------------------------------------------------------------
// @lift 007283E0
// @this edi
// @class TaskNodeE
// @branches 4
// @indirect 1
// @extra 0xA0
void TaskNodeE::InitAssetState()
{
    field3C4b = 1;
    field3C0 = 0;
    Sub729740((u8 *)this + 0x9C, (u8 *)this + 0x1A0);
    u32 selector = field128;
    u32 tableValue = ((u32 *)g_selectorTable)[selector];
    CallSlot14((void *)&field100, tableValue, 1);
    fieldA0f = 0.0f;
    fieldA4b = 1;
    field1FDw = 0x100;
    u32 *slot = (u32 *)((u8 *)this + 0x378);
    for (u32 i = 0; i < 6; ++i) {
        u32 p = slot[i];
        if (p == 0)
            continue;
        u32 q = *(u32 *)(p + 4);
        if (q == 0)
            continue;
        u32 r = *(u32 *)(q + 0xC);
        if (r != 0)
            *(u8 *)(r + 0x115C) = 1;
    }
}
// ---------------------------------------------------------------------------
// 0078C910 - updates the UI node: gated by +0xB4; by mode +0x39 one of two
// ids is passed to 0x00885CC0, then the +0x98 sub-object's slot 0x18 is asked
// for it; unless it answers 1, slot 0x14 is called with (id, 1). Finally the
// result pair +0x38/+0x3C is set. The guest also loads +0x48 and never uses
// it, kept here as a dead local.
// ---------------------------------------------------------------------------
// @lift 0078C910
// @this edi
// @class UiNodeH
// @branches 4
// @indirect 3
void UiNodeH::Update()
{
    if (fieldB4b == 0)
        return;
    void *unused = (void *)field48;  // loaded by the guest, never used
    (void)unused;
    u32 tag;
    if (field39b != 0) {
        Sub885CC0((void *)5);
        tag = 0x7710FCCE;
    } else {
        Sub885CC0((void *)6);
        tag = 0x73847287;
    }
    if (CallSlot18(&field98, tag) != 1)
        CallSlot14(&field98, tag, 1);
    field38b = 1;
    field3C = 0;
}
// ---------------------------------------------------------------------------
// 00833740 - unlinks the node from its per-index list pair of the task
// manager (12-byte stride), repairs the neighbours' links, reinstalls the
// clTaskBase vtable and, when bit 0 of the flags argument is set, decrements
// the object counter and releases the node through [0x00943480].
// ---------------------------------------------------------------------------
// @lift 00833740
// @this esi
// @class ListNodeI
// @branches 5
// @indirect 1
// @extra 0x00
void ListNodeI::Unlink(u32 flags)
{
    u32 index = field04;
    TaskListSet *lists = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    TaskListPair *pair = (TaskListPair *)lists + index;
    vtable = (void *)0x00A101D0;
    if (pair->head00 == (u32)this)
        pair->head00 = field10;
    if (pair->tail04 == (u32)this)
        pair->tail04 = field0C;
    if (field0C != 0)
        *(u32 *)(field0C + 0x10) = field10;
    if (field10 != 0)
        *(u32 *)(field10 + 0x0C) = field0C;
    if (flags & 1) {
        --g_objectCount;
        ((void (*)(void *))g_freeObjectFn)(this);
    }
}
// ---------------------------------------------------------------------------
// 00854B90 - applies the global scale: the float at [[0x00EC29BC]+4] when the
// source exists, else 1.0, is passed to 0x00854BE0, 0x00854CE0 and finally to
// 0x00854DC0 together with the object.
// ---------------------------------------------------------------------------
// @lift 00854B90
// @this none (object in eax, forwarded to 0x00854DC0)
// @branches 1
// @indirect 0
void ApplyGlobalScale(void *object)
{
    float scale = 1.0f;
    if (g_scaleSource != 0)
        scale = *(float *)(g_scaleSource + 4);
    ((ScaleList *)object)->Distribute(scale);
    ((ScaleList *)object)->ApplyStep(scale);
    ((ScaleList *)object)->Apply(scale);
}
// ---------------------------------------------------------------------------
// 006020E0 - resets the boot state: clears the 0xEC3738 singleton's +0xFC and,
// when its first two words are zero, programs the pending pair (8, 0);
// releases the +0xA80 sub-object; then reprograms the device context
// (+0x154 = 1.0, +0x158 = const, byte fields, +0x172 = 1) and clears +0x75;
// finally notifies the 0xEAEE6C manager's +0x14 + 0xD94 object.
// ---------------------------------------------------------------------------
// @lift 006020E0
// @this edi
// @class clTaskBase
// @branches 4
// @indirect 0
void clTaskBase::ResetBootState()
{
    u32 boot = g_bootSingleton;
    *(u32 *)(boot + 0xFC) = 0;
    if (*(u32 *)(boot + 0x00) == 0 && *(u32 *)(boot + 0x04) == 0) {
        *(u32 *)(boot + 0xF0) = 8;
        *(u32 *)(boot + 0xF4) = 0;
    }
    if (fieldA80 != 0) {
        Sub5E5CB0((void *)fieldA80);
        fieldA80 = 0;
    }
    u32 device = g_deviceContext;
    *(float *)(device + 0x154) = 1.0f;
    *(u8 *)(device + 0x138) = 0x2D;
    *(float *)(device + 0x158) = *(float *)g_floatConst99A714;
    *(u8 *)(device + 0x13A) = 0x19;
    *(u16 *)(device + 0x136) = 0;
    *(u16 *)(device + 0x13C) = 0;
    *(u32 *)(device + 0x140) = 0;
    *(u32 *)(device + 0x144) = 0;
    *(u8 *)(device + 0x148) = 0;
    *(u32 *)(device + 0x14C) = 0;
    *(u8 *)(device + 0x172) = 1;
    field75b = 0;
    u32 mgr = g_bootManagerB;
    if (mgr != 0)
        Sub7A3590((void *)(*(u32 *)(mgr + 0x14) + 0xD94));
}
// ---------------------------------------------------------------------------
// 00690430 - initialises the task pools: clears the +0xC28..+0xC38 block and
// both 0x185-entry pointer arrays (+0x000 and +0x614), bumps the object
// counter, allocates a 0x8C object through [0x00943374]; when it exists it
// registers the pool structures through the [0x0094365C]/[0x009434CC]/
// [0x00943658] slots, otherwise it creates the +0xC28 object with 0x00690D30.
// Returns the object.
// ---------------------------------------------------------------------------
// @lift 00690430
// @this esi
// @class clTaskBase
// @branches 2
// @indirect 4
void clTaskBase::InitTaskPools()
{
    fieldC28 = 0;
    fieldC2C = 0;
    fieldC30b = 0;
    fieldC34 = 0;
    fieldC38 = 0;
    for (u32 i = 0; i < 0x185; ++i) {
        ((u32 *)this)[i] = 0;
        *(u32 *)((u8 *)this + i * 4 + 0x614) = 0;
    }
    ++g_objectCount;
    u32 mem = ((u32 (*)(u32))g_allocFn)(0x8C);
    if (mem == 0) {
        ((clTaskBase *)mem)->Init_9D89B0();
        return;
    }
    ((void (*)(u32, u32))g_freeListFn)(0, 0);
    ((void (*)(u32, u32, u32, u32))g_insertFn)(0x00EAB8A0, 0x00A10178, 0x8C, g_objectCount);
    ((void (*)(u32, u32, u32, u32))g_registerFn)(0, 0x00EAB8A0, 0x00A10168, 0x51000);
    fieldC28 = 0;
}
// ---------------------------------------------------------------------------
// 0079A520 - ensures the +0x04 sub-object: an existing one is released
// through its vtable slot 4; then a 0x94-byte object is allocated and
// constructed with 0x007A34A0 (a failed allocation stores null).
// ---------------------------------------------------------------------------
// @lift 0079A520
// @this esi
// @class clTaskBase
// @branches 2
// @indirect 1
void clTaskBase::EnsureSubObject()
{
    if (field04 != 0) {
        void *old = (void *)field04;
        void *vt = *(void **)old;
        ((void (*)(void *, u32))*(void **)((u8 *)vt + 4))(old, 1);
        field04 = 0;
    }
    void *mem = OperatorNew(0x94);
    field04 = mem ? (u32)Sub7A34A0(mem) : 0;
}
// ---------------------------------------------------------------------------
// 00820670 - node type with the derived vtable 0x00A0F7D0, list pair at
// manager +0x00/+0x04; the derived initialiser 0x008207D0 runs last.
// ---------------------------------------------------------------------------
// @lift 00820670
// @this esi (object from [ebp+8])
// @class clTaskBase
// @branches 2
// @indirect 0
// @delegated 0x0C, 0x10
// @extra 0x00
void clTaskBase::Init_A0F7D0()
{
    TaskListSet *lists = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    kind = 0;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    LinkTaskNode(this, &lists->head00, &lists->tail04);
    vtable = (void *)0x00A0F7D0;
    CreateCallbackNode();
}
// ---------------------------------------------------------------------------
// 00821570 - node type with the derived vtable 0x00A0F824, list pair at
// manager +0x00/+0x04; the derived initialiser 0x008216D0 runs last on this.
// ---------------------------------------------------------------------------
// @lift 00821570
// @this esi (object from [ebp+8])
// @class clTaskBase
// @branches 2
// @indirect 0
// @delegated 0x0C, 0x10
// @extra 0x00
void clTaskBase::Init_A0F824()
{
    TaskListSet *lists = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    kind = 0;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    LinkTaskNode(this, &lists->head00, &lists->tail04);
    vtable = (void *)0x00A0F824;
    this->AttachRenderObject();
}
// ---------------------------------------------------------------------------
// 0060B590 - node type with the derived vtable 0x009BAE60, list pair at
// manager +0x00/+0x04; -1 limit pair at +0x3C/+0x40, zeroed block
// +0x44..+0x4C; when the 0xEAEE6C manager's +0x20 object exists it is synced
// through 0x0078BCB0 and the costume index is cleared.
// ---------------------------------------------------------------------------
// @lift 0060B590
// @this esi
// @class clTaskBase
// @branches 4
// @indirect 0
// @delegated 0x0C, 0x10
// @extra 0x00
void clTaskBase::Init_9BAE60()
{
    TaskListSet *lists = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    kind = 0;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    LinkTaskNode(this, &lists->head00, &lists->tail04);
    vtable = (void *)0x009BAE60;
    field30 = 0x0F;
    field2C = 0;
    field1Cb = 0;
    field38 = 0;
    field3C = 0xFFFFFFFF;
    field40 = 0xFFFFFFFF;
    field44w = 0;
    field48 = 0;
    field4C = 0;
    u32 mgr = g_bootManagerB;
    if (mgr != 0) {
        u32 obj = *(u32 *)(mgr + 0x20);
        if (obj != 0) {
            ((ReadyNode *)obj)->SetReadyFlags();
            g_costumeIndex = 0;
        }
    }
}
// ---------------------------------------------------------------------------
// 00854DC0 - applies the scale to every gated node of the list: for each of
// the +0x04 elements (stride 0xC) with skip byte +8 clear and a node pointer,
// walks the node chain (+0x10) and calls vtable slot 3 (+0xC) with the scale
// on every node whose +0x19 byte is clear.
// ---------------------------------------------------------------------------
// @lift 00854DC0
// @this ebx ([ebp+8])
// @class ScaleList
// @branches 6
// @indirect 1
void ScaleList::Apply(float scale)
{
    if ((s32)field04 <= 0)
        return;
    for (s32 i = 0; i < (s32)field04; ++i) {
        u8 *entry = (u8 *)(field08 + i * 0xC);
        if (entry[8] != 0)
            continue;
        u32 node = *(u32 *)entry;
        while (node != 0) {
            if (*(u8 *)(node + 0x19) == 0) {
                void *vt = *(void **)node;
                ((void (*)(void *, float))*(void **)((u8 *)vt + 0xC))((void *)node, scale);
            }
            node = *(u32 *)(node + 0x10);
        }
    }
}
// ---------------------------------------------------------------------------
// 00832E20 - frame-time accumulation: bumps the counter while it is below 8;
// a positive accumulated value returns 1 unchanged; otherwise the delta is
// subtracted and, when the result is not positive, both the accumulator and
// the result are cleared. Returns 0 in that path.
// ---------------------------------------------------------------------------
// @lift 00832E20
// @this none (globals only)
// @branches 3
// @indirect 0
u32 AccumulateFrameTime()
{
    if ((s32)g_frameCounter < 8)
        ++g_frameCounter;
    float v = g_frameAccum;
    if (!(v > 0.0f))
        return 1;
    float next = v - g_frameDelta;
    g_frameAccum = next;
    if (!(0.0f < next) && next == next) {
        g_frameAccum = 0.0f;
        g_frameResult = 0.0f;
    }
    return 0;
}
// ---------------------------------------------------------------------------
// 0078C9A0 - variant of 0078C910 taking one value: gated by +0xBC and +0x38;
// the +0x98 sub-object is asked through slot 0x18 and, on an answer of 1,
// slot 0x14 is called with (tag, 2). Ends by clearing +0x38 and storing the
// argument at +0x3C. +0x48 is loaded and unused, kept as a dead local.
// ---------------------------------------------------------------------------
// @lift 0078C9A0
// @this edi
// @class UiNodeH
// @branches 5
// @indirect 3
void UiNodeH::UpdateWithValue(u32 value)
{
    if (fieldBCb == 0)
        return;
    if (field38b != 0) {
        void *unused = (void *)field48;  // loaded by the guest, never used
        (void)unused;
        u32 tag;
        if (field39b != 0) {
            Sub885CC0((void *)5);
            tag = 0x7710FCCE;
        } else {
            Sub885CC0((void *)6);
            tag = 0x73847287;
        }
        if (CallSlot18(&field98, tag) == 1)
            CallSlot14(&field98, tag, 2);
        field38b = 0;
    }
    field3C = value;
}
// ---------------------------------------------------------------------------
// 00602310 - appends a record to the 0x14-byte entry table at +0x7C: the
// index at +0xA7C is bumped and the entry filled with (vtable, 0x3C/0x3B,
// 0x1F4, 0x82, -1); the vtable and one word depend on the device context's
// +0x198 byte. When +0x3C is not yet 2 the state pair (+0x3C, +0x40) is
// reprogrammed, 0x008AB880 runs and +0x70 is cleared. Always returns true.
// ---------------------------------------------------------------------------
// @lift 00602310
// @this esi (object arrives in ecx)
// @class clTaskBase
// @branches 2
// @indirect 0
bool clTaskBase::AppendEntry()
{
    bool enabled = *(u8 *)(g_deviceContext + 0x198) != 0;
    ++fieldA7C;
    u32 i = fieldA7C;
    u32 vtableValue = enabled ? 0x009B581C : 0x009B5834;
    u32 kindValue = enabled ? 0x3C : 0x3B;
    u32 *entry = (u32 *)((u8 *)this + i * 0x14 + 0x7C);
    entry[0] = vtableValue;   // +0x7C
    entry[1] = kindValue;     // +0x80
    entry[2] = 0x1F4;         // +0x84
    entry[3] = 0x82;          // +0x88
    entry[4] = 0xFFFFFFFF;    // +0x8C
    if (field3C != 2) {
        field3C = 2;
        field40 = 1;
        Sub8AB880();
        field70 = 0;
    }
    return true;
}
// ---------------------------------------------------------------------------
// 00723D60 - grows the 0x1C-byte-element vector: the element count is
// (end - begin) / 0x1C; more than 0x9249248 elements throws a length error
// through 0x008B2BC6. One past the count is compared with the capacity count
// and, when larger, a new capacity of cap + cap/2 (0 on overflow, clamped to
// the max 0x9249249) at least count+1 is passed to 0x00723F70.
// ---------------------------------------------------------------------------
// @lift 00723D60
// @this ecx
// @class GrowVector
// @branches 4
// @indirect 0
// @extra 0x00
void GrowVector::Grow()
{
    s32 count = (s32)(field04 - field00) / 0x1C;
    if ((u32)count > 0x9249248)
        Sub8B2BC6((void *)0x0099C72C);
    s32 capacity = (s32)(field08 - field00) / 0x1C;
    ++count;
    if ((u32)count <= (u32)capacity)
        return;
    s32 half = capacity >> 1;
    s32 newCapacity = (0x9249249 - half >= capacity) ? capacity + half : 0;
    if (newCapacity < count)
        newCapacity = count;
    Sub723F70((u32)newCapacity);
}
// ---------------------------------------------------------------------------
// 00795600 - destroys the task node: releases the +0x1C object through
// 0x0079A890(+0x20), decrements the object counter and frees it through
// [0x00943480]; clears +0x1C/+0x20/+0x24, reinstalls the clTaskBase vtable and
// unlinks the node from its per-index list pair.
// ---------------------------------------------------------------------------
// @lift 00795600
// @this esi
// @class clTaskBase
// @branches 5
// @indirect 1
// @extra 0x00
void clTaskBase::DestroyTaskNode()
{
    if (field1C != 0) {
        Sub79A890((void *)field20, (void *)field1C);
        --g_objectCount;
        ((void (*)(void *))g_freeObjectFn)((void *)field1C);
    }
    field1C = 0;
    field20 = 0;
    field24 = 0;
    vtable = (void *)0x00A101D0;
    TaskListSet *lists = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    TaskListPair *pair = (TaskListPair *)lists + field04;
    if (pair->head00 == (u32)this)
        pair->head00 = field10;
    if (pair->tail04 == (u32)this)
        pair->tail04 = field0C;
    if (field0C != 0)
        *(u32 *)(field0C + 0x10) = field10;
    if (field10 != 0)
        *(u32 *)(field10 + 0x0C) = field0C;
}
// ---------------------------------------------------------------------------
// 006AD360 - releases the fixed 10-slot array at +0x00: slots 0..7 (bytes
// 0..0x1F) then slots 8..9 (0x20..0x27), each through ReleaseSlot.
// ---------------------------------------------------------------------------
// @lift 006AD360
// @this ebx ([ebp+8])
// @class SlotOwner
// @branches 6
// @indirect 4
// @extra 0x00
void SlotOwner::ReleaseAll()
{
    for (u32 i = 0; i < 0x20; i += 4)
        ReleaseSlot(((u32 *)field00)[i / 4]);
    for (u32 i = 0x20; i < 0x28; i += 4)
        ReleaseSlot(((u32 *)field00)[i / 4]);
}
// ---------------------------------------------------------------------------
// 0085A8E0 - parses a BIK header: the tag must be "BIKE", the word at +4 must
// be 0 and the word at +6 at most 5. The data pointer is +8 relative to the
// header (null when the offset is 0); 0x0085A970 is called with (this,
// header) and the data pointer is stored at +0x30. For format 4/5 the +0x36
// flag is cleared, otherwise set; the format word is copied to +0x34.
// Returns false when the header does not validate.
// ---------------------------------------------------------------------------
// @lift 0085A8E0
// @this ebx ([ebp+8])
// @class BikNode
// @branches 10
// @indirect 0
bool BikNode::ParseHeader(const u8 *header)
{
    if (header == nullptr)
        return false;
    if (!(header[0] == 'B' && header[1] == 'I' && header[2] == 'K' && header[3] == 'E'))
        return false;
    if (*(const u16 *)(header + 4) != 0)
        return false;
    u16 format = *(const u16 *)(header + 6);
    if (format > 5)
        return false;
    u32 offset = *(const u32 *)(header + 8);
    u32 data = offset != 0 ? (u32)header + offset : 0;
    RelocatePointerGraph((PointerGraph *)this, this, (u32)header);
    field30 = data;
    if (format == 5 || format == 4)
        field36b = 0;
    else
        field36b = 1;
    field34w = format;
    return true;
}
// ---------------------------------------------------------------------------
// 00754F50 - sequence-manager constructor (derived vtable 0x009F4924, the
// documented clSequenceManager vtable): base init with kind 2, list pair at
// manager +0x18/+0x1C, then the derived fields and 0x00755260(0).
// ---------------------------------------------------------------------------
// @lift 00754F50
// @this edi ([ebp+8])
// @class clTaskBase
// @branches 2
// @indirect 0
// @delegated 0x0C, 0x10
// @extra 0x00
void clTaskBase::Init_9F4924()
{
    TaskListSet *lists = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    kind = 2;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    LinkTaskNode(this, &lists->head18, &lists->tail1C);
    vtable = (void *)0x009F4924;
    field30 = 0x0F;
    field2C = 0;
    field1Cb = 0;
    field38 = 0;
    field40 = 0xFFFFFFFF;
    field44 = 0xFFFFFFFF;
    field48 = 0;
    field50b = 0;
    field3C = 0;
    Sub755260(0);
}
// ---------------------------------------------------------------------------
// 0084C9C0 - node constructor (derived vtable 0x00A112F0): base init with
// kind 9 and field08 2, list pair at manager +0x48/+0x4C, the mip table at
// +0x38 initialised by 0x0084C3E0, then +0x3B4..+0x3BC cleared.
// ---------------------------------------------------------------------------
// @lift 0084C9C0
// @this esi ([ebp+8])
// @class clTaskBase
// @branches 2
// @indirect 0
// @delegated 0x0C, 0x10
// @extra 0x00
void clTaskBase::Init_A112F0()
{
    TaskListSet *lists = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    kind = 9;
    field08 = 2;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    LinkTaskNode(this, &lists->head48, &lists->tail4C);
    vtable = (void *)0x00A112F0;
    field30 = 0x0F;
    field2C = 0;
    field1Cb = 0;
    ((MipTable *)((u8 *)this + 0x38))->Init();
    field3B4 = 0;
    field3B8 = 0;
    field3BCw = 0;
}
// ---------------------------------------------------------------------------
// 006FD6F0 - releases two pointer arrays of the owner: the three slots at
// +0x50 and then the 0x14 slots at +0x00, each non-null element through the
// shared release pair (two-argument release with -1, clear +0x98, one-
// argument release of +0xFC).
// ---------------------------------------------------------------------------
// @lift 006FD6F0
// @this none (owner at [ebp+8])
// @branches 4
// @indirect 4
void ReleaseOwnerArrays(void *owner)
{
    auto releaseOne = [](u32 obj) {
        Sub484AB0((void *)1);
        u32 handle = *(u32 *)(obj + 0xFC);
        ((void (*)(u32, u32))g_releaseTwo)(handle, 0xFFFFFFFF);
        *(u32 *)(obj + 0x98) = 0;
        ((void (*)(u32))g_releaseOne)(handle);
    };
    u32 *first = (u32 *)((u8 *)owner + 0x50);
    for (int i = 0; i < 3; ++i) {
        u32 obj = first[i];
        if (obj != 0)
            releaseOne(obj);
    }
    for (u32 i = 0; i < 0x14; ++i) {
        u32 obj = ((u32 *)owner)[i];
        if (obj != 0)
            releaseOne(obj);
    }
}
// ---------------------------------------------------------------------------
// 00804200 - one step of the node state machine: in state 1 with the state
// word 0 or 3 it releases the +0x28 sub-object's +0x18 handle, moves to
// state 2 and marks the sub-object's +0x1D; in state 2 it releases the handle
// and moves to state 3 once +0x1D is clear. Then the 0x24 counter advances
// modulo 0xE10 and a wrap marks +0x1D again.
// ---------------------------------------------------------------------------
// @lift 00804200
// @this esi
// @class clTaskBase
// @branches 6
// @indirect 3
// @extra 0x00
void clTaskBase::StepState()
{
    if (field04b == 1) {
        if (field00 == 0 || field00 == 3) {
            u32 sub = field28;
            u32 handle = *(u32 *)(sub + 0x18);
            ((void (*)(u32, u32))g_releaseTwo)(handle, 0xFFFFFFFF);
            field00 = 2;
            field04b = 0;
            *(u8 *)(field28 + 0x1D) = 1;
            ((void (*)(u32))g_releaseOne)(handle);
        }
    } else if (field00 == 2) {
        u32 sub = field28;
        u32 handle = *(u32 *)(sub + 0x18);
        ((void (*)(u32, u32))g_releaseTwo)(handle, 0xFFFFFFFF);
        if (*(u8 *)(field28 + 0x1D) == 0)
            field00 = 3;
        ((void (*)(u32))g_releaseOne)(handle);
    }
    u32 counter = field24 + 1;
    s32 hours = (s32)counter / 0xE10;
    field24 = counter;
    if (counter - (u32)(hours * 0xE10) == 0)
        *(u8 *)(field28 + 0x1D) = 1;
}
// ---------------------------------------------------------------------------
// 00724300 - true when the 11-byte tag is "TROPHY_PARM".
// ---------------------------------------------------------------------------
// @lift 00724300
// @this none (tag pointer in eax)
// @branches 12
// @indirect 0
bool IsTrophyTag(const char *tag)
{
    static const char kTag[] = "TROPHY_PARM";
    for (u32 i = 0; i < 11; ++i)
        if (tag[i] != kTag[i])
            return false;
    return true;
}
// ---------------------------------------------------------------------------
// 00870F30 - attaches a BIK header: false when the owner or its +0x00 header
// pointer is null; a valid "BIKE" header with words +4/+6 equal to 1 stores
// header + [header+8] at +0x04 and runs 0x00870E60. Any other header clears
// +0x04. Returns true once a header was seen.
// ---------------------------------------------------------------------------
// @lift 00870F30
// @this ecx
// @class BikOwner
// @branches 8
// @indirect 0
// @extra 0x00
bool BikOwner::Attach()
{
    if (header00 == 0)
        return false;
    u8 *hdr = (u8 *)header00;
    if (hdr == nullptr)
        return false;
    if (!(hdr[0] == 'B' && hdr[1] == 'I' && hdr[2] == 'K' && hdr[3] == 'E' &&
          *(u16 *)(hdr + 4) == 1 && *(u16 *)(hdr + 6) == 1)) {
        data04 = 0;
        return true;
    }
    data04 = *(u32 *)(hdr + 8) + (u32)hdr;
    ((clTaskBase *)data04)->AddBaseToPointers(header00);
    return true;
}
// ---------------------------------------------------------------------------
// 006A2550 - constructor of the large task container: front word +0x00 = 0,
// +0x04/+0x0C/+0x10/+0x14 = -1, +0x08 = 0; then the six sub-objects at
// +0x18, +0xA8, +0x16C, +0x1FC, +0x29C and +0x330 are constructed and
// +0x3C4 = -1. The guest's SEH frame and construction-progress byte are
// compiler bookkeeping, not reproduced. Returns the object.
// ---------------------------------------------------------------------------
// @lift 006A2550
// @this esi ([ebp+8])
// @class TaskContainerJ
// @branches 0
// @indirect 0
TaskContainerJ::TaskContainerJ()
{
    *(u16 *)this = 0;
    field04 = 0xFFFFFFFF;
    field08b = 0;
    field0C = 0xFFFFFFFF;
    field10 = 0xFFFFFFFF;
    field14 = 0xFFFFFFFF;
    Sub6A2060((u8 *)this + 0x18);
    Sub6A18C0((u8 *)this + 0xA8);
    Sub6A2280((u8 *)this + 0x16C);
    Sub6A1310((u8 *)this + 0x1FC);
    Sub6A1ED0((u8 *)this + 0x29C);
    Sub6A23A0((u8 *)this + 0x330);
    field3C4 = 0xFFFFFFFF;
}
// ---------------------------------------------------------------------------
// 0071DF20 - lazily creates the 0xF48-byte object at [0x00EC2A0C]: allocated,
// constructed with 0x00463AC0 and stored; a failed allocation stores null.
// The guest keeps an SEH frame, not reproduced.
// ---------------------------------------------------------------------------
// @lift 0071DF20
// @this none (no object argument)
// @branches 2
// @indirect 0
void EnsureDeviceObject()
{
    if (g_devicePending != 0)
        return;
    void *mem = OperatorNew(0xF48);
    if (mem == nullptr) {
        g_devicePending = 0;
        return;
    }
    g_devicePending = (u32)Sub463AC0(mem);
}
// ---------------------------------------------------------------------------
// 00727240 - resets the asset state: gated by +0x3B0; constructs the +0x9C
// pair, dispatches the +0x100 sub-object's slot 0x14 with the selector-table
// entry of +0x128, clears +0xA0, sets +0xA4, +0x1FD = 0 and +0x3B1 = 0x101.
// Each of the six +0x378 slot chains then has bits 0 and 1 cleared and its
// +0x115C byte cleared; finally the +0xEC374C object's +5 byte is set when it
// exists and the 0xA5C7CF flag is cleared.
// ---------------------------------------------------------------------------
// @lift 00727240
// @this edi
// @class TaskNodeE
// @branches 6
// @indirect 1
// @extra 0xA0
void TaskNodeE::ResetAssetState()
{
    if (field3B0b == 0)
        return;
    Sub729740((u8 *)this + 0x9C, (u8 *)this + 0x1A0);
    u32 selector = field128;
    u32 tableValue = ((u32 *)g_selectorTable)[selector];
    CallSlot14((void *)&field100, tableValue, 1);
    fieldA0f = 0.0f;
    fieldA4b = 1;
    field1FDw = 0;
    field3B1w = 0x101;
    u32 *slot = (u32 *)((u8 *)this + 0x378);
    for (u32 i = 0; i < 6; ++i) {
        u32 p = slot[i];
        if (p == 0)
            continue;
        u32 q = *(u32 *)(p + 4);
        *(u32 *)(q + 0x10) &= 0xFFFFFFFD;  // clear bit 1
        *(u32 *)(q + 0x10) &= 0xFFFFFFFE;  // clear bit 0
        u32 r = *(u32 *)(q + 0xC);
        if (r != 0)
            *(u8 *)(r + 0x115C) = 0;
    }
    u32 owner = g_taskManagerList;
    g_flagA5C7CF = 0;
    if (owner != 0)
        *(u8 *)(owner + 5) = 1;
}
// ===========================================================================
// cont-task4 continuation: the functions below continue the slice in the
// order of notes/remaining-cltask.tsv.
// ===========================================================================
// ---------------------------------------------------------------------------
// 00401840 - one-shot gate and query. The object arrives on the stack
// ([ebp+8]); when its +0x00 byte is clear it is set and the call returns 1.
// Otherwise the +0x04 sub-object's vtable slot 0x24 is called with a 0xD4-byte
// out buffer and the dword at buffer + 0x1C is returned as a boolean.
// The /GS cookie prologue/epilogue is compiler bookkeeping, not reproduced.
// ---------------------------------------------------------------------------
// @lift 00401840
// @this none (object pointer at [ebp+8])
// @branches 1
// @indirect 1
bool EnableOnceAndQuery(OnceQuery *object)
{
    if (object->field00b == 0) {
        object->field00b = 1;
        return true;
    }
    u32 out[0xD4 / 4];                         // uninitialised, as in the guest
    u32 sub = object->field04;
    u32 fn = ((u32 *)*(u32 *)sub)[9];           // vtable + 0x24
    ((void (*)(u32, u32 *))fn)(sub, out);
    return out[7] != 0;                         // [ebp-0xB8] = buffer + 0x1C
}
// ---------------------------------------------------------------------------
// 006AA360 - refcounted pair assign (variant A). The source pair arrives in
// eax and the destination is edi. A zeroed stack pair is filled by the pair
// copy 0x006AA430, then the destination takes the temp pair and the previous
// +0x04 target is released (two atomic counters, two vtable slots).
//
// NOTE: that the temp is a pair copy of the source follows from the use order
// ([temp+0] -> +0x00, [temp+4] -> +0x04), not from proven slot identity.
// ---------------------------------------------------------------------------
// @lift 006AA360
// @this edi (source pair in eax)
// @class RefPairHolder
// @branches 3
// @indirect 2
// @extra 0x00 ([edi] is a zero-offset store, so the measured set only has 0x04)
void RefPairHolder::AssignA(u32 source)
{
    u32 temp[2] = { 0, 0 };
    Sub6AA430(temp, (void *)source);
    u32 previous = field04;
    field04 = temp[1];
    field00 = temp[0];
    ReleaseRefPair(previous);
}
// ---------------------------------------------------------------------------
// 006AA3D0 - refcounted pair assign (variant B): the same sequence as
// 0x006AA360, only the temp is a frame-local pair (ebp-8/ebp-4) filled by
// 0x006AA4C0 instead of an esp-relative one.
// ---------------------------------------------------------------------------
// @lift 006AA3D0
// @this edi (source pair in eax)
// @class RefPairHolder
// @branches 3
// @indirect 2
// @extra 0x00 ([edi] is a zero-offset store, so the measured set only has 0x04)
void RefPairHolder::AssignB(u32 source)
{
    u32 temp[2] = { 0, 0 };
    Sub6AA4C0(temp, (void *)source);
    u32 previous = field04;
    field04 = temp[1];
    field00 = temp[0];
    ReleaseRefPair(previous);
}
// ---------------------------------------------------------------------------
// 006C1F60 - memberwise copy: 16 bytes, the dwords +0x10..+0x24, the float
// +0x28, then eight 0x68-byte sub-objects (at +0x2C, +0x94, +0xFC, +0x164,
// +0x1CC, +0x234, +0x29C, +0x304) through the memberwise copy 0x0068ED40.
// Destination in esi (returned in eax), source in edi.
// ---------------------------------------------------------------------------
// @lift 006C1F60
// @this esi
// @class clTaskBase
// @branches 1
// @indirect 0
clTaskBase *CopyNodeState(clTaskBase *dst, const clTaskBase *src)
{
    u8 *d = (u8 *)dst;
    const u8 *s = (const u8 *)src;
    CopyBlock16(d, s);
    dst->field10 = src->field10;
    dst->field14 = src->field14;
    dst->field18 = src->field18;
    dst->field1C = src->field1C;
    dst->field20 = src->field20;
    dst->field24 = src->field24;
    *(float *)(d + 0x28) = *(const float *)(s + 0x28);
    for (u32 off = 0x2C; off <= 0x304; off += 0x68)
        Sub68ED40((void *)(s + off), d + off);
    return dst;
}
// ---------------------------------------------------------------------------
// 00620320 - task-node constructor: base vtable 0xA101D0 with kind 0, link
// into the manager list pair (+0x00/+0x04), derived vtable 0x009BC730, then
// 0x13 zeroed 0xC-byte records at +0x38, a 0x528-byte zeroed area at +0x128 and
// 0x20 0x24-byte records at +0x650 (fields 0x16, 0x1F, 0x100, rest zero).
// ---------------------------------------------------------------------------
// @lift 00620320
// @this esi
// @class clTaskBase
// @branches 4
// @indirect 0
// @extra 0x00 (zero-offset vtable store has no offset literal in the lift)
// @delegated 0x0C
void clTaskBase::Init_9BC730()
{
    field04 = 0;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    TaskListSet *root = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    LinkTaskNode(this, &root->head00, &root->tail04);
    vtable = (void *)0x009BC730;
    field30 = 0x0F;
    field2C = 0;
    field1Cb = 0;
    u8 *record = (u8 *)this + 0x38;
    for (u32 i = 0; i < 0x13; ++i) {
        *(u32 *)(record + 0x00) = 0;
        *(u32 *)(record + 0x04) = 0;
        *(u32 *)(record + 0x08) = 0;
        record += 0x0C;
    }
    Memset((u8 *)this + 0x128, 0, 0x528);
    u8 *entry = (u8 *)this + 0x650;
    for (u32 i = 0; i < 0x20; ++i) {
        *(u32 *)(entry + 0x00) = 0;
        *(u32 *)(entry + 0x04) = 0;
        *(u32 *)(entry + 0x08) = 0x16;
        *(u32 *)(entry + 0x0C) = 0x1F;
        *(u32 *)(entry + 0x10) = 0;
        *(u32 *)(entry + 0x14) = 0;
        *(u8 *)(entry + 0x18) = 0;
        *(u32 *)(entry + 0x1C) = 0;
        *(u16 *)(entry + 0x20) = 0x100;
        entry += 0x24;
    }
}
// ---------------------------------------------------------------------------
// 008571A0 - sequence stop: only in state 2 with both +0x18 and +0x14 set. The
// +0x18 sub-object is queried (slot 0x24, out word at [ebp-4]); the call is
// dropped when it reports 0x80004004, 0x80040227 or 3. With the +0x38 byte
// clear it forwards to 0x00857170; otherwise it stops +0x14 (slot 0x24),
// calls the release pointer [0x9431C4] with 0, asks +0x1C's slot 0x38 for
// (pair, 1, 0, 0), and finally stops the +0x14 object again (slot 0x1C).
// ---------------------------------------------------------------------------
// @lift 008571A0
// @this esi
// @class clTaskBase
// @branches 7
// @indirect 5
bool clTaskBase::StopSequence()
{
    if (field08 != 2)
        return false;
    if (field18 == 0)
        return false;
    if (field14 == 0)
        return false;

    u32 sub = field18;
    u32 out;
    s32 hr = ((s32 (*)(u32, u32, u32 *))((u32 *)*(u32 *)sub)[0x24 / 4])(sub, 0, &out);
    if (hr == (s32)0x80004004)
        return false;
    if (hr == (s32)0x80040227)
        return false;
    if (out == 3)
        return false;

    if (field38b == 0) {
        Sub857170(this);
        return true;
    }

    u32 objectA = field14;
    ((void (*)(u32))((u32 *)*(u32 *)objectA)[0x24 / 4])(objectA);
    ((void (*)(u32))g_releaseTwoB)(0);

    u32 objectB = field1C;
    u32 pair[2] = { 0, 0 };
    ((void (*)(u32, u32 *, u32, u32, u32))((u32 *)*(u32 *)objectB)[0x38 / 4])(
        objectB, pair, 1, 0, 0);

    u32 tail = field14;
    ((void (*)(u32))((u32 *)*(u32 *)tail)[0x1C / 4])(tail);
    return true;
}
// ---------------------------------------------------------------------------
// 00672520 - state gate. With the +0xC40 object's +0xC4 word not -1: three
// x87 threshold tests, then two predicate calls (0x00672750, 0x006CF1B0).
// On success the +0xC44 object's slot 0x80 runs; when the +0xD0 object's
// +0x04 child has a +0x08 pointer accepted by 0x0067B590 for the +0xB3C
// buffer, slot 0x80 runs again and its result is stored at +0xC44 +0x5C
// with +0x830 cleared.
//
// NOTE: the x87 parity idioms are reproduced exactly; `jnp` after
// `fcom`/`fcomp` tests C0 xor C2, which for an ordered compare means only
// "less" - so each test is `if (0.0f < value) return false;` including the
// unordered (NaN) case, which falls through.
// ---------------------------------------------------------------------------
// @lift 00672520
// @this esi
// @class clTaskBase
// @branches 8
// @indirect 2
bool clTaskBase::PollStateGate()
{
    u32 sub = fieldC40;
    if (*(u32 *)(sub + 0xC4) == 0xFFFFFFFF)
        return false;
    if (0.0f < *(float *)(sub + 0xB0))
        return false;
    if ((s32)*(u32 *)(sub + 0xBC) <= 0)
        return false;
    if (0.0f < *(float *)(sub + 0xB4))
        return false;
    if (!Sub672750())
        return false;
    if (!((clTaskBase *)sub)->UpdateMenuBinding((void *)sub))
        return false;

    CallSlot80((void *)fieldC44);
    u32 child = *(u32 *)(fieldD0 + 0x04);
    if (child != 0) {
        u32 target = *(u32 *)(child + 0x08);
        if (Sub67B590((void *)target, (u8 *)this + 0xB3C)) {
            u32 value = CallSlot80((void *)fieldC44);
            *(u32 *)(fieldC44 + 0x5C) = value;
            *(float *)((u8 *)this + 0x830) = 0.0f;
        }
    }
    return true;
}
// ---------------------------------------------------------------------------
// 0076D3B0 - task-node constructor: base vtable 0xA101D0 with kind 0xD, link
// into the manager list pair (+0x9C/+0xA0), derived vtable 0x009F5F28, a
// 0x40-element array of 0x1C-byte elements at +0x38 (ctor 0x0076D4C0, init
// 0x00625D90), 0x700 bytes zeroed over it, the float at +0x73C cleared and
// +0x738 = 0. The guest's SEH frame is compiler bookkeeping, not reproduced.
// ---------------------------------------------------------------------------
// @lift 0076D3B0
// @this esi ([ebp+8])
// @class clTaskBase
// @branches 2
// @indirect 0
// @extra 0x00 (zero-offset vtable store has no offset literal in the lift)
// @delegated 0x0C
void clTaskBase::Init_9F5F28()
{
    vtable = (void *)0x00A101D0;
    kind = 0x0D;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    TaskListSet *root = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    LinkTaskNode(this, &root->head9C, &root->tailA0);
    vtable = (void *)0x009F5F28;
    field30 = 0x0F;
    field2C = 0;
    field1Cb = 0;
    ArrayConstruct((u8 *)this + 0x38, 0x1C, 0x40,
                   (void (*)(void *))0x0076D4C0, (void *)0x00625D90);
    Memset((u8 *)this + 0x38, 0, 0x700);
    *(float *)((u8 *)this + 0x73C) = 0.0f;
    field738 = 0;
}
// ---------------------------------------------------------------------------
// 006FB8E0 - initialises a 0x8A0-byte buffer node: header words +0x00..+0x0F,
// a zeroed 0x7F0-byte buffer at +0x10 and four zeroed 0x14-byte records at
// +0x800. The tail words are then programmed (+0x888..+0x890 = 0, +0x894 =
// -1, +0x898w = 0, +0x89C = the stack argument), the first 0x800 bytes and the
// 0x50-byte block at +0x800 are zeroed, the 12-dword array at +0x854 and
// +0x884 cleared, and the cached device id [0x00A7AF18] stored at +0x850.
// Returns the node.
// ---------------------------------------------------------------------------
// @lift 006FB8E0
// @this esi ([ebp+8] is the argument)
// @class TaskBufferNode
// @branches 1
// @indirect 0
// @extra 0x00 (zero-offset store has no offset literal in the lift)
void *InitTaskBufferNode(TaskBufferNode *node, u32 arg)
{
    node->field00 = 0;
    node->field04 = 0;
    node->field08 = 0;
    node->field0Cb = 0;
    node->field0Dw = 0;
    node->field0Fb = 0;
    Memset((u8 *)node + 0x10, 0, 0x7F0);
    u8 *record = (u8 *)node + 0x800;
    for (u32 i = 0; i < 4; ++i) {
        *(u16 *)(record + 0x00) = 0;
        *(u16 *)(record + 0x02) = 0;
        *(u32 *)(record + 0x04) = 0;
        *(u32 *)(record + 0x08) = 0;
        *(u8 *)(record + 0x0C) = 0;
        *(u16 *)(record + 0x0D) = 0;
        *(u8 *)(record + 0x0F) = 0;
        record += 0x14;
    }
    node->field888 = 0;
    node->field88C = 0;
    node->field890 = 0;
    node->field894 = 0xFFFFFFFF;
    node->field898w = 0;
    node->field89C = arg;
    Memset((u8 *)node, 0, 0x800);
    Memset((u8 *)node + 0x800, 0, 0x50);
    node->field854 = 0;
    node->field858 = 0;
    node->field85C = 0;
    node->field860 = 0;
    node->field864 = 0;
    node->field868 = 0;
    node->field86C = 0;
    node->field870 = 0;
    node->field874 = 0;
    node->field878 = 0;
    node->field87C = 0;
    node->field880 = 0;
    node->field884 = 0;
    node->field850 = g_deviceCache;
    return node;
}
// ---------------------------------------------------------------------------
// 008207D0 - creates the +0x20 sub-object (4 bytes, initialised by 0x00888720
// with a hidden 0x200 in edi, its +0x28 byte set), then a 0x1C-byte callback
// node (+0x1C): { 0x1E, 0, 0, 0, this, 0x00820E60, 0 } appended to the
// +0xF00/+0xF04 list of the object at [[0x00EAF4B4]+4]; +0x28 = 0xFFFFFF70.
// The guest's SEH frame and construction byte are compiler bookkeeping.
// ---------------------------------------------------------------------------
// @lift 008207D0
// @this esi
// @class clTaskBase
// @branches 5
// @indirect 0
void clTaskBase::CreateCallbackNode()
{
    void *alloc = OperatorNew(4);
    u32 created = (alloc != nullptr) ? Sub888720(alloc, 0x200) : 0;
    field20 = created;
    u32 inner = *(u32 *)created;
    *(u8 *)(inner + 0x28) = 1;

    u32 node = (u32)OperatorNew(0x1C);
    if (node == 0) {
        field1C = 0;
    } else {
        u32 *callback = (u32 *)node;
        callback[0] = 0x1E;
        callback[1] = 0;
        callback[2] = 0;
        callback[3] = 0;
        callback[4] = (u32)this;
        callback[5] = 0x00820E60;
        callback[6] = 0;
        u32 owner = g_updateQueueRoot;
        if (owner != 0) {
            u32 list = *(u32 *)(owner + 0x04);
            if (*(u32 *)(list + 0xF00) == 0)
                *(u32 *)(list + 0xF00) = node;
            u32 tail = *(u32 *)(list + 0xF04);
            if (tail != 0) {
                *(u32 *)(tail + 0x0C) = node;
                callback[2] = tail;
            }
            *(u32 *)(list + 0xF04) = node;
        }
        field1C = node;
    }
    field28 = 0xFFFFFF70;
}
// ---------------------------------------------------------------------------
// 00610590 - mode state machine on +0x20 (one stack argument, unused here):
//   0: when +0x58 is set, allocate the 0x248-byte +0x256C object (0x0076E310)
//      and start it with the +0x48 string (SSO pointer when +0x5C < 0x10)
//      through 0x0076E4D0; then +0x20 increments while below 3;
//   1: with +0x256C set, run its vtable slot 0x08 with 1.0f, then 0x0076E680,
//      the +0x244 byte test, 0x0076E610 and 0x0060FB90;
//   2: reports success; anything else reports failure.
// ---------------------------------------------------------------------------
// @lift 00610590
// @this esi
// @class clTaskBase
// @branches 11
// @indirect 1
// @extra 0x48 (the SSO buffer is reached only through lea)
bool clTaskBase::StepModeState(u32 arg)
{
    (void)arg;
    switch (field20) {
    case 0:
        if (field58 != 0) {
            u32 node = (u32)OperatorNew(0x248);
            if (node != 0)
                ((clTaskBase *)node)->Init_9F6024();
            field256C = node;
            if (node != 0) {
                u32 text = (field5C < 0x10) ? (u32)&field48 : field48;
                BuildStringSlots((void *)node, (void *)text);
            }
        }
        if (field20 < 3)
            ++field20;
        return false;
    case 1: {
        if (field256C == 0)
            return true;
        ((void (*)(void *, float))((u32 *)*(u32 *)field256C)[0x08 / 4])((void *)field256C, 1.0f);
        u8 result = Sub76E680((void *)field256C) ? 1 : 0;
        if (result != 0)
            return false;
        u32 node = field256C;
        if (*(u8 *)(node + 0x244) == result)
            return false;
        Sub76E610();
        Sub60FB90(this);
        return false;
    }
    case 2:
        return true;
    default:
        return false;
    }
}
// ---------------------------------------------------------------------------
// 007D9DE0 - sequence-node update: the +0x00 sub-object's slot 0x2C gates the
// whole body (the call runs with ecx = this, eax = [this]; NOTE the register
// split). Then the +0x398 sub-object is passed to 0x00781B60, the embedded
// +0x42C object's slot 0x14 receives (0x692E35CF, 1), and the +0x38 node's
// +0x64 mode selects: 1 -> tail, 2 -> the +0xE8C object's slot 0x14, other ->
// start the +0x60 list entry via 0x00690B20 and store a 0x15B request built
// from the g_labelIndex byte string, then run +0xE8C and set mode 1. Finally
// +0x534 = 1 and +0x14C is normalised from -1/0xF to 0x10.
// ---------------------------------------------------------------------------
// @lift 007D9DE0
// @this edi
// @class SequenceNodeD
// @branches 6
// @indirect 3
// @extra 0x00, 0x398 (zero-offset read and lea-only sub-object)
void SequenceNodeD::Update()
{
    u32 inner = field00;
    if (!((bool (*)(void *))((u32 *)*(u32 *)inner)[0x2C / 4])((void *)this))
        return;
    Sub781B60((void *)&field398);
    ((void (*)(void *, u32, u32))((u32 *)*(u32 *)&field42C)[0x14 / 4])(
        (void *)&field42C, 0x692E35CF, 1);

    u32 node = field38;
    u32 mode = *(u32 *)(node + 0x64);
    if (mode != 1) {
        if (mode != 2) {
            u32 *list = (u32 *)(node + 0x60);
            if (*list != 0)
                Sub690B20(list);
            u32 label = g_labelIndex;
            u32 textBuf[4];
            Sub433CE0(textBuf, label);
            *list = Sub690940(0x15B, textBuf, 0);
        }
        u32 embedded = node + 0xE8C;
        ((void (*)(void *, u32, u32))((u32 *)*(u32 *)embedded)[0x14 / 4])(
            (void *)embedded, 0xD548D602, 0);
        *(u32 *)(node + 0x64) = 1;
    }
    field534 = 1;
    u32 value = field14C;
    if (value == 0xFFFFFFFF || value == 0x0F)
        field14C = 0x10;
}
// ---------------------------------------------------------------------------
// 007B8360 - boot/attract state update. The first call arms the boot flag
// [0x00EC3858] bit 0, clears [0x00EC3860] and initialises 0x00942600. The
// +0x40 selector (1..6, jump table at 0x007B845C read from the image: 0,1 ->
// 0x7B83C1; 2,3 -> 0x7B83C9; 4,5 -> 0x7B83CC) drives the +0x48/+0x4C pair.
// Then a one-shot slot-0x14 call on the +0x5C sub-object, a boot-singleton
// update ([0x00EC3738]: +0xF0 and a 0x64-byte clear at +0x10C when +0xFC < 2)
// and a reset of the +0x130/+0x178/+0x184 fields plus the [0x00EAEE6C] +0x14
// object's effect words.
// ---------------------------------------------------------------------------
// @lift 007B8360
// @this edi
// @class clTaskBase
// @branches 9
// @indirect 1
void clTaskBase::UpdateBootState()
{
    if ((g_bootFlag & 1) == 0) {
        g_bootFlag |= 1;
        g_bootNode = 0;
        Sub8C6AED((void *)0x00942600);
    }
    Sub868D60(3, (void *)0x009FC378, 0x20);

    if (field48 != 2) {
        u32 index = field40 - 1;
        if (index <= 5) {
            switch (index) {   // table at 0x007B845C (PE)
            case 0:
            case 1:
                field48 = 2;   // 0x007B83C1
                field40 = 2;
                break;
            case 2:
            case 3:
                field40 = 5;   // 0x007B83C9
                field4C = 2;   // falls into 0x007B83CC
                break;
            case 4:
            case 5:
                field4C = 2;   // 0x007B83CC
                break;
            }
        }
    }

    if (field59b == 0) {
        u32 sub = field5C + 0x58;
        field59b = 1;
        ((void (*)(void *, u32, u32))((u32 *)*(u32 *)sub)[0x14 / 4])(
            (void *)sub, 0x5C76F347, 1);
    }

    u32 boot = g_bootSingleton;
    if (*(s32 *)(boot + 0xFC) < 2)
        *(u32 *)(boot + 0xF0) = 0x0A;
    Memset((void *)(boot + 0x10C), 0, 0x64);
    *(u32 *)(boot + 0x10) = 0;
    *(u32 *)(boot + 0x14) = 0;
    field130 = 0x0F;
    field178 = 0;
    field184b = 0;
    u32 manager = g_bootManagerB;
    u32 effect = *(u32 *)(manager + 0x14);
    if (effect != 0) {
        *(u8 *)(effect + 0xEC2) = 1;
        *(float *)(effect + 0xEB8) = 0.0f;
        *(u16 *)(effect + 0xEBC) = 1;
    }
}
// ---------------------------------------------------------------------------
// 008007C0 - task-node constructor: base vtable 0xA101D0, link into the
// manager list pair (+0x00/+0x04), derived vtable 0x00A09F28, a 5-element
// array of 0x14-byte elements at +0x1C (ctor 0x00486430, init 0x00486450),
// then the 0x80..0xC0 parameter band (0x80 = 0xC, 0x84 = 1, 0x88 = -1,
// 0x8C = 5, 0x90 = 0xB, 0x94 = 0x14, 0x98 = 0xD, 0x9C/0xB0 = 0x009B3708,
// 0xA8/0xBC = 0x00876500, 0xAC/0xC0 bytes = 0).
// ---------------------------------------------------------------------------
// @lift 008007C0
// @this esi ([ebp+8])
// @class clTaskBase
// @branches 2
// @indirect 0
// @extra 0x00 (zero-offset vtable store has no offset literal in the lift)
// @delegated 0x0C
void clTaskBase::Init_A09F28()
{
    field04 = 0;
    field08 = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    TaskListSet *root = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    LinkTaskNode(this, &root->head00, &root->tail04);
    vtable = (void *)0x00A09F28;
    ArrayConstruct((u8 *)this + 0x1C, 0x14, 5,
                   (void (*)(void *))0x00486430, (void *)0x00486450);
    field84 = 1;
    field80 = 0x0C;
    field8C = 5;
    field90 = 0x0B;
    field94 = 0x14;
    field98 = 0x0D;
    field88 = 0xFFFFFFFF;
    fieldA0 = 0;
    fieldA4 = 0;
    fieldA8 = 0x00876500;
    fieldAC = 0;
    field9C = 0x009B3708;
    fieldB4 = 0;
    fieldB8 = 0;
    fieldBC = 0x00876500;
    fieldC0 = 0;
    fieldB0 = 0x009B3708;
}
// ---------------------------------------------------------------------------
// 006F6EF0 - task-node constructor: kind 3, link into the manager list pair
// (+0x24/+0x28), derived vtable 0x009ECD84, the +0x48..+0x58 zero band, a
// sub-object at +0x5C { 0, 0x20, 0 } started by 0x004BA630, zero floats
// +0x70..+0x7C and dwords +0x38..+0x44, then 0x006F7100 with this in edi.
// ---------------------------------------------------------------------------
// @lift 006F6EF0
// @this ebx ([ebp+8])
// @class clTaskBase
// @branches 2
// @indirect 0
// @extra 0x00 (zero-offset vtable store has no offset literal in the lift), 0x5C, 0x60, 0x64 (reached through esi after lea)
// @delegated 0x0C
void clTaskBase::Init_9ECD84()
{
    kind = 3;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    TaskListSet *root = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    LinkTaskNode(this, &root->head24, &root->tail28);
    vtable = (void *)0x009ECD84;
    field30 = 0x0F;
    field2C = 0;
    field1Cb = 0;
    field48 = 0;
    field4C = 0;
    field50 = 0;
    field54 = 0;
    field58 = 0;
    field5C = 0;
    field60 = 0x20;
    field64 = 0;
    Sub4BA630((void *)&field5C);
    field68 = 0;
    field6C = 0;
    *(float *)((u8 *)this + 0x78) = 0.0f;
    *(float *)((u8 *)this + 0x74) = 0.0f;
    *(float *)((u8 *)this + 0x70) = 0.0f;
    *(float *)((u8 *)this + 0x7C) = 0.0f;
    field38 = 0;
    field3C = 0;
    field40 = 0;
    field44 = 0;
    Sub6F7100((void *)this);
}
// ---------------------------------------------------------------------------
// 00721550 - task-node constructor: kind 8, link into the manager list pair
// (+0x60/+0x64), derived vtable 0x009EE904, the +0x38/+0x3C pair, a sub-object
// at +0x40 { 0, 0x20, 0 } started by 0x004BA630, a 0x78-byte object allocated
// and initialised by 0x00402A20 (stored at +0x3C) and handed to
// 0x00402F90 with 0x009EE8EC as the interface.
// ---------------------------------------------------------------------------
// @lift 00721550
// @this ebx ([ebp+8])
// @class clTaskBase
// @branches 3
// @indirect 0
// @extra 0x00 (zero-offset vtable store has no offset literal in the lift), 0x40, 0x44, 0x48 (reached through esi after lea)
// @delegated 0x0C
void clTaskBase::Init_9EE904()
{
    kind = 8;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    TaskListSet *root = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    LinkTaskNode(this, &root->head60, &root->tail64);
    vtable = (void *)0x009EE904;
    field30 = 0x0F;
    field2C = 0;
    field1Cb = 0;
    field38 = 0;
    field3C = 0;
    field40 = 0;
    field44 = 0x20;
    field48 = 0;
    Sub4BA630((void *)&field40);
    void *mem = OperatorNew(0x78);
    if (mem != nullptr)
        Sub402A20(mem);
    field3C = (u32)mem;
    UiAssetLoader((void *)0x009EE8EC, mem);
}
// ---------------------------------------------------------------------------
// 007CFFB0 - fills the first free slot of the pair vector at +0x728. A free
// slot is an entry whose [this + index*4] word is -1; the index is
// (vector[index].field04 + vector[index].field00*4 + 0x14) and +0x738 is the
// running index. For a free slot a 0x30-byte request is built (entry pointer,
// its value, count 1, dimensions 0x100) and submitted through 0x00620540 with
// the +0x1A0 word; the returned id is stored back in the slot.
// ---------------------------------------------------------------------------
// @lift 007CFFB0
// @this esi
// @class clTaskBase
// @branches 6
// @indirect 0
void clTaskBase::FillFreeSlot()
{
    u32 begin = field728;
    u32 end = field72C;
    if (begin == end)
        return;
    if (field738 >= (u32)((s32)(end - begin) >> 3))
        return;
    if (!Sub620940((void *)begin, field1A0, 0xFFFFFFFF))
        return;
    if (field738 >= (u32)((s32)(field72C - field728) >> 3))
        return;

    u32 base = field728;
    u32 index = field738;
    for (;;) {
        u32 value = *(u32 *)(base + index * 8);
        u32 entryValue = *(u32 *)(base + index * 8 + 4);
        u32 slot = entryValue + value * 4 + 0x14;
        if (*(u32 *)((u8 *)this + slot * 4) == 0xFFFFFFFF)
            break;
        ++index;
        field738 = index;
        if (index >= (u32)((s32)(field72C - base) >> 3))
            return;
    }

    u8 request[0x30];
    Memset(request, 0, 0x2C);
    u32 *entry = (u32 *)(base + index * 8 + 4);
    *(u32 *)(request + 0x00) = *(u32 *)(base + index * 8);
    *(u32 *)(request + 0x20) = *entry;
    *(u32 *)(request + 0x14) = 1;
    *(u32 *)(request + 0x04) = 0;
    *(u32 *)(request + 0x08) = 0;
    *(u32 *)(request + 0x0C) = 0;
    *(u32 *)(request + 0x1A) = 0;
    *(u16 *)(request + 0x18) = 0x100;
    u32 id = Sub620540(request, field1A0);
    u32 value = *(u32 *)(base + index * 8);
    u32 target = *entry;
    u32 slot = target + value * 4 + 0x14;
    *(u32 *)((u8 *)this + slot * 4) = id;
}
// ---------------------------------------------------------------------------
// 006FC100 - task-node constructor: base vtable 0xA101D0, kind 8, link into
// the manager list pair (+0x60/+0x64), derived vtable 0x009ED7D8. The two
// slots +0x38/+0x3C are then filled from the object pool: per slot the object
// counter increments, [0x00943374] allocates 0x8A0 bytes; on success
// 0x006FB8E0 builds the buffer node with the argument from the two-entry table
// [0x009ED7CC], on failure the free-list/insert/register function slots run
// and the slot stays null.
// ---------------------------------------------------------------------------
// @lift 006FC100
// @this edi
// @class clTaskBase
// @branches 4
// @indirect 4
// @extra 0x00 (zero-offset vtable store has no offset literal in the lift), 0x38 (slots reached through lea)
// @delegated 0x0C
void clTaskBase::Init_9ED7D8()
{
    kind = 8;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    TaskListSet *root = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    LinkTaskNode(this, &root->head60, &root->tail64);
    vtable = (void *)0x009ED7D8;
    field30 = 0x0F;
    field2C = 0;
    field1Cb = 0;
    u32 *slots = &field38;
    slots[0] = 0;
    slots[1] = 0;
    for (u32 i = 0; i < 2; ++i) {
        ++g_objectCount;
        u32 mem = ((u32 (*)(u32))g_allocFn)(0x8A0);
        u32 node;
        if (mem == 0) {
            ((void (*)(u32, u32))g_freeListFn)(0, 0);
            ((void (*)(u32, u32, u32, u32))g_insertFn)(0x00EAB8A0, 0x00A10178, 0x8C, g_objectCount);
            ((void (*)(u32, u32, u32, u32))g_registerFn)(0, 0x00EAB8A0, 0x00A10168, 0x51000);
            node = 0;
        } else {
            node = (u32)InitTaskBufferNode((TaskBufferNode *)mem, (&g_bufferInitArgs)[i]);
        }
        slots[i] = node;
    }
}
// ---------------------------------------------------------------------------
// 00749430 - clears event bits: for the 8 objects of the 2x4 pointer table at
// [0x00EAEE90] (each non-null), the bit (5 % [object+0xF0]) of the word
// ([object+0xEC] + (5 / [object+0xF0])*4) is cleared. Then the pending flag
// [0x00EAEE84] triggers 0x007410A0(1) and the event manager's +0x430 busy byte
// is cleared.
// ---------------------------------------------------------------------------
// @lift 00749430
// @this none (no object argument)
// @branches 8
// @indirect 0
void ClearEventBits()
{
    u32 root = g_eventBitsRoot;
    if (root != 0) {
        u32 *slot = (u32 *)(root + 8);
        for (u32 i = 0; i < 2; ++i) {
            for (u32 j = 0; j < 4; ++j) {
                u32 object = slot[j - 1];
                if (object == 0)
                    continue;
                u32 divisor = *(u32 *)(object + 0xF0);
                u32 quotient = 5 / divisor;
                u32 remainder = 5 % divisor;
                u32 *word = (u32 *)(*(u32 *)(object + 0xEC) + quotient * 4);
                *word &= ~(1u << remainder);
            }
            slot += 4;
        }
    }
    if (g_pendingEventFlag != 0)
        Sub7410A0(1);
    u32 events = g_eventManager;
    if (events != 0)
        *(u8 *)(events + 0x430) = 0;
}
// ---------------------------------------------------------------------------
// 00746B00 - element-vector maintenance (element count via the 0x88888889
// sequence). With more than 0x80 elements: when the vector is not exactly
// 0x1E00 bytes long the storage is moved through 0x008A8E50 + 0x00746EA0 and
// the end pointer updated. Otherwise (below 0x80): grow by 0x00746BE0, move
// through 0x00746D80, then advance the end pointer by 0x3C bytes per missing
// element (the (x<<4)-x form of the lift).
// ---------------------------------------------------------------------------
// @lift 00746B00
// @this esi
// @class GrowVector
// @branches 3
// @indirect 0
// @extra 0x00 (zero-offset read has no offset literal in the lift)
void GrowVector::GrowElements()
{
    u32 begin = field00;
    u32 end = field04;
    u32 savedEnd = end;
    u32 count = (u32)MagicIndexCount(end - begin);

    if (count > 0x80) {
        if (begin + 0x1E00 == end)
            return;
        u32 result = Sub8A8E50(end, savedEnd);
        Sub746EA0(end, savedEnd, result);
        field04 = result;
        return;
    }

    if (count >= 0x80)
        return;
    Sub746BE0(0x80 - count);
    u32 end2 = field04;
    u32 count2 = (u32)MagicIndexCount(end2 - field00);
    Sub746D80(end2, 0x80 - count2, savedEnd);
    u32 end3 = field04;
    u32 count3 = (u32)MagicIndexCount(end3 - field00);
    u32 missing = 0x80 - count3;
    u32 step = (missing << 4) - missing;
    field04 = end3 + step * 4;
}
// ---------------------------------------------------------------------------
// 00870E60 - adds the base value (eax) to the word at +0x10 and walks the
// +0x0C entries: each 8-byte entry gets the base added to both words, and each
// of the nine pointers +0x24..+0x44 of the entry's owner is advanced by the
// base, its own +0x08 field following. Role inferred (pointer fixup), not
// established.
// ---------------------------------------------------------------------------
// @lift 00870E60
// @this esi
// @class clTaskBase
// @branches 12
// @indirect 0
void clTaskBase::AddBaseToPointers(u32 base)
{
    if (field10 == 0)
        return;
    field10 += base;
    if ((s32)field0C <= 0)
        return;
    for (u32 i = 0; i < field0C; ++i) {
        u32 *entry = (u32 *)(field10 + i * 8);
        entry[0] += base;
        entry[1] += base;
        u32 owner = entry[1];
        for (u32 k = 0; k < 9; ++k) {
            u32 *slot = (u32 *)(owner + 0x24 + k * 4);
            if (*slot != 0) {
                *slot += base;
                *(u32 *)(*slot + 8) += base;
            }
        }
    }
}
// ---------------------------------------------------------------------------
// 006A6FF0 - ensures the two sub-nodes at +0xF1C (0x220 bytes, init
// 0x006C01A0) and +0xF18 (0x90 bytes, init 0x006BF620), cross-links them
// (+0xAC = +0xF18, +0x90 = 1, +0xF2E = 0x101). When +0xF2F is set and the
// +0xF1C node's +0x91 byte is set, the +0x95C object's +0x8C word is cleared
// if it is -1 or 0xF, +0xF2E is cleared, +0x977 is set and +0x7C becomes 0x13.
// ---------------------------------------------------------------------------
// @lift 006A6FF0
// @this esi
// @class clTaskBase
// @branches 9
// @indirect 0
void clTaskBase::EnsureSubNodes()
{
    if (fieldF2Fb == 0) {
        if (fieldF1C == 0) {
            void *mem = OperatorNew(0x220);
            fieldF1C = mem ? Sub6C01A0(mem) : 0;
        }
        if (fieldF18 == 0) {
            void *mem = OperatorNew(0x90);
            fieldF18 = mem ? Sub6BF620(mem) : 0;
        }
        u32 node = fieldF1C;
        *(u32 *)(node + 0xAC) = fieldF18;
        *(u8 *)(fieldF1C + 0x90) = 1;
        fieldF2Ew = 0x101;
        if (fieldF2Fb == 0)
            return;
    }
    u32 node = fieldF1C;
    if (*(u8 *)(node + 0x91) == 0)
        return;
    u32 owner = field95C;
    fieldF2Ew = 0;
    field977b = 1;
    u32 value = *(u32 *)(owner + 0x8C);
    if (value == 0xFFFFFFFF || value == 0x0F)
        *(u32 *)(owner + 0x8C) = 0;
    field7C = 0x13;
}
// ---------------------------------------------------------------------------
// 00723600 - builds the +0x178 slot table. Loop index at [ebp-4]: for the
// first slot 0x00722EB0(this) is tried and its non-negative result stored;
// otherwise 0x007230E0() is tried (non-negative result stored at
// [this + index*8 + 0x178]) or 0x00722BB0(this) fills the slot. The remaining
// slots copy keys/indices out of the +0x198 table and the +0x188 array
// (8-byte and 0x1C-byte strides); the index bookkeeping is reproduced exactly,
// including the +2 skip after a found pair.
//
// NOTE: the register reuse in the lift (esi serving as index, table cursor and
// temporary) is written down here as the local `index` plus explicit cursors.
// ---------------------------------------------------------------------------
// @lift 00723600
// @this edi (object arrives in eax)
// @class clTaskBase
// @branches 12
// @indirect 0
// @extra 0x00 (zero-offset field writes are reached through eax, not this+off)
void clTaskBase::BuildSlotTable()
{
    field58 = 0;
    u32 index = 0;
    if ((s32)field5C <= 0)
        return;
    for (;;) {
        if (index == 0) {
            s32 first = Sub722EB0(this);
            if (first >= 0) {
                field178 = (u32)first;
                ++field58;
                goto next;
            }
        }
        {
            s32 second = Sub7230E0();
            if (second >= 0) {
                *(u32 *)((u8 *)this + index * 8 + 0x178) = (u32)second;
            } else {
                s32 third = Sub722BB0(this);
                if (third < 0)
                    return;
                *(u32 *)((u8 *)this + index * 8 + 0x178) = (u32)third;
                u32 limit = field5C;
                ++field58;
                if (index >= limit - 1)
                    return;
                u32 count = (field19C - field198) >> 3;
                if (count == 0) {
                    // falls through to next with the index unchanged below
                } else {
                    u32 key = *(u32 *)(field188 + (u32)third * 7 * 4);
                    u32 found = 0xFFFFFFFF;
                    for (u32 i = 0; i < count; ++i) {
                        if (*(u32 *)(field198 + i * 8) == key) {
                            found = i;
                            break;
                        }
                    }
                    if (found != 0xFFFFFFFF) {
                        u32 value = *(u32 *)(field198 + found * 8 + 4);
                        u32 match = 0xFFFFFFFF;
                        for (u32 j = 0; j < count; ++j) {
                            if (*(u32 *)(field188 + j * 0x1C) == value) {
                                match = j;
                                break;
                            }
                        }
                        if (match != 0xFFFFFFFF) {
                            *(u32 *)((u8 *)this + (index + 1) * 8 + 0x178) = match;
                            index += 2;
                            if (index < field5C)
                                continue;
                            return;
                        }
                    }
                }
            }
        }
next:
        ++index;
        if (index >= field5C)
            return;
    }
}
// ---------------------------------------------------------------------------
// 008014D0 - task-node constructor: base vtable 0xA101D0, link into the
// manager list pair (+0x00/+0x04), derived vtable 0x00A0DEC4, +0x1C = 0,
// +0x20 = 0x3C, the +0x04 sub-object ensured, then a 0x1C-byte callback node
// { 0x1E, 0, 0, 0, this, 0x00802040, 0 } appended to the [0x00EAF4B4] +0xF00
// list and stored at +0x24 (null when the allocation fails).
// ---------------------------------------------------------------------------
// @lift 008014D0
// @this edi ([ebp+8])
// @class clTaskBase
// @branches 6
// @indirect 0
// @extra 0x00 (zero-offset vtable stores have no offset literal in the lift)
// @delegated 0x0C
void clTaskBase::Init_A0DEC4()
{
    field04 = 0;
    field08 = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    TaskListSet *root = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    LinkTaskNode(this, &root->head00, &root->tail04);
    vtable = (void *)0x00A0DEC4;
    field1C = 0;
    field20 = 0x3C;
    // [0xEC3834] is loaded into esi here and never read again (dead load).
    u32 displayOwner = g_ownerEC3834;
    (void)displayOwner;
    EnsureSubObject();
    u32 node = (u32)OperatorNew(0x1C);
    if (node == 0) {
        field24 = 0;
    } else {
        u32 *callback = (u32 *)node;
        callback[0] = 0x1E;
        callback[1] = 0;
        callback[2] = 0;
        callback[3] = 0;
        callback[4] = (u32)this;
        callback[5] = 0x00802040;
        callback[6] = 0;
        u32 owner = g_updateQueueRoot;
        if (owner != 0) {
            u32 list = *(u32 *)(owner + 0x04);
            if (*(u32 *)(list + 0xF00) == 0)
                *(u32 *)(list + 0xF00) = node;
            u32 tail = *(u32 *)(list + 0xF04);
            if (tail != 0) {
                *(u32 *)(tail + 0x0C) = node;
                callback[2] = tail;
            }
            *(u32 *)(list + 0xF04) = node;
        }
        field24 = node;
    }
}
// ---------------------------------------------------------------------------
// 0060F450 - per-slot owner update. Gated by the +0x29 byte and +0x2564.
// The scene root's +0x4468 and +0x447C objects get their +0x111FC/+0x10814
// words set to 0x10, then for each of the +0x2558 slots (non-null in the
// +0x2564 array): when the +0xC78EC gate and the +0xC7880/+0xC7884 table
// allow it, the +0x2568 value is offered to the +0x255C holder's doubly
// indirect slot 0x7C (argument 0), the owner object is finalised through
// 0x00847E10 (flag set) or 0x00847DC0, and the value is offered again with
// argument 1.
// ---------------------------------------------------------------------------
// @lift 0060F450
// @this edi
// @class clTaskBase
// @branches 17
// @indirect 2
// @extra 0xC7884 (table reached through lea)
void clTaskBase::UpdateSlotOwners(u8 flag)
{
    if (field29b == 0 || field2564 == 0)
        return;
    u32 scene = g_sceneRoot;
    u32 render = *(u32 *)(scene + 0x4468);
    if (render != 0)
        *(u32 *)(render + 0x111FC) = 0x10;
    u32 other = *(u32 *)(scene + 0x447C);
    if (other != 0)
        *(u32 *)(other + 0x10814) = 0x10;

    if ((s32)field2558 <= 0)
        return;
    for (u32 i = 0; i < field2558; ++i) {
        if (*(u32 *)(field2564 + i * 4) == 0)
            continue;
        if (fieldC78ECb != 0 && fieldC7880 != 0) {
            u32 count = fieldC7884;
            if (i >= count || *(u8 *)(count + i + 4) == 0)
                continue;
        }
        u32 value = *(u32 *)(field2568 + i * 4);
        if ((s32)value >= 0) {
            u32 holder = *(u32 *)(field255C + i * 4);
            u32 p1 = *(u32 *)holder;
            if (p1 != 0) {
                u32 p2 = *(u32 *)p1;
                ((void (*)(u32, u32))*(u32 *)(p2 + 0x7C))(value, 0);
            }
        }
        u32 object = *(u32 *)(field2564 + i * 4);
        if (flag != 0)
            Sub847E10((void *)object);
        else
            Sub847DC0((void *)object);
        u32 value2 = *(u32 *)(field2568 + i * 4);
        if ((s32)value2 < 0)
            continue;
        u32 holder2 = *(u32 *)(field255C + i * 4);
        u32 q1 = *(u32 *)holder2;
        if (q1 == 0)
            continue;
        u32 q2 = *(u32 *)q1;
        ((void (*)(u32, u32))*(u32 *)(q2 + 0x7C))(value2, 1);
    }
}
// ---------------------------------------------------------------------------
// 006749C0 - arena record lookup: the record base is [[0x00EAEEA4]+0x2CC],
// records are 0xE08 bytes and the selector (edx, 0..13) picks a 0x100-byte
// band. The jump table at 0x00674AF0 (read from the image) maps selector i to
// 0x006749D6 + i entries in order, i.e. band offset 0x08 + i*0x100; an
// out-of-range selector returns 0. The index arrives in eax.
// ---------------------------------------------------------------------------
// @lift 006749C0
// @this none (index in eax, selector in edx)
// @branches 15
// @indirect 0
u32 LookupArenaEntry(u32 index, u32 selector)
{
    u32 arena = g_arenaRoot;
    if (selector > 0x0D)
        return 0;
    // jump table 0x00674AF0: selector i -> 0x006749D6 + i cases (band i)
    return *(u32 *)(arena + 0x2CC) + index * 0xE08 + 0x08 + selector * 0x100;
}
// ---------------------------------------------------------------------------
// 0078C6C0 - task-node constructor: base vtable 0xA101D0, link into the
// manager list pair (+0x00/+0x04), derived vtable 0x009F988C, +0x30 = 0xF,
// +0x2C = 0, +0x1C = 0, a +0x40 sub-object initialised by 0x00402A20 and
// registered with 0x00402F90 (interface 0x009F6368), +0x39 = 0, +0x3C = 4,
// +0xBC = 0, +0xC0 = 0, then a 0x1C-byte callback node
// { 0x23, 5, 0, 0, this, 0x0078CF10, 0 } appended to the [0x00EAF4B4] +0x11A8
// list and stored at +0xB8 (null on failure). Returns the node.
// ---------------------------------------------------------------------------
// @lift 0078C6C0
// @this esi ([ebp+8])
// @class clTaskBase
// @branches 6
// @indirect 0
// @extra 0x00 (zero-offset vtable stores have no offset literal in the lift), 0x40 (sub-object reached through lea)
// @delegated 0x0C
void clTaskBase::Init_9F988C()
{
    field04 = 0;
    field08 = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    TaskListSet *root = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    LinkTaskNode(this, &root->head00, &root->tail04);
    vtable = (void *)0x009F988C;
    field30 = 0x0F;
    field2C = 0;
    field1Cb = 0;
    field39b = 0;
    field3C = 4;
    Sub402A20((void *)&field40);
    fieldBC = 0;
    fieldC0 = 0;
    UiAssetLoader((void *)0x009F6368, (void *)&field40);
    u32 node = (u32)OperatorNew(0x1C);
    if (node == 0) {
        fieldB8 = 0;
        return;
    }
    u32 *callback = (u32 *)node;
    callback[0] = 0x23;
    callback[1] = 5;
    callback[2] = 0;
    callback[3] = 0;
    callback[4] = (u32)this;
    callback[5] = 0x0078CF10;
    callback[6] = 0;
    u32 owner = g_updateQueueRoot;
    if (owner != 0) {
        u32 list = *(u32 *)(owner + 0x04);
        if (*(u32 *)(list + 0x11A8) == 0)
            *(u32 *)(list + 0x11A8) = node;
        u32 tail = *(u32 *)(list + 0x11AC);
        if (tail != 0) {
            *(u32 *)(tail + 0x0C) = node;
            callback[2] = tail;
        }
        *(u32 *)(list + 0x11AC) = node;
    }
    fieldB8 = node;
}
// ---------------------------------------------------------------------------
// 008B0130 - packs 15 bytes from a source record (src in edx, out at
// [ebp+8]): four dwords A/B/C/D and a word E are interleaved nibble-wise into
// the output. The stack-slot reads of the lift ([ebp-0x1A], -0x16, -0x12,
// -0xE, -0xA) are unaligned views over adjacent locals; the expressions below
// are their exact byte meanings (the uninitialised high bytes of the -0xA view
// never reach the output). The /GS cookie is compiler bookkeeping.
// ---------------------------------------------------------------------------
// @lift 008B0130
// @this none (out at [ebp+8], src in edx)
// @branches 0
// @indirect 0
void PackBitfieldRecord(u8 *out, const u32 *src)
{
    u32 a = src[0];
    u32 b = src[1];
    u32 c = src[2];
    u32 d = src[3];
    u32 e = src[4] & 0xFFFF;
    out[0x0] = (u8)(a >> 4);
    out[0x1] = (u8)((((a >> 24) & 0xF) | ((a << 4) & 0xF0)));
    out[0x2] = (u8)((a >> 16) & 0xFF);
    out[0x3] = (u8)(b >> 4);
    out[0x4] = (u8)((((b >> 24) & 0xF) | ((b << 4) & 0xF0)));
    out[0x5] = (u8)((b >> 16) & 0xFF);
    out[0x6] = (u8)(c >> 4);
    out[0x7] = (u8)((((c >> 24) & 0xF) | ((c << 4) & 0xF0)));
    out[0x8] = (u8)((c >> 16) & 0xFF);
    out[0x9] = (u8)(d >> 4);
    out[0xA] = (u8)((((d >> 24) & 0xF) | ((d << 4) & 0xF0)));
    out[0xB] = (u8)((d >> 16) & 0xFF);
    out[0xC] = (u8)(e >> 4);
    // NOTE: the guest reads the uninitialised dword at [ebp-0xA] for these two
    // bytes; only its low byte and bits 8..11 are used. The value is left
    // undefined here (declared, not initialised).
    u32 uninitTail;
    out[0xD] = (u8)((((uninitTail >> 8) & 0xF) | ((e << 4) & 0xF0)));
    out[0xE] = (u8)(uninitTail & 0xFF);
}
// ---------------------------------------------------------------------------
// 00690D30 - task-node constructor: kind 0x0B, link into the manager list
// pair (+0x84/+0x88), derived vtable 0x009D89B0, then a float band
// (+0x3C..+0x74) cleared except 1.0f at +0x38/+0x4C/+0x60/+0x74, a fresh
// 0x14-byte node holder at +0x78 (its +0x10 byte cleared), the +0x80
// { 0, 0x20, 0 } sub-object started by 0x004BA630, and a 0x58-byte zeroed
// block at +0x7C.
// ---------------------------------------------------------------------------
// @lift 00690D30
// @this ebx ([ebp+8])
// @class clTaskBase
// @branches 5
// @indirect 0
// @extra 0x00 (zero-offset vtable store has no offset literal in the lift), 0x80, 0x84, 0x88 (sub-object reached through lea)
// @delegated 0x0C
void clTaskBase::Init_9D89B0()
{
    kind = 0x0B;
    field08 = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    TaskListSet *root = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    LinkTaskNode(this, &root->head84, &root->tail88);
    vtable = (void *)0x009D89B0;
    field30 = 0x0F;
    field2C = 0;
    field1Cb = 0;
    float *floats = (float *)this;
    floats[0x70 / 4] = 0.0f;
    floats[0x6C / 4] = 0.0f;
    floats[0x68 / 4] = 0.0f;
    floats[0x64 / 4] = 0.0f;
    floats[0x5C / 4] = 0.0f;
    floats[0x58 / 4] = 0.0f;
    floats[0x54 / 4] = 0.0f;
    floats[0x50 / 4] = 0.0f;
    floats[0x48 / 4] = 0.0f;
    floats[0x44 / 4] = 0.0f;
    floats[0x40 / 4] = 0.0f;
    floats[0x3C / 4] = 0.0f;
    floats[0x74 / 4] = 1.0f;
    floats[0x60 / 4] = 1.0f;
    floats[0x4C / 4] = 1.0f;
    floats[0x38 / 4] = 1.0f;

    u32 *holder = (u32 *)OperatorNew(4);
    if (holder != 0) {
        u32 mem = (u32)OperatorNew(0x14);
        if (mem != 0) {
            *(u32 *)(mem + 0x00) = 0;
            *(u32 *)(mem + 0x04) = 0;
            *(u32 *)(mem + 0x08) = 0;
            *(u8 *)(mem + 0x10) = 0;
            *holder = mem;
        } else {
            *holder = 0;
        }
        field78 = (u32)holder;
    } else {
        field78 = 0;
    }
    field7C = 0;
    field80 = 0;
    field88 = 0;
    field84 = 0x20;
    Sub4BA630((void *)&field80);
    u32 data = (u32)OperatorNew(0x58);
    field7C = data;
    for (u32 i = 0; i < 0x58; i += 4)
        *(u32 *)(data + i) = 0;
}
// ---------------------------------------------------------------------------
// 0076E4D0 - fills the 0x80 pointer slots at object+0x44. Per slot: the pool
// counter increments and [0x00943374] allocates 0x5C bytes; on success
// 0x0076DFC0 returns the node, on failure the free-list/insert/register slots
// run and the slot is null. A non-null node gets a 0x228-byte sub-object (or
// the pool fallback), the sub-object is bound at node+0x48 and registered
// through 0x00847AC0 with (source, 0, 4, 0, 1, 0); when its first word is
// non-null its +0x134 becomes 2. The object's +0x244 byte is cleared at the
// end. Arguments: object at [ebp+8], source at [ebp+0xC].
// ---------------------------------------------------------------------------
// @lift 0076E4D0
// @this none (object at [ebp+8])
// @branches 5
// @indirect 8
void BuildStringSlots(void *self, void *source)
{
    u32 *slot = (u32 *)((u8 *)self + 0x44);
    u32 count = 0x80;
    do {
        ++g_objectCount;
        u32 node = ((u32 (*)(u32))g_allocFn)(0x5C);
        if (node != 0) {
            node = Sub76DFC0();
        } else {
            ((void (*)(u32, u32))g_freeListFn)(0, 0);
            ((void (*)(u32, u32, u32, u32))g_insertFn)(0x00EAB8A0, 0x00A10178, 0x5C, g_objectCount);
            ((void (*)(u32, u32, u32, u32))g_registerFn)(0, 0x00EAB8A0, 0x00A10168, 0x51000);
            node = 0;
        }
        *slot = node;
        if (node != 0) {
            ++g_objectCount;
            u32 mem = ((u32 (*)(u32))g_allocFn)(0x228);
            if (mem != 0) {
                *(u32 *)(mem + 0x00) = 0;
                *(u32 *)(mem + 0x04) = 0;
                *(u32 *)(mem + 0x08) = 0;
                *(u32 *)(mem + 0x0C) = 0;
                *(u16 *)(mem + 0x18) = 1;
                *(u32 *)(mem + 0x1C) = 0;
            } else {
                ((void (*)(u32, u32))g_freeListFn)(0, 0);
                ((void (*)(u32, u32, u32, u32))g_insertFn)(0x00EAB8A0, 0x00A10178, 0x228, g_objectCount);
                ((void (*)(u32, u32, u32, u32))g_registerFn)(0, 0x00EAB8A0, 0x00A10168, 0x51000);
                mem = 0;
            }
            *(u32 *)(node + 0x48) = mem;
            Sub847AC0((u32)source, 0, 4, 0, 1, 0);
            u32 bound = *(u32 *)(node + 0x48);
            u32 inner = *(u32 *)bound;
            if (inner != 0)
                *(u32 *)(inner + 0x134) = 2;
        }
        ++slot;
        --count;
    } while (count != 0);
    *(u8 *)((u8 *)self + 0x244) = 0;
}
// ---------------------------------------------------------------------------
// 006A4CE0 - effect-parameter programming. The [0x00EAEE90] root's first
// object runs slot 0x20; its result node must have +0x348 set and its +0x810
// flags must have 0xE00, bit 7 and bit 6 clear, its +0x484 sub-object (if any)
// must not report +0x24 == 0x4F, this node's +0x7C must be 7 and its +0xDF4
// state must not be 1..2. Then nine (id, argument) pairs are sent to the
// embedded +0x114 object's slot 0x14 and +0xDF4/+0xDF8/+0xDFC are programmed.
// ---------------------------------------------------------------------------
// @lift 006A4CE0
// @this edi
// @class clTaskBase
// @branches 9
// @indirect 10
// @extra 0x114 (the embedded object is reached through lea)
void clTaskBase::ProgramEffectTable()
{
    u32 root = g_eventBitsRoot;
    u32 object = *(u32 *)root;
    u32 objectVtable = *(u32 *)object;
    u32 node = ((u32 (*)(u32))*(u32 *)(objectVtable + 0x20))(object);
    if (*(u8 *)(node + 0x348) == 0)
        return;
    u32 flags = *(u32 *)(node + 0x810);
    if ((flags & 0xE00) != 0)
        return;
    if (((flags >> 7) & 1) != 0)
        return;
    if (((flags >> 6) & 1) != 0)
        return;
    u32 sub = *(u32 *)(node + 0x484);
    if (sub != 0 && *(u32 *)(sub + 0x24) == 0x4F)
        return;
    if (field7C != 7)
        return;
    u32 state = fieldDF4;
    if ((s32)state > 0 && (s32)state <= 2)
        return;

    u32 *embedded = &field114;
    auto program = [embedded](u32 id, u32 arg) {
        ((void (*)(u32, u32))*(u32 *)(*(u32 *)embedded + 0x14))(id, arg);
    };
    program(0x19B6A8FDu, 1);
    program(0x40DE1CE6u, 0);
    program(0x8D004049u, 0);
    program(0x6BC749F7u, 0);
    program(0xA59C073Fu, 0);
    program(0xC0B4F831u, 0);
    program(0x50EB88D2u, 0);
    program(0xD51CFDECu, 0);
    program(0x069C69BFu, 0);

    fieldDF4 = 1;
    fieldDF8b = 1;
    fieldDFC = 0;
}
// ---------------------------------------------------------------------------
// 00635D10 - entry-record builder (arguments: object at [ebp+8], source at
// [ebp+0xC]). With +0xD4 clear: the source's +0xD0 sub-object chain yields a
// +0x340 list whose first object supplies a value through slot 0x6C (or 0)
// and a 0x10-dword block through slot 0xF0; the block is copied to +0x1A0,
// post-processed by 0x00837340, two 0x004188E0 calls fill string/record
// buffers, and a 0x00690940 request (id picked from { 0xA4, 0xA5, 0xA6 } by
// +0xD0 % 3) is handed to 0x005E3D40 together with the +0x15C object, the
// +0x1A0 block and the computed target; +0x420 increments and +0xD4 is set.
//
// NOTE: the calls use non-standard register arguments (eax, ecx, esi, edi);
// the argument roles below are inferred from the push order, not proven.
// ---------------------------------------------------------------------------
// @lift 00635D10
// @this ebx ([ebp+8])
// @class clTaskBase
// @branches 3
// @indirect 2
// @extra 0x1A0, 0x160 (reached through lea)
void clTaskBase::BuildEntryRecord(void *source)
{
    if (fieldD4b != 0)
        return;
    u32 sub = *(u32 *)(*(u32 *)((u8 *)source + 0xD0) + 0x04);
    u32 owner = sub ? *(u32 *)(sub + 0x08) : 0;
    u32 list = *(u32 *)(owner + 0x340);
    u32 object = *(u32 *)list;
    u32 value = 0;
    if (object != 0)
        value = ((u32 (*)(u32, u32))*(u32 *)(*(u32 *)object + 0x6C))(object, fieldC8);
    u32 first = ((u32 (*)(u32))*(u32 *)(*(u32 *)object + 0xF0))(object);

    u32 *block = &field1A0;
    for (u32 i = 0; i < 0x10; ++i)
        block[i] = ((u32 *)first)[i];
    u8 temp[0xD8];
    Sub837340((void *)&field1A0, temp, block + 0x10);

    u8 out1[0x48];
    Sub4188E0(value, out1, (void *)&field160);
    u32 target = ((field420 & 7) << 6) + (u32)this + 0x220;
    u8 out2[0x50];
    u32 src = Sub4188E0((u32)temp, out2, out1);
    u32 *dst = (u32 *)target;
    for (u32 i = 0; i < 0x10; ++i)
        dst[i] = ((u32 *)src)[i];

    u32 ids[3] = { 0xA4, 0xA5, 0xA6 };
    u32 id = ids[fieldD0 % 3];
    u32 created = Sub690940(id, 0, value);
    Sub5E3D40((void *)field15C, created, block, target);
    field420 += 1;
    fieldD4b = 1;
}
// ---------------------------------------------------------------------------
// 0076B6A0 - effect-state update (object in edi, effect index in eax, float
// value at [ebp+8]). The entry at [0x00EAEF50] + index*8 + 0x218 has three
// bytes; +0xA4 is set to 1. When byte 2 is clear, the entry's byte 0 is
// converted by 0x0076AA20 (double result), scaled by the double constant
// [0x00A17738] and stored through 0x008F1A20 at +0xB4. When (byte0, byte1)
// differs from (+0x2C, +0x2D): byte 2 non-zero repeats the conversion, then
// +0x2C/+0x2D take the entry bytes, the float value goes to +0xA0 and the
// handler table [0x00A79B28][byte0] is dispatched with (&+0x2C) as argument.
//
// NOTE: the two conversion calls differ only in how byte 0 is passed (stack
// argument vs eax) and the second byte always rides in al; the x87 result is
// returned on the stack, so the conversions are written as double-returning
// calls.
// ---------------------------------------------------------------------------
// @lift 0076B6A0
// @this edi
// @class clTaskBase
// @branches 4
// @indirect 1
void clTaskBase::UpdateEffectState(u32 index, float value)
{
    u8 *entry = (u8 *)(g_effectTable + index * 8 + 0x218);
    fieldA4b = 1;
    if (entry[2] == 0) {
        double scaled = Sub76AA20(entry[0]) * g_effectScaleD;
        fieldB4 = Sub8F1A20(scaled);
    }
    if (entry[0] == (u8)field2C && entry[1] == field2Db)
        return;
    if (entry[2] != 0) {
        double scaled = Sub76AA20(entry[0]) * g_effectScaleD;
        fieldB4 = Sub8F1A20(scaled);
    }
    field2Cb = entry[0];
    *(float *)((u8 *)this + 0xA0) = value;
    field2Db = entry[1];
    u32 handler = ((u32 *)g_effectHandlers)[entry[0]];
    ((void (*)(u32, u32))handler)((u32)this, (u32)&field2C);
}
// ---------------------------------------------------------------------------
// 006CF590 - level selector: the id is stored at +0xC4 and classified by
// (id - 0x14) through the 0x70-byte table at 0x006CF63C whose values index the
// jump table at 0x006CF630 (both read from the image: index 0 -> +3, 1 -> +2,
// 2 -> +1; out of range -> +1). The level is stored at +0xBC, the object's
// +0xC38 byte is set, and with [0x00EB90A8] set and +0xA8 negative the +0x04
// record array (0x10-byte stride, +0x94 entries) is searched for the +0xC4
// value; a hit stores its index at +0xA8, a negative +0xA8 is then clamped to
// 0 and +0xA8 is copied to +0xAC.
// ---------------------------------------------------------------------------
// @lift 006CF590
// @this eax
// @class clTaskBase
// @branches 10
// @indirect 0
void clTaskBase::SelectLevel(u32 id)
{
    fieldC4 = id;
    u32 selector = id - 0x14;
    u32 level;
    if (selector > 0x6F) {
        level = 1;
    } else {
        // 0x006CF63C: selector -> class, 0x006CF630: class -> level
        static const u8 kSelectorClass[0x70] = {
            0x00, 0x00, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
            0x02, 0x02, 0x02, 0x00, 0x00, 0x02, 0x02, 0x00,
            0x02, 0x02, 0x00, 0x02, 0x02, 0x02, 0x02, 0x02,
            0x02, 0x00, 0x02, 0x00, 0x02, 0x02, 0x02, 0x02,
            0x02, 0x00, 0x02, 0x00, 0x02, 0x02, 0x02, 0x00,
            0x00, 0x02, 0x02, 0x02, 0x00, 0x02, 0x02, 0x02,
            0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
            0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
            0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
            0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
            0x02, 0x02, 0x00, 0x02, 0x02, 0x02, 0x02, 0x02,
            0x02, 0x01, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
            0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
            0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x00,
        };
        switch (kSelectorClass[selector]) {
        case 0:
            level = 3;
            break;
        case 1:
            level = 2;
            break;
        default:
            level = 1;
            break;
        }
    }
    fieldBC = level;
    u32 object = *(u32 *)this;
    *(u8 *)(object + 0xC38) = 1;
    if (g_effectEnabled == 0)
        return;
    if ((s32)fieldA8 >= 0)
        return;
    u32 index = 0;
    if ((s32)field94 > 0) {
        u32 wanted = fieldC4;
        u32 *record = (u32 *)((u8 *)this + 0x04);
        do {
            if (*record == wanted) {
                fieldA8 = index;
                break;
            }
            ++index;
            record += 4;
        } while ((s32)index < (s32)field94);
    }
    if ((s32)fieldA8 < 0)
        fieldA8 = 0;
    fieldAC = fieldA8;
}
// ---------------------------------------------------------------------------
// 008D4720 - record validation. Both dwords of the source record are byte
// swapped (the interleaved shift/and/or sequence is exactly bswap). The
// 0x24924925 mul/shift sequence on the first value is division by 14; the
// check passes when the second swapped value equals the largest multiple of
// 14 that is <= the first (14 * (a / 14)). On success *out (the fourth stack
// argument) is set to 0x60 and 0 is returned; otherwise 0x80000009.
// ---------------------------------------------------------------------------
// @lift 008D4720
// @this none (record at [esp+8], out at [esp+0x14])
// @branches 2
// @indirect 0
s32 ValidateRecord(const u32 *src, u32 unused1, u32 unused2, u32 *out)
{
    (void)unused1;
    (void)unused2;
    u32 a = (src[0] << 24) | ((src[0] & 0xFF00) << 8) |
            ((src[0] >> 8) & 0xFF00) | (src[0] >> 24);
    u32 b = (src[1] << 24) | ((src[1] & 0xFF00) << 8) |
            ((src[1] >> 8) & 0xFF00) | (src[1] >> 24);
    // 0x24924925 sequence: q = a / 14
    u32 high = (u32)(((unsigned long long)0x24924925u * a) >> 32);
    u32 q = a - high;
    q >>= 1;
    q += high;
    q >>= 3;
    u32 multiple = (q * 8 - q) + (q * 8 - q);
    if (b != multiple)
        return (s32)0x80000009;
    *out = 0x60;
    return 0;
}
// ---------------------------------------------------------------------------
// 00724380 - task-node constructor: kind 0x0C, link into the manager list
// pair (+0x90/+0x94), derived vtable 0x009EEED0. The float band +0x3C..+0x78
// is cleared except 1.0f at +0x3C/+0x50/+0x64/+0x78; the +0x7C sub-object goes
// through 0x007250D0 and the +0x120 one through 0x00724270. The +0x130 band
// gets zero dwords at +0x130..+0x134 and +0x13C..+0x144 (x87 stores through
// stack temporaries), +0x138 the bits of the [0x00A185B0] float, +0x148 the
// [0x00992374] float, and +0x238/+0x23C/+0x23E are cleared.
// ---------------------------------------------------------------------------
// @lift 00724380
// @this edi ([ebp+8])
// @class clTaskBase
// @branches 2
// @indirect 0
// @extra 0x00 (zero-offset vtable stores have no offset literal in the lift), 0x7C, 0x120 (sub-objects reached through lea)
// @delegated 0x0C
void clTaskBase::Init_9EEED0()
{
    kind = 0x0C;
    field08 = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    TaskListSet *root = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    LinkTaskNode(this, &root->head90, &root->tail94);
    vtable = (void *)0x009EEED0;
    field30 = 0x0F;
    field2C = 0;
    field1Cb = 0;
    field38 = 0;
    float *f = (float *)this;
    f[0x74 / 4] = 0.0f;
    f[0x70 / 4] = 0.0f;
    f[0x6C / 4] = 0.0f;
    f[0x68 / 4] = 0.0f;
    f[0x60 / 4] = 0.0f;
    f[0x5C / 4] = 0.0f;
    f[0x58 / 4] = 0.0f;
    f[0x54 / 4] = 0.0f;
    f[0x4C / 4] = 0.0f;
    f[0x48 / 4] = 0.0f;
    f[0x44 / 4] = 0.0f;
    f[0x40 / 4] = 0.0f;
    f[0x78 / 4] = 1.0f;
    f[0x64 / 4] = 1.0f;
    f[0x50 / 4] = 1.0f;
    f[0x3C / 4] = 1.0f;
    Sub7250D0((void *)&field7C);
    field108 = 0;
    field10C = 0;
    field110 = 0;
    field114b = 0;
    Sub724270((void *)&field120);
    *(float *)((u8 *)this + 0x238) = 0.0f;
    field23Cw = 0;
    *(float *)((u8 *)this + 0x148) = g_const992374;
    field23Eb = 0;
    field13C = 0;
    field140 = 0;
    field144 = 0;
    field130 = 0;
    field134 = 0;
    field138 = g_constA185B0;
}
// ---------------------------------------------------------------------------
// 00725570 - task-node constructor: kind 0x0C, +0x08 = 1, link into the
// manager list pair (+0x90/+0x94), derived vtable 0x009EF0C8. The +0x9C
// sub-object goes through 0x007288C0, the +0x3DC one through 0x00728300 and
// the +0x98C one through 0x007254B0; the +0x3B0..+0xD4C band is cleared
// (+0x3B8/+0x3BC as floats) and a six-iteration loop clears the float array
// at +0x360 and the bytes at +0x390.
// ---------------------------------------------------------------------------
// @lift 00725570
// @this edi ([ebp+8])
// @class clTaskBase
// @branches 3
// @indirect 0
// @extra 0x00 (zero-offset vtable stores have no offset literal in the lift), 0x9C, 0x3DC, 0x98C (sub-objects reached through lea)
// @delegated 0x0C
void clTaskBase::Init_9EF0C8()
{
    kind = 0x0C;
    field08 = 1;
    field10 = 0;
    field18w = 0;
    field14 = 0;
    TaskListSet *root = (TaskListSet *)(*(u8 **)(g_taskManager + 8));
    LinkTaskNode(this, &root->head90, &root->tail94);
    vtable = (void *)0x009EF0C8;
    field30 = 0x0F;
    field2C = 0;
    field1Cb = 0;
    field3C = 0;
    field40b = 0;
    field44 = 0;
    Sub7288C0((void *)&field9C);
    field98b = 0;
    *(float *)((u8 *)this + 0x3B8) = 0.0f;
    *(float *)((u8 *)this + 0x3BC) = 0.0f;
    field3B0 = 0;
    field3B4b = 0;
    field3C0 = 0;
    field3C4b = 0;
    field3C8 = 0;
    field3CC = 0;
    field3D0 = 0;
    field3D4 = 0;
    field3D8 = 0;
    Sub728300((void *)&field3DC);
    Sub7254B0((void *)&field98C);
    fieldD3Cw = 0;
    fieldD3Eb = 0;
    fieldD40 = 0;
    fieldD48 = 0;
    fieldD4C = 0;
    for (u32 i = 0; i < 6; ++i) {
        *(float *)((u8 *)this + 0x360 + i * 4) = 0.0f;
        *(u32 *)((u8 *)this + 0x360 + i * 4 + 0x18) = 0;
        *((u8 *)this + 0x390 + i) = 0;
    }
}
}
