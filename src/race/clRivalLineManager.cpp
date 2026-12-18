// ---------------------------------------------------------------------------
// clRivalLineManager.cpp - the line-data singleton, reconstructed from the
// lift. cont-ai fragment: 00433490 (the loader entry point). The other five
// functions of the group are in the parent batch's reconstruction.
// ---------------------------------------------------------------------------
#include "clRivalLineManager.h"
namespace mkdx {
// 0x00433930 - constructor: base ctor, then create the global line data on
// first use and reference-count it. Original ABI: this in ESI, returns it.
// @lift 00433930
// @this esi
// @class clRivalLineManager
// @branches 2
// @indirect 0
// @extra 0x00,0x04,0x2B4,0x2B8 (written through the freshly allocated local object, not through @this)
clRivalLineManager::clRivalLineManager()
{
    LineManagerBaseCtor(this);                          // 0x004315E0
    if (g_raceLineData == nullptr) {                     // 0x00EAD0E8
        clRivalLineManager *object =
            static_cast<clRivalLineManager *>(::operator new(0x2BC));
        if (object != nullptr) {
            object->loadState = 0;                       // +0x2B4
            object->refCount = 0;                        // +0x2B8
            object->field_00 = nullptr;                  // +0x00
            object->field_04 = nullptr;                  // +0x04
            g_raceLineData = object;
            ++object->refCount;
            return;
        }
        g_raceLineData = nullptr;
    }
    // NOTE: preserved - the original increments through the (possibly null)
    // global even after a failed allocation (00433987).
    ++g_raceLineData->refCount;
}
// 0x00433990 - deleting destructor (slot 0): drop one reference, free the
// global at zero, then the base destructor; frees itself when flag bit 0 is
// set (ret 4).
// @lift 00433990
// @this esi   (esi = ecx at entry)
// @class clRivalLineManager
// @branches 3
// @indirect 1
// @extra 0x2B8 (refcount accessed through the global, not through @this)
clRivalLineManager *clRivalLineManager::Destroy(bool deleteThis)
{
    field_04 = nullptr;                                 // +0x04
    if (g_raceLineData != nullptr) {
        --g_raceLineData->refCount;
        if (g_raceLineData->refCount <= 0)
            ReleaseLineManagerGlobals();                // 0x00433C40
    }
    LineManagerBaseDtor(this);                          // 0x004316A0
    if (deleteThis & 1) {
        --g_liveBlockCount;
        ::operator delete(this);
    }
    return this;
}
// 0x00433A20 - vtable slot 2: point the manager's line table at the global
// line data (+8) after loading it.
// @lift 00433A20
// @this esi   (esi = ecx at entry)
// @class clRivalLineManager
// @branches 1
// @indirect 0
void clRivalLineManager::Init()
{
    if (g_raceLineData != nullptr) {
        LoadLineTables(g_raceLineData);                 // 0x00433490 (deferred)
        field_04 = static_cast<char *>(static_cast<void *>(g_raceLineData)) + 8; // +0x04
    }
}
// 0x00433C40 - release the global line data: free its tables, zero the
// counters and drop the global.
// @lift 00433C40
// @this none
// @branches 1
// @indirect 1
void ReleaseLineManagerGlobals()
{
    if (g_raceLineData == nullptr)
        return;
    LineDataRelease(g_raceLineData);                    // 0x00433870
    --g_liveBlockCount;
    g_raceLineData->loadState = 0;                       // +0x2B4
    g_raceLineData->refCount = 0;                        // +0x2B8
    ::operator delete(g_raceLineData);
    g_raceLineData = nullptr;
}
// 0x00888F70 - clear the second word of a line slot.
// @lift 00888F70
// @this ecx
// @class clLineSlot
// @branches 0
// @indirect 0
void clLineSlot::Clear()
{
    field_04 = 0;                                       // +0x04
}
// 0x00433490 - loader entry point. If the singleton is not loaded yet, build
// the index of the two existing records, shift the 0xAB-dword table by two
// words and hand off to the shared build loop; when exactly one record was
// buildable it only marks the table loaded.
// @lift 00433490
// @this none   (works on [0xEAD0E8]; the manager argument stays in ESI, saved/restored)
// @branches 3
// @indirect 0
void LoadLineTables(clRivalLineManager *manager)
{
    (void)manager;                                  // only ESI's save/restore uses it
    clRivalLineManager *lineData = g_raceLineData;  // 0x00EAD0E8
    if (lineData->loadState >= 2) {                  // +0x2B4
        LineTableReturn();                          // 0x4337DF shared epilogue
        return;
    }

    int32_t builtCount = 0;
    for (int32_t i = 0; i < 2; ++i) {
        void *record = (&lineData->field_00)[i];     // [base + i*4]
        if (record != nullptr && BuildRecord44Index(record, i) != 0) // 0x4337F0
            ++builtCount;
    }

    // Forward dword copy of 0xAB words from the buffer at +0x00 into +0x08,
    // exactly the guest's rep movsd (kept as a forward loop on purpose).
    int32_t *destination = reinterpret_cast<int32_t *>(lineData->pad_0008); // +0x08
    int32_t *source = static_cast<int32_t *>(lineData->field_00);            // +0x00
    for (int32_t i = 0; i < 0xAB; ++i)
        destination[i] = source[i];

    if (builtCount == 1) {
        LineTableMarkLoaded(lineData);              // 0x4337D3: +0x2B4 = 2
        return;
    }

    // Shared build loop (0x433526) with the pointer offsets it reads from the
    // caller's frame: [ebp-0xC], [ebp-0x10], [ebp-0x14], [ebp-8], [ebp-0x18].
    const int32_t base = reinterpret_cast<int32_t>(lineData);
    LineTableBuildContinuation(base + 0x4C,
                               0x3C - base,
                               0x80 - base,
                               0xC4 - base,
                               -0x4C - base,
                               2);
}
}
