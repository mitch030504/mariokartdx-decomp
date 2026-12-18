#include "basic_ostringstream.h"
namespace mkdx {
    namespace stdx {
// Ostringstream-family initializer, variant A.  The vtable 0x009B232C goes
// into the virtual base; the stringbuf at this+4 gets vptr 0x009B22EC and is
// built by 0x004BBB80 / 0x0046BF00; 0x0099F6E8 is installed last; the tail
// subobject at this+0x50 gets 0x009447D4 and is destroyed by 0x008B2DDB.
// @lift 0046A4D0
// @this ecx
// @class basic_ostringstream
// @branches 0
// @indirect 0
void basic_ostringstream_vtable_init_0046A4D0(void *self)
{
    install_vbase_vptr(self, 0, g_vt_9B232C);              // 0x009B232C
    char *stringbuf = static_cast<char *>(self) + 0x04;
    *reinterpret_cast<void **>(stringbuf) = g_vt_9B22EC;   // 0x009B22EC
    basic_stringbuf_init(stringbuf);                       // 0x004BBB80
    basic_streambuf_vtable_init_b(stringbuf);              // 0x0046BF00
    install_vbase_vptr(self, 0, g_vt_9B2394);              // 0x009B2394
    char *tail = static_cast<char *>(self) + 0x50;
    *reinterpret_cast<void **>(tail) = g_vt_9447D4;        // 0x009447D4
    sub_8B2DDB(tail);                                      // 0x008B2DDB
}
// Ostringstream-family initializer, variant B: same shape as variant A with
// the vtable 0x009B5A9C, a stringbuf vptr of 0x009B3DFC, 0x0042A120 for the
// streambuf base and 0x009447DC installed in the virtual base before the tail.
// @lift 006041A0
// @this ecx
// @class basic_ostringstream
// @branches 0
// @indirect 0
void basic_ostringstream_vtable_init_006041A0(void *self)
{
    install_vbase_vptr(self, 0, g_vt_9B5A9C);              // 0x009B5A9C
    char *stringbuf = static_cast<char *>(self) + 0x04;
    *reinterpret_cast<void **>(stringbuf) = g_vt_9B3DFC;   // 0x009B3DFC
    basic_stringbuf_init(stringbuf);                       // 0x004BBB80
    basic_streambuf_vtable_init(stringbuf);                // 0x0042A120
    install_vbase_vptr(self, 0, g_vt_9447DC);              // 0x009447DC
    char *tail = static_cast<char *>(self) + 0x50;
    *reinterpret_cast<void **>(tail) = g_vt_9447D4;        // 0x009447D4
    sub_8B2DDB(tail);                                      // 0x008B2DDB
}
    }
}
