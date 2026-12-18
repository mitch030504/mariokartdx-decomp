#pragma once
// clXnContBase - Xenon container base (engine-side object) plus the matrix and
// vector helpers grouped with it by caller cluster.
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
// 4x4 float matrix used by 0x00837820 (row-major, 16 floats).
class XnMatrix4 {
public:
    void TransposeTo(float *out) const;  // 0x00837820

    float m[16];  // +0x0 .. +0x3C
};
// 3-float vector used by 0x00849CB0.
class XnVector3 {
public:
    float x;  // +0x0
    float y;  // +0x4
    float z;  // +0x8
};
// Orthogonalises/renormalises `b` (EDX) against `a` (ECX), result at EDI.
void BuildFrameVector(const XnVector3 *a, const XnVector3 *b, float *out);  // 0x00849CB0
// clXnContBase: only the fields named by the reconstructed members are listed.
class clXnContBase {
public:
    void GetPair(uint32_t *out);  // 0x007662A0
    void ResetBlock();           // 0x00600140
    clXnContBase *InitFields();  // 0x006F3F20
    clXnContBase *Release(uint32_t flags);  // 0x00875C30 ret 4
    void SetSlotRecord(uint32_t index, const uint32_t *source, uint32_t a, uint32_t b,
                       uint32_t c);  // 0x00412FA0 ret 0xC
    void InitTables();               // 0x006F4140
    void FlushVectors();             // 0x00413350
    void ReleaseSlotVector();        // 0x004131A0 ret 4 (this at [ebp+8])
    void Construct();               // 0x006F3FB0 (this in ESI; tail-calls 0x006F4140)
    void AdjustPair(float delta);   // 0x00876A40 ret 4 (this in ECX)
    void SubmitSlots();             // 0x004133D0 ret 4 (this at [ebp+8])
    void BuildSubObjects();         // 0x00876020 (this in ECX, returns it in EAX)
    void ResetTransform();          // 0x00875C60 ret 4 (this at [ebp+8], returns it in EAX)
    void AccumulateDirection(const float *delta);  // 0x0087E7C0 (this in EDI, delta in EDX)
    void Initialize();             // 0x008757F0 ret 4 (this at [ebp+8], returns it in EAX)
    void UpdateOrientation(uint32_t a, const float *source, uint32_t b, uint32_t c);  // 0x0087F4E0 ret 0x10
    uint32_t AddOffsetVector(uint32_t arg);  // 0x00879CE0
    void AccumulateTransform(const XnVector3 *delta, uint32_t vector);  // 0x0087F430
    ~clXnContBase();                // 0x00875F20

    uint32_t field_00;   // +0x0   vtable (zeroed by the constructor body)
    uint32_t field_04;   // +0x4
    uint32_t field_08;   // +0x8
    uint32_t field_0C;   // +0xC
    uint32_t field_10;   // +0x10
    uint32_t field_26C;  // +0x26C
    uint32_t field_270;  // +0x270
    uint32_t field_274;  // +0x274
    uint32_t field_278;  // +0x278
    uint32_t field_27C;  // +0x27C
    float field_280;     // +0x280 zeroed by 0x006F4140
    float field_284;     // +0x284 zeroed by 0x006F4140
    float field_288;     // +0x288 zeroed by 0x006F4140
    uint8_t field_28C;   // +0x28C
    uint32_t field_4A8;  // +0x4A8
    uint32_t field_4AC;  // +0x4AC
    uint32_t field_4B0;  // +0x4B0
    uint16_t field_4B4;  // +0x4B4
    uint32_t field_4B8;  // +0x4B8
    uint32_t field_4BC;  // +0x4BC
    uint32_t field_4C0;  // +0x4C0
    uint32_t field_4C4;  // +0x4C4
    uint32_t field_4C8;  // +0x4C8
    uint32_t field_758;  // +0x758
    uint32_t field_75C;  // +0x75C
    uint32_t field_750;  // +0x750 vector begin (0x00412FA0)
    uint32_t field_754;  // +0x754 vector end (0x00412FA0)
    uint32_t field_730;  // +0x730 vector begin (0x00413350)
    uint32_t field_734;  // +0x734 vector end (0x00413350)
    uint32_t field_740;  // +0x740 vector begin (0x00413350 / 0x004133D0 insert)
    uint32_t field_744;  // +0x744 vector end (0x00413350)
    uint32_t field_760;  // +0x760 published to the render context by 0x004133D0
    uint32_t field_764;  // +0x764 zeroed by 0x00413350
    uint32_t field_768;  // +0x768 zeroed by 0x00413350
    uint32_t field_778;  // +0x778
    uint32_t field_77C;  // +0x77C
    uint32_t field_780;  // +0x780
    uint32_t field_784;  // +0x784
    uint32_t field_788;  // +0x788
    uint32_t field_78C;  // +0x78C
    uint32_t field_790;  // +0x790
    uint32_t field_794;  // +0x794
    uint32_t field_798;  // +0x798
    uint32_t field_79C;  // +0x79C
    uint32_t field_7A0;  // +0x7A0
    uint32_t field_7A4;  // +0x7A4
    uint32_t field_7A8;  // +0x7A8
    uint32_t field_7AC;  // +0x7AC
    uint32_t field_6C;   // +0x6C  owned object released by the destructor
    uint32_t field_70;   // +0x70  owned object released by the destructor
    uint32_t field_74;   // +0x74  owned object released by the destructor
    uint32_t field_78;   // +0x78  owned object released by the destructor
    uint32_t field_7C;   // +0x7C  owned object released by the destructor
    float field_1C;      // +0x1C  accumulated by 0x0087E7C0
    float field_20;      // +0x20  accumulated by 0x0087E7C0
    float field_554[3];  // +0x554 axis vector compared by 0x0087E7C0 (only base offset is L1)
    // Float runs zeroed by 0x00875C60. Declared as arrays because the lift
    // zeroes them as runs; their element offsets are @delegated.
    float field_04_run[0x12];   // +0x04  .. +0x48
    float field_CC_run[0x40];   // +0xCC  .. +0x1C8
    float field_254_run[3];     // +0x254 .. +0x25C
    uint32_t field_1CC[0xC];    // +0x1CC 4 x 0xC array constructed by 0x00875C60
    uint32_t field_1FC[0xC];    // +0x1FC 4 x 0xC array constructed by 0x00875C60
    float field_64;     // +0x64  float read by 0x0087F4E0
    uint8_t field_264[0x94];  // +0x264 fpu leaf object, memset by 0x008757F0
    uint8_t field_2F8[0x94];  // +0x2F8 fpu leaf object, memset by 0x008757F0
    uint8_t field_38C[4];     // +0x38C fpu leaf object (extent not established)
    uint8_t field_420[0x94];  // +0x420 fpu leaf object, memset by 0x008757F0
    uint8_t field_4E0[0x19C];  // +0x4E0 memset by 0x008757F0
    uint8_t field_6B0[0x30];  // +0x6B0 4 x 0xC array constructed by 0x008757F0
    uint32_t field_4DC;  // +0x4DC
    uint32_t field_67C;  // +0x67C
    uint32_t field_680;  // +0x680
    uint32_t field_684;  // +0x684
    uint32_t field_688;  // +0x688
    uint32_t field_68C;  // +0x68C
    uint32_t field_690;  // +0x690
    uint32_t field_694;  // +0x694
    uint32_t field_698;  // +0x698
    uint32_t field_69C;  // +0x69C
    uint32_t field_6A0;  // +0x6A0
    uint32_t field_6A4;  // +0x6A4
    uint32_t field_6A8;  // +0x6A8
    uint32_t field_6AC;  // +0x6AC
    uint32_t field_720;  // +0x720
    uint32_t field_824;  // +0x824
    uint32_t field_828;  // +0x828
    uint32_t field_80C;  // +0x80C
    uint32_t field_810;  // +0x810
    uint32_t field_814;  // +0x814
    uint32_t field_818;  // +0x818
    uint32_t field_700;  // +0x700
    uint32_t field_704;  // +0x704
    uint32_t field_708;  // +0x708
    uint32_t field_70C;  // +0x70C
    uint32_t field_710;  // +0x710
    uint32_t field_714;  // +0x714
    uint32_t field_718;  // +0x718
    uint32_t field_71C;  // +0x71C
    // Float runs initialised by 0x008757F0 (float accesses are not L1 facts).
    // field_724_run is zero except the 1.0 markers at +0x740, +0x754,
    // +0x768, +0x77C, +0x780, +0x794, +0x7A8, +0x7BC;
    // field_6E0_run is all 1.0.
    float field_724_run[0x3A];  // +0x724 .. +0x808
    float field_6E0_run[8];     // +0x6E0 .. +0x6FC
    float field_81C;     // +0x81C
    float field_820;     // +0x820
    float field_82C;     // +0x82C
    uint32_t field_93C;  // +0x93C
    uint32_t field_94C;  // +0x94C
    uint32_t field_950;  // +0x950
    float field_24;     // +0x24  position component added by 0x00879CE0
    float field_28;     // +0x28  position component added by 0x00879CE0
    float field_2C;     // +0x2C  position component added by 0x00879CE0
    uint32_t field_940;  // +0x940  set to -1 by the constructor
    uint32_t field_944;  // +0x944  set to -1 by the constructor
    uint32_t field_948;  // +0x948  set to -1 by the constructor
    uint8_t field_954[0x32];  // +0x954 zeroed with memset by the constructor
    uint32_t field_986;  // +0x986 cleared by the constructor
    uint32_t field_98A;  // +0x98A cleared by the constructor
    uint16_t field_98E;  // +0x98E cleared by the constructor
    uint32_t field_7B0;  // +0x7B0
    uint32_t field_7B4;  // +0x7B4
    uint32_t field_7B8;  // +0x7B8
    uint32_t field_7BC;  // +0x7BC
    uint32_t field_7C0;  // +0x7C0
    uint32_t field_7C4;  // +0x7C4
    uint32_t field_7C8;  // +0x7C8
    uint32_t field_7CC;  // +0x7CC
    uint32_t field_7D0;  // +0x7D0
    uint32_t field_7D4;  // +0x7D4
    uint32_t field_7D8;  // +0x7D8
    uint32_t field_7DC;  // +0x7DC
    uint32_t field_7E0;  // +0x7E0
    uint32_t field_7E4;  // +0x7E4
    uint32_t field_7E8;  // +0x7E8
    uint32_t field_7EC;  // +0x7EC
    uint32_t field_7F0;  // +0x7F0
    uint32_t field_7F4;  // +0x7F4
    uint32_t field_7F8;  // +0x7F8
    uint32_t field_7FC[0x50];  // +0x7FC zeroed with rep stosd by the constructor
    // Paired 0x14-dword arrays zeroed by the constructor loop (indirect
    // addressing, so not L1 facts): +0x4CC with +0x51C, and +0x290 with +0x56C
    // (0x86 entries each).
    uint32_t field_4CC[0x14];  // +0x4CC
    uint32_t field_51C[0x14];  // +0x51C
    uint32_t field_290[0x86];  // +0x290
    uint32_t field_56C[0x86];  // +0x56C
};
// Transform object used by 0x0087E740 and 0x0087F430 (fields are only listed
// where a reconstructed function touches them).
struct XnTransform {
    float vec_00[3];     // +0x0  argument vector of 0x0087F430
    uint32_t field_04;   // +0x4  fallback vector source (0x0087F430) / 0x00410140 source (0x0087E740)
    uint8_t pad_08[0x8];  // +0x8
    float field_10;      // +0x10 accumulated by 0x0087F430
    float field_14;      // +0x14 accumulated by 0x0087F430
    float field_18;      // +0x18 accumulated by 0x0087F430
    uint8_t pad_1C[0xC];  // +0x1C
    float field_28;      // +0x28 added in 0x0087E740
    float field_2C;      // +0x2C added in 0x0087E740
    float field_30;      // +0x30 added in 0x0087E740
    float field_34;      // +0x34 accumulated by 0x0087F430
    float field_38;      // +0x38 accumulated by 0x0087F430
    float field_3C;      // +0x3C accumulated by 0x0087F430
    uint8_t pad_40[0x18]; // +0x40
    uint32_t field_58;   // +0x58 0x00412300 source in 0x0087E740
    uint8_t pad_5C[0x120];  // +0x5C
    uint32_t field_17C;   // +0x17C affine matrix passed by 0x0087F430
};
// 0x0069FA70: initialises two 0x780-byte tables at +0xF5C and +0x16DC
// (120 records of 0x10 bytes zeroed, then 120 records of four 6s). The object
// arrives in EAX (custom ABI).
void xn_init_slot_tables_0069FA70(clXnContBase *self);
// 0x0087E740: builds a 3-float vector from the source transform.
XnVector3 *xn_forward_vector_0087E740(XnVector3 *out, XnTransform *source);
// Engine helpers outside the batch; the parameter order follows the register
// setup at the call sites, not a proven prototype.
float *component3_vector_subtract_00410140(void *source, float *out);  // ECX, EAX
float *vec3_cross_wrapper(float *a, float *b, float *scratch);         // EAX, ECX, ESI
float *vec3_transform_affine(float *a, float *b, void *matrix);        // EDX, EAX, stack
// One slot of the +0x750 object vector, released by 0x004131A0. The two owned
// pointers are released through their own vtables (slot 0 with argument 1, and
// slot 2); their classes are outside the batch.
struct XnSlotOwned {
    void **vtable_00;  // +0x0
    uint8_t pad_04[0x108];  // +0x4
    uint32_t field_10C;  // +0x10C read by 0x004133D0
};
struct XnSlotObject {
    uint8_t active_00;      // +0x0  non-zero gates the slot in 0x004133D0
    uint8_t pad_01[0x37];    // +0x1
    float field_38[4];      // +0x38 transform source for 0x004123C0 (base only)
    uint8_t pad_48[0x48];    // +0x48
    XnSlotOwned *field_90;  // +0x90
    uint8_t pad_94[0xF4];    // +0x94
    uint32_t field_188;     // +0x188 published to the render context
    uint8_t pad_18C[0xB0];   // +0x18C
    XnSlotOwned *field_23C; // +0x23C
    uint8_t field_240;     // +0x240
};
// Render context reached through XnRenderManager::field_4468; only the fields
// written by 0x004133D0 are named. The class is outside the batch.
struct XnRenderContext {
    uint8_t pad_00[0x111B8];  // +0x0
    uint32_t field_111B8;    // +0x111B8
    uint32_t field_111BC;    // +0x111BC
    uint8_t pad_111C0[4];    // +0x111C0
    uint32_t field_111C4;    // +0x111C4
    uint8_t pad_111C8[0x20]; // +0x111C8
    uint32_t field_111E8;    // +0x111E8
    uint32_t field_111EC;    // +0x111EC
    uint32_t field_111F0;    // +0x111F0
    uint32_t field_111F4;    // +0x111F4
    uint32_t field_111F8;    // +0x111F8
};
struct XnRenderManager {
    uint8_t pad_00[0x4468];   // +0x0
    XnRenderContext *field_4468;  // +0x4468
};
// Object at clXnContBase::field_7C, touched by 0x00876A40.
struct XnPairObject {
    uint8_t pad_00[0x98];  // +0x0
    float field_98;       // +0x98
    float field_9C;       // +0x9C
};
// The 0x4C-byte block built at +0x78 by 0x00876020 (vtable 0x00A142B4).
struct XnBlock4C {
    uint32_t *vtable_00;   // +0x0
    uint8_t flag_04;      // +0x4  set to 1
    uint8_t pad_05[3];     // +0x5
    uint8_t payload_08[0x3C];  // +0x8  zeroed with memset
};
// The 0x2C-byte block built at +0x74 by 0x00876020 (vtable 0x00A14294).
struct XnBlock2C {
    uint32_t *vtable_00;  // +0x0
    uint32_t word_04;     // +0x4
    uint32_t word_08;     // +0x8
    uint32_t word_0C;     // +0xC
    uint32_t word_10;     // +0x10
    float float_14;       // +0x14  set to 0.0
    uint8_t pad_18[0x10];  // +0x18
    float float_28;       // +0x28  set to 1.0
};
// 0x008C6F7E: the guest's memset (symbol catalog `memset`); called by
// 0x006F3FB0. Named to keep the call edge visible.
void guest_memset_008C6F7E(void *dest, int value, uint32_t count);
void d3d10_resource_effect_registry_00413010(void *slot, void *field23C);  // ESI, EDI
void math_subsystem_004123C0(float *matrix, const float *source);         // EDI, ESI
void fpu_heavy_transform_geometry_0041C0D0(void *context, float scale);   // stack
void std_vector_insert_244_00414310(void *value, void *where, void *vector);  // EAX, ECX, EDI
void x87_scale_00433D20(const float *axis, float *out, float scale);          // ECX, ESI, st0
void clxncarrigid__0087E8B0(void *self);                                      // 0x0087E8B0, this in ECX
void *operator_new(uint32_t size);                                            // 0x00830CA0
uint32_t clXnPost__vtable_init_00874BB0(void *object);                       // 0x00874BB0
uint32_t clXnRigid__vtable_init_00874FD0(void *object);                      // 0x00874FD0
uint32_t clXnDevice__vtable_init_00874B20(void *object);                     // 0x00874B20, object in ESI
void __ArrayConstruct(void *dest, uint32_t elemSize, uint32_t count,
                      void (*construct)(void *), void (*destroy)(void *));    // 0x008C6920
void element_construct_00431230(void *element);                              // element constructor
void element_destroy_00625D90(void *element);                                // element destructor
void fpu_leaf_0061CE60(void *object);                                         // 0x0061CE60
float *copy_30h_record(float *source, float *out);                           // 0x00849C90 EAX out
void helper_clProductCamera_00849D70(float *vector, void *camera);           // 0x00849D70 EAX, ECX
void matrix_nan_check_messagebox(void *matrix, const uint32_t *descriptor, uint32_t flags);  // EDX, ESI, stack
    }
}
