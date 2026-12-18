// ---------------------------------------------------------------------------
// camera_settings.h - the lock-guarded camera settings object.
//
// Nineteen small setters in the camera group (0x00839A10..0x0083A850) take one
// object on the stack ([ebp+8]) and write one field under a global critical
// section. The object identity is NOT established: the field offsets
// (0x2FA..0x364) do not match any documented class in the type corpus, so it
// is modelled here as CameraSettings with the observed fields only (LIKELY).
//
// The lock protocol is identical in all nineteen: when the byte at 0xA5C33F
// is non-zero, enter the section at 0xEABAAC before the store and leave it
// after (import slots 0x00943170 / 0x0094316C).
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace mkdx {

extern u8 g_cameraSettingsLockFlag;        // 0x00A5C33F
extern u8 g_cameraSettingsLock[];          // 0x00EABAAC (critical section object)

class CameraSettings {
public:
    u8 field_2fa;                         // +0x02FA
    u8 field_2fb;                         // +0x02FB
    u8 field_326;                         // +0x0326
    u32 field_340;                        // +0x0340
    u32 field_344;                        // +0x0344
    u32 field_348;                        // +0x0348
    u32 field_34c;                        // +0x034C
    u8 field_350;                         // +0x0350
    u8 field_351;                         // +0x0351
    u8 field_352;                         // +0x0352
    u8 field_353;                         // +0x0353
    u8 field_354;                         // +0x0354
    u8 field_355;                         // +0x0355
    u8 field_356;                         // +0x0356
    f32 field_358;                        // +0x0358
    u32 field_35c;                        // +0x035C
    u32 field_360;                        // +0x0360
    u8 field_364;                         // +0x0364
};

} // namespace mkdx
