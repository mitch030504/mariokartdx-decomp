// ---------------------------------------------------------------------------
// FontLocal.h - FontLocal resource map (group FontLocal, 26 functions)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// FontLocal owns a red-black tree keyed by a 32-bit id (map at +0x2C, MSVC
// std::map shape) and a flat table of 0x14-byte entries at +0x3C. The tree
// nodes carry four glyph metrics at +0x14..+0x20. The type corpus has no
// entry for this class, so every member name below is descriptive (LIKELY);
// the offsets come straight from the lift.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

namespace mkdx::shape {

// Node of the MSVC std::map at FontLocal+0x2C. Layout read from the lift:
// find (0x00889040) walks left/right through +0x00/+0x08 and compares the key
// at +0x0C; +0x39 is the nil marker.
struct MapNode {
    MapNode *left;          // +0x00
    MapNode *parent;        // +0x04
    MapNode *right;         // +0x08
    uint32_t key;           // +0x0C
    uint32_t value10;       // +0x10
    uint32_t metric0;       // +0x14
    uint32_t metric1;       // +0x18
    uint32_t metric2;       // +0x1C
    uint32_t metric3;       // +0x20
    uint32_t value24;       // +0x24
    uint32_t value28;       // +0x28
    uint32_t value2C;       // +0x2C
    uint8_t pad30[8];       // +0x30
    uint8_t sentinel38;        // +0x38
    uint8_t isNil;          // +0x39
};

// MSVC std::map header as seen by the tree helpers. FontLocal stores it at
// +0x2C (field00) / +0x30 (header).
struct TreeMap {
    uint32_t field00;       // +0x00
    MapNode *header;        // +0x04
    uint32_t size;          // +0x08

    MapNode *find(uint32_t key);                        // 0x00889040
    MapNode *clearSubtree(MapNode *first, MapNode *last); // 0x008890B0
};

class FontLocal {
public:
    FontLocal();                            // 0x008887D0
    ~FontLocal();                           // 0x00888910
    FontLocal *Delete(bool deleteThis);     // 0x00888870 (vtable slot 0)

    // Virtual interface, vtable 0x00A14704. Slot numbers are the catalog's
    // (FontLocal__vslotN_00A14704); the slot at +0x58 (22) is the predicate
    // the other slots call through the vtable.
    virtual uint32_t Slot2();               // 0x00888A50
    virtual uint32_t Slot3();               // 0x00888A60
    virtual uint32_t Slot4();               // 0x00888A70
    virtual uint32_t Slot5(uint32_t key);   // 0x00888A80
    virtual uint32_t Slot6(uint32_t key);   // 0x00888AC0
    virtual uint32_t Slot7(uint32_t key);   // 0x00888B00
    virtual uint32_t Slot8();               // 0x00888B40
    virtual uint32_t Slot9();               // 0x00888B60
    virtual uint32_t Slot10();              // 0x00888B80
    virtual uint32_t Slot11(uint32_t index); // 0x00888B90
    virtual uint32_t Slot12(uint32_t index); // 0x00888BC0
    virtual void Slot13(uint32_t key, float *out0, float *out1, float *out2,
                        float *out3);   // 0x00888BF0
    virtual uint32_t Slot14(uint32_t index); // 0x00888CC0
    virtual int32_t Slot15(uint32_t key);    // 0x00888CE0
    virtual uint32_t Slot16(uint32_t index); // 0x00888D50
    virtual uint32_t Slot17(uint32_t id);    // 0x00888D20
    virtual void Slot18(uint32_t index, const void *entry); // 0x00888D70
    virtual bool Slot19(uint32_t key, uint32_t *out); // 0x00888DB0
    virtual bool Slot20(const uint8_t *data, uint32_t count); // 0x00888E00
    virtual bool Slot22();                  // 0x00888F80

    // Non-virtual helpers of this unit.
    bool GetMetrics(uint32_t key, uint32_t *out); // 0x00888A00
    uint32_t SlotKey(uint32_t id);           // virtual, vtable +0x3C
    bool IsReady();                         // 0x00888F80

    uint32_t field04;       // +0x04
    uint32_t field08;       // +0x08
    uint32_t entryCount;    // +0x0C  number of 0x14-byte entries
    uint32_t field10;       // +0x10
    uint32_t field14;       // +0x14
    uint32_t field18;       // +0x18
    uint32_t field1C;       // +0x1C
    uint32_t field20;       // +0x20
    uint32_t field24;       // +0x24
    uint32_t field28;       // +0x28
    uint32_t mapField2C;    // +0x2C  std::map header start (see TreeMap)
    MapNode *mapHeader;     // +0x30  std::map sentinel (= TreeMap::header)
    uint32_t field34;       // +0x34
    uint32_t field38;       // +0x38
    uint8_t *entryTable;    // +0x3C  0x14-byte entries
};

} // namespace mkdx::shape
