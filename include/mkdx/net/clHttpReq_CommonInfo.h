#pragma once
// clHttpReq_CommonInfo - common HTTP request object (RTTI vtable 0x009EDC80;
// embedded clHttpRequestBase subobject at +0x1148, vtable 0x009EDC94).
// Reconstructed here: the destructor pair, the response slot, the record
// initialiser and the 0x14-byte-record array helpers that were grouped here by
// caller cluster (they are generic container code, not class members).
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
// --- generic record arrays (MSVC vector-like) ------------------------------
// begin/end/capacity triples. The 0x14-byte family is proven by the 5-dword
// copies and the /20 magic (0x66666667); the 0x24-byte family by the /36 magic
// (0x38E38E39) and 36*count pointer arithmetic. Reconstructed from the helpers
// 0x0047BA50..0x0047C710 that the batch grouped under this owner by caller
// cluster.
struct Record36 {
    uint32_t words[9];
};
struct Record36Vector {
    Record36 *begin;
    Record36 *end;
    Record36 *capacity;
};
void vector20_insert(Record20Vector *v, Record20 *where, const Record20 *value);  // 0x0047BA50
void vector20_grow(Record20Vector *v);                                            // 0x0047BFF0
void copy_pairs_append(void *dest, void *first, VectorBlock *v);                   // 0x0047C490
void vector20_copy_range(Record20 *first, Record20 *last, Record20 *dest);         // 0x0047C710
void vector36_grow(Record36Vector *v);                                             // 0x0047BE40
void vector36_reallocate(Record36Vector *v, unsigned int capacity);                // 0x0047C0B0
// --- record initialised by 0x0046C410 --------------------------------------
// Owner not established: the initialiser writes two std::strings at +0x0 and
// +0x1C and a run of scalar fields. It is grouped under this owner by the
// caller cluster, so the layout is kept as its own record instead of being
// forced onto clHttpReq_CommonInfo.
struct HttpReqCommonRecord {
    StringBlock field_00;         // +0x0   std::string
    uint8_t pad_1C_after[0x1C - 0x18];  // +0x18 gap up to the second string
    StringBlock field_1C;         // +0x1C  std::string
    uint32_t field_38;            // +0x38
    uint32_t field_3C;            // +0x3C  set to -1
    uint32_t field_40;            // +0x40  set to 1
    uint32_t field_44;            // +0x44
    uint32_t field_48;            // +0x48
    uint32_t field_4C;            // +0x4C
    uint32_t field_50;            // +0x50
    uint32_t field_54;            // +0x54
    uint32_t field_58;            // +0x58
    uint32_t field_5C;            // +0x5C  set to -1
    uint32_t field_60;            // +0x60  set to -1
    uint32_t field_64;            // +0x64
    uint32_t field_68;            // +0x68
    uint32_t field_6C;            // +0x6C
    uint32_t field_70;            // +0x70  set to 1
    uint32_t field_74;            // +0x74  set to 1
    uint32_t field_78;            // +0x78  set to 1
    uint32_t field_7C;            // +0x7C
    uint32_t field_80;            // +0x80
    uint32_t field_84;            // +0x84
    uint32_t field_88;            // +0x88
    uint32_t field_8C;            // +0x8C
    uint32_t field_90;            // +0x90
    uint32_t field_94;            // +0x94
    uint32_t field_98;            // +0x98
    uint32_t field_9C;            // +0x9C
    uint32_t field_A0;            // +0xA0
    uint32_t field_A4;            // +0xA4

    void initialize();            // 0x0046C410
};
// --- the main object ------------------------------------------------------
class clHttpReq_CommonInfo {
public:
    ~clHttpReq_CommonInfo();                                  // 0x00706EF0 (vtable 0x009EDC80 body)
    clHttpReq_CommonInfo *destroy(bool freeObject);           // 0x00706EC0 scalar deleting destructor
    clHttpReq_CommonInfo *destroyBase(bool freeObject);        // 0x00711030 adjustor thunk (-0x1148)
    void OnResponse(int mode);                                // 0x00707C60 vtable slot 2 of 0x009EDC80
    void RandomScale(uint32_t value);                          // 0x00738C90
    void BuildRequestDocument(uint32_t argument);              // 0x00707CA0 ret 4
    void DestroyBase();                                       // 0x0070CFD0 ret 4 (base destructor body)

    uint32_t vtable;             // +0x0    vtable 0x009EDC80
    uint32_t field_14;           // +0x14   state, set to 4 on a failed response
    uint32_t field_18;           // +0x18   state, set to 4 on a failed response
    void *field_20;              // +0x20   receiver passed to 0x00485850
    // Embedded clHttpRequestBase subobject at +0x1148 (vtable 0x009EDC94,
    // reset to 0x009B36B8 before its destructor).
    uint32_t base_vtable;        // +0x1148
    StringBlock base_string_1160;  // +0x1160
    StringBlock base_string_117C;  // +0x117C
    StringBlock base_string_1198;  // +0x1198
    StringBlock base_string_11B4;  // +0x11B4
    StringBlock base_string_11D0;  // +0x11D0
    uint8_t base_four_strings_11F0[0x60];  // +0x11F0 four strings (dtor 0x00470410)
    StringBlock base_string_1308;  // +0x1308
    uint8_t base_player_amid_1328[1];  // +0x1328 block destroyed by 0x0046EDA0
    VectorBlock field_1618;      // +0x1618
    VectorBlock field_1628;      // +0x1628
    VectorBlock field_1638;      // +0x1638
    VectorBlock field_1648;      // +0x1648
    VectorBlock field_1658;      // +0x1658 elements destroyed by 0x0047C7C0
    VectorBlock field_168C;      // +0x168C
    VectorBlock field_169C;      // +0x169C
    VectorBlock field_16AC;      // +0x16AC
    VectorBlock field_16BC;      // +0x16BC
    VectorBlock field_16CC;      // +0x16CC elements destroyed by 0x0047C7C0
    VectorBlock field_16DC;      // +0x16DC
    StringBlock field_1700;      // +0x1700
    uint8_t field_1720[0x30];     // +0x1720 two strings (dtor 0x005F4C20)
    uint8_t field_17C8[0x30];     // +0x17C8 two strings (dtor 0x005F4C20)
    VectorBlock field_1870;      // +0x1870
    VectorBlock field_1880;      // +0x1880
    VectorBlock field_1890;      // +0x1890
    VectorBlock field_18A0;      // +0x18A0
    VectorBlock field_18B0;      // +0x18B0
};
// --- PRNG state reached by 0x00739100 --------------------------------------
// A cursor, a 0x4E0-dword word table and a tempering mask. The generator is
// Mersenne-Twister-shaped (cursor limit 0x270 = 624) but the two masks below
// are not MT19937's, so the exact generator is not claimed.
class HttpRandom {
public:
    uint32_t Next();  // 0x00739100 (custom ABI: object in EAX, result in EAX)
    void Twist();     // 0x00739160 (custom ABI: object in EAX)

    uint32_t index_00;        // +0x0  cursor into words_04
    uint32_t words_04[0x4E0];  // +0x4  0x4E0-dword state
    uint32_t mask_1384;       // +0x1384 tempering mask
};
// 0x00739220: regeneration helper called when the cursor is 0x270.
void http_random_regenerate_00739220();
// 0x00739160: helper called when the cursor is at least 0x4E0.
void clHttpReq_CommonInfo__helper_00739160();
// --- lookup records and tree nodes (0x008937B0 / 0x00894840) --------------
// The offsets are exact; the container algorithm is not established. The node
// layout matches a tree node (is-nil byte at the end) but no class is claimed.
struct LookupNode {
    LookupNode *left_00;    // +0x0
    LookupNode *parent_04;  // +0x4
    LookupNode *right_08;   // +0x8
    uint32_t pad_0C[2];     // +0xC
    uint32_t value_14;      // +0x14
    uint8_t pad_18[0x11];   // +0x18
    uint8_t isNil_29;       // +0x29
};
struct LookupRecord {
    LookupNode *node_00;    // +0x0
    uint32_t pad_04;        // +0x4
    int8_t kind_08;         // +0x8  signed selector 0..7
};
uint32_t lookup_record_value_008937B0(LookupRecord *record);  // 0x008937B0
bool lookup_record_test_00893820(LookupRecord *record);       // 0x00893820
void adjust_node_pointer_00894840(LookupNode **slot);         // 0x00894840
// --- snapshot builder (0x00738F40) ----------------------------------------
// The output object written through ESI. The source argument is passed by
// value as 0x1388 bytes in the lift; it is modelled as a pointer here.
struct CommonInfoSnapshot {
    uint32_t field_00;         // +0x0  first scalar argument
    uint32_t field_04;         // +0x4  second scalar argument
    uint8_t payload_08[0x1388];  // +0x8  copy of the by-value source block
};
CommonInfoSnapshot *build_common_info_snapshot_00738F40(CommonInfoSnapshot *out,
                                                         const uint8_t *source,
                                                         uint32_t field0,
                                                         uint32_t field1);
// Import wrappers used by 0x00738F40 (IAT targets).
void thunk_memcpy_008C6E50(void *dst, const void *src, uint32_t size);  // 0x008C6E50
void crt_alloca_probe_008C70A0(uint32_t size);                          // 0x008C70A0
// --- tagged value reset by 0x00892F50 -------------------------------------
// Eight bytes of value storage, a type word (low byte = kind, bit 0x100
// cleared on reset) and a cleared dword.
class CommonInfoValue {
public:
    CommonInfoValue *Reset(uint32_t kind);  // 0x00892F50 ret 4

    uint8_t storage_00[8];  // +0x0  dword pointer or double
    uint32_t type_08;      // +0x8
    uint32_t field_0C;     // +0xC
};
// 0x00830CA0: operator new (symbol catalog).
void *operator_new(uint32_t size);
// 0x00893FD0: vtable init returning a pointer in EAX (symbol catalog name
// bad_alloc__vtable_init_00893FD0).
uint32_t bad_alloc__vtable_init_00893FD0(void *object);
// --- base-relative view of the request base ------------------------------
// The two engine bodies 0x00707CA0 and 0x0070CFD0 take `this` as the embedded
// clHttpRequestBase subobject (outer clHttpReq_CommonInfo = this + 0x1148),
// so an offset N here is outer + 0x1148 + N. Only offsets those two functions
// touch are listed; the outer-relative names in clHttpReq_CommonInfo describe
// the same bytes where they overlap.
struct HttpRequestBaseFields {
    uint32_t field_0004;  // +0x4
    uint32_t field_0008;  // +0x8
    uint32_t field_0010;  // +0x10
    uint32_t field_0014;  // +0x14
    uint32_t field_0048;  // +0x48
    uint32_t field_0080;  // +0x80
    uint32_t field_00B8;  // +0xB8
    uint32_t field_00C0;  // +0xC0
    uint32_t field_00C4;  // +0xC4
    uint32_t field_00C8;  // +0xC8
    uint32_t field_00CC;  // +0xCC
    uint32_t field_00D0;  // +0xD0
    uint32_t field_00D4;  // +0xD4
    uint32_t field_00D8;  // +0xD8
    uint32_t field_00DC;  // +0xDC
    uint32_t field_00E0;  // +0xE0
    uint32_t field_00E4;  // +0xE4
    uint32_t field_00E8;  // +0xE8
    uint32_t field_00EC;  // +0xEC
    uint32_t field_00F0;  // +0xF0
    uint32_t field_00F4;  // +0xF4
    uint32_t field_00F8;  // +0xF8
    uint32_t field_00FC;  // +0xFC
    uint32_t field_0100;  // +0x100
    uint32_t field_0104;  // +0x104
    uint32_t field_0108;  // +0x108
    uint32_t field_010C;  // +0x10C
    uint32_t field_0110;  // +0x110
    uint32_t field_0114;  // +0x114
    uint32_t field_0118;  // +0x118
    uint32_t field_011C;  // +0x11C
    uint32_t field_0120;  // +0x120
    uint32_t field_0124;  // +0x124
    uint32_t field_0128;  // +0x128
    uint32_t field_0140;  // +0x140
    uint32_t field_015C;  // +0x15C
    uint32_t field_0194;  // +0x194
    uint32_t field_01A0;  // +0x1A0
    uint32_t field_01A4;  // +0x1A4
    uint32_t field_01A8;  // +0x1A8
    uint32_t field_01AC;  // +0x1AC
    uint32_t field_01B0;  // +0x1B0
    uint32_t field_01B4;  // +0x1B4
    uint32_t field_01B8;  // +0x1B8
    uint32_t field_02C0;  // +0x2C0
    uint32_t field_02C4;  // +0x2C4
    uint32_t field_02C8;  // +0x2C8
    uint32_t field_02CC;  // +0x2CC
    uint32_t field_02D0;  // +0x2D0
    uint32_t field_02D4;  // +0x2D4
    uint32_t field_0300;  // +0x300
    uint32_t field_0304;  // +0x304
    uint32_t field_0308;  // +0x308
    uint32_t field_030C;  // +0x30C
    uint32_t field_039C;  // +0x39C
    uint32_t field_03A0;  // +0x3A0
    uint32_t field_03A4;  // +0x3A4
    uint32_t field_03A8;  // +0x3A8
    uint32_t field_03AC;  // +0x3AC
    uint32_t field_03B0;  // +0x3B0
    uint32_t field_03B4;  // +0x3B4
    uint32_t field_04D0;  // +0x4D0
    uint32_t field_04D4;  // +0x4D4
    uint32_t field_04F0;  // +0x4F0
    uint32_t field_04F4;  // +0x4F4
    uint32_t field_0500;  // +0x500
    uint32_t field_0504;  // +0x504
    uint32_t field_0510;  // +0x510
    uint32_t field_0514;  // +0x514
    uint32_t field_0520;  // +0x520
    uint32_t field_0524;  // +0x524
    uint32_t field_0528;  // +0x528
    uint32_t field_052C;  // +0x52C
    uint32_t field_0530;  // +0x530
    uint32_t field_0534;  // +0x534
    uint32_t field_0538;  // +0x538
    uint32_t field_053C;  // +0x53C
    uint32_t field_0540;  // +0x540
    uint32_t field_0544;  // +0x544
    uint32_t field_0548;  // +0x548
    uint32_t field_054C;  // +0x54C
    uint32_t field_0564;  // +0x564
    uint32_t field_0568;  // +0x568
    uint32_t field_056C;  // +0x56C
    uint32_t field_05A8;  // +0x5A8
    uint32_t field_05AC;  // +0x5AC
    uint32_t field_05B0;  // +0x5B0
    uint32_t field_05B4;  // +0x5B4
    uint32_t field_0614;  // +0x614
    uint32_t field_066C;  // +0x66C
    uint32_t field_0700;  // +0x700
    uint32_t field_0704;  // +0x704
    uint32_t field_0708;  // +0x708
    uint32_t field_070C;  // +0x70C
    uint32_t field_0728;  // +0x728
    uint32_t field_072C;  // +0x72C
    uint32_t field_0738;  // +0x738
    uint32_t field_073C;  // +0x73C
    uint32_t field_0748;  // +0x748
    uint32_t field_074C;  // +0x74C
    uint32_t field_0758;  // +0x758
    uint32_t field_075C;  // +0x75C
    uint32_t field_0768;  // +0x768
    uint32_t field_076C;  // +0x76C
    uint32_t field_2788;  // +0x2788
};
// One twist step shared by the three loops of 0x00739160: the y word is the
// top bit of `upper` and the low 31 bits of `lower`; the result is the mag
// source xored with y>>1 and with 0x9908B0DF when y is odd.
uint32_t http_twist_step(uint32_t upper, uint32_t lower, uint32_t mag_source);
// 0x00739100 through the EAX-in custom ABI (alias of HttpRandom::Next).
uint32_t http_random_next();
// --- random range helper (0x00739000) -------------------------------------
// Scales an unsigned random word by a constant span and clamps the result to
// the high bound (the low bound is added on the way). The generator object is
// an implicit register argument (EAX) in the guest, made explicit here. The
// x87 operand order of the scale is not decided by the lift; see
// SELFCHECK-fragment.
int random_scale_00739000(HttpRandom *generator, int low, int high);
// 0x008F1A20: x87 float-to-int conversion helper (symbol catalog __ftol2).
int __ftol2(double value);
// --- helpers of the two engine bodies (0x00707CA0 / 0x0070CFD0) -----------
// The guest ABI is register/stack based and is not modelled by these
// prototypes; they carry no argument claims, only the call edge.
void playdata_json_build();
void DefaultValueAllocator__vtable_init_00893050();
void DefaultValueAllocator__vtable_init_008930B0();
void DefaultValueAllocator__vtable_init_00893280();
void clPlayData_Bookkeep__record();
void clPlayData_Bookkeep__create();
void clPlayData__bookkeep_access();
void network_sync_state_query();
void bad_alloc__vtable_init_00894AD0();
void utf16_pair_copy_004686A0();
void utf16_pair_copy_00468730();
void wstring_equals_constant_00468610();
void throw_exception_thunk();
void msg_01x_00676170();
void std_string_dtor(void *text);
void runtime_error__vtable_init_008933A0();
void runtime_error__vtable_init_00893470();
void runtime_error__vtable_init_00893580();
void uses_crt_00404690();
void uses_crt_00675F60();
void string_slot_reset();
void std_vector_pair_push_back_007D8720();
void msg_invalid_stoi_argument_006768A0();
void msg_invalid_stoi_argument_00675B60();
void msg_00000000000000000000_00605750();
void std_vector_string_record_copy_0047C750();
void std_vector_insert_3c_0047B850();
void playdata_save_player_00473EF0();
void string_triple_dtor_c();
void clHttpReq_AMIDInfo__helper_004687C0();
void stl_runtime_00401F80();
    }
}
