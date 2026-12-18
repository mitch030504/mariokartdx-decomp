#include "time_put.h"
#include <cstring>
namespace mkdx {
    namespace stdx {
// Destructor body, vtable family A (0x00944B30): install vptr, free the member
// at +0x08, install the base vptr.
// @lift 008B65BE
// @this ecx   (copied to esi; the checker cannot track that, hence @extra)
// @class time_put_facet
// @branches 0
// @indirect 0
// @extra 0x08 (accessed through esi = ecx after the prologue)
void time_put_dtor_A(time_put_facet *self)
{
    *reinterpret_cast<void **>(self) = reinterpret_cast<void *>(0x00944B30);
    thunk_free_008C6B1C(self->str08);                 // +0x08, 0x008C6B1C
    *reinterpret_cast<void **>(self) = reinterpret_cast<void *>(0x00944734);
}
// Deleting destructor for family A.  ret 4.
// @lift 008B65DA
// @this ecx   (copied to esi)
// @class time_put_facet
// @branches 1
// @indirect 0
void *time_put_deleting_dtor_A(time_put_facet *self, unsigned int flags)
{
    time_put_dtor_A(self);                            // 0x008B65BE
    if (flags & 1u)
        operator_delete(self);                        // 0x00830D00
    return self;
}
// Destructor body, vtable family B (0x00944CDC); same shape as A.
// @lift 008B6901
// @this ecx   (copied to esi)
// @class time_put_facet
// @branches 0
// @indirect 0
// @extra 0x08 (accessed through esi = ecx after the prologue)
void time_put_dtor_B(time_put_facet *self)
{
    *reinterpret_cast<void **>(self) = reinterpret_cast<void *>(0x00944CDC);
    thunk_free_008C6B1C(self->str08);                 // +0x08, 0x008C6B1C
    *reinterpret_cast<void **>(self) = reinterpret_cast<void *>(0x00944734);
}
// Deleting destructor for family B.  ret 4.
// @lift 008B691D
// @this ecx   (copied to esi)
// @class time_put_facet
// @branches 1
// @indirect 0
void *time_put_deleting_dtor_B(time_put_facet *self, unsigned int flags)
{
    time_put_dtor_B(self);                            // 0x008B6901
    if (flags & 1u)
        operator_delete(self);                        // 0x00830D00
    return self;
}
// Facet factory, vtable family A (0x00944B30).  _Lockit kind 5, allocate
// 0x14 bytes, construct from the locale facet, store.  Same skeleton as the
// _Mpunct/messages factories; the pushed `eax` is the locale temporary's
// return (LIKELY).
// @lift 008B707A
// @this -   (cdecl: [ebp+8] = time_put_facet**, [ebp+0xC] = const locale*)
// @branches 5
// @indirect 0
void time_put_make_A(time_put_facet **pptr, const void *loc)
{
    lockit_init(0x28);                                    // 0x008C6E5C
    if (pptr != nullptr && *pptr == nullptr) {
        time_put_facet *obj = static_cast<time_put_facet *>(operator_new(0x14)); // 0x00830CA0
        if (obj != nullptr) {
            void *locimp = *static_cast<void *const *>(loc);
            void *facet = *reinterpret_cast<void **>(static_cast<char *>(locimp) + 0x18);
            if (facet == nullptr)
                facet = static_cast<char *>(locimp) + 0x1C;
            char tmp[0x20];
            locale_tmp_ctor(tmp, facet);               // 0x00429990
            obj->refs = 0;                             // +0x04
            *reinterpret_cast<void **>(obj) = reinterpret_cast<void *>(0x00944B30);
            obj->str08 = nullptr;                      // +0x08
            time_put_ctor_008B607D(obj, tmp, 1);        // 0x008B607D
            *pptr = obj;
            locale_tmp_dtor(tmp);                      // 0x00429A60
        } else {
            *pptr = nullptr;
        }
    }
    lockit_done(5);                                        // 0x008C6EFB (kind in eax)
}
// Facet factory, vtable family B (0x00944CDC); identical skeleton to A.
// @lift 008B77C8
// @this -   (cdecl: [ebp+8] = time_put_facet**, [ebp+0xC] = const locale*)
// @branches 5
// @indirect 0
void time_put_make_B(time_put_facet **pptr, const void *loc)
{
    lockit_init(0x28);                                    // 0x008C6E5C
    if (pptr != nullptr && *pptr == nullptr) {
        time_put_facet *obj = static_cast<time_put_facet *>(operator_new(0x14)); // 0x00830CA0
        if (obj != nullptr) {
            void *locimp = *static_cast<void *const *>(loc);
            void *facet = *reinterpret_cast<void **>(static_cast<char *>(locimp) + 0x18);
            if (facet == nullptr)
                facet = static_cast<char *>(locimp) + 0x1C;
            char tmp[0x20];
            locale_tmp_ctor(tmp, facet);               // 0x00429990
            obj->refs = 0;                             // +0x04
            *reinterpret_cast<void **>(obj) = reinterpret_cast<void *>(0x00944CDC);
            obj->str08 = nullptr;                      // +0x08
            time_put_ctor_008B607D(obj, tmp, 1);        // 0x008B607D
            *pptr = obj;
            locale_tmp_dtor(tmp);                      // 0x00429A60
        } else {
            *pptr = nullptr;
        }
    }
    lockit_done(5);                                        // 0x008C6EFB
}
// Wide-character do_put, variant A.  Builds a strftime format from the 5-byte
// table at 0x00944EF8 with two characters substituted, retries with a doubled
// buffer while strftime returns 0, then walks the produced bytes converting
// multibyte characters to wide characters (mbrtowc) and feeding each to the
// put helper.  The result pair is written through `result`.
//
// Argument roles: result (2 words written at the end), arg1 (object the put
// helper writes through), arg2 (second result word), tm (4th strftime
// argument), ch20/ch24 (the two substituted format characters).  arg3/arg4 are
// not read by the lift.
// @lift 008BB31E
// @this ecx   (spilled to [ebp-0x44]; +0x08 read later through edi)
// @class time_put_facet
// @branches 11
// @indirect 0
// @extra 0x08 (this is reloaded from the [ebp-0x44] spill before the read)
void *time_put_do_put_A(time_put_facet *self, void **result, void *arg1,
                       void *arg2, void *, void *, void *tm,
                       unsigned char ch20, unsigned char ch24)
{
    // SEH prolog __EH_prolog3_GS (0x008C6EC5) is compiler scaffolding, not
    // reproduced (frame 0x3C, handler 0x008F20CE).
    char patternArea[0x12];       // [ebp-0x18..ebp-7]: 5 copied bytes, rest untouched
    // 5 bytes copied from the static table at 0x00944EF8 (movsd+movsb).
    {
        const char *table = reinterpret_cast<const char *>(0x00944EF8);
        for (int i = 0; i < 5; ++i)
            patternArea[i] = table[i];
    }
    time_put_facet *savedThis = self;              // [ebp-0x44]
    void **savedResult = result;                   // [ebp-0x3C]
    msvc_string str;
    str.res = 0xF;                                // [ebp-0x20]
    str.first = 0;                                // [ebp-0x34]
    if (ch24 == 0) {
        patternArea[2] = static_cast<char>(ch20);  // [ebp-0x16]
    } else {
        patternArea[2] = static_cast<char>(ch24);
        patternArea[3] = static_cast<char>(ch20);  // [ebp-0x15]
    }
    std::uint32_t size = 0x10;                     // [ebp-0x38]
    std::int32_t produced;
    for (;;) {
        stl_string_runtime_00428320(&str, size, 0);    // 0x00428320
        char *data = str.res < 0x10
            ? &str.first
            : *reinterpret_cast<char **>(&str.first);
        produced = thunk_strftime_008C6FD8(data, 0, patternArea, tm,
                                           savedThis->str08); // 0x008C6FD8
        if (produced != 0)
            break;
        size += size;                             // retry twice as large
    }
    std::uint32_t mbstate = 0;                     // [ebp-0x48]
    char *p = (str.res < 0x10 ? &str.first : *reinterpret_cast<char **>(&str.first)) + 1;
    std::uint16_t wc = 0;                          // [ebp-0x40]
    // The fifth mbrtowc argument is the stack address [ebp-7] (0xC past the
    // copied pattern); its role is not established.
    void *const localeArg = patternArea + 0x11;
    std::int32_t remaining = produced - 1;
    while (remaining != 0) {
        std::int32_t consumed =
            crt_mbrtowc_008B3777(&wc, p, remaining, &mbstate, localeArg); // 0x008B3777
        if (consumed == -3) {
            consumed = 0;
        } else if (consumed <= 0) {
            // kept as-is (the lift's later js / wc branches are unreachable
            // behind this jle)
        } else if (wc != 0) {
            // kept as-is
        } else {
            consumed = static_cast<std::int32_t>(thunk_strlen_008C6E4A(p)) + 1; // 0x008C6E4A
        }
        std::uint16_t w = wc;
        remaining -= consumed;
        p += consumed;
        get_field_0x4_008B6ADB(&arg1, w);          // 0x008B6ADB
    }
    *savedResult = arg1;
    savedResult[1] = arg2;
    std_string_assign_n(&str, 1, 0);               // 0x00404A90
    // __security_check_cookie_report (0x008C6F0F) is scaffolding.
    return savedResult;
}
// Wide-character do_put, variant B: identical to A except the put helper
// (0x008B6B06 instead of 0x008B6ADB).
// @lift 008BBF54
// @this ecx   (spilled to [ebp-0x44]; +0x08 read later through edi)
// @class time_put_facet
// @branches 11
// @indirect 0
// @extra 0x08 (this is reloaded from the [ebp-0x44] spill before the read)
void *time_put_do_put_B(time_put_facet *self, void **result, void *arg1,
                       void *arg2, void *, void *, void *tm,
                       unsigned char ch20, unsigned char ch24)
{
    // SEH prolog __EH_prolog3_GS (0x008C6EC5) is compiler scaffolding, not
    // reproduced (frame 0x3C, handler 0x008F20CE).
    char patternArea[0x12];       // [ebp-0x18..ebp-7]: 5 copied bytes, rest untouched
    // 5 bytes copied from the static table at 0x00944EF8 (movsd+movsb).
    {
        const char *table = reinterpret_cast<const char *>(0x00944EF8);
        for (int i = 0; i < 5; ++i)
            patternArea[i] = table[i];
    }
    time_put_facet *savedThis = self;              // [ebp-0x44]
    void **savedResult = result;                   // [ebp-0x3C]
    msvc_string str;
    str.res = 0xF;                                // [ebp-0x20]
    str.first = 0;                                // [ebp-0x34]
    if (ch24 == 0) {
        patternArea[2] = static_cast<char>(ch20);  // [ebp-0x16]
    } else {
        patternArea[2] = static_cast<char>(ch24);
        patternArea[3] = static_cast<char>(ch20);  // [ebp-0x15]
    }
    std::uint32_t size = 0x10;                     // [ebp-0x38]
    std::int32_t produced;
    for (;;) {
        stl_string_runtime_00428320(&str, size, 0);    // 0x00428320
        char *data = str.res < 0x10
            ? &str.first
            : *reinterpret_cast<char **>(&str.first);
        produced = thunk_strftime_008C6FD8(data, 0, patternArea, tm,
                                           savedThis->str08); // 0x008C6FD8
        if (produced != 0)
            break;
        size += size;                             // retry twice as large
    }
    std::uint32_t mbstate = 0;                     // [ebp-0x48]
    char *p = (str.res < 0x10 ? &str.first : *reinterpret_cast<char **>(&str.first)) + 1;
    std::uint16_t wc = 0;                          // [ebp-0x40]
    // The fifth mbrtowc argument is the stack address [ebp-7] (0xC past the
    // copied pattern); its role is not established.
    void *const localeArg = patternArea + 0x11;
    std::int32_t remaining = produced - 1;
    while (remaining != 0) {
        std::int32_t consumed =
            crt_mbrtowc_008B3777(&wc, p, remaining, &mbstate, localeArg); // 0x008B3777
        if (consumed == -3) {
            consumed = 0;
        } else if (consumed <= 0) {
            // kept as-is (the lift's later js / wc branches are unreachable
            // behind this jle)
        } else if (wc != 0) {
            // kept as-is
        } else {
            consumed = static_cast<std::int32_t>(thunk_strlen_008C6E4A(p)) + 1; // 0x008C6E4A
        }
        std::uint16_t w = wc;
        remaining -= consumed;
        p += consumed;
        get_field_0x4_008B6B06(&arg1, w);          // 0x008B6B06
    }
    *savedResult = arg1;
    savedResult[1] = arg2;
    std_string_assign_n(&str, 1, 0);               // 0x00404A90
    // __security_check_cookie_report (0x008C6F0F) is scaffolding.
    return savedResult;
}
// Destructor body, vtable family C (0x00944FEC); same shape as A.
// @lift 008C3211
// @this ecx   (copied to esi)
// @class time_put_facet
// @branches 0
// @indirect 0
// @extra 0x08 (accessed through esi = ecx after the prologue)
void time_put_dtor_C(time_put_facet *self)
{
    *reinterpret_cast<void **>(self) = reinterpret_cast<void *>(0x00944FEC);
    thunk_free_008C6B1C(self->str08);                 // +0x08, 0x008C6B1C
    *reinterpret_cast<void **>(self) = reinterpret_cast<void *>(0x00944734);
}
// Deleting destructor for family C.  ret 4.
// @lift 008C322D
// @this ecx   (copied to esi)
// @class time_put_facet
// @branches 1
// @indirect 0
void *time_put_deleting_dtor_C(time_put_facet *self, unsigned int flags)
{
    time_put_dtor_C(self);                            // 0x008C3211
    if (flags & 1u)
        operator_delete(self);                        // 0x00830D00
    return self;
}
// Facet factory, vtable family C (0x00944FEC); identical skeleton to A.
// @lift 008C35AC
// @this -   (cdecl: [ebp+8] = time_put_facet**, [ebp+0xC] = const locale*)
// @branches 5
// @indirect 0
void time_put_make_C(time_put_facet **pptr, const void *loc)
{
    lockit_init(0x28);                                    // 0x008C6E5C
    if (pptr != nullptr && *pptr == nullptr) {
        time_put_facet *obj = static_cast<time_put_facet *>(operator_new(0x14)); // 0x00830CA0
        if (obj != nullptr) {
            void *locimp = *static_cast<void *const *>(loc);
            void *facet = *reinterpret_cast<void **>(static_cast<char *>(locimp) + 0x18);
            if (facet == nullptr)
                facet = static_cast<char *>(locimp) + 0x1C;
            char tmp[0x20];
            locale_tmp_ctor(tmp, facet);               // 0x00429990
            obj->refs = 0;                             // +0x04
            *reinterpret_cast<void **>(obj) = reinterpret_cast<void *>(0x00944FEC);
            obj->str08 = nullptr;                      // +0x08
            time_put_ctor_008B607D(obj, tmp, 1);        // 0x008B607D
            *pptr = obj;
            locale_tmp_dtor(tmp);                      // 0x00429A60
        } else {
            *pptr = nullptr;
        }
    }
    lockit_done(5);                                        // 0x008C6EFB
}
// Narrow-character do_put variant C.  Same strftime retry loop as A, but the
// produced bytes are fed one by one to the narrow put helper instead of being
// converted to wide characters.
// @lift 008C486A
// @this ecx   (spilled to [ebp-0x3C]; +0x08 read later through eax)
// @class time_put_facet
// @branches 5
// @indirect 0
// @extra 0x08 (this is reloaded from the [ebp-0x3C] spill before the read)
void *time_put_do_put_C(time_put_facet *self, void **result, void *arg1,
                       void *arg2, void *, void *, void *tm,
                       unsigned char ch20, unsigned char ch24)
{
    // SEH prolog __EH_prolog3_GS (0x008C6EC5) is compiler scaffolding, not
    // reproduced (frame 0x30, handler 0x008F2969).
    char patternArea[0x12];       // [ebp-0x18..ebp-7]
    // 5 bytes copied from the static table at 0x00944EF8 (movsd+movsb).
    {
        const char *table = reinterpret_cast<const char *>(0x00944EF8);
        for (int i = 0; i < 5; ++i)
            patternArea[i] = table[i];
    }
    time_put_facet *savedThis = self;              // [ebp-0x3C]
    void **savedResult = result;                   // [ebp-0x38]
    msvc_string str;
    str.res = 0xF;                                // [ebp-0x20]
    str.first = 0;                                // [ebp-0x34]
    if (ch24 == 0) {
        patternArea[2] = static_cast<char>(ch20);  // [ebp-0x16]
    } else {
        patternArea[2] = static_cast<char>(ch24);
        patternArea[3] = static_cast<char>(ch20);  // [ebp-0x15]
    }
    std::uint32_t size = 0x10;                     // (edi init in the lift)
    std::int32_t produced;
    for (;;) {
        stl_string_runtime_00428320(&str, size, 0);    // 0x00428320
        char *data = str.res < 0x10
            ? &str.first
            : *reinterpret_cast<char **>(&str.first);
        produced = thunk_strftime_008C6FD8(data, 0, patternArea, tm,
                                           savedThis->str08); // 0x008C6FD8
        if (produced != 0)
            break;
        size += size;
    }
    char *p = str.res < 0x10 ? &str.first : *reinterpret_cast<char **>(&str.first);
    while (--produced != 0) {
        ++p;
        time_put__helper_004BD2C0(&arg1, static_cast<unsigned char>(*p)); // 0x004BD2C0
    }
    *savedResult = arg1;
    savedResult[1] = arg2;
    std_string_assign_n(&str, 1, 0);               // 0x00404A90
    // __security_check_cookie_report (0x008C6F0F) is scaffolding.
    return savedResult;
}
    }
}
