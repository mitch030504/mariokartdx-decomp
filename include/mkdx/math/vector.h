// ---------------------------------------------------------------------------
// vector.h - std::vector internals for the element types used by the guest
//
// Group vector (33 functions). Each instantiation is identified by its element
// size (0xC, 0x10, 0x18, 0x50, 0x58, 0xA8, 0x144 - the size the reallocation
// code multiplies by). The layout is the MSVC vector: three pointers.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>
#include "runtime_support.h"

namespace mkdx {

template <typename T>
struct Vector {
    T *begin;       // +0x00
    T *end;         // +0x04
    T *capEnd;      // +0x08

    uint32_t size() const { return static_cast<uint32_t>(end - begin); }
    uint32_t capacity() const { return static_cast<uint32_t>(capEnd - begin); }
};

// One wrapper per guest element size; Vector<ElemN> then counts elements.
struct Elem10 { uint8_t b[0x10]; };
struct Elem18 { uint8_t b[0x18]; };
struct Elem50 { uint8_t b[0x50]; };
struct Elem58 { uint8_t b[0x58]; };
struct ElemA8 { uint8_t b[0xA8]; };
struct Elem144 { uint8_t b[0x144]; };
using Vector10 = Vector<Elem10>;
using Vector18 = Vector<Elem18>;
using Vector50 = Vector<Elem50>;
using Vector58 = Vector<Elem58>;
using VectorA8 = Vector<ElemA8>;
using Vector144 = Vector<Elem144>;

// 12-byte element handled by the sort/merge family.
struct Record12 {
    uint32_t field00;   // +0x00
    uint32_t field04;   // +0x04
    uint32_t field08;   // +0x08
};

// 0x3C-byte element of the copy-construct helper 0x0047CA40.
struct Record3C {
    uint32_t dwords[8];  // +0x00..+0x20
    // MSVC string at +0x20 (see GuestString in runtime_support.h)
    uint8_t string20[0x18]; // +0x20
};

// Throws the guest std::length_error with the literal at 0x0099C72C.
[[noreturn]] void ThrowLengthError();          // 0x008B2BC6

void StringAssignRange4047D0(GuestString *self, const char *p, uint32_t n); // 0x004047D0
uint32_t GrowCapacity(uint32_t capacity, uint32_t wanted);

// Element helpers of the instantiated containers (VA in the comment).
void CopyRangeA8(void *dst, const void *first, const void *last); // 0x006A08E0
void DestroyRangeA8(void *first, void *last);                     // 0x006A0860
void CopyRange58(void *dst, const void *first, const void *last); // 0x00712600
void ElementDtor58(void *element);                                // 0x00712670
void CopyRange50(void *dst, const void *first, const void *last); // 0x007132A0
void ElementDtor50(void *element);                                // 0x00713310
void ElementDtor10(void *first, void *last);                      // 0x00835320
void BuildMatrixFromRecord(float *out16, const float *record);    // 0x008382F0
void TransformMatrix(void *matrix, const float *other);           // 0x00837340
void fn_00862510(uint32_t key);
void fn_008625C0(uint32_t dst, uint32_t key, void *a, void *b);
void fn_009431C4(uint32_t arg);                                   // IAT slot
void fn_00746C60(Vector144 *self, uint32_t capacity);
void fn_005F4BA0(void *dst, void *first, void *last);
void fn_008A9640(void *element);
void fn_00835810(Vector10 *self, void *pos, void *first, void *last);
void fn_0083574C();
void fn_007A27E0(void *address);
void fn_00860C00(void *element);
void *AllocatorAllocate18(uint32_t count);     // 0x008665C0  vector<0x18> alloc
void *AllocatorAllocateA8(uint32_t count);     // 0x006A05B0
void *AllocatorAllocate58(uint32_t count);     // 0x007125A0
void *AllocatorAllocate50(uint32_t count);     // 0x007131D0
void *AllocatorAllocate10(uint32_t count);     // 0x006A06E0
void *AllocatorAllocate144(uint32_t count);    // 0x00414A10
void CopyRange18(void *dst, const void *first, const void *last);   // 0x00705040
void MoveRange18(void *dst, const void *first, const void *last);   // 0x00705080

// ---------------------------------------------------------------------------
// Functions of this group (VA -> symbol in MAPPING.tsv)
// ---------------------------------------------------------------------------
void DestroyRange144(void *first, void *last);                     // 0x004147C0
void CopyConstructRange3C(Record3C *dst, const Record3C *first, const Record3C *last); // 0x0047CA40
Vector18 *Vector18Assign(Vector18 *self, const Vector18 *other); // 0x00704EB0
bool Vector18Reserve(Vector18 *self, uint32_t count);           // 0x00705000
void VectorA8Grow(VectorA8 *self);                              // 0x00706930
void VectorA8Realloc(VectorA8 *self, uint32_t newCapacity);     // 0x007069A0
void Vector58Grow(Vector58 *self);                              // 0x00712420
void Vector58Realloc(Vector58 *self, uint32_t newCapacity);     // 0x00712490
void DestroyRange58(void *first, void *last);                       // 0x00712730
void Vector50Grow(Vector50 *self);                              // 0x00713000
void Vector50Realloc(Vector50 *self, uint32_t newCapacity);     // 0x007130C0
void DestroyRange50(void *first, void *last);                       // 0x007133C0
bool CompareRecord12(const Record12 *a, const Record12 *b);         // 0x007BF710
void Vector12SortRange(Record12 *first, Record12 *last, uint32_t depth, Record12 *buf); // 0x007C0DE0
void Vector12Merge(Record12 *first, Record12 *mid, Record12 *last, Record12 *buf);      // 0x007C0F00
void Vector12InsertN(Record12 *pos, Record12 *last);               // 0x007C1300
void Vector12InsertOne(Record12 *pos, const Record12 *value);      // 0x007C13A0
void Vector12MoveBackward(Record12 *first, Record12 *last);         // 0x007C14A0
void Vector12AssignRange(Record12 *dst, Record12 *first, Record12 *last); // 0x007C1530
void Vector12MoveElement(Record12 *dst, Record12 *first, Record12 *last); // 0x007C1620
void Vector12EraseShift(Record12 *pos, Record12 *last, uint32_t count); // 0x007C16C0
void Vector12LowerBoundMerge(Record12 *first, uint32_t n, Record12 *value, Record12 *buf); // 0x007C1760
void Vector16ReserveCheck(Vector10 *self, uint32_t requested); // 0x00834E70
void Vector16Realloc(Vector10 *self, uint32_t count);           // 0x00834ED0
void Vector16CopyRange(void *dst, void *first, void *last);         // 0x00835480
void Vector16ReserveRange(Vector10 *self, void *pos, void *first, void *last); // 0x008355A0
void RenderObjectArrayGrow(void *self, uint32_t elementIndex, void *source, uint32_t count); // 0x00860DF0
void Vector144Reserve(Vector144 *self);                          // 0x008A8DD0
void Vector144ReserveN(Vector144 *self);                         // 0x008A9420
void Vector144Realloc(Vector144 *self, uint32_t count);          // 0x008A9490
void Vector144DestroyRange(void *first, void *last);                // 0x008A96F0

} // namespace mkdx
