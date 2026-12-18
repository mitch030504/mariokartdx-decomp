// ---------------------------------------------------------------------------
// clLineManager.h - line manager (vtable 0x009A0180): one array of 0x44-byte
// slots at +0x04, scalar/float parameters after it, and the 0x009A0180
// lifecycle routines.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once
#include "mkdx/core/Common.h"
#include "mkdx/core/HandleBase.h"   // shared GuestString view
namespace mkdx {
// Slot array owned by clLineManager: 0x44-byte slots and the live count.
class LineRecordArray {
public:
    u8 data[0x2A8];            // +0x00  slots of 0x44 bytes
    s32 count;                 // +0x2A8
};
// One record returned by clLineManager::FindRecord.
class LineRecord {
public:
    u8 pad00[4];
    void *field04;             // +0x04  name text
    union { s32 field08; s32 remain08; }; // +0x08
    u8 pad0C[4];
    u8 flag10;                 // +0x10
};
// Line manager object. Integer members are the ones the lifts reach with
// explicit offsets; the float members at +0x10..+0x5C are zeroed by the
// initialisers.
class clLineManager {
public:
    void InitFields();                   // 0x004315E0 (object in EAX)
    void Finalize();                     // 0x004316A0 (object in ECX)
    void *Release(bool deleting);        // 0x00431670 (object in ECX)
    void ReleaseArrayIfSet();            // 0x00431890 (object in ECX)
    void ReleaseArrayContents();         // 0x004318B0 (edi = &array)
    bool CanBegin(const char *name);     // 0x00431710 (object in ECX)
    void *FindRecord(GuestString *name); // 0x00460400 (body pending)
    bool BeginRecord();                  // 0x00432260 (body pending)
    bool BeginRecord(LineRecord *record);  // 0x00432260 (record overload used by clLineManager.cpp)
    void ResetSlots();                   // 0x004317C0
    // Virtual slot 3 dispatch through the modelled vtable word at +0x00.
    void VFunc3()
    {
        reinterpret_cast<void (*)(void *)>(((void **)vtable)[3])(this);
    }

    void *vtable;             // +0x00
    LineRecordArray *array;   // +0x04
    s32 field08;              // +0x08
    s32 field0C;              // +0x0C
    float field10;            // +0x10
    float field14;            // +0x14
    float field18;            // +0x18
    float field1C;            // +0x1C
    float field20;            // +0x20
    float field24;            // +0x24
    float field28;            // +0x28
    float field2C;            // +0x2C
    float field30;            // +0x30
    float field34;            // +0x34
    float field38;            // +0x38
    float field3C;            // +0x3C
    float field40;            // +0x40
    float field44;            // +0x44
    float field48;            // +0x48
    float field4C;            // +0x4C
    float field50;            // +0x50
    float field54;            // +0x54
    float field58;            // +0x58
    float field5C;            // +0x5C
};
// The line-manager registry singleton.
extern clLineManager *g_lineManager;     // 0x00EC29D0
// 0x00404BA0 - std::string::assign(const char*, size_t); destination in ECX.
void StringAssign(void *dst, const char *text, size_t length);
// One 0x44-byte slot of LineRecordArray: a heap array of 0x28-byte elements
// and the element count.
class LineSlot {
public:
    void *elements;            // +0x00
    s32 count;                 // +0x04
    float accum08;             // +0x08
    u8 pad0C[0x30];
    u8 flag3C;                 // +0x3C
};
// One 0x28-byte element of a LineSlot array (a position/orientation record).
class LineElement {
public:
    float f00;                 // +0x00
    float f04;                 // +0x04
    float f08;                 // +0x08
    float f0C;                 // +0x0C
    float f10;                 // +0x10
    float f14;                 // +0x14
    float f18;                 // +0x18
    float f1C;                 // +0x1C
    float f20;                 // +0x20
    u16 f24;                   // +0x24
    u16 f26;                   // +0x26
};
// Output of LineLookupTriple (0x0068DFD0): three records looked up by name.
class LineTriple {
public:
    u8 pad00[0xC];
    void *rec0;                // +0x0C
    void *rec1;                // +0x10
    void *rec2;                // +0x14
};
// Name block reached through LineRecord::field04 in 0x00432260: a "LINE"
// magic, a version, the entry count and the 0x28-byte entries at +0x10.
class LineNameBlock {
public:
    char magic[4];             // +0x00  "LINE"
    u32 version;               // +0x04
    u8 pad08[4];
    s32 entryCount;            // +0x0C
    u8 entries[0];             // +0x10
};
// One 0x28-byte source entry copied by 0x00432260.
class LineEntry {
public:
    float f00;                 // +0x00
    float f04;                 // +0x04
    float f08;                 // +0x08
    float f0C;                 // +0x0C
    float f10;                 // +0x10
    float f14;                 // +0x14
    float f18;                 // +0x18
    float f1C;                 // +0x1C
    float f20;                 // +0x20
    u16 f24;                   // +0x24
    u16 f26;                   // +0x26  slot index
};
// Node of the record map behind FindRecord (std::map<std::string, LineRecord*>):
// tree links, the key string at +0x0C and the mapped value at +0x28.
class LineMapNode {
public:
    LineMapNode *left;         // +0x00
    LineMapNode *parent;       // +0x04
    LineMapNode *right;        // +0x08
    GuestString key;           // +0x0C  (size +0x1C, capacity +0x20)
    void *value;               // +0x28
};
// Owner consulted while BeginRecord copies element transforms.
extern void *g_lineRecordOwner;          // 0x00EAEE84
// IAT slot used to copy one 0x28-byte entry into the caller's temporary.
extern void (*g_copyLineEntry)(void *dst, u32 size, const void *src); // 0x009434F8
// Map helpers of 0x00460400 (bodies outside this continuation).
LineMapNode *MapLowerBound(void *map, GuestString *key);      // 0x00460BD0
int StringCompareN(const char *a, const char *b, size_t n);    // 0x00429D30
void StringCopyCtor(void *dst, const void *src);               // 0x004047D0
void *MapKeyAlloc(void *map, GuestString *key);                // 0x00461390
void MapInsertNode(void *map, void *hint, void *node);         // 0x00461080
void WorkerThreadTeardown(void *object);                       // 0x008494D0
void *CrtFileHelper(const char *text);                         // 0x00849420 (argument in EAX)
// 0x0068DFD0 - looks three names up in the line-manager registry and stores
// the records at out+0x0C/0x10/0x14. First name in EDX, the other two on the
// stack, out in EDI; ret 8.
void LineLookupTriple(const char *a, const char *b, const char *c, LineTriple *out);
}
