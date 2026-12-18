// ---------------------------------------------------------------------------
// clProductCamera.h - the .canm product camera animation player.
//
// RTTI clProductCamera, vtable 0x009BC5BC, 21 slots, size 0x208. Layout from
// the type corpus (CONFIRMED): base clDemoCameraBase (which is an empty
// marker on top of clAppCameraBase, 0x1B0 bytes), derived state at +0x1B0.
// The camera owns a 0x38-byte animation track object (+0x1B8, vtable
// 0x009BC5B4 - the class right before clProductCamera in vtable order, name
// LIKELY).
// ---------------------------------------------------------------------------
#pragma once

#include "clAppCameraBase.h"

namespace mkdx {

// Debug text state used by slot 3 (0x00620010).
extern GuestPtr g_debugTextTarget;                              // 0x00EAF4A4
extern int (*g_formatText)(char *, unsigned, const char *, ...);// 0x009434C4

// The application camera output singleton the update writes its composed
// transform into (role LIKELY: it is the object the camera publishes to).
struct CameraWork {
    u8 pad_0000[0x1A8];                    // +0x0000
    f32 field_1a8;                        // +0x01A8
    f32 field_1ac;                        // +0x01AC
    f32 field_1b0;                        // +0x01B0
    f32 field_1b4;                        // +0x01B4
    f32 field_1b8;                        // +0x01B8
    f32 field_1bc;                        // +0x01BC
    f32 field_1c0;                        // +0x01C0
    f32 field_1c4;                        // +0x01C4
    f32 field_1c8;                        // +0x01C8
    f32 field_1cc;                        // +0x01CC
};
extern CameraWork *g_cameraWork;           // 0x00EAF4B0

// Float constants read by the track code (values are data in the image).
extern const f64 g_frameRoundConstant;     // 0x00A17738
extern const f64 g_frameEpsilon;           // 0x00A177D8
extern const f64 g_matrixScale;            // 0x00A17908
extern f32 g_variantScale;                 // 0x00992668

class clProductCamData;

// Out-of-batch helpers (declared per call shape, see externals.tsv).
void clAppCameraBaseCtor(clAppCameraBase *self);          // 0x00405030
void ReleaseProductCamData(clProductCamData *track);       // 0x00620170
int TrackEvaluate(clProductCamData *track);                // 0x0061F520
int TimeToInt(f32 value);                                  // 0x008F1A20
void TrackSetup(Mat4 *out, clProductCamData *track, int frame); // 0x0061F490
void MatrixScale(Mat4 *m, f32 scale);                      // 0x008380C0
Vec3 *MatrixRowA(Mat4 *m, int index);                      // 0x00837340
Vec3 *MatrixRowB(Mat4 *m, const Vec3 *in);                 // 0x00849D50
Vec3 *MatrixFromRows(Mat4 *m, const Vec3 *v);              // 0x00837CA0
void MatrixMultiply(Mat4 *dst, const f32 *a, const f32 *b); // 0x00838440
void DrawDebugText(int x, int y, const char *text, int arg, const f32 *color); // 0x00849910

// The demo camera layer contributes no own storage: clProductCamera's own
// state starts at +0x1B0 (type corpus).
class clDemoCameraBase : public clAppCameraBase {
public:
};

// The 0x38-byte animation track owned by clProductCamera at +0x1B8
// (vtable 0x009BC5B4). Field names follow the access shape only.
class clProductCamData {
public:
    virtual void Release(bool deleting);     // slot 0 (0x00620170)
    virtual void SetArgument(void *arg);      // slot 1 (indirect in 0x006200E0)

    void *argument_04;                       // +0x04
    u32 field_08;                            // +0x08
    u32 field_0c;                            // +0x0C
    u32 field_10;                            // +0x10
    u32 field_14;                            // +0x14
    u32 field_18;                            // +0x18
    u32 field_1c;                            // +0x1C (checked non-zero by Update)
    f32 field_20;                            // +0x20
    f32 field_24;                            // +0x24
    f32 field_28;                            // +0x28
    f32 field_2c;                            // +0x2C
    f32 field_30;                            // +0x30
    f32 field_34;                            // +0x34
};

class clProductCamera : public clDemoCameraBase {
public:
    clProductCamera();                       // 0x0061FA10 (this in ESI)
    // 0x0061FB70 - construct into memory supplied on the stack (this at
    // [ebp+8], track argument at [ebp+0xC]); returns the object.
    static clProductCamera *Construct(clProductCamera *self, int trackArg);

    void *Release(bool deleteThis);          // slot 0 (0x0061FB10)
    void DebugText();                        // slot 3 (0x00620010)
    void SetTrack(clProductCamData *track);   // slot 4 (0x006200E0)
    void ClearPlaybackFlags();               // slot 5 (0x0061C5F0)
    void FreezeTime();                       // slot 6 (0x0061C610)
    void PauseUpdate();                      // slot 7 (0x0061C620)
    u8 GetTimeFrozen();                      // slot 8 (0x0061C630)
    u8 GetUpdateDisabled();                  // slot 9 (0x0061C640)
    void RestartPlayback();                  // slot 10 (0x0061C650)
    void SetLoop(bool enabled);              // slot 11 (0x0061C660)
    u8 GetLoop();                            // slot 12 (0x0061C670)
    u8 GetTrackFinished();                   // slot 13 (0x0061C680)
    int GetTrackFrame();                     // slot 15 (0x0061F9C0)
    void SetTime(f32 t);                     // slot 16 (0x0061C690)
    f32 GetTime();                           // slot 17 (0x0061C6A0)
    void SetUnknown1BC(u32 value);           // slot 20 (0x0061FA00)

    void Update(f32 dt);                     // 0x0061FCC0 (corpus: per-frame update)
    void NoOp();                             // 0x0065E0E0 (empty, ret 0xC)

    f32 time;                                // +0x1B0 current track time (s)
    u32 flags_1b4;                           // +0x1B4 dword view of the four bytes below
    u8 time_frozen;                          // +0x1B4 non-zero blocks the time advance
    u8 update_disabled;                      // +0x1B5 non-zero skips the whole update
    u8 loop_enabled;                         // +0x1B6 skips the end-of-track clamp
    u8 track_finished;                       // +0x1B7 set when time reached the track end
    clProductCamData *track;                 // +0x1B8 owned track object or null
    u32 unknown_1bc;                         // +0x1BC written by slot 20 only
    f32 matrix[0x10];                        // +0x1C0 4x4 matrix, identity in the ctors
    f32 playback_rate;                       // +0x200 multiplied by dt in Update
    u8 variant_flag;                         // +0x204 selects the constant at 0x00992668
    u8 reserved_0205[3];                     // +0x205
};

// 0x00849D70 - transform helper of the product camera unit: forwards `this`
// in ECX and the one argument in EDX to 0x00837CA0.
Vec3 *Helper_00849D70(Mat4 *self, Vec3 *arg);

} // namespace mkdx
