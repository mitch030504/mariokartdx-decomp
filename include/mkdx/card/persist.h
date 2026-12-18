// ---------------------------------------------------------------------------
// persist.h - bookkeeping persistence: the timestamp record rings.
//
// Layout from docs/plans/re/coin-bookkeeping.md: the 0x9B0-byte bookkeeping
// body holds two 20-record rings of 0x28-byte timestamp records, ring A at
// +0x50 and ring B at +0x458, plus header/tail statistics.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/card/Common.h"

// One 0x28-byte timestamp record (coin-bookkeeping.md section 3).
struct BookkeepingRecord {
    uint32_t index;       // +0x00  error index 0..0x6E
    uint32_t year;        // +0x04  tm_year + 1900
    uint32_t month;       // +0x08  tm_mon + 1
    uint32_t day;         // +0x0C
    uint32_t hour;        // +0x10
    uint32_t minute;      // +0x14
    uint32_t time_lo;     // +0x18  time_t low
    uint32_t time_hi;     // +0x1C  time_t high
    uint32_t residue0;    // +0x20  opaque stack residue, not a counter
    uint32_t residue1;    // +0x24  opaque stack residue, never written
};

// The dumpable part of the bookkeeping object (first 0x9B0 bytes).
struct Bookkeeping {
    uint8_t _reserved_0000[0x50];       // +0x0000..0x0050
    BookkeepingRecord ringA[20];       // +0x0050  newest at [0], oldest at [19]
    uint8_t _reserved_0370[0xE8];       // +0x0370..0x0458
    BookkeepingRecord ringB[20];       // +0x0458  newest at [0], oldest at [19]
    uint8_t _reserved_0778[0x238];      // +0x0778..0x09B0
};

void ShiftAndInsertTimestampRecord(Bookkeeping *book,
                                   const BookkeepingRecord *record,
                                   int cursor); // 0x006000D0
