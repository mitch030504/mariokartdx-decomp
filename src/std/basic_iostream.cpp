#include "basic_iostream.h"
namespace mkdx {
    namespace stdx {
// Virtual-base vptr installs for std::basic_iostream<char>: first the
// iostream vtable, then the streambuf-containing base (this-8), finally the
// istream virtual base (this-0x18) which overwrites the first store.
// @lift 004BB2F0
// @this ecx
// @class basic_iostream
// @branches 0
// @indirect 0
// @delegated 0xFFFFFFE8,0xFFFFFFF8 (this-0x18 / this-8: vbtable pointers of the containing object; negative offsets, not members)
void basic_iostream_vtable_init(void *self)
{
    install_vbase_vptr(self, -0x18, g_vt_9B3DF0);   // 0x009B3DF0
    install_vbase_vptr(self, -0x08, g_vt_9447DC);   // 0x009447DC
    install_vbase_vptr(self, -0x18, g_vt_99F6E8);   // 0x0099F6E8
}
// Scalar deleting destructor of the iostream family.  `self` points 0x18 into
// the complete object; the vptrs are installed, the ostream tail is destroyed
// through 0x008B2DDB, and the complete object is freed when flag bit 0 is set.
// @lift 004BB9A0
// @this ecx   (ecx = complete object + 0x18)
// @class basic_iostream
// @branches 1
// @indirect 1
// @delegated 0xFFFFFFE8,0xFFFFFFF8 (this-0x18 / this-8: vbtable pointers of the containing object),0x4 (vbtable[1] read inside install_vbase_vptr)
void *basic_iostream_deleting_dtor(void *self, unsigned int flags)
{
    char *complete = complete_object(static_cast<char *>(self), 0x18);
    install_vbase_vptr(complete, -0x18, g_vt_9B3DF0);   // 0x009B3DF0
    install_vbase_vptr(self, -0x08, g_vt_9447DC);       // 0x009447DC
    install_vbase_vptr(self, -0x18, g_vt_99F6E8);       // 0x0099F6E8
    *reinterpret_cast<void **>(self) = g_vt_9447D4;     // 0x009447D4
    sub_8B2DDB(self);                                   // 0x008B2DDB
    if (flags & 1u) {
        --g_liveBlockCount;                            // 0x00EAF02C
        g_opDelete(complete);                          // [0x00943480]
    }
    return complete;
}
    }
}
