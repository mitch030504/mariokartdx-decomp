// ---------------------------------------------------------------------------
// clHudManager.cpp - HUD manager members of B19-ui, from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clHudManager.h"
namespace mkdx {
// 0x006A5D60 - releases the sub-object at +0xDF0 and resets the HUD mode
// field at +0x7C to 4. The release helper is 0x006AD120 (symbol map:
// clHudManager field setter for +0x128 - the name is narrow, the body here is
// a release of the +0xDF0 object).
// @lift 006A5D60
// @this esi   (esi = ecx at entry)
// @class clHudManager
// @branches 1
// @indirect 0
void clHudManager::ReleaseSubObject()
{
    if (fieldDF0 != nullptr) {                          // +0xDF0
        ReleaseHudSubObject(fieldDF0);                  // 0x006AD120
        field7C = 4;                                   // +0x7C
    }
}
// 0x006A3140 - name getter: if the size at +0x2C is zero, assigns the
// HudManager source-path literal at 0x009DA110 into the buffer at +0x1C;
// returns the heap pointer when the capacity at +0x30 is >= 0x10, else the
// inline buffer.
// @lift 006A3140
// @this edi   (edi = ecx at entry)
// @class clHudManager
// @branches 2
// @indirect 0
// @extra 0x1C (the buffer is addressed with lea)
const char *clHudManager::Name()
{
    if (nameSize == 0)                                 // +0x2C
        assign(nameBuffer,
               "f:\\workspace\\rom\\branches\\jpn\\update8\\source\\game\\hud\\HudManager.hpp");
    return nameCapacity >= 0x10                       // +0x30
        ? *reinterpret_cast<const char **>(nameBuffer)
        : reinterpret_cast<const char *>(nameBuffer);
}
// 0x006A4220 - MSVC scalar deleting destructor (slot 0, `ret 4`).
// @lift 006A4220
// @this esi   (esi = ecx at entry)
// @class clHudManager
// @branches 1
// @indirect 1
clHudManager *clHudManager::Release(bool deleteThis)
{
    this->~clHudManager();             // 0x006A4250
    if (deleteThis & 1) {
        --g_liveBlockCount;            // 0x00EAF02C
        ::operator delete(this);       // [0x00943480]
    }
    return this;
}
// 0x006A26D0 - calls slot 2 of each embedded widget, in offset order. The
// widgets are addressed in place (this + offset is the callee's `this`).
// @lift 006A26D0
// @this esi
// @class clHudManager
// @branches 0
// @indirect 6
void clHudManager::DestroyWidgets()
{
    reinterpret_cast<Releasable *>(widget18)->Slot2();   // +0x18
    reinterpret_cast<Releasable *>(widgetA8)->Slot2();   // +0xA8
    reinterpret_cast<Releasable *>(widget16C)->Slot2();  // +0x16C
    reinterpret_cast<Releasable *>(widget1FC)->Slot2();  // +0x1FC
    reinterpret_cast<Releasable *>(widget29C)->Slot2();  // +0x29C
    reinterpret_cast<Releasable *>(widget330)->Slot2();  // +0x330 (tail jump)
}
// 0x0077B7A0 - clamps the mode value at +0x8C: -1 and 0xF become 0.
// @lift 0077B7A0
// @this ecx
// @class clHudManager
// @branches 2
// @indirect 0
void clHudManager::ResetModeValue()
{
    if (field8C == -1 || field8C == 0xF)               // +0x8C
        field8C = 0;
}
}
