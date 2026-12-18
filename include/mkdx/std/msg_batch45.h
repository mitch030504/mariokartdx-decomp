#pragma once
// ---------------------------------------------------------------------------
// msg_batch45.h - msg shapes of the cont-msg15 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "mkdx/std/msg_batch33.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 00835AA0 - look up one record and report whether the lookup found it.
// Mixed convention: text in ecx, out at [ebp+8], row at [ebp+0xC], the record
// source object in edx (copied to edi).  Returns al.
//   if (!out) return false;
//   str = text (Dinkum string local, capacity 0xF);
//   index = 0x00834440(source, &str, 0);
//   release str if heap-backed (live-block count, 0x00943480);
//   if (index < 0) return false;
//   table = [ [source+4] + 0x20 ];
//   record = table[index*2] + row*7*4;
//   0x0047CC70(0x00A10230, record);
//   *out = (result == 0); return true;
// The record layout and the role of 0x0047CC70 are not established.
// ---------------------------------------------------------------------------
class RecordSource {
public:
    char _Reserved0[4];
    void *_Field4;                            // +0x04
};
extern char g_staticA10230[];                 // 0x00A10230 (this for 0x0047CC70;
                                              //  adjacent to g_vt_A10200, role not established)
// 0x00834440 - searches a record structure for the text; ecx = text too.
std::int32_t record_vector_search_00834440(void *source, void *text,
                                           std::uint32_t flags);
// 0x0047CC70 - ecx = self, edi = record, no stack arguments.
std::int32_t stl_runtime_0047CC70(void *self, void *record);
void __security_check_cookie();               // 0x008C68A1 (scaffolding)
bool check_record_00835AA0(char *text, bool *out, std::uint32_t row,
                           RecordSource *source);
    }
}
#pragma pack(pop)
