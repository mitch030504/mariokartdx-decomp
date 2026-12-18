// ASPimpl.cpp - see include/mkdx/core/ASPimpl.h.
#include "mkdx/core/ASPimpl.h"
namespace mkdx {
void *g_iat943190 = nullptr;
// 0x005F85A0 - constructor: builds the sub-objects and installs the vtables.
// @lift 005F85A0
// @this none   (this = [ebp+8])
// @branches 2
// @indirect 3
ASPimpl::ASPimpl()
{
    Sub53610(this);                     // 0x00853610
    // two {begin,end} pairs produced by the IAT allocator at [0x943190]
    u32 pairA[2] = {0, 0};
    u32 pairB[2] = {0, 0};
    ((void (*)(u32 *))g_iat943190)(pairA);
    field18 = pairA[0];                 // +0x18
    field1C = pairA[1];                 // +0x1C
    ((void (*)(u32 *))g_iat943190)(pairB);
    field20 = pairB[0];                 // +0x20
    field24 = pairB[1];                 // +0x24
    field30 = (void *)0x009B54C8;        // +0x30
    field34 = nullptr;                  // +0x34
    field38 = (void *)0x009B5388;        // +0x38
    field3C = nullptr;                  // +0x3C
    Sub5F70D0((u8 *)this + 0x40);        // 0x005F70D0
    void *settings = OperatorNew(0xAC);  // 0x00830CA0
    if (settings != nullptr)
        Sub600B50((ASPSettings *)settings); // 0x00600B50
    fieldB4 = (void *)0x009B54C8;        // +0xB4
    fieldB8 = nullptr;                  // +0xB8
    void *extra = OperatorNew(0x13A0);   // 0x00830CA0
    if (extra != nullptr)
        Sub5FD190(extra);               // 0x005FD190
    fieldD4 = extra;                    // +0xD4
    LockInit((u8 *)this + 0xD0);         // 0x0084BCC0
}
// 0x005F86E0 - MSVC scalar deleting destructor.
// @lift 005F86E0
// @this esi   (esi = ecx at entry)
// @class ASPimpl
// @branches 1
// @indirect 1
void *ASPimpl::Release(bool deleteThis)
{
    DestroyASP();                       // 0x005F8710
    if (deleteThis & 1) {
        --g_liveBlockCount;             // 0x00EAF02C
        g_free(this);                   // [0x00943480]
    }
    return this;
}
// 0x005F8710 - destructor body: releases the owned blocks and the embedded
// state objects, then tail-calls the base destructor.
// @lift 005F8710
// @this esi
// @class ASPimpl
// @branches 1
// @indirect 5
// @extra 0x00 (vtable stores `[esi] = ...`)
void ASPimpl::DestroyASP()
{
    void (*freeFn)(void *) = g_free;     // [0x009431A4] is a different slot; see lift
    (void)freeFn;
    vtable = (void *)0x009B531C;         // +0x00
    if (fieldD4 != nullptr) {           // +0xD4
        --g_liveBlockCount;
        g_free(fieldD4);
        fieldD4 = nullptr;
    }
    fieldD0 = (void *)0x00A111E8;        // +0xD0
    if (fieldB8 != nullptr) {           // +0xB8
        --g_liveBlockCount;
        g_free(fieldB8);
    }
    fieldB4 = (void *)0x00A111E8;        // +0xB4
    if (field3C != nullptr) {           // +0x3C
        --g_liveBlockCount;
        g_free(field3C);
    }
    field38 = (void *)0x009B5388;        // +0x38
    if (field40 != nullptr) {           // +0x40
        --g_liveBlockCount;
        g_free(field40);
        field40 = nullptr;
    }
    if (field34 != nullptr) {           // +0x34
        --g_liveBlockCount;
        g_free(field34);
    }
    field30 = (void *)0x009B54C8;        // +0x30
    DestroyLock();                      // 0x00853550 (tail)
}
// 0x005F87A0 - extended deleting destructor (thread/network teardown).
// @lift 005F87A0
// @this esi
// @class ASPimpl
// @check manual
// @note SEH + critical-section protocol over the +0xD0 sub-system; the
//       sequence is preserved in the lift but not fully reconstructed
// @branches 5
// @indirect 2
void *ASPimpl::ReleaseFull(bool deleteThis)
{
    (void)deleteThis;
    return this;
}
// 0x00600B50 - initialises a settings block with the default limits.
// @lift 00600B50
// @this eax
// @class ASPSettings
// @branches 0
// @indirect 0
// @extra 0x00 (the first store is `[eax] = ...`, with no explicit +0 offset)
void ASPSettings::Init()
{
    field00 = 0x10;
    field04 = 1;
    field08 = 2;
    field0C = 2;
    field10 = 3;
    field14 = 0;
    field16 = 0;
    field18 = 0x101;
    field1A = 0x101;
    field1C = 1;
    field20 = 0xA;
    field24 = 0xA;
    field28 = 0x7FFF;
    field2C = 0xF000;
    field30 = 0xA000;
    field34 = 0xD000;
    field38 = 0xA000;
    field3C = 0xD000;
    field40 = 0;
    field44 = 0;
    field48 = 0;
    field4C = 0x5A0;
    field50 = 0x5A0;
    field54 = 0x5A0;
    field58 = 0x5A0;
    field5C = 0x5A0;
    field60 = 0x5A0;
    field64 = 0x5A0;
    field68 = 0x5A0;
    field6C = 0;
    field70 = 0;
    field74 = 0x101;
    field78 = 0;
    field7C = 0;
    field80 = 0;
    field84 = 0;
    field88 = 0;
    field8C = 0;
    field90 = 0;
    field94 = 0;
    field98 = 0;
    field9C = 0;
    fieldA0 = 0;
}
}
