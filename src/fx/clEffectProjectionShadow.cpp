// clEffectProjectionShadow.cpp - fx batch B14-fx continuation (cont-particles),
// group `clEffectProjectionShadow`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/clEffectProjectionShadow.h"
#include "mkdx/fx/guest/clEffectProjectionShadow.h"
namespace mkdx::fx {
using namespace guest;
// ---------------------------------------------------------------------------
// 00406070 clEffectProjectionShadow__helper_00406070   [summarized]
// difficulty medium; lifted body 137 lines; this=eax; 17 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: 946784,98BCBC,9922D4,992374,99265C,992688,992698,A17698,A17770,A17AA0,A17CC0,A17D94,A17D98,A17D9C,A17DA0,A17DA4,A17DA8,A17DAC,A17DB0
// Lifted body: lift/00406070.c   facts: notes/facts/00406070.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 0041FA80 clEffectProjectionShadow__helper_0041FA80   [summarized]
// difficulty easy; lifted body 85 lines; this=edx; 19 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: clTexture__vtable_init_00836AD0
// guest globals: 946784,948D5C,992658,992690,99318C,A17790
// Lifted body: lift/0041FA80.c   facts: notes/facts/0041FA80.md
// ---------------------------------------------------------------------------
// 00421450 - vtable 0x0099ECD4: set the parameter at +0x10630 from the
// caller's argument block (the catalog calls this a deleting destructor; the
// body dispatches the param object's vtable+0x64 with arg->[0] instead).
// @lift 00421450
// @this ecx
// @class clEffectProjectionShadow
// @branches 0
// @indirect 1
// @delegated 0x64 (vtable slot of the param object, not a field of this)
void clEffectProjectionShadow__set_param_10630(clEffectProjectionShadow *self, const uint32_t *arg)
{
    D3D10EffectVariable *param = reinterpret_cast<D3D10EffectVariable *>(self->value_parameter);
    effectVarCall(param, 0x64, *arg);   // +0x10630, arg->[0]
}
void clTexture__vtable_init_00836AD0(void *self);  // 00836AD0
// 00406070 - initialise the 0x120-byte parameter block through EAX: mostly
// float constants (several read from the data segment), a few dword and byte
// selectors. The block's class is not established; every store keeps its
// lifted offset.
// @lift 00406070
// @this eax
// @class ProjectionShadowParamBlock
// @branches 0
// @indirect 0
void ProjectionShadowParamBlock__init_00406070(ProjectionShadowParamBlock *self)
{
    float *f = reinterpret_cast<float *>(self->raw);
    uint32_t *u = reinterpret_cast<uint32_t *>(self->raw);
    uint8_t *b = self->raw;

    f[0x30 / 4] = 0.0f;
    b[0x0C] = 1;
    f[0x34 / 4] = 1.0f;
    f[0x3C / 4] = 1.0f;
    f[0x38 / 4] = 0.0f;
    f[0x10 / 4] = *reinterpret_cast<const float *>(&g_A17AA0);
    b[0x18] = 1;
    f[0x14 / 4] = 1.0f;
    b[0x24] = 1;
    u[0x28 / 4] = 4;
    f[0x1C / 4] = *reinterpret_cast<const float *>(&g_946784);
    f[0x20 / 4] = 1.0f;
    f[0x2C / 4] = *reinterpret_cast<const float *>(&g_992688);

    f[0x44 / 4] = 0.0f;
    f[0x48 / 4] = 0.0f;
    f[0x4C / 4] = 0.0f;
    f[0x50 / 4] = 0.0f;
    b[0x40] = 0;
    u[0x44 / 4] = 0;
    f[0x54 / 4] = 0.0f;
    u[0x48 / 4] = 0;
    f[0x58 / 4] = 0.0f;
    f[0x5C / 4] = 0.0f;
    u[0x4C / 4] = 0;
    f[0x60 / 4] = 1.0f;
    u[0x50 / 4] = 0;
    f[0x68 / 4] = 0.0f;
    f[0x6C / 4] = 0.0f;
    f[0x70 / 4] = 0.0f;
    f[0x74 / 4] = 0.0f;
    b[0x64] = 0;
    u[0x68 / 4] = 0;
    f[0x78 / 4] = 0.0f;
    f[0x7C / 4] = 0.0f;
    u[0x6C / 4] = 0;
    f[0x80 / 4] = 0.0f;
    u[0x70 / 4] = 0;
    f[0x84 / 4] = 1.0f;
    u[0x74 / 4] = 0;
    f[0x8C / 4] = 0.0f;
    f[0x90 / 4] = 0.0f;
    f[0x94 / 4] = 0.0f;
    f[0x98 / 4] = 0.0f;

    f[0x04 / 4] = *reinterpret_cast<const float *>(&g_98BCBC);
    u[0x00 / 4] = 0;
    f[0x08 / 4] = 1.0f;
    f[0x88 / 4] = 1.0f;
    f[0x98 / 4] = 1.0f;
    f[0x8C / 4] = 0.0f;
    f[0x90 / 4] = 0.0f;
    f[0x94 / 4] = 0.0f;
    b[0x9C] = 1;
    b[0xA8] = 1;
    f[0xA0 / 4] = 1.0f;
    b[0x118] = 0;
    f[0xA4 / 4] = *reinterpret_cast<const float *>(&g_A17DB0);
    f[0xAC / 4] = 1.0f;
    f[0xB0 / 4] = 1.0f;
    f[0xB4 / 4] = 1.0f;
    f[0xB8 / 4] = 1.0f;
    f[0xBC / 4] = *reinterpret_cast<const float *>(&g_946784);
    f[0xC0 / 4] = *reinterpret_cast<const float *>(&g_A17DAC);
    f[0xC4 / 4] = *reinterpret_cast<const float *>(&g_A17DA8);
    f[0xC8 / 4] = *reinterpret_cast<const float *>(&g_A17DA4);
    f[0xCC / 4] = *reinterpret_cast<const float *>(&g_A17DA0);
    f[0xD0 / 4] = *reinterpret_cast<const float *>(&g_A17698);
    f[0xD4 / 4] = *reinterpret_cast<const float *>(&g_99265C);
    f[0xD8 / 4] = *reinterpret_cast<const float *>(&g_99265C);
    f[0xDC / 4] = 1.0f;
    f[0xE0 / 4] = *reinterpret_cast<const float *>(&g_A17D9C);
    f[0xE4 / 4] = *reinterpret_cast<const float *>(&g_A17CC0);
    f[0xE8 / 4] = *reinterpret_cast<const float *>(&g_A17D98);
    f[0xEC / 4] = *reinterpret_cast<const float *>(&g_9922D4);
    f[0xF0 / 4] = *reinterpret_cast<const float *>(&g_992374);
    f[0xF4 / 4] = *reinterpret_cast<const float *>(&g_A17770);
    f[0xF8 / 4] = *reinterpret_cast<const float *>(&g_992698);
    f[0xFC / 4] = *reinterpret_cast<const float *>(&g_A17D94);
    f[0x100 / 4] = *reinterpret_cast<const float *>(&g_A17CC0);
    f[0x104 / 4] = *reinterpret_cast<const float *>(&g_A17D98);
    f[0x108 / 4] = *reinterpret_cast<const float *>(&g_9922D4);
    f[0x10C / 4] = *reinterpret_cast<const float *>(&g_992374);
    f[0x110 / 4] = *reinterpret_cast<const float *>(&g_A17770);
    f[0x114 / 4] = *reinterpret_cast<const float *>(&g_992698);
    f[0x11C / 4] = 1.0f;
}
// 0041FA80 - initialise the 0x3C0-byte parameter block through EDX, including
// an embedded clTexture at +0x1E4 (ctor 0x00836AD0). The class is not
// established; every store keeps its lifted offset. The x87 stores of this
// body all write the same value still on the x87 stack, so the stored values
// are those of the last load (the lift's per-load pseudo-variables are kept
// for the ones reloaded from the data segment).
// @lift 0041FA80
// @this edx
// @class LensFlareParamBlock
// @branches 0
// @indirect 0
void LensFlareParamBlock__init_0041FA80(LensFlareParamBlock *self)
{
    float *f = reinterpret_cast<float *>(self->raw);
    uint32_t *u = reinterpret_cast<uint32_t *>(self->raw);
    uint8_t *b = self->raw;

    u[0x54 / 4] = 0;
    u[0x84 / 4] = 0;
    u[0x88 / 4] = 0;
    u[0x8C / 4] = 0;
    f[0x160 / 4] = 0.0f;
    f[0x15C / 4] = 0.0f;
    f[0x158 / 4] = 0.0f;
    f[0x154 / 4] = 0.0f;
    f[0x150 / 4] = 0.0f;
    f[0x14C / 4] = 0.0f;
    f[0x148 / 4] = 0.0f;
    f[0x144 / 4] = 0.0f;
    f[0x140 / 4] = 0.0f;
    f[0x13C / 4] = 0.0f;
    f[0x138 / 4] = 0.0f;
    f[0x134 / 4] = 0.0f;
    f[0x130 / 4] = 0.0f;
    f[0x12C / 4] = 0.0f;
    f[0x128 / 4] = 0.0f;
    f[0x124 / 4] = 0.0f;
    u[0x1DC / 4] = 0;
    u[0x1E0 / 4] = 0;

    clTexture__vtable_init_00836AD0(self->raw + 0x1E4);  // +0x1E4

    u[0x328 / 4] = 0;
    b[0x338] = 0;
    f[0x340 / 4] = 0.0f;
    f[0x33C / 4] = 0.0f;
    f[0x348 / 4] = 0.0f;
    f[0x344 / 4] = 0.0f;
    f[0x350 / 4] = 0.0f;
    f[0x34C / 4] = 0.0f;
    f[0x358 / 4] = 0.0f;
    f[0x354 / 4] = 0.0f;
    f[0x360 / 4] = 0.0f;
    f[0x35C / 4] = 0.0f;
    *reinterpret_cast<uint16_t *>(self->raw + 0x37C) = 0;
    f[0x380 / 4] = 0.0f;
    b[0x37F] = 0;
    f[0x384 / 4] = 0.0f;
    u[0x3B8 / 4] = 0;
    f[0x388 / 4] = *reinterpret_cast<const float *>(&g_992658);
    f[0x39C / 4] = *reinterpret_cast<const float *>(&g_992690);
    u[0x38C / 4] = 0;
    u[0x390 / 4] = 0;
    u[0x394 / 4] = 0;
    u[0x398 / 4] = 0;
    f[0x3A0 / 4] = 0.0f;
    f[0x3A4 / 4] = 0.0f;
    u[0x32C / 4] = 0;
    f[0x3A8 / 4] = *reinterpret_cast<const float *>(&g_99318C);
    u[0x330 / 4] = 0;
    u[0xA0 / 4] = 0;
    u[0x334 / 4] = 0;
    f[0x3AC / 4] = *reinterpret_cast<const float *>(&g_946784);
    f[0x3B0 / 4] = *reinterpret_cast<const float *>(&g_A17790);
    f[0x3B4 / 4] = 0.0f;
    f[0x374 / 4] = *reinterpret_cast<const float *>(&g_948D5C);
    f[0x3BC / 4] = 0.0f;
}
}
