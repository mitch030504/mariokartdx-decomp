// ---------------------------------------------------------------------------
// FontLocal.cpp - FontLocal resource map, reconstructed from the lift.
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Every function carries // @lift <VA>. The original ABI is preserved in the
// @this annotation where it is not the MSVC thiscall default (several entries
// take the object on the stack or in ESI).
// ---------------------------------------------------------------------------
#include "mkdx/shape/FontLocal.h"
#include <cstring>
#include "mkdx/shape/shape_common.h"
namespace mkdx::shape {
// ===========================================================================
// TreeMap - the MSVC std::map at FontLocal+0x2C
// ===========================================================================
// @lift 00889040
// @this esi   (map base; the lift copies ECX to ESI)
// @class TreeMap
// @branches 5
// @indirect 0
MapNode *TreeMap::find(uint32_t key)
{
    MapNode *header = this->header;
    MapNode *node = header->parent;          // root
    MapNode *candidate = header;
    while (!node->isNil) {
        if (node->key >= key) {
            candidate = node;
            node = node->left;
        } else {
            node = node->right;
        }
    }
    return candidate;
}
// @lift 008890B0
// @this esi   (map base; the caller also passes the map in ESI)
// @class TreeMap
// @branches 11
// @indirect 0
// Erase [first, last) from the tree; returns the iterator after the range.
MapNode *TreeMap::clearSubtree(MapNode *first, MapNode *last)
{
    MapNode *header = this->header;
    if (first == header->left && last == header) {
        // Whole tree: destroy every node and reset the header to empty.
        tree_destroy_subtree(header->parent);        // 0x008893E0
        header->parent = header;
        header->left = header;
        header->right = header;
        this->size = 0;
        return header;
    }

    MapNode *next = first;
    while (next != last) {
        if (!next->isNil && next->right != nullptr && !next->right->isNil) {
            // successor in the left-most node of the right subtree
            MapNode *p = next->right;
            while (!p->left->isNil)
                p = p->left;
            next = p;
        } else {
            MapNode *p = next->parent;
            while (!p->isNil && next == p->right) {
                next = p;
                p = p->parent;
            }
            next = p;
        }
        tree_rebalance(this, &first, next);          // 0x00889170
        first = next;
    }
    return first;
}
// ===========================================================================
// FontLocal
// ===========================================================================
// @lift 008887D0
// @this esi   (the object is passed on the stack, [ebp+8]; ret 4)
// @class FontLocal
// @branches 0
// @indirect 0
FontLocal::FontLocal()
{
    field04 = 0;
    field08 = 0;
    entryCount = 0;
    field10 = 0;
    field14 = 0;
    field18 = 0;
    field1C = 0;
    field20 = 0;
    field24 = 0;
    field28 = 0;
    field34 = 0;

    // Sentinel node of the map (0x00889550 - catalog calls it
    // bad_alloc__vtable_init; the body initialises a tree header instead).
    mapHeader = static_cast<MapNode *>(tree_headnode_create());
    mapHeader->left = mapHeader;
    mapHeader->parent = mapHeader;
    mapHeader->right = mapHeader;
    mapHeader->sentinel38 = 1;
    mapHeader->isNil = 1;

    entryTable = nullptr;
}
// @lift 00888910
// @this ebx   (the object is passed on the stack, [ebp+8]; ret 4)
// @class FontLocal
// @branches 5
// @indirect 2
// @extra 0x2C,0x30 (map header reached through lea)
FontLocal::~FontLocal()
{
    // Destroy the 0x14-byte entries first (their at +0 word only is cleared).
    if (entryTable != nullptr && static_cast<int32_t>(entryCount) > 0) {
        for (uint32_t i = 0; i < entryCount; ++i) {
            uint32_t *entry = reinterpret_cast<uint32_t *>(entryTable + i * 0x14);
            if (*entry != 0)
                *entry = 0;
        }
    }

    if (entryTable != nullptr) {
        uint32_t allocated = *reinterpret_cast<uint32_t *>(entryTable - 4);
        __ArrayUnwind(entryTable, 0x14, allocated,
                      reinterpret_cast<void (*)(void *)>(0x00889C90));
        --g_liveBlockCount;
        g_freeFunction(entryTable - 4);
        entryTable = nullptr;
    }

    // Destroy the map and its sentinel.
    MapNode *header = mapHeader;
    reinterpret_cast<TreeMap *>(&mapField2C)->clearSubtree(header->left, header);
    --g_liveBlockCount;
    g_freeFunction(header);
}
// @lift 00888870
// @this esi   (this arrives in ECX; the delete flag is [ebp+8])
// @class FontLocal
// @branches 1
// @indirect 1
FontLocal *FontLocal::Delete(bool deleteThis)
{
    this->~FontLocal();
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_freeFunction(this);
    }
    return this;
}
// @lift 00888A00
// @this ecx
// @class FontLocal
// @branches 1
// @indirect 0
// @extra 0x2C,0x30 (map header reached through lea)
// @delegated 0x04,0x08,0x0C (ECX reused as node / output pointer)
// Reads the four metrics of one map entry; false when the key is absent.
bool FontLocal::GetMetrics(uint32_t key, uint32_t *out)
{
    MapNode *it = reinterpret_cast<TreeMap *>(&mapField2C)->find(key);
    if (it == mapHeader)
        return false;
    out[0] = it->metric0;
    out[1] = it->metric1;
    out[2] = it->metric2;
    out[3] = it->metric3;
    return true;
}
// @lift 00888A50
// @this ecx
// @class FontLocal
// @branches 0
// @indirect 0
uint32_t FontLocal::Slot2()
{
    return *reinterpret_cast<uint32_t *>(field18 + 8);
}
// @lift 00888A60
// @this ecx
// @class FontLocal
// @branches 0
// @indirect 0
uint32_t FontLocal::Slot3()
{
    return *reinterpret_cast<uint32_t *>(field18 + 0x0C);
}
// @lift 00888A70
// @this ecx
// @class FontLocal
// @branches 0
// @indirect 0
uint32_t FontLocal::Slot4()
{
    return *reinterpret_cast<uint32_t *>(field18);
}
// @lift 00888A80
// @this ecx
// @class FontLocal
// @branches 2
// @indirect 0
// @extra 0x2C,0x30 (map header reached through lea)
uint32_t FontLocal::Slot5(uint32_t key)
{
    MapNode *it = reinterpret_cast<TreeMap *>(&mapField2C)->find(key);
    if (it == mapHeader)
        return 0;
    return it->value24;
}
// @lift 00888AC0
// @this ecx
// @class FontLocal
// @branches 2
// @indirect 0
// @extra 0x2C,0x30 (map header reached through lea)
uint32_t FontLocal::Slot6(uint32_t key)
{
    MapNode *it = reinterpret_cast<TreeMap *>(&mapField2C)->find(key);
    if (it == mapHeader)
        return 0;
    return it->value28;
}
// @lift 00888B00
// @this ecx
// @class FontLocal
// @branches 2
// @indirect 0
// @extra 0x2C,0x30 (map header reached through lea)
uint32_t FontLocal::Slot7(uint32_t key)
{
    MapNode *it = reinterpret_cast<TreeMap *>(&mapField2C)->find(key);
    if (it == mapHeader)
        return 0;
    return it->value2C;
}
// @lift 00888B40
// @this esi   (ESI = ECX at entry)
// @class FontLocal
// @branches 1
// @indirect 1
// @delegated 0x00 (vtable pointer; implicit in C++)
uint32_t FontLocal::Slot8()
{
    if (!IsReady())                 // vtable[0x58]
        return 0;
    return *reinterpret_cast<uint32_t *>(field18);
}
// @lift 00888B60
// @this esi   (ESI = ECX at entry)
// @class FontLocal
// @branches 1
// @indirect 1
// @delegated 0x00 (vtable pointer; implicit in C++)
uint32_t FontLocal::Slot9()
{
    if (!IsReady())                 // vtable[0x58]
        return 0;
    return *reinterpret_cast<uint32_t *>(field14);
}
// @lift 00888B80
// @this ecx
// @class FontLocal
// @branches 0
// @indirect 0
uint32_t FontLocal::Slot10()
{
    return *reinterpret_cast<uint32_t *>(field18 + 0x10);
}
// @lift 00888B90
// @this esi   (ESI = ECX at entry)
// @class FontLocal
// @branches 1
// @indirect 1
// @delegated 0x00 (vtable pointer; implicit in C++)
uint32_t FontLocal::Slot11(uint32_t index)
{
    if (!IsReady())                 // vtable[0x58]
        return 0;
    return *reinterpret_cast<uint32_t *>(field14 + index * 4 + 0x1C);
}
// @lift 00888BC0
// @this esi   (ESI = ECX at entry)
// @class FontLocal
// @branches 1
// @indirect 1
// @delegated 0x00 (vtable pointer; implicit in C++)
uint32_t FontLocal::Slot12(uint32_t index)
{
    if (!IsReady())                 // vtable[0x58]
        return 0;
    return *reinterpret_cast<uint32_t *>(field14 + index * 4 + 0x2C);
}
// @lift 00888BF0
// @this ecx
// @class FontLocal
// @branches 1
// @indirect 2
// @delegated 0x00 (vtable pointer; implicit in C++)
// @extra 0x2C,0x30 (map header reached through lea)
// Samples four values for `key`. Absent key: the neutral values (0,0,1,1).
// The found path converts two virtual results to float scales x/y, then
// computes the four outputs from the entry's metrics (m0..m3), the pair sums
// (m2+m0, m3+m1) and the double constant at 0x00A177D8.
// NOTE: the x87 operand order of the FDIVP/FDIVRP pairs is not established;
// the expressions below keep the operands in the order the lift uses.
void FontLocal::Slot13(uint32_t key, float *out0, float *out1, float *out2,
                       float *out3)
{
    MapNode *it = reinterpret_cast<TreeMap *>(&mapField2C)->find(key);
    if (it == mapHeader) {
        *out0 = 0.0f;
        *out1 = 0.0f;
        *out2 = 1.0f;
        *out3 = 1.0f;
        return;
    }

    const float x = static_cast<float>(static_cast<int32_t>(Slot2()));
    const float y = static_cast<float>(static_cast<int32_t>(Slot3()));
    const uint32_t *m = &it->metric0;        // edi = it + 0x14

    *out0 = (static_cast<float>(static_cast<int32_t>(m[0])) - static_cast<float>(g_metricBias)) / x;
    *out1 = (static_cast<float>(static_cast<int32_t>(m[1])) - static_cast<float>(g_metricBias)) / y;
    *out2 = (static_cast<float>(static_cast<int32_t>(m[2] + m[0])) + static_cast<float>(g_metricBias)) / x;
    *out3 = (static_cast<float>(static_cast<int32_t>(m[3] + m[1])) + static_cast<float>(g_metricBias)) / y;
}
// @lift 00888CC0
// @this ecx
// @class FontLocal
// @branches 0
// @indirect 0
uint32_t FontLocal::Slot14(uint32_t index)
{
    uint32_t *pairs = reinterpret_cast<uint32_t *>(field1C);
    return pairs[index * 2 + 1] + field28;
}
// @lift 00888CE0
// @this esi   (ESI = ECX at entry)
// @class FontLocal
// @branches 2
// @indirect 0
// @extra 0x2C,0x30 (map header reached through lea)
int32_t FontLocal::Slot15(uint32_t key)
{
    MapNode *it = reinterpret_cast<TreeMap *>(&mapField2C)->find(key);
    if (it == mapHeader)
        return -1;
    return static_cast<int32_t>(it->value24);
}
// @lift 00888D50
// @this ecx
// @class FontLocal
// @branches 0
// @indirect 0
uint32_t FontLocal::Slot16(uint32_t index)
{
    return reinterpret_cast<uint32_t *>(entryTable)[index * 5];
}
// @lift 00888D20
// @this esi   (ESI = ECX at entry)
// @class FontLocal
// @branches 0
// @indirect 1
// @delegated 0x00 (vtable pointer; implicit in C++)
uint32_t FontLocal::Slot17(uint32_t id)
{
    return reinterpret_cast<uint32_t *>(entryTable)[SlotKey(id) * 5];
}
// @lift 00888D70
// @this ecx
// @class FontLocal
// @branches 0
// @indirect 0
// @delegated 0x04,0x08,0x0C,0x10 (ECX reused for the source entry)
void FontLocal::Slot18(uint32_t index, const void *entry)
{
    uint32_t *dst = reinterpret_cast<uint32_t *>(entryTable + index * 0x14);
    const uint32_t *src = static_cast<const uint32_t *>(entry);
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
}
// @lift 00888DB0
// @this ecx
// @class FontLocal
// @branches 1
// @indirect 0
// @extra 0x2C,0x30 (map header reached through lea)
bool FontLocal::Slot19(uint32_t key, uint32_t *out)
{
    (void)out;      // the original never writes through the second argument
    MapNode *it = reinterpret_cast<TreeMap *>(&mapField2C)->find(key);
    if (it == mapHeader)
        return false;
    return reinterpret_cast<uintptr_t>(it) + 0x10 != 0;
}
// @lift 00888E00
// @class FontLocal
// @branches 7
// @indirect 0
// @this ebx   (the object is passed on the stack, [ebp+8], with the data at
//              [ebp+0xC] and the size at [ebp+0x10]; the lift copies ecx to ebx)
// Parses a "BFNT" font resource: fills the header members and builds the
// 0x14-byte entry table.
bool FontLocal::Slot20(const uint8_t *data, uint32_t count)
{
    field04 = reinterpret_cast<uint32_t>(data);
    field08 = count;
    field10 = count;
    if (data == nullptr || data[0] != 'B' || data[1] != 'F' ||
        data[2] != 'N' || data[3] != 'T')
        return false;

    field14 = reinterpret_cast<uint32_t>(data + 4);
    field18 = field14 + 0x38;
    field1C = field18 + 0x28;

    const uint32_t elements = *reinterpret_cast<uint32_t *>(field18 + 0x10);
    const uint32_t blockBase = field1C + elements * 8;
    entryCount = elements;
    field20 = blockBase;
    field24 = blockBase + 4;
    field28 = field24 + *reinterpret_cast<uint32_t *>(blockBase) * 5 * 8;

    for (uint32_t i = 0; i < elements; ++i) {
        uint32_t block[10];
        std::memcpy(block, reinterpret_cast<void *>(field24 + i * 0x28), sizeof(block));
        parse_metrics(block);                   // 0x00888F90
        std::memcpy(reinterpret_cast<void *>(field24 + i * 0x28), block, sizeof(block));
    }

    uint8_t *table = static_cast<uint8_t *>(operator_new(entryCount * 0x14 + 4));
    entryTable = table;
    if (table != nullptr) {
        *reinterpret_cast<uint32_t *>(table) = entryCount;
        __ArrayConstruct(table + 4, 0x14, entryCount,
                         reinterpret_cast<void (*)(void *)>(0x00892D20));
        entryTable = table + 4;
    }
    return true;
}
// @lift 00888F80
// @this ecx
// @class FontLocal
// @branches 0
// @indirect 0
bool FontLocal::IsReady()
{
    return field04 != 0;
}
}
