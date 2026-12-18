// ---------------------------------------------------------------------------
// persist.cpp - see include/mkdx/card/persist.h.
// ---------------------------------------------------------------------------
#include "mkdx/card/persist.h"
// 0x006000D0 - shift both 20-record rings down by one record and insert the
// new record at the head of each (ring B first, then ring A).
// @lift 006000D0
// @this none  (the bookkeeping object is the first stack argument)
// @branches 2
// @indirect 0
void ShiftAndInsertTimestampRecord(Bookkeeping *book,
                                   const BookkeepingRecord *record,
                                   int)
{
    for (int i = 19; i > 0; --i)
        book->ringB[i] = book->ringB[i - 1];
    book->ringB[0] = *record;

    for (int i = 19; i > 0; --i)
        book->ringA[i] = book->ringA[i - 1];
    book->ringA[0] = *record;
}
