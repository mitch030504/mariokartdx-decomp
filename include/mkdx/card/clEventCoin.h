// ---------------------------------------------------------------------------
// clEventCoin.h - coin race event (RTTI vtable 0x009D8A0C, 25 slots).
//
// Base is clEvent (mkdx_cl_event in the type corpus, 0x4A0 bytes); the coin
// event adds the attract target and its accumulated distance at +0x4A0/+0x4A4.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/card/Common.h"

// Matrix validation helper (matrix in EDX, file string in ESI, line on the
// stack).
void MatrixNanCheckMessageBox(float *matrix, const char *file, int line); // 0x008386E0


struct clEventCoin : clEvent {
    clEventCoin();                        // 0x00691560 (this on the stack, ret 4)
    ~clEventCoin();                       // 0x00691640 (vtable slot 0 body)
    void *Release(bool deleteThis);       // 0x00691610 (scalar deleting destructor)

    void PlaceAt(const float pos[3]);      // 0x006913F0
    void Init();                          // 0x00691430 (vtable slot 21)
    bool IsShown();                       // 0x006917C0 (vtable slot 16)
    void DrawSlot6();                     // 0x00691B70 (vtable slot 6)
    void DrawSlot7();                     // 0x00691C20 (vtable slot 7)
    void DrawSlot8();                     // 0x00691CD0 (vtable slot 8)
    void DrawSlot9();                     // 0x00691D80 (vtable slot 9)
    void DispatchEntry();                 // 0x0069A160
    void Update(float delta);             // 0x00691810 (vtable slot 5)
    void UpdateAttractTarget();           // 0x006919A0
    void UpdateCoinTarget(uint8_t *arg);   // 0x006918B0 (vtable slot 10 = 0x28)
    void BuildCoinPoints();               // 0x0069B9B0
    void MoveTowardAttractTarget(float delta); // 0x00691A70
    void DrawUpdate();                    // 0x0069C050

    // clEvent vtable entries called at the end of the draw slots (outside the
    // batch; addresses from the pointer run at 0x009D8A94).
    void CleanupDrawA();                  // 0x0069AD70
    void CleanupDrawB();                  // 0x0069ADE0
    void CleanupDrawC();                  // 0x0069AE50
    void CleanupDrawD();                  // 0x0069AEE0

    uint32_t p_attract_target;             // +0x04A0
    float attract_accum_dist;             // +0x04A4
    uint8_t _reserved_04A8[0x794];         // +0x04A8..0x0C3C
    uint32_t field_C3C;                   // +0x0C3C  compared with 5 before the source chain runs
};

// Attract-target helpers (the coin event latches onto a nearby object).
extern uint8_t *g_attractSource;        // 0x00EAEE90  provider of the candidate object
extern const float g_attractLimit;      // 0x00990F70  vertical distance limit
extern const double g_attractDeltaScale; // 0x00A17740  per-frame delta scale
extern const double g_attractDecay;     // 0x00A177D8  decay of the accumulated distance

void *RTDynamicCast(void *inptr, int vfDelta, void *srcType,
                    void *targetType, int isReference); // 0x008F1CD2
uint32_t ItemManagerQueueCount(void *manager, uint32_t slot); // 0x006CECD0
void clEventCoin__helper_00663FF0(void *event, int arg);  // 0x00663FF0
void car_state_slot_array_get(void *self);        // 0x0065E8F0
uint32_t task_registry_verify_and_create(uint32_t task); // 0x00690760
void clmakecarbase_effect__006696F0(void *effect, uint32_t selector, void *where,
                                    uint32_t value, uint32_t flag); // 0x006696F0
uint32_t race_state_player_record_00494FD0();    // 0x00494FD0
void CHandle__vtable_init_004B75D0(uint32_t handle, uint32_t size); // 0x004B75D0
void L_0067BDD0(uint8_t *object);                 // 0x0067BDD0
struct CoinPointTableEntry {
    uint32_t field0;  // +0x00
    uint32_t field4;  // +0x04
    uint32_t field8;  // +0x08
    uint32_t fieldC;  // +0x0C
};
extern CoinPointTableEntry g_coinPointTable[6]; // 0x00AA3028
extern const float g_coinPointDefaultX;  // 0x00A17D5C
extern const float g_coinPointDefaultYZ; // 0x0098BCBC

float *Vec3TransformPerspective(float *in, float *out, void *matrix); // 0x00837BC0
void Helper0085B710(void *self, void *a, void *b); // 0x0085B710
void __ArrayUnwind(void *array, uint32_t elementSize, int count,
                   void (*dtor)(void *));      // 0x008C69E3
void DestroySequenceElement(void *element);     // 0x00625D90

float FloatAbs(float x);                     // 0x0041F220
void Vec3Subtract(float *out, const float *a, const float *b); // 0x00410140
float Vec3Length(const float *v);            // 0x0040FA40
void Vec3Add(float *out, const float *a, const float *b);      // 0x0040F9C0
float Vec3DistanceSq(const float *a, const float *b);          // 0x005E1F90


// Coin type counters updated by 00663FF0 (two ints per coin type).
extern int32_t g_coinTypeCount[]; // 0x00EB90E8
extern int32_t g_coinTypeValue[]; // 0x00EB90EC

// Draw-path helpers of 0069C050 (outside this batch).
extern const char g_drawFile[]; // matrix check source name
void mat4_mul(float *out, const float *a, const float *b);   // 0x004188E0
void mat4_vec4_transform_batch(const float *m, const float *v, float *out); // 0x00837920
void mat4_rot_axis_x(float *m, float angle);                  // 0x00837FE0
void build_rotation_matrix(float *m, float angle);           // 0x00838050
void build_rotation_matrix_b(float *m, float angle);         // 0x008380C0
void mat4_mul_vec4(const float *m, const float *v);           // 0x005E3EB0
void vec3_transform_affine(const float *v, const float *m);   // 0x00837CA0
void vec3_to_homogeneous(float *v);                           // 0x008379F0
void matrix_nan_check_messagebox(float *matrix, const char *file, int line); // 0x008386E0
void eventbase__0069BAF0();                                  // 0x0069BAF0
void line_geometry_subsystem_00405B40();                     // 0x00405B40
