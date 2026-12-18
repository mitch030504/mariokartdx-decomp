// ---------------------------------------------------------------------------
// nusound.cpp - reconstructed from the lift (B16-audio)
// ---------------------------------------------------------------------------
#include "mkdx/audio/audio.h"
namespace mkdx {
// 0x008E7B00 - install the mixer hook table and query the output format.
// Writes the two output pointers at [esi] / [esi+4]; returns an HRESULT.
// @lift 008E7B00
// @this none  (the out object is ESI, a stack argument)
// @class none
// @branches 4
// @indirect 0
int32_t NuSoundInitOutput(NuSoundOutput *output, int32_t formatArg)
{
    g_hookTableA = 0x008ED5A0;                  // 0x00EAFB44
    g_hookTableB = 0x008ED540;                  // 0x00EAFB48
    g_hookTableC = 0x008ED470;                  // 0x00EAFB4C

    g_soundActive = 0;                         // 0x00EAFADC
    g_soundDescriptor = 0;                     // 0x00A58CCC

    // 0x008D77C0 parses the format descriptor at this+0x10 into the caller's
    // 3-dword structure.
    NuSoundFormatBlock block;
    block.field00 = 0;
    block.field04 = 0;
    uint32_t descriptor = *reinterpret_cast<uint32_t *>(
        reinterpret_cast<char *>(static_cast<uintptr_t>(formatArg)) + 0x10);
    block.field08 = descriptor;
    if (ParseSoundFormat(&block, formatArg, descriptor) < 0) // 0x008D77C0
        return 0x8000000D;                     // invalid format

    g_outputPointerA = g_engineOutputA;        // 0x00EAFAE8 = [0x00EABBB8]
    output->field04 = g_engineOutputA;          // [esi+4]
    g_outputPointerB = g_engineOutputB;        // 0x00EAFAE4 = [0x00EABBBC]
    output->field00 = g_engineOutputB;          // [esi]
    g_mixCallback = 0x008EE300;                // 0x00EAFAE0
    g_mixCallback2 = 0x008E7920;               // 0x00EAFB38
    return 0;
}
}
