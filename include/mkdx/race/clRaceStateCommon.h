// ---------------------------------------------------------------------------
// clRaceStateCommon.h - the ten race-state classes of clRaceManager
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Evidence: the lift bodies (lift/<VA>.c), the type corpus entries
//           mkdx_cl_race_state_* (docs/validation/RE/types/full-1141/) and
//           docs/plans/re/race-flow.md / race-state.md.
//
// The state factory 0x00749870 switches on (id - 1), ids 1..10, and
// allocates one object per state. The vtable of each class is CONFIRMED by
// the type corpus; the class/id order is CONFIRMED by the factory's size
// arguments and its ctor calls.
//
// Layout comments (+0xNN) are byte offsets in the guest object.
// ---------------------------------------------------------------------------
#pragma once

#include "race_common.h"
#include "clRaceStateVSWait.h"

namespace mkdx {
class clRaceBlockView;

// Embedded camera-parameter block (0x1A8 bytes, initialised by 0x008314E0).
// Layout from the type corpus mkdx_camera_params_1a8 (CONFIRMED).
struct CameraParams {
    float position[3];             // +0x0000
    float target[3];               // +0x000C
    float up[3];                   // +0x0018
    float fov;                     // +0x0024
    float aspect;                  // +0x0028
    float nearPlane;               // +0x002C
    float farPlane;                // +0x0030
    float matrixWorld[16];         // +0x0034
    float matrixView[16];          // +0x0074
    float matrixProjection[16];    // +0x00B4
    float matrixViewProjection[16]; // +0x00F4
    float frustumPlanes[24];        // +0x0134
    uint8_t orthoProjection;       // +0x0194
    uint8_t pad_0195[3];            // +0x0195
    float orthoBounds[4];          // +0x0198
};

// ---------------------------------------------------------------------------
// clRaceStateEnd - vtable 0x009F42D4, factory case 8, no own fields.
// ---------------------------------------------------------------------------
class clRaceStateEnd : public mkdx::clRaceStateInterface {
public:
    clRaceStateEnd(clRaceManager *owner, int32_t id);   // inline, factory case 8
    void Init() override;                                // 0x0074FC70 (slot 1)
    void Leave() override;                               // 0x0074FCD0 (slot 2)
    void Update(float deltaTime) override;                // 0x006D2990 (slot 3, empty; outside batch)
};

// ---------------------------------------------------------------------------
// clRaceStateInitialize - vtable 0x009F430C, factory case 1.
// ---------------------------------------------------------------------------
class clRaceStateInitialize : public mkdx::clRaceStateInterface {
public:
    clRaceStateInitialize(clRaceManager *owner, int32_t id); // inline, factory case 1
    clRaceStateInitialize *Destroy(bool deleteThis);     // 0x00750590 (slot 0)
    void Init() override;                                // 0x00750610 (slot 1)
    void Leave() override;                               // 0x007506E0 (slot 2)
    void Update(float deltaTime) override;                // 0x00750870 (slot 3)

    void *ownedA;                      // +0x0010 released by Leave
    void *ownedB;                      // +0x0014 released by Leave
    clRaceStateInterface *subState;    // +0x0018 owned sub-state (type corpus: field_18)
};

// ---------------------------------------------------------------------------
// clRaceStateGoal - vtable 0x009F42EC, factory case 6. TimeUp shares the
// initialiser (L_00749994).
// ---------------------------------------------------------------------------
class clRaceStateGoal : public mkdx::clRaceStateInterface {
public:
    clRaceStateGoal(clRaceManager *owner, int32_t id);   // inline, factory case 6
    void Init() override;                                // 0x0074FD30 (slot 1)
    void Leave() override;                               // 0x00750190 (slot 2)
    void Update(float deltaTime) override;                // 0x00750200 (slot 3)
    void helper_007503A0();                              // 0x007503A0 (called by Init)

    float field_10;                    // +0x0010
    uint8_t flag_14;                   // +0x0014
    uint8_t pad_0015[0x3];              // +0x0015
    int32_t field_18;                  // +0x0018
};

// ---------------------------------------------------------------------------
// clRaceStateTimeUp - vtable 0x009F43B8, factory case 7 (Goal initialiser).
// ---------------------------------------------------------------------------
class clRaceStateTimeUp : public mkdx::clRaceStateInterface {
public:
    clRaceStateTimeUp(clRaceManager *owner, int32_t id); // inline, factory case 7
    void Init() override;                                // 0x007547B0 (slot 1)
    void Leave() override;                               // 0x00750190 (slot 2, shared with Goal)
    void Update(float deltaTime) override;                // 0x00754BB0 (slot 3)

    float field_10;                    // +0x0010
    uint8_t flag_14;                   // +0x0014
    uint8_t pad_0015[0x3];              // +0x0015
    int32_t field_18;                  // +0x0018
};

// ---------------------------------------------------------------------------
// clRaceStateStartCount - vtable 0x009F4388, factory case 4.
// ---------------------------------------------------------------------------
class clRaceStateStartCount : public mkdx::clRaceStateInterface {
public:
    clRaceStateStartCount(clRaceManager *owner, int32_t id); // inline, factory case 4
    void Init() override;                                // 0x007538E0 (slot 1)
    void Leave() override;                               // 0x00753AA0 (slot 2)
    void Update(float deltaTime) override;                // 0x00753AB0 (slot 3)

    union { uint32_t count; uint32_t m_count; };           // +0x0010  countdown value
    union { uint32_t countLow; uint32_t m_count_low; }; // +0x0014  lower clamp bound
    union { uint32_t countHigh; uint32_t m_count_high; }; // +0x0018  upper clamp bound
    clRaceBlockView *Block() { return static_cast<clRaceBlockView *>(raceBlock); }
    uint8_t flag_1C;                   // +0x001C
    uint8_t flag_24;                   // +0x0024
    union { uint8_t configByte; uint8_t config_byte; };                // +0x0025  copy of [0x00EB90A8]
    union { float timer; float m_timer; }; // +0x0028  seconds countdown
};

// ---------------------------------------------------------------------------
// clRaceStatePreStartDemo - vtable 0x009F4348, factory case 2, ctor 0x007520C0.
// ---------------------------------------------------------------------------
class clRaceStatePreStartDemo : public mkdx::clRaceStateInterface {
public:
    clRaceStatePreStartDemo(void *mem, clRaceManager *owner, int32_t id); // 0x007520C0
    void Leave() override;                               // 0x00752470 (slot 2)
    void Update(float deltaTime) override;                // 0x00752630 (slot 3)

    union { uint32_t index; uint32_t m_index; }; // +0x0010
    union { uint32_t state; uint32_t m_state; }; // +0x0014
    uint32_t field_18;                 // +0x0018
    void *field_1C;                    // +0x001C
    union { void *registeredObject; void *registered_object; }; // +0x0020
    union { void *registeredId; void *registered_id; };          // +0x0024
    void *callback;                    // +0x0028
    uint8_t enabled;                   // +0x002C
};

// ---------------------------------------------------------------------------
// clRaceStateLiveWait - vtable 0x009F4330, factory case 3, 0x410 bytes.
// ---------------------------------------------------------------------------
class clRaceStateLiveWait : public mkdx::clRaceStateInterface {
public:
    clRaceStateLiveWait(clRaceManager *owner, int32_t id); // 0x00750DE0 (this in ESI, owner in EAX, id in ECX)
    void Init() override;                                // 0x00750F20 (slot 1)
    void Leave() override;                               // 0x007510C0 (slot 2)
    void Update(float deltaTime) override;                // 0x00751140 (slot 3)
    uint8_t CheckStart();                                // 0x00751190
    void UpdateCamera();                                 // 0x00751270
    void UpdateCameraPose(float deltaTime);               // 0x00751880
    uint8_t AdvanceStartTimer(float deltaTime);           // 0x00751D40
    void PublishCameraParams();                          // 0x007BD000

    float field_010;                   // +0x0010
    uint8_t flag_14;                   // +0x0014
    CameraParams subobj_018;           // +0x0018
    CameraParams subobj_1C0;           // +0x01C0
    float field_368;                   // +0x0368
    float field_36C;                   // +0x036C
    float field_370;                   // +0x0370
    float field_374;                   // +0x0374
    float field_378;                   // +0x0378
    float field_37C;                   // +0x037C
    float field_380;                   // +0x0380
    float field_384;                   // +0x0384
    float field_388;                   // +0x0388
    float field_38C;                   // +0x038C
    float field_390;                   // +0x0390
    float field_394;                   // +0x0394
    float field_398;                   // +0x0398
    float field_39C;                   // +0x039C
    float field_3A0;                   // +0x03A0
    float field_3A4;                   // +0x03A4
    float field_3A8;                   // +0x03A8
    float field_3AC;                   // +0x03AC
    float field_3B0;                   // +0x03B0
    float field_3B4;                   // +0x03B4
    float field_3B8;                   // +0x03B8
    uint8_t flag_3BC;                  // +0x03BC  start-armed byte flag
    uint8_t flag_3BD;                  // +0x03BD  byte flag (camera pose)
    uint8_t flag_3BE;                  // +0x03BE  byte flag (camera pose)
    uint8_t flag_3BF;                  // +0x03BF  byte flag (camera pose)
    float field_3C0;                   // +0x03C0
    float field_3C4;                   // +0x03C4
    union { void * matrix_override_ptr; void * matrixOverride; };         // +0x03C8
    float field_3CC;                   // +0x03CC
    float field_3D0;                   // +0x03D0
    float field_3D4;                   // +0x03D4
    float field_3D8;                   // +0x03D8
    float field_3DC;                   // +0x03DC
    float field_3E0;                   // +0x03E0
    float field_3E4;                   // +0x03E4
    float field_3E8;                   // +0x03E8
    float field_3EC;                   // +0x03EC
    float field_3F0;                   // +0x03F0
    float field_3F4;                   // +0x03F4
    float field_3F8;                   // +0x03F8
    float field_3FC;                   // +0x03FC
    float field_400;                   // +0x0400
    float field_404;                   // +0x0404
    float field_408;                   // +0x0408
    uint8_t flag_40C;                  // +0x040C
};

// ---------------------------------------------------------------------------
// clRaceStateRace - vtable 0x009F4360, factory case 5, ctor 0x00752930.
// ---------------------------------------------------------------------------
class clRaceStateRace : public mkdx::clRaceStateInterface {
public:
    clRaceStateRace(clRaceManager *owner, int32_t id);   // 0x00752930 (this in EAX)
    void Init() override;                                // 0x00752980
    void Leave() override;                               // 0x00752B60 (slot 2)
    void Update(float deltaTime) override;                // 0x00752C10
    void Slot4() override;                               // 0x00753860

    union { int32_t followPlayer; int32_t follow_player; };              // +0x0010  racer index, -1 = none
    uint8_t goalReached;               // +0x0014
    union { int32_t lapIndex; int32_t lap_index; };                  // +0x0018
    union { float remainingTimeS; float remaining_time_s; };              // +0x001C
    union { uint8_t timeWarningLatched; uint8_t time_warning_latched; }; // +0x0020
};

// ---------------------------------------------------------------------------
// clRaceStateTestRun - vtable 0x009F43A0, factory case 10.
// ---------------------------------------------------------------------------
class clRaceStateTestRun : public mkdx::clRaceStateInterface {
public:
    clRaceStateTestRun(clRaceManager *owner, int32_t id); // inline, factory case 10
    clRaceStateTestRun *Destroy(bool deleteThis);        // slot 0 (0x007541A0 body, ret 4)
    void Init() override;                                // 0x007541F0 (slot 1)
    void Leave() override;                               // 0x007545F0 (slot 2)
    void Update(float deltaTime) override;                // 0x00754640

    union { uint32_t timerMs; uint32_t timer_ms; };                  // +0x0010
    union { uint32_t timerMin; uint32_t timer_min; };
    union { uint32_t timerMax; uint32_t timer_max; };                 // +0x0018
    union { uint8_t timerDirty; uint8_t timer_dirty; };
    union { uint32_t displayPacked; uint32_t display_packed; };
    union { uint32_t displayPrev; uint32_t display_prev; };
    union { uint32_t displayPrev2; uint32_t display_prev2; };
    union { uint32_t lastSync; uint32_t last_sync; };
    union { void * ownedObject; void * owned_object; };                 // +0x0030
};

// ---------------------------------------------------------------------------
// Factory 0x00749870: id in EAX, manager at [ebp+8], returns the new state
// object or null (allocation failure / unknown id).
// ---------------------------------------------------------------------------
clRaceStateInterface *CreateRaceState(int32_t stateId, clRaceManager *manager);

// Constructors reached by the factory that are not reconstructed in this
// slice (they live in other groups or other batches).
clRaceStateInterface *CreateRaceStatePreStartDemo(void *mem, clRaceManager *owner, int32_t id); // 0x007520C0
clRaceStateInterface *CreateRaceStateLiveWait(void *mem, clRaceManager *owner, int32_t id);     // 0x00750DE0
clRaceStateInterface *CreateRaceStateRace(void *mem, clRaceManager *owner, int32_t id);         // 0x00752930
clRaceStateInterface *CreateRaceStateVSWait(void *mem, clRaceManager *owner, int32_t id);       // 0x00754D40

// Helpers of the Initialize group (neutral names: the role is not proven).
void initialize_helper_00625EF0(void *scene);   // 0x00625EF0
void initialize_helper_006260C0(void *scene);   // 0x006260C0
uint8_t vs_gate_helper_007238F0();              // 0x007238F0  returns a byte; near VSObjectRelease (0x007238D0)
void initialize_helper_007492B0(void *self);    // 0x007492B0
// int vector (MSVC layout) kept in the player object at +0x588.
struct IntVector {
    int32_t *begin;                    // +0x00
    int32_t *end;                      // +0x04
    int32_t *capacity;                 // +0x08
};
void VectorReserve(IntVector *v, uint32_t n);   // 0x008915C0  MSVC vector reserve (vector in EAX, n in ECX)
extern clRaceManager *g_raceManager;   // 0x00EAEE80
extern void *g_playerData;             // 0x00EAEE5C  clPlayData_Player
extern void *g_raceGlobal94;           // 0x00EAEE94  object; +0x430 byte set to 1 (zero-initialised .data)
void race_rank_helper_00430370(void *rankObject); // 0x00430370

// Racer object fields used by the Initialize helpers.
struct clRacerGateView {
    uint8_t pad_0000[0xEC];
    uint32_t *bitmap;                  // +0x00EC
    uint32_t modulus;                  // +0x00F0
};
// Racer pointers embedded in clRacerList at +0x04 (8 entries, +0x04..+0x24).
struct clRacerListSlots {
    uint8_t pad_0000[0x04];
    void *racers[8];                   // +0x0004
};
// Race-scene task object reached through [g_raceGlobal84]+0x38.
struct clRaceSceneTaskEntry {
    uint8_t pad_0000[0x3C];
    void *field_3C;                    // +0x003C
    void *field_40;                    // +0x0040
};
struct clRaceSceneTasks {
    uint8_t pad_0000[0x2558];
    clRaceSceneTaskEntry *slotsA[5];    // +0x2558 (0x2558..0x2568)
    clRaceSceneTaskEntry *slotsB[5];    // +0x256C (0x256C..0x257C)
    uint8_t pad_2580[0xDE];
    uint8_t flag_265E;                 // +0x265E
};
// VS object released through [0x00EBBB78] (fields used by 0x007238F0).
struct clVSObjectView {
    uint8_t pad_0000[0x40];
    int32_t field_40;                  // +0x0040
    float field_48;                    // +0x0048
    uint8_t byte_54;                   // +0x0054
    uint8_t pad_0055[0x3];
    int32_t field_58;                  // +0x0058
};
extern const double kVSObjectScale;    // 0x00A17A20  value 420.0
void helper_005E5CB0(void *object);     // 0x005E5CB0
extern void *g_raceGlobalA38;           // 0x00EC2A38
extern int32_t g_mirrorFlag;           // 0x00EB8F8C  mirror flag (0 normal, 2 mirror)
extern void *g_raceGlobalEF44;         // 0x00EAEF44
extern const float kLiveWaitInitValue;  // 0x0098BE38  value 5.0
extern const float kBgmFadeArg;         // 0x0098BCBC  value 0.5
extern uint8_t g_autoKartMode;          // 0x00EB90A8  auto-kart / battle-style flag (race-flow.md §1.1)
extern void *g_raceGlobalA3C;           // 0x00EC2A3C
extern const float kStartTimerThreshold; // 0x00992264
extern const double kStartTimerLimit;  // 0x00A17AC0
void helper_008324F0(void *object);     // 0x008324F0
void helper_00672AD0(void *racer);      // 0x00672AD0
void helper_0065FEA0(void *racer, int32_t one); // 0x0065FEA0
uint8_t helper_00495160(void *object);  // 0x00495160
void helper_007164D0();                // 0x007164D0
void race_end_helper_0074AE70();        // 0x0074AE70
int32_t helper_008F1230();             // 0x008F1230
void helper_00830E90(void *message, int32_t code, int32_t eaxArg); // 0x00830E90
void helper_006CF590(void *object, int32_t code);  // 0x006CF590
void helper_006CE820(void *object, float value);   // 0x006CE820
float helper_0040FA40();               // 0x0040FA40 (x87 result)
void *live_wait_copy_entries_00412150(void *dst, const void *src, const void *end); // 0x00412150 (returns the final dst in EAX)
void live_wait_arm_334_007164D0(void **racerSlot); // 0x007164D0
void live_wait_arm_338_007164F0(void **racerSlot); // 0x007164F0
void helper_00832450(float *out, float *a);        // 0x00832450

// Racer object fields used by the LiveWait helpers.
struct clRacerItemView {
    uint8_t pad_0000[0xC40];
    void *itemObject;                  // +0x0C40
};
// One 0x1C-byte entry copied by 0x00412150.
struct RaceEntry1C {
    uint32_t field_00;                 // +0x00
    uint32_t field_04;                 // +0x04
    uint32_t field_08;                 // +0x08
    uint32_t field_0C;                 // +0x0C
    float field_10;                    // +0x10
    uint32_t field_14;                 // +0x14
    uint8_t field_18;                  // +0x18
};
void CameraParamsInit(CameraParams *params); // 0x008314E0

// 0x74-byte object held by [0x00EAEF44], created by clRaceStateLiveWait::Init.
// The vtable is 0x009F4324; +0x18 is not written by the creator.
struct clLiveWaitSubBlock {
    void *vtable;                      // +0x00
    uint32_t field_04;                 // +0x04
    uint32_t field_08;                 // +0x08
    uint32_t field_0C;                 // +0x0C
    uint32_t field_10;                 // +0x10
    uint32_t field_14;                 // +0x14
    uint32_t field_18;                 // +0x18 (not initialised)
    uint32_t field_1C;                 // +0x1C
    float field_20;                    // +0x20
    float field_24;                    // +0x24
    float field_28;                    // +0x28
    float field_2C;                    // +0x2C
    float field_30;                    // +0x30
    float field_34;                    // +0x34
};
void helper_004888A0(void *arg0, int32_t eaxArg, int32_t ecxArg); // 0x004888A0 (stack arg [0xEC2A38]; eax [0xEB8FA4]; ecx [0xEB8F8C])
uint8_t race_state_helper_00750B30(void *self, int32_t one); // 0x00750B30 (role not decoded)

// QR/profile one-shot flag read by clRaceStateInitialize::Init/Update.
extern uint8_t g_qrProfileFlag;         // 0x00EB8FD8
// Globals read by clRaceStateInitialize::Update.
extern void *g_loaderCell;              // 0x00EAEE68  cell -> loader task (deref, then 0x00690760)
extern void *g_itemManager;             // 0x00EAEE9C  item manager (+0x5C9 byte gate)
extern void *g_raceGlobal84;            // 0x00EAEE84  object; +0x38 -> object with +0x265C byte
extern void *g_raceGlobalB4;            // 0x00EAEEB4  object; +0x20 compared with 2
extern void *g_demoCancelBlock;         // 0x00EAF4BC  demo cancel block (race-flow.md §1.1)

// Extended view of clRacerList: the race-state code reads the racer count at
// +0x78 (clRacerList in race_common.h only names the vtable slots).
struct clRacerListTail {
    uint8_t pad_0000[0x78];
    int32_t count;                      // +0x0078
};

// Extended view of the racer object touched by the race-state code.
struct clRaceRacerEx {
    uint8_t pad_0000[0x333];
    uint8_t flag_333;                   // +0x0333
    uint8_t flag_334;                   // +0x0334
    uint8_t flag_335;                   // +0x0335
    uint8_t flag_336;                   // +0x0336
    uint8_t flag_337;                   // +0x0337
    uint8_t flag_338;                   // +0x0338
    uint8_t flag_339;                   // +0x0339
    uint8_t flag_33A;                   // +0x033A
    uint8_t flag_33B;                   // +0x033B
    uint8_t flag_33C;                   // +0x033C
    uint8_t pad_033D[0xB];
    uint8_t gateByte_348;               // +0x0348
    uint8_t pad_0349[0x34];
    uint8_t flag_37D;                   // +0x037D
};

// Helpers outside this group (VA in the comment).
uint8_t race_state_helper_0072D870(void *receiver);     // 0x0072D870
void race_state_helper_0064E950(void *racer);           // 0x0064E950
void race_state_helper_0064E650(void *racer);           // 0x0064E650
uint8_t race_state_helper_00690760(void *task);         // 0x00690760
uint8_t race_state_helper_006F7880(void *object);       // 0x006F7880
void race_state_helper_00606B20(void *self, float a, float b); // 0x00606B20

// ---------------------------------------------------------------------------
// Math helpers reconstructed in the B01-math batch (names match its header).
// ---------------------------------------------------------------------------
struct Vec3f;   // B01-math vec3.h: 3 floats
struct Mat4;    // B01-math math.h: 16 floats, row-major
void SubVec3(Vec3f *out, const Vec3f *a, const Vec3f *b);   // 0x00410140
void ScaleVec3(Vec3f *out, const Vec3f *v, float s);        // 0x0040F960
void AddVec3(Vec3f *out, const Vec3f *a, const Vec3f *b);   // 0x0040F9C0
float SqrtF(float f);                                      // 0x00410120
float SqrtImpl(float x);                                   // 0x008F1C06 IAT thunk (_CIsqrt)
float Atan2Impl(float y, float x);                          // 0x008F1BDC IAT thunk (_CIatan2)
int32_t FloatToInt(float f);                               // 0x008F1A20
void Mat4Mul(Mat4 *out, const Mat4 *a, const Mat4 *b);      // 0x004188E0
void Mat4MulInPlace(float *a, float *b);                   // 0x005E3EB0
void Mat4MulVec4(Vec3f *out, const Mat4 *m, const Vec3f *v); // 0x00837CA0
float Mat4RotY(Mat4 *out, float angle);                     // 0x00838050
void Mat4Identity(Mat4 *out);                               // 0x0041D9C0
void TransformVec3(Vec3f *out, const Vec3f *src, const float *matrix); // 0x00837BC0

// Float/double constants read from the image (values confirmed with pe.py).
extern const float kHalf;              // 0x0098BCBC  0.5f
extern const float kOffsetZ;           // 0x00A17BB0  7.0f
extern const float kMinusOne;          // 0x00992668  -1.0f
extern const float kHeight;            // 0x00A17A90  35.0f
extern const double kSpan;             // 0x00A18390  27.5
extern const double kFrameRate;        // 0x00A17738  60.0
extern const double kHalfDouble;       // 0x00A177D8  0.5
extern const double kMinusOneDouble;   // 0x00A17868  -1.0
extern const double kProjectionScale;  // 0x00A18388  6.4851760864257812

// ---------------------------------------------------------------------------
// Camera-path helpers (clRaceStateLiveWait camera path)
// ---------------------------------------------------------------------------
void CameraEffectStateCopy(void *dst, const void *camera);  // 0x00405160
void AppCameraManagerUpdate(void *loader);                  // 0x008324F0
extern int32_t g_cameraMode;                                // 0x00EB8F98 camera/view mode (LIKELY: only compared with 2)
void CameraParamLerp(void *out, const void *params, float t); // 0x0061F490
void TransformVec3Wrapper(Vec3f *out, const Vec3f *src, const float *matrix); // 0x00849D50
void SecurityCheckCookie(uint32_t value);                    // 0x008C68A1
extern uint32_t g_gsCookie;                                  // 0x00A57ABC __security_cookie

// 0x00EAF4B0 - attract/demo loader that owns the camera selections. It is
// also an app-camera manager; only the fields the race-state camera path
// touches are named. +0xEEC = active selection id, +0xEE8 = the pending
// camera pointer, +0x9F0/+0xB98/+0xD40 = the three selectable cameras.
struct AppCameraLoaderView {
    uint8_t pad_0000[0x9F0];
    uint8_t camera_9F0[0x1A8];           // +0x09F0
    uint8_t camera_B98[0x1A8];           // +0x0B98
    uint8_t camera_D40[0x1A8];           // +0x0D40
    void *pendingCamera;                // +0x0EE8
    uint32_t field_EEC;                 // +0x0EEC
    float field_EF0;                   // +0x0EF0
    uint32_t field_EF4;                 // +0x0EF4
    uint32_t field_EF8;                 // +0x0EF8
    uint32_t field_EFC;                 // +0x0EFC
    uint8_t field_F00;                  // +0x0F00
};

// Nested camera object chain: scene+0xD0 -> +0x04 -> +0x08 -> +0x108.
struct CameraChainNode {
    uint8_t pad_0000[0x04];
    void *field_04;                     // +0x04
    void *field_08;                     // +0x08
    uint8_t pad_000C[0xFC];
    void *field_108;                    // +0x0108
};
// The matrix palette reached through scene+0xD0->+0x04->+0x08.
struct CameraMatrixPalette {
    uint8_t pad_0000[0xC4];
    float matrix_C4[16];                // +0x00C4
    uint8_t pad_0104[0x514];             // +0x0104
    float vec_618[3];                   // +0x0618
};
// clRaceSceneCameraView full view used by the camera update.
struct clRaceSceneCamFull {
    uint8_t pad_0000[0xD0];
    CameraChainNode *node_D0;           // +0x00D0
    uint8_t pad_00D4[0xB68];
    int32_t field_C3C;                  // +0x0C3C
};
// Racer-list vtable slot 8 returns the race scene used by the camera path.
struct clRacerListVtbl {
    void *slots[16];
};

} // namespace mkdx
