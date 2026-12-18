// ---------------------------------------------------------------------------
// clFileSaveSystem.h - file save system (RTTI xelib::clFileSaveSystem,
// vtable 0x00A11480, 5 slots, 0x148-byte record).
//
// The object owns an embedded file-stream subobject at +0x08 (secondary
// vtable at +0x68) and two SSO strings. Layout fields are from the validated
// type corpus (docs/validation/RE/types/full-1141/mkdx_types.h).
// ---------------------------------------------------------------------------
#pragma once
#include "mkdx/card/Common.h"
struct clFileSaveSystem {
    clFileSaveSystem();                // 0x008504D0
    ~clFileSaveSystem();               // 0x00850560 (vtable slot 0 body)
    void *Release(bool deleteThis);    // 0x00850530 (scalar deleting dtor)
    void Close();                      // 0x00850920 (not reconstructed in this batch)
    void SetStreamMode(uint32_t flags, uint8_t mode, uint32_t argEdx, uint32_t argEdi); // 0x00850780

    uint32_t vtable;                   // +0x0000
    uint32_t field_004;                // +0x0004
    uint8_t embedded_stream[0xA8];      // +0x0008  file-stream subobject (secondary vtable at +0x68)
    uint8_t path_buffer[16];            // +0x00B0  SSO buffer of the path string
    uint32_t path_size;                // +0x00C0
    uint32_t path_capacity;            // +0x00C4
    uint8_t name_buffer[16];            // +0x00CC  SSO buffer of the name string
    uint32_t name_size;                // +0x00DC
    uint32_t name_capacity;            // +0x00E0
    uint32_t mode_flags;               // +0x00E8
    int32_t handle;                    // +0x00EC  -1 sentinel
    uint8_t opened;                    // +0x00F0
    uint8_t mode;                      // +0x00F1
    uint8_t dirty_flag;                // +0x00F2
    uint8_t _reserved_00F3[0x5];        // +0x00F3..0x00F8
    uint32_t field_F8;                 // +0x00F8
    uint16_t field_FC;                 // +0x00FC
    uint8_t field_FE;                  // +0x00FE
    uint8_t _reserved_00FF[0x1];        // +0x00FF..0x0100
};
// Embedded stream construction/destruction of the +0x08 subobject.
void ConstructEmbeddedStream(void *self);     // 0x004BB190
void DestroyEmbeddedStream(void *self);       // 0x004BB240
void CloseEmbeddedStream(void *self);         // 0x004BBB80
void ReleaseSharedTaskData(void *obj);        // 0x008B2DDB
void SubRelease(void *obj);                   // 0x008B2D42
void ReleaseSubObject(void *obj);             // 0x0042A0D0
void FreeMemory(void *p);                     // 0x00830D00
extern int8_t g_sharedRefCounts[];            // 0x00AAA52C
extern uint32_t g_defaultHandleA;              // 0x00944678
extern uint32_t g_defaultHandleB;              // 0x0094467C
// SSO string construction from a character pointer (self in ESI, src in EAX).
GuestString18 *ConstructGuestString(GuestString18 *self, const char *src); // 0x00485DD0
// Hash-table probe: mixes the four key words and returns the bucket address.
struct HashKey {
    uint32_t w0;         // +0x00
    uint32_t w1;         // +0x04
    uint32_t w2;         // +0x08
    uint32_t w3;         // +0x0C
    uint8_t occupied;    // +0x10
};
struct HashTable {
    uint8_t _reserved_0000[0x104]; // +0x0000..0x0104
    uint32_t *buckets;            // +0x0104  bucket array base
    uint32_t bucket_count;        // +0x0108
};
uint32_t *HashTableProbe(HashTable *table, HashKey *key); // 0x005DA2C0
// Shared-resource initialiser: returns the handle stored in ESI.
void *InitializeSharedResource(void *self);   // 0x00852770
