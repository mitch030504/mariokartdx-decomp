#pragma once
#include "std_common.h"
#include "basic_streambuf.h"
namespace mkdx {
    namespace stdx {
// Partial facsimiles of the stream classes whose constructors this group
// contains (class names are the guest's own RTTI names).  Only the members
// written directly on the `this` register are declared; deeper subobjects are
// reached through raw pointers in the bodies.  vptr offsets are guest bytes.
struct basic_ostringstream_w {      // std::basic_ostringstream<wchar_t>
    void *vptr;                     // +0x00
    void *iosVptr;                  // +0x50  basic_ios<wchar_t> vptr
};
struct basic_ifstream {             // std::basic_ifstream<char>
    void *vptr;                     // +0x00
    void *iosVptr;                  // +0x68  basic_ios<char> vptr
};
struct basic_stringstream {         // std::basic_stringstream<char>
    void *vptr;                     // +0x00
    void *field10;                  // +0x10  vbtable pointer of the ostream part
    void *iosVptr;                  // +0x60  basic_ios<char> vptr
};
struct basic_ostringstream {        // std::basic_ostringstream<char>
    void *vptr;                     // +0x00
    void *iosVptr;                  // +0x50  basic_ios<char> vptr
};
// Object built by 0x00604B50: primary construction vtable 0x009B3E40
// (= basic_stringstream<char> vtable 0x009B3E3C + 4, LIKELY) and basic_ios at
// +8.  Not a full facsimile, just the two vptr slots the body writes.
struct stream_604B50 {
    void *vptr;                     // +0x00
    void *iosVptr;                  // +0x08
};
struct basic_istringstream {        // std::basic_istringstream<char>
    void *vptr;                     // +0x00
    void *iosVptr;                  // +0x58  basic_ios<char> vptr
};
struct basic_ofstream {             // std::basic_ofstream<char>
    void *vptr;                     // +0x00
    void *iosVptr;                  // +0x60  basic_ios<char> vptr
};
// Out-of-batch helpers.  Names are the parent symbol table's names; the
// signatures are the register/stack usage each call site shows.
extern void basic_ostream_ctor(void *self, void *sub);                  // 0x0046AD00
extern void basic_istream__vtable_init_00428530(void *self, void *sub); // 0x00428530
extern void basic_streambuf__vtable_init_00428CF0(void *self);          // 0x00428CF0
extern void helper_basic_filebuf_00428DB0(void *self);                  // 0x00428DB0
extern void stl_runtime_00429510(void *self);                           // 0x00429510
extern int stl_runtime_00428480(void *self, int n);                     // 0x00428480
extern int stl_runtime_00428880(void *loc, int mode);                   // 0x00428880
extern void failure__vtable_init_0042A240(void *self, int state, int arg); // 0x0042A240
extern void std_addstd_008B2D86(void *ptr);                             // 0x008B2D86
// This group (stream-class constructors; the parent partition filed them
// under basic_ios because they all touch a basic_ios subobject).
basic_ostringstream_w *basic_ostringstream_wchar_ctor(basic_ostringstream_w *self);  // 0x0046A5D0
basic_ifstream *basic_ifstream_ctor_open(basic_ifstream *self, void *loc, int mode); // 0x004B8CE0
basic_stringstream *basic_stringstream_ctor(basic_stringstream *self);              // 0x004BB190
basic_ostringstream *basic_ostringstream_ctor(basic_ostringstream *self);           // 0x006049F0
stream_604B50 *stream_ctor_604B50(stream_604B50 *self, void *arg08, int arg0C, int arg10); // 0x00604B50
basic_ifstream *basic_ifstream_ctor_default(basic_ifstream *self);                  // 0x0061F820
basic_istringstream *basic_istringstream_ctor(basic_istringstream *self);           // 0x00771F30
basic_ofstream *basic_ofstream_ctor(basic_ofstream *self, void *loc, int mode);     // 0x00834C40
    }
}
