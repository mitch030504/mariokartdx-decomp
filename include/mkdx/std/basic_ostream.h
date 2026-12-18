#pragma once
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// Shared layout of the std::basic_ios<char> virtual base, as far as the lifts
// in this batch establish it.  Holds only evidenced fields; the gaps are
// unknown.
struct basic_ios {
    std::uint8_t pad00[0x0C];   // +0x00..+0x0B  not established
    std::uint32_t state;       // +0x0C  stream state flags (badbit = 4 set here)
    std::uint8_t pad10[0x28];   // +0x10..+0x37  not established
    void *rdbuf_;              // +0x38  stream buffer (compared with 0, stored)
    void *tie_;                // +0x3C  cleared right after the buffer is set
    std::uint16_t fill_;       // +0x40  fill character (word store)
};
// Out-of-batch helpers called from this group (see state/externals.tsv).
extern void *sub_429700(void *out);         // 0x00429700
extern std::uint32_t sub_46BAD0(void *arg); // 0x0046BAD0
extern void sub_8B2F71(void *out, int arg); // 0x008B2F71
extern void sub_8B2F99(void *loc);          // 0x008B2F99
extern void sub_429510(void *self);         // 0x00429510
extern void sub_42A240(void *self, std::uint32_t state, int clear); // 0x0042A240
void *basic_ostream_ctor(void *self, void *rdbuf);            // 0x0046AD00
std::uint32_t basic_ios_init_helper(basic_ios *self);         // 0x0046AF90
void *basic_ostream_deleting_dtor_A(void *self, unsigned int flags); // 0x0046BF80
void basic_ostream_vptr_A(void *self);                        // 0x0046BFD0
void *basic_ostream_deleting_dtor_B(void *self, unsigned int flags); // 0x004BDF50
void basic_ostream_dtor_B(void *self);                        // 0x004BDFA0
void basic_ostream_vptr_B(void *self);                        // 0x004BDFC0
    }
}
