// ---------------------------------------------------------------------------
// clDriverMotionState_Demo.h
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
// ---------------------------------------------------------------------------
#pragma once

namespace mkdx {

// RTTI class clDriverMotionState_Demo. Vtable 0x009C2E70. The factory allocates exactly 4 bytes
// (0x0067E3D0: `push 4; call operator_new`), so no data members are proven.
class clDriverMotionState_Demo {
public:
    static clDriverMotionState_Demo *Create();              // 0x0067E3D0
    virtual ~clDriverMotionState_Demo();                   // vtable 0x009C2E70
};

extern void *g_vtable_clDriverMotionState_Demo;             // 0x009C2E70

} // namespace mkdx
