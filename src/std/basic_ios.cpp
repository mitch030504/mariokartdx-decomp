#include "basic_ios.h"
namespace mkdx {
    namespace stdx {
// basic_ostringstream<wchar_t>::basic_ostringstream() (LIKELY): constructs the
// ostream base at +0 and the stringbuf at +4, then makes the virtual base vptr
// 0x009B232C (RTTI: basic_ostringstream<wchar_t>).
// @lift 0046A5D0
// @this esi   (esi = [ebp+8], the object is passed on the stack)
// @class basic_ostringstream_w
// @branches 0
// @indirect 0
// @extra 0x00 (the vptr store uses the bare this register, no displacement)
basic_ostringstream_w *basic_ostringstream_wchar_ctor(basic_ostringstream_w *self)
{
    self->vptr = g_vt_9B2330;                        // +0x00 = 0x009B2330 (vtable+4, no RTTI)
    self->iosVptr = g_vt_9B234C;                     // +0x50 basic_ios<wchar_t>
    char *sub = reinterpret_cast<char *>(self) + 4;
    basic_ostream_ctor(self, sub);                   // 0x0046AD00
    install_vbase_vptr(self, 0, g_vt_9B232C);        // 0x009B232C basic_ostringstream<wchar_t>
    basic_streambuf_ctor(reinterpret_cast<basic_streambuf *>(sub)); // 0x0046AF10
    *reinterpret_cast<void **>(sub) = g_vt_9B22EC;  // stringbuf<wchar_t>
    *reinterpret_cast<std::int32_t *>(sub + 0x3C) = 0;
    *reinterpret_cast<std::int32_t *>(sub + 0x40) = 4;
    return self;
}
// basic_ifstream<char>::basic_ifstream(const char *, openmode) (LIKELY): builds
// the istream base at +0 and the filebuf at +0x10, installs 0x0099F674 (RTTI:
// basic_ifstream<char>) on the virtual base, then opens the file through
// 0x00428880 and raises the stream state on failure.
// @lift 004B8CE0
// @this edi   (edi = [ebp+8], the object is passed on the stack)
// @class basic_ifstream
// @branches 3
// @indirect 0
// @extra 0x00 (the vptr store uses the bare this register, no displacement)
basic_ifstream *basic_ifstream_ctor_open(basic_ifstream *self, void *loc, int mode)
{
    self->vptr = g_vt_99F678;                        // +0x00 = 0x0099F678 (vtable+4, no RTTI)
    self->iosVptr = g_vt_9447E4;                     // +0x68 basic_ios<char>
    char *sb = reinterpret_cast<char *>(self) + 0x10;
    basic_istream__vtable_init_00428530(self, sb);   // 0x00428530
    install_vbase_vptr(self, 0, g_vt_99F674);        // 0x0099F674 basic_ifstream<char>
    basic_streambuf__vtable_init_00428CF0(sb);       // 0x00428CF0
    *reinterpret_cast<void **>(sb) = g_vt_94486C;   // basic_filebuf<char>
    *reinterpret_cast<char *>(sb + 0x50) = 0;
    *reinterpret_cast<char *>(sb + 0x49) = 0;
    helper_basic_filebuf_00428DB0(sb);               // 0x00428DB0
    *reinterpret_cast<void **>(sb + 0x54) = nullptr;
    *reinterpret_cast<void **>(sb + 0x4C) = g_globalEC29DC; // 0x00EC29DC
    *reinterpret_cast<void **>(sb + 0x44) = nullptr;
    char *locimp = static_cast<char *>(loc);
    if (*reinterpret_cast<std::uint32_t *>(locimp + 0x14) < 0x10u)
        locimp = *reinterpret_cast<char **>(locimp);
    if (stl_runtime_00428880(locimp, mode | 1) == 0) { // 0x00428880
        void **vt = *reinterpret_cast<void ***>(self);
        std::ptrdiff_t vb = reinterpret_cast<std::ptrdiff_t>(vt[1]);
        char *ios = reinterpret_cast<char *>(self) + vb;
        int state = *reinterpret_cast<int *>(ios + 0x0C) | 2;
        if (*reinterpret_cast<void **>(ios + 0x38) == nullptr)
            state |= 4;
        failure__vtable_init_0042A240(ios, state, 0); // 0x0042A240
    }
    return self;
}
// basic_stringstream<char>::basic_stringstream() (LIKELY): constructs the
// iostream base at +0 and the stringbuf at +0x18; the virtual base vptr ends as
// 0x009B3E3C (RTTI: basic_stringstream<char>).
// @lift 004BB190
// @this esi   (esi = [ebp+8], the object is passed on the stack)
// @class basic_stringstream
// @branches 0
// @indirect 0
// @extra 0x00 (the vptr store uses the bare this register, no displacement)
basic_stringstream *basic_stringstream_ctor(basic_stringstream *self)
{
    self->vptr = g_vt_A10204;                       // +0x00 = 0x00A10204 (vtable+4, no RTTI)
    self->field10 = g_vt_9B2330;                     // +0x10 = 0x009B2330 (vtable+4, no RTTI)
    self->iosVptr = g_vt_9447E4;                     // +0x60 basic_ios<char>
    char *sub = reinterpret_cast<char *>(self) + 0x18;
    basic_istream__vtable_init_00428530(self, sub);  // 0x00428530
    install_vbase_vptr(reinterpret_cast<char *>(self) + 0x10, 0, g_vt_9447DC); // basic_ostream<char>
    install_vbase_vptr(self, 0, g_vt_9B3DF0);        // 0x009B3DF0 basic_iostream<char>
    install_vbase_vptr(self, 0, g_vt_9B3E3C);        // 0x009B3E3C basic_stringstream<char>
    basic_streambuf__vtable_init_00428CF0(sub);      // 0x00428CF0
    *reinterpret_cast<void **>(sub) = g_vt_9B3DFC;  // basic_stringbuf<char>
    *reinterpret_cast<std::int32_t *>(sub + 0x3C) = 0;
    *reinterpret_cast<std::int32_t *>(sub + 0x40) = 0;
    return self;
}
// basic_ostringstream<char>::basic_ostringstream() (LIKELY): constructs the
// ostream base at +0 and the stringbuf at +4; the virtual base vptr ends as
// 0x009B5A9C (RTTI: basic_ostringstream<char>).
// @lift 006049F0
// @this edi   (edi = [ebp+8], the object is passed on the stack)
// @class basic_ostringstream
// @branches 1
// @indirect 0
// @extra 0x00 (the vptr store uses the bare this register, no displacement)
basic_ostringstream *basic_ostringstream_ctor(basic_ostringstream *self)
{
    self->vptr = g_vt_9B2330;                        // +0x00 = 0x009B2330 (vtable+4, no RTTI)
    self->iosVptr = g_vt_9447E4;                     // +0x50 basic_ios<char>
    install_vbase_vptr(self, 0, g_vt_9447DC);        // basic_ostream<char>
    void **vt = *reinterpret_cast<void ***>(self);
    char *sb = reinterpret_cast<char *>(self) + reinterpret_cast<std::ptrdiff_t>(vt[1]);
    stl_runtime_00429510(sb);                        // 0x00429510
    char *part = reinterpret_cast<char *>(self) + 4;
    *reinterpret_cast<void **>(sb + 0x38) = part;
    *reinterpret_cast<std::int32_t *>(sb + 0x3C) = 0;
    int res = stl_runtime_00428480(sb, 0x20);        // 0x00428480
    *reinterpret_cast<char *>(sb + 0x40) = static_cast<char>(res);
    if (*reinterpret_cast<void **>(sb + 0x38) == nullptr) {
        int state = *reinterpret_cast<int *>(sb + 0x0C) | 4;
        state |= 4;                                  // the lift ORs 4 twice
        failure__vtable_init_0042A240(sb, state, 0); // 0x0042A240
    }
    install_vbase_vptr(self, 0, g_vt_9B5A9C);        // 0x009B5A9C basic_ostringstream<char>
    basic_streambuf__vtable_init_00428CF0(part);     // 0x00428CF0
    *reinterpret_cast<void **>(part) = g_vt_9B3DFC; // basic_stringbuf<char>
    *reinterpret_cast<std::int32_t *>(part + 0x3C) = 0;
    *reinterpret_cast<std::int32_t *>(part + 0x40) = 4;
    return self;
}
// Constructor fragment at 0x00604B50 (LIKELY basic_stringstream<char>): sets
// the construction vtable 0x009B3E40 and the basic_ios vptr at +8 when arg10 is
// non-zero, installs the ostream vtable on the virtual base, initialises the
// streambuf part and raises the stream state if the buffer pointer is null.
// @lift 00604B50
// @this edi   (edi = ecx at entry)
// @class stream_604B50
// @branches 3
// @indirect 0
// @extra 0x00 (the vptr store uses the bare this register, no displacement)
stream_604B50 *stream_ctor_604B50(stream_604B50 *self, void *arg08, int arg0C, int arg10)
{
    if (arg10 != 0) {
        self->vptr = g_vt_9B3E40;                    // +0x00 = 0x009B3E40 (vtable+4, no RTTI)
        self->iosVptr = g_vt_9447E4;                 // +0x08 basic_ios<char>
    }
    install_vbase_vptr(self, 0, g_vt_9447DC);        // basic_ostream<char>
    void **vt = *reinterpret_cast<void ***>(self);
    char *sb = reinterpret_cast<char *>(self) + reinterpret_cast<std::ptrdiff_t>(vt[1]);
    stl_runtime_00429510(sb);                        // 0x00429510
    *reinterpret_cast<void **>(sb + 0x38) = arg08;
    *reinterpret_cast<std::int32_t *>(sb + 0x3C) = 0;
    int res = stl_runtime_00428480(sb, 0x20);        // 0x00428480
    *reinterpret_cast<char *>(sb + 0x40) = static_cast<char>(res);
    if (*reinterpret_cast<void **>(sb + 0x38) == nullptr) {
        int state = *reinterpret_cast<int *>(sb + 0x0C) | 4;
        failure__vtable_init_0042A240(sb, state, 0); // 0x0042A240
    }
    if (arg0C != 0)
        std_addstd_008B2D86(sb);                     // 0x008B2D86
    return self;
}
// basic_ifstream<char>::basic_ifstream() (LIKELY): same construction as
// 0x004B8CE0 without the open step.
// @lift 0061F820
// @this edi   (edi = [ebp+8], the object is passed on the stack)
// @class basic_ifstream
// @branches 0
// @indirect 0
// @extra 0x00 (the vptr store uses the bare this register, no displacement)
basic_ifstream *basic_ifstream_ctor_default(basic_ifstream *self)
{
    self->vptr = g_vt_99F678;                        // +0x00 = 0x0099F678 (vtable+4, no RTTI)
    self->iosVptr = g_vt_9447E4;                     // +0x68 basic_ios<char>
    char *sb = reinterpret_cast<char *>(self) + 0x10;
    basic_istream__vtable_init_00428530(self, sb);   // 0x00428530
    install_vbase_vptr(self, 0, g_vt_99F674);        // 0x0099F674 basic_ifstream<char>
    basic_streambuf__vtable_init_00428CF0(sb);       // 0x00428CF0
    *reinterpret_cast<void **>(sb) = g_vt_94486C;   // basic_filebuf<char>
    *reinterpret_cast<char *>(sb + 0x50) = 0;
    *reinterpret_cast<char *>(sb + 0x49) = 0;
    helper_basic_filebuf_00428DB0(sb);               // 0x00428DB0
    *reinterpret_cast<void **>(sb + 0x54) = nullptr;
    *reinterpret_cast<void **>(sb + 0x4C) = g_globalEC29DC; // 0x00EC29DC
    *reinterpret_cast<void **>(sb + 0x44) = nullptr;
    return self;
}
// basic_istringstream<char>::basic_istringstream() (LIKELY): constructs the
// istream base at +0 and the stringbuf at +0x10; the virtual base vptr ends as
// 0x009F6324 (RTTI: basic_istringstream<char>).
// @lift 00771F30
// @this esi   (esi = [ebp+8], the object is passed on the stack)
// @class basic_istringstream
// @branches 0
// @indirect 0
// @extra 0x00 (the vptr store uses the bare this register, no displacement)
basic_istringstream *basic_istringstream_ctor(basic_istringstream *self)
{
    self->vptr = g_vt_9F6328;                        // +0x00 = 0x009F6328 (vtable+4, no RTTI)
    self->iosVptr = g_vt_9447E4;                     // +0x58 basic_ios<char>
    char *sub = reinterpret_cast<char *>(self) + 0x10;
    basic_istream__vtable_init_00428530(self, sub);  // 0x00428530
    install_vbase_vptr(self, 0, g_vt_9F6324);        // 0x009F6324 basic_istringstream<char>
    basic_streambuf__vtable_init_00428CF0(sub);      // 0x00428CF0
    *reinterpret_cast<void **>(sub) = g_vt_9B3DFC;  // basic_stringbuf<char>
    *reinterpret_cast<std::int32_t *>(sub + 0x3C) = 0;
    *reinterpret_cast<std::int32_t *>(sub + 0x40) = 2;
    return self;
}
// basic_ofstream<char>::basic_ofstream(const char *, openmode) (LIKELY):
// builds the ostream base at +0 and the filebuf at +4, installs 0x00A10200
// (RTTI: basic_ofstream<char>) on the virtual base, then opens the file
// through 0x00428880 and raises the stream state on failure.
// @lift 00834C40
// @this ebx   (ebx = [ebp+8], the object is passed on the stack)
// @class basic_ofstream
// @branches 3
// @indirect 0
// @extra 0x00 (the vptr store uses the bare this register, no displacement)
basic_ofstream *basic_ofstream_ctor(basic_ofstream *self, void *loc, int mode)
{
    self->vptr = g_vt_A10204;                        // +0x00 = 0x00A10204 (vtable+4, no RTTI)
    self->iosVptr = g_vt_9447E4;                     // +0x60 basic_ios<char>
    install_vbase_vptr(self, 0, g_vt_9447DC);        // basic_ostream<char>
    void **vt = *reinterpret_cast<void ***>(self);
    char *sb = reinterpret_cast<char *>(self) + reinterpret_cast<std::ptrdiff_t>(vt[1]);
    stl_runtime_00429510(sb);                        // 0x00429510
    char *part = reinterpret_cast<char *>(self) + 4;
    *reinterpret_cast<void **>(sb + 0x38) = part;
    *reinterpret_cast<std::int32_t *>(sb + 0x3C) = 0;
    int res = stl_runtime_00428480(sb, 0x20);        // 0x00428480
    *reinterpret_cast<char *>(sb + 0x40) = static_cast<char>(res);
    if (*reinterpret_cast<void **>(sb + 0x38) == nullptr) {
        int state = *reinterpret_cast<int *>(sb + 0x0C) | 4;
        state |= 4;                                  // the lift ORs 4 twice
        failure__vtable_init_0042A240(sb, state, 0); // 0x0042A240
    }
    install_vbase_vptr(self, 0, g_vt_A10200);        // 0x00A10200 basic_ofstream<char>
    basic_streambuf__vtable_init_00428CF0(part);     // 0x00428CF0
    *reinterpret_cast<void **>(part) = g_vt_94486C; // basic_filebuf<char>
    *reinterpret_cast<char *>(part + 0x50) = 0;
    *reinterpret_cast<char *>(part + 0x49) = 0;
    helper_basic_filebuf_00428DB0(part);             // 0x00428DB0
    *reinterpret_cast<void **>(part + 0x54) = nullptr;
    *reinterpret_cast<void **>(part + 0x4C) = g_globalEC29DC; // 0x00EC29DC
    *reinterpret_cast<void **>(part + 0x44) = nullptr;
    if (stl_runtime_00428880(loc, mode | 2) == 0) {  // 0x00428880
        void **vt2 = *reinterpret_cast<void ***>(self);
        std::ptrdiff_t vb = reinterpret_cast<std::ptrdiff_t>(vt2[1]);
        char *ios = reinterpret_cast<char *>(self) + vb;
        int state = *reinterpret_cast<int *>(ios + 0x0C) | 2;
        if (*reinterpret_cast<void **>(ios + 0x38) == nullptr)
            state |= 4;
        failure__vtable_init_0042A240(ios, state, 0); // 0x0042A240
    }
    return self;
}
    }
}
