#pragma once
// Bm3RequestResource - request/resource manager (RTTI vtable 0x009B4D9C,
// 24 functions in this group). The vtable contents were read from the PE
// (tools/pe_read.py 0x9B4D9C): slots 0..23 are
//   0x5F3C80 0x5F3CC0 0x5F3D60 0x5F3D00 0x5F3DB0 0x5F3D20 0x5F3D60 0x5F3D00
//   0x5F3DB0 0x5F3DD0 0x5F3F40 0x85CEB0 0x6D2990 0x5F3F60 0x5F40A0 0x627660
//   0x5F40C0 0x5F40E0 0x5F4100 0x5F4110 0x5F4130 0x5F4140 0x6D2990 0x5F4150
// (slot 24 is 0x5F4170).
// The object also owns a byte-counted resource pool: a pointer array at +0x4
// and 0x1C-byte entry records at +0x28, with the active count at +0xA4 and a
// guest-wide byte counter at 0x00EC38A8.
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
// 0x10-byte block allocated by slot 1 (vtable 0x00A169DC): an owned buffer
// pointer plus size/count.
class Bm3ResourceBlock {
public:
    uint32_t vtable;    // +0x0   vtable 0x00A169DC
    void *buffer;       // +0x4   owned buffer
    uint32_t size;      // +0x8   element size
    uint32_t count;     // +0xC   element count
};
// One 0x1C-byte entry of the pool array at +0x28.
class Bm3ResourceEntry {
public:
    void *pointer;      // +0x0   owned pointer
    uint8_t flag;       // +0x4   destroy through the pointer's virtual
    uint32_t field_08;  // +0x8
    uint32_t size;      // +0xC   element size
    uint32_t count;     // +0x10  element count
};
// Request record passed to slots 9 and 13.
class Bm3RequestRecord {
public:
    uint32_t field_00;  // +0x0   state selector
    uint32_t field_04;  // +0x4   kind selector
    uint32_t field_08;  // +0x8   signed value
    uint32_t field_0C;  // +0xC
    uint32_t field_10;  // +0x10
    uint32_t field_14;  // +0x14  flag byte in the low 8 bits
};
class Bm3RequestResource {
public:
    // vtable slots (names by slot; the PE vtable above proves the order).
    void vslot1_009B4D9C(void *src, void **out);   // 0x005F3CC0: build a Bm3ResourceBlock
    void vslot2_009B4D9C();                        // 0x005F3D60: release block + delete
    void vslot3_009B4D9C();                        // 0x005F3D00
    void vslot4_009B4D9C();                        // 0x005F3DB0
    void vslot5_009B4D9C(void **out);              // 0x005F3D20: build a handle
    void vslot9_009B4D9C(Bm3RequestRecord *record, void **out);   // 0x005F3DD0
    void vslot10_009B4D9C();                       // 0x005F3F40: release one
    void vslot13_009B4D9C(Bm3RequestRecord *record, void **out);  // 0x005F3F60
    void vslot14_009B4D9C();                       // 0x005F40A0: release one
    uint32_t vslot16_009B4D9C(void *a, int32_t count, void *b);  // 0x005F40C0
    uint8_t vslot17_009B4D9C(uint32_t a, uint32_t b);  // 0x005F40E0 (thunk, +4)
    uint8_t vslot18_009B4D9C(uint32_t a, uint32_t b);  // 0x005F4100 (thunk, +8)
    uint8_t vslot19_009B4D9C(uint32_t a, uint32_t b);  // 0x005F4110 (thunk, +0x14)
    uint8_t vslot20_009B4D9C(uint32_t a, uint32_t b);  // 0x005F4130 (thunk, +0x18)
    uint8_t vslot23_009B4D9C(uint32_t a, uint32_t b);  // 0x005F4150 (thunk, +0x34)
    uint8_t vslot24_009B4D9C(uint32_t a, uint32_t b);  // 0x005F4170 (thunk, +0x38)
    uint8_t table_dispatch_005F4140(uint32_t a, uint32_t b);  // 0x005F4140: returns 0

    uint32_t vtable;       // +0x0   vtable 0x009B4D9C
    void *field_04;        // +0x4   owned pointer slot 0 (released through the allocator)
    uint32_t field_08;     // +0x8
    uint32_t field_0C;     // +0xC
    uint32_t field_10;     // +0x10
    uint8_t field_14;      // +0x14  flag byte
    uint8_t storage_24[0x80];  // +0x24 raw pool storage: pointer slots from +0x4,
                              //       entry records (0x1C stride) from +0x28
    uint32_t field_A4;     // +0xA4  active pool entry count
};
// Pool helpers (this in ECX or ESI/EDI as the lift shows).
bool resource_block_allocate_008A89C0(Bm3ResourceBlock *block, uint32_t size, uint32_t count);  // 0x008A89C0
bool resource_block_add_entry_008AADA0(Bm3ResourceBlock *block, uint32_t size);                 // 0x008AADA0
uint8_t pool_create_entries_008AA9B0(Bm3RequestResource *self, uint32_t count,
                                     uint32_t a, uint32_t b, uint32_t c);                        // 0x008AA9B0
void pool_release_entries_008AAA70(Bm3RequestResource *self);                                    // 0x008AAA70
uint8_t pool_create_entry_008AAFB0(void *entry, uint32_t a, uint32_t b,
                                   uint32_t c, uint32_t d);                                     // 0x008AAFB0
void resource_build_008AB280(Bm3ResourceBlock *block, const uint32_t *record,
                             float f, float g);                                                  // 0x008AB280
// 0x004BE130: mixes one seed dword into four output dwords (hash finaliser).
void mix_seed_004BE130(uint32_t *out, uint32_t seed);
    }
}
