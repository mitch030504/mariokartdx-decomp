// ---------------------------------------------------------------------------
// boot_cont.cpp - B09-core continuation: the file-save system constructor
// 0x00463E20 and the online/auto-control state machine 0x00465BC0.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86).
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md - structure
//          first, every claim tied to its lift VA, inferred roles marked
//          LIKELY, undecidable regions stated as such.
// ---------------------------------------------------------------------------
#include "mkdx/core/boot.h"
#include "mkdx/core/Common.h"
#include "mkdx/core/Pimpl.h"
namespace mkdx {
// ---------------------------------------------------------------------------
// 0x00463E20 - clFileSaveSystem vtable init / constructor (this in ECX,
// held in ESI). It
//   * releases two intrusive node arrays (16 nodes at +0x08, 128 at +0x188,
//     stride 0x18: {head, ..., count10, object14}; the object is released
//     through vtable slot 0 with argument 1),
//   * allocates the 0x19000-byte block-allocator heap at +0xD90 (with the
//     ChangeDisplaySettings/sprintf/MessageBox failure path shared with
//     DisplayModeList::Build and 0x00430170) and clears it,
//   * resets the allocator/online fields at +0xD88..+0xF44,
//   * compacts the 0x1C-byte record array at +0xED0/+0xED4,
//   * builds the "F:/system/boot_limit.bin" file object, stamps the clock
//     into +0xDC0/+0xDC4, loads System/Config/NetConfig.csv and reads the
//     NET_GAMESERVER_ADDRESS / NET_IGNORE_ALLNET_MAINTENANCE cells, then
//     finalizes the file-save subsystem (0x00850560).
// The SEH scaffolding (fs:[0] chain, security cookie, the try-level byte that
// cycles 1..0xB at frame+0x180) is not reconstructed; the string helpers'
// custom ABIs are recorded at each call site.
// @lift 00463E20
// @this esi
// @class FileSaveSystem
// @extra 0x00
// @branches 37
// @indirect 22
void FileSaveSystem::Init()
{
    // ===== 00463E60..00463EBD: release the two intrusive node arrays =====
    // Node = 0x18 bytes: +0x00 head, +0x10 count, +0x14 object. The object is
    // released with (this = object, arg = 1) through vtable slot 0.
    u8 *node = (u8 *)this + 0x08;                        // lea edi,[esi+0x1c] - 0x14
    for (int i = 0; i < 16; ++i, node += 0x18) {         // [esp+0x10] = 0x10
        *(u32 *)(node + 0x00) = 0;                       // [edi-0x14] = 0
        void *object = *(void **)(node + 0x14);          // [edi]
        if (object != nullptr) {
            void **vtable = *(void ***)object;
            ((void (*)(void *, int))vtable[0])(object, 1);  // call edx, push 1
            *(u32 *)(node + 0x14) = 0;                   // [edi] = 0
        }
        *(u32 *)(node + 0x10) = 0;                       // [edi-4] = 0
    }
    node = (u8 *)this + 0x188;                           // lea edi,[esi+0x19c] - 0x14
    for (int i = 0; i < 128; ++i, node += 0x18) {        // [esp+0x10] = 0x80
        *(u32 *)(node + 0x00) = 0;
        void *object = *(void **)(node + 0x14);
        if (object != nullptr) {
            void **vtable = *(void ***)object;
            ((void (*)(void *, int))vtable[0])(object, 1);
            *(u32 *)(node + 0x14) = 0;
        }
        *(u32 *)(node + 0x10) = 0;
    }
    fieldD88 = 0;                                       // +0xD88
    fieldD8C = 0;                                       // +0xD8C

    // ===== 00463EBF..00463F28: allocator heap ============================
    ++g_liveBlockCount;                                 // [0x00EAF02C]
    void *heap = g_malloc(0x19000);                      // [0x00943374]
    if (heap == nullptr) {
        g_changeDisplaySettings(nullptr, 0);             // [0x0094365C]
        g_sprintf((char *)g_messageBuffer,               // [0x00EAB8A0], [0x009434CC]
                  "malloc fail size(%d), cnt(%d)", 0x19000, g_liveBlockCount);
        g_messageBox(nullptr, (const char *)g_messageBuffer, "malloc error!!", 0x51000);  // [0x00943658]
    }
    fieldD90 = (u32)heap;                                // +0xD90
    Memset(heap, 0, 0x19000);                            // 0x008C6F7E

    // ===== 00463F33..00463F95: field resets ==============================
    fieldD94 = 0;                                       // +0xD94
    fieldD98 = 0;                                       // +0xD98
    fieldD9C = 0;                                       // +0xD9C
    fieldDA0 = 0;                                       // +0xDA0
    fieldDA4 = 0;                                       // +0xDA4
    fieldDA8 = 0;                                       // +0xDA8
    fieldDAC = 0;                                       // +0xDAC
    fieldDAE = 0;                                       // +0xDAE
    fieldDB6 = 0;                                       // +0xDB6
    fieldDB8 = 0;                                       // +0xDB8
    fieldEE0 = 0;                                       // +0xEE0
    fieldEE4 = 0;                                       // +0xEE4
    fieldEE8 = 0;                                       // +0xEE8
    fieldEF9 = 0;                                       // +0xEF9
    fieldF40 = 0;                                       // +0xF40
    fieldF44 = 0;                                       // +0xF44
    field00 = 0;                                        // [esi]

    // ===== 00463F97..00463FF3: compact the record array at +0xED0 ========
    // Records are 0x1C bytes; each is passed to 0x00469800, then the range
    // end is released with 0x0046B410.
    if (fieldED0 != fieldED4) {
        u32 begin = fieldED0;                           // [esi+0xED0]
        u32 end = fieldED4;                             // [esi+0xED4]
        u32 record = begin;
        do {
            Sub469800((void *)record, (void *)begin);   // 0x00469800
            record += 0x1C;
        } while (record != end);
        Sub46B410((void *)end);                         // 0x0046B410
        fieldED4 = end;                                 // +0xED4
    }

    // ===== 00463FF9..00464584: config strings, CSV load, clock stamp =====
    fieldF34 = 0;                                       // +0xF34

    // 00463FF9..00464017: a clCSVObject-like temporary at frame+0x74 whose
    // vtable is 0x00A11480; 0x004BB190 is entered with ECX = frame+0x7C.
    u8 csvTemp[0x20];                                   // frame+0x74
    *(void **)(csvTemp + 0x00) = (void *)0x00A11480;     // [frame+0x74] = vtable
    Sub4BB190(csvTemp + 0x08);                           // 0x004BB190, ECX = frame+0x7C

    // 00464017..004640D3: string temporaries and the boot-limit file open.
    GuestString fileA;                                  // frame+0x14
    GuestString fileB;                                  // frame+0x2C
    fileA.buffer[0] = 0; fileA.size = 0; fileA.capacity = 0x0F;
    fileB.buffer[0] = 0; fileB.size = 0; fileB.capacity = 0x0F;
    StringAssign(&fileA, "boot_limit.bin", 14);          // 0x00404BA0, [0x009B0EEC]
    StringAssign(&fileB, "F:/system/", 10);              // 0x00404BA0, [0x009B0C88]
    // 0x00850650 (StringResetSmall), custom ABI: ECX = &frame+0x04,
    // EDX = &frame+0x24, stack = (&frame+0x74, "rb" [0x009B0C74], 0). It
    // rebinds the file object; the exact operand roles are not established.
    GuestString finalString;                            // frame+0x84
    u16 stateWord = 0x0100;                              // [frame+0x164]
    u32 stateFlags = 0;                                 // [frame+0x15C]
    StringResetSmall(&fileA);                           // 0x00850650

    // 004640D3..00464120: MSVC string destructor pairs (the 0x10 test is the
    // heap/SSO threshold; the object bases in this shifted frame are LIKELY).
    if (fileB.size >= 0x10) {                            // cmp [esp+0x58], 0x10
        --g_liveBlockCount;
        g_free(fileA.buffer);                           // [0x00943480]
    }
    fileB.capacity = 0x0F;
    fileB.size = 0;
    fileA.buffer[0] = 0;
    if (fileA.size >= 0x10) {                            // cmp [esp+0x38], 0x10
        --g_liveBlockCount;
        g_free(fileB.buffer);                           // [0x00943480]
    }
    fileB.capacity = 0x0F;
    fileB.size = 0;
    fileA.buffer[0] = 0;

    // 00464120..00464154: when the open result byte [esp+0x17] is set and the
    // state word/flag are non-zero, 0x004B6870 runs on the file object.
    u8 openResult = 0;                                  // [esp+0x17], LIKELY
    if (openResult != 0) {                               // cmp byte [esp+0x17], bl
        if (stateWord != 0 && (stateFlags & 0x03) != 0)  // [esp+0x174], [esp+0x16C]
            Sub4B6870(2);                               // 0x004B6870
    }

    // 0046425D..00464285: reset the frame string and, when the open result
    // byte is clear, stamp the 64-bit clock into +0xDC0/+0xDC4.
    Sub850920(&finalString);                            // 0x00850920, ECX = frame+0x84
    if (openResult == 0) {
        long long stamp = g_clockRead(0);                // [0x009433AC]
        fieldDC0 = (u32)stamp;                           // +0xDC0
        fieldDC4 = (u32)(stamp >> 32);                   // +0xDC4
    }

    // 00464285..004642A1: the 20-entry 0x14-byte table at 0xA9F8F4 is seeded
    // with {0x7530, 2}; the record at 0xA9FA88 is the end.
    for (u32 *entry = (u32 *)0x00A9F8F4; entry < (u32 *)0x00A9FA88; entry += 5) {
        entry[0] = 0x7530;
        entry[1] = 2;
    }

    // 004642A3..004642D4: build the NetConfig path and construct the CSV
    // object (vtable 0x00A10210, 0x48-byte block from malloc).
    GuestString netPath;                                // frame+0x44
    netPath.buffer[0] = 0; netPath.size = 0; netPath.capacity = 0x0F;
    StringAssign(&netPath, "System/Config/NetConfig.csv", 0x1B);  // [0x009B0EFC]
    Sub806010(&csvTemp[0x68]);                           // 0x00806010, ECX = frame+0x68
    CsvObject netCsv;                                   // frame+0x1C
    netCsv.vtable = (void *)0x00A10210;                  // [frame+0x20]
    netCsv.block = (CsvBlock *)g_malloc(0x48);           // [0x00943374]
    if (netCsv.block == nullptr) {
        g_changeDisplaySettings(nullptr, 0);             // [0x0094365C]
        g_sprintf((char *)g_messageBuffer,               // [0x00EAB8A0], [0x009434CC]
                  "malloc fail size(%d), cnt(%d)", 0x48, g_liveBlockCount);
        g_messageBox(nullptr, (const char *)g_messageBuffer, "malloc error!!", 0x51000);  // [0x00943658]
    } else {
        netCsv.block->field14 = 0;                       // +0x14
        netCsv.block->field18 = 0x0F;                    // +0x18
        netCsv.block->field04 = 0;                       // +0x04
        netCsv.block->field20 = 0;                       // +0x20
        netCsv.block->field24 = 0;                       // +0x24
        netCsv.block->field28 = 0;                       // +0x28
    }

    // 00464340..00464500: one pass over the loaded CSV. The "Value" column
    // (0x008342B0) is resolved once; the NET_GAMESERVER_ADDRESS cell is read
    // into the string at +0xEFC (0x00835BA0) and formatted (0x0046A2E0),
    // the NET_IGNORE_ALLNET_MAINTENANCE key ([0x009B0F30]) is read into the
    // string at +0xF3C (0x00835AA0). The row loop's back edge is at
    // 0x464340; the frame slots are LIKELY (the frame shifts with every
    // push in this region).
    CsvObjectLoad(&netCsv, netPath.buffer);                    // 0x00833920, path in EDX
    if (netCsv.block->flag00 != 0) {                     // cmp byte [edi], bl
        GuestString key;                                // frame+0x14
        key.buffer[0] = 0; key.size = 0; key.capacity = 0x0F;
        StringAssign(&key, "Value", 5);                  // 0x00404BA0, [0x0099C96C]
        s32 column = CsvColumnIndex(&netCsv, &key);      // 0x008342B0
        if (key.size >= 0x10) {
            --g_liveBlockCount;
            g_free(key.buffer);                         // [0x00943480]
        }
        key.capacity = 0x0F;
        key.size = 0;
        key.buffer[0] = 0;
        void *netValue = nullptr;                       // [eax+ecx] at 0x46420B
        if (column < 0) {                               // L_004641A8 / L_00464204
            netValue = g_helper67C;                     // [0x0094467C] empty-key fallback
            netValue = g_helper678;                     // [0x00944678]
        }
        if (column >= 0) {                              // cmp eax, ebx / jl
            Sub835BA0((u8 *)this + 0xEFC, (void *)(intptr_t)column);       // 0x00835BA0
            void *message = (void *)FormatWideMessage((u8 *)this + 0xEFC, nullptr);  // 0x0046A2E0
            Sub469800((u8 *)this + 0xF18, message);      // 0x00469800
        }
        if (netCsv.block->field18 >= 0x10) {
            --g_liveBlockCount;
            g_free((void *)netCsv.block->field04);       // [0x00943480]
        }
        GuestString value;                              // frame+0x24
        value.buffer[0] = 0; value.size = 7; value.capacity = 0;
        // ECX = 0x009B0F30, EDX = &value, stack = (+0xF3C, row value)
        Sub835AA0((void *)0x009B0F30, &value, (u8 *)this + 0xF3C, netValue);  // 0x00835AA0
    }

    // 00464500..0046456A: release the 0x48-byte CSV block: the buffer at
    // +0x20, the string at +4, then the block itself.
    CsvBlock *block = netCsv.block;
    if (block != nullptr) {
        if (block->field20 != 0) {
            Sub835320((void *)block->field24, (void *)netPath.buffer);  // 0x00835320
            --g_liveBlockCount;
            g_free((void *)block->field20);              // [0x00943480]
        }
        block->field20 = 0;
        block->field24 = 0;
        block->field28 = 0;
        if (block->field18 >= 0x10) {
            --g_liveBlockCount;
            g_free((void *)block->field04);              // [0x00943480]
        }
        --g_liveBlockCount;
        block->field18 = 0x0F;
        block->field14 = 0;
        block->field04 = 0;
        g_free(block);                                  // [0x00943480]
    }

    // 0046456D..00464584: finalize the file-save subsystem.
    Sub850A20(&fieldDC0, 1, &finalString);               // 0x00850A20, ECX = this+0xDC0
    FileSaveFinalize(&finalString);                     // 0x00850560, ECX = frame+0x84
    CookieCheck(0);                                     // 0x008C68A1 /GS epilogue
}
}
