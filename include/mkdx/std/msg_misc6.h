#pragma once
// ---------------------------------------------------------------------------
// msg_misc6.h - shapes of the cont-msg4 msg slice (MK_AGP3_FINAL.exe v1.18.16).
// Only members the lifts reach are declared; // +0xNN is the guest byte offset.
// ---------------------------------------------------------------------------
#include "std_common.h"
#include "std_containers.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 00730060: object with a subobject at +0xE4 and a link pointer at +0x08.
// ---------------------------------------------------------------------------
class SubE4 {
public:
    char _Pad00[0x28];             // +0x00
    unsigned char _Flag28;         // +0x28
    char _Pad29[7];                // +0x29
    std::uint32_t _Word30;         // +0x30
};
class MsgObject {
public:
    void *_Link08;                 // +0x08
    char _Pad0C[0xC8];             // +0x0C
    void *_PtrD4;                  // +0xD4
    std::uint32_t _WordDC;         // +0xDC
    char _PadE0[4];                // +0xE0
    SubE4 _SubE4;                  // +0xE4
    float _F124;                   // +0x124
    std::uint32_t _Word12C;        // +0x12C
    std::uint32_t _Word134;        // +0x134
};
// Vtable of the object stored at *self->_Link08; only slot +0x5C is reached.
class Vtbl5C {
public:
    void *slots[0x17];
    std::uint32_t (*slot5C)(void *arg);   // +0x5C
};
void msg_object_init_e4(MsgObject *self);
void subobject_init_8EF8D0(void *self);                    // 0x008EF8D0
// ---------------------------------------------------------------------------
// 00896810: scanner over a byte range [begin, cur).
// ---------------------------------------------------------------------------
class JsonRange {
public:
    char *_End;                    // +0x50
    char *_Cur;                    // +0x54
};
void json_scan_number(JsonRange *self);
// ---------------------------------------------------------------------------
// 00604C80: command state object.
// ---------------------------------------------------------------------------
class CommandState {
public:
    char _Pad00[4];                // +0x00
    std::uint32_t _Word04;         // +0x04
    char _Pad08[0x100];            // +0x08
    unsigned char _Byte108;        // +0x108
    char _Pad109[7];               // +0x109
    unsigned char _Byte110;        // +0x110
    char _Pad111[4];               // +0x111
    std::uint16_t _Word115;        // +0x115
    std::uint32_t _Word117;        // +0x117
    std::uint16_t _Word11B;        // +0x11B
    char _Pad11D[3];               // +0x11D
    std::uint32_t _Word120;        // +0x120
};
bool command_state_init(CommandState *self);
void init_helper_8AD460(int a, int b, int c);              // 0x008AD460
// ---------------------------------------------------------------------------
// 007CEA80: camera parameter record.
// ---------------------------------------------------------------------------
class CamParams {
public:
    std::uint32_t _W00;            // +0x00
    std::uint32_t _W04;            // +0x04
    std::uint32_t _W08;            // +0x08
    std::uint32_t _W0C;            // +0x0C
    float _F10;                    // +0x10
    float _F14;                    // +0x14
    float _F18;                    // +0x18
    float _F1C;                    // +0x1C
    float _F20;                    // +0x20
    float _F24;                    // +0x24
    float _F28;                    // +0x28
    float _F2C;                    // +0x2C
    float _F30;                    // +0x30
    float _F34;                    // +0x34
};
void cam_params_init(CamParams *self);
// ---------------------------------------------------------------------------
// 00730010: object with a vtable at +0x00 and a link at +0x08.
// ---------------------------------------------------------------------------
class MsgObject2 {
public:
    void **_Vptr00;                // +0x00
    char _Pad04[4];                // +0x04
    void *_Link08;                 // +0x08
};
// Argument block filled for the virtual call at vtable slot +0x2C.
// _Uninit00 is never written by the lift; it stays uninitialised.
struct MsgArgs {
    std::uint32_t _Uninit00;       // +0x00
    std::uint32_t _Code04;         // +0x04
    std::uint32_t _Result08;       // +0x08
    unsigned char _Flag0C;         // +0x0C
    unsigned char _Byte0D;         // +0x0D
    float _F10;                    // +0x10
    float _F14;                    // +0x14
    float _F18;                    // +0x18
};
void msg_object_init_2(MsgObject2 *self);
// ---------------------------------------------------------------------------
// 007FDAF0: widget with a child object at +0xC04.
// ---------------------------------------------------------------------------
class Widget4 {
public:
    char _Pad00[0xC04];            // +0x00
    void *_ObjC04;                 // +0xC04
};
// The child object's members reached by 007FDAF0.
class Child4 {
public:
    char _Pad00[0x44];             // +0x00
    void *_Field44;                // +0x44
    char _Pad48[4];                // +0x48
    void *_Field4C;                // +0x4C
};
class Owner4 {
public:
    char _Pad00[0x58];             // +0x00
    void **_Vptr58;                // +0x58
};
void popup_swtex_a(Widget4 *self);
void print_4032E0(const char *format, ...);                      // 0x004032E0
// ---------------------------------------------------------------------------
// 008EA4C0: effect object constructor.
// ---------------------------------------------------------------------------
class EffectObject {
public:
    void *_Vptr00;                 // +0x00
    void *_Vptr04;                 // +0x04
    std::uint32_t _W08;            // +0x08
    std::uint32_t _W0C;            // +0x0C
    std::uint32_t _W10;            // +0x10
    std::uint32_t _W14;            // +0x14
    std::uint32_t _W18;            // +0x18
    std::uint32_t _W1C;            // +0x1C
    std::uint32_t _W20;            // +0x20
    std::uint32_t _W24;            // +0x24
    std::uint32_t _W28;            // +0x28
    unsigned char _B2C;            // +0x2C
    char _Pad2D[7];                // +0x2D
    std::uint16_t _W34;            // +0x34
    char _Pad36[2];                // +0x36
    std::uint32_t _W38;            // +0x38
    std::uint32_t _W3C;            // +0x3C
    std::uint32_t _W40;            // +0x40
    char _Pad44[0xA0];             // +0x44
    unsigned char _BytesE4[8];     // +0xE4
    std::uint32_t _WordsEC[8];     // +0xEC
};
void effect_object_construct(EffectObject *self);
// ---------------------------------------------------------------------------
// 008B677E: value-to-range classification.
// ---------------------------------------------------------------------------
std::int32_t range_lookup(std::int32_t unused, std::uint16_t value,
                          std::uint16_t a, std::uint16_t b, std::uint16_t c);
// ---------------------------------------------------------------------------
// 00895A10: char string value at +0x00 (SSO threshold 0x10).
// ---------------------------------------------------------------------------
class StringVal6 {
public:
    union {
        char *_Ptr;                // +0x00
        char _Buf[16];             // +0x00
    } _Bx;
    std::uint32_t _Mysize;         // +0x10
    std::uint32_t _Myres;          // +0x14
};
StringVal6 *string_construct_from_text(StringVal6 *self, void *owner, const char *text);
void *format_611410(void *self, std::uint32_t zero, const char *text,
                    std::uint32_t length);                      // 0x00611410
void string_assign_404690(StringVal6 *self, std::uint32_t value); // 0x00404690
// ---------------------------------------------------------------------------
// 0060D9A0: release of the old pair after a shared-pointer assignment.
// ---------------------------------------------------------------------------
void shared_ptr_assign_0060D9A0(RefPair *self, void *object);
void refpair_release_60D900(RefPair *pair);                      // 0x0060D900
// ---------------------------------------------------------------------------
// 0071C0D0: singleton shutdown.
// ---------------------------------------------------------------------------
void singleton_shutdown();
void helper_720190();                                           // 0x00720190
// ---------------------------------------------------------------------------
// 008708E0: one-time global lookup.
// ---------------------------------------------------------------------------
std::uint32_t global_get(std::uint32_t arg);
// ---------------------------------------------------------------------------
// Globals of this slice.
// ---------------------------------------------------------------------------
extern float g_defaultFov;                    // 0x0098CF10
extern void *g_msgType_9EF8E8;                // 0x009EF8E8
extern void *g_msgType_9EF8DC;                // 0x009EF8DC
extern const char g_popupFormat[];            // 0x009FA928
extern void *const g_vt_948D50;               // 0x00948D50
extern void *const g_vt_A15454;               // 0x00A15454
extern unsigned char g_commandFlag;           // 0x00EC5C00
extern unsigned char g_commandIndex;          // 0x00EC6261
extern unsigned char g_commandTable[];        // 0x00EC6A70
extern const std::uint32_t g_camInitWord0;    // 0x00A04A60
extern const std::uint32_t g_camInitWord1;    // 0x00A04A64
extern const std::uint32_t g_camInitWord2;    // 0x00A04A68
extern const std::uint32_t g_camInitWord3;    // 0x00A04A6C
extern void *g_singletonAAAC64;               // 0x00AAAC64
extern void (*g_freeFunc_9431C0)(void *, unsigned);         // 0x009431C0
extern void (*g_otherFunc_9431A4)(void *);                   // 0x009431A4
extern void (*g_copyFunc_943470)(void *, const void *, unsigned); // 0x00943470
extern const char g_text_9B0800[];            // 0x009B0800
extern unsigned char g_initFlag;              // 0x00EC3898
extern std::uint32_t g_value;                 // 0x00EC389C
extern void *(*g_create_943150)(void *);      // 0x00943150
extern void *(*g_lookup_943158)(void *, void *); // 0x00943158
extern const char g_arg_A1397C[];             // 0x00A1397C
extern const char g_arg_A139C0[];             // 0x00A139C0
    }
}
