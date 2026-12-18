// ---------------------------------------------------------------------------
// audio.h - shared guest types and globals for the audio subsystem
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Batch  : B16-audio (177 functions, 9 groups), family "audio".
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Layouts are guest byte layouts. Offsets marked CONFIRMED come from the
// 1,141-class type corpus (docs/validation/RE/types/full-1141/mkdx_types.h)
// or are read directly from the lift; LIKELY/inferred names are marked.
//
// This is a source reconstruction, not a drop-in replacement: the original's
// non-standard calling conventions (this in EAX/ESI/EDI/on the stack) are
// written as normal C++ and noted per function.
// ---------------------------------------------------------------------------
#pragma once

#include <cstddef>
#include <cstdint>
#include <new>

namespace mkdx {

// ---------------------------------------------------------------------------
// Guest globals (file-scope objects of the process)
// ---------------------------------------------------------------------------
extern int32_t g_liveBlockCount;        // 0x00EAF02C  live guest heap blocks
extern uint8_t g_soundReadyA;           // 0x00EAF505  sound init gate (byte)
extern uint8_t g_soundReadyB;           // 0x00EAF506  sound init gate (byte)
extern uint8_t g_handleRefcountGate;    // 0x00EAF507  enables CHandle refcount release
extern uint32_t g_handleTypeId;         // 0x00EAFA0C  CHandle target type id
extern uint8_t g_soundResourceTable[];  // 0x00A58E34  resource descriptor table
extern void *g_appManager;              // 0x00EAEE90  application manager (PARTIAL)
class clSoundManagerNu;
extern clSoundManagerNu *g_soundManager; // 0x00EC2A34  sound manager singleton (LIKELY)
// nusound mixer / registry globals (0x008D76xx-0x008EFExx cluster).
extern uint32_t g_mixerConfig;          // 0x00A58AC8
extern uint32_t g_sourceMatrix[4];      // 0x00EABB98 (two qwords copied in)
extern uint32_t g_sourceMatrixPtr;      // 0x00EAFB1C
extern uint64_t g_sourceMatrixConstants[5]; // 0x00EC22D0 source matrix block (five qwords)
struct RegistryObject;
extern RegistryObject *g_registryArray;  // 0x00EABAD8  registry object array (list head at +0x14)
extern void *g_registryLock;             // 0x00EABAD0  registry semaphore
extern uint32_t g_sourceObject;         // 0x00EAFA70
extern uint8_t g_sourceCommitted;       // 0x00EAFA74
extern uint32_t g_commandBaseB1;        // 0x00EABBD0
extern uint32_t g_commandBaseB2;        // 0x00EABBCC
// nusound mixer bootstrap globals (0x008E7B00).
extern uint32_t g_hookTableA;           // 0x00EAFB44
extern uint32_t g_hookTableB;           // 0x00EAFB48
extern uint32_t g_hookTableC;           // 0x00EAFB4C
extern uint32_t g_soundActive;          // 0x00EAFADC
extern uint32_t g_soundDescriptor;      // 0x00A58CCC
extern uint32_t g_engineOutputA;        // 0x00EABBB8
extern uint32_t g_engineOutputB;        // 0x00EABBBC
extern uint32_t g_outputPointerA;       // 0x00EAFAE8
extern uint32_t g_outputPointerB;       // 0x00EAFAE4
extern uint32_t g_mixCallback;          // 0x00EAFAE0
extern uint32_t g_mixCallback2;         // 0x00EAFB38

// Invoke one virtual slot of a guest object by byte offset (vtable + offset).
// The slot meaning is unknown where the class interface is not reconstructed.
uint32_t CallVirtual(void *object, uint32_t slotOffset);

// Guest Win32 surface used by the audio file loader (imports through the IAT).
using HANDLE = void *;
using LPCSTR = const char *;
constexpr uintptr_t kInvalidHandleValue = ~uintptr_t(0);
HANDLE CreateFileA(LPCSTR name, uint32_t access, uint32_t share, void *sa,
                   uint32_t disposition, uint32_t flags, HANDLE templateFile); // IAT 0x009431E0
uint32_t GetFileSize(HANDLE file, uint32_t *high);  // IAT 0x009431E4
bool ReadFile(HANDLE file, void *buffer, uint32_t size, uint32_t *read,
              void *overlapped);                   // IAT 0x009431E8
bool CloseHandle(HANDLE handle);                   // IAT 0x009431A4

// Debug assert helper used across NuObjectWrapper.cpp.
void AssertVector3Finite(const char *file, const float *vector, int line); // 0x00838840

// 0x008F15E0: set one player's 3D position (in this batch).
void SetPlayerPosition(void *player, float x, float y, float z); // 0x008F15E0

// Sound-config publication helpers.
int32_t PublishSoundConfig(void *buffer, uint32_t size);   // 0x008EFA80
void PublishSoundConfigQuiet(void *buffer, uint32_t size); // 0x008EFAC0

// Allocator / array helpers provided by the guest C++ runtime.
void *operator_new(uint32_t size);                        // 0x00830CA0
void  operator_free(void *block);                          // [0x00943480] free
void  __ArrayConstruct(void *begin, uint32_t elemSize, uint32_t count,
                       void (*ctor)(void *), void (*dtor)(void *));  // 0x008C6920
void  __ArrayUnwind(void *begin, uint32_t elemSize, uint32_t count,
                    void (*dtor)(void *));                 // 0x008C69E3

// Looks a sound resource up in a descriptor table: returns 0 and the object
// in *out on success, or an HRESULT-style error code. 0x008EDCA0.
int32_t QuerySoundResource(void **out, void *table);

// Releases the sound request held by one player slot. 0x008EFCB0.
void ReleaseSoundRequest(void *player);

// ---------------------------------------------------------------------------
// nus3 - the statically linked NuSound3 engine
// ---------------------------------------------------------------------------
namespace nus3 {

// nus3::CHandle - 0x14-byte refcounted handle, RTTI nus3::CHandle,
// vtable 0x009B3700 (slot 0 = the deleting dtor 0x00486490).
struct CHandle {
    CHandle();
    virtual ~CHandle();                              // 0x00486450
    CHandle *Release(bool deleteThis);                // 0x00486490 (slot 0)
    int32_t assign(void *source);                     // 0x008EFBE0, this in EAX

    uint32_t vtable;                                // +0x00 CONFIRMED ctor installs 0x009B3708, dtor restores 0x009B3700
    void *target;                                   // +0x04 CONFIRMED refcounted target; dtor decrements [target+0x1C]
    uint32_t targetType;                            // +0x08 CONFIRMED class id, compared against g_handleTypeId
    uint32_t magic;                                 // +0x0C CONFIRMED constant tag 0x876500
    uint8_t valid;                                  // +0x10 CONFIRMED cleared by ctor and dtor
    uint8_t pad11[3];                                // +0x11..0x14 tail padding to the 0x14 stride

    // The guard the command setters inline: magic ok, refcounting enabled,
    // matching type id, not yet valid, and a target.
    bool IsReady() const;
};

// The engine's repeated guard: a live, typed target that is not yet marked
// valid (exact sequence from the lifts of 0x004B7D00/0x004B7D70).
bool CanRelease(const CHandle &handle);

// nus3::HTone - CHandle specialization with no own storage (vtable 0x009B3708).
struct HTone : CHandle {
    HTone();                                        // 0x00486430
};

// nus3::HPlayer - 0xF8-byte player/voice handle, RTTI nus3::HPlayer,
// vtable 0x009B3B00. CONFIRMED layout (full-1141) plus the 0xD0..0xF4 tail.
struct HPlayer : CHandle {
    HPlayer();                                      // 0x004862C0
    ~HPlayer();                                     // 0x004863D0

    uint32_t toneVtable;                            // +0x14 CONFIRMED embedded CHandle vtable 0x009B3708
    void *toneTarget;                               // +0x18 CONFIRMED
    uint32_t toneTargetType;                        // +0x1C CONFIRMED
    uint32_t toneMagic;                             // +0x20 CONFIRMED 0x876500
    uint8_t toneValid;                              // +0x24 CONFIRMED
    uint8_t pad25[3];                                // +0x25..0x28
    uint8_t soundFlag;                              // +0x28 CONFIRMED cleared by the sound update
    uint8_t pad29[3];                                // +0x29..0x2C
    int32_t soundId;                                // +0x2C CONFIRMED initialized to -1
    uint32_t soundState;                            // +0x30 CONFIRMED state word 1 -> 2
    CHandle handleArray34[4];                       // +0x34 CONFIRMED 4 x CHandle (0x14 stride)
    uint32_t soundParam84;                          // +0x84 CONFIRMED
    uint32_t soundParam88;                          // +0x88 CONFIRMED
    uint32_t soundParam8C;                          // +0x8C CONFIRMED
    uint32_t soundParam90;                          // +0x90 CONFIRMED
    uint32_t soundParam94;                          // +0x94 CONFIRMED
    uint32_t soundParam98;                          // +0x98 CONFIRMED
    float soundFloat9C;                             // +0x9C CONFIRMED
    float soundFloatA0;                             // +0xA0 CONFIRMED
    float soundFloatA4;                             // +0xA4 CONFIRMED
    float soundFloatA8;                             // +0xA8 CONFIRMED
    uint32_t soundParamAC;                          // +0xAC CONFIRMED
    uint32_t soundParamB0;                          // +0xB0 CONFIRMED
    float vecB4x;                                   // +0xB4 CONFIRMED
    float vecB4y;                                   // +0xB8 CONFIRMED
    float vecB4z;                                   // +0xBC CONFIRMED
    float vecC0x;                                   // +0xC0 CONFIRMED
    float vecC0y;                                   // +0xC4 CONFIRMED
    float vecC0z;                                   // +0xC8 CONFIRMED
    uint32_t field0CC;                              // +0xCC CONFIRMED lifted wr32 in L_0064BD30
    uint32_t soundParamD0;                          // +0xD0 CONFIRMED
    float soundFloatD4;                             // +0xD4 CONFIRMED
    float soundFloatD8;                             // +0xD8 CONFIRMED
    float soundFloatDC;                             // +0xDC CONFIRMED
    float soundFloatE0;                             // +0xE0 CONFIRMED
    uint8_t soundByteE4;                            // +0xE4 CONFIRMED
    uint8_t padE5[3];                                // +0xE5..0xE8
    uint32_t field0E8;                              // +0xE8 CONFIRMED lifted wr32 in L_0064BD30
    uint32_t soundParamEC;                          // +0xEC CONFIRMED initialized to 6
    uint32_t soundParamF0;                          // +0xF0 CONFIRMED
    uint32_t soundParamF4;                          // +0xF4 CONFIRMED
};

} // namespace nus3

// Element helpers handed to the guest array helpers (function pointers, not
// direct calls).
void HPlayerConstruct(void *p);                     // 0x004862C0
void HPlayerDestroy(void *p);                       // 0x004863D0
void HToneConstruct(void *p);                       // 0x00486430
void CHandleDestroy(void *p);                       // 0x00486450

// Destroys the tone handles embedded in one player (0x004B6540).
void DestroyToneHandles(void *player);

// ---------------------------------------------------------------------------
// clCarSoundManager - RTTI clCarSoundManager, vtable 0x009B3710, 1 slot
// (the scalar deleting destructor 0x00486290). Singleton, 0x6BC bytes,
// bootstrapped by 0x004B6E50. CONFIRMED layout from full-1141.
// ---------------------------------------------------------------------------
class clCarSoundManager {
public:
    clCarSoundManager();                            // 0x004860E0
    ~clCarSoundManager();                           // 0x004864F0
    clCarSoundManager *Release(bool deleteThis);    // 0x00486290 (slot 0)
    void InitHandles();                             // 0x00486600, this in EDX
    void ReleaseHandles();                          // 0x004866F0, this in EDX

    uint32_t vtable;                                // +0x00 CONFIRMED 0x009B3710
    nus3::HPlayer carSoundSlots[6];                  // +0x04 CONFIRMED 6 x 0xF8 HPlayer
    uint32_t slotSoundId0;                          // +0x5D4 CONFIRMED
    uint32_t slotSoundId1;                          // +0x5D8 CONFIRMED
    uint32_t slotSoundId2;                          // +0x5DC CONFIRMED
    uint32_t slotSoundId3;                          // +0x5E0 CONFIRMED
    uint32_t slotSoundId4;                          // +0x5E4 CONFIRMED
    uint32_t slotSoundId5;                          // +0x5E8 CONFIRMED
    float soundParam0;                             // +0x5EC CONFIRMED
    float soundParam1;                             // +0x5F0 CONFIRMED
    float soundParam2;                             // +0x5F4 CONFIRMED
    float soundParam3;                             // +0x5F8 CONFIRMED
    uint32_t soundFlag0;                           // +0x5FC CONFIRMED
    uint32_t soundFlag1;                           // +0x600 CONFIRMED
    void *soundHandle;                             // +0x604 CONFIRMED released by 0x00486930
    nus3::HTone handlePool[4];                      // +0x608 CONFIRMED 4 x HTone
    uint32_t handleVtable;                         // +0x658 CONFIRMED embedded CHandle vtable 0x009B3708
    void *handleObject;                            // +0x65C CONFIRMED released in dtor
    uint32_t handleGeneration;                     // +0x660 CONFIRMED compared against g_handleTypeId
    uint32_t handleId;                             // +0x664 CONFIRMED 0x876500 sentinel
    uint8_t handleFlags;                           // +0x668 CONFIRMED
    uint8_t pad669[3];                              // +0x669..0x66C
    uint32_t soundMatrix00;                        // +0x66C CONFIRMED 4x4 matrix row 0
    uint32_t soundMatrix01;                        // +0x670 CONFIRMED
    uint32_t soundMatrix02;                        // +0x674 CONFIRMED
    uint32_t soundMatrix03;                        // +0x678 CONFIRMED
    uint32_t soundMatrix10;                        // +0x67C CONFIRMED row 1 from table 0x00A94B80
    uint32_t soundMatrix11;                        // +0x680 CONFIRMED
    uint32_t soundMatrix12;                        // +0x684 CONFIRMED
    uint32_t soundMatrix13;                        // +0x688 CONFIRMED
    uint32_t soundMatrix20;                        // +0x68C CONFIRMED row 2
    uint32_t soundMatrix21;                        // +0x690 CONFIRMED
    uint32_t soundMatrix22;                        // +0x694 CONFIRMED
    uint32_t soundMatrix23;                        // +0x698 CONFIRMED
    uint32_t soundMatrix30;                        // +0x69C CONFIRMED row 3
    uint32_t soundMatrix31;                        // +0x6A0 CONFIRMED
    uint32_t soundMatrix32;                        // +0x6A4 CONFIRMED
    uint32_t soundMatrix33;                        // +0x6A8 CONFIRMED
    uint32_t soundTailAC;                          // +0x6AC CONFIRMED zeroed by ctor
    uint32_t soundTailB0;                          // +0x6B0 CONFIRMED zeroed by ctor
    uint32_t soundTailB4;                          // +0x6B4 CONFIRMED initialized to 0x01010000
    uint32_t soundTailB8;                          // +0x6B8 CONFIRMED zeroed by ctor (0x6BC is the end)
};

} // namespace mkdx

namespace mkdx {

// ---------------------------------------------------------------------------
// Sound curve / fade helpers (0x00487860-0x00487AC0)
// ---------------------------------------------------------------------------
// A single {x, y} control point of a piecewise-linear curve.
struct CurvePoint {
    float x;                                        // +0x00 CONFIRMED read as [esi], [esi+4]
    float y;                                        // +0x04 CONFIRMED
};

// Ramp/fade block driven by 0x00487860. The owner is not established: the
// only caller in this batch (0x004869E0) passes the address player+0x88.
struct SoundFadeUnit {
    uint32_t reserved00[5];                         // +0x00..0x14
    uint32_t ttl;                                  // +0x14 CONFIRMED negated into fadeRate, then cleared
    float ramp;                                    // +0x18 CONFIRMED clamped to [0,1] with step 0.2
    float level;                                   // +0x1C CONFIRMED
    float volume;                                  // +0x20 CONFIRMED
    float pan;                                     // +0x24 CONFIRMED
    int32_t fadeRate;                              // +0x28 CONFIRMED = -ttl
    int32_t state;                                 // +0x2C CONFIRMED countdown, set to 5 when fadeRate != 0
};

// One 0x2C-byte record of the sound curve table used by 0x00487900.
struct SoundCurveRecord {
    uint32_t reserved00[3];                         // +0x00..0x0C
    int32_t mode;                                  // +0x0C CONFIRMED jump-table selector 0..12
    int32_t source;                                // +0x10 CONFIRMED 0 = record value, 1 = table value, else curve
    uint32_t field14;                              // +0x14 CONFIRMED curve index (first)
    uint32_t field18;                              // +0x18 CONFIRMED curve index (second)
    uint32_t field1C;                              // +0x1C CONFIRMED curve index (third)
    uint32_t field20;                              // +0x20 CONFIRMED curve index (fourth)
    uint32_t field24;                              // +0x24 CONFIRMED
    uint32_t field28;                              // +0x28 CONFIRMED
};

// Sound curve table (owner not established; argument of 0x00487900).
struct SoundCurveTable {
    int32_t count;                                 // +0x00 CONFIRMED bounds the index
    SoundCurveRecord *records;                     // +0x04 CONFIRMED stride 0x2C
    CurvePoint *points;                            // +0x08 CONFIRMED curve point base (stride 8)
    uint32_t reserved0C;                           // +0x0C
    uint32_t mask10;                               // +0x10 CONFIRMED per-index active bitmask
    int32_t field14;                               // +0x14 CONFIRMED
    float field18;                                // +0x18 CONFIRMED compared with 0.0 and log-scaled
    float field1C;                                // +0x1C CONFIRMED compared with 0.5
    float field20;                                // +0x20 CONFIRMED
    float field24;                                // +0x24 CONFIRMED
    int32_t field28;                               // +0x28 CONFIRMED sign-tested
};

// 0x00487860: (re)start one fade unit. Returns nothing; 16 bytes of arguments.
void SoundFadeStart(SoundFadeUnit *unit, float delta, float level,
                    float volume, float pan);

// 0x00487AC0: sample a piecewise-linear curve. ABI: table in ESI, count in EDX,
// x on the stack; the result is returned in ST0.
float CurveSample(const CurvePoint *points, int count, float x);

// 0x00487900: evaluate one curve record. Returns a bool in AL; ret 0x14.
bool SoundCurveEval(int index, SoundCurveTable *table, int *outFlag,
                    float *out0, float *out1, float *out2);

// 0x008F1BD0: x87 helper used by the curve evaluator (symbol map: cilog10).
float PowerOfTen(float x);

} // namespace mkdx

namespace mkdx {

// ---------------------------------------------------------------------------
// clCourseSoundManager - RTTI-confirmed class (type corpus names it in the
// HBus notes), vtable 0x009B3874. 0x14C bytes; ctor 0x00487B70, dtor body
// 0x00487D60, scalar deleting dtor 0x00487CF0. Its four embedded nus3::HBus
// handles use vtables 0x009B3864 / 0x009B386C.
// ---------------------------------------------------------------------------
namespace nus3 {
struct HBus : CHandle {
    ~HBus();                                        // 0x00487D20
};
}

// MSVC std::string with allocator padding (0x1C bytes), as used by the
// 4-element array at clCourseSoundManager+0x7C.
struct GuestString {
    union {
        char sso[16];
        char *heap;
    } storage;                                      // +0x00 CONFIRMED SSO buffer / heap pointer
    uint32_t size;                                  // +0x10 CONFIRMED
    uint32_t capacity;                              // +0x14 CONFIRMED
    uint32_t allocatorPad;                          // +0x18 CONFIRMED allocator padding (0x1C stride)
};

class clCourseSoundManager {
public:
    clCourseSoundManager();                         // 0x00487B70
    ~clCourseSoundManager();                        // 0x00487D60
    clCourseSoundManager *Release(bool deleteThis); // 0x00487CF0 (slot 0)
    void CheckBgmEqJumping();                        // 0x00488630, this in EAX
    void CheckBgmEqUnderWater();                     // 0x00488690, this in EAX
    void CheckBgmEqDefault();                        // 0x004886F0, this in EAX
    void NotifyStateChange(uint32_t flags);          // 0x004887B0, this in ECX
    void LoadCourseSoundTables();                   // 0x00487F40, this in EDI
    void CheckEnvironmentReverb();                   // 0x00488810, this in EDI
    void UpdateEnvironmentReverb(uint32_t a, uint32_t b); // 0x004888A0, this in ECX

    uint32_t vtable;                                // +0x00 CONFIRMED 0x009B3874
    uint32_t field04;                               // +0x04 CONFIRMED zeroed by ctor
    uint32_t field08;                               // +0x08 CONFIRMED zeroed by ctor
    uint32_t field0C;                               // +0x0C CONFIRMED zeroed by ctor
    uint32_t field10;                               // +0x10 CONFIRMED zeroed by ctor
    uint32_t field14;                               // +0x14 CONFIRMED initialized to 0x16
    uint32_t field18;                               // +0x18 CONFIRMED initialized to 6
    uint32_t field1C;                               // +0x1C CONFIRMED zeroed by ctor
    uint32_t field20;                               // +0x20 CONFIRMED zeroed by ctor
    uint32_t field24;                               // +0x24 CONFIRMED zeroed by ctor
    uint32_t bus0Vtable;                            // +0x28 CONFIRMED HBus #0 vtable 0x009B3864
    uint32_t bus0Target;                            // +0x2C CONFIRMED
    uint32_t bus0Type;                              // +0x30 CONFIRMED
    uint32_t bus0Magic;                             // +0x34 CONFIRMED 0x876500
    uint32_t bus0Valid;                             // +0x38 CONFIRMED
    uint32_t bus1Vtable;                            // +0x3C CONFIRMED HBus #1 vtable 0x009B386C
    uint32_t bus1Target;                            // +0x40 CONFIRMED
    uint32_t bus1Type;                              // +0x44 CONFIRMED
    uint32_t bus1Magic;                             // +0x48 CONFIRMED 0x876500
    uint32_t bus1Valid;                             // +0x4C CONFIRMED
    uint32_t bus2Vtable;                            // +0x50 CONFIRMED HBus #2 vtable 0x009B3864
    uint32_t bus2Target;                            // +0x54 CONFIRMED
    uint32_t bus2Type;                              // +0x58 CONFIRMED
    uint32_t bus2Magic;                             // +0x5C CONFIRMED 0x876500
    uint32_t bus2Valid;                             // +0x60 CONFIRMED
    uint32_t bus3Vtable;                            // +0x64 CONFIRMED HBus #3 vtable 0x009B386C
    uint32_t bus3Target;                            // +0x68 CONFIRMED
    uint32_t bus3Type;                              // +0x6C CONFIRMED
    uint32_t bus3Magic;                             // +0x70 CONFIRMED 0x876500
    uint32_t bus3Valid;                             // +0x74 CONFIRMED
    uint8_t bgmEnabled;                             // +0x78 CONFIRMED zeroed by ctor, gates the BGM EQ checks
    uint8_t pad79[3];                                // +0x79..0x7C
    GuestString names[4];                           // +0x7C CONFIRMED 4 x 0x1C std::string (ctor 0x00405720, dtor 0x00404710)
    uint32_t fieldEC;                               // +0xEC CONFIRMED tail of the string array (0x7C + 4*0x1C)
    uint8_t padF0[0xC];                              // +0xF0..0xFC
    int32_t fieldFC;                                // +0xFC CONFIRMED initialized to -1
    uint32_t field100;                              // +0x100 CONFIRMED zeroed by ctor
    uint32_t field104;                              // +0x104 CONFIRMED zeroed by ctor
    uint32_t field108;                              // +0x108 CONFIRMED zeroed by ctor
    uint8_t field10C;                               // +0x10C CONFIRMED initialized to 1
    uint8_t pad10D[3];                              // +0x10D..0x110
    uint32_t field110;                              // +0x110 CONFIRMED zeroed by ctor
    uint32_t field114;                              // +0x114 CONFIRMED zeroed by ctor
    uint32_t field118;                              // +0x118 CONFIRMED zeroed by ctor
    uint32_t field120;                              // +0x120 CONFIRMED zeroed by ctor
    uint32_t field124;                              // +0x124 CONFIRMED zeroed by ctor
    uint32_t field128;                              // +0x128 CONFIRMED zeroed by ctor
    uint32_t field130;                              // +0x130 CONFIRMED zeroed by ctor
    uint32_t field134;                              // +0x134 CONFIRMED zeroed by ctor
    uint32_t field138;                              // +0x138 CONFIRMED zeroed by ctor
    uint32_t field140;                              // +0x140 CONFIRMED vector begin; freed in dtor
    uint32_t field144;                              // +0x144 CONFIRMED initialized to 0x20
    uint32_t field148;                              // +0x148 CONFIRMED vector end; zeroed in dtor
};

// Releases/initialises the subobject at clCourseSoundManager+0x140.
void DrawLayerDestroy(void *drawLayer, bool freeMemory); // 0x004BA630
class clSoundManagerNu;
void SoundManagerNotify(clSoundManagerNu *manager, int32_t soundId, uint32_t argument); // 0x004B75D0
namespace nus3 {
int32_t BgmEqRequest(const char *busName);          // 0x008EF780
int32_t ResolveBusHandle(void *source, void *busHandle); // 0x008F0890
void SendSoundCommand(const char *command, int value); // 0x008F1770
void SendSoundCommand(void *command);                  // 0x008F1770 (one-argument site, ABI not fully established)
void *FindNamedObject(int index, const char *name); // 0x008ECF00
}

int32_t LookupSoundIndex(int soundId);              // 0x00489700
void StringAssign(GuestString *s, const char *text); // 0x00404BA0
void StringAssignFromRange(GuestString *s, const char *text, uint32_t length); // 0x00404BA0
void InitBankSlotString(void *slot, GuestString *name); // 0x004B6300
void SendBankCommand(uint32_t target, uint32_t argument); // 0x008F0790
void InitBankCommand(uint32_t target, uint32_t argument); // 0x008F0810
void NuBankSlotDestroy(void *slot);                 // 0x004B6260
void ElementDestroy(void *element);                 // 0x00625D90
int32_t ShutdownSoundEngine();                      // 0x008EE210
const char *ResolveBankName(void *manager, int index, const char *name); // 0x00609990
extern void *g_bankNameSource;                       // 0x00EC3744  bank-name provider (PARTIAL)
int32_t NuSoundRequest(clSoundManagerNu *manager, nus3::CHandle *handle); // 0x004B7890
void DispatchBankCommand(int32_t soundId, uint32_t b, uint32_t handle, uint32_t a,
                         nus3::CHandle *temporary = nullptr); // 0x004B6660
void RequestBankSound(clSoundManagerNu *manager, int index, uint32_t argument); // 0x004B76B0
int32_t SoundBankDispatch(clSoundManagerNu *manager, int index, int32_t soundId,
                          uint32_t a, uint32_t b);              // 0x004B7780
bool QueryBankHandle(clSoundManagerNu *manager, int index);       // 0x004B7D70
void ReleaseSoundObject(uint32_t object);                          // 0x008F0EE0
// 0x30-byte stack object used by the three sound-edit table loaders.
struct SoundEditTable {
    uint32_t reserved00[4];                         // +0x00..0x10
    uint32_t count;                                // +0x10 element count
    uint32_t reserved14[7];                         // +0x14..0x30
    void *data;                                    // +0x30 loaded array pointer
};
void AssetBinLoad(const char *descriptor, SoundEditTable *table); // 0x00433F80
void AssetObjectDestroy(SoundEditTable *table);     // 0x008494D0


void LogPrintf(const char *format);                 // 0x00830E90 (variadic log helper)
void UpdatePlayerSound(clCourseSoundManager *manager);  // 0x004897A0
void UpdatePlayerSound2(clCourseSoundManager *manager); // 0x00489D10
void UpdateAttractionSound(clCourseSoundManager *manager); // 0x0048A280
void StringConstruct(void *p);                      // 0x00405720
void StringDestroy(void *p);                        // 0x00404710
void LoadCourseAmbientTrigger(clCourseSoundManager *manager); // 0x00487F40
void ReleaseCourseSound(clCourseSoundManager *manager);       // 0x004881F0

// ---------------------------------------------------------------------------
// clSoundManagerNu - NuSound3 sound manager (RTTI class, vtable 0x009B3BD0).
// PARTIAL layout: only the members reached by this batch are named.
// ---------------------------------------------------------------------------
class clSoundManagerNu {
public:
    clSoundManagerNu();                             // 0x004B6A80
    clSoundManagerNu *Release(bool deleteThis);     // 0x004B6C10 (slot 0)
    ~clSoundManagerNu();                            // 0x004B6C40
    void InitBankSlot(int index);                   // 0x004B7500, this in ECX
    void CheckBankHandle(int index, uint32_t argument); // 0x004B7D00, this in ECX

    uint32_t vtable;                                // +0x00 CONFIRMED 0x009B3BD0
    uint8_t reserved04[0x24];                        // +0x04..0x28
    uint32_t handleVtable;                          // +0x28 CONFIRMED embedded CHandle vtable
    uint32_t handleTarget;                          // +0x2C CONFIRMED
    uint32_t handleType;                            // +0x30 CONFIRMED
    uint32_t handleMagic;                           // +0x34 CONFIRMED
    uint8_t handleValid;                            // +0x38 CONFIRMED
    uint8_t pad39[3];                                // +0x39..0x3C
    uint8_t bankSlots[0x54 * 0x13];                  // +0x3C CONFIRMED array of 0x13 bank slots, stride 0x54 (dtor elem 0x004B6260)
    uint32_t fieldBDC;                              // +0xBDC CONFIRMED embedded CHandle vtable
    uint32_t fieldBE0;                              // +0xBE0 CONFIRMED CHandle target
    uint32_t fieldBE4;                              // +0xBE4 CONFIRMED CHandle type
    uint32_t fieldBE8;                              // +0xBE8 CONFIRMED
    uint8_t fieldBEC;                               // +0xBEC CONFIRMED CHandle valid flag
    uint8_t padBED[3];                              // +0xBED..0xBF0
    uint32_t fieldBF0;                              // +0xBF0 CONFIRMED std::string buffer
    uint32_t fieldBF4;                              // +0xBF4.. reserved string body
    uint32_t fieldBF8;                              // +0xBF8
    uint32_t fieldBFC;                              // +0xBFC
    uint32_t fieldC00;                              // +0xC00 CONFIRMED string size
    uint32_t fieldC04;                              // +0xC04 CONFIRMED string capacity
    uint32_t fieldC08;                              // +0xC08
    uint32_t fieldC0C;                              // +0xC0C CONFIRMED heap pointer, freed in dtor
    uint32_t fieldC10;                              // +0xC10 CONFIRMED heap pointer, freed in dtor
    uint32_t fieldC14;                              // +0xC14 CONFIRMED heap pointer, freed in dtor
    uint32_t fieldC18;                              // +0xC18 CONFIRMED heap pointer, freed in dtor
};

// Sound node with a linear volume at +0x10 and its dB value at +0x18.
struct SoundVolumeNode {
    uint8_t reserved00[0x10];                       // +0x00..0x10
    float field10;                                 // +0x10 CONFIRMED linear volume
    uint32_t pad14;                                // +0x14
    float field18;                                 // +0x18 CONFIRMED dB volume
    void SetVolumeClamped(float volume);            // 0x004B7DD0
    void SetVolumeDb(float db);                     // 0x004B7F00
};

float LinearToDb(float linear);                     // 0x008EF680
float DbToLinear(float db);                         // 0x008EF6C0
int32_t SetNodeVolume(nus3::CHandle *handle, float db); // 0x008F1670

// One 0x54-byte bank slot of clSoundManagerNu.
struct NuBankSlot {
    uint8_t reserved00[8];                         // +0x00..0x08
    uint32_t targetAt08;                           // +0x08 CONFIRMED handle target checked by 0x004B7780
    uint8_t reserved0C[0x20];                      // +0x0C..0x2C
    uint32_t field2C;                              // +0x2C CONFIRMED zeroed by 0x004B7500
    uint8_t reserved30[0x14];                      // +0x30..0x44
    uint32_t field44;                             // +0x44 CONFIRMED tested by 0x004B7780
    uint8_t reserved48[4];                         // +0x48..0x4C
    uint32_t field4C;                              // +0x4C CONFIRMED zeroed by 0x004B7500
    uint32_t field50;                              // +0x50 CONFIRMED zeroed by 0x004B7500
};

// Output object written by the nusound bootstrap: two engine pointers.
struct NuSoundOutput {
    uint32_t field00;                              // +0x00 CONFIRMED written from 0x00EABBBC
    uint32_t field04;                              // +0x04 CONFIRMED written from 0x00EABBB8
};

// 3-dword format block parsed by 0x008D77C0.
struct NuSoundFormatBlock {
    uint32_t field00;                              // +0x00
    uint32_t field04;                              // +0x04
    uint32_t field08;                              // +0x08
};

int32_t ParseSoundFormat(NuSoundFormatBlock *block, int32_t formatArg,
                         uint32_t descriptor);     // 0x008D77C0
int32_t NuSoundInitOutput(NuSoundOutput *output, int32_t formatArg); // 0x008E7B00

// ---------------------------------------------------------------------------
// clMenuSound - RTTI clMenuSound, vtable 0x00A09F28 (7 slots), 0xC4 bytes.
// PARTIAL layout: the ctor/dtor fields named here come from this batch.
// ---------------------------------------------------------------------------
class clMenuSound {
public:
    void *GetResource();                            // 0x008007B0 (slot 6)
    clMenuSound *Release(bool deleteThis);          // 0x008008F0 (slot 0)
    ~clMenuSound();                                 // 0x00800920

    uint32_t vtable;                                // +0x00 CONFIRMED 0x00A09F28
};

// One node of the sound object registry list.
struct NuRegistryNode {
    uint32_t field00;                              // +0x00
    uint32_t field04;                              // +0x04
    uint32_t id;                                   // +0x08 CONFIRMED compared against the lookup id
    NuRegistryNode *next;                          // +0x0C CONFIRMED
};

// Minimal sound request record (out slot of the command helpers).
struct NuRequestSlot {
    uint32_t field00;                              // +0x00 CONFIRMED cleared on failure, set on success
};

// Command record submitted by the 0x008D76xx helpers.
struct NuSoundCommand {
    uint32_t tag;                                  // +0x00 CONFIRMED 4-char tag ("blnk"/"vlkt")
    uint32_t size;                                 // +0x04 CONFIRMED 8
    uint32_t source;                               // +0x08 CONFIRMED copied from a global
    uint32_t value;                                // +0x0C CONFIRMED payload
};

// Sound object with a callback at +0x30 (0x008EFE40).
struct SoundRequestObject {
    uint32_t field00;                              // +0x00 CONFIRMED cleared by Release
    uint8_t reserved04[0x2C];                       // +0x04..0x30
    uint32_t callback;                             // +0x30 CONFIRMED function pointer
    uint8_t reserved34[0x2C];                       // +0x34..0x60
    void Release();                                // 0x008EFE40
};

// Calls the guest function pointer `function` with one argument.
uint32_t CallFunction1(uint32_t function, uint32_t argument);
float ExpFloat(float value);                       // 0x00421750
int32_t InitRequestStub(NuRequestSlot *request);   // 0x008D7230
int32_t InitRequestStubEx(NuRequestSlot *request, uint32_t a, uint32_t b); // 0x008D72D0
int32_t SubmitSoundCommand(NuSoundCommand *command); // 0x008D6750
int32_t CommandBlnk(NuRequestSlot *request, uint32_t value); // 0x008D7640
int32_t CommandVlkt(NuRequestSlot *request, uint32_t source, uint32_t a, uint32_t b); // 0x008D76B0
int32_t CommandVlktEx(NuRequestSlot *request, uint32_t source, uint32_t a, uint32_t b); // 0x008D7740
void SetMixerConfig(int32_t value);                // 0x008D95E0
void SetSourceMatrix(const uint64_t *matrix);      // 0x008D9600
void *FindRegisteredObject(uint32_t id);           // 0x008ED310

// Registry list node and its owning registry object.
struct RegistryNode {
    uint32_t field00;                              // +0x00
    uint32_t field04;                              // +0x04
    uint32_t id;                                   // +0x08 CONFIRMED lookup key
    RegistryNode *next;                            // +0x0C CONFIRMED next node
    RegistryNode *prev;                            // +0x10 CONFIRMED previous node
    uint32_t owner;                                // +0x14 (written by the insert)
    RegistryObject *ownerRegistry;                 // +0x18 CONFIRMED owner registry
};

struct RegistryNode;
struct RegistryObject {
    uint32_t reserved00[5];                         // +0x00..0x14
    RegistryNode *listHead;                         // +0x14 CONFIRMED first node
};

void WaitForLock(void *lock);                       // [0x009431C0] WaitForSingleObject
void ReleaseLock(void *lock);                       // [0x00943180] ReleaseSemaphore
void *LookupNodeByName(RegistryNode *node, const char *name); // 0x008EF3C0
void ReleaseSourceObject(uint32_t object);          // 0x008ED470
int32_t RegistryInsert(int index, RegistryNode *object); // 0x008ECD90
RegistryNode *RegistryFindById(int index, uint32_t id);  // 0x008ECEA0
void *RegistryFindByName(int index, const char *name);   // 0x008ECF00
void CommitSourceObject();                         // 0x008ED4D0

// HRESULT-style result shared by the sound handle setters.
constexpr int32_t kSoundHandleInvalid = 0x80000019;

// Command record queued by the handle setters.
struct HandleCommand {
    uint32_t tag;                                  // +0x00 CONFIRMED 4-char tag
    uint32_t size;                                 // +0x04 CONFIRMED payload size
    uint32_t target;                               // +0x08 CONFIRMED handle target
    float value0;                                  // +0x0C CONFIRMED
    float value1;                                  // +0x10 (second payload word)
};

int32_t QueueHandleCommand(HandleCommand *command); // 0x008ECDF0
namespace nus3 {
int32_t SetLowPassFilter(CHandle *handle, float value);        // 0x008F0BD0
int32_t SetPitch(CHandle *handle, float value);                 // 0x008F0C50
int32_t SetVolume(CHandle *handle, float value, uint32_t extra); // 0x008F0CD0
int32_t SetMute(CHandle *handle, uint8_t mute);                 // 0x008F0D60
}

} // namespace mkdx
