// ---------------------------------------------------------------------------
// set_field_0x264.cpp - B23-glue group "set_field_0x264" (1 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/set_field_0x264.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 005F4A40 branches=1 indirect=0 residual=1 this=ecx
uint32_t set_field_0x264__helper_005F4A40(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;

    eax = g_EC2A50;
    eax = eax;
    self = self;
    edx = edx;
    fpu_leaf_0089CE70();
    eax = (eax ^ eax);
    if (!ZeroFlag()) goto L_005F4A83;
    At<uint8_t>(g_EC2A50) = 1;
    At<uint32_t>(g_EC2B10) = eax;
    At<uint32_t>(g_EC2B14) = eax;
    At<uint32_t>(g_EC2B18) = eax;
    At<uint32_t>(g_EC2B1C) = eax;
    At<uint32_t>(g_EC2B20) = eax;
    At<uint32_t>(g_EC2B24) = eax;
    At<uint32_t>(g_EC2B28) = eax;
    At<uint32_t>(g_EC2B68) = eax;
    L_005F4A83:
    eax = (self + 0x34);
    At<uint32_t>(g_EC2B50) = eax;
    eax = (self + 0x38);
    edx = (eax + 0x20);
    At<uint32_t>(g_EC2B34) = edx;
    At<uint32_t>(g_EC2B3C) = edx;
    edx = (eax + 0x40);
    At<uint32_t>(g_EC2B40) = edx;
    At<uint32_t>(g_EC2B30) = eax;
    At<uint32_t>(g_EC2B38) = eax;
    edx = (eax + 0x80);
    eax = (eax + 0x60);
    At<uint32_t>(g_EC2B44) = edx;
    At<uint32_t>(g_EC2B48) = eax;
    At<uint32_t>(g_EC2AF4) = 2;
    eax = At<uint32_t>((self + 4));
    At<uint32_t>((self + 0x30)) = eax;
    self = self + 0x2c;
    At<uint32_t>(g_EC2B68) = self;
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
}
