#pragma once
// ---------------------------------------------------------------------------
// num_get_io9.h - num_get continuation (B04-std cont-io9).
//
// Three entries that are 7 instructions longer than rows already reconstructed
// in cont-io8.  Each of them starts before its cont-io8 row and falls into it:
//
//   0x008B55EB  = prefix [0x008B55EB,0x008B5600) + 0x008B5600 (cont-io8)
//   0x008BC7BF  = prefix [0x008BC7BF,0x008BC7D4) + 0x008BC7D4 (cont-io8)
//   0x008BD69A  = prefix [0x008BD69A,0x008BD6AF) + 0x008BD6AF (cont-io8)
//
// The prefix compares a flag and a counter and writes one '0' character
// through the frame's output cursor.  The rest of each row is the cont-io8
// reconstruction, called by name - nothing is duplicated here.  The exact
// extent relations are documented in num_get_io9.cpp and
// SELFCHECK-fragment.md.
//
// The frame/parser ABI is cont-io8's; its header is carried over next to this
// one (mkdx/std/num_get_io8.h) so this fragment compiles standalone.
// ---------------------------------------------------------------------------
#include "mkdx/std/num_get_io8.h"
namespace mkdx {
    namespace stdx {
// --- this continuation ------------------------------------------------------
// The three superset entries.  Same frame and parser as the delegated row.
void num_get__member_008B55EB(NumGetFrameB5600 &f, NumGetParserIo8 &p);
void num_get__member_008BC7BF(NumGetFrameBC7D4 &f, NumGetParserIo8 &p);
void num_get__member_008BD69A(NumGetFrameBC7D4 &f, NumGetParserIo8 &p);
    }
}
