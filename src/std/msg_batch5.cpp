// ---------------------------------------------------------------------------
// msg_batch5.cpp - fifth batch of small msg helpers of the B04-std
// continuation (MK_AGP3_FINAL.exe v1.18.16).
// ---------------------------------------------------------------------------
#include "msg_misc5.h"
#include "std_containers.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Argument-block wrapper: the four trailing values are written into the
// outgoing argument area (not pushed) before the call, so the callee reads
// them as arguments 4..7.
// @lift 008498D0
// @branches 0
// @indirect 0
void wrapper_8498D0(void *self, void *a, void *b, void *c,
                    std::uint32_t s0, std::uint32_t s1,
                    std::uint32_t s2, std::uint32_t s3)
{
    std::uint32_t argumentBlock[4] = { s0, s1, s2, s3 };
    (void)argumentBlock;                   // written to the outgoing arg area in the guest
    test_mode_menu_game(self, a, b, c, s0, s1, s2, s3);   // 0x008499E0
}
// ---------------------------------------------------------------------------
// Clear a vector of 12-byte elements.  The lift's move loop is unreachable
// (eax == edx on entry); only begin is stored into end.
// @lift 0047B630
// @this esi
// @class Vector3
// @extra 0x0   (begin pointer at offset 0 has no displacement in the lift)
// @branches 3
// @indirect 0
void vector_clear_12(Vector3 *self)
{
    if (self->_Begin != self->_End)       // +0x00, +0x04
        self->_End = self->_Begin;        // +0x04
}
// ---------------------------------------------------------------------------
// Camera parameter block: zero the floats and words, then copy the four
// global constants into the first words.
// @lift 007D0200
// @this eax   (the parameter block; ecx on entry)
// @class CamParam
// @extra 0x0, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28   (offset 0 has no displacement; float stores are wrf32, not counted)
// @branches 0
// @indirect 0
void camera_param_init(CamParam *self)
{
    self->_F18 = 0.0f;                    // +0x18
    self->_F14 = 0.0f;                    // +0x14
    self->_F10 = 0.0f;                    // +0x10
    self->_F24 = 0.0f;                    // +0x24
    self->_F20 = 0.0f;                    // +0x20
    self->_F1C = 0.0f;                    // +0x1C
    self->_W00 = 0;                       // +0x00
    self->_W04 = 0;                       // +0x04
    self->_W08 = 0;                       // +0x08
    self->_W0C = 0;                       // +0x0C
    self->_W00 = g_camParam0;             // +0x00
    self->_W04 = g_camParam1;             // +0x04
    self->_W08 = g_camParam2;             // +0x08
    self->_F28 = 0.0f;                    // +0x28
    self->_W0C = g_camParam3;             // +0x0C
}
// ---------------------------------------------------------------------------
// Master-bus hookup: call the global callback, then either update the slot at
// +0x04 or store the master bus pointer there.
// @lift 008E1F40
// @this ecx
// @class BusObject
// @extra 0x04   (slot reached through lea)
// @branches 2
// @indirect 1
void msg_system_masterbus(BusObject *self, void *arg)
{
    std::uint32_t result = reinterpret_cast<std::uint32_t>(
        g_call_943358(0x1F, reinterpret_cast<void *>(0x00948850), arg));   // [0x00943358]
    if (result != 0) {
        masterbus_update(reinterpret_cast<char *>(self) + 4);   // 0x008D7640
        return;
    }
    void *slot = reinterpret_cast<char *>(self) + 4;
    if (!slot)
        return;
    *reinterpret_cast<void **>(slot) = g_masterBus;            // 0x00EAFB50
}
// ---------------------------------------------------------------------------
// Plain object initialiser: vtable and field constants, everything else zero.
// @lift 008E8450
// @this eax
// @class NullObject
// @extra 0x0   (vptr at offset 0 has no displacement in the lift)
// @branches 0
// @indirect 0
void msg_null(NullObject *self)
{
    self->_Field04 = reinterpret_cast<void *>(0x00948D50);   // +0x04
    self->_Field08 = 0xFFFFFFFFu;                            // +0x08
    self->_Field0C = 0;                                     // +0x0C
    self->_Field10 = 0;                                     // +0x10
    self->_Field14 = 0;                                     // +0x14
    self->_Field18 = 0;                                     // +0x18
    self->_Field20 = 0;                                     // +0x20
    self->_Field1C = 0;                                     // +0x1C
    self->_Field28 = 0;                                     // +0x28
    self->_Field24 = 0;                                     // +0x24
    self->_Field2C = 0;                                     // +0x2C
    self->_Vptr = reinterpret_cast<void *>(0x00A15664);       // +0x00
    self->_Field30 = 0;                                     // +0x30
    self->_Field34 = 0;                                     // +0x34
    self->_Field38 = 0;                                     // +0x38
    self->_Field3C = 0;                                     // +0x3C
    self->_Field40 = 0;                                     // +0x40
    self->_Field44 = 0;                                     // +0x44
    self->_Field48 = 0;                                     // +0x48
    self->_Field4C = 0;                                     // +0x4C
    self->_Field50 = 0;                                     // +0x50
    self->_Field54 = 0;                                     // +0x54
    self->_Field58 = 0x100u;                                 // +0x58
}
    }
}
