// update.cpp - see include/mkdx/core/update.h.
//
// Every function carries `@lift <VA>` plus the measured annotations, as the
// batch method requires. SEH frames and /GS cookie epilogues are compiler
// scaffolding and are not reconstructed.
#include <cstring>
#include "mkdx/core/update.h"
namespace mkdx {
// 0x007B5DA0 - progress bit test: divides 2 by the +0xF8 count, then tests
// bit (2 % count) of the dword array at +0xF4. Object in EAX.
// @lift 007B5DA0
// @this esi   (esi = eax at entry)
// @class UpdateProgress
// @branches 0
// @indirect 0
bool UpdateProgress::TestBit()
{
    u32 quotient = 2 / fieldF8;              // one div in the lift
    u32 remainder = 2 - quotient * fieldF8;
    return (fieldF4[quotient] & (1u << remainder)) != 0;
}
// 0x00802C60 - update gate: false when the AM updater is inactive, otherwise
// probes the +0x04 target through vtable slot 9 and keeps the update when the
// probe block's +0x48 field is clear or its +0x78 field is set.
// @lift 00802C60
// @this eax   (eax = [0x00EC29FC], the amUpdater singleton)
// @class AmUpdaterGateView
// @branches 3
// @indirect 1
// @extra 0x00 (the active byte is read as `[eax]`, with no explicit +0 offset)
bool UpdateApplyGate()
{
    AmUpdaterGateView *updater = *(AmUpdaterGateView **)0x00EC29FC;
    if (updater->active == 0)
        return false;
    void *target = updater->field04;                    // +0x04
    void **vtable = *(void ***)target;
    AmGateResult result;
    ((void (*)(void *, AmGateResult *))vtable[0x24 / 4])(target, &result);
    return result.field48 == 0 || result.field78 != 0;
}
// 0x004013E0 - server L.E. installed predicate: probes [ebp+8] through
// vtable slot 9 and compares the four words of the result block.
// @lift 004013E0
// @this eax   (eax = [ebp+8], the probe)
// @class UpdateProbe
// @branches 3
// @indirect 1
// @extra 0x00 (the flag byte is read as `[eax]`, with no explicit +0 offset)
bool UpdateServerLeInstalled(UpdateProbe *probe)
{
    if (probe->flag00 == 0)
        return true;
    void *target = probe->field04;                     // +0x04
    void **vtable = *(void ***)target;
    UpdateProbeResult result;
    ((void (*)(void *, UpdateProbeResult *))vtable[0x24 / 4])(target, &result);
    if (result.word40 == result.word3C && result.word42 <= result.word3E)
        return true;
    return result.word40 < result.word3C;
}
// 0x007B5BD0 - progress display: formats the new value as wide text,
// fullwidth-converts it and assigns it to the +0xD8 string. Object in EDI,
// value is the stack argument.
// @lift 007B5BD0
// @this edi
// @class UpdateProgressDisplay
// @branches 2
// @indirect 0
// @extra 0xD8 (the name string is reached with lea)
void UpdateProgressDisplay::SetValue(u32 value)
{
    if (field100 == value)                 // +0x100
        return;
    field100 = value;
    wchar_t wide[0x102];
    // real: edx = &wide, stack = 0x009FB528, value
    FormatProgressText(wide, (const void *)0x009FB528, value);   // 0x007B62C0
    // real: edx = &wide, esi = 4
    AsciiToFullwidth(wide, 4);                                   // 0x004BAB10
    u32 length = 0;
    while (wide[length] != 0)
        length++;
    StringAssignEx(&nameD8, (const char *)wide, length);                       // 0x0040FFC0
}
// 0x00803280 - update check predicate: false when the probe is mid-update,
// the AM updater is inactive, the probe reports a mode above 0x69 or the
// second probe does not report mode 2; otherwise the auth status predicate
// decides.
// @lift 00803280
// @this eax   (eax = [ebp+8], the probe)
// @class UpdateProbe
// @branches 7
// @indirect 2
// @extra 0x00 (the flag dword is read as `[eax]`, with no explicit +0 offset)
bool UpdateCheckPredicate(UpdateProbe *probe)
{
    if (probe->field04 != 0 || probe->flag00 == 1 || probe->flag00 == 2)
        return false;
    void *updater = *(void **)0x00EC29FC;               // amUpdater singleton
    if (*(u8 *)updater == 0)
        return false;
    void *target = *(void **)((u8 *)updater + 4);
    void **vtable = *(void ***)target;
    struct ProbeBlock {
        u32 field00;               // +0x00
        u32 field04;               // +0x04
        u32 field08;               // +0x08
    };
    ProbeBlock first;
    ((void (*)(void *, ProbeBlock *))vtable[0x24 / 4])(target, &first);
    if ((s32)first.field08 > 0x69)      // setg: signed
        return false;
    if (*(u8 *)updater == 0)            // repeated null test in the lift
        return false;
    ProbeBlock second;
    ((void (*)(void *, ProbeBlock *))vtable[0x24 / 4])(target, &second);
    if (second.field00 != 2)
        return false;
    return AllnetAuthStatusPredicate(updater);          // 0x004012F0
}
// 0x00711040 - constructor of the update record: writes the "MKdc" magic pair,
// zeroes three sub-blocks and the 0x28-dword field array. The record arrives
// in ESI.
// @lift 00711040
// @this esi
// @class UpdateRecord
// @branches 0
// @indirect 0
// @delegated 0x114 0x118 0x11C 0x120 0x124 0x128 0x12C 0x130 0x134 0x138 0x13C 0x140 0x144 0x148 0x14C 0x150 0x154 0x158 0x15C 0x160 0x164 0x168 0x16C 0x170 0x174 0x178 0x17C 0x180 0x184 0x188 0x18C 0x190 0x194 0x198 0x19C 0x1A0 0x1A4 0x1A8 0x1AC (the array elements of words110 written by the loop)
// @extra 0x00 0x10 0x90 0x1B8 (named fields the lift reaches without a counted +offset or with lea)
void UpdateRecord::Construct()
{
    magic = 0x64634B4D;                // "MKdc"
    magic2 = 0x00F5B4CA;
    field08 = 0;
    field0C = 0;
    field1B0 = 0;
    field1B4 = 0;
    Memset(buf10, 0, 0x80);             // 0x008C6F7E
    Memset(buf90, 0, 0x80);
    for (u32 i = 0; i < 0x28; i++)
        words110[i] = 0;
    Memset(buf1B8, 0, 0xF7);
}
// 0x0071DDF0 - boot-limit asset loader: builds std::strings from the file
// name (ECX) and base path (EDX), hands them to the file-save system update
// (0x00852F20; destination in EDX, size/id on the stack), releases the
// temporaries and returns true. The SEH frame is compiler scaffolding.
// @lift 0071DDF0
// @this none (ECX = file name, EDX = base path, three stack arguments)
// @branches 4
// @indirect 2
bool AssetBootLimitLoad(const char *file, const char *basePath, void *dest,
                        u32 size, u32 id)
{
    (void)dest;                             // EDX argument, see the call below
    GuestString stringA;
    GuestString stringB;
    u8 result[0x10];
    StringAssign(&stringA, file, strlen(file));         // 0x00404BA0
    StringAssign(&stringB, basePath, strlen(basePath)); // 0x00404BA0
    // real: ECX = &result, EDX = dest, stack = [0x00EC29F8], &stringA,
    // &stringB, size, 1, id
    ClFileSaveSystemUpdate(&result, g_fileSaveSystem, &stringA, &stringB,
                           size, 1, id);                // 0x00852F20
    if (stringB.capacity >= 0x10) {                      // exact slot mapping inferred
        --g_liveBlockCount;
        g_free(stringB.data.heap);
    }
    if (stringA.capacity >= 0x10) {
        --g_liveBlockCount;
        g_free(stringA.data.heap);
    }
    return true;
}
// 0x00803A30 - copies the twelve detail strings out of the auth-info block:
// MuchaAuthInfoRetrieval fills the stack block, then each string is assigned
// with StringAssign (ECX = destination). Object in ESI. The stack-slot offsets
// are the lift's esp-relative values; the block layout itself comes from the
// external helper and is not resolved here.
// @lift 00803A30
// @this esi
// @class UpdateDetailStrings
// @branches 13
// @indirect 0
// @extra 0x1420 (the string array is reached with lea)
void UpdateDetailStringsCopy(UpdateDetailStrings *self)
{
    u8 params[0xEEC];
    // real: eax = [0x00EC29FC] (amUpdater), edx = params
    if (!MuchaAuthInfoRetrieval(*(void **)0x00EC29FC, params))   // 0x00401210
        return;
    const char *text = (const char *)params + 0x508;
    StringAssign(&self->names[1], text, strlen(text));            // 0x00404BA0
    text = (const char *)params + 0xBA8;
    StringAssign(&self->names[2], text, strlen(text));
    text = (const char *)params + 0x518;
    StringAssign(&self->names[3], text, strlen(text));
    text = (const char *)params + 0xE88;
    StringAssign(&self->names[5], text, strlen(text));
    text = (const char *)params + 0xBE8;
    StringAssign(&self->names[6], text, strlen(text));
    text = (const char *)params + 0xC88;
    StringAssign(&self->names[7], text, strlen(text));
    text = (const char *)params + 0xD08;
    StringAssign(&self->names[8], text, strlen(text));
    text = (const char *)params + 0xD88;
    StringAssign(&self->names[9], text, strlen(text));
    text = (const char *)params + 0xE08;
    StringAssign(&self->names[10], text, strlen(text));
    text = StdStringHelper803C50();                              // 0x00803C50
    StringAssign(&self->names[0], text, strlen(text));
    text = (const char *)params + 0x208;
    StringAssign(&self->names[11], text, strlen(text));
    text = AmUpdaterGetStringField30();                          // 0x00803CE0
    StringAssign(&self->names[4], text, strlen(text));
}
}
