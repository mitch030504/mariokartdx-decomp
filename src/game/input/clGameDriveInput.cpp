// ---------------------------------------------------------------------------
// clGameDriveInput.cpp - analog axis clamp, smoothing and getters
// ---------------------------------------------------------------------------
#include "mkdx/game/input/clGameDriveInput.h"
#include <algorithm>
namespace mkdx {
// 0x006CA180 - response-curve helper.
// edi -> target sample, esi -> response fraction (0..1). Returns a scale
// factor. The x87 stack of the lift is decoded in SELFCHECK.md; the branch
// skeleton below is exact, the final blend is LIKELY:
//   1. a = FloatHelper_0041F220(*target)
//   2. if (*response >= a) return 0
//   3. if (a == 0) return a
//   4. q = 1 / (1 - *response)
//   5. return *target < 0 ? q : q * g_responseCurveGain
// @lift 006CA180
// @this none   (arguments arrive in edi/esi)
// @branches 3
// @indirect 0
float ResponseScale(float *target, float *response)
{
    float a = FloatHelper_0041F220(*target);      // 0x0041F220
    if (*response >= a)                            // fcomp st(1) + test ah,1
        return 0.0f;
    if (a == 0.0f)                                 // fucomp + test ah,0x44
        return a;
    float q = 1.0f / (1.0f - *response);            // fsubrp/fdivrp chain
    if (*target < 0.0f)                             // fcomp [edi] + test ah,0x41
        return q;
    return q * static_cast<float>(g_responseCurveGain); // fmul qword [0xA17868]
}
// 0x006CB2B0 - vtable slot 7: take an analog sample, clamp the base axis to
// [-1, 1], publish it, then run one smoothing step.
// @lift 006CB2B0
// @this ebx   (ebx = ecx at entry)
// @class clGameDriveInput
// @branches 2
// @indirect 0
// @extra 0x18 (addressed with lea [ebx+0x18])
void clGameDriveInput::SetAnalogValue(float value)
{
    UpdateDrive(value);                            // 0x006CA300

    // Clamp field_10 to [-1, 1] (constants 0x00992668 = -1.0f, 1.0f).
    float clamped = std::min(std::max(field_10, g_negOne), 1.0f);
    input_value = clamped;                         // +0x20

    float step = g_responseScale;                   // 0x0098BCBC
    smoothed_value = ResponseScale(&field_18, &step); // 0x006CA180
}
// 0x006CB310 - return the clamped analog value.
// @lift 006CB310
// @this ecx
// @class clGameDriveInput
// @branches 0
// @indirect 0
float clGameDriveInput::GetInputValue()
{
    return input_value;                            // +0x20
}
// 0x006CB320 - return the smoothed analog value.
// @lift 006CB320
// @this ecx
// @class clGameDriveInput
// @branches 0
// @indirect 0
float clGameDriveInput::GetSmoothedValue()
{
    return smoothed_value;                         // +0x24
}
}
