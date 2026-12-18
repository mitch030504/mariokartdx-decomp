#pragma once
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// The guest instantiates std::ctype three times; the type names below are
// the guest's own RTTI names.  Only members touched by this group's lifts are
// declared.
struct ctype_char {           // std::ctype<char>  (vtable 0x009447EC)
    void *vptr;               // +0x00
    std::uint32_t field04;    // +0x04  stored constructor argument (role not established)
    std::uint32_t field08;    // +0x08  first of four words filled by 0x008B3361
    std::uint32_t field0C;    // +0x0C
    std::uint32_t field10;    // +0x10
    std::uint32_t field14;    // +0x14
};
struct ctype_wchar {          // std::ctype<wchar_t>  (vtable 0x00944AC0)
    void *vptr;               // +0x00
    std::uint32_t field04;    // +0x04  cleared by the facet factory
    std::uint32_t field08;    // +0x08  first of four words filled by 0x008B3361
    std::uint32_t field0C;    // +0x0C
    std::uint32_t field10;    // +0x10  array released by the deleting destructor
    std::uint32_t field14;    // +0x14  length/owner flag guarding field10
    std::uint32_t field18;    // +0x18  low word of the 0x008B3631 result
    std::uint32_t field1C;    // +0x1C  high word of the 0x008B3631 result
};
struct ctype_ushort {        // std::ctype<unsigned short>  (vtable 0x00944AF8)
    void *vptr;               // +0x00
    std::uint32_t field04;    // +0x04  cleared by the facet factory
    std::uint32_t field10;    // +0x10  array released by the destructor
    std::uint32_t field14;    // +0x14  length/owner flag guarding field10
};
extern void *const g_vt_9447EC;   // 0x009447EC  ctype<char>
extern void *const g_vt_944AF8;   // 0x00944AF8  ctype<unsigned short>
extern void *const g_vt_944AC0;   // 0x00944AC0  ctype<wchar_t>
extern void *const g_vt_944734;   // 0x00944734  locale::facet
// Helpers of this group's own families (declared here, reconstructed later in
// this file when their VA is part of the group).
extern int helper_ctype_008B3254(int ch, void *table);            // 0x008B3254
extern int helper_ctype_008B33C1(int ch, void *table);            // 0x008B33C1
extern std::uint32_t *crt_getctype_008B3361(std::uint32_t *out);  // 0x008B3361
extern int helper_ctype_008B3952(int ch, void *vec);              // 0x008B3952
extern int helper_ctype_008B38EA(int ch, void *vec);              // 0x008B38EA
extern int crt_mbrtowc_008B3777(unsigned short *wc, const char *s, std::size_t n, void *state, void *cvt); // 0x008B3777
extern int helper_codecvt_008B35AA(char *out, unsigned short wc, void *state, void *cvt); // 0x008B35AA
extern std::uint64_t crt_getcoll_008B3631();                      // 0x008B3631
extern void __security_check_cookie(std::uint32_t cookie);        // 0x008C68A1
extern void runtime_error__vtable_init_00429990(void *out, void *id); // 0x00429990
extern void crt_stl_deallocation_00429A60(void *p);               // 0x00429A60
extern void thunk_free_008C6B1C(void *p);                          // 0x008C6B1C
extern void lockit_init(int kind);                                  // 0x008C6E5C
extern void lockit_done(int kind);                                  // 0x008C6EFB
extern void std_init_008B5FDF(void *facet, void *locinfo);          // 0x008B5FDF
extern void *thunk_lc_handle_func_008C6F3C();                      // 0x008C6F3C
extern void *thunk_lc_codepage_func_008C6F36();                    // 0x008C6F36
extern int thunk_isupper_008C6F30(int c);                          // 0x008C6F30
extern int thunk_islower_008C6F48(int c);                          // 0x008C6F48
extern void *thunk_pctype_func_008C6F2A();                         // 0x008C6F2A
extern int thunk_crtlcmapstringa_008C6F24(int loc, void *plocimp, int flags, const char *src, int srclen, char *dst, int dstlen, void *pcvt, int wide);
extern int thunk_crtlcmapstringw_008C6F78(int loc, void *out, int a, void *in, int flags, void *plocimp);
extern int (*g_fn_9430A0)(int, int, int, int);                      // 0x009430A0
// This group.
unsigned char *ctype_char_loop_a(ctype_char *self, unsigned char *first, unsigned char *last); // 0x00429820
int ctype_char_single_a(ctype_char *self, unsigned char c);       // 0x00429850
unsigned char *ctype_char_loop_b(ctype_char *self, unsigned char *first, unsigned char *last); // 0x00429870
int ctype_char_single_b(ctype_char *self, unsigned char c);       // 0x004298A0
unsigned char *ctype_char_copy_range(ctype_char *, unsigned char *first, unsigned char *last, unsigned char *dest); // 0x004298C0
unsigned char ctype_char_identity_a(ctype_char *, unsigned char c); // 0x004298F0
unsigned char *ctype_char_copy_range_b(ctype_char *, unsigned char *first, unsigned char *last, char dfault, unsigned char *dest); // 0x00429900
unsigned char ctype_char_identity_b(ctype_char *, unsigned char c, char dfault); // 0x00429930
ctype_char *ctype_char_ctor(ctype_char *self, void *arg04);        // 0x00429940
void *ctype_wchar_deleting_dtor(ctype_wchar *self, unsigned int flags); // 0x0046B670
int ctype_wchar_helper_0046B6C0(void *self, int a, int b, int c);  // 0x0046B6C0
bool ctype_wchar_is_single(ctype_wchar *self, unsigned short mask, unsigned short c); // 0x0046B720
unsigned short *ctype_wchar_scan_is(ctype_wchar *self, unsigned short mask, unsigned short *first, unsigned short *last); // 0x0046B6E0
unsigned short *ctype_wchar_scan_not(ctype_wchar *self, unsigned short mask, unsigned short *first, unsigned short *last); // 0x0046B750
unsigned short *ctype_wchar_loop_a(ctype_wchar *self, unsigned short *first, unsigned short *last); // 0x0046B790
int ctype_wchar_single_a(ctype_wchar *self, unsigned short c);    // 0x0046B7D0
unsigned short *ctype_wchar_loop_b(ctype_wchar *self, unsigned short *first, unsigned short *last); // 0x0046B7F0
int ctype_wchar_single_b(ctype_wchar *self, unsigned short c);    // 0x0046B830
const char *ctype_wchar_widen_range(ctype_wchar *self, const char *first, const char *last, unsigned short *dest); // 0x0046B850
int ctype_wchar_widen_single(ctype_wchar *self, char c);          // 0x0046B8C0
unsigned short *ctype_wchar_narrow_range(ctype_wchar *self, unsigned short *first, unsigned short *last, char dfault, char *dest); // 0x0046B900
int ctype_wchar_narrow_single(ctype_wchar *self, unsigned short wc, char dfault); // 0x0046B970
void ctype_wchar_init_0046B9C0(ctype_wchar *self, void *arg);     // 0x0046B9C0
int ctype_wchar_getcat(void **pcat, const void *loc);             // 0x0046BA10
int helper_ctype_008B3254(int ch, void *vec);                      // 0x008B3254
int helper_ctype_008B33C1(int ch, void *vec);                      // 0x008B33C1
int helper_ctype_008B38EA(int wc, void *vec);                      // 0x008B38EA
int helper_ctype_008B3952(int wc, void *vec);                      // 0x008B3952
int helper_ctype_008B39B8(int ch, void *vec);                      // 0x008B39B8
int helper_ctype_008B39DC(int a, int b, int c, void *vec);         // 0x008B39DC
void ctype_ushort_dtor(ctype_ushort *self);                        // 0x008B634E
bool ctype_ushort_is_single(ctype_ushort *self, unsigned short mask, unsigned short c); // 0x008B6370
void ctype_ushort_is_range(ctype_ushort *self, int a, int b, int c); // 0x008B6391
unsigned short *ctype_ushort_scan_is(ctype_ushort *self, unsigned short mask, unsigned short *first, unsigned short *last); // 0x008B63AF
unsigned short *ctype_ushort_scan_not(ctype_ushort *self, unsigned short mask, unsigned short *first, unsigned short *last); // 0x008B63DF
int ctype_ushort_single(ctype_ushort *self, unsigned short c);     // 0x008B640F
unsigned short *ctype_ushort_loop(ctype_ushort *self, unsigned short *first, unsigned short *last); // 0x008B6426
int ctype_ushort_single_b(ctype_ushort *self, unsigned short c);   // 0x008B6457
unsigned short *ctype_ushort_loop_b(ctype_ushort *self, unsigned short *first, unsigned short *last); // 0x008B646E
int helper_ctype_008B649F(ctype_ushort *self, char c);             // 0x008B649F
int ctype_ushort_widen_single(ctype_ushort *self, char c);          // 0x008B64D5
unsigned short *ctype_ushort_widen_range(ctype_ushort *self, const char *first, const char *last, unsigned short *dest); // 0x008B64E0
int ctype_ushort_narrow_single(ctype_ushort *self, unsigned short wc, char dfault); // 0x008B6515
int ctype_ushort_narrow_single_b(ctype_ushort *self, unsigned short wc, char dfault); // 0x008B655B
unsigned short *ctype_ushort_narrow_range(ctype_ushort *self, unsigned short *first, unsigned short *last, char dfault, char *dest); // 0x008B6566
void *ctype_ushort_deleting_dtor(ctype_ushort *self, unsigned int flags); // 0x008B659D
int ctype_ushort_getcat(void **pcat, const void *loc);              // 0x008B6FF3
    }
}
