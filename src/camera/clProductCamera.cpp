// ---------------------------------------------------------------------------
// clProductCamera.cpp - .canm product camera animation player.
//
// The camera owns a 0x38-byte track object at +0x1B8. The per-frame update
// advances the play time, evaluates the track and composes the resulting
// matrix into the application camera output singleton [0x00EAF4B0].
//
// ABI note: the Namco/xelib code is not MSVC thiscall. Constructors take the
// object from the stack or from ESI, and the small slots take `this` in ECX
// (recorded per function in @this).
// ---------------------------------------------------------------------------
#include "mkdx/camera/clProductCamera.h"
namespace mkdx {
// 0x0061C5F0 - vtable slot 5: clear the frozen/disabled/track-finished flags.
// @lift 0061C5F0
// @this ecx
// @class clProductCamera
// @branches 0
// @indirect 0
void clProductCamera::ClearPlaybackFlags()
{
    *(u16 *)&time_frozen = 0;              // +0x1B4 (a word store: both flag bytes)
    track_finished = 0;                   // +0x1B7
}
// 0x0061C610 - vtable slot 6: freeze the play time.
// @lift 0061C610
// @this ecx
// @class clProductCamera
// @branches 0
// @indirect 0
void clProductCamera::FreezeTime()
{
    time_frozen = 1;                      // +0x1B4
}
// 0x0061C620 - vtable slot 7: disable the update and rewind the time.
// @lift 0061C620
// @this ecx
// @class clProductCamera
// @branches 0
// @indirect 0
void clProductCamera::PauseUpdate()
{
    update_disabled = 1;                  // +0x1B5
    time = 0.0f;                          // +0x1B0
}
// 0x0061C630 - vtable slot 8.
// @lift 0061C630
// @this ecx
// @class clProductCamera
// @branches 0
// @indirect 0
u8 clProductCamera::GetTimeFrozen()
{
    return time_frozen;                   // +0x1B4
}
// 0x0061C640 - vtable slot 9.
// @lift 0061C640
// @this ecx
// @class clProductCamera
// @branches 0
// @indirect 0
u8 clProductCamera::GetUpdateDisabled()
{
    return update_disabled;               // +0x1B5
}
// 0x0061C650 - vtable slot 10: rewind and tail-call slot 5 through the
// vtable ([vtable+0x14]).
// @lift 0061C650
// @this ecx
// @class clProductCamera
// @branches 0
// @indirect 0
// @extra 0x1B0 (the lift touches [ecx+0x1B0] through c->ecx directly, without a local register copy)
void clProductCamera::RestartPlayback()
{
    time = 0.0f;                          // +0x1B0
    void (clProductCamera::*slot5)() = &clProductCamera::ClearPlaybackFlags;
    (this->*slot5)();                     // indirect tail jump through [vtable+0x14]
}
// 0x0061C660 - vtable slot 11: setter for the loop flag (byte argument).
// @lift 0061C660
// @this ecx
// @class clProductCamera
// @branches 0
// @indirect 0
void clProductCamera::SetLoop(bool enabled)
{
    loop_enabled = enabled ? 1 : 0;       // +0x1B6
}
// 0x0061C670 - vtable slot 12.
// @lift 0061C670
// @this ecx
// @class clProductCamera
// @branches 0
// @indirect 0
u8 clProductCamera::GetLoop()
{
    return loop_enabled;                  // +0x1B6
}
// 0x0061C680 - vtable slot 13.
// @lift 0061C680
// @this ecx
// @class clProductCamera
// @branches 0
// @indirect 0
u8 clProductCamera::GetTrackFinished()
{
    return track_finished;                // +0x1B7
}
// 0x0061C690 - vtable slot 16: setter for the play time (float argument).
// @lift 0061C690
// @this ecx
// @class clProductCamera
// @branches 0
// @indirect 0
void clProductCamera::SetTime(f32 t)
{
    time = t;                             // +0x1B0
}
// 0x0061C6A0 - vtable slot 17: getter for the play time (returned in st(0)).
// @lift 0061C6A0
// @this ecx
// @class clProductCamera
// @branches 0
// @indirect 0
f32 clProductCamera::GetTime()
{
    return time;                          // +0x1B0
}
// 0x0061FA00 - vtable slot 20: store the opaque argument at +0x1BC.
// @lift 0061FA00
// @this ecx
// @class clProductCamera
// @branches 0
// @indirect 0
void clProductCamera::SetUnknown1BC(u32 value)
{
    unknown_1bc = value;                  // +0x1BC
}
// 0x0061FA10 - constructor. Runs the base constructor, installs the vtable
// and initialises the track state; the 4x4 matrix at +0x1C0 becomes identity.
// @lift 0061FA10
// @this esi
// @class clProductCamera
// @branches 0
// @indirect 0
// @delegated 0x1C4..0x1FC (element-wise matrix stores; the header models the matrix as one array)
clProductCamera::clProductCamera()
{
    clAppCameraBaseCtor(this);            // 0x00405030
    time = 0.0f;                          // +0x1B0
    flags_1b4 = 0x101;                    // +0x1B4: frozen=1, disabled=1, loop=0, finished=0
    track = 0;                            // +0x1B8
    unknown_1bc = 0;                      // +0x1BC
    for (int i = 0; i < 0x10; ++i)
        matrix[i] = 0.0f;                 // +0x1C0
    matrix[0] = matrix[5] = matrix[10] = matrix[15] = 1.0f;
    playback_rate = 1.0f;                 // +0x200
    variant_flag = 0;                    // +0x204
}
// 0x0061FB70 - constructor variant: the object and the track argument come on
// the stack ([ebp+8], [ebp+0xC]); returns the object in EAX. Same field
// initialisation as 0x0061FA10 followed by SetTrack.
// @lift 0061FB70
// @this esi
// @class clProductCamera
// @branches 0
// @indirect 0
// @delegated 0x1C4..0x1FC (element-wise matrix stores; the header models the matrix as one array)
clProductCamera *clProductCamera::Construct(clProductCamera *self, int trackArg)
{
    clAppCameraBaseCtor(self);            // 0x00405030
    self->time = 0.0f;                    // +0x1B0
    self->flags_1b4 = 0x101;             // +0x1B4
    self->track = 0;                     // +0x1B8
    self->unknown_1bc = 0;               // +0x1BC
    for (int i = 0; i < 0x10; ++i)
        self->matrix[i] = 0.0f;           // +0x1C0
    self->matrix[0] = self->matrix[5] = self->matrix[10] = self->matrix[15] = 1.0f;
    self->playback_rate = 1.0f;           // +0x200
    self->variant_flag = 0;              // +0x204
    self->SetTrack((clProductCamData *)trackArg); // 0x006200E0
    return self;
}
// 0x0061FB10 - MSVC scalar deleting destructor (vtable slot 0). Releases the
// owned track, restores the base vtable, unlinks from the application camera
// registry and optionally frees the object.
// @lift 0061FB10
// @this edi
// @class clProductCamera
// @branches 3
// @indirect 1
void *clProductCamera::Release(bool deleteThis)
{
    // vtable 0x009BC5BC then base vtable 0x0099C894 (implicit in C++)
    if (track) {                          // +0x1B8
        ReleaseProductCamData(track);     // 0x00620170
        track = 0;                        // +0x1B8
    }
    if (g_appCameraRegistry)              // 0x00EAD0B4
        UpdateCameraRegistry(this);       // 0x00405600
    if (deleteThis & 1) {
        --g_liveBlockCount;               // 0x00EAF02C
        g_free(this);                     // 0x00943480
    }
    return this;
}
// 0x0061F9C0 - vtable slot 15: convert the track's frame count (+0x04) to a
// frame value through the rounding helper. Returns 0 when there is no track
// or the count is not positive.
// @lift 0061F9C0
// @this ecx
// @class clProductCamera
// @branches 2
// @indirect 0
int clProductCamera::GetTrackFrame()
{
    if (!track)                           // +0x1B8
        return 0;
    int count = (int)(uintptr_t)track->argument_04; // track +0x04
    if (count <= 0)
        return 0;
    // (count / k) * k, then the float->int helper; the original passes the
    // value on the x87 stack and returns the helper's EAX.
    f64 rounded = (f64)count / g_frameRoundConstant;
    return TimeToInt((f32)(rounded * g_frameRoundConstant)); // 0x008F1A20
}
// 0x00620010 - vtable slot 3: format the play time into a text buffer and
// submit it to the debug text renderer at (0x32, 0xFA) with a white colour.
// Only runs when the debug text target exists.
// @lift 00620010
// @this edi
// @class clProductCamera
// @branches 1
// @indirect 1
void clProductCamera::DebugText()
{
    char text[0x100];
    text[0] = 0;
    Memset(&text[1], 0, 0xFF);             // 0x008C6F7E
    if (!g_debugTextTarget)                // 0x00EAF4A4
        return;
    g_formatText(text, 0x100, (const char *)0x009BC5A0, time); // [0x009434C4]
    f32 white[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    DrawDebugText(0x32, 0xFA, text, 0, white); // 0x00849910 (x in ECX, y in EDX)
}
// 0x006200E0 - vtable slot 4: replace the track. Releases the previous one,
// allocates a fresh 0x38-byte track, hands it the argument and re-runs slot 7.
// @lift 006200E0
// @this edi
// @class clProductCamera
// @branches 2
// @indirect 2
void clProductCamera::SetTrack(clProductCamData *newTrack)
{
    time = 0.0f;                          // +0x1B0
    if (track) {                          // +0x1B8
        ReleaseProductCamData(track);     // 0x00620170
        track = 0;                        // +0x1B8
    }
    clProductCamData *t = (clProductCamData *)OperatorNew(0x38); // 0x00830CA0
    if (t) {
        // track constructor: vtable 0x009BC5B4, fields zeroed
        t->argument_04 = 0;               // track +0x04
        t->field_08 = 0;
        t->field_0c = 0;
        t->field_10 = 0;
        t->field_14 = 0;
        t->field_1c = 0;
        t->field_20 = t->field_24 = t->field_28 = t->field_2c = 0.0f;
        t->field_30 = t->field_34 = 0.0f;
    } else {
        t = 0;
    }
    track = t;                            // +0x1B8
    track->SetArgument(newTrack);        // track vtable slot 1
    void (clProductCamera::*slot7)() = &clProductCamera::PauseUpdate;
    (this->*slot7)();                    // this vtable slot 7 (0x0061C620)
}
// 0x0061FCC0 - per-frame update. The type corpus records that it advances
// the play time by dt*playback_rate, clamps it against the track end and
// composes the output camera matrix.
//
// The time advance and the early-out guards below are direct readings of the
// lift. The exact x87 wrap loop at 0x0061FDA6 and the matrix dataflow after
// 0x0061FDC1 are only structural: the helper calls are in lift order and the
// matrix temporaries are named by their role, not proven.
// @lift 0061FCC0
// @this esi
// @class clProductCamera
// @branches 14
// @indirect 0
void clProductCamera::Update(f32 dt)
{
    if (!track)                           // +0x1B8
        return;
    if (update_disabled)                  // +0x1B5
        return;
    if (!track->field_1c)                  // track +0x1C
        return;
    if (!g_cameraWork)                     // 0x00EAF4B0
        return;

    // Track end value and the "reached the end" flag.
    int trackEnd = TrackEvaluate(track);  // 0x0061F520
    if (!loop_enabled) {                  // +0x1B6
        track_finished = (TimeToInt(time) == trackEnd) ? 1 : 0; // +0x1B7, 0x008F1A20
    } else {
        track_finished = 0;               // +0x1B7
    }

    // Advance the play time (skipped when frozen), then wrap/clamp it.
    if (!time_frozen) {                   // +0x1B4
        time = time + playback_rate * dt; // +0x1B0, +0x200
        f32 endTime = (f32)trackEnd;
        f32 pos = time;
        if (!(endTime != endTime)) {       // ordered compare (the jp guard)
            if (loop_enabled) {           // +0x1B6
                // x87 wrap loop 0x0061FDA6: while the position sits exactly
                // on the end value, subtract one span. NOTE: the span operand
                // comes from the x87 stack and is not established.
                f32 span = endTime;
                while (pos == endTime)
                    pos = pos - span;
                time = pos;               // +0x1B0
            } else {
                // the lift stores st(0) - the end value - unconditionally at
                // 0x0061FDB5, i.e. a clamp.
                time = endTime;           // +0x1B0
            }
        }
    }

    // Evaluate the track at time+epsilon and compose the output camera.
    int frame = TimeToInt(time + g_frameEpsilon); // 0x008F1A20, double 0x00A177D8
    Mat4 trackMat;
    TrackSetup(&trackMat, track, frame);   // 0x0061F490

    f32 scale = 1.0f;
    if (variant_flag)                     // +0x204
        scale = g_variantScale;           // 0x00992668

    f32 length = scale * g_matrixScale;    // double 0x00A17908
    MatrixScale(&trackMat, length);        // 0x008380C0 (float argument on the stack)

    Vec3 scratchVec;
    Vec3 t0 = *Helper_00849D70(&trackMat, &scratchVec); // 0x00849D70
    MatrixMultiply(&trackMat, &t0.x, &scratchVec.x);    // 0x00838440

    Vec3 rowA = *MatrixRowA(&trackMat, 0);  // 0x00837340
    Vec3 rows = *MatrixFromRows(&trackMat, &rowA); // 0x00837CA0
    Vec3 rowB0 = *MatrixRowB(&trackMat, &rows);  // 0x00849D50
    Vec3 rowB1 = *MatrixRowB(&trackMat, &rowB0); // 0x00849D50
    Vec3 rowC = *Helper_00849D70(&trackMat, &rowB1); // 0x00849D70

    // Copy 0x10 dwords (rep movsd) of the composed transform, then publish
    // the result to the camera output singleton.
    f32 composed[0x10];
    for (int i = 0; i < 0x10; ++i)
        composed[i] = trackMat.m[i];       // rep movsd (inline in the lift)

    g_cameraWork->field_1a8 = rowA.x;      // 0x00EAF4B0 +0x1A8
    g_cameraWork->field_1ac = rowA.y;      // +0x1AC
    g_cameraWork->field_1b0 = rowA.z;      // +0x1B0
    g_cameraWork->field_1b4 = rowB0.x;     // +0x1B4
    g_cameraWork->field_1b8 = rowB0.y;     // +0x1B8
    g_cameraWork->field_1bc = rowB1.x;     // +0x1BC
    g_cameraWork->field_1c0 = rowC.x;      // +0x1C0
    g_cameraWork->field_1c4 = rowC.y;      // +0x1C4
    g_cameraWork->field_1c8 = rowC.z;      // +0x1C8
    if (scale == 0.0f)
        g_cameraWork->field_1cc = scale * g_matrixScale; // +0x1CC
    (void)composed;
}
// 0x0065E0E0 - empty body, ret 0xC (three stack arguments).
// @lift 0065E0E0
// @class clProductCamera
// @branches 0
// @indirect 0
void clProductCamera::NoOp()
{
}
// 0x00849D70 - small transform helper: forwards `this` in ECX and the one
// argument in EDX to 0x00837CA0 and returns its result.
// @lift 00849D70
// @this ecx
// @class clProductCamera
// @branches 0
// @indirect 0
Vec3 *Helper_00849D70(Mat4 *self, Vec3 *arg)
{
    (void)self;
    return MatrixFromRows((Mat4 *)arg, 0); // 0x00837CA0 (this in ECX, arg in EDX)
}
}
