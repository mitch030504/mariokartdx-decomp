// pimpl.cpp - see include/mkdx/core/pimpl.h.
#include "mkdx/core/pimpl.h"
#include "mkdx/core/thread.h"   // IatCloseHandle
namespace mkdx {
// 0x00820660 - returns the descriptor at 0x00A0F7AC.
// @lift 00820660
// @this none
// @branches 0
// @indirect 0
void *GetPimplDescriptorA()
{
    return (void *)0x00A0F7AC;
}
// 0x00821560 - returns the descriptor at 0x00A0F7EC.
// @lift 00821560
// @this none
// @branches 0
// @indirect 0
void *GetPimplDescriptorB()
{
    return (void *)0x00A0F7EC;
}
// 0x00820700 - deleting destructor: runs the vtable init, then frees the
// object when the deleting flag is set. Returns the object.
// @lift 00820700
// @this ecx
// @class PimplObjectA
// @branches 1
// @indirect 1
void *PimplObjectA::Release(bool deleting)
{
    PimplVtableInitA();                // 0x00820730
    if ((deleting & 1) != 0) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// 0x00821600 - deleting destructor: runs the vtable init, then frees the
// object when the deleting flag is set. Returns the object.
// @lift 00821600
// @this ecx
// @class PimplObjectB
// @branches 1
// @indirect 1
void *PimplObjectB::Release(bool deleting)
{
    PimplVtableInitB();                // 0x00821630
    if ((deleting & 1) != 0) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// 0x00607B20 - deleting destructor: installs the 0x009BA930 vtable, closes
// the handle at +0x4C through the IAT, installs the inner +0x48 vtable,
// destroys the lock, then frees the object when the deleting flag is set.
// @lift 00607B20
// @this esi   (esi = ecx at entry)
// @class PimplObjectC
// @branches 1
// @indirect 2
// @extra 0x00 (the vtable store is `[esi] = ...`, with no explicit +0 offset)
void *PimplObjectC::Release(bool deleting)
{
    vtable = (void *)0x009BA930;        // +0x00
    void *handle = handle4C;            // +0x4C
    innerVtable48 = (void *)0x00A111E8; // +0x48
    IatCloseHandle(handle);            // [0x009431A4]
    DestroyLock();                     // 0x00853550
    if ((deleting & 1) != 0) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// 0x005F53E0 - deleting destructor: installs the 0x009B4EBC vtable, closes
// the handle at +0x690 through the IAT, installs the inner +0x68C vtable,
// destroys the lock, then frees the object when the deleting flag is set.
// @lift 005F53E0
// @this esi   (esi = ecx at entry)
// @class PimplObjectD
// @branches 1
// @indirect 2
// @extra 0x00 (the vtable store is `[esi] = ...`, with no explicit +0 offset)
void *PimplObjectD::Release(bool deleting)
{
    vtable = (void *)0x009B4EBC;         // +0x00
    void *handle = handle690;           // +0x690
    innerVtable68C = (void *)0x00A111E8; // +0x68C
    IatCloseHandle(handle);             // [0x009431A4]
    DestroyLock();                      // 0x00853550
    if ((deleting & 1) != 0) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
}
