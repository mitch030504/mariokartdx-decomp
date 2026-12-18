// chunk1_auth - B17-net chunk1 slice: ALL.Net authentication cluster.
// Reconstructions are annotated with their lift VA; see chunk1_auth.h for the
// object layouts. Field comments in the header give the byte offsets.
#include "mkdx/net/chunk1_auth.h"
namespace mkdx {
    namespace net {
char *AllNetAuth::buf_57A_chars()
{
    return reinterpret_cast<char *>(words_57A);
}
// 0x00463320: resets the last-auth file object state (see chunk1_assets.cpp).
void LastAuthFileReset();
// 0x00462B50: auth tick notification throttled by the sequence manager.
void NotifyAuthTick(AllNetAuth *self);
// @lift 004615E0
// @this esi
// @class AllNetAuth
// @branches 5
// @indirect 2
// @extra 0x0 0x78 0x179 0x27A 0x37A 0x47A 0x4FA 0x59A 0x69A 0x79A 0x89A 0x9D6 0xAD6
// @delegated 0x57E 0x582 0x586 0x58A 0x58E 0x592 0x596 0x99E 0x9A2 0x9A6 0x9AA 0x9AE 0x9B2 0x9B6 0x9BA 0x9BE 0x9C2 0x9C6 0x9CA 0x9CE 0x9D2
//
// Full constructor of the auth object: zeroes the scalar state and the
// 0xBD8 flag, resets the file object (0x00463320), clears all thirteen
// string buffers, resets the two dword blocks, starts Winsock, and - when
// the boot state is active and the singleton is usable - tears the
// connection down through slots 0x34/0x30. Finally it picks up the state
// word from 0x00401660 and re-arms the 0x67 timeout.
void AllNetAuth::InitState()
{
    byte_00 = 0;
    connection_04 = 0;
    word_08 = 1;
    byte_0A = 0;
    field_0C = 0;
    field_10 = 0;
    field_14 = 0;
    field_1C = 0;
    field_20 = 0;
    field_2C = 0;
    field_30 = 0x67;
    field_38 = 0;
    field_3C = 0;
    field_BD8 = 0;

    LastAuthFileReset();  // 0x00463320

    field_28 = field_64;
    memset(buf_078, 0, 0x101);
    memset(buf_179, 0, 0x101);
    memset(buf_27A, 0, 0x100);
    memset(buf_37A, 0, 0x100);
    memset(buf_47A, 0, 0x80);
    memset(buf_4FA, 0, 0x80);
    memset(buf_59A, 0, 0x100);
    memset(buf_69A, 0, 0x100);
    memset(buf_79A, 0, 0x100);
    memset(buf_89A, 0, 0x100);
    memset(buf_9D6, 0, 0x100);
    memset(buf_AD6, 0, 0x100);

    for (int i = 0; i < 8; ++i)
        words_57A[i] = 0;
    for (int i = 0; i < 15; ++i)
        words_99A[i] = 0;

    network_wsa_startup_0071BB10();  // 0x0071BB10

    if (g_networkBootState->byte_198 != 0 && g_allNetAuth != 0 &&
        g_allNetAuth->byte_00 != 0) {
        g_allNetAuth->connection_04->Slot34();  // vtable +0x34
        g_allNetAuth->connection_04->Slot30();  // vtable +0x30
    }

    byte_0A = 0;
    byte_00 = 0;
    field_0C = 0;
    field_10 = 0;
    field_14 = 0;
    field_1C = 0;
    field_20 = 0;
    if (g_allNetAuth != 0)
        field_24 = allnet_auth_state_get(g_allNetAuth) ? 1 : 0;  // 0x00401660
    field_2C = 0;
    connection_04 = 0;
    field_30 = 0x67;
}
// @lift 00461810
// @this esi
// @class AllNetAuth
// @branches 6
// @indirect 2
// @extra 0x0 (byte_00 at offset zero: the lift's field pattern cannot match a
//        bare register access, and the flag is cleared through ESI)
//
// `ret 4` one-byte-argument reset: when the boot state is active, the
// argument is zero and the singleton is usable, it closes the connection
// through slots 0x34/0x30 first. Then it stores the argument in byte_0A and
// clears the active state, counters and connection, re-reads the state word
// and re-arms the 0x67 timeout.
void AllNetAuth::InitFromArg(uint8_t arg)
{
    if (g_networkBootState->byte_198 != 0 && arg == 0 && g_allNetAuth != 0 &&
        g_allNetAuth->byte_00 != 0) {
        g_allNetAuth->connection_04->Slot34();  // vtable +0x34
        g_allNetAuth->connection_04->Slot30();  // vtable +0x30
    }

    byte_0A = arg;
    byte_00 = 0;
    field_0C = 0;
    field_10 = 0;
    field_14 = 0;
    field_1C = 0;
    field_20 = 0;
    if (g_allNetAuth != 0)
        field_24 = allnet_auth_state_get(g_allNetAuth) ? 1 : 0;  // 0x00401660
    field_2C = 0;
    connection_04 = 0;
    field_30 = 0x67;
}
// @lift 00461890
// @this esi
// @class AllNetAuth
// @branches 15
// @indirect 4
// @extra 0x0 0x4 (singleton byte_00/connection_04 reached through g_allNetAuth
//        in EAX, not through this)
//
// Per-frame update. It polls the connection's 0xD0-byte result buffer; when
// the buffer's dword +0x10 is greater than 0x69 it polls again and keeps a
// non-zero +0x10 as the new timeout at field_30. When 0x004015C0 says the
// auth state is active, field_2C and field_1C are refreshed from the same
// buffer dword +8 (the constant 8 stands in when the connection is down).
// A state change to 2 restarts the string machine (word_08 = 0x100, flag at
// byte_60, buffer refresh) and bumps field_24. Every 0x78 ticks - while the
// sequence manager is in its low range - it notifies 0x00462B50, then the
// tick counter advances.
void AllNetAuth::Update()
{
    uint32_t queryA[0x34] = {0};
    uint32_t queryB[0x34] = {0};

    if (g_allNetAuth->byte_00 != 0) {
        g_allNetAuth->connection_04->Query(queryA);  // vtable +0x24
        if (static_cast<int32_t>(queryA[4]) > 0x69) {
            g_allNetAuth->connection_04->Query(queryB);  // vtable +0x24
            if (queryB[4] != 0)
                field_30 = queryB[4];
        }
    }

    if (net_state_active_3_8(g_allNetAuth)) {  // 0x004015C0
        if (g_allNetAuth->byte_00 != 0) {
            g_allNetAuth->connection_04->Query(queryB);  // vtable +0x24
            field_2C = queryB[2];
        } else {
            field_2C = 8;
        }
    }

    field_20 = field_1C;
    if (g_allNetAuth->byte_00 != 0) {
        g_allNetAuth->connection_04->Query(queryB);  // vtable +0x24
        field_1C = queryB[2];
    } else {
        field_1C = 8;
    }

    if (field_20 != 0 && field_1C != field_20 && field_1C == 2) {
        if ((word_08 & 0xFF) == 0 || static_cast<int32_t>(field_24) <= 1)
            byte_60 = 1;
        word_08 = 0x100;
        RefreshStrings();  // 0x004619D0
        ++field_24;
    }

    if (g_sequenceManager != 0 && g_sequenceManager->sequenceId_3C <= 8) {
        if (field_0C % 0x78 == 0)
            NotifyAuthTick(this);  // 0x00462B50
    }
    ++field_0C;
}
// Temporary std::string image used by the buffer refresh (MSVC SSO layout:
// small strings live in the object itself, heap strings behind data_00).
struct GuestString {
    char *data_00;      // +0x0
    uint32_t capacity_14;  // +0x14 capacity word (>= 0x10 means heap)
};
void string_slot_reset(GuestString &dst, const char *src);  // 0x004BAA80 overload
// 0x00462A90: auth string preparation helper (see its own reconstruction).
void PrepareAuthStrings(AllNetAuth *self, void *connection);
// @lift 004619D0
// @this ebx
// @class AllNetAuth
// @branches 24
// @indirect 33
// @extra 0x0 0x4 0x78 0x179 0x27A 0x37A 0x47A 0x4FA 0x57A 0x59A 0x69A 0x79A 0x89A 0x9A6 0x9D6 0xAD6
//
// Refresh the auth strings. It first queries the connection (slot 0x38) into
// a 0xD0-byte buffer and logs the two known failure codes, then takes the
// AMCUS payload base from field_28 and walks fixed slices of it: each slice
// is copied into its member buffer (0x101/0x100-byte text fields, 0x10/0x20
// short fields), re-formatted through log_printf_va, and - for nine of them -
// normalised through a temporary std::string. The 0x37A field is split at the
// first '#': the head goes to 0x47A, the tail to 0x4FA, or both are cleared.
// The 0x57A field is parsed with atoi into field_28.
void AllNetAuth::RefreshStrings()
{
    uint32_t authBuffer[0x34] = {0};
    uint32_t slotResult = 0;
    GuestString temp = {0, 0};
    char *src;
    char *data;

    if (g_allNetAuth->byte_00 != 0) {
        slotResult = g_allNetAuth->connection_04->Slot38(authBuffer);  // vtable +0x38
        if (slotResult == 0x80004005u)
            log_enabled(1);  // 0x0099BFA0 message
        else if (slotResult == 0x80070005u)
            log_enabled(1);  // 0x0099BFC8 message
    }
    src = reinterpret_cast<char *>(static_cast<uintptr_t>(g_allNetAuth->field_28));

    PrepareAuthStrings(this, g_allNetAuth->connection_04);  // 0x00462A90

    g_strncpy(buf_078, src, 0x101);
    log_printf_va(msg_9B0810, buf_078);

    g_strncpy(buf_179, src + 0x101, 0x101);
    log_printf_va(msg_9B0818, buf_179);

    g_strncpy(buf_27A, src + 0x202, 0x100);
    string_slot_reset(temp, buf_27A);
    data = temp.capacity_14 < 0x10 ? reinterpret_cast<char *>(&temp) : temp.data_00;
    g_strncpy(buf_27A, data, 0x100);
    if (temp.capacity_14 >= 0x10) {
        --g_liveBlockCount;
        g_free(temp.data_00);
    }
    log_printf_va(msg_9B0820, buf_27A);

    g_strncpy(buf_37A, src + 0x302, 0x100);
    string_slot_reset(temp, buf_37A);
    data = temp.capacity_14 < 0x10 ? reinterpret_cast<char *>(&temp) : temp.data_00;
    g_strncpy(buf_37A, data, 0x100);
    if (temp.capacity_14 >= 0x10) {
        --g_liveBlockCount;
        g_free(temp.data_00);
    }
    log_printf_va(msg_9B0828, buf_37A);

    char *hash = g_strchr(buf_37A, '#');
    if (hash != 0) {
        thunk_memcpy_008C6E50(buf_47A, buf_37A, hash - buf_37A);
        char *tail = hash + 1;
        char *end = tail;
        while (*end)
            ++end;
        thunk_memcpy_008C6E50(buf_4FA, tail, end - tail);
    } else {
        memset(buf_47A, 0, 0x80);
        memset(buf_4FA, 0, 0x80);
    }

    g_strncpy(buf_57A_chars(), src + 0x402, 0x10);
    field_28 = g_atoi(buf_57A_chars());
    log_printf_va(msg_9B0834, buf_57A_chars());

    g_strncpy(buf_59A, src + 0x412, 0x100);
    string_slot_reset(temp, buf_59A);
    data = temp.capacity_14 < 0x10 ? reinterpret_cast<char *>(&temp) : temp.data_00;
    g_strncpy(buf_59A, data, 0x100);
    if (temp.capacity_14 >= 0x10) {
        --g_liveBlockCount;
        g_free(temp.data_00);
    }
    log_printf_va(msg_9B0840, buf_59A);

    g_strncpy(buf_69A, src + 0x512, 0x100);
    string_slot_reset(temp, buf_69A);
    data = temp.capacity_14 < 0x10 ? reinterpret_cast<char *>(&temp) : temp.data_00;
    g_strncpy(buf_69A, data, 0x100);
    if (temp.capacity_14 >= 0x10) {
        --g_liveBlockCount;
        g_free(temp.data_00);
    }
    log_printf_va(msg_9B0850, buf_69A);

    g_strncpy(buf_79A, src + 0x612, 0x100);
    string_slot_reset(temp, buf_79A);
    data = temp.capacity_14 < 0x10 ? reinterpret_cast<char *>(&temp) : temp.data_00;
    g_strncpy(buf_79A, data, 0x100);
    if (temp.capacity_14 >= 0x10) {
        --g_liveBlockCount;
        g_free(temp.data_00);
    }
    log_printf_va(msg_9B0860, buf_79A);

    g_strncpy(buf_89A, src + 0x712, 0x100);
    string_slot_reset(temp, buf_89A);
    data = temp.capacity_14 < 0x10 ? reinterpret_cast<char *>(&temp) : temp.data_00;
    g_strncpy(buf_89A, data, 0x100);
    if (temp.capacity_14 >= 0x10) {
        --g_liveBlockCount;
        g_free(temp.data_00);
    }
    log_printf_va(msg_9B0870, buf_89A);

    g_strncpy(buf_9A6, src + 0x812, 0x10);
    string_slot_reset(temp, buf_9A6);
    data = temp.capacity_14 < 0x10 ? reinterpret_cast<char *>(&temp) : temp.data_00;
    g_strncpy(buf_9A6, data, 0x20);
    if (temp.capacity_14 >= 0x10) {
        --g_liveBlockCount;
        g_free(temp.data_00);
    }
    log_printf_va(msg_9B0880, buf_9A6);

    g_strncpy(buf_9D6, src + 0x832, 0x10);
    string_slot_reset(temp, buf_9D6);
    data = temp.capacity_14 < 0x10 ? reinterpret_cast<char *>(&temp) : temp.data_00;
    g_strncpy(buf_9D6, data, 0x100);
    if (temp.capacity_14 >= 0x10) {
        --g_liveBlockCount;
        g_free(temp.data_00);
    }
    log_printf_va(msg_9B088C, buf_9D6);

    g_strncpy(buf_AD6, src + 0x842, 0x20);
    string_slot_reset(temp, buf_AD6);
    data = temp.capacity_14 < 0x10 ? reinterpret_cast<char *>(&temp) : temp.data_00;
    g_strncpy(buf_AD6, data, 0x100);
    if (temp.capacity_14 >= 0x10) {
        --g_liveBlockCount;
        g_free(temp.data_00);
    }
    log_printf_va(msg_9B0898, buf_AD6);
}
// One vtable-slot-0x24 query of the auth connection; returns the requested
// dword of the 0xD0-byte result buffer.
uint32_t QueryWord(AllNetAuth *auth, size_t word)
{
    uint32_t buffer[0x34] = {0};
    auth->connection_04->Query(buffer);
    return buffer[word];
}
// 0x004620C0: record-ready probe of the auth connection (body in the base
// batch's allnet_auth unit; named here for the call edge).
bool AllNetAuthRecordReady();
// @lift 00461EE0
// @this esi
// @class AllNetAuth
// @branches 10
// @indirect 3
// @extra 0x0
//
// PlaceId state dispatch: state dword +0 selects one of four step handlers
// (1..4). A 0x1C20-call timeout forces state 6 and, exactly at the limit,
// logs one diagnostic line with the cached +0x2C/+0x30 values and three query
// words. The counter at +0x10 advances every call; the auth poll (0x004614B0)
// runs while the state is non-zero. Returns the state dword.
uint32_t AllNetAuth::DispatchPlaceIdState()
{
    switch (state_00) {
    case 1: HandlePlaceIdStep1(); break;  // 0x00462130
    case 2: HandlePlaceIdStep2(); break;  // 0x00462360
    case 3: HandlePlaceIdStep3(); break;  // 0x00462510
    case 4: HandlePlaceIdStep4(); break;  // 0x004626E0
    }
    if (field_10 >= 0x1C20) {
        state_00 = 6;
        if (field_10 == 0x1C20) {
            log_enabled(1);  // msg_9B0DE4
            uint32_t cached2C = field_2C;
            uint32_t cached30 = field_30;
            uint32_t q0 = 0xFFFFFFFFu;
            uint32_t q1 = 0;
            uint32_t q2 = 8;
            if (g_allNetAuth->byte_00 != 0) {
                q0 = QueryWord(g_allNetAuth, 1);
                q1 = QueryWord(g_allNetAuth, 0);
                q2 = QueryWord(g_allNetAuth, 2);
            }
            log_printf_va(msg_9B08A8, q2, q1, q0, cached2C, cached30);
            log_enabled(1);  // msg_9B0DE4
        }
    }
    ++field_10;
    if (state_00 != 0)
        PollAuthState();  // 0x004614B0
    return state_00;
}
// @lift 00462130
// @this esi
// @class AllNetAuth
// @branches 13
// @indirect 9
// @extra 0x0
//
// PlaceId step 1 (this arrives in ECX, moved to ESI). Returns early when the
// connection already reports code 0x11. When 0x00462040 reports a pending
// result: optionally tear the connection down (slot 0x3C) and set the +8 flag,
// move to state 2, log three query words. Otherwise store the query code in
// +4, force state 6 and log the five-value diagnostic line.
void AllNetAuth::HandlePlaceIdStep1()
{
    if (g_allNetAuth->byte_00 != 0 && QueryWord(g_allNetAuth, 0) == 0x11)
        return;

    if (IsResultPending()) {  // 0x00462040
        if (g_networkBootState->byte_198 != 0 && byte_0A == 0 &&
            g_allNetAuth->byte_00 != 0) {
            g_allNetAuth->connection_04->Slot3C();  // vtable +0x3C
            flag_08 = 1;
        }
        state_00 = 2;
        uint32_t a = g_allNetAuth->byte_00 != 0 ? QueryWord(g_allNetAuth, 1) : 0xFFFFFFFFu;
        uint32_t b = g_allNetAuth->byte_00 != 0 ? QueryWord(g_allNetAuth, 0) : 0;
        uint32_t d = g_allNetAuth->byte_00 != 0 ? QueryWord(g_allNetAuth, 2) : 8;
        log_printf_va(msg_9B0918, d, b, a, 0);
        log_enabled(1);  // msg_9B0DE4
        return;
    }

    result_04 = g_allNetAuth->byte_00 != 0 ? QueryWord(g_allNetAuth, 0) : 0xFFFFFFFFu;
    state_00 = 6;
    log_enabled(1);  // msg_9B0DE4
    uint32_t saved2C = field_2C;
    uint32_t saved30 = field_30;
    uint32_t x = g_allNetAuth->byte_00 != 0 ? QueryWord(g_allNetAuth, 1) : 0xFFFFFFFFu;
    uint32_t y = g_allNetAuth->byte_00 != 0 ? QueryWord(g_allNetAuth, 0) : 0;
    uint32_t z = g_allNetAuth->byte_00 != 0 ? QueryWord(g_allNetAuth, 2) : 8;
    log_printf_va(msg_9B0960, z, y, x, saved2C, saved30);
    log_enabled(1);  // msg_9B0DE4
}
// @lift 00462360
// @this esi
// @class AllNetAuth
// @branches 9
// @indirect 3
// @extra 0x0
//
// PlaceId step 2. Same 0x11 early-out as step 1. When the query reports a
// non-zero value it is stored in +4, the state becomes 6 and a diagnostic line
// is logged. Otherwise: a code <= 7 or the two special +0x30 values 0x65/0x66
// end the step; 0x004620C0 either advances to state 3 (logging the three AMCUS
// getter values) or forces state 6 with its own diagnostic.
void AllNetAuth::HandlePlaceIdStep2()
{
    uint32_t code = 0;
    if (g_allNetAuth->byte_00 != 0) {
        code = QueryWord(g_allNetAuth, 0);
        if (code == 0x11)
            return;
    }

    uint32_t value = g_allNetAuth->byte_00 != 0 ? QueryWord(g_allNetAuth, 0) : 0xFFFFFFFFu;
    uint32_t saved30 = field_30;
    if (value != 0) {
        result_04 = value;
        state_00 = 6;
        log_enabled(1);  // msg_9B0DE4
        uint32_t saved2C = field_2C;
        uint32_t a = g_allNetAuth->byte_00 != 0 ? QueryWord(g_allNetAuth, 0) : 8;
        log_printf_va(msg_9B09D0, a, saved2C, value, saved30);
        log_enabled(1);  // msg_9B0DE4
        return;
    }

    if (static_cast<int32_t>(code) <= 7 || saved30 == 0x65 || saved30 == 0x66)
        return;

    if (AllNetAuthRecordReady()) {  // 0x004620C0
        state_00 = 3;
        // The guest pushes the previous getter results as extra arguments;
        // the getters themselves take none (`ret`).
        uint32_t g1 = AmcusQueryResult1();  // 0x00462A30
        uint32_t g0 = AmcusQueryResult0();  // 0x004629D0
        uint32_t g2 = AmcusQueryResult2();  // 0x00462970
        log_printf_va(msg_9B0A40, g2, g0, g1);
        log_enabled(1);  // msg_9B0DE4
        return;
    }

    state_00 = 6;
    log_enabled(1);  // msg_9B0DE4
    uint32_t saved2C = field_2C;
    uint32_t r = AmcusQueryResult2();  // 0x00462970
    log_printf_va(msg_9B09D0, r, saved2C, 0, saved30);
    log_enabled(1);  // msg_9B0DE4
}
// @lift 00462510
// @this esi
// @class AllNetAuth
// @branches 8
// @indirect 4
// @extra 0x0
//
// PlaceId step 3. Early-out on code 0x11. While 0x004015C0 reports the auth
// state inactive: a set +0x60 byte moves to state 5 (log + refresh strings),
// otherwise a positive 0x00463520 moves to state 4 (log). In every other case
// state 6 is forced, +0xA cleared, and the five-value diagnostic logged.
void AllNetAuth::HandlePlaceIdStep3()
{
    if (g_allNetAuth->byte_00 != 0 && QueryWord(g_allNetAuth, 0) == 0x11)
        return;

    if (!net_state_active_3_8(g_allNetAuth)) {  // 0x004015C0
        if (byte_60 != 0) {
            state_00 = 5;
            byte_0A = 0;
            uint32_t g1 = AmcusQueryResult1();  // 0x00462A30
            uint32_t g0 = AmcusQueryResult0();  // 0x004629D0
            uint32_t g2 = AmcusQueryResult2();  // 0x00462970
            log_printf_va(msg_9B0A88, g2, g0, g1);
            RefreshStrings();  // 0x004619D0
            return;
        }
        if (GetHopNumState(this)) {  // 0x00463520
            state_00 = 4;
            uint32_t g1 = AmcusQueryResult1();  // 0x00462A30
            uint32_t g0 = AmcusQueryResult0();  // 0x004629D0
            uint32_t g2 = AmcusQueryResult2();  // 0x00462970
            log_printf_va(msg_9B0AD0, g2, g0, g1);
            return;
        }
    }

    uint32_t code = g_allNetAuth->byte_00 != 0 ? QueryWord(g_allNetAuth, 0) : 8;
    state_00 = 6;
    byte_0A = 0;
    log_enabled(1);  // msg_9B0DE4
    uint32_t saved2C = field_2C;
    uint32_t saved30 = field_30;
    uint32_t v = g_allNetAuth->byte_00 != 0 ? QueryWord(g_allNetAuth, 0) : 0xFFFFFFFFu;
    uint32_t w = g_allNetAuth->byte_00 != 0 ? QueryWord(g_allNetAuth, 0) : 0;
    log_printf_va(msg_9B0B18, w, v, saved2C, saved30, code);
    log_enabled(1);  // msg_9B0DE4
}
// @lift 004626E0
// @this esi
// @class AllNetAuth
// @branches 4
// @indirect 3
// @extra 0x0
//
// PlaceId step 4: when 0x00463820 reports the hop-number path ready, move to
// state 5, clear +0xA, log the three query words and refresh the strings.
void AllNetAuth::HandlePlaceIdStep4()
{
    if (!GetHopNumReady())  // 0x00463820
        return;
    state_00 = 5;
    byte_0A = 0;
    uint32_t a = g_allNetAuth->byte_00 != 0 ? QueryWord(g_allNetAuth, 0) : 0xFFFFFFFFu;
    uint32_t b = g_allNetAuth->byte_00 != 0 ? QueryWord(g_allNetAuth, 0) : 0;
    uint32_t d = g_allNetAuth->byte_00 != 0 ? QueryWord(g_allNetAuth, 0) : 8;
    log_printf_va(msg_9B0B88, d, b, a);
    RefreshStrings();  // 0x004619D0
}
// The AMCUS payload base is field_2C; these views reach fixed slices of it.
const char *Field2CChars(size_t off)
{
    return reinterpret_cast<const char *>(
               static_cast<uintptr_t>(g_allNetAuth->field_2C)) + off;
}
char *AllNetAuth::buf_99A_chars()
{
    return reinterpret_cast<char *>(words_99A);
}
// @lift 00462890
// @this esi
// @class AllNetAuth
// @branches 6
// @indirect 1
// @extra 0x0
//
// Boolean: compares the string at AMCUS payload +0x30 with the constant table
// at 0x009B0BD0 (inlined strcmp loop). When the singleton is usable it first
// asks the connection (slot 0x28 with field_2C) and logs msg_99BFF4 if that
// answer is non-zero.
bool AllNetAuth::CompareAuthString30()
{
    if (g_allNetAuth->byte_00 != 0) {
        if (g_allNetAuth->connection_04->Slot28(g_allNetAuth->field_2C) != 0)
            log_enabled(1);  // msg_99BFF4
    }
    const char *a = Field2CChars(0x30);
    const char *b = msg_9B0BD0;
    while (*a == *b) {
        if (*a == 0)
            return true;
        ++a;
        ++b;
    }
    return false;
}
// @lift 00462900
// @this esi
// @class AllNetAuth
// @branches 6
// @indirect 1
// @extra 0x0
//
// Same as 0x00462890 with the compared slice at AMCUS payload +0x40.
bool AllNetAuth::CompareAuthString40()
{
    if (g_allNetAuth->byte_00 != 0) {
        if (g_allNetAuth->connection_04->Slot28(g_allNetAuth->field_2C) != 0)
            log_enabled(1);  // msg_99BFF4
    }
    const char *a = Field2CChars(0x40);
    const char *b = msg_9B0BD0;
    while (*a == *b) {
        if (*a == 0)
            return true;
        ++a;
        ++b;
    }
    return false;
}
// @lift 00462A90
// @this esi
// @class AllNetAuth
// @branches 2
// @indirect 2
// @extra 0x0 0x99A
//
// `ret 4`, target pointer on the stack. After the same slot-0x28 guard and
// log as 0x00462890, it copies 12 bytes of AMCUS payload (+0x10) into
// target+0x99A and returns that address.
void *AmuUpdaterCopyRecord(AllNetAuth *target)
{
    if (g_allNetAuth->byte_00 != 0) {
        if (g_allNetAuth->connection_04->Slot28(g_allNetAuth->field_2C) != 0)
            log_enabled(1);  // msg_99BFF4
    }
    g_strncpy(reinterpret_cast<char *>(target->words_99A),
              Field2CChars(0x10), 0xC);
    return reinterpret_cast<char *>(target->words_99A);
}
// @lift 00462AF0
// @this edi
// @class AllNetAuth
// @branches 3
// @indirect 0
// @extra 0x9A6 0x4C
//
// Picks the auth string to use: measures the buffer at +0x9A6; when it is
// empty it logs msg_9B0BD8 and asks 0x00462E60 whether the last-auth file is
// ready. A ready file selects the string at +0x4C, otherwise (or for a
// non-empty +0x9A6 buffer) +0x9A6 is returned, with msg_9B0C04 logged on the
// not-ready path.
char *AllNetAuth::SelectAuthString()
{
    char *p = buf_9A6;
    while (*p)
        ++p;
    if (p == buf_9A6) {
        log_enabled(2);  // msg_9B0BD8
        if (LastAuthFileReady(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(this))))  // 0x00462E60
            return buf_4C;
        log_enabled(1);  // msg_9B0C04
    }
    return buf_9A6;
}
// @lift 00462B50
// @this esi
// @class AllNetAuth
// @branches 2
// @indirect 2
// @extra 0x0 0x9C6
//
// `ret 4`, target pointer on the stack. Same slot-0x28 guard/log, then
// strcpy_s(target+0x9C6, 0x10, AMCUS payload +0x30) and returns the target.
void *AmuUpdaterCopyRecord2(AllNetAuth *target)
{
    if (g_allNetAuth->byte_00 != 0) {
        if (g_allNetAuth->connection_04->Slot28(g_allNetAuth->field_2C) != 0)
            log_enabled(1);  // msg_99BFF4
    }
    g_strcpy_s(target->buf_9C6, 0x10, Field2CChars(0x30));
    return target->buf_9C6;
}
// @lift 00462DD0
// @this esi
// @class AllNetAuth
// @branches 7
// @indirect 0
// @extra 0x9A6 0x4C
//
// Boolean: compares +0x4C with +0x9A6. An empty +0x9A6 logs msg_9B0BD8 and
// asks 0x00462E60; a ready file compares +0x4C against +0x9A6, otherwise
// msg_9B0C04 is logged and +0x9A6 compares against itself. True when equal.
bool AllNetAuth::AuthStringMatches()
{
    const char *p = buf_9A6;
    while (*p)
        ++p;
    const char *other = buf_9A6;
    if (p == buf_9A6) {  // measured length zero
        log_enabled(2);  // msg_9B0BD8
        if (LastAuthFileReady(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(this))))  // 0x00462E60
            other = buf_4C;
        else
            log_enabled(1);  // msg_9B0C04
    }
    const char *a = buf_4C;
    while (*a == *other) {
        if (*a == 0)
            return true;
        ++a;
        ++other;
    }
    return false;
}
// @lift 00401210
// @this eax
// @class AllNetAuth
// @branches 3
// @indirect 1
// @extra 0x0
//
// Object arrives in EAX (no stack argument). Returns false when the object is
// inactive. Otherwise it queries the connection (slot 0x48) and maps the two
// known failure codes to their log messages; the boolean result is
// "the code was zero".
bool MuchaAuthInfoReady(AllNetAuth *self)
{
    if (self->byte_00 == 0)
        return false;
    AllNetAuthConnection *connection = self->connection_04;
    uint32_t code = connection->Slot48();  // vtable +0x48
    if (code == 0x80004005u)
        log_enabled(1);  // msg_99BF50
    else if (code == 0x80070005u)
        log_enabled(1);  // msg_99BF78
    return code == 0;
}
// @lift 00462BB0
// @this edi
// @class AllNetAuth
// @branches 4
// @indirect 11
// @extra 0x9C6
//
// `ret 4`, target auth object on the stack. Resolves the address text:
// getaddrinfo (msg_9B0C44, hints flags 2 / family 4) is retried with
// msg_9B0C54 on failure, each result is released with freeaddrinfo, the first
// sockaddr is copied and getnameinfo(NI_NUMERICHOST) fills a 0x100 buffer; on
// success strcpy_s copies it to target+0x9C6, the +0x9D5 flag is cleared and
// msg_9B0C64 is logged. Returns target+0x9C6 or 0.
// The exact ordering of the retry/free sequence is LIKELY: every IAT call in
// the lift is reproduced but the error path is tangled.
uint32_t ResolveAddress(AllNetAuth *target)
{
    GuestAddrinfo hints = {};
    GuestAddrinfo *result = 0;
    char host[0x100];

    LogShellExecuteError();  // 0x0071C770

    hints.ai_flags = 2;
    hints.ai_family = 4;  // AF_INET
    if (g_getaddrinfo(msg_9B0C44, 0, &hints, reinterpret_cast<void **>(&result)) != 0) {
        g_freeaddrinfo(result);
        result = 0;
        hints = GuestAddrinfo{};
        hints.ai_flags = 2;
        hints.ai_family = 4;
        if (g_getaddrinfo(msg_9B0C44, 0, &hints, reinterpret_cast<void **>(&result)) == 0) {
            // result kept for the address copy below
        } else {
            g_freeaddrinfo(result);
            result = 0;
            if (g_getaddrinfo(msg_9B0C54, 0, &hints, reinterpret_cast<void **>(&result)) != 0) {
                g_freeaddrinfo(result);
                return 0;
            }
        }
    }

    GuestSockaddrIn addr = {};
    if (result->ai_addr != 0)
        addr = *static_cast<GuestSockaddrIn *>(result->ai_addr);
    g_freeaddrinfo(result);

    memset(host, 0, 0xFF);
    host[0xFF] = 0;
    if (g_getnameinfo(&addr, 0x10, host, 0x100, 0, 0, 2) != 0) {
        g_freeaddrinfo(0);
        return 0;
    }
    g_strcpy_s(target->buf_9C6, 0x10, host);
    target->byte_9D5 = 0;
    log_printf_va(msg_9B0C64, target->buf_9C6);
    return reinterpret_cast<uint32_t>(static_cast<uintptr_t>(
        reinterpret_cast<uintptr_t>(target->buf_9C6)));
}
// @lift 004614B0
// @branches 19
// @indirect 1
//
// Auth state poll (no arguments). It queries the connection result code and
// maps it to error messages: -1/-2/-3/-0xA -> 0x1A, -4 -> 0x1C when the +0x30
// string mismatches and 0x1E when the +0x40 one does, -5 -> 0x1F, -6 -> 0x20,
// -7 -> 0x1D, -9 -> 0x19. The timeout dword at g_netBootSlot+0x30 != 0x67 also
// logs 0x1F. When a code was seen or a string mismatched it asks
// g_netAux2+0x0 to run (slot with 1,1), saves the last-auth file (0x00462E60)
// and, if the file or g_netAux reports pending work, logs 0x39.
void PollAuthState()
{
    AllNetAuth *auth = g_allNetAuth;
    int32_t code = -1;
    if (auth->byte_00 != 0) {
        code = static_cast<int32_t>(QueryWord(auth, 0));
        bool seen = code >= -3 && code <= -1;
        if (code == -4) {
            if (!g_allNetAuth->CompareAuthString30())
                ErrorQueueEmit(g_messageSystem, 0x1C);  // 0x006095C0
            if (!g_allNetAuth->CompareAuthString40())
                ErrorQueueEmit(g_messageSystem, 0x1E);  // 0x006095C0
        } else if (code == -5) {
            ErrorQueueEmit(g_messageSystem, 0x1F);  // 0x006095C0
        } else if (code == -6) {
            ErrorQueueEmit(g_messageSystem, 0x20);  // 0x006095C0
        } else if (code == -7) {
            ErrorQueueEmit(g_messageSystem, 0x1D);  // 0x006095C0
        } else if (code == -9) {
            ErrorQueueEmit(g_messageSystem, 0x19);  // 0x006095C0
        }
        if (code == -0xA || code == -4 || seen)
            ErrorQueueEmit(g_messageSystem, 0x1A);  // 0x006095C0
    }
    bool valid = false;
    if (*reinterpret_cast<uint32_t *>(static_cast<uintptr_t>(g_netBootSlot) + 0x30) != 0x67) {
        ErrorQueueEmit(g_messageSystem, 0x1F);  // 0x006095C0
        valid = true;
    }
    if (code != 0 || valid) {
        if (g_netAux2 != 0)
            NetAuxRun(g_netAux2, 1, 1);  // 0x004681D0
        if (!LastAuthFileReady(g_netBootSlot)) {  // 0x00462E60
            if (g_netAux != 0 &&
                *reinterpret_cast<uint8_t *>(
                    *reinterpret_cast<uint32_t *>(static_cast<uintptr_t>(g_netAux)) + 0xCDC) == 0)
                ErrorQueueEmit(g_messageSystem, 0x39);  // 0x006095C0
        }
    }
}
// @lift 00463820
// @this esi
// @class AllNetAuth
// @branches 7
// @indirect 4
//
// Hop-number readiness: with no pending object at +0xBD8 it posts message
// 0x1B and reports success. Otherwise it waits on the object's handle (+4),
// decides whether the object is released (dword +8 set and byte +0x11 clear),
// releases the mutex and, when released, copies +0x118 into this+0x14 and
// destroys the object. A set +0x14 byte on the object also posts 0x1B and
// destroys it; otherwise it reports false.
bool AllNetAuth::GetHopNumReady()
{
    if (field_BD8 == 0) {
        ErrorQueueEmit(g_messageSystem, 0x1B);  // 0x006095C0
        return true;
    }
    NetHopObject *obj = reinterpret_cast<NetHopObject *>(static_cast<uintptr_t>(field_BD8));
    g_waitForSingleObject(obj->handle_04, 0xFFFFFFFF);  // 0x009431C0
    bool released = obj->field_08 != 0 && obj->byte_11 == 0;
    g_releaseMutex(obj->handle_04);  // 0x00943180
    if (released) {
        field_14 = obj->field_118;
        obj->Release(true);
        field_BD8 = 0;
        return true;
    }
    if (obj->byte_14 != 0) {
        ErrorQueueEmit(g_messageSystem, 0x1B);  // 0x006095C0
        obj->Release(true);
        field_BD8 = 0;
        return true;
    }
    return false;
}
extern const char msg_9B0C78[];  // 0x009B0C78
extern const char msg_9B0C88[];  // 0x009B0C88
extern const char msg_9B0C98[];  // 0x009B0C98
extern const char msg_9B0CF0[];  // 0x009B0CF0
extern const char msg_9B0D50[];  // 0x009B0D50
extern const char msg_9B0CE4[];  // 0x009B0CE4 data block
// @lift 00462E60
// @branches 17
// @indirect 2
//
// clFileSaveSystem auth-file save (ret 4, owner on the stack). Builds the
// file-name strings (msg_9B0C78/msg_9B0C88), resets a string, runs two STL
// runtime helpers and the asset-loader helper (0x00850AA0); a returned size
// other than 0x38 logs msg_9B0C98. It then stamps the time block, copies the
// AMID info text (0x00608840) into a local buffer and runs the load/vtable
// pair (0x00850920, 0x00850560). Finally the buffer at +0x40 is compared with
// the local string and msg_9B0CF0 (different) or msg_9B0D50 (equal) is
// logged. The exact std::string plumbing is LIKELY.
void SaveAuthFileA(void *owner)
{
    (void)owner;
    FileSaveSystemView fs = {0};
    uint32_t s1[6] = {0, 0, 0, 0, 0xF, 0};
    uint32_t s2[6] = {0, 0, 0, 0, 0xF, 0};
    FileSaveVtableInitA(&fs);  // 0x008504D0
    InitStringFromLiteral(s1, msg_9B0C78);  // 0x00404BA0
    InitStringFromLiteral(s2, msg_9B0C88);  // 0x00404BA0
    StringResetSmall(s2);  // 0x00850650
    StlRuntimePair(0, 0);  // 0x004B6870
    StlRuntimePair(0, 0);  // 0x004B6870
    uint32_t size = AssetLoaderHelper();  // 0x00850AA0
    if (size != 0x38)
        log_enabled(1);  // msg_9B0C98
    char buffer[0x100];
    for (int k = 0; k < 0x18; ++k)
        buffer[k] = msg_9B0CE4[k];
    uint32_t info = AmidInfoMember2(g_netAux);  // 0x00608840
    size_t len = 0;
    while (reinterpret_cast<char *>(static_cast<uintptr_t>(info))[len])
        ++len;
    for (size_t k = 0; k <= len; ++k)
        buffer[k] = reinterpret_cast<char *>(static_cast<uintptr_t>(info))[k];
    LoadAuthFile(&fs);  // 0x00850920
    FileSaveVtableInitB(&fs);  // 0x00850560
    const char *local = s1[4] < 0x10
                            ? reinterpret_cast<const char *>(s1)
                            : reinterpret_cast<const char *>(static_cast<uintptr_t>(s1[0]));
    if (buffer[0x40] != local[0])
        log_enabled(2);  // msg_9B0CF0
    else
        log_enabled(1);  // msg_9B0D50
    if (s2[4] >= 0x10) {
        --g_liveBlockCount;
        g_free(reinterpret_cast<void *>(static_cast<uintptr_t>(s2[0])));
    }
    if (s1[4] >= 0x10) {
        --g_liveBlockCount;
        g_free(reinterpret_cast<void *>(static_cast<uintptr_t>(s1[0])));
    }
}
// @lift 00463320
// @branches 10
// @indirect 2
//
// The companion reset of the auth-file object: same vtable init, two string
// literals, string reset, STL helper and asset loader, then the load and the
// second vtable init - but no comparison/logging. Ends releasing the two
// temporaries. LIKELY at the same level as 0x00462E60.
void ResetAuthFile()
{
    FileSaveSystemView fs = {0};
    uint32_t s1[6] = {0, 0, 0, 0, 0xF, 0};
    uint32_t s2[6] = {0, 0, 0, 0, 0xF, 0};
    FileSaveVtableInitA(&fs);  // 0x008504D0
    InitStringFromLiteral(s1, msg_9B0C78);  // 0x00404BA0
    InitStringFromLiteral(s2, msg_9B0C88);  // 0x00404BA0
    StringResetSmall(s2);  // 0x00850650
    StlRuntimePair(0, 0);  // 0x004B6870
    AssetLoaderHelper();  // 0x00850AA0
    LoadAuthFile(&fs);  // 0x00850920
    SaveAuthBlocks(&fs);  // 0x00850A20
    FileSaveVtableInitB(&fs);  // 0x00850560
    if (s2[4] >= 0x10) {
        --g_liveBlockCount;
        g_free(reinterpret_cast<void *>(static_cast<uintptr_t>(s2[0])));
    }
    if (s1[4] >= 0x10) {
        --g_liveBlockCount;
        g_free(reinterpret_cast<void *>(static_cast<uintptr_t>(s1[0])));
    }
}
// @lift 004630F0
// @branches 7
// @indirect 6
//
// Builds the record at this+0x40 (this arrives in ECX, moved to ESI): after
// the slot-0x24 code check (code 2 required) it zeroes the record, stamps two
// time values (0x009433AC) into +0x58/+0x5C and +0x38/+0x3C, fills +0x78 from
// the AMCUS copy (0x00462A90) and selects a string (0x00462AF0), copies it
// with strcpy_s (0x00943464), runs the file-system update (0x00852F20) and
// releases the temporaries.
void SaveAuthFileB(void *owner)
{
    AllNetAuth *self = reinterpret_cast<AllNetAuth *>(owner);
    uint32_t code = g_allNetAuth->byte_00 != 0 ? QueryWord(g_allNetAuth, 0) : 0xFFFFFFFFu;
    if (code != 2)
        return;
    uint32_t *record = reinterpret_cast<uint32_t *>(reinterpret_cast<char *>(self) + 0x40);
    for (int k = 0; k < 10; ++k)
        record[k] = 0;
    InitStringFromLiteral(record, msg_9B0C78);  // 0x00404BA0
    int64_t now = 0;
    now = g_time64(0);  // 0x009433AC
    *reinterpret_cast<int64_t *>(self ? reinterpret_cast<char *>(self) + 0x58 : 0) = now;
    now = g_time64(0);  // 0x009433AC
    *reinterpret_cast<int64_t *>(self ? reinterpret_cast<char *>(self) + 0x38 : 0) = now;
    AmuUpdaterCopyRecord(self);  // 0x00462A90
    char *selected = self ? self->SelectAuthString() : 0;  // 0x00462AF0
    g_strcpy_s(reinterpret_cast<char *>(self) + 0x4C, 8, selected);  // 0x00943464
    FileSaveSystemUpdate(g_fileSystemObject);  // 0x00852F20
    if (code == 2) {
        --g_liveBlockCount;
        g_free(reinterpret_cast<void *>(static_cast<uintptr_t>(self->field_64)));
    }
}
    }
}
