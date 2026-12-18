// B12-render continuation, render group: vector lengths + sub-object state.
#include <cstdint>
#include "mkdx/render/SceneState.h"
namespace render {
using u32 = uint32_t;
// Reconstructed by the cont-backend pass (0x008B2F71 / 0x008B2F99).
u32* TableAAA538Set(u32* index, u32 value);
void TableAAA538Lookup(u32* index);
// Out-of-batch edges (tools/externals.tsv).
float VectorLength(float squared);                        // 0x00410120
float Sin(float radians);                                  // 0x00415590
float Cos(float radians);                                  // 0x00415570
void SubmitRenderRecord(void* record, void* context, uint32_t a, uint32_t b); // 0x008885D0
void CopyStringRange(void* dst, void* src, uint32_t count, int32_t fill); // 0x004047D0
void* CreateInitialDataLoad(void* source);                 // 0x008024F0
// Squared length of one 3-vector in the exact x87 order of the lift:
// y*y, then + x*x, then + z*z, all in double precision, stored as float.
static float SquaredLength3(float x, float y, float z)
{
    double yy = static_cast<double>(y) * y;
    double xx = static_cast<double>(x) * x;
    double zz = static_cast<double>(z) * z;
    return static_cast<float>((yy + xx) + zz);
}
// @lift 008997A0
// @this esi
// @class render::Vec3Triple
// @extra 0x0 (the x components at +0 / +0x10 / +0x20 are read without displacement)
// @branches 0
// @indirect 0
// @cc custom 0 (three vectors at ESI, output at EDI)
//
// Write the lengths of three consecutive vec3s (stride 0x10) and a trailing
// 1.0. Each length goes through 0x00410120 on the squared length.
void BasisFromThreeVec3(Vec3Triple* self, Vec4Lengths* out)
{
    out->len0 = VectorLength(SquaredLength3(self->x0, self->y0, self->z0)); // 0x008997C8
    out->len1 = VectorLength(SquaredLength3(self->x1, self->y1, self->z1)); // 0x008997F1
    out->len2 = VectorLength(SquaredLength3(self->x2, self->y2, self->z2)); // 0x0089981B
    out->one = 1.0f;                                      // 0x0089982A
}
// @lift 00802650
// @this esi
// @class render::SubobjectStateMachine
// @extra 0x0 (the active sub-object is read without displacement)
// @branches 8
// @indirect 5   (vtable slots 2/0/1/7 on the active object, slot 3 on the per-frame call)
// @cc thiscall 1 (float value at [ebp+8], ret 4)
//
// Update a scene sub-object: when a source is pending, either create the active
// object (phase 0: release the old one through slots 2/0, create from the
// source, initialise through slot 1) or finish it (phase 1: slot 7, rotate the
// source into the pending slot). Then, when the +0x10 gate is clear, forward
// the float to the active object through slot 3.
void UpdateSubobject(SubobjectStateMachine* self, float value)
{
    if (self->sourceC) {                                 // 0x00802654
        if (self->phase14 == 0) {                         // 0x0080265D/60
            if (self->current) {                         // 0x0080268C
                void** vt = *reinterpret_cast<void***>(self->current);
                reinterpret_cast<void (*)(void*)>(vt[2])(self->current); // 0x00802695
            }
            if (self->current) {                         // 0x00802699
                void** vt = *reinterpret_cast<void***>(self->current);
                reinterpret_cast<void (*)(void*, int)>(vt[0])(self->current, 1); // 0x008026A3
            }
            self->current = nullptr;                      // 0x008026A5
            self->current = CreateInitialDataLoad(self->sourceC); // 0x008026AF
            if (self->current) {                         // 0x008026BB
                void** vt = *reinterpret_cast<void***>(self->current);
                reinterpret_cast<void (*)(void*)>(vt[1])(self->current); // 0x008026C4
            }
            self->phase14 = 1;                            // 0x008026C6
        } else if (self->phase14 == 1) {                   // 0x00802662 dec / 63
            void** vt = *reinterpret_cast<void***>(self->current);
            reinterpret_cast<void (*)(void*)>(vt[7])(self->current); // 0x0080266C
            self->prev4 = self->pending8;                  // 0x00802674
            self->pending8 = self->sourceC;                // 0x00802677
            self->sourceC = nullptr;                      // 0x0080267A
            self->phase14 = 0;                            // 0x00802681
        }
    }
    if (self->gate10 == 0 && self->current) {              // 0x008026CD / D5
        void** vt = *reinterpret_cast<void***>(self->current);
        reinterpret_cast<void (*)(void*, float)>(vt[3])(self->current, value); // 0x008026E5
    }
}
// @lift 00898F90
// @this esi
// @class render::Matrix4x3
// @branches 0
// @indirect 0
// @cc cdecl 1 (angle at [ebp+8], ret 4)
//
// Rotate columns 1 and 2 of the 3x3 part: a' = a*cos - b*sin,
// b' = a*sin + b*cos. x87 order kept in double; sin is 0x415590, cos 0x415570.
void RotateMatrixColumns12(Matrix4x3* self, float angle)
{
    double sa = static_cast<double>(Sin(angle));          // 0x00898F9D [ebp-4]
    double ca = static_cast<double>(Cos(angle));          // 0x00898FAB [ebp+8]
    double a = self->m01;                                 // 0x00898FB6 +4
    double b = self->m02;                                 // 0x00898FC7 +8
    double n0 = a * ca - sa * b;                           // 0x00898FCA
    self->m02 = static_cast<float>(a * sa + ca * b);       // 0x00898FDD
    a = self->m11;                                        // 0x00898FE5 +0x14
    b = self->m12;                                        // 0x00898FEF +0x18
    double n1 = ca * a - b * sa;                           // 0x00898FEA
    self->m12 = static_cast<float>(b * ca + sa * a);       // 0x00898FFB
    a = self->m21;                                        // 0x00899003 +0x24
    b = self->m22;                                        // 0x00899010 +0x28
    double n2 = ca * a - b * sa;                           // 0x00899008
    self->m22 = static_cast<float>(b * ca + sa * a);       // 0x00899017
    self->m01 = static_cast<float>(n0);                    // 0x0089901D
    self->m11 = static_cast<float>(n1);                    // 0x00899023
    self->m21 = static_cast<float>(n2);                    // 0x00899029
}
// @lift 00899040
// @this esi
// @class render::Matrix4x3
// @extra 0x0 (m00 is read without displacement)
// @branches 0
// @indirect 0
// @cc cdecl 1 (angle at [ebp+8], ret 4)
//
// Rotate columns 0 and 2: a' = a*cos + b*sin, b' = b*cos - a*sin.
void RotateMatrixColumns02(Matrix4x3* self, float angle)
{
    double sa = static_cast<double>(Sin(angle));          // 0x0089904D [ebp-4]
    double ca = static_cast<double>(Cos(angle));          // 0x0089905B [ebp+8]
    double a = self->m00;                                 // 0x00899072
    double b = self->m02;                                 // 0x00899066
    double n0 = a * ca + b * sa;                           // 0x0089907D
    self->m02 = static_cast<float>(b * ca - a * sa);       // 0x0089908D
    a = self->m10;                                        // 0x00899090
    b = self->m12;                                        // 0x00899097
    double n1 = b * sa + ca * a;                           // 0x0089909A
    self->m12 = static_cast<float>(b * ca - a * sa);       // 0x008990AB
    a = self->m20;                                        // 0x008990AE
    b = self->m22;                                        // 0x008990B5
    double n2 = b * sa + ca * a;                           // 0x008990B8
    self->m22 = static_cast<float>(b * ca - a * sa);       // 0x008990C7
    self->m00 = static_cast<float>(n0);                    // 0x008990CD
    self->m10 = static_cast<float>(n1);                    // 0x008990D2
    self->m20 = static_cast<float>(n2);                    // 0x008990D8
}
// @lift 008990F0
// @this esi
// @class render::Matrix4x3
// @extra 0x0 (m00 is read without displacement)
// @branches 0
// @indirect 0
// @cc cdecl 1 (angle at [ebp+8], ret 4)
//
// Rotate columns 0 and 1: a' = a*cos - b*sin, b' = b*cos + a*sin.
void RotateMatrixColumns01(Matrix4x3* self, float angle)
{
    double sa = static_cast<double>(Sin(angle));          // 0x008990FD [ebp-4]
    double ca = static_cast<double>(Cos(angle));          // 0x0089910B [ebp+8]
    double a = self->m00;                                 // 0x00899116
    double b = self->m01;                                 // 0x00899121 +4
    double n0 = a * ca - b * sa;                           // 0x0089912D
    self->m01 = static_cast<float>(b * ca + a * sa);       // 0x0089913D
    a = self->m10;                                        // 0x00899140
    b = self->m11;                                        // 0x00899147
    double n1 = a * ca - b * sa;                           // 0x0089914A
    self->m11 = static_cast<float>(b * ca + a * sa);       // 0x0089915B
    a = self->m20;                                        // 0x0089915E
    b = self->m21;                                        // 0x00899165
    double n2 = a * ca - b * sa;                           // 0x00899168
    self->m21 = static_cast<float>(b * ca + a * sa);       // 0x00899177
    self->m00 = static_cast<float>(n0);                    // 0x0089917D
    self->m10 = static_cast<float>(n1);                    // 0x00899182
    self->m20 = static_cast<float>(n2);                    // 0x00899188
}
// @lift 00806C00
// @branches 2
// @indirect 2   (calls through the dispatch block at +0x170)
// @cc custom 0 (no prologue; object in ECX, copied to ESI)
//
// L1 note: this body is lifted in raw `c->reg` form, so the field checker has
// no `_r_` accesses to measure; every offset is named in RenderUpdateOwner.
//
// Reset and submit the three sub-object holders (+0x70/+0x74/+0x78), release
// the +0x38 chain entry, then run the +0x170 dispatch: slot +8, and when it
// returns true tail-call slot +0x10 with the same receiver.
void UpdateRenderOwner(RenderUpdateOwner* self)
{
    // Per holder: submit the record and clear its three fields.
    struct HolderReset {
        static void Run(void* holder)
        {
            uint8_t* h = static_cast<uint8_t*>(holder);
            void* rec = *reinterpret_cast<void**>(h + 0x98);
            rec = *reinterpret_cast<void**>(rec);
            uint32_t arg = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(rec) + 4);
            SubmitRenderRecord(rec, g_contextEC29C4, 0, arg); // 0x00806C1F
            h = static_cast<uint8_t*>(holder);
            rec = *reinterpret_cast<void**>(h + 0x98);
            rec = *reinterpret_cast<void**>(rec);
            *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(rec) + 4) = 0; // 0x00806C2C
            *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(rec) + 8) = 0; // 0x00806C2F
            *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(rec) + 0x29) = 1; // 0x00806C32
        }
    };
    HolderReset::Run(self->field70);                      // 0x00806C0B
    HolderReset::Run(self->field74);                      // 0x00806C36
    HolderReset::Run(self->field78);                      // 0x00806C6B
    void* list = *reinterpret_cast<void**>(
        static_cast<uint8_t*>(self->field38) + 4);        // 0x00806C97
    if (list) {                                          // 0x00806C9C
        void* entry = *reinterpret_cast<void**>(
            static_cast<uint8_t*>(list) + 4);             // 0x00806C9E
        void** vt = *reinterpret_cast<void***>(entry);
        reinterpret_cast<void (*)(void*)>(vt[0x10 / 4])(entry); // 0x00806CA8
    }
    void* block = self->field170;                          // 0x00806CAA
    uint8_t ok = reinterpret_cast<uint8_t (*)(void*)>(
        *reinterpret_cast<void**>(static_cast<uint8_t*>(block) + 8))(&self->field170); // 0x00806CB9
    if (ok) {                                            // 0x00806CBE
        block = self->field170;                           // 0x00806CC0
        reinterpret_cast<void (*)(void*)>(
            *reinterpret_cast<void**>(static_cast<uint8_t*>(block) + 0x10))(&self->field170); // 0x00806CD1
    }
}
// @lift 008861C0
// @this edi   (the object is copied from ECX at entry)
// @class render::MaterialTree
// @extra 0x0 (the index table base is read without displacement)
// @branches 10
// @indirect 1   (vtable slot +0x18 on the table entry)
// @cc thiscall 1 (index at [ebp+8], ret 4)
//
// Recursive material lookup: walk the +0x158 tree for the index, keeping the
// last 1/3/5 result, then resolve the table entry at table + index*0x38. The
// entry's +0x40 byte gates a vtable +0x18 call; its result (or the kept code)
// is stored at table + index*0x38 + 0x34.
uint8_t FindMaterialTree(MaterialTree* self, uint32_t index)
{
    void* node = *reinterpret_cast<void**>(self->tree158); // 0x008861CB/D1
    uint32_t entry = *reinterpret_cast<uint32_t*>(
        static_cast<uint8_t*>(node) + index * 2 * 8 + 4);   // 0x008861D7
    uint8_t code = 2;                                       // 0x008861DB
    if (entry != 0xFFFFFFFFu) {                             // 0x008861E0
        do {
            uint8_t result = FindMaterialTree(self, entry);  // 0x008861E5
            if (result == 1 || result == 3 || result == 5)   // 0x008861EA..F4
                code = result;                              // 0x008861F6
            node = *reinterpret_cast<void**>(self->tree158); // 0x008861F8/FE
            entry = *reinterpret_cast<uint32_t*>(
                static_cast<uint8_t*>(node) + entry * 2 * 8 + 8); // 0x00886202
        } while (entry != 0xFFFFFFFFu);                     // 0x00886209
    }
    void* table = *reinterpret_cast<void**>(self);          // 0x0088620E
    uint32_t record = index * 0x38;                          // 8*index-index, x2 x2 x2
    uint32_t* slot = reinterpret_cast<uint32_t*>(
        static_cast<uint8_t*>(table) + record + 8);          // 0x00886224
    if (*slot) {                                            // 0x00886228
        void* object = *reinterpret_cast<void**>(slot);     // 0x0088622A
        if (static_cast<uint8_t*>(object)[0x40]) {           // 0x00886230
            if (code == 1 || code == 3 || code == 5)        // 0x00886232..3F
                goto store;
            void** vt = *reinterpret_cast<void***>(object);
            uint8_t result = reinterpret_cast<uint8_t (*)(void*)>(
                vt[0x18 / 4])(object);                       // 0x00886248
            table = *reinterpret_cast<void**>(self);         // 0x0088624A
            code = result;                                  // 0x0088624C
            *reinterpret_cast<uint8_t*>(
                static_cast<uint8_t*>(table) + record + 0x34) = code; // 0x0088624F
            return code;                                    // 0x00886256 (EAX = result)
        }
    }
    code = 2;                                               // 0x00886259
store:
    table = *reinterpret_cast<void**>(self);                 // 0x0088625B
    *reinterpret_cast<uint8_t*>(
        static_cast<uint8_t*>(table) + record + 0x34) = code; // 0x0088625E
    return code;                                            // 0x00886263 al = bl
}
// @lift 008991A0
// @branches 3
// @indirect 0
// @cc cdecl 3 (three angles at [ebp+8]/[0xC]/[0x10], matrix in EAX, ret 0xC)
//
// Rotate the matrix by up to three angles: each is applied only when it is
// not exactly 0.0 (the x87 compare hands NaN through as non-zero). The three
// calls rotate the column pairs (1,2), (0,2) and (0,1) respectively.
Matrix4x3* RotateMatrixByEuler(Matrix4x3* self, float ax, float ay, float az)
{
    if (ax != 0.0f)                                      // 0x008991B4
        RotateMatrixColumns12(self, ax);                  // 0x008991BA
    if (ay != 0.0f)                                      // 0x008991D1
        RotateMatrixColumns02(self, ay);                  // 0x008991D7
    if (az != 0.0f)                                      // 0x008991EE
        RotateMatrixColumns01(self, az);                  // 0x008991F4
    return self;                                        // 0x008991F9
}
// Element fetch shared by the range-copy helpers: pre-decrement the index,
// resolve the array's impl, clamp to the base index and return table[index].
// The adjusted index is written back to the caller's slot.
static IterElem* TakeElement(IndexedArray* array, uint32_t& index)
{
    --index;                                             // 0x00898B74 / 0x00898B93
    uint8_t* impl = static_cast<uint8_t*>(array->impl);
    if (impl)                                            // 0x00898B7A
        impl = *reinterpret_cast<uint8_t**>(impl);
    uint32_t base = *reinterpret_cast<uint32_t*>(impl + 8); // 0x00898B7E
    if (index >= base)                                   // 0x00898B83
        index -= base;                                   // 0x00898B85
    uint32_t* table = reinterpret_cast<uint32_t*>(impl + 4); // 0x00898B87
    return reinterpret_cast<IterElem*>(table[index]);    // 0x00898B8A
}
// @lift 00898B60
// @this ebx
// @class render::IterPair
// @extra 0x0 (ptr and field4 are written without displacement)
// @branches 8
// @indirect 0
// @cc cdecl 6 (out [ebp+8], end [ebp+0x14], src [ebp+0x18], srcIndex [ebp+0x20],
//              dst [ebp+0x24], dstIndex [ebp+0x2C]; ret 0)
//
// Copy elements from one chunked array to another while the source index runs
// down to the end index, then publish the destination handle: the impl pointer
// at +0 (locked through the AAA538 table when the impl is null), the index at
// +8, and +4 always cleared.
IterPair* CopyRangeElements(IterPair* out, uint32_t endIndex, IndexedArray* src,
                            uint32_t srcIndex, IndexedArray* dst, uint32_t dstIndex)
{
    while (endIndex != srcIndex) {                        // 0x00898B6A / D5
        IterElem* from = TakeElement(src, srcIndex);       // 0x00898B71..8A
        IterElem* to = TakeElement(dst, dstIndex);         // 0x00898B8D..A9
        to->field0 = from->field0;                         // 0x00898BAC
        to->field4 = from->field4;                         // 0x00898BB0
        to->field8 = from->field8;                         // 0x00898BB8
        CopyStringRange(&to->fieldC, &from->fieldC, 0, -1); // 0x00898BC7
        to->field28 = from->field28;                       // 0x00898BCC
    }
    void* target = dst;                                   // 0x00898BDC
    out->ptr = nullptr;                                   // 0x00898BDF
    out->field4 = nullptr;                                // 0x00898BE5
    if (target) {                                        // 0x00898BEE
        void* impl = *reinterpret_cast<void**>(target);    // 0x00898BF0
        if (impl) {                                       // 0x00898BF4
            out->ptr = impl;                              // 0x00898C18
            out->index = dstIndex;                        // 0x00898C1A
            return out;                                   // 0x00898C1D
        }
        TableAAA538Set(reinterpret_cast<u32*>(&out), 3);   // 0x00898BFB
        TableAAA538Lookup(reinterpret_cast<u32*>(&out));   // 0x00898C03
    }
    out->index = dstIndex;                                // 0x00898C0B
    return out;                                           // 0x00898C0E
}
// @lift 00898C30
// @this ebx
// @class render::IterPair
// @extra 0x0 (ptr and field4 are written without displacement)
// @branches 8
// @indirect 0
// @cc cdecl 6 (out [ebp+8], src [ebp+0xC], end [ebp+0x14], start [ebp+0x20],
//              dst [ebp+0x24], dstIndex [ebp+0x2C]; ret 0)
//
// Forward variant of CopyRangeElements: copy elements while the incrementing
// end index differs from the fixed start index, then publish the destination
// handle exactly like 0x00898B60.
IterPair* CopyRangeElementsForward(IterPair* out, IndexedArray* src, uint32_t endIndex,
                                   uint32_t startIndex, IndexedArray* dst, uint32_t dstIndex)
{
    while (endIndex != startIndex) {                       // 0x00898C3D / AC
        uint8_t* impl = static_cast<uint8_t*>(src->impl);  // 0x00898C44
        if (impl)                                        // 0x00898C49
            impl = *reinterpret_cast<uint8_t**>(impl);
        uint32_t base = *reinterpret_cast<uint32_t*>(impl + 8); // 0x00898C51
        if (startIndex >= base)                           // 0x00898C56
            startIndex -= base;                          // 0x00898C58
        uint8_t* dimpl = static_cast<uint8_t*>(dst->impl); // 0x00898C5A
        if (dimpl)                                       // 0x00898C5F
            dimpl = *reinterpret_cast<uint8_t**>(dimpl);
        uint32_t dbase = *reinterpret_cast<uint32_t*>(dimpl + 8); // 0x00898C63
        if (dstIndex >= dbase)                            // 0x00898C68
            dstIndex -= dbase;                           // 0x00898C6A
        IterElem* from = reinterpret_cast<IterElem**>(
            *reinterpret_cast<uint32_t*>(impl + 4))[startIndex]; // 0x00898C6F
        IterElem* to = reinterpret_cast<IterElem**>(
            *reinterpret_cast<uint32_t*>(dimpl + 4))[dstIndex]; // 0x00898C75
        to->field0 = from->field0;                         // 0x00898C7A
        to->field4 = from->field4;                         // 0x00898C81
        to->field8 = from->field8;                         // 0x00898C90
        CopyStringRange(&to->fieldC, &from->fieldC, 0, -1); // 0x00898C93
        to->field28 = from->field28;                       // 0x00898C9B
        ++endIndex;                                       // 0x00898CA4
        ++dstIndex;                                       // 0x00898CA5
    }
    out->ptr = nullptr;                                   // 0x00898CB6
    out->field4 = nullptr;                                // 0x00898CBC
    if (dst) {                                            // 0x00898CC3
        void* impl = *reinterpret_cast<void**>(dst);       // 0x00898CC7
        if (impl) {                                       // 0x00898CCB
            out->ptr = impl;                              // 0x00898CEC
            out->index = dstIndex;                        // 0x00898CEE
            return out;
        }
        TableAAA538Set(reinterpret_cast<u32*>(&out), 3);   // 0x00898CD2
        TableAAA538Lookup(reinterpret_cast<u32*>(&out));   // 0x00898CDA
    }
    out->index = dstIndex;                                // 0x00898CEE
    return out;                                           // 0x00898CF1
}
}
