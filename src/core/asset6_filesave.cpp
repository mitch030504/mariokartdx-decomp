// asset6_filesave.cpp - cont-asset6 file-save-system asset loaders (see
// include/mkdx/core/asset_cont6.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt; every guest branch, call target and stored field is
// kept, and the comments name the guest labels of merged regions. Stack-slot
// bookkeeping that shifts with every push is not modelled one by one; where
// the string slots cannot be established from the lift the comment says so.
#include <cstring>
#include "mkdx/core/asset_cont6.h"
#include "mkdx/core/clLineManager.h"
#include "mkdx/core/shared_file_resource_cont2.h"
namespace mkdx {
void ASPSettingsInit(void *self);      // 0x00600B50 (ASPSettings::Init)
void Sub4B6870(u32 a, void *b);        // 0x004B6870
void Sub600C30(void *object);          // 0x00600C30
void Sub600D10(void *object, void *arg);   // 0x00600D10
void Sub850A20(void *a, u32 b, u32 c, void *d);   // 0x00850A20
// File-save sub-system helpers (the family used by the boot group; names from
// the boot reconstruction, roles as documented there).
void FileSaveInit(void *object);          // 0x008504D0
u8 Sub850650(void *a, void *b, void *c, void *d = nullptr);  // 0x00850650 (register and stack references; ABI not established)
void FileSaveStep(void *object);          // 0x00850920
void FileSaveFinalize(void *object);      // 0x00850560
u8 Sub7BF870(u32 mode, u32 a, u32 b);     // 0x007BF870
void Sub834A30(void *out, u32 a, u32 b);  // 0x00834A30
// 0x009433AC - clock read (returns the 64-bit time).
extern long long (*g_clockRead)(u32);     // 0x009433AC
// 0x00EAEF62 - "KingTeresaOpened.bin was opened" guard byte.
extern u8 g_kingTeresaOpened;             // 0x00EAEF62
// Local view of the state object reached through TestModeOwner::field04.
namespace {
class TestModeState {
public:
    u32 field00;              // +0x00
    u8 pad04[4];
    u32 field08;              // +0x08
    u32 field0C;              // +0x0C
    u32 field10;              // +0x10
    u8 pad14[0x8C];
    u8 fieldA0;               // +0xA0
};
} // namespace
// [cont-asset6: next function]
// 0x007C01D0 - one-time probe for "KingTeresaOpened.bin" (0x009FC774) on
// drive "F:/" (0x009B5340) in mode "rb" (0x009B0C74), symbol map
// asset_kingteresaopened_bin_007C01D0.
//
// The guard byte at [0x00EAEF62] makes it run once. A file-save context at
// [esp+0x5C] is initialised with 0x008504D0 and finalised with 0x00850560.
// When the file probe succeeds the context is stepped (0x00850920) and the
// guard is set. Otherwise the clock at [0x009433AC] is read, 0x007BF870 is
// asked about it, and on success the file is opened again through
// 0x008507F0 (FileOpenKind) before the context is stepped and the guard set.
// @lift 007C01D0
// @this none
// @branches 7
// @indirect 3
void KingTeresaOpenedLoad()
{
    if (g_kingTeresaOpened != 0)          // 007C0212: 0x00EAEF62
        return;

    u32 saveState[0x40] = {0};            // the file-save context at [esp+0x5C]
    FileSaveInit(saveState);             // 0x008504D0

    // 007C022E: "KingTeresaOpened.bin", "F:/", "rb".
    u32 name[8] = {0};
    StringAssign(name, (const char *)0x009FC774, 0x14);   // 0x00404BA0
    u32 drive[8] = {0};
    StringAssign(drive, (const char *)0x009B5340, 3);     // "F:/"
    u32 mode[8] = {0};
    StringAssign(mode, (const char *)0x009B0C74, 1);      // "rb"

    // 007C028F: file probe over the three strings (ECX, EDX and one stack
    // argument; the exact slot mapping is not established).
    u8 opened = Sub850650(name, drive, mode);             // 0x00850650

    // 007C0299: release the two strings (dispatch through [0x00943480]).
    if (((GuestString *)drive)->capacity >= 0x10) {
        g_liveBlockCount--;                              // 0x00EAF02C
        g_free(((GuestString *)drive)->data.heap);        // 0x00943480
    }
    if (((GuestString *)name)->capacity >= 0x10) {
        g_liveBlockCount--;
        g_free(((GuestString *)name)->data.heap);
    }

    if (opened != 0) {
        // 007C02E5: the probe succeeded.
        FileSaveStep(saveState);         // 0x00850920
        g_kingTeresaOpened = 1;           // 007C02EE
    } else {
        // 007C02FA: read the clock and ask 0x007BF870 about it.
        u32 stamp[2] = {0, 0};            // [esp+0x1C]/[esp+0x20]
        g_clockRead((u32)(uintptr_t)stamp);                  // 0x009433AC
        u8 found = Sub7BF870(5, stamp[0], stamp[1]);          // 0x007BF870
        if (found != 0) {
            // 007C0324: retry the open with a fresh string frame.
            g_kingTeresaOpened = 1;       // 007C032D
            u32 name2[8] = {0};
            StringHelper404CA0((GuestString *)name2, 0x009FC774);  // 0x00404CA0
            u32 drive2[8] = {0};
            StringAssign(drive2, (const char *)0x009B5340, 3);      // "F:/"
            u32 mode2[8] = {0};
            StringAssign(mode2, (const char *)0x009B0C74, 1);       // "rb"
            u8 opened2 = FileOpenKind(
                (FileObject *)(uintptr_t)saveState, (u32)(uintptr_t)name2, (u32)(uintptr_t)mode2);   // 0x008507F0
            StdStringDtor((GuestString *)mode2);                 // 0x00404710
            StdStringDtor((GuestString *)drive2);                // 0x00404710
            if (opened2 != 0) {
                // 007C039B: flag the result and, when the context byte at
                // [esp+0x14C] is set, queue it (0x00834A30).
                u32 one = 1;         // [esp+0x18]
                if (*(u8 *)((u8 *)saveState + 0xF0) != 0)
                    Sub834A30(&one, 4, 0);               // 0x00834A30
                FileSaveStep(saveState);                // 0x00850920
            }
        }
    }

    // 007C03CA: finalise the context.
    FileSaveFinalize(saveState);         // 0x00850560
}
// 0x005FDA90 - "Bookkeeping/ErrLogCleared_1505.bin" probe and error-log
// reset (symbol map asset_errlogcleared_1505_bin_005FDA90).
// @lift 005FDA90
// @this ebp   (the only object-ish register is the stack frame; the owner
//              arrives at [ebp+8])
// @branches 10
// @indirect 4
void ErrLogClearedLoad(ErrLogOwner *owner)
{
    // 005FDAC7: the guest's inlined 2-byte-at-a-time strcmp of the version
    // strings "1812" (0x009B2264) and "1505" (0x009B5344).
    const char *current = (const char *)0x009B2264;
    const char *required = (const char *)0x009B5344;
    s32 comparison;
    for (;;) {
        if (*current != *required) {
            comparison = (*current < *required) ? -1 : 1;
            break;
        }
        if (*current == 0) {
            comparison = 0;
            break;
        }
        if (current[1] != required[1]) {
            comparison = (current[1] < required[1]) ? -1 : 1;
            break;
        }
        current += 2;
        required += 2;
        if (current[-1] == 0) {
            comparison = 0;
            break;
        }
    }
    if (comparison < 0)                      // 005FDAFA: jl
        return;

    // 005FDB00: file-save context at [ebp-0x144].
    u32 state[0x40] = {0};
    FileSaveInit(state);                    // 0x008504D0

    u32 name[8] = {0};
    StringAssign(name, (const char *)0x009B534C, 0x22);   // Bookkeeping/ErrLogCleared_1505.bin
    u32 drive[8] = {0};
    StringAssign(drive, (const char *)0x009B5340, 3);     // "F:/"
    u32 mode[8] = {0};
    StringAssign(mode, (const char *)0x009B0C74, 1);      // "rb"

    // 005FDB69: probe (ECX/EDX + stack references; ABI not established).
    u8 opened = Sub850650(name, drive, mode, state);      // 0x00850650

    if (((GuestString *)name)->capacity >= 0x10) {
        g_liveBlockCount--;                              // 0x00EAF02C
        g_free(((GuestString *)name)->data.heap);          // 0x00943480
    }
    if (((GuestString *)drive)->capacity >= 0x10) {
        g_liveBlockCount--;
        g_free(((GuestString *)drive)->data.heap);
    }

    if (opened == 0) {
        // 005FDBC1: reset the owner's log.
        Sub5FFB20(owner, owner->field04);                 // 0x005FFB20

        // 005FDBCF: rebuild the string frame and submit the record.
        StringAssign(name, (const char *)0x009B534C, 0x22);
        StringAssign(drive, (const char *)0x009B5340, 3);
        u32 out = 0;
        u32 flag = 1;                                    // [ebp-0x14C]
        (void)flag;
        ClFileSaveSystemUpdate(&out, g_fileSaveSystem,   // 0x00852F20 / 0x00EC29F8
                               name, drive, 4, 1, 1);

        if (((GuestString *)name)->capacity >= 0x10) {
            g_liveBlockCount--;
            g_free(((GuestString *)name)->data.heap);
        }
        if (((GuestString *)drive)->capacity >= 0x10) {
            g_liveBlockCount--;
            g_free(((GuestString *)drive)->data.heap);
        }

        // 005FDC69: step the context.
        FileSaveStep(state);                             // 0x00850920
    }

    // 005FDC7D: finalise the context.
    FileSaveFinalize(state);                             // 0x00850560
}
// 0x00601050 - "TestMode/testmode.bin" (0x009B54AC) loader (symbol map
// asset_testmode_bin_00601050). Object in EDI.
//
// The file is probed on "F:/" in "rb" mode inside a file-save context; on
// success the stream base of the loader object is taken, the mode object's
// byte at +0x134 is consulted, and the record is either submitted directly
// (0x00850A20) or through an ASPSettings temporary (0x00600B50 /
// 0x00600C30 / 0x00600D10). Then the state object's fields are defaulted
// (+0x08/+0x0C/+0x10) and its +0xA0 byte is copied to [0x00EAD0D0]
// (g_dongleModeByte); on a failed chain the dongle state is submitted
// (0x00600F20) and the context finalised.
// @lift 00601050
// @this edi
// @class TestModeOwner
// @branches 15
// @indirect 2
bool TestModeLoad(TestModeOwner *self)
{
    // 00601093: file-save context.
    u32 state[0x40] = {0};                 // [esp+0x4C]
    FileSaveInit(state);                  // 0x008504D0

    u32 name[8] = {0};
    StringAssign(name, (const char *)0x009B54AC, 0x15);   // TestMode/testmode.bin
    u32 drive[8] = {0};
    StringAssign(drive, (const char *)0x009B5340, 3);     // "F:/"
    u32 mode[8] = {0};
    StringAssign(mode, (const char *)0x009B0C74, 1);      // "rb"

    // 00601102: probe (ECX/EDX + stack references; ABI not established).
    u8 opened = Sub850650(name, drive, mode, state);      // 0x00850650

    if (((GuestString *)name)->capacity >= 0x10) {
        g_liveBlockCount--;                              // 0x00EAF02C
        g_free(((GuestString *)name)->data.heap);          // 0x00943480
    }
    if (((GuestString *)drive)->capacity >= 0x10) {
        g_liveBlockCount--;
        g_free(((GuestString *)drive)->data.heap);
    }

    u8 flag = opened;                     // [esp+0xF]
    if (opened != 0) {
        // 0060115E: optional first submission.
        if (*(u8 *)((u8 *)state + 0xF0) != 0 &&
            (*(u8 *)((u8 *)state + 0xE8) & 3) != 0)
            Sub4B6870(2, state);          // 0x004B6870

        // 00601181: stream base of the loader object (object in EAX).
        AssetLoaderObject *loader = (AssetLoaderObject *)state;
        u32 stream = loader->GetStreamBase();             // 0x00850AA0
        u32 streamIndex = stream;                         // [esp+0x10]

        // 0060118E: optional second submission.
        if (*(u8 *)((u8 *)state + 0xF0) != 0 &&
            (*(u8 *)((u8 *)state + 0xE8) & 3) != 0)
            Sub4B6870(0, state);          // 0x004B6870

        // 006011B0: 0xA4 is handled directly, everything else through the
        // ASP settings temporary.
        if (streamIndex == 0xA4) {
            Sub850A20((void *)(uintptr_t)self->field04, 1, streamIndex,
                      (u8 *)state + 0x100);              // 0x00850A20
        } else {
            TestModeState *modeState = (TestModeState *)(uintptr_t)self->field04;
            Sub600C30(modeState);                         // 0x00600C30
            u32 asp[0x40] = {0};                           // [esp+0x144]
            ASPSettingsInit(asp);                         // 0x00600B50
            Sub600C30(asp);                               // 0x00600C30
            Sub850A20(asp, 1, streamIndex, (u8 *)state + 0x100);   // 0x00850A20
            Sub600D10(modeState, asp);                    // 0x00600D10
            flag = (u8)streamIndex;      // [esp+0xF] = al (the 00600D10 result byte)
        }

        // 00601215: a zero flag asks whether the state size is 0x10.
        if (flag != 0) {
            TestModeState *modeState = (TestModeState *)(uintptr_t)self->field04;
            flag = (modeState->field00 == 0x10) ? 1 : 0;
        }
        FileSaveStep(state);             // 0x00850920
    }

    // 0060122F: default the state object's fields and publish the dongle mode.
    TestModeState *modeState = (TestModeState *)(uintptr_t)self->field04;
    g_dongleModeByte = modeState->fieldA0;                // 0x00EAD0D0
    if (modeState->field10 == 0)
        modeState->field10 = 3;
    if (modeState->field0C == 0)
        modeState->field0C = 1;
    if (modeState->field08 == 0)
        modeState->field08 = 1;

    // 00601268: on a failed chain submit the dongle state.
    if (flag == 0) {
        Sub600C30((TestModeState *)(uintptr_t)self->field04);   // 0x00600C30
        flag = DongleSubmitState((DongleOwner *)self) ? 1 : 0;   // 0x00600F20, ecx = edi
    }

    // 00601281: finalise the context.
    FileSaveFinalize(state);             // 0x00850560
    return flag != 0;
}
}
