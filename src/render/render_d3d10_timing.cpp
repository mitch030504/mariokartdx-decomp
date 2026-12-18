// B12-render continuation 14: the GPU timing report 0x008435D0.
//
// If the singleton's byte at +0x2FB is clear, eighteen device objects
// (+0x1A8..+0x1EC) are asked for one timing value each through vtable byte
// +0x24 (object, &value, 4, 1); a non-negative result stores the value as a
// float at +0x1F0..+0x234.  The eighteen values are then formatted into the
// 0x800-byte buffer at +0xC84 through the logging callback at [0x009433D4]
// with the format string at 0x00AA8230.
//
// Every x87 instruction of the PE body is transcribed through X87Stack
// (X87Stack.h), keyed by the PE opcode byte (tools/draft_008435D0.txt).  The
// D9 fld / D9 fstp dword pairs and the D9 fld / DD fstp qword pairs are the
// plain memory forms; there are no register-operand forms, so no lift
// correction is needed beyond the lift's flat _fpN model being ignored.
#include <cstdint>
#include "mkdx/render/D3d10Device.h"
#include "mkdx/render/X87Stack.h"
namespace render {
// @lift 008435D0
// @this esi
// @class RenderSubsys
// @extra 0xC84, 0x1f0, 0x1f4, 0x1f8, 0x1fc, 0x200, 0x204, 0x208, 0x20c, 0x210, 0x214, 0x218, 0x21c, 0x220, 0x224, 0x228, 0x22c, 0x230, 0x234
//      (the timing floats are written through a cached singleton pointer in
//      EAX, not through ESI)
// @branches 79
// @indirect 61
// @cc cdecl, no arguments; no ret pop
//
// Name: symbol-map/remaining.tsv `d3d10_gpu_timing_report` (confirmed band).
void D3d10GpuTimingReport()
{
    X87Stack x;
    RenderSubsys* s = GetProcessSingleton(); // 0x8435D9
    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject); // 0x8435F4
    uint8_t bl = s->field_2FB;              // 0x8435FD
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject); // 0x84360A
    if (bl)                                // 0x843610
        return;
    s = GetProcessSingleton();              // 0x843618
    RenderSubsys* root = s;                 // [ebp-8]
    float value = 0.0f;                     // [ebp-4]

    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject); // 0x843620
    void* p_1A8 = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_1A8));
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);
    if (p_1A8) {
        void** vtbl = *reinterpret_cast<void***>(p_1A8);
        int r = reinterpret_cast<int (*)(void*, float*, int, int)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 0x24))(
                p_1A8, &value, 4, 1);
        if (r >= 0) {
            x.fld(value);                  // 0x84368D
            root->timing_1F0 = x.fstp32(); // 0x843693
        }
    }
    s = GetProcessSingleton();

    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject); // 0x843637
    void* p_1AC = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_1AC));
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);
    if (p_1AC) {
        void** vtbl = *reinterpret_cast<void***>(p_1AC);
        int r = reinterpret_cast<int (*)(void*, float*, int, int)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 0x24))(
                p_1AC, &value, 4, 1);
        if (r >= 0) {
            x.fld(value);                  // 0x8436DE
            root->timing_1F4 = x.fstp32(); // 0x8436E4
        }
    }
    s = GetProcessSingleton();

    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject); // 0x84364E
    void* p_1B0 = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_1B0));
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);
    if (p_1B0) {
        void** vtbl = *reinterpret_cast<void***>(p_1B0);
        int r = reinterpret_cast<int (*)(void*, float*, int, int)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 0x24))(
                p_1B0, &value, 4, 1);
        if (r >= 0) {
            x.fld(value);                  // 0x84372F
            root->timing_1F8 = x.fstp32(); // 0x843735
        }
    }
    s = GetProcessSingleton();

    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject); // 0x843665
    void* p_1B4 = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_1B4));
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);
    if (p_1B4) {
        void** vtbl = *reinterpret_cast<void***>(p_1B4);
        int r = reinterpret_cast<int (*)(void*, float*, int, int)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 0x24))(
                p_1B4, &value, 4, 1);
        if (r >= 0) {
            x.fld(value);                  // 0x843780
            root->timing_1FC = x.fstp32(); // 0x843786
        }
    }
    s = GetProcessSingleton();

    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject); // 0x84367C
    void* p_1B8 = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_1B8));
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);
    if (p_1B8) {
        void** vtbl = *reinterpret_cast<void***>(p_1B8);
        int r = reinterpret_cast<int (*)(void*, float*, int, int)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 0x24))(
                p_1B8, &value, 4, 1);
        if (r >= 0) {
            x.fld(value);                  // 0x8437D1
            root->timing_200 = x.fstp32(); // 0x8437D7
        }
    }
    s = GetProcessSingleton();

    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject); // 0x843693
    void* p_1BC = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_1BC));
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);
    if (p_1BC) {
        void** vtbl = *reinterpret_cast<void***>(p_1BC);
        int r = reinterpret_cast<int (*)(void*, float*, int, int)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 0x24))(
                p_1BC, &value, 4, 1);
        if (r >= 0) {
            x.fld(value);                  // 0x843822
            root->timing_204 = x.fstp32(); // 0x843828
        }
    }
    s = GetProcessSingleton();

    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject); // 0x8436AA
    void* p_1C0 = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_1C0));
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);
    if (p_1C0) {
        void** vtbl = *reinterpret_cast<void***>(p_1C0);
        int r = reinterpret_cast<int (*)(void*, float*, int, int)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 0x24))(
                p_1C0, &value, 4, 1);
        if (r >= 0) {
            x.fld(value);                  // 0x843873
            root->timing_208 = x.fstp32(); // 0x843879
        }
    }
    s = GetProcessSingleton();

    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject); // 0x8436C1
    void* p_1C4 = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_1C4));
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);
    if (p_1C4) {
        void** vtbl = *reinterpret_cast<void***>(p_1C4);
        int r = reinterpret_cast<int (*)(void*, float*, int, int)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 0x24))(
                p_1C4, &value, 4, 1);
        if (r >= 0) {
            x.fld(value);                  // 0x8438C4
            root->timing_20C = x.fstp32(); // 0x8438CA
        }
    }
    s = GetProcessSingleton();

    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject); // 0x8436D8
    void* p_1C8 = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_1C8));
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);
    if (p_1C8) {
        void** vtbl = *reinterpret_cast<void***>(p_1C8);
        int r = reinterpret_cast<int (*)(void*, float*, int, int)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 0x24))(
                p_1C8, &value, 4, 1);
        if (r >= 0) {
            x.fld(value);                  // 0x843915
            root->timing_210 = x.fstp32(); // 0x84391B
        }
    }
    s = GetProcessSingleton();

    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject); // 0x8436EF
    void* p_1CC = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_1CC));
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);
    if (p_1CC) {
        void** vtbl = *reinterpret_cast<void***>(p_1CC);
        int r = reinterpret_cast<int (*)(void*, float*, int, int)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 0x24))(
                p_1CC, &value, 4, 1);
        if (r >= 0) {
            x.fld(value);                  // 0x843966
            root->timing_214 = x.fstp32(); // 0x84396C
        }
    }
    s = GetProcessSingleton();

    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject); // 0x843706
    void* p_1D0 = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_1D0));
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);
    if (p_1D0) {
        void** vtbl = *reinterpret_cast<void***>(p_1D0);
        int r = reinterpret_cast<int (*)(void*, float*, int, int)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 0x24))(
                p_1D0, &value, 4, 1);
        if (r >= 0) {
            x.fld(value);                  // 0x8439B7
            root->timing_218 = x.fstp32(); // 0x8439BD
        }
    }
    s = GetProcessSingleton();

    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject); // 0x84371D
    void* p_1D4 = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_1D4));
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);
    if (p_1D4) {
        void** vtbl = *reinterpret_cast<void***>(p_1D4);
        int r = reinterpret_cast<int (*)(void*, float*, int, int)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 0x24))(
                p_1D4, &value, 4, 1);
        if (r >= 0) {
            x.fld(value);                  // 0x843A08
            root->timing_21C = x.fstp32(); // 0x843A0E
        }
    }
    s = GetProcessSingleton();

    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject); // 0x843734
    void* p_1D8 = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_1D8));
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);
    if (p_1D8) {
        void** vtbl = *reinterpret_cast<void***>(p_1D8);
        int r = reinterpret_cast<int (*)(void*, float*, int, int)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 0x24))(
                p_1D8, &value, 4, 1);
        if (r >= 0) {
            x.fld(value);                  // 0x843A59
            root->timing_220 = x.fstp32(); // 0x843A5F
        }
    }
    s = GetProcessSingleton();

    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject); // 0x84374B
    void* p_1DC = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_1DC));
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);
    if (p_1DC) {
        void** vtbl = *reinterpret_cast<void***>(p_1DC);
        int r = reinterpret_cast<int (*)(void*, float*, int, int)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 0x24))(
                p_1DC, &value, 4, 1);
        if (r >= 0) {
            x.fld(value);                  // 0x843AAA
            root->timing_224 = x.fstp32(); // 0x843AB0
        }
    }
    s = GetProcessSingleton();

    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject); // 0x843762
    void* p_1E0 = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_1E0));
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);
    if (p_1E0) {
        void** vtbl = *reinterpret_cast<void***>(p_1E0);
        int r = reinterpret_cast<int (*)(void*, float*, int, int)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 0x24))(
                p_1E0, &value, 4, 1);
        if (r >= 0) {
            x.fld(value);                  // 0x843AFB
            root->timing_228 = x.fstp32(); // 0x843B01
        }
    }
    s = GetProcessSingleton();

    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject); // 0x843779
    void* p_1E4 = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_1E4));
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);
    if (p_1E4) {
        void** vtbl = *reinterpret_cast<void***>(p_1E4);
        int r = reinterpret_cast<int (*)(void*, float*, int, int)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 0x24))(
                p_1E4, &value, 4, 1);
        if (r >= 0) {
            x.fld(value);                  // 0x843B4C
            root->timing_22C = x.fstp32(); // 0x843B52
        }
    }
    s = GetProcessSingleton();

    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject); // 0x843790
    void* p_1E8 = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_1E8));
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);
    if (p_1E8) {
        void** vtbl = *reinterpret_cast<void***>(p_1E8);
        int r = reinterpret_cast<int (*)(void*, float*, int, int)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 0x24))(
                p_1E8, &value, 4, 1);
        if (r >= 0) {
            x.fld(value);                  // 0x843B9D
            root->timing_230 = x.fstp32(); // 0x843BA3
        }
    }
    s = GetProcessSingleton();

    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject); // 0x8437A7
    void* p_1EC = reinterpret_cast<void*>(static_cast<uintptr_t>(root->field_1EC));
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);
    if (p_1EC) {
        void** vtbl = *reinterpret_cast<void***>(p_1EC);
        int r = reinterpret_cast<int (*)(void*, float*, int, int)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 0x24))(
                p_1EC, &value, 4, 1);
        if (r >= 0) {
            x.fld(value);                  // 0x843BEE
            root->timing_234 = x.fstp32(); // 0x843BF4
        }
    }
    s = GetProcessSingleton();

    if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);
    char* buf = root->logBuf;               // 0x843C11: esi = root + 0xC84
    double args[18];

    x.fld(root->timing_234);             // 0x843C2A
    args[17] = x.fstp64();              // 0x843C36

    x.fld(root->timing_230);             // 0x843C46
    args[16] = x.fstp64();              // 0x843C52

    x.fld(root->timing_22C);             // 0x843C62
    args[15] = x.fstp64();              // 0x843C6E

    x.fld(root->timing_228);             // 0x843C7E
    args[14] = x.fstp64();              // 0x843C8A

    x.fld(root->timing_224);             // 0x843C9A
    args[13] = x.fstp64();              // 0x843CA6

    x.fld(root->timing_220);             // 0x843CB6
    args[12] = x.fstp64();              // 0x843CC2

    x.fld(root->timing_21C);             // 0x843CD2
    args[11] = x.fstp64();              // 0x843CDE

    x.fld(root->timing_218);             // 0x843CEE
    args[10] = x.fstp64();              // 0x843CFA

    x.fld(root->timing_214);             // 0x843D0A
    args[9] = x.fstp64();              // 0x843D16

    x.fld(root->timing_210);             // 0x843D26
    args[8] = x.fstp64();              // 0x843D32

    x.fld(root->timing_20C);             // 0x843D42
    args[7] = x.fstp64();              // 0x843D4E

    x.fld(root->timing_208);             // 0x843D5E
    args[6] = x.fstp64();              // 0x843D6A

    x.fld(root->timing_204);             // 0x843D7A
    args[5] = x.fstp64();              // 0x843D86

    x.fld(root->timing_200);             // 0x843D96
    args[4] = x.fstp64();              // 0x843DA2

    x.fld(root->timing_1FC);             // 0x843DB2
    args[3] = x.fstp64();              // 0x843DBE

    x.fld(root->timing_1F8);             // 0x843DCE
    args[2] = x.fstp64();              // 0x843DDA

    x.fld(root->timing_1F4);             // 0x843DEA
    args[1] = x.fstp64();              // 0x843DF6

    x.fld(root->timing_1F0);             // 0x843E06
    args[0] = x.fstp64();              // 0x843E12

    g_logProc(buf, 0x800, g_gpuTimingFormat, // 0x843CF4
              args[0], args[1], args[2], args[3], args[4], args[5],
              args[6], args[7], args[8], args[9], args[10], args[11],
              args[12], args[13], args[14], args[15], args[16], args[17]);
}
}
