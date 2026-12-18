// ---------------------------------------------------------------------------
// condition_resource_cont2.h - continuation of the `ConditionResource`
// group: the table-rebuild body 0x0088D500 (vtable 0x00A143F0, slot 5).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once
#include "mkdx/core/ConditionResource.h"
namespace mkdx {
class ConditionTableDescriptor;
// Full view of the ConditionResource object: the +0x2C..+0x3C block is the
// table the rebuild works on (base +0x2C, stride +0x30, count +0x34, element
// array +0x38, owner slot +0x3C).
class ConditionResourceFull : public ConditionResource {
public:
    // 0x0088D500 - rebuild the table from `desc`. Returns true.
    bool RebuildTable(struct ConditionTableDescriptor *desc, void *unused);

    u8 pad04[0x28];
    u32 field2C;               // +0x2C  element base
    u32 field30;               // +0x30  stride
    u32 field34;               // +0x34  element count
    u32 field38;               // +0x38  element array
    u32 field3C;               // +0x3C  owner slot (only taken by lea)
};
// Descriptor read by 0x0088D500 at [ebp+8]. The three roles are what the
// arithmetic does with them; the names are not established beyond that.
class ConditionTableDescriptor {
public:
    u8 pad00[4];
    u32 field04;               // +0x04  element count
    u32 field08;               // +0x08  per-element value
    u32 field0C;               // +0x0C  element base
};
// Per-element worker of 0x0088D500: destination element in ECX, allocated
// node in EDX; returns the value stored as the element key.
void *ConditionElementWorker(void *element, void *node);   // 0x008922C0
// 0x00886CD0 - element destructor (passed to __ArrayConstruct/__ArrayUnwind
// and called directly on the temporary pair).
void ConditionElementDtor(void *element);
// 0x0088D750 - slot helper (tools/externals.tsv: SpriteAnimeTextureProducerHelper).
void *SpriteAnimeTextureProducerHelper(void *pair, void *owner);
// IAT slots used by the rebuild (function pointers, not code).
extern void *(*g_iat943374)(size_t size);          // 0x00943374 malloc
extern int (*g_iat94365C)(void *, void *);          // 0x0094365C
extern int (*g_iat9434CC)(void *, void *, int, int);  // 0x009434CC
extern int (*g_iat943658)(int, void *, void *, int);  // 0x00943658
}
