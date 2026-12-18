// motion.cpp - reconstructed from the lift.
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
#include "mkdx/shape/motion.h"
namespace mkdx {
// @lift 00856C30
// @this esi
// @class motion
// @branches 1
// @indirect 0
uint32_t motion_pose_to_int_00856C30(uint32_t self)
{
    uint32_t ecx = 0;
    uint32_t esi = self;
    int _ft0;
    double _fp0 = 0;
    double _fp1 = 0;
    double _fp2 = 0;
    double st[8] = {};
    int fpu_top = 0;
    uint32_t t12;
    uint32_t t20;
    uint32_t t39;
    uint32_t t47;
    uint32_t local_8;
    (void)ecx;
    if ((((motion *)(esi))->field_04 == 0)) goto L_00856C69;
    _ft0 = fpu_top;
    _fp0 = ((motion *)(esi))->field_24;
    local_8 = _fp0;
    _fp1 = local_8;
    ((motion *)(esi))->field_1C = _fp1;
    _fp2 = _fp1;
    _fp2 = (_fp2 - ((motion *)(esi))->field_10);
    st[(_ft0 + 6) & 7] = _fp2;
    st[(_ft0 + 7) & 7] = _fp1;
    fpu_top = (_ft0 + 6) & 7;
    t12 = crt_ftol2();
    _ft0 = fpu_top;
    _fp0 = st[(_ft0 + 0) & 7];
    _fp1 = _fp0;
    ((motion *)(esi))->field_28 = t12;
    st[(_ft0 + 0) & 7] = _fp1;
    st[(_ft0 + 7) & 7] = _fp0;
    fpu_top = (_ft0 + 7) & 7;
    t20 = crt_ftol2();
    _ft0 = fpu_top;
    _fp0 = st[(_ft0 + 0) & 7];
    local_8 = t20;
    _fp0 = (_fp0 - local_8);
    ((motion *)(esi))->field_2C = _fp0;
    fpu_top = (_ft0 + 1) & 7;
    return t20;
L_00856C69: ;
    _ft0 = fpu_top;
    _fp0 = ((motion *)(esi))->field_20;
    local_8 = _fp0;
    _fp1 = local_8;
    ((motion *)(esi))->field_1C = _fp1;
    _fp2 = _fp1;
    _fp2 = (_fp2 - ((motion *)(esi))->field_10);
    st[(_ft0 + 6) & 7] = _fp2;
    st[(_ft0 + 7) & 7] = _fp1;
    fpu_top = (_ft0 + 6) & 7;
    t39 = crt_ftol2();
    _ft0 = fpu_top;
    _fp0 = st[(_ft0 + 0) & 7];
    _fp1 = _fp0;
    ((motion *)(esi))->field_28 = t39;
    st[(_ft0 + 0) & 7] = _fp1;
    st[(_ft0 + 7) & 7] = _fp0;
    fpu_top = (_ft0 + 7) & 7;
    t47 = crt_ftol2();
    _ft0 = fpu_top;
    _fp0 = st[(_ft0 + 0) & 7];
    local_8 = t47;
    _fp0 = (_fp0 - local_8);
    ((motion *)(esi))->field_2C = _fp0;
    fpu_top = (_ft0 + 1) & 7;
    return t47;
}
}
