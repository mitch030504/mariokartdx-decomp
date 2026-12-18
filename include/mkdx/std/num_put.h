#pragma once
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// std::num_put<wchar_t> (vtable 0x00944B70) and std::num_put<unsigned short>
// (vtable 0x00944C40) share one source body in the guest; the wrappers below
// appear twice, once per instantiation.
// Type-tag constants passed to the formatting core.  They have no RTTI at
// these addresses (they are vtable+4 style pointers), so their exact role is
// not established; the trailing hex varies with the value type.
struct num_put_wchar {          // std::num_put<wchar_t>  (vtable 0x00944B70)
    void *vptr;                 // +0x00
    std::uint32_t field04;      // +0x04  cleared by the facet factory
    std::uint32_t field08;      // +0x08  low word of the 0x008B3631 result
    std::uint32_t field0C;      // +0x0C  high word of the 0x008B3631 result
};
struct num_put_ushort {         // std::num_put<unsigned short>  (vtable 0x00944C40)
    void *vptr;                 // +0x00
    std::uint32_t field04;      // +0x04  cleared by the facet factory
    std::uint32_t field08;      // +0x08  low word of the 0x008B3631 result
    std::uint32_t field0C;      // +0x0C  high word of the 0x008B3631 result
};
extern void *const g_vt_944B70;   // 0x00944B70  num_put<wchar_t>
extern void *const g_vt_944C40;   // 0x00944C40  num_put<unsigned short>
extern void *const g_vt_9B3DD0;   // 0x009B3DD0
extern void *const g_vt_9B3DD4;   // 0x009B3DD4
extern void *const g_vt_9B3DD8;   // 0x009B3DD8
extern void *const g_vt_9B3DDC;   // 0x009B3DDC
extern void *const g_vt_9B3DE0;   // 0x009B3DE0
// Formatting core helpers (group members reconstructed later in this file).
extern int helper_num_put_008B66B0(void *self, void *out, void *tag, std::uint32_t fmt, int extra, ...);
extern void *helper_num_put_008B9A72(void *self, int a, int b, int c, void *facet, int d, void *buf, int len);
extern void *helper_num_put_008B9C7D(void *self, int a, int b, int c, void *facet, int d, void *buf, int len);
extern int thunk_sprintf_s_008C6A46(void *buf, int size, ...); // 0x008C6A46
extern void get_field_0x4_008B6ADB(void *it, int fill);            // 0x008B6ADB
extern void alias_of_std_sputc_008B696F_008B6B06(void *it, int fill); // 0x008B6B06
extern void lockit_init(int kind);                                  // 0x008C6E5C
extern void lockit_done(int kind);                                  // 0x008C6EFB
extern void runtime_error__vtable_init_00429990(void *out, void *id); // 0x00429990
extern std::uint64_t crt_getcoll_008B3631();                        // 0x008B3631
extern void crt_stl_deallocation_00429A60(void *p);                 // 0x00429A60
extern void __security_check_cookie(std::uint32_t cookie);       // 0x008C68A1
// This group.
void *num_put_wchar_put_a(void *self, int p08, int p0C, int p10, int p14, int p18, int p1C); // 0x008BB438
void *num_put_wchar_put_b(void *self, int p08, int p0C, int p10, int p14, int p18, int p1C); // 0x008BB4A6
void *num_put_wchar_put_c(void *self, int p08, int p0C, int p10, int p14, int p18, int p1C, int p20); // 0x008BB514
void *num_put_wchar_put_d(void *self, int p08, int p0C, int p10, int p14, int p18, int p1C, int p20); // 0x008BB585
void *num_put_wchar_put_e(void *self, int p08, int p0C, int p10, int p14, int p18, int p1C); // 0x008BB5F6
void *num_put_ushort_put_a(void *self, int p08, int p0C, int p10, int p14, int p18, int p1C); // 0x008BB9D4
void *num_put_ushort_put_b(void *self, int p08, int p0C, int p10, int p14, int p18, int p1C); // 0x008BBA42
void *num_put_ushort_put_c(void *self, int p08, int p0C, int p10, int p14, int p18, int p1C, int p20); // 0x008BBAB0
void *num_put_ushort_put_d(void *self, int p08, int p0C, int p10, int p14, int p18, int p1C, int p20); // 0x008BBB21
void *num_put_ushort_put_e(void *self, int p08, int p0C, int p10, int p14, int p18, int p1C); // 0x008BBB92
void num_put_format_spec_008B6649(int, char *out, char conv, int flags); // 0x008B6649
void num_put_format_type_008B66B0(int, char *out, const char *type, int flags); // 0x008B66B0
int num_put_wchar_getcat(void **pcat, const void *loc);             // 0x008B718C
int num_put_ushort_getcat(void **pcat, const void *loc);            // 0x008B74F4
void num_put_fill_pad_a_008B7888(int, void **out, int it_a, int it_b, int fill, unsigned int count); // 0x008B7888
void num_put_fill_pad_b_008B7962(int, void **out, int it_a, int it_b, int fill, unsigned int count); // 0x008B7962
    }
}
