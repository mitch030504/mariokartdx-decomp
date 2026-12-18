// ---------------------------------------------------------------------------
// math_cont_d.cpp - continuation of the math group, part D
//
// Two effect-render members. Both project the matrix at [arg+0x10] through
// the viewport matrix ([0x00EAF4B0] -> +0xEE8 -> +0xF4) and fan the result
// out to a row of virtual methods of the effect object. The dispatch order,
// the stack layout and the matrix used at each site are kept; where the
// algebra is only decidable as a sequence of x87 operations the block is
// marked uncertain.
// ---------------------------------------------------------------------------
#include "mkdx/math/math_cont_d.h"
namespace mkdx {
// External helpers (VA in the comment).
void Mat4Mul(float *out, const float *a, const float *b);   // 0x004188E0
void SubVec3(Vec3f *out, const Vec3f *a, const Vec3f *b);    // 0x00410140
void Vec3NormalizeInPlace(Vec3f *v);                         // 0x0040FA40
void Fn40F3E0();                                            // 0x0040F3E0
float Fn41F220(float value);                                 // 0x0041F220
float Fn837D20(float *out, const float *matrix, const float *v); // 0x00837D20
void SecurityCheckCookie(uint32_t cookie);                  // 0x008C68A1
extern uint32_t g_gsCookie;                                 // 0x00A57ABC
extern const float kNegOneF;                                // 0x00992668
extern const float kScaleF;                                 // 0x0099269C
extern const double kAngleScaleD;                           // 0x00A177D8
extern const double kNearScaleD;                            // 0x00A18080
extern const float kEffectParamF;                           // 0x0099BC50
// One virtual dispatch through slot `slot` of the object's vtable with two
// word arguments. The guest pushes the object and its arguments by hand; the
// helper keeps that shape (extra arguments are harmless in the cdecl ABI).
static void DispatchSlot(void *object, int slot, uint32_t a1, uint32_t a2)
{
    typedef void (*Fn)(void *, uint32_t, uint32_t);
    void **vt = *reinterpret_cast<void ***>(object);
    reinterpret_cast<Fn>(vt[slot / 4])(object, a1, a2);
}
// ===========================================================================
// 0x0041CD30 - clEffectDeferredRendering teardown (LIKELY, from the vtable
// name in the partition). It rebuilds the viewport chain, feeds a row of
// subsystems at +0x10F38..+0x10FA0 and copies the last transform back into
// the object at +0x11164 / +0x11200 / +0x11204.
// @lift 0041CD30
// @this none   (ecx = self, [ebp+8] = arg)
// @branches 4
// @indirect 8
// ===========================================================================
void EffectDeferredRender0041CD30(void *self, void *arg)
{
    uint8_t *s = static_cast<uint8_t *>(self);
    uint8_t *a = static_cast<uint8_t *>(arg);
    uint8_t *root = *reinterpret_cast<uint8_t **>(0x00EAF4B0);
    uint8_t *viewport = *reinterpret_cast<uint8_t **>(root + 0xEE8);

    float view[16];
    Mat4Mul(view, reinterpret_cast<const float *>(viewport + 0xF4),
            reinterpret_cast<const float *>(*reinterpret_cast<void **>(a + 0x10))); // 0x004188E0

    float result[16];
    if (*reinterpret_cast<int32_t *>(0x00EB8FA8) >= 3
        || *reinterpret_cast<int32_t *>(0x00EB8F8C) == 2) {
        // Reflection matrix diag(-1,1,1,1); element 14 is left
        // uninitialised by the original (the lift never stores it).
        float mirror[16];
        for (int i = 0; i < 16; ++i)
            mirror[i] = 0.0f;
        mirror[0] = kNegOneF;               // 0x00992668
        mirror[5] = 1.0f;
        mirror[10] = 1.0f;
        mirror[15] = 1.0f;
        float tmp[16];
        Mat4Mul(tmp, mirror,
                reinterpret_cast<const float *>(*reinterpret_cast<void **>(a + 0x10))); // 0x004188E0
        Mat4Mul(result, reinterpret_cast<const float *>(viewport + 0x34), tmp); // 0x004188E0
    } else {
        Mat4Mul(result, reinterpret_cast<const float *>(viewport + 0x34),
                reinterpret_cast<const float *>(*reinterpret_cast<void **>(a + 0x10))); // 0x004188E0
    }

    uint8_t *target = *reinterpret_cast<uint8_t **>(s + 0x10F38);
    DispatchSlot(target, 0x64, reinterpret_cast<uint32_t>(result),
                 *reinterpret_cast<uint32_t *>(result));

    target = *reinterpret_cast<uint8_t **>(s + 0x10F3C);
    DispatchSlot(target, 0x64, reinterpret_cast<uint32_t>(result + 4),
                 *reinterpret_cast<uint32_t *>(result + 4));

    target = *reinterpret_cast<uint8_t **>(s + 0x10F40);
    DispatchSlot(target, 0x64, reinterpret_cast<uint32_t>(result + 8),
                 *reinterpret_cast<uint32_t *>(result + 8));

    target = *reinterpret_cast<uint8_t **>(s + 0x10F44);
    DispatchSlot(target, 0x6C, *reinterpret_cast<uint32_t *>(viewport + 0x00),
                 *reinterpret_cast<uint32_t *>(viewport + 0x04));

    target = *reinterpret_cast<uint8_t **>(s + 0x10F94);
    DispatchSlot(target, 0x64, *reinterpret_cast<uint32_t *>(result + 16),
                 *reinterpret_cast<uint32_t *>(result + 16));

    target = *reinterpret_cast<uint8_t **>(s + 0x10F98);
    DispatchSlot(target, 0x64, *reinterpret_cast<uint32_t *>(result + 32),
                 *reinterpret_cast<uint32_t *>(result + 32));

    // angle word: used only when the finite compare succeeds
    float angle = *reinterpret_cast<float *>(result + 12);
    float chosen = angle;
    if (!(angle == 1.0f) && !(angle == 0.0f))
        chosen = 0.0f;                     // NOTE: NaN path collapses to 0
    target = *reinterpret_cast<uint8_t **>(s + 0x10F9C);
    DispatchSlot(target, 0x64, *reinterpret_cast<uint32_t *>(&chosen),
                 *reinterpret_cast<uint32_t *>(&chosen));

    target = *reinterpret_cast<uint8_t **>(s + 0x10FA0);
    DispatchSlot(target, 0x74, *reinterpret_cast<uint32_t *>(result),
                 *reinterpret_cast<uint32_t *>(result));

    *reinterpret_cast<uint32_t *>(s + 0x11164) =
        *reinterpret_cast<uint32_t *>(result + 0x18);
    *reinterpret_cast<uint32_t *>(s + 0x11204) =
        *reinterpret_cast<uint32_t *>(result);
    *reinterpret_cast<uint32_t *>(s + 0x11200) =
        *reinterpret_cast<uint32_t *>(result + 0x14);
    SecurityCheckCookie(g_gsCookie);       // 0x008C68A1
}
// ===========================================================================
// 0x0041EF00 - effect render: two normalised direction vectors from the
// viewport object (+0x000 and +0x0C, z zeroed), a dot-product pair, a
// matrix build through 0x00837D20 and a row of virtual dispatches at
// +0x10628..+0x10644 plus a final pair at +0x10668.
// @lift 0041EF00
// @this none   (ebx = self, [ebp+8] = arg)
// @branches 3
// @indirect 8
// ===========================================================================
void EffectRender0041EF00(void *self, void *arg)
{
    uint8_t *s = static_cast<uint8_t *>(self);
    uint8_t *a = static_cast<uint8_t *>(arg);
    uint8_t *root = *reinterpret_cast<uint8_t **>(0x00EAF4B0);

    if (a != nullptr) {
        uint8_t *target = *reinterpret_cast<uint8_t **>(s + 0x10628);
        uint32_t value = *reinterpret_cast<uint32_t *>(a + 0x10C);
        DispatchSlot(target, 0x64, value, value);
    }

    uint8_t *viewport = *reinterpret_cast<uint8_t **>(root + 0xEE8);
    Vec3f dirA;
    SubVec3(&dirA, reinterpret_cast<const Vec3f *>(viewport),
            reinterpret_cast<const Vec3f *>(s + 0x10670)); // 0x00410140
    dirA.z = 0.0f;
    Vec3NormalizeInPlace(&dirA);                        // 0x0040FA40

    Vec3f dirB;
    SubVec3(&dirB, reinterpret_cast<const Vec3f *>(viewport),
            reinterpret_cast<const Vec3f *>(viewport + 0x0C)); // 0x00410140
    dirB.z = 0.0f;
    Vec3NormalizeInPlace(&dirB);                        // 0x0040FA40

    float dot1 = dirA.x * dirB.x + dirA.y * dirB.y + dirA.z * dirB.z;
    float dot2 = dirA.x * dirA.x + dirA.y * dirA.y + dirA.z * dirA.z;

    float matrix[16];
    Fn837D20(matrix, reinterpret_cast<const float *>(viewport + 0xF4),
             dirB.z == 0.0f ? matrix : matrix);         // 0x00837D20 (args in regs)
    float angle = Fn41F220(dot1);                       // 0x0041F220
    (void)dot2;

    // The local matrix is fed to the +0x10634 slot, then three more slots
    // take the +0x10680 float and the two +0x10638 / +0x1063C constants.
    DispatchSlot(*reinterpret_cast<void **>(s + 0x10634), 0x64,
                 *reinterpret_cast<uint32_t *>(matrix),
                 *reinterpret_cast<uint32_t *>(matrix));
    DispatchSlot(*reinterpret_cast<void **>(s + 0x10638), 0x64,
                 *reinterpret_cast<const uint32_t *>(&kEffectParamF),
                 *reinterpret_cast<const uint32_t *>(&kEffectParamF));
    DispatchSlot(*reinterpret_cast<void **>(s + 0x1063C), 0x64,
                 *reinterpret_cast<const uint32_t *>(&kEffectParamF),
                 *reinterpret_cast<const uint32_t *>(&kEffectParamF));
    DispatchSlot(*reinterpret_cast<void **>(s + 0x10640), 0x64,
                 *reinterpret_cast<uint32_t *>(s + 0x10680),
                 *reinterpret_cast<uint32_t *>(s + 0x10680));
    DispatchSlot(*reinterpret_cast<void **>(s + 0x10644), 0x6C,
                 *reinterpret_cast<uint32_t *>(&angle),
                 *reinterpret_cast<uint32_t *>(&angle));

    if (dot1 == 0.0f) {                                 // fcomp [ebp-8]
        float scaled = *reinterpret_cast<float *>(s + 0x1067C) *
                       static_cast<float>(kNearScaleD); // 0x00A18080
        // truncating convert (control word 0xC00) then 0x0040F3E0
        int32_t truncated = static_cast<int32_t>(scaled);
        Fn40F3E0();                                    // 0x0040F3E0
        (void)truncated;
    }

    uint8_t *list = *reinterpret_cast<uint8_t **>(s + 0x10668);
    void *vt = *reinterpret_cast<void **>(list);
    typedef void *(*GetFn)(void *self, int32_t index);
    GetFn get = reinterpret_cast<GetFn>(
        *reinterpret_cast<void **>(static_cast<uint8_t *>(vt) + 0x10));
    void *item = get(vt, 0);                            // call [edx+0x10]
    void *itemVt = *reinterpret_cast<void **>(item);
    typedef void (*DoneFn)(void *self, int32_t index);
    DoneFn done = reinterpret_cast<DoneFn>(
        *reinterpret_cast<void **>(static_cast<uint8_t *>(itemVt) + 0x1C));
    done(item, 0);                                     // call [ecx+0x1C]
}
}
