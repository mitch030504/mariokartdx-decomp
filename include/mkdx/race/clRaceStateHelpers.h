// ---------------------------------------------------------------------------
// clRaceStateHelpers.h - helper declarations for the LiveWait camera path,
// the video-buffer flush helpers and the remaining race-state members.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Only the fields the reconstructed bodies touch are named. +0xNN are byte
// offsets in the guest object.
// ---------------------------------------------------------------------------
#pragma once

#include "clRaceStateCommon.h"

namespace mkdx {

// ---------------------------------------------------------------------------
// Math / conversion helpers outside this batch
// ---------------------------------------------------------------------------
float SqrtImpl(float x);                       // 0x008F1C06 IAT thunk (_CIsqrt)
float Atan2Impl(float y, float x);              // 0x008F1BDC IAT thunk (_CIatan2)
int32_t FloatToInt(float f);                    // 0x008F1A20

// ---------------------------------------------------------------------------
// 0x00EAD0BC - camera/video buffer flushed by 0x00411050 / 0x004110D0.
// ---------------------------------------------------------------------------
struct clCameraBuffer {
    uint8_t pad_0000[0x368];
    uint32_t field_368;                        // +0x0368
    uint32_t field_36C;                        // +0x036C
    uint8_t pad_0370[0x8];
    uint32_t field_378;                        // +0x0378
    uint32_t field_37C;                        // +0x037C
    uint8_t pad_0380[0x8];
    uint32_t field_388;                        // +0x0388
    uint32_t field_38C;                        // +0x038C
    uint8_t pad_0390[0x8];
    uint32_t field_398;                        // +0x0398
    uint8_t pad_039C[0x8];
    uint32_t field_3A4;                        // +0x03A4
    uint32_t field_3A8;                        // +0x03A8
};
extern clCameraBuffer *g_cameraBuffer;         // 0x00EAD0BC

// 0xEAD0B0 game root: the render context is at +0x4468.
struct clGameRootRender {
    uint8_t pad_0000[0x4468];
    void *renderContext;                       // +0x4468
};

// One 0x9C-byte camera entry copied by 0x00412190.
struct CameraEntry9C {
    uint8_t pad_0000[0x90];
    uint32_t field_90;                         // +0x0090
    uint8_t field_94;                          // +0x0094
    uint8_t pad_0095[0x3];
    float field_98;                            // +0x0098
    uint8_t pad_009C[0x00];                     // stride is 0x9C
};

// The render context fields written by 0x004110D0.
struct clRenderContext {
    uint8_t pad_0000[0x111C0];
    void *field_111C0;                          // +0x111C0
    uint8_t pad_111C4[0x24];
    uint32_t field_111E8;                       // +0x111E8
    uint32_t field_111EC;                       // +0x111EC
    uint32_t field_111F0;                       // +0x111F0
    uint32_t field_111F4;                       // +0x111F4
    void *field_111F8;                          // +0x111F8
};

// ---------------------------------------------------------------------------
// Own functions of this continuation (VA in the comment).
// ---------------------------------------------------------------------------
void camera_buffer_flush_00411050();                 // 0x00411050
void camera_buffer_submit_004110D0(clCameraBuffer *self); // 0x004110D0
void *camera_entry_copy_00412190(void *dst, void *srcBegin, void *srcEnd); // 0x00412190
uint8_t scene_ready_predicate_00495160(void *object); // 0x00495160
void *init_camera_object_00715510(void *object);      // 0x00715510
void decode_packed_record_00721470(void *out, const uint8_t *record); // 0x00721470
void mt19937_twist_00739220(uint32_t *state);         // 0x00739220
void *init_render_object_005FF900(void *object);      // 0x005FF900
void bind_render_task_0083B5A0(void *object, void *arg); // 0x0083B5A0

// Cross-group helpers called by the above.
void camera_entry_ctor_00410580(void *dst, void *src); // 0x00410580
void camera_entry_to_render_00410D00(void *entry);     // 0x00410D00
void camera_matrix_build_00410410(float *matrix, const float *source); // 0x00410410
void render_submit_0041C770(void *renderContext, float value); // 0x0041C770
void render_entry_submit_00411E20(void *entry, void *receiver); // 0x00411E20
void container_construct_008C6920(void *dst, int32_t elemSize, int32_t count,
                                  void *ctor, void *dtor); // 0x008C6920
void *memset_008C6F7E(void *dst, int32_t value, uint32_t size); // 0x008C6F7E (guest memset)
void render_object_init_tail_005FFAB0(void *object);  // 0x005FFAB0 (tail)
void render_task_begin_0083AFA0();                    // 0x0083AFA0
void sub_00715C50(void *object);                      // 0x00715C50 (own)

// Globals read by the helpers above.
extern uint8_t g_renderLockByte;               // 0x00A5C33F  render lock byte
extern void *g_renderLockObject;               // 0x00EABAAC  render lock object
extern void (*g_renderLockAcquire)(void *);    // 0x00943170  function pointer
extern void (*g_renderLockRelease)(void *);    // 0x0094316C  function pointer
extern uint8_t g_sceneReadyByte;               // 0x00EAF507
extern void *g_sceneReadyStamp;                // 0x00EAFA0C
extern const double kAngleScale120;            // 0x00A17840  120.0
extern const double kByteScale255;             // 0x00A176C8  255.0
extern const float kCameraSentinel;            // 0x00A17F38  -1000.0f

// ---------------------------------------------------------------------------
// Views used by the long helpers.
// ---------------------------------------------------------------------------
// Object in ESI of 0x00495160.
struct clSceneReadyView {
    uint8_t pad_0000[0x1570];
    void *field_1570;                             // +0x1570
    uint32_t field_1574;                          // +0x1574
    uint32_t field_1578;                          // +0x1578
    uint8_t pad_157C[0x0];
    uint8_t field_157C;                           // +0x157C
};

// Object in ESI of 0x00715510 / 0x00715C50 / EBX of 0x00716010 (camera
// driver). Only offsets touched by the reconstructed bodies are named.
struct clCameraObject {
    uint8_t pad_0000[0x120];
    uint8_t array_120[0x180];         // +0x0120  4 x 0x60 embedded array
    uint32_t field_2A0;               // +0x02A0
    uint8_t slotState_2A4[0x70];      // +0x02A4  per-slot state block
    uint32_t field_314;              // +0x0314
    uint32_t field_318;              // +0x0318
    uint32_t field_31C;              // +0x031C
    uint8_t field_320;               // +0x0320
    uint8_t pad_0321[0x3];
    uint32_t field_324;              // +0x0324
    uint32_t field_328;              // +0x0328
    uint16_t field_32C;              // +0x032C
    uint16_t field_32E;              // +0x032E
    uint16_t field_330;              // +0x0330
    uint8_t field_332;               // +0x0332
    uint32_t field_333;              // +0x0333 (unaligned dword store)
    uint32_t field_337;              // +0x0337 (unaligned dword store)
    uint16_t field_33B;              // +0x033B
    uint16_t field_33D;              // +0x033D
    uint32_t field_340;              // +0x0340
    uint32_t field_344;              // +0x0344
    uint32_t field_348;              // +0x0348
    uint8_t field_34A;               // +0x034A
    uint8_t field_34B;               // +0x034B
    uint32_t field_34C;              // +0x034C
    uint8_t slot_350[8];             // +0x0350  slot flags 0x350..0x357
    float field_358;                 // +0x0358
    float field_35C;                 // +0x035C
    float field_360;                 // +0x0360
    float field_364;                 // +0x0364
    uint32_t field_368;              // +0x0368
    uint16_t field_36C;              // +0x036C
    uint8_t pad_036E[0x2];
    uint32_t field_370;              // +0x0370
    uint32_t field_374;              // +0x0374
    uint32_t field_378;              // +0x0378
    uint16_t field_37C;              // +0x037C
    uint8_t field_37D;               // +0x037D
    uint8_t pad_037E[0x2];
    uint32_t field_380;              // +0x0380
    uint32_t field_384;              // +0x0384
    uint32_t field_388;              // +0x0388
    uint32_t field_38C;              // +0x038C
    uint32_t field_390;              // +0x0390
    uint32_t field_394;              // +0x0394
    uint32_t field_398;              // +0x0398
    uint32_t field_39C;              // +0x039C
    float field_3A0;                 // +0x03A0
};
void camera_object_reset_00715C50(clCameraObject *object);   // 0x00715C50
void camera_slot_update_00716010(clCameraObject *object, void *table); // 0x00716010
struct clCameraTableArg {
    uint8_t pad_0000[0x40];
    uint8_t field_40;                // +0x40  entry flags, stride 0x48
};
extern uint8_t g_cameraUpdateFlags;   // 0x00EAD0AC  byte +5 is set/cleared

// Race result globals filled by 0x0074AE70.
extern int32_t g_finishOrder[6];       // 0x00EB90B8  finish order slots
extern uint8_t g_resultMode;           // 0x00EAD0D0  result mode gate
extern uint32_t g_resultTable[0xD0];   // 0x00EB9160  result table
extern uint32_t g_resultOrder[4];      // 0x00EB9230  rank -> finish index
extern uint32_t g_resultCount;         // 0x00EB9240
extern uint32_t g_resultFlag;          // 0x00EB9244
extern uint16_t g_resultPair;          // 0x00EB9248
extern uint8_t g_resultSource[];       // 0x00EB92D0  per-rank source block, stride 0x34
struct clCameraDriverGlobal {
    void *field_00;                  // +0x00
    void *field_04;                  // +0x04
};
extern clCameraDriverGlobal *g_cameraDriverGlobal; // 0x00EC3750

// Output of 0x00721470.
struct PackedRecordOut {
    uint32_t magnitude;                           // +0x00
    float angle;                                  // +0x04
    float norm1;                                  // +0x08
    float norm2;                                  // +0x0C
    uint8_t bit0;                                 // +0x10
    uint8_t bit6;                                 // +0x11
    uint8_t bit1;                                 // +0x12
    uint8_t bit2;                                 // +0x13
    uint8_t bit3;                                 // +0x14
    uint8_t bit4;                                 // +0x15
    uint8_t bit5;                                 // +0x16
    uint8_t bit7;                                 // +0x17
    uint8_t sign;                                 // +0x18
};

// Object in ESI of 0x0083B5A0.
struct clRenderTask {
    uint8_t pad_0000[0x368];
    uint32_t handler_368;                         // +0x0368
    uint8_t pad_036C[0x44];
    void *field_3B0;                              // +0x03B0
};

void sub_00411210(void *object);                  // 0x00411210
extern void (*g_objectDeleter)(void *);           // 0x00943480 object deleter
extern void *g_raceSingleton60;                   // 0x00EAEE60
extern void *g_raceSingleton64;                   // 0x00EAEE64
uint8_t race_count_gate_006A9F40(void *manager);   // 0x006A9F40
uint8_t start_count_helper_00753B40(void *state);  // 0x00753B40
void race_start_gate_00626050(void *scene, int32_t one); // 0x00626050
void race_start_finish_00749430();                   // 0x00749430
void race_demo_dispatch_0064A6B0(void **racers);      // 0x0064A6B0
void race_mode_setter_005F7E20(void *object, uint32_t value); // 0x005F7E20
void *lookup_0069E490(void *key);                     // 0x0069E490
int32_t resolve_0069E4F0(void *key, int32_t index);   // 0x0069E4F0
float count_scale_006A0AF0(const int32_t *value);     // 0x006A0AF0
int32_t race_mode_slot_0076A5E0(int32_t *out);        // 0x0076A5E0
extern void *g_lookupTable;                          // 0x00A8F4F8
extern uint32_t g_courseTable[];                      // 0x00A79CA0
extern int32_t g_raceGlobal90;                       // 0x00EB8F90
extern int32_t g_raceGlobalAC;                       // 0x00EB8FAC
extern const double kMilliseconds1000;                // 0x00A179B0
extern const double kFrameScale60;                    // 0x00A17C90  -60.0
extern void *g_textObject;                            // 0x00EAF4A4
uint8_t sound_lane_check_008F0B00(void *lane);         // 0x008F0B00
void sound_lane_stop_008F0EE0(void *lane, int32_t arg); // 0x008F0EE0
void format_text_006A0B20(void *buffer);               // 0x006A0B20
void draw_text_00849910(void *text, const float *color, int32_t a, int32_t b, int32_t c); // 0x00849910
uint8_t race_owned_dispatch_0064A5B0(void *object, void **racers); // 0x0064A5B0
uint8_t race_racer_bit_check_00753290(void *state);    // 0x00753290
uint8_t sound_update_check_004B7D70(void *sound);       // 0x004B7D70
int32_t sound_error_code_008F12A0();                   // 0x008F12A0
void race_scene_release_00626180(void *scene);          // 0x00626180
void color_fill_00421770(float *out, uint32_t color);   // 0x00421770
void fade_call_0060AF30(void *block, float value, float *color); // 0x0060AF30
extern const double kTimeUpFirstLimit;                 // 0x00A17C40  240.0
extern const float kTimeUpSecondLimit;                 // 0x0098FE1C  300.0
uint32_t sound_slot_request_004B75D0(void *sound, int32_t id, int32_t ecxArg, int32_t edxArg); // 0x004B75D0
void camera_object_init_004889B0(void *object);         // 0x004889B0
void sound_all_stop_004B7AC0(void *sound, int32_t a, int32_t b); // 0x004B7AC0
void helper_00494E10(void *object);                    // 0x00494E10
void update_player_stats_0069EFC0(void *playerData, int32_t rank); // 0x0069EFC0
void race_goal_helper_006F5630(void *timerFields, int32_t mode); // 0x006F5630
int32_t sum_class_coins_0074B880();                    // 0x0074B880
void race_type_store_006A0D30(void *modeAddress, uint8_t value); // 0x006A0D30
void flush_text_00753860();                            // 0x00753860
extern void *g_raceGlobalA30;                        // 0x00EC2A30
extern const float kStartCountTimer;                 // 0x00992374
extern void *g_vsGate40;                             // 0x00EBBC40
extern uint16_t g_vsGate40Flag;                      // 0x00EBBC44
extern void *g_vsObject78;                           // 0x00EBBB78
extern uint16_t g_vsObject78Flag;                    // 0x00EBBB7C
void start_count_update_00753CA0(void *state, float deltaTime); // 0x00753CA0
void race_scene_query_00741260(void *global, void *arg, float *out); // 0x00741260
void helper_008745D0(float *out, const float *matrix, float threshold); // 0x008745D0
void racer_update_00658C30(void *racer, float *matrix); // 0x00658C30
void racer_update_0064EE00(void *racer, void *arg, float value); // 0x0064EE00
void throw_length_error_008B2BC6(void *message);   // 0x008B2BC6
void vector_reallocate_00856EE0(IntVector *vector, uint32_t capacity); // 0x00856EE0

} // namespace mkdx
