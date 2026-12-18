// vfx3_004D_record_init.cpp - B14-fx continuation 3, group `vfx`.
// Instance-record initializer family in the 004D range, reconstructed from
// the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md.
//
// Five instances of one template: same instruction sequence, different record
// stride and owner offsets. The vtable slots are indirect calls in the
// original (three dispatches); they are written as typed function pointer
// calls with the register-carried `this` shown as the first argument.
#include "mkdx/fx/vfx3.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004D5130 vfx_instance_record_init_004D5130   [reconstructed]
// Instance-record initializer. Stack ABI (ret 0x14): [ebp+8] = owner,
// [ebp+0xC] = index A, [ebp+0x10] = index B, [ebp+0x14] = source record
// pointer, [ebp+0x18] = flag byte pair. Owner fields: field_08 (argument of
// both vtable dispatches), field_20 (record array base, stride
// 0x1D4), field_48 (0x40-byte matrix block base, 0x50 bytes per
// index), field_4C (flat dword array indexed by A/B).
// First the owner's vtable slot 7 is called; when it returns non-zero the
// 0x1D4-stride records [A,B) get the source's +0x90/+0xD0 pointers. When
// it returns zero: the source's 0x10-dword block at +0x90 is copied into the
// matrix block, the source's +0xD0..+0xDC dwords go to matrix +0x40..+0x4C,
// vtable slots 9 and 8 are called (slot 8's result selects the branch), then
// the records [A,B) get either +0x00/+0x04 or +0x08/+0x0C filled and flag
// +0x5C or +0x5D set. Finally the flat array [A,B) is filled from the source.
// @lift 004D5130
// @this ebx
// @class VfxRecordInitOwner
// @branches 10
// @indirect 3
void vfx_instance_record_init_004D5130(VfxRecordInitOwner *self, int32_t index_a, int32_t index_b,
            VfxRecordInitSource *source, VfxRecordInitFlags *flags)
{
    using Slot7Fn = uint8_t (*)(void *, void *);
    using Slot9Fn = void (*)(void *, void *, void *);
    using Slot8Fn = uint8_t (*)(void *, void *);

    void **vtable = *reinterpret_cast<void ***>(self);           // [ebx]
    uint8_t ok = reinterpret_cast<Slot7Fn>(vtable[7])(           // slot +0x1C
        self, reinterpret_cast<void *>(self->field_08));         // +0x08

    uint8_t *array_base =
        reinterpret_cast<uint8_t *>(self->field_20);       // +0x20
    uint8_t *element = *reinterpret_cast<uint8_t **>(source);

    if (ok) {
        uint8_t *end = index_b * 0x1D4 + array_base;
        for (uint8_t *p = index_a * 0x1D4 + array_base; p != end;
             p += 0x1D4) {
            *reinterpret_cast<uint32_t *>(p) =
                reinterpret_cast<uint32_t>(element + 0x90);
            *reinterpret_cast<uint32_t *>(p + 4) =
                reinterpret_cast<uint32_t>(element + 0xD0);
        }
    } else {
        uint8_t *matrix = index_a * 0x50 +
                          reinterpret_cast<uint8_t *>(self->field_48);  // +0x48
        uint32_t block[0x10];
        for (int i = 0; i < 0x10; ++i)
            block[i] = reinterpret_cast<uint32_t *>(element + 0x90)[i];
        for (int i = 0; i < 0x10; ++i)
            reinterpret_cast<uint32_t *>(matrix)[i] = block[i];

        uint32_t *src = *reinterpret_cast<uint32_t **>(source);
        uint32_t v_d0 = src[0xD0 / 4];
        uint32_t v_d4 = src[0xD4 / 4];
        uint32_t v_d8 = src[0xD8 / 4];
        uint32_t v_dc = src[0xDC / 4];
        *reinterpret_cast<uint32_t *>(matrix + 0x40) = v_d0;
        *reinterpret_cast<uint32_t *>(matrix + 0x44) = v_d4;
        *reinterpret_cast<uint32_t *>(matrix + 0x48) = v_d8;
        *reinterpret_cast<uint32_t *>(matrix + 0x4C) = v_dc;

        reinterpret_cast<Slot9Fn>(vtable[9])(                     // slot +0x24
            self, matrix, reinterpret_cast<void *>(self->field_08));  // +0x08
        uint8_t ok2 = reinterpret_cast<Slot8Fn>(vtable[8])(       // slot +0x20
            self, reinterpret_cast<void *>(self->field_08));      // +0x08

        uint8_t *end = index_b * 0x1D4 + array_base;
        if (ok2) {
            for (uint8_t *p = index_a * 0x1D4 + array_base; p != end;
                 p += 0x1D4) {
                *reinterpret_cast<uint32_t *>(p) =
                    reinterpret_cast<uint32_t>(matrix);
                *reinterpret_cast<uint32_t *>(p + 4) = v_d8;
            }
            flags->flag_5C = 1;
        } else {
            for (uint8_t *p = index_a * 0x1D4 + array_base; p != end;
                 p += 0x1D4) {
                *reinterpret_cast<uint32_t *>(p + 8) =
                    reinterpret_cast<uint32_t>(matrix);
                *reinterpret_cast<uint32_t *>(p + 0xC) = v_d8;
            }
            flags->flag_5D = 1;
        }
    }

    uint32_t *base = reinterpret_cast<uint32_t *>(self->field_4C);  // +0x4C
    uint32_t *a = base + index_a;
    uint32_t *b = base + index_b;
    if (a != b) {
        uint32_t *v = *reinterpret_cast<uint32_t **>(source);
        while (a != b)
            *a++ = *v;
    }
}
// ---------------------------------------------------------------------------
// 004D5630 vfx_instance_record_init_004D5630   [reconstructed]
// Instance-record initializer. Stack ABI (ret 0x14): [ebp+8] = owner,
// [ebp+0xC] = index A, [ebp+0x10] = index B, [ebp+0x14] = source record
// pointer, [ebp+0x18] = flag byte pair. Owner fields: field_08 (argument of
// both vtable dispatches), field_20 (record array base, stride
// 0x154), field_48 (0x40-byte matrix block base, 0x50 bytes per
// index), field_4C (flat dword array indexed by A/B).
// First the owner's vtable slot 7 is called; when it returns non-zero the
// 0x154-stride records [A,B) get the source's +0x90/+0xD0 pointers. When
// it returns zero: the source's 0x10-dword block at +0x90 is copied into the
// matrix block, the source's +0xD0..+0xDC dwords go to matrix +0x40..+0x4C,
// vtable slots 9 and 8 are called (slot 8's result selects the branch), then
// the records [A,B) get either +0x00/+0x04 or +0x08/+0x0C filled and flag
// +0x5C or +0x5D set. Finally the flat array [A,B) is filled from the source.
// @lift 004D5630
// @this ebx
// @class VfxRecordInitOwner
// @branches 10
// @indirect 3
void vfx_instance_record_init_004D5630(VfxRecordInitOwner *self, int32_t index_a, int32_t index_b,
            VfxRecordInitSource *source, VfxRecordInitFlags *flags)
{
    using Slot7Fn = uint8_t (*)(void *, void *);
    using Slot9Fn = void (*)(void *, void *, void *);
    using Slot8Fn = uint8_t (*)(void *, void *);

    void **vtable = *reinterpret_cast<void ***>(self);           // [ebx]
    uint8_t ok = reinterpret_cast<Slot7Fn>(vtable[7])(           // slot +0x1C
        self, reinterpret_cast<void *>(self->field_08));         // +0x08

    uint8_t *array_base =
        reinterpret_cast<uint8_t *>(self->field_20);       // +0x20
    uint8_t *element = *reinterpret_cast<uint8_t **>(source);

    if (ok) {
        uint8_t *end = index_b * 0x154 + array_base;
        for (uint8_t *p = index_a * 0x154 + array_base; p != end;
             p += 0x154) {
            *reinterpret_cast<uint32_t *>(p) =
                reinterpret_cast<uint32_t>(element + 0x90);
            *reinterpret_cast<uint32_t *>(p + 4) =
                reinterpret_cast<uint32_t>(element + 0xD0);
        }
    } else {
        uint8_t *matrix = index_a * 0x50 +
                          reinterpret_cast<uint8_t *>(self->field_48);  // +0x48
        uint32_t block[0x10];
        for (int i = 0; i < 0x10; ++i)
            block[i] = reinterpret_cast<uint32_t *>(element + 0x90)[i];
        for (int i = 0; i < 0x10; ++i)
            reinterpret_cast<uint32_t *>(matrix)[i] = block[i];

        uint32_t *src = *reinterpret_cast<uint32_t **>(source);
        uint32_t v_d0 = src[0xD0 / 4];
        uint32_t v_d4 = src[0xD4 / 4];
        uint32_t v_d8 = src[0xD8 / 4];
        uint32_t v_dc = src[0xDC / 4];
        *reinterpret_cast<uint32_t *>(matrix + 0x40) = v_d0;
        *reinterpret_cast<uint32_t *>(matrix + 0x44) = v_d4;
        *reinterpret_cast<uint32_t *>(matrix + 0x48) = v_d8;
        *reinterpret_cast<uint32_t *>(matrix + 0x4C) = v_dc;

        reinterpret_cast<Slot9Fn>(vtable[9])(                     // slot +0x24
            self, matrix, reinterpret_cast<void *>(self->field_08));  // +0x08
        uint8_t ok2 = reinterpret_cast<Slot8Fn>(vtable[8])(       // slot +0x20
            self, reinterpret_cast<void *>(self->field_08));      // +0x08

        uint8_t *end = index_b * 0x154 + array_base;
        if (ok2) {
            for (uint8_t *p = index_a * 0x154 + array_base; p != end;
                 p += 0x154) {
                *reinterpret_cast<uint32_t *>(p) =
                    reinterpret_cast<uint32_t>(matrix);
                *reinterpret_cast<uint32_t *>(p + 4) = v_d8;
            }
            flags->flag_5C = 1;
        } else {
            for (uint8_t *p = index_a * 0x154 + array_base; p != end;
                 p += 0x154) {
                *reinterpret_cast<uint32_t *>(p + 8) =
                    reinterpret_cast<uint32_t>(matrix);
                *reinterpret_cast<uint32_t *>(p + 0xC) = v_d8;
            }
            flags->flag_5D = 1;
        }
    }

    uint32_t *base = reinterpret_cast<uint32_t *>(self->field_4C);  // +0x4C
    uint32_t *a = base + index_a;
    uint32_t *b = base + index_b;
    if (a != b) {
        uint32_t *v = *reinterpret_cast<uint32_t **>(source);
        while (a != b)
            *a++ = *v;
    }
}
// ---------------------------------------------------------------------------
// 004D5B20 vfx_instance_record_init_004D5B20   [reconstructed]
// Instance-record initializer. Stack ABI (ret 0x14): [ebp+8] = owner,
// [ebp+0xC] = index A, [ebp+0x10] = index B, [ebp+0x14] = source record
// pointer, [ebp+0x18] = flag byte pair. Owner fields: field_08 (argument of
// both vtable dispatches), field_1C (record array base, stride
// 0xCC), field_44 (0x40-byte matrix block base, 0x50 bytes per
// index), field_48 (flat dword array indexed by A/B).
// First the owner's vtable slot 7 is called; when it returns non-zero the
// 0xCC-stride records [A,B) get the source's +0x90/+0xD0 pointers. When
// it returns zero: the source's 0x10-dword block at +0x90 is copied into the
// matrix block, the source's +0xD0..+0xDC dwords go to matrix +0x40..+0x4C,
// vtable slots 9 and 8 are called (slot 8's result selects the branch), then
// the records [A,B) get either +0x00/+0x04 or +0x08/+0x0C filled and flag
// +0x5C or +0x5D set. Finally the flat array [A,B) is filled from the source.
// @lift 004D5B20
// @this ebx
// @class VfxRecordInitOwner
// @branches 10
// @indirect 3
void vfx_instance_record_init_004D5B20(VfxRecordInitOwner *self, int32_t index_a, int32_t index_b,
            VfxRecordInitSource *source, VfxRecordInitFlags *flags)
{
    using Slot7Fn = uint8_t (*)(void *, void *);
    using Slot9Fn = void (*)(void *, void *, void *);
    using Slot8Fn = uint8_t (*)(void *, void *);

    void **vtable = *reinterpret_cast<void ***>(self);           // [ebx]
    uint8_t ok = reinterpret_cast<Slot7Fn>(vtable[7])(           // slot +0x1C
        self, reinterpret_cast<void *>(self->field_08));         // +0x08

    uint8_t *array_base =
        reinterpret_cast<uint8_t *>(self->field_1C);       // +0x1C
    uint8_t *element = *reinterpret_cast<uint8_t **>(source);

    if (ok) {
        uint8_t *end = index_b * 0xCC + array_base;
        for (uint8_t *p = index_a * 0xCC + array_base; p != end;
             p += 0xCC) {
            *reinterpret_cast<uint32_t *>(p) =
                reinterpret_cast<uint32_t>(element + 0x90);
            *reinterpret_cast<uint32_t *>(p + 4) =
                reinterpret_cast<uint32_t>(element + 0xD0);
        }
    } else {
        uint8_t *matrix = index_a * 0x50 +
                          reinterpret_cast<uint8_t *>(self->field_44);  // +0x44
        uint32_t block[0x10];
        for (int i = 0; i < 0x10; ++i)
            block[i] = reinterpret_cast<uint32_t *>(element + 0x90)[i];
        for (int i = 0; i < 0x10; ++i)
            reinterpret_cast<uint32_t *>(matrix)[i] = block[i];

        uint32_t *src = *reinterpret_cast<uint32_t **>(source);
        uint32_t v_d0 = src[0xD0 / 4];
        uint32_t v_d4 = src[0xD4 / 4];
        uint32_t v_d8 = src[0xD8 / 4];
        uint32_t v_dc = src[0xDC / 4];
        *reinterpret_cast<uint32_t *>(matrix + 0x40) = v_d0;
        *reinterpret_cast<uint32_t *>(matrix + 0x44) = v_d4;
        *reinterpret_cast<uint32_t *>(matrix + 0x48) = v_d8;
        *reinterpret_cast<uint32_t *>(matrix + 0x4C) = v_dc;

        reinterpret_cast<Slot9Fn>(vtable[9])(                     // slot +0x24
            self, matrix, reinterpret_cast<void *>(self->field_08));  // +0x08
        uint8_t ok2 = reinterpret_cast<Slot8Fn>(vtable[8])(       // slot +0x20
            self, reinterpret_cast<void *>(self->field_08));      // +0x08

        uint8_t *end = index_b * 0xCC + array_base;
        if (ok2) {
            for (uint8_t *p = index_a * 0xCC + array_base; p != end;
                 p += 0xCC) {
                *reinterpret_cast<uint32_t *>(p) =
                    reinterpret_cast<uint32_t>(matrix);
                *reinterpret_cast<uint32_t *>(p + 4) = v_d8;
            }
            flags->flag_5C = 1;
        } else {
            for (uint8_t *p = index_a * 0xCC + array_base; p != end;
                 p += 0xCC) {
                *reinterpret_cast<uint32_t *>(p + 8) =
                    reinterpret_cast<uint32_t>(matrix);
                *reinterpret_cast<uint32_t *>(p + 0xC) = v_d8;
            }
            flags->flag_5D = 1;
        }
    }

    uint32_t *base = reinterpret_cast<uint32_t *>(self->field_48);  // +0x48
    uint32_t *a = base + index_a;
    uint32_t *b = base + index_b;
    if (a != b) {
        uint32_t *v = *reinterpret_cast<uint32_t **>(source);
        while (a != b)
            *a++ = *v;
    }
}
// ---------------------------------------------------------------------------
// 004D6480 vfx_instance_record_init_004D6480   [reconstructed]
// Instance-record initializer. Stack ABI (ret 0x14): [ebp+8] = owner,
// [ebp+0xC] = index A, [ebp+0x10] = index B, [ebp+0x14] = source record
// pointer, [ebp+0x18] = flag byte pair. Owner fields: field_08 (argument of
// both vtable dispatches), field_20 (record array base, stride
// 0x134), field_48 (0x40-byte matrix block base, 0x50 bytes per
// index), field_4C (flat dword array indexed by A/B).
// First the owner's vtable slot 7 is called; when it returns non-zero the
// 0x134-stride records [A,B) get the source's +0x90/+0xD0 pointers. When
// it returns zero: the source's 0x10-dword block at +0x90 is copied into the
// matrix block, the source's +0xD0..+0xDC dwords go to matrix +0x40..+0x4C,
// vtable slots 9 and 8 are called (slot 8's result selects the branch), then
// the records [A,B) get either +0x00/+0x04 or +0x08/+0x0C filled and flag
// +0x5C or +0x5D set. Finally the flat array [A,B) is filled from the source.
// @lift 004D6480
// @this ebx
// @class VfxRecordInitOwner
// @branches 10
// @indirect 3
void vfx_instance_record_init_004D6480(VfxRecordInitOwner *self, int32_t index_a, int32_t index_b,
            VfxRecordInitSource *source, VfxRecordInitFlags *flags)
{
    using Slot7Fn = uint8_t (*)(void *, void *);
    using Slot9Fn = void (*)(void *, void *, void *);
    using Slot8Fn = uint8_t (*)(void *, void *);

    void **vtable = *reinterpret_cast<void ***>(self);           // [ebx]
    uint8_t ok = reinterpret_cast<Slot7Fn>(vtable[7])(           // slot +0x1C
        self, reinterpret_cast<void *>(self->field_08));         // +0x08

    uint8_t *array_base =
        reinterpret_cast<uint8_t *>(self->field_20);       // +0x20
    uint8_t *element = *reinterpret_cast<uint8_t **>(source);

    if (ok) {
        uint8_t *end = index_b * 0x134 + array_base;
        for (uint8_t *p = index_a * 0x134 + array_base; p != end;
             p += 0x134) {
            *reinterpret_cast<uint32_t *>(p) =
                reinterpret_cast<uint32_t>(element + 0x90);
            *reinterpret_cast<uint32_t *>(p + 4) =
                reinterpret_cast<uint32_t>(element + 0xD0);
        }
    } else {
        uint8_t *matrix = index_a * 0x50 +
                          reinterpret_cast<uint8_t *>(self->field_48);  // +0x48
        uint32_t block[0x10];
        for (int i = 0; i < 0x10; ++i)
            block[i] = reinterpret_cast<uint32_t *>(element + 0x90)[i];
        for (int i = 0; i < 0x10; ++i)
            reinterpret_cast<uint32_t *>(matrix)[i] = block[i];

        uint32_t *src = *reinterpret_cast<uint32_t **>(source);
        uint32_t v_d0 = src[0xD0 / 4];
        uint32_t v_d4 = src[0xD4 / 4];
        uint32_t v_d8 = src[0xD8 / 4];
        uint32_t v_dc = src[0xDC / 4];
        *reinterpret_cast<uint32_t *>(matrix + 0x40) = v_d0;
        *reinterpret_cast<uint32_t *>(matrix + 0x44) = v_d4;
        *reinterpret_cast<uint32_t *>(matrix + 0x48) = v_d8;
        *reinterpret_cast<uint32_t *>(matrix + 0x4C) = v_dc;

        reinterpret_cast<Slot9Fn>(vtable[9])(                     // slot +0x24
            self, matrix, reinterpret_cast<void *>(self->field_08));  // +0x08
        uint8_t ok2 = reinterpret_cast<Slot8Fn>(vtable[8])(       // slot +0x20
            self, reinterpret_cast<void *>(self->field_08));      // +0x08

        uint8_t *end = index_b * 0x134 + array_base;
        if (ok2) {
            for (uint8_t *p = index_a * 0x134 + array_base; p != end;
                 p += 0x134) {
                *reinterpret_cast<uint32_t *>(p) =
                    reinterpret_cast<uint32_t>(matrix);
                *reinterpret_cast<uint32_t *>(p + 4) = v_d8;
            }
            flags->flag_5C = 1;
        } else {
            for (uint8_t *p = index_a * 0x134 + array_base; p != end;
                 p += 0x134) {
                *reinterpret_cast<uint32_t *>(p + 8) =
                    reinterpret_cast<uint32_t>(matrix);
                *reinterpret_cast<uint32_t *>(p + 0xC) = v_d8;
            }
            flags->flag_5D = 1;
        }
    }

    uint32_t *base = reinterpret_cast<uint32_t *>(self->field_4C);  // +0x4C
    uint32_t *a = base + index_a;
    uint32_t *b = base + index_b;
    if (a != b) {
        uint32_t *v = *reinterpret_cast<uint32_t **>(source);
        while (a != b)
            *a++ = *v;
    }
}
// ---------------------------------------------------------------------------
// 004D6980 vfx_instance_record_init_004D6980   [reconstructed]
// Instance-record initializer. Stack ABI (ret 0x14): [ebp+8] = owner,
// [ebp+0xC] = index A, [ebp+0x10] = index B, [ebp+0x14] = source record
// pointer, [ebp+0x18] = flag byte pair. Owner fields: field_08 (argument of
// both vtable dispatches), field_2C (record array base, stride
// 0x160), field_54 (0x40-byte matrix block base, 0x50 bytes per
// index), field_58 (flat dword array indexed by A/B).
// First the owner's vtable slot 7 is called; when it returns non-zero the
// 0x160-stride records [A,B) get the source's +0x90/+0xD0 pointers. When
// it returns zero: the source's 0x10-dword block at +0x90 is copied into the
// matrix block, the source's +0xD0..+0xDC dwords go to matrix +0x40..+0x4C,
// vtable slots 9 and 8 are called (slot 8's result selects the branch), then
// the records [A,B) get either +0x00/+0x04 or +0x08/+0x0C filled and flag
// +0x5C or +0x5D set. Finally the flat array [A,B) is filled from the source.
// @lift 004D6980
// @this ebx
// @class VfxRecordInitOwner
// @branches 10
// @indirect 3
void vfx_instance_record_init_004D6980(VfxRecordInitOwner *self, int32_t index_a, int32_t index_b,
            VfxRecordInitSource *source, VfxRecordInitFlags *flags)
{
    using Slot7Fn = uint8_t (*)(void *, void *);
    using Slot9Fn = void (*)(void *, void *, void *);
    using Slot8Fn = uint8_t (*)(void *, void *);

    void **vtable = *reinterpret_cast<void ***>(self);           // [ebx]
    uint8_t ok = reinterpret_cast<Slot7Fn>(vtable[7])(           // slot +0x1C
        self, reinterpret_cast<void *>(self->field_08));         // +0x08

    uint8_t *array_base =
        reinterpret_cast<uint8_t *>(self->field_2C);       // +0x2C
    uint8_t *element = *reinterpret_cast<uint8_t **>(source);

    if (ok) {
        uint8_t *end = index_b * 0x160 + array_base;
        for (uint8_t *p = index_a * 0x160 + array_base; p != end;
             p += 0x160) {
            *reinterpret_cast<uint32_t *>(p) =
                reinterpret_cast<uint32_t>(element + 0x90);
            *reinterpret_cast<uint32_t *>(p + 4) =
                reinterpret_cast<uint32_t>(element + 0xD0);
        }
    } else {
        uint8_t *matrix = index_a * 0x50 +
                          reinterpret_cast<uint8_t *>(self->field_54);  // +0x54
        uint32_t block[0x10];
        for (int i = 0; i < 0x10; ++i)
            block[i] = reinterpret_cast<uint32_t *>(element + 0x90)[i];
        for (int i = 0; i < 0x10; ++i)
            reinterpret_cast<uint32_t *>(matrix)[i] = block[i];

        uint32_t *src = *reinterpret_cast<uint32_t **>(source);
        uint32_t v_d0 = src[0xD0 / 4];
        uint32_t v_d4 = src[0xD4 / 4];
        uint32_t v_d8 = src[0xD8 / 4];
        uint32_t v_dc = src[0xDC / 4];
        *reinterpret_cast<uint32_t *>(matrix + 0x40) = v_d0;
        *reinterpret_cast<uint32_t *>(matrix + 0x44) = v_d4;
        *reinterpret_cast<uint32_t *>(matrix + 0x48) = v_d8;
        *reinterpret_cast<uint32_t *>(matrix + 0x4C) = v_dc;

        reinterpret_cast<Slot9Fn>(vtable[9])(                     // slot +0x24
            self, matrix, reinterpret_cast<void *>(self->field_08));  // +0x08
        uint8_t ok2 = reinterpret_cast<Slot8Fn>(vtable[8])(       // slot +0x20
            self, reinterpret_cast<void *>(self->field_08));      // +0x08

        uint8_t *end = index_b * 0x160 + array_base;
        if (ok2) {
            for (uint8_t *p = index_a * 0x160 + array_base; p != end;
                 p += 0x160) {
                *reinterpret_cast<uint32_t *>(p) =
                    reinterpret_cast<uint32_t>(matrix);
                *reinterpret_cast<uint32_t *>(p + 4) = v_d8;
            }
            flags->flag_5C = 1;
        } else {
            for (uint8_t *p = index_a * 0x160 + array_base; p != end;
                 p += 0x160) {
                *reinterpret_cast<uint32_t *>(p + 8) =
                    reinterpret_cast<uint32_t>(matrix);
                *reinterpret_cast<uint32_t *>(p + 0xC) = v_d8;
            }
            flags->flag_5D = 1;
        }
    }

    uint32_t *base = reinterpret_cast<uint32_t *>(self->field_58);  // +0x58
    uint32_t *a = base + index_a;
    uint32_t *b = base + index_b;
    if (a != b) {
        uint32_t *v = *reinterpret_cast<uint32_t **>(source);
        while (a != b)
            *a++ = *v;
    }
}
}
