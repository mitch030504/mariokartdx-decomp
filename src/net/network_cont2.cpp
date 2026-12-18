// network_cont2 - continuation of the B17-net `network` group (second slice).
#include "mkdx/net/network_cont2.h"
namespace mkdx {
    namespace net {
// --- externals of this slice (VAs outside cont-network2) ------------------
void clTaskBase__member_0071B230();                          // 0x0071B230
void asset_netconfig_csv_0071B300();                         // 0x0071B300
void asset_boot_limit_bin_004681D0(void *controller, int arg1,
                                  int arg2);                // 0x004681D0
void log_enabled(uint32_t message, int level);               // 0x00830D10
void network__vslot_update(void *self, int value);            // 0x0078EC70 (self in ECX, value in EAX)
void CHandle__vtable_init_004B75D0(void *owner, void *value,
                                   uint32_t regEcx,
                                   uint32_t regEdx);          // 0x004B75D0
uint8_t helper_clTestModeMenuEventCheck_00483E50(void *self); // 0x00483E50
void msg_status_ls_s_004840F0(void *self, uint32_t arg);      // 0x004840F0
void log_printf_va(uint32_t format, void *value,
                   uint32_t extra);                           // 0x00830E90
void uses_network_00719E60(uint32_t arg);                      // 0x00719E60
void uses_crt_00469800(void *dst, void *src);                  // 0x00469800
void std_wstring_array_destroy_0046B410(void *container,
                                        void *element);        // 0x0046B410
uint8_t asset_last_auth_bin_00462E60(void *self);              // 0x00462E60
void msg_d_02d_02d_s_02d_s_0046C1E0(uint32_t esiValue);        // 0x0046C1E0 (implicit ESI argument)
// @lift 0071D9E0
// @this esi
// @class NetworkSyncInner
// @branches 2
// @indirect 2
// @extra 0x3C
//
// Per-connection flag getter. Returns 0 when the sync flag byte (0x00EAEED4)
// is clear or the sync object (0x00EC3750) is null. Otherwise it takes the
// inner object at syncObject+4, locks its handle at +0x10, reads the byte at
// +0x3C+index, releases the handle and returns that byte.
uint8_t GetConnectionFlag(uint32_t index)
{
    if (g_netSyncFlag == 0 || g_netSyncObject == nullptr)
        return 0;
    void **outer = static_cast<void **>(g_netSyncObject);
    NetworkSyncInner *inner = static_cast<NetworkSyncInner *>(outer[1]);
    g_waitForSingleObject(reinterpret_cast<void *>(inner->mutex_10), 0xFFFFFFFF);
    uint8_t flag = inner->connectionFlags_3C[index];
    g_releaseMutex(reinterpret_cast<void *>(inner->mutex_10));
    return flag;
}
// @lift 0071BAB0
// @branches 5
//
// One-shot network boot step. Sets the boot byte (0x00EAEECF), calls the task
// base 0x0071B230, and returns false while the sync flag (0x00EAEED4) is
// clear. With the flag set it loads netconfig (0x0071B300) once when the sync
// state word (0x00EAEEDC) is zero, then, if the holder (0x00EC2A04) and the
// controller (0x00EC2A0C) exist and the held object's byte at +0xCDC is set,
// asks the boot-limit asset loader (0x004681D0) to run. Always true on that
// path.
bool NetworkConfigInit()
{
    g_netBootState = 1;
    clTaskBase__member_0071B230();
    if (g_netSyncFlag == 0)
        return false;
    if (g_netSyncStateWord == 0)
        asset_netconfig_csv_0071B300();
    if (g_netSyncHolder != nullptr) {
        NetSyncOwner *owner = *static_cast<NetSyncOwner **>(g_netSyncHolder);
        if (owner->byte_CDC != 0 && g_netSyncController != nullptr)
            asset_boot_limit_bin_004681D0(g_netSyncController, 1, 1);
    }
    return true;
}
// @lift 00464760
// @branches 2
// @indirect 1
//
// Releases a fixed array of 16 slots, 0x18 bytes apart, starting at
// owner+0x1C. For each slot: clear the dword at slot-0x14, release the object
// at slot through its vtable slot 0 with argument 1 and clear the pointer,
// then clear the dword at slot-4. Finally clear owner+0xD88. `ret 4`.
void NetSlotArray_Release(void *owner)
{
    uint8_t *base = static_cast<uint8_t *>(owner) + 8;
    for (int i = 0; i < 16; ++i) {
        uint8_t *slot = base + i * 0x18;
        *reinterpret_cast<uint32_t *>(slot) = 0;  // slot+0x10 in the lift's view
        void *object = *reinterpret_cast<void **>(slot + 0x14);
        if (object != nullptr) {
            void **vtable = *static_cast<void ***>(object);
            using Fn = void (*)(void *, int);
            Fn fn = reinterpret_cast<Fn>(vtable[0]);
            fn(object, 1);
            *reinterpret_cast<void **>(slot + 0x14) = nullptr;
        }
        *reinterpret_cast<uint32_t *>(slot + 0x10) = 0;
    }
    *reinterpret_cast<uint32_t *>(static_cast<uint8_t *>(owner) + 0xD88) = 0;
}
// @lift 00462A90
// @this esi
// @class AmcusView
// @branches 2
// @indirect 2
// @extra 0x0
//
// AMCUS record copy. When the wrapper's state byte is set it takes the inner
// object (+4) and the record pointer (+0x2C), calls inner vtable slot 10
// (offset +0x28) with the record pointer, and logs one message (0x00830D10,
// text 0x0099BFF4, level 1) when the call returns nonzero. It then copies 12
// bytes from record+0x10 to dest+0x99A and returns record+0x10.
void *AmuUpdaterCopyRecord(char *dest)
{
    AmcusView *amcus = static_cast<AmcusView *>(g_pAmcus);
    if (amcus->state_00 != 0) {
        void *inner = amcus->field_04;
        void *record = amcus->field_2C;
        void **vtable = *static_cast<void ***>(inner);
        using Fn = uint32_t (*)(void *, void *);
        Fn fn = reinterpret_cast<Fn>(vtable[10]);  // vtable + 0x28
        if (fn(inner, record) != 0)
            log_enabled(0x0099BFF4u, 1);
    }
    uint8_t *record = static_cast<uint8_t *>(amcus->field_2C) + 0x10;
    g_strncpy(dest + 0x99A, reinterpret_cast<const char *>(record), 0xC);
    return record;
}
// @lift 00462B50
// @this esi
// @class AmcusView
// @branches 2
// @indirect 2
// @extra 0x0
//
// Second AMCUS record copy: same guard, vtable slot 10 call and conditional
// log as 0x00462A90, then copies 16 bytes from record+0x30 to dest+0x9C6 and
// returns record+0x30.
void *AmuUpdaterCopyRecord2(char *dest)
{
    AmcusView *amcus = static_cast<AmcusView *>(g_pAmcus);
    if (amcus->state_00 != 0) {
        void *inner = amcus->field_04;
        void *record = amcus->field_2C;
        void **vtable = *static_cast<void ***>(inner);
        using Fn = uint32_t (*)(void *, void *);
        Fn fn = reinterpret_cast<Fn>(vtable[10]);  // vtable + 0x28
        if (fn(inner, record) != 0)
            log_enabled(0x0099BFF4u, 1);
    }
    uint8_t *record = static_cast<uint8_t *>(amcus->field_2C) + 0x30;
    g_copyBytes(dest + 0x9C6, record, 0x10);
    return record;
}
// @lift 007909B0
// @this edi
// @class NetSequenceObject
// @branches 1
// @indirect 2
//
// Sequence-object update. After 0x0078EC70(this, 1) it calls the function at
// [this+0x64]+0x14 twice, with ECX = &this->callback_64 and the two constant
// keys, then forwards ([0x00EC2A34], [0x00EAEE70]+0x90) to 0x004B75D0 when
// the first pointer exists, and sets state_A2 = 1.
void NetSequenceUpdate(NetSequenceObject *self)
{
    network__vslot_update(self, 1);
    using Callback = uint32_t (*)(void *self, uint32_t arg, uint32_t key);
    for (int i = 0; i < 2; ++i) {
        void *callbackObject = self->callback_64;
        Callback fn = reinterpret_cast<Callback>(
            *reinterpret_cast<void **>(static_cast<uint8_t *>(callbackObject) + 0x14));
        fn(&self->callback_64, i == 0 ? 0xFF7F6F76u : 0x752E7037u, 0);
    }
    if (g_netHandleOwner != nullptr) {
        void *table = g_netHandleTable;
        void *value = *reinterpret_cast<void **>(static_cast<uint8_t *>(table) + 0x90);
        CHandle__vtable_init_004B75D0(g_netHandleOwner, value, 0, 0);
    }
    self->state_A2 = 1;
}
// @lift 005FD290
// @branches 2
//
// Clears two arrays of 20 records, each record 0x28 bytes: eight dwords and
// one byte at +0x20. The first array starts at owner+0x50, the second at
// owner+0x458. The loop runs 20 times (counter starts at 0x13 and continues
// while the sign flag is clear after the decrement).
void ZeroNetworkArrays(void *owner)
{
    for (int pass = 0; pass < 2; ++pass) {
        uint8_t *record = static_cast<uint8_t *>(owner) + (pass == 0 ? 0x50 : 0x458);
        for (int i = 0; i < 20; ++i, record += 0x28) {
            uint32_t *words = reinterpret_cast<uint32_t *>(record);
            words[0] = 0;
            words[1] = 0;
            words[2] = 0;
            words[3] = 0;
            words[4] = 0;
            words[5] = 0;
            words[6] = 0;
            words[7] = 0;
            record[0x20] = 0;
        }
    }
}
// @lift 00483F50
// @this esi
// @class NetMutexState
// @branches 3
// @indirect 4
//
// State predicate under the +0xC4 mutex. The state at +0x1C is read twice,
// once per lock section: 8 makes it true; if the second read is 9 it is
// true; otherwise the helper 0x00483E50 decides. The state is re-read after
// the second lock, so a change between the sections is observed.
bool NetStateIsReady(NetMutexState *self)
{
    g_waitForSingleObject(reinterpret_cast<void *>(self->mutex_C4), 0xFFFFFFFF);
    uint32_t state = self->state_1C;
    g_releaseMutex(reinterpret_cast<void *>(self->mutex_C4));
    if (state == 8)
        return true;
    g_waitForSingleObject(reinterpret_cast<void *>(self->mutex_C4), 0xFFFFFFFF);
    state = self->state_1C;
    g_releaseMutex(reinterpret_cast<void *>(self->mutex_C4));
    if (state == 9)
        return true;
    if ((helper_clTestModeMenuEventCheck_00483E50(self) & 0xFF) != 0)
        return true;
    return false;
}
// @lift 00484080
// @this esi
// @class NetFlushState
// @branches 1
// @indirect 4
//
// Flush helper. Calls 0x004840F0(this, 0), clears +0x98 under the +0xFC
// mutex, locks and unlocks +0xD4, and logs the list node at +0x24 through
// 0x00830E90 (format 0x009B3440, value, extra 0x009A0170, EAX = 3). When the
// node count at +0x14 is at least 8 the node's head pointer at +0 is used.
void NetFlushBuffers(NetFlushState *self)
{
    struct ListNode {
        void *head_00;    // +0x0
        uint8_t pad_04[0x10];  // +0x4
        uint32_t count_14;    // +0x14
    };
    msg_status_ls_s_004840F0(self, 0);
    g_waitForSingleObject(reinterpret_cast<void *>(self->mutex_FC), 0xFFFFFFFF);
    self->field_98 = 0;
    g_releaseMutex(reinterpret_cast<void *>(self->mutex_FC));
    g_waitForSingleObject(reinterpret_cast<void *>(self->mutex_D4), 0xFFFFFFFF);
    g_releaseMutex(reinterpret_cast<void *>(self->mutex_D4));
    ListNode *node = reinterpret_cast<ListNode *>(
        reinterpret_cast<uint8_t *>(self) + 0x24);
    void *value = node;
    if (node->count_14 >= 8)
        value = node->head_00;
    log_printf_va(0x009B3440u, value, 0x009A0170u);
}
// @lift 005EE810
// @this eax
// @class NetRecordOwner
// @branches 4
//
// Record-block setter. The owner arrives as the only stack argument; EDX and
// EDI are stored at +0x28C/+0x290, and the five-dword blocks pointed at by
// ECX and ESI are copied to +0x294 and +0x2A8 when each stored pointer and
// its source are both nonzero.
void NetSetRecordBlocks(NetRecordOwner *owner, uint32_t *storedA,
                        uint32_t *storedB, uint32_t *sourceA,
                        uint32_t *sourceB)
{
    owner->field_28C = reinterpret_cast<uint32_t>(storedA);
    owner->field_290 = reinterpret_cast<uint32_t>(storedB);
    if (storedA != nullptr && sourceA != nullptr) {
        owner->field_294 = sourceA[0];
        owner->field_298 = sourceA[1];
        owner->field_29C = sourceA[2];
        owner->field_2A0 = sourceA[3];
        owner->field_2A4 = sourceA[4];
    }
    if (storedB != nullptr && sourceB != nullptr) {
        owner->field_2A8 = sourceB[0];
        owner->field_2AC = sourceB[1];
        owner->field_2B0 = sourceB[2];
        owner->field_2B4 = sourceB[3];
        owner->field_2B8 = sourceB[4];
    }
}
// @lift 00719210
// @this edi
// @class NetSocketHolder2
// @branches 1
// @indirect 2
// @extra 0x0
//
// Holder initialiser (the holder arrives in EAX, one stack argument).
// Writes -1 at +0, zeros +4..+0x10, family 2 at +4, the 0x00943704 result at
// +6, and +8 = ESI ? 0x009436DC(ESI) : 0. Calls 0x00719E60(stack argument)
// and returns the holder. `ret 4`.
NetSocketHolder2 *InitSocketHolder2(NetSocketHolder2 *self, uint32_t arg,
                                    uint32_t esiValue, uint32_t ecxValue)
{
    self->field_00 = 0xFFFFFFFF;
    self->field_08 = 0;
    self->field_0C = 0;
    self->field_10 = 0;
    self->family_04 = 2;
    self->port_06 = static_cast<uint16_t>(g_netImport_943704(ecxValue));
    if (esiValue == 0) {
        self->field_08 = 0;
    } else {
        self->field_08 = g_netImport_9436DC(esiValue);
    }
    uses_network_00719E60(arg);
    return self;
}
// @lift 004751D0
//
// Sub-object table accessor. Each out-pointer receives the address of one
// embedded sub-object of `self`; the first out-pointer is in EDX and the
// other twelve are the stack arguments (0xC bytes each after the first).
// `ret 0x30`.
void NetSubobjectTable(void *self, uint32_t **outEdx, uint32_t **out08,
                       uint32_t **out100, uint32_t **out110,
                       uint32_t **out120, uint32_t **out130,
                       uint32_t **out158, uint32_t **out448,
                       uint32_t **out484, uint32_t **out494,
                       uint32_t **out574, uint32_t **out590,
                       uint32_t **out5C8, uint32_t **out5AC)
{
    uint8_t *base = static_cast<uint8_t *>(self);
    *outEdx = reinterpret_cast<uint32_t *>(base + 0x8);
    *out08 = reinterpret_cast<uint32_t *>(base + 0x100);
    *out100 = reinterpret_cast<uint32_t *>(base + 0x110);
    *out110 = reinterpret_cast<uint32_t *>(base + 0x120);
    *out120 = reinterpret_cast<uint32_t *>(base + 0x130);
    *out130 = reinterpret_cast<uint32_t *>(base + 0x158);
    *out158 = reinterpret_cast<uint32_t *>(base + 0x448);
    *out448 = reinterpret_cast<uint32_t *>(base + 0x484);
    *out484 = reinterpret_cast<uint32_t *>(base + 0x494);
    *out494 = reinterpret_cast<uint32_t *>(base + 0x574);
    *out574 = reinterpret_cast<uint32_t *>(base + 0x590);
    *out590 = reinterpret_cast<uint32_t *>(base + 0x5C8);
    *out5C8 = reinterpret_cast<uint32_t *>(base + 0x5C8);
    *out5AC = reinterpret_cast<uint32_t *>(base + 0x5AC);
}
// @lift 0046C7D0
// @this eax
// @class NetRangeOwner
// @branches 4
//
// Range predicate. A differing +0x2C/+0x30 pair answers true at once.
// Otherwise the +0x5C/+0x60 range is walked as 0x10-byte entries; the
// difference of each entry's two dwords is divided by 0x1C (the guest uses a
// signed magic multiply, reproduced here as plain signed division) and a
// nonzero quotient answers true. Nothing found answers false.
bool NetRangesDiffer(NetRangeOwner *self)
{
    if (self->field_2C != self->field_30)
        return true;
    int32_t entryCount = (static_cast<int32_t>(self->field_60) -
                          static_cast<int32_t>(self->field_5C)) >> 4;
    uint32_t *entry = reinterpret_cast<uint32_t *>(self->field_5C);
    for (uint32_t i = 0; i < static_cast<uint32_t>(entryCount); ++i, entry += 4) {
        int32_t span = static_cast<int32_t>(entry[1]) -
                       static_cast<int32_t>(entry[0]);
        if (span / 0x1C != 0)
            return true;
    }
    return false;
}
// @lift 00887F40
// @this esi
// @class NetUpdateState
// @branches 3
// @indirect 4
// @extra 0x0
//
// One state-machine step. The object at +0x1B8 gets a virtual notification
// (slot 0x64/4, argument 0). Then +0x198 is selected from state_00 and
// +0x19C: state clear -> 2 when +0x19C is clear else 0; state set -> 4 when
// +0x19C is clear else 3. The object at +0x3C is called through slot 0x30/4
// with the selected value; each result feeds the next call (slots 0x10/4 and
// 0x1C/4 with argument 0). Finally +0x19C = 2.
void NetStateMachineUpdate(NetUpdateState *self)
{
    using Fn = void *(*)(void *, uint32_t);
    void *notifier = self->field_1B8;
    void **notifierVtable = *static_cast<void ***>(notifier);
    reinterpret_cast<Fn>(notifierVtable[0x64 / 4])(notifier, 0);

    if (self->state_00 == 0)
        self->field_198 = self->field_19C != 0 ? 0 : 2;
    else
        self->field_198 = self->field_19C != 0 ? 3 : 4;

    void *object = self->field_3C;
    void **vtable = *static_cast<void ***>(object);
    void *first = reinterpret_cast<Fn>(vtable[0x30 / 4])(object, self->field_198);
    void **firstVtable = *static_cast<void ***>(first);
    void *second = reinterpret_cast<Fn>(firstVtable[0x10 / 4])(first, 0);
    void **secondVtable = *static_cast<void ***>(second);
    reinterpret_cast<Fn>(secondVtable[0x1C / 4])(second, 0);
    self->field_19C = 2;
}
// @lift 00887EB0
// @this esi
// @class NetUpdateState
// @branches 3
// @indirect 4
// @extra 0x0
//
// Same state-machine step as 0x00887F40, with field_158 as the notification
// argument and +0x19C = 1 at the end.
void NetStateMachineUpdate2(NetUpdateState *self)
{
    using Fn = void *(*)(void *, uint32_t);
    void *notifier = self->field_1B8;
    void **notifierVtable = *static_cast<void ***>(notifier);
    reinterpret_cast<Fn>(notifierVtable[0x64 / 4])(
        notifier, reinterpret_cast<uint32_t>(self->field_158));

    if (self->state_00 == 0)
        self->field_198 = self->field_19C != 0 ? 0 : 2;
    else
        self->field_198 = self->field_19C != 0 ? 3 : 4;

    void *object = self->field_3C;
    void **vtable = *static_cast<void ***>(object);
    void *first = reinterpret_cast<Fn>(vtable[0x30 / 4])(object, self->field_198);
    void **firstVtable = *static_cast<void ***>(first);
    void *second = reinterpret_cast<Fn>(firstVtable[0x10 / 4])(first, 0);
    void **secondVtable = *static_cast<void ***>(second);
    reinterpret_cast<Fn>(secondVtable[0x1C / 4])(second, 0);
    self->field_19C = 1;
}
// @lift 00887FD0
// @this esi
// @class NetUpdateState
// @branches 3
// @indirect 4
// @extra 0x0
//
// Same state-machine step as 0x00887F40, notifying field_1BC with the dword
// at argObject+0x10C and leaving +0x19C unchanged.
void NetStateMachineUpdate3(NetUpdateState *self, void *argObject)
{
    using Fn = void *(*)(void *, uint32_t);
    void *notifier = self->field_1BC;
    uint32_t value = *reinterpret_cast<uint32_t *>(
        static_cast<uint8_t *>(argObject) + 0x10C);
    void **notifierVtable = *static_cast<void ***>(notifier);
    reinterpret_cast<Fn>(notifierVtable[0x64 / 4])(notifier, value);

    if (self->state_00 == 0)
        self->field_198 = self->field_19C != 0 ? 0 : 2;
    else
        self->field_198 = self->field_19C != 0 ? 3 : 4;

    void *object = self->field_3C;
    void **vtable = *static_cast<void ***>(object);
    void *first = reinterpret_cast<Fn>(vtable[0x30 / 4])(object, self->field_198);
    void **firstVtable = *static_cast<void ***>(first);
    void *second = reinterpret_cast<Fn>(firstVtable[0x10 / 4])(first, 0);
    void **secondVtable = *static_cast<void ***>(second);
    reinterpret_cast<Fn>(secondVtable[0x1C / 4])(second, 0);
}
// @lift 005C6A50
// @this eax
// @class NetRenderNode
// @branches 1
// @extra 0x24
//
// Render-list node initialiser. The node arrives in EAX and the source object
// in ECX; three stack arguments. Copies source+4 to node+4, *arg1 to +8,
// arg0 to +0x1C and +0x10, the source's +0xC to +0x20, sets +0xC = 0x14,
// +0x14 = 1, +0x18 = 0 and +0x24 = 0.0f, and appends the node to the list at
// arg2+0x148 (array pointer +4, count +8) when the array pointer exists.
void InitRenderNode(NetRenderNode *self, void *source,
                    uint32_t arg1, uint32_t *arg2, void *arg3)
{
    uint32_t value = *reinterpret_cast<uint32_t *>(arg2);
    uint32_t sourceField4 = *reinterpret_cast<uint32_t *>(
        static_cast<uint8_t *>(source) + 4);
    uint32_t sourceFieldC = *reinterpret_cast<uint32_t *>(
        static_cast<uint8_t *>(source) + 0xC);
    self->field_04 = sourceField4;
    self->field_24 = 0.0f;
    self->field_08 = value;
    self->field_1C = arg1;
    self->field_10 = arg1;
    self->field_0C = 0x14;
    self->field_18 = 0;
    self->field_14 = 1;
    self->field_20 = sourceFieldC;
    uint32_t *list = reinterpret_cast<uint32_t *>(
        static_cast<uint8_t *>(arg3) + 0x148);
    uint32_t *array = reinterpret_cast<uint32_t *>(list[1]);
    if (array != nullptr) {
        uint32_t count = list[2];
        array[count] = reinterpret_cast<uint32_t>(self);
        list[2] = count + 1;
    }
}
// @lift 004697A0
// @branches 2
//
// Container erase helper over a 0x1C-byte stride. Starting at first+0x1C,
// every entry up to the end pointer is passed to 0x00469800 together with the
// slot one position earlier (the shift), advancing both pointers by 0x1C.
// The last entry is then destroyed with 0x0046B410, the count at container+4
// drops by 0x1C, and `first` is stored through `out`. `ret 0xC`.
void NetEraseRange(void *container, void **out, uint8_t *first)
{
    uint8_t *end = *reinterpret_cast<uint8_t **>(
        static_cast<uint8_t *>(container) + 4);
    uint8_t *src = first + 0x1C;
    uint8_t *dst = first;
    while (src != end) {
        uses_crt_00469800(dst, src);
        src += 0x1C;
        dst += 0x1C;
    }
    std_wstring_array_destroy_0046B410(container, end - 0x1C);
    *reinterpret_cast<uint8_t **>(static_cast<uint8_t *>(container) + 4) =
        end - 0x1C;
    *out = first;
}
// @lift 00462AF0
// @branches 3
//
// String selector on the object in EDI. It measures the string at +0x9A6
// (byte loop) and returns it when non-empty. On an empty string it logs
// (0x009B0BD8, level 2), asks 0x00462E60, and returns +0x4C when that reports
// success - otherwise it logs (0x009B0C04, level 1) and returns +0x9A6.
char *GetAmcuStringOrAlt(void *self)
{
    char *text = static_cast<char *>(self) + 0x9A6;
    if (*text != 0)
        return text;
    log_enabled(0x009B0BD8u, 2);
    if (asset_last_auth_bin_00462E60(self) != 0)
        return static_cast<char *>(self) + 0x4C;
    log_enabled(0x009B0C04u, 1);
    return text;
}
// @lift 00468F60
// @branches 6
//
// Service poll. It is active when the asset loader (0x00EC2A18) exists, or
// when the state holder (0x00EC2A20) exists and its first object reports
// dword +0xAD0 == 1. When active and the loaded owner's byte +0x399 is set,
// the mode at +0x3C0 is read: modes 1 and 2 call 0x0046C1E0 with the mode as
// the implicit ESI argument and return; any other mode falls through with
// ESI = 0. Inactive paths call 0x0046C1E0 with ESI = 0.
void NetServicePoll()
{
    void *loader = g_assetLoader;
    void *holder = g_netStateHolder;
    bool active = loader != nullptr;
    if (holder != nullptr) {
        void *owner = *static_cast<void **>(holder);
        active = *reinterpret_cast<uint32_t *>(
            static_cast<uint8_t *>(owner) + 0xAD0) == 1;
    }
    if (active) {
        void *owner = *static_cast<void **>(loader);
        if (*reinterpret_cast<uint8_t *>(
                static_cast<uint8_t *>(owner) + 0x399) != 0) {
            uint32_t mode = *reinterpret_cast<uint32_t *>(
                static_cast<uint8_t *>(owner) + 0x3C0);
            if (mode == 1 || mode == 2) {
                msg_d_02d_02d_s_02d_s_0046C1E0(mode);
                return;
            }
        }
    }
    msg_d_02d_02d_s_02d_s_0046C1E0(0);
}
// @lift 00604980
// @branches 4
//
// Two-digit decimal formatter (ECX = value, EDI = output). Counts the digits
// with the guest's magic division by 10; more than two digits returns false.
// Otherwise writes out[1] = value % 10, out[0] = (value / 10) % 10 and
// out[2] = 0, and returns true - so 5 becomes "05".
bool FormatTwoDigitDecimal(uint32_t value, char *out)
{
    uint32_t count = 0;
    for (uint32_t v = value; v != 0; v /= 10)
        ++count;
    if (count > 2)
        return false;
    out[1] = static_cast<char>('0' + value % 10);
    out[0] = static_cast<char>('0' + (value / 10) % 10);
    out[2] = 0;
    return true;
}
// @lift 0046C070
// @branches 1
// @indirect 2
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// Handle query. Builds a four-dword block on the stack (0, 0, 1, handle),
// calls 0x009436E0(handle+1, 0, &block[2], 0, &block[0]) and returns false
// unless the result is positive; on a positive result it returns whether
// 0x009436E4(handle, &block[2]) is nonzero. The /GS cookie is elided.
bool NetQueryHandle(uint32_t handle)
{
    struct QueryBlock {
        uint32_t field_00;  // +0x0
        uint32_t field_04;  // +0x4
    };
    QueryBlock query;
    uint32_t out[2] = {0, 0};
    query.field_00 = 1;
    query.field_04 = handle;
    int32_t result = g_netImport_9436E0(handle + 1, 0, &query, 0, out);
    if (result <= 0)
        return false;
    return g_netImport_9436E4(handle, &query) != 0;
}
int32_t NetSendQueueSend(NetSendQueueHead *queue, void *bufferBase,
                         uint32_t length, uint32_t flags);
// @lift 006F8340
// @this edi
// @class NetSendQueueHead
// @branches 4
// @indirect 1
// @extra 0x0
//
// Send-queue grower. A negative status returns 0. Otherwise the status is
// passed (in ESI) to NetQueryHandle; a failed query returns 0. The object
// and the two stack arguments are forwarded to 0x006F8390, whose result is
// returned - except that a negative result with errno == 0xB returns 0.
int32_t NetSendQueueGrow(NetSendQueueHead *self, uint32_t stack08,
                         uint32_t stack0C)
{
    int32_t status = self->status_00;
    if (status < 0)
        return 0;
    if (!NetQueryHandle(static_cast<uint32_t>(status)))
        return 0;
    int32_t result = NetSendQueueSend(self, self, stack08, stack0C);
    if (result < 0) {
        int *err = g_errno();
        if (*err == 0xB)
            return 0;
    }
    return result;
}
// @lift 006F8390
// @this edi
// @class NetSendQueueHead
// @branches 4
// @indirect 3
// @extra 0x0
//
// Send path of the queue. A negative status returns 0, a failed handle query
// returns 0. Otherwise it enables a socket option on the queue's socket
// (0x009436EC(socket, 1, 0)) and sends through 0x009436F0 with the object's
// socket and the three stack arguments plus a 0x10-byte buffer at stack08+4:
// (socket, stack0C, stack10, 0, stack08+4, 0x10). A negative result with
// errno == 0xB returns 0; any other result is returned.
int32_t NetSendQueueSend(NetSendQueueHead *queue, void *bufferBase,
                         uint32_t length, uint32_t flags)
{
    int32_t status = queue->status_00;
    if (status < 0)
        return 0;
    if (!NetQueryHandle(static_cast<uint32_t>(status)))
        return 0;
    uint32_t socket = static_cast<uint32_t>(queue->status_00);
    g_netImport_9436EC(socket, 1, 0);
    int32_t result = g_netImport_9436F0(
        socket, reinterpret_cast<void *>(length), flags, 0,
        reinterpret_cast<void *>(static_cast<uint8_t *>(bufferBase) + 4), 0x10);
    if (result < 0) {
        int *err = g_errno();
        if (*err == 0xB)
            return 0;
    }
    return result;
}
    }
}
