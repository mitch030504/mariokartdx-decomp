#pragma once
// ---------------------------------------------------------------------------
// ctype_io5.h - facsimile of the Dinkumware locale facet machinery used by the
// two facet-set initializers 0x008C0C22 (char facets) and 0x008C11FF (wchar_t
// facets) of MK_AGP3_FINAL.exe v1.18.16.
//
// The two bodies are structural twins: a normalized diff of the two 559-line
// lifts differs only in facet-specific names (callees, id globals, vtables),
// never in an instruction shape.  Each body walks the category mask and, per
// bit, either default-constructs a facet or fetches it from the source locale,
// then registers it in the target locale's facet vector.
//
// Everything here is reconstructed from the lifted bodies under
// decomp-batches/B04-std/lift/.  Offsets are guest byte
// offsets.  Names are CONFIRMED only where the lift, a vtable or the symbol map
// shows them; otherwise the comment says LIKELY / not established.
// ---------------------------------------------------------------------------
#include <cstddef>
#include <cstdint>
namespace mkdx {
    namespace stdx {
// std::locale::id facsimile: one id word, lazily numbered by
// std_locale_id_operator_unsigned_int (0x00429740) under a lock.
struct LocaleId {
    uint32_t id;                              // +0x0
};
// std::locale::_Facet base facsimile: vptr + reference count.  The initializers
// write the two leading words of every facet they allocate; the derived facets
// extend it (the 0x34-byte ones use +0x28 as well).
struct LocaleFacet {
    void *vptr;                               // +0x0
    uint32_t refs;                            // +0x4
    uint32_t f08;                             // +0x8
    uint32_t f0C;                             // +0xC
};
// ---------------------------------------------------------------------------
// std::locale::id objects, one per facet type.  Each is a separate global; the
// id value itself is assigned lazily on first use.  Role names come from the
// vtable installed in the facet that is registered under the id (symbol map
// class prefix), never from the id's own (absent) symbol.
// ---------------------------------------------------------------------------
extern LocaleId g_id_ctype_char;              // 0x00AAA5B4
extern LocaleId g_id_codecvt_char;            // 0x00AAA5B8
extern LocaleId g_id_num_get_char;            // 0x00AAA868
extern LocaleId g_id_num_put_char;            // 0x00AAA898
extern LocaleId g_id_numpunct_char;           // 0x00AAA87C
extern LocaleId g_id_collate_char;            // 0x00AAA878
extern LocaleId g_id_messages_char;           // 0x00AAA864
extern LocaleId g_id_money_get_char;          // 0x00AAA88C
extern LocaleId g_id_money_put_char;          // 0x00AAA890
extern LocaleId g_id_moneypunct_false_char;   // 0x00AAA86C
extern LocaleId g_id_moneypunct_true_char;    // 0x00AAA850
extern LocaleId g_id_time_put_char;           // 0x00AAA874
extern LocaleId g_id_ctype_wchar;             // 0x00AAA5C0
extern LocaleId g_id_codecvt_wchar;           // 0x00AAA5B0
extern LocaleId g_id_num_get_wchar;           // 0x00AAA888
extern LocaleId g_id_num_put_wchar;           // 0x00AAA880
extern LocaleId g_id_numpunct_wchar;          // 0x00AAA870
extern LocaleId g_id_collate_wchar;           // 0x00AAA85C
extern LocaleId g_id_messages_wchar;          // 0x00AAA860
extern LocaleId g_id_money_get_wchar;         // 0x00AAA848
extern LocaleId g_id_money_put_wchar;         // 0x00AAA894
extern LocaleId g_id_moneypunct_false_wchar;  // 0x00AAA884
extern LocaleId g_id_moneypunct_true_wchar;   // 0x00AAA89C
extern LocaleId g_id_time_put_wchar;          // 0x00AAA858
// ---------------------------------------------------------------------------
// Callees (declared with the calling convention the lift shows; a thiscall
// member is modelled with an explicit leading self parameter, as in the batch).
// Names are the symbol map's, verbatim, including its placeholders - the
// comment says what the body does, nothing more.
// ---------------------------------------------------------------------------
extern "C" void __SEH_prolog_var(void);       // 0x008C6E5C SEH prolog (scaffolding)
extern "C" void __security_failure_stub(void); // 0x008C6EFB cookie check tail
extern "C" void *operator_new(std::size_t size); // 0x00830CA0
// 0x00429740 - locale::id::operator unsigned int(): lazily numbers the id.
unsigned std_locale_id_operator_unsigned_int(LocaleId *self);
// 0x008B3C4F - registers a facet in a locale's facet vector.  The body shows
// three stack arguments: the locale object (facet vector at +8, count at +0xC),
// the facet, and the id used as the vector index.  Symbol map placeholder.
void bad_alloc__vtable_init_008B3C4F(void *locimp, LocaleFacet *facet,
                                     unsigned id);
// Constructors, one per facet family (thiscall with explicit self).
void ctype__helper_0046B9C0(LocaleFacet *self, const void *locinfo);   // ctype<char>
void crt_getcoll_008B3631(LocaleFacet *self, uint32_t *out8, uint32_t *outC); // eax:edx return
void msg_false_008B69AF(LocaleFacet *self, const void *locinfo, int arg);
void msg_xv_008B6D13(LocaleFacet *self, const void *locinfo, int arg);
LocaleFacet *time_get__vtable_init_008B87EF(LocaleFacet *self, const void *locinfo, int arg);
void std_init_008B607D(LocaleFacet *self, const void *locinfo);
unsigned collate__vtable_init_008BF9F8(LocaleFacet **slot, const void *loc);
void crt_getcoll_008C64B5(LocaleFacet *self, uint32_t *out8, uint32_t *outC); // collate ctor
// Facet getters from the source locale (return the facet or a default one).
LocaleFacet *msg_bad_cast_0046BAD0(const void *source);
LocaleFacet *msg_bad_cast_008B7CC6(const void *source);
LocaleFacet *msg_bad_cast_008B7D63(const void *source);
LocaleFacet *msg_bad_cast_008B7E00(const void *source);
LocaleFacet *msg_bad_cast_008B7E9D(const void *source);
LocaleFacet *msg_bad_cast_008B7F3A(const void *source);
LocaleFacet *msg_bad_cast_008B7FD7(const void *source);
LocaleFacet *msg_bad_cast_008B90C4(const void *source);
LocaleFacet *msg_bad_cast_008B9161(const void *source);
LocaleFacet *msg_bad_cast_008B91FE(const void *source);
LocaleFacet *msg_bad_cast_008B8074(const void *source);
LocaleFacet *msg_bad_cast_008B8111(const void *source);
LocaleFacet *msg_bad_cast_008B7C29(const void *source);
LocaleFacet *msg_bad_cast_008B81AE(const void *source);
LocaleFacet *msg_bad_cast_008B824B(const void *source);
LocaleFacet *msg_bad_cast_008B82E8(const void *source);
LocaleFacet *msg_bad_cast_008B8385(const void *source);
LocaleFacet *msg_bad_cast_008B8422(const void *source);
LocaleFacet *msg_bad_cast_008B84BF(const void *source);
LocaleFacet *msg_bad_cast_008B929B(const void *source);
LocaleFacet *msg_bad_cast_008B9338(const void *source);
LocaleFacet *msg_bad_cast_008B93D5(const void *source);
LocaleFacet *msg_bad_cast_008B855C(const void *source);
LocaleFacet *msg_bad_cast_008B85F9(const void *source);
LocaleFacet *msg_bad_cast_008C0B85(const void *source);
LocaleFacet *msg_bad_cast_008C0AE8(const void *source);
unsigned collate__vtable_init_008BFAAF(LocaleFacet **slot, const void *loc);
LocaleFacet *time_get__vtable_init_008B8A2E(LocaleFacet *self, const void *locinfo, int arg);
// The wchar_t-side constructors/getters reuse the char-side symbols where the
// symbol table has one address for both (crt_getcoll_008B3631,
// crt_getcoll_008C64B5, msg_xv_008B6D13, msg_false_008B69AF,
// std_init_008B607D, collate__vtable_init_008BF9F8, __SEH_prolog_var,
// __security_failure_stub, operator_new, std_locale_id_operator_unsigned_int,
// bad_alloc__vtable_init_008B3C4F).
void std_init_008B5FDF(LocaleFacet *self, const void *locinfo);   // ctype<wchar_t>
// ---------------------------------------------------------------------------
// Entry points.  Arguments (from the prologue and the caller at 0x008B40xx):
//   locinfo  [ebp+8]  passed straight to the facet constructors
//   cat      [ebp+0xC] category mask; each facet family is gated on one bit
//   locimp   [ebp+0x10] target locale (facet vector +8, count +0xC)
//   source   [ebp+0x14] source locale to copy facets from, or 0 to build them
// The caller ORs `cat` into [locimp+0x10] afterwards, so `cat` is a locale
// category mask - LIKELY the LC_* bits (2 LC_CTYPE, 8 LC_NUMERIC, 1
// LC_COLLATE, 0x20 LC_MESSAGES, 4 LC_MONETARY, 0x10 LC_TIME), but the exact
// mapping is not established by this body alone.
// ---------------------------------------------------------------------------
void ctype__vtable_init_008C0C22(const void *locinfo, int cat, void *locimp,
                                 const void *source);
void ctype__vtable_init_008C11FF(const void *locinfo, int cat, void *locimp,
                                 const void *source);
    }
}
