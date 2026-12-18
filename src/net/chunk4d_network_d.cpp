// chunk4d_network_d - 00792DB0, the sync-message builder.
#include "mkdx/net/chunk4d_network.h"
namespace mkdx {
    namespace net {
// The message hashes are the guest's own 32-bit field ids; no meaning is
// claimed for them beyond the order they are sent in.
enum SyncField : uint32_t {
    kField95A5A696 = 0x95A5A696u,
    kFieldCACF72C  = 0x0CACF72Cu,
    kField7BABC7BA = 0x7BABC7BAu,
    kFieldD7C1A968 = 0xD7C1A968u,
    kFieldB0335A39 = 0xB0335A39u,
    kField293A0B83 = 0x293A0B83u,
    kField5E3D3B15 = 0x5E3D3B15u,
    kField634B798D = 0x634B798Du,
    kFieldD9BE69B4 = 0xD9BE69B4u,
    kField41490FEF = 0x41490FEFu,
    kField5A153B7E = 0x5A153B7Eu,
    kFieldA506EF3  = 0x0A506EF3u,
    kField417D8900 = 0x417D8900u,
    kFieldF81017AB = 0xF81017ABu,
    kField512F3DE  = 0x0512F3DEu,
};
// One guest message send: the object pointer lives at self+0x64, its +0x14 is
// the send function, and the receiver is the address of that pointer field.
static void send_field_message(uint32_t ownerField, uint32_t field, uint32_t value)
{
    uint32_t obj = *(uint32_t *)ownerField;
    void (*send)(uint32_t, uint32_t, uint32_t) =
        *(void (**)(uint32_t, uint32_t, uint32_t))(obj + 0x14);
    send(ownerField, field, value);
}
// ---------------------------------------------------------------------------
// @lift 00792DB0
// @branches 23
// @indirect 15
// @delegatedGlobals 0x00A57ABC
// ---------------------------------------------------------------------------
// network__member_00792DB0: fills the sync record (self in ECX) and emits its
// message set. field_90 selects one of three message groups (5, 3/4, other);
// field_98 indexes two 12-byte tables at 0x98FDE0 / 0x98FE20; field_9C is the
// state value that drives the trailing switch (jump table 0x7930C8, 5 cases).
void network__member_00792DB0(SyncMsg *self)
{
    *(float *)((uint8_t *)self + 0x04) = 0.0f;    // 0x792DD3
    *(uint16_t *)((uint8_t *)self + 0xCD) = 1;    // 0x792DD6
    *(uint8_t *)((uint8_t *)self + 0xCC) = 0;     // 0x792DDF
    *(uint32_t *)((uint8_t *)self + 0xC8) = 3;    // 0x792DE6
    self->byte_08 = 0;                           // 0x792DEC
    ((AuthScene08 *)g_EC2A08)->byte_165 = 1;      // 0x792DF0
    uint32_t mode = 0;                           // [ebp-0x88]
    uint32_t owner = (uint32_t)self + 0x64;       // edi = &field_64

    switch (self->field_90) {
    case 5: {                                    // 0x792E06
        mode = 1;
        static const uint32_t kSelector[20] = {   // [ebp-0x54]
            0, 0, 1, 3, 3, 1, 0, 2, 3, 1, 2, 3, 3, 2, 0, 4, 4, 0, 4, 2
        };
        uint32_t value = kSelector[self->field_98]; // 0x792E6C
        uint32_t entry = value * 3;               // 0x792E70
        send_field_message(owner, kField95A5A696, g_syncTable_98FDE0[entry]);     // 0x792E8B
        send_field_message(owner, kFieldCACF72C,  g_syncTable_98FDE0[entry + 1]); // 0x792EA0
        send_field_message(owner, kField7BABC7BA, g_syncTable_98FDE0[entry + 2]); // 0x792F59
        break;
    }
    case 3:                                      // 0x792EAF
    case 4: {
        mode = 2;                                // 0x792EC7
        uint32_t index = self->field_98;          // 0x792EBC
        uint32_t selector;
        switch (index) {
        case 0x0F: case 0x12: selector = 1; break; // 0x792EEF
        case 0x10: selector = 2; break;            // 0x792EF4
        case 0x11: case 0x13: case 0x14: selector = 3; break; // 0x792EEB
        default: selector = 0xFFFFFFFFu; break;    // 0x792F0B: no send
        }
        if (selector != 0xFFFFFFFFu)
            send_field_message(owner, kFieldD7C1A968, selector); // 0x792F09
        uint32_t entry = index * 12;              // 0x792F14/1D
        send_field_message(owner, kFieldB0335A39, g_syncTable_98FE20[entry / 4]);     // 0x792F29
        send_field_message(owner, kField293A0B83, g_syncTable_98FE20[entry / 4 + 1]); // 0x792F41
        send_field_message(owner, kField5E3D3B15, g_syncTable_98FE20[entry / 4 + 2]); // 0x792F59
        break;
    }
    default:
        break;
    }

    send_field_message(owner, kField634B798D, self->field_9C > 1 ? 0 : 1); // 0x792F7C
    send_field_message(owner, kFieldD9BE69B4, 1); // 0x792F8D
    if ((int32_t)mode <= 0)                       // 0x792F95
        goto finalMessage;

    send_field_message(owner, kField41490FEF, 1); // 0x792FAA
    send_field_message(owner, kField5A153B7E, mode - 1); // 0x792FC1
    {
        uint32_t state = self->field_9C;
        uint32_t value;
        switch (state) {                         // 0x792FCE jump table 0x7930C8
        case 0: value = (self->field_90 != 5); break;        // 0x792FD5
        case 1: value = (self->field_90 != 5) + 2; break;    // 0x792FE3
        case 2: value = (self->field_90 != 5) + 4; break;    // 0x792FF4
        case 3: value = (self->field_90 != 5) + 6; break;    // 0x793005
        default: {                               // 0x793016
            char text[0x84];
            text[0] = 0;                         // 0x793021
            memset(text + 1, 0, 0x7F);            // 0x793028
            sprintf(text, (const char *)0x9FA098, state); // 0x793040
            value = 0;                           // ebx stays 0 in this case
            break;
        }
        }
        send_field_message(owner, kFieldA506EF3, value); // 0x793057
    }

finalMessage:                                    // 0x79305B
    {
        uint32_t state = self->field_9C;
        if ((int32_t)state >= 2 && (int32_t)state <= 4) { // 0x793061/66
            uint32_t sound = self->field_90;
            if ((int32_t)sound >= 0) {            // 0x793073
                if ((int32_t)sound <= 4)          // 0x793078
                    goto sendState;
                if (sound == 5 && (int32_t)state >= 4) // 0x79307D/82
                    goto sendState;
            }
        }
        goto lastMessage;
sendState:                                       // 0x793084
        send_field_message(owner, kField417D8900, state - 1); // 0x793093
        send_field_message(owner, kFieldF81017AB, 1); // 0x7930A4
    }
lastMessage:                                     // 0x7930A6
    send_field_message(owner, kField512F3DE, 1);  // 0x7930B5
    __security_check_cookie(g_securityCookie);    // 0x7930BF
}
    }
}
