// ---------------------------------------------------------------------------
// Releasable.h - canonical model of a guest object released through vtable
// slot 0 (MSVC scalar deleting destructor).
//
// The same view was reconstructed independently in several family headers
// (ui_common.h, render/Common.h, race/race_common.h, game/input/common.h,
// core/Common.h, camera/Common.h, Common.h), each with a different subset of
// the slots.  This is their union; the guard keeps a TU that includes more
// than one of those headers valid.
// ---------------------------------------------------------------------------
#pragma once
class Releasable {
public:
    virtual void Release(bool deleting);   // slot 0 (scalar deleting dtor)
    virtual void Slot1();                  // slot 1
    virtual void Slot2();                  // slot 2
    virtual void Slot3();                  // slot 3
    virtual void Slot4();                  // slot 4
    virtual void CallSlot5(int arg, void *object); // slot 5
    virtual void Slot6();                  // slot 6
    virtual void Slot7();                  // slot 7
    virtual ~Releasable();
    virtual void Update();                     // slot 3  // recovered from batch variant
};
