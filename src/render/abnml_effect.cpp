// ---------------------------------------------------------------------------
// abnml_effect.cpp - 0x00648220 (group clAbnmlScreenCumber, specific open
// functions).
//
// Structure-first: the selector-driven mode/state writes and the
// matrix/vector block are kept in the lift's order. The byte table at
// 0x648428 (0x4D entries) is not decoded; only its six lifted targets are.
// ---------------------------------------------------------------------------
#include "mkdx/render/abnml_effect.h"
#include "mkdx/render/clAbnmlScreenCumber.h"
#include "mkdx/render/specific_helpers.h"
#include "mkdx/render/scene_graph_manager.h"
namespace render {
void Call641850(AbnmlScreenObject *screen);                    // 0x00641850
void BuildMatrix6441D0(f32 *out, const f32 *source);            // 0x006441D0
void VectorSubtract(const f32 *src, f32 *out, const f32 *value); // 0x00410140
void *GetEffectVector(AbnmlScreenObject *screen);               // 0x00658EB0
f32 FloatingMath();                                            // 0x008F1BDC
xelib::RangeRecord *WrapRange(xelib::RangeRecord *record);     // 0x004BA6B0
void ScreenEffectSlot();                                       // 0x00721780
void ScreenEffectAdd(void *player, void *effect);               // 0x00691160
static const f32 kAngleScale = *reinterpret_cast<const f32 *>(0x00A17850);
static const double kRadiansToDegrees = *reinterpret_cast<const double *>(0x00A17C68);
static const double kEffectBias = *reinterpret_cast<const double *>(0x00A17748);
static const double kEffectLimit = *reinterpret_cast<const double *>(0x00A187F8);
static const f32 kEffectThreshold = *reinterpret_cast<const f32 *>(0x00A187F4);
static const f32 kEffectDefault = *reinterpret_cast<const f32 *>(0x00990F78);
static const double kFlameThreshold = *reinterpret_cast<const double *>(0x00A176A0);
// ---------------------------------------------------------------------------
// 0x00648220 - effect state update: the selector at +0x04 drives the mode at
// +0x3C and the state at +0x40 (jump table), and for selector 1 a matrix /
// vector block computes an angle that selects state 3 or 4. The +0x3C mode is
// finally fed to the screen effect registry.
// @lift 00648220
// @this esi
// @class AbnmlEffectState
// @branches 16
// @indirect 0
// @delegatedGlobals 0x648410 0x648428 0x990F78 0xA176A0 0xA17748 0xA17850 0xA17C68 0xA187F4 0xA187F8 0xA57ABC
// ---------------------------------------------------------------------------
void UpdateAbnmlEffect(AbnmlEffectState *self, AbnmlScreenObject *screen)
{
    Call641850(screen);                       // 0x00641850
    if (screen->byte348 == 0)                  // cmp byte ptr [edi+0x348],0
        return;

    s32 selector = self->field04;             // [esi+4]
    // The sbb/and/add idiom: ((u32)(selector-0x21) <= 1) ? 0x16 : 9.
    self->field3C = (static_cast<u32>(selector - 0x21) <= 1) ? 0x16 : 9; // [esi+0x3C]

    // Selector table: the byte table at 0x648428 indexes the jump table at
    // 0x648410. Its six lifted targets set the +0x40 state.
    s32 state;
    switch (selector - 1) {                   // cmp eax,0x4C / ja
    case 0:  state = 1; break;                 // 0x648282
    case 1:  state = 0; break;                 // 0x648286
    case 2:  state = 2; break;                 // 0x64828A
    case 3:  state = 7; break;                 // 0x648291
    case 4:  state = 6; break;                 // 0x648298
    default: state = 9; break;                 // 0x64829F
    }
    self->field40 = state;                    // [esi+0x40]

    if (selector != 1)                        // cmp ecx,1 / jne
        goto tail;

    {
        // Matrix and vector block for selector 1.
        f32 matrix[16];                       // [esp+0x38]
        BuildMatrix6441D0(matrix,
            reinterpret_cast<const f32 *>(reinterpret_cast<u8 *>(screen) + 0x75C)); // 0x006441D0
        f32 vector[4];                        // [esp+0x30]
        VectorSubtract(vector, vector, matrix); // 0x00410140 (ECX=&[esp+0x4C])
        void *effectVector = GetEffectVector(screen); // 0x00658EB0
        f32 a = *reinterpret_cast<f32 *>(static_cast<u8 *>(effectVector) + 0x20);
        f32 b = *reinterpret_cast<f32 *>(static_cast<u8 *>(effectVector) + 0x24);
        f32 c = *reinterpret_cast<f32 *>(static_cast<u8 *>(effectVector) + 0x28);
        (void)c;
        f32 valueA = FloatingMath();          // 0x008F1BDC (angle)
        valueA = valueA * static_cast<f32>(kRadiansToDegrees);
        f32 valueB = FloatingMath();          // 0x008F1BDC
        valueB = valueB * static_cast<f32>(kRadiansToDegrees);
        f32 adjusted = a - valueB;             // fsubr
        xelib::RangeRecord record;
        record.value = b;
        record.low = valueA;
        record.high = adjusted;
        xelib::WrapRange(&record);             // 0x004BA6B0
        f32 angle = record.value;             // [esp+0x20]
        f32 limit = static_cast<f32>(kEffectBias + kFlameThreshold);
        if (angle == limit) {                 // fcom st(1); test ah,1
            if (angle == kEffectDefault)      // fcomp [0x990F78]
                self->field40 = 4;            // [esi+0x40] = 4
        } else if (angle == static_cast<f32>(kEffectLimit) &&
                   angle == kEffectThreshold) {
            self->field40 = 3;                // [esi+0x40] = 3
        }
        (void)kAngleScale;
    }

tail:
    if (self->field40 != 9 &&                  // cmp eax,9
        g_lineGeometryOwner != nullptr &&
        *reinterpret_cast<void **>(
            reinterpret_cast<u8 *>(g_lineGeometryOwner) + 0x94) != nullptr) {
        ScreenEffectSlot();                   // 0x00721780
    }
    s32 mode = self->field3C;                  // [esi+0x3C]
    if (mode == 0x16)                         // cmp esi,0x16
        return;
    void *scratch = xelib::g_raceScratch;      // [0xEAEE68]
    void *first = *reinterpret_cast<void **>(scratch);
    void *effect = *reinterpret_cast<void **>(static_cast<u8 *>(first) + 0xC28);
    ScreenEffectAdd(effect, reinterpret_cast<void *>(mode)); // 0x00691160
}
}
