#include "basic_istringstream.h"
namespace mkdx {
    namespace stdx {
// Initializer of the istringstream family.  The vtable 0x009F6324 is installed
// in the virtual base, then the stringbuf at this+0x10 is built (vptr
// 0x009B3DFC, 0x004BBB80 for its string member, 0x0042A120 for the streambuf
// base), the istream vtable (0x0099F6E8) is installed last, and the tail
// subobject at this+0x58 gets 0x009447D4 before 0x008B2DDB runs on it.
// @lift 0076F900
// @this ecx
// @class basic_istringstream
// @branches 0
// @indirect 0
void basic_istringstream_vtable_init(void *self)
{
    install_vbase_vptr(self, 0, g_vt_9F6324);              // 0x009F6324
    char *stringbuf = static_cast<char *>(self) + 0x10;
    *reinterpret_cast<void **>(stringbuf) = g_vt_9B3DFC;   // 0x009B3DFC
    basic_stringbuf_init(stringbuf);                       // 0x004BBB80
    basic_streambuf_vtable_init(stringbuf);                // 0x0042A120
    install_vbase_vptr(self, 0, g_vt_99F6E8);              // 0x0099F6E8
    char *tail = static_cast<char *>(self) + 0x58;
    *reinterpret_cast<void **>(tail) = g_vt_9447D4;        // 0x009447D4
    sub_8B2DDB(tail);                                      // 0x008B2DDB
}
    }
}
