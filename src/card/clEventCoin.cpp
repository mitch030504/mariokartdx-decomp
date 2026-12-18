// ---------------------------------------------------------------------------
// clEventCoin.cpp - coin race event. See include/mkdx/card/clEventCoin.h.
//
// The clEvent base (0x4A0 bytes) owns the event bitset at +0x480 and the
// draw-object pointers; clEventCoin only adds the attract target +0x4A0 and
// its accumulated distance +0x4A4.
// ---------------------------------------------------------------------------
#include "mkdx/card/clEventCoin.h"
// ---------------------------------------------------------------------------
// Draw-stack slots 6-9 (0x00691B70 / 0x00691C20 / 0x00691CD0 / 0x00691D80).
//
// Each slot attaches the shared draw object to the event (+0x47C), validates
// the 16-float draw matrix at +0x7C, visits the three draw-tree nodes through
// their vtables, then runs its own clEvent vtable cleanup and clears +0x47C.
// The four bodies differ only in the pushed source line and the cleanup entry.
// ---------------------------------------------------------------------------
extern const char g_eventCoinFile[];   // 0x009D89DC  "..\Game\Event\Contents\EventCoin.cpp"
// Sends one vtable slot to one draw-tree node. Vtable offsets are byte
// offsets in the lifted body (0xE8, 0x5C, 0x54).
static void VisitDrawNode(DrawNode *node, uint32_t slot, float *matrix)
{
    if (node == nullptr)
        return;
    void **vtable = *reinterpret_cast<void ***>(node);
    if (matrix != nullptr)
        ((void (*)(DrawNode *, float *)) vtable[slot / 4])(node, matrix);
    else
        ((void (*)(DrawNode *)) vtable[slot / 4])(node);
}
// ---------------------------------------------------------------------------
// Global event registry helpers.
// ---------------------------------------------------------------------------
// 0x00691E30 - append a copy of *pos to the global event-pointer array.
// @lift 00691E30
// @this none (the element to append arrives in EAX as a pointer)
// @branches 6
// @indirect 0
void AppendEventCopy(clEvent **pos)
{
    clEvent **end = g_eventListEnd;
    if (pos >= end || g_eventListBegin > pos) {
        // out-of-range position: append the element itself
        if (end == g_eventListCapacity)
            GrowEventVector();                 // 0x00691EB0
        end = g_eventListEnd;
        if (end != nullptr) {
            *end = *pos;
            end = g_eventListEnd;
        }
        g_eventListEnd = end + 1;
        return;
    }

    uint32_t index = static_cast<uint32_t>(pos - g_eventListBegin);
    if (end == g_eventListCapacity) {
        GrowEventVector();                     // 0x00691EB0
        end = g_eventListEnd;
    }
    if (end != nullptr) {
        *end = g_eventListBegin[index];
        end = g_eventListEnd;
    }
    g_eventListEnd = end + 1;
}
// 0x00691750 - lazily create the shared coin draw object at 0x00EAEE2C.
// @lift 00691750
// @this none
// @branches 3
// @indirect 0
void EnsureCoinDrawObject()
{
    if (g_coinDrawObj != nullptr)
        return;

    uint32_t *obj = static_cast<uint32_t *>(guest_new(0x228));
    if (obj != nullptr) {
        obj[0] = 0;
        obj[1] = 0;
        obj[2] = 0;
        obj[3] = 0;
        *reinterpret_cast<uint16_t *>(obj + 6) = 1;
        obj[7] = 0;
    }
    g_coinDrawObj = reinterpret_cast<clDrawObj *>(obj);

    // 0x00847AC0: (name, path, 0x46, 0, 1, null, drawObj). No null check on the
    // allocation result in the lift - preserved.
    LoadCoinDrawObject(0x009BB03C, 0x009BB088, 0x46, 0, 1, nullptr, obj);

    uint32_t *owner = *reinterpret_cast<uint32_t **>(g_coinDrawObj);
    if (owner != nullptr)
        owner[0x134 / 4] = 4;
}
// ---------------------------------------------------------------------------
// clEventCoin
// ---------------------------------------------------------------------------
// 0x006913F0 - set the event-active bit 13 and store a position.
// @lift 006913F0
// @this esi   (esi = ecx at entry)
// @class clEventCoin
// @branches 0
// @indirect 0
// @delegated 0x480,0x484 (SetFlagBit)
void clEventCoin::PlaceAt(const float pos[3])
{
    SetFlagBit(13);
    translation_48_x = pos[0];
    translation_48_y = pos[1];
    translation_48_z = pos[2];
}
// 0x00691430 - vtable slot 21: initialise the coin event.
// @lift 00691430
// @this esi
// @class clEventCoin
// @branches 0
// @indirect 1
// @delegated 0x480,0x484 (SetFlagBit)
// @extra 0x28,0x48,0x4C,0x50,0x48C (string copy and float stores; not counted by the integer field extractor)
void clEventCoin::Init()
{
    g_stringFormat(event_name, sizeof(event_name), "COIN");   // 0x009D89D4

    translation_48_x = 16.0f;    // 0x00A17C78
    translation_48_y = 16.0f;
    translation_48_z = 16.0f;

    model_path_474 = 0;
    motion_path_478 = 0;
    state_3cc = 4;

    SetFlagBit(13);
    SetFlagBit(1);
    SetFlagBit(2);
    SetFlagBit(4);
    SetFlagBit(5);
    SetFlagBit(8);
    SetFlagBit(0x12);

    param_48c = 12261264.0f;     // 0x00A17C98
}
// 0x00691560 - constructor. The guest ABI passes the object on the stack and
// returns it in EAX (`ret 4`), so the body is written as a normal constructor:
// the caller does `push obj; call ctor`.
// @lift 00691560
// @this ebx   (ebx = [ebp+8]: the object is passed on the stack)
// @class clEventCoin
// @branches 2
// @indirect 1
// @extra 0x4A4 (float store; the field extractor only counts integer rd/wr)
clEventCoin::clEventCoin() : clEvent() {
    p_attract_target = 0;        // +0x4A0
    attract_accum_dist = 0.0f;   // +0x4A4

    if (g_eventCount == 0 && g_eventListBegin != g_eventListEnd) {
        // The lifted size argument is (end - end), i.e. zero; preserved as-is.
        g_memmove(g_eventListBegin, g_eventListEnd, 0);
        g_eventListEnd = g_eventListBegin;
    }
    ++g_eventCount;

    clEvent *self = this;
    AppendEventCopy(&self);     // 0x00691E30
}
// 0x00691610 - MSVC scalar deleting destructor (vtable slot 0).
// @lift 00691610
// @this esi   (esi = ecx at entry)
// @class clEventCoin
// @branches 1
// @indirect 1
void *clEventCoin::Release(bool deleteThis)
{
    this->~clEventCoin();
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// 0x00691640 - destructor body: unregister from the event registry, drop the
// shared draw object when it was the last event, then run the clEvent dtor.
// @lift 00691640
// @this ebx
// @class clEventCoin
// @branches 6
// @indirect 3
clEventCoin::~clEventCoin()
{
    --g_eventCount;
    draw_object = nullptr;

    // erase this from the global event-pointer array
    clEvent **first = g_eventListBegin;
    clEvent **last = g_eventListEnd;
    clEvent **found = first;
    while (found != last && *found != this)
        ++found;
    if (found != last) {
        g_memmove(found, found + 1, (last - found - 1) * sizeof(clEvent *));
        g_eventListEnd = last - 1;
    }

    if (g_eventCount == 0) {
        if (g_coinDrawObj != nullptr) {
            ReleaseDrawObjectBuffers(g_coinDrawObj);   // 0x00847CA0
            --g_liveBlockCount;
            g_free(g_coinDrawObj);
            g_coinDrawObj = nullptr;
        }
        if (g_eventListBegin != g_eventListEnd) {
            g_memmove(g_eventListBegin, g_eventListEnd, 0);
            g_eventListEnd = g_eventListBegin;
        }
    }

    this->clEvent::~clEvent();   // 0x0069ACD0 (explicit in the lift)
}
// 0x006917C0 - vtable slot 16: is the coin event shown?
// @lift 006917C0
// @this ecx
// @class clEventCoin
// @branches 4
// @indirect 1
// @delegated 0x480,0x484 (TestFlagBit)
bool clEventCoin::IsShown()
{
    if (TestFlagBit(10))
        return true;
    if (g_coinDrawObj == nullptr)
        return false;
    void *owner = g_coinDrawObj->owner_object;
    if (owner == nullptr)
        return true;
    void *ownerVtable = *reinterpret_cast<void **>(owner);
    return ((bool (*)(void *)) reinterpret_cast<void **>(ownerVtable)[0x1C / 4])(owner);
}
// @lift 00691B70
// @this ebx   (ebx = ecx at entry)
// @class clEventCoin
// @branches 6
// @indirect 5
// @extra 0x7C (the matrix address is taken with lea)
void clEventCoin::DrawSlot6()
{
    draw_object = g_coinDrawObj;
    if (draw_object != nullptr) {
        MatrixNanCheckMessageBox(matrix_7C, g_eventCoinFile, 0x119); // 0x008386E0
        VisitDrawNode(draw_object->owner_object, 0xE8, matrix_7C);
        VisitDrawNode(draw_object->node1, 0xE8, matrix_7C);
        VisitDrawNode(draw_object->node2, 0x5C, matrix_7C);
        VisitDrawNode(draw_object->owner_object, 0x54, nullptr);
        VisitDrawNode(draw_object->node1, 0x54, nullptr);
    }
    CleanupDrawA();     // 0x0069AD70
    draw_object = nullptr;
}
// @lift 00691C20
// @this ebx   (ebx = ecx at entry)
// @class clEventCoin
// @branches 6
// @indirect 5
// @extra 0x7C (the matrix address is taken with lea)
void clEventCoin::DrawSlot7()
{
    draw_object = g_coinDrawObj;
    if (draw_object != nullptr) {
        MatrixNanCheckMessageBox(matrix_7C, g_eventCoinFile, 0x129); // 0x008386E0
        VisitDrawNode(draw_object->owner_object, 0xE8, matrix_7C);
        VisitDrawNode(draw_object->node1, 0xE8, matrix_7C);
        VisitDrawNode(draw_object->node2, 0x5C, matrix_7C);
        VisitDrawNode(draw_object->owner_object, 0x54, nullptr);
        VisitDrawNode(draw_object->node1, 0x54, nullptr);
    }
    CleanupDrawB();     // 0x0069ADE0
    draw_object = nullptr;
}
// @lift 00691CD0
// @this ebx   (ebx = ecx at entry)
// @class clEventCoin
// @branches 6
// @indirect 5
// @extra 0x7C (the matrix address is taken with lea)
void clEventCoin::DrawSlot8()
{
    draw_object = g_coinDrawObj;
    if (draw_object != nullptr) {
        MatrixNanCheckMessageBox(matrix_7C, g_eventCoinFile, 0x139); // 0x008386E0
        VisitDrawNode(draw_object->owner_object, 0xE8, matrix_7C);
        VisitDrawNode(draw_object->node1, 0xE8, matrix_7C);
        VisitDrawNode(draw_object->node2, 0x5C, matrix_7C);
        VisitDrawNode(draw_object->owner_object, 0x54, nullptr);
        VisitDrawNode(draw_object->node1, 0x54, nullptr);
    }
    CleanupDrawC();     // 0x0069AE50
    draw_object = nullptr;
}
// @lift 00691D80
// @this ebx   (ebx = ecx at entry)
// @class clEventCoin
// @branches 6
// @indirect 5
// @extra 0x7C (the matrix address is taken with lea)
void clEventCoin::DrawSlot9()
{
    draw_object = g_coinDrawObj;
    if (draw_object != nullptr) {
        MatrixNanCheckMessageBox(matrix_7C, g_eventCoinFile, 0x14A); // 0x008386E0
        VisitDrawNode(draw_object->owner_object, 0xE8, matrix_7C);
        VisitDrawNode(draw_object->node1, 0xE8, matrix_7C);
        VisitDrawNode(draw_object->node2, 0x5C, matrix_7C);
        VisitDrawNode(draw_object->owner_object, 0x54, nullptr);
        VisitDrawNode(draw_object->node1, 0x54, nullptr);
    }
    CleanupDrawD();     // 0x0069AEE0
    draw_object = nullptr;
}
// 0x0069A160 - dispatch the current entry: entry = entry_array + index*0x44,
// then tail-call the entry's vtable slot 8.
// @lift 0069A160
// @this ecx
// @class clEventCoin
// @branches 1
// @indirect 0   (the tail `jmp eax` is a dispatch_jmp, not counted by the checker)
// @extra 0x3E4,0x3EC (accesses use c->ecx directly, which the extractor does not normalize)
void clEventCoin::DispatchEntry()
{
    if (entry_array != 0) {
        uint32_t *entry = reinterpret_cast<uint32_t *>(
            entry_array + entry_index * 0x44);
        void **entryVtable = *reinterpret_cast<void ***>(entry);
        ((void (*)(uint32_t *)) entryVtable[0x20 / 4])(entry);
    }
}
// ---------------------------------------------------------------------------
// Draw-matrix construction (0x0069B8C0).
//
// The helpers are outside this batch; their names state only what their lifts
// show: 0x00837920 fills a 4x4 with a scale, 0x00837FE0/0x00838050/0x008380C0
// each build one rotation matrix from an angle (axis order inferred from the
// X,Y,Z call order, not proven here), 0x005E3EB0 multiplies two 4x4 matrices
// and stores the 16 floats back into the matrix passed in EAX, and 0x008379F0
// assigns a matrix to a target object.
// ---------------------------------------------------------------------------
float *MatrixRotationX(float angle);                    // 0x00837FE0
float *MatrixRotationY(float angle);                    // 0x00838050
float *MatrixRotationZ(float angle);                    // 0x008380C0
void MatrixScale(float *matrix, float x, float y, float z); // 0x00837920
void MatrixMultiplyInPlace(float *out, const float *rhs);   // 0x005E3EB0
void MatrixAssign(void *target, float *matrix);             // 0x008379F0
// 0x0069B8C0 - rebuild +0x7C from a uniform scale and three angles, then assign
// it to the target. Guarded by event bit 14.
// @lift 0069B8C0
// @this ecx
// @class clEvent
// @branches 1
// @indirect 0
// @delegated 0x480,0x484 (TestFlagBit)
// @extra 0x7C (address taken with lea; the stores are floats)
void clEvent::BuildDrawMatrix(void *target, const float angles[3], float scale)
{
    if (!TestFlagBit(14))
        return;

    for (int i = 0; i < 16; ++i)
        matrix_7C[i] = (i % 5 == 0) ? 1.0f : 0.0f;

    MatrixScale(matrix_7C, scale, scale, scale);
    MatrixMultiplyInPlace(matrix_7C, MatrixRotationX(angles[0]));
    MatrixMultiplyInPlace(matrix_7C, MatrixRotationY(angles[1]));
    MatrixMultiplyInPlace(matrix_7C, MatrixRotationZ(angles[2]));
    MatrixAssign(target, matrix_7C);
}
// ---------------------------------------------------------------------------
// Attract-target subsystem (0x00691810 / 0x006919A0 / 0x00691A70).
//
// The coin event latches onto a nearby object exposed by 0xEAEE90, then
// moves its own position (+0x30) toward that object's +0x354 vector while the
// accumulated distance (+0x4A4) lasts. Field of the candidate object are
// named only by offset: it is not an object of this class.
// ---------------------------------------------------------------------------
// 0x00691810 - vtable slot 5: per-frame update. The frame delta is first fed
// into the shared draw object's nodes (only while this event is the last one
// registered), then the attract animation advances.
// @lift 00691810
// @this edi   (edi = ecx at entry)
// @class clEventCoin
// @branches 8
// @indirect 4
// @extra 0x0 (the vtable word itself is read without an offset)
void clEventCoin::Update(float delta)
{
    if (g_coinDrawObj == nullptr)
        return;

    if (g_eventListEnd[-1] == this) {
        if (g_coinDrawObj->flag_19 != 0 && g_coinDrawObj->node2 != nullptr) {
            void **nodeVtable = *reinterpret_cast<void ***>(g_coinDrawObj->node2);
            ((void (*)(void *, float, int)) nodeVtable[0x10 / 4])(
                g_coinDrawObj->node2, delta, 0);
        }
        if (g_coinDrawObj->owner_object != nullptr) {
            void **ownerVtable = *reinterpret_cast<void ***>(g_coinDrawObj->owner_object);
            ((void (*)(void *, float)) ownerVtable[0x28 / 4])(
                g_coinDrawObj->owner_object, delta);
        }
        if (g_coinDrawObj->node1 != nullptr) {
            void **node1Vtable = *reinterpret_cast<void ***>(g_coinDrawObj->node1);
            ((void (*)(void *, float)) node1Vtable[0x28 / 4])(
                g_coinDrawObj->node1, delta);
        }
    }

    void **eventVtable = *reinterpret_cast<void ***>(this);
    if (((bool (*)(clEventCoin *)) eventVtable[0x40 / 4])(this)) {
        UpdateAttractTarget();
        if (p_attract_target != 0)
            MoveTowardAttractTarget(delta);
    }
}
// 0x006919A0 - pick the attract target when none is set yet: ask the object at
// 0xEAEE90 for a candidate, require its +0xEC/+0xF0 bitset bit 0x33, its
// +0x68 vtable slot, an interface at +0x484 whose +0x24 id is 0x33, a small
// vertical distance and a distance inside the candidate radius at +0xC74.
// @lift 006919A0
// @this edi
// @class clEventCoin
// @branches 8
// @indirect 2
// @extra 0x30 (the position vector address is taken with lea)
void clEventCoin::UpdateAttractTarget()
{
    if (p_attract_target != 0)
        return;
    if (g_attractSource == nullptr)
        return;

    uint8_t *candidate = static_cast<uint8_t *>(
        ((void *(*)(void *)) (*reinterpret_cast<void ***>(g_attractSource))[0x20 / 4])(g_attractSource));
    if (candidate == nullptr)
        return;

    uint32_t *words = *reinterpret_cast<uint32_t **>(candidate + 0xEC);
    uint32_t bits = *reinterpret_cast<uint32_t *>(candidate + 0xF0);
    if ((words[0x33 / bits] & (1u << (0x33 % bits))) == 0)
        return;

    if (!((bool (*)(void *)) (*reinterpret_cast<void ***>(candidate))[0x68 / 4])(candidate))
        return;

    uint8_t *iface = *reinterpret_cast<uint8_t **>(candidate + 0x484);
    if (iface == nullptr || *reinterpret_cast<uint32_t *>(iface + 0x24) != 0x33)
        return;

    float dy = vec_30[1] - *reinterpret_cast<float *>(candidate + 0x358);
    float d = FloatAbs(dy);
    if (!(d < g_attractLimit))
        return;

    float radius = *reinterpret_cast<float *>(candidate + 0xC74);
    float distSq = Vec3DistanceSq(vec_30, reinterpret_cast<float *>(candidate + 0x354));
    if (radius * radius < distSq)
        return;

    p_attract_target = reinterpret_cast<uint32_t>(candidate);
}
// 0x00691A70 - advance the attract animation: the accumulated distance
// (+0x4A4) grows while the target reports active through its +0x68 slot, and
// decays (then drops the target) when it does not; the position (+0x30) moves
// toward the target's +0x354 by that distance.
// @lift 00691A70
// @this edi
// @class clEventCoin
// @branches 2
// @indirect 1
// @delegated 0x480,0x484 (SetFlagBit)
// @extra 0x30,0x4A4 (position address taken with lea; the accumulated distance is a float)
void clEventCoin::MoveTowardAttractTarget(float delta)
{
    delta = static_cast<float>(delta * g_attractDeltaScale);

    if (((bool (*)(void *)) (*reinterpret_cast<void ***>(p_attract_target))[0x68 / 4])(
            reinterpret_cast<void *>(p_attract_target))) {
        attract_accum_dist += delta;
    } else {
        attract_accum_dist *= static_cast<float>(g_attractDecay);
        if (delta < attract_accum_dist)
            return;
        p_attract_target = 0;
        attract_accum_dist = 0.0f;
        return;
    }

    float offset[3];
    Vec3Subtract(offset, vec_30,
                 reinterpret_cast<float *>(p_attract_target + 0x354));
    Vec3Length(offset);

    offset[0] *= attract_accum_dist;
    offset[1] *= attract_accum_dist;
    offset[2] *= attract_accum_dist;

    float result[3];
    Vec3Add(result, offset, vec_30);
    SetFlagBit(13);
    vec_30[0] = result[0];
    vec_30[1] = result[1];
    vec_30[2] = result[2];
}
