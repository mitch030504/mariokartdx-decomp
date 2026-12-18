#pragma once
// chunk4d_network - shared declarations for the fourth continuation of
// B17-net chunk 4 (cont-network4-d4). Field comments carry the guest offset
// (`// +0xNN` or `// ebp-0xNN`) because the self-check links names to offsets
// through them.
//
// Import pointers are declared as plain functions whose comment starts with
// "IAT" instead of an address: the checker only registers `g_*` names that
// carry a bare `// 0x00NNNNNN` address, and these are call targets, not guest
// data.
#include <stdint.h>
#include <wchar.h>
namespace mkdx {
    namespace net {
struct GlobalEC29C8;
// --- guest data -------------------------------------------------------------
// Forward declarations for the singletons below.
struct AuthManagerStub;
struct AuthScene;
struct AuthSession;
// --- import calls (IAT slots; names from docs/validation/C12/imports.tsv) --
extern uint32_t WaitForSingleObject(void *handle, uint32_t ms); // IAT 0x009431C0 KERNEL32!WaitForSingleObject
extern uint32_t ReleaseMutex(void *mutex);                      // IAT 0x00943180 KERNEL32!ReleaseMutex
extern uint32_t SetEvent(void *event);                          // IAT 0x00943140 KERNEL32!SetEvent
extern uint32_t import_009433AC(uint32_t arg);                  // IAT 0x009433AC (role not established)
extern void free(void *p);                                      // IAT 0x00943480 MSVCR100!free
extern uint32_t *sprintf(char *buf, const char *format, ...);   // IAT 0x009434CC MSVCR100!sprintf
extern void memcpy(void *dst, const void *src, uint32_t size);  // IAT 0x00943464 MSVCR100!memcpy
extern void guest_memcpy(void *dst, const void *src, uint32_t size); // 0x00421770 (lift name)
extern void memset(void *dst, int value, uint32_t size);        // 0x008C6F7E guest memset
extern void __writefsdword(uint32_t offset, uint32_t value);    // fs:[offset] write
extern void __security_check_cookie(uint32_t cookie);           // 0x008C68A1 /GS check (elided)
extern int32_t g_liveBlockCount;      // 0x00EAF02C live guest block counter
extern uint32_t g_securityCookie;     // 0x00A57ABC /GS cookie
extern AuthManagerStub *g_authManager; // 0x00EC2A28 auth manager singleton
extern AuthScene *g_sceneManager;     // 0x00EAEE5C scene/network manager
extern AuthSession *g_authSession;    // 0x00EC2A0C active auth session
extern uint32_t g_authRecords;        // 0x00EAEEA4 auth record table base
extern float g_authScale;             // 0x00A178C0 double 1.0 image used as float scale
// MSVC10 32-bit std::string image (0x1C bytes): 16-byte small buffer / pointer
// union, size at +0x10, capacity at +0x14.
struct MsvcString {
    union {
        char small_00[0x10]; // +0x00
        char *buffer_00;     // +0x00 heap pointer when capacity >= 0x10
    };
    uint32_t size_10;        // +0x10
    uint32_t capacity_14;    // +0x14
    const char *c_str() const { return capacity_14 >= 0x10 ? buffer_00 : small_00; }
};
inline void init_string(MsvcString *s) { s->size_10 = 0; s->capacity_14 = 0x0F; s->small_00[0] = 0; }
inline void reset_string(MsvcString *s) { s->size_10 = 0; s->capacity_14 = 0x0F; s->small_00[0] = 0; }
inline uint32_t string_length(const char *s) { uint32_t n = 0; while (s[n]) ++n; return n; }
// ===========================================================================
// 007602F0 - allnet auth update (SEH)
// ===========================================================================
// Frame object (ECX on entry, later spilled): a request/state record.
struct AuthUpdate {
    uint8_t pad_00[0x28]; // +0x00
    uint32_t handle_28;   // +0x28 object whose +0xF0/+0xF1 flags are set
    uint16_t state_2C;    // +0x2C state word
    uint8_t flag_2D;      // +0x2D second state byte
    uint8_t pad_2E[0x6];  // +0x2E
    uint32_t field_34;    // +0x34
};
struct AuthManagerStub {
    uint8_t pad_00[0x09];  // +0x00
    uint8_t flag_09;      // +0x09 gate checked at 0x760404
    uint8_t pad_0A[0x2];   // +0x0A
    uint32_t field_0C;     // +0x0C sub-object (its +0x20 is the device)
};
struct AuthManager {
    uint8_t pad_00[0x09];  // +0x00
    uint8_t flag_09;      // +0x09
    uint8_t pad_0A[0x2];   // +0x0A
    uint32_t field_0C;     // +0x0C
};
struct AuthDevice {
    uint8_t pad_00[0x1C]; // +0x00
    uint32_t field_1C;    // +0x1C sampled around the mutex
    uint8_t pad_20[0xA4]; // +0x20
    uint32_t mutex_C4;    // +0xC4 mutex handle
};
struct AuthScene {
    uint8_t pad_00[0x9C];  // +0x00
    uint32_t field_9C;     // +0x9C
    uint8_t pad_A0[0x38];   // +0xA0
    uint32_t field_D4;     // +0xD4
    uint32_t field_D8;     // +0xD8
    uint8_t pad_DC[0x8];    // +0xDC
    uint32_t field_E4;     // +0xE4
    uint32_t field_100;    // +0x100
    uint32_t field_104;    // +0x104
    uint32_t field_108;    // +0x108
    uint8_t pad_10C[0x45C]; // +0x10C
    uint32_t base_568;     // +0x568 first 0xA8-byte entry
    uint32_t count_568;    // +0x568 aliased first dword of the entry array
    uint32_t count_56C;    // +0x56C end cursor
    uint8_t pad_570[0x28];  // +0x570
    uint32_t field_598;    // +0x598
    uint32_t field_59C;    // +0x59C
    uint8_t pad_5A0[0x214C]; // +0x5A0
    uint32_t field_26EC;   // +0x26EC
};
struct AuthSession {
    uint8_t pad_00[0xF3C]; // +0x00
    uint8_t flag_F3C;      // +0xF3C
};
// One 0xA8-byte source entry of the request loop (0x76067A).
struct AuthEntry {
    MsvcString str_00;    // +0x00 text copied to request+0x20
    uint8_t pad_1C[0x28];   // +0x1C
    uint32_t field_44;     // +0x44
    uint32_t field_48;     // +0x48
    uint32_t field_4C;     // +0x4C
    uint32_t field_50;     // +0x50
    uint32_t field_54;     // +0x54
    uint32_t field_58;     // +0x58
    uint32_t field_5C;     // +0x5C
    uint32_t field_60;     // +0x60
    uint32_t field_64;     // +0x64
    uint32_t field_68;     // +0x68
    uint32_t field_6C;     // +0x6C
    uint8_t pad_70[0x0C];   // +0x70
    uint32_t field_7C;     // +0x7C
    int32_t int_80;       // +0x80 scaled by the float constant
    int32_t int_84;       // +0x84
    int32_t int_88;       // +0x88
    uint32_t field_8C;     // +0x8C
    uint32_t field_90;     // +0x90
};
// 0x9C-byte request image assembled at [esp+0x24]. Offsets are written
// individually by the original; access through at().
struct AuthRequest {
    uint32_t words[0x27];
};
inline uint32_t &at(AuthRequest &r, uint32_t off) { return r.words[off / 4]; }
inline float &atf(AuthRequest &r, uint32_t off) { return *(float *)&r.words[off / 4]; }
inline void request_reset(AuthRequest *r)
{
    for (int i = 0; i < 0x27; ++i)
        r->words[i] = 0;
}
extern uint8_t helper_clTestModeMenuEventCheck_00483E50();     // 0x00483E50
extern const char *msg_called_clallnetauthmanager_00462AF0();   // 0x00462AF0
extern void msg_invalid_string_position_004047D0(MsvcString *s, const char *text); // 0x004047D0
extern void std_string_assign(MsvcString *s, const char *text, uint32_t len); // 0x00404BA0
extern void *clHttpReq_CommonInfo__destroy(int size);           // 0x00738C90 (this in ECX)
extern uint8_t network__member_006FE050(AuthManagerStub *m, AuthRequest *req); // 0x006FE050
extern void clHttpReq_CloneBattleInfo__release_00705260(MsvcString *s); // 0x00705260
extern void race_setting_slots_reset_006731F0(AuthScene *s);    // 0x006731F0
extern void race_setting_record_init(AuthRequest *r);           // 0x00606A80
extern void get_field_0x4_00674B30(uint32_t a, uint32_t b, uint32_t c); // 0x00674B30
extern void CHandle__helper_006FD7F0(AuthManagerStub *m);       // 0x006FD7F0
extern void network__member_00464760(AuthSession *s);           // 0x00464760
extern void clonekart_log_write();                              // 0x006756A0
extern void alias_of_screen_label_append_00854E70(uint32_t a, uint32_t b, uint32_t c); // 0x00854E70
// ===========================================================================
// 007667F0 - All.Net auth request submit
// ===========================================================================
struct AuthObject {
    uint8_t pad_00[0xCFC]; // +0x00
    uint32_t mutex_CFC;    // +0xCFC mutex handle
    uint8_t pad_D00[0xC];   // +0xD00
    int32_t count_D0C;    // +0xD0C number of pending entries
    uint8_t pad_D10[0x2C];  // +0xD10
    uint8_t snapshot_D3C[0x420]; // +0xD3C 0x108-dword request snapshot
};
extern AuthObject *g_authObject;      // 0x00EC29F0
extern uint32_t g_amidInfo;           // 0x00EC2A04 AMID info handle
extern uint32_t helper_clHttpReq_AMIDInfo_006088C0(uint32_t ecxThis, uint32_t eaxArg); // 0x006088C0
extern void face_detect__reset_records_0042D320(void *record); // 0x0042D320
extern void std_vector_reserve_0061F910(void *beginSlot);       // 0x0061F910
extern void network__member_006FE210(AuthManagerStub *m, uint32_t env, MsvcString *a,
                                     MsvcString *b, uint32_t c, uint32_t d, uint32_t e,
                                     uint32_t f, uint32_t g, uint32_t *vector); // 0x006FE210
extern void log_printf_va(uint32_t format, uint32_t arg);        // 0x00830E90
// ===========================================================================
// 0071BB70 - network sync/update tick
// ===========================================================================
struct BitsetOwner {
    uint8_t pad_00[0x48];  // +0x00
    uint32_t *bits_48;     // +0x48 bit array
    uint32_t capacity_4C;  // +0x4C number of words
};
struct HashContainer {
    uint32_t *begin_00;    // +0x00
    uint32_t *end_04;      // +0x04
};
struct MapObject {
    uint8_t pad_00[0x64];   // +0x00
    uint32_t *array_64;    // +0x64 per-slot word array
    uint32_t field_6C;     // +0x6C array length
    uint8_t pad_70[0x50];   // +0x70
    uint32_t field_C0;     // +0xC0 hash container pointer
    uint8_t pad_C4[0x48];   // +0xC4
    uint8_t flag_10C;      // +0x10C gate at 0x737F50
};
struct SyncObject {
    uint32_t pad_00;      // +0x00
    uint32_t child_04;    // +0x04 child object
};
struct SyncInner {
    uint8_t pad_00[0x10];  // +0x00
    uint32_t mutex_10;     // +0x10 mutex handle
    uint8_t pad_14[0x14];   // +0x14
    uint32_t field_28;     // +0x28 slot value sampled under the mutex
    uint8_t pad_2C[0x124];  // +0x2C
    uint32_t field_150;    // +0x150 owning slot index
};
extern uint8_t g_pauseFlag_EAEED5;      // 0x00EAEED5
extern uint32_t g_EC2A14;              // 0x00EC2A14
extern uint32_t g_EC2A18;              // 0x00EC2A18
extern uint8_t g_syncFlag_EAEED4;       // 0x00EAEED4
extern int32_t g_syncCounter_EAEEDC;    // 0x00EAEEDC
extern uint32_t g_netSyncObject;       // 0x00EC3750
extern uint32_t g_syncRequest_EAEED8;   // 0x00EAEED8
extern uint32_t g_netObject;           // 0x00EC373C
extern struct GlobalEC29C8 *g_EC29C8; // 0x00EC29C8
extern uint32_t g_EC2A08;              // 0x00EC2A08
extern uint32_t g_slotOwnerIndex;      // 0x00A7AF18
extern int32_t g_timer_EAEF2C;         // 0x00EAEF2C
extern int32_t g_timer2_EAEF30;        // 0x00EAEF30
extern uint32_t g_EC2A3C;              // 0x00EC2A3C
extern uint32_t g_A7AF24;              // 0x00A7AF24
extern uint32_t g_A7AF1C;              // 0x00A7AF1C
extern uint8_t g_slotBytes_EAEEE0[4];   // 0x00EAEEE0
extern uint32_t g_slotTable_A7AEF8[4];  // 0x00A7AEF8
extern uint32_t g_AAAC64;              // 0x00AAAC64
extern int32_t g_EAEF34;               // 0x00EAEF34
extern uint32_t g_AAAC3C;              // 0x00AAAC3C
extern void boot_subsystem_004646C0();                    // 0x004646C0
extern void sharekmanager__0047ECD0(uint32_t obj);         // 0x0047ECD0
extern void asset_netconfig_csv_0071B300();                // 0x0071B300
extern void clNBGPGNRequestRoom__vtable_init_00717C40(uint32_t obj); // 0x00717C40
extern void alias_of_clNBGPGNRequestRoom__vtable_init_00717F80_0071D560(); // 0x0071D560
extern uint8_t clNBGPGNAppInfo__vtable_init_0071B520(uint32_t self, uint32_t arg); // 0x0071B520
extern uint8_t num_put__helper_00604AF0();                 // 0x00604AF0
extern uint8_t alias_of_clNBGPAttractSync__helper_00717B40_0071CFA0(uint32_t owner); // 0x0071CFA0
extern uint8_t get_field_0x4_007181C0(uint32_t self, uint32_t owner, uint32_t index); // 0x007181C0
extern uint8_t Coroutine__member_00716D60(uint32_t obj);   // 0x00716D60
extern void network_destroy_0071DFA0();                    // 0x0071DFA0
extern void clNetwork__create_00716B50(uint32_t a, uint32_t b); // 0x00716B50
extern uint32_t clNBGameNet__mutex_transaction();          // 0x0071D760
extern uint8_t uses_crt_00720340();                        // 0x00720340
extern void msg_192_168_112_254_0071C0D0();                // 0x0071C0D0
extern void error_queue_emit(uint32_t value);              // 0x006095C0
// ===========================================================================
// 00737D80 - map-object update
// ===========================================================================
struct MapObjList {
    uint32_t *begin_00;   // +0x00
    uint32_t *end_04;     // +0x04
};
struct MapEntry {
    uint32_t pad_00;      // +0x00
    uint32_t *owner_04;   // +0x04
    uint8_t pad_08[0x40];  // +0x08
    uint32_t bitsBase_48;  // +0x48
    uint32_t capacity_4C;  // +0x4C
};
struct MapObj {
    uint8_t pad_00[0x64];  // +0x00
    uint32_t *array_64;   // +0x64
    uint32_t count_6C;    // +0x6C
    uint8_t pad_70[0x50];  // +0x70
    HashContainer *list_C0; // +0xC0
    uint8_t pad_C4[0x48];  // +0xC4
    uint8_t flag_10C;     // +0x10C
};
extern void bitset_scan_and_apply(MapObj *obj, HashContainer *container); // defined in chunk4d_network_a.cpp
// ===========================================================================
// 00737D80 / 00758E00 - map object and scene state
// ===========================================================================
struct MapSlot {
    uint32_t object_00;   // +0x00
    uint32_t object_04;   // +0x04
    uint32_t object_08;   // +0x08
    uint8_t pad_0C[0xD];   // +0x0C
    uint8_t flag_19;      // +0x19
};
struct SceneNode {
    uint8_t pad_00[0x28];  // +0x00
    uint32_t field_28;     // +0x28
    uint32_t field_2C;     // +0x2C
    uint8_t state_30;     // +0x30
    uint8_t pad_31[3];     // +0x31
    uint32_t field_34;     // +0x34
    uint8_t pad_38[4];     // +0x38
    uint32_t field_3C;     // +0x3C
};
struct TraceEntry {
    uint32_t field_00;    // +0x00
    uint32_t field_04;    // +0x04
    uint32_t field_08;    // +0x08
    uint8_t text_0C[0x100]; // +0x0C
    uint32_t field_10C;   // +0x10C
    uint32_t field_110;   // +0x110
    uint32_t field_114;   // +0x114
    uint32_t field_118;   // +0x118
};
struct AuthScene08 {
    uint32_t field_00;    // +0x00
    uint32_t field_04;    // +0x04
    uint8_t pad_08[8];     // +0x08
    uint32_t field_10;    // +0x10
    uint8_t pad_14[0x151]; // +0x14
    uint8_t byte_165;     // +0x165
    uint8_t pad_166[0x2A]; // +0x166
    uint32_t field_190;   // +0x190
    uint8_t pad_194[0x11A70]; // +0x194
    uint32_t count_11C04; // +0x11C04
    TraceEntry entries_11C08[0x100]; // +0x11C08
};
struct Global6C {
    uint8_t pad_00[0x14];  // +0x00
    uint32_t field_14;    // +0x14
    uint8_t pad_18[0x53];  // +0x18
    uint8_t byte_6B;      // +0x6B
};
struct Global70 {
    uint8_t pad_00[0x1C];  // +0x00
    uint32_t entries_1C[5 * 5]; // +0x1C five 0x14-byte sound entries
    uint8_t pad_80a[0x80 - 0x80]; // +0x80
    uint32_t field_80;    // +0x80 active sound state id
    uint8_t pad_84[0x4];   // +0x84
    uint32_t field_88;    // +0x88 handle
    uint32_t field_8C;    // +0x8C
    uint32_t field_90;    // +0x90
    uint8_t pad_94[0x1C];  // +0x94
    uint32_t field_B0;    // +0xB0 second sound object
};
struct CounterPair {
    uint32_t pad_00;      // +0x00
    uint32_t field_04;    // +0x04
    uint32_t field_08;    // +0x08
};
extern uint32_t g_EAEE90;             // 0x00EAEE90
extern uint32_t g_EC2A34;             // 0x00EC2A34
extern Global6C *g_EAEE6C;            // 0x00EAEE6C
extern Global70 *g_EAEE70;            // 0x00EAEE70
extern uint32_t g_EC3734;             // 0x00EC3734
extern uint32_t g_EC3738;             // 0x00EC3738
extern uint8_t g_EAD0D1;              // 0x00EAD0D1
extern uint32_t g_EAF4A4;             // 0x00EAF4A4
extern CounterPair *g_EC29C0;         // 0x00EC29C0
extern uint32_t g_stateTable_A621D8[]; // 0x00A621D8
extern uint32_t g_slotNameTable[];    // 0x00A7A3D8
extern float g_colorA_0[4];           // 0x00A9F304
extern float g_colorB_0[4];           // 0x00A9F374
extern void clMapObj_Dossun__update(MapObj *self, float value, uint32_t one); // 0x0072EBA0
extern void map_object_event_dispatch(MapObj *self); // 0x0072F9D0
extern void clMapObj__state_dispatch(MapObj *self);  // 0x0072F870
extern void clVfxManager__update_world_matrices(uint32_t obj); // 0x005E3AE0
extern uint32_t CHandle__vtable_init_0076A420(uint32_t handle, uint32_t a, uint32_t b); // 0x0076A420
extern void nuobjectwrapper__004B6600(uint32_t handle); // 0x004B6600
extern uint8_t nus3_sound_object_004B7D70();          // 0x004B7D70
extern void clCarActDamageSlip__state_check(uint32_t handle, uint32_t arg); // 0x0076A540
extern void CHandle__vtable_init_004B75D0(uint32_t a, uint32_t b); // 0x004B75D0
extern void notify_state_begin(uint32_t obj);          // 0x007B5690
extern void notify_state_end(uint32_t obj);            // 0x007B56C0
extern uint32_t scene_transition_seconds();            // 0x007B65C0
extern void menu_draw_helper_007D5970();               // 0x007D5970
extern void state_id_restore_007D5930();               // 0x007D5930
extern int32_t clScene__elapsed_frames();              // 0x007FB820
extern void clWholeScene__member_007FC220();           // 0x007FC220
extern void msg_popup_atrco_window_swtex_007FFCE0();   // 0x007FFCE0
extern void scene_transition_flag_set();               // 0x007FC470
extern void anim_tick_advance_00786F30(uint32_t obj, uint32_t a, uint32_t b); // 0x00786F30
extern void crt_vsprintf_s_256_00607A30(char *dst, const char *fmt, ...); // 0x00607A30
extern void screen_label_append(uint32_t self, uint32_t x, uint32_t y, const char *text, ...); // 0x00849910
extern void single_call_ios_base_vtable_init_0_00758920(MsvcString *out, uint32_t arg); // 0x00758920
extern void get_field_0x190_005F9C70(uint32_t self, uint32_t value); // 0x005F9C70
extern void get_field_0x190_005F9CC0(uint32_t a, uint32_t b); // 0x005F9CC0
// ===========================================================================
// 00792DB0 - sync record fill and message emission
// ===========================================================================
struct SyncMsg {
    uint8_t pad_00[0x08];  // +0x00
    uint8_t byte_08;      // +0x08
    uint8_t pad_09[0x5B];  // +0x09
    uint32_t field_64;    // +0x64 message object pointer
    uint8_t pad_68[0x28];  // +0x68
    uint32_t field_90;    // +0x90 message group selector
    uint32_t field_98;    // +0x98 table index
    uint32_t field_9C;    // +0x9C state value
    uint8_t pad_A0[0x28];  // +0xA0
    uint32_t field_C8;    // +0xC8
    uint8_t byte_CC;      // +0xCC
    uint16_t word_CD;     // +0xCD
};
extern uint32_t g_syncTable_98FDE0[]; // 0x0098FDE0 12-byte sync entries
extern uint32_t g_syncTable_98FE20[]; // 0x0098FE20 12-byte sync entries
// ===========================================================================
// 007BDD30 - sequence state dispatcher
// ===========================================================================
struct SequenceState {
    uint8_t pad_00[0x14];  // +0x00
    uint32_t field_14;    // +0x14
    uint8_t pad_18[0x24];  // +0x18
    uint32_t mode_3C;    // +0x3C current sequence mode
    uint8_t pad_40[0x20];  // +0x40
    uint8_t flag_60;     // +0x60
    uint8_t pad_61[0x63];  // +0x61
    uint8_t flag_C4;     // +0xC4
};
struct GlobalEC29C8 {
    uint8_t pad_00[0x03]; // +0x00
    uint8_t byte_03;     // +0x03
    uint8_t pad_04[0x31]; // +0x04
    uint8_t byte_35;     // +0x35
};
extern SequenceState *g_EAEE58;       // 0x00EAEE58
extern uint8_t g_EB90A9;              // 0x00EB90A9
extern uint32_t g_EB8F98;             // 0x00EB8F98
extern uint8_t g_EB90A8;              // 0x00EB90A8
extern uint32_t g_EB8F9C;             // 0x00EB8F9C
extern uint32_t g_EB8FDC;             // 0x00EB8FDC
extern uint32_t g_EB8FBC;             // 0x00EB8FBC
extern uint32_t g_EAF498;             // 0x00EAF498
extern uint32_t g_EB8FA8;             // 0x00EB8FA8
extern uint32_t g_EB8F88;             // 0x00EB8F88
extern uint8_t g_EAD0D0;              // 0x00EAD0D0
extern uint32_t g_EB8F8C;             // 0x00EB8F8C
extern uint32_t g_EAEEC4;             // 0x00EAEEC4
extern uint32_t g_EAEEB8;             // 0x00EAEEB8
extern uint32_t g_EB8FCC;             // 0x00EB8FCC
extern uint32_t g_soundTable_A61FD8[]; // 0x00A61FD8 8-byte sound entries
struct RaceSoundState { uint32_t id_00; // +0x00 selector object (only its address is used)
};
extern void nus3_sound_object__update(uint32_t *entry, uint32_t value); // 0x008F0EE0
extern uint8_t nus3_request_validate_008F0B00();      // 0x008F0B00
extern void nus3_sound_play_volume_004B7C40(uint32_t obj, uint32_t index, float volume); // 0x004B7C40
extern void clCarSoundManager__update(uint32_t a, uint32_t b); // 0x008EFBE0
extern void nus3_sound_command_volu_008F0CD0(uint32_t *entry, uint32_t value, float f); // 0x008F0CD0
extern void clGameDemoTask_C02__update(uint32_t obj, uint32_t a, uint32_t b); // 0x004B7AC0
extern uint8_t g_stateDispatchBytes_7BE3F0[0x41]; // 0x007BE3F0
extern uint32_t g_authSelectors_996908[]; // 0x00996908
extern uint32_t g_stateDispatchTable_7BE364[];    // 0x007BE364
extern uint32_t network_sync_state_query();           // 0x0071D870
extern uint32_t helper_clCharacterSelectScene_007BDD10(); // 0x007BDD10
extern int32_t race_mode_router_007BE440();           // 0x007BE440
extern uint8_t helper_clSequenceRace_007BE4F0();      // 0x007BE4F0
extern uint8_t helper_clSequenceRace_007BE580();      // 0x007BE580
extern uint8_t helper_clSequenceRace_007BE5C0();      // 0x007BE5C0
extern uint8_t continue_available_007BEAB0();         // 0x007BEAB0
extern uint8_t race_flag_gate_007BF6F0();             // 0x007BF6F0
extern uint8_t network__helper_007EA020();            // 0x007EA020
extern uint8_t amcus_instances_ready_00802B60();      // 0x00802B60
extern uint8_t amcus_update_gate_00802B80();          // 0x00802B80
extern uint32_t single_call_008F1B90_0084E0B0(uint32_t size); // 0x0084E0B0
extern uint8_t get_field_0046C330(AuthScene *obj);      // 0x0046C330
extern void nus3_sound_object_004B7D00(uint32_t value, uint32_t time); // 0x004B7D00
extern void race_flow_update_006F6CE0(uint32_t obj, uint32_t value); // 0x006F6CE0
extern void helper_clContinueScene_0074AE40();        // 0x0074AE40
extern uint8_t alias_of_net_state_active_3_8_0071DAD0(); // 0x0071DAD0
// ===========================================================================
// 0080DCB0 - HUD numeric text list
// ===========================================================================
struct HudList {
    uint8_t pad_00[0x94]; // +0x00
    uint32_t count_94;   // +0x94
    uint8_t pad_98[0x8];  // +0x98
    uint32_t base_A0;    // +0xA0 pointer to the descriptor
};
struct HudOwner {
    uint8_t pad_00[0x70]; // +0x00
    uint32_t array_70;   // +0x70
};
struct HudText {
    uint8_t pad_00[0x4];  // +0x00
    uint32_t field_04;   // +0x04
    uint32_t field_08;   // +0x08
    uint32_t field_10;   // +0x10
    uint8_t pad_14[0x1C]; // +0x14
    int32_t array_30[2]; // +0x30
    uint8_t pad_38[0x34]; // +0x38
    int32_t field_6C[2]; // +0x6C
    uint32_t field_70;   // +0x70
    uint8_t pad_74[0x4];  // +0x74
    int32_t array_78[3]; // +0x78
    int32_t array_84[3]; // +0x84
    uint8_t byte_90;     // +0x90
    uint8_t pad_91[0x3];  // +0x91
    float float_94;      // +0x94
    float float_98;      // +0x98
    float float_9C;      // +0x9C
    uint32_t colorWord;  // +0xA0 colour selected by the x87 compare
};
struct HudCursorOwner {
    uint8_t pad_00[0x10]; // +0x00
    uint32_t field_10;   // +0x10
};
extern HudOwner *g_HudOwner;         // 0x00EAD0C8
extern HudCursorOwner *g_HudCursorOwner; // 0x00EC29F4
extern uint32_t g_spriteTable_A5CA10[]; // 0x00A5CA10
extern uint32_t g_spriteTable_A5CA70[]; // 0x00A5CA70
extern void Sprite__vtable_init_004B9240(uint32_t self, ...); // 0x004B9240
extern void font_text_subsystem_004B9110(uint32_t obj, ...);  // 0x004B9110
extern uint8_t testmode_menu_repeat_next_008073B0(uint32_t self); // 0x008073B0
// ===========================================================================
// 00882950 - curve evaluator (x87)
// ===========================================================================
struct CurveObject {
    uint8_t pad_00[0x4];  // +0x00
    float field_04;      // +0x04
    float field_08;      // +0x08
    float field_0C;      // +0x0C
    uint8_t pad_10[0x4];  // +0x10
    float field_14;      // +0x14
};
extern float g_curveValue_EAFF4C;      // 0x00EAFF4C
extern float g_curveScale_EAFF54;      // 0x00EAFF54
extern double g_curveRate_A17740;      // 0x00A17740
extern void mem_copy_0064B550(uint32_t *dst, ...);           // 0x0064B550
extern float curve_table_lerp_00882B70(uint32_t obj, float a, float b); // 0x00882B70
extern float thunk_cisqrt_008F1C06(float value);             // 0x008F1C06
extern float network__helper_00882C20(uint32_t self, float a, float b, uint32_t *block); // 0x00882C20
// ===========================================================================
// 0089AF70 - relocated-record pointer fixup
// ===========================================================================
extern void helper_clSkinMeshTest_0089A690(uint32_t *field); // 0x0089A690
extern uint32_t clSkinMeshTest__task_schedule(uint32_t a, uint32_t b, uint32_t c); // 0x0089C2C0
struct RelocRecord {
    uint32_t field_04;    // +0x04
    uint32_t field_14;    // +0x14
    uint32_t field_18;    // +0x18
    uint32_t field_58;    // +0x58
    uint32_t field_6C;    // +0x6C
    uint32_t field_AC;    // +0xAC
    uint32_t field_B8;    // +0xB8
    uint32_t field_BC;    // +0xBC
    uint32_t field_12C;   // +0x12C
    uint32_t field_154;   // +0x154
    uint32_t field_1A0;   // +0x1A0
    uint32_t field_1C8;   // +0x1C8
    uint32_t field_218;   // +0x218
    uint32_t field_240;   // +0x240
    uint32_t field_294;   // +0x294
    uint32_t field_2C0;   // +0x2C0
    uint32_t field_2EC;   // +0x2EC
    uint32_t field_318;   // +0x318
    uint32_t field_330;   // +0x330
    uint32_t field_350;   // +0x350
    uint32_t field_354;   // +0x354
    uint32_t field_370;   // +0x370
    uint32_t field_374;   // +0x374
    uint32_t field_3A4;   // +0x3A4
    uint32_t field_3A8;   // +0x3A8
    uint32_t field_3AC;   // +0x3AC
    uint32_t field_3DC;   // +0x3DC
    uint32_t field_408;   // +0x408
    uint32_t field_4A0;   // +0x4A0
    uint32_t field_4A4;   // +0x4A4
};
// ===========================================================================
// 008ABA00 / 008ABDE6 - shared-frame record table builder
// ===========================================================================
struct NetworkBuildRecord {
    uint8_t byte_00;     // +0x00
    uint8_t byte_01;     // +0x01
    uint8_t byte_02;     // +0x02
    uint8_t pad_03[0x66]; // +0x03
    uint8_t byte_69;     // +0x69
    uint8_t byte_6A;     // +0x6A
    uint8_t byte_6B;     // +0x6B
    uint8_t byte_6C;     // +0x6C
    uint8_t byte_6D;     // +0x6D
    uint8_t byte_6E;     // +0x6E
    uint8_t byte_6F;     // +0x6F
    uint8_t byte_70;     // +0x70
    uint8_t byte_71;     // +0x71
    uint8_t byte_72;     // +0x72
    uint8_t byte_73;     // +0x73
    uint8_t byte_74;     // +0x74
    uint8_t byte_75;     // +0x75
    uint8_t byte_76;     // +0x76
    uint8_t byte_77;     // +0x77
    uint8_t byte_78;     // +0x78
    uint8_t byte_79;     // +0x79
    uint8_t byte_7A;     // +0x7A
    uint8_t byte_7B;     // +0x7B
    uint8_t byte_7C;     // +0x7C
    uint8_t pad_7D[0x17]; // +0x7D
    uint8_t byte_94;     // +0x94
    uint8_t byte_95;     // +0x95
    uint8_t pad_96[0x1DA]; // +0x96
    uint32_t field_270;  // +0x270
    uint32_t field_274;  // +0x274
    uint32_t field_278;  // +0x278
    uint32_t field_27C;  // +0x27C
    uint32_t field_280;  // +0x280
    uint32_t field_284;  // +0x284
    uint32_t field_288;  // +0x288
    uint16_t field_28C;  // +0x28C
    uint32_t field_28E;  // +0x28E
    uint32_t field_292;  // +0x292
    uint32_t field_296;  // +0x296
    uint32_t field_29A;  // +0x29A
};
// Caller frame of the shared loop, based at EBP-0x54; the comment keeps the
// EBP-relative address the lift uses.
struct BuildFrame {
    uint32_t slot_54; // ebp-0x54
    uint32_t slot_50; // ebp-0x50
    uint32_t slot_4C; // ebp-0x4C
    uint32_t slot_48; // ebp-0x48
    uint32_t slot_44; // ebp-0x44
    uint32_t slot_40; // ebp-0x40
    uint32_t slot_3C; // ebp-0x3C
    uint32_t slot_38; // ebp-0x38
    uint32_t slot_34; // ebp-0x34
    uint32_t slot_30; // ebp-0x30
    uint32_t slot_2C; // ebp-0x2C
    uint32_t slot_28; // ebp-0x28
    uint32_t slot_24; // ebp-0x24 scratch count
    uint32_t slot_20; // ebp-0x20 record index
    uint32_t slot_1C; // ebp-0x1C
    uint32_t slot_18; // ebp-0x18 table base
    uint32_t slot_14; // ebp-0x14 accumulator
    uint32_t slot_10; // ebp-0x10 table base
    uint32_t slot_0C; // ebp-0x0C accumulator
    uint32_t slot_08; // ebp-0x08 table base
    uint32_t slot_04; // ebp-0x04 table base
};
extern uint32_t g_eventHandle;        // 0x00EC2494
extern uint32_t g_mutexHandle;        // 0x00EC249C
extern uint32_t import_00943470(uint32_t dst, uint32_t src, uint32_t len); // IAT 0x00943470
// ===========================================================================
// 008D4A40 - RIFF-style chunk parser
// ===========================================================================
struct SwavContext {
    uint32_t field_00;   // +0x00
    uint32_t field_04;   // +0x04
    uint32_t field_08;   // +0x08 data chunk offset
    uint32_t field_0C;   // +0x0C
    uint32_t field_10;   // +0x10
    uint32_t field_14;   // +0x14 channel count
    uint32_t field_18;   // +0x18 sample rate
    uint32_t field_1C;   // +0x1C
    uint32_t field_20;   // +0x20
    uint32_t field_24;   // +0x24 loop length
    uint8_t pad_28[0x4];  // +0x28
    uint32_t field_2C;   // +0x2C loop start
    uint32_t field_30;   // +0x30 loop end
    uint8_t pad_34[0x2C]; // +0x34
    uint32_t field_60;   // +0x60
    uint32_t field_64;   // +0x64
    uint8_t pad_68[0x8];  // +0x68
    uint8_t byte_70;     // +0x70
    uint8_t pad_71[0x0];  // +0x71
    uint16_t word_71;    // +0x71
    uint8_t pad_73[0x0];  // +0x73
    uint8_t byte_73;     // +0x73
};
inline uint32_t bswap32(uint32_t v)
{
    return ((v & 0xFFu) << 24) | ((v & 0xFF00u) << 8) |
           ((v >> 8) & 0xFF00u) | (v >> 24);
}
extern uint32_t network__helper_008CC120(uint8_t *chunk, uint32_t *outA,
                                         uint32_t *outB, uint32_t arg); // 0x008CC120
// ===========================================================================
// 008EA110 - voice-list builder
// ===========================================================================
struct VoiceState {
    uint8_t pad_00[0x30]; // +0x00
    uint32_t field_30;   // +0x30 source list
    uint8_t pad_34[0x1];  // +0x34
    uint8_t byte_35;    // +0x35 clamp gate
    uint32_t field_38;  // +0x38
    uint32_t field_3C;  // +0x3C pair count
    uint32_t field_40;  // +0x40 second count
    uint32_t field_44;  // +0x44
    uint32_t field_48;  // +0x48
    uint32_t pairTable; // +0x4C first pair key (pairs are 8 bytes)
    uint32_t field_50;  // +0x50 first pair float
    uint8_t pad_54[0x40]; // +0x54
    uint32_t field_94;  // +0x94
    uint32_t field_98;  // +0x98
    uint32_t field_9C;  // +0x9C
    uint32_t field_A0;  // +0xA0
    uint8_t pad_A4[0x42]; // +0xA4
    uint8_t byte_E6;    // +0xE6 gate of the compaction
    uint8_t pad_E7[0xD]; // +0xE7
    uint32_t field_F4;  // +0xF4
};
extern uint32_t g_EAFA7C;             // 0x00EAFA7C
extern float g_voiceEpsilon_A17850;   // 0x00A17850
extern float g_voiceLimits_A17964[7]; // 0x00A17964
extern float g_voiceOther_996E80;     // 0x00996E80
extern float g_voiceOther_99239C;     // 0x0099239C
extern float (*g_voiceKeyFunction)(float, float); // 0x00A58AC0
// ===========================================================================
// 008EC1E0 - event object update
// ===========================================================================
struct EventObject {
    uint8_t pad_00[0x30]; // +0x00
    uint32_t field_30;   // +0x30 source list
    uint8_t pad_34[0x1];  // +0x34
    uint8_t byte_35;    // +0x35
    uint8_t byte_36;    // +0x36
    uint8_t pad_37[0x35]; // +0x37
    uint8_t byte_6C;    // +0x6C
    uint8_t byte_6D;    // +0x6D
    uint8_t pad_6E[0x2];  // +0x6E
    uint32_t field_70;   // +0x70 8-byte records
    uint32_t *field_74;  // +0x74 slot object array
    uint8_t pad_78[0x8];  // +0x78
    float float_80;     // +0x80
    float float_84;     // +0x84
    float float_88;     // +0x88
    uint8_t byte_8C;    // +0x8C
};
struct SlotInfo {
    float value_00;      // +0x00
    float value_04;      // +0x04
    float value_08;      // +0x08
    uint8_t flag_0C;      // +0x0C
    uint8_t pad_0D[3];    // +0x0D
};
struct SourceList {
    uint8_t pad_00[0xC];  // +0x00
    uint32_t count_0C;   // +0x0C
    uint32_t count_10;   // +0x10
    uint32_t count_14;   // +0x14
    uint32_t array_18;   // +0x18
};
struct OuterEntry {
    uint32_t field_04;   // +0x04
    uint32_t field_08;   // +0x08
    uint32_t field_0C;   // +0x0C
    uint32_t count_10;   // +0x10
    uint32_t array_14;   // +0x14
};
struct InnerItem {
    uint32_t value_00;   // +0x00
    uint32_t type_04;    // +0x04
    uint32_t id_08;      // +0x08
};
struct SlotObject {
    uint8_t pad_00[0x1C]; // +0x00
    uint32_t refcount_1C; // +0x1C
};
extern uint32_t g_EAFAB0;            // 0x00EAFAB0
extern uint32_t audio_registry_find_008ECEA0(uint32_t type); // 0x008ECEA0
extern void Font__helper_008EDD50(uint32_t *slot);            // 0x008EDD50
// ===========================================================================
// 008DF040 - mixer/animation update
// ===========================================================================
struct MixerSub {
    uint32_t field_44;   // +0x44
    uint32_t field_48;   // +0x48
    uint32_t count_4C;   // +0x4C
    uint32_t field_50;   // +0x50
    uint8_t pad_54[0x18]; // +0x54
    float float_6C;     // +0x6C
    uint8_t pad_70[0x40]; // +0x70
    float float_B0;     // +0xB0
    uint32_t field_B4;   // +0xB4
};
struct MixerObject {
    uint32_t field_00;   // +0x00 vtable object
    uint8_t pad_04[0x2C]; // +0x04
    MixerSub *field_30;  // +0x30
    uint32_t field_34;   // +0x34
    uint8_t pad_38[0x12]; // +0x38
    uint8_t byte_4A;    // +0x4A
    uint8_t pad_4B[0x3];  // +0x4B
    uint8_t byte_4E;    // +0x4E
    uint8_t pad_4F[0xD];  // +0x4F
    float float_5C;     // +0x5C
    float float_60;     // +0x60
    float float_64;     // +0x64
    uint32_t field_68;   // +0x68
    float float_6C;     // +0x6C
    uint8_t pad_70[0x4];  // +0x70
    uint32_t field_74;   // +0x74
    uint32_t field_78;   // +0x78
    uint8_t pad_7C[0x8];  // +0x7C
    uint32_t field_84;   // +0x84
    uint8_t pad_88[0xD8]; // +0x88
    uint32_t field_160;  // +0x160
};
struct MixerGlobal {
    uint8_t pad_00[0x14]; // +0x00
    uint32_t field_14;   // +0x14
};
extern float g_mixConst_EC22E4;      // 0x00EC22E4
extern float g_mixConst_EC22E8;      // 0x00EC22E8
extern float g_mixConst_EC22EC;      // 0x00EC22EC
extern float g_mixConst_A176EC;      // 0x00A176EC
extern float g_mixConst_A17DD4;      // 0x00A17DD4
extern float g_mixConst_A17724;      // 0x00A17724
extern float g_mixConst_A17720;      // 0x00A17720
extern float g_sseConst_94679C;      // 0x0094679C
extern MixerGlobal *g_global_EABAF8; // 0x00EABAF8
extern void network__helper_008AF120();                    // 0x008AF120
extern uint32_t serial_queue_write_008AFE60(uint8_t *src, uint8_t *dst, uint32_t length); // 0x008AFE60
extern uint32_t network__member_008B05F0(uint8_t *self, uint8_t *dst); // 0x008B05F0
extern void jvs_frame_builder();                           // 0x008AF960
// ===========================================================================
// 008A7A70 - SystemImpl update
// ===========================================================================
struct SystemImpl {
    uint8_t pad_00[0x1F0]; // +0x00
    uint32_t field_1F0;  // +0x1F0
    uint32_t field_1F4;  // +0x1F4
    uint8_t field_1F5;   // +0x1F5
    uint8_t pad_1F6[0x2]; // +0x1F6
    uint32_t field_1F8;  // +0x1F8
    uint8_t pad_1FC[0xB8]; // +0x1FC
    uint32_t field_2B4;  // +0x2B4
    uint32_t field_2B8;  // +0x2B8
    uint32_t field_2BC;  // +0x2BC
    uint32_t field_2C0;  // +0x2C0
    uint32_t field_2C4;  // +0x2C4
    uint32_t field_2C8;  // +0x2C8
};
extern uint32_t g_global_EC337C;      // 0x00EC337C message owner
extern void network__helper_008A87B0(); // 0x008A87B0
// ===========================================================================
// 0083FD10 - main window/device update
// ===========================================================================
struct SystemGlobal {
    uint8_t pad_00[0x298]; // +0x00
    double field_298;   // +0x298
    double field_2A0;   // +0x2A0
    float field_2A8;    // +0x2A8
    uint8_t pad_2AC[0x14]; // +0x2AC
    uint32_t field_2C0;  // +0x2C0
    uint8_t pad_2C4[0x3A]; // +0x2C4
    uint8_t byte_2FE;   // +0x2FE
    uint8_t pad_2FF[0x19]; // +0x2FF
    uint8_t byte_318;   // +0x318
    uint8_t pad_319[0x3]; // +0x319
    uint32_t field_31C;  // +0x31C
    uint8_t byte_320;   // +0x320
    uint8_t pad_321[0x3]; // +0x321
    uint8_t byte_324;   // +0x324
    uint8_t pad_325[0x37]; // +0x325
    uint32_t field_35C;  // +0x35C
    uint8_t pad_360[0x5]; // +0x360
    uint8_t byte_365;   // +0x365
    uint8_t pad_366[0xA]; // +0x366
    uint32_t field_370;  // +0x370
};
extern uint8_t g_A5C33F;             // 0x00A5C33F guard flag
extern uint32_t g_EABAAC;            // 0x00EABAAC critical section
extern uint32_t g_EC50F8;            // 0x00EC50F8 qpc init word
extern uint32_t lazy_singleton_getter();               // 0x0083AFA0
extern uint8_t alias_of_lazy_singleton_getter_0083B0A0(); // 0x0083B0A0
extern float alias_of_lazy_singleton_getter_0083B2D0();  // 0x0083B2D0
extern uint8_t alias_of_lazy_singleton_getter_0083B3F0(); // 0x0083B3F0
extern void get_field_0x8_008462B0(uint32_t *out);      // 0x008462B0
extern void window_resize(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e); // 0x0083DF20
extern uint8_t get_field_0x318_0083A050(uint32_t self); // 0x0083A050
extern uint8_t get_field_pair_0x34_0x40();             // 0x0083B430
extern uint32_t d3d9_interface_get();                  // 0x0083B490
extern uint32_t get_field_0x8_00838E30(uint32_t self); // 0x00838E30
extern void set_field_0x324_0083A090(uint32_t self, uint32_t value); // 0x0083A090
extern void qpc_frequency_0086FAE0();                  // 0x0086FAE0
extern void qpc_elapsed_seconds_0086FB90(void *a, void *b, void *c); // 0x0086FB90
extern void frame_timer_update_00845D00();             // 0x00845D00
extern void window_callback_list_update_00844280();   // 0x00844280
extern uint32_t get_field_0x3B8(uint32_t self);        // 0x0083ABD0
extern uint32_t get_field_0x394_0083AA10(uint32_t self); // 0x0083AA10
extern uint32_t get_field_0x3DC(uint32_t self);        // 0x0083ACD0
extern uint32_t get_field_0x35C(uint32_t self);        // 0x0083A790
extern void d3d10_window_message_dispatch();           // 0x00846580
extern uint32_t get_field_0x300(uint32_t self);        // 0x00839B50
extern uint32_t sprite_ui__helper_0083F9A0();          // 0x0083F9A0
extern void set_field_0x308_008443C0(uint32_t value);  // 0x008443C0
extern int32_t d3d10_present_swap();                   // 0x00844640
extern void effect__record_clear(uint32_t self);       // 0x008699D0
extern uint32_t get_addr_0x3F8(uint32_t self);         // 0x0083AE10
extern uint32_t get_addr_0x4F8(uint32_t self);         // 0x0083AE50
// ===========================================================================
// 008CA1E0 - 8x8 integer IDCT
// ===========================================================================
extern uint16_t g_idctTable_947328[]; // 0x00947328 row cosine A
extern uint16_t g_idctTable_947820[]; // 0x00947820 row cosine B
extern uint16_t g_idctTable_947278[]; // 0x00947278 output twiddles
    }
}
