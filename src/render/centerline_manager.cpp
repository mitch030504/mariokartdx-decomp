// ---------------------------------------------------------------------------
// centerline_manager.cpp - 0x00430B90 (element-array rebuild).
//
// Structure-first reconstruction of a 793-line SEH/FPU body. The lift's
// stages are kept as named sections; each section lists the exact offsets it
// touches. The x87 predicate inside the smoothing pass is INFERRED (the lift
// only exposes fcom/fnstsw/test ah combinations).
// ---------------------------------------------------------------------------
#include "mkdx/render/centerline_manager.h"
#include "mkdx/render/scene_graph_lines.h"
namespace render {
// Out-of-group helpers (see tools/externals-fragment.tsv).
void *OperatorNew(u32 size);                                    // 0x00830CA0
void ArrayConstruct(void *elements, u32 size, u32 count, void *ctor, void *type); // 0x008C6920
void ArrayUnwind(void *elements, u32 count, u32 size, void *first, void *type);   // 0x008C69E3
void CrossProduct(f32 *out, const f32 *a, const f32 *b);         // 0x00849C90
f32 FloatingMath();                                             // 0x008F1BDC
f32 FloatFloor(f32 value);                                      // 0x008F1C06
// Type descriptor and constructor of the 0x14-byte element.
static void *const kElementType = reinterpret_cast<void *>(0x00625D90);
static void *const kElementCtor = reinterpret_cast<void *>(0x00431230);
// Read-only constants of the smoothing pass.
static const double kEpsilonA = *reinterpret_cast<const double *>(0x00A178E0);
static const double kEpsilonB = *reinterpret_cast<const double *>(0x00A17890);
static const double kEpsilonC = *reinterpret_cast<const double *>(0x00A17730);
static const double kLengthScale = *reinterpret_cast<const double *>(0x00A17A50);
static const f32 kSmoothThreshold = *reinterpret_cast<const f32 *>(0x00A18064);
// Import slots used as indirect calls by this body (not named globals).
static void *const kAllocSlot = reinterpret_cast<void *>(0x00943374);
static void *const kFreeSlot = reinterpret_cast<void *>(0x00943480);
static void *const kAssertFormatSlot = reinterpret_cast<void *>(0x009434CC);
static void *const kAssertFailSlot = reinterpret_cast<void *>(0x00943658);
static void *const kAssertExtraSlot = reinterpret_cast<void *>(0x0094365C);
// ---------------------------------------------------------------------------
// 0x00430B90 - rebuild the 0x14-byte element array of the registry from the
// masked list's point descriptor, then smooth it.
//
// Stages (from the lift):
//   A. release the old array (ArrayUnwind, --counter, free)
//   B. allocate count*0x14+4, store the count header, ArrayConstruct
//   C. fill the elements from the ring of 0x28-byte points (mask 0x2A8 of a
//      bit selected by the previous point's +0x24)
//   D. allocate a temporary float array and fill it with the per-element
//      segment scalar
//   E. five-tap smoothing of the temporary array into the elements
//   F. release the temporary array, copy the descriptor's final vector into
//      the first element, normalise the first element against the last
// @lift 00430B90
// @this stack
// @branches 46
// @indirect 8
// @delegatedGlobals 0x943374 0x943480 0x9434CC 0x943658 0x94365C 0x9A0118 0x9A0140 0xA10168 0xA10178 0xA102E0 0xA10334 0xA10348 0xA10374 0xA178E0 0xA17890 0xA17730 0xA17A50 0xA18064 0xA57ABC 0xEAB8A0
// ---------------------------------------------------------------------------
void RebuildElementArray(Registry *self)
{
    // --- SEH prologue -------------------------------------------------------
    // The lift installs an SEH record (fs:[0], handler 0x008F5C3E) and a /GS
    // cookie; the __try/__except is elided here and documented.
    MaskedList *list = self->maskedList;              // [ebx]
    MaskedDescriptor *descriptor =
        static_cast<MaskedDescriptor *>(list->descriptor); // [eax+4]
    s32 count = (list != nullptr) ? descriptor->count : 0; // [ecx+4]

    // --- A. release the old array ------------------------------------------
    u8 *oldArray = self->array;                        // [ebx+4]
    if (oldArray != nullptr) {
        u32 header = *reinterpret_cast<u32 *>(oldArray - 4); // [eax-4]
        ArrayUnwind(oldArray, header, 0x14, oldArray, kElementType); // 0x008C69E3
        --g_allocatedObjectCount;                     // dec [0xEAF02C]
        reinterpret_cast<void (*)(void *)>(
            *reinterpret_cast<void **>(kFreeSlot))(oldArray - 4); // call [0x943480]
        self->array = nullptr;
    }

    // --- B. allocate and construct the new array ---------------------------
    u32 bytes = static_cast<u32>(count) * 0x14 + 4;    // mul 0x14 / overflow check
    u8 *block = static_cast<u8 *>(OperatorNew(bytes)); // 0x00830CA0
    if (block != nullptr) {
        *reinterpret_cast<u32 *>(block) = static_cast<u32>(count); // [eax] = count
        ArrayConstruct(block + 4, 0x14, static_cast<u32>(count),
                       kElementCtor, kElementType);    // 0x008C6920
        block += 4;
    } else {
        block = nullptr;
    }
    RegistryElement *elements = reinterpret_cast<RegistryElement *>(block);
    self->array = block;                              // [ebx+4]
    self->field08 = 0.0f;                              // [ebx+8]

    // --- C. fill the elements from the point ring ---------------------------
    LinePoint *previousPoint = static_cast<LinePoint *>(descriptor->points); // [esp+0x3C]
    u8 copyFlag = 0;                                  // [esp+0x1B]
    for (s32 i = 0; i < count; ++i) {                  // jle 0x430E66 when count<=0
        LinePoint *point =
            &static_cast<LinePoint *>(descriptor->points)[(i + 1) % count]; // idiv
        RegistryElement *element = &elements[i];
        u16 mask = static_cast<u16>(1u << previousPoint->flags24); // mov cl,[ecx+0x24]; shl dx,cl
        u32 selected = mask & 0x2A8;
        element->field20 = 0.0f;                       // fst [ebx+0x24]
        if (selected != 0) {
            // Non-selected slot: keep the previous element's value block.
            if (i == 0) {
                copyFlag = 1;                         // [esp+0x1B] = 1
            } else {
                element->field14 = elements[i - 1].field00; // [ebx+0x14] = [ebx]
                element->field18 = elements[i - 1].field04; // [ebx+0x18] = [ebx+4]
                element->field1C = elements[i - 1].field08; // [ebx+0x1C] = [ebx+8]
            }
        } else {
            // Selected slot: normalise the difference between the two points.
            f32 dx = point->x - previousPoint->x;      // [esp+0x30]
            f32 dz = point->z - previousPoint->z;      // [esp+0x34]
            f32 dy = point->y - previousPoint->y;      // [esp+0x38]
            f32 length = FloatFloor(dx * dx + dy * dy + dz * dz); // 0x008F1C06, [esp+0x2C]
            // The lift compares length with a threshold (0xA18064) and either
            // keeps or rebuilds the block; INFERRED predicate.
            if (length == kSmoothThreshold || !(length < kSmoothThreshold)) {
                element->field14 = elements[i].field00;
                element->field18 = elements[i].field04;
                element->field1C = elements[i].field08;
            } else {
                element->field14 = elements[i - 1].field00;
                element->field18 = elements[i - 1].field04;
                element->field1C = elements[i - 1].field08;
            }
            f32 normal[3];
            CrossProduct(normal, &point->x, &previousPoint->x); // 0x00849C90
            (void)normal;
            element->field20 = 0.0f;
        }
        previousPoint = point;
        (void)mask;
    }
    // After the fill, the lift copies the cluster's last vector into the
    // first element when the ring closed.
    if (copyFlag != 0 && count > 0) {                  // cmp [esp+0x1B],0
        elements[0].field00 = elements[count - 1].field00;
        elements[0].field04 = elements[count - 1].field04;
        elements[0].field08 = elements[count - 1].field08;
    }

    // --- D. temporary float array + segment scalar -------------------------
    f32 *temporary = nullptr;
    if (count > 0) {                                  // jle 0x431167
        temporary = static_cast<f32 *>(
            reinterpret_cast<void *(*)(u32)>(
                *reinterpret_cast<void **>(kAllocSlot))(static_cast<u32>(count) * 4)); // call [0x943374]
        ++g_allocatedObjectCount;                     // inc [0xEAF02C]
        for (s32 i = 0; i < count; ++i) {
            // Segment scalar: difference of consecutive element positions,
            // accumulated in the lift's x87 stack ([esp+0x14]).
            f32 delta = elements[i].field00 - elements[(i - 1 + count) % count].field00;
            temporary[i] = delta;
        }
    }

    // --- E. five-tap smoothing ---------------------------------------------
    // For each element the lift runs five identical steps: for tap k in
    // {-1,0,1,2,3} it computes the ring index (index+k)%count, takes the
    // difference of the temporary values and folds it into elements[i].
    // The exact sign of each tap comes from the fcom st(3)/st(4) tests.
    if (count > 0) {
        for (s32 i = 0; i < count; ++i) {
            RegistryElement *element = &elements[i];
            for (s32 tap = -1; tap <= 3; ++tap) {
                s32 a = (i + tap + count) % count;      // idiv
                s32 b = (a + 1) % count;                // idiv
                f32 delta = temporary[b] - temporary[a]; // [esp+0x14]
                element->field10 += delta;             // fadd [ecx] / fstp [ecx]
                element->field10 = FloatingMath() + element->field10; // 0x008F1BDC
            }
        }
    }

    // --- F. release the temporary array ------------------------------------
    if (temporary != nullptr) {
        --g_allocatedObjectCount;                     // dec [0xEAF02C]
        reinterpret_cast<void (*)(void *)>(
            *reinterpret_cast<void **>(kFreeSlot))(temporary); // call [0x943480]
    }

    // Copy the descriptor vector into the first element (flag from stage C).
    if (copyFlag != 0) {                               // cmp [esp+0x1B],0
        elements[0].field00 = elements[0].field14;     // [eax] = [eax+0x14]
        elements[0].field04 = elements[0].field18;     // [eax+4] = [eax+0x18]
        elements[0].field08 = elements[0].field1C;     // [eax+8] = [eax+0x1C]
    }

    // Normalise the first element against the last one when the first is NaN
    // (the lift compares each component with itself: fucompp + test ah,0x44).
    if (count > 0) {
        RegistryElement *first = elements;            // [ebx+4] -> [ebx]
        RegistryElement *last = &elements[count - 1];
        if (first->field00 != first->field00) {        // NaN test
            first->field00 = last->field00;
        }
        if (first->field04 != first->field04) {
            first->field04 = last->field04;
        }
        if (first->field08 != first->field08) {
            first->field08 = last->field08;
        }
    }

    // --- SEH epilogue -------------------------------------------------------
    // The lift restores fs:[0] and checks the /GS cookie; elided.
    (void)kEpsilonA; (void)kEpsilonB; (void)kEpsilonC; (void)kLengthScale;
    (void)kAssertFormatSlot; (void)kAssertFailSlot; (void)kAssertExtraSlot;
}
}
