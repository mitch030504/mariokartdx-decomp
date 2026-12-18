// ParamResource.cpp - see include/mkdx/core/ParamResource.h.
#include "mkdx/core/ParamResource.h"
namespace mkdx {
// 0x00831210 - ready when a map owner exists and its first tree has a
// non-empty element.
// @lift 00831210
// @this ecx
// @class ParamResource
// @branches 3
// @indirect 0
bool ParamResource::ParamIsReady()
{
    ParamMap *map = *mapOwner;                 // +0x04 -> [0]
    if (map == nullptr)
        return false;
    ParamMapNode *node = map->header;
    if (node == nullptr)
        return false;
    if (node->key == 0)                        // +0x0C
        return false;
    return true;
}
// 0x008312A0 - publishes the packed data views and registers every element in
// the map at +0x3C.
// @lift 008312A0
// @this edx   (edx = ecx at entry)
// @class ParamResource
// @branches 7
// @indirect 0
// @extra 0x3C (the map is only reached with lea)
bool ParamResource::ParamAttach(ParamData *data)
{
    field2C = data;                            // +0x2C
    field30 = (u8 *)data + 8;                   // +0x30
    u32 count = data->field04 * data->field00;
    field34 = (u32)(field30 + count);           // +0x34
    field38 = (u32 *)((u8 *)field30 + count + data->field00 * 4); // +0x38
    for (u32 i = 0; i < data->field00; ++i) {
        u32 value = field38[i];
        // inline lower-bound walk over the tree at +0x3C (as in the lift)
        ParamMapNode *header = map3C.header;
        ParamMapNode *node = header->right;
        ParamMapNode *last = header;
        while (node->isNil == 0) {
            last = node;
            node = value < node->key ? node->left : node->right;
        }
        ParamMapNode *found = last;
        if (found != header && value < found->key) {
            MapInitHelper();                   // 0x00485F10
            found = ParamInsert(&map3C, value); // 0x00831360
        }
        found->value = i;                      // +0x10
    }
    return true;
}
// 0x00831360 - inserts `key` into the tree (or returns the existing node).
// @lift 00831360
// @this edi   (edi = the map)
// @class ParamMap
// @check manual
// @note tree insert with exception paths; only the entry checks are reconstructed
// @branches 12
// @indirect 0
ParamMapNode *ParamResource::ParamInsert(ParamMap *map, u32 key)
{
    if (map->header == nullptr) {
        MapNodeCreate(nullptr, nullptr, key);   // 0x008919C0
        return nullptr;
    }
    ParamMapNode *node = map->header;
    if (key == node->key) {                     // +0x0C
        if (key < node->key)
            return nullptr;
    }
    return node;
}
// 0x008918F0 - lower-bound walk over the tree; returns the node and whether it
// was inserted.
// @lift 008918F0
// @this eax   (eax is reused: map at first, then the tree node)
// @class ParamMapNode
// @check manual
// @note tree lower-bound/find with insertion paths; iterator contract not established
// @branches 6
// @indirect 1
// @delegated 0x04 (map header field, reached once before eax becomes a node)
ParamIter ParamResource::ParamFind(ParamMap *map, u32 key)
{
    ParamIter result;
    ParamMapNode *header = map->header;        // +0x04
    ParamMapNode *node = header->right;
    bool less = true;
    ParamMapNode *last = header;
    while (node->isNil == 0) {                  // +0x15
        last = node;
        less = key < node->key;                 // +0x0C
        node = less ? node->left : node->right; // +0x00 / +0x08
    }
    if (less && last == header->left) {
        MapNodeCreate(last, header, key);       // 0x008919C0
        result.node = last;
        result.inserted = 1;
        return result;
    }
    if (last->key < key) {
        MapNodeCreate(last, header, key);
        result.node = last;
        result.inserted = 1;
        return result;
    }
    --g_liveBlockCount;                        // 0x00EAF02C (node released on the miss path)
    g_free(last);                              // [0x00943480]
    result.node = last;
    result.inserted = 0;
    return result;
}
}
