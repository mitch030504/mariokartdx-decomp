// chunk4d_network_p - 008A7A70, the SystemImpl update.
// A long sequence of descriptor messages sent through the object at 0xEC337C:
// a 0x44-byte descriptor at [ebp-0x54] is filled and passed to vtable slots
// 0x14C/0x150/0x154/0x158 together with a destination address inside self.
// The descriptor fields are named by their frame offset (dNN = ebp-0xNN) and
// every command value and selection chain is transcribed from the lift.
#include "mkdx/net/chunk4d_network.h"
namespace mkdx {
    namespace net {
// Message descriptor at [ebp-0x54]; field dNN is the dword at ebp-0xNN.
struct MsgDesc {
    uint32_t d00, d04, d08, d0C, d10, d14, d18, d1C, d20, d24, d28, d2C,
             d30, d34, d38, d3C, d40;
};
static void send_message(uint32_t obj, uint32_t slot, MsgDesc *desc, uint32_t dest)
{
    uint32_t *vt = *(uint32_t **)obj;
    ((void (*)(uint32_t, MsgDesc *, uint32_t))vt[slot / 4])(obj, desc, dest);
}
static void vcall(uint32_t obj, uint32_t slot, uint32_t a = 0, uint32_t b = 0)
{
    uint32_t *vt = *(uint32_t **)obj;
    ((void (*)(uint32_t, uint32_t, uint32_t))vt[slot / 4])(obj, a, b);
}
// ---------------------------------------------------------------------------
// @lift 008A7A70
// @this edi
// @class SystemImpl
// @branches 42
// @indirect 16
// @delegatedGlobals 0x00A57ABC
// ---------------------------------------------------------------------------
// SystemImpl__update: SystemImpl per-frame update ([ebp+8] = a two-dword
// source record). Copies the record into self+0x2BC/+0x2C0, initializes
// self+0x2B4..0x2C8, emits the descriptor stream and finally stores three
// computed flags at self+0x1F0..0x1F8 before 0x8A87B0.
uint32_t SystemImpl__update(SystemImpl *self, uint32_t *source)
{
    const uint32_t one = 1;
    uint32_t obj = g_global_EC337C;              // 0x8A7ACD [0xec337c]
    self->field_2B4 = 0;                        // 0x8A7A99
    self->field_2B8 = 0;                        // 0x8A7AA4
    self->field_2BC = source[0];                // 0x8A7AAA
    self->field_2C0 = source[1];                // 0x8A7AB0
    self->field_2C4 = 0;                        // 0x8A7ABD float 0.0
    self->field_2C8 = 0x3F800000u;              // 0x8A7AC7 float 1.0

    MsgDesc desc;                               // [ebp-0x54]
    memset(&desc, 0, 0x44);                     // 0x8A7AD4
    desc.d24 = 2;                               // 0x8A7AE1
    desc.d30 = 2;                               // 0x8A7AE4
    desc.d3C = 0x0F0F0F0F;                       // 0x8A7AF0
    desc.d40 = 0x0F0F0F0F;                       // 0x8A7AF3
    send_message(obj, 0x14C, &desc, (uint32_t)(uintptr_t)self + 0x04); // 0x8A7B2F

    desc.d28 = 6;                               // 0x8A7B41
    desc.d34 = 6;                               // 0x8A7B44
    desc.d24 = 5;                               // 0x8A7B65
    desc.d2C = one;                             // 0x8A7B4D
    desc.d30 = 2;                               // 0x8A7B6F
    desc.d38 = 0;                               // 0x8A7B76
    send_message(obj, 0x14C, &desc, (uint32_t)(uintptr_t)self + 0x08); // 0x8A7B79

    desc.d24 = 5;                               // 0x8A7B7B
    desc.d28 = 2;                               // 0x8A7B93
    desc.d2C = 0;                               // 0x8A7B9A
    send_message(obj, 0x14C, &desc, (uint32_t)(uintptr_t)self + 0x0C); // 0x8A7B9D

    desc.d24 = 0;                               // 0x8A7BB0
    desc.d28 = 6;                               // 0x8A7BB3
    desc.d2C = 0;                               // 0x8A7BBA
    send_message(obj, 0x14C, &desc, (uint32_t)(uintptr_t)self + 0x10); // 0x8A7BBD

    desc.d24 = 2;                               // 0x8A7BCF
    desc.d28 = 2;                               // 0x8A7BD2
    desc.d2C = 0;                               // 0x8A7BDB
    send_message(obj, 0x14C, &desc, (uint32_t)(uintptr_t)self + 0x14); // 0x8A7BDE

    desc.d24 = 0;                               // 0x8A7BF1
    desc.d28 = 4;                               // 0x8A7BF4
    desc.d2C = 0;                               // 0x8A7BFB
    send_message(obj, 0x14C, &desc, (uint32_t)(uintptr_t)self + 0x18); // 0x8A7BFE

    desc.d24 = 0xA;                             // 0x8A7C11
    desc.d28 = 4;                               // 0x8A7C18
    desc.d2C = 0;                               // 0x8A7C1F
    send_message(obj, 0x14C, &desc, (uint32_t)(uintptr_t)self + 0x1C); // 0x8A7C22

    // 0x8A7C24: three sends through slot 0x154 into self+0x20..+0x28
    desc.d18 = 3;                               // 0x8A7C44 [ebp-0x38]
    for (uint32_t i = 0; i < 3; ++i) {           // 0x8A7C53 loop
        desc.d20 = (i == 0) ? 0u : (i == 1) ? 2u : 3u; // 0x8A7C62..74
        send_message(obj, 0x154, &desc,
                     (uint32_t)(uintptr_t)self + 0x20 + i * 4); // 0x8A7C89
    }

    // 0x8A7C98: 0x20 sends through slot 0x150
    memset(&desc, 0, 0x34);                     // 0x8A7CA0
    desc.d20 = 0xFFFF;                          // 0x8A7CAD word
    {
        uint32_t dest = (uint32_t)(uintptr_t)self + 0x2C; // [ebp-0x60]
        for (uint32_t i = 0; i < 0x20; ++i) {    // 0x8A7CC3 loop
            uint32_t r3 = (i >> 3) % 3;          // 0x8A7DAC idiv
            uint32_t b2 = (i >> 2) % 2;          // 0x8A7DB6
            uint32_t b1 = (i >> 1) % 2;          // 0x8A7DCC
            uint32_t b0 = i & 1;                 // 0x8A7DDD
            uint32_t qr = (((uint32_t)(((uint64_t)i * 0xAAAAAAABu) >> 32)) >> 4) % 3; // 0x8A7DF4
            desc.d2C = r3;                      // 0x8A7DBB [ebp-0x64]
            desc.d34 = (i >> 2) % 2;             // 0x8A7DD8 [ebp-0x5C]
            desc.d30 = i & one;                 // 0x8A7DDF [ebp-0x60]
            desc.d38 = (int32_t)i >= 0x10 ? 1 : 0; // 0x8A7CE1 [ebp-0x3C]
            desc.d3C = ((i >> 2) % 2) != 0 ? 1 : 0; // 0x8A7CE9 [ebp-0x40]
            switch (i & 7) {                    // 0x8A7CF7 table 0x8A7FDC
            case 0: desc.d10 = 0; break;
            case 1: desc.d10 = 2; break;
            case 2: desc.d10 = 3; break;
            case 3: desc.d10 = 4; break;
            case 4: desc.d10 = 5; break;
            case 5: desc.d10 = 6; break;
            case 6: desc.d10 = 7; break;
            default: desc.d10 = 8; break;
            }
            switch (r3) {                      // 0x8A7E14
            case 0: desc.d10 = 3; break;        // ecx = 3
            case 1: desc.d10 = 0; break;
            case 2: desc.d10 = 2; break;
            default: break;
            }
            // 0x8A7E35: the b2/b1/b0 chain
            if (b2 == 0) {
                if (b1 == 0) {
                    if (b0 == 0) desc.d10 = 0;
                    else if (b0 == 1) desc.d10 = 0;
                } else if (b1 == 1) {
                    if (b0 == 0) desc.d10 = 4;
                    else if (b0 == 1) desc.d10 = 5;
                }
            } else if (b2 == 1) {
                if (b1 == 0) {
                    if (b0 == 0) desc.d10 = 0x10;
                    else if (b0 == 1) desc.d10 = 0x11;
                } else if (b1 == 1) {
                    if (b0 == 0) desc.d10 = 0x14;
                    else if (b0 == 1) desc.d10 = 0x15;
                }
            }
            (void)qr;
            send_message(obj, 0x150, &desc, dest); // 0x8A7D51
            dest += 4;                         // 0x8A7D56
        }
    }

    // 0x8A7D68: 0x48 sends through slot 0x158
    memset(&desc, 0, 0x34);                     // 0x8A7D70
    desc.d18 = 3;                               // 0x8A7D8C
    desc.d24 = 0;                               // 0x8A7D93
    {
        uint32_t dest = (uint32_t)(uintptr_t)self + 0xAC; // [ebp-0x6C]
        for (uint32_t i = 0; i < 0x48; ++i) {    // 0x8A7DA0 loop
            uint32_t r3 = (i >> 3) % 3;          // 0x8A7DAC
            uint32_t b2 = (i >> 2) % 2;          // 0x8A7DB6 [ebp-0x68]
            uint32_t b1 = (i >> 1) % 2;          // 0x8A7DCC [ebp-0x5C]
            uint32_t b0 = i & 1;                 // 0x8A7DDF [ebp-0x60]
            desc.d2C = r3;                      // 0x8A7DBB [ebp-0x64]
            desc.d34 = b1;                      // 0x8A7DD8
            desc.d30 = b0;                      // 0x8A7DDF
            switch (r3) {                      // 0x8A7E14
            case 0: desc.d10 = 3; break;
            case 1: desc.d10 = 0; break;
            case 2: desc.d10 = 2; break;
            default: break;
            }
            if (b2 == 0) {                      // 0x8A7E35 chain
                if (b1 == 0) {
                    if (b0 == 0) desc.d10 = 0;
                    else if (b0 == 1) desc.d10 = 0;
                } else if (b1 == 1) {
                    if (b0 == 0) desc.d10 = 4;
                    else if (b0 == 1) desc.d10 = 5;
                }
            } else if (b2 == 1) {
                if (b1 == 0) {
                    if (b0 == 0) desc.d10 = 0x10;
                    else if (b0 == 1) desc.d10 = 0x11;
                } else if (b1 == 1) {
                    if (b0 == 0) desc.d10 = 0x14;
                    else if (b0 == 1) desc.d10 = 0x15;
                }
            }
            send_message(obj, 0x158, &desc, dest); // 0x8A7ED1
            dest += 4;                         // 0x8A7ED6
        }
    }

    // 0x8A7EE8: final block
    uint32_t saved = 0;                          // [ebp-0x5C]
    vcall(g_global_EC337C, 0xF0, (uint32_t)(uintptr_t)&saved); // 0x8A7F1B
    if (saved != 0)                             // 0x8A7F20
        vcall(saved, 0x1C, (uint32_t)(uintptr_t)&desc); // 0x8A7F2E
    uint32_t f1F0 = desc.d20;                    // 0x8A7F33 esi = [ebp-0x34]
    if (saved != 0)                             // 0x8A7F36
        vcall(saved, 0x08);                     // 0x8A7F40
    memset(&desc.d10, 0, 0x34);                  // 0x8A7F56
    self->field_1F0 = f1F0;                     // 0x8A7F49
    saved = 0;
    vcall(g_global_EC337C, 0xE8, (uint32_t)(uintptr_t)&saved, 0); // 0x8A7F6D
    if (saved != 0)                             // 0x8A7F72
        vcall(saved, 0x1C, (uint32_t)(uintptr_t)&desc.d10); // 0x8A7F80
    {
        uint32_t f40 = desc.d04;                // 0x8A7F85 [ebp-0x40]
        uint32_t f3C = desc.d08;                // [ebp-0x3C]
        uint32_t f44 = desc.d10;                // [ebp-0x44]
        self->field_1F4 = (f44 != 0);            // 0x8A7FAC
        self->field_1F5 = (f40 != 0);            // 0x8A7FB5
        self->field_1F8 = f3C;                  // 0x8A7FBB
    }
    network__helper_008A87B0();                 // 0x8A7FC1
    return (uint8_t)one;                        // 0x8A7FCB
}
    }
}
