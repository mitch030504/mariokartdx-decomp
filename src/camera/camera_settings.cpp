// ---------------------------------------------------------------------------
// camera_settings.cpp - the lock-guarded settings setters of the camera group.
//
// Every body has the same shape (see camera_settings.h): test 0xA5C33F,
// enter 0xEABAAC, store one field of the object passed at [ebp+8], test
// 0xA5C33F again, leave. The object is NOT a `this` register: it always comes
// from the stack, so the functions are free functions taking it as the first
// argument.
// ---------------------------------------------------------------------------
#include "mkdx/camera/camera_settings.h"
namespace mkdx {
// 0x00839A10 - set 2FA under the settings lock.
// @lift 00839A10
// @class CameraSettings
// @branches 2
// @indirect 2
void SetField2FA(CameraSettings *settings, u8 value)
{
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_enterCriticalSection(g_cameraSettingsLock);  // 0x00943170
    settings->field_2fa = value;                            // +0x2FA
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_leaveCriticalSection(g_cameraSettingsLock);  // 0x0094316C
}
// 0x00839A50 - set 2FB under the settings lock.
// @lift 00839A50
// @class CameraSettings
// @branches 2
// @indirect 2
void SetField2FB(CameraSettings *settings)
{
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_enterCriticalSection(g_cameraSettingsLock);  // 0x00943170
    settings->field_2fb = 1;                            // +0x2FB
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_leaveCriticalSection(g_cameraSettingsLock);  // 0x0094316C
}
// 0x0083A110 - set 326 under the settings lock.
// @lift 0083A110
// @class CameraSettings
// @branches 2
// @indirect 2
void SetField326(CameraSettings *settings)
{
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_enterCriticalSection(g_cameraSettingsLock);  // 0x00943170
    settings->field_326 = 1;                            // +0x326
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_leaveCriticalSection(g_cameraSettingsLock);  // 0x0094316C
}
// 0x0083A250 - set 340 under the settings lock.
// @lift 0083A250
// @class CameraSettings
// @branches 2
// @indirect 2
void SetField340(CameraSettings *settings, u32 value)
{
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_enterCriticalSection(g_cameraSettingsLock);  // 0x00943170
    settings->field_340 = value;                            // +0x340
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_leaveCriticalSection(g_cameraSettingsLock);  // 0x0094316C
}
// 0x0083A2D0 - set 344 under the settings lock.
// @lift 0083A2D0
// @class CameraSettings
// @branches 2
// @indirect 2
void SetField344(CameraSettings *settings, u32 value)
{
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_enterCriticalSection(g_cameraSettingsLock);  // 0x00943170
    settings->field_344 = value;                            // +0x344
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_leaveCriticalSection(g_cameraSettingsLock);  // 0x0094316C
}
// 0x0083A350 - set 348 under the settings lock.
// @lift 0083A350
// @class CameraSettings
// @branches 2
// @indirect 2
void SetField348(CameraSettings *settings, u32 value)
{
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_enterCriticalSection(g_cameraSettingsLock);  // 0x00943170
    settings->field_348 = value;                            // +0x348
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_leaveCriticalSection(g_cameraSettingsLock);  // 0x0094316C
}
// 0x0083A3D0 - set 34C under the settings lock.
// @lift 0083A3D0
// @class CameraSettings
// @branches 2
// @indirect 2
void SetField34C(CameraSettings *settings, u32 value)
{
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_enterCriticalSection(g_cameraSettingsLock);  // 0x00943170
    settings->field_34c = value;                            // +0x34C
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_leaveCriticalSection(g_cameraSettingsLock);  // 0x0094316C
}
// 0x0083A450 - set 350 under the settings lock.
// @lift 0083A450
// @class CameraSettings
// @branches 2
// @indirect 2
void SetField350(CameraSettings *settings)
{
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_enterCriticalSection(g_cameraSettingsLock);  // 0x00943170
    settings->field_350 = 1;                            // +0x350
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_leaveCriticalSection(g_cameraSettingsLock);  // 0x0094316C
}
// 0x0083A4D0 - set 351 under the settings lock.
// @lift 0083A4D0
// @class CameraSettings
// @branches 2
// @indirect 2
void SetField351(CameraSettings *settings)
{
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_enterCriticalSection(g_cameraSettingsLock);  // 0x00943170
    settings->field_351 = 1;                            // +0x351
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_leaveCriticalSection(g_cameraSettingsLock);  // 0x0094316C
}
// 0x0083A510 - set 352 under the settings lock.
// @lift 0083A510
// @class CameraSettings
// @branches 2
// @indirect 2
void SetField352(CameraSettings *settings)
{
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_enterCriticalSection(g_cameraSettingsLock);  // 0x00943170
    settings->field_352 = 1;                            // +0x352
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_leaveCriticalSection(g_cameraSettingsLock);  // 0x0094316C
}
// 0x0083A590 - set 353 under the settings lock.
// @lift 0083A590
// @class CameraSettings
// @branches 2
// @indirect 2
void SetField353(CameraSettings *settings)
{
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_enterCriticalSection(g_cameraSettingsLock);  // 0x00943170
    settings->field_353 = 1;                            // +0x353
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_leaveCriticalSection(g_cameraSettingsLock);  // 0x0094316C
}
// 0x0083A5D0 - set 354 under the settings lock.
// @lift 0083A5D0
// @class CameraSettings
// @branches 2
// @indirect 2
void SetField354(CameraSettings *settings)
{
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_enterCriticalSection(g_cameraSettingsLock);  // 0x00943170
    settings->field_354 = 1;                            // +0x354
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_leaveCriticalSection(g_cameraSettingsLock);  // 0x0094316C
}
// 0x0083A650 - set 355 under the settings lock.
// @lift 0083A650
// @class CameraSettings
// @branches 2
// @indirect 2
void SetField355(CameraSettings *settings)
{
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_enterCriticalSection(g_cameraSettingsLock);  // 0x00943170
    settings->field_355 = 1;                            // +0x355
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_leaveCriticalSection(g_cameraSettingsLock);  // 0x0094316C
}
// 0x0083A6D0 - set 356 under the settings lock.
// @lift 0083A6D0
// @class CameraSettings
// @branches 2
// @indirect 2
void SetField356(CameraSettings *settings)
{
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_enterCriticalSection(g_cameraSettingsLock);  // 0x00943170
    settings->field_356 = 1;                            // +0x356
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_leaveCriticalSection(g_cameraSettingsLock);  // 0x0094316C
}
// 0x0083A710 - set 358 under the settings lock.
// @lift 0083A710
// @class CameraSettings
// @branches 2
// @indirect 2
void SetField358(CameraSettings *settings, f32 value)
{
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_enterCriticalSection(g_cameraSettingsLock);  // 0x00943170
    settings->field_358 = value;                            // +0x358
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_leaveCriticalSection(g_cameraSettingsLock);  // 0x0094316C
}
// 0x0083A750 - set 35C under the settings lock.
// @lift 0083A750
// @class CameraSettings
// @branches 2
// @indirect 2
void SetField35C(CameraSettings *settings, u32 value)
{
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_enterCriticalSection(g_cameraSettingsLock);  // 0x00943170
    settings->field_35c = value;                            // +0x35C
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_leaveCriticalSection(g_cameraSettingsLock);  // 0x0094316C
}
// 0x0083A7D0 - set 360 under the settings lock.
// @lift 0083A7D0
// @class CameraSettings
// @branches 2
// @indirect 2
void SetField360(CameraSettings *settings, u32 value)
{
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_enterCriticalSection(g_cameraSettingsLock);  // 0x00943170
    settings->field_360 = value;                            // +0x360
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_leaveCriticalSection(g_cameraSettingsLock);  // 0x0094316C
}
// 0x0083A850 - set 364 under the settings lock.
// @lift 0083A850
// @class CameraSettings
// @branches 2
// @indirect 2
void SetField364(CameraSettings *settings)
{
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_enterCriticalSection(g_cameraSettingsLock);  // 0x00943170
    settings->field_364 = 1;                            // +0x364
    if (g_cameraSettingsLockFlag)                      // 0x00A5C33F
        g_leaveCriticalSection(g_cameraSettingsLock);  // 0x0094316C
}
}
