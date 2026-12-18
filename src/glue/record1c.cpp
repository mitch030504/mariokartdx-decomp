// ---------------------------------------------------------------------------
// record1c.cpp - B23-glue group "record1c" (1 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/record1c.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 00412200 branches=3 indirect=0 residual=0 this=ecx
uint32_t record1c_copy_00412200(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;
    double fp0;

    if (self == esi) goto L_00412240;
    self = (self + 0x10);
    L_00412207:
    if ((eax & eax) == 0) goto L_00412233;
    edx = At<uint32_t>((self + 0xfffffff0));
    At<uint32_t>(eax) = edx;
    edx = At<uint32_t>((self + 0xfffffff4));
    At<uint32_t>((eax + 4)) = edx;
    edx = At<uint32_t>((self + 0xfffffff8));
    At<uint32_t>((eax + 8)) = edx;
    edx = At<uint32_t>((self + 0xfffffffc));
    At<uint32_t>((eax + 0xc)) = edx;
    fp0 = At<float>(self);
    At<float>((eax + 0x10)) = fp0;
    edx = At<uint32_t>((self + 4));
    At<uint32_t>((eax + 0x14)) = edx;
    edx = (edx & ~0xFFu) | (At<uint8_t>((self + 8)) & 0xFFu);
    At<uint8_t>((eax + 0x18)) = (edx & 0xFFu);
    L_00412233:
    self = (self + 0x1c);
    edx = (self + 0xfffffff0);
    eax = (eax + 0x1c);
    if (edx != esi) goto L_00412207;
    L_00412240:
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
}
