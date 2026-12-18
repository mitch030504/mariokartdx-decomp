// asset8_misc.cpp - cont-asset8 mixed asset functions (see
// include/mkdx/core/asset_cont8.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt; every guest branch, call target and stored field is
// kept. Where the evidence stops the text says so instead of guessing.
#include "mkdx/core/asset_cont8.h"
namespace mkdx {
// 0x00744BA0 - returns a dword field (+0x38) of the object passed in ECX.
u32 Sub744BA0(void *object);
// 0x0047B0C0 - needle search wrapper: the string is inherited in ECX, the
// needle in EDX, two stack arguments.
s32 FindNeedle(const char *needle, u32 arg8, u32 argC);
// 0x0047CC70 - descriptor lookup (descriptor in ECX), result in EAX.
s32 Sub47CC70(void *desc);
// 0x00461480 - builds a string from a source record (ECX out, source pushed).
void Sub461480(GuestString *out, void *source);
// 0x006113E0 - descriptor helper (descriptor in EDX, string and value pushed).
void Sub6113E0(void *desc, GuestString *str, u32 value);
// 0x0076DBA0 / 0x0076E9C0 - 0x48-byte handle initialisers. The object arrives
// in EAX (no stack argument) and the result is returned in EAX.
u32 Sub76DBA0(void *object);
u32 Sub76E9C0(void *object);
// 0x0076DD40 / 0x0076EB60 - handle setters (the string data is pushed).
void Sub76DD40(const void *string);
void Sub76EB60(const void *string);
// 0x00847AC0 - submit helper; six pushed arguments, roles not established.
void Sub847AC0(const void *name, const void *text, u32 type, u32 mode,
               u32 one, u32 zero);
// 0x00943380 / 0x0094347C - IAT slots: a two-argument call returning a pointer
// that is released through the second slot when it is non-null. Their exact
// roles are not established; the second slot is the string-release slot used
// elsewhere in the tree.
extern void *(*g_iat943380)(const void *, const void *);   // 0x00943380
extern void (*g_iat94347C)(void *p);                        // 0x0094347C
// 0x0099265C - float copied into the inner object's +0x144.
extern float g_float99265C;                                 // 0x0099265C
// The overflow-checked element size MSVC emits for `new u32[count]`: the
// mul/seto/neg/or sequence turns an overflow into 0xFFFFFFFF.
static void *ArrayNew(u32 count)
{
    u32 size = count > 0x3FFFFFFFu ? 0xFFFFFFFFu : count * 4;
    return OperatorNew(size);                              // 0x00830CA0
}
// ---------------------------------------------------------------------------
// 0x0060FBB0 - kart entry array build (symbol map asset_bin_0060FBB0). Owner
// at [ebp+8] in EBX, ret 4.
//
// The entry count comes from the +0x2C object; four parallel arrays are
// allocated; per entry the 0x1C-byte name record is matched against seven
// string descriptors and the matching branch fills one of the +0x255C..+0x2568
// arrays with handles or 0x228-byte entry objects.
// ---------------------------------------------------------------------------
// @lift 0060FBB0
// @this ebx
// @class KartEntryOwner
// @branches 30
// @indirect 2
// @extra 0x2C 0x9C 0xE9C 0x2578 0x258C (lea/indexed accesses)
void KartEntryArrayBuild(KartEntryOwner *self)
{
    // 0060FBDB: entry count.
    u32 count = Sub744BA0((u8 *)self + 0x2C);               // 0x00744BA0
    self->field2558 = count;
    if ((s32)count <= 0)
        return;

    // 0060FBF6: four parallel arrays of count dwords.
    self->field255C = (u32)(uintptr_t)ArrayNew(count);
    self->field2560 = (u32)(uintptr_t)ArrayNew(count);
    self->field2564 = (u32)(uintptr_t)ArrayNew(count);
    self->field2568 = (u32)(uintptr_t)ArrayNew(count);

    u32 i = 0;                                             // [ebp-0x3C]
    u8 *nameRecord = (u8 *)&self->field9C;                  // [ebp-0x34]
    u32 *cursor78 = &self->field2578;                       // [ebp-0x40]
    u32 *cursor8C = &self->field258C;                       // [ebp-0x38]
    while ((s32)i < (s32)self->field2558) {
        u32 *arr5C = (u32 *)(uintptr_t)self->field255C;
        u32 *arr60 = (u32 *)(uintptr_t)self->field2560;
        u32 *arr64 = (u32 *)(uintptr_t)self->field2564;
        u32 *arr68 = (u32 *)(uintptr_t)self->field2568;
        GuestString *name = (GuestString *)nameRecord;

        // 0060FCB0: reset the three per-entry arrays.
        arr60[i] = 0;
        arr64[i] = 0;
        arr68[i] = 0xFFFFFFFF;

        // 0060FCE1: the name is matched against the descriptors. The first
        // three zero the +0x255C slot; the fourth and fifth fill +0x2578;
        // the sixth fills +0x258C; the seventh and eighth zero the slot.
        // StringFindChar is 0x0047BCE0: this caller pushes (string, needle,
        // count) and inherits ECX/EDX, so the binding of the pushed values to
        // the prototype's parameters is not established.
        if (StringFindChar(name, 3, (const char *)0x009BAF6C, 0, 0) != -1
            || StringFindChar(name, 3, (const char *)0x009BAF70, 0, 0) != -1
            || StringFindChar(name, 3, (const char *)0x009BAF74, 0, 0) != -1) {
            arr5C[i] = 0;
        } else if (StringFindChar(name, 0xB, (const char *)0x009BAF78, 0, 0) != -1
                   || StringFindChar(name, 0xB, (const char *)0x009BAF84, 0, 0) != -1) {
            // 0060FF98: a 0x48-byte handle object for the +0x2578 cursor.
            u32 handle = (u32)(uintptr_t)OperatorNew(0x48);  // 0x00830CA0
            handle = handle != 0 ? Sub76DBA0((void *)(uintptr_t)handle) : 0;
            *cursor78 = handle;
            if (handle != 0) {
                const char *chars = name->capacity < 0x10
                    ? (const char *)name->data.sso : name->data.heap;
                Sub76DD40(chars);                          // 0x0076DD40
                cursor78++;
                *(u32 *)(handle + 0x40) = i;
            } else {
                arr5C[i] = 0;
            }
        } else if (StringFindChar(name, 5, (const char *)0x009BAF90, 0, 0) != -1) {
            // 0060FD5E: a 0x48-byte handle object for the +0x258C cursor.
            u32 obj = (u32)(uintptr_t)OperatorNew(0x48);
            u32 handle = obj != 0 ? Sub76E9C0((void *)(uintptr_t)obj) : 0;
            *cursor8C = handle;
            if (handle != 0) {
                const char *chars = name->capacity < 0x10
                    ? (const char *)name->data.sso : name->data.heap;
                Sub76EB60(chars);                          // 0x0076EB60
                cursor8C++;
            } else {
                arr5C[i] = 0;
            }
        } else if (FindNeedle((const char *)0x009BAF98,
                              (u32)(uintptr_t)name, 0) != -1) {
            // 0060FDA8
            arr5C[i] = 0;
        } else if (Sub47CC70((void *)0x009BAFA0) == 0) {
            // 0060FDBB
            arr5C[i] = 0;
        } else {
            // 0060FDD5: the 0x228-byte entry object.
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
            arr5C[i] = obj;

            // 0060FE09: mode word from the entry flags (+0xE9C/+0xE9E).
            u32 mode = 0;                                  // [ebp-0x30]
            const char *text = 0;                          // ecx
            if (*(u32 *)(nameRecord + 0x710) != 0) {
                text = *(u32 *)(nameRecord + 0x714) >= 0x10
                    ? *(const char **)(nameRecord + 0x700)
                    : (const char *)(nameRecord + 0x700);
                if (self->fieldE9C[i].kind == 1)
                    mode = 2;
                if (self->fieldE9C[i].sub == 1)
                    mode |= 8;
                else
                    mode |= 4;
            }

            // 0060FE5A: submit; the argument order follows the push order and
            // the roles are not established.
            const char *nameData = name->capacity < 0x10
                ? (const char *)name->data.sso : name->data.heap;
            Sub847AC0(nameData, text, 0x46, mode, 1, 0);    // 0x00847AC0

            // 0060FE84: the inner object of the entry.
            u32 inner = *(u32 *)(uintptr_t)arr5C[i];
            if (inner != 0)
                *(u32 *)(inner + 0x134) = 2;
            inner = *(u32 *)(uintptr_t)arr5C[i];
            if (inner != 0)
                *(u32 *)(inner + 0x138) = 1;
            inner = *(u32 *)(uintptr_t)arr5C[i];
            if (inner != 0) {
                *(u32 *)(inner + 0x140) = 1;
                *(float *)(inner + 0x144) = g_float99265C;  // fld/fstp 0x0099265C
            }

            // 0060FED7: derived name; the two IAT calls compare it with
            // 0x009B0C74 and release the non-null result (roles not
            // established).
            GuestString derived;                           // [ebp-0x2C]
            Sub461480(&derived, nameRecord);                // 0x00461480
            u32 suffix = FindNeedle((const char *)0x0099CBB4,
                                    (u32)(uintptr_t)&derived, 0);
            Sub6113E0((void *)0x009BAFA8, &derived, suffix); // 0x006113E0
            const char *chars = derived.capacity < 0x10
                ? (const char *)derived.data.sso : derived.data.heap;
            void *found = g_iat943380(chars, (const void *)0x009B0C74);
            if (found != 0)
                g_iat94347C(found);
            if (found != 0) {
                // 0060FF2A: another 0x228-byte object, stored in +0x2560.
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
                arr60[i] = obj2;
                const char *chars2 = derived.capacity < 0x10
                    ? (const char *)derived.data.sso : derived.data.heap;
                Sub847AC0(chars2, 0, 0x46, mode, 1, 0);     // 0x00847AC0
            }
            StdStringDtor(&derived);                       // 0x00404710
        }

        i++;
        nameRecord += 0x1C;
    }
}
}
