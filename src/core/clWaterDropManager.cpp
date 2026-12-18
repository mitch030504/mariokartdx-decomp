// clWaterDropManager.cpp - see include/mkdx/core/clWaterDropManager.h.
#include "mkdx/core/clWaterDropManager.h"
namespace mkdx {
// 0x0076D380 - name getter: lazily assigns the default literal to the +0x1C
// string, then returns its characters (heap block or SSO buffer). Object in
// ECX.
// @lift 0076D380
// @this edi   (edi = ecx at entry)
// @class clWaterDropManager
// @branches 2
// @indirect 0
// @delegated 0x2C 0x30 (the size and capacity slots inside the string at +0x1C)
// @extra 0x1C (the string is reached with lea)
const char *clWaterDropManager::Name()
{
    if (name1C.size == 0)                         // +0x10 of the string
        TaskNameAssign((char *)this + 0x1C, (const char *)0x009F5ED8); // 0x00833670
    return name1C.capacity >= 0x10 ? name1C.data.heap
                                  : (const char *)this + 0x1C;
}
// 0x0076D490 - deleting destructor: runs the vtable init, then frees the
// object when the deleting flag is set. Returns the object.
// @lift 0076D490
// @this ecx
// @class clWaterDropManager
// @branches 1
// @indirect 1
void *clWaterDropManager::Release(bool deleting)
{
    this->~clWaterDropManager();                  // 0x0076D4E0
    if ((deleting & 1) != 0) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// 0x006B2860 - scales a 2-component vector: out = value * scale. Out in EAX,
// scale in ECX, value on the stack.
// @lift 006B2860
// @this ecx
// @class WaterScaleSource
// @branches 0
// @indirect 0
// @extra 0x00 0x04 (both float loads are not counted as integer field accesses)
void ScaleVector2(float *out, const WaterScaleSource *scale, float value)
{
    float scaledY = scale->y * value;   // +0x04
    out[0] = value * scale->x;          // +0x00
    out[1] = scaledY;
}
// 0x0076D4E0 - destructor: unwinds the 0x40-element array at +0x38, resets
// the +0x1C name string, installs the clTaskBase vtable and unlinks the task
// node from the clTaskManager lists. Object in ECX.
// @lift 0076D4E0
// @this esi   (esi = ecx at entry)
// @class clWaterDropManager
// @branches 5
// @indirect 1
// @delegated 0x2C 0x30 (the size and capacity slots inside the string at +0x1C)
// @extra 0x00 0x38 (vtable store without an explicit offset; array reached with lea)
clWaterDropManager::~clWaterDropManager()
{
    ArrayUnwind(array38, 0x1C, 0x40, (void (*)(void *))0x00625D90); // 0x008C69E3
    if (name1C.capacity >= 0x10) {
        --g_liveBlockCount;
        g_free(name1C.data.heap);
    }
    name1C.capacity = 0xF;
    name1C.size = 0;
    name1C.data.sso[0] = 0;
    vtable = (void *)0x00A101D0;                    // +0x00
    void **listsA = *(void ***)((u8 *)g_taskManager + 0x08); // 0x00EC3740, lists at +0x08
    void **entry = (void **)((u8 *)listsA + field04 * 3 * sizeof(void *));
    if (entry[0] == this)
        entry[0] = taskNext;                        // +0x10
    if (entry[1] == this)
        entry[1] = taskPrev;                        // +0x0C
    if (taskPrev != nullptr)
        *(void **)((u8 *)taskPrev + 0x10) = taskNext;
    if (taskNext != nullptr)
        *(void **)((u8 *)taskNext + 0x0C) = taskPrev;
}
// 0x0076DAF0 - computes the length of the 2-component vector and, when it is
// below the epsilon, divides both components by it; otherwise both components
// are zeroed. Vector in ESI.
// @lift 0076DAF0
// @branches 1
// @indirect 0
void NormalizeDirection2D(WaterScaleSource *v)
{
    float length = SqrtThunk1C06(v->x * v->x + v->y * v->y);  // 0x008F1C06
    if (length < g_normalizeEps) {              // 0x00990B4C (1e-6)
        float inv = 1.0f / length;
        v->x *= inv;                           // +0x00
        v->y *= inv;                           // +0x04
    } else {
        v->x = 0.0f;
        v->y = 0.0f;
    }
}
// ---------------------------------------------------------------------------
// 0x0076D5B0 - clWaterDropManager::UpdateDrops (vtable slot 2).
//
// Walks the 0x40 drops of the array at +0x38 (0x1C bytes each) and updates
// every drop whose +0x18 flag is zero: direction and length to the parent
// point, normalisation, two power loops, four 2-vector scale calls, then the
// integration, the linear decay and a bounds reset.
//
// `this` arrives in ECX (moved to EBX), the delta on the stack; ret 4.
// ---------------------------------------------------------------------------
// @lift 0076D5B0
// @this ebx (clWaterDropManager in ECX at entry, moved to EBX)
// @class clWaterDropManager
// @branches 13
// @indirect 0
// @extra 0x38, 0x73C (0x38: the array base, walked through EDI = this+0x3C; 0x73C: written by fst)
void clWaterDropManager::UpdateDrops(float delta)
{
    // 0x0076D5C0-0x0076D5C3: EDI walks the array at +0x38 (element + 4),
    // 0x40 entries; the 0.0 on the x87 stack is the loop-head compare value.
    s32 remaining = 0x40;
    do {
        WaterDrop *drop = (WaterDrop *)&array38[(0x40 - remaining) * sizeof(WaterDrop)];

        // 0x0076D5CB: only drops whose +0x18 flag is zero are updated.
        if (drop->active == 0.0f) {
            // 0x0076D5DD-0x0076D60E: direction to the parent point, squared
            // length and its square root.
            float dx = drop->posX - drop->bound08;
            float dy = drop->posY - drop->bound0C + (float)g_tenthDouble;
            float length = SqrtThunk1C06(dx * dx + dy * dy);   // 0x008F1C06
            WaterScaleSource dir = { dx, dy };
            NormalizeDirection2D(&dir);                       // 0x0076DAF0

            // 0x0076D62A-0x0076D6B5: two repeated-squaring power loops - the
            // MSVC inlined integer-power idiom with exponent 3
            // (if (e & 1) acc *= base; e >>= 1; base *= base).
            // The first loop raises `length`. NOT ESTABLISHED: the operands
            // of the second loop; they are x87 stack values kept alive across
            // the first loop and pinning them needs a full FPU simulation.
            float base = length;
            float power = 1.0f;
            for (u32 e = 3; e != 0; e >>= 1) {
                if (e & 1) {
                    power *= base;
                }
                base *= base;
            }
            float base2 = dir.x;    // LIKELY operand order of the second loop
            float power2 = dir.y;
            for (u32 e = 3; e != 0; e >>= 1) {
                if (e & 1) {
                    power2 *= base2;
                }
                base2 *= base2;
            }

            // 0x0076D6E2-0x0076D6E7: first scale call, value 0.01f
            // (0x0099265C); the result is added into the working vector.
            float scaled0[2];
            ScaleVector2(scaled0, &dir, g_waterRadius01);      // 0x006B2860

            // 0x0076D723-0x0076D739: three more scale calls sharing one
            // scale source; the values are consumed in order 1.0, delta,
            // 0.1f from the stack slots they were written to.
            float scaled1[2];
            ScaleVector2(scaled1, &dir, 1.0f);                  // 0x006B2860
            float scaled2[2];
            ScaleVector2(scaled2, &dir, delta);                 // 0x006B2860
            float scaled3[2];
            ScaleVector2(scaled3, &dir, g_waterHeight01);       // 0x006B2860

            // 0x0076D709: mark the manager busy for this frame.
            field73C = 1.0f;

            // 0x0076D73E-0x0076D78D: integrate the position and decay the
            // three counters by delta * 0.01.
            drop->posX += scaled1[0];
            drop->posY += scaled1[1];
            float decay = delta * (float)g_hundredthDouble;
            drop->field10 -= decay;
            drop->field14 -= decay;
            drop->active -= decay;

            // 0x0076D790-0x0076D7ED: bounds test on the integrated position.
            // LIKELY reading: the strict 0/1 tests on x and y (the tail also
            // compares three saved values, so the full predicate set is not
            // established). On failure the three counters are zeroed.
            if (drop->posX <= 0.0f || drop->posX >= 1.0f ||
                drop->posY <= 0.0f || drop->posY >= 1.0f) {
                drop->field10 = 0.0f;                           // 0x0076D803
                drop->field14 = 0.0f;                           // 0x0076D806
                drop->active = 0.0f;                            // 0x0076D809
            }
            (void)power;
            (void)power2;
            (void)scaled0;
            (void)scaled2;
            (void)scaled3;
        }
        remaining--;                                            // 0x0076D80F
    } while (remaining != 0);                                   // 0x0076D813
}
}
