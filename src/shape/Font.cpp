// Font.cpp - B10-shape chunk B fragment (Font group), reconstructed from the
// immutable lifts (lift/<VA>.c) of MK_AGP3_FINAL.exe v1.18.16.
// Method: docs/validation/decomp/2026-12-17/pilot/METHOD.md.
//
// Every function carries `// @lift <VA>` and the L1-L4 annotations used by
// tools/selfcheck.py. Names are LIKELY unless a comment says otherwise.
// Callees outside this chunk are declared with their exact registry name.
#include "mkdx/shape/Font.h"
#include "mkdx/glue/globals.h"
#include "mkdx/audio/nusoundCore.h"
#include "mkdx/glue/externals.h"
using namespace mkdx::glue; // unqualified guest globals come from the glue family
namespace mkdx {
// @lift 008884E0
// @this eax
// @class Font
// @branches 0
// @indirect 0
// @delegated 0x4,0x8,0x10,0x14,0x18,0x1C,0x20,0x24,0x28,0x2C,0x30,0x34,0x38,0x3C,0x48,0x4C,0x50 (reached through a secondary base pointer, not through self)
// @extra 0x41,0x42,0x43,0x45,0x46,0x47 (members reached through another base register or lea)
uint32_t Font__member_008884E0(Font *self)
{
    uint32_t local_4294967292;
    (void)local_4294967292;
    double fp10 = 0;
    double fp11 = 0;
    double fp12 = 0;
    double fp13 = 0;
    double fp14 = 0;
    double fp15 = 0;
    double fp16 = 0;
    double fp17 = 0;
    double fp18 = 0;
    double fp19 = 0;
    double fp20 = 0;
    /* unhandled: { int64_t _p=(int64_t)(int32_t)(_r_eax)*(int32_t)(0x54u); _r_eax = (uint32_t)((uint32_t)_p); c->cf=c->of=((int32_t)_p!=_p); } */
    *(float *)((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x4)) + *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x1c)))) = *(float *)((uintptr_t)0 /*edx*/);
    *(float *)(((uint8_t *)((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x4)) + *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x1c)))) + 0x4)) = *(float *)(((uint8_t *)((uintptr_t)0 /*edx*/) + 0x8));
    *(float *)(((uint8_t *)((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x4)) + *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x1c)))) + 0x8)) = *(float *)(((uint8_t *)((uintptr_t)0 /*edx*/) + 0x4));
    *(float *)(((uint8_t *)((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x4)) + *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x1c)))) + 0xc)) = *(float *)(((uint8_t *)((uintptr_t)0 /*edx*/) + 0xc));
    *(float *)(((uint8_t *)((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x4)) + *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x1c)))) + 0x10)) = *(float *)((uintptr_t)0 /*esi*/);
    *(float *)(((uint8_t *)((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x4)) + *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x1c)))) + 0x14)) = *(float *)(((uint8_t *)((uintptr_t)0 /*esi*/) + 0x4));
    *(float *)(((uint8_t *)((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x4)) + *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x1c)))) + 0x18)) = *(float *)(((uint8_t *)((uintptr_t)0 /*edx*/) + 0x10));
    *(float *)(((uint8_t *)((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x4)) + *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x1c)))) + 0x1c)) = *(float *)(((uint8_t *)((uintptr_t)0 /*edx*/) + 0x14));
    *(uint32_t *)(local_4294967292) = self->field_40;
    *(float *)(((uint8_t *)((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x4)) + *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x1c)))) + 0x30)) = (*(uint32_t *)(local_4294967292) / *(double *)(g_A176C8));
    *(uint32_t *)(local_4294967292) = self->field_41;
    *(float *)(((uint8_t *)((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x4)) + *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x1c)))) + 0x34)) = fp10;
    *(uint32_t *)(local_4294967292) = self->field_42;
    *(float *)(((uint8_t *)((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x4)) + *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x1c)))) + 0x38)) = fp11;
    *(uint32_t *)(local_4294967292) = self->field_43;
    *(float *)(((uint8_t *)((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x4)) + *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x1c)))) + 0x3c)) = fp12;
    *(uint32_t *)(local_4294967292) = self->field_44;
    *(float *)(((uint8_t *)((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x4)) + *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x1c)))) + 0x40)) = fp13;
    *(uint32_t *)(local_4294967292) = self->field_45;
    *(float *)(((uint8_t *)((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x4)) + *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x1c)))) + 0x44)) = fp14;
    *(uint32_t *)(local_4294967292) = self->field_46;
    *(float *)(((uint8_t *)((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x4)) + *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x1c)))) + 0x48)) = fp15;
    *(uint32_t *)(local_4294967292) = self->field_47;
    *(float *)(((uint8_t *)((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x4)) + *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x1c)))) + 0x4c)) = (fp16 / *(double *)(g_A176C8));
    *(uint32_t *)(((uint8_t *)((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x4)) + *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x1c)))) + 0x50)) = self->field_0C;
    *(float *)(((uint8_t *)((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x4)) + *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x1c)))) + 0x20)) = fp17;
    *(float *)(((uint8_t *)((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x4)) + *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x1c)))) + 0x24)) = fp18;
    *(float *)(((uint8_t *)((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x4)) + *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x1c)))) + 0x28)) = fp19;
    *(float *)(((uint8_t *)((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x4)) + *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x1c)))) + 0x2c)) = fp20;
    return (*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x4)) + *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edi*/) + 0x1c)));
}
// @lift 00892280
// @this esi
// @class Font
// @branches 1
// @indirect 1
Font * Font_Release_00892280(Font *self, uint32_t deleteThis)
{
    *reinterpret_cast<void **>(self) = (void *)&g_A14C94;  // vtable 0x00A14C94
    if (deleteThis & 1) {
        --g_liveBlockCount;    // 0x00EAF02C
        g_memoryFree(self);    // [0x00943480]
    }
    return self;
}
// @lift 008922B0
// @class Font
// @branches 0
// @indirect 0
// @extra 0x0 (members reached through another base register or lea)
void Font__vtable_init_008922B0(Font *self)
{
    self->field_00 = g_A14C94;
}
// @lift 008D8BC0
// @this eax
// @class Font
// @branches 0
// @indirect 0
// @delegated 0x8,0xB,0xC,0xF,0x10,0x13,0x14,0x17,0x18,0x1B (reached through a secondary base pointer, not through self)
uint32_t Font__helper_008D8BC0()
{
    *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edx*/) + 0x4)) = ((((((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x10)) << 0x10) | ((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x10)) & 0xff00) | 4)) << 8) | (((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x10)) >> 8) & 0xff00) | 4)) | 4) | *(uint8_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x13)));
    *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edx*/) + 0x8)) = ((((((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x8)) << 0x10) | ((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x8)) & 0xff00) | 4)) << 8) | (((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x8)) >> 8) & 0xff00) | 4)) | 4) | *(uint8_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0xb)));
    *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edx*/) + 0xc)) = ((((((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0xc)) << 0x10) | ((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0xc)) & 0xff00) | 4)) << 8) | (((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0xc)) >> 8) & 0xff00) | 4)) | 4) | *(uint8_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0xf)));
    *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edx*/) + 0x10)) = ((((((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x14)) << 0x10) | ((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x14)) & 0xff00) | 4)) << 8) | (((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x14)) >> 8) & 0xff00) | 4)) | 4) | *(uint8_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x17)));
    *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edx*/) + 0x14)) = (((((((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x18)) << 0x10) | ((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x18)) & 0xff00) | 4)) << 8) | (((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x18)) >> 8) & 0xff00) | 4)) | 4) | *(uint8_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x1b))) | 4);
    return 0;
}
// @lift 008D8CA0
// @this eax
// @class Font
// @branches 0
// @indirect 0
// @delegated 0x8,0xB,0x10,0x13,0x14,0x17,0x18,0x1B,0x1C,0x1F (reached through a secondary base pointer, not through self)
uint32_t Font__helper_008D8CA0()
{
    *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edx*/) + 0x4)) = ((((((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x14)) << 0x10) | ((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x14)) & 0xff00) | 4)) << 8) | (((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x14)) >> 8) & 0xff00) | 4)) | 4) | *(uint8_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x17)));
    *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edx*/) + 0x8)) = ((((((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x8)) << 0x10) | ((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x8)) & 0xff00) | 4)) << 8) | (((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x8)) >> 8) & 0xff00) | 4)) | 4) | *(uint8_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0xb)));
    *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edx*/) + 0xc)) = ((((((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x10)) << 0x10) | ((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x10)) & 0xff00) | 4)) << 8) | (((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x10)) >> 8) & 0xff00) | 4)) | 4) | *(uint8_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x13)));
    *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edx*/) + 0x10)) = ((((((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x18)) << 0x10) | ((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x18)) & 0xff00) | 4)) << 8) | (((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x18)) >> 8) & 0xff00) | 4)) | 4) | *(uint8_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x1b)));
    *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edx*/) + 0x14)) = (((((((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x1c)) << 0x10) | ((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x1c)) & 0xff00) | 4)) << 8) | (((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x1c)) >> 8) & 0xff00) | 4)) | 4) | *(uint8_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x1f))) | 4);
    return 0;
}
// @lift 008D8D80
// @this eax
// @class Font
// @branches 0
// @indirect 0
// @delegated 0x8,0xB,0xC,0xF,0x10,0x13,0x14,0x17,0x18,0x1B (reached through a secondary base pointer, not through self)
uint32_t Font__helper_008D8D80()
{
    *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edx*/) + 0x4)) = ((((((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x10)) << 0x10) | ((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x10)) & 0xff00) | 4)) << 8) | (((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x10)) >> 8) & 0xff00) | 4)) | 4) | *(uint8_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x13)));
    *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edx*/) + 0x8)) = ((((((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x8)) << 0x10) | ((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x8)) & 0xff00) | 4)) << 8) | (((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x8)) >> 8) & 0xff00) | 4)) | 4) | *(uint8_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0xb)));
    *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edx*/) + 0xc)) = ((((((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0xc)) << 0x10) | ((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0xc)) & 0xff00) | 4)) << 8) | (((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0xc)) >> 8) & 0xff00) | 4)) | 4) | *(uint8_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0xf)));
    *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edx*/) + 0x10)) = ((((((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x14)) << 0x10) | ((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x14)) & 0xff00) | 4)) << 8) | (((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x14)) >> 8) & 0xff00) | 4)) | 4) | *(uint8_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x17)));
    *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*edx*/) + 0x14)) = (((((((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x18)) << 0x10) | ((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x18)) & 0xff00) | 4)) << 8) | (((*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x18)) >> 8) & 0xff00) | 4)) | 4) | *(uint8_t *)(((uint8_t *)((uintptr_t)0 /*eax*/) + 0x1b))) | 4);
    return 0;
}
// @lift 008E3D90
// @this ecx
// @class Font
// @branches 0
// @indirect 0
// @delegated 0x46 (reached through a secondary base pointer, not through self)
uint32_t Font__vslot158_00A14C94(Font *self)
{
    return self->field_46;
}
// @lift 008E3E10
// @this ecx
// @class Font
// @branches 0
// @indirect 0
// @delegated 0x5C (reached through a secondary base pointer, not through self)
uint32_t Font__vslot186_00A14C94(Font *self)
{
    return self->field_5C;
}
// @lift 008E3E20
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot180_00A14C94()
{
    return 0;
}
// @lift 008E3ED0
// @this ecx
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot175_00A14C94(Font *self)
{
    self->field_38 = self->field_38;
    return 0;
}
// @lift 008E3EE0
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot174_00A14C94()
{
    return 0;
}
// @lift 008E3EF0
// @this ecx
// @class Font
// @branches 0
// @indirect 0
// @delegated 0x50 (reached through a secondary base pointer, not through self)
uint32_t Font__vslot172_00A14C94(Font *self, uint32_t arg0)
{
    (void)arg0;
    return self->field_50;
}
// @lift 008E3F10
// @this ecx
// @class Font
// @branches 0
// @indirect 0
// @delegated 0x41 (reached through a secondary base pointer, not through self)
uint32_t Font__vslot155_00A14C94(Font *self)
{
    return self->field_41;
}
// @lift 008E3F20
// @class Font
// @branches 0
// @indirect 0
void Font__vslot207_00A14C94()
{
}
// @lift 008E3F30
// @this esp
// @class Font
// @branches 0
// @indirect 1
// @delegated 0xC (reached through a secondary base pointer, not through self)
// @extra 0x30 (members reached through another base register or lea)
uint32_t Font__vslot206_00A14C94(Font *self, uint32_t arg1, uint32_t arg2)
{
    return ((GuestFn2)(*(uint32_t *)(((uint8_t *)(*(uint32_t *)(self->field_30)) + 0x24))))((uintptr_t)(*(uint32_t *)(arg1)), (uintptr_t)(*(uint32_t *)(arg2)));
}
// @lift 008E3F50
// @this esp
// @class Font
// @branches 0
// @indirect 1
// @delegated 0xC (reached through a secondary base pointer, not through self)
// @extra 0x30 (members reached through another base register or lea)
uint32_t Font__vslot205_00A14C94(Font *self, uint32_t arg1, uint32_t arg2)
{
    return ((GuestFn2)(*(uint32_t *)(((uint8_t *)(*(uint32_t *)(self->field_30)) + 0x20))))((uintptr_t)(*(uint32_t *)(arg1)), (uintptr_t)(*(uint32_t *)(arg2)));
}
// @lift 008E3F70
// @this ecx
// @class Font
// @branches 0
// @indirect 1
uint32_t Font__vslot204_00A14C94(Font *self)
{
    return ((GuestFn0)(*(uint32_t *)(((uint8_t *)(*(uint32_t *)(self->field_30)) + 0x1c))))();
}
// @lift 008E3F80
// @this ecx
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot170_00A14C94(Font *self, uint32_t arg0)
{
    *(uint32_t *)(*(uint32_t *)(arg0)) = self->field_3C;
    return 0;
}
// @lift 008E4000
// @this ecx
// @class Font
// @branches 0
// @indirect 0
// @delegated 0x3C (reached through a secondary base pointer, not through self)
uint32_t Font__vslot162_00A14C94()
{
    return 0;
}
// @lift 008E4010
// @this ecx
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot161_00A14C94(Font *self, uint32_t arg0)
{
    self->field_48 = *(uint32_t *)(arg0);
    self->field_44 = 1;
    return 0;
}
// @lift 008E4020
// @this ecx
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot160_00A14C94(Font *self, uint32_t arg0)
{
    self->field_48 = *(uint32_t *)(arg0);
    self->field_42 = 1;
    return 0;
}
// @lift 008E4130
// @this esp
// @class Font
// @branches 0
// @indirect 0
// @delegated 0x4 (reached through a secondary base pointer, not through self)
uint32_t Font__vslot198_00A14C94(uint32_t arg0)
{
    (void)arg0;
    return *(uint32_t *)(arg0);
}
// @lift 008E4140
// @this ecx
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot197_00A14C94(Font *self, uint32_t arg0)
{
    *(uint32_t *)(*(uint32_t *)(arg0)) = self->field_34;
    return 0;
}
// @lift 008E42A0
// @this eax
// @class Font
// @branches 0
// @indirect 1
// @extra 0x40 (members reached through another base register or lea)
uint32_t Font__vslot159_00A14C94(Font *self)
{
    ((GuestFn2)(self->field_1C))((uintptr_t)(0), (uintptr_t)((uintptr_t)0 /*esi*/));
    self->field_40 = 1;
    return 0;
}
// @lift 008E4A40
// @this ecx
// @class Font
// @branches 0
// @indirect 0
// @delegated 0x34 (reached through a secondary base pointer, not through self)
uint32_t Font__vslot113_00A14C94(Font *self)
{
    return self->field_34;
}
// @lift 008E4A50
// @this ecx
// @class Font
// @branches 0
// @indirect 1
uint32_t Font__vslot151_00A14C94(Font *self, uint32_t arg0)
{
    uint32_t t0 = ((GuestFn0)(*(uint32_t *)(((uint8_t *)(*(uint32_t *)(self->field_138)) + 0x24))))();
    *(uint32_t *)(*(uint32_t *)(arg0)) = t0;
    return 0;
}
// @lift 008E4A70
// @this ecx
// @class Font
// @branches 0
// @indirect 1
uint32_t Font__vslot149_00A14C94(Font *self, uint32_t arg0)
{
    uint32_t t0 = ((GuestFn0)(*(uint32_t *)(((uint8_t *)(*(uint32_t *)(self->field_138)) + 0x1c))))();
    *(uint32_t *)(*(uint32_t *)(arg0)) = t0;
    return 0;
}
// @lift 008E4AB0
// @class Font
// @branches 0
// @indirect 0
void Font__vslot147_00A14C94()
{
}
// @lift 008E4AF0
// @class Font
// @branches 0
// @indirect 0
void Font__vslot112_00A14C94(Font *self)
{
    table_dispatch_008E9360(self);
}
// @lift 008E6050
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot64_00A14C94()
{
    return 0;
}
// @lift 008E6060
// @class Font
// @branches 0
// @indirect 0
void Font__vslot63_00A14C94()
{
    /* unhandled: _ft0 = c->fpu_top; */
}
// @lift 008E6070
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot62_00A14C94()
{
    return 0;
}
// @lift 008E6080
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot61_00A14C94()
{
    return 0;
}
// @lift 008E6090
// @class Font
// @branches 0
// @indirect 0
void Font__vslot60_00A14C94()
{
    /* unhandled: _ft0 = c->fpu_top; */
}
// @lift 008E60A0
// @class Font
// @branches 0
// @indirect 0
void Font__vslot59_00A14C94()
{
    /* unhandled: _ft0 = c->fpu_top; */
}
// @lift 008E60B0
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot58_00A14C94()
{
    return 0;
}
// @lift 008E60C0
// @class Font
// @branches 0
// @indirect 0
void Font__vslot57_00A14C94()
{
    /* unhandled: _ft0 = c->fpu_top; */
}
// @lift 008E60D0
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot56_00A14C94()
{
    return 0;
}
// @lift 008E60E0
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot55_00A14C94()
{
    return 0;
}
// @lift 008E60F0
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot54_00A14C94()
{
    return 0;
}
// @lift 008E6100
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot53_00A14C94()
{
    return 0;
}
// @lift 008E6110
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot52_00A14C94()
{
    return 0;
}
// @lift 008E6120
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot51_00A14C94()
{
    return 0;
}
// @lift 008E6130
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot50_00A14C94()
{
    return 0;
}
// @lift 008E6140
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot49_00A14C94()
{
    return 1;
}
// @lift 008E6150
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot48_00A14C94()
{
    return 1;
}
// @lift 008E6160
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot47_00A14C94()
{
    return 0;
}
// @lift 008E6170
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot46_00A14C94()
{
    return 0;
}
// @lift 008E6180
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot45_00A14C94()
{
    return 0;
}
// @lift 008E6190
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot44_00A14C94()
{
    return 0;
}
// @lift 008E61A0
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot43_00A14C94()
{
    return 0;
}
// @lift 008E61B0
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot42_00A14C94()
{
    return 0;
}
// @lift 008E61C0
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot41_00A14C94()
{
    return 0;
}
// @lift 008E61D0
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot40_00A14C94()
{
    return 0;
}
// @lift 008E61E0
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot39_00A14C94()
{
    return 0;
}
// @lift 008E61F0
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot38_00A14C94()
{
    return 1;
}
// @lift 008E6200
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot37_00A14C94()
{
    return 0;
}
// @lift 008E6210
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot36_00A14C94()
{
    return 0;
}
// @lift 008E6360
// @this ecx
// @class Font
// @branches 0
// @indirect 0
// @delegated 0x34 (reached through a secondary base pointer, not through self)
uint32_t Font__vslot31_00A14C94(Font *self)
{
    return self->field_34;
}
// @lift 008E6370
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot30_00A14C94()
{
    return 0;
}
// @lift 008E6380
// @this ecx
// @class Font
// @branches 0
// @indirect 1
uint32_t Font__vslot109_00A14C94(Font *self)
{
    uint32_t local_0;
    (void)local_0;
    uint32_t t0 = ((GuestFn1)(*(uint32_t *)(((uint8_t *)(*(uint32_t *)(self->field_30)) + 0x18))))((uintptr_t)(5));
    *(uint32_t *)(*(uint32_t *)(local_0)) = t0;
    return 0;
}
// @lift 008E63A0
// @this ecx
// @class Font
// @branches 0
// @indirect 1
uint32_t Font__vslot107_00A14C94(Font *self)
{
    uint32_t local_0;
    (void)local_0;
    uint32_t t0 = ((GuestFn1)(*(uint32_t *)(((uint8_t *)(*(uint32_t *)(self->field_30)) + 0x18))))((uintptr_t)(9));
    *(uint32_t *)(*(uint32_t *)(local_0)) = t0;
    return 0;
}
// @lift 008E63C0
// @this ecx
// @class Font
// @branches 0
// @indirect 1
uint32_t Font__vslot105_00A14C94(Font *self)
{
    uint32_t local_0;
    (void)local_0;
    uint32_t t0 = ((GuestFn1)(*(uint32_t *)(((uint8_t *)(*(uint32_t *)(self->field_30)) + 0x18))))((uintptr_t)(8));
    *(uint32_t *)(*(uint32_t *)(local_0)) = t0;
    return 0;
}
// @lift 008E63E0
// @this ecx
// @class Font
// @branches 0
// @indirect 1
uint32_t Font__vslot103_00A14C94(Font *self)
{
    uint32_t local_0;
    (void)local_0;
    uint32_t t0 = ((GuestFn1)(*(uint32_t *)(((uint8_t *)(*(uint32_t *)(self->field_30)) + 0x18))))((uintptr_t)(6));
    *(uint32_t *)(*(uint32_t *)(local_0)) = t0;
    return 0;
}
// @lift 008E6400
// @this ecx
// @class Font
// @branches 0
// @indirect 1
uint32_t Font__vslot101_00A14C94(Font *self)
{
    uint32_t local_0;
    (void)local_0;
    uint32_t t0 = ((GuestFn1)(*(uint32_t *)(((uint8_t *)(*(uint32_t *)(self->field_30)) + 0x18))))((uintptr_t)(7));
    *(uint32_t *)(*(uint32_t *)(local_0)) = t0;
    return 0;
}
// @lift 008E6420
// @this esp
// @class Font
// @branches 0
// @indirect 1
// @delegated 0x8 (reached through a secondary base pointer, not through self)
// @extra 0x30 (members reached through another base register or lea)
uint32_t Font__vslot100_00A14C94(Font *self, uint32_t arg0, uint32_t arg1)
{
    return ((GuestFn3)(*(uint32_t *)(((uint8_t *)(*(uint32_t *)(self->field_30)) + 0x20))))((uintptr_t)(3), (uintptr_t)(*(uint32_t *)(arg0)), (uintptr_t)(*(uint32_t *)(arg1)));
}
// @lift 008E6440
// @this ecx
// @class Font
// @branches 0
// @indirect 1
uint32_t Font__vslot98_00A14C94(Font *self)
{
    uint32_t local_0;
    (void)local_0;
    uint32_t t0 = ((GuestFn1)(*(uint32_t *)(((uint8_t *)(*(uint32_t *)(self->field_30)) + 0x18))))((uintptr_t)(3));
    *(uint32_t *)(*(uint32_t *)(local_0)) = t0;
    return 0;
}
// @lift 008E6460
// @this ecx
// @class Font
// @branches 0
// @indirect 1
uint32_t Font__vslot96_00A14C94(Font *self)
{
    uint32_t local_0;
    (void)local_0;
    uint32_t t0 = ((GuestFn1)(*(uint32_t *)(((uint8_t *)(*(uint32_t *)(self->field_30)) + 0x18))))((uintptr_t)(4));
    *(uint32_t *)(*(uint32_t *)(local_0)) = t0;
    return 0;
}
// @lift 008E6480
// @this ecx
// @class Font
// @branches 0
// @indirect 1
uint32_t Font__vslot94_00A14C94(Font *self)
{
    uint32_t local_0;
    (void)local_0;
    uint32_t t0 = ((GuestFn1)(*(uint32_t *)(((uint8_t *)(*(uint32_t *)(self->field_30)) + 0x18))))((uintptr_t)(0xa));
    *(uint32_t *)(*(uint32_t *)(local_0)) = t0;
    return 0;
}
// @lift 008E64A0
// @this ecx
// @class Font
// @branches 0
// @indirect 1
uint32_t Font__vslot92_00A14C94(Font *self)
{
    uint32_t local_0;
    (void)local_0;
    uint32_t t0 = ((GuestFn1)(*(uint32_t *)(((uint8_t *)(*(uint32_t *)(self->field_30)) + 0x18))))((uintptr_t)(1));
    *(uint32_t *)(*(uint32_t *)(local_0)) = t0;
    return 0;
}
// @lift 008E64C0
// @this ecx
// @class Font
// @branches 0
// @indirect 1
uint32_t Font__vslot90_00A14C94(Font *self)
{
    uint32_t local_0;
    (void)local_0;
    uint32_t t0 = ((GuestFn1)(*(uint32_t *)(((uint8_t *)(*(uint32_t *)(self->field_30)) + 0x18))))((uintptr_t)(0));
    *(uint32_t *)(*(uint32_t *)(local_0)) = t0;
    return 0;
}
// @lift 008E6500
// @class Font
// @branches 0
// @indirect 0
void Font__vslot89_00A14C94()
{
}
// @lift 008E6510
// @this ecx
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot35_00A14C94(Font *self)
{
    self->field_34 = 1;
    return 0;
}
// @lift 008E6A40
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot88_00A14C94()
{
    return 0x80000014;
}
// @lift 008E6A50
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot87_00A14C94()
{
    return 0x80000014;
}
// @lift 008E6A90
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot83_00A14C94()
{
    return 0;
}
// @lift 008E6AA0
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot82_00A14C94()
{
    return 0;
}
// @lift 008E6AB0
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot81_00A14C94()
{
    return 0;
}
// @lift 008E6AC0
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot80_00A14C94()
{
    return 0;
}
// @lift 008E6AD0
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot79_00A14C94()
{
    return 0;
}
// @lift 008E6AF0
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot78_00A14C94()
{
    return 0;
}
// @lift 008E6B00
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot76_00A14C94()
{
    return 0;
}
// @lift 008E6B10
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot75_00A14C94()
{
    return 0;
}
// @lift 008E6B20
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot74_00A14C94()
{
    return 0;
}
// @lift 008E6B30
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot73_00A14C94()
{
    return 0;
}
// @lift 008E6B40
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot72_00A14C94()
{
    return 0x80000014;
}
// @lift 008E6B50
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot70_00A14C94()
{
    return 0;
}
// @lift 008E6B60
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot69_00A14C94()
{
    return 0;
}
// @lift 008E6B70
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot71_00A14C94()
{
    return 0x80000014;
}
// @lift 008E6B80
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot68_00A14C94()
{
    return 0x80000014;
}
// @lift 008E6B90
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot67_00A14C94()
{
    return 0x80000014;
}
// @lift 008E6BA0
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot66_00A14C94()
{
    return 0;
}
// @lift 008E6BB0
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot65_00A14C94()
{
    return 0;
}
// @lift 008E8CA0
// @this ecx
// @class Font
// @branches 0
// @indirect 0
// @delegated 0x48 (reached through a secondary base pointer, not through self)
uint32_t Font__vslot146_00A14C94(Font *self, uint32_t arg0)
{
    (void)arg0;
    return self->field_48;
}
// @lift 008E8DB0
// @this ecx
// @class Font
// @branches 0
// @indirect 0
// @delegated 0x134 (reached through a secondary base pointer, not through self)
uint32_t Font__vslot143_00A14C94(Font *self)
{
    return self->field_134;
}
// @lift 008E8DC0
// @this ecx
// @class Font
// @branches 0
// @indirect 0
// @delegated 0x124 (reached through a secondary base pointer, not through self)
void Font__vslot142_00A14C94()
{
    /* unhandled: _ft0 = c->fpu_top; */
}
// @lift 008E8DD0
// @this ecx
// @class Font
// @branches 0
// @indirect 0
// @delegated 0xF0 (reached through a secondary base pointer, not through self)
void Font__vslot141_00A14C94()
{
    /* unhandled: _ft0 = c->fpu_top; */
}
// @lift 008E8DE0
// @this ecx
// @class Font
// @branches 0
// @indirect 0
// @delegated 0x30 (reached through a secondary base pointer, not through self)
uint32_t Font__vslot140_00A14C94(Font *self)
{
    return ((self->field_30 & 0xFFFFFF00u) | (*(uint8_t *)(((uint8_t *)(self->field_30) + 0x38)) & 0xFFu));
}
// @lift 008E8DF0
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot138_00A14C94()
{
    return 0;
}
// @lift 008E8EB0
// @this ecx
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot133_00A14C94(Font *self)
{
    self->field_C8 = self->field_C8;
    return 0;
}
// @lift 008E8F90
// @this esp
// @class Font
// @branches 0
// @indirect 0
// @delegated 0x8 (reached through a secondary base pointer, not through self)
uint32_t Font__vslot131_00A14C94(uint32_t arg0)
{
    return Font__helper_008DD560(*(uint32_t *)(arg0), (uintptr_t)0 /*esi*/);
}
// @lift 008E91B0
// @this ecx
// @class Font
// @branches 0
// @indirect 0
// @delegated 0xCC (reached through a secondary base pointer, not through self)
uint32_t Font__vslot120_00A14C94()
{
    return 0;
}
// @lift 008E91C0
// @this ecx
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot119_00A14C94(Font *self, uint32_t arg0)
{
    self->field_DC = *(uint32_t *)(arg0);
    self->field_DA = 1;
    return 0;
}
// @lift 008E91E0
// @this ecx
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot118_00A14C94(Font *self, uint32_t arg0)
{
    self->field_DC = *(uint32_t *)(arg0);
    self->field_D8 = 1;
    return 0;
}
// @lift 008E9200
// @this ecx
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot117_00A14C94(Font *self)
{
    self->field_34 = 1;
    return 0;
}
// @lift 008E9210
// @this edi
// @class Font
// @branches 0
// @indirect 6
// @delegated 0x4,0x8,0x14,0x18,0x1C,0x20,0x24,0x28,0x2C (reached through a secondary base pointer, not through self)
// @extra 0x44,0x88,0x120,0x124,0x130 (members reached through another base register or lea)
uint32_t Font__vslot115_00A14C94(Font *self)
{
    uint32_t local_0;
    (void)local_0;
    uint32_t local_32;
    (void)local_32;
    double fp0 = 0;
    /* unhandled: XMM _r_xmm0; */
    ((GuestFn3)(self->field_88))((uintptr_t)(0), (uintptr_t)((uintptr_t)0 /*edi*/), (uintptr_t)((uintptr_t)0 /*esi*/));
    /* unhandled: _ft0 = c->fpu_top; */
    *(float *)(*(uint32_t *)(local_0)) = fp0;
    ((GuestFn1)(self->field_88))((uintptr_t)(3));
    /* unhandled: _ft0 = c->fpu_top; */
    *(float *)(((uint8_t *)(*(uint32_t *)(local_0)) + 0x20)) = fp0;
    ((GuestFn1)(self->field_88))((uintptr_t)(4));
    /* unhandled: _ft0 = c->fpu_top; */
    *(float *)(((uint8_t *)(*(uint32_t *)(local_0)) + 0x24)) = fp0;
    *(uint32_t *)(((uint8_t *)(*(uint32_t *)(local_0)) + 0x1c)) = self->field_130;
    *(float *)(((uint8_t *)(*(uint32_t *)(local_0)) + 0x4)) = self->field_124;
    *(uint32_t *)(((uint8_t *)(*(uint32_t *)(local_0)) + 0x14)) = 4;
    *(uint32_t *)(((uint8_t *)(*(uint32_t *)(local_0)) + 0x18)) = 4;
    ((GuestFn2)(self->field_44))((uintptr_t)(((uint8_t *)(*(uint32_t *)(local_0)) + 0xc)), (uintptr_t)(((uint8_t *)(*(uint32_t *)(local_0)) + 0x10)));
    /* unhandled: wrss((local_32), _r_xmm0.f32[0]); */
    ((GuestFn1)(*(uint32_t *)(g_A58AB8)))((uintptr_t)(self));
    /* unhandled: _ft0 = c->fpu_top; */
    /* unhandled: local_32 = (uint32_t)(nf_add(local_32, 0x4u, 4)); */
    *(float *)(((uint8_t *)(*(uint32_t *)(local_0)) + 0x8)) = (fp0 * *(float *)(g_A8CFE4));
    *(uint32_t *)(((uint8_t *)(*(uint32_t *)(local_0)) + 0x28)) = 4;
    ((GuestFn1)(self->field_88))((uintptr_t)(2));
    /* unhandled: _ft0 = c->fpu_top; */
    *(float *)(((uint8_t *)(*(uint32_t *)(local_0)) + 0x2c)) = fp0;
    self->field_120 = 0;
    return 0;
}
// @lift 008EA7B0
// @this esi
// @class Font
// @branches 0
// @indirect 0
uint32_t table_dispatch_008EA7B0(Font *self)
{
    Font_helper_Font_008ED470(self, self->field_60, (uintptr_t)0 /*esi*/);
    Font_helper_Font_008ED470(self->field_64, self->field_64);
    Font_helper_Font_008ED470(self->field_64, self->field_68);
    self->field_60 = 4;
    self->field_64 = 4;
    self->field_68 = 4;
    self->field_78 = 4;
    self->field_3C = 1;
    return 4;
}
// @lift 008EBAA0
// @this esi
// @class Font
// @branches 0
// @indirect 3
// @delegated 0x4,0x8,0x24,0x30,0x34 (reached through a secondary base pointer, not through self)
uint32_t Font__helper_008EBAA0()
{
    uint32_t local_8;
    (void)local_8;
    uint32_t local_12;
    (void)local_12;
    /* unhandled: XMM _r_xmm0; */
    *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*esi*/) + 0x30)) = (uintptr_t)0 /*eax*/;
    ((GuestFn1)(*(uint32_t *)(((uint8_t *)(*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*esi*/) + 0x34))) + 0x4))))((uintptr_t)(*(uint32_t *)((uintptr_t)0 /*eax*/)));
    *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*esi*/) + 0x4)) = *(uint32_t *)(*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*esi*/) + 0x30)));
    *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*esi*/) + 0x8)) = *(uint32_t *)(((uint8_t *)(*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*esi*/) + 0x30))) + 0x4));
    *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*esi*/) + 0x24)) = *(uint32_t *)(((uint8_t *)((uintptr_t)0 /*esi*/) + 0x30));
    /* unhandled: wrss((local_8), _r_xmm0.f32[0]); */
    ((GuestFn1)(*(uint32_t *)(((uint8_t *)(*(uint32_t *)((uintptr_t)0 /*esi*/)) + 0x1c))))((uintptr_t)(*(uint32_t *)(*(uint32_t *)(((uint8_t *)((uintptr_t)0 /*esi*/) + 0x30)))));
    /* unhandled: wrss((local_12), _r_xmm0.f32[0]); */
    ((GuestFn1)(*(uint32_t *)(((uint8_t *)(*(uint32_t *)((uintptr_t)0 /*esi*/)) + 0x20))))((uintptr_t)((uintptr_t)0 /*esi*/));
    return 0;
}
// @lift 008EF320
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot28_00A14C94()
{
    return 0;
}
// @lift 008EF330
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot27_00A14C94()
{
    return 0;
}
// @lift 008EF340
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot25_00A14C94()
{
    return 0;
}
// @lift 008EF350
// @class Font
// @branches 0
// @indirect 0
uint32_t Font__vslot24_00A14C94()
{
    return 0;
}
// ---------------------------------------------------------------------------
// External callees (outside this chunk; exact MAPPING/externals names).
// ---------------------------------------------------------------------------
uint32_t Font__helper_004C3650(Font *, FontSource *); // 004C3650
uint32_t Font__helper_004C3C50(Font *, FontSource *); // 004C3C50
uint32_t UpdateInfo__helper_004C4210(Font *, uint32_t, uint32_t); // 004C4210
uint32_t vfx_type_update_kernel_004C48E0(uint32_t, uint32_t *, uint32_t); // 004C48E0
uint32_t vfx_type_update_kernel_004C4A40(uint32_t, uint32_t *, uint32_t); // 004C4A40
uint32_t UpdateInfo__helper_004C6AA0(Font *, uint32_t); // 004C6AA0
uint32_t Quad__helper_0089A410(uint32_t, uint32_t, uint32_t); // 004C89A410
    namespace effect {
uint32_t vfx_matrix_batch_kernel_004C85D0(uint32_t, uint32_t, uint32_t); // 004C85D0
    }
uint32_t effect__member_004D35E0(Font *); // 004D35E0
uint32_t render_basis_from_three_vec3(float *); // 008997A0
uint32_t mat4x3_identity_fill(float *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t); // 0089A530
    namespace math {
 uint32_t geometry_query_leaf(uint32_t, uint32_t); 
    }
uint32_t network__member_008A5270(uint32_t); // 008A5270
uint32_t network__member_004DB740(uint32_t, uint32_t, uint32_t, uint32_t); // 004DB740
uint32_t effect__helper_004D6DF0(Font *); // 004D6DF0
    namespace crt {
 int32_t ftol2(float); 
    }
// Renderer/update context reached through Font::field_04 (partial view: only
// the members these functions touch).
struct FontUpdateCtx {
    uint8_t pad_00[0x10];
    uint32_t field_10; // +0x10
    uint32_t field_14; // +0x14
    uint8_t pad_18[0x34];
    uint32_t field_4C; // +0x4C update mode (0/1 dispatched by the helpers)
    uint32_t field_50; // +0x50
    uint32_t field_54; // +0x54 mode used by 004D28C0
    uint32_t field_58; // +0x58
    uint8_t pad_5C[4];
    float field_60; // +0x60
    float field_64; // +0x64
    uint32_t field_68; // +0x68
    uint8_t pad_6C[0xC];
    uint32_t field_74; // +0x74
    uint32_t field_78; // +0x78
    uint32_t field_7C; // +0x7C
    uint32_t field_80; // +0x80
    uint8_t pad_80[0x10];
    uint32_t field_8C; // +0x8C
    uint8_t pad_90[8];
    uint32_t field_98; // +0x98
    uint8_t pad_9C[0x20];
    uint32_t field_BC; // +0xBC
    uint8_t field_100; // +0x100
    uint8_t pad_101[0x2F];
    uint8_t field_130; // +0x130
};
// Secondary context reached through Font::field_08.
struct FontSecondaryCtx {
    uint8_t pad_00[0x100];
    uint8_t field_100; // +0x100
    uint8_t pad_101[0x2F];
    uint8_t field_130; // +0x130
};
// In-chunk callees declared by Font.h; the ones below are defined later in
// this file or in other chunks of the batch.
// ---------------------------------------------------------------------------
// 004C2A60 - font update entry: runs the vtable-driven or data-driven update,
// then refreshes the "done" flag.
// ---------------------------------------------------------------------------
// @lift 004C2A60
// @this esi
// @class Font
// @branches 3
// @indirect 3
// @extra 0x0 (vptr read as [this], no offset form in the lift)
void Font__member_004C2A60(Font *self, FontSource *arg0)
{
    if (self->field_98 != 0)
        return;
    uint32_t *vt = (uint32_t *)self->field_00;
    if (((uint32_t (*)(Font *))vt[1])(self)) {
        Font *child = (Font *)((uint32_t (*)(Font *))vt[2])(self);
        uint32_t *cvt = (uint32_t *)child->field_00;
        ((void (*)(FontSource *))cvt[2])(arg0);
        Font__helper_004C2C70(self, (uint32_t)(uintptr_t)arg0);
    } else if (arg0->src_flag != 0) {
        Font__helper_004C2B40(self, arg0);
        Font__helper_004C2C70(self, (uint32_t)(uintptr_t)arg0);
        Font__helper_004C3650(self, arg0);
        Font__helper_004D2760((Font *)arg0);
        self->field_D9 = 1;
        self->field_DC = arg0->src_delta;
    } else {
        Font__helper_004C2B40(self, arg0);
        Font__helper_004C2C70(self, (uint32_t)(uintptr_t)arg0);
        Font__helper_004C3650(self, arg0);
        Font__helper_004C32A0(self, (Font *)arg0);
        Font__helper_004C3C50(self, arg0);
    }
    Font__helper_004D2760((Font *)arg0);
    self->field_98 = Font__helper_004C3820(self);
    Font__helper_004D0EB0(self);
}
// ---------------------------------------------------------------------------
// 004C2B40 - advances the fractional glyph advance over the parallel arrays and
// flushes full quads through Font__glyph_quad_004C4410/004C4210.
// ---------------------------------------------------------------------------
// @lift 004C2B40
// @this esi
// @class Font
// @branches 8
// @indirect 0
void Font__helper_004C2B40(Font *self, FontSource *src)
{
    uint32_t base = self->field_A8;
    uint32_t end = self->field_A4 + base;
    uint32_t *links = (uint32_t *)self->field_AC;
    if (base == end)
        return;
    uint32_t count = end - base;
    do {
        float f = src->src_speed * (float)g_A176A0 + self->field_D4;
        int32_t whole = crt::ftol2(f); // 008F1A20
        self->field_D4 = f - (float)whole; // fisub
        if (whole > 0) {
            uint32_t bx = ((int32_t)whole < (int32_t)self->field_B0)
                              ? (uint32_t)whole : self->field_B0;
            int32_t filled = (int32_t)self->field_BC - (int32_t)self->field_B0 + (int32_t)bx;
            if (filled > 0) {
                Font__glyph_quad_004C4410(self, self->field_BC, self->field_B0, (FontGlyph *)*links);
                Font__glyph_quad_004C4410(self, 0, (uint32_t)filled, (FontGlyph *)*links);
                UpdateInfo__helper_004C4210(self, self->field_BC, self->field_B0);
                UpdateInfo__helper_004C4210(self, 0, (uint32_t)filled);
            } else {
                Font__glyph_quad_004C4410(self, self->field_BC,
                                          self->field_BC + bx, (FontGlyph *)*links);
                UpdateInfo__helper_004C4210(self, self->field_BC, self->field_BC + bx);
            }
            self->field_BC += bx;
            while ((int32_t)self->field_BC >= (int32_t)self->field_B0)
                self->field_BC -= self->field_B0;
            self->field_B4 += bx;
            if ((int32_t)self->field_B4 >= (int32_t)self->field_B0)
                self->field_B4 = self->field_B0;
        }
        links++;
        count--;
    } while (count != 0);
}
// ---------------------------------------------------------------------------
// 004C2C70 - flushes the pending quads of one entry through
// vfx_matrix_batch_004C4520.
// ---------------------------------------------------------------------------
// @lift 004C2C70
// @this esi
// @class Font
// @branches 1
// @indirect 0
uint32_t Font__helper_004C2C70(Font *self, uint32_t arg0)
{
    uint32_t a = self->field_B4;
    uint32_t *entry = (uint32_t *)self->field_C8;
    self->field_B8 = 0;
    if (a == self->field_B0) {
        uint32_t r = vfx_matrix_batch_004C4520(self->field_BC, entry, self, arg0, self->field_BC);
        uint32_t index = self->field_BC;
        self->field_B8 += r;
        uint32_t slot = self->field_B8;
        r = vfx_matrix_batch_004C4520(slot, (uint32_t *)((uint8_t *)entry + slot * 4),
                                      self, arg0, index);
        self->field_B8 += r;
        return r;
    }
    uint32_t r = vfx_matrix_batch_004C4520(a, entry, self, arg0, a);
    self->field_B8 += r;
    return r;
}
// ---------------------------------------------------------------------------
// 004C32A0 - per-record transform/interpolation pass over the quad records.
// Matrix source is assembled with mat4x3_identity_fill and queried with
// math::geometry_query_leaf; the x87 tail is a linear interpolation of the
// four components (operand order is an interpretation, see NOTE).
// ---------------------------------------------------------------------------
// @lift 004C32A0
// @this ebx (object argument; ecx is the method receiver)
// @class Font
// @branches 6
// @indirect 0
// @delegated 0xD0,0xD4,0xD8,0xDC (written through the rebound sub-object at +0xC0)
void Font__helper_004C32A0(Font *self, Font *arg0)
{
    if (arg0->field_0C != 0) {
        FontSubObject *p = (FontSubObject *)arg0->field_C0;
        uint32_t basis[4];
        render_basis_from_three_vec3((float *)basis); // 008997A0
        p->sub_D0 = basis[0];
        p->sub_D4 = basis[1];
        p->sub_D8 = basis[2];
        p->sub_DC = basis[3];
        return;
    }
    FontSecondaryCtx *sctx = (FontSecondaryCtx *)self->field_08;
    uint32_t i = 0;
    if (sctx->field_100 == 1) {
        if ((int32_t)self->field_B8 <= 0)
            return;
        do {
            uint32_t r = ((uint32_t *)self->field_C8)[i];
            FontGlyph *g = (FontGlyph *)(self->field_C0 + r * 0x164);
            FontQuad *q = (FontQuad *)(self->field_C4 + r * 0xE4);
            uint32_t block[0x10];
            for (int k = 0; k < 0x10; k++)
                block[k] = ((uint32_t *)g)[k];
            // original ABI: edi = &block, esi = quad record, [esp] = render ctx
            vfx_type_update_kernel_004C48E0(self->field_04, block, (uint32_t)(uintptr_t)q);
            {
                FontUpdateCtx *ctx = (FontUpdateCtx *)self->field_04;
                float dst[0x18];
                mat4x3_identity_fill(dst, g->glyph_E0 + 0x90, g->glyph_E0 + 0xD0,
                                     (uint32_t)(uintptr_t)g + 0x40, (uint32_t)(uintptr_t)g + 0x80,
                                     ctx->field_50);
                math::geometry_query_leaf((uint32_t)(uintptr_t)&g->glyph_90, (uint32_t)(uintptr_t)block);
                uint32_t basis[4];
                render_basis_from_three_vec3((float *)basis);
                g->glyph_D0 = basis[0];
                g->glyph_D4 = basis[1];
                g->glyph_D8 = basis[2];
                g->glyph_DC = basis[3];
                float k1 = ctx->field_64;
                // NOTE: x87 operand order interpreted as out = (1-k)*m + k*prev.
                g->glyph_E8 = (1.0f - k1) * g->glyph_B4 + g->glyph_E8 * k1;
                g->glyph_EC = (1.0f - k1) * g->glyph_B8 + g->glyph_EC * k1;
                g->glyph_F0 = (1.0f - k1) * g->glyph_BC + g->glyph_F0 * k1;
                g->glyph_F4 = (1.0f - ctx->field_60) * g->glyph_C0 + g->glyph_F4 * ctx->field_60;
            }
            i++;
        } while ((int32_t)i < (int32_t)self->field_B8);
        return;
    }
    if ((int32_t)self->field_B8 <= 0)
        return;
    do {
        uint32_t r = ((uint32_t *)self->field_C8)[i];
        FontGlyph *g = (FontGlyph *)(self->field_C0 + r * 0x164);
        FontQuad *q = (FontQuad *)(self->field_C4 + r * 0xE4);
        uint32_t block[0x10];
        for (int k = 0; k < 0x10; k++)
            block[k] = ((uint32_t *)g)[k];
        vfx_type_update_kernel_004C4A40(self->field_04, block, (uint32_t)(uintptr_t)q);
        {
            FontUpdateCtx *ctx = (FontUpdateCtx *)self->field_04;
            float dst[0x18];
            mat4x3_identity_fill(dst, g->glyph_E0 + 0x90, g->glyph_E0 + 0xD0,
                                 (uint32_t)(uintptr_t)g + 0x40, (uint32_t)(uintptr_t)g + 0x80,
                                 ctx->field_50);
            math::geometry_query_leaf((uint32_t)(uintptr_t)&g->glyph_90, (uint32_t)(uintptr_t)block);
            uint32_t basis[4];
            render_basis_from_three_vec3((float *)basis);
            g->glyph_D0 = basis[0];
            g->glyph_D4 = basis[1];
            g->glyph_D8 = basis[2];
            g->glyph_DC = basis[3];
            float k1 = ctx->field_64;
            g->glyph_E8 = (1.0f - k1) * g->glyph_B4 + g->glyph_E8 * k1;
            g->glyph_EC = (1.0f - k1) * g->glyph_B8 + g->glyph_EC * k1;
            g->glyph_F0 = (1.0f - k1) * g->glyph_BC + g->glyph_F0 * k1;
            g->glyph_F4 = (1.0f - ctx->field_60) * g->glyph_C0 + g->glyph_F4 * ctx->field_60;
        }
        i++;
    } while ((int32_t)i < (int32_t)self->field_B8);
}
// ---------------------------------------------------------------------------
// 004C3820 - update-mode predicate: true when the ring/array state is settled.
// ---------------------------------------------------------------------------
// @lift 004C3820
// @this ecx
// @class Font
// @branches 7
// @indirect 0
uint8_t Font__helper_004C3820(Font *self)
{
    FontUpdateCtx *ctx = (FontUpdateCtx *)self->field_04;
    switch (ctx->field_4C) {
    case 0:
        if (self->field_0C != 0) {
            if (self->field_A8 != self->field_9C + self->field_A8)
                return 0;
            return self->field_B8 == 0;
        }
        if (self->field_A8 != self->field_9C + self->field_A8)
            return 0;
        if (self->field_C4 != self->field_C4 + self->field_B4 * 0xE4)
            return 0;
        return self->field_B4 != 0;
    case 1:
        if (self->field_A8 != self->field_9C + self->field_A8)
            return 0;
        return (uint8_t)effect__helper_004D6DF0(self);
    default:
        return 0;
    }
}
// ---------------------------------------------------------------------------
// 004C4410 - fills a run of glyph records from one source record and registers
// them with the renderer.
// ---------------------------------------------------------------------------
// @lift 004C4410
// @this none
// @class Font
// @branches 4
// @indirect 0
void Font__glyph_quad_004C4410(Font *self, uint32_t start, uint32_t end, FontGlyph *src)
{
    if (src == 0)
        goto tail;
    {
        uint32_t *first = (uint32_t *)(self->field_C0 + start * 0x164);
        uint32_t *last = (uint32_t *)(self->field_C0 + end * 0x164);
        if (first == last)
            goto tail;
        FontGlyph *dst = (FontGlyph *)first;
        do {
            if (first != 0)
                network__member_008A5270((uint32_t)(uintptr_t)first); // 008A5270
            dst->glyph_A0 = (uint32_t)(uintptr_t)src;
            for (int k = 0; k < 0x10; k++)
                ((uint32_t *)dst)[k] = ((uint32_t *)src)[0x90 / 4 + k]; // rep movsd
            {
                FontUpdateCtx *ctx = (FontUpdateCtx *)self->field_04;
                Quad__helper_0089A410((uint32_t)(uintptr_t)ctx,
                                              ctx->field_54, (uint32_t)(uintptr_t)dst);
            }
            {
                uint32_t basis[4];
                render_basis_from_three_vec3((float *)basis); // 008997A0
                dst->glyph_40 = basis[0];
                dst->glyph_44 = basis[1];
                dst->glyph_48 = basis[2];
                dst->glyph_4C = basis[3];
                uint32_t r40 = *(uint32_t *)&dst->glyph_40;
                uint32_t r48 = *(uint32_t *)&dst->glyph_48;
                dst->glyph_90 = *(float *)&r40;
                uint32_t r4C = *(uint32_t *)&dst->glyph_4C;
                for (int k = 0; k < 0x10; k++)
                    ((uint32_t *)dst)[0x50 / 4 + k] = ((uint32_t *)dst)[k]; // rep movsd
                dst->glyph_94 = dst->glyph_44;
                dst->glyph_98 = *(float *)&r48;
                dst->glyph_9C = *(float *)&r4C;
            }
            first = (uint32_t *)((uint8_t *)first + 0x164);
            dst = (FontGlyph *)((uint8_t *)dst + 0x164);
        } while (first != last);
    }
tail:
    UpdateInfo__helper_004C6AA0(self, start);
}
// ---------------------------------------------------------------------------
// 004C4520 - selects visible glyphs in [index, endIndex) and submits their
// quads; returns how many were submitted.
// Original ABI: eax = index, ecx = array entry, stack = (Font*, arg1, endIndex).
// ---------------------------------------------------------------------------
// @lift 004C4520
// @this none
// @class Font
// @branches 4
// @indirect 0
uint32_t vfx_matrix_batch_004C4520(uint32_t index, uint32_t *arrayEntry, Font *self,
                                   uint32_t arg1, uint32_t endIndex)
{
    FontGlyph *g = (FontGlyph *)(self->field_C0 + index * 0x164);
    FontQuad *q = (FontQuad *)(self->field_C4 + index * 0xE4);
    uint32_t count = 0;
    if (index == endIndex)
        return 0;
    while (index != endIndex) {
        FontUpdateCtx *ctx = (FontUpdateCtx *)self->field_04;
        uint32_t owner = g->glyph_E0;
        if (*(uint8_t *)(uintptr_t)(owner + 0xE4) == 0) {
            if (ctx->field_4C != 0)
                goto next;
            g->glyph_E4 = 0;
            goto next;
        }
        *arrayEntry = index;
        effect::vfx_matrix_batch_kernel_004C85D0((uint32_t)(uintptr_t)ctx, arg1,
                                                 (uint32_t)(uintptr_t)q);
        arrayEntry++;
        count++;
    next:
        index++;
        g = (FontGlyph *)((uint8_t *)g + 0x164);
        q = (FontQuad *)((uint8_t *)q + 0xE4);
    }
    return count;
}
// ---------------------------------------------------------------------------
// 004C45D0 - walks the glyph table and dispatches on the per-glyph kind byte.
// The dispatch table is at 0x4C465C, indexed by the byte at 0x4C466B.
// ---------------------------------------------------------------------------
// @lift 004C45D0
// @this ebx
// @class Font
// @branches 7
// @indirect 0
// @extra 0x18 (int16 index array reached with lea)
void Font__helper_004C45D0(Font *self)
{
    if (self->field_CC == 0)
        return;
    FontUpdateCtx *ctx = (FontUpdateCtx *)self->field_04;
    uint32_t count = ctx->field_10;
    uint16_t *indices = &self->field_18;
    uint32_t *table = (uint32_t *)ctx->field_14;
    for (uint32_t i = 0; i < count; i++) {
        uint32_t entry = table[i];
        uint8_t kind = *(uint8_t *)(*(uint32_t *)entry + 0x4C466B);
        uint32_t p = (uint32_t)(int32_t)(int16_t)indices[i] + self->field_CC;
        switch (kind) {
        case 0:
            Font__helper_004C45D0((Font *)p);
            break;
        case 1: {
            uint32_t obj = *(uint32_t *)(p + 8);
            *(float *)(p + 0x0C) = *(float *)(obj + 0x380);
            *(uint32_t *)(p + 0x10) = 0;
            break;
        }
        default:
            break;
        }
    }
}
// ---------------------------------------------------------------------------
// 004C4CA0 - same update entry as 004C2A60 with the 004CB6D0/004CB820 family.
// ---------------------------------------------------------------------------
// @lift 004C4CA0
// @this esi
// @class Font
// @branches 3
// @indirect 3
// @extra 0x0 (vptr read as [this], no offset form in the lift)
void Font__helper_004C4CA0(Font *self, FontSource *arg0)
{
    if (self->field_98 != 0)
        return;
    uint32_t *vt = (uint32_t *)self->field_00;
    if (((uint32_t (*)(Font *))vt[1])(self)) {
        Font *child = (Font *)((uint32_t (*)(Font *))vt[2])(self);
        uint32_t *cvt = (uint32_t *)child->field_00;
        ((void (*)(FontSource *))cvt[2])(arg0);
        Font__helper_004CB820(self, 0);
    } else if (arg0->src_flag != 0) {
        Font__helper_004CB6D0(self, arg0);
        Font__helper_004CB820(self, 0);
        Font__helper_004D14E0(self, (Font *)arg0);
        Font__helper_004D2760((Font *)arg0);
        self->field_D9 = 1;
        self->field_DC = arg0->src_delta;
    } else {
        Font__helper_004CB6D0(self, arg0);
        Font__helper_004CB820(self, 0);
        Font__helper_004D14E0(self, (Font *)arg0);
        Font__helper_004CBE90(self, (Font *)arg0);
        Font__helper_004D1880(self, (Font *)arg0);
    }
    Font__helper_004D2760((Font *)arg0);
    self->field_98 = Font__helper_004CC230(self);
    Font__helper_004C45D0(self);
}
// ---------------------------------------------------------------------------
// 004C4F40 - clock/advance helper: accumulates delta and re-arms the ring.
// ---------------------------------------------------------------------------
// @lift 004C4F40
// @this esi
// @class Font
// @branches 3
// @indirect 0
void Font__helper_004C4F40(Font *self, FontSource *src)
{
    self->field_110 += src->src_delta;
    if (self->field_B0 != 0)
        return;
    if (src->src_flag != 0) {
        Font__helper_004CEC30(self, src);
        vfx__helper_004CEE70(self, src);
        vfx_curve_billboard_004CEFF0(self, src);
        self->field_114 = 1;
        self->field_118 = src->src_delta;
        self->field_B0 = array30_check_all_004CF1C0(self);
    } else {
        Font__helper_004CEA20(self, src);
        vfx__helper_004CEE70(self, src);
        vfx_curve_billboard_004CEFF0(self, src);
        if ((int32_t)self->field_BC > 0)
            vfx__helper_004CF220(self);
        self->field_B0 = array30_check_all_004CF1C0(self);
    }
}
// ---------------------------------------------------------------------------
// 004C5120 - same update entry with the 0x4D0F70/0x4D10C0 family.
// ---------------------------------------------------------------------------
// @lift 004C5120
// @this esi
// @class Font
// @branches 3
// @indirect 3
// @extra 0x0 (vptr read as [this], no offset form in the lift)
void Font__helper_004C5120(Font *self, FontSource *arg0)
{
    if (self->field_98 != 0)
        return;
    uint32_t *vt = (uint32_t *)self->field_00;
    if (((uint32_t (*)(Font *))vt[1])(self)) {
        Font *child = (Font *)((uint32_t (*)(Font *))vt[2])(self);
        uint32_t *cvt = (uint32_t *)child->field_00;
        ((void (*)(FontSource *))cvt[2])(arg0);
        Font__helper_004D10C0(self);
    } else if (arg0->src_flag != 0) {
        Font__helper_004D0F70(self);
        Font__helper_004D10C0(self);
        Font__helper_004D14E0(self, (Font *)arg0);
        Font__helper_004D2760((Font *)arg0);
        self->field_D9 = 1;
        self->field_DC = arg0->src_delta;
    } else {
        Font__helper_004D0F70(self);
        Font__helper_004D10C0(self);
        Font__helper_004D14E0(self, (Font *)arg0);
        Font__helper_004D1140(self);
        Font__helper_004D1880(self, (Font *)arg0);
    }
    Font__helper_004D2760((Font *)arg0);
    Font__helper_004D16C0(self);
    self->field_98 = (uint8_t)Font__helper_004D0EB0(self);
}
// ---------------------------------------------------------------------------
// 004C51E0 - same update entry with the 0x4D1C00/0x4D1D50 family.
// ---------------------------------------------------------------------------
// @lift 004C51E0
// @this esi
// @class Font
// @branches 3
// @indirect 3
// @extra 0x0 (vptr read as [this], no offset form in the lift)
void Font__helper_004C51E0(Font *self, FontSource *arg0)
{
    if (self->field_98 != 0)
        return;
    uint32_t *vt = (uint32_t *)self->field_00;
    if (((uint32_t (*)(Font *))vt[1])(self)) {
        Font *child = (Font *)((uint32_t (*)(Font *))vt[2])(self);
        uint32_t *cvt = (uint32_t *)child->field_00;
        ((void (*)(FontSource *))cvt[2])(arg0);
        Font__helper_004D1D50(self);
    } else if (arg0->src_flag != 0) {
        Font__helper_004D1C00(self);
        Font__helper_004D1D50(self);
        Font__helper_004D14E0(self, (Font *)arg0);
        Font__helper_004D2760((Font *)arg0);
        self->field_D9 = 1;
        self->field_DC = arg0->src_delta;
    } else {
        Font__helper_004D1C00(self);
        Font__helper_004D1D50(self);
        Font__helper_004D14E0(self, (Font *)arg0);
        Font__helper_004D23C0(self);
        Font__helper_004D1880(self, (Font *)arg0);
    }
    Font__helper_004D2760((Font *)arg0);
    Font__helper_004D28C0(self);
    self->field_98 = (uint8_t)Font__helper_004D0EB0(self);
}
// ---------------------------------------------------------------------------
// 004C5320 - same update entry with the 0x4D2A80/0x4D2BD0 family; the final
// global update is 0x4D35E0.
// ---------------------------------------------------------------------------
// @lift 004C5320
// @this esi
// @class Font
// @branches 3
// @indirect 3
// @extra 0x0 (vptr read as [this], no offset form in the lift)
void Font__helper_004C5320(Font *self, FontSource *arg0)
{
    if (self->field_98 != 0)
        return;
    uint32_t *vt = (uint32_t *)self->field_00;
    if (((uint32_t (*)(Font *))vt[1])(self)) {
        Font *child = (Font *)((uint32_t (*)(Font *))vt[2])(self);
        uint32_t *cvt = (uint32_t *)child->field_00;
        ((void (*)(FontSource *))cvt[2])(arg0);
        Font__helper_004D2BD0(self);
    } else if (arg0->src_flag != 0) {
        Font__helper_004D2A80(self);
        Font__helper_004D2BD0(self);
        Font__helper_004D14E0(self, (Font *)arg0);
        Font__helper_004D2760((Font *)arg0);
        self->field_D9 = 1;
        self->field_DC = arg0->src_delta;
    } else {
        Font__helper_004D2A80(self);
        Font__helper_004D2BD0(self);
        Font__helper_004D14E0(self, (Font *)arg0);
        Font__helper_004D3240(self);
        Font__helper_004D1880(self, (Font *)arg0);
    }
    Font__helper_004D2760((Font *)arg0);
    effect__member_004D35E0(self);
    self->field_98 = (uint8_t)Font__helper_004D0EB0(self);
}
// ---------------------------------------------------------------------------
// 004CEC30 - per-entry transform pass over the 0x30-byte records: advances the
// fractional cursor, splits the span into two runs and submits them through
// parallel_array_insert_0x80_004D5F90, then uploads the 5-float block with
// fpu_record_sort_004F5EB0.
// ---------------------------------------------------------------------------
// @lift 004CEC30
// @this edi
// @class Font
// @branches 10
// @indirect 0
void Font__helper_004CEC30(Font *self, FontSource *src)
{
    uint32_t base = self->field_C0;
    uint32_t end = self->field_D4 * 0x30 + base; // lea esi,[eax+eax*2]; shl 4
    for (uint32_t e = base; e != end; e += 0x30) {
        uint32_t flag = 0;
        if (!(((FontUpdateCtx *)self->field_04)->field_130 & 1) && *(uint32_t *)e != 0) {
            *(uint32_t *)e = 0;
            flag = 1;
        }
        float f = (float)flag * src->src_speed + self->field_E8;
        int32_t whole = crt::ftol2(f); // 008F1A20
        self->field_E8 = f - (float)whole;
        uint32_t cap = self->field_C8;
        uint32_t take = ((int32_t)whole < (int32_t)cap) ? (uint32_t)whole : cap;
        uint32_t v8 = *(uint32_t *)(e + 8);
        uint32_t v4 = *(uint32_t *)(e + 4);
        int32_t span = (int32_t)v8 - (int32_t)v4 + (int32_t)take;
        if (span > 0) {
            *(uint8_t *)(e + 0x26) = 1;
            parallel_array_insert_0x80_004D5F90((uint32_t)(uintptr_t)self, v8, v4,
                                                e - 4, e - 8);
            *(uint32_t *)(e + 0x18) = v4;
            *(uint32_t *)(e + 0x14) = v8;
            uint32_t old = *(uint32_t *)e;
            uint32_t spanEnd = (uint32_t)span + old;
            parallel_array_insert_0x80_004D5F90((uint32_t)(uintptr_t)self, old, spanEnd,
                                                e - 4, e - 8);
            *(uint32_t *)(e + 0x1C) = old;
            *(uint32_t *)(e + 0x20) = spanEnd;
        } else {
            parallel_array_insert_0x80_004D5F90((uint32_t)(uintptr_t)self,
                                                *(uint32_t *)e, *(uint32_t *)e + take,
                                                e - 4, e - 8);
        }
        {
            uint32_t old8 = *(uint32_t *)(e + 8);
            uint32_t a0 = (old8 << 7) + self->field_B4;
            uint32_t a1 = ((old8 + take) << 7) + self->field_B4;
            fpu_record_sort_004F5EB0(a0, a1, self->field_08,
                                     self->field_EC, self->field_F0, self->field_F4,
                                     self->field_F8, self->field_FC);
        }
        uint32_t v = *(uint32_t *)(e + 8) + take;
        *(uint32_t *)(e + 8) = v;
        v -= self->field_C8;
        *(uint32_t *)(e + 8) = v;
        *(uint32_t *)(e + 0xC) += take;
        *(uint32_t *)(e + 0xC) = self->field_C8;
    }
}
// ---------------------------------------------------------------------------
// 004CF1C0 - array30 predicate: every 0x30-byte entry that is not hidden must
// be non-zero; true when the ring is also empty.
// ---------------------------------------------------------------------------
// @lift 004CF1C0
// @this esi
// @class Font
// @branches 5
// @indirect 0
uint8_t array30_check_all_004CF1C0(Font *self)
{
    uint32_t n = self->field_D4;
    if (n == 0)
        return 0;
    uint32_t p = self->field_C0;
    uint32_t end = p + n * 0x30;
    while (p != end) {
        if ((((FontUpdateCtx *)self->field_04)->field_130 & 1) ||
            *(uint32_t *)p != 0) {
            p += 0x30;
            continue;
        }
        return 0;
    }
    return self->field_BC == 0;
}
// ---------------------------------------------------------------------------
// 004D0EB0 - glyph-table walk (004C45D0 twin; dispatch table 0x4D0F38,
// kind byte 0x4D0F47) - case 0 recurses into 004C45D0, case 1 writes a float.
// ---------------------------------------------------------------------------
// @lift 004D0EB0
// @this ebx
// @class Font
// @branches 7
// @indirect 0
// @extra 0x18 (int16 index array reached with lea)
uint32_t Font__helper_004D0EB0(Font *self)
{
    if (self->field_CC == 0)
        return 0;
    FontUpdateCtx *ctx = (FontUpdateCtx *)self->field_04;
    uint32_t count = ctx->field_10;
    uint16_t *indices = &self->field_18;
    uint32_t *table = (uint32_t *)ctx->field_14;
    for (uint32_t i = 0; i < count; i++) {
        uint32_t entry = table[i];
        uint8_t kind = *(uint8_t *)(*(uint32_t *)entry + 0x4D0F47);
        uint32_t p = (uint32_t)(int32_t)(int16_t)indices[i] + self->field_CC;
        switch (kind) {
        case 0:
            Font__helper_004C45D0(self);
            break;
        case 1: {
            uint32_t obj = *(uint32_t *)(p + 8);
            *(float *)(p + 0x0C) = *(float *)(obj + 0x380);
            *(uint32_t *)(p + 0x10) = 0;
            break;
        }
        default:
            break;
        }
    }
    return 0;
}
// ---------------------------------------------------------------------------
// 004D0F70 - 004C2B40 twin for the 0x4D70E0/0x4D6EE0 family.
// ---------------------------------------------------------------------------
// @lift 004D0F70
// @this esi
// @class Font
// @branches 8
// @indirect 0
// @extra 0xE4 (address taken with lea and passed to 004DB740)
void Font__helper_004D0F70(Font *self, FontSource *src)
{
    uint32_t base = self->field_A8;
    uint32_t end = self->field_A4 * 0x34 + base;
    uint32_t *links = (uint32_t *)self->field_AC;
    if (base == end)
        return;
    do {
        float speed = src->src_speed;
        (void)self->field_04; // eax holds field_04 at the call (register argument)
        int32_t n = (int32_t)network__member_004DB740(base, (uint32_t)(uintptr_t)src,
                                                     (uint32_t)(uintptr_t)&self->field_E4,
                                                     self->field_08);
        float acc = (float)n * speed + self->field_D4;
        int32_t whole = crt::ftol2(acc); // 008F1A20
        self->field_D4 = acc - (float)whole; // fisub
        if (whole > 0) {
            uint32_t bx = ((int32_t)whole < (int32_t)self->field_B0)
                              ? (uint32_t)whole : self->field_B0;
            int32_t filled = (int32_t)self->field_BC - (int32_t)self->field_B0 + (int32_t)bx;
            if (filled > 0) {
                Font__glyph_batch_004D70E0(self, self->field_BC, self->field_B0, *links);
                Font__glyph_batch_004D70E0(self, 0, (uint32_t)filled, *links);
                vfx_hash_table_register_range_004D6EE0(self, self->field_BC, self->field_B0);
                vfx_hash_table_register_range_004D6EE0(self, 0, (uint32_t)filled);
            } else {
                Font__glyph_batch_004D70E0(self, self->field_BC, self->field_BC + bx, *links);
                vfx_hash_table_register_range_004D6EE0(self, self->field_BC, self->field_BC + bx);
            }
            self->field_BC += bx;
            while ((int32_t)self->field_BC >= (int32_t)self->field_B0)
                self->field_BC -= self->field_B0;
            self->field_B4 += bx;
            if ((int32_t)self->field_B4 >= (int32_t)self->field_B0)
                self->field_B4 = self->field_B0;
        }
        links++;
        base += 0x34;
    } while (base != end);
}
// ---------------------------------------------------------------------------
// 004D10C0 - 004C2C70 twin for 004D71F0.
// ---------------------------------------------------------------------------
// @lift 004D10C0
// @this esi
// @class Font
// @branches 1
// @indirect 0
uint32_t Font__helper_004D10C0(Font *self)
{
    uint32_t a = self->field_B4;
    uint32_t *entry = (uint32_t *)self->field_C8;
    self->field_B8 = 0;
    if (a == self->field_B0) {
        uint32_t r = crt::alias_005054C0_004D71F0(self->field_BC, entry, self, 0, self->field_BC);
        uint32_t index = self->field_BC;
        self->field_B8 += r;
        uint32_t slot = self->field_B8;
        r = crt::alias_005054C0_004D71F0(slot, (uint32_t *)((uint8_t *)entry + slot * 4),
                                       self, 0, index);
        self->field_B8 += r;
        return r;
    }
    uint32_t r = crt::alias_005054C0_004D71F0(a, entry, self, 0, a);
    self->field_B8 += r;
    return r;
}
// ---------------------------------------------------------------------------
// 004D1140 - 004C32A0 twin (context coefficients at +0x64/0x68/0x6C and
// +0x78/0x7C; matrix query kernel 004DB830/004DB9A0).
// ---------------------------------------------------------------------------
// @lift 004D1140
// @this ebx (object argument; ecx is the method receiver)
// @class Font
// @branches 6
// @indirect 0
// @delegated 0xD0,0xD4,0xD8,0xDC (written through the rebound sub-object at +0xC0)
void Font__helper_004D1140(Font *self, Font *arg0)
{
    if (arg0->field_0C != 0) {
        FontSubObject *p = (FontSubObject *)arg0->field_C0;
        uint32_t basis[4];
        render_basis_from_three_vec3((float *)basis); // 008997A0
        p->sub_D0 = basis[0];
        p->sub_D4 = basis[1];
        p->sub_D8 = basis[2];
        p->sub_DC = basis[3];
        return;
    }
    FontSecondaryCtx *sctx = (FontSecondaryCtx *)self->field_08;
    uint32_t i = 0;
    if (sctx->field_100 == 1) {
        if ((int32_t)self->field_B8 <= 0)
            return;
        do {
            uint32_t r = ((uint32_t *)self->field_C8)[i];
            FontGlyph *g = (FontGlyph *)(self->field_C0 + r * 0xF8);
            FontQuad *q = (FontQuad *)(self->field_C4 + r * 0xE4);
            uint32_t block[0x10];
            for (int k = 0; k < 0x10; k++)
                block[k] = ((uint32_t *)g)[k];
            vfx_type_update_kernel_004DB830(self->field_04, block, (uint32_t)(uintptr_t)q);
            {
                FontUpdateCtx *ctx = (FontUpdateCtx *)self->field_04;
                float dst[0x18];
                mat4x3_identity_fill(dst, g->glyph_E0 + 0x90, g->glyph_E0 + 0xD0,
                                     (uint32_t)(uintptr_t)g + 0x40, (uint32_t)(uintptr_t)g + 0x80,
                                     ctx->field_64);
                math::geometry_query_leaf((uint32_t)(uintptr_t)&g->glyph_90, (uint32_t)(uintptr_t)block);
                uint32_t basis[4];
                render_basis_from_three_vec3((float *)basis);
                g->glyph_D0 = basis[0];
                g->glyph_D4 = basis[1];
                g->glyph_D8 = basis[2];
                g->glyph_DC = basis[3];
                float k1 = ctx->field_7C;
                g->glyph_E8 = (1.0f - k1) * g->glyph_C8 + g->glyph_E8 * k1;
                g->glyph_EC = (1.0f - k1) * g->glyph_CC + g->glyph_EC * k1;
                g->glyph_F0 = (1.0f - k1) * g->glyph_D0 + g->glyph_F0 * k1;
                g->glyph_F4 = (1.0f - ctx->field_78) * g->glyph_D4 + g->glyph_F4 * ctx->field_78;
            }
            i++;
        } while ((int32_t)i < (int32_t)self->field_B8);
        return;
    }
    if ((int32_t)self->field_B8 <= 0)
        return;
    do {
        uint32_t r = ((uint32_t *)self->field_C8)[i];
        FontGlyph *g = (FontGlyph *)(self->field_C0 + r * 0xF8);
        FontQuad *q = (FontQuad *)(self->field_C4 + r * 0xE4);
        uint32_t block[0x10];
        for (int k = 0; k < 0x10; k++)
            block[k] = ((uint32_t *)g)[k];
        vfx_type_update_kernel_004DB9A0(self->field_04, block, (uint32_t)(uintptr_t)q);
        {
            FontUpdateCtx *ctx = (FontUpdateCtx *)self->field_04;
            float dst[0x18];
            mat4x3_identity_fill(dst, g->glyph_E0 + 0x90, g->glyph_E0 + 0xD0,
                                 (uint32_t)(uintptr_t)g + 0x40, (uint32_t)(uintptr_t)g + 0x80,
                                 ctx->field_64);
            math::geometry_query_leaf((uint32_t)(uintptr_t)&g->glyph_90, (uint32_t)(uintptr_t)block);
            uint32_t basis[4];
            render_basis_from_three_vec3((float *)basis);
            g->glyph_D0 = basis[0];
            g->glyph_D4 = basis[1];
            g->glyph_D8 = basis[2];
            g->glyph_DC = basis[3];
            float k1 = ctx->field_7C;
            g->glyph_E8 = (1.0f - k1) * g->glyph_C8 + g->glyph_E8 * k1;
            g->glyph_EC = (1.0f - k1) * g->glyph_CC + g->glyph_EC * k1;
            g->glyph_F0 = (1.0f - k1) * g->glyph_D0 + g->glyph_F0 * k1;
            g->glyph_F4 = (1.0f - ctx->field_78) * g->glyph_D4 + g->glyph_F4 * ctx->field_78;
        }
        i++;
    } while ((int32_t)i < (int32_t)self->field_B8);
}
// ---------------------------------------------------------------------------
// 004D2A80 - 004C2B40 twin for the 0x4D70E0/0x4D77E0 family.
// ---------------------------------------------------------------------------
// @lift 004D2A80
// @this esi
// @class Font
// @branches 8
// @indirect 0
// @extra 0xE4 (address taken with lea and passed to 004DBEE0)
void Font__helper_004D2A80(Font *self, FontSource *src)
{
    uint32_t base = self->field_A8;
    uint32_t end = self->field_A4 * 0x34 + base;
    uint32_t *links = (uint32_t *)self->field_AC;
    if (base == end)
        return;
    do {
        float speed = src->src_speed;
        (void)self->field_04; // eax holds field_04 at the call (register argument)
        int32_t n = (int32_t)clFileSaveSystem__member_004DBEE0(base, (uint32_t)(uintptr_t)src,
                                                     (uint32_t)(uintptr_t)&self->field_E4,
                                                     self->field_08);
        float acc = (float)n * speed + self->field_D4;
        int32_t whole = crt::ftol2(acc); // 008F1A20
        self->field_D4 = acc - (float)whole; // fisub
        if (whole > 0) {
            uint32_t bx = ((int32_t)whole < (int32_t)self->field_B0)
                              ? (uint32_t)whole : self->field_B0;
            int32_t filled = (int32_t)self->field_BC - (int32_t)self->field_B0 + (int32_t)bx;
            if (filled > 0) {
                Font__glyph_batch_004D70E0(self, self->field_BC, self->field_B0, *links);
                Font__glyph_batch_004D70E0(self, 0, (uint32_t)filled, *links);
                vfx_hash_table_register_range_004D77E0(self, self->field_BC, self->field_B0);
                vfx_hash_table_register_range_004D77E0(self, 0, (uint32_t)filled);
            } else {
                Font__glyph_batch_004D70E0(self, self->field_BC, self->field_BC + bx, *links);
                vfx_hash_table_register_range_004D77E0(self, self->field_BC, self->field_BC + bx);
            }
            self->field_BC += bx;
            while ((int32_t)self->field_BC >= (int32_t)self->field_B0)
                self->field_BC -= self->field_B0;
            self->field_B4 += bx;
            if ((int32_t)self->field_B4 >= (int32_t)self->field_B0)
                self->field_B4 = self->field_B0;
        }
        links++;
        base += 0x34;
    } while (base != end);
}
// ---------------------------------------------------------------------------
// 004D2BD0 - 004C2C70 twin for 004D79E0.
// ---------------------------------------------------------------------------
// @lift 004D2BD0
// @this esi
// @class Font
// @branches 1
// @indirect 0
uint32_t Font__helper_004D2BD0(Font *self)
{
    uint32_t a = self->field_B4;
    uint32_t *entry = (uint32_t *)self->field_C8;
    self->field_B8 = 0;
    if (a == self->field_B0) {
        uint32_t r = crt::alias_0050F1C0_004D79E0(self->field_BC, entry, self, 0, self->field_BC);
        uint32_t index = self->field_BC;
        self->field_B8 += r;
        uint32_t slot = self->field_B8;
        r = crt::alias_0050F1C0_004D79E0(slot, (uint32_t *)((uint8_t *)entry + slot * 4),
                                       self, 0, index);
        self->field_B8 += r;
        return r;
    }
    uint32_t r = crt::alias_0050F1C0_004D79E0(a, entry, self, 0, a);
    self->field_B8 += r;
    return r;
}
// ---------------------------------------------------------------------------
// 004D3240 - 004C32A0 twin (kernels 004DBFD0/004DC140, coefficients
// +0x78 xyz / +0x74 w).
// ---------------------------------------------------------------------------
// @lift 004D3240
// @this ebx (object argument; ecx is the method receiver)
// @class Font
// @branches 6
// @indirect 0
// @delegated 0xD0,0xD4,0xD8,0xDC (written through the rebound sub-object at +0xC0)
void Font__helper_004D3240(Font *self, Font *arg0)
{
    if (arg0->field_0C != 0) {
        FontSubObject *p = (FontSubObject *)arg0->field_C0;
        uint32_t basis[4];
        render_basis_from_three_vec3((float *)basis); // 008997A0
        p->sub_D0 = basis[0];
        p->sub_D4 = basis[1];
        p->sub_D8 = basis[2];
        p->sub_DC = basis[3];
        return;
    }
    FontSecondaryCtx *sctx = (FontSecondaryCtx *)self->field_08;
    uint32_t i = 0;
    if (sctx->field_100 == 1) {
        if ((int32_t)self->field_B8 <= 0)
            return;
        do {
            uint32_t r = ((uint32_t *)self->field_C8)[i];
            FontGlyph *g = (FontGlyph *)(self->field_C0 + r * 0xF8);
            FontQuad *q = (FontQuad *)(self->field_C4 + r * 0xE4);
            FontOwner *own = (FontOwner *)g->glyph_E0;
            uint32_t block[0x10];
            for (int k = 0; k < 0x10; k++)
                block[k] = ((uint32_t *)g)[k];
            vfx_type_update_kernel_004DBFD0(self->field_04, block, (uint32_t)(uintptr_t)q);
            {
                FontUpdateCtx *ctx = (FontUpdateCtx *)self->field_04;
                float dst[0x18];
                mat4x3_identity_fill(dst, g->glyph_E0 + 0x90, g->glyph_E0 + 0xD0,
                                     (uint32_t)(uintptr_t)g + 0x40, (uint32_t)(uintptr_t)g + 0x80,
                                     ctx->field_64);
                math::geometry_query_leaf((uint32_t)(uintptr_t)&g->glyph_90, (uint32_t)(uintptr_t)block);
                uint32_t basis[4];
                render_basis_from_three_vec3((float *)basis);
                g->glyph_D0 = basis[0];
                g->glyph_D4 = basis[1];
                g->glyph_D8 = basis[2];
                g->glyph_DC = basis[3];
                float k1 = ctx->field_78;
                g->glyph_E8 = (1.0f - k1) * q->quad_C8 + own->own_E8 * k1;
                g->glyph_EC = (1.0f - k1) * q->quad_CC + own->own_EC * k1;
                g->glyph_F0 = (1.0f - k1) * q->quad_D0 + own->own_F0 * k1;
                g->glyph_F4 = (1.0f - ctx->field_74) * q->quad_D4 + own->own_F4 * ctx->field_74;
            }
            i++;
        } while ((int32_t)i < (int32_t)self->field_B8);
        return;
    }
    if ((int32_t)self->field_B8 <= 0)
        return;
    do {
        uint32_t r = ((uint32_t *)self->field_C8)[i];
        FontGlyph *g = (FontGlyph *)(self->field_C0 + r * 0xF8);
        FontQuad *q = (FontQuad *)(self->field_C4 + r * 0xE4);
        FontOwner *own = (FontOwner *)g->glyph_E0;
        uint32_t block[0x10];
        for (int k = 0; k < 0x10; k++)
            block[k] = ((uint32_t *)g)[k];
        vfx_type_update_kernel_004DC140(self->field_04, block, (uint32_t)(uintptr_t)q);
        {
            FontUpdateCtx *ctx = (FontUpdateCtx *)self->field_04;
            float dst[0x18];
            mat4x3_identity_fill(dst, g->glyph_E0 + 0x90, g->glyph_E0 + 0xD0,
                                 (uint32_t)(uintptr_t)g + 0x40, (uint32_t)(uintptr_t)g + 0x80,
                                 ctx->field_64);
            math::geometry_query_leaf((uint32_t)(uintptr_t)&g->glyph_90, (uint32_t)(uintptr_t)block);
            uint32_t basis[4];
            render_basis_from_three_vec3((float *)basis);
            g->glyph_D0 = basis[0];
            g->glyph_D4 = basis[1];
            g->glyph_D8 = basis[2];
            g->glyph_DC = basis[3];
            float k1 = ctx->field_78;
            g->glyph_E8 = (1.0f - k1) * q->quad_C8 + own->own_E8 * k1;
            g->glyph_EC = (1.0f - k1) * q->quad_CC + own->own_EC * k1;
            g->glyph_F0 = (1.0f - k1) * q->quad_D0 + own->own_F0 * k1;
            g->glyph_F4 = (1.0f - ctx->field_74) * q->quad_D4 + own->own_F4 * ctx->field_74;
        }
        i++;
    } while ((int32_t)i < (int32_t)self->field_B8);
}
// ---------------------------------------------------------------------------
// 004D28C0 - 004D16C0-family predicate over the 0x34-byte entries; consults
// the update mode and the 0x5D36B0/0x5D3720 per-entry tests.
// ---------------------------------------------------------------------------
// @lift 004D28C0
// @this ebx
// @class Font
// @branches 23
// @delegated 0x54,0x98,0xBC (fields of the update context, which ebx holds after the rebind)
// @indirect 0
// @extra 0x4,0x8,0xC,0x9C,0xA8,0xB4,0xB8,0xC4 (members reached through another base register, lea or c->reg direct form)
uint8_t Font__helper_004D28C0(Font *self)
{
    FontUpdateCtx *ctx = (FontUpdateCtx *)self->field_04;
    uint32_t mode = ctx->field_54;
    uint32_t base = self->field_A8;
    uint32_t end = base + self->field_9C * 0x34;
    if (mode == 0) {
        if (self->field_0C != 0) {
            while (base != end) {
                uint8_t ok;
                if (ctx->field_98 == 0)
                    ok = Font__state_predicate_005D36B0((uint32_t)(uintptr_t)ctx,
                                                       self->field_08, base + 0x1C, base);
                else
                    ok = Font__helper_005D3720((uint32_t)(uintptr_t)ctx,
                                               self->field_08, base + 0x1C, base);
                if (!ok)
                    return 0;
                base += 0x34;
            }
            return self->field_B8 == 0;
        }
        while (base != end) {
            uint8_t ok;
            if (ctx->field_98 == 0)
                ok = Font__state_predicate_005D36B0((uint32_t)(uintptr_t)ctx,
                                                   self->field_08, base + 0x1C, base);
            else
                ok = Font__helper_005D3720((uint32_t)(uintptr_t)ctx,
                                           self->field_08, base + 0x1C, base);
            if (!ok)
                return 0;
            base += 0x34;
        }
        {
            uint32_t n = self->field_B4;
            uint32_t q = self->field_C4;
            uint32_t qend = q + n * 0xF8;
            while (q != qend) {
                if ((int32_t)((uint32_t *)q)[0] >= (int32_t)((uint32_t *)q)[1])
                    return 0;
                q += 0xF8;
            }
            return n != 0;
        }
    }
    if (mode == 1) {
        while (base != end) {
            uint32_t state = ctx->field_98;
            if (state == 0) {
                if (!Font__state_predicate_005D36B0((uint32_t)(uintptr_t)ctx,
                                                    self->field_08, base + 0x1C, base))
                    return 0;
            } else {
                uint8_t ok;
                if (state != 1)
                    return 0;
                if (*(uint8_t *)(self->field_08 + 0x130) & 1)
                    ok = 1;
                else if (ctx->field_BC != 0)
                    return 0;
                else if (ctx->field_54 == 0)
                    ok = (int32_t) * (uint32_t *)(base + 0x1C - 8) <
                         (int32_t) * (uint32_t *)(base + 0x1C - 4);
                else if (ctx->field_54 == 1)
                    ok = *(uint32_t *)(base + 0x1C - 8) == 1;
                else
                    return 0;
                if (!ok)
                    return 0;
            }
            base += 0x34;
        }
        effect__helper_004D6DF0(self);
        return 0;
    }
    return 0;
}
// ---------------------------------------------------------------------------
// 004D7B50 - per-entry predicate (eax = context, esi = secondary context,
// edi = record, ecx = scratch). Returns whether the entry is visible.
// ---------------------------------------------------------------------------
// @lift 004D7B50
// @this none (register-convention helper: eax ctx, esi ctx2, edi record)
// @class Font
// @branches 6
// @indirect 0
uint8_t Font__helper_004D7B50(uint32_t ctx, uint32_t ctx2, uint32_t record)
{
    uint32_t mode = *(uint32_t *)(ctx + 0x68);
    if (mode == 0)
        return (uint8_t)Font__helper_00512790(ctx, ctx2, record);
    if (mode == 1) {
        if (*(uint8_t *)(ctx2 + 0x130) & 1)
            return 1;
        if (*(uint8_t *)(ctx + 0x8C) != 0)
            return 0;
        switch (*(uint32_t *)(ctx + 0x4C)) {
        case 0:
            return (int32_t) * (uint32_t *)(record + 0x1C) <
                   (int32_t) * (uint32_t *)(record + 0x20);
        case 1:
            return *(uint32_t *)(record + 0x14) == 1;
        default:
            return 0;
        }
    }
    return 0;
}
// ---------------------------------------------------------------------------
// 00512790 - entry predicate (eax = context, esi = secondary context,
// ecx = entry). Shared body of the 0x5D33xx tests.
// ---------------------------------------------------------------------------
// @lift 00512790
// @this none (register-convention helper: eax ctx, esi ctx2, ecx entry)
// @class Font
// @branches 7
// @indirect 0
uint32_t Font__helper_00512790(uint32_t ctx, uint32_t ctx2, uint32_t entry)
{
    if (*(uint32_t *)(ctx + 0x68) != 0)
        return 0;
    if (*(uint8_t *)(ctx2 + 0x130) & 1)
        return 1;
    if (*(uint8_t *)(ctx + 0x7C) != 0)
        return 0;
    switch (*(uint32_t *)(ctx + 0x4C)) {
    case 0: {
        uint32_t a = *(uint32_t *)(entry + 4);
        return a < *(uint32_t *)(entry + 8) ? 1 : 0;
    }
    case 1:
        return *(uint32_t *)(entry + 4) >= *(uint32_t *)(entry + 8);
    default:
        return 0;
    }
}
// ---------------------------------------------------------------------------
// 005D3350 - entry predicate; context mode at +0x80 gates the +0x50 switch.
// ---------------------------------------------------------------------------
// @lift 005D3350
// @this none (register-convention helper: eax ctx, esi ctx2, edx record, ecx entry)
// @class Font
// @branches 7
// @indirect 0
uint8_t Font__state_predicate_005D3350(uint32_t ctx, uint32_t ctx2, uint32_t entry, uint32_t record)
{
    if (*(uint32_t *)(ctx + 0x80) != 0)
        return 0;
    if (*(uint8_t *)(ctx2 + 0x130) & 1)
        return 1;
    if (*(uint8_t *)(ctx + 0x94) != 0)
        return 0;
    switch (*(uint32_t *)(ctx + 0x50)) {
    case 0: {
        uint32_t a = *(uint32_t *)(record);
        if (a < *(uint32_t *)(record + 4))
            return 1;
        uint32_t b = *(uint32_t *)(entry + 4);
        return b < *(uint32_t *)(entry + 8) ? 0 : 1;
    }
    case 1: {
        uint32_t a = *(uint32_t *)(entry + 4);
        return a >= *(uint32_t *)(entry + 8);
    }
    default:
        return 0;
    }
}
// ---------------------------------------------------------------------------
// 005D33C0 - entry predicate; the context must be in mode 1.
// ---------------------------------------------------------------------------
// @lift 005D33C0
// @this none (register-convention helper: ecx ctx, esi ctx2, edx record)
// @class Font
// @branches 5
// @indirect 0
uint8_t Font__helper_005D33C0(uint32_t ctx, uint32_t ctx2, uint32_t entry, uint32_t record)
{
    if (*(uint32_t *)(ctx + 0x80) != 1)
        return 0;
    if (*(uint8_t *)(ctx2 + 0x130) & 1)
        return 1;
    if (*(uint8_t *)(ctx + 0xA4) != 0)
        return 0;
    switch (*(uint32_t *)(ctx + 0x50)) {
    case 0: {
        uint32_t a = *(uint32_t *)(record);
        return a < *(uint32_t *)(record + 4);
    }
    case 1:
        return *(uint32_t *)(entry) == 0;
    default:
        return 0;
    }
}
// ---------------------------------------------------------------------------
// 005D36B0 - entry predicate; context mode at +0x98 and +0x54.
// ---------------------------------------------------------------------------
// @lift 005D36B0
// @this none (register-convention helper: eax ctx, esi ctx2, edx record, ecx entry)
// @class Font
// @branches 7
// @indirect 0
uint8_t Font__state_predicate_005D36B0(uint32_t ctx, uint32_t ctx2, uint32_t entry, uint32_t record)
{
    if (*(uint32_t *)(ctx + 0x98) != 0)
        return 0;
    if (*(uint8_t *)(ctx2 + 0x130) & 1)
        return 1;
    if (*(uint8_t *)(ctx + 0xAC) != 0)
        return 0;
    switch (*(uint32_t *)(ctx + 0x54)) {
    case 0: {
        uint32_t a = *(uint32_t *)(record);
        if (a < *(uint32_t *)(record + 4))
            return 1;
        uint32_t b = *(uint32_t *)(entry + 4);
        return b < *(uint32_t *)(entry + 8) ? 0 : 1;
    }
    case 1: {
        uint32_t a = *(uint32_t *)(entry + 4);
        return a >= *(uint32_t *)(entry + 8);
    }
    default:
        return 0;
    }
}
// ---------------------------------------------------------------------------
// 005D3720 - entry predicate; context must be in mode 1.
// ---------------------------------------------------------------------------
// @lift 005D3720
// @this none (register-convention helper: ecx ctx, esi ctx2, edx record)
// @class Font
// @branches 5
// @indirect 0
uint8_t Font__helper_005D3720(uint32_t ctx, uint32_t ctx2, uint32_t entry, uint32_t record)
{
    if (*(uint32_t *)(ctx + 0x98) != 1)
        return 0;
    if (*(uint8_t *)(ctx2 + 0x130) & 1)
        return 1;
    if (*(uint8_t *)(ctx + 0xBC) != 0)
        return 0;
    switch (*(uint32_t *)(ctx + 0x54)) {
    case 0: {
        uint32_t a = *(uint32_t *)(record);
        return a < *(uint32_t *)(record + 4);
    }
    case 1:
        return *(uint32_t *)(entry) == 0;
    default:
        return 0;
    }
}
// ---------------------------------------------------------------------------
// 008923C0 - Font vtable slot 29: scalar deleting destructor.
// ---------------------------------------------------------------------------
// @lift 008923C0
// @this esi
// @class Font
// @branches 1
// @indirect 1
// @extra 0x0,0x38 (vtable store at [this]; sub-object at +0x38 passed by address)
Font *Font__vslot29_00A14C94(Font *self, uint32_t deleteThis)
{
    Font__helper_008E5720((uint32_t)(uintptr_t)self + 0x38); // 008E5720
    uint32_t inner = self->field_28;
    self->field_00 = 0xA14CF0; // vtable of the base sub-object
    Font::helper_Font_008ED470(inner); // 008ED470
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_memoryFree(self);
    }
    return self;
}
// ---------------------------------------------------------------------------
// 00892400 - Font vtable slot 111: scalar deleting destructor (destroys the
// +0x13C sub-object and the +0x38 vtable).
// ---------------------------------------------------------------------------
// @lift 00892400
// @this esi
// @class Font
// @branches 1
// @indirect 1
// @extra 0x0,0x13C (vtable store at [this]; sub-object at +0x13C passed by address)
Font *Font__vslot111_00A14C94(Font *self, uint32_t deleteThis)
{
    Font__helper_008E4D00((uint32_t)(uintptr_t)self + 0x13C); // 008E4D00
    uint32_t inner = self->field_28;
    self->field_38 = 0xA15D30;
    self->field_00 = 0xA14CF0;
    Font::helper_Font_008ED470(inner); // 008ED470
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_memoryFree(self);
    }
    return self;
}
// ---------------------------------------------------------------------------
// 00892450 - Font vtable slot 153: scalar deleting destructor (destroys the
// +0x68 sub-object, releases +0xC8, resets the vtable).
// ---------------------------------------------------------------------------
// @lift 00892450
// @this edi
// @class Font
// @branches 2
// @indirect 1
// @extra 0x0,0x68 (vtable store at [this]; sub-object at +0x68 passed by address)
Font *Font__vslot153_00A14C94(Font *self, uint32_t deleteThis)
{
    self->field_68 = 0xA15C54;
    race__member_008E3590((uint32_t)(uintptr_t)self + 0x68); // 008E3590
    if (self->field_C8 != 0) {
        Font::helper_Font_008ED470(self->field_C8); // 008ED470
        self->field_C8 = 0;
    }
    self->field_68 = 0xA15CAC;
    uint32_t inner = self->field_28;
    self->field_00 = 0xA14CF0;
    Font::helper_Font_008ED470(inner); // 008ED470
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_memoryFree(self);
    }
    return self;
}
// ---------------------------------------------------------------------------
// 008926D0 - Font vtable slot 23: scalar deleting destructor.
// ---------------------------------------------------------------------------
// @lift 008926D0
// @this esi
// @class Font
// @branches 1
// @indirect 1
// @extra 0x0 (vtable store at [this])
Font *Font__vslot23_00A14C94(Font *self, uint32_t deleteThis)
{
    uint32_t inner = self->field_28;
    self->field_00 = 0xA14CF0;
    Font::helper_Font_008ED470(inner); // 008ED470
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_memoryFree(self);
    }
    return self;
}
// ---------------------------------------------------------------------------
// 008D8920 - scans a RIFF-style chunk stream from esi..esi+edi and copies the
// first 'fmt ' chunk fields into the output at ecx.
// ---------------------------------------------------------------------------
// @lift 008D8920
// @this none (register-convention: esi data, edi size, ecx output)
// @class Font
// @branches 3
// @indirect 0
uint32_t Font__helper_008D8920(uint32_t data, uint32_t size, uint32_t out)
{
    uint32_t p = data + 0x0C;
    while (p - data < size) {
        if (*(uint32_t *)p == 0x20746D66) { // 'fmt '
            *(uint32_t *)(out + 0x0C) = *(uint32_t *)(p + 0x0C);
            *(uint32_t *)(out + 0x08) = *(uint16_t *)(p + 0x0A);
            uint32_t a = *(uint32_t *)(p + 0x30);
            uint32_t b = *(uint32_t *)(p + 0x20);
            *(uint32_t *)(out + 0x10) = a;
            *(uint32_t *)(out + 0x14) = a + *(uint32_t *)(p + 0x34);
            *(uint32_t *)(out + 0x04) = b;
        }
        p += *(uint32_t *)(p + 4) + 8;
    }
    return 0;
}
// ---------------------------------------------------------------------------
// 008D8AB0 - decodes a big-endian 'DSD ' sound-data header into the output at
// esi (byte-swapped fields; sample-rate table at 0xA172B8).
// ---------------------------------------------------------------------------
// @lift 008D8AB0
// @this none (register-convention: edx input, esi output)
// @class Font
// @branches 1
// @indirect 0
uint32_t Font__helper_008D8AB0(uint32_t in, uint32_t out)
{
    uint32_t v = *(uint32_t *)in;
    *(uint32_t *)(out + 4) = __builtin_bswap32(v);
    v = *(uint32_t *)(in + 8);
    *(uint32_t *)(out + 0x0C) = __builtin_bswap32(v);
    *(uint32_t *)(out + 8) = 1;
    if (*(uint16_t *)(in + 0x0C) == 0) { // channel count zero
        *(uint32_t *)(out + 0x10) = 0;
        *(uint32_t *)(out + 0x14) = 0;
        return 0;
    }
    {
        uint32_t b = __builtin_bswap32(*(uint32_t *)(in + 0x10));
        uint32_t rate = ((uint32_t *)0xA172B8)[b & 0xF];
        *(uint32_t *)(out + 0x10) = rate + (b >> 4) * 14;
    }
    {
        uint32_t b = __builtin_bswap32(*(uint32_t *)(in + 0x14));
        uint32_t rate = ((uint32_t *)0xA172B8)[b & 0xF];
        *(uint32_t *)(out + 0x14) = rate + (b >> 4) * 14;
    }
    return 0;
}
// ---------------------------------------------------------------------------
// 008D8E60 - decodes a big-endian 'loop' record: pitch/tempo from +0x10/+0x14
// into the output at edx; fields from eax.
// ---------------------------------------------------------------------------
// @lift 008D8E60
// @this none (register-convention: eax input, edx output)
// @class Font
// @branches 1
// @indirect 0
uint32_t Font__helper_008D8E60(uint32_t in, uint32_t out)
{
    *(uint32_t *)(out + 4) = __builtin_bswap32(*(uint32_t *)(in + 0x1C));
    *(uint32_t *)(out + 8) = ((uint32_t) * (uint16_t *)(in + 0x16) << 8) |
                            *(uint8_t *)(in + 0x17);
    *(uint32_t *)(out + 0x0C) = __builtin_bswap32(*(uint32_t *)(in + 0x18));
    {
        uint32_t off = __builtin_bswap32(*(uint32_t *)(in + 0x10));
        uint32_t at = in + off + 0x14;
        if (*(uint32_t *)at == 0x706F6F6C) { // 'loop'
            *(uint32_t *)(out + 0x10) = __builtin_bswap32(*(uint32_t *)(at + 8));
            *(uint32_t *)(out + 0x14) = __builtin_bswap32(*(uint32_t *)(at + 0x0C));
        } else {
            *(uint32_t *)(out + 0x10) = 0;
            *(uint32_t *)(out + 0x14) = 0;
        }
    }
    return 0;
}
// ---------------------------------------------------------------------------
// 008D8F60 - walks the chunks of a sound bank ('fmt ', 'data', 'smpl',
// 'fact') and fills the descriptor at esi.
// ---------------------------------------------------------------------------
// @lift 008D8F60
// @this none (register-convention: esi descriptor, stack chunk base)
// @class Font
// @branches 14
// @indirect 0
uint32_t Font__helper_008D8F60(uint32_t bank, uint32_t size, uint32_t desc)
{
    uint32_t base = bank;
    uint32_t p = base + 0x0C;
    uint32_t end = base + size;
    uint8_t haveSmpl = 0;
    uint32_t sampleStart = 0;
    while (p < end) {
        uint32_t id = *(uint32_t *)p;
        if (id == 0x6C706D73) { // 'smpl'
            if (*(uint32_t *)(p + 0x24) == 1) {
                *(uint32_t *)(desc + 0x10) = *(uint32_t *)(p + 0x34) - sampleStart;
                *(uint32_t *)(desc + 0x14) = *(uint32_t *)(p + 0x38) - sampleStart;
                haveSmpl = 1;
            }
        } else if (id == 0x20746D66) { // 'fmt '
            *(uint32_t *)(desc + 8) = *(uint16_t *)(p + 0x0A);
            *(uint32_t *)(desc + 0x0C) = *(uint32_t *)(p + 0x0C);
            *(uint32_t *)(desc + 0x14) = 0;
            *(uint32_t *)(desc + 0x10) = 0;
        } else if (id == 0x61746164) { // 'data'
            if (*(uint32_t *)desc == 0x20564157) { // 'WAV '
                uint32_t ch = *(uint32_t *)(desc + 8) * 2;
                *(uint32_t *)(desc + 4) = ch ? *(uint32_t *)(p + 4) / ch : 0;
            }
        } else if (id == 0x74636166) { // 'fact'
            uint32_t tag = *(uint32_t *)desc;
            if (tag == 0x20395441 || tag == 0x20335441) { // 'AT9 ' / 'AT3 '
                *(uint32_t *)(desc + 4) = *(uint32_t *)(p + 8);
                sampleStart = *(uint32_t *)(p + 0x10);
            }
        }
        p += *(uint32_t *)(p + 4) + 8;
    }
    if (!haveSmpl) {
        *(uint32_t *)(desc + 0x14) = 0;
        *(uint32_t *)(desc + 0x10) = 0;
    }
    if (*(uint32_t *)(desc + 0x10) >= *(uint32_t *)(desc + 0x14)) {
        *(uint32_t *)(desc + 0x14) = 0;
        *(uint32_t *)(desc + 0x10) = 0;
    }
    return 0;
}
// ---------------------------------------------------------------------------
// 008D9300 - sound-bank dispatcher: reads the bank magic and routes to the
// per-format decoders (008D8F60, 008D8AB0, 008D8920, 008D8E60, 008D8850,
// 008D8970, 008D9050, 008D8BC0).
// ---------------------------------------------------------------------------
// @lift 008D9300
// @this none (register-convention: eax desc, ecx bank, ebx size, edx out)
// @class Font
// @branches 15
// @indirect 0
uint32_t Font__helper_008D9300(uint32_t desc, uint32_t bank, uint32_t size, uint32_t out)
{
    uint32_t magic = 0;
    clTaskBase__member_008D9050(desc, bank, size, (uint32_t)(uintptr_t)&magic); // 008D9050
    *(uint32_t *)out = magic;
    switch (magic) {
    case 0x20564157: // 'WAV '
    case 0x20335441: // 'AT3 '
    case 0x20395441: // 'AT9 '
        return Font__helper_008D8F60(bank, size, out);
    case 0x20434141: // 'AAC '
        return audio_stream_format_parse_008D8850(out, bank, size); // 008D8850
    case 0x20474156: // 'VAG '
        return clNBGPGNAppInfo__member_008D8970(out, desc, bank); // 008D8970
    case 0x20505344: // 'DSP '
        return Font__helper_008D8AB0(bank, out);
    case 0x32414D58: // 'XMA2'
        return Font__helper_008D8920(bank, size, out);
    case 0x34315349: // 'IS14'
        return Font__helper_008D8E60(bank, out);
    case 0x47415649: // 'IVAG'
        return Font__helper_008D8BC0(out, bank, size); // 008D8BC0
    case 0x4D435049: // 'IPCM'
        return Font__helper_008D8CA0(out, bank, size); // 008D8CA0
    case 0x50534449: // 'IDSP'
        return Font__helper_008D8D80(out, bank, size); // 008D8D80
    default: {
        *(uint32_t *)(out + 4) = 0;
        *(uint32_t *)(out + 8) = 0;
        *(uint32_t *)(out + 0x0C) = 0;
        *(uint32_t *)(out + 0x10) = 0;
        *(uint32_t *)(out + 0x14) = 0;
        return 0x80000005u;
    }
    }
}
// ===========================================================================
// 0x8E3xxx / 0x8E4xxx - interface slots of the font backend object (FontSlot).
// ===========================================================================
// ---------------------------------------------------------------------------
// 008E3DA0 - returns the state stored in +0x30, or 0x80000019 when there is no
// backend object; delegates to its slot 10.
// ---------------------------------------------------------------------------
// @lift 008E3DA0
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 0
// @extra 0x30 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot179_00A14C94(FontSlot *self, uint32_t arg0)
{
    (void)arg0;
    if (self->slot_30 == 0)
        return 0x80000019u;
    uint32_t *vt = *(uint32_t **)self->slot_30;
    return ((uint32_t (*)(uint32_t))vt[10])(self->slot_30); // +0x28
}
// ---------------------------------------------------------------------------
// 008E3DC0 - maps a selector (9/10) to the byte flags at +0x54/+0x55.
// ---------------------------------------------------------------------------
// @lift 008E3DC0
// @this ecx
// @class FontSlot
// @branches 2
// @indirect 0
uint8_t Font__vslot176_00A14C94(FontSlot *self, uint32_t sel)
{
    switch (sel) {
    case 9:
        return (uint8_t)self->slot_54;
    case 10:
        return self->slot_55;
    default:
        return 0;
    }
}
// ---------------------------------------------------------------------------
// 008E3DE0 - selector-dependent float: 0/3/4 -> 0, 1/2 -> 1, else +0x58.
// ---------------------------------------------------------------------------
// @lift 008E3DE0
// @this ecx
// @class FontSlot
// @branches 3
// @indirect 0
float Font__vslot165_00A14C94(FontSlot *self, uint32_t sel)
{
    if (sel == 0)
        return self->slot_58;
    if (sel <= 2)
        return 1.0f;
    if (sel <= 4)
        return 1.0f;
    return 0.0f;
}
// ---------------------------------------------------------------------------
// 008E3E30 - applies a pending change to the object's slot 8/9.
// ---------------------------------------------------------------------------
// @lift 008E3E30
// @this ecx
// @class FontSlot
// @branches 4
// @indirect 3
// @extra 0x40,0x43,0x45,0x48 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot164_00A14C94(FontSlot *self, uint32_t obj, uint32_t arg1)
{
    if (self->slot_40 != 0) {
        uint32_t *vt = *(uint32_t **)obj;
        ((void (*)(uint32_t))vt[9])(0); // +0x24
        return 0;
    }
    if (arg1 == 0xFFFFFFFF)
        return 0;
    if (self->slot_45 != 0) {
        uint32_t *vt = *(uint32_t **)obj;
        ((void (*)(uint32_t))vt[9])(self->slot_48); // +0x24
        return 0;
    }
    if (self->slot_43 != 0) {
        uint32_t *vt = *(uint32_t **)obj;
        ((void (*)(uint32_t))vt[8])(self->slot_48); // +0x20
    }
    return 0;
}
// ---------------------------------------------------------------------------
// 008E3E90 - releases one reference held by index arg1.
// ---------------------------------------------------------------------------
// @lift 008E3E90
// @this ecx
// @class FontSlot
// @branches 3
// @indirect 0
uint32_t Font__vslot163_00A14C94(FontSlot *self, uint32_t arg0, uint32_t arg1)
{
    (void)arg0;
    if (arg1 != 0xFFFFFFFF) {
        if (self->slot_3C != 0)
            self->slot_3C--;
        uint32_t *entry = (uint32_t *)(self->slot_4C + arg1 * 4);
        if (*entry != 0)
            (*entry)--;
        self->slot_46 = 1;
    }
    return 0;
}
// ---------------------------------------------------------------------------
// 008E3EC0 - releases one reference from +0x38.
// ---------------------------------------------------------------------------
// @lift 008E3EC0
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 0
uint32_t Font__vslot157_00A14C94(FontSlot *self)
{
    if (self->slot_38 != 0)
        self->slot_38--;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E3F90 - stores a float at +0x58 and marks flag 1 (only if changed).
// ---------------------------------------------------------------------------
// @lift 008E3F90
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 0
// @extra 0x4C,0x58 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot177_00A14C94(FontSlot *self, float value)
{
    if (self->slot_58 != value) {
        self->slot_5C |= 1;
        self->slot_58 = value;
    }
    return 0;
}
// ---------------------------------------------------------------------------
// 008E3FC0 - stores a byte at +0x55 and marks flag 0x400 (only if changed).
// ---------------------------------------------------------------------------
// @lift 008E3FC0
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 0
// @extra 0x4C (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot199_00A14C94(FontSlot *self, uint8_t value)
{
    if (self->slot_55 != value) {
        self->slot_5C |= 0x400;
        self->slot_55 = value;
    }
    return 0;
}
// ---------------------------------------------------------------------------
// 008E3FE0 - stores a byte at +0x54 and marks flag 0x200 (only if changed).
// ---------------------------------------------------------------------------
// @lift 008E3FE0
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 0
// @extra 0x4C (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot200_00A14C94(FontSlot *self, uint8_t value)
{
    if (self->slot_54 != value) {
        self->slot_5C |= 0x200;
        self->slot_54 = value;
    }
    return 0;
}
// ---------------------------------------------------------------------------
// 008E4030 - queries the backend for an object of type 0xB and returns a
// pointer to it through the out argument.
// ---------------------------------------------------------------------------
// @lift 008E4030
// @this ecx
// @class FontSlot
// @branches 2
// @indirect 2
// @extra 0x0 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot202_00A14C94(FontSlot *self, uint32_t id, uint32_t *out)
{
    *out = 0;
    {
        uint32_t *vt = *(uint32_t **)self->slot_00;
        if (!((uint32_t (*)(uint32_t))vt[45])(id)) { // +0xB4
            return 0x80000011u;
        }
        uint32_t tmp = 0;
        uint32_t *bvt = *(uint32_t **)self->slot_00;
        uint32_t r = ((uint32_t (*)(FontSlot *, uint32_t, uint32_t, uint32_t *))bvt[52])(
            self, 0xB, id, &tmp); // +0xD0
        if (r != 0)
            return 0x80000011u;
        *out = *(uint32_t *)tmp;
        (void)vt;
    }
    return 0;
}
// ---------------------------------------------------------------------------
// 008E4090 - queries the backend for element arg1 and fills the first field.
// ---------------------------------------------------------------------------
// @lift 008E4090
// @this ecx
// @class FontSlot
// @delegated 0xC,0x10 (secondary base pointer)
// @branches 4
// @indirect 3
// @extra 0x0,0x64 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot194_00A14C94(FontSlot *self, uint32_t idx, uint32_t *out)
{
    uint32_t id = self->slot_64 ? ((uint32_t *)self->slot_64)[idx] : idx;
    uint32_t *vt = *(uint32_t **)self->slot_00;
    if (!((uint32_t (*)(uint32_t))vt[45])(id)) // +0xB4
        return 0x80000011u;
    uint32_t tmp = 0;
    uint32_t *bvt = *(uint32_t **)self->slot_00;
    if (((uint32_t (*)(FontSlot *, uint32_t, uint32_t, uint32_t *))bvt[52])(
            self, 0xB, id, &tmp) != 0)
        return 0x80000011u;
    if (*(uint32_t *)(tmp + 0x0C) == 1) {
        uint32_t n = *(uint32_t *)(*(uint32_t *)(tmp + 0x10) + 8);
        uint32_t *bvt2 = *(uint32_t **)self->slot_00;
        ((uint32_t (*)(FontSlot *, uint32_t, uint32_t, uint32_t *))bvt2[52])(
            self, 0xB, *(uint32_t *)(n + 0x0C), &tmp); // +0xD0
    }
    *out = *(uint32_t *)(tmp + 0x7C + idx * 4);
    return 0;
}
// ---------------------------------------------------------------------------
// 008E4150 - creates an object through slot 60 and runs two more slots.
// ---------------------------------------------------------------------------
// @lift 008E4150
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 3
// @extra 0x0 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot193_00A14C94(FontSlot *self, uint32_t arg0, uint32_t *out)
{
    uint32_t tmp = 0;
    uint32_t *vt = *(uint32_t **)self->slot_00;
    uint32_t r = ((uint32_t (*)(FontSlot *, uint32_t, uint32_t *))vt[60])(self, arg0, &tmp); // +0xF0
    if (r != 0)
        return 0x80000011u;
    *out = tmp;
    uint32_t *ovt = *(uint32_t **)tmp;
    ((void (*)(uint32_t))ovt[10])(tmp); // +0x28
    uint32_t *ovt2 = *(uint32_t **)tmp;
    ((void (*)(uint32_t))ovt2[6])(tmp); // +0x18
    return 0;
}
// ---------------------------------------------------------------------------
// 008E41B0 - stores a value through slot 53 after two guards.
// ---------------------------------------------------------------------------
// @lift 008E41B0
// @this ecx
// @class FontSlot
// @branches 3
// @indirect 2
// @extra 0x0,0x40,0x41 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot190_00A14C94(FontSlot *self, uint32_t id, uint32_t value)
{
    if (self->slot_40 != 0 || self->slot_41 != 0)
        return 0x80000019u;
    uint32_t tmp = 0;
    uint32_t *vt = *(uint32_t **)self->slot_00;
    if (((uint32_t (*)(FontSlot *, uint32_t, uint32_t, uint32_t *))vt[53])(
            self, 0xB, id, &tmp) != 0) // +0xD4
        return 0x80000019u;
    uint32_t *bvt = *(uint32_t **)self->slot_00;
    ((void (*)(FontSlot *, uint32_t, uint32_t))bvt[41])(self, tmp, value); // +0xA4
    return 0;
}
// ---------------------------------------------------------------------------
// 008E4200 - same as 008E4150 through slot 60 but calls slots 7/6.
// ---------------------------------------------------------------------------
// @lift 008E4200
// @this ecx
// @class FontSlot
// @branches 2
// @indirect 3
// @extra 0x0 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot189_00A14C94(FontSlot *self, uint32_t arg0, uint32_t *out)
{
    uint32_t tmp = 0;
    uint32_t *vt = *(uint32_t **)self->slot_00;
    uint32_t r = ((uint32_t (*)(FontSlot *, uint32_t, uint32_t *))vt[60])(self, arg0, &tmp); // +0xF0
    if (r != 0) {
        if (out != 0)
            *out = 0;
        return r;
    }
    uint32_t *ovt = *(uint32_t **)tmp;
    ((void (*)(uint32_t))ovt[7])(tmp); // +0x1C
    uint32_t *ovt2 = *(uint32_t **)tmp;
    ((void (*)(uint32_t))ovt2[6])(tmp); // +0x18
    if (out != 0)
        *out = tmp;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E4250 - stores a value through slot 37 after two guards.
// ---------------------------------------------------------------------------
// @lift 008E4250
// @this ecx
// @class FontSlot
// @branches 3
// @indirect 2
// @extra 0x0,0x40,0x41 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot192_00A14C94(FontSlot *self, uint32_t id, uint32_t value)
{
    if (self->slot_40 != 0 || self->slot_41 != 0)
        return 0x80000019u;
    uint32_t tmp = 0;
    uint32_t *vt = *(uint32_t **)self->slot_00;
    if (((uint32_t (*)(FontSlot *, uint32_t, uint32_t, uint32_t *))vt[53])(
            self, 0xB, id, &tmp) != 0) // +0xD4
        return 0x80000019u;
    uint32_t *bvt = *(uint32_t **)self->slot_00;
    ((void (*)(FontSlot *, uint32_t, uint32_t))bvt[37])(self, tmp, value); // +0x94
    return 0;
}
// ---------------------------------------------------------------------------
// 008E42C0 - writes a byte through slot 52.
// ---------------------------------------------------------------------------
// @lift 008E42C0
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 1
// @extra 0x0,0x2C (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot191_00A14C94(FontSlot *self, uint32_t id, uint32_t value)
{
    uint32_t tmp = 0;
    uint32_t *vt = *(uint32_t **)self->slot_00;
    if (((uint32_t (*)(FontSlot *, uint32_t, uint32_t, uint32_t *))vt[52])(
            self, 0xB, id, &tmp) != 0)
        return 0;
    *(uint8_t *)(tmp + id) = (uint8_t)value;
    self->slot_2C = 1;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E4310 - writes a dword through slot 52.
// ---------------------------------------------------------------------------
// @lift 008E4310
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 1
// @extra 0x0,0x2C (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot148_00A14C94(FontSlot *self, uint32_t id, uint32_t value)
{
    uint32_t tmp = 0;
    uint32_t *vt = *(uint32_t **)self->slot_00;
    if (((uint32_t (*)(FontSlot *, uint32_t, uint32_t, uint32_t *))vt[52])(
            self, 0xB, id, &tmp) != 0)
        return 0;
    *(uint32_t *)(tmp + id) = value;
    self->slot_2C = 1;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E4360 - writes a float through slot 52.
// ---------------------------------------------------------------------------
// @lift 008E4360
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 1
// @extra 0x0,0x2C (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot152_00A14C94(FontSlot *self, uint32_t id, float value)
{
    uint32_t tmp = 0;
    uint32_t *vt = *(uint32_t **)self->slot_00;
    if (((uint32_t (*)(FontSlot *, uint32_t, uint32_t, uint32_t *))vt[52])(
            self, 0xB, id, &tmp) != 0)
        return 0;
    *(float *)(tmp + id) = value;
    self->slot_2C = 1;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E43B0 - copies the object's state into the out block and fills the string
// at +0x14 from the backend name.
// ---------------------------------------------------------------------------
// @lift 008E43B0
// @this ecx
// @class FontSlot
// @branches 3
// @indirect 1
// @extra 0x0,0x8,0x34,0x3C,0x46,0x60 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot150_00A14C94(FontSlot *self, uint32_t *out)
{
    out[0] = self->slot_34;
    out[1] = self->slot_3C;
    out[4] = self->slot_08;
    uint32_t a = self->slot_00;
    uint32_t buf0 = 0, buf1 = 0;
    uint32_t *vt = *(uint32_t **)a;
    if (((uint32_t (*)(FontSlot *, uint32_t *, uint32_t *))vt[48])(self, &buf0, &buf1) == 0) { // +0xC0
        out[2] = buf0;
        out[3] = buf1;
        if (buf1 != 0) {
            char *dst = (char *)out + 0x14;
            const char *src = (const char *)buf1;
            do {
                *dst++ = *src;
            } while (*src++ != 0);
        } else {
            *((char *)out + 0x14) = 0;
        }
    }
    out[0x34 / 4] = self->slot_60;
    self->slot_46 = 0;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E4450 - counts and sizes one element of the backend list.
// ---------------------------------------------------------------------------
// @lift 008E4450
// @this ecx
// @class FontSlot
// @branches 4
// @indirect 1
// @extra 0x0,0x3C,0x46,0x4C,0x50 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot145_00A14C94(FontSlot *self, uint32_t idx, uint32_t *out)
{
    if (idx == 0xFFFFFFFF)
        return 0;
    uint32_t *counts = (uint32_t *)self->slot_4C;
    self->slot_3C++;
    counts[idx]++;
    uint32_t tmp = 0;
    uint32_t *vt = *(uint32_t **)self->slot_00;
    if (((uint32_t (*)(FontSlot *, uint32_t, uint32_t, uint32_t *))vt[52])(
            self, 0xB, idx, &tmp) != 0) // +0xD0
        return 0;
    {
        uint32_t *arr = (uint32_t *)self->slot_50;
        // tick -> sample conversion (g_A58E30 sample rate, g_A17688 rounding
        // bias, g_A176EC scale); the same idiom appears in 008DD610/008E8E00.
        float ticks = (float) * (int32_t *)(tmp + 0x94);
        uint32_t n = (uint32_t)((ticks + g_A17688) * g_A176EC /
                                ((float)(int32_t)g_A58E30 + g_A17688));
        arr[idx] = n;
    }
    self->slot_46 = 1;
    (void)out;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E4500 - returns one element of the backend list in the out argument.
// ---------------------------------------------------------------------------
// @lift 008E4500
// @this ecx
// @class FontSlot
// @delegated 0x4 (secondary base pointer)
// @branches 7
// @indirect 2
// @extra 0x0,0x64 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot144_00A14C94(FontSlot *self, uint32_t idx, uint32_t *out)
{
    uint32_t id = self->slot_64 ? ((uint32_t *)self->slot_64)[idx] : idx;
    uint32_t *vt = *(uint32_t **)self->slot_00;
    if (!((uint32_t (*)(uint32_t))vt[45])(id)) // +0xB4
        return 0;
    uint32_t tmp = 0;
    uint32_t *bvt = *(uint32_t **)self->slot_00;
    if (((uint32_t (*)(FontSlot *, uint32_t, uint32_t, uint32_t *))bvt[52])(
            self, 0xB, id, &tmp) != 0)
        return 0;
    if (*(uint32_t *)(tmp + 0x0C) != 0)
        return 0;
    uint32_t n = *(uint32_t *)(tmp + 0x10);
    if (*(uint32_t *)n == 0)
        return 0;
    uint32_t size = *(uint32_t *)(n + 4);
    if (Font__helper_008D9300(*(uint32_t *)n, size, 0, 0) != 0)
        return 0;
    uint32_t a = 0, b = 0;
    if (a == b)
        return 0;
    *out = a;
    return 1;
}
// ---------------------------------------------------------------------------
// 008E45A0 - releases the backend list at +0x64.
// ---------------------------------------------------------------------------
// @lift 008E45A0
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 0
// @extra 0x64 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot137_00A14C94(FontSlot *self)
{
    if (self->slot_64) {
        Font::helper_Font_008ED470(self->slot_64);
        self->slot_64 = 0;
    }
    return 0;
}
// ---------------------------------------------------------------------------
// 008E45C0 - resets the per-frame dirty state and drops the backend when done.
// ---------------------------------------------------------------------------
// @lift 008E45C0
// @this ecx
// @class FontSlot
// @branches 6
// @indirect 1
// @extra 0x30,0x38,0x40,0x41,0x42,0x43,0x44,0x45,0x4C,0x50,0x5C,0x64 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot134_00A14C94(FontSlot *self)
{
    self->slot_45 = self->slot_44;
    self->slot_43 = self->slot_42;
    self->slot_42 = 0;
    self->slot_44 = 0;
    uint32_t i = 0;
    do {
        uint32_t *p = (uint32_t *)(self->slot_50 + i * 4);
        if (*p != 0)
            (*p)--;
        i++;
    } while (i < 2);
    self->slot_5C = 0;
    if (self->slot_40 != 0 && self->slot_41 == 0 && self->slot_38 == 0) {
        uint32_t *vt = *(uint32_t **)self->slot_30;
        ((void (*)(uint32_t))vt[3])(self->slot_30); // +0xC
        Font::helper_Font_008ED470(self->slot_50);
        self->slot_50 = 0;
        Font::helper_Font_008ED470(self->slot_4C);
        self->slot_4C = 0;
        Font::helper_Font_008ED470(self->slot_64);
        self->slot_64 = 0;
        self->slot_41 = 1;
    }
    return 0;
}
// ---------------------------------------------------------------------------
// 008E4640 - registers an element in the +0x64 list (grows it on demand).
// ---------------------------------------------------------------------------
// @lift 008E4640
// @this ecx
// @class FontSlot
// @branches 6
// @indirect 0
// @extra 0x34,0x64 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot136_00A14C94(FontSlot *self, uint32_t idx, uint32_t value)
{
    if (idx >= self->slot_34 || value >= self->slot_34)
        return 0x80000011u;
    if (self->slot_64 == 0) {
        self->slot_64 = boot::global_hook_dispatch(self->slot_34 * 4);
        if (self->slot_64 == 0)
            return 0x80000004u;
        for (uint32_t i = 0; i < self->slot_34; i++)
            ((uint32_t *)self->slot_64)[i] = i;
    }
    ((uint32_t *)self->slot_64)[idx] = value;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E46B0 - initialises the slot from a backend object (five vtable calls).
// ---------------------------------------------------------------------------
// @lift 008E46B0
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 5
// @extra 0x4,0x8,0x30,0x34,0x46,0x4C,0x50,0x60 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__member_008E46B0(FontSlot *self, uint32_t obj)
{
    self->slot_30 = obj;
    uint32_t *vt = *(uint32_t **)obj;
    self->slot_04 = ((uint32_t (*)(uint32_t))vt[4])(obj); // +0x10
    uint32_t *vt2 = *(uint32_t **)self->slot_30;
    self->slot_08 = ((uint32_t (*)(uint32_t))vt2[5])(self->slot_30); // +0x14
    uint32_t *vt3 = *(uint32_t **)self->slot_30;
    uint32_t n = ((uint32_t (*)(uint32_t))vt3[5])(self->slot_30); // +0x14
    if (audio_registry_find_008ECEA0(14) != 0)
        return 0x80000021u;
    uint32_t *vt4 = *(uint32_t **)self->slot_30;
    self->slot_34 = ((uint32_t (*)(uint32_t))vt4[7])(self->slot_30); // +0x1C
    self->slot_4C = boot::global_hook_dispatch(self->slot_34 * 4);
    self->slot_50 = boot::global_hook_dispatch(self->slot_34 * 4);
    crt_memset((void *)(uintptr_t)self->slot_4C, 0, self->slot_34 * 4);
    crt_memset((void *)(uintptr_t)self->slot_50, 0, self->slot_34 * 4);
    uint32_t *vt5 = *(uint32_t **)self->slot_30;
    self->slot_60 = ((uint32_t (*)(uint32_t))vt5[6])(self->slot_30); // +0x18
    self->slot_46 = 1;
    (void)n;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E4760 - bulk element query (variant with 5 stack arguments).
// ---------------------------------------------------------------------------
// @lift 008E4760
// @this ecx
// @class FontSlot
// @branches 4
// @indirect 1
// @extra 0x0 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot196_00A14C94(FontSlot *self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t *out)
{
    if (self->slot_40 != 0 || self->slot_41 != 0 || self->slot_30 == 0)
        return 0x80000019u;
    uint32_t id = self->slot_64 ? ((uint32_t *)self->slot_64)[a0] : a0;
    uint32_t tmp = 0;
    uint32_t *vt = *(uint32_t **)self->slot_00;
    uint32_t r = ((uint32_t (*)(FontSlot *, uint32_t, uint32_t, uint32_t *))vt[52])(
        self, 0xB, id, &tmp); // +0xD0
    if (r != 0)
        return r;
    return Font__helper_008EDEF0(tmp, a1, a2, a3, out); // 008EDEF0
}
// ---------------------------------------------------------------------------
// 008E47D0 - bulk element query with 4 stack arguments.
// ---------------------------------------------------------------------------
// @lift 008E47D0
// @this ecx
// @class FontSlot
// @branches 4
// @indirect 1
// @extra 0x0 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot195_00A14C94(FontSlot *self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t *out)
{
    if (self->slot_40 != 0 || self->slot_41 != 0 || self->slot_30 == 0)
        return 0x80000019u;
    uint32_t id = self->slot_64 ? ((uint32_t *)self->slot_64)[a0] : a0;
    uint32_t tmp = 0;
    uint32_t *vt = *(uint32_t **)self->slot_00;
    uint32_t r = ((uint32_t (*)(FontSlot *, uint32_t, uint32_t, uint32_t *))vt[52])(
        self, 0xB, id, &tmp); // +0xD0
    if (r != 0)
        return r;
    return Font__helper_008EDFA0(tmp, a1, a2, out); // 008EDFA0
}
// ---------------------------------------------------------------------------
// 008E4840 - bulk element query with 5 stack arguments (0x8EE0C0 worker).
// ---------------------------------------------------------------------------
// @lift 008E4840
// @this ecx
// @class FontSlot
// @branches 4
// @indirect 1
// @extra 0x0 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot192b_00A14C94(FontSlot *self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t *out)
{
    if (self->slot_40 != 0 || self->slot_41 != 0 || self->slot_30 == 0)
        return 0x80000019u;
    uint32_t id = self->slot_64 ? ((uint32_t *)self->slot_64)[a0] : a0;
    uint32_t tmp = 0;
    uint32_t *vt = *(uint32_t **)self->slot_00;
    uint32_t r = ((uint32_t (*)(FontSlot *, uint32_t, uint32_t, uint32_t *))vt[52])(
        self, 0xB, id, &tmp); // +0xD0
    if (r != 0)
        return r;
    return Font__helper_008EE0C0(tmp, a1, a2, a3, out); // 008EE0C0
}
// ---------------------------------------------------------------------------
// 008E48B0 - bulk element query with 4 stack arguments (0x8EE170 worker).
// ---------------------------------------------------------------------------
// @lift 008E48B0
// @this ecx
// @class FontSlot
// @branches 4
// @indirect 1
// @extra 0x0 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot191b_00A14C94(FontSlot *self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t *out)
{
    if (self->slot_40 != 0 || self->slot_41 != 0 || self->slot_30 == 0)
        return 0x80000019u;
    uint32_t id = self->slot_64 ? ((uint32_t *)self->slot_64)[a0] : a0;
    uint32_t tmp = 0;
    uint32_t *vt = *(uint32_t **)self->slot_00;
    uint32_t r = ((uint32_t (*)(FontSlot *, uint32_t, uint32_t, uint32_t *))vt[52])(
        self, 0xB, id, &tmp); // +0xD0
    if (r != 0)
        return r;
    return Font__helper_008EE170(tmp, a1, a2, out); // 008EE170
}
// ---------------------------------------------------------------------------
// 008E4920 - obtains an element and converts it through 008EDD50.
// ---------------------------------------------------------------------------
// @lift 008E4920
// @this ecx
// @class FontSlot
// @delegated 0x68 (secondary base pointer)
// @branches 3
// @indirect 1
// @extra 0x0,0x40,0x64 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot191c_00A14C94(FontSlot *self, uint32_t idx, uint32_t *out)
{
    if (self->slot_40 != 0) {
        *out = 0;
        return 0x80000019u;
    }
    uint32_t id = self->slot_64 ? ((uint32_t *)self->slot_64)[idx] : idx;
    uint32_t tmp = 0;
    uint32_t *vt = *(uint32_t **)self->slot_00;
    uint32_t r = ((uint32_t (*)(FontSlot *, uint32_t, uint32_t, uint32_t *))vt[52])(
        self, 0xB, id, &tmp); // +0xD0
    if (r == 0) {
        *(uint32_t *)(tmp + 0x68) = (uint32_t)(uintptr_t)self;
        r = Font__helper_008EDD50(tmp, out); // 008EDD50
    }
    *out = r;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E4A90 - returns the object stored at +0x138, or 0x80000000.
// ---------------------------------------------------------------------------
// @lift 008E4A90
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 0
// @extra 0x138 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot146_00A14C94(FontSlot *self)
{
    if (self->slot_138 == 0)
        return 0x80000000u;
    uint32_t *vt = *(uint32_t **)self->slot_138;
    return ((uint32_t (*)(uint32_t))vt[6])(self->slot_138); // +0x18
}
// ---------------------------------------------------------------------------
// 008E4B00 - acquires an element through +0x138 and returns it.
// ---------------------------------------------------------------------------
// @lift 008E4B00
// @this ecx
// @class FontSlot
// @branches 2
// @indirect 1
uint32_t Font__vslot140_00A14C94(FontSlot *self, uint32_t idx, uint32_t *out)
{
    uint32_t obj = self->slot_138;
    uint32_t tmp = 0;
    uint32_t *vt = *(uint32_t **)obj;
    if (((uint32_t (*)(uint32_t, uint32_t, uint32_t *))vt[10])(obj, idx, &tmp) == 0) { // +0x28
        uint32_t v = 0;
        if (msg_null_008ED7A0(tmp, &v) == 0 && out != 0)
            *out = v;
    }
    return 0;
}
// ---------------------------------------------------------------------------
// 008E4B50 - acquires an element through +0x138 and returns it (slot 8).
// ---------------------------------------------------------------------------
// @lift 008E4B50
// @this ecx
// @class FontSlot
// @branches 2
// @indirect 1
uint32_t Font__vslot138_00A14C94(FontSlot *self, uint32_t idx, uint32_t *out)
{
    uint32_t obj = self->slot_138;
    uint32_t tmp = 0;
    uint32_t *vt = *(uint32_t **)obj;
    if (((uint32_t (*)(uint32_t, uint32_t, uint32_t *))vt[8])(obj, idx, &tmp) == 0) { // +0x20
        uint32_t v = 0;
        if (msg_null_008ED820(tmp, &v) == 0 && out != 0)
            *out = v;
    }
    return 0;
}
// ---------------------------------------------------------------------------
// 004CB6D0 - 004C2B40 twin for the 0x4D4A60/0x4D4860 family.
// ---------------------------------------------------------------------------
// @lift 004CB6D0
// @this esi
// @class Font
// @branches 8
// @indirect 0
// @extra 0xE4 (address taken with lea and passed to 004D4CE0)
void Font__helper_004CB6D0(Font *self, FontSource *src)
{
    uint32_t base = self->field_A8;
    uint32_t end = self->field_A4 * 0x34 + base;
    uint32_t *links = (uint32_t *)self->field_AC;
    if (base == end)
        return;
    do {
        float speed = src->src_speed;
        (void)self->field_04; // eax holds field_04 at the call (register argument)
        int32_t n = (int32_t)network__member_004D4CE0(base, (uint32_t)(uintptr_t)src,
                                                     (uint32_t)(uintptr_t)&self->field_E4,
                                                     self->field_08);
        float acc = (float)n * speed + self->field_D4;
        int32_t whole = crt::ftol2(acc); // 008F1A20
        self->field_D4 = acc - (float)whole; // fisub
        if (whole > 0) {
            uint32_t bx = ((int32_t)whole < (int32_t)self->field_B0)
                              ? (uint32_t)whole : self->field_B0;
            int32_t filled = (int32_t)self->field_BC - (int32_t)self->field_B0 + (int32_t)bx;
            if (filled > 0) {
                Font__glyph_quad_004D4A60(self, self->field_BC, self->field_B0, (FontGlyph *)*links);
                Font__glyph_quad_004D4A60(self, 0, (uint32_t)filled, (FontGlyph *)*links);
                vfx_hash_table_register_range_004D4860(self, self->field_BC, self->field_B0);
                vfx_hash_table_register_range_004D4860(self, 0, (uint32_t)filled);
            } else {
                Font__glyph_quad_004D4A60(self, self->field_BC, self->field_BC + bx, (FontGlyph *)*links);
                vfx_hash_table_register_range_004D4860(self, self->field_BC, self->field_BC + bx);
            }
            self->field_BC += bx;
            while ((int32_t)self->field_BC >= (int32_t)self->field_B0)
                self->field_BC -= self->field_B0;
            self->field_B4 += bx;
            if ((int32_t)self->field_B4 >= (int32_t)self->field_B0)
                self->field_B4 = self->field_B0;
        }
        links++;
        base += 0x34;
    } while (base != end);
}
// ---------------------------------------------------------------------------
// 004CB820 - 004C2C70 twin for 004D4B70.
// ---------------------------------------------------------------------------
// @lift 004CB820
// @this esi
// @class Font
// @branches 1
// @indirect 0
uint32_t Font__helper_004CB820(Font *self, uint32_t arg0)
{
    uint32_t a = self->field_B4;
    uint32_t *entry = (uint32_t *)self->field_C8;
    self->field_B8 = 0;
    if (a == self->field_B0) {
        uint32_t r = crt::alias_004DEC10_004D4B70(self->field_BC, entry, self, arg0, self->field_BC);
        uint32_t index = self->field_BC;
        self->field_B8 += r;
        uint32_t slot = self->field_B8;
        r = crt::alias_004DEC10_004D4B70(slot, (uint32_t *)((uint8_t *)entry + slot * 4),
                                         self, arg0, index);
        self->field_B8 += r;
        return r;
    }
    uint32_t r = crt::alias_004DEC10_004D4B70(a, entry, self, arg0, a);
    self->field_B8 += r;
    return r;
}
// ---------------------------------------------------------------------------
// 004CBE90 - 004C32A0 twin (0xF8-byte glyphs, kernels 004D4DD0/004D4F40,
// coefficients +0xC8..+0xD4 and +0x60/+0x64).
// ---------------------------------------------------------------------------
// @lift 004CBE90
// @this ebx (object argument; ecx is the method receiver)
// @class Font
// @branches 6
// @indirect 0
// @delegated 0xD0,0xD4,0xD8,0xDC (written through the rebound sub-object at +0xC0)
void Font__helper_004CBE90(Font *self, Font *arg0)
{
    if (arg0->field_0C != 0) {
        FontSubObject *p = (FontSubObject *)arg0->field_C0;
        uint32_t basis[4];
        render_basis_from_three_vec3((float *)basis); // 008997A0
        p->sub_D0 = basis[0];
        p->sub_D4 = basis[1];
        p->sub_D8 = basis[2];
        p->sub_DC = basis[3];
        return;
    }
    FontSecondaryCtx *sctx = (FontSecondaryCtx *)self->field_08;
    uint32_t i = 0;
    if (sctx->field_100 == 1) {
        if ((int32_t)self->field_B8 <= 0)
            return;
        do {
            uint32_t r = ((uint32_t *)self->field_C8)[i];
            FontGlyph *g = (FontGlyph *)(self->field_C0 + r * 0xF8);
            FontQuad *q = (FontQuad *)(self->field_C4 + r * 0xE4);
            FontOwner *own = (FontOwner *)g->glyph_E0;
            uint32_t block[0x10];
            for (int k = 0; k < 0x10; k++)
                block[k] = ((uint32_t *)g)[k];
            vfx_type_update_kernel_004D4DD0(self->field_04, block, (uint32_t)(uintptr_t)q);
            {
                FontUpdateCtx *ctx = (FontUpdateCtx *)self->field_04;
                float dst[0x18];
                mat4x3_identity_fill(dst, g->glyph_E0 + 0x90, g->glyph_E0 + 0xD0,
                                     (uint32_t)(uintptr_t)g + 0x40, (uint32_t)(uintptr_t)g + 0x80,
                                     ctx->field_50);
                math::geometry_query_leaf((uint32_t)(uintptr_t)&g->glyph_90, (uint32_t)(uintptr_t)block);
                uint32_t basis[4];
                render_basis_from_three_vec3((float *)basis);
                g->glyph_D0 = basis[0];
                g->glyph_D4 = basis[1];
                g->glyph_D8 = basis[2];
                g->glyph_DC = basis[3];
                float k1 = ctx->field_64;
                g->glyph_E8 = (1.0f - k1) * q->quad_C8 + own->own_E8 * k1;
                g->glyph_EC = (1.0f - k1) * q->quad_CC + own->own_EC * k1;
                g->glyph_F0 = (1.0f - k1) * q->quad_D0 + own->own_F0 * k1;
                g->glyph_F4 = (1.0f - ctx->field_60) * q->quad_D4 + own->own_F4 * ctx->field_60;
            }
            i++;
        } while ((int32_t)i < (int32_t)self->field_B8);
        return;
    }
    if ((int32_t)self->field_B8 <= 0)
        return;
    do {
        uint32_t r = ((uint32_t *)self->field_C8)[i];
        FontGlyph *g = (FontGlyph *)(self->field_C0 + r * 0xF8);
        FontQuad *q = (FontQuad *)(self->field_C4 + r * 0xE4);
        FontOwner *own = (FontOwner *)g->glyph_E0;
        uint32_t block[0x10];
        for (int k = 0; k < 0x10; k++)
            block[k] = ((uint32_t *)g)[k];
        vfx_type_update_kernel_004D4F40(self->field_04, block, (uint32_t)(uintptr_t)q);
        {
            FontUpdateCtx *ctx = (FontUpdateCtx *)self->field_04;
            float dst[0x18];
            mat4x3_identity_fill(dst, g->glyph_E0 + 0x90, g->glyph_E0 + 0xD0,
                                 (uint32_t)(uintptr_t)g + 0x40, (uint32_t)(uintptr_t)g + 0x80,
                                 ctx->field_50);
            math::geometry_query_leaf((uint32_t)(uintptr_t)&g->glyph_90, (uint32_t)(uintptr_t)block);
            uint32_t basis[4];
            render_basis_from_three_vec3((float *)basis);
            g->glyph_D0 = basis[0];
            g->glyph_D4 = basis[1];
            g->glyph_D8 = basis[2];
            g->glyph_DC = basis[3];
            float k1 = ctx->field_64;
            g->glyph_E8 = (1.0f - k1) * q->quad_C8 + own->own_E8 * k1;
            g->glyph_EC = (1.0f - k1) * q->quad_CC + own->own_EC * k1;
            g->glyph_F0 = (1.0f - k1) * q->quad_D0 + own->own_F0 * k1;
            g->glyph_F4 = (1.0f - ctx->field_60) * q->quad_D4 + own->own_F4 * ctx->field_60;
        }
        i++;
    } while ((int32_t)i < (int32_t)self->field_B8);
}
// ---------------------------------------------------------------------------
// 008E64E0 - returns the backend's slot 9 result or 0x80000000.
// ---------------------------------------------------------------------------
// @lift 008E64E0
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 0
// @extra 0x30 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot77_00A14C94(FontSlot *self)
{
    if (self->slot_30 == 0)
        return 0x80000000u;
    uint32_t *vt = *(uint32_t **)self->slot_30;
    return ((uint32_t (*)(uint32_t))vt[9])(self->slot_30); // +0x24
}
// ---------------------------------------------------------------------------
// 008E6520 - writes a byte through backend slot 7.
// ---------------------------------------------------------------------------
// @lift 008E6520
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 1
// @extra 0x2C,0x30 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot86_00A14C94(FontSlot *self, uint32_t handle, uint32_t index, uint8_t value)
{
    uint32_t tmp = 0;
    uint32_t backend = self->slot_30;
    uint32_t *vt = *(uint32_t **)backend;
    if (((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t *))vt[7])(
            backend, handle, index, &tmp) != 0)
        return 0x80000000u;
    *(uint8_t *)(tmp + index) = value;
    self->slot_2C = 1;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E6570 - writes a dword through backend slot 7.
// ---------------------------------------------------------------------------
// @lift 008E6570
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 1
// @extra 0x2C,0x30 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot85_00A14C94(FontSlot *self, uint32_t handle, uint32_t index, uint32_t value)
{
    uint32_t tmp = 0;
    uint32_t backend = self->slot_30;
    uint32_t *vt = *(uint32_t **)backend;
    if (((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t *))vt[7])(
            backend, handle, index, &tmp) != 0)
        return 0x80000000u;
    *(uint32_t *)(tmp + index) = value;
    self->slot_2C = 1;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E65C0 - writes a float through backend slot 7.
// ---------------------------------------------------------------------------
// @lift 008E65C0
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 1
// @extra 0x2C,0x30 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot84_00A14C94(FontSlot *self, uint32_t handle, uint32_t index, float value)
{
    uint32_t tmp = 0;
    uint32_t backend = self->slot_30;
    uint32_t *vt = *(uint32_t **)backend;
    if (((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t *))vt[7])(
            backend, handle, index, &tmp) != 0)
        return 0x80000000u;
    *(float *)(tmp + index) = value;
    self->slot_2C = 1;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E6630 - queries type 5 and converts through 008ED710.
// ---------------------------------------------------------------------------
// @lift 008E6630
// @this ecx
// @class FontSlot
// @branches 3
// @indirect 1
uint32_t Font__vslot110_00A14C94(FontSlot *self, uint32_t handle, uint32_t *out)
{
    uint32_t tmp = 0, val = 0;
    uint32_t backend = self->slot_30;
    uint32_t *vt = *(uint32_t **)backend;
    if (((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t *))vt[7])(
            backend, 5, handle, &tmp) != 0)
        return 0;
    if (Font__helper_008ED710(tmp, &val) != 0)
        return 0;
    if (out != 0)
        *out = val;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E6690 - queries type 9 and converts through 008ED7A0.
// ---------------------------------------------------------------------------
// @lift 008E6690
// @this ecx
// @class FontSlot
// @branches 3
// @indirect 1
uint32_t Font__vslot108_00A14C94(FontSlot *self, uint32_t handle, uint32_t *out)
{
    uint32_t tmp = 0, val = 0;
    uint32_t backend = self->slot_30;
    uint32_t *vt = *(uint32_t **)backend;
    if (((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t *))vt[7])(
            backend, 9, handle, &tmp) != 0)
        return 0;
    if (msg_null_008ED7A0(tmp, &val) != 0)
        return 0;
    if (out != 0)
        *out = val;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E66F0 - queries type 8 and converts through 008ED600.
// ---------------------------------------------------------------------------
// @lift 008E66F0
// @this ecx
// @class FontSlot
// @branches 3
// @indirect 1
uint32_t Font__vslot106_00A14C94(FontSlot *self, uint32_t handle, uint32_t *out)
{
    uint32_t tmp = 0, val = 0;
    uint32_t backend = self->slot_30;
    uint32_t *vt = *(uint32_t **)backend;
    if (((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t *))vt[7])(
            backend, 8, handle, &tmp) != 0)
        return 0;
    if (msg_null_008ED600(tmp, &val) != 0)
        return 0;
    if (out != 0)
        *out = val;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E6750 - queries type 6 and converts through 008ED690.
// ---------------------------------------------------------------------------
// @lift 008E6750
// @this ecx
// @class FontSlot
// @branches 3
// @indirect 1
uint32_t Font__vslot104_00A14C94(FontSlot *self, uint32_t handle, uint32_t *out)
{
    uint32_t tmp = 0, val = 0;
    uint32_t backend = self->slot_30;
    uint32_t *vt = *(uint32_t **)backend;
    if (((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t *))vt[7])(
            backend, 6, handle, &tmp) != 0)
        return 0;
    if (msg_null_008ED690(tmp, &val) != 0)
        return 0;
    if (out != 0)
        *out = val;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E67B0 - queries type 7 and converts through 008ED8A0.
// ---------------------------------------------------------------------------
// @lift 008E67B0
// @this ecx
// @class FontSlot
// @branches 3
// @indirect 1
uint32_t Font__vslot102_00A14C94(FontSlot *self, uint32_t handle, uint32_t *out)
{
    uint32_t tmp = 0, val = 0;
    uint32_t backend = self->slot_30;
    uint32_t *vt = *(uint32_t **)backend;
    if (((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t *))vt[7])(
            backend, 7, handle, &tmp) != 0)
        return 0;
    if (Font__helper_008ED8A0(tmp, &val) != 0)
        return 0;
    if (out != 0)
        *out = val;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E6810 - queries type 4 and converts through 008ED820.
// ---------------------------------------------------------------------------
// @lift 008E6810
// @this ecx
// @class FontSlot
// @branches 3
// @indirect 1
uint32_t Font__vslot97_00A14C94(FontSlot *self, uint32_t handle, uint32_t *out)
{
    uint32_t tmp = 0, val = 0;
    uint32_t backend = self->slot_30;
    uint32_t *vt = *(uint32_t **)backend;
    if (((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t *))vt[7])(
            backend, 4, handle, &tmp) != 0)
        return 0;
    if (msg_null_008ED820(tmp, &val) != 0)
        return 0;
    if (out != 0)
        *out = val;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E6870 - queries type 0xA and converts through 008EDA50.
// ---------------------------------------------------------------------------
// @lift 008E6870
// @this ecx
// @class FontSlot
// @branches 3
// @indirect 1
uint32_t Font__vslot95_00A14C94(FontSlot *self, uint32_t handle, uint32_t *out)
{
    uint32_t tmp = 0, val = 0;
    uint32_t backend = self->slot_30;
    uint32_t *vt = *(uint32_t **)backend;
    if (((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t *))vt[7])(
            backend, 0xA, handle, &tmp) != 0)
        return 0;
    if (Font__helper_008EDA50(tmp, &val) != 0)
        return 0;
    if (out != 0)
        *out = val;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E68C0 - queries type 1 and converts through 008ED9F0.
// ---------------------------------------------------------------------------
// @lift 008E68C0
// @this ecx
// @class FontSlot
// @branches 3
// @indirect 1
uint32_t Font__vslot93_00A14C94(FontSlot *self, uint32_t handle, uint32_t *out)
{
    uint32_t tmp = 0, val = 0;
    uint32_t backend = self->slot_30;
    uint32_t *vt = *(uint32_t **)backend;
    if (((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t *))vt[7])(
            backend, 1, handle, &tmp) != 0)
        return 0;
    if (Font__helper_008ED9F0(tmp, &val) != 0)
        return 0;
    if (out != 0)
        *out = val;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E6920 - queries type 0, links the result to this and converts through
// 008ED980.
// ---------------------------------------------------------------------------
// @lift 008E6920
// @this ecx
// @class FontSlot
// @delegated 0x20 (store into the element object, not into this)
// @branches 3
// @indirect 1
// @extra 0x30 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot91_00A14C94(FontSlot *self, uint32_t handle, uint32_t *out)
{
    uint32_t tmp = 0, val = 0;
    uint32_t backend = self->slot_30;
    uint32_t *vt = *(uint32_t **)backend;
    if (((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t *))vt[7])(
            backend, 0, handle, &tmp) != 0)
        return 0;
    *(uint32_t *)(tmp + 0x20) = (uint32_t)(uintptr_t)self;
    if (Font__helper_008ED980(tmp, &val) != 0)
        return 0;
    if (out != 0)
        *out = val;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E69C0 - queries type 3 and converts through 008EDCA0.
// ---------------------------------------------------------------------------
// @lift 008E69C0
// @this ecx
// @class FontSlot
// @branches 3
// @indirect 1
uint32_t Font__vslot99_00A14C94(FontSlot *self, uint32_t handle, uint32_t *out)
{
    uint32_t tmp = 0, val = 0;
    uint32_t backend = self->slot_30;
    uint32_t *vt = *(uint32_t **)backend;
    if (((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t *))vt[7])(
            backend, 3, handle, &tmp) != 0)
        return 0;
    if (nus3_resolve_named_bus_008EDCA0(tmp, &val) != 0)
        return 0;
    if (out != 0)
        *out = val;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E8C80 - true when either +0x120 is set or the +0x50 count is non-zero.
// ---------------------------------------------------------------------------
// @lift 008E8C80
// @this ecx
// @class FontSlot
// @branches 2
// @indirect 0
uint32_t Font__vslot116_00A14C94(FontSlot *self)
{
    if (self->slot_120 == 0 && self->slot_50 == 0)
        return 0;
    return 1;
}
// ---------------------------------------------------------------------------
// 008E8D90 - returns +0x50, or 0xFFFFFFFF when +0x122 is set.
// ---------------------------------------------------------------------------
// @lift 008E8D90
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 0
uint32_t Font__vslot145_00A14C94b(FontSlot *self)
{
    if (self->slot_122 != 0)
        return 0xFFFFFFFFu;
    return self->slot_50;
}
// ---------------------------------------------------------------------------
// 008E8E90 - decrements +0xC8.
// ---------------------------------------------------------------------------
// @lift 008E8E90
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 0
uint32_t Font__vslot134_00A14C94b(FontSlot *self)
{
    if (self->slot_C8 != 0)
        self->slot_C8--;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E8F60 - true when the element count exceeds capacity and the queue is
// empty.
// ---------------------------------------------------------------------------
// @lift 008E8F60
// @this ecx
// @class FontSlot
// @branches 3
// @indirect 0
uint32_t Font__vslot132_00A14C94(FontSlot *self)
{
    if (self->slot_B0 == 0 && self->slot_AC != 0 && self->slot_CC > self->slot_AC)
        return 1;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E8FB0 - true when no element is queued or the count does not exceed the
// capacity.
// ---------------------------------------------------------------------------
// @lift 008E8FB0
// @this ecx
// @class FontSlot
// @branches 4
// @indirect 0
uint8_t Font__vslot130_00A14C94(FontSlot *self)
{
    if (self->slot_D4 == 0) {
        if (self->slot_B0 == 0)
            return 1;
        if (self->slot_AC == 0)
            return 1;
        if (self->slot_CC >= self->slot_AC)
            return 0;
        return 1;
    }
    return 0;
}
// ---------------------------------------------------------------------------
// 008E8FF0 - registers (key, value) pairs up to four times.
// ---------------------------------------------------------------------------
// @lift 008E8FF0
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 0
uint32_t Font__vslot129_00A14C94(FontSlot *self, uint32_t key, uint32_t value)
{
    if (self->slot_114 >= 4)
        return 0x80000011u;
    ((uint32_t *)((uint8_t *)self + 0xF4))[self->slot_114] = key;
    ((uint32_t *)((uint8_t *)self + 0x104))[self->slot_114] = value;
    self->slot_114++;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E9030 - reads the queue count and capacity into the out arguments.
// ---------------------------------------------------------------------------
// @lift 008E9030
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 0
uint32_t Font__vslot128_00A14C94(FontSlot *self, uint32_t *outCount, uint32_t *outCap)
{
    *outCount = self->slot_CC;
    if (outCap != 0)
        *outCap = self->slot_AC;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E9060 - writes a float into the 4-component record selected by +0x3C.
// ---------------------------------------------------------------------------
// @lift 008E9060
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 0
uint32_t Font__vslot127_00A14C94(FontSlot *self, float value)
{
    float *rec = (float *)(self->slot_40 + self->slot_3C * 0x10);
    rec[0] = value;
    self->slot_4C |= 0x10;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E9090 - writes a float into the 12-byte record selected by +0x3C.
// ---------------------------------------------------------------------------
// @lift 008E9090
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 0
uint32_t Font__vslot126_00A14C94(FontSlot *self, float value)
{
    float *rec = (float *)(self->slot_40 + self->slot_3C * 12);
    rec[0] = value;
    self->slot_4C |= 8;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E90C0 - writes a float into the 8-byte record selected by +0x3C.
// ---------------------------------------------------------------------------
// @lift 008E90C0
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 0
uint32_t Font__vslot125_00A14C94(FontSlot *self, float value)
{
    float *rec = (float *)(self->slot_40 + self->slot_3C * 8);
    rec[0] = value;
    self->slot_4C |= 4;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E90F0 - writes a float into the 4-byte record selected by +0x3C.
// ---------------------------------------------------------------------------
// @lift 008E90F0
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 0
uint32_t Font__vslot124_00A14C94(FontSlot *self, float value)
{
    float *rec = (float *)(self->slot_40 + self->slot_3C * 4);
    rec[0] = value;
    self->slot_4C |= 2;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E9120 - writes a float into the first record.
// ---------------------------------------------------------------------------
// @lift 008E9120
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 0
uint32_t Font__vslot123_00A14C94(FontSlot *self, float value)
{
    *(float *)(self->slot_40) = value;
    self->slot_4C |= 1;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E9150 - enables/disables the +0x14 flag of the +0x48 object.
// ---------------------------------------------------------------------------
// @lift 008E9150
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 0
uint32_t Font__vslot122_00A14C94(FontSlot *self, uint8_t on)
{
    uint32_t obj = self->slot_48;
    if (on != 0)
        *(uint32_t *)(obj + 0x14) |= 1;
    else
        *(uint32_t *)(obj + 0x14) &= ~1u;
    self->slot_4C |= 0x400;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E9180 - enables/disables the +0x10 flag of the +0x48 object.
// ---------------------------------------------------------------------------
// @lift 008E9180
// @this ecx
// @class FontSlot
// @branches 1
// @indirect 0
uint32_t Font__vslot121_00A14C94(FontSlot *self, uint8_t on)
{
    uint32_t obj = self->slot_48;
    if (on != 0)
        *(uint32_t *)(obj + 0x10) |= 1;
    else
        *(uint32_t *)(obj + 0x10) &= ~1u;
    self->slot_4C |= 0x200;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E8CC0 - selector float: xyz components of the +0x44 rect blended with the
// +0x30 transform; cases 3/4 clamp to the transform limits.
// ---------------------------------------------------------------------------
// @lift 008E8CC0
// @this ecx
// @class FontSlot
// @branches 8
// @indirect 0
float Font__vslot114_00A14C94b(FontSlot *self, uint32_t sel)
{
    switch (sel) {
    case 0:
        return *(float *)(self->slot_44) + *(float *)(self->slot_30 + 0x0C);
    case 1:
        return *(float *)(self->slot_44 + 4) + *(float *)(self->slot_30 + 0x10);
    case 2:
        return *(float *)(self->slot_44 + 8) + *(float *)(self->slot_30 + 0x14);
    case 3: {
        float a = *(float *)(self->slot_44 + 0x0C);
        float b = *(float *)(self->slot_30 + 0x18);
        return (a <= b || a != a) ? a : b; // jbe: also taken when unordered
    }
    case 4: {
        float a = *(float *)(self->slot_44 + 0x10);
        float b = *(float *)(self->slot_30 + 0x1C);
        return (a <= b || a != a) ? a : b;
    }
    default:
        return 0.0f;
    }
}
// ---------------------------------------------------------------------------
// 008E8E00 - advances the +0xE4 clock, keeps the +0xEC maximum and applies the
// pending +0xDC value through slot 8/9.
// ---------------------------------------------------------------------------
// @lift 008E8E00
// @this esi
// @class FontSlot
// @branches 3
// @indirect 4
uint32_t Font__vslot137b_00A14C94(FontSlot *self, uint32_t obj)
{
    uint32_t *vt = *(uint32_t **)obj;
    self->slot_E4 += (float)((float (*)(uint32_t))vt[45])(obj); // +0xB4
    float v = (float)((float (*)(uint32_t))vt[46])(obj); // +0xB8
    if (v > self->slot_EC)
        self->slot_EC = v;
    if (self->slot_DB != 0) {
        uint32_t *ovt = *(uint32_t **)obj;
        ((void (*)(uint32_t))ovt[9])(self->slot_DC); // +0x24
    } else if (self->slot_D9 != 0) {
        uint32_t *ovt = *(uint32_t **)obj;
        ((void (*)(uint32_t))ovt[8])(self->slot_DC); // +0x20
    }
    return 0;
}
// ---------------------------------------------------------------------------
// 008E8EC0 - releases one queued element (slot 36 gives its bucket).
// ---------------------------------------------------------------------------
// @lift 008E8EC0
// @this esi
// @class FontSlot
// @branches 2
// @indirect 1
// @extra 0xB4 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot134b_00A14C94(FontSlot *self, uint32_t obj)
{
    if (self->slot_CC != 0)
        self->slot_CC--;
    if (obj != 0) {
        uint32_t *vt = *(uint32_t **)obj;
        uint32_t n = ((uint32_t (*)(uint32_t))vt[36])(obj); // +0x90
        (&self->slot_B4)[n]--;
    }
    self->slot_120 = 1;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E8F10 - acquires one element; when the count reaches the capacity the
// +0xD4 element is saved into +0xD0.
// ---------------------------------------------------------------------------
// @lift 008E8F10
// @this esi
// @class FontSlot
// @branches 2
// @indirect 1
// @extra 0xB4 (members reached through another base register, lea or c->reg direct form)
uint32_t Font__vslot135_00A14C94(FontSlot *self, uint32_t obj)
{
    self->slot_CC++;
    if (self->slot_CC >= self->slot_AC)
        self->slot_D4 = self->slot_D0;
    if (obj != 0) {
        uint32_t *vt = *(uint32_t **)obj;
        uint32_t n = ((uint32_t (*)(uint32_t))vt[36])(obj); // +0x90
        (&self->slot_B4)[n]++;
    }
    self->slot_120 = 1;
    return 0;
}
// ---------------------------------------------------------------------------
// 008E92E0 - time scale: value * g_A8CFE4 from the g_A58AB8 hook, minus the
// +0xE0 offset when the flag is set.
// ---------------------------------------------------------------------------
// @lift 008E92E0
// @this esi
// @class FontSlot
// @branches 1
// @indirect 1
// @extra 0xE4 (members reached through another base register, lea or c->reg direct form)
float Font__vslot139_00A14C94(FontSlot *self, uint32_t flag)
{
    float v = ((float (*)(float))g_A58AB8)(self->slot_E4);
    v = v * g_A8CFE4;
    if (flag != 0)
        v = v - self->slot_E0;
    return v;
}
// ---------------------------------------------------------------------------
// 008ECFC0 - builds a 'knko' record for the element's selector.
// ---------------------------------------------------------------------------
// @lift 008ECFC0
// @this eax
// @class FontSlot
// @delegated 0x90 (vtable slot read through the vptr, not a field of this)
// @branches 6
// @indirect 1
// @extra 0x0 (members reached through another base register, lea or c->reg direct form)
uint32_t get_field_0x90_008ECFC0(FontSlot *self)
{
    uint32_t kind = 0xB;
    uint32_t *vt = *(uint32_t **)self->slot_00;
    uint32_t sel = ((uint32_t (*)(FontSlot *))vt[36])(self); // +0x90
    switch (sel) {
    case 0:
        kind = 0xD;
        break;
    case 1:
        kind = 0xC;
        break;
    case 2:
        kind = 0xA;
        break;
    case 3:
        kind = 9;
        break;
    default:
        break;
    }
    uint32_t v = *(uint32_t *)(0xEABAD8 + kind * 4);
    uint32_t rec[3];
    rec[0] = 0x6F6B6E6C; // 'knko'
    rec[1] = 4;
    rec[2] = v;
    helper_clTestModeMenuSound_008ECDF0((uint32_t)(uintptr_t)rec, 0x14);
    return 0;
}
// ---------------------------------------------------------------------------
// 008EF490 - writes a byte through the +0x24 buffer offset.
// ---------------------------------------------------------------------------
// @lift 008EF490
// @this esi
// @class FontSlot
// @branches 4
// @indirect 0
uint32_t Font__helper_008EF490(FontSlot *self, uint32_t buf, uint8_t value)
{
    if (self->slot_24 != 0) {
        if (self->slot_28 == 0 && *(uint32_t *)(self->slot_24 + 8) != 0) {
            uint32_t n = *(uint32_t *)(self->slot_24 + 8) + 0x0C;
            self->slot_28 = boot::global_hook_dispatch(n);
            if (self->slot_28 != 0)
                mkdx::glue::thunk_memcpy_008C6E50(self->slot_28, self->slot_24, n);
        }
        *(uint8_t *)(buf + self->slot_24) = value;
        self->slot_2C = 1;
    }
    return 0;
}
// ---------------------------------------------------------------------------
// 008EF4E0 - writes a dword through the +0x24 buffer offset.
// ---------------------------------------------------------------------------
// @lift 008EF4E0
// @this esi
// @class FontSlot
// @branches 4
// @indirect 0
uint32_t Font__helper_008EF4E0(FontSlot *self, uint32_t buf, uint32_t value)
{
    if (self->slot_24 != 0) {
        if (self->slot_28 == 0 && *(uint32_t *)(self->slot_24 + 8) != 0) {
            uint32_t n = *(uint32_t *)(self->slot_24 + 8) + 0x0C;
            self->slot_28 = boot::global_hook_dispatch(n);
            if (self->slot_28 != 0)
                mkdx::glue::thunk_memcpy_008C6E50(self->slot_28, self->slot_24, n);
        }
        *(uint32_t *)(buf + self->slot_24) = value;
        self->slot_2C = 1;
    }
    return 0;
}
// ---------------------------------------------------------------------------
// 008EF530 - writes a float through the +0x24 buffer offset.
// ---------------------------------------------------------------------------
// @lift 008EF530
// @this esi
// @class FontSlot
// @branches 4
// @indirect 0
uint32_t Font__helper_008EF530(FontSlot *self, uint32_t buf, float value)
{
    if (self->slot_24 != 0) {
        if (self->slot_28 == 0 && *(uint32_t *)(self->slot_24 + 8) != 0) {
            uint32_t n = *(uint32_t *)(self->slot_24 + 8) + 0x0C;
            self->slot_28 = boot::global_hook_dispatch(n);
            if (self->slot_28 != 0)
                mkdx::glue::thunk_memcpy_008C6E50(self->slot_28, self->slot_24, n);
        }
        *(float *)(buf + self->slot_24) = value;
        self->slot_2C = 1;
    }
    return 0;
}
// ---------------------------------------------------------------------------
// 008DD560 - queue admission test (arg == 0: simple form; else consults the
// object's slot 36 count against the per-bucket counters at +8).
// ---------------------------------------------------------------------------
// @lift 008DD560
// @this ecx
// @class FontSlot
// @branches 13
// @indirect 1
// @extra 0x0,0x4,0x20,0x28 (members reached through another base register, lea or c->reg direct form)
uint8_t Font__helper_008DD560(FontSlot *self, uint32_t obj)
{
    if (obj == 0) {
        if (self->slot_28 != 0)
            return 0;
        if (self->slot_04 == 0)
            return 1;
        if (self->slot_00 == 0)
            return 1;
        if (self->slot_20 >= self->slot_00)
            return 0;
        return 1;
    }
    if (self->slot_28 != 0)
        return 0;
    if (self->slot_00 == 0)
        return 1;
    if (self->slot_20 < self->slot_00)
        return 1;
    {
        uint32_t *vt = *(uint32_t **)obj;
        uint32_t n = ((uint32_t (*)(uint32_t))vt[36])(obj); // +0x90
        uint32_t i = 0;
        if (n != 0) {
            uint32_t *p = (uint32_t *)((uint8_t *)self + 8);
            while (*p == 0) {
                i++;
                p++;
                if (i == n)
                    break;
            }
        }
        if (((uint32_t *)((uint8_t *)self + 8))[n] == 0)
            return 0;
        if (self->slot_04 != 0)
            return 0;
        return 1;
    }
}
// ---------------------------------------------------------------------------
// 008DD610 - converts a tick count to a scaled period and initialises the
// record at ecx (sample-rate factor g_A58E30, offsets g_A17688/g_A176EC).
// ---------------------------------------------------------------------------
// @lift 008DD610
// @this none (register-convention: ecx record, eax value, stack args)
// @class FontSlot
// @branches 2
// @indirect 0
uint32_t Font__helper_008DD610(uint32_t rec, uint32_t value, uint32_t ticks)
{
    *(uint32_t *)rec = value;
    *(uint32_t *)(rec + 4) = ticks;
    float f = ((float)(int32_t)ticks + g_A17688) * g_A176EC /
              ((float)(int32_t)g_A58E30 + g_A17688);
    *(uint32_t *)(rec + 0x24) = (uint32_t)(int64_t)f;
    *(uint32_t *)(rec + 8) = 0;
    *(uint32_t *)(rec + 0x0C) = 0;
    *(uint32_t *)(rec + 0x10) = 0;
    *(uint32_t *)(rec + 0x14) = 0;
    *(uint32_t *)(rec + 0x18) = 0;
    return 0;
}
// ---------------------------------------------------------------------------
// 008DEF30 - initialises the descriptor from a backend object (arg0) and a
// context (ecx); stores the object's page/line state.
// ---------------------------------------------------------------------------
// @lift 008DEF30
// @this esi
// @class FontSlot
// @branches 5
// @indirect 2
uint32_t Font__helper_008DEF30(FontSlot *self, uint32_t obj, uint32_t ctx)
{
    self->slot_30 = obj;
    if (obj != 0) {
        self->slot_04 = *(uint32_t *)obj;
        self->slot_24 = obj;
    }
    self->slot_34 = ctx;
    uint32_t *vt = *(uint32_t **)ctx;
    if (((uint32_t (*)(uint32_t))vt[4])(ctx)) { // +0x10
        uint32_t *cvt = *(uint32_t **)self->slot_34;
        uint32_t buf = 0;
        if (((uint32_t (*)(uint32_t, uint32_t *))cvt[29])(self->slot_34, &buf) == 0) // +0x74
            self->slot_48 = (buf != 0);
    }
    if (obj != 0) {
        uint32_t p = *(uint32_t *)(obj + 0xBC);
        if (p != 0)
            self->slot_48 = (p == 2);
    }
    self->slot_178 = *(uint32_t *)((uint8_t *)&obj + 0x24); // stack slot [esp+0x24]
    self->slot_41 = 0;
    return 0;
}
}
