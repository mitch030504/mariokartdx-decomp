#pragma once
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// std::messages<char> facet family, as far as the lifts show.
// The vtable families seen here are 0x00944BAC, 0x00944C7C and 0x00944F8C;
// the identity comes from those families only.  The facet objects the
// factories build are 8 bytes: vptr + refcount, no data members.
struct messages_facet {
    void *vptr;      // +0x00  vtable
    std::int32_t refs; // +0x04  reference count (set to 0 on construction)
};
// Out-of-batch helpers (same roles as in the _Mpunct group; see
// state/externals.tsv).  0x008C6E5C / 0x008C6EFB are the lock pair.
extern void lockit_init(int kind);                       // 0x008C6E5C
extern void lockit_done(int kind);                       // 0x008C6EFB
extern void locale_tmp_ctor(void *out, void *facet);     // 0x00429990
extern void locale_tmp_dtor(void *tmp);                  // 0x00429A60
// Callees in other groups.
extern void helper_money_put_0046B530(void *self, void *arg); // 0x0046B530
extern void helper_money_put_008BDE24(void *self, void *arg); // 0x008BDE24
extern void stl_runtime_00461480(void *self, void *arg);      // 0x00461480
// In-batch functions, in VA order.
int messages_neg1_008B68BD();                                   // 0x008B68BD
void messages_make_facet_A(messages_facet **pptr, const void *loc); // 0x008B72D7
void messages_make_facet_B(messages_facet **pptr, const void *loc); // 0x008B7635
void *messages_forward_A_008BB653(void *self, void *, void *, void *, void *arg4); // 0x008BB653
void *messages_forward_B_008BF805(void *self, void *, void *, void *, void *arg4); // 0x008BF805
void messages_noop_008C31F5(void *self);                        // 0x008C31F5
void messages_make_facet_C(messages_facet **pptr, const void *loc); // 0x008C3419
void *messages_forward_C_008C4935(void *self, void *, void *, void *, void *arg4); // 0x008C4935
    }
}
