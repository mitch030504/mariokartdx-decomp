#pragma once
// ---------------------------------------------------------------------------
// msg_misc2.h - second batch of small message helpers (B04-std msg slice,
// MK_AGP3_FINAL.exe v1.18.16).
// ---------------------------------------------------------------------------
#include <cstddef>
#include <cstdint>
namespace mkdx {
    namespace stdx {
// Object whose byte +0x38 is set once its constructor succeeded.
class Object38 {
public:
    unsigned char _Flag;           // +0x38
};
// Message sub-object: flag at +0x78, two pointers used by the error path.
class MsgSubObject {
public:
    unsigned char _Flag;           // +0x78
    void *_Field90;                // +0x90
    void *_FieldA0;                // +0xA0
};
// Object holding a small selector at +0xAC.
class ObjectAC {
public:
    std::uint32_t _Index;          // +0xAC
};
// Globals.
extern std::uint32_t g_msgInitFlag;     // 0x00EC3858
extern std::uint32_t g_msgInitCount;    // 0x00EC3860
extern float g_anchorScale;             // 0x00992668
extern std::uint32_t g_indexTableA[];   // 0x00A78B4C
extern std::uint32_t g_indexTableB[];   // 0x0098FFA0
// Helpers.
int ctor_849560(void *self, void *arg, void *vtable, void *inner);   // 0x00849560
void crt_atexit_8C6AED(void (*fn)());                              // 0x008C6AED
void msg_register_vtable(std::uint32_t a, void *table, std::uint32_t b); // 0x00868D60
void set_anchor_apply(void *params);                              // 0x0067C350
void locinfo_convert_byte(std::uint8_t *out, std::uint8_t in,
                          std::uint32_t *state, const void *locinfo); // 0x008B35AA
void msg_error_box(std::uint32_t width, std::uint32_t height,
                   void *text, std::uint32_t entry);              // 0x00854E70
void format_dispatch(void *self, void *format);                   // 0x004B8AB0
void msg_output(void *self, void *target, std::int32_t state);    // 0x004B9EB0
void name_object_assign(void *self, void *object);                // 0x00402F90
    }
}
