// chunk4b_network_a - B17-net continuation, second pass over chunk 4.
// Functions: 008CC120, 008B0990, 00761910, 00844EE0.
#include "mkdx/net/chunk4b_network.h"
namespace mkdx {
    namespace net {
// --- external call targets used in this file ------------------------------
uint32_t msg_string_wrapper_0047A280(void *object, void *out);       // 0x0047A280 string wrapper
uint32_t network__helper_00707A60(...);                              // 0x00707A60 thiscall helper
uint32_t network_sync_float_update();                                // 0x0071DA30 sync value update
uint32_t winhttp_request_00484AB0(uint32_t code);                    // 0x00484AB0 WinHTTP request
void *lazy_singleton_getter();                                       // 0x0083AFA0 lazy singleton
uint32_t alias_of_lazy_singleton_getter_0083B020();                  // 0x0083B020 singleton predicate
uint32_t get_field_pair_0x34_0x40();                                 // 0x0083B430 field pair getter
uint32_t get_field_0x8_008462B0(void *out);                          // 0x008462B0 field getter
uint32_t get_field_0x240_0083B1A0(void *out);                        // 0x0083B1A0 field getter
void window_resize(...);                                            // 0x0083DF20 window resize
void window_show();                                                 // 0x00844E30 window show
void guest_memset(void *dst, int value, uint32_t size);              // 0x008C6F7E memset
void thunk_memcpy_008C6E50(void *dst, const void *src, uint32_t size); // 0x008C6E50 memcpy
// @lift 008CC120
// @this edx
// @class BnsfChunkHeader
// @branches 9
// @indirect 0
// @delegated 0x7
// @extra 0x0 (offset-0 magic is not matched by the checker's field regex)
//
// RIFF-family chunk header reader used by the BNSF/wave loader. `available`
// bytes are on hand; the header at EDX holds magic, size and a second size
// word. The size at +4 is big-endian unless mode (first stack argument) is 1, in
// which case the little-endian dword is taken as is. Container chunks
// (FORM/RIFF/BNSF/LIST) report a 0xC-byte header and the +8 word as their
// payload size; data chunks report their magic and the aligned payload size.
// outMagic travels in EBX, outField in EDI, outSize is the second stack
// argument. Returns 0 on success, 0x80000001 when the payload does not fit,
// 0x80000002/0x80000003 when fewer than 8 bytes are available.
uint32_t riff_chunk_header_read_008CC120(BnsfChunkHeader *header,
                                         uint32_t available,
                                         uint32_t *outMagic,
                                         uint32_t *outField,
                                         uintptr_t mode,
                                         uint32_t *outSize)
{
    if (available < 8) {
        *outSize = available;
        return available < 4 ? 0x80000002u : 0x80000003u;
    }
    uint32_t size = read_be32(header->size_04);
    if (mode == 1)
        size = header->size_04;
    uint32_t magic = header->magic_00;
    if (magic != 0x4D524F46u &&  // 'FORM'
        magic != 0x46464952u &&  // 'RIFF'
        magic != 0x46534E42u &&  // 'BNSF'
        magic != 0x5453494Cu) {  // 'LIST'
        *outMagic = magic;
        *outField = size;
        if (available < size + 8) {
            *outSize = available;
            return 0x80000001u;
        }
        if (size & 1)
            ++size;
        *outSize = size + 8;
        return 0;
    }
    uint32_t payload = header->dataSize_08;
    *outMagic = payload;
    *outField = 4;
    if (available < 0xC) {
        *outSize = available;
        return 0x80000001u;
    }
    *outSize = 0xC;
    return 0;
}
// @lift 008B0990
// @branches 10
// @indirect 2
// @delegatedGlobals 0x00A57ABC
//
// Device query: fills a 0x10B request block (caller dword, byte | 0x300,
// word, 0xFF), sends it with DeviceIoControl code 0x220410 into the same
// buffer and validates the reply: at least 2 bytes, type byte 3, payload
// length equal to the returned count minus 0xC and even. On success the
// payload length byte is copied to the word out-parameter and the payload
// (0xE bytes in) is copied to EBX when EBX is non-null, else to EDI.
// The device handle arrives in ESI. Returns 1 on success, 0 otherwise.
uint32_t network__member_008B0990(void *device, uint32_t word, uint8_t flags,
                                  uint16_t field, void *dstEbx, void *dstEdi,
                                  uint16_t *outLength)
{
    NetDeviceQueryBuffer buffer;
    uint32_t returned = 0;
    guest_memset(&buffer, 0, 0x10B);
    buffer.request.word_00 = word;
    buffer.request.flags_06 = (uint16_t)(flags | 0x300u);
    buffer.request.field_08 = field;
    buffer.request.field_0A = 0xFF;
    int ok = g_deviceIoControl(device, 0x220410u, &buffer, 0x10B, &buffer,
                               0x10B, &returned, nullptr);
    if (!ok)
        return 0;
    if (returned < 2)
        return 0;
    if (buffer.response.responseType_0D != 3)
        return 0;
    uint32_t length = buffer.response.payloadLength_0C;
    if (length != returned - 0xC)
        return 0;
    if ((length & 0x80000001u) != 0)  // the lift's sign-normalised even test
        return 0;
    if (dstEbx == nullptr && dstEdi != nullptr)
        g_wcsncpy((wchar_t *)dstEdi,
                  (const wchar_t *)buffer.response.payload_0E, length);
    if (outLength != nullptr)
        *outLength = (uint16_t)length;
    if (dstEbx != nullptr)
        thunk_memcpy_008C6E50(dstEbx, buffer.response.payload_0E, length);
    return 1;
}
// @lift 00761910
// @branches 3
// @indirect 3
// @delegatedGlobals 0x00A57ABC 0x00914038
//
// Menu/panel frame update: takes the panel at clPlayData_PlayerAll + 0xAF0,
// builds a string through 0x47A280, then under the sync-slot mutex flags the
// slot ready and calls the 9-argument helper 0x707A60 with the panel's field
// addresses. When the helper does not return 1, a sync value update and the
// WinHTTP request fallback run. The temporary string is released when its
// capacity shows a heap buffer. EDI arrives as an argument and is forwarded
// to the helper. SEH and the /GS cookie are compiler scaffolding (elided).
void network__member_00761910(uint32_t ediIn)
{
    NetMenuPanel *panel =
        reinterpret_cast<NetMenuPanel *>((uint8_t *)g_playDataPlayerAll + 0xAF0);
    GuestString text;
    uint32_t unusedLocal = 0;
    uint32_t stringResult = msg_string_wrapper_0047A280(panel, &text);
    uint32_t panel1C = (uint32_t)(uintptr_t)&panel->field_1C;
    uint32_t panel2C = (uint32_t)(uintptr_t)&panel->field_2C;
    uint32_t panel3C = (uint32_t)(uintptr_t)&panel->field_3C;
    HttpAdministratorView *http =
        static_cast<HttpAdministratorView *>(g_httpAdministrator);
    NetSyncSlotView *slot = reinterpret_cast<NetSyncSlotView *>(
        *reinterpret_cast<uint32_t *>((uint8_t *)http->field_0C + 0x48));
    g_waitForSingleObject(reinterpret_cast<void *>(slot->mutex_11C), 0xFFFFFFFFu);
    slot->ready_A2 = 1;
    g_releaseMutex(reinterpret_cast<void *>(slot->mutex_11C));
    slot->ready_A3 = 1;
    uint32_t result = network__helper_00707A60(
        0, panel1C, (uint32_t)(uintptr_t)&panel->field_08, stringResult,
        panel->field_54, ediIn, panel->field_50, panel->field_4C,
        (uint32_t)(uintptr_t)slot);
    (void)unusedLocal;
    (void)panel3C;
    (void)panel2C;
    if (result != 1) {
        if (network_sync_float_update() == 0)
            winhttp_request_00484AB0(1);
    }
    if (text.capacity_14 >= 0x10) {
        --g_liveBlockCount;
        g_free(text.heap_00);
    }
}
// @lift 00844EE0
// @branches 11
// @indirect 5
// @delegatedGlobals 0x00A57ABC
//
// Window/UI update. Reads two flag bytes (0x290 and 0x30E) of the lazy
// singleton under the d3d10 window lock, bails out when either is clear, then
// copies the 0x60-byte window record from 0x8462B0 and either shows the
// window or resizes it when the cached width/height no longer match the
// GetClientRect result. The lock helpers are called through their IAT slots,
// which is why the lift shows indirect calls.
void network_ui_update_00844EE0()
{
    uint32_t *singleton = static_cast<uint32_t *>(lazy_singleton_getter());
    if (g_windowLockEnabled)
        g_enterCriticalSection(g_windowCriticalSection);
    uint8_t flag290 = *reinterpret_cast<uint8_t *>(
        reinterpret_cast<uint8_t *>(singleton) + 0x290);
    if (g_windowLockEnabled)
        g_leaveCriticalSection(g_windowCriticalSection);
    if (flag290 != 0)
        return;
    singleton = static_cast<uint32_t *>(lazy_singleton_getter());
    if (g_windowLockEnabled != 0)
        g_enterCriticalSection(g_windowCriticalSection);
    uint8_t flag30E = *reinterpret_cast<uint8_t *>(
        reinterpret_cast<uint8_t *>(singleton) + 0x30E);
    if (g_windowLockEnabled)
        g_leaveCriticalSection(g_windowCriticalSection);
    if (flag30E == 0)
        return;
    if (alias_of_lazy_singleton_getter_0083B020()) {
        if (!get_field_pair_0x34_0x40())
            return;
    }
    uint32_t scratch = 0;
    WindowState *source = reinterpret_cast<WindowState *>(
        get_field_0x8_008462B0(&scratch));
    WindowState state = *source;
    if (state.visible_00 != 0) {
        window_show();
        return;
    }
    GuestRect rect;
    void *hwnd = reinterpret_cast<void *>(get_field_0x240_0083B1A0(&rect));
    g_getClientRect(hwnd, &rect);
    if (rect.right_08 != static_cast<int32_t>(state.cachedWidth_14) ||
        rect.bottom_0C != static_cast<int32_t>(state.cachedHeight_18)) {
        window_resize(0, 0, 0, &state, 0);
        state.cachedWidth_14 = 0;
        state.cachedHeight_18 = 0;
    }
}
    }
}
