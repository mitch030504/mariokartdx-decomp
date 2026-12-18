// ---------------------------------------------------------------------------
// clGameDriveInput.h - analog drive input (clamped + smoothed value)
//
// RTTI clGameDriveInput, vtable 0x009DC0F4, sizeof 0x28, base clGameInput.
// Own fields: input_value (+0x20), smoothed_value (+0x24)
// (full-1141 corpus entry mkdx_cl_game_drive_input).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/game/input/clGameInput.h"

namespace mkdx {

// Float helper at 0x0041F220 (symbol map: helper_clPlayerCar_0041F220). Its
// exact operation is not established; it is used as a scalar transform here.
float FloatHelper_0041F220(float value); // 0x0041F220

class clGameDriveInput : public clGameInput {
public:
    clGameDriveInput();              // 0x006CB250 (object in ESI)
    void SetAnalogValue(float value); // 0x006CB2B0 (vtable slot 7)
    float GetInputValue();            // 0x006CB310
    float GetSmoothedValue();         // 0x006CB320

    float input_value;                // +0x20
    float smoothed_value;             // +0x24
};

// 0x006CA180 - response-curve helper (target in edi, response in esi).
float ResponseScale(float *target, float *response); // 0x006CA180

extern float g_responseScale;          // 0x0098BCBC
extern double g_responseCurveGain;     // 0x00A17868
extern const float g_negOne;          // 0x00992668 (-1.0f)

} // namespace mkdx
