// B17-net chunk2, part 2: shared views for the deferred network functions.
// Reconstructed from the lift only; every offset is one the lift accesses.
// Conventions used throughout this slice:
//   - `this` follows the lift: MSVC thiscall (ECX) unless a comment says
//     otherwise; Namco constructors often take it on the stack or in EDI/ESI.
//   - `MsvcString` is the MSVC std::string layout the lift builds inline
//     (16-byte SSO buffer, size at +0x10, capacity at +0x14); `MsvcWString`
//     is the wide equivalent (8 wchar_t inline).
//   - IAT slots are named after the import they hold (docs/validation/C12).
#pragma once

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

// MSVC std::string layout as built inline by the lifted code.
struct MsvcString {
    char buffer[16]; // +0x0
    u32 size;        // +0x10
    u32 capacity;    // +0x14
};

// MSVC std::wstring layout (8 wchar_t inline buffer).
struct MsvcWString {
    wchar_t buffer[8]; // +0x0
    u32 size;          // +0x10
    u32 capacity;      // +0x14
};

// 24-byte node of the std::map<> cleared by NetworkState::ClearResourceMap.
// MSVC _Tree node: links, colour byte at +0x15, value at +0xC.
struct MapNode {
    MapNode* left;   // +0x0
    MapNode* parent; // +0x4
    MapNode* right;  // +0x8
    void* value;     // +0xC
    u8 pad_10[5];    // +0x10
    u8 color_15;     // +0x15
};

// Map object embedded at NetworkState+0x138 (allocator, head, size).
struct ResourceMap {
    void* allocator_0;  // +0x0
    MapNode* head_4;    // +0x4
    u32 size_8;         // +0x8
};

// The ShareK engine object reached through the holder pointer.
struct ShareKEngine {
    void* com;       // +0x0
    wchar_t name_4;  // +0x4 (inline wide string passed to SysAllocString)
    wchar_t name_204; // +0x204 (second inline wide string, 00480D40)
    u8 flag_394;     // +0x394
};

// Holder passed on the stack to the COM-string helpers: *holder == engine.
struct ShareKEngineHolder {
    ShareKEngine* engine; // +0x0
};

// COM object reached through ShareKEngine::com.
struct ComObject {
    void** vtable; // +0x0
};

// Sharek content object reached through the manager.
struct SharekInnerObject {
    void** vtable; // +0x0
};

struct SharekObject {
    SharekInnerObject* inner; // +0x0
    void* field_290;          // +0x290
    u8 flag_394;              // +0x394
    u16 field_3A2;            // +0x3A2
};

// ShareK network state: mutex handles (wrapper vtable at N, handle at N+4),
// WinHTTP handles, inlined MSVC strings and a std::map of blocks.
struct NetworkState {
    void* handle_8;      // +0x8
    void* field_C;       // +0xC
    void* mutex_10;      // +0x10
    void* handle_14;     // +0x14
    void* mutex_18;      // +0x18
    void* handle_1C;     // +0x1C
    void* mutex_20;      // +0x20
    void* handle_24;     // +0x24
    void* mutex_28;      // +0x28
    void* handle_2C;     // +0x2C
    void* mutex_30;      // +0x30
    void* handle_34;     // +0x34
    void* mutex_38;      // +0x38
    void* handle_3C;     // +0x3C
    void* mutex_40;      // +0x40
    void* handle_44;     // +0x44
    void* mutex_48;      // +0x48
    void* handle_4C;     // +0x4C
    void* mutex_50;      // +0x50
    void* handle_54;     // +0x54
    void* mutex_58;      // +0x58
    void* handle_5C;     // +0x5C
    void* mutex_60;      // +0x60
    void* handle_64;     // +0x64
    void* mutex_68;      // +0x68
    void* handle_6C;     // +0x6C
    void* mutex_70;      // +0x70
    void* handle_74;     // +0x74
    void* handle_78;     // +0x78
    void* mutex_7C;      // +0x7C
    void* handle_80;     // +0x80
    void* winHttpHandle_84; // +0x84
    void* mutex_88;      // +0x88
    void* handle_8C;     // +0x8C
    void* mutex_90;      // +0x90
    void* handle_94;     // +0x94
    void* mutex_98;      // +0x98
    void* handle_9C;     // +0x9C
    void* mutex_A0;      // +0xA0
    void* handle_A4;     // +0xA4
    void* mutex_A8;      // +0xA8
    void* handle_AC;     // +0xAC
    void* mutex_B0;      // +0xB0
    void* handle_B4;     // +0xB4
    void* mutex_B8;      // +0xB8
    void* handle_BC;     // +0xBC
    void* mutex_C0;      // +0xC0
    void* handle_C4;     // +0xC4
    void* mutex_C8;      // +0xC8
    void* handle_CC;     // +0xCC
    void* mutex_D0;      // +0xD0
    void* handle_D4;     // +0xD4
    void* mutex_D8;      // +0xD8
    void* handle_DC;     // +0xDC
    void* mutex_E0;      // +0xE0
    void* handle_E4;     // +0xE4
    void* mutex_E8;      // +0xE8
    void* handle_EC;     // +0xEC
    void* mutex_F0;      // +0xF0
    void* handle_F4;     // +0xF4
    void* mutex_F8;      // +0xF8
    void* handle_FC;     // +0xFC
    void* mutex_100;     // +0x100
    void* handle_104;    // +0x104
    void* mutex_108;     // +0x108
    void* handle_10C;    // +0x10C
    void* mutex_110;     // +0x110
    void* handle_114;    // +0x114
    void* mutex_118;     // +0x118
    void* handle_11C;    // +0x11C
    void* mutex_120;     // +0x120
    void* handle_124;    // +0x124
    void* mutex_128;     // +0x128
    void* handle_12C;    // +0x12C
    void* mutex_130;     // +0x130
    void* handle_134;    // +0x134
    ResourceMap map_138; // +0x138

    ~NetworkState();         // 00483BF0, vtable 0x9B36C8
    void ClearResourceMap(); // 00485520
};

// Object whose first field is the COM object used by FastWriter::WriteValue.
struct FastWriterView {
    ComObject* inner_0; // +0x0

    bool WriteValue(MsvcString* out); // 00485740
};

// The manager singleton ShareK methods run on (ECX at entry).
struct ShareKManager {
    SharekObject* object_0; // +0x0

    bool ResetInnerState(); // 00481EA0
};

// VFX record list: 0x34-byte entries plus a parallel table of records whose
// stride is per function (VfxListOffsets in the VFX module).
struct VfxRecordList {
    void* owner_0;    // +0x0
    void* resource_8; // +0x8
    u32 count_20;     // +0x20
    u32 index_24;     // +0x24
    u32 count_28;     // +0x28
    void* begin_2C;   // +0x2C
    u32 field_38;     // +0x38
    u32 field_3C;     // +0x3C
    u32 field_40;     // +0x40
    void* table_48;   // +0x48
    u32 field_4C;     // +0x4C
};

// One 0x34-byte entry of the list walked by the VFX record functions.
struct VfxEntry {
    VfxEntry* next_0; // +0x0
    u8 pad_4[0x1C];   // +0x4
    u32 field_20;     // +0x20
    u32 field_24;     // +0x24
    u8 flag_28;       // +0x28
    u8 flag_29;       // +0x29
    u8 flag_2A;       // +0x2A
    u8 pad_2B[9];     // +0x2B
};

// VFX dispatcher owner (EDI at entry of VfxOwner_DispatchRecords).
struct VfxOwner {
    void* vtable_0;   // +0x0
    void* field_4;    // +0x4
    void* field_8;    // +0x8
    void* field_10;   // +0x10
    void* field_1C;   // +0x1C
    void* field_20;   // +0x20
    u32 count_24;     // +0x24
    void* entries_28; // +0x28
    void* field_3C;   // +0x3C
    u32 field_6C;     // +0x6C
    u32 field_70;     // +0x70
};

// Import thunks, named after the PE import they hold (docs/validation/C12).
extern int (*g_waccess_s)(const wchar_t*, int);                  // 0x009433D0
extern void* (*g_sysAllocString)(const wchar_t*);                // 0x00943540
extern void (*g_sysFreeString)(void*);                           // 0x00943538
extern void (*g_free)(void*);                                    // 0x00943480
extern unsigned long (*g_waitForSingleObject)(void*, unsigned long); // 0x009431C0
extern long (*g_releaseMutex)(void*);                            // 0x00943180
extern int (*g_closeHandle)(void*);                              // 0x009431A4
extern int (*g_winHttpCloseHandle)(void*);                       // 0x009436A8
extern void* (*g_winHttpOpen)(const wchar_t*, unsigned, const wchar_t*, const wchar_t*, unsigned); // 0x009436A4
extern int (*g_winHttpSetOption)(void*, unsigned, void*, unsigned); // 0x00943694
extern unsigned long (*g_getLastError)();                        // 0x009431DC
extern int g_liveBlockCount;                                    // 0x00EAF02C
