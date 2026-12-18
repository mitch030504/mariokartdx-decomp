// ---------------------------------------------------------------------------
// face_detect.cpp - B23-glue group "face_detect" (2 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/face_detect.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 0042D290 branches=0 indirect=0 residual=0
uint32_t face_detect__build_face_records_0042D290()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    double fp0;

    ebx = (ebx ^ ebx);
    esi = ecx;
    eax = (esi + 0x38);
    At<uint8_t>(esi) = (ebx & 0xFFu);
    At<uint32_t>((esi + 4)) = ebx;
    At<uint32_t>((esi + 8)) = ebx;
    At<uint32_t>((esi + 0xc)) = ebx;
    At<uint32_t>((esi + 0x10)) = ebx;
    At<uint32_t>((esi + 0x14)) = ebx;
    At<uint32_t>((esi + 0x18)) = ebx;
    At<uint32_t>((esi + 0x1c)) = ebx;
    At<uint32_t>((esi + 0x20)) = ebx;
    At<uint32_t>((esi + 0x24)) = ebx;
    At<uint32_t>((esi + 0x28)) = ebx;
    At<uint32_t>((esi + 0x2c)) = ebx;
    At<uint32_t>((esi + 0x30)) = ebx;
    At<uint32_t>((esi + 0x34)) = ebx;
    At<uint32_t>((esi + 0xf4)) = ebx;
    At<uint32_t>((esi + 0xf8)) = ebx;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(eax, ebx, 0x30, edi, esi, ebx);
    ecx = (esi + 0x68);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(ecx, ebx, 0x60);
    edi = (esi + 0xc8);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(edi, ebx, 0x2c);
    fp0 = 0.0;
    At<float>((esi + 0xfc)) = fp0;
    At<uint32_t>(edi) = 0xffffffff;
    edi = Pop32();
    At<uint16_t>((esi + 0x104)) = (ebx & 0xFFFFu);
    eax = esi;
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 0042D320 branches=1 indirect=0 residual=0 args=1
uint32_t face_detect__reset_records_0042D320(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    ebx = a0;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(ebx, 0, 0x420, edi, esi, ebx);
    esi = ebx;
    edi = 3;
    L_0042D340:
    ecx = esi;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    face_detect__build_face_records_0042D290();
    esi = esi + 0x108;
    edi = edi - 1;
    if ((int32_t)edi >= 0) goto L_0042D340;
    edi = Pop32();
    esi = Pop32();
    eax = ebx;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
}
