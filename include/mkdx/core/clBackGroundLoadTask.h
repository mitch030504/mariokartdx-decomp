// ---------------------------------------------------------------------------
// clBackGroundLoadTask.h - background-load task (vtable 0x009FA4FC) and its
// reference-pair list helpers.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

// One (object, refcount block) pair of the lists copied by 0x0079A830.
class RefPair {
public:
    void *object;              // +0x00
    u32 *ref;                  // +0x04
};

// Background-load task. Only the destructor shape is reconstructed here.
class clBackGroundLoadTask {
public:
    void *Release(bool deleting);  // 0x007955D0 (vtable slot 0, object in ECX)
    void *vtable;                  // +0x00
};

// 0x00794D30 - returns the constant pointer 0x009FA2A4 (vtable slot 6).
void *GetBackgroundAssetName();

// 0x0079A830 - copies a range of (object, ref) pairs to `out`, retaining the
// new blocks and releasing the old ones. Destination in EAX, range begin in
// ECX, range end on the stack. Returns the advanced destination.
void **CopyRefRange(void **out, RefPair *begin, RefPair *end);

// 0x00795600 (group clTaskBase) - clTaskBase vtable init; the destructor
// chains into it.
void clTaskBase__vtable_init_00795600();

// 0x0079A890 - releases a range of (object, ref) pairs.
void ReleaseRefRange(RefPair *begin, RefPair *end);

// Source pair of 0x006C13E0: the object and its refcount block.
class RefSourcePair {
public:
    void *object;              // +0x00
    u32 *ref;                  // +0x04
};

// 0x006C13E0 - copies one (object, ref) pair out of the source, retaining the
// ref block twice, then releases the temporary. Source in ECX, out slot on the
// stack. Returns the out slot.
RefPair *AcquireRefPair(RefSourcePair *source, RefPair *out);

// 0x0060D900 - refcount release helper (repo symbol map:
// refcount_release_object).
void RefcountReleaseObject(void *pair);

} // namespace mkdx

namespace mkdx {

// Sub-object of the loaded object whose two fields are toggled.
class BgLoadSub {
public:
    u8 pad000[0x150];
    u8 flag150;                // +0x150
    u32 timer154;              // +0x154
};

// Virtual interface at BgLoadObject+0x58 (slot 2 is called).
class BgLoadVirtual {
public:
    void VCall2();             // call [vtable + 0x08]
    void *vtable;              // +0x00
};

// Loaded object inspected by the update loop.
class BgLoadObject {
public:
    u8 pad00[8];
    BgLoadSub *field08;        // +0x08
    u8 pad0C[0x4C];
    BgLoadVirtual field58;     // +0x58
    u8 pad5C[0x18];
    u8 flag74;                 // +0x74
    u8 flag75;                 // +0x75
};

// Background-load task fields used by 0x00794D40: the live pair range.
class clBackGroundLoadTaskFull : public clBackGroundLoadTask {
public:
    void Update();             // 0x00794D40 (this in ECX, one stack arg)
    u8 pad04[0x18];
    void *field1C;             // +0x1C  pair range begin
    void *field20;             // +0x20  pair range end
};

// 0x00402CD0 - loaded-object helper called before the block is freed.
void Sub402CD0(void *object);
// 0x00402DE0 - loaded-object start helper (byte +0x74 gate).
void Sub402DE0(void *object);
// 0x00884F90 - sets a scalar on the +0x08 sub-object.
void Sub884F90(void *object, float value);

} // namespace mkdx
