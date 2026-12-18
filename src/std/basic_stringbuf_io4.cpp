// ---------------------------------------------------------------------------
// basic_stringbuf_io4.cpp - the six basic_stringbuf vtable slots that were
// still pending after cont-io3 (B04-std continuation cont-io4).
//
// The guest class is MSVC (Dinkumware) basic_stringbuf<char> (vtable
// 0x009B3DFC) and <wchar_t> (vtable 0x009B22EC).  Each function keeps the
// lift's labels (L_00XXXXXX) so every block maps back to its lifted lines.
// The word at +0x3C behaves as a high-water mark, the word at +0x40 as the
// ios openmode, and the slots at +0x10/+0x14/+0x20/+0x24/+0x30/+0x34 as
// pointers to the buffer words; those roles are LIKELY (see the header).
// ---------------------------------------------------------------------------
#include "mkdx/std/basic_stringbuf_io4.h"
namespace mkdx {
    namespace stdx {
// ===========================================================================
// basic_stringbuf<char>::vslot3 (overflow-shaped) - 0x004BB320, ret 4
// ===========================================================================
// @lift 004BB320
// @this esi
// @class basic_stringbuf
// @extra 0x44
// @branches 18
// @indirect 1
int basic_stringbuf__vslot3_009B3DFC(basic_stringbuf *self, uint32_t ch)
{
    int32_t needed = 0;
    uint32_t cap = 0, newSize = 0;
    int32_t oldBase = 0;
    char *newBuf = nullptr;

    // 004BB329..004BB34E: when the append bit is set, clamp the high-water
    // mark to the put pointer and slide the get-area count with it.
    if (self->mode & 8) {
        int32_t *put = (int32_t *)self->putCurPtr;
        if (*put != 0) {
            int32_t high = self->seekHigh;
            if ((uint32_t)*put < (uint32_t)high) {        // 004BB33E jae
                int32_t *count = (int32_t *)self->putCountPtr;
                int32_t end = *put + *count;              // 004BB345
                *put = high;                             // 004BB347
                *count = end - high;                     // 004BB349..34E
            }
        }
    }

    // 004BB350: overflow(traits::eof()) is the flush request; nothing is
    // appended and 0 is returned.
    if ((int32_t)ch == -1)
        return 0;

    // 004BB362: append into the put area if there is room.
    int32_t *put = (int32_t *)self->putCurPtr;
    int32_t putPtr = *put;
    if (putPtr != 0) {
        int32_t *count = (int32_t *)self->putCountPtr;
        int32_t avail = *count;
        if ((uint32_t)putPtr < (uint32_t)(putPtr + avail)) {  // 004BB375 jae
            --*count;                                    // 004BB379 dec
            goto L_004BB4B4;                             // 004BB37B
        }
    }

    // 004BB380: grow the buffer, then append.
    if (self->mode & 2)                                   // 004BB384 jne
        goto L_004BB3C3;
    if (putPtr == 0) {
        needed = 0;                                      // 004BB38A
    } else {
        // 004BB38E..398: (end - begin) + put back to a char count.
        needed = *(int32_t *)self->putCountPtr - *(int32_t *)self->field08Ptr + putPtr;
    }
    cap = (uint32_t)needed >> 1;                          // 004BB39A..39C
    if (cap < 0x20) {                                     // 004BB39E cmp 0x20
        cap = 0x20;                                      // 004BB3A3
    } else if (cap == 0) {                                // 004BB3AA test
        goto L_004BB3C3;
    }
    do {                                                 // 004BB3B0
        uint32_t limit = 0x7FFFFFFFu - cap;               // 004BB3B5
        if (limit >= (uint32_t)needed)                    // 004BB3B7 cmp
            break;
        cap >>= 1;                                       // 004BB3BB
    } while (cap != 0);                                  // 004BB3BD jne
    if (cap == 0)                                        // 004BB3BF test
        goto L_004BB3C3;

    // 004BB3CF..3DD: allocate the grown buffer and remember the old base.
    newSize = cap + (uint32_t)needed;                     // 004BB3CF add
    oldBase = *(int32_t *)self->field08Ptr;                 // 004BB3DF..3E4
    newBuf = (char *)bad_alloc__vtable_init_004048C0(&self->mystr, newSize);
    if (needed != 0)                                     // 004BB3E7 test
        memcpy_wide(newBuf, (void *)(uintptr_t)oldBase, (size_t)needed); // 004BB3EE
    if (needed != 0)                                     // 004BB3F9 jne
        goto L_004BB42D;

    // 004BB3FD: the first allocation path.
    *(int32_t *)self->field0CPtr = (int32_t)(uintptr_t)newBuf;
    self->seekHigh = (int32_t)(uintptr_t)newBuf;          // 004BB400
    *(int32_t *)self->putCurPtr = (int32_t)(uintptr_t)newBuf; // 004BB408
    *(int32_t *)self->putCountPtr = (int32_t)newSize;        // 004BB410
    if (self->mode & 4)                                   // 004BB416 jne
        goto L_004BB45D;
    *(int32_t *)self->field08Ptr = (int32_t)(uintptr_t)newBuf; // 004BB41B
    *(int32_t *)self->getCurPtr = (int32_t)(uintptr_t)newBuf; // 004BB420
    *(int32_t *)self->getCountPtr = 1;                       // 004BB425
    goto L_004BB492;                                     // 004BB42B

    // 004BB42D: the reallocation path (old data existed).
L_004BB42D:
    {
        int32_t *put2 = (int32_t *)self->putCurPtr;
        int32_t delta = (int32_t)(uintptr_t)newBuf - oldBase; // 004BB432
        self->seekHigh += delta;                         // 004BB434
        int32_t cur = *put2;                             // 004BB437
        int32_t *end2 = (int32_t *)self->field0CPtr;
        int32_t n = (int32_t)(uintptr_t)newBuf - oldBase; // 004BB440
        *end2 += n;                                      // 004BB442
        *put2 = cur - oldBase + (int32_t)(uintptr_t)newBuf; // 004BB447..449
        int32_t tail = (int32_t)(uintptr_t)newBuf - *put2; // 004BB44D..44F
        tail += (int32_t)newSize;
        *(int32_t *)self->putCountPtr = tail;                // 004BB455
    }
    if (!(self->mode & 4))                                // 004BB45B je
        goto L_004BB472;

    // 004BB45D: reset the window to the new buffer.
L_004BB45D:
    *(int32_t *)self->field08Ptr = (int32_t)(uintptr_t)newBuf;
    *(int32_t *)self->getCurPtr = 0;                       // 004BB465
    *(int32_t *)self->getCountPtr = (int32_t)(uintptr_t)newBuf; // 004BB46E
    goto L_004BB492;                                     // 004BB470

    // 004BB472: keep the window, rebase it.
L_004BB472:
    {
        int32_t *put3 = (int32_t *)self->putCurPtr;
        int32_t cur = *put3;                             // 004BB475
        int32_t *win = (int32_t *)self->getCurPtr;
        int32_t winVal = *win;                           // 004BB47A
        int32_t *base3 = (int32_t *)self->field08Ptr;
        winVal = winVal - oldBase + (int32_t)(uintptr_t)newBuf; // 004BB47F..481
        *base3 = (int32_t)(uintptr_t)newBuf;              // 004BB483
        int32_t *win2 = (int32_t *)self->getCurPtr;
        cur -= winVal;                                   // 004BB488
        *win2 = winVal;                                  // 004BB48A
        int32_t *cnt3 = (int32_t *)self->getCountPtr;
        *cnt3 = cur + 1;                                 // 004BB48F..490
    }

    // 004BB492: release the old block when the mode owns it.
L_004BB492:
    if (self->mode & 1) {                                // 004BB496 je
        --g_liveBlockCount;                              // 004BB498
        g_opDelete((void *)(uintptr_t)oldBase);           // 004BB49F indirect
    }
    *(int32_t *)self->putCountPtr -= 1;                      // 004BB4AF
    self->mode |= 1;                                     // 004BB4AB
    // fall into L_004BB4B4 with eax = [ebp+8] (004BB4B1)

    // 004BB4B4: store the character at the put pointer.
L_004BB4B4:
    {
        int32_t *put4 = (int32_t *)self->putCurPtr;
        char *at = (char *)(uintptr_t)*put4;              // 004BB4B7
        int32_t next = (int32_t)(uintptr_t)at + 1;        // 004BB4BA
        *put4 = next;                                    // 004BB4BD
        *at = (char)ch;                                  // 004BB4C0
    }
    return (int)ch;                                      // 004BB4C6

    // 004BB3C3: no room and the mode forbids growing.
L_004BB3C3:
    return -1;
}
// ===========================================================================
// basic_stringbuf<wchar_t>::vslot3 (overflow-shaped) - 0x0046A690, ret 4
// Same Dinkumware template body as 004BB320 with 2-byte elements.
// ===========================================================================
// @lift 0046A690
// @this esi
// @class basic_stringbuf
// @extra 0x44
// @branches 18
// @indirect 1
int basic_stringbuf__vslot3_009B22EC(basic_stringbuf *self, uint32_t ch)
{
    int32_t needed = 0;
    uint32_t cap = 0, newSize = 0;
    int32_t oldBase = 0;
    char *newBuf = nullptr;

    // 0046A699..0046A6C1
    if (self->mode & 8) {
        int32_t *put = (int32_t *)self->putCurPtr;
        if (*put != 0) {
            int32_t high = self->seekHigh;
            if ((uint32_t)*put < (uint32_t)high) {        // 0046A6AE jae
                int32_t *count = (int32_t *)self->putCountPtr;
                int32_t end = *put + 2 * *count;          // 0046A6B5 lea
                *put = high;                             // 0046A6BA
                *count = (end - high) >> 1;               // 0046A6BF sar
            }
        }
    }

    // 0046A6C3: append a wchar_t; 0xFFFF is traits::eof().
    uint16_t wc = (uint16_t)ch;
    if (wc == 0xFFFF)                                    // 0046A6CC cmp
        return 0;

    int32_t *put = (int32_t *)self->putCurPtr;
    int32_t putPtr = *put;
    if (putPtr != 0) {
        int32_t *count = (int32_t *)self->putCountPtr;
        int32_t avail = *count;
        if ((uint32_t)putPtr < (uint32_t)(putPtr + 2 * avail)) { // 0046A6EF
            --*count;                                    // 0046A6F3
            goto L_0046A729;                             // 0046A6FA path
        }
    }

    // 0046A70B: grow.
    if (self->mode & 2)                                   // 0046A70F jne
        goto L_0046A753;
    if (putPtr == 0) {
        needed = 0;                                      // 0046A715
    } else {
        needed = *(int32_t *)self->putCountPtr - *(int32_t *)self->field08Ptr + putPtr;
    }
    cap = (uint32_t)needed >> 1;                          // 0046A72B
    if (cap < 0x20) {                                     // 0046A72D
        cap = 0x20;                                      // 0046A732
    } else if (cap == 0) {                                // 0046A739
        goto L_0046A753;
    }
    do {                                                 // 0046A740
        uint32_t limit = 0x7FFFFFFFu - cap;
        if (limit >= (uint32_t)needed)
            break;
        cap >>= 1;
    } while (cap != 0);
    if (cap == 0)
        goto L_0046A753;

    // 0046A761..6F: string grow through 0040FCB0.
    newSize = cap + (uint32_t)needed;                     // 0046A761
    newBuf = (char *)bad_alloc__vtable_init_0040FCB0(&self->mystr, newSize);
    oldBase = *(int32_t *)self->field08Ptr;                 // 0046A771..776
    if (needed != 0)                                     // 0046A779
        memcpy_wide(newBuf, (void *)(uintptr_t)oldBase, (size_t)needed * 2); // 0046A783
    if (needed != 0)                                     // 0046A78E jne
        goto L_0046A7CA;

    // 0046A792: first allocation.
    *(int32_t *)self->field0CPtr = (int32_t)(uintptr_t)newBuf;
    self->seekHigh = (int32_t)(uintptr_t)newBuf;          // 0046A795
    *(int32_t *)self->putCurPtr = (int32_t)(uintptr_t)newBuf; // 0046A7A0
    *(int32_t *)self->putCountPtr = ((int32_t)newSize >> 1); // 0046A7A8 sar
    if (self->mode & 4)                                   // 0046A7B0
        goto L_0046A80C;
    *(int32_t *)self->field08Ptr = (int32_t)(uintptr_t)newBuf; // 0046A7B5
    *(int32_t *)self->getCurPtr = (int32_t)(uintptr_t)newBuf; // 0046A7BA
    *(int32_t *)self->getCountPtr = 1;                       // 0046A7BF
    goto L_0046A84A;                                     // 0046A7C5

    // 0046A7CA: reallocation.
L_0046A7CA:
    {
        int32_t delta = (self->seekHigh - oldBase) >> 1;  // 0046A7CD..CF
        int32_t newHigh = (int32_t)(uintptr_t)newBuf + 2 * delta; // 0046A7D1
        int32_t *put2 = (int32_t *)self->putCurPtr;
        self->seekHigh = newHigh;                        // 0046A7D7
        int32_t cur = *put2;                             // 0046A7DA
        int32_t *end2 = (int32_t *)self->field0CPtr;
        int32_t endVal = *end2;                          // 0046A7DF
        endVal -= oldBase;                               // 0046A7E1
        cur -= oldBase;                                  // 0046A7E3
        endVal >>= 1;                                    // 0046A7E5
        cur >>= 1;                                       // 0046A7E7
        *end2 = (int32_t)(uintptr_t)newBuf + 2 * endVal;  // 0046A7E9..7EC
        int32_t *put3 = (int32_t *)self->putCurPtr;
        *put3 = (int32_t)(uintptr_t)newBuf + 2 * cur;     // 0046A7F1..7F4
        int32_t tail = 2 * (int32_t)newSize - *put3;      // 0046A7F6..7FB
        tail += (int32_t)(uintptr_t)newBuf;               // 0046A800
        *(int32_t *)self->putCountPtr = tail >> 1;           // 0046A802 sar
    }
    if (!(self->mode & 4))                                // 0046A80A je
        goto L_0046A823;

    // 0046A80C
L_0046A80C:
    *(int32_t *)self->field08Ptr = (int32_t)(uintptr_t)newBuf;
    *(int32_t *)self->getCurPtr = 0;                       // 0046A814
    *(int32_t *)self->getCountPtr = ((int32_t)(uintptr_t)newBuf) >> 1; // 0046A81D sar
    goto L_0046A84A;                                     // 0046A821

    // 0046A823
L_0046A823:
    {
        int32_t win = *(int32_t *)self->getCurPtr;         // 0046A826
        int32_t cur = *(int32_t *)self->putCurPtr;         // 0046A82B
        int32_t *base3 = (int32_t *)self->field08Ptr;
        win -= oldBase;                                  // 0046A830
        win >>= 1;                                       // 0046A832
        win = (int32_t)(uintptr_t)newBuf + 2 * win;       // 0046A834
        *base3 = (int32_t)(uintptr_t)newBuf;              // 0046A837
        int32_t *win2 = (int32_t *)self->getCurPtr;
        cur -= win;                                      // 0046A83C
        *win2 = win;                                     // 0046A83E
        *(int32_t *)self->getCountPtr = (cur + 2) >> 1;      // 0046A843..846
    }

    // 0046A84A
L_0046A84A:
    if (self->mode & 1) {                                // 0046A84E
        --g_liveBlockCount;                              // 0046A850
        g_opDelete((void *)(uintptr_t)oldBase);           // 0046A857 indirect
    }
    *(int32_t *)self->putCountPtr -= 1;                      // 0046A867
    self->mode |= 1;                                     // 0046A863
L_0046A729:                                              // 0046A729
    // 0046A869: store the wchar_t.
    {
        int32_t *put4 = (int32_t *)self->putCurPtr;
        int32_t at = *put4;                              // 0046A86C
        *put4 = at + 2;                                  // 0046A86E..871
        *(uint16_t *)(uintptr_t)at = wc;                  // 0046A879
    }
    return (int)wc;                                      // 0046A880 ret 4

    // 0046A753: fail.
L_0046A753:
    return -1;
}
// ===========================================================================
// basic_stringbuf<char>::vslot10 (seek-shaped) - 0x004BB590, ret 0x14
// ===========================================================================
// Arguments: out = hidden pos_type result, offLo/offHi = 64-bit offset,
// way = seek direction (0 beg, 1 cur, 2 end), which = ios openmode bits.
// @lift 004BB590
// @this ecx
// @class basic_stringbuf
// @branches 28
// @indirect 0
int basic_stringbuf__vslot10_009B3DFC(basic_stringbuf *self, uint32_t *out,
                                      uint32_t offLo, uint32_t offHi,
                                      int32_t way, uint32_t which)
{
    int32_t lo = 0, hi = 0;          // the 64-bit position being computed
    int32_t window = 0;             // [ebp-4]: saved get-window start
    int32_t base = 0;              // *(+0x10), reused below

    // 004BB594..5A2: keep the high-water mark at or above the put pointer.
    {
        int32_t put = *(int32_t *)self->putCurPtr;
        if (put != 0 && self->seekHigh < put)             // 004BB5A0 jae
            self->seekHigh = put;                        // 004BB5A2
    }

    if (which & 1) {                                     // 004BB5AE je
        int32_t win = *(int32_t *)self->getCurPtr;
        window = win;
        if (win != 0) {
            if (way == 2) {                              // 004BB5C7 cmp 2
                int32_t d = self->seekHigh - *(int32_t *)self->field08Ptr;
                int64_t pos = (int64_t)(int32_t)offLo +
                              ((int64_t)(int32_t)offHi << 32) + (int64_t)d;
                lo = (int32_t)pos; hi = (int32_t)(pos >> 32);
                goto L_004BB615;
            }
            if (way == 1) {                              // 004BB5E1 cmp 1
                if (which & 2)                           // 004BB5E9 jne
                    goto L_004BB601;
                int32_t d = win - *(int32_t *)self->field08Ptr;
                int64_t pos = (int64_t)(int32_t)offLo +
                              ((int64_t)(int32_t)offHi << 32) + (int64_t)d;
                lo = (int32_t)pos; hi = (int32_t)(pos >> 32);
                goto L_004BB615;
            }
            if (way != 0)                                // 004BB5FF je
                goto L_004BB601;
            hi = (int32_t)offHi; lo = (int32_t)offLo;     // 004BB60F
            goto L_004BB615;
        }
    }
    if (!(which & 1))                                    // 004BB5AE je
        goto L_004BB687;

L_004BB601:                                              // 004BB601
    lo = (int32_t)(uintptr_t)g_streamWordA;
    hi = (int32_t)(uintptr_t)g_streamWordB;
    goto L_004BB615;

    // 004BB615: reject a negative position.
L_004BB615:
    {
        int64_t pos = ((int64_t)hi << 32) | (uint32_t)lo;
        if (pos < 0)                                     // 004BB617 jl
            goto L_004BB721;
        if (pos == 0 && (uint32_t)lo > 0x7FFFFFFF)        // dead low-word test
            goto L_004BB721;
    }

    // 004BB627: clamp against the buffer end.
    {
        base = *(int32_t *)self->field08Ptr;
        int32_t span = self->seekHigh - base;
        int64_t pos = ((int64_t)hi << 32) | (uint32_t)lo;
        if (pos > (int64_t)span)                          // 004BB634 jg
            goto L_004BB721;
        if (pos == (int64_t)span && (uint32_t)lo > (uint32_t)span) // 004BB63E
            goto L_004BB721;
    }

    // 004BB644: shift the window by the requested delta.
    {
        int32_t at = base;
        int32_t delta = at - window;
        int32_t *count = (int32_t *)self->getCountPtr;
        delta += lo;
        *count -= delta;                                 // 004BB64C
        int32_t *put = (int32_t *)self->getCurPtr;
        *put += delta;                                   // 004BB651
        if (!(which & 2))                                // 004BB657 je
            goto L_004BB72D;
        int32_t cur = *(int32_t *)self->putCurPtr;
        if (cur == 0)                                    // 004BB664
            goto L_004BB72D;
        {
            int32_t *end = (int32_t *)self->putCountPtr;
            int32_t e = *end;                            // 004BB66D
            int32_t win = *(int32_t *)self->getCurPtr;     // 004BB672
            int32_t p = *(int32_t *)self->putCurPtr;
            int32_t n = p + e * 2;                        // 004BB674..? lea eax,[eax+edi*2]
            *(int32_t *)self->putCurPtr = win;             // 004BB679
            *(int32_t *)self->putCountPtr = (n - win) >> 1;  // 004BB67E..80
        }
        goto L_004BB72D;
    }

    // 004BB687: the "which & 2" (out) path.
L_004BB687:
    if (!(which & 2))                                    // 004BB68A je
        goto L_004BB715;
    {
        int32_t *put = (int32_t *)self->putCurPtr;
        int32_t p = *put;                                // 004BB690
        which = (uint32_t)p;                             // [ebp+0x18] overwritten
        if (p == 0)                                      // 004BB697
            goto L_004BB715;
        if (way == 2) {                                  // 004BB69C
            int32_t d = self->seekHigh - *(int32_t *)self->field08Ptr;
            int64_t pos = (int64_t)(int32_t)offLo +
                          ((int64_t)(int32_t)offHi << 32) + (int64_t)d;
            lo = (int32_t)pos; hi = (int32_t)(pos >> 32);
            goto L_004BB6E5;
        }
        if (way == 1) {                                  // 004BB6B6
            int32_t d = p - *(int32_t *)self->field08Ptr;
            int64_t pos = (int64_t)(int32_t)offLo +
                          ((int64_t)(int32_t)offHi << 32) + (int64_t)d;
            lo = (int32_t)pos; hi = (int32_t)(pos >> 32);
            goto L_004BB6E5;
        }
        if (way != 0) {                                  // 004BB6CF je
            lo = (int32_t)(uintptr_t)g_streamWordA;       // 004BB6D1
            hi = (int32_t)(uintptr_t)g_streamWordB;       // 004BB6D7
            goto L_004BB6E5;
        }
        hi = (int32_t)offHi;                              // 004BB6DF
        lo = (int32_t)offLo;
    }

    // 004BB6E5: same two-step clamp as above.
L_004BB6E5:
    {
        int64_t pos = ((int64_t)hi << 32) | (uint32_t)lo;
        if (pos < 0)
            goto L_004BB721;
        base = *(int32_t *)self->field08Ptr;
        int32_t span = self->seekHigh - base;
        if (pos > (int64_t)span)
            goto L_004BB721;
        if (pos == (int64_t)span && (uint32_t)lo > (uint32_t)span)
            goto L_004BB721;
        {
            int32_t delta = base - which;                 // 004BB704
            int32_t *count = (int32_t *)self->putCountPtr;
            delta += lo;
            *count -= delta;                              // 004BB70C
            int32_t *put = (int32_t *)self->putCurPtr;
            *put += delta;                                // 004BB711
        }
        goto L_004BB72D;
    }

    // 004BB715: way == cur with no put pointer: keep the offset.
L_004BB715:
    lo = (int32_t)offLo;
    hi = (int32_t)offHi;
    if (lo == 0 && hi == 0)                                // 004BB71D or
        goto L_004BB72D;

    // 004BB721: clamp failure.
L_004BB721:
    lo = (int32_t)(uintptr_t)g_streamWordA;
    hi = (int32_t)(uintptr_t)g_streamWordB;

    // 004BB72D: write the 5-word pos_type result.
L_004BB72D:
    out[0] = (uint32_t)lo;
    out[1] = (uint32_t)hi;
    out[2] = 0;
    out[3] = 0;
    out[4] = 0;
    return 0;
}
// ===========================================================================
// basic_stringbuf<wchar_t>::vslot10 (seek-shaped) - 0x0046A970, ret 0x14
// ===========================================================================
// @lift 0046A970
// @this ecx
// @class basic_stringbuf
// @branches 28
// @indirect 0
int basic_stringbuf__vslot10_009B22EC(basic_stringbuf *self, uint32_t *out,
                                     uint32_t offLo, uint32_t offHi,
                                     int32_t way, uint32_t which)
{
    int32_t lo = 0, hi = 0;
    int32_t window = 0;
    int32_t base = 0;

    // 0046A974..A982
    {
        int32_t put = *(int32_t *)self->putCurPtr;
        if (put != 0 && self->seekHigh < put)             // 0046A980 jae
            self->seekHigh = put;
    }

    if (which & 1) {                                     // 0046A98E je
        int32_t win = *(int32_t *)self->getCurPtr;
        window = win;
        if (win != 0) {
            if (way == 2) {                              // 0046A9A7
                int32_t d = (self->seekHigh - *(int32_t *)self->field08Ptr) >> 1;
                int64_t pos = (int64_t)(int32_t)offLo +
                              ((int64_t)(int32_t)offHi << 32) + (int64_t)d;
                lo = (int32_t)pos; hi = (int32_t)(pos >> 32);
                goto L_0046A9F9;
            }
            if (way == 1) {                              // 0046A9C3
                if (which & 2)                           // 0046A9CB jne
                    goto L_0046A9E5;
                int32_t d = (win - *(int32_t *)self->field08Ptr) >> 1;
                int64_t pos = (int64_t)(int32_t)offLo +
                              ((int64_t)(int32_t)offHi << 32) + (int64_t)d;
                lo = (int32_t)pos; hi = (int32_t)(pos >> 32);
                goto L_0046A9F9;
            }
            if (way != 0)                                // 0046A9E3 je
                goto L_0046A9E5;
            hi = (int32_t)offHi; lo = (int32_t)offLo;     // 0046A9F3
            goto L_0046A9F9;
        }
    }
    if (!(which & 1))
        goto L_0046AA75;

L_0046A9E5:                                              // 0046A9E5
    lo = (int32_t)(uintptr_t)g_streamWordA;
    hi = (int32_t)(uintptr_t)g_streamWordB;
    goto L_0046A9F9;

    // 0046A9F9: reject negative.
L_0046A9F9:
    {
        int64_t pos = ((int64_t)hi << 32) | (uint32_t)lo;
        if (pos < 0)                                     // 0046A9FB jl
            goto L_0046AB1E;
    }

    // 0046AA0B: clamp against buffer end.
    {
        base = *(int32_t *)self->field08Ptr;
        int32_t span = (self->seekHigh - base) >> 1;
        int64_t pos = ((int64_t)hi << 32) | (uint32_t)lo;
        if (pos > (int64_t)span)                          // 0046AA1A jg
            goto L_0046AB1E;
        if (pos == (int64_t)span && (uint32_t)lo > (uint32_t)span) // 0046AA24
            goto L_0046AB1E;
    }

    // 0046AA2A
    {
        int32_t delta = base - window;
        int32_t *count = (int32_t *)self->getCountPtr;
        delta >>= 1;                                     // 0046AA30
        delta += lo;                                     // 0046AA32
        *count -= delta;                                 // 0046AA34
        int32_t *put = (int32_t *)self->getCurPtr;
        int32_t add = delta * 2;                          // 0046AA39
        *put += add;                                     // 0046AA3C
        if (!(which & 2))                                // 0046AA42 je
            goto L_0046AB2A;
        {
            int32_t p = *(int32_t *)self->putCurPtr;       // 0046AA4B
            if (p == 0)
                goto L_0046AB2A;
            int32_t e = *(int32_t *)self->putCountPtr;       // 0046AA5B
            int32_t win = *(int32_t *)self->getCurPtr;     // 0046AA5D
            int32_t n = p + e * 2;                        // 0046AA5F
            *(int32_t *)self->putCurPtr = win;             // 0046AA65
            *(int32_t *)self->putCountPtr = (n - win) >> 1;  // 0046AA6A..6E
        }
        goto L_0046AB2A;
    }

    // 0046AA75
L_0046AA75:
    if (!(which & 2))                                    // 0046AA78 je
        goto L_0046AB12;
    {
        int32_t p = *(int32_t *)self->putCurPtr;           // 0046AA7E
        which = (uint32_t)p;
        if (p == 0)                                      // 0046AA85
            goto L_0046AB12;
        if (way == 2) {                                  // 0046AA8E
            int32_t d = (self->seekHigh - *(int32_t *)self->field08Ptr) >> 1;
            int64_t pos = (int64_t)(int32_t)offLo +
                          ((int64_t)(int32_t)offHi << 32) + (int64_t)d;
            lo = (int32_t)pos; hi = (int32_t)(pos >> 32);
            goto L_0046AADB;
        }
        if (way == 1) {                                  // 0046AAAA
            int32_t d = (p - *(int32_t *)self->field08Ptr) >> 1;
            int64_t pos = (int64_t)(int32_t)offLo +
                          ((int64_t)(int32_t)offHi << 32) + (int64_t)d;
            lo = (int32_t)pos; hi = (int32_t)(pos >> 32);
            goto L_0046AADB;
        }
        if (way != 0) {                                  // 0046AAC5 je
            lo = (int32_t)(uintptr_t)g_streamWordA;       // 0046AAC7
            hi = (int32_t)(uintptr_t)g_streamWordB;       // 0046AACD
            goto L_0046AADB;
        }
        hi = (int32_t)offHi;                              // 0046AAD5
        lo = (int32_t)offLo;
    }

L_0046AADB:
    {
        int64_t pos = ((int64_t)hi << 32) | (uint32_t)lo;
        if (pos < 0)
            goto L_0046AB1E;
        base = *(int32_t *)self->field08Ptr;
        int32_t span = (self->seekHigh - base) >> 1;
        if (pos > (int64_t)span)
            goto L_0046AB1E;
        if (pos == (int64_t)span && (uint32_t)lo > (uint32_t)span)
            goto L_0046AB1E;
        {
            int32_t delta = base - which;
            int32_t *count = (int32_t *)self->putCountPtr;
            delta >>= 1;                                 // 0046AB02
            delta += lo;                                 // 0046AB04
            *count -= delta;                             // 0046AB06
            int32_t *put = (int32_t *)self->putCurPtr;
            *put += delta * 2;                           // 0046AB0B..0E
        }
        goto L_0046AB2A;
    }

L_0046AB12:                                              // 0046AB12
    lo = (int32_t)offLo;
    hi = (int32_t)offHi;
    if (lo == 0 && hi == 0)                               // 0046AB1A or
        goto L_0046AB2A;

L_0046AB1E:                                              // 0046AB1E
    lo = (int32_t)(uintptr_t)g_streamWordA;
    hi = (int32_t)(uintptr_t)g_streamWordB;

L_0046AB2A:                                              // 0046AB2A
    out[0] = (uint32_t)lo;
    out[1] = (uint32_t)hi;
    out[2] = 0;
    out[3] = 0;
    out[4] = 0;
    return 0;
}
// ===========================================================================
// basic_stringbuf<char>::vslot11 (seek-shaped, 8 dword args) - 0x004BB750
// ===========================================================================
// @lift 004BB750
// @this ecx
// @class basic_stringbuf
// @branches 22
// @indirect 0
void basic_stringbuf__vslot11_009B3DFC(basic_stringbuf *self, uint32_t *out,
                                       uint32_t p08, uint32_t p0C, uint32_t p10,
                                       uint32_t p14, uint32_t p18, uint32_t p1C,
                                       uint32_t p20, uint32_t p24)
{
    (void)p08; (void)p18; (void)p1C; (void)p20;
    int32_t lo = (int32_t)p0C;
    int32_t hi = (int32_t)p10;
    int32_t window = 0;
    // 004BB753..76A: edi = p14 + p0C with carry into ebx = sign(p14) + p10.
    lo = (int32_t)p14 + (int32_t)p0C;
    hi = ((int32_t)p14 < 0 ? -1 : 0) + (int32_t)p10;

    // 004BB763..779: keep the high-water mark at or above the put pointer.
    {
        int32_t put = *(int32_t *)self->putCurPtr;
        if (put != 0 && self->seekHigh < put)             // 004BB774 jae
            self->seekHigh = put;                        // 004BB776
    }

    // 004BB779: reject the (wordA, wordB) sentinel.
    if ((uint32_t)lo == (uint32_t)(uintptr_t)g_streamWordA &&
        (uint32_t)hi == (uint32_t)(uintptr_t)g_streamWordB) // 004BB789 je
        goto L_004BB855;

    // 004BB78F
    if (p24 & 1) {                                       // 004BB793 je
        int32_t win = *(int32_t *)self->getCurPtr;
        window = win;
        if (win != 0) {
            int64_t pos = ((int64_t)hi << 32) | (uint32_t)lo;
            int32_t span = self->seekHigh - *(int32_t *)self->field08Ptr;
            (void)pos;
            if (pos > (int64_t)span)                      // 004BB7C1 jg
                goto L_004BB84D;
            if (pos < (int64_t)span)                      // 004BB7C7 jl
                goto L_004BB7CD;
            if ((uint32_t)lo > (uint32_t)span)            // 004BB7CB ja
                goto L_004BB84D;
L_004BB7CD:
            {
                int32_t delta = *(int32_t *)self->field08Ptr - window + lo;
                *(int32_t *)self->getCountPtr -= delta;      // 004BB7D6
                *(int32_t *)self->getCurPtr += delta;      // 004BB7DB
                if (!(p24 & 2))                          // 004BB7E1 je
                    goto L_004BB855;
                {
                    int32_t p = *(int32_t *)self->putCurPtr;
                    if (p == 0)                          // 004BB7EA
                        goto L_004BB855;
                    int32_t win2 = *(int32_t *)self->getCurPtr;
                    int32_t e = *(int32_t *)self->putCountPtr;
                    int32_t n = p + 2 * e;
                    *(int32_t *)self->putCurPtr = win2;    // 004BB7FB
                    *(int32_t *)self->putCountPtr = (n - win2) >> 1; // 004BB802
                }
                goto L_004BB855;
            }
        }
    }
    // 004BB806
    if (p24 & 2) {                                       // 004BB80A je
        int32_t p = *(int32_t *)self->putCurPtr;           // 004BB80C
        window = p;
        if (p != 0) {
            int64_t pos = ((int64_t)hi << 32) | (uint32_t)lo;
            int32_t span = self->seekHigh - *(int32_t *)self->field08Ptr;
            if (pos > (int64_t)span)                      // 004BB82D jg
                goto L_004BB847;
            if (pos < (int64_t)span)                      // 004BB82F jl
                goto L_004BB835;
            if ((uint32_t)lo > (uint32_t)span)            // 004BB833 ja
                goto L_004BB847;
L_004BB835:
            {
                int32_t delta = *(int32_t *)self->field08Ptr - window + lo;
                *(int32_t *)self->putCountPtr -= delta;      // 004BB83E
                *(int32_t *)self->putCurPtr += delta;      // 004BB843
            }
            goto L_004BB855;
        }
    }
    goto L_004BB855;

L_004BB847:                                              // 004BB847
    lo = (int32_t)(uintptr_t)g_streamWordA;
L_004BB84D:
    hi = (int32_t)(uintptr_t)g_streamWordB;

L_004BB855:                                              // 004BB855
    out[0] = (uint32_t)lo;
    out[1] = (uint32_t)hi;
    out[2] = 0;
    out[3] = 0;
    out[4] = 0;
}
// ===========================================================================
// basic_stringbuf<wchar_t>::vslot11 - 0x0046AB50
// ===========================================================================
// @lift 0046AB50
// @this ecx
// @class basic_stringbuf
// @branches 22
// @indirect 0
void basic_stringbuf__vslot11_009B22EC(basic_stringbuf *self, uint32_t *out,
                                      uint32_t p08, uint32_t p0C, uint32_t p10,
                                      uint32_t p14, uint32_t p18, uint32_t p1C,
                                      uint32_t p20, uint32_t p24)
{
    (void)p08; (void)p18; (void)p1C; (void)p20;
    int32_t lo = (int32_t)p14 + (int32_t)p0C;             // 0046AB5B..63
    int32_t hi = ((int32_t)p14 < 0 ? -1 : 0) + (int32_t)p10; // 0046AB6A adc
    int32_t window = 0;

    {
        int32_t put = *(int32_t *)self->putCurPtr;         // 0046AB5D
        if (put != 0 && self->seekHigh < put)             // 0046AB74 jae
            self->seekHigh = put;                        // 0046AB76
    }
    if ((uint32_t)lo == (uint32_t)(uintptr_t)g_streamWordA &&
        (uint32_t)hi == (uint32_t)(uintptr_t)g_streamWordB) // 0046AB89 je
        goto L_0046AC6A;

    if (p24 & 1) {                                       // 0046AB93 je
        int32_t win = *(int32_t *)self->getCurPtr;
        window = win;
        if (win != 0) {
            int64_t pos = ((int64_t)hi << 32) | (uint32_t)lo;
            int32_t span = (self->seekHigh - *(int32_t *)self->field08Ptr) >> 1;
            if (pos > (int64_t)span)                      // 0046ABC3 jg
                goto L_0046AC5C;
            if (pos < (int64_t)span)                      // 0046ABC9 jl
                goto L_0046ABD3;
            if ((uint32_t)lo > (uint32_t)span)            // 0046ABCD ja
                goto L_0046AC5C;
L_0046ABD3:
            {
                int32_t delta = ((*(int32_t *)self->field08Ptr - window) >> 1) + lo;
                *(int32_t *)self->getCountPtr -= delta;      // 0046ABDE
                *(int32_t *)self->getCurPtr += delta * 2;  // 0046ABE3..E6
                if (!(p24 & 2))                          // 0046ABEC je
                    goto L_0046AC6A;
                {
                    int32_t p = *(int32_t *)self->putCurPtr;
                    if (p == 0)                          // 0046ABF5
                        goto L_0046AC6A;
                    int32_t e = *(int32_t *)self->putCountPtr;
                    int32_t win2 = *(int32_t *)self->getCurPtr;
                    int32_t n = p + 2 * e;
                    *(int32_t *)self->putCurPtr = win2;    // 0046AC07
                    *(int32_t *)self->putCountPtr = (n - win2) >> 1; // 0046AC10
                }
                goto L_0046AC6A;
            }
        }
    }
    if (p24 & 2) {                                       // 0046AC18 je
        int32_t p = *(int32_t *)self->putCurPtr;           // 0046AC1A
        window = p;
        if (p != 0) {
            int64_t pos = ((int64_t)hi << 32) | (uint32_t)lo;
            int32_t span = (self->seekHigh - *(int32_t *)self->field08Ptr) >> 1;
            if (pos > (int64_t)span)                      // 0046AC3D jg
                goto L_0046AC5C;
            if (pos < (int64_t)span)                      // 0046AC3F jl
                goto L_0046AC45;
            if ((uint32_t)lo > (uint32_t)span)            // 0046AC43 ja
                goto L_0046AC5C;
L_0046AC45:
            {
                int32_t delta = ((*(int32_t *)self->field08Ptr - window) >> 1) + lo;
                *(int32_t *)self->putCountPtr -= delta;      // 0046AC50
                *(int32_t *)self->putCurPtr += delta * 2;  // 0046AC55..58
            }
            goto L_0046AC6A;
        }
    }
    goto L_0046AC6A;

L_0046AC5C:                                              // 0046AC5C
    lo = (int32_t)(uintptr_t)g_streamWordA;
    // 0046AC62 (fallthrough from 0046AC5C)
    hi = (int32_t)(uintptr_t)g_streamWordB;

L_0046AC6A:                                              // 0046AC6A
    out[0] = (uint32_t)lo;
    out[1] = (uint32_t)hi;
    out[2] = 0;
    out[3] = 0;
    out[4] = 0;
}
    }
}
