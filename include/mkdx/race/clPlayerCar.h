// ---------------------------------------------------------------------------
// clPlayerCar.h - clPlayerCar (RTTI clPlayerCar, vtable 0x009BE6DC, 77 slots,
// base clMakeCarBase).
//
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Layout : the type corpus (docs/validation/RE/types/full-1141/mkdx_types.h,
//          section "clPlayerCar - CONFIRMED"), same member names, same
//          CONFIRMED offsets. All own fields are >= +0xC98.
//
// Layout comments (+0xNN) are byte offsets in the guest object.
// ---------------------------------------------------------------------------
#pragma once

#include "clMakeCarBase.h"

namespace mkdx {

struct clPlayerCar : clMakeCarBase {
public:
    // --- reconstructed methods (src/race/clPlayerCar.cpp) -----------------
    virtual ~clPlayerCar();               // 0x00661000 (destructor body, vtable slot 0)
    void *GetVec3CD4();                    // 0x00660380
    void SetByteD6C(uint8_t value);        // 0x00662FF0 (ret 4)
    float GetFloatCD0();                  // 0x00660370
    void UpdateD0Object();               // 0x00666AB0
    bool Field8IsNaN();                  // 0x00649140 (guest this in EAX)
    bool CheckB0C4();                    // 0x006CF450 (guest this in EAX)
    void ReleaseAudioSlot4();             // 0x0065FC30 (guest this in ESI)
    void ReleaseAudioSlot5();             // 0x0065FC60 (guest this in ESI)
    void ReleaseConditional(uint32_t unused); // 0x006611D0 (ret 4)
    virtual clPlayerCar *Destroy(bool deleteThis); // 0x00660FD0 (deleting dtor, vtable slot 0)
    void ResetBlock2C();                  // 0x0076B810 (guest this in EAX)
    void ResetBlock50();                  // 0x0076B860 (guest this in EAX)
    void ResetBlock74();                  // 0x0076B8B0 (guest this in EAX)
    char *GetNameBuffer();               // 0x00660330
    void SetSlotEntry(uint32_t value, uint32_t index, float floatArg); // 0x00662E00 (ret 0xC)
    void ClearSlot(uint32_t index, float value); // 0x00662E40 (ret 8)
    void ClearSlotIfValue(uint32_t expected, uint32_t index, float value); // 0x00662EB0 (ret 0xC)
    bool IsBusy();                       // 0x0076B910 (guest this in EDX)
    void TryUseItemSlot();               // 0x006668D0
    void ReleaseOrCreateTask(bool create); // 0x00663160 (ret 4)

    // --- methods reconstructed by the cont-kart2 continuation -------------
    void UpdateAudioFlagState();           // 0x006632D0 (guest this in ESI, this arrives in ECX)
    void UpdateFlagArrayTail();            // 0x00663370 (guest this in ECX)

    // --- methods reconstructed by the cont-kart4 continuation -------------
    bool DispatchCarState();               // 0x00672080 (guest this in EAX)

    // --- aliases established by the cont-kart5 continuation ---------------
    uint32_t m_v398; // +0x0398 alias of m_dwords_398[0] (first argument of 0x006CB330)

    // --- layout (type corpus, CONFIRMED offsets) ---------------------------
    uint32_t m_pBuffer0C98; // +0x0C98 CONFIRMED dtor frees dword at +0xC98 when +0xCAC >= 0x10 (SSO heap buffer)
    uint8_t _reserved_0C9C[0xC]; // +0x0C9C..0x0CA8
    uint32_t m_nBufferLength0CA8; // +0x0CA8 CONFIRMED ctor writes 0; dtor resets to 0
    uint32_t m_nBufferCapacity0CAC; // +0x0CAC CONFIRMED ctor writes 0xF; dtor compares with 0x10 before freeing +0xC98
    uint8_t _reserved_0CB0[0x4]; // +0x0CB0..0x0CB4
    float m_f0CB4; // +0x0CB4 CONFIRMED ctor writes 0.0
    float m_f0CB8; // +0x0CB8 CONFIRMED ctor writes 0.0
    uint32_t m_nActionState0CBC; // +0x0CBC CONFIRMED ctor writes 0; state machine values 1..4 in 0x00663400
    float m_f0CC0; // +0x0CC0 CONFIRMED ctor writes 0.0
    uint32_t m_n0CC4; // +0x0CC4 CONFIRMED ctor writes 0
    float m_f0CC8; // +0x0CC8 CONFIRMED ctor writes 0.0
    float m_f0CCC; // +0x0CCC CONFIRMED ctor writes 0.0
    float m_f0CD0; // +0x0CD0 CONFIRMED ctor writes 0.0
    float m_f0CD4; // +0x0CD4 CONFIRMED ctor writes 0.0
    float m_f0CD8; // +0x0CD8 CONFIRMED ctor writes 1.0
    float m_f0CDC; // +0x0CDC CONFIRMED ctor writes 0.0
    uint8_t m_b0CE0; // +0x0CE0 CONFIRMED ctor writes 0
    uint8_t _reserved_0CE1[0x3]; // +0x0CE1..0x0CE4
    uint32_t m_pNetGameInput; // +0x0CE4 CONFIRMED dtor installs vtable 0x9EDD98 (clNetGameInput) then releases and clears
    uint32_t m_pTask0CE8; // +0x0CE8 CONFIRMED dtor calls virtual slot +0x18 with arg 1 then clears
    uint32_t m_pObject0CEC; // +0x0CEC CONFIRMED ctor writes 0; fallback object in 0x00663400 (vtable slot +0x10)
    uint32_t m_pAllocated0CF0; // +0x0CF0 CONFIRMED dtor frees and clears
    float m_f0CF4; // +0x0CF4 CONFIRMED ctor writes 0.0
    float m_f0CF8; // +0x0CF8 CONFIRMED ctor writes 0.0
    float m_f0CFC; // +0x0CFC CONFIRMED ctor writes 0.0
    float m_f0D00; // +0x0D00 CONFIRMED ctor writes 0.0
    float m_f0D04; // +0x0D04 CONFIRMED ctor writes 0.0
    float m_f0D08; // +0x0D08 CONFIRMED ctor writes 0.0
    float m_f0D0C; // +0x0D0C CONFIRMED ctor writes 0.0
    float m_f0D10; // +0x0D10 CONFIRMED ctor writes 0.0
    float m_f0D14; // +0x0D14 CONFIRMED ctor writes 1.0
    float m_f0D18; // +0x0D18 CONFIRMED ctor writes 0.0
    float m_f0D1C; // +0x0D1C CONFIRMED ctor writes 0.0
    float m_f0D20; // +0x0D20 CONFIRMED ctor writes 0.0
    float m_f0D24; // +0x0D24 CONFIRMED ctor writes 0.0
    uint32_t m_n0D28; // +0x0D28 CONFIRMED ctor writes 0
    uint8_t m_b0D2C; // +0x0D2C CONFIRMED ctor writes 0
    uint8_t _reserved_0D2D[0x3]; // +0x0D2D..0x0D30
    uint32_t m_n0D30; // +0x0D30 CONFIRMED ctor writes 0
    uint8_t m_b0D34; // +0x0D34 CONFIRMED ctor writes 0
    uint8_t _reserved_0D35[0x3]; // +0x0D35..0x0D38
    uint32_t m_n0D38; // +0x0D38 CONFIRMED ctor writes 0
    uint8_t m_b0D3C; // +0x0D3C CONFIRMED ctor writes 0
    uint8_t _reserved_0D3D[0x3]; // +0x0D3D..0x0D40
    uint32_t m_n0D40; // +0x0D40 CONFIRMED ctor writes 0
    uint8_t m_b0D44; // +0x0D44 CONFIRMED ctor writes 0
    uint8_t _reserved_0D45[0x3]; // +0x0D45..0x0D48
    uint32_t m_n0D48; // +0x0D48 CONFIRMED ctor writes 0
    uint8_t m_b0D4C; // +0x0D4C CONFIRMED ctor writes 0
    uint8_t _reserved_0D4D[0x3]; // +0x0D4D..0x0D50
    uint32_t m_n0D50; // +0x0D50 CONFIRMED ctor writes 0
    uint8_t m_b0D54; // +0x0D54 CONFIRMED ctor writes 0
    uint8_t _reserved_0D55[0x3]; // +0x0D55..0x0D58
    uint32_t m_n0D58; // +0x0D58 CONFIRMED ctor writes 0
    uint8_t m_b0D5C; // +0x0D5C CONFIRMED ctor writes 0
    uint8_t _reserved_0D5D[0x3]; // +0x0D5D..0x0D60
    uint32_t m_n0D60; // +0x0D60 CONFIRMED ctor writes 0
    float m_f0D64; // +0x0D64 CONFIRMED ctor loads constant from 0x00992308 (-100.0)
    float m_f0D68; // +0x0D68 CONFIRMED ctor writes 0.0
    uint8_t m_b0D6C; // +0x0D6C CONFIRMED ctor writes word 0 at +0xD6C (covers +0xD6C/+0xD6D); read in 0x00663400
    uint8_t m_b0D6D; // +0x0D6D CONFIRMED byte flag read/written in 0x00663400 (set from 0x005F70B0 result)
    uint8_t _reserved_0D6E[0x2]; // +0x0D6E..0x0D70
};

// Polymorphic view of a heap object reached through a pointer member: only
// the vtable slots this slice calls are named (slot N = vtable + N*4).
class clVtblObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(uint32_t arg);  // vtable +0x10
    virtual void Slot5();              // vtable +0x14
    virtual void Slot6(uint32_t arg);  // vtable +0x18
};

// CRT allocation used by 0x00663160.
void *operator_new(uint32_t size);      // 0x00830CA0

// 0x0041F220 - |float| of the stack argument (x87 fabs), free function.
float AbsFloat(float value);

// Address-only global: string literal assigned by 0x00660330.
extern const char g_str_9BE668[];  // 0x009BE668

// Partial view of the record table used by 0x0060AD50 (identity unknown).
struct CarRecordTable {
    uint8_t pad_0000[0x180]; // +0x0000
    void *m_records;        // +0x0180 entry base (20-byte stride)
    uint32_t m_count_184;   // +0x0184
    uint8_t *m_flags;       // +0x0188 byte array, 4-byte stride
    uint32_t m_max_18C;     // +0x018C
};

// 0x00838130 - fills a 0x40-byte transform from three floats (see the cpp).
void BuildTransform40(float *out, float f0, float f1, float f2);

// 0x0060AD50 - clamped record lookup in CarRecordTable (index in EAX).
void *FindCarRecord(CarRecordTable *table, uint32_t index);

// 0x00430AE0 - searches the record list for a 16-bit id; returns the entry
// (0x28 stride) and stores its index when outIndex is non-null (ret 4).
uint8_t *FindCarRecordById(void *object, uint32_t id, uint32_t *outIndex);

// Partial views of the linked list walked by 0x00677210 (identity unknown).
struct CarListNode {
    uint8_t pad_0000[8]; // +0x0000
    void *m_object;     // +0x0008
    CarListNode *m_next; // +0x000C
};
struct CarListNodeOwner {
    uint32_t m_field_0; // +0x0000
    void *m_listHead;   // +0x0004
};

// 0x00677210 - walks the list at owner+4; object in EAX, argument in ECX.
void DispatchListNodes(CarListNodeOwner *owner, void *arg);

// ---------------------------------------------------------------------------
// cont-kart5: clPlayerCar constructor 0x00660390
// ---------------------------------------------------------------------------

// Constructor settings block, 0x2C bytes. It arrives in EDX; when that pointer
// is null the constructor copies the defaults from the 0xEB8F98 global block
// field by field.
struct CarSettings {
    uint32_t m_value_00;     // +0x0000
    uint32_t m_value_04;     // +0x0004
    uint32_t m_value_08;     // +0x0008
    uint32_t m_value_0C;     // +0x000C
    int16_t  m_index_10;     // +0x0010 sign-extended into m_counter_9e8
    uint8_t  m_flag_12;      // +0x0012
    uint8_t  m_flag_13;      // +0x0013
    uint32_t m_value_14;     // +0x0014
    uint32_t m_value_18;     // +0x0018
    uint32_t m_value_1C;     // +0x001C
    uint8_t  m_flag_20;      // +0x0020
    uint8_t  m_flag_21;      // +0x0021
    uint8_t  m_flag_22;      // +0x0022
    uint8_t  pad_0023;       // +0x0023
    int32_t  m_slotIndex_24; // +0x0024 index into the 0xA8EDB8 table, -1 = none
    uint8_t  m_flag_28;      // +0x0028 copied from [0xEB90A8], never read back
    uint8_t  pad_0029[3];    // +0x0029..0x2C
};

// 0x19C-byte input block: filled with defaults by 0x0087D630, overwritten
// from the [0xEAEDA0] parameter table by 0x0065F290 and consumed by value by
// 0x00873D60. Its 0x67 dwords are not decoded field by field here.
struct InputBlock {
    uint32_t m_words[0x67]; // +0x0000..0x19C
};

// Stack temporary constructed by 0x0064E540 (this in ECX, car on the stack,
// ret 4). The corpus's clDrawCarObj is an 8-byte handle (vtable + impl); this
// construction site proves a 0x2C-byte object whose constructor reads
// +0x00/+0x04/+0x20/+0x28 and installs vtable 0x009BEF88, so identity beyond
// that vtable is not established.
struct clDrawCarObj {
    uint32_t m_field_00; // +0x0000
    uint32_t m_field_04; // +0x0004
    uint32_t m_field_08; // +0x0008
    uint32_t m_field_0C; // +0x000C
    uint32_t m_field_10; // +0x0010
    uint32_t m_field_14; // +0x0014
    uint8_t m_bytes_18[8]; // +0x0018..0x20: word +0x18 = 1, byte +0x1A = 1, word +0x1B = 0, byte +0x1D = 0
    uint32_t m_field_20; // +0x0020
    uint32_t m_field_24; // +0x0024
    uint32_t m_field_28; // +0x0028
};

// 0x270-byte wrapper allocated by the constructor. Its +0x00 is the
// 0x830-byte nsXnCar::clXnContBase (vtable 0xA142BC) built by 0x00873AA0;
// +0x20 receives the 0x19C input block; 0x00873D60 applies it.
struct clXnContWrap {
    uint32_t m_contBase;       // +0x0000
    uint8_t pad_0004[0x1C];     // +0x0004..0x20
    InputBlock m_input;        // +0x0020
    uint32_t m_flag_1BC;       // +0x01BC
    uint8_t pad_01C0[0xB0];     // +0x01C0..0x270 (0x84-byte block at +0x1EC)
};

// Partial view of the clXnContBase at wrapper+0 (corpus offsets). Only the
// fields this constructor writes are named.
struct clXnContBaseView {
    uint8_t pad_0000[0x4DC];       // +0x0000
    uint32_t m_state_4DC;         // +0x04DC
    uint8_t pad_04E0[0x19C];       // +0x04E0
    uint32_t m_counters_67C[8];    // +0x067C eight counters (0x698 initialised to 3 by the ctor)
    uint32_t m_state_69C[2];       // +0x069C
    uint8_t pad_06A4[0x9C];        // +0x06A4
    float m_matrix_740[0x10];      // +0x0740 4x4 matrix
};

// --- globals of the constructor -------------------------------------------
extern float g_float_992308;          // 0x00992308 (-100.0)
extern int32_t g_int_A7AF18;          // 0x00A7AF18
extern uint32_t g_table_A8EDB8[];     // 0x00A8EDB8 pointer table rebuilt by 0x006CB3C0
extern uint8_t g_byteTable_EB9300[];  // 0x00EB9300 category bytes, stride 0x34
extern uint32_t g_u32_EAEE88;         // 0x00EAEE88 receives the wrapper when +0x348
extern uint32_t g_u32_EB8F98;         // 0x00EB8F98 settings default block
extern uint32_t g_u32_EB8F9C;         // 0x00EB8F9C
extern uint32_t g_u32_EB8FB4;         // 0x00EB8FB4
extern uint16_t g_u16_EB8FBC;         // 0x00EB8FBC
extern uint8_t g_u8_EB8FDC;           // 0x00EB8FDC
extern uint8_t g_u8_EB8FE0;           // 0x00EB8FE0
extern uint32_t g_u32_EB8FE4;         // 0x00EB8FE4
extern uint32_t g_u32_EB8FE8;         // 0x00EB8FE8
extern uint32_t g_u32_EB8FEC;         // 0x00EB8FEC
extern uint8_t g_u8_EB8FF0;           // 0x00EB8FF0
extern uint8_t g_u8_EB8FF1;           // 0x00EB8FF1
extern uint8_t g_u8_EB8FF2;           // 0x00EB8FF2

// --- out-of-slice callees of the constructor ------------------------------
void clMakeCarBase_ctor(clMakeCarBase *self, uint32_t mode, uint32_t arg, uint32_t ecxFlag); // 0x0064BD30 (stdcall 16, ret 0x10)
void clRaceCameraBase_ctor(void *camera); // 0x0061CA70 (this in EAX)
void clDrawCarObj_ctor(clDrawCarObj *self, clMakeCarBase *car); // 0x0064E540 (this in ECX, ret 4)
void ResetRivalCarData(); // 0x006744C0 (resets [0xEAEEA4] and clears its +0x4C block)
void sub_0065F290(InputBlock *block, uint32_t index, uint32_t arg); // 0x0065F290 (stdcall 12)
void InitInputBlock(InputBlock *block); // 0x0087D630 (this in EAX)
void ApplyInput(clXnContWrap *wrapper, InputBlock block, uint32_t selector); // 0x00873D60 (ret 0x1A4)
uint32_t SelectSlotIndex(uint32_t eaxArg, uint32_t ecxArg); // 0x006CB330
uint32_t RefreshItemCategoryTable(uint32_t value); // 0x006CB3C0 (argument and result in EDI; rebuilds 0xA8EDB8)
void QueuePush(uint32_t manager, uint32_t id, uint32_t type); // 0x006CEB80 (object in EAX, id in ECX, ret 4)
uint32_t clGameInput_ctor(uint32_t object); // 0x006CB250 (this in ESI, returns it)
clXnContWrap *InitXnContWrap(clXnContWrap *wrapper); // 0x00873AA0 (this in ESI, returns it)
void __security_check_cookie(uint32_t cookie); // 0x008C68A1 (stack-cookie check)

// 0x00660390 - clPlayerCar constructor (this and arg on the stack, ret 8;
// ecxFlag in ECX, settings in EDX).
void ConstructPlayerCar(clPlayerCar *self, uint32_t arg, uint32_t ecxFlag, const CarSettings *settings);

} // namespace mkdx
