#pragma once
// ---------------------------------------------------------------------------
// std_common.h - shared facsimile of the MSVC (Dinkumware) STL types the guest
// instantiates in the std family.
//
// Everything here is reconstructed from the lifted bodies under
// decomp-batches/B04-std/lift/ (target MK_AGP3_FINAL.exe
// v1.18.16).  Offsets are guest byte offsets.  Names are CONFIRMED only where
// the lift or a vtable/string shows them; otherwise the comment says LIKELY /
// inferred.
// ---------------------------------------------------------------------------
#include <cstddef>
#include <cstdint>
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Guest globals shared by the STL code in this batch.
// ---------------------------------------------------------------------------
// Object count of the STL heap: decremented by deleting destructors and
// incremented by allocations (0x00EAF02C in the std code; the game heap keeps
// a different counter at 0x00EC3740).
extern int32_t g_liveBlockCount;             // 0x00EAF02C
// operator delete entry used by the deleting destructors (call [0x00943480]).
extern void (*g_opDelete)(void *);            // 0x00943480
// 0x008B2DDB - helper invoked on stream tail subobjects while they are
// constructed/destroyed.  The symbol map calls it helper_clFileSaveSystem,
// which every use site contradicts; its role is not established.
extern void sub_8B2DDB(void *object);
// 0x004BBB80, 0x0042A120, 0x0046BF00, 0x004279E0 - stream sub-object
// initializers called by the iostream constructors/destructors.
extern void basic_stringbuf_init(void *self);        // 0x004BBB80
extern void basic_streambuf_vtable_init(void *self);  // 0x0042A120
extern void basic_streambuf_vtable_init_b(void *self); // 0x0046BF00
extern void basic_filebuf_vtable_init(void *self);   // 0x004279E0
// ---------------------------------------------------------------------------
// Vtable addresses installed by the iostream constructors/destructors.
// The symbol is g_vt_<address>; the role comment is what the use sites show.
// ---------------------------------------------------------------------------
extern void *const g_vt_9447D4;               // 0x009447D4  stream base vtable
extern void *const g_vt_9447DC;               // 0x009447DC  stream base vtable
extern void *const g_vt_99F6E8;               // 0x0099F6E8  basic_istream<char>
extern void *const g_vt_9B22EC;               // 0x009B22EC
extern void *const g_vt_9B232C;               // 0x009B232C
extern void *const g_vt_9B2394;               // 0x009B2394
extern void *const g_vt_9B3DF0;               // 0x009B3DF0
extern void *const g_vt_9B3DFC;               // 0x009B3DFC
extern void *const g_vt_9B5A9C;               // 0x009B5A9C
extern void *const g_vt_9F6324;               // 0x009F6324
extern void *const g_vt_A10200;               // 0x00A10200
// Two static words copied into freshly created stream subobjects
// (0x00944678/0x0094467C); their role is not established.
extern void *const g_streamWordA;             // 0x00944678
extern void *const g_streamWordB;             // 0x0094467C
// 0x008C6E50 - block move helper used by the streambuf/string code.
extern void memcpy_wide(void *dst, const void *src, std::size_t bytes);
// Global operators of the guest's STL heap.
extern void *operator_new(std::size_t size);   // 0x00830CA0
extern void operator_delete(void *ptr);        // 0x00830D00
// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------
// Virtual-base vptr install, the shape shared by the stream initializers:
//
//     vbtable     = *(void***)((char*)self + vbtableField)
//     vbaseOffset = (ptrdiff_t)vbtable[1]
//     *(void**)((char*)self + vbaseOffset + vbtableField) = vtable
//
// vbtableField is negative when the vbtable pointer sits before the subobject
// (e.g. -0x10 for the istream/ostream virtual base of the stream classes).
inline void install_vbase_vptr(void *self, std::ptrdiff_t vbtableField, void *vtable)
{
    void **vbtable = *reinterpret_cast<void ***>(static_cast<char *>(self) + vbtableField);
    std::ptrdiff_t vbaseOffset = reinterpret_cast<std::ptrdiff_t>(vbtable[1]);
    *reinterpret_cast<void **>(static_cast<char *>(self) + vbaseOffset + vbtableField) = vtable;
}
// The complete object starts before this subobject pointer; the initializers
// of a secondary base use `this` shifted back by a constant.
inline char *complete_object(char *subobject, std::ptrdiff_t subobjectOffset)
{
    return subobject - subobjectOffset;
}
extern void *const g_vt_9447E4;               // 0x009447E4  basic_ios<char>
extern void *const g_vt_94486C;               // 0x0094486C  basic_filebuf<char>
extern void *const g_vt_99F674;               // 0x0099F674  basic_ifstream<char>
extern void *const g_vt_99F678;               // 0x0099F678  vtable+4 constant (no RTTI at this address)
extern void *const g_vt_9B2330;               // 0x009B2330  vtable+4 constant (no RTTI at this address)
extern void *const g_vt_9B234C;               // 0x009B234C  basic_ios<wchar_t>
extern void *const g_vt_9B3E3C;               // 0x009B3E3C  basic_stringstream<char>
extern void *const g_vt_9B3E40;               // 0x009B3E40  vtable+4 constant (no RTTI at this address)
extern void *const g_vt_9F6328;               // 0x009F6328  vtable+4 constant (no RTTI at this address)
extern void *const g_vt_A10204;               // 0x00A10204  vtable+4 constant (no RTTI at this address)
// 0x00EC29DC - a pointer-sized global stored into the filebuf member at +0x4C
// by the ifstream/ofstream constructors.  Its role is not established.
extern void *g_globalEC29DC;                  // 0x00EC29DC
    }
}
