// ---------------------------------------------------------------------------
// record12.cpp - B23-glue group "record12" (1 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/record12.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 00402240 branches=3 indirect=0 residual=0 this=ecx args=1
uint32_t record12_copy_range_00402240(uint32_t self, uint32_t a0)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;

    self = a0;
    if (self == edx) goto L_0040226F;
    goto L_00402250;
    L_00402250:
    if ((eax & eax) == 0) goto L_00402264;
    esi = At<uint32_t>(self);
    At<uint32_t>(eax) = esi;
    esi = At<uint32_t>((self + 4));
    At<uint32_t>((eax + 4)) = esi;
    esi = At<uint32_t>((self + 8));
    At<uint32_t>((eax + 8)) = esi;
    L_00402264:
    self = (self + 0xc);
    eax = (eax + 0xc);
    if (self != edx) goto L_00402250;
    esi = Pop32();
    L_0040226F:
    eax = eax;
    self = self;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
}
