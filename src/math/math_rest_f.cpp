// ---------------------------------------------------------------------------
// math_rest_f.cpp - remaining math batch, part F
//
// 0x0041C0D0. Sibling of 0x0041C770 against the record at queue+0x111BC:
// same interface table, same tail, plus two cosine-scaled submits and a
// per-entry loop through 0x10FD4. Structure-first; see the header note.
// ---------------------------------------------------------------------------
#include <cstdint>
#include <cstring>
#include "mkdx/math/math_rest_e.h"
#include "mkdx/math/math_rest_f.h"
namespace mkdx {
namespace {

typedef uint32_t (*SlotFn)(void *, uint32_t, uint32_t, uint32_t, uint32_t,
                           uint32_t, uint32_t);

uint32_t InvokeFrom(void *vtableOwner, void *ecxValue, int slot,
                    uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0,
                    uint32_t a4 = 0, uint32_t a5 = 0, uint32_t a6 = 0)
{
    void **vt = *reinterpret_cast<void ***>(vtableOwner);
    return reinterpret_cast<SlotFn>(vt[slot / 4])(ecxValue, a1, a2, a3, a4, a5,
                                                  a6);
}

uint32_t Submit(void *iface, int slot, uint32_t a1 = 0, uint32_t a2 = 0,
                uint32_t a3 = 0, uint32_t a4 = 0)
{
    void *inner = *static_cast<void **>(iface);
    return InvokeFrom(inner, inner, slot, a1, a2, a3, a4);
}

uint32_t Bits(float value)
{
    uint32_t bits;
    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

} // namespace
// ===========================================================================
// 0x0041C0D0 - effect queue submit (second record)
//
// ret 8: [ebp+8] = queue (EBX), [ebp+0xC] = float value (staged at [esp+0x10]).
//
// Same skeleton as 0x0041C770 with queue->record111BC as the guard:
//   1. registry dispatch (slot 0x60) with the staged block;
//   2. [0xEAF49C]+0xB4 = 1, then a submit on 0x110C0 of [renderRoot+0x5F54];
//   3. seven (iface, value) pairs, then the 0x111C4 / 0x111B4 / 0x111B8
//      conditionals and the camera block as in 0x0041C770;
//   4. three scaled record blocks (0x11064 / 0x11068 / 0x1106C) and the
//      single-float submits, including two cosine-scaled values
//      (record+0x64 and +0x68, each * A177D8 * A17908, cosine via 0x008F1C00);
//   5. the same 0.0/record+0x50 parity guard, then a selector built from
//      +0x111B4 and +0x111C4 for slot 0x74;
//   6. either the 0x10FD4 render block loop or the direct 0x0040F3E0 call;
//   7. the shared tail.
//
// @lift 0041C0D0
// @this ebx
// @class EffectQueue
// @branches 8
// @indirect 47
// @delegated 0x0   ([ebx] is the tail object vtable after the reload, not a queue member)
// ===========================================================================
void EffectQueueSubmit0041C0D0(EffectQueue *queue, float value)
{
    const float scale = value;                        // [esp+0x10]

    if (queue->record111BC != nullptr) {
        EffectRenderRoot *renderRoot =
            static_cast<EffectRenderRoot *>(g_renderRoot);

        // 0x0041C117: registry dispatch (ECX = registry itself).
        D3DRegistry *registry = static_cast<D3DRegistry *>(g_d3dRegistryA8);
        uint32_t block[8] = { queue->value10ECC, 0, 0, 0, 0, 0, 0, 0 };
        InvokeFrom(registry, registry, 0x60,
                   reinterpret_cast<uint32_t>(registry), 8,
                   reinterpret_cast<uint32_t>(block),
                   renderRoot->field8B8);          // 0x0041C161

        *reinterpret_cast<uint32_t *>(
            static_cast<uint8_t *>(g_objEAF49C) + 0xB4) = 1; // 0x0041C167

        // 0x0041C171: submit of [renderRoot+0x5F54] on 0x110C0.
        Submit(queue->iface110C0, 0x64,
               Bits(renderRoot->field5F54));

        // 0x0041C189..0x0041C21A: seven interface/value pairs, slot 0x64.
        Submit(queue->iface10FF8, 0x64, queue->value10730);
        Submit(queue->iface10FFC, 0x64, queue->value10874);
        Submit(queue->iface11000, 0x64, queue->value109B8);
        Submit(queue->iface11004, 0x64, queue->value10AFC);
        Submit(queue->iface11008, 0x64, queue->value10C40);
        Submit(queue->iface1100C, 0x64, queue->value10D84);
        Submit(queue->iface11010, 0x64, renderRoot->field8B0);

        // 0x0041C21C: conditional submit of queue+0x111C4.
        if (queue->value111C4 != 0)
            Submit(queue->iface11018, 0x64, queue->value111C4);

        // 0x0041C235: submit of the object at queue+0x111B4 (word +0x10C).
        Submit(queue->iface11014, 0x64,
               *reinterpret_cast<uint32_t *>(queue->value111B4 + 0x10C));

        // 0x0041C250: camera matrix copy and the camera position block.
        EffectCamera *camera =
            static_cast<EffectRoot *>(g_mathRoot)->cameraEE8;
        float matrixCopy[16];                          // [esp+0x88]
        memcpy(matrixCopy, camera->matrix34, sizeof(matrixCopy));
        float cameraBlock[4];                          // [esp+0x78]
        cameraBlock[0] = camera->position.x;
        cameraBlock[1] = camera->position.y;
        cameraBlock[2] = camera->position.z;
        cameraBlock[3] = 0.0f;
        Submit(queue->iface11030, 0x64,
               reinterpret_cast<uint32_t>(cameraBlock)); // 0x0041C2B9
        Submit(queue->iface11034, 0x6C,
               reinterpret_cast<uint32_t>(cameraBlock)); // 0x0041C2CC

        // 0x0041C2CE: conditional submit of queue+0x111B8.
        if (queue->value111B8 != 0)
            Submit(queue->iface11038, 0x64, queue->value111B8);

        // 0x0041C2E7..0x0041C3A7: three scaled 4-float blocks.
        EffectRecord *record = queue->record111BC;
        float blockC0[4];                              // [esp+0x48]
        blockC0[0] = record->field08 * scale;
        blockC0[1] = record->field0C * scale;
        blockC0[2] = record->field10 * scale;
        blockC0[3] = record->field14 * scale;
        Submit(queue->iface11064, 0x6C,
               reinterpret_cast<uint32_t>(blockC0)); // 0x0041C348

        float block90[4];                              // [esp+0x58]
        block90[0] = record->field18 * scale;
        block90[1] = record->field1C * scale;
        block90[2] = record->field20 * scale;
        block90[3] = record->field24 * scale;
        Submit(queue->iface11068, 0x6C,
               reinterpret_cast<uint32_t>(block90)); // 0x0041C3A7

        float blockA0[4];                              // [esp+0x68]
        blockA0[0] = record->field28 * scale;
        blockA0[1] = record->field2C * scale;
        blockA0[2] = record->field30 * scale;
        blockA0[3] = record->field34 * scale;
        Submit(queue->iface1106C, 0x6C,
               reinterpret_cast<uint32_t>(blockA0)); // 0x0041C406

        // 0x0041C408..0x0041C51A: matrix rows and single record floats.
        Submit(queue->iface11094, 0x6C, Bits(record->field38));
        Submit(queue->iface11070, 0x6C, Bits(record->field44));
        Submit(queue->iface11074, 0x64, Bits(record->field58));
        Submit(queue->iface11098, 0x64, Bits(record->field5C));
        Submit(queue->iface1109C, 0x64, Bits(record->field60));
        Submit(queue->iface110A0, 0x64, Bits(record->field50));

        // 0x0041C4A4: record+0x64 scaled by the two doubles, cosine, then
        // submitted on 0x110A4 with ECX = the record (as lifted).
        {
            float v = record->field64 * static_cast<float>(g_cosScaleA177D8)
                    * static_cast<float>(g_cosScaleA17908);
            float cosine = CosImpl(v);                  // 0x008F1C00
            InvokeFrom(*static_cast<void **>(queue->iface110A4), record, 0x64,
                       Bits(cosine));                  // 0x0041C4DE
        }
        // 0x0041C4E0: record+0x68, same shape, on 0x110A8.
        {
            float v = record->field68 * static_cast<float>(g_cosScaleA177D8)
                    * static_cast<float>(g_cosScaleA17908);
            float cosine = CosImpl(v);                  // 0x008F1C00
            InvokeFrom(*static_cast<void **>(queue->iface110A8), record, 0x64,
                       Bits(cosine));                  // 0x0041C51A
        }

        Submit(queue->iface110AC, 0x64, Bits(1.0f));

        // 0x0041C530: fucompp(0.0, record+0x50); fnstsw ax; test ah,0x44;
        // jnp. Only bits 2 and 6 are possible, so the parity flag is always
        // 1 and the jump is never taken; kept as lifted.
        bool parity = true;
        if (parity) {
            Submit(queue->iface110B0, 0x64,
                   Bits(1.0f / record->field50));  // 0x0041C563
        }

        // 0x0041C565: selector = setne(111B4) + 2*setne(111C4), slot 0x74.
        uint32_t selector = (queue->value111B4 != 0 ? 1u : 0u)
                          + (queue->value111C4 != 0 ? 2u : 0u);
        Submit(queue->iface110BC, 0x74, selector); // 0x0041C58B

        // 0x0041C58D: two record pointers decide between the render block
        // loop and the direct truncate call.
        if (queue->value111E8 != 0 && queue->value111EC != 0) {
            Submit(queue->iface1103C, 0x64,
                   reinterpret_cast<uint32_t>(camera->matrixF4)); // 0x0041C5C6
            Submit(queue->iface11040, 0x64,
                   queue->value111F8);        // 0x0041C5DB

            // 0x0041C5EE: registry slot 0x2C.
            Submit(registry, 0x2C, queue->value10FF4);

            // 0x0041C622: registry slot 0x30 with the same argument block
            // shape as 0x0041C770.
            uint32_t arg50 = queue->value111E8;
            uint32_t arg74 = queue->value111F0;
            uint32_t zero = 0;
            InvokeFrom(*reinterpret_cast<void **>(registry),
                       &arg50, 0x30,
                       reinterpret_cast<uint32_t>(registry), 0, 1,
                       reinterpret_cast<uint32_t>(&arg50),
                       reinterpret_cast<uint32_t>(&arg74),
                       reinterpret_cast<uint32_t>(&zero));

            // 0x0041C634: registry slot 0x34.
            Submit(registry, 0x34, reinterpret_cast<uint32_t>(registry),
                   queue->value111EC, 0x2A, 0);

            // 0x0041C63E: registry slot 0x48.
            Submit(registry, 0x48, reinterpret_cast<uint32_t>(registry), 4);

            // 0x0041C651: interface 0x10FD4, slot 0x04, output at [esp+0x1C]
            // (count at [esp+0x20]).
            uint32_t out1C[2] = { 0, 0 };
            Submit(queue->iface10FD4, 0x04,
                   reinterpret_cast<uint32_t>(out1C));

            // 0x0041C660: loop over the count.
            uint32_t loopCount = out1C[1];             // [esp+0x20]
            for (uint32_t i = 0; i < loopCount; ++i) {
                Submit(queue->iface10FD4, 0x10, i);
                Submit(queue->iface10FD4, 0x1C, 0);
                InvokeFrom(*reinterpret_cast<void **>(registry),
                           reinterpret_cast<void *>(queue->value111F4),
                           0x20, reinterpret_cast<uint32_t>(registry),
                           queue->value111F4, 0, 0); // 0x0041C68A
            }
        } else {
            // 0x0041C695: direct call. EAX = [0xEC29C0]+8, EDX = [+4];
            // pushed arguments are [0xEAD0B0], 0, 0, -1 and EDI =
            // queue+0x10FCC.
            uint32_t *frame = static_cast<uint32_t *>(g_objEC29C0);
            uint32_t frame4 = frame[1];
            uint32_t frame8 = frame[2];
            uint32_t itemFCC = queue->value10FCC;
            (void)frame4;
            (void)frame8;
            (void)itemFCC;
            EffectTruncate0040F3E0(0.0f, 0, 0, 0xFFFFFFFFu); // 0x0041C6B2
        }

        // 0x0041C6B7: shared tail.
        Fn847640();                                // 0x0041C6BB
        Submit(queue->iface10FF8, 0x64, 0);
        Submit(queue->iface10FFC, 0x64, 0);
        Submit(queue->iface11000, 0x64, 0);
        Submit(queue->iface11004, 0x64, 0);
        Submit(queue->iface11008, 0x64, 0);
        Submit(queue->iface1100C, 0x64, 0);
        Submit(queue->iface11010, 0x64, 0);

        // 0x0041C730: EBX is reloaded from +0x10FC8; ECX stays the reloaded
        // object's vtable word for both calls.
        void *tail = queue->iface10FC8;
        void *tailVt = *static_cast<void **>(tail);
        void *result = reinterpret_cast<void *>(
            InvokeFrom(tail, tailVt, 0x10, 0));
        InvokeFrom(result, tailVt, 0x1C, 0);
    }

    SecurityCheckCookie(g_stackCookie);               // 0x0041C756
}
}
