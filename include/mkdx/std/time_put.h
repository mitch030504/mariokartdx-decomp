#pragma once
#include "cont_common.h"
namespace mkdx {
    namespace stdx {
// std::time_put<char>-family facet, as far as the lifts show.  Vtable families
// 0x00944B30, 0x00944CDC and 0x00944FEC; the identity comes from those
// families only.  Objects are 0x14 bytes: facet base plus one pointer at +0x08.
struct time_put_facet {
    void *vptr;               // +0x00  vtable
    std::int32_t refs;        // +0x04  reference count
    char *str08;              // +0x08  released by the destructor
};
// Out-of-batch helpers.
extern void thunk_free_008C6B1C(void *ptr);                      // 0x008C6B1C
extern void time_put_ctor_008B607D(void *self, void *tmp, int count); // 0x008B607D  (LIKELY facet ctor)
extern void stl_string_runtime_00428320(msvc_string *self, std::uint32_t n, int c); // 0x00428320  (LIKELY resize)
extern int thunk_strftime_008C6FD8(char *dst, std::uint32_t maxsize,
                                   const char *format, void *tm, void *locale); // 0x008C6FD8
extern int crt_mbrtowc_008B3777(std::uint16_t *wc, const char *s,
                               std::int32_t n, void *state, void *locale); // 0x008B3777
extern std::size_t thunk_strlen_008C6E4A(const char *s);          // 0x008C6E4A
extern void get_field_0x4_008B6ADB(void *self, std::uint16_t wc); // 0x008B6ADB
extern void get_field_0x4_008B6B06(void *self, std::uint16_t wc); // 0x008B6B06
extern void time_put__helper_004BD2C0(void *self, int ch);        // 0x004BD2C0
extern void std_string_assign_n(msvc_string *self, std::uint32_t count, int ch); // 0x00404A90
// SEH scaffolding, named only so the call graph is accounted for.
extern void __EH_prolog3_GS();                                   // 0x008C6EC5
extern void __security_check_cookie_report();                    // 0x008C6F0F
// In-batch functions, in VA order.
void time_put_dtor_A(time_put_facet *self);                       // 0x008B65BE
void *time_put_deleting_dtor_A(time_put_facet *self, unsigned int flags); // 0x008B65DA
void time_put_dtor_B(time_put_facet *self);                       // 0x008B6901
void *time_put_deleting_dtor_B(time_put_facet *self, unsigned int flags); // 0x008B691D
void time_put_make_A(time_put_facet **pptr, const void *loc);     // 0x008B707A
void time_put_make_B(time_put_facet **pptr, const void *loc);     // 0x008B77C8
void *time_put_do_put_A(time_put_facet *self, void **result, void *arg1,
                       void *arg2, void *arg3, void *arg4, void *tm,
                       unsigned char ch20, unsigned char ch24);  // 0x008BB31E
void *time_put_do_put_B(time_put_facet *self, void **result, void *arg1,
                       void *arg2, void *arg3, void *arg4, void *tm,
                       unsigned char ch20, unsigned char ch24);  // 0x008BBF54
void time_put_dtor_C(time_put_facet *self);                       // 0x008C3211
void *time_put_deleting_dtor_C(time_put_facet *self, unsigned int flags); // 0x008C322D
void time_put_make_C(time_put_facet **pptr, const void *loc);     // 0x008C35AC
void *time_put_do_put_C(time_put_facet *self, void **result, void *arg1,
                       void *arg2, void *arg3, void *arg4, void *tm,
                       unsigned char ch20, unsigned char ch24);  // 0x008C486A
    }
}
