// ---------------------------------------------------------------------------
// record34.cpp - B23-glue group "record34" (2 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/record34.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 00414FA0 branches=2 indirect=0 residual=0 this=ecx
uint32_t record34_copy_loop_00414FA0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;
    double fp0;
    double fp1;

    if (self == esi) goto L_00415000;
    self = (self + 0x18);
    L_00414FA7:
    edx = At<uint32_t>((self + 0xffffffe8));
    At<uint32_t>(eax) = edx;
    edx = At<uint32_t>((self + 0xffffffec));
    At<uint32_t>((eax + 4)) = edx;
    edx = At<uint32_t>((self + 0xfffffff0));
    At<uint32_t>((eax + 8)) = edx;
    edx = At<uint32_t>((self + 0xfffffff4));
    At<uint32_t>((eax + 0xc)) = edx;
    edx = At<uint32_t>((self + 0xfffffff8));
    At<uint32_t>((eax + 0x10)) = edx;
    edx = At<uint32_t>((self + 0xfffffffc));
    At<uint32_t>((eax + 0x14)) = edx;
    edx = At<uint32_t>(self);
    At<uint32_t>((eax + 0x18)) = edx;
    edx = At<uint32_t>((self + 4));
    At<uint32_t>((eax + 0x1c)) = edx;
    edx = At<uint32_t>((self + 8));
    At<uint32_t>((eax + 0x20)) = edx;
    fp0 = At<float>((self + 0xc));
    At<float>((eax + 0x24)) = fp0;
    edx = At<uint32_t>((self + 0x10));
    At<uint32_t>((eax + 0x28)) = edx;
    edx = (edx & ~0xFFu) | (At<uint8_t>((self + 0x14)) & 0xFFu);
    At<uint8_t>((eax + 0x2c)) = (edx & 0xFFu);
    fp1 = At<float>((self + 0x18));
    self = (self + 0x34);
    At<float>((eax + 0x30)) = fp1;
    edx = (self + 0xffffffe8);
    eax = (eax + 0x34);
    if (edx != esi) goto L_00414FA7;
    L_00415000:
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 00415380 branches=3 indirect=0 residual=0 this=ecx
uint32_t record34_copy_00415380(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;
    double fp0;
    double fp1;

    if (self == esi) goto L_004153E4;
    self = (self + 0x18);
    L_00415387:
    if ((eax & eax) == 0) goto L_004153D7;
    edx = At<uint32_t>((self + 0xffffffe8));
    At<uint32_t>(eax) = edx;
    edx = At<uint32_t>((self + 0xffffffec));
    At<uint32_t>((eax + 4)) = edx;
    edx = At<uint32_t>((self + 0xfffffff0));
    At<uint32_t>((eax + 8)) = edx;
    edx = At<uint32_t>((self + 0xfffffff4));
    At<uint32_t>((eax + 0xc)) = edx;
    edx = At<uint32_t>((self + 0xfffffff8));
    At<uint32_t>((eax + 0x10)) = edx;
    edx = At<uint32_t>((self + 0xfffffffc));
    At<uint32_t>((eax + 0x14)) = edx;
    edx = At<uint32_t>(self);
    At<uint32_t>((eax + 0x18)) = edx;
    edx = At<uint32_t>((self + 4));
    At<uint32_t>((eax + 0x1c)) = edx;
    edx = At<uint32_t>((self + 8));
    At<uint32_t>((eax + 0x20)) = edx;
    fp0 = At<float>((self + 0xc));
    At<float>((eax + 0x24)) = fp0;
    edx = At<uint32_t>((self + 0x10));
    At<uint32_t>((eax + 0x28)) = edx;
    edx = (edx & ~0xFFu) | (At<uint8_t>((self + 0x14)) & 0xFFu);
    At<uint8_t>((eax + 0x2c)) = (edx & 0xFFu);
    fp1 = At<float>((self + 0x18));
    At<float>((eax + 0x30)) = fp1;
    L_004153D7:
    self = (self + 0x34);
    edx = (self + 0xffffffe8);
    eax = (eax + 0x34);
    if (edx != esi) goto L_00415387;
    L_004153E4:
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
}
