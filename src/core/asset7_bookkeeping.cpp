// asset7_bookkeeping.cpp - cont-asset7 bookkeeping loaders (see
// include/mkdx/core/asset_cont7.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt. The guest frame below the record buffers is a set of
// overlapping std::string views; the reconstruction names the buffers that the
// lift addresses and marks the slot roles it cannot establish.
#include <cstring>
#include "mkdx/core/asset.h"
#include "mkdx/core/asset_cont5.h"
#include "mkdx/core/asset_cont7.h"
namespace mkdx {
void FileSaveInit(void *object);          // 0x008504D0
u8 Sub850650(void *a, void *b, void *c, void *d, u32 e);  // 0x00850650
void FileSaveStep(void *object);          // 0x00850920
void FileSaveFinalize(void *object);      // 0x00850560
void Sub850A20(void *dest, void *ctx, u32 count, u32 size);  // 0x00850A20
void Sub4B6870(u32 a, void *b);           // 0x004B6870
void StackProbe(u32 size);               // 0x008C70A0 (__chkstk)
// The five stack sub-objects constructed before the record loop.
void Sub5FD8D0(void *object);             // 0x005FD8D0
void Sub5FD940(void *object);             // 0x005FD940
void Sub5FD9B0(void *object);             // 0x005FD9B0
void Sub5FDA20(void *object);             // 0x005FDA20
void Sub5FD290(void *object);             // 0x005FD290
// Record handlers, one per record type.
void Sub5FC430(void *a, void *b);         // 0x005FC430
void Sub5FB500(void *a, void *b);         // 0x005FB500
void Sub5FA150(void *a, void *b);         // 0x005FA150
void Sub5F9D90(void *a, void *b);         // 0x005F9D90
void Sub5FF900(void *object);             // 0x005FF900
void BookkeepingSubmitDongleState(void *owner);   // 0x005FD3A0
// ---------------------------------------------------------------------------
// 0x005FD500 - bookkeeping record loader (symbol map
// asset_bookkeeping_bin_005FD500). Object in ECX (stored on the frame).
//
// The function opens a bookkeeping file through a file-save context, builds
// five stack sub-objects beside a 0x9B0-byte record view, then loops over
// records: a record whose first dword is a small type id (< 0x12) is
// dispatched; types 0xD/0xF/0x10/0x11 copy a fixed-size payload into the
// matching sub-object and run its handler, and any other size/type pair ends
// the loop. Type 0x12 is the terminal record: it is copied into the owner's
// +0x04 record and submitted, otherwise the owner itself is submitted.
//
// The stack buffers are contiguous in the guest frame (record at [esp+0x154],
// blockA at +0xB04, blockB at +0x1864, blockD at +0x265C, blockC at +0x35AC),
// so one struct models them all.
// ---------------------------------------------------------------------------
struct BookkeepingBuffers {
    u8 record[0x9B0];    // guest [esp+0x154] - the 0x9B0-byte record view
    u8 blockA[0xD60];    // guest [esp+0xB04] - 0x358 dwords
    u8 blockB[0xDF8];    // guest [esp+0x1864] - 0x37E dwords
    u8 blockD[0xF50];    // guest [esp+0x265C] - 0x3D4 dwords
    u8 blockC[0x1068];   // guest [esp+0x35AC]
};
// @lift 005FD500
// @this none   (the object is [esp+0x20] = entry ECX; only its +0x04 is used)
// @branches 21
// @indirect 3
u8 BookkeepingLoad(BookkeepingOwner *self)
{
    // 005FD515: compiler stack probe for the 0x460C-byte frame (__chkstk).
    StackProbe(0x460C);
    u32 saveState[0x40] = {0};            // file-save context, guest [esp+0x5C]
    FileSaveInit(saveState);             // 005FD54F

    // 005FD55D: the three strings handed to the file probe - a 0x1B-byte name
    // (0x9B5324), the drive "F:/" (0x9B5340, 3) and the mode "rb" (0x9B0C74,
    // 1). Their exact stack slots are not established; the guest builds them
    // in the frame below the context.
    GuestString name;
    GuestString drive;
    GuestString mode;
    StringAssign(&name, (const char *)0x009B5324, 0x1B);   // 0x00404BA0
    StringAssign(&drive, (const char *)0x009B5340, 3);     // 0x00404BA0
    StringAssign(&mode, (const char *)0x009B0C74, 1);      // 0x00404BA0

    // 005FD5C0: probe the file (registers ECX/EDX + three stack values).
    u8 opened = Sub850650(&name, &drive, saveState, (void *)0x009B0C74, 1);  // 0x00850650
    if (name.capacity >= 0x10) {
        g_liveBlockCount--;              // 0x00EAF02C
        g_free(name.data.heap);          // 0x00943480
    }

    BookkeepingBuffers buffers;          // guest [esp+0x154]
    Sub5FD8D0(buffers.blockD);           // 005FD63D
    Sub5FD940(buffers.blockA);           // 005FD649
    Sub5FD9B0(buffers.blockB);           // 005FD655
    Sub5FDA20(buffers.blockC);           // 005FD661
    Sub5FD290(buffers.record);           // 005FD66D

    u8 flag17 = 0;                       // guest [esp+0x17]
    u8 flag16 = 0;                       // guest [esp+0x16]
    u8 flag15 = 0;                       // guest [esp+0x15]
    u8 result = 0;
    if (opened != 0) {                   // 005FD672 test bl, bl
        // 005FD67C: the two context bytes at +0xF0 / +0xE8 (LIKELY: guest
        // [esp+0x14C] / [esp+0x144]) drive the release of the probe strings.
        u8 *ctx = (u8 *)saveState;
        if (ctx[0xF0] != 0) {
            if ((ctx[0xE8] & 1) != 0 || (ctx[0xE8] & 2) != 0) {
                Sub4B6870(2, ctx + 0x0C);        // 0x004B6870 (slot not established)
            }
        }

        // 005FD6A5: element size and the work buffer for one record.
        u32 size = ((AssetLoaderObject *)saveState)->GetStreamBase();  // 0x00850AA0
        u8 *data = (u8 *)OperatorNew(size);            // 0x00830CA0
        if (ctx[0xF0] != 0 && ((ctx[0xE8] & 1) != 0 || (ctx[0xE8] & 2) != 0)) {
            Sub4B6870(0, ctx + 0x0C);                  // 0x004B6870
        }

        // 005FD6DF: read the first record into the work buffer.
        Sub850A20(data, saveState, 1, size);           // 0x00850A20
        u8 *cursor = data;

        for (;;) {
            if (size == 0x9B0) {
                // 005FD6FA: a full record header - copy it into the view and
                // take the type from the first dword.
                memcpy(buffers.record, cursor, 0x9B0);
                cursor = data;
                break;
            }
            s32 type = (s32)(s8)cursor[0];             // 005FD710 movsx ebx
            if (type >= 0x12)
                break;

            for (;;) {                                // L_005FD71C
                switch (type) {
                case 0xD:                             // 005FD71C
                    if (size != 0xF50)
                        goto endLoop;
                    memcpy(buffers.blockD, cursor, 0xF50);   // 0x3D4 dwords
                    Sub5FC430(buffers.blockA, buffers.blockD);   // 0x005FC430
                    size = 0xD60;
                    flag17 = 1;
                    break;
                case 0xF:                             // 005FD76F
                    if (flag17 == 0)
                        memcpy(buffers.blockA, cursor, 0xD60);   // 0x358 dwords
                    Sub5FB500(buffers.blockB, buffers.blockA);   // 0x005FB500
                    flag16 = 1;
                    break;
                case 0x10:                            // 005FD7A9
                    if (flag16 == 0)
                        memcpy(buffers.blockB, cursor, 0xDF8);   // 0x37E dwords
                    Sub5FA150(buffers.blockC, buffers.blockB);   // 0x005FA150
                    flag15 = 1;
                    break;
                case 0x11:                            // 005FD7E3
                    if (flag15 == 0)
                        Sub8C6E50((char *)buffers.blockC, (const char *)cursor, 0x1068);  // 0x008C6E50
                    Sub5F9D90(buffers.blockC, buffers.record);   // 0x005F9D90
                    break;
                default:
                    goto endLoop;
                }

                // 005FD81C: continue with the type of the record view.
                type = *(s32 *)buffers.record;
                size = 0x9B0;
                if (type >= 0x12)
                    break;
            }
        }
    endLoop:
        // 005FD834: the terminal record (type 0x12) is copied into the
        // owner's +0x04 record and submitted, otherwise the owner itself.
        result = (*(u32 *)buffers.record == 0x12) ? 1 : 0;
        FileSaveStep(saveState);              // 0x00850920
        g_liveBlockCount--;                   // 0x00EAF02C
        g_free(data);                         // 0x00943480
        if (result != 0) {
            memcpy((void *)(uintptr_t)self->field04, buffers.record, 0x9B0);
            Sub5FF900((void *)(uintptr_t)self->field04);   // 0x005FF900
            BookkeepingSubmitDongleState(self);            // 0x005FD3A0
        } else {
            Sub5FF900((void *)(uintptr_t)self->field04);   // 0x005FF900
            BookkeepingSubmitDongleState(self);            // 0x005FD3A0
        }
    }

    // 005FD889 / 005FD8A3: the error-log submit, context finalise, return BL.
    ErrLogClearedLoad((ErrLogOwner *)(uintptr_t)self->field04);  // 0x005FDA90
    FileSaveFinalize(saveState);              // 0x00850560
    return result;
}
}
