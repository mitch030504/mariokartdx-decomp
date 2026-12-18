// ---------------------------------------------------------------------------
// clSlotCoin.h - slot-machine coin task (vtable 0x00A04C34, 7 slots,
// base xelib::clTaskBase).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/card/Common.h"

struct clSlotCoin : clTaskBase {
    const char *GetString();          // 0x007D1460 (vtable slot 6)
    void *Release(bool deleteThis);   // 0x007D16C0 (scalar deleting dtor)
    ~clSlotCoin();                    // 0x007D16F0 (vtable slot 0 body)

    uint8_t str_buffer[16];   // +0x001C  SSO buffer of the std::string
    uint32_t str_size;       // +0x002C
    uint32_t str_capacity;   // +0x0030
    uint32_t ptr_38;         // +0x0038
    uint32_t ptr_3c;         // +0x003C
    void UpdateFrame(uint32_t arg0); // 0x007D1BC0 (vtable slot 2)

    float position_40[3];    // +0x0040
    float field_4C;         // +0x004C
    uint8_t _reserved_50[0x8]; // +0x0050..0x0058
    float matrix_58[0x10];   // +0x0058  4x4 float matrix
    float matrix_98[0x10];   // +0x0098  4x4 float matrix
    uint8_t flag_D8;        // +0x00D8
    uint8_t *ptr_D9;        // +0x00D9  (byte-aligned object pointer)
    uint8_t flag_DA;        // +0x00DA
    uint8_t _reserved_DB[0x1]; // +0x00DB..0x00DC
    uint32_t ptr_DC;        // +0x00DC
    uint32_t object_E0;     // +0x00E0
    uint8_t _reserved_E4[0x8]; // +0x00E4..0x00EC
    uint32_t object_EC;     // +0x00EC
    uint8_t _reserved_F0[0x8]; // +0x00F0..0x00F8
    uint32_t object_F8;     // +0x00F8
    float field_FC;         // +0x00FC
};

// Slot frame helpers.
void clSlotCoin__helper_007D2310(void *self, uint32_t *out0, uint32_t *out1,
                                 uint32_t *out2);  // 0x007D2310
void build_rotation_matrix_b(float angle);         // 0x008380C0
void mat4_mul_vec4(const float *m, const float *v); // 0x005E3EB0
void fpu_leaf_00838180(float *vector);              // 0x00838180
uint32_t PtrEAFDDC();
void Vec3Arithmetic0040F960(float *out, float a, float b); // 0x0040F960
void Vec3Add(float *out, const float *a, const float *b);  // 0x0040F9C0
void Vec3Subtract(float *out, const float *a, const float *b); // 0x00410140

// Three-float vector used by the slot math (007D2310).
struct Float3 {
    float x;  // +0x00
    float y;  // +0x04
    float z;  // +0x08
};
extern const double g_slotDoubleA180C8; // 0x00A180C8
extern const double g_slotDoubleA180C0; // 0x00A180C0
void *helper_clAbnmlMagicBall_00433D40(const void *vector); // 0x00433D40
void math_subsystem_00433D20(float value, float scale);    // 0x00433D20
