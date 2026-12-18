// ---------------------------------------------------------------------------
// shape_common.h - shared vocabulary of this shape continuation batch.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Only the runtime facts used by more than one unit live here. Guest globals
// carry their VA in a comment; the self-check links names to addresses
// through that comment.
// ---------------------------------------------------------------------------
#pragma once
#include <cstddef>
#include <cstdint>
namespace mkdx::shape {
// The parent function's frame pointer (EBP) as seen by a cold fragment.
using ParentFrame = uint8_t;
// Names a parent local/argument slot. `offset` is the [ebp+offset] displacement.
template <typename T>
T &frameLocal(ParentFrame *frame, int32_t offset)
{
    return *reinterpret_cast<T *>(frame + offset);
}
// MSVC std::string layout (16-byte SSO buffer, size, capacity).
struct String {
    char buffer[16];        // +0x00
    uint32_t size;          // +0x10
    uint32_t capacity;      // +0x14
};
// Live heap-block counter maintained by the runtime's new/delete.
extern int32_t g_liveBlockCount;                    // 0x00EAF02C
// CRT deallocation slot: the guest calls it after decrementing the counter.
extern void (*g_freeFunction)(void *);              // 0x00943480
// Globals whose role is not established (named by address, LIKELY).
extern void *g_object_EBBF88;                        // 0x00EBBF88
extern void *g_object_EAF4EC;                        // 0x00EAF4EC
extern uint8_t g_defaultValueAllocator[];            // 0x00EC2460
extern const double g_metricBias;                    // 0x00A177D8 (value not recovered)
extern uint8_t g_static_EC0040[];  // 0x00EC0040 (static object; identity not established)
extern uint8_t g_static_A950C8[];  // 0x00A950C8 (static object; identity not established)
extern uint8_t g_static_EB0248[];  // 0x00EB0248 (static object; identity not established)
extern uint8_t g_static_EB1390[];  // 0x00EB1390 (static object; identity not established)
extern uint8_t g_static_A95890[];  // 0x00A95890 (static object; identity not established)
extern uint8_t g_static_A9592C[];  // 0x00A9592C (static object; identity not established)
extern uint8_t g_static_EB78A8[];  // 0x00EB78A8 (static object; identity not established)
extern uint8_t g_static_EB8288[];  // 0x00EB8288 (static object; identity not established)
extern uint8_t g_static_EB8468[];  // 0x00EB8468 (static object; identity not established)
extern uint8_t g_static_EB85B8[];  // 0x00EB85B8 (static object; identity not established)
extern uint8_t g_static_A9BB88[];  // 0x00A9BB88 (static object; identity not established)
extern uint8_t g_static_A9BBD0[];  // 0x00A9BBD0 (static object; identity not established)
extern uint8_t g_static_A9BC18[];  // 0x00A9BC18 (static object; identity not established)
extern uint8_t g_static_A9BC48[];  // 0x00A9BC48 (static object; identity not established)
extern uint8_t g_static_A9BC90[];  // 0x00A9BC90 (static object; identity not established)
extern uint8_t g_static_A9BCD8[];  // 0x00A9BCD8 (static object; identity not established)
extern uint8_t g_static_EBDE00[];  // 0x00EBDE00 (static object; identity not established)
extern uint8_t g_static_EBE260[];  // 0x00EBE260 (static object; identity not established)
extern uint8_t g_static_A9EBA0[];  // 0x00A9EBA0 (static object; identity not established)
extern uint8_t g_static_EC0180[];  // 0x00EC0180 (static object; identity not established)
extern uint8_t g_static_EC2148[];  // 0x00EC2148 (static object; identity not established)
// ---------------------------------------------------------------------------
// Runtime / library helpers (guest VA in comment; see tools/externals.tsv)
// ---------------------------------------------------------------------------
void operator_delete(void *block);                 // 0x00830D00
void std_string_dtor(String *text);                 // 0x00404710
void base_object_dtor(void *object);                // 0x00402CD0
// MSVC array destructor helper.
void __ArrayUnwind(void *begin, uint32_t elemSize, uint32_t count,
                   void (*dtor)(void *));          // 0x008C69E3
void __ArrayConstruct(void *begin, uint32_t elemSize, uint32_t count,
                      void (*ctor)(void *));       // 0x008C6920
void __security_check_cookie(uint32_t cookie);      // 0x008C68A1
// Heap allocation entry used by the guest constructors.
void *operator_new(uint32_t size);                  // 0x00830CA0
int32_t __ftol2();                                 // 0x008F1A20
int atexit(void (*fn)(void));                       // 0x008C6AED
void ret_stub_2(void *arg0, void *arg1);           // 0x00625D90
void sub_0093835A();                               // 0x0093835A (interior of the parent, tail transfer)
void x87_swap_st0_st1();                           // x87 fxch st(1), modelled
void throw_exception_thunk();                      // 0x008C6E44
// ---------------------------------------------------------------------------
// Opaque externals: each is a guest function outside this batch, declared
// with the arity its single call site in this file uses. A `void *` parameter
// stands for the raw guest argument (pointer or integer).
// ---------------------------------------------------------------------------
void clMenuAnimationBase_vtable_init(void *arg0);   // 0x007A3530
void clSyncScene_vtable_init(void *arg0);           // 0x007F6100
void uses_crt(void *arg0);                          // 0x00404690
void helper_SpriteAnimeResourcePathProducerLocal(void *arg0); // 0x00428F40
void msg_invalid_string_position(void *arg0);       // 0x004047D0
void msg_invalid_string_position_2(void *arg0);     // 0x00403AB0
void stl_string_runtime(void *arg0);                // 0x00403860
void std_string_assign(void *arg0);                 // 0x00404BA0
void sprite_player_draw(void *arg0);                // 0x0088A0A0
void thunk_cisqrt(void *arg0);                      // 0x008F1C06
void length_error_vtable_init(void *arg0);          // 0x008B2BC6
void sub_0088FAB0(void *arg0);                      // 0x0088FAB0
void sub_00725210(void *arg0);                      // 0x00725210
void clVSAnimation2D_vtable_init(void *arg0);       // 0x00729280
void sub_00725710(void *arg0);                      // 0x00725710
void clRankAnimation_vtable_init(void *arg0);       // 0x006B73C0
void clHintAnimation_vtable_init(void *arg0);       // 0x006B4C60
void clMemorialPhotoAnimation_vtable_init(void *arg0); // 0x006B5CF0
void clReleaseAnimation_vtable_init(void *arg0);    // 0x006BC990
void clHudEffectBase_vtable_init(void *arg0);       // 0x006A2610
void clCreditAnimation_vtable_init(void *arg0);     // 0x0078BBD0
void clStatusAnimation_vtable_init(void *arg0);     // 0x007B2220
void clNameEntryAnimation_vtable_init(void *arg0);  // 0x007A9DC0
void clTeamSelectAnimation_vtable_init(void *arg0); // 0x007B31F0
void clQRPopupAnimation_vtable_init(void *arg0);    // 0x007AC410
void clNoticeAnimation_vtable_init(void *arg0);     // 0x007AB7B0
void clNamCamSelectAnimation_vtable_init(void *arg0); // 0x007A8AD0
void clNamCamFrameAnimation_vtable_init(void *arg0); // 0x007A80F0
void msg_popup_atrco_window_swtex01(void *arg0);    // 0x007A60A0
void clKartColorSelectAnimation_vtable_init(void *arg0); // 0x0079F970
void clSelectKart_vtable_init(void *arg0);          // 0x007D0CF0
void clCupSelectAnimation_vtable_init(void *arg0); // 0x0078DAB0
void clCloneChallengeAnimation_vtable_init(void *arg0); // 0x0077E7E0
void clCloneBattleAnimation_vtable_init(void *arg0); // 0x0077D2C0
void clCloneAvatarResultAnimation_vtable_init(void *arg0); // 0x0077AE10
void clCloneLoadAnimation_vtable_init(void *arg0);  // 0x00781A30
void clCharacterSelectAnimation_vtable_init(void *arg0); // 0x00778560
void clCostumeSelectAnimation_vtable_init(void *arg0); // 0x00785CD0
void clBlockSelectAnimation_vtable_init(void *arg0); // 0x00776090
void clEggSlotAnimation_vtable_init(void *arg0);    // 0x00791480
void msg_slot_infomation_back_tex(void *arg0);      // 0x00791D00
void clEggSlotTopAnimation_vtable_init(void *arg0); // 0x00792B00
void msg_popup_atrco_qr_swtex(void *arg0);          // 0x007737A0
void clPlayData_PlayerAll_vtable_init(void *arg0);  // 0x00474C20
void crt_stl_deallocation(void *arg0);              // 0x00402BB0
void ParameterProducer_vtable_init(void *arg0);     // 0x00402810
void sub_004B8ED0(void *arg0);                      // 0x004B8ED0
void refcount_release_object(void *arg0);           // 0x0060D900
void clHudEffectMikeMessage_vtable_init(void *arg0); // 0x006A1A10
void clHudEffectLockOn_vtable_init(void *arg0);     // 0x006A13F0
void sub_00483B80(void *arg0);                      // 0x00483B80
void sub_004801F0(void *arg0);                      // 0x004801F0
void clLogoAnimation_vtable_init(void *arg0);       // 0x007A36D0
void CHandle_vtable_init(void *arg0);               // 0x007839F0
void clOpningTitleAnimation_vtable_init(void *arg0); // 0x007ABB90
void clModeSelectAnimation_vtable_init(void *arg0); // 0x007A75D0
void clCloneCourseSelectAnimation_vtable_init(void *arg0); // 0x007806D0
void clAreaSelectAnimation_vtable_init(void *arg0); // 0x00772E00
void clSelectCharacter_vtable_init(void *arg0);     // 0x007CF6C0
void sub_0074DD20(void *arg0);                      // 0x0074DD20
void set_field_0x600();                            // 0x0083AF60 (no argument at this call site)
void DefaultValueAllocator_vtable_init(void *arg0); // 0x00893280
void *tree_headnode_create();                      // 0x00889550
void tree_destroy_subtree(void *root);              // 0x008893E0
void tree_rebalance(void *map, void *out, void *node); // 0x00889170
void parse_metrics(uint32_t *block);                // 0x00888F90
// x87 -> int helper (0x008F1A20). The guest helper converts ST(0); it is
// modelled as taking the value as a parameter.
int32_t __ftol2(double value);
// The double constant 1.0 added before a truncating conversion.
extern const double g_unitBias;  // 0x00A176D0
// Frame threshold compared against a controller's current frame.
extern float g_loopFrameThreshold;  // 0x00946774
// Refcounted pointer pair release used across the sprite-animation classes.
void refcount_release_small(void *pair);            // 0x008869C0
// Intrusive list teardown used by the group destructor.
void stl_list_node_splice(void *sentinel);          // 0x0088D3A0
}
