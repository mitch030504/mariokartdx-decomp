// asset8_entry.cpp - cont-asset8 entry-array functions (see
// include/mkdx/core/asset_cont8.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt; every guest branch, call target and stored field is
// kept. Where the evidence stops the text says so instead of guessing.
#include "mkdx/core/asset_cont8.h"
namespace mkdx {
// 0x0072DA80 / 0x0072DB20 / 0x0072E010 - the three-call setup of the +0x25A0
// sub-object. 0x0072DA80 also receives a value in EAX (the first string data).
void Sub72DA80(void *sub, const void *s2, const void *eaxArg);
void Sub72DB20(void *sub);
void Sub72E010(void *object, void *sub);
// Helpers shared with the other continuation files (declared per translation
// unit, with the register conventions noted in asset8_misc.cpp).
u32 Sub744BA0(void *object);
u32 Sub76DBA0(void *object);
u32 Sub76E9C0(void *object);
void Sub76DD40(const void *string);
void Sub76EB60(const void *string);
s32 Sub47CC70(void *desc);
void Sub461480(GuestString *out, void *source);
void Sub6113E0(void *desc, GuestString *str, u32 value);
// 0x00943380 / 0x0094347C - IAT slots: a two-argument call returning a pointer
// that is released through the second slot when it is non-null. Their exact
// roles are not established; the second slot is the string-release slot used
// elsewhere in the tree.
extern void *(*g_iat943380)(const void *, const void *);   // 0x00943380
extern void (*g_iat94347C)(void *p);                        // 0x0094347C
// 0x0099265C - float copied into the inner object's +0x144.
extern float g_float99265C;                                 // 0x0099265C
// The overflow-checked element size MSVC emits for `new u32[count]` (as in
// 0060FBB0).
static void *ArrayNew(u32 count)
{
    u32 size = count > 0x3FFFFFFFu ? 0xFFFFFFFFu : count * 4;
    return OperatorNew(size);                              // 0x00830CA0
}
// Sets bit `value % div` of the `value / div` word of the bitmap.
static void SetSelectorBit(u32 *bitmap, u32 div, u32 value)
{
    bitmap[value / div] |= 1u << (value % div);
}
// ---------------------------------------------------------------------------
// 0x0073B6A0 - bridge-back entry build (symbol map
// asset_kp_l_n_area6_bridge_back_b_0073B6A0). Owner at [ebp+8] in EBX, ret 4.
//
// Guarded by +0x265D; the +0x25A0 sub-object is set up from two embedded
// strings; the count comes from the +0x20 object and four parallel arrays are
// allocated; per entry the 0x1C-byte name record is matched against the same
// seven string descriptors as 0060FBB0, filling handle cursor arrays at
// +0x2558 / +0x256C or a 0x228-byte entry object; finally four selector bits
// are set in the +0x2644 bitmap.
// ---------------------------------------------------------------------------
// @lift 0073B6A0
// @this ebx
// @class BridgeBackOwner
// @branches 38
// @indirect 2
// @extra 0x90 0xE90 0x2558 0x256C (lea/indexed accesses)
void BridgeBackLoad(BridgeBackOwner *self)
{
    // 0073B6CE: one-shot guard.
    if (self->field265D != 0)
        return;

    // 0073B6DB: two embedded strings (0x2490, 0x24AC) feed the +0x25A0
    // sub-object, which the +0x20 object then consumes.
    {
        const void *s1 = self->field24A4 < 0x10
            ? (const void *)((u8 *)self + 0x2490)
            : (const void *)(uintptr_t) * (u32 *)((u8 *)self + 0x2490);
        const void *s2 = self->field24C0 < 0x10
            ? (const void *)((u8 *)self + 0x24AC)
            : (const void *)(uintptr_t)self->field24AC;
        void *sub = (u8 *)self + 0x25A0;
        Sub72DA80(sub, s2, s1);                             // 0x0072DA80
        Sub72DB20(sub);                                     // 0x0072DB20
        Sub72E010((u8 *)self + 0x20, sub);                   // 0x0072E010
    }

    // 0073B724: either build the +0x258C object or set a selector bit.
    if (self->field30 != 0) {
        u32 obj = (u32)(uintptr_t)OperatorNew(0x228);       // 0x00830CA0
        if (obj != 0) {
            *(u32 *)(obj + 0x00) = 0;
            *(u32 *)(obj + 0x04) = 0;
            *(u32 *)(obj + 0x08) = 0;
            *(u32 *)(obj + 0x0C) = 0;
            *(u16 *)(obj + 0x18) = 1;
            *(u32 *)(obj + 0x1C) = 0;
        } else {
            obj = 0;
        }
        self->field258C = obj;
        if (obj != 0) {
            const void *arg1 = self->field34 >= 0x10
                ? (const void *)(uintptr_t)self->field20
                : (const void *)((u8 *)self + 0x20);
            Sub847AC0((void *)(uintptr_t)obj, (void *)arg1, 0, 8, 0, 1, 0); // 0x00847AC0
        }
    } else {
        // 0073B78A: 1 / [0x2654].
        SetSelectorBit(&self->field2650, self->field2654, 1);
    }
    // 0073B7AB: 0 / [0x2648].
    SetSelectorBit(&self->field2644, self->field2648, 0);

    // 0073B7CC: entry count.
    u32 count = Sub744BA0((u8 *)self + 0x20);               // 0x00744BA0
    self->field2590 = count;
    if ((s32)count > 0) {
        // 0073B7E1: four parallel arrays.
        self->field2594 = (u32)(uintptr_t)ArrayNew(count);
        self->field2598 = (u32)(uintptr_t)ArrayNew(count);
        self->field259C = (u32)(uintptr_t)ArrayNew(count);
        self->field261C = (u32)(uintptr_t)ArrayNew(count);

        u32 i = 0;                                         // esi
        u8 *nameRecord = (u8 *)&self->field90;              // edi
        u32 *cursor58 = (u32 *)((u8 *)self + 0x2558);       // [ebp-0x3C]
        u32 *cursor6C = (u32 *)((u8 *)self + 0x256C);       // [ebp-0x38]
        while ((s32)i < (s32)self->field2590) {
            GuestString *name = (GuestString *)nameRecord;
            u32 *arrA = (u32 *)(uintptr_t)self->field2594;
            u32 *arrB = (u32 *)(uintptr_t)self->field2598;
            u32 *arrC = (u32 *)(uintptr_t)self->field259C;
            u32 *arrD = (u32 *)(uintptr_t)self->field261C;

            // 0073B892: reset the three arrays.
            arrB[i] = 0;
            arrC[i] = 0;
            arrD[i] = 0xFFFFFFFF;

            // 0073B8C3: descriptor matching. StringFindChar is 0x0047BCE0:
            // this caller pushes (string, needle, count) and inherits
            // ECX/EDX, so the binding of the pushed values to the prototype's
            // parameters is not established.
            if (StringFindChar(name, 3, (const char *)0x009BAF6C, 0, 0) != -1
                || StringFindChar(name, 3, (const char *)0x009BAF70, 0, 0) != -1
                || StringFindChar(name, 3, (const char *)0x009BAF74, 0, 0) != -1) {
                arrA[i] = 0;
            } else if (StringFindChar(name, 0xB, (const char *)0x009BAF78, 0, 0) != -1
                       || StringFindChar(name, 0xB, (const char *)0x009BAF84, 0, 0) != -1) {
                // 0073BB98: a 0x48-byte handle object for the +0x256C cursor.
                u32 obj = (u32)(uintptr_t)OperatorNew(0x48);
                u32 handle = obj != 0 ? Sub76DBA0((void *)(uintptr_t)obj) : 0;
                *cursor6C = handle;
                if (handle != 0) {
                    const char *chars = name->capacity < 0x10
                        ? (const char *)name->data.sso : name->data.heap;
                    Sub76DD40(chars);                      // 0x0076DD40
                    cursor6C++;
                    *(u32 *)(handle + 0x40) = i;
                }
                arrA[i] = 0;                               // 0073BBE0
            } else if (FindNeedle((const char *)0x009BAF90,
                                  (u32)(uintptr_t)name, 0) != -1) {
                // 0073B943: a 0x48-byte handle object for the +0x2558 cursor.
                u32 obj = (u32)(uintptr_t)OperatorNew(0x48);
                u32 handle = obj != 0 ? Sub76E9C0((void *)(uintptr_t)obj) : 0;
                *cursor58 = handle;
                if (handle != 0) {
                    const char *chars = name->capacity < 0x10
                        ? (const char *)name->data.sso : name->data.heap;
                    Sub76EB60(chars);                      // 0x0076EB60
                    cursor58++;
                }
                arrA[i] = 0;                               // 0073BBE0
            } else if (FindNeedle((const char *)0x009BAF98,
                                  (u32)(uintptr_t)name, 0) != -1) {
                // 0073B98D
                arrA[i] = 0;
            } else if (Sub47CC70((void *)0x009BAFA0) == 0) {
                // 0073B9A5: store the zero result and move on.
                arrA[i] = 0;
            } else {
                // 0073B9B5: 0x228-byte entry object.
                if (FindNeedle((const char *)0x009F07B0,
                               (u32)(uintptr_t)name, 0) != -1)
                    self->field18CB90 = i;
                const char *nameData = name->capacity < 0x10
                    ? (const char *)name->data.sso : name->data.heap;
                u32 obj = (u32)(uintptr_t)OperatorNew(0x228);
                if (obj != 0) {
                    *(u32 *)(obj + 0x00) = 0;
                    *(u32 *)(obj + 0x04) = 0;
                    *(u32 *)(obj + 0x08) = 0;
                    *(u32 *)(obj + 0x0C) = 0;
                    *(u16 *)(obj + 0x18) = 1;
                    *(u32 *)(obj + 0x1C) = 0;
                } else {
                    obj = 0;
                }
                arrA[i] = obj;

                // 0073BA16: mode word from the entry flags (+0xE90/+0xE92).
                u32 mode = 0;
                const char *text = 0;
                if (*(u32 *)(nameRecord + 0x710) != 0) {
                    text = *(u32 *)(nameRecord + 0x714) >= 0x10
                        ? *(const char **)(nameRecord + 0x700)
                        : (const char *)(nameRecord + 0x700);
                    if (self->fieldE90[i].kind == 1)
                        mode = 2;
                    if (self->fieldE90[i].sub == 1)
                        mode |= 8;
                    else
                        mode |= 4;
                }

                // 0073BA75: submit; argument roles are not established.
                Sub847AC0((void *)(uintptr_t)*(u32 *)(uintptr_t)arrA[i],
                           (void *)nameData, (u32)(uintptr_t)text, 0x46, mode, 1, 0); // 0x00847AC0

                // 0073BA84: the entry's inner object.
                u32 inner = *(u32 *)(uintptr_t)arrA[i];
                if (inner != 0)
                    *(u32 *)(inner + 0x134) = 2;
                inner = *(u32 *)(uintptr_t)arrA[i];
                if (inner != 0)
                    *(u32 *)(inner + 0x138) = 1;
                inner = *(u32 *)(uintptr_t)arrA[i];
                if (inner != 0) {
                    *(u32 *)(inner + 0x140) = 1;
                    *(float *)(inner + 0x144) = g_float99265C;
                }

                // 0073BAD7: derived name; the two IAT calls compare it with
                // 0x009B0C74 and release the non-null result (roles not
                // established).
                GuestString derived;                   // [ebp-0x2C]
                Sub461480(&derived, nameRecord);        // 0x00461480
                u32 suffix = FindNeedle((const char *)0x0099CBB4,
                                        (u32)(uintptr_t)&derived, 0);
                Sub6113E0((void *)0x009BAFA8, &derived, suffix); // 0x006113E0
                const char *chars = derived.capacity < 0x10
                    ? (const char *)derived.data.sso : derived.data.heap;
                void *found = g_iat943380(chars, (const void *)0x009B0C74);
                if (found != 0)
                    g_iat94347C(found);
                if (found != 0) {
                    // 0073BB2A: another 0x228-byte object in +0x2598.
                    u32 obj2 = (u32)(uintptr_t)OperatorNew(0x228);
                    if (obj2 != 0) {
                        *(u32 *)(obj2 + 0x00) = 0;
                        *(u32 *)(obj2 + 0x04) = 0;
                        *(u32 *)(obj2 + 0x08) = 0;
                        *(u32 *)(obj2 + 0x0C) = 0;
                        *(u16 *)(obj2 + 0x18) = 1;
                        *(u32 *)(obj2 + 0x1C) = 0;
                    } else {
                        obj2 = 0;
                    }
                    arrB[i] = obj2;
                    const char *chars2 = derived.capacity < 0x10
                        ? (const char *)derived.data.sso : derived.data.heap;
                    Sub847AC0((void *)(uintptr_t)*(u32 *)(uintptr_t)arrB[i],
                               (void *)chars2, 0, 0x46, mode, 1, 0);
                }
                StdStringDtor(&derived);               // 0x00404710
            }

            i++;
            nameRecord += 0x1C;
        }
    }

    // 0073BC12: four selector bits (values 1, 3, 2, 6) in the +0x2644 bitmap.
    SetSelectorBit(&self->field2644, self->field2648, 1);
    SetSelectorBit(&self->field2644, self->field2648, 3);
    SetSelectorBit(&self->field2644, self->field2648, 2);
    SetSelectorBit(&self->field2644, self->field2648, 6);
}
}
