// ---------------------------------------------------------------------------
// ctype_io5.cpp - facet-set initializers 0x008C0C22 (char) and 0x008C11FF
// (wchar_t), B04-std cont-io5.
//
// Shape (both functions, 559 lifted lines each, 39 branches, no indirect call):
//   13 facet blocks.  Each block is gated on one bit of the category mask and
//   has two arms:
//     source == 0  -> allocate the facet, install its vtable, run its
//                     constructor, then register it;
//     source != 0  -> fetch the facet from the source locale instead.
//   Registration is always: id = <global LocaleId>::operator unsigned();
//   register(target, facet, id).
// The source arms fetch the id *before* the getter; the create arms after the
// constructor.  That order is preserved below.
//
// The SEH frame (__SEH_prolog_var, the [ebp-4] state counter and the [ebp-0x18]
// cleanup slot) is scaffolding and is not modelled (batch convention); the
// helpers appear by name.  Magic vtable addresses are cpp-local constants -
// the symbol map's ctype__vslot*/num_put__vslot*/... entries confirm the class
// of each one, and they are not declared as header globals.
// ---------------------------------------------------------------------------
#include "mkdx/std/ctype_io5.h"
namespace mkdx {
    namespace stdx {
namespace {

// Facet vtables installed by the two initializers (address -> owning class per
// the symbol map).
constexpr std::uintptr_t kVtCtypeChar        = 0x00944AC0; // ctype<char>
constexpr std::uintptr_t kVtNumGetChar       = 0x00944B3C; // num_get<char>
constexpr std::uintptr_t kVtNumPutChar       = 0x00944B70; // num_put<char>
constexpr std::uintptr_t kVtNumpunctChar     = 0x00944DCC; // numpunct<char>
constexpr std::uintptr_t kVtCollateChar      = 0x00944B98; // collate<char>
constexpr std::uintptr_t kVtMessagesChar     = 0x00944BAC; // messages<char>
constexpr std::uintptr_t kVtMoneyGetChar     = 0x00944BC0; // money_get<char>
constexpr std::uintptr_t kVtMoneyPutChar     = 0x00944BD0; // money_put<char>
constexpr std::uintptr_t kVtMoneyPunctBase   = 0x00944BE0; // moneypunct base (no symbol)
constexpr std::uintptr_t kVtMoneyPunctFalse  = 0x00944E04; // moneypunct<char,false> (no symbol)
constexpr std::uintptr_t kVtMoneyPunctTrue   = 0x00944E30; // moneypunct<char,true>  (no symbol)
constexpr std::uintptr_t kVtTimePutChar      = 0x00944B30; // time_put<char>
constexpr std::uintptr_t kVtCodecvtChar      = 0x00944A78; // codecvt<char>

constexpr std::uintptr_t kVtCtypeWchar       = 0x00944AF8; // ctype<wchar_t>
constexpr std::uintptr_t kVtNumGetWchar      = 0x00944C0C; // num_get<wchar_t>
constexpr std::uintptr_t kVtNumPutWchar      = 0x00944C40; // num_put<wchar_t>
constexpr std::uintptr_t kVtNumpunctWchar    = 0x00944DE8; // numpunct<wchar_t>
constexpr std::uintptr_t kVtCollateWchar     = 0x00944C68; // collate<wchar_t>
constexpr std::uintptr_t kVtMessagesWchar    = 0x00944C7C; // messages<wchar_t>
constexpr std::uintptr_t kVtMoneyGetWchar    = 0x00944C90; // money_get<wchar_t>
constexpr std::uintptr_t kVtMoneyPutWchar    = 0x00944CA0; // money_put<wchar_t>
constexpr std::uintptr_t kVtMoneyPunctBaseW  = 0x00944CB0; // moneypunct base (no symbol)
constexpr std::uintptr_t kVtMoneyPunctFalseW = 0x00944E80; // moneypunct<wchar_t,false> (no symbol)
constexpr std::uintptr_t kVtMoneyPunctTrueW  = 0x00944EAC; // moneypunct<wchar_t,true>  (no symbol)
constexpr std::uintptr_t kVtTimePutWchar     = 0x00944CDC; // time_put<wchar_t>
constexpr std::uintptr_t kVtCodecvtWchar     = 0x00944A9C; // codecvt<wchar_t>

// Reinterpret the facet storage for the byte-sized write the 0x34-byte
// moneypunct blocks do at +0x28 (the _Intl flag; LIKELY).
inline std::uint8_t &byteAt(LocaleFacet *f, std::size_t off)
{
    return *(reinterpret_cast<std::uint8_t *>(f) + off);
}

} // namespace
// ===========================================================================
// ctype__vtable_init_008C0C22 - 0x008C0C22 (char facet set)
// ===========================================================================
// @lift 008C0C22
// @branches 39
// @indirect 0
void ctype__vtable_init_008C0C22(const void *locinfo, int cat, void *locimp,
                                 const void *source)
{
    __SEH_prolog_var();                     // lift 5-7 (SEH frame, not modelled)
    int catSlot = cat;                      // [ebp+0xC] is reused as a local below
    LocaleFacet *f;

    // ---- bit 0x2: ctype<char> ---------------------------------------------
    std::uint32_t hasCtype = (std::uint32_t)cat & 0x2u;   // [ebp-0x14]
    if (hasCtype) {
        unsigned id;
        if (source == 0) {
            f = (LocaleFacet *)operator_new(0x20);
            if (f) {
                f->refs = 0;
                f->vptr = (void *)kVtCtypeChar;
                ctype__helper_0046B9C0(f, locinfo);
            } else {
                f = 0;
            }
            id = std_locale_id_operator_unsigned_int(&g_id_ctype_char);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_ctype_char);
            f = msg_bad_cast_0046BAD0(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- bit 0x8: num_get<char> -------------------------------------------
    std::uint32_t hasNum = (std::uint32_t)cat & 0x8u;     // edi
    if (hasNum) {
        unsigned id;
        if (source == 0) {
            f = (LocaleFacet *)operator_new(0x10);
            if (f) {
                f->refs = 0;
                f->vptr = (void *)kVtNumGetChar;
                crt_getcoll_008B3631(f, &f->f08, &f->f0C);
            } else {
                f = 0;
            }
            id = std_locale_id_operator_unsigned_int(&g_id_num_get_char);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_num_get_char);
            f = msg_bad_cast_008B7CC6(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- bit 0x8: num_put<char> -------------------------------------------
    if (hasNum) {
        unsigned id;
        if (source == 0) {
            f = (LocaleFacet *)operator_new(0x10);
            if (f) {
                f->refs = 0;
                f->vptr = (void *)kVtNumPutChar;
                crt_getcoll_008B3631(f, &f->f08, &f->f0C);
            } else {
                f = 0;
            }
            id = std_locale_id_operator_unsigned_int(&g_id_num_put_char);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_num_put_char);
            f = msg_bad_cast_008B7D63(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- bit 0x8: numpunct<char> ------------------------------------------
    if (hasNum) {
        unsigned id;
        if (source == 0) {
            f = (LocaleFacet *)operator_new(0x18);
            if (f) {
                f->refs = 0;
                f->vptr = (void *)kVtNumpunctChar;
                msg_false_008B69AF(f, locinfo, 0);
            } else {
                f = 0;
            }
            id = std_locale_id_operator_unsigned_int(&g_id_numpunct_char);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_numpunct_char);
            f = msg_bad_cast_008B7E00(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- collate<char>: the gate is computed at runtime -------------------
    // lift 178-189: the collate getter is called with two null arguments; its
    // body (0x008BF9F8) returns 1 on that path, so the tested mask is
    // (1 << 1) >> 1 == 1.  The expression is kept verbatim rather than folded.
    {
        unsigned n = collate__vtable_init_008BF9F8(0, 0);
        std::uint32_t mask = (1u << (n & 31u)) >> 1;
        if ((std::uint32_t)cat & mask) {
            unsigned id;
            if (source == 0) {
                f = (LocaleFacet *)operator_new(0x10);
                if (f) {
                    f->refs = 0;
                    f->vptr = (void *)kVtCollateChar;
                    // The lift stores the ctor's eax:edx return into +8/+0xC
                    // (LIKELY: collation table pointer and size).
                    crt_getcoll_008C64B5(f, &f->f08, &f->f0C);
                } else {
                    f = 0;
                }
                id = std_locale_id_operator_unsigned_int(&g_id_collate_char);
            } else {
                id = std_locale_id_operator_unsigned_int(&g_id_collate_char);
                f = msg_bad_cast_008C0AE8(source);
            }
            bad_alloc__vtable_init_008B3C4F(locimp, f, id);
        }
    }

    // ---- bit 0x20: messages<char> -----------------------------------------
    if ((std::uint32_t)cat & 0x20u) {
        unsigned id;
        if (source == 0) {
            f = (LocaleFacet *)operator_new(0x8);
            if (f) {
                f->refs = 0;
                f->vptr = (void *)kVtMessagesChar;   // no ctor call in the lift
            } else {
                f = 0;
            }
            id = std_locale_id_operator_unsigned_int(&g_id_messages_char);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_messages_char);
            f = msg_bad_cast_008B7E9D(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- bit 0x4: money_get<char> -----------------------------------------
    std::uint32_t hasMoney = (std::uint32_t)cat & 0x4u;   // [ebp-0x10]
    if (hasMoney) {
        unsigned id;
        if (source == 0) {
            f = (LocaleFacet *)operator_new(0x10);
            if (f) {
                f->refs = 0;
                f->vptr = (void *)kVtMoneyGetChar;
                crt_getcoll_008B3631(f, &f->f08, &f->f0C);
            } else {
                f = 0;
            }
            id = std_locale_id_operator_unsigned_int(&g_id_money_get_char);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_money_get_char);
            f = msg_bad_cast_008B7F3A(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- bit 0x4: money_put<char> -----------------------------------------
    if (hasMoney) {
        unsigned id;
        if (source == 0) {
            f = (LocaleFacet *)operator_new(0x10);
            if (f) {
                f->refs = 0;
                f->vptr = (void *)kVtMoneyPutChar;
                crt_getcoll_008B3631(f, &f->f08, &f->f0C);
            } else {
                f = 0;
            }
            id = std_locale_id_operator_unsigned_int(&g_id_money_put_char);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_money_put_char);
            f = msg_bad_cast_008B7FD7(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- bit 0x4: moneypunct<char,false> ----------------------------------
    if (hasMoney) {
        unsigned id;
        if (source == 0) {
            f = (LocaleFacet *)operator_new(0x34);
            if (f) {
                f->refs = 0;
                f->vptr = (void *)kVtMoneyPunctBase;
                byteAt(f, 0x28) = 0;               // _Intl flag (LIKELY)
                msg_xv_008B6D13(f, locinfo, 0);
                f->vptr = (void *)kVtMoneyPunctFalse;
            } else {
                f = 0;
            }
            id = std_locale_id_operator_unsigned_int(&g_id_moneypunct_false_char);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_moneypunct_false_char);
            f = msg_bad_cast_008B90C4(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- bit 0x4: moneypunct<char,true> -----------------------------------
    if (hasMoney) {
        unsigned id;
        if (source == 0) {
            f = (LocaleFacet *)operator_new(0x34);
            if (f) {
                f->refs = 0;
                f->vptr = (void *)kVtMoneyPunctBase;
                byteAt(f, 0x28) = 1;               // _Intl flag (LIKELY)
                msg_xv_008B6D13(f, locinfo, 0);
                f->vptr = (void *)kVtMoneyPunctTrue;
            } else {
                f = 0;
            }
            id = std_locale_id_operator_unsigned_int(&g_id_moneypunct_true_char);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_moneypunct_true_char);
            f = msg_bad_cast_008B9161(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- bit 0x10: 0x1C-byte facet (time_get-shaped) ----------------------
    std::uint32_t hasTime = (std::uint32_t)cat & 0x10u;   // edi
    if (hasTime) {
        unsigned id;
        if (source == 0) {
            f = (LocaleFacet *)operator_new(0x1C);
            catSlot = (int)(std::intptr_t)f;     // the lift reuses [ebp+0xC]
            f = f ? time_get__vtable_init_008B87EF(f, locinfo, 0) : 0;
            id = std_locale_id_operator_unsigned_int(&g_id_time_put_char);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_time_put_char);
            f = msg_bad_cast_008B91FE(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- bit 0x10: time_put<char> -----------------------------------------
    if (hasTime) {
        unsigned id;
        if (source == 0) {
            f = (LocaleFacet *)operator_new(0x14);
            if (f) {
                f->refs = 0;
                f->vptr = (void *)kVtTimePutChar;
                f->f08 = 0;
                std_init_008B607D(f, locinfo);
            } else {
                f = 0;
            }
            id = std_locale_id_operator_unsigned_int(&g_id_time_put_char);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_time_put_char);
            f = msg_bad_cast_008B8074(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- bit 0x2 again: codecvt<char> -------------------------------------
    if (hasCtype) {
        unsigned id;
        if (source == 0) {
            f = (LocaleFacet *)operator_new(0x10);
            if (f) {
                f->refs = 0;
                f->vptr = (void *)kVtCodecvtChar;
                crt_getcoll_008B3631(f, &f->f08, &f->f0C);
            } else {
                f = 0;
            }
            id = std_locale_id_operator_unsigned_int(&g_id_codecvt_char);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_codecvt_char);
            f = msg_bad_cast_008B8111(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    (void)catSlot;
    __security_failure_stub();              // lift 557-558 (cookie check tail)
}
// ===========================================================================
// ctype__vtable_init_008C11FF - 0x008C11FF (wchar_t facet set).
// The two lifts are structural twins: after normalizing addresses and names,
// a diff of the 559-line listings shows only facet-specific substitutions
// (callees, id globals, vtables) and no instruction-shape change.  This body is
// therefore the char body with those names substituted; the self-check
// verifies it independently against the wchar_t lift's call and global sets.
// ===========================================================================
// @lift 008C11FF
// @branches 39
// @indirect 0
void ctype__vtable_init_008C11FF(const void *locinfo, int cat, void *locimp,
                                 const void *source)
{
    __SEH_prolog_var();                     // lift 5-7 (SEH frame, not modelled)
    int catSlot = cat;                      // [ebp+0xC] is reused as a local below
    LocaleFacet *f;

    // ---- bit 0x2: ctype<wchar_t> ---------------------------------------------
    std::uint32_t hasCtype = (std::uint32_t)cat & 0x2u;   // [ebp-0x14]
    if (hasCtype) {
        unsigned id;
        if (source == 0) {
            f = (LocaleFacet *)operator_new(0x20);
            if (f) {
                f->refs = 0;
                f->vptr = (void *)kVtCtypeWchar;
                std_init_008B5FDF(f, locinfo);
            } else {
                f = 0;
            }
            id = std_locale_id_operator_unsigned_int(&g_id_ctype_wchar);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_ctype_wchar);
            f = msg_bad_cast_008B7C29(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- bit 0x8: num_get<wchar_t> -------------------------------------------
    std::uint32_t hasNum = (std::uint32_t)cat & 0x8u;     // edi
    if (hasNum) {
        unsigned id;
        if (source == 0) {
            f = (LocaleFacet *)operator_new(0x10);
            if (f) {
                f->refs = 0;
                f->vptr = (void *)kVtNumGetWchar;
                crt_getcoll_008B3631(f, &f->f08, &f->f0C);
            } else {
                f = 0;
            }
            id = std_locale_id_operator_unsigned_int(&g_id_num_get_wchar);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_num_get_wchar);
            f = msg_bad_cast_008B81AE(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- bit 0x8: num_put<wchar_t> -------------------------------------------
    if (hasNum) {
        unsigned id;
        if (source == 0) {
            f = (LocaleFacet *)operator_new(0x10);
            if (f) {
                f->refs = 0;
                f->vptr = (void *)kVtNumPutWchar;
                crt_getcoll_008B3631(f, &f->f08, &f->f0C);
            } else {
                f = 0;
            }
            id = std_locale_id_operator_unsigned_int(&g_id_num_put_wchar);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_num_put_wchar);
            f = msg_bad_cast_008B824B(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- bit 0x8: numpunct<wchar_t> ------------------------------------------
    if (hasNum) {
        unsigned id;
        if (source == 0) {
            f = (LocaleFacet *)operator_new(0x18);
            if (f) {
                f->refs = 0;
                f->vptr = (void *)kVtNumpunctWchar;
                msg_false_008B69AF(f, locinfo, 0);
            } else {
                f = 0;
            }
            id = std_locale_id_operator_unsigned_int(&g_id_numpunct_wchar);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_numpunct_wchar);
            f = msg_bad_cast_008B82E8(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- collate<wchar_t>: the gate is computed at runtime -------------------
    // lift 178-189: the collate getter is called with two null arguments; its
    // body (0x008BF9F8) returns 1 on that path, so the tested mask is
    // (1 << 1) >> 1 == 1.  The expression is kept verbatim rather than folded.
    {
        unsigned n = collate__vtable_init_008BFAAF(0, 0);
        std::uint32_t mask = (1u << (n & 31u)) >> 1;
        if ((std::uint32_t)cat & mask) {
            unsigned id;
            if (source == 0) {
                f = (LocaleFacet *)operator_new(0x10);
                if (f) {
                    f->refs = 0;
                    f->vptr = (void *)kVtCollateWchar;
                    // The lift stores the ctor's eax:edx return into +8/+0xC
                    // (LIKELY: collation table pointer and size).
                    crt_getcoll_008C64B5(f, &f->f08, &f->f0C);
                } else {
                    f = 0;
                }
                id = std_locale_id_operator_unsigned_int(&g_id_collate_wchar);
            } else {
                id = std_locale_id_operator_unsigned_int(&g_id_collate_wchar);
                f = msg_bad_cast_008C0B85(source);
            }
            bad_alloc__vtable_init_008B3C4F(locimp, f, id);
        }
    }

    // ---- bit 0x20: messages<wchar_t> -----------------------------------------
    if ((std::uint32_t)cat & 0x20u) {
        unsigned id;
        if (source == 0) {
            f = (LocaleFacet *)operator_new(0x8);
            if (f) {
                f->refs = 0;
                f->vptr = (void *)kVtMessagesWchar;   // no ctor call in the lift
            } else {
                f = 0;
            }
            id = std_locale_id_operator_unsigned_int(&g_id_messages_wchar);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_messages_wchar);
            f = msg_bad_cast_008B8385(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- bit 0x4: money_get<wchar_t> -----------------------------------------
    std::uint32_t hasMoney = (std::uint32_t)cat & 0x4u;   // [ebp-0x10]
    if (hasMoney) {
        unsigned id;
        if (source == 0) {
            f = (LocaleFacet *)operator_new(0x10);
            if (f) {
                f->refs = 0;
                f->vptr = (void *)kVtMoneyGetWchar;
                crt_getcoll_008B3631(f, &f->f08, &f->f0C);
            } else {
                f = 0;
            }
            id = std_locale_id_operator_unsigned_int(&g_id_money_get_wchar);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_money_get_wchar);
            f = msg_bad_cast_008B8422(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- bit 0x4: money_put<wchar_t> -----------------------------------------
    if (hasMoney) {
        unsigned id;
        if (source == 0) {
            f = (LocaleFacet *)operator_new(0x10);
            if (f) {
                f->refs = 0;
                f->vptr = (void *)kVtMoneyPutWchar;
                crt_getcoll_008B3631(f, &f->f08, &f->f0C);
            } else {
                f = 0;
            }
            id = std_locale_id_operator_unsigned_int(&g_id_money_put_wchar);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_money_put_wchar);
            f = msg_bad_cast_008B84BF(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- bit 0x4: moneypunct<wchar_t,false> ----------------------------------
    if (hasMoney) {
        unsigned id;
        if (source == 0) {
            f = (LocaleFacet *)operator_new(0x34);
            if (f) {
                f->refs = 0;
                f->vptr = (void *)kVtMoneyPunctBaseW;
                byteAt(f, 0x28) = 0;               // _Intl flag (LIKELY)
                msg_xv_008B6D13(f, locinfo, 0);
                f->vptr = (void *)kVtMoneyPunctFalseW;
            } else {
                f = 0;
            }
            id = std_locale_id_operator_unsigned_int(&g_id_moneypunct_false_wchar);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_moneypunct_false_wchar);
            f = msg_bad_cast_008B929B(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- bit 0x4: moneypunct<wchar_t,true> -----------------------------------
    if (hasMoney) {
        unsigned id;
        if (source == 0) {
            f = (LocaleFacet *)operator_new(0x34);
            if (f) {
                f->refs = 0;
                f->vptr = (void *)kVtMoneyPunctBaseW;
                byteAt(f, 0x28) = 1;               // _Intl flag (LIKELY)
                msg_xv_008B6D13(f, locinfo, 0);
                f->vptr = (void *)kVtMoneyPunctTrueW;
            } else {
                f = 0;
            }
            id = std_locale_id_operator_unsigned_int(&g_id_moneypunct_true_wchar);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_moneypunct_true_wchar);
            f = msg_bad_cast_008B9338(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- bit 0x10: 0x1C-byte facet (time_get-shaped) ----------------------
    std::uint32_t hasTime = (std::uint32_t)cat & 0x10u;   // edi
    if (hasTime) {
        unsigned id;
        if (source == 0) {
            f = (LocaleFacet *)operator_new(0x1C);
            catSlot = (int)(std::intptr_t)f;     // the lift reuses [ebp+0xC]
            f = f ? time_get__vtable_init_008B8A2E(f, locinfo, 0) : 0;
            id = std_locale_id_operator_unsigned_int(&g_id_time_put_wchar);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_time_put_wchar);
            f = msg_bad_cast_008B93D5(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- bit 0x10: time_put<wchar_t> -----------------------------------------
    if (hasTime) {
        unsigned id;
        if (source == 0) {
            f = (LocaleFacet *)operator_new(0x14);
            if (f) {
                f->refs = 0;
                f->vptr = (void *)kVtTimePutWchar;
                f->f08 = 0;
                std_init_008B607D(f, locinfo);
            } else {
                f = 0;
            }
            id = std_locale_id_operator_unsigned_int(&g_id_time_put_wchar);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_time_put_wchar);
            f = msg_bad_cast_008B855C(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- bit 0x2 again: codecvt<wchar_t> -------------------------------------
    if (hasCtype) {
        unsigned id;
        if (source == 0) {
            f = (LocaleFacet *)operator_new(0x10);
            if (f) {
                f->refs = 0;
                f->vptr = (void *)kVtCodecvtWchar;
                crt_getcoll_008B3631(f, &f->f08, &f->f0C);
            } else {
                f = 0;
            }
            id = std_locale_id_operator_unsigned_int(&g_id_codecvt_wchar);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_codecvt_wchar);
            f = msg_bad_cast_008B85F9(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    (void)catSlot;
    __security_failure_stub();              // lift 557-558 (cookie check tail)
}
    }
}
