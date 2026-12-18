// asset7_records.cpp - cont-asset7 record loaders (see
// include/mkdx/core/asset_cont7.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt; every guest branch, call target and stored field is
// kept. Where the lift only shuffles stack slots the comment says so.
#include <cstring>
#include "mkdx/core/asset_cont5.h"
#include "mkdx/core/asset_cont7.h"
namespace mkdx {
// File-save sub-system helpers (names from the boot reconstruction; roles as
// documented there).
void FileSaveInit(void *object);          // 0x008504D0
u8 Sub850650(void *a, void *b, void *c, void *d, u32 e);  // 0x00850650
void FileSaveStep(void *object);          // 0x00850920
void FileSaveFinalize(void *object);      // 0x00850560
void Sub850A20(void *a, void *b, u32 c, u32 d);  // 0x00850A20
void Sub4B6870(u32 a, void *b);           // 0x004B6870
void Sub74C980(void *container, void *key, void *out);   // 0x0074C980
void *Sub74C890(void *container, void *key);             // 0x0074C890
extern void *g_rankingContainer;          // 0x00EBBF88
extern int (*g_iat9434F8)(void *dst, int a, void *src, int b);  // 0x009434F8
// 0x00468990 - asset record loader (symbol map asset_bin_00468990).
//
// name arrives in ECX (moved to ESI), the output record in EDI; EDI is
// returned in EAX. The base name (up to the last '_' before the extension) is
// copied into a 0x100-byte buffer with ".bin" appended, then opened through
// the file-save context. See the header for the record layout.
// @lift 00468990
// @this edi   (output record; fields +0x00..+0x50)
// @class AssetRecord
// @branches 17
// @indirect 8
// @extra 0x00 (bare [edi] write and reads)
AssetRecord *AssetRecordLoad(AssetRecord *out, const char *name)
{
    // 004689BD: find the extension dot, then scan back to the preceding '_'.
    const char *end = name;
    while (*end != '.')
        end++;
    while (*end != '_')
        end--;
    u32 baseLen = (u32)(end - name);        // [ebp-0x290]

    // 004689E6: base buffer [ebp-0x110], cleared and filled with the prefix.
    char base[0x100];
    base[0] = 0;
    Memset(base + 1, 0, 0xFF);              // 0x008C6F7E
    Sub8C6E50(base, name, baseLen);         // 0x008C6E50

    // 00468A20: append the ".bin" bytes from 0x0099CBB4.
    const char *suffix = (const char *)0x0099CBB4;
    char *tail = base;
    while (*tail)
        tail++;
    *(u32 *)tail = *(const u32 *)suffix;
    tail[4] = suffix[4];

    u32 saveState[0x40] = {0};              // file-save context at [ebp-0x288]
    FileSaveInit(saveState);               // 0x008504D0

    // 00468A44: zero the whole record (the guest writes every dword).
    out->field3C = 0;
    out->field40 = 0;
    out->field44 = 0;
    out->field48 = 0;
    out->field4C = 0;
    out->field00 = 0;
    out->field04 = 0;
    out->field08 = 0;
    out->field0C = 0;
    out->field10 = 0;
    out->field14 = 0;
    out->field18 = 0;
    out->field1C = 0;
    out->field20 = 0;
    out->field24 = 0;
    out->field28 = 0;
    out->field2C = 0;
    out->field30 = 0;
    out->field34 = 0;
    out->field38 = 0;
    out->field50 = 0;

    // 00468A8B: the local read area [ebp-0x158] (0x48 bytes) is cleared.
    u8 readArea[0x48] = {0};

    // 00468AF7: the string holding the base path [ebp-0x174].
    GuestString path;                      // data -0x174, size -0x164, cap -0x160
    path.capacity = 0xF;
    path.size = 0;
    path.data.sso[0] = 0;
    StringAssign(&path, base, (u32)strlen(base));   // 0x00404BA0

    // 00468B30: the drive/mode string [ebp-0x190] from 0x009B2284 (0xA).
    GuestString prefix;                    // data -0x190, size -0x180, cap -0x17C
    prefix.capacity = 0xF;
    prefix.size = 0;
    prefix.data.sso[0] = 0;
    StringAssign(&prefix, (const char *)0x009B2284, 0xA);   // 0x00404BA0

    // 00468B58: open the file through the context. Registers: ECX = path,
    // EDX = prefix; stack: the context, "rb" and 0 (the exact slot mapping is
    // not established, as in the boot reconstruction).
    u8 opened = Sub850650(&path, &prefix, saveState, (void *)0x009B0C74, 0);  // 0x00850650

    // 00468B7A: release both strings when heap allocated, in the guest order.
    if (prefix.capacity >= 0x10) {
        g_liveBlockCount--;                // 0x00EAF02C
        g_free(prefix.data.heap);           // 0x00943480
    }
    if (path.capacity >= 0x10) {
        g_liveBlockCount--;
        g_free(path.data.heap);
    }
    prefix.capacity = 0xF;
    prefix.size = 0;
    prefix.data.sso[0] = 0;
    path.capacity = 0xF;
    path.size = 0;
    path.data.sso[0] = 0;

    if (opened != 0) {                     // 00468BE5
        // 00468BF7: the two bytes at context +0xF0 / +0xE8 decide whether the
        // secondary read strings are released (same pair as 007C01D0).
        u8 *ctx = (u8 *)saveState;
        if (ctx[0xF0] != 0) {
            if ((ctx[0xE8] & 1) == 0 && (ctx[0xE8] & 2) == 0) {
                // nothing to release
            } else {
                Sub4B6870(2, ctx + 0xE0);            // 0x004B6870
            }
        }

        u32 streamSize = ((AssetLoaderObject *)saveState)->GetStreamBase();  // 0x00850AA0
        if (ctx[0xF0] != 0 && ((ctx[0xE8] & 1) != 0 || (ctx[0xE8] & 2) != 0)) {
            Sub4B6870(0, ctx + 0xE0);                // 0x004B6870
        }

        if (streamSize == 0x54) {
            // 00468C58: one submit straight into the record.
            Sub850A20(out, saveState, 1, 0x54);      // 0x00850A20
        } else if (streamSize == 0x48) {
            // 00468C77: read the element into the local area, then five fixed
            // reads at +0x0C, +0x1C, +0x24, +0x2C, +0x34.
            Sub850A20(readArea, saveState, 1, 0x48); // 0x00850A20
            g_iat943464(saveState, 0xC, readArea + 0x0C);   // 0x00943464
            g_iat943464(saveState, 0x10, readArea + 0x1C);  // 0x00943464
            g_iat943464(saveState, 8, readArea + 0x24);     // 0x00943464
            g_iat943464(saveState, 8, readArea + 0x2C);     // 0x00943464
            g_iat943464(saveState, 8, readArea + 0x34);     // 0x00943464

            out->field40 = *(u32 *)(readArea + 0x38);       // 00468CF8
            out->field4C = *(u32 *)(readArea + 0x44);       // 00468D04
            out->field3C = *(u32 *)(readArea + 0x34);       // 00468D07
            out->field44 = *(u32 *)(readArea + 0x3C);       // 00468D19
            out->field48 = *(u32 *)(readArea + 0x40);       // 00468D1C
            g_iat9434CC(&out->field50, (void *)0x0099C724, 0, 0);   // 0x009434CC
        }
    }

    // 00468D28: step and finalise the context, return the record.
    FileSaveStep(saveState);              // 0x00850920
    FileSaveFinalize(saveState);           // 0x00850560
    return out;
}
// 0x0074BF10 - ranking record load and submit (symbol map
// asset_recordranking_02d_01d_02d__0074BF10). Seven arguments: five stack
// values ([ebp+8..0x18]), ECX and EDX. The ranking container at [0x00EBBF88]
// is looked up (0x0074C980); on a hit the matching 0x30-byte records are
// copied to the destination, otherwise the record name is formatted
// (0x009F4228) and read from disk through a file-save context: a 0x1E0-byte
// element is submitted straight to the destination, a 0x168-byte element is
// unpacked record by record (0x24 -> 0x30 bytes) through 0x009434F8. The
// destination buffer then receives the 0x1F8-byte submit record, which is
// inserted with 0x0074C890.
// @lift 0074BF10
// @this none
// @branches 19
// @indirect 4
bool RecordRanking02dLoad(void *dest, u32 a2, u32 a3, u32 a4, u32 a5,
                          u32 ecxArg, u32 edxArg)
{
    u8 *container = (u8 *)(uintptr_t)g_rankingContainer;    // 0x00EBBF88
    u32 argblock[5] = {a2, a3, a4, a5, edxArg};             // [ebp-0x290]
    u32 out[2] = {0, 0};                                    // [ebp-0x5C8]

    Sub74C980(container, argblock, out);                   // 0x0074C980 ECX = container
    u8 *begin = *(u8 **)(container + 4);                    // [container+4]
    u32 first = out[0];
    if (first == (u32)(uintptr_t)begin) {
        // 0074BFDA: no matching record - format the file name.
        char name[0x100];                                  // [ebp-0x114]
        g_iat9434C4(name, 0x100, (const char *)0x009F4228,
                    a2, a3, a4, a5, edxArg);                // 0x009434C4

        u32 saveState[0x40] = {0};                          // [ebp-0x3C4]
        FileSaveInit(saveState);                           // 0x008504D0

        // 0074C017: strings [ebp-0x2C8] (from the name) and [ebp-0x2AC]
        // (from 0x009F4250, 0x11 bytes).
        GuestString nameStr;
        nameStr.capacity = 0xF;
        nameStr.size = 0;
        nameStr.data.sso[0] = 0;
        StringAssign(&nameStr, name, (u32)strlen(name));    // 0x00404BA0
        GuestString modeStr;
        modeStr.capacity = 0xF;
        modeStr.size = 0;
        modeStr.data.sso[0] = 0;
        StringAssign(&modeStr, (const char *)0x009F4250, 0x11);  // 0x00404BA0

        u8 opened = Sub850650(&nameStr, &modeStr, saveState,
                              (void *)0x009B0C74, 1);       // 0x00850650
        if (nameStr.capacity >= 0x10) {
            g_liveBlockCount--;                            // 0x00EAF02C
            g_free(nameStr.data.heap);                      // 0x00943480
        }
        nameStr.capacity = 0xF;
        nameStr.size = 0;
        nameStr.data.sso[0] = 0;
        if (modeStr.capacity >= 0x10) {
            g_liveBlockCount--;
            g_free(modeStr.data.heap);
        }
        modeStr.capacity = 0xF;
        modeStr.size = 0;
        modeStr.data.sso[0] = 0;

        if (opened != 0) {                                  // 0074C0F9
            // 0074C101: the context bytes +0xF0 / +0xE8 release the strings.
            u8 *ctx = (u8 *)saveState;
            if (ctx[0xF0] != 0) {
                if ((ctx[0xE8] & 1) != 0 || (ctx[0xE8] & 2) != 0)
                    Sub4B6870(2, ctx + 8);                  // 0x004B6870
            }
            u32 streamSize = ((AssetLoaderObject *)saveState)->GetStreamBase();  // 0x00850AA0

            if (ctx[0xF0] != 0 &&
                ((ctx[0xE8] & 1) != 0 || (ctx[0xE8] & 2) != 0))
                Sub4B6870(0, ctx + 8);                      // 0x004B6870

            if (streamSize == 0x1E0) {
                // 0074C15E: 0x30-byte elements straight into the destination.
                Sub850A20(dest, saveState, ecxArg, 0x30);   // 0x00850A20
            } else if (streamSize == 0x168) {
                // 0074C180: 0x24-byte elements into [ebp-0x27C].
                u8 local27C[0x24];
                Sub850A20(local27C, saveState, ecxArg, 0x24);   // 0x00850A20
                if ((s32)ecxArg > 0) {
                    u8 *src = local27C + 0x10;              // esi
                    u8 *dst = (u8 *)dest + 0x13;            // edi
                    u32 count = ecxArg;
                    do {
                        g_iat9434F8(dst - 0x13, 0x11, src - 0x10, 0x10);
                        // 0x009434F8
                        dst[-2] = src[0];                  // 0074C1DD
                        dst[0] = src[1];                   // 0074C1E4
                        dst[8] = src[2];                   // 0074C1EA
                        *(u16 *)(dst + 0xB) = *(u16 *)(src + 4);   // 0074C1F0
                        *(u32 *)(dst + 0xD) = *(u32 *)(src + 8);   // 0074C1F8
                        dst[9] = src[3];                   // 0074C1FF
                        *(u16 *)(dst + 0x11) = *(u16 *)(src + 0xC);  // 0074C206
                        dst[0x13] = src[0xE];              // 0074C20E
                        dst[0x14] = src[0xF];              // 0074C215
                        dst[0x15] = src[0x10];             // 0074C21C
                        dst[0x16] = src[0x11];             // 0074C21F
                        dst[0x17] = src[0x12];             // 0074C222
                        src += 0x24;
                        dst += 0x30;
                    } while (--count != 0);
                }
            }
        }

        // 0074C237: the submit record lives at dest+4; its header is zeroed
        // and filled from the argument block.
        u8 *record = (u8 *)dest + 4;                        // [ebp-0x5BC]
        Memset(record, 0, 0x1F8);                           // 0x008C6F7E
        *(u32 *)(record + 0x04) = argblock[0];
        *(u32 *)(record + 0x08) = argblock[1];
        *(u32 *)(record + 0x0C) = argblock[2];
        *(u32 *)(record + 0x10) = argblock[3];
        *(u32 *)(record + 0x14) = argblock[4];

        // 0074C27A: shift the destination payload right by 0x1C bytes.
        u8 *from = (u8 *)dest;                              // esi
        u8 *to = from + 0x1E0;
        u8 *dst = record + 0x18;
        while (from != to) {
            memcpy(dst, from, 0x30);
            from += 0x30;
            dst += 0x30;
        }

        // 0074C2B3: insert into the ranking tree and copy the result out.
        void *node = Sub74C890((void *)(uintptr_t)g_rankingContainer,
                               argblock);                  // 0x0074C890
        memcpy(node, record, 0x1F8);
        FileSaveFinalize(saveState);                       // 0x00850560
        return true;                                       // 0074C2E6 al = 1
    }

    // 0074BFA6: copy the matching 0x30-byte records to `dest`.
    u8 *source = (u8 *)(uintptr_t)(first + 0x38);
    u8 *end = (u8 *)(uintptr_t)((ecxArg * 3) << 4) + (u32)(uintptr_t)source;
    if (source != end) {
        s32 delta = (s32)(uintptr_t)dest - (s32)(uintptr_t)source;
        do {
            memcpy((u8 *)(uintptr_t)(delta + (u32)(uintptr_t)source),
                   source, 0x30);
            source += 0x30;
        } while (source != end);
    }
    return true;                                           // 0074BFD3 al = 1
}
}
