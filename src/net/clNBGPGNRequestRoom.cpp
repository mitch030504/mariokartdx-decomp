// clNBGPGNRequestRoom - GN matchmaking "RequestRoom" message family.
#include "mkdx/net/clNBGPGNRequestRoom.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace net {
// --- externals ------------------------------------------------------------
void gn_frame_queue_006F8210(void *owner, int index, const void *frame);  // 0x006F8210
void slot_flags_test_006FB5B0(int index, uint8_t *base);                 // 0x006FB5B0
void gn_log_00830E90(const void *format, ...);                            // 0x00830E90
// --- room-request senders -------------------------------------------------
// Common shape (all eight, proven by the lift): lock the state mutex, read
// field_28 (slot index) and field_14 (value), unlock, then when the index is
// in range queue one 0x009ED628 frame through 0x006F8210 with g_netSyncOwner
// and finally touch the slot flags (CountFlags or CheckFlags).
// The exact placement of the constants inside the stack frame is inferred
// from the stack writes; the message type is the documented per-function
// constant below.
static clNBGPGNRequestState *StateOf(void *owner)
{
    return *reinterpret_cast<clNBGPGNRequestState **>(static_cast<uint8_t *>(owner) + 4);
}
// --- slot timer walk ------------------------------------------------------// 0x00868D60: network log writer (parent batch).
void network_log_write(int level, const char *text, uint32_t length);
// 0x006F83F0: parses a GN frame into the record in ESI (outside the batch; the
// record pointer travels in ESI, the two stack arguments are modelled).
void gn_frame_parser_006F83F0(uint32_t data, uint32_t length);
// --- message record (vtable 0x009ED628) -----------------------------------
// @lift 006F8500
// @this ecx
// @class clNBGPGNRequestMessage
// @branches 2
// @indirect 0
//
// vtable slot 1, ret 8 (src, available). When available >= 1 and field_04 is
// the RequestRoom state 4, imports one signed byte into field_0C and returns
// 1; otherwise returns available - 1 (short read) or 0 (wrong state).
int clNBGPGNRequestMessage::ImportRecord(const uint8_t *src, int available)
{
    if (available < 1)
        return available - 1;
    if (field_04 != 4)
        return 0;
    field_0C = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(src[0])));
    return 1;
}
// @lift 006F8530
// @this ecx
// @class clNBGPGNRequestMessage
// @branches 1
// @indirect 0
//
// vtable slot 2, ret 8 (dst, available): exports the low byte of field_0C.
int clNBGPGNRequestMessage::ExportRecord(uint8_t *dst, int available)
{
    if (available < 1)
        return available - 1;
    dst[0] = static_cast<uint8_t>(field_0C);
    return 1;
}
// --- shared state ---------------------------------------------------------
// @lift 006F9AE0
// @this esi
// @class clNBGPGNRequestState
// @branches 0
// @indirect 2
// @extra 0x2C (per-slot values indexed by the stack argument)
//
// Locks the mutex at +0x10, stores the float argument at values[index],
// unlocks. ret 8.
void clNBGPGNRequestState::SetValue(float value, int index)
{
    g_waitForSingleObject(reinterpret_cast<void *>(field_10), 0xFFFFFFFF);
    values_2C[index] = value;
    g_releaseMutex(reinterpret_cast<void *>(field_10));
}
// @lift 006F9C30
// @this edi
// @class clNBGPGNRequestState
// @branches 4
// @indirect 3
// @extra 0x18 0x3C (flag array and kind bytes indexed by the register argument)
//
// Locks the mutex and scans the four flag bytes of group `index` at +0x18: a
// byte with bit0 set and bit1 clear stops the scan. Returns true when all
// four bytes passed. Unlocks on both paths. ESI = index.
bool clNBGPGNRequestState::CheckFlags(int index)
{
    g_waitForSingleObject(reinterpret_cast<void *>(field_10), 0xFFFFFFFF);
    bool result = false;
    if (static_cast<uint32_t>(index) <= 3) {
        int i = 0;
        uint8_t *flag = flags_18 + index * 4;
        do {
            uint8_t value = flag[i];
            if ((value & 1) != 0) {
                result = ((value & 2) == 0) && field_3C[i] == 0;
                break;
            }
            ++i;
        } while (i < 4);
        if (i == 4)
            result = true;
    }
    g_releaseMutex(reinterpret_cast<void *>(field_10));
    return result;
}
// @lift 006F9CD0
// @this edi
// @class clNBGPGNRequestState
// @branches 5
// @indirect 3
// @extra 0x18 (flag array indexed by the register argument)
//
// Locks the mutex, counts the set bit0 across the four bytes of group
// `index` at +0x18, unlocks. Returns -1 for an out-of-range index.
// EAX = index.
int clNBGPGNRequestState::CountFlags(int index)
{
    g_waitForSingleObject(reinterpret_cast<void *>(field_10), 0xFFFFFFFF);
    int count;
    if (static_cast<uint32_t>(index) <= 3) {
        uint8_t *flag = flags_18 + index * 4;
        count = 0;
        if ((flag[0] & 1) != 0)
            count = 1;
        if ((flag[1] & 1) != 0)
            ++count;
        if ((flag[2] & 1) != 0)
            ++count;
        if ((flag[3] & 1) != 0)
            ++count;
    } else {
        count = -1;
    }
    g_releaseMutex(reinterpret_cast<void *>(field_10));
    return count;
}
// --- slot / flag helpers over a 16-byte flag base -------------------------
// @lift 006FB550
// @branches 5
// @indirect 0
//
// Counts set bit0 in the four bytes at base[index*4 .. +3]; returns -1 when
// index > 3. ECX = index, EDX = base.
int slot_flag_count(int index, uint8_t *base)
{
    if (static_cast<uint32_t>(index) > 3)
        return -1;
    int count = 0;
    if ((base[index * 4] & 1) != 0)
        count = 1;
    if ((base[index * 4 + 1] & 1) != 0)
        ++count;
    if ((base[index * 4 + 2] & 1) != 0)
        ++count;
    if ((base[index * 4 + 3] & 1) != 0)
        ++count;
    return count;
}
// @lift 006FB580
// @branches 3
// @indirect 0
//
// Returns the first i in 0..3 whose byte at base[index + i*4] has bit0 set,
// or -1 when index > 3 or none is set. ECX = index, EDX = base.
int slot_first_free(int index, uint8_t *base)
{
    if (static_cast<uint32_t>(index) > 3)
        return -1;
    uint8_t *p = base + index;
    for (int i = 0; i < 4; ++i) {
        if ((p[i * 4] & 1) != 0)
            return i;
    }
    return -1;
}
// @lift 006FB5E0
// @branches 11
// @indirect 0
//
// Slot acquire over the flag base in ESI, index in the stack argument 1
// (EBX) and `other` in EDI:
//   * find the first i with bit0 set in base[index + i*4];
//   * if found, clear that byte, then look for a fully free group and set
//     bit0|bit1 on base[index + found*4]; returns 1;
//   * when the group has no busy byte, scans for a free group, marks it the
//     same way and returns 1;
//   * returns 0 when the index is out of range or the chosen group equals
//     `other`.
int slot_acquire(uint8_t *base, int index, int other)
{
    int mask = 1;
    if (static_cast<uint32_t>(index) <= 3) {
        int i = 0;
        while ((base[index + i * 4] & mask) == 0) {
            ++i;
            if (i >= 4)
                break;
        }
        if (i < 4) {
            base[index + i * 4] = 0;
            int count = 0;
            if ((base[i * 4] & mask) != 0)
                count = mask;
            if ((base[i * 4 + 1] & mask) != 0)
                count += mask;
            if ((base[i * 4 + 2] & mask) != 0)
                count += mask;
            if ((base[i * 4 + 3] & mask) != 0)
                count += mask;
            if (count >= mask) {
                int found = -1;
                for (int g = 0; g < 4; ++g) {
                    int bits = 0;
                    if ((base[g * 4] & mask) != 0)
                        bits = mask;
                    if ((base[g * 4 + 1] & mask) != 0)
                        bits += mask;
                    if ((base[g * 4 + 2] & mask) != 0)
                        bits += mask;
                    if ((base[g * 4 + 3] & mask) != 0)
                        bits += mask;
                    if (bits == 0) {
                        found = g;
                        break;
                    }
                }
                if (found < 0)
                    return 1;
                if (found == other)
                    return 0;
                slot_flags_test_006FB5B0(index, base);
                base[index + found * 4] |= 3;
            }
            return 1;
        }
    }
    return 0;
}
// @lift 006FB670
// @branches 19
// @indirect 0
//
// Slot bookkeeping over the flag base in EDI and the group index in the stack
// argument. Clears the first busy byte of the group, counts the bits of the
// corresponding slot, then scans for a fully free group and marks it with
// bit0|bit1. Returns nothing.
int slot_find(uint8_t *base, int index)
{
    int mask = 1;
    int slot = -1;
    if (static_cast<uint32_t>(index) <= 3) {
        slot = 0;
        while ((base[index + slot * 4] & mask) == 0) {
            ++slot;
            if (slot >= 4)
                break;
        }
    }
    if (slot >= 0 && slot < 4) {
        base[index + slot * 4] = 0;
        int bits = 0;
        if ((base[slot * 4] & mask) != 0)
            bits = mask;
        if ((base[slot * 4 + 1] & mask) != 0)
            bits += mask;
        if ((base[slot * 4 + 2] & mask) != 0)
            bits += mask;
        if ((base[slot * 4 + 3] & mask) != 0)
            bits += mask;
        if (bits < mask)
            slot = -1;
    }
    int found = -1;
    for (int g = 0; g < 4; ++g) {
        int bits = 0;
        if ((base[g * 4] & mask) != 0)
            bits = mask;
        if ((base[g * 4 + 1] & mask) != 0)
            bits += mask;
        if ((base[g * 4 + 2] & mask) != 0)
            bits += mask;
        if ((base[g * 4 + 3] & mask) != 0)
            bits += mask;
        if (bits == 0) {
            found = g;
            break;
        }
    }
    if (found >= 0)
        slot = found;
    if (slot >= 0 && slot < 4)
        base[index + slot * 4] |= 3;
    return 0;
}
// @lift 006FB730
// @branches 4
// @indirect 0
//
// Clears the first busy byte at base[index + i*4]; EDX = index, ESI = base.
int slot_clear(int index, uint8_t *base)
{
    if (static_cast<uint32_t>(index) > 3)
        return -1;
    for (int i = 0; i < 4; ++i) {
        if ((base[index + i * 4] & 1) != 0) {
            base[index + i * 4] = 0;
            return i;  // the dispatcher consumes this index
        }
    }
    return -1;
}
// @lift 00717C40
// @this esi
// @class clNBGPGNRequestState
// @branches 1
// @indirect 2
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// RequestRoom type 1: frame constants 4 and 1, slot flags counted.
void SendRoomRequest1(void *owner)
{
    clNBGPGNRequestState *state = StateOf(owner);
    g_waitForSingleObject(reinterpret_cast<void *>(state->field_10), 0xFFFFFFFF);
    uint32_t value = state->field_14;
    int index = static_cast<int>(state->field_28);
    g_releaseMutex(reinterpret_cast<void *>(state->field_10));
    if (index >= 0) {
        uint32_t frame[7] = {0x009ED628, value, 0, 1, 4, 0, 0};
        gn_frame_queue_006F8210(g_netSyncOwner, index, frame);
    }
    StateOf(owner)->CountFlags(index);
}
// @lift 00717CF0
// @this esi
// @class clNBGPGNRequestState
// @branches 0
// @indirect 2
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// RequestRoom type 7: frame constants 4 and 7, slot flags counted.
void SendRoomRequest7(void *owner)
{
    clNBGPGNRequestState *state = StateOf(owner);
    g_waitForSingleObject(reinterpret_cast<void *>(state->field_10), 0xFFFFFFFF);
    int index = static_cast<int>(state->field_28);
    uint32_t value = state->field_14;
    g_releaseMutex(reinterpret_cast<void *>(state->field_10));
    uint32_t frame[7] = {0x009ED628, value, 0, 7, 4, 0, 0};
    gn_frame_queue_006F8210(g_netSyncOwner, index, frame);
    StateOf(owner)->CountFlags(index);
}
// @lift 00717D90
// @this esi
// @class clNBGPGNRequestState
// @branches 0
// @indirect 2
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// RequestRoom type 8: frame constants 4 and 8, slot flags counted.
void SendRoomRequest8(void *owner)
{
    clNBGPGNRequestState *state = StateOf(owner);
    g_waitForSingleObject(reinterpret_cast<void *>(state->field_10), 0xFFFFFFFF);
    int index = static_cast<int>(state->field_28);
    uint32_t value = state->field_14;
    g_releaseMutex(reinterpret_cast<void *>(state->field_10));
    uint32_t frame[7] = {0x009ED628, value, 0, 8, 4, 0, 0};
    gn_frame_queue_006F8210(g_netSyncOwner, index, frame);
    StateOf(owner)->CountFlags(index);
}
// @lift 00717E30
// @this edi
// @class clNBGPGNRequestState
// @branches 0
// @indirect 2
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// RequestRoom type 2: frame constants 4 and 2, flags checked.
void SendRoomRequest2(void *owner)
{
    clNBGPGNRequestState *state = StateOf(owner);
    g_waitForSingleObject(reinterpret_cast<void *>(state->field_10), 0xFFFFFFFF);
    uint32_t value = state->field_14;
    int index = static_cast<int>(state->field_28);
    g_releaseMutex(reinterpret_cast<void *>(state->field_10));
    uint32_t frame[7] = {0x009ED628, value, 0, 2, 4, 0, 0};
    gn_frame_queue_006F8210(g_netSyncOwner, index, frame);
    StateOf(owner)->CheckFlags(index);
}
// @lift 00717ED0
// @this edi
// @class clNBGPGNRequestState
// @branches 0
// @indirect 2
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// RequestRoom type 3: frame constants 4 and 3, flags checked.
void SendRoomRequest3(void *owner)
{
    clNBGPGNRequestState *state = StateOf(owner);
    g_waitForSingleObject(reinterpret_cast<void *>(state->field_10), 0xFFFFFFFF);
    uint32_t value = state->field_14;
    int index = static_cast<int>(state->field_28);
    g_releaseMutex(reinterpret_cast<void *>(state->field_10));
    uint32_t frame[7] = {0x009ED628, value, 0, 3, 4, 0, 0};
    gn_frame_queue_006F8210(g_netSyncOwner, index, frame);
    StateOf(owner)->CheckFlags(index);
}
// @lift 00717F80
// @this esi
// @class clNBGPGNRequestState
// @branches 1
// @indirect 2
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// RequestRoom type 4: frame constants 4 and 4, flags checked.
void SendRoomRequest4(void *owner)
{
    clNBGPGNRequestState *state = StateOf(owner);
    g_waitForSingleObject(reinterpret_cast<void *>(state->field_10), 0xFFFFFFFF);
    uint32_t value = state->field_14;
    int index = static_cast<int>(state->field_28);
    g_releaseMutex(reinterpret_cast<void *>(state->field_10));
    uint32_t frame[7] = {0x009ED628, value, 0, 4, 4, 0, 0};
    gn_frame_queue_006F8210(g_netSyncOwner, index, frame);
}
// @lift 0071D5E0
// @branches 2
// @indirect 0
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// RequestRoom type 5, sent only when the sync flag is set and the sync object
// exists: reads the state value through [0xEC3750]+4, queues a frame with
// constants 4 and 5.
void SendRoomRequest5(void *owner)
{
    (void)owner;
    if (g_netSyncFlag == 0 || g_netSyncObject == nullptr)
        return;
    clNBGPGNRequestState *state =
        *reinterpret_cast<clNBGPGNRequestState **>(static_cast<uint8_t *>(g_netSyncObject) + 4);
    uint32_t value = state->field_14;
    uint32_t frame[7] = {0x009ED628, value, 0, 5, 4, 0, 0};
    gn_frame_queue_006F8210(g_netSyncOwner, 0, frame);
}
// @lift 0071D660
// @branches 2
// @indirect 0
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// RequestRoom type 6, like type 5 with the constant 6.
void SendRoomRequest6(void *owner)
{
    (void)owner;
    if (g_netSyncFlag == 0 || g_netSyncObject == nullptr)
        return;
    clNBGPGNRequestState *state =
        *reinterpret_cast<clNBGPGNRequestState **>(static_cast<uint8_t *>(g_netSyncObject) + 4);
    uint32_t value = state->field_14;
    uint32_t frame[7] = {0x009ED628, value, 0, 6, 4, 0, 0};
    gn_frame_queue_006F8210(g_netSyncOwner, 0, frame);
}
// @lift 006FA060
// @class clNBGPGNRequestState (object in [ebp+8]; fields reached through ECX/EDI)
// @branches 9
// @indirect 0
// @delegatedGlobals 0x00A177E0, 0x00A17E78, 0x00A17E88
//
// ret 8 (state, compareIndex). For each of the four slots, scans the four flag
// bytes at +0x18: a byte with bit0 set and bit1 clear whose paired +0x58 word
// equals [state + 0x58 + compareIndex*4] lets the slot timer at +0x2C advance by
// the double at 0x00A177E0 once (a per-slot touched byte guards it), clamps it to
// 0x00A17E88 when it exceeds 0x00A17E78, logs it through 0x00830E90 (format
// 0x009ED46C) and sets the +0x40 acknowledge byte. A mismatch in the +0x58 word
// ends the scan for that slot. Afterwards a one-shot init: when bit 0 of
// 0x00EC3858 is clear it is set, 0x00942600 is registered with atexit and
// 0x00EC3860 is zeroed; 0x00868D60 is then called with (2, 0x009ED490, 0x14).
// The meaning of the flag bits and of the +0x58 comparison is not established.
void request_slot_update_006FA060(clNBGPGNRequestState *state, uint32_t compareIndex)
{
    uint8_t touched[4] = {0, 0, 0, 0};  // [ebp-4]

    uint8_t *slotBase = reinterpret_cast<uint8_t *>(state) + 0x2C;  // EDI
    for (uint32_t slot = 0; slot < 4; slot++, slotBase += 4) {
        for (uint32_t group = 0; group < 4; group++) {
            // the lift also re-tests slot > 3 here, dead inside the loop
            uint8_t flags = state->flags_18[slot * 4 + group];
            if ((flags & 1) == 0)
                continue;
            if ((flags & 2) != 0)
                continue;
            if (state->field_58[compareIndex] != state->field_58[group])
                goto nextSlot;
            if (touched[slot] != 0)
                continue;
            float *timer = reinterpret_cast<float *>(slotBase);  // [EDI]
            float value = *timer;
            touched[slot] = 1;
            value = static_cast<float>(static_cast<double>(value) + g_slotTimerStep);
            *timer = value;
            // fcomp + test ah,0x41: unordered, below and equal all skip
            if (static_cast<double>(value) > g_slotTimerLimit)
                *timer = g_slotTimerClamp;
            // EAX = 3 at the call (vararg count); the float is passed as double
            gn_log_00830E90(reinterpret_cast<const void *>(0x009ED46C), slot,
                            static_cast<double>(*timer));
            state->field_40[slot] = 1;
        }
    nextSlot:;
    }

    if ((g_crtInitFlag & 1) == 0) {
        g_crtInitFlag |= 1;
        atexit(reinterpret_cast<void (*)()>(0x00942600));
        g_crtInitValue = 0;
    }
    network_log_write(2, reinterpret_cast<const char *>(0x009ED490), 0x14);
}
// @lift 006F9F20
// @class clNBGPGNRequestState (object in [ebp+8]; fields reached through ECX)
// @branches 15
// @indirect 0
// @delegatedGlobals 0x009ED370, 0x009ED38C, 0x009ED3C8, 0x009ED400, 0x009ED438
//
// ret 0x10 (state, index, flag, strict). First logs index with format
// 0x009ED370. Then for every flag group at +0x18 it scans the four bytes: a
// group is "free" when no byte has bit0; the scan goes on while bytes have
// bit0, flag is zero and bit1 is clear. When a byte matches and the +0x3C kind
// byte equals flag, it compares the +0x58 word of index with the +0x58 word of
// that byte's position; on equality it acquires a slot through 0x006FB5E0 and
// logs 0x009ED3C8 (success) or 0x009ED38C (failure). A word mismatch only ends
// that group's scan. Without a match, the first free group is remembered
// (unless strict), and the tail acquires that group (0x009ED438 on success,
// 0x009ED400 on failure). Returns the acquire result (0 for failure).
// The EAX values at the log calls are 3/1 as in the lift; their vararg
// meaning is not established. This function drives a slot/session table; the
// exact game meaning of flag and strict is not established.
bool clNBGPGNRequestState::PickSlot(uint32_t index, uint8_t flag, uint8_t strict)
{
    gn_log_00830E90(reinterpret_cast<const void *>(0x009ED370), index);  // EAX = 3

    int found = -1;  // [ebp-4]
    uint8_t *base = flags_18;
    for (uint32_t group = 0; group < 4; group++, base += 4) {
        bool free = true;  // DL: no byte of this group had bit0 set
        for (uint32_t i = 0; i < 4; i++) {
            // the lift also re-tests group > 3 here, dead inside the loop
            uint8_t bits = base[i];
            if ((bits & 1) == 0)
                continue;
            free = false;
            if (flag != 0)
                continue;
            if ((bits & 2) != 0)
                continue;
            if (field_3C[group] == flag) {
                if (field_58[index] == field_58[i]) {
                    // 0x006FB5E0 takes the base in ESI, index on the stack and
                    // group in EDI
                    uint8_t acquired = static_cast<uint8_t>(
                        slot_acquire(flags_18, static_cast<int>(index), static_cast<int>(group)));
                    if (acquired == 0) {
                        gn_log_00830E90(reinterpret_cast<const void *>(0x009ED38C), index);  // EAX = 1
                        return false;
                    }
                    gn_log_00830E90(reinterpret_cast<const void *>(0x009ED3C8), index, group);  // EAX = 3
                    return true;
                }
                break;
            }
        }
        if (strict == 0 && free && found == -1)
            found = static_cast<int>(group);
    }

    if (strict != 0)
        return false;
    if (found < 0)
        return false;
    uint8_t acquired =
        static_cast<uint8_t>(slot_acquire(flags_18, static_cast<int>(index), found));
    if (acquired == 0) {
        gn_log_00830E90(reinterpret_cast<const void *>(0x009ED400), index, found);  // EAX = 1
        return false;
    }
    gn_log_00830E90(reinterpret_cast<const void *>(0x009ED438), index, found);  // EAX = 3
    return true;
}
// @lift 006FA160
// @this ebx
// @class clNBGPGNRequestState
// @branches 29
// @indirect 0
// @extra 0x18, 0x2C, 0x3C
// @delegatedGlobals 0x00A57ABC (stack-cookie seed), 0x008F8388 (SEH handler)
//
// ret 0xC (value, data, length). Parses the frame into a vtable-0x009ED628
// record (state -1, type at +0xC) and dispatches on the type 1..8; each case
// logs through 0x00830E90 first (EAX = 3 at the log calls). The cases drive the
// slot table at +0x18: 1 pick a slot; 2 set bit1 on the first busy byte of a
// column; 3 find a slot; 4 clear a slot; 5 run the slot timer walk; 6 decay the
// timers of busy slots; 7 move a slot value; 8 clear and re-pick. Every path
// ends in a tail that, when value equals +0x04, stores the first free group of
// that column (or -1) at +0x28. The type numbers are the GN RequestRoom
// protocol ids; the field roles are not established.
void clNBGPGNRequestState::Dispatch(uint32_t value, uint32_t data, uint32_t length)
{
    // The parsed message record; the lift builds it on the stack.
    struct Message {
        void *vtable;       // +0x0  0x009ED628
        int32_t state;      // +0x4  -1
        uint32_t field_08;  // +0x8  0
        uint32_t type;      // +0xC  0 before the parse, message type after
        uint32_t pad_10;
        uint32_t pad_14;
        uint32_t pad_18;
        uint32_t pad_1C;
        uint32_t field_20;  // +0x20 0
    } message;
    message.vtable = reinterpret_cast<void *>(0x009ED628);
    message.state = -1;
    message.field_08 = 0;
    message.type = 0;
    message.field_20 = 0;
    gn_frame_parser_006F83F0(data, length);

    uint8_t *base = flags_18;
    switch (message.type) {
    case 1:
        gn_log_00830E90(reinterpret_cast<const void *>(0x009ED4A8), value);  // EAX = 3
        PickSlot(value, 0, 0);
        break;
    case 2: {
        gn_log_00830E90(reinterpret_cast<const void *>(0x009ED4C8), value);  // EAX = 3
        if (value > 3)
            break;
        uint32_t i = 0;
        while (i < 4) {
            if ((base[i * 4 + value] & 1) != 0)
                break;
            i++;
        }
        if (i >= 4)
            break;
        base[i * 4 + value] |= 2;
        break;
    }
    case 3:
        // EAX still holds the message type (3) at this log call
        gn_log_00830E90(reinterpret_cast<const void *>(0x009ED4E8), value);
        slot_find(base, static_cast<int>(value));  // base in EDI, index in ESI
        break;
    case 4: {
        gn_log_00830E90(reinterpret_cast<const void *>(0x009ED508), value);  // EAX = 3
        int cleared = slot_clear(static_cast<int>(value), base);  // base in ESI, index in EDX
        if (slot_flag_count(cleared, base) == 0) {
            SetValue(g_slotTimerClamp, cleared);
            field_3C[cleared] = 0;
        }
        break;
    }
    case 5:
        gn_log_00830E90(reinterpret_cast<const void *>(0x009ED528), value);  // EAX = 3
        request_slot_update_006FA060(this, value);
        break;
    case 6:
        for (uint32_t i = 0; i < 4; i++) {
            gn_log_00830E90(reinterpret_cast<const void *>(0x009ED544), value);  // EAX = 3
            if ((base[i * 4 + value] & 1) == 0)
                continue;
            float f = static_cast<float>(static_cast<double>(values_2C[i]) - g_slotTimerDecay);
            values_2C[i] = f;
            // fcom against 0: only a negative result is clamped
            if (f < 0.0f)
                values_2C[i] = 0.0f;
        }
        break;
    case 7: {
        gn_log_00830E90(reinterpret_cast<const void *>(0x009ED560), value);  // EAX = 3
        int saved = slot_clear(static_cast<int>(value), base);  // base in ESI, index in EDX
        PickSlot(value, 1, 0);
        int freeSlot = slot_first_free(static_cast<int>(value), base);
        if (freeSlot < 0)
            break;
        field_3C[freeSlot] = 1;
        if (saved < 0)
            break;
        values_2C[freeSlot] = values_2C[saved];
        if (slot_flag_count(saved, base) != 0)
            break;
        SetValue(g_slotTimerClamp, saved);
        field_3C[saved] = 0;
        break;
    }
    case 8: {
        gn_log_00830E90(reinterpret_cast<const void *>(0x009ED58C), value);  // EAX = 3
        int saved = slot_clear(static_cast<int>(value), base);  // base in ESI, index in EDX
        uint8_t second = 0;
        bool picked = PickSlot(value, 0, 1);
        if (!picked) {
            picked = PickSlot(value, 0, 0);
            second = 1;
            if (!picked)
                break;
        }
        int freeSlot = slot_first_free(static_cast<int>(value), base);
        field_3C[freeSlot] = 0;
        if (saved < 0)
            break;
        // fcompp compares values_2C[saved] with values_2C[freeSlot]
        if (values_2C[saved] > values_2C[freeSlot] || second != 0)
            values_2C[freeSlot] = values_2C[saved];
        else
            break;
        if (slot_flag_count(saved, base) == 0) {
            SetValue(g_slotTimerClamp, saved);
            field_3C[saved] = 0;
        }
        break;
    }
    default:
        break;
    }

    // Shared tail: record the first free group of column +0x04.
    if (value == field_04) {
        int32_t index;
        if (field_04 > 3) {
            index = -1;
        } else {
            uint32_t i = 0;
            while (i < 4 && (base[i * 4 + field_04] & 1) != 0)
                i++;
            index = (i < 4) ? static_cast<int32_t>(i) : -1;
        }
        field_28 = static_cast<uint32_t>(index);
    }
}
    }
}
#include <stdlib.h>
