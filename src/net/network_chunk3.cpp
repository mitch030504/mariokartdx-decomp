// network_chunk3 - B17-net continuation slice 4c (chunk3).
// Reconstructed from the lifted bodies in B17-net/lift/<VA>.c.
#include "mkdx/net/network_chunk3.h"
namespace mkdx {
    namespace net {
namespace {

struct RecordTable {
    uint8_t *gate;           // enable byte (+0x5C or +0x5D)
    uint32_t first;          // first table slot
    uint32_t last;           // one past the last table slot
    VfxInstanceSource *source;
    VfxRecordOwner *owner;
    uint8_t *recordArray;     // owner record array base
    uint8_t *tableBase;       // owner 0x1D4-family table base
    uint32_t stride;          // table slot size
    uint32_t pairOffset;      // 0x0 or 0x8 inside a slot
};

// Shared body of the ten 0x004D5xxx initialisers. They are one generic
// routine instantiated with different gate bytes, table offsets and strides:
// a 0x50-byte record is built from the source object, handed to the owner's
// type virtual (vtable slot 9), and the owner table slots first..last-1 are
// pointed at it (and at record+0x40). Convention: the queue arrives in EAX,
// the owner is the single stack argument popped by the callee (ret 4).
void registerInstanceRecord(const RecordTable &t)
{
    if (*t.gate == 0)
        return;

    VfxInstanceRecord *record = reinterpret_cast<VfxInstanceRecord *>(t.recordArray + t.first * 0x50);
    for (int i = 0; i < 16; ++i)
        record->matrix[i] = t.source->matrix_90[i];
    record->field_40 = t.source->field_D0;
    record->field_44 = t.source->field_D4;
    record->field_48 = t.source->field_D8;
    record->field_4C = t.source->field_DC;

    typedef void (*RegisterFn)(VfxRecordOwner *, uint32_t, VfxInstanceRecord *);
    reinterpret_cast<RegisterFn>(t.owner->vtable_00[9])(t.owner, t.owner->field_08, record);

    uint8_t *it = t.tableBase + t.first * t.stride;
    uint8_t *end = t.tableBase + t.last * t.stride;
    while (it != end) {
        *reinterpret_cast<uint32_t *>(it + t.pairOffset) = reinterpret_cast<uint32_t>(record);
        *reinterpret_cast<uint32_t *>(it + t.pairOffset + 4) = reinterpret_cast<uint32_t>(record) + 0x40;
        it += t.stride;
    }
}

}  // namespace
// @lift 004D5400
// @this eax
// @class VfxRecordQueueA
// @branches 3
// @indirect 1
// @delegated 0xD8, 0xD0, 0xD4, 0xDC, 0x24, 0x20, 0x48, 0x4
//
// Instance-record initialiser: gate +0x5C, table at owner+0x20 (stride 0x1D4),
// records at owner+0x48, record address stored at slot +0x0/+0x4.
void vfxRegisterRecordPairA_004D5400(VfxRecordQueueA *self, VfxRecordOwner *owner)
{
    const RecordTable table = {&self->enabled_5C, self->firstIndex_4C, self->lastIndex_50,
                               self->source_34, owner, owner->recordArray_48, owner->records_20,
                               0x1D4, 0x0};
    registerInstanceRecord(table);
}
// @lift 004D54D0
// @this eax
// @class VfxRecordQueueB
// @branches 3
// @indirect 1
// @delegated 0xD8, 0xD0, 0xD4, 0xDC, 0x24, 0x20, 0x48, 0x8, 0xC
//
// Same initialiser with gate +0x5D and the record address stored at +0x8/+0xC.
void vfxRegisterRecordPairB_004D54D0(VfxRecordQueueB *self, VfxRecordOwner *owner)
{
    const RecordTable table = {&self->enabled_5D, self->firstIndex_4C, self->lastIndex_50,
                               self->source_34, owner, owner->recordArray_48, owner->records_20,
                               0x1D4, 0x8};
    registerInstanceRecord(table);
}
// @lift 004D5900
// @this eax
// @class VfxRecordQueueA
// @branches 3
// @indirect 1
// @delegated 0xD8, 0xD0, 0xD4, 0xDC, 0x24, 0x20, 0x48, 0x4
//
// Gate +0x5C, table stride 0x154, pair +0x0.
void vfxRegisterRecordPairA_004D5900(VfxRecordQueueA *self, VfxRecordOwner *owner)
{
    const RecordTable table = {&self->enabled_5C, self->firstIndex_4C, self->lastIndex_50,
                               self->source_34, owner, owner->recordArray_48, owner->records_20,
                               0x154, 0x0};
    registerInstanceRecord(table);
}
// @lift 004D59D0
// @this eax
// @class VfxRecordQueueB
// @branches 3
// @indirect 1
// @delegated 0xD8, 0xD0, 0xD4, 0xDC, 0x24, 0x20, 0x48, 0x8, 0xC
//
// Gate +0x5D, table stride 0x154, pair +0x8.
void vfxRegisterRecordPairB_004D59D0(VfxRecordQueueB *self, VfxRecordOwner *owner)
{
    const RecordTable table = {&self->enabled_5D, self->firstIndex_4C, self->lastIndex_50,
                               self->source_34, owner, owner->recordArray_48, owner->records_20,
                               0x154, 0x8};
    registerInstanceRecord(table);
}
// @lift 004D5DF0
// @this eax
// @class VfxRecordQueueA
// @branches 3
// @indirect 1
// @delegated 0xD8, 0xD0, 0xD4, 0xDC, 0x24, 0x1C, 0x44, 0x4
//
// Gate +0x5C, table at owner+0x1C (stride 0xCC), records at owner+0x44.
void vfxRegisterRecordPairA_004D5DF0(VfxRecordQueueA *self, VfxRecordOwner *owner)
{
    const RecordTable table = {&self->enabled_5C, self->firstIndex_4C, self->lastIndex_50,
                               self->source_34, owner, owner->recordArray_44, owner->records_1C,
                               0xCC, 0x0};
    registerInstanceRecord(table);
}
// @lift 004D5EC0
// @this eax
// @class VfxRecordQueueB
// @branches 3
// @indirect 1
// @delegated 0xD8, 0xD0, 0xD4, 0xDC, 0x24, 0x1C, 0x44, 0x8, 0xC
//
// Gate +0x5D, table at owner+0x1C (stride 0xCC), records at owner+0x44.
void vfxRegisterRecordPairB_004D5EC0(VfxRecordQueueB *self, VfxRecordOwner *owner)
{
    const RecordTable table = {&self->enabled_5D, self->firstIndex_4C, self->lastIndex_50,
                               self->source_34, owner, owner->recordArray_44, owner->records_1C,
                               0xCC, 0x8};
    registerInstanceRecord(table);
}
// @lift 004D6750
// @this eax
// @class VfxRecordQueueA
// @branches 3
// @indirect 1
// @delegated 0xD8, 0xD0, 0xD4, 0xDC, 0x24, 0x20, 0x48, 0x4
//
// Gate +0x5C, table stride 0x134, pair +0x0.
void vfxRegisterRecordPairA_004D6750(VfxRecordQueueA *self, VfxRecordOwner *owner)
{
    const RecordTable table = {&self->enabled_5C, self->firstIndex_4C, self->lastIndex_50,
                               self->source_34, owner, owner->recordArray_48, owner->records_20,
                               0x134, 0x0};
    registerInstanceRecord(table);
}
// @lift 004D6820
// @this eax
// @class VfxRecordQueueB
// @branches 3
// @indirect 1
// @delegated 0xD8, 0xD0, 0xD4, 0xDC, 0x24, 0x20, 0x48, 0x8, 0xC
//
// Gate +0x5D, table stride 0x134, pair +0x8.
void vfxRegisterRecordPairB_004D6820(VfxRecordQueueB *self, VfxRecordOwner *owner)
{
    const RecordTable table = {&self->enabled_5D, self->firstIndex_4C, self->lastIndex_50,
                               self->source_34, owner, owner->recordArray_48, owner->records_20,
                               0x134, 0x8};
    registerInstanceRecord(table);
}
// @lift 004D6C50
// @this eax
// @class VfxRecordQueueA
// @branches 3
// @indirect 1
// @delegated 0xD8, 0xD0, 0xD4, 0xDC, 0x24, 0x2C, 0x54, 0x4
//
// Gate +0x5C, table at owner+0x2C (stride 0x160), records at owner+0x54.
void vfxRegisterRecordPairA_004D6C50(VfxRecordQueueA *self, VfxRecordOwner *owner)
{
    const RecordTable table = {&self->enabled_5C, self->firstIndex_4C, self->lastIndex_50,
                               self->source_34, owner, owner->recordArray_54, owner->records_2C,
                               0x160, 0x0};
    registerInstanceRecord(table);
}
// @lift 004D6D20
// @this eax
// @class VfxRecordQueueB
// @branches 3
// @indirect 1
// @delegated 0xD8, 0xD0, 0xD4, 0xDC, 0x24, 0x2C, 0x54, 0x8, 0xC
//
// Gate +0x5D, table at owner+0x2C (stride 0x160), records at owner+0x54.
void vfxRegisterRecordPairB_004D6D20(VfxRecordQueueB *self, VfxRecordOwner *owner)
{
    const RecordTable table = {&self->enabled_5D, self->firstIndex_4C, self->lastIndex_50,
                               self->source_34, owner, owner->recordArray_54, owner->records_2C,
                               0x160, 0x8};
    registerInstanceRecord(table);
}
// @lift 005EE810
// @this eax
// @class NetMotionRecord
// @branches 4
//
// Copies two five-dword motion blocks into the record. Convention: self is the
// stack argument (ret 4); the value/pointer pairs arrive in EDX/ECX and
// EDI/ESI. A pair is skipped when either the value or the pointer is null.
void assignMotionBlocks(NetMotionRecord *self, uint32_t value1, const Dword5 *source1,
                        uint32_t value2, const Dword5 *source2)
{
    self->field_28C = value1;
    self->field_290 = value2;
    if (value1 != 0 && source1 != 0) {
        self->block1_294 = source1->value[0];
        self->block1_298 = source1->value[1];
        self->block1_29C = source1->value[2];
        self->block1_2A0 = source1->value[3];
        self->block1_2A4 = source1->value[4];
    }
    if (value2 != 0 && source2 != 0) {
        self->block2_2A8 = source2->value[0];
        self->block2_2AC = source2->value[1];
        self->block2_2B0 = source2->value[2];
        self->block2_2B4 = source2->value[3];
        self->block2_2B8 = source2->value[4];
    }
}
// @lift 005C6A50
// @this eax
// @class NetListEntry
// @branches 1
// @extra 0x24
//
// Initialises one render-list node and appends it to the owner's slot table.
// Convention: EAX = node, ECX = source object, EDX = shared value,
// [ebp+8] = second value, [ebp+0xC] = pointer whose dword is copied,
// [ebp+0x10] = owner.
void initRenderListNode(NetListEntry *node, NetListEntrySource *source, uint32_t value8,
                        const uint32_t *valuePtr, NetEntryList *owner)
{
    node->field_04 = source->field_04;
    node->field_08 = *valuePtr;
    node->field_24 = 0.0f;
    node->field_1C = value8;
    node->field_10 = value8;
    node->field_0C = 0x14;
    node->field_18 = 0;
    node->field_14 = 1;
    node->field_20 = source->field_0C;

    NetEntryListHolder *holder = owner->holder_148;
    if (holder->base_04 == 0)
        return;
    holder->base_04[holder->count_08] = reinterpret_cast<uint32_t>(node);
    ++holder->count_08;
}
// @lift 005F71B0
// @this eax
// @class NetIndexedTable
// @branches 1
//
// Refreshes the object's cached fields from three global index tables, using
// the 16-bit index at +0x60 (wrapped to 0 when >= 0x20). Each table entry is
// 0x12 bytes; two entries of the first table and one of the second are copied.
void refreshIndexedTable(NetIndexedTable *self)
{
    if (self->index_60 >= 0x20)
        self->index_60 = 0;
    const NetIndexEntry *entry = &g_indexTable[self->index_60];
    self->field_24 = entry->field_00;
    self->field_28 = entry->field_04;
    self->field_2C = entry->field_08;
    self->field_30 = entry->field_0C;
    self->field_34 = entry->field_10;
    entry = &g_indexTable[self->index_60];
    self->field_36 = entry->field_00;
    self->field_3A = entry->field_04;
    self->field_3E = entry->field_08;
    self->field_42 = entry->field_0C;
    self->field_46 = entry->field_10;
    const NetIndexEntry *entry2 = &g_indexTable2[self->index_60];
    self->field_48 = entry2->field_00;
    self->field_4C = entry2->field_04;
    self->field_50 = entry2->field_08;
    self->field_54 = entry2->field_0C;
    self->field_58 = entry2->field_10;
}
// @lift 00604980
// @branches 4
//
// Formats a non-negative value below 100 as exactly two decimal digits plus a
// NUL into out[0..2] and returns true; returns false (out untouched) when the
// value needs more than two digits. The lift uses signed division.
bool formatTwoDigits(int32_t value, char *out)
{
    int digits = 0;
    for (int32_t n = value; n != 0; n /= 10)
        ++digits;
    if (digits > 2)
        return false;
    int32_t n = value;
    for (int i = 1; i >= 0; --i) {
        const int32_t quotient = n / 10;
        const int32_t remainder = n - quotient * 10;
        out[i] = static_cast<char>('0' + remainder);
        n = quotient;
    }
    out[2] = '\0';
    return true;
}
namespace {

// Zeroes one 0x28-byte record: eight dwords plus the byte at +0x20.
void zeroRecord28(uint8_t *record)
{
    uint32_t *dwords = reinterpret_cast<uint32_t *>(record);
    for (int i = 0; i < 8; ++i)
        dwords[i] = 0;
    record[0x20] = 0;
}

}  // namespace
// @lift 005FD290
// @this eax
// @class NetFixedArrayOwner
// @branches 2
// @extra 0x50, 0x458
//
// Clears two fixed arrays of 19 records each (0x28-byte records at +0x50 and
// +0x458).
void clearFixedArrays(NetFixedArrayOwner *self)
{
    for (int i = 0; i < 0x13; ++i)
        zeroRecord28(self->entries_50 + i * 0x28);
    for (int i = 0; i < 0x13; ++i)
        zeroRecord28(self->entries_458 + i * 0x28);
}
// --- externals of this slice (VAs outside cont-network4-c) ----------------
uint32_t queryRecord();  // 0x006A27B0
void appendRecord(NetSeqState *self, uint32_t value, void *record);  // 0x006A1B90
void initHudEffectBase(NetHudEffect *self);  // 0x006B75D0
void serialQueueFlush(void *object);  // 0x008B0240
void initStringBlock(void *block, uint32_t value, int32_t count, int32_t flag);  // 0x004047D0
uint32_t configureRequest(void *worker, const wchar_t *path, uint32_t a, uint32_t b, uint32_t c);  // 0x00484360
bool netStatusCheck();  // 0x0071DA30
void reportFailure(uint32_t code);  // 0x00484AB0
void sub_00473EF0(NetInnerObject *inner, uint32_t value);  // 0x00473EF0 argument arrives in EDI
uint32_t forwardToServer(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f,
                         uint32_t g, uint32_t h, uint32_t i, uint32_t j, uint32_t k, uint32_t l,
                         uint32_t m, uint32_t n, uint32_t o, uint32_t p, uint32_t q, uint32_t r,
                         uint32_t s, void *peer);  // 0x00707790
void *operator_new(uint32_t size);  // 0x00830CA0
uint32_t constructMenuAnimationBase(void *object);  // 0x006BD880 returns the object
uint32_t lookupAnimationIndex(void *object);  // 0x00676220 argument in EDI
uint32_t* animationMatrixInit(uint32_t *block);  // 0x004BE280 argument in ESI
uint8_t allNetAuthCheck(void *auth);  // 0x004015C0 alias of net_state_active_3_8
void sub_006A9C50(NetSeqObject *self);  // 0x006A9C50 alias of clHudManager__member_006A9C50
uint32_t requestWorker(uint32_t object);  // 0x00705430 alias of clIJsonSerializer__member_00705430
// @lift 006A4B90
// @this edi
// @class NetHashObject
// @branches 0
// @indirect 12
// @extra 0x98C
//
// Registers twelve animation-name hashes with the object at +0x114 (its
// vtable slot 5, second argument 0), then clears the animation state fields.
void registerAnimationHashes(NetHashObject *self)
{
    struct HashSink {
        void **vtable_00;  // +0x0
    };
    static const uint32_t hashes[12] = {
        0x71301283, 0x67807444, 0x67D1E256, 0x733F3C5F, 0x8AEC9441, 0xEC34611E,
        0xFBC4259B, 0x70DC6448, 0xA9DA1A6B, 0x7F4FF651, 0x180634ED, 0x04416A55,
    };
    HashSink *sink = reinterpret_cast<HashSink *>(self->field_114);
    typedef void (*RegisterFn)(HashSink *, uint32_t, uint32_t);
    RegisterFn registerFn = reinterpret_cast<RegisterFn>(sink->vtable_00[5]);
    // The lift has twelve unrolled calls; one loop over the same constants.
    for (int i = 0; i < 12; ++i)
        registerFn(sink, hashes[i], 0);
    self->field_98C = 0;
    self->field_990 = 0;
    self->field_D5C = 0;
    self->field_D60 = 0;
    self->field_DBC = 0;
    self->field_DBE = 0;
}
// @lift 006FE350
// @this eax
// @class NetModuleRoot
// @branches 3
// @indirect 2
// @delegated 0xEE0
//
// Locks the peer handle +0x124, stores (arg 0x50 == 0) into +0xA4/+0xA3, then
// forwards its nineteen stack arguments (pushed in reverse) plus the peer to
// 0x00707790. Returns false when that call returns 1, otherwise handles the
// failure path and returns true. The callee cleans the 0x50 argument bytes.
bool forwardNetworkRequest(NetModuleRoot *self,
                           uint32_t p08, uint32_t p0C, uint32_t p10, uint32_t p14,
                           uint32_t p18, uint32_t p1C, uint32_t p20, uint32_t p24,
                           uint32_t p28, uint32_t p2C, uint32_t p30, uint32_t p34,
                           uint32_t p38, uint32_t p3C, uint32_t p40, uint32_t p44,
                           uint32_t p48, uint32_t p4C, uint32_t p50)
{
    NetInnerObject *inner = reinterpret_cast<NetInnerObject *>(self->field_0C);
    NetPeerObject *peer = reinterpret_cast<NetPeerObject *>(inner->field_44);
    g_waitForSingleObject(reinterpret_cast<void *>(peer->field_124), 0xFFFFFFFF);
    const uint8_t flag = (p50 == 0) ? 1 : 0;
    peer->field_A4 = flag;
    g_releaseMutex(reinterpret_cast<void *>(peer->field_124));
    peer->field_A3 = flag;
    const uint32_t result = forwardToServer(p1C, p18, p08, p0C, p10, p14, p20, p24, p28, p2C,
                                           p30, p34, p38, p3C, p40, p44, p48, p4C, p50, peer);
    if (result == 1)
        return false;
    if (!netStatusCheck())
        reportFailure(1);
    if (g_netSession != 0)
        reinterpret_cast<NetSessionObject *>(g_netSession)->field_EE0 = 0;
    return true;
}
// @lift 006A6CE0
// @this esi
// @class NetMenuAnimationObject
// @branches 10
// @indirect 0
// @extra 0x248
// @delegatedGlobals 0x00A57ABC
//
// Lazily creates the 0xD8-byte animation object at +0xF10, binds the block at
// +0x248 into its +0xA8 and marks +0xF2C. Once the object reports ready
// (+0x91), picks the next animation: scans the 4 sub-slot records of +0x18 for
// a flagged entry whose category word matches the requested index, preferring
// one that equals the current +0x68 and is free; falls back to the first
// candidate. Sets the chosen id into +0x68 and the state word +0x7C to 0x17,
// or clears +0x8C of the +0x95C object and sets state 0x13.
void updateMenuAnimation(NetMenuAnimationObject *self)
{
    if (self->field_F2C == 0) {
        if (self->field_F10 == 0) {
            void *object = operator_new(0xD8);
            self->field_F10 = object != 0 ? constructMenuAnimationBase(object) : 0;
        }
        NetAnimationObject *animation = reinterpret_cast<NetAnimationObject *>(self->field_F10);
        animation->field_90 = 1;
        animation->field_A8 = reinterpret_cast<uint32_t>(&self->field_248);
        self->field_F2C = 1;
        if (self->field_F2C == 0)
            return;
    }
    NetAnimationObject *animation = reinterpret_cast<NetAnimationObject *>(self->field_F10);
    if (reinterpret_cast<uint8_t *>(animation)[0x91] == 0)
        return;
    self->field_F2C = 0;

    uint32_t *owner = reinterpret_cast<uint32_t *>(self->field_F0C);
    uint32_t *object = reinterpret_cast<uint32_t *>(*owner);
    const uint32_t index = lookupAnimationIndex(reinterpret_cast<void *>(*object));
    uint32_t *entry = reinterpret_cast<uint32_t *>(g_animationIndexTable[index]);
    uint32_t current = entry[0];
    while (current != 0xFFFFFFFF) {
        if (static_cast<int32_t>(object[current + 1]) < 100) {
            self->field_977 = 1;
            NetAnimationSlot *slot = reinterpret_cast<NetAnimationSlot *>(self->field_95C);
            if (slot->field_8C == 0xFFFFFFFF || slot->field_8C == 0xF)
                slot->field_8C = 0;
            self->field_7C = 0x13;
            return;
        }
        ++entry;
        current = entry[0];
    }

    uint32_t *session = reinterpret_cast<uint32_t *>(g_sessionList);
    uint32_t *sessionObject = reinterpret_cast<uint32_t *>(*session);
    const uint32_t sessionIndex = lookupAnimationIndex(reinterpret_cast<void *>(*sessionObject));
    uint32_t *idTable = reinterpret_cast<uint32_t *>(sessionObject[0x1D0 / 4]);
    self->field_F34 = idTable[sessionIndex];
    self->field_7C = 0x17;
}
// @lift 006F9B10
// @this esi
// @class NetSlotTable
// @branches 20
// @indirect 2
// @extra 0x18, 0x3C, 0x58
// @delegatedGlobals 0x00A57ABC
//
// Picks one of the four sub-slots of the record at +0x18 under the mutex at
// +0x10. A sub-slot is a candidate when its flag byte has bit 0 set and bit 1
// clear and its category word (+0x58) equals the requested one; a candidate
// whose id equals the current +0x68 is preferred when its +0x3C occupancy
// byte is clear. Without such a preference the first candidate wins, else a
// flagged entry matching +0x68, else the first candidate. The choice is
// stored at +0x68 and returned; -1 means no candidate.
int32_t selectSlot(NetSlotTable *self, uint32_t category)
{
    uint32_t candidates[4];
    int32_t selected = -1;
    bool sawPreferred = false;

    g_waitForSingleObject(reinterpret_cast<void *>(self->field_10), 0xFFFFFFFF);
    int count = 0;
    for (uint32_t slot = 0; slot < 4; ++slot) {
        const uint8_t *flags = self->field_18 + slot * 4;
        for (int sub = 0; sub < 4; ++sub) {
            const uint8_t flag = flags[sub];
            if ((flag & 1) == 0)
                break;
            if ((flag & 2) == 0) {
                if (self->field_58[category] != self->field_58[sub])
                    break;
                candidates[count++] = slot;
                if (self->field_68 == slot) {
                    if (self->field_3C[slot] != 0) {
                        sawPreferred = true;
                    } else {
                        selected = static_cast<int32_t>(slot);
                    }
                }
                break;
            }
        }
    }
    if (selected == -1 && count > 0) {
        for (int i = 0; i < count; ++i) {
            if (self->field_3C[candidates[i]] == 0) {
                selected = static_cast<int32_t>(candidates[i]);
                break;
            }
        }
    }
    if (selected == -1 && sawPreferred && count > 0) {
        for (int i = 0; i < count; ++i) {
            if (self->field_68 == candidates[i]) {
                selected = static_cast<int32_t>(candidates[i]);
                break;
            }
        }
    }
    if (selected == -1 && count > 0)
        selected = static_cast<int32_t>(candidates[0]);
    self->field_68 = static_cast<uint32_t>(selected);
    g_releaseMutex(reinterpret_cast<void *>(self->field_10));
    return selected;
}
// @this esi
// @class NetSeqState
// @branches 4
// @indirect 3
// @extra 0xA8
// @delegated 0x14
//
// Sequence selector switch (jump table 0x006A2EB8, four cases). Cases 0-2
// mark the state active and call the helper at +0x84 (vtable slot 5) with
// (0x5E35DC50, case index). Case 3 queries a record, stores it at +0xC and
// hands it to 0x006A1B90 with EDI = self + 0xA8.
// @lift 006A2E20
// @this esi
// @class NetSeqState
// @branches 4
// @indirect 3
// @extra 0xA8
// @delegated 0x14
//
// Sequence selector switch (jump table 0x006A2EB8, four cases). Cases 0-2
// mark the state active and call the helper at +0x84 (vtable slot 5) with
// (0x5E35DC50, case index). Case 3 queries a record, stores it at +0xC and
// hands it to 0x006A1B90 with EDI = self + 0xA8.
void switchSequence(NetSeqState *self, uint32_t selector)
{
    switch (selector) {
    case 0:
    case 1:
    case 2: {
        self->field_28 = 1;
        self->field_A4 = 1;
        NetSeqHelper *helper = reinterpret_cast<NetSeqHelper *>(self->field_84);
        typedef void (*HelperFn)(NetSeqHelper *, uint32_t, uint32_t);
        reinterpret_cast<HelperFn>(helper->vtable_00[5])(helper, 0x5E35DC50, selector);
        break;
    }
    case 3: {
        const uint32_t value = queryRecord();
        self->field_0C = value;
        appendRecord(self, value, &self->field_A8);
        break;
    }
    }
}
// @lift 006B7DE0
// @this esi
// @class NetHudEffect
// @branches 5
// @indirect 3
// @extra 0x4, 0x8, 0x64, 0xAC, 0xB0, 0x2D8, 0x2E8
//
// HUD effect bring-up: base initialisation, then either the quick path
// (global mode 3 or 8 sets +0xB0) or the queued path: derive a slot count from
// the effect manager, push two (index, count) pairs through the +0x64
// object's vtable slot 5, mark +0xAC, then tail-call the manager's slot 8.
void initHudEffect(NetHudEffect *self)
{
    initHudEffectBase(self);
    self->field_04 = 0.0f;
    self->field_08 = 1;
    const uint32_t mode = g_effectMode;
    if (mode == 3 || mode == 8) {
        self->field_B0 = 1;
    } else {
        uint32_t slot = 0;
        NetEffectManager *manager = reinterpret_cast<NetEffectManager *>(g_effectManager);
        if (manager != 0) {
            typedef NetEffectSlot *(*ManagerSlot8Fn)(NetEffectManager *);
            NetEffectSlot *effect = reinterpret_cast<ManagerSlot8Fn>(manager->vtable_00[8])(manager);
            uint32_t value = effect->field_CC;
            if (value == 0)
                value = slot + 1;
            else
                value = effect->field_1D4;
            slot = value - 1;
        }
        NetEffectInner *inner = reinterpret_cast<NetEffectInner *>(self->field_64);
        typedef void (*InnerSlot5Fn)(NetEffectInner *, uint32_t, uint32_t);
        reinterpret_cast<InnerSlot5Fn>(inner->vtable_00[5])(inner, self->field_2D8, 1);
        reinterpret_cast<InnerSlot5Fn>(inner->vtable_00[5])(inner, self->field_2E8, slot);
        self->field_AC = 1;
    }
    NetEffectManager *manager = reinterpret_cast<NetEffectManager *>(g_effectManager);
    if (manager != 0) {
        typedef void (*ManagerSlot8Fn)(NetEffectManager *);
        reinterpret_cast<ManagerSlot8Fn>(manager->vtable_00[8])(manager);
    }
}
// @lift 005F84F0
// @this esi
// @class NetUpdateObject
// @branches 4
// @indirect 4
// @extra 0x74, 0x24
// @delegatedGlobals 0x00A57ABC
//
// Locked per-frame update. The SEH frame (handler 0x008F2E58, /GS cookie) is
// compiler scaffolding and elided. Under the mutex at +0x74/+0x78: decay +0x20,
// and while the toggle +0x18 is 1 bump the three 16-bit counters, call the two
// dispatch tables (indexed by +0x10 and +0x14) and flush +0x24; then flip the
// toggle and release the mutex.
void updateObject(NetUpdateObject *self)
{
    static void *const dispatchTable1 = reinterpret_cast<void *>(0x00A944D0);
    static void *const dispatchTable2 = reinterpret_cast<void *>(0x00A94510);
    g_waitForSingleObject(reinterpret_cast<void *>(self->field_78), 0xFFFFFFFF);
    if (self->field_04 != 0) {
        if (static_cast<int32_t>(self->field_20) > 0)
            --self->field_20;
        if (self->field_18 == 1) {
            typedef bool (*TableFn)(NetUpdateObject *);
            const uint32_t index1 = self->field_10;
            ++self->field_60;
            ++self->field_62;
            ++self->field_64;
            if (reinterpret_cast<TableFn>(reinterpret_cast<void **>(dispatchTable1)[index1])(self)) {
                const uint32_t index2 = self->field_14;
                reinterpret_cast<TableFn>(reinterpret_cast<void **>(dispatchTable2)[index2])(self);
                serialQueueFlush(&self->field_24);
            }
        }
        self->field_18 ^= 1;
    }
    g_releaseMutex(reinterpret_cast<void *>(self->field_78));
}
// @lift 006D9020
// @this esi
// @class NetStateObject
// @branches 5
// @indirect 4
// @extra 0x0
//
// State dispatch: for a non-negative +0x1C0, selects a colour word (state 2
// takes it from vtable slot 0x14C; state <= 1 from a global flag, +0x68 via
// slot 0x144 or the fixed 0xFF00FF), forwards it to slot 0x114, then hands the
// float that call returns to slot 0x11C.
void updateStateObject(NetStateObject *self, uint32_t arg)
{
    if (static_cast<int32_t>(self->field_1C0) < 0)
        return;
    if (static_cast<int32_t>(self->field_1C0) > 1) {
        if (self->field_1C0 != 2)
            return;
        typedef uint32_t (*Slot14CFn)(NetStateObject *);
        const uint32_t color = reinterpret_cast<Slot14CFn>(self->vtable_00[0x14C / 4])(self);
        typedef float (*Slot114Fn)(NetStateObject *, uint32_t, uint32_t);
        typedef void (*Slot11CFn)(NetStateObject *, float);
        const float value = reinterpret_cast<Slot114Fn>(self->vtable_00[0x114 / 4])(self, arg, color);
        reinterpret_cast<Slot11CFn>(self->vtable_00[0x11C / 4])(self, value);
    } else {
        uint32_t color;
        if (g_stateFlag != 0) {
            color = 0xFF;
        } else if (self->field_68 != 0) {
            typedef uint32_t (*Slot144Fn)(NetStateObject *);
            color = (~reinterpret_cast<Slot144Fn>(self->vtable_00[0x144 / 4])(self) & 0xFF) | 0xFF0000;
        } else {
            color = 0xFF00FF;
        }
        typedef float (*Slot114Fn)(NetStateObject *, uint32_t, uint32_t);
        typedef void (*Slot11CFn)(NetStateObject *, float);
        const float value = reinterpret_cast<Slot114Fn>(self->vtable_00[0x114 / 4])(self, arg, color);
        reinterpret_cast<Slot11CFn>(self->vtable_00[0x11C / 4])(self, value);
    }
}
// @lift 006FD9F0
// @this eax
// @class NetModuleRoot
// @branches 3
// @indirect 2
// @delegated 0xEE0
//
// AMID request worker L"/case/getAmid_kitai" (path 0x009B0730): locks the
// peer handle +0x124, builds the string block at +0x1344 from the argument,
// sets the +0x18/+0x14 state to 3 and configures the worker at +0x1148.
bool amidGetAmidKitai(NetModuleRoot *self, uint32_t value)
{
    NetInnerObject *inner = reinterpret_cast<NetInnerObject *>(self->field_0C);
    NetPeerObject *peer = reinterpret_cast<NetPeerObject *>(inner->field_00);
    g_waitForSingleObject(reinterpret_cast<void *>(peer->field_124), 0xFFFFFFFF);
    peer->field_A4 = 1;
    g_releaseMutex(reinterpret_cast<void *>(peer->field_124));
    initStringBlock(&peer->field_1344, value, 0, -1);
    peer->field_18 = 3;
    peer->field_14 = 3;
    if (configureRequest(&peer->field_1148, g_amidGetAmidKitaiPath, 1, 1, 0) == 1)
        return false;
    if (!netStatusCheck())
        reportFailure(1);
    if (g_netSession != 0)
        reinterpret_cast<NetSessionObject *>(g_netSession)->field_EE0 = 0;
    return true;
}
// @lift 006FDD50
// @this eax
// @class NetModuleRoot
// @branches 2
// @indirect 2
//
// AMID request worker L"/amid/unLock" (path 0x009B06F0): locks the peer
// handle +0x124, stores the argument at +0x1310, builds the string block at
// +0x1148 and sets the +0x18/+0x14 state to 5.
bool amidUnLock(NetModuleRoot *self, uint32_t value)
{
    NetInnerObject *inner = reinterpret_cast<NetInnerObject *>(self->field_0C);
    NetPeerObject *peer = reinterpret_cast<NetPeerObject *>(inner->field_50);
    g_waitForSingleObject(reinterpret_cast<void *>(peer->field_11C), 0xFFFFFFFF);
    peer->field_A2 = 1;
    g_releaseMutex(reinterpret_cast<void *>(peer->field_11C));
    peer->field_1310 = value;
    peer->field_A3 = 1;
    peer->field_18 = 5;
    peer->field_14 = 5;
    if (configureRequest(reinterpret_cast<void *>(peer->field_1148), g_amidUnLockPath, 1, 1, 0) == 1)
        return false;
    if (!netStatusCheck())
        reportFailure(1);
    return true;
}
// @lift 006FDE70
// @this eax
// @class NetModuleRoot
// @branches 3
// @indirect 2
// @delegated 0xEE0
//
// AMID request worker L"/amid/savePlayer" (path 0x009B0680): locks +0x124,
// forwards the argument to 0x00473EF0 (it arrives in EDI), builds the string
// block at +0x1148 and sets the +0x18/+0x14 state to 8.
bool amidSavePlayer(NetModuleRoot *self, uint32_t value)
{
    NetInnerObject *inner = reinterpret_cast<NetInnerObject *>(self->field_0C);
    NetPeerObject *peer = reinterpret_cast<NetPeerObject *>(inner->field_30);
    g_waitForSingleObject(reinterpret_cast<void *>(peer->field_124), 0xFFFFFFFF);
    peer->field_A4 = 1;
    g_releaseMutex(reinterpret_cast<void *>(peer->field_124));
    sub_00473EF0(inner, value);
    peer->field_A3 = 1;
    peer->field_18 = 8;
    peer->field_14 = 8;
    if (configureRequest(reinterpret_cast<void *>(peer->field_1148), g_amidSavePlayerPath, 1, 1, 0) == 1)
        return false;
    if (!netStatusCheck())
        reportFailure(1);
    if (g_netSession != 0)
        reinterpret_cast<NetSessionObject *>(g_netSession)->field_EE0 = 0;
    return true;
}
// @lift 006FDA90
// @this eax
// @class NetModuleRoot
// @branches 3
// @indirect 2
// @delegated 0xEE0
//
// AMID request worker L"/amid/getAmidInfo_bf" (path 0x009B0788): locks
// +0x124, stores the first argument at +0x1318, builds two string blocks
// (+0x1328 from the second, +0x1344 from the third argument) and sets the
// +0x18/+0x14 state to 0.
bool amidGetInfoBf(NetModuleRoot *self, uint32_t first, uint32_t second, uint32_t third)
{
    NetInnerObject *inner = reinterpret_cast<NetInnerObject *>(self->field_0C);
    NetPeerObject *peer = reinterpret_cast<NetPeerObject *>(inner->field_04);
    g_waitForSingleObject(reinterpret_cast<void *>(peer->field_124), 0xFFFFFFFF);
    peer->field_A4 = 1;
    g_releaseMutex(reinterpret_cast<void *>(peer->field_124));
    peer->field_1318 = first;
    initStringBlock(&peer->field_1328, second, 0, -1);
    initStringBlock(&peer->field_1344, third, 0, -1);
    peer->field_18 = 0;
    peer->field_14 = 0;
    if (configureRequest(reinterpret_cast<void *>(peer->field_1148), g_amidGetInfoBfPath, 1, 1, 0) == 1)
        return false;
    if (!netStatusCheck())
        reportFailure(1);
    if (g_netSession != 0)
        reinterpret_cast<NetSessionObject *>(g_netSession)->field_EE0 = 0;
    return true;
}
// @lift 006FDB50
// @this eax
// @class NetModuleRoot
// @branches 3
// @indirect 2
// @delegated 0xEE0
//
// AMID request worker L"/amid/getAmidInfo_af" (path 0x009B075C): same shape as
// 0x006FDA90 but stores the first argument at +0x1318 and sets the
// +0x18/+0x14 state to 1.
bool amidGetInfoAf(NetModuleRoot *self, uint32_t first, uint32_t second, uint32_t third)
{
    NetInnerObject *inner = reinterpret_cast<NetInnerObject *>(self->field_0C);
    NetPeerObject *peer = reinterpret_cast<NetPeerObject *>(inner->field_08);
    g_waitForSingleObject(reinterpret_cast<void *>(peer->field_124), 0xFFFFFFFF);
    peer->field_A4 = 1;
    g_releaseMutex(reinterpret_cast<void *>(peer->field_124));
    peer->field_1318 = first;
    initStringBlock(&peer->field_1328, second, 0, -1);
    initStringBlock(&peer->field_1344, third, 0, -1);
    peer->field_18 = 1;
    peer->field_14 = 1;
    if (configureRequest(reinterpret_cast<void *>(peer->field_1148), g_amidGetInfoAfPath, 1, 1, 0) == 1)
        return false;
    if (!netStatusCheck())
        reportFailure(1);
    if (g_netSession != 0)
        reinterpret_cast<NetSessionObject *>(g_netSession)->field_EE0 = 0;
    return true;
}
namespace {

// 16-bit table at 0x0099A680; entries are addressed by a folded 6-bit index.
const uint16_t *const paletteTable = reinterpret_cast<const uint16_t *>(0x0099A680);

uint16_t paletteLookup(uint16_t value)
{
    if (value > 0x120)
        value = static_cast<uint16_t>(value - 0x120);
    if (value > 0xC0)
        value = static_cast<uint16_t>(value - 0xC0);
    if (value > 0x60)
        value = static_cast<uint16_t>(value - 0x60);
    if (value > 0x3F)
        return 0;
    return paletteTable[value & 0x3F];
}

uint16_t paletteComponent(uint16_t base, uint16_t source)
{
    const uint16_t value = static_cast<uint16_t>(base + paletteLookup(source) - 0xF);
    return value > 0xF ? static_cast<uint16_t>(0xF) : value;
}

// Packs the nine words at +0x36 from the base index +0x66: three folded
// components per word, from the source offsets i*10+0x20, i*10 and i*10+0x40.
void buildPaletteWords(NetPaletteObject *self)
{
    for (int i = 0; i < 9; ++i) {
        const uint16_t c1 = paletteComponent(self->field_66, static_cast<uint16_t>(i * 10 + 0x20));
        const uint16_t c2 = paletteComponent(self->field_66, static_cast<uint16_t>(i * 10));
        const uint16_t c3 = paletteComponent(self->field_66, static_cast<uint16_t>(i * 10 + 0x40));
        self->field_36[i] = static_cast<uint16_t>(((c1 << 4) | c2) << 4 | c3);
    }
}

}  // namespace
// @lift 005F7310
// @this edi
// @class NetPaletteObject
// @branches 18
//
// Rebuilds the nine packed palette words at +0x36. Advances the +0x1C timer
// (decrementing the base index +0x66 when it wraps past 0x3C and the base is
// above 0xA), clears +0x60/+0x64, refreshes the cached table fields and packs
// three clamped components per word from the 0x0099A680 16-bit table.
void updatePaletteA(NetPaletteObject *self)
{
    if (self->field_66 > 0xA) {
        ++self->field_1C;
        if (static_cast<int32_t>(self->field_1C) > 0x3C) {
            --self->field_66;
            self->field_1C = 0;
        }
    }
    self->field_60 = 0;
    self->field_64 = 0;
    refreshIndexedTable(reinterpret_cast<NetIndexedTable *>(self));
    buildPaletteWords(self);
}
// @lift 005F7AF0
// @this eax
// @class NetPaletteObject
// @branches 18
//
// Same packing as 0x005F7310 with the other timer direction: while the base
// index +0x66 is below 0xF, the +0x1C timer increments it after 0x1E ticks.
void updatePaletteB(NetPaletteObject *self)
{
    if (self->field_66 < 0xF) {
        ++self->field_1C;
        if (static_cast<int32_t>(self->field_1C) > 0x1E) {
            ++self->field_66;
            self->field_1C = 0;
        }
    }
    self->field_60 = 0;
    self->field_64 = 0;
    refreshIndexedTable(reinterpret_cast<NetIndexedTable *>(self));
    buildPaletteWords(self);
}
// @lift 006AD500
// @branches 11
// @indirect 6
//
// Priority-ordered update of sixteen objects: eight from owner+0x0 and eight
// from owner+0x20 are bucketed by the index read from the object returned by
// their vtable slot 8 (bucket count-1 from the end of the local array; a zero
// index counts as 1). Then, for each bucket index, the +0x0 object is handled
// first and the +0x20 object second: when their slot 0x1C returns true their
// slot 0x18 runs. An index above 8 would write outside the local arrays, as
// in the lift (no bound check there either).
void updatePriorityObjects(NetPriorityList *owner)
{
    void *first[8] = {};
    void *second[8] = {};

    for (int i = 0; i < 8; ++i) {
        NetDispatchObject *object = reinterpret_cast<NetDispatchObject *>(owner->objects_00[i]);
        if (object == 0)
            continue;
        typedef NetPriorityNode *(*PriorityFn)(NetDispatchObject *);
        NetPriorityNode *node = reinterpret_cast<PriorityFn>(object->vtable_00[8])(object);
        uint32_t count = node->field_CC;
        if (count == 0)
            count = 1;
        else
            count = node->field_1D4;
        first[8 - count] = object;
    }
    for (int i = 0; i < 8; ++i) {
        NetDispatchObject *object = reinterpret_cast<NetDispatchObject *>(owner->objects_20[i]);
        if (object == 0)
            continue;
        typedef NetPriorityNode *(*PriorityFn)(NetDispatchObject *);
        NetPriorityNode *node = reinterpret_cast<PriorityFn>(object->vtable_00[8])(object);
        uint32_t count = node->field_CC;
        if (count == 0)
            count = 1;
        else
            count = node->field_1D4;
        second[8 - count] = object;
    }
    for (int i = 0; i < 8; ++i) {
        NetDispatchObject *object = reinterpret_cast<NetDispatchObject *>(first[i]);
        if (object != 0) {
            typedef bool (*TestFn)(NetDispatchObject *);
            if (reinterpret_cast<TestFn>(object->vtable_00[0x1C / 4])(object)) {
                typedef void (*ActionFn)(NetDispatchObject *);
                reinterpret_cast<ActionFn>(object->vtable_00[0x18 / 4])(object);
            }
        }
        object = reinterpret_cast<NetDispatchObject *>(second[i]);
        if (object != 0) {
            typedef bool (*TestFn)(NetDispatchObject *);
            if (reinterpret_cast<TestFn>(object->vtable_00[0x1C / 4])(object)) {
                typedef void (*ActionFn)(NetDispatchObject *);
                reinterpret_cast<ActionFn>(object->vtable_00[0x18 / 4])(object);
            }
        }
    }
}
// @lift 006FE050
// @branches 6
// @indirect 0
//
// AMID request gate (ret 8): returns 0 when the All.Net auth object is ready
// (0x004015C0), when there is no network session, or when the session's +0xDB0
// byte is set. Otherwise asks 0x00705430 about the +0x20 object of [arg0+0xC]:
// on 1 it returns 0; else it returns the 0x0071DA30 status byte, reporting a
// failure through 0x00484AB0 and clearing session +0xEE0 when that byte is 0.
uint8_t amidRequestGate(NetGateObject *request, uint32_t arg)
{
    (void)arg;  // second stack argument is loaded into ESI but never used
    if (allNetAuthCheck(g_allNetAuth) != 0)
        return 0;
    NetSessionObject *session = reinterpret_cast<NetSessionObject *>(g_netSession);
    if (session == 0)
        return 0;
    if (session->field_DB0 != 0)
        return 0;

    NetGateInner *inner = reinterpret_cast<NetGateInner *>(request->field_0C);
    if (requestWorker(inner->field_20) == 1)
        return 0;
    const uint8_t ready = netStatusCheck();
    if (ready == 0)
        reportFailure(1);
    session = reinterpret_cast<NetSessionObject *>(g_netSession);
    if (session != 0)
        session->field_EE0 = 0;
    return ready;
}
// @lift 006A5F10
// @this edi
// @class NetSeqObject
// @branches 13
// @indirect 11
//
// Sequence state machine driven through the interface object at +0x114.
// Phase 1: when slot 6 reports 2 and slot 8 reports 2 or 4, the 0xA351AE3D
// entry is reset through slot 5. Phase 2: re-read slot 6 and set that entry
// to 1 or 2 depending on the +0xDC4 flag. Phase 3: when +0x47 is set, enable
// the 0xC205211C entry and the +0x228 object. Phase 4: when the global at
// 0x00EAEE80 is live and its +0x38 object is in state 7, flag +0x970/+0x96C.
// Finally the state word +0x7C is set to 8, the animation hashes registered,
// the entry released and 0x006A9C50 called.
void updateSequence(NetSeqObject *self)
{
    typedef uint32_t (*Fn1)(void *, uint32_t);
    typedef uint32_t (*Fn2)(void *, uint32_t, uint32_t);

    NetIfaceObject *iface = reinterpret_cast<NetIfaceObject *>(self->field_114);
    if (reinterpret_cast<Fn1>(iface->vtable_00[6])(iface, 0xA351AE3D) == 2) {
        const uint8_t value = static_cast<uint8_t>(reinterpret_cast<Fn1>(iface->vtable_00[8])(iface, 0xA351AE3D));
        if (value == 2 || value == 4)
            reinterpret_cast<Fn2>(iface->vtable_00[5])(iface, 0xA351AE3D, 0);
    }

    const uint32_t status = reinterpret_cast<Fn1>(iface->vtable_00[6])(iface, 0xA351AE3D);
    uint32_t argument;
    if (self->field_DC4 != 0) {
        if (status != 0)
            goto phase4;
        argument = 1;
    } else {
        if (status != 1)
            goto phase4;
        argument = 2;
    }
    reinterpret_cast<Fn2>(iface->vtable_00[5])(iface, 0xA351AE3D, argument);

phase4:
    if (self->field_47 != 0) {
        const uint8_t value = static_cast<uint8_t>(reinterpret_cast<Fn1>(iface->vtable_00[8])(iface, 0x33619073));
        if (value != 2 && value != 4)
            return;  // the lift re-tests +0x47 here and it is still non-zero
        NetSlotOwner *owner = reinterpret_cast<NetSlotOwner *>(self->field_C4);
        NetSlotHeader *header = reinterpret_cast<NetSlotHeader *>(
            *reinterpret_cast<uint32_t *>(owner->field_10 + 0x5C));
        const uint32_t count = header->field_3C0;
        NetSlotEntry *entry = reinterpret_cast<NetSlotEntry *>(
            *reinterpret_cast<uint32_t *>(owner->field_00 + count * 0x38 + 8));
        entry->field_40 = 1;
        reinterpret_cast<Fn2>(iface->vtable_00[5])(iface, 0xC205211C, 1);
    } else {
        NetManagerObject *manager = reinterpret_cast<NetManagerObject *>(g_sequenceManager);
        if (manager != 0) {
            if (manager->field_38 == 0) {
                // the lift returns with ECX = manager->field_44
                return;
            }
            if (reinterpret_cast<NetManager38 *>(manager->field_38)->field_0C != 7)
                return;
            NetIfaceObject *registrar = reinterpret_cast<NetIfaceObject *>(self->field_228);
            reinterpret_cast<Fn2>(registrar->vtable_00[5])(registrar, 0x36132FF1, 1);
            self->field_970 = 1;
            self->field_96C = 1;
        }
    }

    self->field_7C = 8;
    reinterpret_cast<Fn2>(iface->vtable_00[5])(iface, 0x28355CB0, 0);
    registerAnimationHashes(reinterpret_cast<NetHashObject *>(self));
    reinterpret_cast<Fn2>(iface->vtable_00[5])(iface, 0xA351AE3D, 0);
    sub_006A9C50(self);
}
    }
}
