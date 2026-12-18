// ---------------------------------------------------------------------------
// render5.h - render group bodies (continuation pass cont-backend5-res):
// the scene-actor frame update and the application draw-state sync.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace render {

// ---------------------------------------------------------------------------
// Shared globals
// ---------------------------------------------------------------------------
extern GuestPtr g_pSceneRoot;                  // 0x00EAD0B0
extern GuestPtr g_objectEAEE88;                // 0x00EAEE88 three-float source
extern GuestPtr g_raceStateEAEE80;             // 0x00EAEE80
extern u32 g_securityCookie;                   // 0x00A57ABC

// Float constants of the actor gate (values not established, only their role
// as bounds).
extern float g_floatA18758;                    // 0x00A18758
extern float g_floatA18754;                    // 0x00A18754
extern float g_floatA18750;                    // 0x00A18750
extern double g_doubleA17A68;                  // 0x00A17A68

// ---------------------------------------------------------------------------
// 0x0073E9F0 - scene actor frame update
// ---------------------------------------------------------------------------
// One embedded interface: the vtable pointer is the field itself.
struct EmbeddedInterface
{
    void **vtable;                            // +0x00
};

// The actor object (arrives in EAX, moved to ESI; extent beyond the members
// used here is not established).
struct SceneActor
{
    u8 pad000[0x253F];                        // +0x000..+0x253F
    u8 field253F;                             // +0x253F deferred-update byte
    u8 pad2540[0x2C];                         // +0x2540..+0x256C
    GuestPtr slots256C[5];                    // +0x256C five item pointers
    u8 pad2580[0x2C];                         // +0x2580..+0x25AC
    u32 field25AC;                           // +0x25AC index table present
    u32 count25B0;                           // +0x25B0 index table count
    u8 entries25B4[0x64];                     // +0x25B4 index table bytes
    u8 pad2618[0x04];                         // +0x2618..+0x261C
    GuestPtr display2618;                    // +0x2618 display interface
    u8 pad261C[0x40];                         // +0x261C..+0x265C
    u8 field265C;                            // +0x265C early-out selector
    u8 field265D;                            // +0x265D early-out flag
    u8 field265E;                            // +0x265E skip flag
    u8 pad265F[0x1D];                         // +0x265F..+0x267C
    EmbeddedInterface iface267C;             // +0x267C first embedded interface
    u8 pad2680[0xC513C];                      // +0x2680..0xC77BC
    EmbeddedInterface ifaceC77BC;            // +0xC77BC second embedded interface
};

// Scene root fields touched after ESI is reassigned to [0xEAD0B0].
struct SceneRoot739
{
    u8 pad000[0x44A7];                        // +0x000..+0x44A7
    u8 field44A7;                            // +0x44A7 set to 1
    u8 field44A8;                            // +0x44A8 set when the state differs
};

// Out-of-batch helpers of 0x0073E9F0 (custom ABIs; only the argument
// registers the lift shows are named).
void SceneActorCall73D010(SceneActor *actor);            // 0x0073D010
void SceneActorSetup73F520();                             // 0x0073F520 (this ECX)
void EffectParamSetup73FD80(SceneActor *actor, f32 delta); // 0x0073FD80
void EffectParam73F280(f32 delta);                        // 0x0073F280
void ItemSlotCall76DDB0(u32 value);                       // 0x0076DDB0
void DisplayCall746310(GuestPtr display, u8 *table);      // 0x0074 6310
void DisplayCall7461C0(GuestPtr display);                 // 0x0074 61C0
void DisplaySet745FA0(GuestPtr display, f32 value);       // 0x0074 5FA0
void SceneActorCall73EBF0(SceneActor *actor);             // 0x0073EBF0
void SceneActorCall73F0C0(SceneActor *actor);             // 0x0073F0C0
void SceneActorCall73EED0();                              // 0x0073EED0 (this EDI)
void SceneActorCall73ECD0();                              // 0x0073ECD0
s32 QueryState71D870();                                   // 0x0071D870
Vec4 *GetVector430150(void *self, Vec4 *out);              // 0x00430150
s32 QueryState749280(void *self);                          // 0x00749280 (this ECX)

// 0x0073E9F0 - per-frame update of the actor: early-outs on +0x265D/+0x265C,
// runs the parameter setup chain (0x73F520, 0x73FD80, 0x73F280), feeds five
// item slots through 0x76DDB0 (index from the +0x25B0 table), updates the
// +0x2618 display (0x746310/0x7461C0/0x745FA0) and both embedded interfaces
// (vtable +0x10), runs 0x73EBF0/0x73F0C0/0x73EED0/0x73ECD0, and finally, when
// +0x253F is set and the race state is >= 2, sets +0x44A7 and (unless the
// state is 3) +0x44A8 of the scene root after a float-bound gate on the
// three-float vector.
// Original ABI: object in EAX (moved to ESI), delta float at [esp+4] (ret 4).
void SceneActorUpdate(SceneActor *actor, f32 delta);

// ---------------------------------------------------------------------------
// 0x00841720 - application draw-state sync
// ---------------------------------------------------------------------------
// Function pointer import slots (0x943170 / 0x94316C / 0x943654) and the
// section object at 0xEABAAC:
extern void (*g_import943170)();               // 0x00943170
extern void (*g_import94316C)();               // 0x0094316C
extern void (*g_import943654)(void *);         // 0x00943654
extern u8 g_sectionGuard;                      // 0x00A5C33F
extern u8 g_sectionEABAAC;                    // 0x00EABAAC guarded section object

// The lazy singleton returned by 0x0083AFA0.
struct AppSingleton
{
    u8 pad000[0x008];                         // +0x000..+0x008
    GuestPtr object08;                       // +0x008
    u8 pad00C[0x170];                         // +0x00C..+0x17C
    GuestPtr object17C;                      // +0x17C
    u8 pad180[0x25];                          // +0x180..+0x1A5
    u8 field1A5;                             // +0x1A5 set by the recreate path
    u8 pad1A6[0x16D];                         // +0x1A6..+0x313
    u8 field313;                             // +0x313 target flag
};

// The object at singleton+0x08: the draw target state.
struct AppDrawTarget
{
    u8 pad000[0x10];                         // +0x000..+0x10
    u32 width10;                             // +0x010
    u32 height14;                            // +0x014
    u8 pad018[8];                            // +0x018..+0x20
    u32 field20;                             // +0x020
    u8 pad024[0x1C];                         // +0x024..+0x40
    u32 state40;                             // +0x040
};

// The local block filled by the interface at singleton+0x17C (0x50+ bytes):
// the compared dwords and the two rectangles at the end.
struct ViewportState
{
    u32 field00;                             // +0x00
    u32 field04;                             // +0x04
    u8 pad008[8];                            // +0x08..+0x10
    u32 field10;                             // +0x10
    u8 pad014[0x1C];                         // +0x14..+0x30
    u32 field30;                             // +0x30
    u8 pad034[0x08];                         // +0x34..+0x3C
    s32 rectLeft3C;                          // +0x3C
    s32 rectTop40;                           // +0x40
    s32 rectRight44;                         // +0x44
    s32 rectBottom48;                        // +0x48
};

GuestPtr GetProcessSingleton(u32 arg = 0);    // 0x0083AFA0 (returns in EAX; only the recreate path pushes the 0 argument)
void Call844100(u32 a, u32 b);                 // 0x00844100
void Call844880(u32 a);                       // 0x00844880
void Call83B1A0(void *out);                    // 0x0083B1A0
void Call8390C0(void *object);                 // 0x008390C0

// 0x00841720 - sync the draw target of the application singleton: reset the
// +0x313 flag, re-fetch the singleton, read the draw target and the +0x17C
// interface state, and either update the recorded extent or drive the target
// through its vtable +0x28/+0x38 slots. The comparison pairs are the local
// state's +0x00/+0x04/+0x10 against the target's +0x10/+0x14/+0x20; the +0x30
// local dword is compared against the target's +0x40. No this register, no
// stack arguments (ret 0).
void SyncDrawTarget();

} // namespace render
