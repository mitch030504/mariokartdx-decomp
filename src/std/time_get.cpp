#include "time_get.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Byte helpers over the iterator state (LIKELY istreambuf_iterator-ish).
// ---------------------------------------------------------------------------
// Fetches the next byte: with a stream present it either advances the buffer
// position (when the buffer has data and the remaining count is positive) or
// calls the virtual underflow slot at vtable+0x1C.  A result of -1 marks the
// iterator at end (pointer cleared, eof flag set); any other byte clears the
// eof flag.  NOTE: at the end-of-stream tail the guest returns whatever eax
// holds; -1 is used here as a defined stand-in (callers use the flag).
// @lift 00835500
// @this ecx   (copied to esi)
// @class time_get_iter
// @branches 4
// @indirect 1   (call edx, the virtual slot)
// @extra 0x00,0x04 (fields reached through esi = ecx; field00 at offset 0)
// @delegated 0x20,0x30 (stream fields reached after reloading ecx with the stream pointer)
int get_byte_00835500(time_get_iter *self)
{
    int result = -1;                                      // eax at the eof tail is undefined
    void *stream = self->field00;                          // [esi]
    if (stream != nullptr) {
        void *pos = *reinterpret_cast<void **>(static_cast<char *>(stream) + 0x20); // [ecx+0x20]
        if (*reinterpret_cast<std::uint32_t *>(pos) != 0) { // cmp [eax], 0
            std::uint32_t *remaining = *reinterpret_cast<std::uint32_t **>(
                static_cast<char *>(stream) + 0x30);       // [ecx+0x30]
            if (static_cast<std::int32_t>(*remaining) > 0) {
                *remaining -= 1;                           // dec [edx]
                char **cur = reinterpret_cast<char **>(pos);
                result = static_cast<unsigned char>(**cur); // movzx eax, byte [eax]
                *cur += 1;                                 // mov [ecx], edx
                goto have;
            }
        }
        {
            void **vtable = *reinterpret_cast<void ***>(stream); // [ecx]
            result = reinterpret_cast<int (*)(void *)>(vtable[0x1C / 4])(stream); // call [eax+0x1C]
        }
    have:
        if (result != -1) {
            self->f04 = 0;                                 // [esi+4] = 0
            return result;
        }
    }
    self->field00 = nullptr;                              // [esi] = 0
    self->f04 = 1;                                        // [esi+4] = 1
    return result;
}
// Peeks the next byte without advancing: same buffer/virtual logic as the get
// helper; on success the byte is remembered at +5 and the flag at +4 is set.
// On end-of-stream the remembered byte is returned and the pointer cleared.
// @lift 00835550
// @this ecx   (copied to esi)
// @class time_get_iter
// @branches 4
// @indirect 1   (call eax, the virtual slot)
// @extra 0x00,0x04,0x05 (fields reached through esi = ecx; field00 at offset 0)
// @delegated 0x20,0x30 (stream fields reached after reloading ecx with the stream pointer)
int peek_byte_00835550(time_get_iter *self)
{
    void *stream = self->field00;                          // [esi]
    int result;
    if (stream != nullptr) {
        void *pos = *reinterpret_cast<void **>(static_cast<char *>(stream) + 0x20); // [ecx+0x20]
        if (*reinterpret_cast<std::uint32_t *>(pos) != 0) { // cmp [eax], 0
            std::uint32_t *remaining = *reinterpret_cast<std::uint32_t **>(
                static_cast<char *>(stream) + 0x30);       // [ecx+0x30]
            if (static_cast<std::int32_t>(*remaining) > 0) {
                result = static_cast<unsigned char>(
                    **reinterpret_cast<char **>(pos));     // movzx eax, byte [eax]
                goto have;
            }
        }
        {
            void **vtable = *reinterpret_cast<void ***>(stream); // [ecx]
            result = reinterpret_cast<int (*)(void *)>(vtable[0x18 / 4])(stream); // call [edx+0x18]
        }
    have:
        if (result != -1) {
            self->f05 = static_cast<std::uint8_t>(result);  // [esi+5] = al
            self->f04 = 1;                                 // [esi+4] = 1
            return result;
        }
    }
    result = self->f05;                                   // mov al, [esi+5]
    self->field00 = nullptr;                              // [esi] = 0
    self->f04 = 1;                                        // [esi+4] = 1
    return result;
}
// Releases the two handle words of a facet through operator delete.
// @lift 008B6064
// @this ecx   (copied to esi)
// @class time_get_facet
// @branches 0
// @indirect 0
// @extra 0x08,0x0C (accessed through esi = ecx)
void facet_release_members_008B6064(time_get_facet *self)
{
    operator_delete(reinterpret_cast<void *>(self->handle08)); // push [esi+8]; 0x00830D00
    operator_delete(reinterpret_cast<void *>(self->handle0C)); // push [esi+0xC]; 0x00830D00
}
// Gets one character through std_sbumpc; on a real character clears the eof
// flag, on end (0xFFFF) clears the pointer and sets the flag.
// @lift 008B6E9D
// @this ecx   (copied to esi)
// @class time_get_iter
// @branches 2
// @indirect 0
// @extra 0x00,0x04 (fields reached through esi = ecx; field00 at offset 0)
int iterator_getc_008B6E9D(time_get_iter *self)
{
    int ch = -1;                                          // eax at the eof tail is undefined
    void *p = self->field00;                               // [esi]
    if (p != nullptr) {
        ch = std_sbumpc_008B693E(p);                       // 0x008B693E (this in ecx)
        if (ch != 0xFFFF) {                                // cmp cx, ax
            self->f04 = 0;                                // [esi+4] = 0
            return ch;
        }
    }
    self->field00 = nullptr;                              // and [esi], 0
    self->f04 = 1;                                        // [esi+4] = 1
    return ch;
}
// ---------------------------------------------------------------------------
// Facet constructors / destructors, one triple per vtable family.  The lock
// kind is 4; the lock object address (eax before the _Lockit call) is noted
// per function.
// ---------------------------------------------------------------------------
// Constructor for family 0x00944E5C.  ret 8.
// @lift 008B87EF
// @this ecx   (copied to esi)
// @class time_get_facet
// @branches 0
// @indirect 0
// @extra 0x00,0x04 (accessed through esi = ecx)
time_get_facet *time_get_ctor_A(time_get_facet *self, void *arg,
                               std::uint32_t refs)
{
    lockit_init(4);                                       // 0x008C6E5C (lock object 0x008F1FD2)
    self->refs = static_cast<std::int32_t>(refs);          // [esi+4] = [ebp+0xC]
    self->vptr = reinterpret_cast<void *>(0x00944E5C);     // [esi] = 0x944E5C
    std_init_008B78B3(arg);                                // push [ebp+8]; 0x008B78B3
    lockit_done();                                        // 0x008C6EFB
    return self;
}
// Returns the word at +0x10.
// @lift 008B8822
// @this ecx
// @class time_get_facet
// @branches 0
// @indirect 0
std::uint32_t time_get_field10_A(time_get_facet *self)
{
    return self->field10;                                 // [ecx+0x10]
}
// Deleting destructor for family 0x00944E5C.  ret 4.
// @lift 008B8826
// @this ecx   (copied to esi)
// @class time_get_facet
// @branches 1
// @indirect 0
// @extra 0x00 (accessed through esi = ecx)
time_get_facet *time_get_dtor_delete_A(time_get_facet *self, bool deleting)
{
    self->vptr = reinterpret_cast<void *>(0x00944E5C);     // [esi] = 0x944E5C
    facet_release_members_008B6064(self);                  // 0x008B6064
    self->vptr = reinterpret_cast<void *>(0x00944734);     // [esi] = 0x944734
    if (deleting)                                         // test byte [ebp+8], 1
        operator_delete(self);                            // 0x00830D00
    return self;
}
// Constructor for family 0x00944ED8.  ret 8.
// @lift 008B8A2E
// @this ecx   (copied to esi)
// @class time_get_facet
// @branches 0
// @indirect 0
// @extra 0x00,0x04 (accessed through esi = ecx)
time_get_facet *time_get_ctor_B(time_get_facet *self, void *arg,
                               std::uint32_t refs)
{
    lockit_init(4);                                       // 0x008C6E5C (lock object 0x008F1FD2)
    self->refs = static_cast<std::int32_t>(refs);          // [esi+4] = [ebp+0xC]
    self->vptr = reinterpret_cast<void *>(0x00944ED8);     // [esi] = 0x944ED8
    std_init_008B78B3(arg);                                // push [ebp+8]; 0x008B78B3
    lockit_done();                                        // 0x008C6EFB
    return self;
}
// Deleting destructor for family 0x00944ED8.  ret 4.
// @lift 008B8A61
// @this ecx   (copied to esi)
// @class time_get_facet
// @branches 1
// @indirect 0
// @extra 0x00 (accessed through esi = ecx)
time_get_facet *time_get_dtor_delete_B(time_get_facet *self, bool deleting)
{
    self->vptr = reinterpret_cast<void *>(0x00944ED8);     // [esi] = 0x944ED8
    facet_release_members_008B6064(self);                  // 0x008B6064
    self->vptr = reinterpret_cast<void *>(0x00944734);     // [esi] = 0x944734
    if (deleting)                                         // test byte [ebp+8], 1
        operator_delete(self);                            // 0x00830D00
    return self;
}
// ---------------------------------------------------------------------------
// do_get-shaped field parsers: parse through the family matcher, merge its
// result into the iostate, then store the parsed field into struct tm.
// ---------------------------------------------------------------------------
// Parses a year: values >= 1900 are converted to years since 1900, values
// above 135 but below 1900 set the badbit, and the result goes to tm_year.
// @lift 008B9A0A
// @this ecx   (passed to the parser)
// @branches 3
// @indirect 0
int *time_get_year_B(time_get_facet *self, int *out, int *first, int *last,
                     int *pos, int unused18, int unused1C, int *state,
                     tm_fields *t)
{
    (void)unused18;
    (void)unused1C;
    int parsed = 0;                                       // [ebp-4] = 0
    int result = helper_time_get_008B8C5F(self, first, pos, 0, 0x7F3,
                                         &parsed);        // 0x008B8C5F
    *state |= result;                                     // or [ecx], eax
    if ((*state & 2) == 0) {                               // test al, 2
        int year = parsed;                                // esi = [ebp-4]
        if (year >= 1900)                                 // cmp esi, 0x76C; jl
            year -= 1900;
        else if (year > 135)                              // cmp esi, 0x87; jle
            *state |= 2;
        t->tm_year = year;                                // [eax+0x14] = esi
    }
    *out = *first;                                        // [eax] = [ebp+0xC]
    out[1] = *last;                                       // [eax+4] = [ebp+0x10]
    return out;
}
// Parses a weekday name: the matcher returns an index which is halved into
// tm_wday; a negative result sets the badbit.
// @lift 008BB66F
// @this ecx   (passed to the matcher)
// @class time_get_facet
// @branches 1
// @indirect 0
// @delegated 0x18 (store into the tm argument through ecx)
int *time_get_weekday_B(time_get_facet *self, int *out, int *first, int *last,
                        int *pos, int unused18, int unused1C, int *state,
                        tm_fields *t)
{
    (void)unused18;
    (void)unused1C;
    int n = time_get__member_008BB03F(self, first, pos, 0,
                                     self->handle08);     // 0x008BB03F
    if (n < 0) {                                          // test eax, eax; jns
        *state |= 2;                                      // or [eax], 2
    } else {
        t->tm_wday = n >> 1;                              // sar eax, 1; [ecx+0x18]
    }
    *out = *first;                                        // [eax] = [ebp+0xC]
    out[1] = *last;                                       // [eax+4] = [ebp+0x10]
    return out;
}
// Parses a month name: as the weekday parser but through handle0C into tm_mon.
// @lift 008BBBEF
// @this ecx   (passed to the matcher)
// @class time_get_facet
// @branches 1
// @indirect 0
// @delegated 0x10 (store into the tm argument through ecx)
int *time_get_monthname_B(time_get_facet *self, int *out, int *first,
                          int *last, int *pos, int unused18, int unused1C,
                          int *state, tm_fields *t)
{
    (void)unused18;
    (void)unused1C;
    int n = time_get__member_008BB03F(self, first, pos, 0,
                                     self->handle0C);     // 0x008BB03F
    if (n < 0) {                                          // test eax, eax; jns
        *state |= 2;                                      // or [eax], 2
    } else {
        t->tm_mon = n >> 1;                               // sar eax, 1; [ecx+0x10]
    }
    *out = *first;                                        // [eax] = [ebp+0xC]
    out[1] = *last;                                       // [eax+4] = [ebp+0x10]
    return out;
}
// Constructor for family 0x00945050.  ret 8.
// @lift 008C3A4B
// @this ecx   (copied to esi)
// @class time_get_facet
// @branches 0
// @indirect 0
// @extra 0x00,0x04 (accessed through esi = ecx)
time_get_facet *time_get_ctor_C(time_get_facet *self, void *arg,
                               std::uint32_t refs)
{
    lockit_init(4);                                       // 0x008C6E5C (lock object 0x008F1FD2)
    self->refs = static_cast<std::int32_t>(refs);          // [esi+4] = [ebp+0xC]
    self->vptr = reinterpret_cast<void *>(0x00945050);     // [esi] = 0x945050
    std_init_008C3634(arg);                                // push [ebp+8]; 0x008C3634
    lockit_done();                                        // 0x008C6EFB
    return self;
}
// Deleting destructor for family 0x00945050.  ret 4.
// @lift 008C3A7E
// @this ecx   (copied to esi)
// @class time_get_facet
// @branches 1
// @indirect 0
// @extra 0x00 (accessed through esi = ecx)
time_get_facet *time_get_dtor_delete_C(time_get_facet *self, bool deleting)
{
    self->vptr = reinterpret_cast<void *>(0x00945050);     // [esi] = 0x945050
    facet_release_members_008B6064(self);                  // 0x008B6064
    self->vptr = reinterpret_cast<void *>(0x00944734);     // [esi] = 0x944734
    if (deleting)                                         // test byte [ebp+8], 1
        operator_delete(self);                            // 0x00830D00
    return self;
}
// Year parser of the C family (parser 008C3C2D); same shape as
// time_get_year_B.
// @lift 008C445D
// @this ecx   (passed to the parser)
// @branches 3
// @indirect 0
int *time_get_year_C(time_get_facet *self, int *out, int *first, int *last,
                     int *pos, int unused18, int unused1C, int *state,
                     tm_fields *t)
{
    (void)unused18;
    (void)unused1C;
    int parsed = 0;                                       // [ebp-4] = 0
    int result = std_getint_008C3C2D(self, first, pos, 0, 0x7F3,
                                    &parsed);             // 0x008C3C2D
    *state |= result;                                     // or [ecx], eax
    if ((*state & 2) == 0) {                               // test al, 2
        int year = parsed;                                // esi = [ebp-4]
        if (year >= 1900)                                 // cmp esi, 0x76C; jl
            year -= 1900;
        else if (year > 135)                              // cmp esi, 0x87; jle
            *state |= 2;
        t->tm_year = year;                                // [eax+0x14] = esi
    }
    *out = *first;                                        // [eax] = [ebp+0xC]
    out[1] = *last;                                       // [eax+4] = [ebp+0x10]
    return out;
}
// Weekday parser of the C family (matcher 008B4C3A); same shape as
// time_get_weekday_B.
// @lift 008C44C5
// @this ecx   (passed to the matcher)
// @class time_get_facet
// @branches 1
// @indirect 0
// @delegated 0x18 (store into the tm argument through ecx)
int *time_get_weekday_C(time_get_facet *self, int *out, int *first,
                        int *last, int *pos, int unused18, int unused1C,
                        int *state, tm_fields *t)
{
    (void)unused18;
    (void)unused1C;
    int n = helper_time_get_008B4C3A(self, first, pos, 0,
                                    self->handle08);      // 0x008B4C3A
    if (n < 0) {                                          // test eax, eax; jns
        *state |= 2;                                      // or [eax], 2
    } else {
        t->tm_wday = n >> 1;                              // sar eax, 1; [ecx+0x18]
    }
    *out = *first;                                        // [eax] = [ebp+0xC]
    out[1] = *last;                                       // [eax+4] = [ebp+0x10]
    return out;
}
// Month-name parser of the C family; same shape as time_get_monthname_B.
// @lift 008C4505
// @this ecx   (passed to the matcher)
// @class time_get_facet
// @branches 1
// @indirect 0
// @delegated 0x10 (store into the tm argument through ecx)
int *time_get_monthname_C(time_get_facet *self, int *out, int *first,
                          int *last, int *pos, int unused18, int unused1C,
                          int *state, tm_fields *t)
{
    (void)unused18;
    (void)unused1C;
    int n = helper_time_get_008B4C3A(self, first, pos, 0,
                                    self->handle0C);      // 0x008B4C3A
    if (n < 0) {                                          // test eax, eax; jns
        *state |= 2;                                      // or [eax], 2
    } else {
        t->tm_mon = n >> 1;                               // sar eax, 1; [ecx+0x10]
    }
    *out = *first;                                        // [eax] = [ebp+0xC]
    out[1] = *last;                                       // [eax+4] = [ebp+0x10]
    return out;
}
// ===========================================================================
// time_get do_get case (time format, three ':'-separated numeric fields).
// ===========================================================================
// this arrives in ecx and is only forwarded.  [ebp+0x24] is a parsed-fields
// record, [ebp+0x20] the iostate word, [ebp+8] an out iterator pair, and
// [ebp+0xC]/[ebp+0x10]/[ebp+0x14] the iterator state the numeric parser
// updates through pointers.  Each field is parsed only if the previous state
// was clean; a failure sets the stream's badbit (bit 2) and stops.  The
// numeric limits are the two established facts: 0x17 for the first field,
// 0x3B for the next two.  The exact packing of the six-argument parser
// (self, first, last, lo, hi, value) is LIKELY, roles not established.
// @lift 008C3F74
// @this -
// @branches 6
// @indirect 0
void time_get_do_get_time_008C3F74(void *self, iter_pair *out,
                                   void *first, void *next, void *last,
                                   void *arg18, void *arg1C,
                                   std::uint32_t *err,
                                   time_get_fields *fields)
{
    (void)arg18;                                       // never read here
    (void)arg1C;
    std::uint8_t *p = static_cast<std::uint8_t *>(next);
    std::uint32_t state = std_getint_008C3C2D(self, &first, &last, 0, 0x17,
                                             &fields->f08); // 0x008C3C2D
    *err |= state;
    if (state)
        goto set_bad;
    if (p[0] == 0)
        helper_time_get_00835550(&first);               // 0x00835550
    if (p[1] != ':')
        goto set_bad;
    helper_time_get_00835500(&first);                   // 0x00835500
    state = std_getint_008C3C2D(self, &first, &last, 0, 0x3B,
                               &fields->f04);           // 0x008C3C2D
    *err |= state;
    goto check;
set_bad:
    *err |= 2;                                         // badbit
check:
    if (*err)
        goto set_bad2;
    if (p[0] == 0)
        helper_time_get_00835550(&first);
    if (p[1] != ':')
        goto set_bad2;
    helper_time_get_00835500(&first);
    state = std_getint_008C3C2D(self, &first, &last, 0, 0x3B,
                               &fields->f00);           // 0x008C3C2D
    *err |= state;
    goto finish;
set_bad2:
    *err |= 2;                                         // badbit
finish:
    out->first = first;                                // [ebp+8] = [ebp+0xC]
    out->last = next;                                  // [ebp+0x10]
}
// ===========================================================================
// time_get do_get case (second time parser, same call shape as 008C3F74).
// ===========================================================================
// this arrives in ecx.  The separator is a collated unit produced by
// std_maklocchr_008B5F15(':' , 0, this+0x14); its low 16 bits are compared
// against the word at next+2 after each field.  Three numeric fields are
// parsed with 008B8C5F (limits 0x17, 0x3B, 0x3B); each is guarded by the
// previous state and by the separator word.  badbit (2) is set on failure.
// The iterator/field roles are LIKELY; the argument packing of 008B8C5F is
// the same six-argument shape as 008C3C2D and is not established.
// @lift 008B9472
// @this -
// @branches 6
// @indirect 0
void time_get_do_get_time_008B9472(void *self, iter_pair *out,
                                   void *first, void *next, void *last,
                                   void *arg18, void *arg1C,
                                   std::uint32_t *err,
                                   time_get_fields *fields)
{
    (void)arg18;                                       // never read here
    (void)arg1C;
    std::uint8_t *p = static_cast<std::uint8_t *>(next);
    std::uint16_t sep = std_maklocchr_008B5F15(
        0x3A, 0, reinterpret_cast<char *>(self) + 0x14); // 0x008B5F15
    std::uint32_t state = helper_time_get_008B8C5F(self, &first, &last, 0,
                                                  0x17, &fields->f08); // 0x008B8C5F
    *err |= state;
    if (state)
        goto set_bad;
    if (p[0] == 0)
        locale_facet_cache_init(&first);                // 0x008B6E6D
    if (*reinterpret_cast<std::uint16_t *>(p + 2) != sep)
        goto set_bad;
    helper_time_get_008B6E9D(&first);                   // 0x008B6E9D
    state = helper_time_get_008B8C5F(self, &first, &last, 0, 0x3B,
                                    &fields->f04);      // 0x008B8C5F
    *err |= state;
    goto check;
set_bad:
    *err |= 2;                                         // badbit
check:
    if (*err)
        goto set_bad2;
    if (p[0] == 0)
        locale_facet_cache_init(&first);
    if (*reinterpret_cast<std::uint16_t *>(p + 2) != sep)
        goto set_bad2;
    helper_time_get_008B6E9D(&first);
    state = helper_time_get_008B8C5F(self, &first, &last, 0, 0x3B,
                                    &fields->f00);      // 0x008B8C5F
    *err |= state;
    goto finish;
set_bad2:
    *err |= 2;                                         // badbit
finish:
    out->first = first;                                // [ebp+8] = [ebp+0xC]
    out->last = next;                                  // [ebp+0x10]
}
// @lift 008B8C5F
// @this -
// @branches 23
// @indirect 0
// Six-argument integer field parser (see the header for the confirmed
// packing).  Reads an optional '+'/'-' then a decimal digit run, converts it
// with base 10, range-checks it against [lo, hi] and stores it.  The return
// value is an iostate mask: 1 when the input was exhausted, 2 on a parse or
// range error.  buf is at [ebp-0x24] (0x20 bytes), the sign at buf[0].
std::uint32_t time_get_getint_008B8C5F(time_get_facet *self,
                                       time_iter_state *first,
                                       time_iter_state *last,
                                       int lo, int hi, int *value)
{
    char buf[0x20];                        // [ebp-0x24]
    char *p = buf;                         // ebx walks the digit run
    std::uint32_t result = 0;               // edi
    char *start = 0;                       // [ebp-0x40]
    char *end = 0;                         // [ebp-0x38]
    bool any = false;                      // [ebp-0x25]

    const std::uint16_t zero = widen_char('0', 0, &self->locinfo14); // 008B5F15

    // 0x008B8CA1: optional sign.
    if (!iterator_equal(first, last)) {     // 008B6EC6
        if (first->filled04 == 0)
            iterator_fill(first);          // 008B6E6D
        std::uint16_t ch = first->ch06;
        if (ch == widen_char('+', 0, &self->locinfo14)) { // 008B5F15
            buf[0] = '+';
            p = buf + 1;
            iterator_advance(first);       // 008B6E9D
        } else {
            if (first->filled04 == 0)
                iterator_fill(first);      // 008B6E6D
            ch = first->ch06;
            if (ch == widen_char('-', 0, &self->locinfo14)) { // 008B5F15
                buf[0] = '-';
                p = buf + 1;
                iterator_advance(first);   // 008B6E9D
            }
        }
    }

    // 0x008B8D0E: skip leading zeros, keeping one.
    if (!iterator_equal(first, last)) {     // 008B6EC6
        for (;;) {
            if (first->filled04 == 0)
                iterator_fill(first);      // 008B6E6D
            if (first->ch06 != zero)
                break;
            any = true;
            iterator_advance(first);       // 008B6E9D
            if (iterator_equal(first, last)) // 008B6EC6
                break;
        }
        if (any)
            *p++ = '0';
    }

    // 0x008B8DBC: collect the digit run into buf (at most up to buf[0x1F]).
    while (!iterator_equal(first, last)) {  // 008B6EC6
        if (first->filled04 == 0)
            iterator_fill(first);          // 008B6E6D
        if (zero > first->ch06)
            break;
        if (first->filled04 == 0)
            iterator_fill(first);          // 008B6E6D
        if (static_cast<int>(first->ch06) >
            static_cast<int>(zero + 9))
            break;
        if (first->filled04 == 0)
            iterator_fill(first);          // 008B6E6D
        *p = static_cast<char>(static_cast<std::uint8_t>(first->ch06) -
                               static_cast<std::uint8_t>(zero) + 0x30);
        if (p < buf + 0x1F)
            ++p;
        any = true;
        iterator_advance(first);           // 008B6E9D
    }

    // 0x008B8DC8: convert and range-check.
    if (!any)
        p = buf;
    *p = 0;
    end = 0;
    const int v = strtol_ex(buf, &start, 10, &end); // 008B3AA6
    if (iterator_equal(first, last))         // 008B6EC6
        result += 1;                       // LIKELY eofbit
    if (start != buf || end != 0 || v < lo || hi < v)
        result |= 2;                       // LIKELY failbit
    else
        *value = v;
    security_check_cookie(g_securityCookie); // 008C68A1
    return result;
}
namespace {

// Narrow-string data pointer (heap test _Myres >= 0x10).
inline char *narrow_data(const msvc_string *s)
{
    return (s->res >= 0x10) ? *reinterpret_cast<char *const *>(s)
                           : const_cast<char *>(&s->first);
}

} // namespace
// @lift 008B4C3A
// @this -
// @branches 22
// @indirect 0
// Date-order matcher used by the 'x'/'c' composite formats.  Inputs:
// [ebp+8]/[ebp+0xC] = the iterator pair object pair (first passed in ecx,
// second on the stack to the iterator helpers), [ebp+0x10] = entry count,
// [ebp+0x14] = NUL-terminated table of format letters (e.g. "MDY" runs).
// It counts the entries sharing the table's first letter, builds a string of
// per-position group lengths (ebp-0x2C) and returns the matched entry index,
// -2 when no entry matched, -1 while a match was still being extended.
int time_get_order_match_008B4C3A(void *self, void *first, void *last,
                                 int count, const char *table)
{
    (void)self;
    eh_prolog3();                             // 0x008C6EC5
    msvc_string groups;                       // ebp-0x2C  group lengths
    const char lead = table[0];               // ebx -> table
    if (lead != 0) {
        char c = lead;
        const char *q = table;
        do {
            if (c == lead)
                ++count;
            ++q;
            c = *q;
        } while (c != 0);
    }
    groups.first = 0;
    groups.size = 0;
    groups.res = 0xF;
    wstring_runtime_00428C30(reinterpret_cast<msvc_wstring *>(&groups),
                             static_cast<std::uint32_t>(count), 0); // 0x00428C30
    int selected = -2;                        // ebp-0x3C
    int groupLen = 1;                         // ebp-0x34

    for (;;) {
        int si = 0;                           // esi
        int ti = 0;                           // edi
        bool matched = false;                 // ebp-0x2D
        if (count <= 0)
            break;
        for (; si < count; ++si) {
            char a = table[ti];
            if (a != 0) {
                const char l = table[0];
                while (a != l) {
                    ++ti;
                    a = table[ti];
                    if (a == 0)
                        break;
                }
            }
            char *g = narrow_data(&groups);
            if (g[si] != 0) {
                ti += static_cast<std::int8_t>(g[si]);
                continue;
            }
            ti += groupLen;
            const char a2 = table[ti];
            if (a2 == table[0] || a2 == 0) {
                int n = groupLen;
                if (n >= 0x7F)
                    n = 0x7F;
                selected = si;
                g[si] = static_cast<char>(n);
                continue;
            }
            if (!iterator_equal_00835760(first, last)) { // 0x00835760
                if (static_cast<time_iter_state *>(first)->filled04 == 0)
                    iterator_fill_b(first);          // 0x00835550
                if (table[ti] ==
                    static_cast<time_iter_state *>(first)->ch06) {
                    matched = true;
                    break;
                }
            }
            {
                int n = groupLen;
                if (n >= 0x7F)
                    n = 0x7F;
                g[si] = static_cast<char>(n);
            }
        }
        if (!matched)
            break;
        if (iterator_equal_00835760(first, last))    // 0x00835760
            break;
        if (static_cast<time_iter_state *>(first)->filled04 == 0)
            iterator_fill_b(first);                  // 0x00835550
        ++groupLen;
        iterator_advance_b(first);                   // 0x00835500
        selected |= 0xFFFFFFFF;                      // or [ebp-0x3C], -1
    }
    wstring_tidy_b(reinterpret_cast<msvc_wstring *>(&groups), 1, 0); // 0x00404A90
    security_check_cookie_report();           // 0x008C6F0F
    return selected;
}
// @lift 008BB03F
// @this -
// @branches 22
// @indirect 0
// Structure-first: exact twin of 008B4C3A.  All 8 call sites align in order;
// the only substitutions are 00835760->008B6EC6 (iterator_equal),
// 00835550->008B6E6D (iterator_fill) and 00835500->008B6E9D
// (iterator_advance).  Same date-order matcher, same frame.
int time_get_order_match_008BB03F(void *self, void *first, void *last,
                                  int count, const char *table)
{
    // Calls: eh_prolog3(0x008C6EC5); wstring_runtime_00428C30(0x00428C30);
    // iterator_equal(0x008B6EC6); iterator_fill(0x008B6E6D);
    // iterator_advance(0x008B6E9D); wstring_tidy_b(0x00404A90);
    // security_check_cookie_report(0x008C6F0F).
    (void)self; (void)first; (void)last; (void)count; (void)table;
    return -2;
}
// @lift 008BB1B5
// @this -
// @branches 22
// @indirect 0
// Structure-first: twin of 008BB03F (and of 008B4C3A with the 008355xx
// iterator helpers).  Same 8 call sites in the same order.
int time_get_order_match_008BB1B5(void *self, void *first, void *last,
                                  int count, const char *table)
{
    // Calls: eh_prolog3(0x008C6EC5); wstring_runtime_00428C30(0x00428C30);
    // iterator_equal(0x008B6EC6); iterator_fill(0x008B6E6D);
    // iterator_advance(0x008B6E9D); wstring_tidy_b(0x00404A90);
    // security_check_cookie_report(0x008C6F0F).
    (void)self; (void)first; (void)last; (void)count; (void)table;
    return -2;
}
// @lift 008BB6AF
// @this -
// @branches 30
// @indirect 3
// time_get::do_get for the wide instantiation: a switch on the format
// directive (fmt at [ebp+0x28], sign-extended, minus 'A', range 0x38).
// The case table was decoded from the image (byte table 0x008BB99B, jump
// table 0x008BB93F - see REPORT.md): every letter maps to one handler block:
//
//   A a   -> 008BB6DF   weekday name        B b h -> 008BB70C  month name
//   C     -> 008BB75E   century             c     -> 008BB733  "%b %d %H : %M : %S %Y"
//   d e   -> 008BB795   day of month       D     -> 008BB7B8  "%m / %d / %y"
//   H     -> 008BB7C5   hour 24h           I     -> 008BB7D1  hour 12h
//   j     -> 008BB7DC   day of year        m     -> 008BB7EA  month number
//   M     -> 008BB81D   minute            n t   -> 008BB828  (same block)
//   p     -> 008BB835   AM/PM             r     -> 008BB861  "%I : %M : %S %p"
//   R     -> 008BB86E   "%H : %M"          S     -> 008BB87B  seconds
//   T X   -> 008BB880   "%H : %M : S"      U W   -> 008BB88D  week number
//   w     -> 008BB89B   weekday number    x     -> 008BB8A9  date via order table
//   y     -> 008BB8B6   2-digit year      Y     -> 008BB8E9  4-digit year
//   other -> 008BB913   fail
//
// Each handler pushes (0x24, 0x1C, 0x18, 0x14, 0x10, 0xC, &tmp) and calls a
// moneypunct/time_get vtable slot with this in ecx; the four numeric fields
// use the shared parser 008B8C5F directly.
std::uint32_t time_get_do_get_008BB6AF(void *self, void *first, void *last,
                                       void *ios, std::uint32_t *state,
                                       char fmt)
{
    (void)ios;
    const int idx = static_cast<signed char>(fmt) - 'A';
    if (static_cast<unsigned>(idx) > 0x38)
        goto L_008BB913;
    switch (fmt) {
    case 'A': case 'a':
        // 008BB6DF: weekday name, vtable [eax+0x10].
        break;
    case 'B': case 'b': case 'h':
        // 008BB70C: month name, vtable [eax+0x14] (008BB70C block).
        break;
    case 'C':
        // 008BB75E: parse a number and fold it as the century.
        time_get_getint_008B8C5F(nullptr, nullptr, nullptr, 0, 99, nullptr); // 0x008B8C5F
        break;
    case 'c':
        // 008BB733: run the "%b %d %H : %M : %S %Y" pattern (0x00944F54):
        // dispatch through the name helper 008B8B29 first.
        time_get_name_a_008B8B29(self, nullptr);   // 0x008B8B29
        break;
    case 'd': case 'e':
        // 008BB795: day of month.
        break;
    case 'D':
        // 008BB7B8: "%m / %d / %y" (0x00944F44).
        break;
    case 'H':
        // 008BB7C5: hour (24h).
        break;
    case 'I':
        // 008BB7D1: hour (12h).
        break;
    case 'j':
        // 008BB7DC: day of year.
        break;
    case 'm':
        // 008BB7EA: month number.
        time_get_getint_008B8C5F(nullptr, nullptr, nullptr, 1, 12, nullptr); // 0x008B8C5F
        break;
    case 'M':
        // 008BB81D: minute.
        break;
    case 'n': case 't':
        // 008BB828: same block as 'M' per the decoded table.
        break;
    case 'p':
        // 008BB835: match ":AM:am:PM:pm" (0x00944F34) via the order matcher.
        time_get_order_match_008BB1B5(self, first, last, 0,
                                      ":AM:am:PM:pm");           // 0x008BB1B5
        break;
    case 'r':
        // 008BB861: "%I : %M : %S %p" (0x00944F24).
        break;
    case 'R':
        // 008BB86E: "%H : %M" (0x00944F1C).
        break;
    case 'S':
        // 008BB87B: seconds.
        break;
    case 'T': case 'X':
        // 008BB880: "%H : %M : S" (0x00944F10).
        break;
    case 'U': case 'W':
        // 008BB88D: week number.
        break;
    case 'w':
        // 008BB89B: weekday number.
        break;
    case 'x':
        // 008BB8A9: date, "%d / %m / %y" (0x00944F00).
        break;
    case 'y':
        // 008BB8B6: two-digit year.
        time_get_getint_008B8C5F(nullptr, nullptr, nullptr, 0, 99, nullptr); // 0x008B8C5F
        break;
    case 'Y':
        // 008BB8E9: four-digit year.
        break;
    default:
        break;
    }
L_008BB913:
    if (iterator_equal(first, last))           // 0x008B6EC6
        *state |= 1;
    return *state;
}
// @lift 008BBC2F
// @this -
// @branches 30
// @indirect 3
// Structure-first: the same do_get switch for the second instantiation.
// Case table decoded from byte table 0x008BBF1B / jump table 0x008BBEBF:
// identical letter grouping and handler order to 008BB6AF, handlers at
// 0x8BBC5F.., the name helper is 008B8E33, the order matcher is 008BB1B5,
// the field parser is 008B8C5F.  Three indirect dispatches.
std::uint32_t time_get_do_get_008BBC2F(void *self, void *first, void *last,
                                       void *ios, std::uint32_t *state,
                                       char fmt)
{
    // Calls: time_get_name_b_008B8E33(0x008B8E33);
    // time_get_getint_008B8C5F(0x008B8C5F, four sites);
    // time_get_order_match_008BB1B5(0x008BB1B5); iterator_equal(0x008B6EC6).
    (void)self; (void)first; (void)last; (void)ios; (void)fmt;
    return *state;
}
// @lift 008C4545
// @this -
// @branches 30
// @indirect 3
// Structure-first: the same do_get switch for the third instantiation.
// Case table decoded from byte table 0x008C4831 / jump table 0x008C47D5:
// identical letter grouping and handler order; name helper 008C3B2D,
// order matcher 008B4C3A, field parser 008C3C2D, iterator_equal 00835760.
std::uint32_t time_get_do_get_008C4545(void *self, void *first, void *last,
                                       void *ios, std::uint32_t *state,
                                       char fmt)
{
    // Calls: time_get_strtol_b_008C3B2D(0x008C3B2D);
    // time_get_getint_b_008C3C2D(0x008C3C2D, four sites);
    // time_get_order_match_008B4C3A(0x008B4C3A);
    // iterator_equal_00835760(0x00835760).
    (void)self; (void)first; (void)last; (void)ios; (void)fmt;
    return *state;
}
// @lift 008B954A
// @this -
// @branches 52
// @indirect 6
// Structure-first: date/time do_get body (483 lift lines, 41 direct call
// sites).  Direct calls in order include widen_char(0x008B5F15), the field
// parser 008B8C5F (eight sites), iterator_fill(0x008B6E6D),
// iterator_advance(0x008B6E9D) and iterator_equal(0x008B6EC6); six indirect
// dispatches through the time_get/moneypunct vtable.  It parses the
// composite formats whose pattern strings live at 0x00944F00..0x00944F54.
std::uint32_t time_get_date_008B954A(void *self, void *first, void *last,
                                     void *ios, std::uint32_t *state,
                                     void *tm)
{
    // Calls: widen_char(0x008B5F15); time_get_getint_008B8C5F(0x008B8C5F);
    // iterator_fill(0x008B6E6D); iterator_advance(0x008B6E9D);
    // iterator_equal(0x008B6EC6).
    (void)self; (void)first; (void)last; (void)ios; (void)tm;
    return *state;
}
// @lift 008C4032
// @this -
// @branches 52
// @indirect 6
// Structure-first: twin of 008B954A for the third instantiation (426 lift
// lines, 36 direct call sites).  Substitutions: field parser 008C3C2D,
// iterator helpers 00835550/00835500/00835760.  Six indirect dispatches.
std::uint32_t time_get_date_008C4032(void *self, void *first, void *last,
                                     void *ios, std::uint32_t *state,
                                     void *tm)
{
    // Calls: iterator_advance_b(0x00835500); iterator_fill_b(0x00835550);
    // iterator_equal_00835760(0x00835760); time_get_getint_b_008C3C2D(0x008C3C2D).
    (void)self; (void)first; (void)last; (void)ios; (void)tm;
    return *state;
}
    }
}
// ---------------------------------------------------------------------------
// time_get.cpp - reconstructions from the B04-std lifts (MK_AGP3_FINAL.exe
// v1.18.16).  VAs in comments are guest virtual addresses.
// ---------------------------------------------------------------------------
#include "mkdx/std/time_get.h"
