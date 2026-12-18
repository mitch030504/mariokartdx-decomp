// ---------------------------------------------------------------------------
// math_cont_e.cpp - continuation of the math group, part E
//
// Two owner-class updates. The call sequence and the matrix flow are kept;
// where an x87 intermediate has no decidable source form the block carries a
// NOTE and the value stays a named local.
// ---------------------------------------------------------------------------
#include "mkdx/math/math_cont_e.h"
#include "mkdx/math/math.h"
namespace mkdx {
// External helpers (VA in the comment).
void Mat4Mul(float *out, const float *a, const float *b);   // 0x004188E0
void Mat4MulInPlace(float *a, float *b);                    // 0x005E3EB0
float Mat4RotX(Mat4 *out, float angle);                     // 0x00837FE0
float Mat4RotY(Mat4 *out, float angle);                     // 0x00838050
float Mat4RotZ(Mat4 *out, float angle);                     // 0x008380C0
void Fn41D9C0();                                           // 0x0041D9C0
void Fn837920(float *out, float a, float b, float c);       // 0x00837920
void Fn8386E0(float *out, const void *constant, uint32_t id,
              const float *scale);                         // 0x008386E0
void Fn649530(void *record, int32_t value, float *out);     // 0x00649530
void *Fn658EB0(void *owner);                                // 0x00658EB0
void Fn838840(const float *v, const void *constant, uint32_t id); // 0x00838840
void ScaleVec3(Vec3f *out, const Vec3f *v, float s);        // 0x0040F960
void AddVec3(Vec3f *out, const Vec3f *a, const Vec3f *b);   // 0x0040F9C0
void Vec3NormalizeInPlace(Vec3f *v);                        // 0x0040FA40
void Vec3CrossOut(Vec3f *out, const Vec3f *a, const Vec3f *b); // 0x004122B0
Vec3f *ScaleVec3InPlace(Vec3f *v, float s);                 // 0x00433D20
Vec3f *Vec3NegateOut(Vec3f *out, const Vec3f *v);           // 0x0061EE60
void SecurityCheckCookie(uint32_t cookie);                 // 0x008C68A1
extern uint32_t g_gsCookie;                                // 0x00A57ABC
// PE .rdata constants (values not dumped here).
extern const float kSpriteConst9D94D8;   // 0x009D94D8
extern const double kAngleStepD;         // 0x00A17740
extern const double kAngleScaleD;        // 0x00A18100
extern const double kHeightOffsetD;      // 0x00A179A0
extern const float kRaceConst9EF82C;     // 0x009EF82C
extern const float kBlendScaleF;         // 0x00A8F298
extern const float kOneF;                // 0x00A180F8
extern const float kZeroF;               // 0x00A180EC
extern const double kHalfStepD;          // 0x00A180F0
// ===========================================================================
// 0x0069BAF0 - event/sprite transform update
//
// Composes the object's rotation matrix (a pi-flip about X scaled by +0x5C,
// then the X/Y/Z angles), feeds it to the renderer at 0x008386E0, and copies
// the final matrix into the two transform slots at +0x3D8/+0x3E0 (+0x14).
// The optional sub-block at +0x3E4 dispatches through the object's vtable
// slot 0x48 and rebuilds the matrix through 0x0041D9C0/0x00837920.
// @lift 0069BAF0
// @this ebx
// @class EventSpriteObject
// @branches 5
// @indirect 1
// ===========================================================================
void EventSpriteUpdate0069BAF0(EventSpriteObject *self)
{
    float view[16];
    float local[16];
    for (int i = 0; i < 16; ++i) {
        view[i] = 0.0f;
        local[i] = 0.0f;
    }
    view[0] = view[5] = view[10] = view[15] = 1.0f;
    local[0] = local[5] = local[10] = local[15] = 1.0f;
    local[0] = -self->value5C;              // +0x5C
    local[5] = self->value5C;               // +0x5C
    local[10] = self->value5C;              // +0x5C
    Mat4MulInPlace(local, view);            // 0x005E3EB0

    float rot[16];
    Mat4RotX(reinterpret_cast<Mat4 *>(rot), self->angle3C);  // 0x00837FE0
    // NOTE: the guest uses EAX after the call as the matrix pointer; the
    // parent reconstruction of 0x00837FE0 returns cos in EAX instead. The
    // pointer use is what this lift shows, so the local is reused here.
    Mat4MulInPlace(rot, view);              // 0x005E3EB0
    Mat4RotY(reinterpret_cast<Mat4 *>(rot), self->angle40);  // 0x00838050
    Mat4MulInPlace(rot, view);              // 0x005E3EB0
    Mat4RotZ(reinterpret_cast<Mat4 *>(rot), self->angle44);  // 0x008380C0
    Mat4MulInPlace(rot, view);              // 0x005E3EB0

    float scale[3] = { self->scale30, self->scale34, self->scale38 };
    Fn8386E0(&view[1], &kSpriteConst9D94D8, 0x1BA, scale); // 0x008386E0

    if (self->table3E4 != nullptr && self->flag3F0 != 0) {
        int32_t index = self->field3EC;     // +0x3EC
        uint8_t *slot = static_cast<uint8_t *>(self->table3E4) + index * 0x44;
        void *object = *reinterpret_cast<void **>(slot);
        typedef void *(*GetFn)(void *self, int32_t index);
        GetFn get = reinterpret_cast<GetFn>(
            *reinterpret_cast<void **>(*static_cast<void ***>(object) + 0x48 / 4));
        void *sub = get(object, 0);
        if (sub != nullptr) {
            float a[16];
            float b[16];
            for (int i = 0; i < 16; ++i)
                a[i] = 0.0f;
            a[0] = a[5] = a[10] = a[15] = 1.0f;
            Fn41D9C0();                    // 0x0041D9C0 (no stack args)
            Fn837920(a, 1.0f, 1.0f, -1.0f); // 0x00837920 (registers from the lift)
            Mat4Mul(b, view, a);           // 0x004188E0
            Mat4Mul(view, b, local);       // 0x004188E0
        }
    }

    if (self->ptr3D8 != nullptr) {          // +0x3D8
        float *dst = reinterpret_cast<float *>(
            static_cast<uint8_t *>(self->ptr3D8) + 0x14);
        for (int i = 0; i < 16; ++i)
            dst[i] = view[i];
    }
    if (self->ptr3E0 != nullptr) {          // +0x3E0
        float *dst = reinterpret_cast<float *>(
            static_cast<uint8_t *>(self->ptr3E0) + 0x14);
        for (int i = 0; i < 16; ++i)
            dst[i] = view[i];
    }
    SecurityCheckCookie(g_gsCookie);       // 0x008C68A1
}
// ===========================================================================
// 0x00732550 - race-map object update
//
// Takes the object behind [0x00EAEE90], copies its 4x4 matrix, derives a
// normalised axis from row 2, crosses it with (0,1,0), blends the result with
// the object's +0x3B8 triple and writes the frame back. The angle at +0x3D4
// decays by a constant and clamps at 1.0.
// @lift 00732550
// @this ebx
// @class RaceMapObject
// @branches 4
// @indirect 2
// ===========================================================================
void RaceMapObjectUpdate00732550(RaceMapObject *self)
{
    uint8_t *root = *reinterpret_cast<uint8_t **>(0x00EAEE90);
    uint8_t *inner = *reinterpret_cast<uint8_t **>(root);
    typedef void (*Fn0)(void *);
    Fn0 fn0 = reinterpret_cast<Fn0>(*reinterpret_cast<void **>(inner + 0x20));
    fn0(inner);                            // call [eax+0x20]

    void *source = Fn658EB0(inner);         // 0x00658EB0 (ecx = inner)
    float m[16];
    for (int i = 0; i < 16; ++i)
        m[i] = reinterpret_cast<float *>(source)[i]; // rep movsd

    Vec3f axis = { m[8], m[9], m[10] };
    Vec3NormalizeInPlace(&axis);            // 0x0040FA40
    Vec3f up = { 0.0f, 1.0f, 0.0f };
    Vec3f cross;
    Vec3CrossOut(&cross, &axis, &up);       // 0x004122B0
    Vec3NormalizeInPlace(&cross);           // 0x0040FA40

    if (self->flag3D0 != 0)                // +0x3D0
        Vec3NegateOut(&cross, &cross);      // 0x0061EE60

    float frame[4] = { cross.x, cross.y, cross.z, 1.0f };
    Fn838840(frame, &kRaceConst9EF82C, 0x8DD); // 0x00838840 (edx = frame, esi = constant)

    self->angle3D4 = self->angle3D4 - static_cast<float>(kAngleStepD); // +0x3D4
    if (self->angle3D4 == 1.0f)
        self->angle3D4 = 1.0f;              // the lift stores it twice when equal

    Vec3f scaled;
    ScaleVec3(&scaled, &cross, kBlendScaleF);            // 0x0040F960, 0x00A8F298
    Vec3f rotated;
    ScaleVec3(&rotated, reinterpret_cast<const Vec3f *>(frame),
              self->angle3D4 * static_cast<float>(kAngleScaleD)); // 0x0040F960
    AddVec3(&rotated, &rotated, &scaled);   // 0x0040F9C0
    self->posX = rotated.x;                 // +0x3B8
    self->posY = rotated.y;                 // +0x3BC
    self->posZ = rotated.z;                 // +0x3C0

    inner = *reinterpret_cast<uint8_t **>(*reinterpret_cast<uint8_t **>(0x00EAEE90));
    fn0 = reinterpret_cast<Fn0>(*reinterpret_cast<void **>(inner + 0x20));
    fn0(inner);                            // call [eax+0x20]
    Vec3f delta;
    AddVec3(&delta, reinterpret_cast<Vec3f *>(&self->posX),
            reinterpret_cast<Vec3f *>(inner + 0x618));   // 0x0040F9C0
    float result;
    Fn649530(*reinterpret_cast<void **>(inner + 0x3A4), 0,
             &result);                     // 0x00649530 (edx = &delta, ecx = +0x3A4)

    Vec3f offset = { 0.0f, 0.0f, 0.0f };
    if (result == kOneF) {                  // 0x00A180F8
        Vec3NegateOut(&offset, &delta);     // 0x0061EE60
        ScaleVec3InPlace(&offset,
            result - static_cast<float>(kHalfStepD));      // 0x00433D20
    } else if (result == kZeroF) {          // 0x00A180EC
        ScaleVec3InPlace(&offset,
            -result - static_cast<float>(kHalfStepD));      // 0x00433D20
    }

    self->posX += offset.x;                 // +0x3B8
    self->posY += offset.y;                 // +0x3BC
    self->posZ += offset.z;                 // +0x3C0
    self->posY += static_cast<float>(kHeightOffsetD); // +0x3BC, 0x00A179A0
    SecurityCheckCookie(g_gsCookie);       // 0x008C68A1
}
}
