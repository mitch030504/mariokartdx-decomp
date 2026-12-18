// ---------------------------------------------------------------------------
// clHudEffectBase.h - HUD effect widget family
//
// RTTI (read from the COLs at each vtable):
//   clHudEffectBase 0x009DA044   clHudEffectLockOn      0x009DA068
//   clHudEffectMikeMessage 0x009DA07C   clHudEffectMissileSight 0x009DA090
//   clHudEffectObsessMessage 0x009DA0A4   clHudEffectPunMikeMessage 0x009DA0B8
//   clHudEffectPutCursor    0x009DA0CC
//
// All classes share the base prefix modelled here; only the members the
// reconstructed bodies touch are declared.
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"

namespace mkdx {

// xelib sub-object at +0x14 (base_object_dtor 0x00402CD0 and the sprite/asset
// helpers operate on it).
struct HudEffectSubObject {
    void *vtable;                     // +0x00
    uint8_t pad04[0x70];             // +0x04
};

class clHudEffectBase {
public:
    clHudEffectBase();                // 0x006A1200
    clHudEffectBase *Release(bool deleteThis); // 0x006A2430 (slot 0)
    uint8_t GetField88() const;        // 0x006A1220
    void ConstructMinimal();          // 0x006A20F0 (this in EAX)

    void *vtable;                     // +0x00
    float field04;                    // +0x04
    uint8_t field08;                  // +0x08
    uint8_t pad09[3];                 // +0x09
    int32_t field0C;                  // +0x0C
    uint8_t field10;                  // +0x10
    uint8_t pad11[3];                // +0x11
    HudEffectSubObject field14;       // +0x14
    void *field1C;                    // +0x1C (inside the +0x14 sub-object block)
    uint8_t field88;                  // +0x88
    uint8_t pad89[3];                // +0x89
    float field8C;                    // +0x8C
    void *field90;                    // +0x90
    void *field94;                    // +0x94
    int32_t field98;                  // +0x98
    int32_t field9C;                  // +0x9C
};

class clHudEffectLockOn : public clHudEffectBase {     // vtable 0x009DA068
public:
    clHudEffectLockOn();              // 0x006A1310
    ~clHudEffectLockOn();             // 0x006A13F0 (destructor body)
    clHudEffectLockOn *Release(bool deleteThis); // 0x006A13C0 (slot 0)
    void Slot2();                     // 0x006A14B0
    void Draw(float dt);              // 0x006A14D0 (DEFERRED: 300-line x87/scene body)

    void *field1C;                    // +0x1C (inside the +0x14 sub-object block)
    uint8_t field46D;                 // +0x46D
    float fieldBD4;                   // +0xBD4
    uint8_t field5E8[0x40];           // +0x5E8  transform matrix (helper receiver)
};

// 0x0065E510 - angle/vector helper of clHudEffectLockOn.
uint32_t LockOn_ScaleAngle(clHudEffectLockOn *self, uint32_t index);

// 0x00837BC0 - perspective vector transform (matrix on the stack, vector in ECX).
uint32_t vec3_transform_perspective(void *matrix, const float *vec);

// 0x00885CC0 - render pool commit range (object in ESI, id in ECX).
void pool_commit_range(void *object, int32_t id);

// 0x008F0B00 / 0x008F0EE0 - NUS3 sound request validation and update.
int32_t nus3_request_validate(void *request);
void nus3_sound_object_update(int32_t arg);

class clHudEffectMikeMessage : public clHudEffectBase { // vtable 0x009DA07C
public:
    clHudEffectMikeMessage();         // 0x006A18C0
};

class clHudEffectMissileSight : public clHudEffectBase { // vtable 0x009DA090
public:
    clHudEffectMissileSight();        // 0x006A1ED0
};

class clHudEffectObsessMessage : public clHudEffectBase { // vtable 0x009DA0A4
public:
    clHudEffectObsessMessage();       // 0x006A2060
};

class clHudEffectPunMikeMessage : public clHudEffectBase { // vtable 0x009DA0B8
public:
    clHudEffectPunMikeMessage();      // 0x006A2280
};

class clHudEffectPutCursor : public clHudEffectBase {  // vtable 0x009DA0CC
public:
    clHudEffectPutCursor();           // 0x006A23A0
    void Slot2();                     // 0x006A2470
    void UpdateCursor(float dt);      // 0x006A2490
};

// 0x006727B0 - HUD field accessor.
void *get_field_0x30_006727B0();

// 0x0076D2D0 - perspective transform wrapper (input/output vectors on the stack).
void vec3_transform_perspective_wrapper(const float *in, float *out);


class clHudManager;
void clHudEffectLockOn_construct(void *widget);        // 0x006A13F0
void clHudEffectMikeMessage_construct(void *widget);   // 0x006A1A10

// Out-of-chunk helpers used by the constructors.
void base_object_dtor(void *object);                     // 0x00402CD0
void SpriteAnimeParameterMapLocal_vtable_init(void *object); // 0x00402A20
void ui_asset_loader(void *object);                      // 0x00402F90
void *msg_data_txtmessage(void *memory);                 // 0x004B84E0
void *msg_data(void *memory);                            // 0x004B9C80
void asset_txbn(void *object, int32_t arg, void *data);  // 0x004B9EB0
void asset_bfnt(void *object, void *arg1);             // 0x004B8AB0

} // namespace mkdx
