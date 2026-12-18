// ---------------------------------------------------------------------------
// clHudEffectBase.cpp - HUD effect constructors, destructor and field getter.
//
// Every constructor follows the same prologue: install the base vtable
// 0x009DA044, clear +0x04/+0x08/+0x10, set +0x0C = -1, construct the +0x14
// sub-object, install the subclass vtable, initialise the +0x8C.. block and
// finally run ui_asset_loader(0x009DA054, &+0x14). The SEH frames
// (handlers 0x0090F708 / 0x0090F7A7 / 0x00910A33) are elided.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clHudEffectBase.h"
#include "mkdx/ui/clHudManager.h"
namespace mkdx {
// 0x006A1200 - base construction: vtable 0x009DA044 and the +0x14 sub-object.
// @lift 006A1200
// @this ecx
// @class clHudEffectBase
// @branches 0
// @indirect 0
// @extra 0x14
clHudEffectBase::clHudEffectBase()
{
    base_object_dtor(&field14);       // 0x00402CD0; +0x14 (constructor role)
}
// 0x006A1220 - returns the byte at +0x88.
// @lift 006A1220
// @this ecx
// @class clHudEffectBase
// @branches 0
// @indirect 0
uint8_t clHudEffectBase::GetField88() const
{
    return field88;                   // +0x88
}
// 0x006A20F0 - minimal construction, `this` in EAX (custom ABI).
// @lift 006A20F0
// @this eax
// @class clHudEffectBase
// @branches 0
// @indirect 0
// @extra 0x14
void clHudEffectBase::ConstructMinimal()
{
    base_object_dtor(&field14);       // 0x00402CD0; +0x14 (constructor role)
}
// 0x006A2430 - deleting destructor (slot 0): restore vtable 0x009DA044,
// destroy the +0x14 sub-object, free when the flag byte has bit 0.
// @lift 006A2430
// @this esi   (esi = ecx at entry)
// @class clHudEffectBase
// @branches 1
// @indirect 1
// @extra 0x14
clHudEffectBase *clHudEffectBase::Release(bool deleteThis)
{
    base_object_dtor(&field14);       // 0x00402CD0; +0x14 (destructor role)
    if (deleteThis & 1) {
        --g_liveBlockCount;           // 0x00EAF02C
        ::operator delete(this);      // [0x00943480]
    }
    return this;
}
// 0x006A1310 - clHudEffectLockOn constructor (vtable 0x009DA068).
// @lift 006A1310
// @this esi   (esi = [ebp+8])
// @class clHudEffectLockOn
// @branches 0
// @indirect 0
// @extra 0x14
clHudEffectLockOn::clHudEffectLockOn()
{
    field04 = 0.0f;                                   // +0x04
    field08 = 0;                                      // +0x08
    field0C = -1;                                     // +0x0C
    field10 = 1;                                      // +0x10
    SpriteAnimeParameterMapLocal_vtable_init(&field14); // 0x00402A20; +0x14
    field8C = 0.0f;                                   // +0x8C
    field90 = 0;                                      // +0x90: 0.0f stored (pointer in other classes)
    field94 = 0;                                      // +0x94: 0.0f stored (pointer in other classes)
    field98 = -1;                                     // +0x98
    field9C = -1;                                     // +0x9C
    ui_asset_loader(&field14);                        // 0x00402F90, this = 0x009DA054 arg is &+0x14
}
// 0x006A18C0 - clHudEffectMikeMessage constructor (vtable 0x009DA07C): also
// builds the message object at +0x90 and the font object at +0x94.
// @lift 006A18C0
// @this esi   (esi = [ebp+8])
// @class clHudEffectMikeMessage
// @branches 3
// @indirect 0
// @extra 0x14
clHudEffectMikeMessage::clHudEffectMikeMessage()
{
    field04 = 0.0f;                                   // +0x04
    field08 = 0;                                      // +0x08
    field0C = -1;                                     // +0x0C
    field10 = 1;                                      // +0x10
    SpriteAnimeParameterMapLocal_vtable_init(&field14); // 0x00402A20
    field8C = 0.0f;                                   // +0x8C
    void *holder = AllocGuestBlock(4);                  // 0x00830CA0
    if (holder != nullptr) {
        void *memory = AllocGuestBlock(0x60);
        void *message = memory != nullptr
            ? msg_data_txtmessage(memory)              // 0x004B84E0 (block in EDI)
            : nullptr;
        *static_cast<void **>(holder) = message;
    } else {
        holder = nullptr;
    }
    field90 = holder;                                 // +0x90
    void *fontMemory = AllocGuestBlock(0x58);
    field94 = fontMemory != nullptr                   // +0x94
        ? msg_data(fontMemory)                        // 0x004B9C80
        : nullptr;
    asset_txbn(field94, -1, g_fontData);               // 0x004B9EB0; [0x00A8F474]
    asset_bfnt(field90, reinterpret_cast<void *>(0x009B3D54));                   // 0x004B8AB0
    ui_asset_loader(&field14);                        // 0x00402F90, this = 0x009DA054
    field0C = -1;                                     // +0x0C
}
// 0x006A1ED0 - clHudEffectMissileSight constructor (vtable 0x009DA090).
// @lift 006A1ED0
// @this esi   (esi = [ebp+8])
// @class clHudEffectMissileSight
// @branches 0
// @indirect 0
// @extra 0x14
clHudEffectMissileSight::clHudEffectMissileSight()
{
    field04 = 0.0f;                                   // +0x04
    field08 = 0;                                      // +0x08
    field0C = -1;                                     // +0x0C
    field10 = 1;                                      // +0x10
    SpriteAnimeParameterMapLocal_vtable_init(&field14); // 0x00402A20
    field8C = 0.0f;                                   // +0x8C
    field90 = 0;                                      // +0x90: 0.0f stored (pointer in other classes)
    ui_asset_loader(&field14);                        // 0x00402F90, this = 0x009DA054
    field0C = 0;                                      // +0x0C
}
// 0x006A2060 - clHudEffectObsessMessage constructor (vtable 0x009DA0A4).
// @lift 006A2060
// @this esi   (esi = [ebp+8])
// @class clHudEffectObsessMessage
// @branches 0
// @indirect 0
// @extra 0x14
clHudEffectObsessMessage::clHudEffectObsessMessage()
{
    field04 = 0.0f;                                   // +0x04
    field08 = 0;                                      // +0x08
    field0C = -1;                                     // +0x0C
    field10 = 1;                                      // +0x10
    SpriteAnimeParameterMapLocal_vtable_init(&field14); // 0x00402A20
    field8C = 0.0f;                                   // +0x8C
    ui_asset_loader(&field14);                        // 0x00402F90, this = 0x009DA054
    field0C = -1;                                     // +0x0C
}
// 0x006A2280 - clHudEffectPunMikeMessage constructor (vtable 0x009DA0B8).
// @lift 006A2280
// @this esi   (esi = [ebp+8])
// @class clHudEffectPunMikeMessage
// @branches 0
// @indirect 0
// @extra 0x14
clHudEffectPunMikeMessage::clHudEffectPunMikeMessage()
{
    field04 = 0.0f;                                   // +0x04
    field08 = 0;                                      // +0x08
    field0C = -1;                                     // +0x0C
    field10 = 1;                                      // +0x10
    SpriteAnimeParameterMapLocal_vtable_init(&field14); // 0x00402A20
    field8C = 0.0f;                                   // +0x8C
    ui_asset_loader(&field14);                        // 0x00402F90, this = 0x009DA054
    field0C = -1;                                     // +0x0C
}
// 0x006A23A0 - clHudEffectPutCursor constructor (vtable 0x009DA0CC).
// @lift 006A23A0
// @this esi   (esi = [ebp+8])
// @class clHudEffectPutCursor
// @branches 0
// @indirect 0
// @extra 0x14
clHudEffectPutCursor::clHudEffectPutCursor()
{
    field04 = 0.0f;                                   // +0x04
    field08 = 0;                                      // +0x08
    field0C = -1;                                     // +0x0C
    field10 = 1;                                      // +0x10
    SpriteAnimeParameterMapLocal_vtable_init(&field14); // 0x00402A20
    field8C = 0.0f;                                   // +0x8C
    field90 = 0;                                      // +0x90: 0.0f stored (pointer in other classes)
    ui_asset_loader(&field14);                        // 0x00402F90, this = 0x009DA054
    field0C = -1;                                     // +0x0C
}
// 0x006A2610 - clHudManager construction: installs the effect base vtable on
// five embedded widgets and constructs them in SEH order (unwind states 4..0).
// Attributed to clHudManager by the widget offsets shared with its teardown
// (0x006A26D0); the symbol map files it under clHudEffectBase.
// @lift 006A2610
// @this esi   (esi = [ebp+8])
// @class clHudManager
// @branches 0
// @indirect 0
// @extra 0x2C,0xA8,0x16C,0x180,0x1FC,0x2B0,0x344
void clHudManager::Construct()
{
    widget330w = 0x009DA044;           // +0x330
    base_object_dtor(&widget344);     // 0x00402CD0; +0x344 (constructor role)
    widget29Cw = 0x009DA044;           // +0x29C
    base_object_dtor(&widget2B0);     // 0x00402CD0; +0x2B0
    clHudEffectLockOn_construct(&widget1FC); // 0x006A13F0; +0x1FC
    widget16Cw = 0x009DA044;           // +0x16C
    base_object_dtor(&widget180);     // 0x00402CD0; +0x180
    clHudEffectMikeMessage_construct(&widgetA8); // 0x006A1A10; +0xA8
    widget18w = 0x009DA044;            // +0x18
    base_object_dtor(&nameSize);      // 0x00402CD0; +0x2C
}
}
