#pragma once
// ---------------------------------------------------------------------------
// msg_batch34.h - msg shapes of the cont-msg13 continuation (B04-std).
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
// 007F9A40 - honor texture record update (`this` in ecx, moved to esi; no
// stack arguments).
//   - the singleton 0x00EAEEB8 is read as five words; +0 and +4 feed
//     0x006F4410 (out record, object, word0), +0x10 is added to the final
//     dispatch value (+8/+0xC are loaded into dead locals);
//   - an index comes from the lookup record (+0x10, plus 4 when the lookup
//     object is null and the +0x18 selector is in [0x86,0x108]);
//   - [this+0x178]->+0x40 + index*0x14 is the 0x14-byte record address;
//   - when the +8 object exists, its vtable +0x24 (format 0x009DA2A8
//     "HONOR_TEX") returns a sub-index and the record at
//     [[+8]+0x1C] + sub-index*0x14 is filled {record, 0.0f, 0.0f, 1.0f, 1.0f};
//   - finally the dispatch object [this+0x150]+0x58 gets vtable +0x14
//     (key 0x49159405, value = [this + ((this+0x18C) + [this+0x188]*4)*4 +
//     0x194] + singleton+0x10).
// The exact meaning of the arrays is not established.
// ---------------------------------------------------------------------------
class HonorSink;
class HonorSub70;
struct HonorSinkVtbl {
    void *_Reserved0[5];                                       // slots 0..4
    void (*_Slot14)(HonorSink *self, std::uint32_t key,
                    std::uint32_t value);                      // +0x14
};
class HonorSink {
public:
    HonorSinkVtbl *_Vtbl0;                                     // +0x00
};
struct HonorSub70Vtbl {
    void *_Reserved0[9];                                       // slots 0..8
    std::uint32_t (*_Slot24)(HonorSub70 *self,
                             const char *format);              // +0x24
};
class HonorSub70 {
public:
    HonorSub70Vtbl *_Vtbl0;                                    // +0x00
    char _Reserved4[0x18];
    void *_Ptr1C;                                             // +0x1C
};
class HonorOwner150 {
public:
    char _Reserved0[8];
    void *_Ptr8;                                              // +0x08
    char _ReservedC[0x58 - 0xC];
    HonorSink _Sink58;                                        // +0x58
};
class HonorRecordOwner {
public:
    char _Reserved0[0x40];
    char *_Base40;                                            // +0x40
};
class HonorObj {
public:
    char _Reserved0[0x150];
    HonorOwner150 *_Owner150;                                 // +0x150
    HonorOwner150 *_Owner154;                                 // +0x154 (LIKELY the same class as +0x150)
    HonorOwner150 *_Owner158;                                 // +0x158 (LIKELY the same class as +0x150)
    char _Reserved15C[0x178 - 0x15C];
    HonorRecordOwner *_Owner178;                              // +0x178
    char _Reserved17C[0x188 - 0x17C];
    std::int32_t _Index188;                                   // +0x188
    std::uint32_t _Value18C;                                   // +0x18C
};
class LookupGlobalEAEEB8 {
public:
    std::uint32_t _Word0;                                      // +0x00
    std::uint32_t _Word4;                                      // +0x04
    std::uint32_t _Word8;                                      // +0x08
    std::uint32_t _WordC;                                      // +0x0C
    std::uint32_t _Word10;                                     // +0x10
};
extern LookupGlobalEAEEB8 *g_lookupEAEEB8;                     // 0x00EAEEB8
extern char g_format9DA2A8[];                                  // 0x009DA2A8
// 0x006F4410 - record getter: ecx = object, eax = out record, stack = word.
void itemcategory_record_get_006F4410(void *self, void *out,
                                      std::uint32_t arg);     // 0x006F4410
void msg_honor_tex_7F9A40(HonorObj *self);
    }
}
#pragma pack(pop)
