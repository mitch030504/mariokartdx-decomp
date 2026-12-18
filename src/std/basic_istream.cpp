#include "basic_istream.h"
namespace mkdx {
    namespace stdx {
// Virtual-base vptr install for std::basic_istream<char>.
// The vbtable pointer of the containing object sits at this-0x10; entry [1]
// is this virtual base's offset from it, so the istream vtable (0x0099F6E8)
// is stored at (vbtable + entry[1]) - the same arithmetic the lift performs.
// @lift 0042A390
// @this ecx
// @class basic_istream
// @branches 0
// @indirect 0
// @delegated 0xFFFFFFF0 (this-0x10: vbtable pointer of the containing object; negative offset, not a member)
void basic_istream_vtable_init(basic_istream *self)
{
    install_vbase_vptr(self, -0x10, g_vt_99F6E8);   // 0x0099F6E8
}
    }
}
