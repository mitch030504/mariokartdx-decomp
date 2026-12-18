#pragma once
// ---------------------------------------------------------------------------
// num_get_io6.h - num_get continuation (B04-std cont-io6).
//
// 0x008B3FA0 is the locale facet initializer that runs the per-family blocks
// and then calls the two facet-set initializers 0x008C0C22 / 0x008C11FF
// (reconstructed in cont-io5); 0x008BEB90 is the num_get slot-11 body.
//
// Offsets are guest byte offsets.  Names are CONFIRMED only where the body, a
// vtable or the symbol map shows them; otherwise the comment says LIKELY /
// not established.
// ---------------------------------------------------------------------------
#include <cstddef>
#include <cstdint>
namespace mkdx {
    namespace stdx {
// std::locale::id facsimile: one id word, lazily numbered under a lock by
// std_locale_id_operator_unsigned_int (0x00429740).
struct LocaleId {
    uint32_t id; // +0x0
};
// std::locale::_Facet base facsimile: vptr + reference count.  The initializer
// writes the two leading words of every facet it allocates and, for facets
// whose constructor returns a pair, the two words at +0x8 / +0xC.
struct LocaleFacet {
    void *vptr;    // +0x0
    uint32_t refs; // +0x4
    uint32_t f08;  // +0x8
    uint32_t f0C;  // +0xC
};
// The words of the target locale object 0x008B3FA0 touches (std::locale's
// _Locimp - LIKELY from the shape: a mask word and a name string).
struct LocimpFacsimile {
    uint8_t pad00[0x10]; // +0x00
    uint32_t cat;       // +0x10  category mask, OR-ed with the argument
    uint8_t pad14[4];   // +0x14
    void *name;         // +0x18  locale name; assigned from the _Locinfo text
};
// _Locinfo facsimile: a std::string at +0x1C (pointer at +0x1C, inline buffer
// at +0x20 - the body picks the buffer when the pointer is null).
struct LocinfoFacsimile {
    uint8_t pad00[0x1C];  // +0x00
    const char *namePtr; // +0x1C
    char nameBuf[0x20];  // +0x20
};
// std::string facsimile with the SSO layout the bodies show: 16-byte storage
// (inline buffer, or the heap pointer in its first word), size at +0x10 and
// capacity at +0x14.
struct StringTemp {
    char storage[0x10]; // +0x0
    uint32_t size;      // +0x10
    uint32_t cap;       // +0x14
};
// The text of a StringTemp: heap data when the capacity passed the SSO
// threshold (8, as compared by 0x008BEB90), the inline buffer otherwise.
inline const char *string_data(const StringTemp &s)
{
    return s.cap >= 8 ? *(const char *const *)s.storage : s.storage;
}
// basic_ios/ios_base word read by 0x008BEB90 (the fmtflags word at +0x14).
struct basic_ios_flags_io6 {
    uint8_t pad00[0x14]; // +0x00
    uint32_t flags;     // +0x14
};
// The num_get facet object: the slot-11 body never reads a field through
// `this` (ecx), it only forwards it, so the facsimile has no members.
struct num_get_facet_io6 {
};
// ---------------------------------------------------------------------------
// Guest globals.  The facet id objects are named after the facet family the
// vtable/constructor registered under them belongs to (symbol-map class
// prefix); they are distinct id objects from the ones 0x008C0C22 registers
// under (ctype_io5.h), so the address suffix keeps them apart.
// ---------------------------------------------------------------------------
extern LocaleId g_id_ctype_AAA5AC;      // 0x00AAA5AC  (ctor 0x00429940)
extern LocaleId g_id_num_get_AAA794;    // 0x00AAA794  (vtable 0x009448FC)
extern LocaleId g_id_num_put_EC5BA4;    // 0x00EC5BA4  (vtable 0x00944930)
extern LocaleId g_id_numpunct_EC5BA0;   // 0x00EC5BA0  (vtable 0x00944958)
extern LocaleId g_id_codecvt_EC5B9C;    // 0x00EC5B9C  (vtable 0x009448AC)
// SEH handler addresses passed to the frame prologs (symbol map: eh_handler).
extern void *const g_ehHandler_008F1D84; // 0x008F1D84
extern void *const g_ehHandler_008F2274; // 0x008F2274
// ---------------------------------------------------------------------------
// Callees.  Names are the symbol map's, verbatim, including its placeholders -
// the comments say what the body shows, nothing more.
// ---------------------------------------------------------------------------
// SEH frame prolog / epilog (scaffolding; the fs:[0] chain is not modelled).
void __SEH_prolog_var(void *handler, uint32_t frame);  // 0x008C6E5C
void __EH_prolog3_GS(void *handler, uint32_t frame);   // 0x008C6EC5
void __security_failure_stub();                        // 0x008C6EFB
void __security_check_cookie_report();                 // 0x008C6F0F
void *operator_new(std::size_t size);                  // 0x00830CA0
// locale::id::operator unsigned int(): lazily numbers the id.
unsigned std_locale_id_operator_unsigned_int(LocaleId *self); // 0x00429740
// Registers a facet in the locale's facet vector (locale, facet, id).
void bad_alloc__vtable_init_008B3C4F(void *locimp, LocaleFacet *facet,
                                     unsigned id);    // 0x008B3C4F
// Facet constructors (thiscall, modelled with an explicit leading self).
LocaleFacet *ctype__vtable_init_00429940(LocaleFacet *self,
                                         const void *locinfo,
                                         uint32_t zero); // 0x00429940
void msg_false_004BDD10(LocaleFacet *self, const void *locinfo,
                        uint32_t zero);               // 0x004BDD10
// Returns the facet's collate pair in eax:edx (no stack arguments).
uint64_t crt_getcoll_008B3631();                       // 0x008B3631
// Facet getters from the source locale (symbol-map placeholders; the source
// arm of every block calls one).
LocaleFacet *msg_bad_cast_00429070(const void *source); // 0x00429070
LocaleFacet *msg_bad_cast_00429BF0(const void *source); // 0x00429BF0
LocaleFacet *msg_bad_cast_004BD8E0(const void *source); // 0x004BD8E0
LocaleFacet *msg_bad_cast_004BDA20(const void *source); // 0x004BDA20
LocaleFacet *msg_bad_cast_008B3F03(const void *source); // 0x008B3F03
// 0x0074F790 - stores the text into the object at ecx (the locale name).
void uses_crt_0074F790(void *self, const char *text);  // 0x0074F790
// The facet-set initializers (reconstructed in cont-io5).
void ctype__vtable_init_008C0C22(const void *locinfo, int cat, void *locimp,
                                 const void *source); // 0x008C0C22
void ctype__vtable_init_008C11FF(const void *locinfo, int cat, void *locimp,
                                 const void *source); // 0x008C11FF
void collate__vtable_init_008C4AF9(const void *locinfo, int cat, void *locimp,
                                   const void *source); // 0x008C4AF9
// Slot-11 body callees.
uint32_t helper_num_get_00429700(uint32_t *slot);      // 0x00429700
void helper_num_get_0042A0D0(uint32_t *slot);          // 0x0042A0D0
uint32_t msg_bad_cast_008B82E8(uint32_t localeWord);   // 0x008B82E8
void num_get__set_field_0x10_008BAF1A(StringTemp *self, uint32_t one,
                                      uint32_t zero);  // 0x008BAF1A
uint32_t std_curr_symbol_008B8F82(uint32_t self, StringTemp *out); // 0x008B8F82
uint32_t std_positive_sign_008B8B10(uint32_t self, StringTemp *out); // 0x008B8B10
void msg_invalid_string_position_008B901F(StringTemp *self, uint32_t a,
                                          uint32_t b, uint32_t c); // 0x008B901F
void money_get__tidy_008B6CC8(StringTemp *self, uint32_t one,
                              uint32_t zero);          // 0x008B6CC8
void helper_money_put_008B9E88(StringTemp *self, uint32_t one,
                               uint32_t zero);         // 0x008B9E88
uint32_t time_get__member_008BB03F(uint32_t *inIter, uint32_t *endIter,
                                   uint32_t two, const char *text); // 0x008BB03F
uint32_t msg_0123456789abcdefabcdef_008BCF49(
    uint32_t thisWord, StringTemp *out, uint32_t *inIter, uint32_t *endIter,
    uint32_t flags, uint32_t localeWord, uint32_t *status); // 0x008BCF49
uint32_t __Stoulx(StringTemp *text, uint32_t *endPtr,
                  uint32_t radix);                     // 0x008B5D5F
bool std_istreambuf_iterator_equal(uint32_t *inIter,
                                   uint32_t *endIter); // 0x008B6EC6
// --- this continuation ------------------------------------------------------
// 0x008B3FA0: locinfo [ebp+8], category mask [ebp+0xC], target locale
// [ebp+0x10], source locale [ebp+0x14] (or 0 to build the facets).  Returns
// the target locale.
void *num_get__vtable_init_008B3FA0(const void *locinfo, uint32_t cat,
                                    void *locimp, const void *source);
// 0x008BEB90: a08 out pair, a0C/a10 in iterator, a14 end iterator, a18 unused,
// a1C ios_base, a20 iostate out, a24 byte out, self = this.
uint32_t num_get__vslot11_00944C0C(uint32_t a08, uint32_t a0C, uint32_t a10,
                                   uint32_t a14, uint32_t a18, uint32_t a1C,
                                   uint32_t a20, uint32_t a24, uint32_t self);
    }
}
