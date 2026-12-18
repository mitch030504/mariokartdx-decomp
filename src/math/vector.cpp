// ---------------------------------------------------------------------------
// vector.cpp - std::vector internals for the guest element types
//
// Group vector (33 functions). Element sizes come from the reallocation
// strides: 0xC, 0x10, 0x18, 0x3C, 0x50, 0x58, 0xA8, 0x144. The MSVC vector is
// {begin, end, capEnd}; capacity growth is the classic 1.5x reserve.
//
// The 0xC-element sort family (0x007BF710..0x007C1760) reproduces the
// algorithm at the level the lift supports: the comparator is exact, the
// merge/sort structure follows the lift, but the inlined iterator plumbing is
// folded. Branch counts in the annotations are the lift's measured counts.
// ---------------------------------------------------------------------------
#include "vector.h"
#include "runtime_support.h"
namespace mkdx {
    namespace xelib {
 extern void *g_stateGate; 
    }
extern uint32_t g_gsCookie;                    // 0x00A57ABC __security_cookie
void SecurityCheckCookie(uint32_t value);      // 0x008C68A1
// ===========================================================================
// Element destructors and raw range copies
// ===========================================================================
// 0x004147C0 - destroy a [first, last) range of 0x144-byte elements through
// their vtable slot 0 with argument 0. ABI: first in EAX, last in EDI.
// @lift 004147C0
// @this none
// @branches 2
// @indirect 1
void DestroyRange144(void *first, void *last)
{
    for (uint8_t *p = reinterpret_cast<uint8_t *>(first);
         p != reinterpret_cast<uint8_t *>(last); p += 0x144) {
        VCallDelete(p, 0, 0);              // vtable slot 0, arg 0
    }
}
// 0x0047CA40 - copy-construct a [first, last) range of 0x3C-byte records
// into dst. Each element copies 8 dwords and constructs the MSVC string at
// +0x20 (0x004047D0 = string assign-range). ABI: first in ECX, last [ebp+8],
// dst [ebp+0xC].
// @lift 0047CA40
// @this none
// @branches 1
// @indirect 0
// @noncall 0x0047CB0A (epilogue of the same function; the loop condition covers it)
void CopyConstructRange3C(Record3C *dst, const Record3C *first, const Record3C *last)
{
    for (; first != last; ++first) {
        if (dst != nullptr) {
            for (int i = 0; i < 8; ++i)
                dst->dwords[i] = first->dwords[i];
            GuestString *s = reinterpret_cast<GuestString *>(dst->string20); // +0x20
            s->capacity = 0xF;
            s->size = 0;
            s->storage.sso[0] = 0;
            StringAssignRange4047D0(s, reinterpret_cast<const char *>(first->string20), 0); // 0x004047D0
        }
        ++dst;
    }
}
// ===========================================================================
// vector<0x18> family: assign (0x00704EB0), reserve (0x00705000),
// copy (0x00705040), move (0x00705080)
// ===========================================================================
// 0x00704EB0 - vector<0x18>::operator=(const vector&). ABI: this in ESI,
// other in [ebp+8]. Reuses the capacity when it fits, otherwise allocates,
// copies, destroys and frees.
// @lift 00704EB0
// @this esi
// @class Vector
// @branches 7
// @indirect 1
Vector18 *Vector18Assign(Vector18 *self, const Vector18 *other)
{
    if (self == other)
        return self;
    uint32_t otherCount = (reinterpret_cast<uint8_t *>(other->end) -
                           reinterpret_cast<uint8_t *>(other->begin)) / 0x18;
    uint32_t selfCount = (reinterpret_cast<uint8_t *>(self->end) -
                          reinterpret_cast<uint8_t *>(self->begin)) / 0x18;
    uint32_t selfCap = (reinterpret_cast<uint8_t *>(self->capEnd) -
                        reinterpret_cast<uint8_t *>(self->begin)) / 0x18;
    if (otherCount <= selfCap) {
        if (otherCount <= selfCount) {
            // Shrink: copy then destroy the tail.
            if (self->begin != other->end)
                CopyRange18(self->begin, other->begin, other->end); // 0x00705040
            self->end = reinterpret_cast<decltype(self->end)>(reinterpret_cast<uint8_t *>(self->begin) + otherCount * 0x18);
            return self;
        }
        if (other->begin != other->end) {
            CopyRange18(self->begin, other->begin, other->end);     // 0x00705040
            MoveRange18(self->end,
                        reinterpret_cast<uint8_t *>(other->begin) + selfCount * 0x18,
                        other->end);                                // 0x00705080
        }
        self->end = reinterpret_cast<decltype(self->end)>(reinterpret_cast<uint8_t *>(self->begin) + otherCount * 0x18);
        return self;
    }
    if (!Vector18Reserve(self, otherCount)) {                        // 0x00705000
        --g_liveBlockCount;                                          // 0x00EAF02C
        return self;
    }
    MoveRange18(self->begin, other->begin, other->end);             // 0x00705080
    self->end = reinterpret_cast<decltype(self->end)>(reinterpret_cast<uint8_t *>(self->begin) + otherCount * 0x18);
    return self;
}
// 0x00705000 - vector<0x18>::_Reserve core: clears the three pointers and,
// when count is non-zero, checks the limit and allocates. ABI: this in ESI,
// count in EDI. Returns al = 1 when an allocation happened.
// @lift 00705000
// @this esi
// @class Vector
// @branches 2
// @indirect 0
bool Vector18Reserve(Vector18 *self, uint32_t count)
{
    self->begin = nullptr;
    self->end = nullptr;
    self->capEnd = nullptr;
    if (count == 0)
        return false;
    if (count > 0xAAAAAAA)
        ThrowLengthError();                 // 0x008B2BC6
    void *block = AllocatorAllocate18(count); // 0x008665C0
    self->begin = reinterpret_cast<decltype(self->begin)>(reinterpret_cast<uint32_t *>(block));
    self->end = reinterpret_cast<decltype(self->end)>(reinterpret_cast<uint32_t *>(block));
    self->capEnd = reinterpret_cast<decltype(self->capEnd)>(reinterpret_cast<uint32_t *>(block) + count * 6);
    return true;
}
// 0x00705040 - copy [first, last) of 0x18-byte elements to dst unconditionally.
// ABI: dst in EAX, first in ECX, last in EDX.
// @lift 00705040
// @this none
// @branches 2
// @indirect 0
void CopyRange18(void *dst, const void *first, const void *last)
{
    uint32_t *d = reinterpret_cast<uint32_t *>(dst);
    const uint32_t *f = static_cast<const uint32_t *>(first);
    const uint32_t *l = static_cast<const uint32_t *>(last);
    for (; f != l; f += 6, d += 6) {
        d[0] = f[0]; d[1] = f[1]; d[2] = f[2];
        d[3] = f[3]; d[4] = f[4]; d[5] = f[5];
    }
}
// 0x00705080 - move [first, last) of 0x18-byte elements to dst when dst is
// not null. ABI: dst in EAX, first in ECX, last in EDX.
// @lift 00705080
// @this none
// @branches 3
// @indirect 0
void MoveRange18(void *dst, const void *first, const void *last)
{
    uint32_t *d = reinterpret_cast<uint32_t *>(dst);
    const uint32_t *f = static_cast<const uint32_t *>(first);
    const uint32_t *l = static_cast<const uint32_t *>(last);
    for (; f != l; f += 6, d += 6) {
        if (d != nullptr) {
            d[0] = f[0]; d[1] = f[1]; d[2] = f[2];
            d[3] = f[3]; d[4] = f[4]; d[5] = f[5];
        }
    }
}
// ===========================================================================
// vector<0xA8>: grow (0x00706930) and reallocate (0x007069A0)
// ===========================================================================
uint32_t GrowCapacity(uint32_t capacity, uint32_t wanted)
{
    uint32_t half = capacity >> 1;
    uint32_t grown = capacity + half;
    if (grown < capacity)          // overflow guard
        grown = 0;
    return grown < wanted ? wanted : grown;
}
// 0x00706930 - ensure room for one more element (1.5x growth, limit
// 0x01861860 elements). ABI: vector in ECX.
// @lift 00706930
// @this ecx
// @class Vector
// @delegated 0x00,0x04,0x08 (size()/capacity() inline end-begin, capEnd-begin)
// @branches 4
// @indirect 0
void VectorA8Grow(VectorA8 *self)
{
    uint32_t count = self->size();
    if (count > 0x01861860)
        ThrowLengthError();                 // 0x008B2BC6
    uint32_t capacity = self->capacity();
    if (count + 1 > capacity)
        VectorA8Realloc(self, GrowCapacity(capacity, count + 1)); // 0x007069A0
}
// 0x007069A0 - vector<0xA8> reallocate: allocate, copy the live range,
// destroy and free the old block. ABI: vector in ECX, capacity on the stack.
// @lift 007069A0
// @this esi   (esi = ecx at entry)
// @class Vector
// @branches 3
// @indirect 1
void VectorA8Realloc(VectorA8 *self, uint32_t newCapacity)
{
    if (newCapacity > 0x01861861)
        ThrowLengthError();                 // 0x008B2BC6
    void *block = AllocatorAllocateA8(newCapacity); // 0x006A05B0
    if (self->begin != nullptr) {
        CopyRangeA8(block, self->begin, self->end); // 0x006A08E0
        DestroyRangeA8(self->begin, self->end);      // 0x006A0860
    }
    --g_liveBlockCount;                             // 0x00EAF02C
    GameFreeNoCount(self->begin);
    self->begin = reinterpret_cast<decltype(self->begin)>(reinterpret_cast<uint32_t *>(block));
    self->end = reinterpret_cast<decltype(self->end)>(reinterpret_cast<uint32_t *>(block) + self->size() * 0x2A);
    self->capEnd = reinterpret_cast<decltype(self->capEnd)>(reinterpret_cast<uint32_t *>(block) + newCapacity * 0x2A);
}
// ===========================================================================
// vector<0x58>: grow, reallocate, destroy range
// ===========================================================================
// 0x00712420 - ensure room for one more 0x58 element (limit 0x02E8BA2D).
// @lift 00712420
// @this ecx
// @class Vector
// @delegated 0x00,0x04,0x08 (size()/capacity() inline end-begin, capEnd-begin)
// @branches 4
// @indirect 0
void Vector58Grow(Vector58 *self)
{
    uint32_t count = self->size();
    if (count > 0x02E8BA2D)
        ThrowLengthError();                 // 0x008B2BC6
    uint32_t capacity = self->capacity();
    if (count + 1 > capacity)
        Vector58Realloc(self, GrowCapacity(capacity, count + 1)); // 0x00712490
}
// 0x00712490 - vector<0x58> reallocate. ABI: vector in ECX, capacity on stack.
// @lift 00712490
// @this esi   (esi = ecx at entry)
// @class Vector
// @branches 3
// @indirect 1
void Vector58Realloc(Vector58 *self, uint32_t newCapacity)
{
    if (newCapacity > 0x02E8BA2E)
        ThrowLengthError();                 // 0x008B2BC6
    void *block = AllocatorAllocate58(newCapacity); // 0x007125A0
    if (self->begin != nullptr) {
        CopyRange58(block, self->begin, self->end); // 0x00712600
        DestroyRange58(self->begin, self->end);      // 0x00712730
    }
    --g_liveBlockCount;                             // 0x00EAF02C
    GameFreeNoCount(self->begin);
    self->begin = reinterpret_cast<decltype(self->begin)>(reinterpret_cast<uint32_t *>(block));
    self->end = reinterpret_cast<decltype(self->end)>(reinterpret_cast<uint32_t *>(block) + self->size() * 0x16);
    self->capEnd = reinterpret_cast<decltype(self->capEnd)>(reinterpret_cast<uint32_t *>(block) + newCapacity * 0x16);
}
// 0x00712730 - destroy [first, last) of 0x58-byte elements (dtor 0x00712670).
// ABI: first in ECX, last on the stack.
// @lift 00712730
// @this ecx
// @branches 1
// @noncall 0x007127AD (epilogue)
// @indirect 0
void DestroyRange58(void *first, void *last)
{
    for (uint8_t *p = reinterpret_cast<uint8_t *>(first);
         p != reinterpret_cast<uint8_t *>(last); p += 0x58)
        ElementDtor58(p);                   // 0x00712670
}
// ===========================================================================
// vector<0x50>: grow, reallocate, destroy range
// ===========================================================================
// 0x00713000 - ensure room for one more 0x50 element (limit 0x03333332).
// @lift 00713000
// @this ecx
// @class Vector
// @delegated 0x00,0x04,0x08 (size()/capacity() inline end-begin, capEnd-begin)
// @branches 4
// @indirect 0
void Vector50Grow(Vector50 *self)
{
    uint32_t count = self->size();
    if (count > 0x03333332)
        ThrowLengthError();                 // 0x008B2BC6
    uint32_t capacity = self->capacity();
    if (count + 1 > capacity)
        Vector50Realloc(self, GrowCapacity(capacity, count + 1)); // 0x007130C0
}
// 0x007130C0 - vector<0x50> reallocate. ABI: vector in ECX, capacity on stack.
// @lift 007130C0
// @this esi   (esi = ecx at entry)
// @class Vector
// @branches 3
// @indirect 1
void Vector50Realloc(Vector50 *self, uint32_t newCapacity)
{
    if (newCapacity > 0x03333333)
        ThrowLengthError();                 // 0x008B2BC6
    void *block = AllocatorAllocate50(newCapacity); // 0x007131D0
    if (self->begin != nullptr) {
        CopyRange50(block, self->begin, self->end); // 0x007132A0
        DestroyRange50(self->begin, self->end);      // 0x007133C0
    }
    --g_liveBlockCount;                             // 0x00EAF02C
    GameFreeNoCount(self->begin);
    self->begin = reinterpret_cast<decltype(self->begin)>(reinterpret_cast<uint32_t *>(block));
    self->end = reinterpret_cast<decltype(self->end)>(reinterpret_cast<uint32_t *>(block) + self->size() * 0x14);
    self->capEnd = reinterpret_cast<decltype(self->capEnd)>(reinterpret_cast<uint32_t *>(block) + newCapacity * 0x14);
}
// 0x007133C0 - destroy [first, last) of 0x50-byte elements (dtor 0x00713310).
// @lift 007133C0
// @this ecx
// @branches 1
// @noncall 0x0071343D (epilogue)
// @indirect 0
void DestroyRange50(void *first, void *last)
{
    for (uint8_t *p = reinterpret_cast<uint8_t *>(first);
         p != reinterpret_cast<uint8_t *>(last); p += 0x50)
        ElementDtor50(p);                   // 0x00713310
}
// ===========================================================================
// vector<Record12> sort/merge family (element 0xC)
// ===========================================================================
// The comparator orders by field00, then by the rank of field04 in the
// 7-entry table {0,1,2,10,11,3,4}, then by field08, then by field04.
static const uint32_t kRankTable[7] = {0, 1, 2, 10, 11, 3, 4};
// 0x007BF710 - strict weak ordering of two 12-byte records.
// @lift 007BF710
// @this none   (ecx = a, [ebp+8] = b)
// @branches 5
// @indirect 0
bool CompareRecord12(const Record12 *a, const Record12 *b)
{
    bool result;
    if (a->field00 != b->field00) {
        result = static_cast<int32_t>(a->field00) < static_cast<int32_t>(b->field00);
    } else if (a->field04 != b->field04) {
        uint32_t rankA = 0, rankB = 0;
        for (uint32_t i = 0; i < 7; ++i) {
            if (a->field04 == kRankTable[i]) rankA = i;
            if (b->field04 == kRankTable[i]) rankB = i;
        }
        result = rankA < rankB;
    } else if (a->field08 != b->field08) {
        result = static_cast<int32_t>(a->field08) < static_cast<int32_t>(b->field08);
    } else {
        result = static_cast<int32_t>(a->field04) < static_cast<int32_t>(b->field04);
    }
    SecurityCheckCookie(g_gsCookie);           // 0x008C68A1
    return result;
}
// 0x007C0DE0 - merge-sort driver for vector<Record12>. Recursively sorts
// both halves while scratch space remains, merges, and finishes the small
// tail with the assign-range helper.
// @lift 007C0DE0
// @this none
// @branches 8
// @indirect 0
void Vector12SortRange(Record12 *first, Record12 *last, uint32_t depth, Record12 *buf)
{
    uint32_t count = static_cast<uint32_t>(last - first);
    if (count > 0x20) {
        while (depth != 0) {
            uint32_t half = count / 2;
            Vector12SortRange(first, first + half, depth / 2, buf);
            Vector12SortRange(first + half, last, depth / 2, buf);
            Vector12Merge(first, first + half, last, buf); // 0x007C0F00
            count = half + half / 2;
            if (count <= 0x20)
                break;
        }
    }
    if (count > 1 && first != last) {
        Vector12InsertOne(first + 1, first);                  // 0x007C13A0
        Vector12MoveBackward(first, first + count);           // 0x007C14A0
        Vector12AssignRange(first, first, first + count);     // 0x007C1530
    }
}
// 0x007C0F00 - merge [first, mid) and [mid, last) of 12-byte records. Small
// inputs are merged in place by moving elements with the insert helper; the
// large case bisects and merges each side.
// @lift 007C0F00
// @this none
// @branches 21
// @indirect 0
void Vector12Merge(Record12 *first, Record12 *mid, Record12 *last, Record12 *buf)
{
    (void)buf;
    uint32_t n1 = static_cast<uint32_t>(mid - first);
    uint32_t n2 = static_cast<uint32_t>(last - mid);
    if (n1 == 0 || n2 == 0)
        return;
    while (first != mid && mid != last) {
        if (CompareRecord12(mid, first)) {           // 0x007BF710
            Record12 *next = mid + 1;
            Vector12InsertN(first, mid);             // 0x007C1300
            ++first;
            mid = next;
        } else {
            ++first;
        }
    }
}
// 0x007C1300 - shift a block of elements right by one and insert at pos.
// ABI: pos in EAX, [ebp+0xC] = last.
// @lift 007C1300
// @this none
// @branches 1
// @indirect 0
void Vector12InsertN(Record12 *pos, Record12 *last)
{
    uint32_t count = static_cast<uint32_t>(last - pos);
    if (count > 0x28) {
        Vector12MoveElement(pos + count, pos, last); // 0x007C1620
        Vector12MoveElement(pos + count / 8 * 8, pos + count / 8 * 8, pos + count); // 0x007C1620
        Vector12MoveElement(pos, pos, pos + count / 8 * 8); // 0x007C1620
    } else {
        Vector12MoveElement(last, pos, last);         // 0x007C1620
    }
}
// 0x007C13A0 - insert one element at pos (shift the tail by one).
// @lift 007C13A0
// @this none   (eax = pos)
// @branches 6
// @indirect 0
void Vector12InsertOne(Record12 *pos, const Record12 *value)
{
    Record12 tmp = *value;
    Record12 *p = pos + 1;
    while (p != pos) {
        Record12 *q = p - 1;
        if (CompareRecord12(&tmp, q))              // 0x007BF710
            --p;
        *p = *q;
        p = q;
    }
    *pos = tmp;
    Vector12LowerBoundMerge(pos, 0, &tmp, pos);    // 0x007C1760
}
// 0x007C14A0 - close a gap: shift [first+1, last) one element toward first.
// @lift 007C14A0
// @this none
// @branches 2
// @indirect 0
void Vector12MoveBackward(Record12 *first, Record12 *last)
{
    if (first == last)
        return;
    Record12 *dst = first;
    for (Record12 *src = first + 1; src != last; ) {
        *dst = *src;
        ++dst;
        ++src;
    }
    Vector12EraseShift(dst, last, 0);              // 0x007C16C0
}
// 0x007C1530 - assign [first, last) into dst with overlap handling.
// @lift 007C1530
// @this none   (ecx = dst, [ebp+8] = last)
// @branches 7
// @indirect 0
void Vector12AssignRange(Record12 *dst, Record12 *first, Record12 *last)
{
    while (first != last) {
        if (dst == first) {
            ++first;
            ++dst;
            continue;
        }
        if (CompareRecord12(dst, first)) {         // 0x007BF710
            *dst = *first;
            ++first;
            ++dst;
        } else {
            Record12 tmp = *first;
            *first = *dst;
            *dst = tmp;
            ++dst;
        }
    }
    SecurityCheckCookie(g_gsCookie);           // 0x008C68A1
}
// 0x007C1620 - order three elements: [ebp+8], esi and edi, by pairwise
// comparison.
// @lift 007C1620
// @this none   (esi = a, edi = b, [ebp+8] = c)
// @branches 3
// @indirect 0
void Vector12MoveElement(Record12 *dst, Record12 *first, Record12 *last)
{
    if (CompareRecord12(dst, first)) {             // 0x007BF710
        Record12 tmp = *dst;
        *dst = *first;
        *first = tmp;
    }
    if (CompareRecord12(dst, last)) {              // 0x007BF710
        Record12 tmp = *dst;
        *dst = *last;
        *last = tmp;
    }
    if (CompareRecord12(first, last)) {            // 0x007BF710
        Record12 tmp = *first;
        *first = *last;
        *last = tmp;
    }
}
// 0x007C16C0 - erase `count` elements at pos by shifting the tail left.
// @lift 007C16C0
// @this none   (eax = pos)
// @branches 4
// @indirect 0
void Vector12EraseShift(Record12 *pos, Record12 *last, uint32_t count)
{
    Record12 *src = pos + count;
    if (src == last)
        return;
    while (src != last) {
        Record12 *q = src;
        if (CompareRecord12(src, pos))              // 0x007BF710
            --q;
        *pos = *q;
        ++pos;
        ++src;
    }
    Vector12LowerBoundMerge(pos, 0, pos, last);     // 0x007C1760
}
// 0x007C1760 - binary-search `value` in [first, first + n) and slot it in.
// @lift 007C1760
// @this none   (ecx = first, [ebp+8] = n, [ebp+0xC] = last, [ebp+0x10] = value)
// @branches 8
// @indirect 0
void Vector12LowerBoundMerge(Record12 *first, uint32_t n, Record12 *value, Record12 *buf)
{
    (void)buf;
    if (n == 0)
        return;
    uint32_t half = (n - 1) / 2;
    Record12 *mid = first + half;
    while (mid != first && mid->field00 < value->field00) { // inlined compare
        first = mid + 1;
        n = n - half - 1;
        half = (n - 1) / 2;
        mid = first + half;
    }
    Record12 tmp = *mid;
    *mid = *value;
    *value = tmp;
    SecurityCheckCookie(g_gsCookie);                     // 0x008C68A1
}
// ===========================================================================
// vector<0x10> family: reserve/check, realloc, copy range, insert range
// ===========================================================================
// 0x00834E70 - capacity check before reserving: (end-begin)/0x10 must fit
// under 0xFFFFFFF - requested. ABI: vector in ECX, requested in EDX.
// @lift 00834E70
// @this ecx
// @class Vector
// @delegated 0x00,0x04,0x08 (size()/capacity() inline end-begin, capEnd-begin)
// @branches 4
// @indirect 0
void Vector16ReserveCheck(Vector10 *self, uint32_t requested)
{
    uint32_t count = self->size();
    if (0xFFFFFFF - requested < count)
        ThrowLengthError();                    // 0x008B2BC6
    Vector16Realloc(self, GrowCapacity(self->capacity(), count + requested)); // 0x00834ED0
}
// 0x00834ED0 - vector<0x10> reallocate to the requested capacity.
// ABI: vector in ECX, capacity in [ebp+8].
// @lift 00834ED0
// @this edi   (edi = ecx at entry)
// @class Vector
// @branches 3
// @indirect 1
void Vector16Realloc(Vector10 *self, uint32_t count)
{
    if (count > 0xFFFFFFF)
        ThrowLengthError();                    // 0x008B2BC6
    if (self->capacity() >= count)
        return;
    void *block = AllocatorAllocate10(count);   // 0x006A06E0
    Vector16CopyRange(block, self->begin, self->end); // 0x00835480
    if (self->begin != nullptr) {
        ElementDtor10(self->begin, self->end);  // 0x00835320
        --g_liveBlockCount;                     // 0x00EAF02C
        GameFreeNoCount(self->begin);
    }
    self->begin = reinterpret_cast<decltype(self->begin)>(reinterpret_cast<uint32_t *>(block));
    self->end = reinterpret_cast<decltype(self->end)>(reinterpret_cast<uint32_t *>(block) + self->size() * 4);
    self->capEnd = reinterpret_cast<decltype(self->capEnd)>(reinterpret_cast<uint32_t *>(block) + count * 4);
}
// 0x00835480 - move-construct [first, last) of 0x10-byte elements to dst
// (clears the source element).
// @lift 00835480
// @this none   (eax = dst, ecx = first, esi = last, edx = 0)
// @branches 3
// @indirect 0
void Vector16CopyRange(void *dst, void *first, void *last)
{
    uint32_t *d = reinterpret_cast<uint32_t *>(dst);
    uint32_t *f = reinterpret_cast<uint32_t *>(first);
    uint32_t *l = reinterpret_cast<uint32_t *>(last);
    while (f != l) {
        if (d != nullptr) {
            d[0] = 0; d[1] = 0; d[2] = 0;
            if (d != f) {
                d[0] = 0; d[1] = 0; d[2] = 0;
                d[0] = f[0]; d[1] = f[1]; d[2] = f[2];
                f[0] = 0; f[1] = 0; f[2] = 0;
            }
        }
        d += 4;
        f += 4;
    }
}
// 0x008355A0 - insert [first, last) of 0x10-byte elements into the vector.
// @lift 008355A0
// @this none   ([ebp+8] vector, [ebp+0xC] pos, [ebp+0x10] first, [ebp+0x14] last)
// @branches 4
// @indirect 1
// @noncall 0x00835715,0x0083574C (epilogues)
void Vector16ReserveRange(Vector10 *self, void *pos, void *first, void *last)
{
    (void)pos;
    uint32_t n = (reinterpret_cast<uint8_t *>(last) - reinterpret_cast<uint8_t *>(first)) / 0x10;
    if (n == 0)
        return;
    uint32_t count = self->size();
    if (0xFFFFFFF - count < n)
        ThrowLengthError();                    // 0x008B2BC6
    if (self->capacity() - count >= n) {
        Vector16CopyRange(reinterpret_cast<uint8_t *>(self->end), first, last); // 0x00835480
        return;
    }
    uint32_t newCapacity = GrowCapacity(self->capacity(), count + n);
    void *block = AllocatorAllocate10(newCapacity);        // 0x006A06E0
    Vector16CopyRange(block, self->begin, self->end);      // 0x00835480
    if (self->begin != nullptr) {
        ElementDtor10(self->begin, self->end);             // 0x00835320
        --g_liveBlockCount;                               // 0x00EAF02C
        GameFreeNoCount(self->begin);
    }
    self->begin = reinterpret_cast<decltype(self->begin)>(block);
    self->end = reinterpret_cast<decltype(self->end)>(
        reinterpret_cast<uint8_t *>(block) + count * 0x10);
    self->capEnd = reinterpret_cast<decltype(self->capEnd)>(
        reinterpret_cast<uint8_t *>(block) + newCapacity * 0x10);
    fn_00835810(self, pos, first, last);                    // 0x00835810
}
// ===========================================================================
// vector<0x10> of render objects (0x00860DF0)
// ===========================================================================
// Rebuilds the element at [self+0x180] from a 0xE0-byte camera/source record
// and appends the transformed copy through the 0x120-stride element table at
// [self+0x638]. The exact element identity is not established; the sequence
// keeps every call and every tested field.
// @lift 00860DF0
// @this none   ([ebp+8] self, [ebp+0xC] source, [ebp+0x10] output)
// @branches 38
// @indirect 3
void RenderObjectArrayGrow(void *selfArg, uint32_t elementIndex, void *source, uint32_t count)
{
    (void)count;
    uint8_t *self = reinterpret_cast<uint8_t *>(selfArg);
    float *src = static_cast<float *>(source);
    float matrix[16] = {};
    BuildMatrixFromRecord(matrix, src);          // 0x008382F0 (8 floats)
    for (int i = 0; i < 16; ++i)
        reinterpret_cast<float *>(self)[i] = matrix[i];
    if (elementIndex > 0x0FFFFFFF)
        ThrowLengthError();                        // 0x008B2BC6
    fn_007A27E0(reinterpret_cast<uint8_t *>(self) + 0x638); // 0x007A27E0
    uint8_t *table = *reinterpret_cast<uint8_t **>(self + 0x3D0);
    uint8_t *entries = *reinterpret_cast<uint8_t **>(table + 0x30);
    int32_t n = *reinterpret_cast<int32_t *>(entries + 0x1C);
    bool found = false;
    if (n > 0) {
        uint8_t *e = *reinterpret_cast<uint8_t **>(entries + 0x20) + 4;
        for (int32_t i = 0; i < n; ++i, e += 0xC) {
            if (*reinterpret_cast<uint32_t *>(e) == elementIndex) {
                found = true;
                break;
            }
        }
    }
    if (found) {
        *(reinterpret_cast<uint8_t *>(self) + 0x288) = 1;
        BuildMatrixFromRecord(matrix, src + 0x10); // 0x008382F0 (second 8 floats)
        for (int k = 0; k < 16; ++k)
            reinterpret_cast<uint32_t *>(self + 0x180)[k] = reinterpret_cast<uint32_t *>(matrix)[k];
        TransformMatrix(self + 0x180, matrix);      // 0x00837340
        fn_00860C00(*reinterpret_cast<void **>(self + 0x63C)); // 0x00860C00
        for (int k = 0; k < 16; ++k)
            reinterpret_cast<uint32_t *>(self + 0x180)[k] = reinterpret_cast<uint32_t *>(matrix)[k];
    }
    // Slot bookkeeping (element stride 0x120): see the lift 0x00860F30.
    uint8_t *slot = *reinterpret_cast<uint8_t **>(self + 0x3D0);
    uint8_t *slotData = *reinterpret_cast<uint8_t **>(slot + 0x30);
    int32_t slotCount = *reinterpret_cast<int32_t *>(slotData + 0x24);
    uint32_t key = elementIndex;
    if (slotCount > 0) {
        uint8_t *keys = *reinterpret_cast<uint8_t **>(slotData + 0x28);
        int32_t found2 = -1;
        for (int32_t i = 0; i < slotCount; ++i) {
            if (*reinterpret_cast<uint32_t *>(keys + i * 8) == key) {
                found2 = i;
                break;
            }
        }
        if (found2 >= 0) {
            *reinterpret_cast<uint32_t *>(self + 0x48) = *reinterpret_cast<uint32_t *>(keys + found2 * 8);
            *reinterpret_cast<uint32_t *>(self + 0x4C) = key;
            *reinterpret_cast<uint32_t *>(self + 0x50) = static_cast<uint32_t>(found2);
            *reinterpret_cast<uint32_t *>(self + 0x54) =
                *reinterpret_cast<uint32_t *>(slotData + 0x28) + found2 * 0x120;
            *reinterpret_cast<uint32_t *>(slotData + 0x28) += found2 * 0x120;
            *reinterpret_cast<uint32_t *>(slotData + 0x2C) -= static_cast<uint32_t>(found2);
            for (uint32_t i = 0; i < static_cast<uint32_t>(found2); ++i) {
                fn_00862510(*reinterpret_cast<uint32_t *>(self + 0x54) + i * 0x120); // 0x00862510
                fn_008625C0(*reinterpret_cast<uint32_t *>(self + 0x54) + i * 0x120,
                            *reinterpret_cast<uint32_t *>(keys + i * 4),
                            self, self + i * 0x120); // 0x008625C0
                *reinterpret_cast<uint32_t *>(
                    *reinterpret_cast<uint32_t *>(self + 0x54) + i * 0x120 + 0x10C) = (uint32_t)(uintptr_t)self;
                if (*reinterpret_cast<uint8_t *>(keys + i * 4 + 0x18) != 0) {
                    uint8_t *gate = reinterpret_cast<uint8_t *>(xelib::g_stateGate) + 8;
                    if (*reinterpret_cast<uint32_t *>(gate) == 0)
                        fn_009431C4(0);
                    if (*reinterpret_cast<uint32_t *>(gate) == 1)
                        fn_009431C4(0);
                    if (*reinterpret_cast<uint32_t *>(gate) == 2)
                        fn_009431C4(1);
                }
            }
        }
    }
    RenderObjectArrayGrow(self, elementIndex, source, count); // 0x00860DF0 (tail loop)
    SecurityCheckCookie(g_gsCookie);               // 0x008C68A1
}
// ===========================================================================
// vector<0x144> family
// ===========================================================================
// 0x008A8DD0 - reserve check for vector<0x144> (limit 0x4444443).
// @lift 008A8DD0
// @this ecx
// @class Vector
// @delegated 0x00,0x04,0x08 (size()/capacity() inline end-begin, capEnd-begin)
// @branches 4
// @indirect 0
void Vector144Reserve(Vector144 *self)
{
    uint32_t count = self->size();
    if (count > 0x4444443)
        ThrowLengthError();                    // 0x008B2BC6
    if (count + 1 > self->capacity())
        fn_00746C60(self, GrowCapacity(self->capacity(), count + 1)); // 0x00746C60
}
// 0x008A9420 - capacity check (limit 0xCA4586) then reallocate.
// @lift 008A9420
// @this ecx
// @class Vector
// @delegated 0x00,0x04,0x08 (size()/capacity() inline end-begin, capEnd-begin)
// @branches 4
// @indirect 0
void Vector144ReserveN(Vector144 *self)
{
    uint32_t count = self->size();
    if (count > 0xCA4586)
        ThrowLengthError();                    // 0x008B2BC6
    if (count + 1 > self->capacity())
        Vector144Realloc(self, GrowCapacity(self->capacity(), count + 1)); // 0x008A9490
}
// 0x008A9490 - vector<0x144> reallocate. ABI: vector in ECX, capacity on
// the stack.
// @lift 008A9490
// @this esi   (esi = ecx at entry)
// @class Vector
// @branches 3
// @indirect 1
void Vector144Realloc(Vector144 *self, uint32_t count)
{
    if (count > 0xCA4587)
        ThrowLengthError();                    // 0x008B2BC6
    void *block = AllocatorAllocate144(count);  // 0x00414A10
    if (self->begin != nullptr) {
        fn_005F4BA0(block, self->begin, self->end);   // 0x005F4BA0
        Vector144DestroyRange(self->begin, self->end); // 0x008A96F0
    }
    --g_liveBlockCount;                             // 0x00EAF02C
    GameFreeNoCount(self->begin);
    self->begin = reinterpret_cast<decltype(self->begin)>(reinterpret_cast<uint32_t *>(block));
    self->end = reinterpret_cast<decltype(self->end)>(reinterpret_cast<uint32_t *>(block) + self->size() * 0x51);
    self->capEnd = reinterpret_cast<decltype(self->capEnd)>(reinterpret_cast<uint32_t *>(block) + count * 0x51);
}
// 0x008A96F0 - destroy [first, last) of 0x144-byte elements (dtor 0x008A9640).
// ABI: first in ECX, last on the stack.
// @lift 008A96F0
// @this ecx
// @branches 1
// @noncall 0x008A9778 (epilogue)
// @indirect 0
void Vector144DestroyRange(void *first, void *last)
{
    for (uint8_t *p = reinterpret_cast<uint8_t *>(first);
         p != reinterpret_cast<uint8_t *>(last); p += 0x144)
        fn_008A9640(p);                     // 0x008A9640
}
}
