// clAbnmlCndBase.cpp - see include/mkdx/core/clAbnmlCndBase.h.
#include "mkdx/core/clAbnmlCndBase.h"
#include <cmath>
// Defined below; forward declared for the uses above.
static unsigned char CallVtSlot8(void *object);
static unsigned char CallVtSlot2C(void *object);
namespace mkdx {
// 0x00883A80 - returns the pointer at +0x04.
// @lift 00883A80
// @this ecx
// @class clAbnmlCndBase
// @branches 0
// @indirect 0
void *clAbnmlCndBase::GetField4()
{
    return field04;            // +0x04
}
// 0x00642590 - returns the +0x08 float of the parameter block, or 1.0 when
// the block is absent.
// @lift 00642590
// @this ecx
// @class clAbnmlCndBase
// @branches 1
// @indirect 0
float clAbnmlCndBase::GetParam8()
{
    if (field28 == nullptr)    // +0x28
        return 1.0f;
    return field28->field08;   // +0x08 of the block
}
// 0x006425A0 - returns the +0x10 float of the parameter block, or 1.0 when
// the block is absent.
// @lift 006425A0
// @this ecx
// @class clAbnmlCndBase
// @branches 1
// @indirect 0
float clAbnmlCndBase::GetParam10()
{
    if (field28 == nullptr)    // +0x28
        return 1.0f;
    return field28->field10;   // +0x10 of the block
}
// 0x00642200 - returns the negative part of (+0x14 - +0x0C): the difference
// when it is below zero, otherwise zero. Object in ECX.
// @lift 00642200
// @this ecx
// @class clAbnmlCndBase
// @branches 1
// @indirect 0
// @extra 0x0C 0x14 (float accesses are not counted by the checker)
float clAbnmlCndBase::GetNegativeDelta()
{
    float delta = limit14 - delta0C;    // +0x14 - +0x0C
    return delta < 0.0f ? delta : 0.0f;
}
// 0x00642C70 - normalises a parameter to 1/30 units: divides by 30.0, keeps
// non-positive values as they are, raises positive values below one to one,
// converts to a three-component value and stores it into the +0x950 block of
// the object reached through owner->+0xD0->+0x04->+0x0C.
// Two stack arguments (float, owner), ret 8.
// @lift 00642C70
// @branches 3
// @indirect 0
void clAbnmlCndBase::SetFromParam(float value, void *owner)
{
    float normalized = value / (float)g_abnmlDivisor30;  // 0x00A17748 = 30.0
    if (normalized > 0.0f && normalized < 1.0f)
        normalized = 1.0f;

    float components[3] = {};
    Sub40F960(components, normalized);              // 0x0040F960

    void *block = *(void **)((u8 *)owner + 0xD0);
    void *target = *(void **)((u8 *)block + 0x04);
    if (target != nullptr)
        target = *(void **)((u8 *)target + 0x0C);
    else
        target = nullptr;

    *(u32 *)((u8 *)target + 0x950) = ((u32 *)components)[0];
    *(u32 *)((u8 *)target + 0x954) = ((u32 *)components)[1];
    *(u32 *)((u8 *)target + 0x958) = ((u32 *)components)[2];
}
// 0x006416E0 - initialises the object: installs the vtable, then for each of
// the two id slots at +0x20 validates the registered object behind
// g_abnmlRegistry (mode flag, shared pointer, sub-object state) and clears the
// slot to -1 when any check fails; finally releases the +0x2C and +0x28
// blocks. Object in ECX.
// @lift 006416E0
// @this ecx
// @class clAbnmlCndBase
// @branches 14
// @indirect 5
// @extra 0x20 0x28 (0x20 is reached with lea, 0x28 through EDX)
void clAbnmlCndBase::InitVtable()
{
    *(void **)this = (void *)0x009BDDA4;    // +0x00

    s32 *slots = (s32 *)&field20;           // +0x20, two slots
    for (int n = 2; n != 0; n--) {
        s32 id = *slots;
        if (id >= 0) {
            bool clear = false;
            void *registry = g_abnmlRegistry;            // 0x00EC2A34
            if (registry == nullptr) {
                clear = true;
            } else {
                void *object = *(void **)((u8 *)registry + id * 20 + 0x6E0);
                if (object == nullptr) {
                    clear = true;
                } else if (CallVtSlot8(object) != 0) {
                    clear = true;
                } else {
                    u8 *entry = (u8 *)registry + id * 20 + 0x6DC;
                    if (*(u32 *)(entry + 0x0C) != 0x876500)
                        clear = true;
                    else if (g_abnmlModeFlag == 0)          // 0x00EAF507
                        clear = true;
                    else if (*(void **)(entry + 8) != g_abnmlShared)  // 0x00EAFA0C
                        clear = true;
                    else if (*(u8 *)(entry + 0x10) != 0)
                        clear = true;
                    else if (*(void **)(entry + 4) == nullptr)
                        clear = true;
                    else {
                        void *sub = *(void **)(entry + 4);
                        if (CallVtSlot8(sub) != 0)
                            clear = true;
                        else if (CallVtSlot2C(sub) == 0)
                            clear = true;
                        else
                            Sub8F0EE0(nullptr);            // 0x008F0EE0
                    }
                }
            }
            if (clear)
                *slots = -1;
        }
        slots++;
    }

    if (field2C != nullptr) {                            // +0x2C
        --g_liveBlockCount;                             // 0x00EAF02C
        g_free(field2C);                                // 0x00943480
        field2C = nullptr;
    }
    if (field28 != nullptr) {                            // +0x28
        --g_liveBlockCount;
        g_free(field28);
        field28 = nullptr;
    }
}
// The two probe slots are virtual calls in the lift (no direct target).
static u8 CallVtSlot8(void *object)
{
    return ((u8 (*)(void *))(*(void ***)object)[2])(object);
}
static u8 CallVtSlot2C(void *object)
{
    return ((u8 (*)(void *))(*(void ***)object)[0x0B])(object);
}
// ---------------------------------------------------------------------------
// 0x00607380 - projects a point through the view transform, rejects points
// outside the clip cube, maps the survivor to screen pixels and draws the
// formatted text label there.
//
// The guest frame is plain cdecl: (transform, format, double, double). The
// caller 0x00641FD0 pushes the two doubles and the "%.2f(%.2f)" literal.
// ---------------------------------------------------------------------------
// @lift 00607380
// @this none (cdecl free function)
// @branches 6
// @indirect 1
bool DrawProjectedLabel(void *transform, const char *format, double a, double b)
{
    // 0x00607386: [[0x00EAF4B0] + 0xEE8] is the per-view node; +0xF4 is
    // handed to the projector on the stack.
    Vec3 clip;
    Vec3TransformPerspective(&clip, transform, g_renderRoot->viewNode + 0xF4);

    // 0x006073A6-0x00607412: clip-space accept test. The x87 compares let
    // equality and NaN through, so strict `<` / `>` is the exact shape.
    if (clip.x < g_negOneFloat) {
        return false;
    }
    if (clip.x > 1.0f) {
        return false;
    }
    if (clip.y < g_negOneFloat) {
        return false;
    }
    if (clip.y > 1.0f) {
        return false;
    }
    if (clip.z < 0.0f) {
        return false;
    }
    if (clip.z > 1.0f) {
        return false;
    }

    // 0x00607414-0x00607440: clip -> pixel. __ftol2 (0x008F1A20) truncates:
    //   px = (int)((x + 1) * 1360 * 0.5);  py = (int)((1 - y) * 768 * 0.5);
    int px = Ftol2((clip.x + 1.0f) * (float)g_screenWidth * (float)g_halfDouble);
    int py = Ftol2((1.0f - clip.y) * (float)g_screenHeight * (float)g_halfDouble);

    // 0x00607445-0x00607454: format into the shared buffer. The guest passes
    // the address of the first stack argument as the va_list.
    VSprintfVa((char *)g_textBuffer, sizeof(g_textBuffer), format, &a);

    // 0x0060745A-0x00607468: pack opaque white into the local float[4]
    // (the guest saves the buffer pointer at [ebp-4] first).
    float color[4];
    UnpackColorToFloat4(color, 0xFFFFFFFFu);

    // 0x0060746D-0x00607479: append the label to the ring owned by
    // [0x00EAF4A4] and report success.
    ScreenLabelAppend(px, py, (const char *)g_textBuffer, color);
    (void)g_labelRing;
    (void)b;
    return true;
}
// ---------------------------------------------------------------------------
// 0x00641FD0 - clAbnmlCndBase::UpdateDebugState.
//
// Runs the condition-state classification for the target object, keeps a
// guest handle in field20 in sync with it, then updates the debug view angle
// and draws "%.2f(%.2f)" at the projected position of the target transform.
// `this` arrives in ECX and is moved to EBX; the target is the second stack
// argument ([ebp+0xC]; the first is unused). ret 8.
// ---------------------------------------------------------------------------
// @lift 00641FD0
// @this ebx (clAbnmlCndBase in ECX at entry, moved to EBX)
// @class clAbnmlCndBase
// @branches 23
// @indirect 5
// @extra 0xC, 0x14 (float-only members: fld/fst are not counted by the checker)
void clAbnmlCndBase::UpdateDebugState(void *target)
{
    AbnmlCndTarget *t = (AbnmlCndTarget *)target;
    s32 selector = 0;
    bool haveSelector = false;
    s32 state = 0;

    // 0x00641FDE: the whole classification is gated on the target flag.
    if (t->flag348 != 0) {
        // 0x00641FFB: first state read and the 20-entry selector table at
        // 0x006421EC. The table maps (state - 8) to 0 or 1; index 0 jumps to
        // the 0xC6 case, index 1 continues below. Entries 0, 7, 18 and 19 map
        // to 0; every other in-range entry maps to 1.
        if (t->field848 != 0) {
            state = t->field848->GetState();
            if ((u32)(state - 8) <= 0x13) {
                switch ((u32)(state - 8)) {
                case 0:
                case 7:
                case 18:
                case 19:
                    selector = 0xC6;
                    haveSelector = true;
                    break;
                default:
                    break;  // table entry 1: second-stage classification
                }
            }
        }

        // 0x0064201E: second-stage classification. Each step re-reads the
        // state source (the guest re-checks the pointer before every call).
        if (!haveSelector && t->field848 != 0) {
            state = t->field848->GetState();
            if (state == 6 || state == 0xE) {
                selector = 0xC6;
                haveSelector = true;
            }
        }
        if (!haveSelector && t->field848 != 0) {
            state = t->field848->GetState();
            if (state == 0x15) {
                selector = 0xCA;
                haveSelector = true;
            }
        }
        if (!haveSelector && t->field848 != 0) {
            state = t->field848->GetState();
            if (state == 9) {
                selector = 0x1D0;
                haveSelector = true;
            }
        }
        if (!haveSelector && t->field848 != 0) {
            state = t->field848->GetState();
            if (state == 0) {
                selector = 0x113;
                haveSelector = true;
            }
        }

        // 0x006420BF: resolve the selector into field20 once. A negative
        // field20 means "no handle yet"; without a registry it stays -1.
        if (haveSelector) {
            if (field20 < 0) {
                if (g_abnmlRegistry != 0) {
                    field20 = ForwardToSub4B75D0(g_abnmlRegistry, selector);
                } else {
                    field20 = -1;
                }
            }
        } else {
            // 0x006420E6: no selector this frame - release a live handle.
            if (field20 >= 0) {
                clCarActDamageSlipStateCheck(0);
                field20 = -1;
            }
        }
    }

    // ---- 0x006420FE-0x006421B0: angle update and debug label ---------------
    // [field08 + 0x14] is the divisor under the sqrt. The block reads the
    // view angle at [view + 0x24], computes sqrt(1 / divisor), folds the sign
    // against the old angle (fchs), writes it back and formats both values.
    //
    // NOT ESTABLISHED: the exact x87 stack choreography of the sequence
    // (0x00642101-0x00642176) - several values are kept alive across calls
    // and the lifter's stack-sync comments do not pin their identities. The
    // arithmetic below is the LIKELY reading of the data flow, not a proof.
    if (field08->angle14 != 0.0f) {
        AbnmlCndViewOwner *owner = (AbnmlCndViewOwner *)t->fieldCC;
        AbnmlCndView *v = owner->GetView();     // vtable slot 31 (+0x7C)
        float current = v->angle24;
        float ratio = 1.0f / field08->angle14;
        float magnitude = std::fabs(current);
        // 0x00642141: _CIpow with st0 = ratio and st1 = |current|; the
        // operand order is the x87 one and is not re-derived here.
        float root = PowThunk1C0C(ratio, magnitude);
        float signedRoot = root;
        if (root == current) {
            signedRoot = -root;                // 0x00642184: fchs
        }
        v->angle24 = signedRoot;
        DrawProjectedLabel(t->transform36C, "%.2f(%.2f)", signedRoot, current);
    }

    // 0x006421B3-0x006421C2: push the current delta into the parameter
    // block, when one is attached.
    if (field2C != 0) {
        ((clAbnmlCndBase *)field2C)->SetFromParam(delta0C, t);
    }

    // 0x006421C7-0x006421D6: latch "limit reached" (delta >= limit; equal
    // latches, unordered does not).
    if (delta0C >= limit14) {
        flags18 |= 1;
    }
}
}
