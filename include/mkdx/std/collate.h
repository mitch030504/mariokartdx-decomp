#pragma once
#include "cont_common.h"
namespace mkdx {
    namespace stdx {
// collate-family facet as far as the lifts show: vtable families
// 0x00944B98, 0x00944C68 and 0x00944F78; 0x10 bytes (facet base plus a
// two-word handle).
struct collate_facet {
    void *vptr;               // +0x00  vtable
    std::int32_t refs;        // +0x04  reference count
    void *handle08;           // +0x08
    std::intptr_t handle0C;   // +0x0C
};
// Out-of-batch helpers.
extern int crt_wcscoll_008C651A(void *handle, void *a1, void *a2,
    void *a3, void *a4);                                   // 0x008C651A
extern int std_lstrcoll_unsigned_short_008B6823(void *handle, void *a1,
    void *a2, void *a3, void *a4);                         // 0x008B6823
extern std::int32_t msg_invalid_string_position_0040FB20(std::uint32_t index,
    std::int32_t n);                                      // 0x0040FB20
extern std::int32_t helper_money_put_0074D710(std::int32_t n,
    std::uint32_t arg);                                   // 0x0074D710
extern std::int32_t msg_invalid_string_position_008B7ABB(std::uint32_t index,
    std::int32_t n);                                      // 0x008B7ABB
extern std::int32_t helper_money_put_008B9E88(std::int32_t n,
    std::uint32_t arg);                                   // 0x008B9E88
extern void std_string_assignment_clear_00404CA0(msvc_string *dst,
    const void *src);                                     // 0x00404CA0
extern void crt_getcoll_008C64B5(void **h1, void **h2);    // 0x008C64B5
extern void std_string_assign_n(msvc_string *self, std::uint32_t count,
    std::uint16_t ch);                                    // 0x00404A90
extern std::int32_t crt_wcsxfrm_008C65C3(char *dst, char *dstend,
    const std::uint16_t *first, const std::uint16_t *last,
    void *handle);                                        // 0x008C65C3
extern std::int32_t std_lstrxfrm_unsigned_short_008B6868(char *dst,
    char *dstend, const std::uint16_t *first, const std::uint16_t *last,
    void *handle);                                        // 0x008B6868
extern int crt_strcoll_008C6421(void *handle, void *a1, void *a2,
    void *a3, void *a4);                                   // 0x008C6421
extern std::int32_t crt_strxfrm_008C6683(char *dst, char *dstend,
    const char *first, const char *last, void *handle);    // 0x008C6683
extern void helper_collate_004283D0(msvc_string *out,
    std::uint32_t count, std::uint16_t ch);                // 0x004283D0
extern void __EH_prolog3_GS();                            // 0x008C6EC5
extern void __security_check_cookie_report();             // 0x008C6F0F
// In-batch functions, in VA order.
int collate_compare_w_A(collate_facet *self, void *a1, void *a2,
    void *a3, void *a4);                                   // 0x008B6728
std::uint32_t collate_hash_w(const std::uint16_t *first,
    const std::uint16_t *last);                            // 0x008B6749
int collate_compare_w_B(collate_facet *self, void *a1, void *a2,
    void *a3, void *a4);                                   // 0x008B689C
std::int32_t string_at_helper(msvc_string *self, std::uint32_t index,
    std::uint32_t arg2);                                  // 0x008B9FE9
std::int32_t string_at_helper_B(msvc_string *self, std::uint32_t index,
    std::uint32_t arg2);                                  // 0x008BB017
void *facet_string_assign(collate_facet *self, msvc_string *dst); // 0x008BF875
void collate_make_A(collate_facet **pptr, const void *src); // 0x008BF9F8
void collate_make_B(collate_facet **pptr, const void *src); // 0x008BFAAF
msvc_string *collate_transform_w_A(collate_facet *self, msvc_string *out,
    const std::uint16_t *first, const std::uint16_t *last); // 0x008C17DC
msvc_string *collate_transform_w_B(collate_facet *self, msvc_string *out,
    const std::uint16_t *first, const std::uint16_t *last); // 0x008C233B
int collate_compare_c(collate_facet *self, void *a1, void *a2,
    void *a3, void *a4);                                   // 0x008C3194
std::uint32_t collate_hash_c(const std::int8_t *first,
    const std::int8_t *last);                              // 0x008C31B5
void collate_make_C(collate_facet **pptr, const void *src); // 0x008C49A5
msvc_string *collate_transform_c(collate_facet *self, msvc_string *out,
    const char *first, const char *last);                  // 0x008C4EA6
// Out-of-batch helpers used by the registry builder (short aliases; see
// MAPPING-fragment.tsv).
extern std::uint64_t crt_getcoll_008C64B5();              // 0x008C64B5
extern std::uint64_t crt_getcoll_008B3631();              // 0x008B3631
extern void *registry_guard_00429740(void *registry);     // 0x00429740
extern void register_facet_008B3C4F(void *out, void *facet,
    void *guard);                                         // 0x008B3C4F
extern void *clone_facet_008C4A5C(void *guard, void *source); // 0x008C4A5C
extern void *clone_facet_008C36AB(void *guard, void *source); // 0x008C36AB
extern void *clone_facet_008C3748(void *guard, void *source); // 0x008C3748
extern void *clone_facet_008C37E5(void *guard, void *source); // 0x008C37E5
extern void *clone_facet_008C3882(void *guard, void *source); // 0x008C3882
extern void *clone_facet_008C3D9D(void *guard, void *source); // 0x008C3D9D
extern void *clone_facet_008C3E3A(void *guard, void *source); // 0x008C3E3A
extern void *clone_facet_008C3ED7(void *guard, void *source); // 0x008C3ED7
extern void add_time_facet_008C32D8(void *facet, std::uint32_t arg,
    std::uint32_t flag);                                  // 0x008C32D8
extern void time_put_ctor_008B607D(void *facet);          // 0x008B607D
extern void *collate_make_C(void *self, std::uint32_t a,
    std::uint32_t b);                                     // 0x008C49A5
// In-batch functions, in VA order.
void collate_registry_init_008C4AF9(void *self, std::uint32_t arg8,
    std::uint32_t flags, void *out, void *source);         // 0x008C4AF9
    }
}
