// ---------------------------------------------------------------------------
// clLiveCameraPreview_rest.cpp - the three clLiveCameraPreview functions left
// open by the B01-math batch.
//
//   00871EB0  clLiveCameraPreviewReadSample  (vtable slot 3 of 0x00A13A84)
//   005DA530  LivePreviewFrameUpdate
//   005DF7D0  LivePreviewFrame::ComputeSize
//
// Register ABI, from the lifts (i386 MSVC, no frame-pointer args for `this`):
//   00871EB0: this = [ebp+8] (ESI), hrStatus = [ebp+0xC], 6 stack dwords.
//   005DA530: frame = ESI, ring cursor = ECX, sink = [ebp+8] (EBX).
//   005DF7D0: this = EDX, out = EAX.
// ---------------------------------------------------------------------------
#include "mkdx/math/clLiveCameraPreview_rest.h"
#include <cstring>
namespace mkdx {
// Imported / external helpers (IAT slot in the comment).
void EnterCriticalSection(void *cs);          // 0x00943170
void LeaveCriticalSection(void *cs);          // 0x0094316C
void InitializeCriticalSection(void *cs);     // 0x00943178
void MemsetGuest(void *dst, int value, uint32_t size); // 0x008C6F7E (LIKELY memset)
// The sink of 005DA530 ([ebp+8]). Its +0x1C..+0x2E words overlap the
// clLiveCameraPreview layout of the parent header, but the body uses them as
// counters/floats, so they are modelled here as their own record and the
// identity of the object is LIKELY only.
struct PreviewSink {
    uint8_t pad00[0x14];
    uint32_t frameTag14;    // +0x14
    uint32_t zero18;        // +0x18
    uint32_t index1C;       // +0x1C
    uint32_t accum20;       // +0x20
    float one24;            // +0x24
    float scale28;          // +0x28
    uint8_t pending2C;      // +0x2C
    uint8_t active2D;       // +0x2D
    uint8_t flush2E;        // +0x2E
};
// Double constant at 0x00A178F8 (value not recovered from the PE here).
extern const double kRingScale;
// Double constant added to the computed row size at 0x00A17A70.
extern const double kSpanBias;
// ===========================================================================
// 005DA530 - LivePreviewFrameUpdate
//
// Turns two span descriptors (base/length at +0x44/+0x48 and +0x3C/+0x40) into
// a 16.16-style index pair on the sink, advances the ring cursor once per
// span, asks the sink to (re)compute its size, and copies the mode-1 tag.
// ===========================================================================
// Rotates the 4-slot ring and re-mixes the last slot (a 4-dword hash update).
static void RingAdvance(FrameRing *ring)
{
    if (ring->flag10 == 0)                 // +0x10
        return;
    uint32_t mixed = (ring->slots[0] << 11) ^ ring->slots[0];
    ring->slots[0] = ring->slots[1];       // +0x04 -> +0x00
    ring->slots[1] = ring->slots[2];       // +0x08 -> +0x04
    uint32_t last = ring->slots[3];        // +0x0C
    ring->slots[3] = (((last >> 11) ^ mixed) >> 8) ^ last ^ mixed;
    ring->slots[2] = last;                 // +0x0C -> +0x08
}
// Position of a span inside the ring: lo when empty, otherwise the ring
// cursor modulo the span width, offset by lo (unsigned division as in the
// lift).
static int32_t RingIndex(FrameRing *ring, int32_t lo, int32_t hi)
{
    if (lo == hi)
        return lo;
    uint32_t span = static_cast<uint32_t>(hi - lo);
    return static_cast<int32_t>(ring->slots[3] % span) + lo;
}
// The (index > 0 ? index : 0) << 16 idiom the lift builds with
// neg/setns/dec/and/shl.
static uint32_t PositiveIndexShifted(int32_t index)
{
    return (index > 0 ? static_cast<uint32_t>(index) : 0u) << 16;
}
// @lift 005DA530
// @this esi
// @class LivePreviewFrame
// @branches 5
// @indirect 0
void LivePreviewFrameUpdate(LivePreviewFrame *frame, PreviewSink *sink,
                            FrameRing *ring)
{
    sink->flush2E = 0;                          // +0x2E
    sink->pending2C = static_cast<uint8_t>(frame->readFlag0C & 1); // +0x2C

    // --- first span: +0x44 base, +0x48 length ---
    int32_t lo1 = static_cast<int32_t>(frame->field44)
                - static_cast<int32_t>(frame->field48);  // sub eax, edx
    int32_t hi1 = static_cast<int32_t>(frame->field44)
                + static_cast<int32_t>(frame->field48);  // lea edi, [eax+edx]
    RingAdvance(ring);
    int32_t pos1 = RingIndex(ring, lo1, hi1);

    sink->accum20 = 0;                         // +0x20
    sink->index1C = PositiveIndexShifted(pos1); // +0x1C

    // --- second span: +0x3C base, +0x40 length ---
    int32_t lo2 = static_cast<int32_t>(frame->field3C)
                - static_cast<int32_t>(frame->field40);
    int32_t hi2 = static_cast<int32_t>(frame->field3C)
                + static_cast<int32_t>(frame->field40);
    RingAdvance(ring);
    int32_t pos2 = RingIndex(ring, lo2, hi2);

    sink->one24 = 1.0f;                         // +0x24
    float denom = static_cast<float>(
        static_cast<double>(static_cast<int32_t>(sink->index1C)) * kRingScale);
    sink->accum20 -= PositiveIndexShifted(pos2); // +0x20
    sink->scale28 = 1.0f / denom;               // +0x28

    frame->ComputeSize(sink);                  // 0x005DF7D0

    if (frame->mode78 == 1) {                   // +0x78
        sink->zero18 = 0;                      // +0x18
        sink->frameTag14 = frame->fieldA0;      // +0x14 <- +0xA0
    }
}
// ===========================================================================
// 005DF7D0 - LivePreviewFrame::ComputeSize
//
// Derives the pixel size of the frame from the span dimensions: the row
// product at out[2], the scaled span at out[4] and the leading edge at out[0]
// (zero when the width does not exceed the height).
// ===========================================================================
// @lift 005DF7D0
// @this edx
// @class LivePreviewFrame
// @branches 2
// @indirect 0
void LivePreviewFrame::ComputeSize(void *outArg)
{
    if (mode78 != 0)                           // +0x78
        return;
    uint32_t *out = static_cast<uint32_t *>(outArg);
    out[2] = field90 * field84;                 // +0x90 * +0x84 -> [eax+8]
    out[1] = 0;                                // [eax+4]
    out[3] = 0;                                // [eax+0xC]

    float inv = 1.0f / static_cast<float>(field88);        // fdivrp model
    float size = static_cast<float>(
        static_cast<double>(inv) * static_cast<double>(field84) + kSpanBias);
    out[4] = *reinterpret_cast<uint32_t *>(&size);         // [eax+0x10]

    if (static_cast<int32_t>(field84) >= static_cast<int32_t>(field88)) {
        out[0] = 0;                            // fldz path
    } else {
        float edge = size - 1.0f;               // fsubp st(1)
        out[0] = *reinterpret_cast<uint32_t *>(&edge);
    }
}
// ===========================================================================
// 00871EB0 - clLiveCameraPreviewReadSample
//
// Source-reader completion callback. Locks the preview, takes the delivered
// sample (when one arrived and the status is not an error), asks it for its
// buffer, converts/copies the frame into the inline buffer, then either
// requests the next sample or records that the read finished.
// ===========================================================================
// @lift 00871EB0
// @this esi
// @class clLiveCameraPreview
// @branches 15
// @indirect 9
// @extra 0x04,0x1A8 (the critical section and the inline buffer are passed by address)
int32_t clLiveCameraPreviewReadSample(clLiveCameraPreview *self, int32_t hrStatus,
                                      uint32_t arg2, uint32_t arg3,
                                      uint32_t arg4, uint32_t arg5,
                                      void *sample)
{
    (void)arg2;
    (void)arg3;
    (void)arg4;
    int32_t result = 0;
    if (hrStatus < 0)
        result = hrStatus;                     // jns

    EnterCriticalSection(&self->lock);         // +0x04, 0x00943170
    if (self->activeFlag != 0) {                // +0x2D
        if (self->readPending != 0               // +0x2C
            && result >= 0 && sample != nullptr) {
            // [sample]->vtable[0x28](sample, 0, &buffer) - the out slot is the
            // stack argument word itself (the callee fills [ebp+8]).
            void *buffer = nullptr;
            uint32_t length = 0;
            typedef int32_t (*GetBufferFn)(void *self, int32_t index, void **out);
            GetBufferFn getBuffer = reinterpret_cast<GetBufferFn>(
                (*static_cast<void ***>(sample))[0xA0 / 4]);
            int32_t status = getBuffer(sample, 0, &buffer);
            (void)status;

            void *surface = buffer;            // [ebp+8], filled above
            if (surface != nullptr) {
                // [surface]->vtable[3](&length, &sample, &frame)
                typedef int32_t (*LockFn)(void *self, uint32_t *length,
                                          void **sampleOut, void **frameOut);
                LockFn lockFn = reinterpret_cast<LockFn>(
                    (*static_cast<void ***>(surface))[0xC / 4]);
                if (lockFn(surface, &length, &sample, &buffer) >= 0) {
                    // height is the signed +0x44; a negative value walks to
                    // the last row.
                    int32_t rows = static_cast<int32_t>(self->format); // +0x44
                    uint8_t *dst = static_cast<uint8_t *>(buffer);
                    if (rows < 0) {
                        uint32_t count = static_cast<uint32_t>(
                            rows < 0 ? -rows : rows);
                        int32_t pitch = static_cast<int32_t>(
                            self->byte190 != 0 ? self->height : self->width) - 1;
                        dst += count * static_cast<uint32_t>(pitch);
                        buffer = dst;
                    }
                    if (self->buffer18C != nullptr) {   // +0x18C
                        typedef void (*ConvertFn)(void *dstBuffer, int32_t srcStride,
                                                  void *src, int32_t height,
                                                  int32_t spanHeight,
                                                  int32_t spanWidth);
                        ConvertFn convert = reinterpret_cast<ConvertFn>(
                            self->field194);            // +0x194
                        convert(self->buffer18C, static_cast<int32_t>(self->field34) * 4,
                                buffer, static_cast<int32_t>(self->format),
                                static_cast<int32_t>(self->height),
                                static_cast<int32_t>(self->stride));
                        self->field198 = self->stride;   // +0x198 <- +0x40
                        self->field19C = self->height;   // +0x19C <- +0x3C
                        self->field1A0 = arg5;          // [ebp+0x20]
                        self->field1A4 = length;        // [ebp-4]
                        MemcpyGuest(self->frameBuffer, dst,
                                    length);            // +0x1A8, 0x008C6E50
                    }
                    self->readPending = 0;              // +0x2C
                    self->flushFlag = 1;                // +0x2E
                }
                // Release the surface (slot 2) whether or not the copy ran.
                typedef void (*ReleaseFn)(void *self);
                ReleaseFn release = reinterpret_cast<ReleaseFn>(
                    (*static_cast<void ***>(surface))[2]);
                release(surface);
            }
        }

        if (self->activeFlag != 0) {            // +0x2D
            if (result >= 0 && self->sourceReader != nullptr) { // +0x1C
                // IMFSourceReader::ReadSample(-4, 0, 0, 0, 0, 0)
                typedef int32_t (*ReadFn)(void *self, int32_t stream,
                                          uint32_t flags, void *a, void *b,
                                          void *c, void *d);
                ReadFn read = reinterpret_cast<ReadFn>(
                    (*static_cast<void ***>(self->sourceReader))[0x24 / 4]);
                result = read(self->sourceReader, -4, 0, 0, 0, 0, 0);
            }
            if (self->activeFlag != 0 && result >= 0) {
                self->readDone = 1;            // +0x2F
                LeaveCriticalSection(&self->lock);
                return result;
            }
        }
    }
    self->readDone = 0;                        // +0x2F
    LeaveCriticalSection(&self->lock);
    return result;
}
}
