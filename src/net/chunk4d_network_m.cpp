// chunk4d_network_h2 - 008EC1E0, the event/slot update.
#include "mkdx/net/chunk4d_network.h"
namespace mkdx {
    namespace net {
// --- vtable call helpers (the nine indirect sites) ------------------------
static uint32_t call_vtbl_3C(uint32_t self)
{
    uint32_t *vt = *(uint32_t **)self;
    return ((uint32_t (*)(uint32_t))vt[15])(self);       // +0x3C
}
static uint32_t call_vtbl_38(uint32_t self, uint32_t a, SlotInfo *info)
{
    uint32_t *vt = *(uint32_t **)self;
    return ((uint32_t (*)(uint32_t, uint32_t, SlotInfo *))vt[14])(self, a, info); // +0x38
}
static uint32_t call_vtbl_2C(uint32_t self)
{
    uint32_t *vt = *(uint32_t **)self;
    return ((uint32_t (*)(uint32_t))vt[11])(self);       // +0x2C
}
static void call_vtbl_20(uint32_t self)
{
    uint32_t *vt = *(uint32_t **)self;
    ((void (*)(uint32_t))vt[8])(self);                   // +0x20
}
static void call_vtbl_1C(uint32_t self, uint32_t arg)
{
    uint32_t *vt = *(uint32_t **)self;
    ((void (*)(uint32_t, uint32_t))vt[7])(self, arg);    // +0x1C
}
static void call_vtbl_18(uint32_t self)
{
    uint32_t *vt = *(uint32_t **)self;
    ((void (*)(uint32_t))vt[6])(self);                   // +0x18
}
static void call_vtbl_A0(uint32_t self, uint32_t arg)
{
    uint32_t *vt = *(uint32_t **)self;
    ((void (*)(uint32_t, uint32_t))vt[0x28])(self, arg); // +0xA0
}
// ---------------------------------------------------------------------------
// @lift 008EC1E0
// @this esi
// @class EventObject
// @branches 28
// @indirect 9
// @extra 0x80 0x84 0x88
// ---------------------------------------------------------------------------
// network__member_008EC1E0: services one event object (ECX = self, returns 0).
//   1. when byte_8C is clear it refreshes the 0x80/0x84/0x88 floats from the
//      virtual 0xE-slot of g_EAFAB0 (only if the 0xF-slot says the data is
//      valid), and clears byte_6C;
//   2. it walks field_30's 0x18-byte entries; each entry has a 0xC-byte item
//      list. Items with a valid id and a set field_70 record are released:
//      type 0 does the 0x8ECEA0 lookup and may write a result into the
//      field_74 slot, type 1 only releases; slot objects get their refcount
//      bumped through the 0xA0 virtual slot;
//   3. finally it clears the field_70 records and rotates byte_35 into
//      byte_36.
uint32_t network__member_008EC1E0(EventObject *self)
{
    self->byte_6D = 0;                           // 0x8EC1F6
    if (self->byte_8C == 0) {                     // 0x8EC1EE
        if (self->byte_6C == 0 &&                 // 0x8EC1FC
            call_vtbl_3C(g_EAFAB0) == 0)          // 0x8EC20D
            goto afterRefresh;
        SlotInfo info;                           // [esp+0x30]
        uint32_t result = call_vtbl_38(g_EAFAB0, (uint32_t)(uintptr_t)self, &info); // 0x8EC224
        if (result != 0 || info.flag_0C == 0)     // 0x8EC226/2A
            goto clearPending;
        self->float_80 = info.value_04;           // 0x8EC236
        self->float_84 = info.value_00;           // 0x8EC244
        self->float_88 = info.value_08;           // 0x8EC252
        self->byte_6D = 1;                       // 0x8EC25A
    clearPending:
        self->byte_6C = 0;                       // 0x8EC25E
    }
afterRefresh:                                    // 0x8EC262
    {
        SourceList *src = (SourceList *)(uintptr_t)self->field_30; // 0x8EC262
        uint32_t outerIndex = 0;                  // [esp+0x18]
        for (uint32_t outer = 0; outer < src->count_14; ++outer) { // 0x8EC26B
            uint32_t slot = self->field_74[outer]; // 0x8EC278
            if (slot != 0) {                     // 0x8EC285
                if (call_vtbl_2C(slot) == 0) {    // 0x8EC28E
                    SlotObject *obj = (SlotObject *)slot; // 0x8EC297
                    if (obj->refcount_1C != 0)    // 0x8EC29D
                        --obj->refcount_1C;      // 0x8EC2A2
                    self->field_74[outer] = 0;    // 0x8EC2A8
                }
            }
            OuterEntry *entry = (OuterEntry *)(src->array_18 + outerIndex); // 0x8EC2B2
            uint32_t innerOffset = 0;            // [esp+0x14]
            for (uint32_t inner = 0; inner < entry->count_10; ++inner) { // 0x8EC2C6
                InnerItem *item = (InnerItem *)(entry->array_14 + innerOffset); // 0x8EC2D0
                uint32_t id = item->id_08;       // 0x8EC2DA
                if (id >= src->count_0C)         // 0x8EC2E0
                    goto next;
                if (((uint8_t *)self->field_70)[id * 8] == 0) // 0x8EC2E9
                    goto next;
                if (item->value_00 != 0)         // 0x8EC2F3
                    goto next;
                if (item->type_04 == 0) {         // 0x8EC2FF
                    // 0x8EC327: release the slot, then the 0x8ECEA0 lookup
                    uint32_t slotAddr = (uint32_t)(uintptr_t)self->field_74 + outer * 4;
                    uint32_t s = *(uint32_t *)(uintptr_t)slotAddr; // 0x8EC32A
                    if (s != 0) {
                        call_vtbl_20(s);         // 0x8EC338
                        SlotObject *obj = (SlotObject *)s;
                        if (obj->refcount_1C != 0) // 0x8EC343
                            --obj->refcount_1C;   // 0x8EC348
                        *(uint32_t *)(uintptr_t)slotAddr = 0; // 0x8EC34E
                    }
                    if (entry->field_0C != 0) {   // 0x8EC358
                        // 0x8EC424: the other slot table entry
                        Font__helper_008EDD50((uint32_t *)(uintptr_t)slotAddr); // 0x8EC42A
                        uint32_t s2 = *(uint32_t *)(uintptr_t)slotAddr; // 0x8EC432
                        if (s2 != 0) {
                            call_vtbl_1C(s2, 0);  // 0x8EC447
                            call_vtbl_18(s2);     // 0x8EC457
                        }
                        goto touchSlot;
                    }
                    {
                        uint32_t key = entry->field_08; // 0x8EC360
                        uint32_t *dest = (uint32_t *)(uintptr_t)
                            ((uint32_t)(uintptr_t)self->field_74 + outer * 4); // 0x8EC36B
                        uint32_t handle = entry->field_04; // 0x8EC366
                        uint32_t found = audio_registry_find_008ECEA0(0xE); // 0x8EC371
                        if (found != 0) {         // 0x8EC379
                            uint32_t local = 0;   // [esp+0x2C]
                            uint32_t vt = *(uint32_t *)found; // 0x8EC37D
                            void (*fn)(uint32_t, uint32_t *, uint32_t, uint32_t) =
                                *(void (**)(uint32_t, uint32_t *, uint32_t, uint32_t))(vt + 0x94); // 0x8EC37F
                            // exact stack shuffle of the two fields is summarized
                            fn(found, &local, handle, key); // 0x8EC391
                            if (local != 0 && dest != 0) // 0x8EC393/97
                                *dest = local;    // 0x8EC39F
                        }
                    }
                touchSlot:                        // 0x8EC3A5
                    {
                        uint32_t s3 = self->field_74[outer]; // 0x8EC3A8
                        if (s3 != 0) {
                            call_vtbl_A0(s3, (uint32_t)(uintptr_t)self); // 0x8EC3BA
                            ++((SlotObject *)s3)->refcount_1C; // 0x8EC3C2
                        }
                    }
                } else if (item->type_04 == 1) {   // 0x8EC304
                    uint32_t s4 = self->field_74[outer]; // 0x8EC30E
                    if (s4 != 0)
                        call_vtbl_20(s4);         // 0x8EC320
                }
            next:                                 // 0x8EC3C5
                innerOffset += 0xC;               // 0x8EC3C9
            }
            outerIndex += 0x18;                   // 0x8EC3E3
        }
    }
    {
        SourceList *src = (SourceList *)(uintptr_t)self->field_30; // 0x8EC3F6
        for (uint32_t i = 0; i < src->count_0C; ++i) // 0x8EC3FB
            ((uint8_t *)self->field_70)[i * 8] = 0; // 0x8EC403
    }
    self->byte_36 = self->byte_35;                 // 0x8EC414
    self->byte_35 = 0;                            // 0x8EC417
    return 0;                                     // 0x8EC41B
}
    }
}
