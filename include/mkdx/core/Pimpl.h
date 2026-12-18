// ---------------------------------------------------------------------------
// Pimpl.h - "Pimpl" family of the B09-core partition: large render/audio
// device objects and their small list nodes.
//
// Method: docs/validation/decomp/2026-12-17/pilot/METHOD.md. The class names
// are layout mirrors (the symbol map files these under "Pimpl"); the vtable
// constants in the bodies are the real class identity evidence.
// ---------------------------------------------------------------------------
#pragma once
#include "mkdx/core/Common.h"
namespace mkdx {
// ---------------------------------------------------------------------------
// SlotPool - the 0x004DCB60/0x004DCD00/0x004DCDE0 slot ring. One pool owns two
// sub-pools (A at +0x28, B at +0x2C) of 0x60-byte slots; each acquire hands
// the next slot to 0x005DA3E0 (list insert) and advances the cursors.
// Member roles come from the three lifts; offsets that serve one role in A and
// another in B are declared as overlapping unions.
// ---------------------------------------------------------------------------
struct SlotPool;
// ---------------------------------------------------------------------------
// Keyframe list of 0x008883A0: an array of 0x48-byte entries plus a cursor.
// The class identity is a role name (the symbol map only files the function
// under the Pimpl cluster); fields marked LIKELY are named by the way the
// body uses them.
// ---------------------------------------------------------------------------
struct CameraCommand;
// IAT function-pointer slots used by this family (guest VAs).
extern void *g_iat943180;           // 0x00943180
extern void *g_iat9431A4;           // 0x009431A4
extern void *g_iat9431C0;           // 0x009431C0
extern void *g_iat94347C;           // 0x0094347C
// Queue head read by the device refresh ([0x00EC3728] -> first element).
extern void *g_soundQueue;          // 0x00EC3728
// ---------------------------------------------------------------------------
// RenderDevice - the 0x005F5xxx device object (vtable 0x009B4EBC / 0x009B4EF0)
// and the 0x00607A50/0x00607B20 object (vtable 0x009BA930).
// ---------------------------------------------------------------------------
struct RenderDevice {
    void Destroy(bool deleting);            // 0x005F53E0
    void DestroyAlt(bool deleting);         // 0x005F5650
    void Refresh();                         // 0x005F5C30
    void DestroySmall(bool deleting);       // 0x00607B20
    void InitLarge();                       // 0x005F5040
    void ReleasePending();                  // 0x005F5310
    void InitAlt();                         // 0x005F5560
    void InitSmall();                       // 0x00607A50
    void FlushSmall();                      // 0x00607B70
    bool RefreshDongle();                   // defined in Pimpl.cpp
    void Shutdown();                        // defined in Pimpl.cpp
    void EmitSlot2();                       // defined in Pimpl.cpp

    union {
        void *vtable;                  // +0x00
        u32 field00;                   // +0x00
    };
    u32 field04;                       // +0x04
    u32 field14;                       // +0x14
    u32 field18;                       // +0x18
    u32 field1C;                       // +0x1C
    u32 field20;                       // +0x20
    u32 field24;                       // +0x24
    union {
        u32 field28;                   // +0x28
        u8 field28b;                   // +0x28
    };
    u32 field2A;                       // +0x2A
    u32 field2E;                       // +0x2E
    u32 field32;                       // +0x32
    u16 field36w;                      // +0x36
    u32 field30;                       // +0x30
    u32 field34;                       // +0x34
    u32 field38;                       // +0x38
    u32 field3C;                       // +0x3C
    u32 field40;                       // +0x40
    u16 field44w;                      // +0x44
    u32 field48;                       // +0x48
    u32 field4C;                       // +0x4C
    u32 field50;                       // +0x50
    u32 field54;                       // +0x54
    u16 field58w;                      // +0x58
    u32 field5A;                       // +0x5A
    u32 field5E;                       // +0x5E
    u32 field62;                       // +0x62
    u16 field66w;                      // +0x66
    u32 field68;                       // +0x68
    u32 field6C;                       // +0x6C
    u32 field70;                       // +0x70
    u32 field74;                       // +0x74
    u32 field78;                       // +0x78
    u32 field67C;                      // +0x67C
    u32 field680;                      // +0x680
    u32 field684;                      // +0x684
    u32 field688;                      // +0x688
    u32 field68C;                      // +0x68C
    u32 field690;                      // +0x690
    u32 field698;                      // +0x698
    u8 fieldCDC;                       // +0xCDC
    u8 fieldCE0;                       // +0xCE0
    u32 fieldCE8;                      // +0xCE8
    u32 field44;                   // +0x44
    u8 field4B;                        // +0x4B
    u32 field60;                       // +0x60
    u32 field64;                       // +0x64
    u8 padCE1[3];
    u32 fieldCE4;                      // +0xCE4
    u32 field498;                      // +0x498
    u32 field49C;                      // +0x49C
    u32 field4A0;                      // +0x4A0
    u32 field4A4;                      // +0x4A4
    u32 field4A8;                      // +0x4A8
    u32 field4AC;                      // +0x4AC
};
// 0x005F5390 - flushes the device: copies the staging blocks into place and
// re-locks the handle. The device arrives on the stack (ret 4).
void FlushDevice(RenderDevice *device);
// ---------------------------------------------------------------------------
// ListOwner - a task-list node (0x00820700 deleting destructor and
// 0x00820730 base release); 0x04 is the list type, 0x0C/0x10 the doubly
// linked neighbours.
// ---------------------------------------------------------------------------
struct ListOwner {
    void ReleaseOwnerNode();                // 0x00820730
    void DestroyOwnerNode(bool deleting);    // 0x00820700

    union {
        void *vtable;                  // +0x00
        u32 field00;                   // +0x00
    };
    u32 field04;                       // +0x04
    u32 field0C;                       // +0x0C
    u32 field10;                       // +0x10
};
// 0x00820660 - returns the address of the render switch block.
void *RenderGlobal();
void Sub8208B0(ListOwner *node);       // 0x008208B0
void Sub853C10(void *object);          // 0x00853C10
void Sub853610();                     // 0x00853610
void Sub608220();                     // 0x00608220
void Sub5F5190(RenderDevice *device);  // 0x005F5190
void Sub821940(void *object);          // 0x00821940
u32 Sub853B50(void *block);             // 0x00853B50 (block in ESI)
void Sub607C50();                      // 0x00607C50 (this in ESI)
// Additional IAT slot used by the 0x005F5xxx device release path.
extern void *g_iat94313C;              // 0x0094313C
// ---------------------------------------------------------------------------
// TaskNodeB - the 0x00A0F824 task node (0x0082xxxx): intrusive node of the
// per-type task list, same +0x04/+0x0C/+0x10 protocol as ListOwner but a
// different vtable family. 0x00821560 returns a static block that sits 0x38
// bytes below the 0x00A0F824 vtable.
// ---------------------------------------------------------------------------
struct TaskNodeB {
    void Unlink();                      // 0x00821630
    void Destroy(bool deleting);        // 0x00821600

    union {
        void *vtable;                  // +0x00
        u32 field00;                   // +0x00
    };
    u32 field04;                       // +0x04
    u32 field0C;                       // +0x0C
    u32 field10;                       // +0x10
};
// 0x00821560 - returns the static block at 0x00A0F7EC.
void *TaskNodeBVtableBlock();
struct SlotPool {
    void AcquireA(u32 param);                // 0x004DCB60
    void AcquireB(u32 param);                // 0x004DCD00
    void AcquireC(u32 param);                // 0x004DCDE0

    u32 field08;                            // +0x08
    u8 flagA18;                             // +0x18
    u8 flagB1C;                             // +0x1C
    union {
        u32 baseA28;                        // +0x28
        u32 field28;
    };
    union {
        u32 countA2C;                       // +0x2C  (A count, B base)
        u32 baseB2C;                        // +0x2C
    };
    union {
        u32 strideA30;                      // +0x30  (A stride, B count)
        u32 countB30;                       // +0x30
    };
    union {
        u32 field30b;                       // +0x34
        u32 strideB34;                      // +0x34
    };
    union {
        u32 cursorA38;                      // +0x38
        u32 field38;
    };
    union {
        u32 cursorA3C;                      // +0x3C
        u32 cursorB3C;                      // +0x3C
    };
    u32 cursorB40;                          // +0x40
    u32 lockA54;                            // +0x54
    u32 lockB58;                            // +0x58
    u8 flagC28;                             // +0x28
    u32 baseC38;                            // +0x38
    u32 countC3C;                           // +0x3C
    u32 strideC40;                          // +0x40
    u32 cursorC48;                          // +0x48
    u32 cursorC4C;                          // +0x4C
    u32 lockC64;                            // +0x64
};
void Sub5DA3E0(void *owner, void *lock, PoolSlot *slot);  // 0x005DA3E0
// ---------------------------------------------------------------------------
// Camera axis sampling (0x005DF750): a segmented axis object (edx) and the
// four-word output it fills (eax). Non-standard ABI - no stack arguments.
// Constants read from the PE: 0x00A17A70 = 1e-06 (epsilon),
// 0x00A178F8 = 2^-16 (16.16 fixed-point scale), 0x00A17688 = 2^32.
// ---------------------------------------------------------------------------
extern double g_epsilon;               // 0x00A17A70
extern double g_fixedOne;              // 0x00A178F8  (2^-16)
extern float g_uintToFloat;             // 0x00A17688  (2^32)
struct CameraAxis {
    s32 field7C;                       // +0x7C
    s32 field88;                       // +0x88
    s32 field8C;                       // +0x8C
    s32 field94;                       // +0x94
};
struct AxisSample {
    float pos;                         // +0x00
    s32 field04;                       // +0x04
    s32 field08;                       // +0x08
    s32 field0C;                       // +0x0C
    float ratio;                       // +0x10
};
void CameraAxisSample(AxisSample *out, CameraAxis *axis);  // 0x005DF750
void Sub5DA530(void *owner, void *lock, PoolSlot *slot);  // 0x005DA530
void RingInsertCameraRecord(void *owner, void *rng, PoolSlot *slot);  // 0x005DA3E0
// ---------------------------------------------------------------------------
// DisplayModeList - the 0x60-byte object built by 0x00430170: eight
// (value, -1) descriptor pairs, a flag byte and a 0x14-byte node list at +0x5C.
// The constructor also resets the display mode and raises a message box when
// its node allocation fails. IAT slots are named by the import they hold.
// ---------------------------------------------------------------------------
extern void (*g_changeDisplaySettings)(void *mode, u32 flags);   // 0x0094365C USER32 ChangeDisplaySettingsW
extern int (*g_sprintf)(char *buffer, const char *format, ...);   // 0x009434CC MSVCR100 sprintf
extern int (*g_messageBox)(void *owner, const char *text, const char *caption, u32 type);  // 0x00943658 USER32 MessageBoxA
struct DisplayModeNode {
    u32 owner;                         // +0x00
    u32 next04;                        // +0x04
    u32 next08;                        // +0x08
    u32 next0C;                        // +0x0C
    u8 flag10;                         // +0x10
};
struct DisplayModeList {
    void Build();                     // 0x00430170 (this in ESI)

    u32 field00;                       // +0x00
    u32 field04;                       // +0x04
    float field08f;                    // +0x08
    u32 field0C;                       // +0x0C
    float field10f;                    // +0x10
    u8 field14;                        // +0x14
    u8 pad15[1];
    u32 field16;                       // +0x16
    u32 field1A;                       // +0x1A
    u32 field1E;                       // +0x1E
    u32 field22;                       // +0x22
    u32 field26;                       // +0x26
    u32 field2A;                       // +0x2A
    u32 field2E;                       // +0x2E
    u32 field32;                       // +0x32
    u8 pad36[2];
    u32 field38;                       // +0x38
    u32 field3C;                       // +0x3C
    u32 field40;                       // +0x40
    u32 field44;                       // +0x44
    u32 field48;                       // +0x48
    u32 field4C;                       // +0x4C
    u32 field50;                       // +0x50
    u32 field54;                       // +0x54
    u32 field58;                       // +0x58
    u32 field5C;                       // +0x5C  head of the node list
};
extern void *g_iat94318C;              // 0x0094318C  QueryPerformanceFrequency
extern void *g_iat943450;              // 0x00943450  sprintf-like formatter
// IAT slots of the dongle refresh 0x00607C50 (MSVCR100): wide-string to int,
// wide span, bounded wide copy and mktime.
extern int (*g_wtoi)(const u16 *text);                              // 0x00943360
extern u32 (*g_wcsspn)(const u16 *text, const u16 *set);            // 0x00943364
extern int (*g_wcsncpy_s)(u16 *dst, u32 dstSize, const u16 *src, u32 count);  // 0x009433BC
extern long long (*g_mktime64)(void *tm);                           // 0x009433A4
// The 12-digit UTF-16 serial and the donor descriptor block read by the walk.
extern u32 g_dongleDescriptor[];       // 0x009BA8FC  "0123456789" then the descriptor data
// 0x008B17B0 - dongle state probe (returns 1 when the object at +0x70 is valid).
u32 Sub8B17B0(void *state);            // 0x008B17B0
// Helpers of 0x00820920 (outside this batch).
void Sub8899D0(void *command);         // 0x008899D0
void Sub410180(void *block);           // 0x00410180 (block in ECX)
void Sub41D9C0(void *block);           // 0x0041D9C0 (block in EAX)
// Helpers of the 0x005F57D0 shutdown path (outside this batch).
u32 Sub854050();                      // 0x00854050
u32 Sub8542B0();                      // 0x008542B0
u32 Sub5F5C80(void *object);           // 0x005F5C80
u32 Sub5F5D00(void *owner, void *object);  // 0x005F5D00
extern double g_intervalScale;        // 0x00A179B0  (1000.0, seconds -> ms)
extern double g_intervalThreshold;    // 0x0099A708  (30.9)
// 0x00608130 - writes the 8-byte DongleData/dongle.bin cache ({valid, pad, stamp}).
void SaveDongleCache(RenderDevice *device);  // 0x00608130
struct KeyframeEntry {
    u32 field00;                        // +0x00  key pointer (compared by value)
    u32 field04;                        // +0x04  key value of this entry
    u32 repeat08;                       // +0x08  repeat counter of the run
    u32 field0C;                        // +0x0C
    u8 pad10[0x20];
    float field30;                      // +0x30
    float field34;                      // +0x34
    float field38;                      // +0x38
    float field3C;                      // +0x3C
    u32 field40;                        // +0x40
    u32 field44;                        // +0x44
};
struct KeyframeList {
    void AppendCommand(CameraCommand *command);  // 0x008883A0 (this in ECX)

    u32 capacity00;                     // +0x00
    u32 count04;                        // +0x04
    u32 field08;                        // +0x08
    KeyframeEntry *array0C;             // +0x0C
    u8 pad10[0x18];
    u8 flag28;                          // +0x28
};
// The command block read by 0x008883A0 and filled by 0x00820920 (non-standard:
// passed in EAX). Every offset is exact from the two lifts; roles are LIKELY.
struct CameraCommand {
    u32 c00;                        // +0x00
    u32 c04;                        // +0x04  key value
    u32 c08;                        // +0x08
    float cf0C;                          // +0x0C
    float cf10;                          // +0x10
    float cf14;                          // +0x14
    float cf18;                          // +0x18
    float cf1C;                          // +0x1C
    float cf20;                          // +0x20
    float c24;                     // +0x24
    float c28;                     // +0x28
    float c2C;                     // +0x2C
    union {
        float c30f;                 // +0x30
        u32 c30u;                   // +0x30
    };
    u32 c34;                        // +0x34
    u32 c38;                        // +0x38
    union {
        float c3Cf;                 // +0x3C
        u32 c3Cu;                   // +0x3C
    };
    union {
        float c40f;                 // +0x40
        u32 c40u;                   // +0x40
    };
    u32 c44;                        // +0x44
    u32 c48;                        // +0x48
    union {
        u32 c4C;                    // +0x4C
        u8 c4Cb;                      // +0x4C
    };
    u8 c4D;                          // +0x4D
    u8 c4E;                          // +0x4E
    u8 c4F;                          // +0x4F
    u32 c50;                        // +0x50
    u32 c54;                        // +0x54
    u32 c58;                        // +0x58
    u32 c5C;                        // +0x5C
    u32 c60;                        // +0x60
    u32 c64;                        // +0x64
    u32 c68;                        // +0x68
    u32 c6C;                        // +0x6C
    u8 pad70[0x08];
    union {
        float c78f;                 // +0x78
        u32 c78;                    // +0x78
    };
    union {
        float c7Cf;                 // +0x7C
        u32 c7C;                    // +0x7C
    };
    u8 pad80[0x1C];
    u32 c9C;                        // +0x9C
    u32 cA0;                        // +0xA0
    u32 cA4;                        // +0xA4
    u32 cA8;                        // +0xA8
};
// 0x008884E0 - post-processes one entry (outside this batch; the symbol map
// calls it a Font member, its role is not established). Register ABI:
// ECX = entry, EDX = six floats, ESI = two floats, EAX = an angle value.
void Sub8884E0(void *entry, float *vec6, float *pair2, u32 angle);  // 0x008884E0
}
