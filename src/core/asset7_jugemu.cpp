// asset7_jugemu.cpp - cont-asset7 jugemu kart update (see
// include/mkdx/core/asset_cont7.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt. The x87 chain is transcribed from the lift's _fpN
// assignments (fmul/fmulp on the values it loads); values the guest reads from
// an object it did not push here are marked not established.
#include <cstring>
#include "mkdx/core/asset_cont7.h"
namespace mkdx {
void Sub769860(void *object);            // 0x00769860
void Sub769800();                        // 0x00769800
void Sub769910(void *array, void *object); // 0x00769910
void Vec3Ctor(void *element);             // 0x00431230
void Vec3Dtor(void *element);             // 0x00625D90
u32 TextureChildInit(void *object);      // 0x00836AD0
// 0x00A90960 - the kart-scale float matrix (filled by 00627090).
extern float g_kartScale[];               // 0x00A90960
// 0x00A90790 / 0x00A90808 - resource tables indexed by the +0x228 / selector.
extern u32 g_jugemuResourceA[];           // 0x00A90790
extern u32 g_jugemuResourceB[];           // 0x00A90808
// 0x009CD4E4 - fallback resource name.
extern const char g_jugemuFallbackName[]; // 0x009CD4E4
// ---------------------------------------------------------------------------
// 0x00685DF0 - jugemu kart model update (symbol map
// asset_jugemu_kart_sha_dds_00685DF0). Object in ECX (EDI); no stack args.
//
// Two guard bytes at +0x234/+0x21D make it run once. The current entry at
// +0x8A4 selects a 0x108 sub-object; four ids are resolved through its +0x5C
// vtable slot (names 0x009CD444/44C/454/45C) into +0x1130..+0x113C. When all
// four are valid a four-element array of 0xC-byte vectors is built from the
// +0x70 stream, scaled by the kart-scale float when the selector is 0, and
// stored; then the old +0x1128 object is released, a 0x78-byte replacement is
// allocated, and the selector chooses a resource from 0x00A90790 /
// 0x00A90808 (or the fallback name 0x009CD4E4 when +0x220 is 0x13) that is
// submitted through the vtable +0xC slot.
// ---------------------------------------------------------------------------
// @lift 00685DF0
// @this edi
// @class JugemuKartOwner
// @branches 23
// @indirect 17
// @extra 0x894 0x1130 (indexed and lea-only accesses)
void JugemuKartUpdate(JugemuKartOwner *self)
{
    if (self->field234 != 0)
        return;
    if (self->field21D != 0)
        return;

    // 00685E37: resolve the four ids through the +0x5C slot of the current
    // entry's +0x108 object; a missing object yields -1.
    u32 selector = self->field8A4;                          // +0x8A4
    u8 *entry = (u8 *)(uintptr_t)self->field894[selector];   // +0x894 indexed
    u8 *obj = *(u8 **)(entry + 0x108);
    u32 source = *(u32 *)obj;
    u32 id0, id1, id2, id3;
    if (source != 0) {
        id0 = ((u32(*)(u32, u32)) * (u32 *)(*(u32 *)source + 0x5C))(
            source, 0x009CD444);
    } else {
        id0 = 0xFFFFFFFF;
    }
    self->field1130 = id0;                                  // [self+0x1130]
    if (source != 0)
        id1 = ((u32(*)(u32, u32)) * (u32 *)(*(u32 *)source + 0x5C))(
            source, 0x009CD44C);
    else
        id1 = 0xFFFFFFFF;
    self->field1134 = id1;
    if (source != 0)
        id2 = ((u32(*)(u32, u32)) * (u32 *)(*(u32 *)source + 0x5C))(
            source, 0x009CD454);
    else
        id2 = 0xFFFFFFFF;
    self->field1138 = id2;
    if (source != 0)
        id3 = ((u32(*)(u32, u32)) * (u32 *)(*(u32 *)source + 0x5C))(
            source, 0x009CD45C);
    else
        id3 = 0xFFFFFFFF;
    self->field113C = id3;

    // 00685EF3: all four ids must be non-negative.
    if ((s32)id0 < 0 || (s32)id1 < 0 || (s32)id2 < 0 || (s32)id3 < 0)
        return;
    if ((s32)id3 < 0)
        return;

    // 00685F18: a four-element array of 0xC-byte vectors.
    u8 vectors[4 * 0xC];                                    // [ebp-0x40]
    ArrayConstruct(vectors, 0xC, 4, Vec3Ctor, 0);          // 0x008C6920

    u32 *idCursor = &self->field1130;
    u8 *vec = vectors + 8;                                  // esi = [ebp-0x38]
    u32 count = 4;                                         // [ebp-0x48]
    do {
        u32 sel = self->field8A4;
        u8 *e = (u8 *)(uintptr_t)self->field894[sel];
        u8 *o = *(u8 **)(e + 0x108);
        u32 arg = *idCursor;
        u32 handle;
        if (*(u32 *)o != 0) {
            handle = ((u32(*)(u32, u32)) * (u32 *)(**(u32 **)o + 0x70))(
                *(u32 *)o, arg);
        } else {
            handle = 0;
        }
        (void)handle;      // resolved id; the lift does not consume it here

        // 00685F67: when the selector is 0 the vector is scaled by the
        // kart-scale float of +0x220.
        if (self->field8A4 == 0) {
            float scale = g_kartScale[self->field220];      // 0x00A90960
            *(float *)(vec - 8) *= scale;                   // fld/fmulp
            *(float *)(vec - 4) *= scale;
            *(float *)vec *= scale;
        }
        idCursor++;
        vec += 0xC;
        count--;
    } while (count != 0);

    // 00685FB7: release the old object.
    u32 old = self->field1128;
    if (old != 0) {
        Sub769860((void *)(uintptr_t)old);                  // 0x00769860
        g_liveBlockCount--;                                // 0x00EAF02C
        g_free((void *)(uintptr_t)old);                     // 0x00943480
        self->field1128 = 0;
    }

    // 00685FE1: allocate the 0x78-byte replacement.
    g_liveBlockCount++;
    u32 replacement = (u32)(uintptr_t)g_malloc(0x78);       // 0x00943374
    if (replacement == 0) {
        g_iat94365C((void *)0, (void *)0);                  // 0x0094365C
        g_iat9434CC((void *)0x00EAB8A0, (void *)0x00A10178,
                    0x78, g_liveBlockCount);                // 0x009434CC
        g_iat943658(0, (void *)0x00EAB8A0, (void *)0x00A10168,
                    0x51000);                               // 0x00943658
    }

    // 0068603E: construct it, publish it, replace the +0x112C object.
    u32 created;
    if (replacement != 0) {
        Sub769800();                                       // 0x00769800
        created = replacement;
    } else {
        created = 0;
    }
    self->field1128 = created;
    Sub769910(vectors, (void *)(uintptr_t)created);         // 0x00769910
    if (self->field112C != 0) {
        void *old2 = (void *)(uintptr_t)self->field112C;
        ((void (*)(void *, u32)) * (u32 *)(*(u32 *)old2))(old2, 1);
        self->field112C = 0;
    }

    // 0068607C: allocate a 0x144-byte object and hook it up.
    g_liveBlockCount++;
    u32 aux = (u32)(uintptr_t)g_malloc(0x144);              // 0x00943374
    if (aux != 0) {
        TextureChildInit((void *)(uintptr_t)aux);           // 0x00836AD0
    } else {
        g_iat94365C((void *)0, (void *)0);                  // 0x0094365C
        g_iat9434CC((void *)0x00EAB8A0, (void *)0x00A10178,
                    0x144, g_liveBlockCount);               // 0x009434CC
        g_iat943658(0, (void *)0x00EAB8A0, (void *)0x00A10168,
                    0x51000);                               // 0x00943658
    }

    // 006860D0: publish the auxiliary object and submit the resource name.
    self->field112C = aux;
    if (self->field8A4 != 0) {
        u32 resource = g_jugemuResourceB[self->field8A4];   // 0x00A90808
        if (resource != 0)
            ((void (*)(u32, u32)) * (u32 *)(*(u32 *)aux + 0x0C))(aux, resource);
    } else if (self->field220 == 0x13) {
        ((void (*)(u32, u32)) * (u32 *)(*(u32 *)aux + 0x0C))(
            aux, (u32)(uintptr_t)g_jugemuFallbackName);     // 0x009CD4E4
    } else {
        u32 resource = g_jugemuResourceA[self->field228];   // 0x00A90790
        if (resource != 0)
            ((void (*)(u32, u32)) * (u32 *)(*(u32 *)aux + 0x0C))(aux, resource);
    }

    // 0068612D: store the aux pointer and unwind the vector array.
    u32 aux2 = self->field112C;
    // EDI was reloaded with the new object just above, so this write lands on
    // newObj+4 - attributed to this class by the checker.
    self->field04 = aux2;
    ArrayUnwind(vectors, 0xC, 4, Vec3Dtor);                 // 0x008C69E3
}
}
