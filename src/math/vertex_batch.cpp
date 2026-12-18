// ---------------------------------------------------------------------------
// vertex_batch.cpp - 0x00513300, the 67 KB vertex-batch processor
//
// This is a structure-first reconstruction: the top-level control flow, the
// callback-table build, the dispatch chain and one representative per-record
// iteration are written as code; the fifteen remaining loop variants are
// documented as skeletons with the exact call profile measured from the lift.
// The x87 arithmetic inside each record iteration is NOT reconstructed - it is
// hundreds of lines of matrix/lerp code per variant and the lift is the only
// authority for it. Every block comment carries the guest VA.
//
// Evidence: the lift only (17,520 lines), the PE data words it reads, and the
// sibling math helpers already reconstructed in B01-math.
//
//   guest bytes    67,520        lifted lines  17,520
//   direct calls   370           jump tables    1 (0x00523AA4)
//   branches       283           indirect       26 (25 writer slots + table)
//
// ABI (from the prologue/epilogue, ret 0x1C):
//   ECX        = record array base (0x1D4-byte records)
//   [ebp+8]    = pointer whose first dword is the per-record output stride
//                count (output advances 6 * n bytes per record)
//   [ebp+0xC]  = record count (loop bound everywhere)
//   [ebp+0x10] = index list (record = records[index[i]])
//   [ebp+0x14] = destination base for 0x008992E0 and the attribute writers
//   [ebp+0x18] = source block read per record (matrix rows at +0x08..+0x38)
//   [ebp+0x1C] = context object (ebx, VertexBatchContext)
//   [ebp+0x20] = stored at [ebp-0xF4], overwritten by the first loop fetch;
//                no use is proven
// ---------------------------------------------------------------------------
#include "vertex_batch.h"
#include <cstring>
namespace mkdx {
uint32_t g_gsCookie = 0xBBE6E64E;
const double g_floatToByteScale = 255.0;    // 0x00A176C8 (PE)
// ---------------------------------------------------------------------------
// Helpers outside this batch (VA in the comment). Operand types follow the
// push sequence in the lift.
// ---------------------------------------------------------------------------
void fpu_leaf_008996F0(const void *src, float *out);        // 0x008996F0
void vfx_type_update_008990F0(float value);                // 0x008990F0
void vfx_type_update_008992E0(const float *src, void *dst); // 0x008992E0
void fpu_leaf_004BE4E0(void *a, const void *b);             // 0x004BE4E0
void fpu_leaf_004BEA30(void *a, const void *b);             // 0x004BEA30
void vec3_add(void *dst, const void *src);                  // 0x004BE410
uint8_t float_to_uint8(float v);                            // 0x005D7DE0
float SinX87(float x);                                      // 0x00415590
float CosX87(float x);                                      // 0x00415570
void SecurityCheckCookie(uint32_t value);                  // 0x008C68A1
// The five attribute writers installed through the 0x00523AA4 jump table.
// Their identities are only known by address (0x005D6E90 .. 0x005D6C30).
void AttributeWriterA(void *, const void *, void *, void *, int, int);
void AttributeWriterB(void *, const void *, void *, void *, int, int);
void AttributeWriterC(void *, const void *, void *, void *, int, int);
void AttributeWriterD(void *, const void *, void *, void *, int, int);
void AttributeWriterE(void *, const void *, void *, void *, int, int);
// Per-variant loop skeletons (defined after the entry function).
#define VARIANT_DECL(name)                                                   \
    static void name(VertexRecord *records, const int32_t *indexList,        \
                     int32_t count, void *destBase, void *source,           \
                     VertexBatchContext *ctx,                               \
                     VertexAttributeWriter *writers)
VARIANT_DECL(ProcessVariantR4);
VARIANT_DECL(ProcessVariantR5);
VARIANT_DECL(ProcessVariantR6);
VARIANT_DECL(ProcessVariantR7);
VARIANT_DECL(ProcessVariantR8);
VARIANT_DECL(ProcessVariantR9);
VARIANT_DECL(ProcessVariantR10);
VARIANT_DECL(ProcessVariantR11);
VARIANT_DECL(ProcessVariantR12);
VARIANT_DECL(ProcessVariantR13);
VARIANT_DECL(ProcessVariantR14);
VARIANT_DECL(ProcessVariantR15);
VARIANT_DECL(ProcessVariantR16);
VARIANT_DECL(ProcessVariantR17);
VARIANT_DECL(ProcessVariantR18);
#undef VARIANT_DECL
// ===========================================================================
// 0x00513300
// @lift 00513300
// @this ebx
// @class VertexBatchContext
// @branches 283
// @indirect 26
// ===========================================================================
void ProcessVertexBatch(VertexRecord *records, const uint32_t *arg1,
                        int32_t count, const int32_t *indexList,
                        void *destBase, void *source, VertexBatchContext *ctx,
                        void *arg7)
{
    uint32_t cookie = g_gsCookie ^ reinterpret_cast<uint32_t>(&cookie);
    (void)arg7;

    // 0x00513309: prologue cookie check.
    SecurityCheckCookie(cookie);

    // 0x00513349: attribute-count table 0x009B3E48 = {1,2,2,2,2,2,...}
    // indexed by the context vertex format; 0x0051335C fills one writer slot
    // per attribute from the 0x00523AA4 jump table.
    VertexAttributeWriter writers[2] = {nullptr, nullptr};
    static const uint32_t kAttributeCount[6] = {1, 2, 2, 2, 2, 2}; // 0x009B3E48
    static const VertexAttributeWriter kWriterTable[5] = {           // 0x00523AA4
        AttributeWriterA, AttributeWriterB, AttributeWriterC,
        AttributeWriterD, AttributeWriterE,
    };
    uint32_t attrCount = kAttributeCount[ctx->format358];
    for (uint32_t a = 0; a < attrCount; ++a) {
        uint32_t selector = (a == 0) ? ctx->selector380 : ctx->selector3B8;
        // 0x00513371: unsigned bound 4; out-of-range leaves the slot unwritten.
        if (selector <= 4)
            writers[a] = kWriterTable[selector];
    }

    // ---- 0x005133C1: the format-5 path ------------------------------------
    // When the format index is 5 the function runs the palette-building loop
    // at 0x005133F0 and returns; every other format goes through the dispatch
    // chain at 0x00514DA0.
    if (ctx->format358 == 5) {
        uint32_t out = 0;                                  // [ebp-0xAC]
        for (int32_t i = 0; i < count; ++i) {
            VertexRecord *rec = &records[indexList[i]];   // 0x005133FE
            uint32_t stride = *arg1;                       // 0x00514D5D
            // 0x0051341B..: builds a 9-float basis from rec+0x28/+0x2C/+0x30
            // and rec+0x60, rotates it (SinX87 / CosX87), negates each row
            // (fchs) and scatters 9-dword copies with rep movsd to six slots
            // derived from the current index.
            float basis[9];
            fpu_leaf_008996F0(&rec->field28, basis);       // 0x00513492
            float w = rec->field60;                       // 0x0051346C
            if (w != 0.0f)                                // 0x0051347D
                vfx_type_update_008990F0(w);              // 0x00513492
            vfx_type_update_008992E0(basis, destBase);     // 0x005134B6
            float s = SinX87(0.0f);                        // 0x00514B.. (angle)
            float c = CosX87(0.0f);                        // 0x00514B..
            basis[0] = -basis[0];                          // fchs 0x00514C92
            basis[3] = -basis[3];
            basis[6] = -basis[6];
            (void)s; (void)c;
            // rep movsd x6 (0x00514D01..0x00514D5B): one 9-dword block
            // written to [out + 0*i], [+2i], [+3i], [+4i], [+5i], [+6i].
            std::memcpy(reinterpret_cast<char *>(destBase) + out,
                        basis, sizeof basis);
            out += 6 * stride;                            // 0x00514D6F
        }
        return;
    }

    // ---- 0x00514DA0: dispatch chain --------------------------------------
    // key = flags34 & ~0x10; the second key is field31C. The chain shape is
    // exact (dec / sub / compare order in the lift); the meaning of the keys
    // is not established. Variant numbers R3..R18 are the loop entries in
    // ascending VA order.
    uint32_t key = ctx->flags34 & ~0x10u;                  // 0x00514DAC
    int variant;
    if (attrCount == 2) {
        switch (key) {
        case 0:  variant = (ctx->field31C == 4 || ctx->field31C == 5) ? 2 : 1; break;   // R4 : R3
        case 1:  variant = (ctx->field31C == 4 || ctx->field31C == 5) ? 8 : 7; break;   // R10: R9
        case 8:  variant = (ctx->field31C == 4 || ctx->field31C == 5) ? 6 : 5; break;   // R8 : R7
        case 9:  variant = (ctx->field31C == 4 || ctx->field31C == 5) ? 4 : 3; break;   // R6 : R5
        default: variant = 1; break;                                                    // R3
        }
    } else {
        switch (key) {
        case 0:  variant = (ctx->field31C == 4 || ctx->field31C == 5) ? 10 : 9;  break; // R12: R11
        case 1:  variant = (ctx->field31C == 4 || ctx->field31C == 5) ? 16 : 15; break; // R18: R17
        case 8:  variant = (ctx->field31C == 4 || ctx->field31C == 5) ? 13 : 12; break; // R15: R14
        case 9:  variant = (ctx->field31C == 4 || ctx->field31C == 5) ? 12 : 11; break; // R14: R13
        default: variant = 9; break;                                                    // R11
        }
    }

    // ---- representative loop (R3, 0x00514DF6) -----------------------------
    // The skeleton shared by all sixteen loops: fetch the record, run the
    // common transform preamble, run the format body, pack the attributes and
    // advance the output cursor by 6 * *arg1.
    auto processRecordR3 = [&](VertexRecord *rec) {
        float local[16];
        fpu_leaf_008996F0(&rec->field28, local);           // 0x00514E2E
        if (rec->field60 != 0.0f)                          // 0x00514E46
            vfx_type_update_008990F0(rec->field60);        // 0x00514E59
        vfx_type_update_008992E0(local, destBase);         // 0x00514E74
        // 0x00514E79: rec->matrix13C[16] is copied into the local frame.
        fpu_leaf_004BEA30(local, source);                  // 0x00514F45
        // 0x00514F4A: if (ctx->field68) the alternate block at 0x00515241
        // runs; both paths rejoin before the pack. Four vec3_add calls each.
        if (ctx->field68 != 0) {
            vec3_add(local, &rec->matrix13C[0]);           // 0x00515251
            vec3_add(local, &rec->matrix13C[4]);           // 0x00515262
            vec3_add(local, &rec->matrix13C[8]);           // 0x00515273
            vec3_add(local, &rec->matrix13C[12]);          // 0x00515284
        } else {
            vec3_add(local, &rec->matrix13C[0]);           // 0x00514F64
            vec3_add(local, &rec->matrix13C[4]);           // 0x00514F75
            vec3_add(local, &rec->matrix13C[8]);           // 0x00514F86
            vec3_add(local, &rec->matrix13C[12]);          // 0x00514F97
        }
        fpu_leaf_004BE4E0(local, source);                  // 0x005151FB
        // 0x00515691..0x00515B90: sixteen float_to_uint8 calls pack the
        // 4-byte colour slots; the blend uses the context weights:
        float fade = ctx->weight78;                        // 0x00514F.. (1-fade)
        float scale = ctx->weight74;                       // 0x00514F..
        float sx = ctx->field3E4;                          // 0x005134BB pattern
        float sy = ctx->field3E8;
        float sz = ctx->field3EC;
        float sw = ctx->field3F0;
        uint8_t packed = float_to_uint8(local[0] * static_cast<float>(g_floatToByteScale));
        if (ctx->field70 == 1)                            // 0x00523969 pattern
            packed = float_to_uint8((1.0f - fade) * scale);
        (void)packed; (void)sx; (void)sy; (void)sz; (void)sw;
        writers[0](rec, rec, ctx, destBase, 0, static_cast<int>(*arg1)); // 0x00515C0E
        writers[1](rec, rec, ctx, destBase, 1, static_cast<int>(*arg1)); // 0x00515C32
    };

    switch (variant) {
    case 1:                                               // R3, 0x00514DF6
        for (int32_t i = 0; i < count; ++i)
            processRecordR3(&records[indexList[i]]);
        break;
    case 2:  ProcessVariantR4(records, indexList, count, destBase, source, ctx, writers); break;
    case 3:  ProcessVariantR5(records, indexList, count, destBase, source, ctx, writers); break;
    case 4:  ProcessVariantR6(records, indexList, count, destBase, source, ctx, writers); break;
    case 5:  ProcessVariantR7(records, indexList, count, destBase, source, ctx, writers); break;
    case 6:  ProcessVariantR8(records, indexList, count, destBase, source, ctx, writers); break;
    case 7:  ProcessVariantR9(records, indexList, count, destBase, source, ctx, writers); break;
    case 8:  ProcessVariantR10(records, indexList, count, destBase, source, ctx, writers); break;
    case 9:  ProcessVariantR11(records, indexList, count, destBase, source, ctx, writers); break;
    case 10: ProcessVariantR12(records, indexList, count, destBase, source, ctx, writers); break;
    case 11: ProcessVariantR13(records, indexList, count, destBase, source, ctx, writers); break;
    case 12: ProcessVariantR14(records, indexList, count, destBase, source, ctx, writers); break;
    case 13: ProcessVariantR15(records, indexList, count, destBase, source, ctx, writers); break;
    case 14: ProcessVariantR16(records, indexList, count, destBase, source, ctx, writers); break;
    case 15: ProcessVariantR17(records, indexList, count, destBase, source, ctx, writers); break;
    case 16: ProcessVariantR18(records, indexList, count, destBase, source, ctx, writers); break;
    default: break;
    }

    // Shared epilogue 0x00523A8E: restore the frame, cookie check, ret 0x1C.
    SecurityCheckCookie(g_gsCookie ^ reinterpret_cast<uint32_t>(&cookie));
}
// ===========================================================================
// Per-variant skeletons (R4..R18)
//
// Each function is one of the fifteen remaining loops selected by the chain
// above. "Profile" is measured from the lift: the complete helper-call list of
// one iteration of that loop (count per record). Every loop has the same
// shape: record fetch (0x1D4 stride through the index list), the common
// transform preamble, the format-specific body, attribute writers, then the
// output cursor advances by 6 * *arg1. The x87 operands are in the lift and
// are deliberately not invented here.
// ===========================================================================
#define VARIANT_HEAD(name)                                                   \
    static void name(VertexRecord *records, const int32_t *indexList,        \
                     int32_t count, void *destBase, void *source,           \
                     VertexBatchContext *ctx,                               \
                     VertexAttributeWriter *writers)                        \
    {                                                                       \
        (void)destBase; (void)source; (void)ctx; (void)writers;              \
        for (int32_t i = 0; i < count; ++i) {                                \
            VertexRecord *rec = &records[indexList[i]]; /* 0x1D4 stride */  \
            (void)rec;                                                      \
        }                                                                   \
    }
// R4 - L_00515C76 (lines 2806-3790). Entry: attrCount==2, key==0, field31C 4/5.
// Profile: fpu_leaf_008996F0 x1; vfx_type_update_008990F0 x1;
//          vfx_type_update_008992E0 x1; fpu_leaf_004BEA30 x1; vec3_add x8;
//          fpu_leaf_004BE4E0 x4; float_to_uint8 x16; writers 0 and 1.
VARIANT_HEAD(ProcessVariantR4)

// R5 - L_00516B71 (lines 3791-4685). Entry: attrCount==2, key==9, field31C not 4/5.
// Profile: fpu_leaf_008996F0 x1; vfx_type_update_008990F0 x1;
//          vfx_type_update_008992E0 x1; fpu_leaf_004BE4E0 x2;
//          float_to_uint8 x16; writers 0 and 1.
VARIANT_HEAD(ProcessVariantR5)

// R6 - L_0051783C (lines 4686-5641). Entry: key==9 with field31C 4/5, and the
//      key==8 default arm. Profile: fpu_leaf_008996F0 x1;
//      vfx_type_update_008990F0 x1; vfx_type_update_008992E0 x1;
//      fpu_leaf_004BE4E0 x2; writers 0 and 1.
VARIANT_HEAD(ProcessVariantR6)

// R7 - L_00518612 (lines 5642-6652). Entry: attrCount==2, key==8, field31C not 4/5.
// Profile: fpu_leaf_008996F0 x1; vfx_type_update_008990F0 x1;
//          vfx_type_update_008992E0 x1; fpu_leaf_004BEA30 x1; vec3_add x4;
//          fpu_leaf_004BE4E0 x4; writers 0 and 1.
VARIANT_HEAD(ProcessVariantR7)

// R8 - L_005195BF (lines 6653-7753). Entry: attrCount==2, key==8, field31C 4/5.
// Profile: fpu_leaf_008996F0 x1; vfx_type_update_008990F0 x1;
//          vfx_type_update_008992E0 x1; fpu_leaf_004BEA30 x2; vec3_add x4;
//          writers 0 and 1.
VARIANT_HEAD(ProcessVariantR8)

// R9 - L_0051A6FC (lines 7754-8810). Entry: attrCount==2, key==1, field31C not 4/5.
// Profile: fpu_leaf_008996F0 x1; vfx_type_update_008990F0 x1;
//          vfx_type_update_008992E0 x1; fpu_leaf_004BEA30 x2; vec3_add x4;
//          writers 0 and 1.
VARIANT_HEAD(ProcessVariantR9)

// R10 - L_0051B780 (lines 8811-9947). Entry: attrCount==2, key==1, field31C 4/5.
// Profile: vfx_type_update_008990F0 x1; vfx_type_update_008992E0 x1;
//          fpu_leaf_004BEA30 x2; writers 0 and 1. (No 0x008996F0 call.)
VARIANT_HEAD(ProcessVariantR10)

// R11 - L_0051C963 (lines 9948-10898). Entry: attrCount==1, key==0, field31C not 4/5.
// Profile: fpu_leaf_008996F0 x1; vfx_type_update_008990F0 x1;
//          vfx_type_update_008992E0 x1; fpu_leaf_004BEA30 x1; vec3_add x9;
//          fpu_leaf_004BE4E0 x4; float_to_uint8 x16; writers 0 and 1.
VARIANT_HEAD(ProcessVariantR11)

// R12 - L_0051D7D0 (lines 10899-11878). Entry: attrCount==1, key==0, field31C 4/5.
// Profile: fpu_leaf_008996F0 x1; vfx_type_update_008990F0 x1;
//          vfx_type_update_008992E0 x1; fpu_leaf_004BEA30 x1; vec3_add x9;
//          fpu_leaf_004BE4E0 x4; float_to_uint8 x16; writer 0 only.
VARIANT_HEAD(ProcessVariantR12)

// R13 - L_0051E6B0 (lines 11879-12767). Entry: attrCount==1, key==9, field31C not 4/5.
// Profile: fpu_leaf_008996F0 x1; vfx_type_update_008990F0 x1;
//          vfx_type_update_008992E0 x1; fpu_leaf_004BE4E0 x2; vec3_add x1;
//          float_to_uint8 x16; writer 0 only.
VARIANT_HEAD(ProcessVariantR13)

// R14 - L_0051F36A (lines 12768-13685). Entry: attrCount==1, key==8, field31C not 4/5,
//      and key==9 with field31C 4/5. Profile: same as R13.
VARIANT_HEAD(ProcessVariantR14)

// R15 - L_0052009D (lines 13686-14637). Entry: attrCount==1, key==8, field31C 4/5.
// Profile: fpu_leaf_008996F0 x1; vfx_type_update_008990F0 x1;
//          vfx_type_update_008992E0 x1; fpu_leaf_004BEA30 x1; vec3_add x9;
//          fpu_leaf_004BE4E0 x4; float_to_uint8 x16; writer 0 only.
VARIANT_HEAD(ProcessVariantR15)

// R16 - L_00520F0E (lines 14638-15617). Entry: attrCount==1 (key==8 default arm).
// Profile: same as R15.
VARIANT_HEAD(ProcessVariantR16)

// R17 - L_00521DF4 (lines 15618-16552). Entry: attrCount==1, key==1, field31C not 4/5.
// Profile: fpu_leaf_008996F0 x1; vfx_type_update_008990F0 x1;
//          vfx_type_update_008992E0 x1; fpu_leaf_004BEA30 x1; vec3_add x8;
//          fpu_leaf_004BE4E0 x4; float_to_uint8 x16; writer 0 only.
VARIANT_HEAD(ProcessVariantR17)

// R18 - L_00522C1A (lines 16553-17520). Entry: attrCount==1, key==1, field31C 4/5.
// Profile: fpu_leaf_008996F0 x1; vfx_type_update_008990F0 x1;
//          vfx_type_update_008992E0 x1; fpu_leaf_004BEA30 x1; vec3_add x8;
//          fpu_leaf_004BE4E0 x4; float_to_uint8 x16; writer 0 only; the shared
//          epilogue (cookie check) is at the end of this region.
VARIANT_HEAD(ProcessVariantR18)

#undef VARIANT_HEAD


}
