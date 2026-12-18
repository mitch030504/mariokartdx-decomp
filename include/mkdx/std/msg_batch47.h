#pragma once
// ---------------------------------------------------------------------------
// msg_batch47.h - msg shapes of the cont-msg15 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 008D7150 - audio_reverb_param_set (symbol map name).  Free function with a
// register convention: id in eax, out pointer at [esp+4], context in esi.
//   if (!out) return 0x80000015;                     (E_POINTER-like)
//   node = [0xEABBC8]->+8, walked through +8 until node->+0x18 == id;
//   if (!node) { *out = 0; return 0x80000013; }      (not-found-like)
//   rc = node->+0x28([0xEABBBC], 0, [0xEABBB4], [0xEABBB0], 0, &local);
//   if (rc < 0) { *out = 0; return 0x8000000E; }
//   if ((local + 0x20) != 0) {
//     handle = 0x008D6FC0(local + 0x30, esi);
//     if (!handle) { *out = 0; return 0x80000005; }
//     if (0x008CEB20([0xEABBBC], [0xEABBB4], [0xEABBB0]) >= 0) {
//       *out = handle; return 0;
//     }
//     0x008D6F30();
//   }
//   *out = 0; return 0x8000000E;
// The HRESULT-like codes and the roles of the globals are not established.
// ---------------------------------------------------------------------------
class AudioNode {
public:
    char _Reserved0[8];
    AudioNode *_Next8;                        // +0x08
    char _ReservedC[0x18 - 0xC];
    std::uint32_t _Id18;                      // +0x18
    char _Reserved1C[0x28 - 0x1C];
    std::int32_t (*_Slot28)(std::uint32_t, std::uint32_t, std::uint32_t,
                           std::uint32_t, std::uint32_t,
                           std::uint32_t *);  // +0x28
};
class AudioListHead {
public:
    char _Reserved0[8];
    AudioNode *_First8;                       // +0x08
};
extern void *g_ptrEABBC8;                    // 0x00EABBC8 (list head object)
extern std::uint32_t g_wordEABBB0;            // 0x00EABBB0
extern std::uint32_t g_wordEABBB4;            // 0x00EABBB4
extern std::uint32_t g_wordEABBBC;            // 0x00EABBBC
// 0x008CEB20 - three stack arguments (0xEABBBC, 0xEABBB4, 0xEABBB0 values);
// the created handle is also in eax at the call.
std::int32_t nus3_nsfx_init_008CEB20(std::uint32_t a, std::uint32_t b,
                                     std::uint32_t c);
// 0x008D6F30 - no stack arguments at the call.
void audio_allocator_free_locked_008D6F30();
// 0x008D6FC0 - object in eax, context pushed; returns a handle.
std::uint32_t sub_8D6FC0(char *object, std::uint32_t context);
std::int32_t audio_reverb_param_set(std::uint32_t id, std::uint32_t *out,
                                    std::uint32_t context);
    }
}
#pragma pack(pop)
