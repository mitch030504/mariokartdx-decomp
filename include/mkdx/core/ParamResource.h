// ---------------------------------------------------------------------------
// ParamResource.h - parameter resource with its packed data views and map.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class ParamData {
public:
    u32 field00;                        // +0x00
    u32 field04;                        // +0x04
    u8 pad08[4];
};

// MSVC std::map node: left/right children, key at +0x0C, value at +0x10,
// is-nil byte at +0x15.
class ParamMap;
class ParamMapNode {
public:
    ParamMapNode *left;                 // +0x00
    u8 pad04[4];
    ParamMapNode *right;                // +0x08
    u32 key;                            // +0x0C
    u32 value;                          // +0x10
    u8 pad14;
    u8 isNil;                           // +0x15
};

class ParamMap {
public:
    u8 pad00[4];                        // +0x00
    ParamMapNode *header;               // +0x04
    u32 size;                           // +0x08
};

// Iterator pair returned by ParamMap::LowerBound / Find.
struct ParamIter {
    ParamMapNode *node;                 // +0x00
    u8 inserted;                        // +0x04
};

class ParamResource {
public:
    bool ParamIsReady();                           // 0x00831210
    bool ParamAttach(ParamData *data);              // 0x008312A0
    ParamMapNode *ParamInsert(ParamMap *map, u32 key); // 0x00831360
    ParamIter ParamFind(ParamMap *map, u32 key);    // 0x008918F0

    u8 pad00[4];
    ParamMap **mapOwner;                // +0x04
    u8 pad08[0x24];
    ParamData *field2C;                 // +0x2C
    u8 *field30;                        // +0x30
    u32 field34;                        // +0x34
    u32 *field38;                       // +0x38
    ParamMap map3C;                     // +0x3C
};

void MapInitHelper();                   // 0x00485F10
void MapNodeCreate(ParamMapNode *node, ParamMapNode *parent, u32 key); // 0x008919C0
void MapInsertHelper(ParamMap *map, ParamMapNode **hint, ParamMapNode *node); // 0x008918F0 (same body)
void MapTreeGet(ParamMapNode **out, ParamMap *map); // 0x0088DD80
void MapNodeFree(ParamMapNode *node);    // 0x00485CC0

} // namespace mkdx
