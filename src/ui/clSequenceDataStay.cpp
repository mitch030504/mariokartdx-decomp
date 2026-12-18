// ---------------------------------------------------------------------------
// clSequenceDataStay.cpp - data-stay selector (RTTI clSequenceDataStay) and
// its item-manager helper.  The ctor 0x00762350 is in the clSequenceBase group.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
namespace mkdx {
// [0xEAEE9C] item manager.  Layout only where this unit touches it.
struct ReleasableDestroy {
    virtual void destroy(int freeFlag) = 0;
};
// Guest object with a vtable whose slots this unit calls.
struct GuestObject {
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
};
struct ItemSlotRecord {
    void *object;                      // +0x00
    int32_t id;                        // +0x04
};
struct ItemManager {
    uint8_t pad_00[0x198];
    ItemSlotRecord slots[0x86];         // +0x198, 8 bytes each
    uint8_t field_5C8;                  // +0x5C8 initialised flag
    uint8_t field_5C9;                  // +0x5C9 populated flag
};
// 0x004B7DD0 / 0x004B8000: CHandle-style setters (object, float value).
void CHandleSetFloat(void *object, float value);
void CHandleSetFloat2(void *object, float value);
// 0x00769740: attract-mode error state (object, flag).
void SetAttractErrorState(void *object, int flag);
// 0x006CB4C0: loads the item tables into the freshly allocated manager.
void *LoadItemTables(void *manager);
// 0x00605670: item-manager singleton init.
void InitItemManager();
// 0x0068B8E0: item state query for one slot id; returns the object.
void *QueryItemState(int32_t id);
// 0x0068BAC0: plays the asset for an item (first argument in EAX).
void PlayItemAsset(void *asset, void *param, int flag);
// 0x006CDFC0: item event notification (manager, event, flag).
void NotifyItemEvent(void *manager, int event, int flag);
// @lift 006CE200
// @branches 12
// @indirect 0
void UpdateItemSlotState()
{
    // The guest object is the item manager singleton [0xEAEE9C], not a this.
    ItemManager *mgr =
        static_cast<ItemManager *>(*reinterpret_cast<void **>(0x00EAEE9C));
    if (mgr->field_5C8 != 0)
        return;
    for (int32_t index = 0; index < 0x86; ++index) {
        if (mgr->field_5C8 != 0)
            break;
        // The lift also tests `index == -1`; index starts at 0, so it is dead.
        int slot = -1;
        bool inUse = false;
        for (int j = 0; j < 0x86; ++j) {
            ItemSlotRecord &rec = mgr->slots[j];
            if (rec.object) {
                if (rec.id == index) {
                    inUse = true;
                    break;
                }
                continue;
            }
            if (rec.id == -1) {
                slot = j;
                break;
            }
        }
        if (inUse || slot < 0)
            continue;
        void *object = AllocGuestBlock(0xA8);
        if (object)
            object = QueryItemState(index);
        else
            object = nullptr;
        mgr->slots[slot].object = object;
        int32_t itemId = *reinterpret_cast<int32_t *>(object);
        if (itemId != -1) {
            void *param = *reinterpret_cast<void **>(0x00A90360 + itemId * 4);
            void *asset = *reinterpret_cast<void **>(0x00A8F608 + itemId * 4);
            PlayItemAsset(asset, param, 1);
        }
        mgr->slots[slot].id = index;
        mgr->field_5C9 = 1;
        if (index == 0x39)
            NotifyItemEvent(mgr, 0x38, 1);
    }
    mgr->field_5C8 = 1;
}
// @lift 007623A0
// @this esi
// @class clSequenceDataStay
// @branches 1
// @indirect 1
void clSequenceDataStay::Release(int freeFlag)
{
    // Scalar deleting destructor (slot 0).
    this->~clSequenceDataStay();
    if (freeFlag & 1) {
        --g_crtBlockCount;
        FreeGuestBlock(this);
    }
}
// @lift 007623D0
// @this esi
// @class clSequenceDataStay
// @branches 1
// @indirect 0
clSequenceDataStay::~clSequenceDataStay()
{
    if (field_3C) {
        // [0xEC2A34] is a layout/settings owner.
        void *owner = *reinterpret_cast<void **>(0x00EC2A34);
        CHandleSetFloat(owner, field_34);
        CHandleSetFloat2(owner, field_38);
        field_3C = 0;
    }
}
// @lift 00762470
// @this esi
// @class clSequenceDataStay
// @branches 7
// @indirect 3
// @extra 0x34
// @delegated 0x1C 0x20 0x24
void clSequenceDataStay::Init()
{
    // SEH-guarded allocation (fs:[0] chain elided).
    SetAttractErrorState(&field_34, 1);
    *reinterpret_cast<int32_t *>(0x00EB8FE0) = 0;
    field_2C = nullptr;
    field_30 = nullptr;
    if (*reinterpret_cast<void **>(0x00EAEE9C) == nullptr) {
        void *manager = AllocGuestBlock(0x5CC);
        if (manager)
            manager = LoadItemTables(manager);
        else
            manager = nullptr;
        *reinterpret_cast<void **>(0x00EAEE9C) = manager;
    }
    UpdateItemSlotState();
    if (*reinterpret_cast<void **>(0x00EC3748) == nullptr)
        InitItemManager();
    uint8_t *owner = *reinterpret_cast<uint8_t **>(0x00EC3748);
    *reinterpret_cast<int32_t *>(owner + 0x20) = 1;
    if (*reinterpret_cast<void **>(owner + 0x24)) {
        static_cast<ReleasableDestroy *>(*reinterpret_cast<void **>(owner + 0x24))
            ->destroy(1);
        *reinterpret_cast<void **>(owner + 0x24) = nullptr;
    }
    uint8_t *sub = static_cast<uint8_t *>(AllocGuestBlock(0xC));
    if (sub) {
        *reinterpret_cast<int32_t *>(sub + 4) = 0;
        *reinterpret_cast<uint8_t *>(0x00EAD0ED) = 0;
        *reinterpret_cast<uint8_t *>(0x00EAD0EE) = 0;
        *reinterpret_cast<void **>(sub) = reinterpret_cast<void *>(0x009BC35C);
        *reinterpret_cast<int32_t *>(sub + 8) = 0;
    } else {
        sub = nullptr;
    }
    *reinterpret_cast<void **>(owner + 0x24) = sub;
    // vtable slot 1 and slot 2 of the new sub-object.
    static_cast<GuestObject *>(static_cast<void *>(sub))->vfn1();
    if (*reinterpret_cast<int32_t *>(owner + 0x1C) != 1)
        *reinterpret_cast<int32_t *>(owner + 0x1C) = 1;
    uint8_t *slotOwner = *reinterpret_cast<uint8_t **>(owner + 0x24);
    static_cast<GuestObject *>(static_cast<void *>(slotOwner))->vfn2();
    if (*reinterpret_cast<int32_t *>(owner + 0x1C) != 3)
        *reinterpret_cast<int32_t *>(owner + 0x1C) = 3;
}
}
