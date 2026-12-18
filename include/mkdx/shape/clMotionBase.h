// ---------------------------------------------------------------------------
// clMotionBase.h
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
// ---------------------------------------------------------------------------
#pragma once

namespace mkdx {

// RTTI class clMotionBase (type corpus: mkdx_cl_motion_base). Vtable
// 0x00A1185C. The lift of 0x00855D80 proves no data members beyond the vptr.
class clMotionBase {
public:
    virtual ~clMotionBase();                    // vtable 0x00A1185C
    clMotionBase *Release(bool deleteThis);     // 0x00855D80
};

extern void *g_vtable_clMotionBase;              // 0x00A1185C

} // namespace mkdx
