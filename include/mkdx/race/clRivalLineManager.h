// ---------------------------------------------------------------------------
// clRivalLineManager.h - line data owner, [0x00EAD0E8]
//
// cont-ai fragment: the parent's header plus the loader entry point
// (00433490, reconstructed in this slice) and the shared-tail entries it
// hands off to. Those tails are separate functions in the partition:
//   0x00433526  mid_entry_of_00433490_00433526
//   0x004337D3  mid_entry_of_00433490_004337D3
//   0x004337DF  alias_of_prng_mod1000_record_shuffle_00433518_004337DF
//   0x004337F0  record44_build_index_004337F0
// ---------------------------------------------------------------------------
#pragma once

#include "race_common.h"

namespace mkdx {
class LineRecord;

// Base line manager: the shared ctor/dtor of clLineManager (0x4315E0 /
// 0x4316A0, outer groups).
class clLineManager {
public:
    clLineManager();                    // 0x004315E0
    ~clLineManager();                   // 0x004316A0
    bool BeginRecord(mkdx::LineRecord*); // recovered from clLineManager.cpp
    void ResetSlots(); // recovered from clLineManager.cpp
};

// clRivalLineManager - [0x00EAD0E8], allocation size 0x2BC. NOTE: the
// allocated singleton has no vtable installed at +0x00 (the ctor zeroes it);
// the vtable-carrying object is the manager that owns it.
class clRivalLineManager : public mkdx::clLineManager {
public:
    clRivalLineManager();               // 0x00433930 (this in ESI)
    ~clRivalLineManager();             // declared only: slot 0 is Destroy below
    clRivalLineManager *Destroy(bool deleteThis); // 0x00433990 (this in ECX, ret 4)
    void Init();                        // 0x00433A20 (slot 2)

    void *field_00;                     // +0x0000  source of the 0xAB-dword copy
    void *field_04;                     // +0x0004  set to global+8 by Init
    uint8_t pad_0008[0x2AC];             // +0x0008  line tables (0xAB dwords copied)
    int32_t loadState;                  // +0x02B4  2 = loaded
    int32_t refCount;                   // +0x02B8
};

// Small slot object at the end of the line manager (0x888F70).
class clLineSlot {
public:
    void Clear();                       // 0x00888F70
    uint32_t field_00;                  // +0x00
    uint32_t field_04;                  // +0x04
};

// Global teardown when the reference count reaches zero (0x00433C40).
void ReleaseLineManagerGlobals();

extern clRivalLineManager *g_raceLineData;   // 0x00EAD0E8

// Helpers outside this group.
void LineManagerBaseCtor(void *object);     // 0x004315E0
void LineManagerBaseDtor(void *object);     // 0x004316A0
void LineDataRelease(void *object);          // 0x00433870

// cont-ai: the loader and its shared tails.
void LoadLineTables(clRivalLineManager *manager);   // 0x00433490
int32_t BuildRecord44Index(void *record, int32_t index); // 0x004337F0
void LineTableBuildContinuation(int32_t cursor, int32_t offset3C, int32_t offset80,
                                int32_t offsetC4, int32_t offsetNeg4C,
                                int32_t iterations);    // 0x00433526
void LineTableMarkLoaded(clRivalLineManager *lineData); // 0x004337D3
void LineTableReturn();                              // 0x004337DF

} // namespace mkdx
