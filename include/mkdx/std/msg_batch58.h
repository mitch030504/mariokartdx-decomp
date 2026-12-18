#pragma once
// ---------------------------------------------------------------------------
// msg_batch58.h - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// Only members the lifts reach are declared; // +0xNN is the guest byte offset.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 007B79F0 - boot/scene record initialisation.  The record's name at +0x135 is
// compared with the name at +0x4C of the context behind [0x00EC3738]; equal
// names take the short init path, a different name goes through the global
// message init (once) and a vsprintf_s into the context at +0x10C.
// ---------------------------------------------------------------------------
class BootScene {
public:
    char _Reserved00[0x38];    // +0x00
    char _State38;            // +0x38  state-machine subobject (lea only)
    char _Reserved39[0xF7];   // +0x39
    std::uint32_t _Word130;    // +0x130
    char _Reserved134;        // +0x134
    char _Name135;            // +0x135  name compared with the context name
    char _Reserved136[0x26];   // +0x136
    char _Buf15C;             // +0x15C  SSO buffer (read as a pointer when _Word170 >= 0x10)
    char _Reserved15D[0x13];   // +0x15D
    std::uint32_t _Word170;    // +0x170
    char _Reserved174[4];     // +0x174
    std::uint32_t _Word178;    // +0x178
    char _Reserved17C[2];     // +0x17C
    unsigned char _Byte17E;    // +0x17E
    char _Reserved17F[5];     // +0x17F
    unsigned char _Byte184;    // +0x184
};
class BootContextEC3738 {
public:
    char _Reserved00[0x4C];    // +0x00
    char _Name4C;            // +0x4C
    char _Reserved4D[0xA3];   // +0x4D
    std::uint32_t _FieldF0;    // +0xF0
    char _ReservedF4[8];     // +0xF4
    std::uint32_t _FieldFC;    // +0xFC
    char _Reserved100[8];    // +0x100
    std::uint32_t _Field108;   // +0x108
    std::uint32_t _Field10C;   // +0x10C
};
class BootAtEC2A0C {
public:
    char _Reserved00[0xDBC];   // +0x00
    std::uint32_t _FieldDBC;   // +0xDBC
};
// Callees (symbol map names; roles are LIKELY unless the lift shows them).
void log_enabled(int level, const char *tag);              // 0x00830D10
void state_machine_set_00773940(void *self, int state);    // 0x00773940
int atexit(void (*handler)());                             // 0x008C6AED
void network_log_write(int a, const char *text, int b);     // 0x00868D60
void crt_vsprintf_s_100_00601A80(void *dst, const char *format,
                                const char *format2,
                                const char *text);         // 0x00601A80
void clTaskBase__helper_007B8360(void *self);               // 0x007B8360
std::uint8_t player_input_locked(void *self);               // 0x006CAF80
int clScene__elapsed_frames(void *self);                    // 0x007FB820
void boot_record_clear(void *self);                        // 0x007B8240
// Globals (existing names reused where another header already had one).
extern void *g_objectEC3738;                               // 0x00EC3738
extern char g_str9FC588[];                                 // 0x009FC588
extern std::uint32_t g_msgInitFlag;                         // 0x00EC3858
extern char g_atexitRecord_942600;                          // 0x00942600
extern std::uint32_t g_msgInitCount;                        // 0x00EC3860
extern char g_str9FC4E0[];                                  // 0x009FC4E0
extern char g_str9B54DC[];                                  // 0x009B54DC
extern char g_str9B5510[];                                  // 0x009B5510
extern void *g_atEC2A0C;                                    // 0x00EC2A0C
extern void *g_msgOwner;                                    // 0x00EAEE60
extern void *g_ptrEAEE6C;                                   // 0x00EAEE6C
void boot_scene_init_007B79F0(BootScene *self);
    }
}
#pragma pack(pop)
