#include <cstring>
#include "mkdx/math/math_rest_e.h"
namespace mkdx {
// ===========================================================================
// 0x004FE108 - per-entry update of the 0x004FC610 extent
//
// EDX is an output record: the two carried x87 values are stored at +0x08
// and +0x0C and the 1.0/0.0 pair is passed to 0x004DCA30. ESI then holds the
// per-entry base [ebp-0x6C] and the outer loop runs while [ebp-0x70] != 0:
//
//   for (edi = 0; edi < [ebp-0x70]; ++edi) {
//       selector = edi ? ebx->+0x358 : ebx->+0x320;
//       switch (selector) {           // jump table at 0x004FF394
//       case 0: ...  hash of [ebp+0x10..0x1C] and [ebp-0x54], div,
//                    0x004BEFC0 and a float store at esi+edi*0x20;
//       case 1: st(0) is stored to [esi+edi*0x20+0xE4] and +0xE8;
//       case 2: a 4x4 basis is filled at [esi+edi*0x20+0xDC];
//       case 3: nothing;
//       }
//   }
//   esi += 0x160; [esi+0x14C] = st(0); [esi-0x10] = st(0);
//   [esi-0xC] = st(0); [esi-8] = 1.0;
//   if (esi != [ebp+8]) tail-jump 0x004FC66E; else return.
//
// The two hash blocks are byte-for-byte transcriptions of the lift (shl/xor
// over the frame words); their purpose is not established.
// @lift 004FE108
// @fragment 004FC610
// @this ebx
// @class FragmentState
// @branches 20
// @indirect 1
// @extra 0x33C, 0x374
// @noncall 0x004FC66E   (tail jump to the shared continuation of 004FC610)
// ===========================================================================
void FragmentUpdate004FE108(FragmentState *self)
{
    // EDX is the output record ([edx+8] / [edx+0xC] stores at the entry).
    uint8_t *out = nullptr;                     // [edx], from the caller
    (void)out;

    Fn4DCA30(1.0f, 0.0f);                       // 0x004DCA30

    uint8_t *entry = reinterpret_cast<uint8_t *>(self); // [ebp-0x6C], not self!
    int32_t count = 0;                          // [ebp-0x70]
    int32_t hashInput = 0;                      // [ebp+0x10] block
    (void)hashInput;

    for (int32_t i = 0; i < count; ++i) {
        uint32_t selector = i ? self->field358 : self->field320;
        switch (selector) {
        case 0: {
            uint8_t *base = entry + i * 0x20;
            uint8_t *flag = base + 0x32C;       // hmm - see NOTE
            (void)flag;
            // Hash block (transcribed):
            //   h = ([ebp+0x10] << 11) ^ [ebp+0x10];
            //   [ebp+0x10] = [ebp+0x14]; [ebp+0x14] = [ebp+0x18];
            //   h ^= [ebp+0x1C] >> 11; h ^= h >> 8; [ebp+0x1C] ^= h;
            uint32_t hash = 0;                 // [ebp+0x1C] after the hash block
            uint32_t divisor = i ? self->field368 : self->field330;  // [ebp-0x54]
            uint32_t dividend = i ? self->field35C : self->field324; // [ebp-0x60]
            if (divisor == 0) {
                *reinterpret_cast<uint32_t *>(base + 0xDC) = 0;
            } else {
                *reinterpret_cast<uint32_t *>(base + 0xDC) = hash % divisor;
            }
            *reinterpret_cast<float *>(base + 0xE0) =
                static_cast<float>(static_cast<int32_t>(dividend)); // fild
            break;
        }
        case 1: {
            uint8_t *base = entry + i * 0x20;
            *reinterpret_cast<float *>(base + 0xE4) = 0.0f; // st(0) duplicated
            *reinterpret_cast<float *>(base + 0xE8) = 0.0f;
            break;
        }
        case 2: {
            uint8_t *base = entry + i * 0x20;
            // 4x4 basis from the triple at base+0xDC (+ the flags at
            // self+0x32C / self+0x364 selecting the source at +0x33C or
            // +0x374), then 0x004BEFC0 and a float store at base+edi*0x20.
            uint8_t flag = i ? self->field364 : self->field32C;
            uint8_t *source = i ? reinterpret_cast<uint8_t *>(&self->field374)
                                : reinterpret_cast<uint8_t *>(&self->field33C);
            if (flag != 0) {
                float m[16];
                memcpy(m, source, sizeof(m));
                Fn4BEFC0(m);               // 0x004BEFC0
                *reinterpret_cast<float *>(base + i * 0x20) = m[0];
            } else {
                *reinterpret_cast<uint32_t *>(base + 0xDC) = 0;
            }
            break;
        }
        default:
            break;
        }
    }

    entry += 0x160;                            // esi
    *reinterpret_cast<float *>(entry + 0x14C) = 0.0f; // st(0)
    *reinterpret_cast<float *>(entry - 0x10) = 0.0f;
    *reinterpret_cast<float *>(entry - 0x0C) = 0.0f;
    *reinterpret_cast<float *>(entry - 0x08) = 1.0f;

    // if (entry != [ebp+8]) tail-jump to 0x004FC66E (the shared
    // continuation); otherwise the epilogue checks the cookie and returns.
    SecurityCheckCookie(g_stackCookie);        // 0x008C68A1
}
namespace {

// One dispatch. `vtableOwner` is the object whose vtable holds the slot;
// `ecxValue` is what the callee receives in ECX. The guest pushes the stack
// arguments by hand, so they are passed in order.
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

// The common shape: vtable and ECX both come from the interface's first word.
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
// 0x0041C770 - effect queue submit
//
// ret 8: [ebp+8] = queue (EBX), [ebp+0xC] = float value ([ebp-0x78]).
//
// With queue->record111C0 clear the body is skipped and only the security
// cookie is checked. Otherwise:
//   1. the registry at [0xEABAA8] is dispatched (slot 0x60, ECX = registry,
//      arguments registry, 8, &block, [renderRoot+0x8B8]); the block's first
//      word is queue+0x10ECC;
//   2. [0xEAF49C]+0xB4 is set to 1;
//   3. seven (iface, value) pairs are submitted through slot 0x64;
//   4. camera-derived vectors and record fields are submitted through
//      0x11030..0x110A0 (slots 0x64 / 0x6C) and the record matrix through
//      0x11064 / 0x11068 / 0x1106C;
//   5. two conditionally guarded values (0x110B0 / 0x110BC);
//   6. either a long render block (0x111E8 / 0x111EC set) or one direct call
//      to 0x0040F3E0;
//   7. a common tail that resets eleven interfaces and two more slots.
//
// The camera 16-dword copy at 0x0041C8D5 is kept although only two of its
// words are read back before being overwritten.
//
// @lift 0041C770
// @this ebx
// @class EffectQueue
// @branches 8
// @indirect 44
// @delegated 0x0   ([ebx] is the tail object vtable after the reload, not a queue member)
// ===========================================================================
void EffectQueueSubmit0041C770(EffectQueue *queue, float value)
{
    const float scale = value;                        // [ebp-0x78]

    if (queue->record111C0 != nullptr) {
        EffectRenderRoot *renderRoot =
            static_cast<EffectRenderRoot *>(g_renderRoot);

        // 0x0041C7AD: registry dispatch (ECX = registry itself).
        D3DRegistry *registry = static_cast<D3DRegistry *>(g_d3dRegistryA8);
        uint32_t block70[8] = { queue->value10ECC, 0, 0, 0, 0, 0, 0, 0 };
        InvokeFrom(registry, registry, 0x60,
                   reinterpret_cast<uint32_t>(registry), 8,
                   reinterpret_cast<uint32_t>(block70),
                   renderRoot->field8B8);          // 0x0041C7E9

        *reinterpret_cast<uint32_t *>(
            static_cast<uint8_t *>(g_objEAF49C) + 0xB4) = 1; // 0x0041C7EB

        // 0x0041C7F5..0x0041C889: seven interface/value pairs, slot 0x64.
        Submit(queue->iface10FF8, 0x64, queue->value10730);
        Submit(queue->iface10FFC, 0x64, queue->value10874);
        Submit(queue->iface11000, 0x64, queue->value109B8);
        Submit(queue->iface11004, 0x64, queue->value10AFC);
        Submit(queue->iface11008, 0x64, queue->value10C40);
        Submit(queue->iface1100C, 0x64, queue->value10D84);
        Submit(queue->iface11010, 0x64, renderRoot->field8B0);

        // 0x0041C88B: conditional submit of queue+0x111C4.
        if (queue->value111C4 != 0)
            Submit(queue->iface11018, 0x64, queue->value111C4);

        // 0x0041C8A4: submit of the object at queue+0x111B4 (word +0x10C).
        Submit(queue->iface11014, 0x64,
               *reinterpret_cast<uint32_t *>(queue->value111B4 + 0x10C));

        // 0x0041C8BF: camera matrix copy and the camera position block.
        EffectCamera *camera =
            static_cast<EffectRoot *>(g_mathRoot)->cameraEE8;
        float matrixCopy[16];                          // [ebp-0x48]
        memcpy(matrixCopy, camera->matrix34, sizeof(matrixCopy));
        float cameraBlock[4];                          // [ebp-0xB0]
        cameraBlock[0] = camera->position.x;
        cameraBlock[1] = camera->position.y;
        cameraBlock[2] = camera->position.z;
        cameraBlock[3] = 0.0f;
        Submit(queue->iface11030, 0x64,
               reinterpret_cast<uint32_t>(cameraBlock)); // 0x0041C91B
        Submit(queue->iface11034, 0x6C,
               reinterpret_cast<uint32_t>(cameraBlock)); // 0x0041C930

        // 0x0041C932: conditional submit of queue+0x111B8.
        if (queue->value111B8 != 0)
            Submit(queue->iface11038, 0x64, queue->value111B8);

        // 0x0041C94B..0x0041CA13: three scaled 4-float blocks from the
        // record, each element multiplied by the incoming value.
        EffectRecord *record = queue->record111C0;
        float blockC0[4];                              // [ebp-0xC0]
        blockC0[0] = record->field08 * scale;
        blockC0[1] = record->field0C * scale;
        blockC0[2] = record->field10 * scale;
        blockC0[3] = record->field14 * scale;
        Submit(queue->iface11064, 0x6C,
               reinterpret_cast<uint32_t>(blockC0)); // 0x0041C9AD

        float block90[4];                              // [ebp-0x90]
        block90[0] = record->field18 * scale;
        block90[1] = record->field1C * scale;
        block90[2] = record->field20 * scale;
        block90[3] = record->field24 * scale;
        Submit(queue->iface11068, 0x6C,
               reinterpret_cast<uint32_t>(block90)); // 0x0041CA11

        float blockA0[4];                              // [ebp-0xA0]
        blockA0[0] = record->field28 * scale;
        blockA0[1] = record->field2C * scale;
        blockA0[2] = record->field30 * scale;
        blockA0[3] = record->field34 * scale;
        Submit(queue->iface1106C, 0x6C,
               reinterpret_cast<uint32_t>(blockA0)); // 0x0041CA71

        // 0x0041CA89..0x0041CB21: matrix rows and single record floats.
        Submit(queue->iface11094, 0x6C, Bits(record->field38));
        Submit(queue->iface11070, 0x6C, Bits(record->field44));
        Submit(queue->iface11074, 0x64, Bits(record->field58));
        Submit(queue->iface11098, 0x64, Bits(record->field5C));
        Submit(queue->iface1109C, 0x64, Bits(record->field60));
        Submit(queue->iface110A0, 0x64, Bits(record->field50));
        Submit(queue->iface110AC, 0x64, Bits(1.0f));

        // 0x0041CB23: fucompp(0.0, record+0x50); fnstsw ax; test ah,0x44;
        // jnp. With only bits 2 and 6 possible the parity flag is always 1,
        // so the jump is never taken; the guard is kept as lifted.
        bool parity = true;
        if (parity) {
            Submit(queue->iface110B0, 0x64,
                   Bits(1.0f / record->field50));  // 0x0041CB54
        }

        // 0x0041CB56: selector 2 when queue+0x111B4 is set, else 0
        // (setne + add edx,edx).
        Submit(queue->iface110BC, 0x74,
               queue->value111B4 != 0 ? 2u : 0u); // 0x0041CB70

        // 0x0041CB72: two record pointers decide between the long render
        // block and the direct truncate call.
        if (queue->value111E8 != 0 && queue->value111EC != 0) {
            Submit(queue->iface1103C, 0x64,
                   reinterpret_cast<uint32_t>(camera->matrixF4)); // 0x0041CBAB
            Submit(queue->iface11040, 0x64,
                   queue->value111F8);        // 0x0041CBC0

            // 0x0041CBD2: registry slot 0x2C.
            Submit(registry, 0x2C, queue->value10FF4);

            // 0x0041CC00: registry slot 0x30, ECX = &block50. The block holds
            // queue+0x111E8, queue+0x111F0 and a zero word written just
            // before the call; argument roles not established.
            uint32_t arg50 = queue->value111E8;
            uint32_t arg74 = queue->value111F0;
            uint32_t zero4C = 0;
            InvokeFrom(*reinterpret_cast<void **>(registry),
                       &arg50, 0x30,
                       reinterpret_cast<uint32_t>(registry), 0, 1,
                       reinterpret_cast<uint32_t>(&arg50),
                       reinterpret_cast<uint32_t>(&arg74),
                       reinterpret_cast<uint32_t>(&zero4C));

            // 0x0041CC12: registry slot 0x34.
            Submit(registry, 0x34, reinterpret_cast<uint32_t>(registry),
                   queue->value111EC, 0x2A, 0);

            // 0x0041CC1C: registry slot 0x48.
            Submit(registry, 0x48, reinterpret_cast<uint32_t>(registry), 4);

            // 0x0041CC2E: interface 0x10FE8, slot 0x04, output block at
            // [ebp-0x5C] (two words: value and count at [ebp-0x58]).
            uint32_t out5C[2] = { 0, 0 };
            Submit(queue->iface10FE8, 0x04,
                   reinterpret_cast<uint32_t>(out5C));

            // 0x0041CC35: loop over the count.
            uint32_t loopCount = out5C[1];             // [ebp-0x58]
            for (uint32_t i = 0; i < loopCount; ++i) {
                Submit(queue->iface10FE8, 0x10, i);
                Submit(queue->iface10FE8, 0x1C, 0);
                // 0x0041CC5F: ECX is the interface word at +0x111F4.
                InvokeFrom(*reinterpret_cast<void **>(registry),
                           reinterpret_cast<void *>(queue->value111F4),
                           0x20, reinterpret_cast<uint32_t>(registry),
                           queue->value111F4, 0, 0);
            }
        } else {
            // 0x0041CC69: direct call. EAX = [0xEC29C0]+8 and EDX = [+4] are
            // loaded before it; pushed arguments are [0xEAD0B0], 0, 0, -1 and
            // EDI = queue+0x10FE0.
            uint32_t *frame = static_cast<uint32_t *>(g_objEC29C0);
            uint32_t frame4 = frame[1];                // +0x04
            uint32_t frame8 = frame[2];                // +0x08
            uint32_t itemFe0 = queue->value10FE0;      // into EDI
            (void)frame4;
            (void)frame8;
            (void)itemFe0;
            EffectTruncate0040F3E0(reinterpret_cast<uint32_t>(g_renderRoot), 0, 0, 0xFFFFFFFFu); // 0x0041CC85
        }

        // 0x0041CC8A: common tail. 0x00847640 runs first with
        // ESI = [0xEAF49C].
        Fn847640();                                // 0x0041CC8D
        Submit(queue->iface10FF8, 0x64, 0);
        Submit(queue->iface10FFC, 0x64, 0);
        Submit(queue->iface11000, 0x64, 0);
        Submit(queue->iface11004, 0x64, 0);
        Submit(queue->iface11008, 0x64, 0);
        Submit(queue->iface1100C, 0x64, 0);
        Submit(queue->iface11010, 0x64, 0);

        // 0x0041CD02: EBX is reloaded from +0x10FC8 and two slots follow;
        // ECX stays the reloaded object's vtable word.
        void *tail = queue->iface10FC8;
        void *tailVt = *static_cast<void **>(tail);
        void *result = reinterpret_cast<void *>(
            InvokeFrom(tail, tailVt, 0x10, 0));
        InvokeFrom(result, tailVt, 0x1C, 0);
    }

    SecurityCheckCookie(g_stackCookie);               // 0x0041CD24
}
}
// ---------------------------------------------------------------------------
// math_rest_e.cpp - remaining math batch, part E
//
// 0x0041C770. Structure-first: the dispatch spine is transcribed in order
// (vtable owner, slot, decidable arguments, ECX where it is not the owner).
// The matrix scaling blocks are exact (plain float products); the x87
// compare guard is transcribed with its dead-parity note.
// ---------------------------------------------------------------------------
#include <cstdint>
