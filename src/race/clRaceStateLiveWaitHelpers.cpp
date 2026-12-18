// ---------------------------------------------------------------------------
// clRaceStateLiveWaitHelpers.cpp - long helpers reached from the LiveWait
// camera path and the camera/video buffer flush.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#include "clRaceStateHelpers.h"
#include "clRaceStateCommon.h"
namespace mkdx {
// 0x00411050 - flush the camera buffer: clear the two counters, compact the
// two pointer ranges (0x00412190 / 0x00412150), then submit.
// @lift 00411050
// @this none   ([0x00EAD0BC] is the receiver; edi holds it)
// @branches 2
// @indirect 0
void camera_buffer_flush_00411050()
{
    clCameraBuffer *cam = g_cameraBuffer;                  // 0x00EAD0BC
    cam->field_3A4 = 0;                                    // +0x3A4
    cam->field_3A8 = 0;                                    // +0x3A8

    if (cam->field_378 != cam->field_37C) {
        // The end argument is the never-written local [ebp-4]; modelled 0.
        uint32_t staleEnd = 0;                             // lift [ebp-4] uninitialised
        cam->field_37C = static_cast<uint32_t>(
            reinterpret_cast<uintptr_t>(camera_entry_copy_00412190(
                reinterpret_cast<void *>(cam->field_37C),
                reinterpret_cast<void *>(cam->field_378),
                reinterpret_cast<void *>(staleEnd))));
    }
    if (cam->field_368 != cam->field_36C) {
        uint32_t staleEnd = 0;                             // lift [ebp-4] uninitialised
        void *newEnd = live_wait_copy_entries_00412150(
            reinterpret_cast<void *>(cam->field_368),
            reinterpret_cast<void *>(cam->field_36C),
            reinterpret_cast<void *>(staleEnd));            // 0x00412150
        cam->field_36C = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(newEnd));
    }
    camera_buffer_submit_004110D0(cam);                    // 0x004110D0
    sub_00411210(cam);                                     // 0x00411210
}
// 0x004110D0 - submit every live entry of the camera buffer [field_388,
// field_38C) to the render context at [0xEAD0B0]+0x4468.
// @lift 004110D0
// @this esi
// @class clCameraBuffer
// @extra 0x378
// @branches 6
// @indirect 0
void camera_buffer_submit_004110D0(clCameraBuffer *self)
{
    clGameRootRender *root = reinterpret_cast<clGameRootRender *>(g_gameRoot); // 0x00EAD0B0
    uint32_t *entryPtr = reinterpret_cast<uint32_t *>(self->field_388); // +0x388
    if (entryPtr != reinterpret_cast<uint32_t *>(self->field_38C)) {   // +0x38C
        do {
            void *entry = reinterpret_cast<void *>(*entryPtr);
            if (entry != nullptr && *reinterpret_cast<uint8_t *>(entry) != 0) {
                clRenderContext *render = reinterpret_cast<clRenderContext *>(root->renderContext); // +0x4468
                char *e = static_cast<char *>(entry);
                render->field_111C0 = entry;               // +0x111C0
                // 0x00410D00 runs when +0x90 is zero or +0x94 is set.
                if (*reinterpret_cast<uint32_t *>(e + 0x90) == 0 ||
                    *reinterpret_cast<uint8_t *>(e + 0x94) != 0)
                    camera_entry_to_render_00410D00(entry); // 0x00410D00
                render->field_111E8 = *reinterpret_cast<uint32_t *>(e + 0x90); // +0x111E8
                render->field_111EC = self->field_398;     // +0x111EC <- +0x398
                render->field_111F0 = 0x18;                // +0x111F0
                render->field_111F4 = 0x150;               // +0x111F4
                float matrix[0x12];
                for (int i = 0; i < 0x12; ++i)
                    matrix[i] = 0.0f;
                camera_matrix_build_00410410(matrix, reinterpret_cast<float *>(e + 0x38)); // 0x00410410
                render->field_111F8 = matrix;              // +0x111F8
                render_submit_0041C770(render, 1.0f);      // 0x0041C770
                render_entry_submit_00411E20(entry, reinterpret_cast<void *>(self->field_378)); // 0x00411E20
                self->field_3A4 += 1;                      // +0x3A4
            }
            ++entryPtr;
        } while (entryPtr != reinterpret_cast<uint32_t *>(self->field_38C));
    }
    SecurityCheckCookie(g_gsCookie);                      // 0x008C68A1
}
// 0x00412190 - copy 0x9C-byte camera entries from [srcBegin, srcEnd) to dst;
// each entry is constructed by 0x00410580 and then its +0x90/+0x94/+0x98
// fields are copied. Returns the advanced destination (EAX).
// @lift 00412190
// @this none   (dst in ECX, src in EAX, end on the stack)
// @branches 2
// @indirect 0
void *camera_entry_copy_00412190(void *dst, void *srcBegin, void *srcEnd)
{
    uint8_t *d = static_cast<uint8_t *>(dst);              // ecx
    uint8_t *s = static_cast<uint8_t *>(srcBegin);         // eax
    if (s != static_cast<uint8_t *>(srcEnd)) {
        do {
            camera_entry_ctor_00410580(d, s);              // 0x00410580
            *reinterpret_cast<uint32_t *>(d + 0x90) = *reinterpret_cast<uint32_t *>(s + 0x90);
            *reinterpret_cast<uint8_t *>(d + 0x94) = *reinterpret_cast<uint8_t *>(s + 0x94);
            *reinterpret_cast<float *>(d + 0x98) = *reinterpret_cast<float *>(s + 0x98);
            s += 0x9C;
            d += 0x9C;
        } while (s != static_cast<uint8_t *>(srcEnd));
    }
    return d;
}
// 0x00495160 - scene-ready predicate on the object in ESI. Returns 1 when the
// object is not in the ready state; otherwise returns the result of the
// virtual query at vtable+8, or tail-calls vtable+0x30 when that is zero.
// @lift 00495160
// @this esi
// @class clSceneReadyView
// @extra 0x1570,0x1574,0x1578,0x157C
// @branches 6
// @indirect 1
uint8_t scene_ready_predicate_00495160(void *object)
{
    clSceneReadyView *o = reinterpret_cast<clSceneReadyView *>(object);
    if (o->field_1578 != 0x876500u || g_sceneReadyByte == 0 ||
        o->field_1574 != *reinterpret_cast<uint32_t *>(g_sceneReadyStamp) ||
        o->field_157C != 0 || o->field_1570 == nullptr)
        return 1;
    void **vtable = *reinterpret_cast<void ***>(o->field_1570);
    uint8_t ready = reinterpret_cast<uint8_t (*)(void *)>(vtable[2])(o->field_1570); // vtable + 8
    if (ready != 0)
        return ready;
    return reinterpret_cast<uint8_t (*)(void *)>(vtable[0x30 / 4])(o->field_1570);   // tail, +0x30
}
// 0x00715510 - initialise a camera object: build the 4 x 0x60 embedded array,
// clear the counters, set the -1 sentinels and call 0x00715C50. Returns the
// object (EAX).
// @lift 00715510
// @this esi
// @class clCameraObject
// @extra 0x120,0x3A0
// @branches 0
// @indirect 0
void *init_camera_object_00715510(void *object)
{
    clCameraObject *o = reinterpret_cast<clCameraObject *>(object);
    container_construct_008C6920(&o->array_120, 0x60, 4,
                                 reinterpret_cast<void *>(0x00715260),
                                 reinterpret_cast<void *>(0x00625D90)); // 0x008C6920
    o->field_3A0 = 0.0f;                                   // +0x3A0
    o->field_2A0 = 0;                                     // +0x2A0
    o->field_314 = 0;                                     // +0x314
    o->field_318 = 0;                                     // +0x318
    o->field_31C = 0;                                     // +0x31C
    o->field_320 = 0;                                     // +0x320
    o->field_324 = 0xFFFFFFFFu;                            // +0x324
    o->field_328 = 0;                                     // +0x328
    o->field_32C = 0xFFFFu;                                // +0x32C
    o->field_32E = 0xFFFFu;                                // +0x32E
    o->field_330 = 0xFFFFu;                                // +0x330
    o->field_333 = 0;                                     // +0x333
    o->field_337 = 0;                                     // +0x337
    o->field_33B = 0;                                     // +0x33B
    o->field_344 = 0;                                     // +0x344
    o->field_348 = 0;                                     // +0x348
    o->field_34C = 0;                                     // +0x34C
    o->field_368 = 0;                                     // +0x368
    o->field_36C = 0;                                     // +0x36C
    o->field_370 = 0;                                     // +0x370
    o->field_374 = 0;                                     // +0x374
    o->field_378 = 0;                                     // +0x378
    o->field_37C = 0;                                     // +0x37C
    o->field_380 = 0xFFFFFFFFu;                            // +0x380
    sub_00715C50(o);                                      // 0x00715C50
    return o;
}
// 0x00721470 - decode the packed 8-byte record at ECX into the structure at
// EAX: magnitude, three scaled floats and the bit flags. The 0x18 flag bits
// are unpacked in the order the lift shows (+0x11 is bit 6, +0x17 bit 7).
// @lift 00721470
// @this none   (record in ECX, output in EAX)
// @branches 0
// @indirect 0
void decode_packed_record_00721470(void *outPtr, const uint8_t *record)
{
    PackedRecordOut *out = reinterpret_cast<PackedRecordOut *>(outPtr);
    uint32_t packed = *reinterpret_cast<const uint32_t *>(record);
    out->magnitude = packed & 0x7FFFFFFFu;                 // +0x00
    out->angle = static_cast<float>(static_cast<int8_t>(record[4])) / static_cast<float>(kAngleScale120); // +0x04
    out->norm1 = static_cast<float>(record[5]) / static_cast<float>(kByteScale255); // +0x08
    out->norm2 = static_cast<float>(record[6]) / static_cast<float>(kByteScale255); // +0x0C
    uint8_t flags = record[7];
    out->bit0 = flags & 1;                                 // +0x10
    out->bit6 = (flags >> 6) & 1;                          // +0x11
    out->bit1 = (flags >> 1) & 1;                          // +0x12
    out->bit2 = (flags >> 2) & 1;                          // +0x13
    out->bit3 = (flags >> 3) & 1;                          // +0x14
    out->bit4 = (flags >> 4) & 1;                          // +0x15
    out->bit5 = (flags >> 5) & 1;                          // +0x16
    out->bit7 = (flags >> 7) & 1;                          // +0x17
    out->sign = packed >> 31;                              // +0x18
}
// 0x00739220 - integer twist over a 0x68 x 6 word block. The masks
// (0x7FFFFFFF, 0x9908B0DF) and the shift/xor form are the MT19937 twist; the
// exact array layout around the block is not established, so the recurrence is
// written as the lift shows it: for each word, y = ((a ^ b) & 0x7FFFFFFF) ^ b;
// out = (y >> 1) ^ (y & 1 ? 0x9908B0DF : 0) ^ c, with c 396 words ahead.
// @lift 00739220
// @this none   (state block in ECX)
// @branches 1
// @indirect 0
void mt19937_twist_00739220(uint32_t *state)
{
    uint32_t *src = state + 2;                             // first read (eax - 0x630)
    uint32_t *xorSrc = state + 0x18E;                      // first xor source (eax)
    uint32_t *dst = state + 0x271;                         // first store (eax + 0x38C)
    for (int group = 0x68; group != 0; --group) {
        uint32_t a = src[0];
        for (int k = 0; k < 6; ++k) {
            uint32_t b = src[k + 1];
            uint32_t y = ((a ^ b) & 0x7FFFFFFFu) ^ b;
            dst[k] = (y >> 1) ^ ((y & 1) ? 0x9908B0DFu : 0) ^ xorSrc[k];
            a = b;
        }
        src += 6;
        xorSrc += 6;
        dst += 6;
    }
}
// 0x005FF900 - initialise a large render object: type 0x12, zeroed counters,
// a 0x60-byte block at +0x3BC, a 0x14-entry array of 0x28-byte records at
// +0x460, and a 0x1F8-byte buffer at +0x7B8; then tail-calls 0x005FFAB0.
// @lift 005FF900
// @this none   (raw initialisation target in ESI; no typed member view)
// @branches 1
// @indirect 0
void *init_render_object_005FF900(void *object)
{
    uint8_t *o = static_cast<uint8_t *>(object);           // esi
    *reinterpret_cast<float *>(o + 0x37C) = 0.0f;          // +0x37C
    *reinterpret_cast<uint32_t *>(o) = 0x12;               // +0x00
    *reinterpret_cast<uint32_t *>(o + 0x04) = 0;          // +0x04
    for (int off = 0x370; off <= 0x3B8; off += 4)          // +0x370..+0x3B8
        *reinterpret_cast<uint32_t *>(o + off) = 0;
    memset_008C6F7E(o + 0x3BC, 0, 0x60);                   // 0x008C6F7E
    *reinterpret_cast<uint32_t *>(o + 0x41C) = 0xFFFFFFFFu; // +0x41C
    for (int off = 0x420; off <= 0x454; off += 4)          // +0x420..+0x454
        *reinterpret_cast<uint32_t *>(o + off) = 0;
    for (int off = 0x428; off <= 0x448; off += 8)          // float zeroes interleaved
        *reinterpret_cast<float *>(o + off) = 0.0f;
    for (int i = 0; i < 0x14; ++i) {                       // +0x460, stride 0x28
        uint8_t *entry = o + 0x460 + i * 0x28;
        for (int w = 0; w < 8; ++w)
            *reinterpret_cast<uint32_t *>(entry + w * 4) = 0;
        *reinterpret_cast<uint8_t *>(entry + 0x18) = 0;
    }
    for (int off = 0x778; off <= 0x794; off += 4)          // +0x778..+0x794
        *reinterpret_cast<uint32_t *>(o + off) = 0;
    *reinterpret_cast<uint32_t *>(o + 0x798) = 0xFFFFFFFFu; // +0x798
    for (int off = 0x79C; off <= 0x7B0; off += 4)          // +0x79C..+0x7B0
        *reinterpret_cast<uint32_t *>(o + off) = 0;
    *reinterpret_cast<float *>(o + 0x7B4) = 0.0f;          // +0x7B4
    memset_008C6F7E(o + 0x7B8, 0, 0x1F8);                  // 0x008C6F7E
    render_object_init_tail_005FFAB0(o);                    // 0x005FFAB0 (tail)
    return o;
}
// 0x0083B5A0 - bind a render task: object in ESI, argument at [ebp+8]. Runs
// two 0x0083AFA0 begin/end pairs around the lock-protected setup: the task
// field +0x368 is set to the fixed 0x0076F9C0 handler and +0x3B0 to the
// argument. The lock object 0x00EABAAC is acquired/released through the two
// function pointers at 0x00943170/0x0094316C when 0x00A5C33F is set.
// @lift 0083B5A0
// @this esi
// @class clRenderTask
// @branches 4
// @indirect 4
void bind_render_task_0083B5A0(void *object, void *arg)
{
    clRenderTask *task = reinterpret_cast<clRenderTask *>(object);
    render_task_begin_0083AFA0();                          // 0x0083AFA0
    if (g_renderLockByte != 0)                             // 0x00A5C33F
        g_renderLockAcquire(g_renderLockObject);           // [0x00943170](0x00EABAAC)
    task->handler_368 = 0x0076F9C0u;                       // +0x368
    if (g_renderLockByte != 0)
        g_renderLockRelease(g_renderLockObject);           // [0x0094316C](0x00EABAAC)
    render_task_begin_0083AFA0();                          // 0x0083AFA0
    if (g_renderLockByte != 0)
        g_renderLockAcquire(g_renderLockObject);
    task->field_3B0 = arg;                                 // +0x3B0
    if (g_renderLockByte != 0)
        g_renderLockRelease(g_renderLockObject);
}
}
