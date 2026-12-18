// B12-render continuation 4: the float getter bridge.
#include <cstdint>
#include "mkdx/render/FloatTrack.h"
namespace render {
// @lift 0088A2B0
// @this esi
// @class render::FloatTrack
// @branches 6
// @indirect 2   (object vtable +4 on the sample path, own vtable +0x7C at the end)
// @cc cdecl 1 (this in EAX, moved to ESI; float argument at [ebp+8], ret 4)
//
// Samples the owner at +0x24 through its +0x14 object's vtable slot +4, then
// compares the returned float against the record at +0x18: the value is
// accepted when >= record[3] (int at +0xC) and == record[3] + record[4] (int
// at +0x10). The +0x40 byte caches the result; on success it is pushed to
// 0x0088A3C0 / 0x0088A370 (or the caller's argument when +0x41 is set), then
// the +0x3C float goes through vtable +0x7C and +0x40 is copied to +0x41.
bool FloatTrackUpdate(FloatTrack* self, float arg)
{
    float local = 0.0f;                                       // [ebp-4]
    uint8_t valid = self->byte40;                             // 0x0088A2C1
    FloatTrackOwner* owner = reinterpret_cast<FloatTrackOwner*>(self->field24); // +0x24
    if (owner != nullptr && owner->byte40 != 0) {             // 0x0088A2C6 / 0x0088A2CD
        void* object = owner->field14;                        // +0x14
        void** vt = *reinterpret_cast<void***>(object);
        float sampled = reinterpret_cast<float (*)(void*)>(vt[1])(
            reinterpret_cast<uint8_t*>(owner) + 0x14);        // 0x0088A2D8
        local = sampled;                                      // 0x0088A2DA fstp [ebp-4]
        int32_t* record = static_cast<int32_t*>(self->field18); // +0x18
        float low = static_cast<float>(record[3]);             // 0x0088A2E0 fild [ecx+0xC]
        // x87: fcom st(1) with st0 = local, st1 = low; C0 set when local < low.
        if (!(local < low)) {                                  // 0x0088A2F3 jne
            float high = low + static_cast<float>(record[4]);  // 0x0088A2F8 faddp st(2) ([ecx+0x10])
            // x87: fcomp st(1); C2|C3 set for unordered or not equal.
            if (high == local) {                              // 0x0088A309 jne
                valid = 1;                                    // 0x0088A30B
            } else {
                valid = 0;                                    // 0x0088A311
            }
        } else {
            valid = 0;                                        // L_0088A30F..0x0088A311
        }
    }
    self->byte40 = valid;                                     // 0x0088A318
    if (valid) {                                              // 0x0088A31D
        if (self->byte41 == 0) {                               // 0x0088A324
            float_track_emit_0088A3C0(local);                 // 0x0088A329 (remaining x87 value)
            float_track_set_0088A370(0.0f);                    // 0x0088A334
        } else {
            float_track_set_0088A370(arg);                     // 0x0088A343 ([ebp+8])
        }
    }
    void** vt = *reinterpret_cast<void***>(self);              // 0x0088A34C
    float value3C = self->float3C;                             // 0x0088A34E
    reinterpret_cast<void (*)(void*, float)>(vt[0x7C / 4])(self, value3C); // 0x0088A35A
    self->byte41 = self->byte40;                              // 0x0088A35F
    return valid != 0;
}
}
