// B17-net chunk2, part 1: ShareK content-sync and COM helpers.
// Reconstructed from the lift; SEH registration and /GS cookie code are
// compiler scaffolding and are elided as documented in SELFCHECK-fragment.md.
#include "mkdx/net/chunk2_network1.h"
// The lift calls the helpers below with no stack arguments; names come from
// the batch symbol map (MAPPING.tsv) or tools/externals.tsv.
extern void std_string_assign(void* str, const char* text, u32 length); // 0x00404BA0
extern char string_triple_dtor();                                      // 0x00850B00
extern int log_printf_va(int format, ...);                             // 0x00830E90
extern void* operator_new(u32 size);                                   // 0x00830CA0
extern void throw_exception_thunk(void* info, void* type);             // 0x008C6E44
// Guest functions of the batch, called by the reconstructed bodies below.
void msg_sharekerrorlog_enqueue_err_0047CCC0(int line, void* log); // 0x0047CCC0
int msg_deletefile_ret_d_0047D590(const wchar_t* path);             // 0x0047D590
void* network_subsystem_0047E660(void* object);                     // 0x0047E660
void _com_error__vtable_init_00480790(SharekObject** holder);       // 0x00480790
void clCSVObject__vtable_init_0047DF90(int flag);                   // 0x0047DF90
extern int __ftol2();                                             // 0x008F1A20
extern void log_enabled(const char* text, ...);                     // 0x00830D10
// @lift 0047D900
// @branches 4
// @indirect 0
void ShareKManager::ReportContentSyncResult(const char* name)
{
    // Two inline MSVC std::string constructions (SSO: capacity 0xF, size 0).
    MsvcString source;
    source.capacity = 0xF;
    source.size = 0;
    source.buffer[0] = 0;
    u32 length = 0;
    while (name[length] != 0)
        length++;
    std_string_assign(&source, name, length);

    MsvcString tag;
    tag.capacity = 0xF;
    tag.size = 0;
    tag.buffer[0] = 0;
    std_string_assign(&tag, (const char*)0x009B0C88, 10);

    int state = -1;
    (void)state;
    char rc = string_triple_dtor();
    log_printf_va(0x009B2BE4, rc == 1 ? 0x009B2340 : 0x009B2338, 3);
    if (rc == 0 && g_sharekErrorLog != nullptr) {
        // EDX = 0x009B2BFC (file), ECX = 0x0099F070 (function) in the guest ABI.
        msg_sharekerrorlog_enqueue_err_0047CCC0(0x00C3, g_sharekErrorLog);
    }
}
// @lift 0047D9F0
// @branches 7
// @indirect 3
bool ShareKManager::ReplaceContentFile(const wchar_t* destPath, const wchar_t* sourcePath)
{
    if (g_waccess_s(sourcePath, 0) == 0) {
        if (g_waccess_s(sourcePath, 2) == 0) {
            if (msg_deletefile_ret_d_0047D590(sourcePath) == 0) {
                log_printf_va(0x009B2C2C, 1);
                if (g_sharekErrorLog != nullptr) {
                    msg_sharekerrorlog_enqueue_err_0047CCC0(0x00E7, g_sharekErrorLog);
                }
                return false;
            }
        } else {
            log_printf_va(0x009B2C44, 1);
            if (g_sharekErrorLog != nullptr) {
                msg_sharekerrorlog_enqueue_err_0047CCC0(0x00EF, g_sharekErrorLog);
            }
            return false;
        }
    }
    int result = g_wrename(destPath, sourcePath);
    if (result != 0) {
        log_printf_va(0x009B2C68, result);
        if (g_sharekErrorLog != nullptr) {
            msg_sharekerrorlog_enqueue_err_0047CCC0(0x00F9, g_sharekErrorLog);
        }
        return false;
    }
    return true;
}
// @lift 0047E6C0
// @branches 1
// @indirect 0
void** ShareKManager::CreateContentObject(void** out)
{
    void* memory = operator_new(0x3C8);
    if (memory != nullptr) {
        // 0x0047E660 receives the new object in ESI and returns it in EAX.
        *out = network_subsystem_0047E660(memory);
    } else {
        *out = nullptr;
    }
    return out;
}
// @lift 0047E730
// @branches 3
// @indirect 4
void ShareKManager::ReleaseContentObject(SharekObject** holder)
{
    SharekObject* object = *holder;
    if (object->flag_394 != 0) {
        if (object->inner != nullptr) {
            void* local = nullptr;
            _com_error__vtable_init_00480790(holder);
            // vtable slots read from the inner object's vtable (+0x20, +0x8).
            ((void (*)(void*, void*))object->inner->vtable[0x20 / 4])(object->inner, &local);
            ((void (*)(void*))object->inner->vtable[8 / 4])(object->inner);
            object->inner = nullptr;
        }
        g_coUninitialize();
    }
    SharekObject* owned = *holder;
    if (owned != nullptr) {
        g_liveBlockCount--;
        g_free(owned);
    }
}
// @lift 0047E7D0
// @this ecx
// @class ShareKEngine
// @delegated 0x20 0x8 0x1c
// @extra 0x0
// @branches 6
// @indirect 3
void ShareKManager::InitializeHttpRequest()
{
    // ECX is the manager on entry; its first dword is the engine object this
    // function operates on (ECX is reloaded for the vtable reads below).
    ShareKEngine* engine = *(ShareKEngine**)this;
    if (engine->flag_394 == 0)
        return;

    clCSVObject__vtable_init_0047DF90(1);
    g_coInitialize(nullptr);

    long hr = g_coCreateInstance((const void*)0x009B2BBC, nullptr, 0x17,
                                 (void*)0x009B2BAC, (void**)engine);
    if (hr < 0) {
        struct { const char* message; long code; int zero1; int zero2; } info =
            { (const char*)0x009B3380, hr, 0, 0 };
        throw_exception_thunk(&info, (void*)0x00A32708);
    }

    void* com = engine->com;
    if (com == nullptr)
        return;
    u16 local = 0;
    long hr2 = ((long (*)(void*, u16*))(*(void***)com)[0x1C / 4])(com, &local);
    if (hr2 < 0) {
        struct { const char* message; long code; int zero1; int zero2; } info =
            { (const char*)0x009B3380, hr2, 0, 0 };
        throw_exception_thunk(&info, (void*)0x00A32708);
    }
    if (local != 0) {
        log_printf_va(0x009B2E10, 1);
        if (g_sharekErrorLog != nullptr) {
            msg_sharekerrorlog_enqueue_err_0047CCC0(0x028D, g_sharekErrorLog);
        }
    } else {
        log_printf_va(0x009B2E28, 3);
    }
}
// @lift 004805C0
// @branches 2
// @indirect 2
bool ShareKManager::RemoveContentArchive()
{
    int result = g_wremove((const wchar_t*)0x009B2EF0);
    log_printf_va(0x009B32D8, result, 3);
    if (result != 0) {
        // The lift zeroes the first 0x20 bytes of this 0x24-byte frame buffer
        // and then formats the OS error into it.
        char text[0x24] = {};
        g_sprintf(text, (const char*)0x009B3128, result);
        if (g_sharekErrorLog != nullptr) {
            msg_sharekerrorlog_enqueue_err_0047CCC0(0x0725, g_sharekErrorLog);
        }
    }
    return result == 0;
}
// @lift 00480660
// @this ecx
// @class ShareKEngine
// @branches 4
// @indirect 0
int ShareKManager::ComputePercent()
{
    // The manager arrives in EAX (custom convention); ECX then holds its
    // engine object for all field reads.
    ShareKEngine* engine = *(ShareKEngine**)this;
    if (engine->flag_394 == 0)
        return 0;
    if (engine->divisor_28C == 0)
        return 0;

    // Unsigned dword -> float: fild treats the value as signed, so a negative
    // value gets the 2^32 correction (0x00A17688 = 4294967296.0f) added.
    float value = (float)engine->value_290;
    if ((int)engine->value_290 < 0)
        value += g_uint32ToFloatCorrection;
    float divisor = (float)engine->divisor_28C;
    if ((int)engine->divisor_28C < 0)
        divisor += g_uint32ToFloatCorrection;

    // 0x00A178D0 is 100.0; the product is truncated by __ftol2 (0x008F1A20).
    float percent = (value / divisor) * (float)g_percentFactor;
    (void)percent;
    return __ftol2();
}
// Shared /GS epilogues and neighbours reached by tail jumps.
void single_call_security_check_cookie_0048111E(); // 0x0048111E
void msg_startup_sharek_client_0048113A();          // 0x0048113A
void single_call_security_check_cookie_004818CF(); // 0x004818CF
void single_call_security_check_cookie_004818D1(); // 0x004818D1
void _com_error__vtable_init_0047D540();            // 0x0047D540
void msg_sharekerrorlog_enqueue_err_0047CF20(const char* message); // 0x0047CF20
bool msg_totaltimeout_dframe_00483FB0();                           // 0x00483FB0
void winhttp_request_00484AB0(int flag);                            // 0x00484AB0
void network_seen_in_caller_cluster_00464670(const char* text, ...); // 0x00464670
void network__member_00485520(void* object);                        // 0x00485520
void msg_status_ls_s_004840F0(void* object, int mode);               // 0x004840F0
// @lift 00481020
// @branches 4
// @indirect 3
void ShareKManager::PrepareComConnection()
{
    ShareKEngine* engine = *(ShareKEngine**)this;
    if (engine->word_3C4 != 2) {
        single_call_security_check_cookie_0048111E();
        return;
    }

    g_coInitialize(nullptr);
    long hr = g_coCreateInstance((const void*)0x009B2BBC, nullptr, 0x17,
                                 (void*)0x009B2BAC, (void**)engine);
    if (hr < 0) {
        struct { const char* message; long code; int zero1; int zero2; } info =
            { (const char*)0x009B3380, hr, 0, 0 };
        throw_exception_thunk(&info, (void*)0x00A32708);
    }

    u16 local = 0;
    if (engine->com != nullptr) {
        long hr2 = ((long (*)(void*, u16*))(*(void***)engine->com)[0x1C / 4])(engine->com, &local);
        if (hr2 < 0) {
            struct { const char* message; long code; int zero1; int zero2; } info =
                { (const char*)0x009B3380, hr2, 0, 0 };
            throw_exception_thunk(&info, (void*)0x00A32708);
        }
    }
    if (local != 0) {
        msg_startup_sharek_client_0048113A();
        return;
    }
    log_printf_va(0x009B2E10, 1);
    if (g_sharekErrorLog != nullptr) {
        msg_sharekerrorlog_enqueue_err_0047CCC0(0x093C, g_sharekErrorLog);
    }
    engine->word_3C4 = 0;
    single_call_security_check_cookie_0048111E();
}
// @lift 004811E0
// @branches 6
// @indirect 3
bool ShareKManager::ReleaseComConnection()
{
    ShareKEngine* engine = *(ShareKEngine**)this;
    if (engine->flag_394 == 0)
        return false;
    if (engine->com == nullptr)
        return false;

    int state = (int)(short)engine->word_3C4;
    if (state != 0) {
        state--;
        if (state != 0)
            return false;
        if (engine->flag_394 != 0) {
            if (engine->com != nullptr) {
                ((void (*)(void*))(*(void***)engine->com)[8 / 4])(engine->com);
                engine->com = nullptr;
            }
            g_coUninitialize();
        }
        engine->word_3C4 = 2;
        return false;
    }

    engine->word_3C4 = 0;
    u16 local = 0;
    void* com = engine->com;
    ((void (*)(void*, u16*))(*(void***)com)[0x84 / 4])(com, &local);
    ShareKEngine* engine2 = *(ShareKEngine**)this;
    engine2->byte_39B = (local == 1) ? 1 : 0;
    _com_error__vtable_init_0047D540();
    return true;
}
// @lift 004817E0
// @branches 1
// @indirect 1
void ShareKManager::NotifyModeChange(u16 mode)
{
    // Custom convention: the manager arrives in EDX, `mode` in ECX.
    ShareKEngine* engine = *(ShareKEngine**)this;
    if (engine->flag_394 == 0) {
        single_call_security_check_cookie_004818CF();
        return;
    }
    if (engine->com == nullptr) {
        single_call_security_check_cookie_004818CF();
        return;
    }
    void* com = engine->com;
    long hr = ((long (*)(void*, u16))(*(void***)com)[0xB0 / 4])(com, mode);
    engine->word_39E = mode;
    if (hr < 0) {
        struct { const char* message; long code; int zero1; int zero2; } info =
            { (const char*)0x009B3380, hr, 0, 0 };
        throw_exception_thunk(&info, (void*)0x00A32708);
    }
    single_call_security_check_cookie_004818D1();
}
void single_call_security_check_cookie_00481D39(); // 0x00481D39
void single_call_security_check_cookie_00481D3B(); // 0x00481D3B
void single_call_security_check_cookie_00482D0E(); // 0x00482D0E
void single_call_security_check_cookie_00482D10(); // 0x00482D10
void single_call_security_check_cookie_004808D4(); // 0x004808D4
void single_call_security_check_cookie_004808D6(); // 0x004808D6
void single_call_security_check_cookie_00480A44(); // 0x00480A44
void single_call_security_check_cookie_00480A46(); // 0x00480A46
extern const char* com_error_message_008C6730(void* object); // 0x008C6730
// @lift 00481C50
// @branches 1
// @indirect 1
bool ShareKManager::ClearContentValue()
{
    ShareKEngine* engine = *(ShareKEngine**)this;
    if (engine->flag_394 == 0) {
        single_call_security_check_cookie_00481D39();
        return false;
    }
    if (engine->com == nullptr) {
        single_call_security_check_cookie_00481D39();
        return false;
    }
    long hr = ((long (*)(void*, int))(*(void***)engine->com)[0x70 / 4])(engine->com, 0);
    engine->divisor_28C = 0;
    if (hr < 0) {
        struct { const char* message; long code; int zero1; int zero2; } info =
            { (const char*)0x009B3380, hr, 0, 0 };
        throw_exception_thunk(&info, (void*)0x00A32708);
    }
    single_call_security_check_cookie_00481D3B();
    return true;
}
// @lift 00482BB0
// @branches 5
// @indirect 6
bool ShareKManager::ReleaseContentString()
{
    ShareKEngine* engine = *(ShareKEngine**)this;
    if (engine->flag_394 == 0) {
        single_call_security_check_cookie_00482D0E();
        return false;
    }
    if (engine->com == nullptr) {
        single_call_security_check_cookie_00482D0E();
        return false;
    }

    // One BSTR slot at [ebp-0x38], filled by two successive vtable queries.
    void* text = nullptr;
    ((void (*)(void*, void**))(*(void***)engine->com)[0x68 / 4])(engine->com, &text);
    unsigned len = g_sysStringLen(text);
    if (text == nullptr) {
        single_call_security_check_cookie_00482D10();
        return true;
    }
    if (len == 0)
        goto cleanup;

    g_sysFreeString(text);
    text = nullptr;
    engine = *(ShareKEngine**)this;
    long hr;
    hr = ((long (*)(void*, void**))(*(void***)engine->com)[0x64 / 4])(engine->com, &text);
    (void)hr;
    if (text != nullptr) {
        const char* message = com_error_message_008C6730(text);
        log_printf_va(0x009B3368, message, 2);
        if (g_sharekErrorLog != nullptr) {
            msg_sharekerrorlog_enqueue_err_0047CF20(message);
        }
        g_liveBlockCount--;
        g_free((void*)message);
    }
    _com_error__vtable_init_0047D540();
cleanup:
    if (text != nullptr) {
        g_sysFreeString(text);
    }
    single_call_security_check_cookie_00482D10();
    return true;
}
// @lift 004835C0
// @branches 3
// @indirect 6
long ShareKManager::ConnectHttpSession(void** handle, const wchar_t* server)
{
    // Custom convention: the session object arrives in EAX; stack arguments
    // are the WinHTTP handle slot ([ebp+8]) and the server name ([ebp+0xC]).
    SharekHttpSession* http = (SharekHttpSession*)this;
    g_waitForSingleObject(http->mutex_8, 0xFFFFFFFF);
    g_releaseMutex(http->mutex_8);

    void* session = http->session_0;
    void* connection = g_winHttpConnect(session, server, 0, 0);
    if (*handle != nullptr) {
        g_winHttpCloseHandle(*handle);
        *handle = nullptr;
    }
    *handle = connection;
    if (connection != nullptr)
        return 0;

    log_printf_va(0x009B3384, g_getLastError(), 1);
    long error = (long)g_getLastError();
    if (error <= 0)
        return error;
    return (error & 0xFFFF) | 0x80070000;
}
// @lift 00483E50
// @this esi
// @class SharekNetworkState
// @branches 7
// @indirect 8
bool SharekNetworkState::CheckTestModeEvent()
{
    if (msg_totaltimeout_dframe_00483FB0()) {
        winhttp_request_00484AB0(1);
        return true;
    }

    g_waitForSingleObject(mutex_124, 0xFFFFFFFF);
    u8 flagA4 = byte_A4;
    g_releaseMutex(mutex_124);
    if (flagA4 != 0 && g_networkErrorLog != nullptr &&
        *(u32*)(g_networkErrorLog + 0xEE0) >= 0x1C20) {
        return true;
    }

    g_waitForSingleObject(mutex_114, 0xFFFFFFFF);
    u8 flagA1 = byte_A1;
    g_releaseMutex(mutex_114);
    if (flagA1 != 0)
        return false;

    g_waitForSingleObject(mutex_FC, 0xFFFFFFFF);
    u32 value98 = field_98;
    g_releaseMutex(mutex_FC);
    if (value98 == 0x198)
        return true;

    g_waitForSingleObject(mutex_C4, 0xFFFFFFFF);
    u32 mode = mode_1C;
    g_releaseMutex(mutex_C4);
    return mode == 7;
}
// @lift 00483FB0
// @this esi
// @class SharekNetworkState
// @branches 2
// @indirect 4
bool SharekNetworkState::IsNetworkReady()
{
    g_waitForSingleObject(mutex_104, 0xFFFFFFFF);
    g_waitForSingleObject(mutex_11C, 0xFFFFFFFF);
    u8 flag = byte_A2;
    g_releaseMutex(mutex_11C);

    bool ready;
    if (flag != 0) {
        ready = field_9C >= 0x1A5E0;
    } else {
        ready = field_9C >= 0x1C20;
        if (ready) {
            log_printf_va(0x009B3428, field_9C, 1);
            network_seen_in_caller_cluster_00464670((char*)0x009B3428, field_9C);
        }
    }
    g_releaseMutex(mutex_104);
    return ready;
}
// @lift 004840F0
// @branches 2
// @indirect 6
void SharekNetworkState::TraceModeChange(int mode)
{
    g_waitForSingleObject(mutex_C4, 0xFFFFFFFF);
    mode_1C = mode;
    g_waitForSingleObject(mutex_D4, 0xFFFFFFFF);

    MsvcString* text = (MsvcString*)((char*)this + 0x24);
    const char* chars = text->capacity >= 8 ? *(const char**)text->buffer : text->buffer;
    log_printf_va(0x009B3454, chars, g_msgNameTable[mode], 3);

    g_waitForSingleObject(mutex_D4, 0xFFFFFFFF);
    g_releaseMutex(mutex_D4);
    if (text->capacity >= 8)
        text = (MsvcString*)*(void**)text;
    network_seen_in_caller_cluster_00464670((char*)0x009B3464, (const char*)text, g_msgNameTable[mode]);
    g_releaseMutex(mutex_C4);
}
// @lift 00484AB0
// @this esi
// @class SharekNetworkState
// @branches 6
// @indirect 19
void SharekNetworkState::Shutdown(int flag)
{
    if (handle_8 != nullptr) {
        g_winHttpCloseHandle(handle_8);
        handle_8 = nullptr;
    }
    g_waitForSingleObject(mutex_E4, 0xFFFFFFFF);
    g_releaseMutex(mutex_E4);
    if (handle_84 != nullptr) {
        g_winHttpCloseHandle(handle_84);
        handle_84 = nullptr;
    }
    g_waitForSingleObject(mutex_DC, 0xFFFFFFFF);
    g_releaseMutex(mutex_DC);
    if (handle_78 != nullptr) {
        g_winHttpCloseHandle(handle_78);
        handle_78 = nullptr;
    }
    g_waitForSingleObject(mutex_EC, 0xFFFFFFFF);
    if (block_90 != nullptr) {
        g_liveBlockCount--;
        g_free(block_90);
        block_90 = nullptr;
    }
    g_releaseMutex(mutex_EC);
    g_waitForSingleObject(mutex_CC, 0xFFFFFFFF);
    if (block_20 != nullptr) {
        g_liveBlockCount--;
        g_free(block_20);
        block_20 = nullptr;
    }
    g_releaseMutex(mutex_CC);
    network__member_00485520(this);
    g_waitForSingleObject(mutex_F4, 0xFFFFFFFF);
    field_94 = 0;
    g_releaseMutex(mutex_F4);
    if (flag != 0) {
        g_waitForSingleObject(mutex_104, 0xFFFFFFFF);
        field_9C = 0;
        g_releaseMutex(mutex_104);
        msg_status_ls_s_004840F0(this, 9);
    }
    g_waitForSingleObject(mutex_114, 0xFFFFFFFF);
    byte_A1 = 0;
    g_releaseMutex(mutex_114);
}
// @lift 00484CB0
// @this esi
// @class SharekNetworkState
// @branches 1
// @indirect 7
bool SharekNetworkState::SendHttpRequest(const wchar_t* headers, unsigned headersLength)
{
    g_waitForSingleObject(mutex_EC, 0xFFFFFFFF);
    void* context = block_90;
    g_releaseMutex(mutex_EC);

    g_waitForSingleObject(mutex_10, 0xFFFFFFFF);
    void* request = handle_8;
    g_releaseMutex(mutex_10);

    int ok = g_winHttpSendRequest(request, headers, headersLength, context,
                                 field_94, field_94, this);
    if (ok != 0) {
        msg_status_ls_s_004840F0(this, 2);
        return false;
    }
    log_printf_va(0x009B358C, g_getLastError(), 1);
    network_seen_in_caller_cluster_00464670((char*)0x009B358C, g_getLastError());
    return true;
}
// @lift 00480790
// @branches 1
// @indirect 9
void ShareKManager::InitComStrings(ShareKManager* holder)
{
    ShareKEngine* engine = *(ShareKEngine**)holder;
    if (engine->flag_394 == 0) {
        single_call_security_check_cookie_004808D4();
        return;
    }
    if (engine->com == nullptr) {
        single_call_security_check_cookie_004808D4();
        return;
    }
    void* s1 = g_sysAllocString((const wchar_t*)0x009B0EB4);
    void* s2 = g_sysAllocString((const wchar_t*)0x009B0EB4);
    void* s3 = g_sysAllocString((const wchar_t*)0x009B0EB4);
    void* s4 = g_sysAllocString((const wchar_t*)0x009B0EB4);
    if (s1 == nullptr) {
        single_call_security_check_cookie_004808D4();
        return;
    }
    void* com = engine->com;
    long hr = ((long (*)(void*, void*, void*, void*, void*))(*(void***)com)[0x38 / 4])(
        com, s1, s2, s3, s4);
    g_sysFreeString(s4);
    g_sysFreeString(s3);
    g_sysFreeString(s2);
    g_sysFreeString(s1);
    if (hr < 0) {
        struct { const char* message; long code; int zero1; int zero2; } info =
            { (const char*)0x009B3380, hr, 0, 0 };
        throw_exception_thunk(&info, (void*)0x00A32708);
    }
    single_call_security_check_cookie_004808D6();
}
// @lift 00480900
// @branches 1
// @indirect 9
void ShareKManager::InitComStringsAlt(ShareKManager* holder)
{
    ShareKEngine* engine = *(ShareKEngine**)holder;
    if (engine->flag_394 == 0) {
        single_call_security_check_cookie_00480A44();
        return;
    }
    if (engine->com == nullptr) {
        single_call_security_check_cookie_00480A44();
        return;
    }
    void* s1 = g_sysAllocString((const wchar_t*)0x009B0EB4);
    void* s2 = g_sysAllocString((const wchar_t*)0x009B0EB4);
    void* s3 = g_sysAllocString((const wchar_t*)0x009B0EB4);
    void* s4 = g_sysAllocString((const wchar_t*)0x009B0EB4);
    if (s1 == nullptr) {
        single_call_security_check_cookie_00480A44();
        return;
    }
    void* com = engine->com;
    long hr = ((long (*)(void*, void*, void*, void*, void*))(*(void***)com)[0x38 / 4])(
        com, s1, s2, s3, s4);
    g_sysFreeString(s4);
    g_sysFreeString(s3);
    g_sysFreeString(s2);
    g_sysFreeString(s1);
    if (hr < 0) {
        struct { const char* message; long code; int zero1; int zero2; } info =
            { (const char*)0x009B3380, hr, 0, 0 };
        throw_exception_thunk(&info, (void*)0x00A32708);
    }
    single_call_security_check_cookie_00480A46();
}
// @lift 00485F80
// @this esi
// @class SharekHttpSession
// @extra 0x0
// @branches 7
// @indirect 15
long SharekHttpSession::Open(unsigned receiveTimeout, unsigned resolveTimeout)
{
    void* session = g_winHttpOpen(nullptr, 0, nullptr, nullptr, 0x10000000);
    if (session_0 != nullptr) {
        g_winHttpCloseHandle(session_0);
        session_0 = nullptr;
    }
    session_0 = session;
    if (session == nullptr) {
        long error = (long)g_getLastError();
        if (error > 0)
            return (error & 0xFFFF) | 0x80070000;
        return error;
    }

    u32 timeout = 0x9C40;
    g_waitForSingleObject(mutex_8, 0xFFFFFFFF);
    g_releaseMutex(mutex_8);
    if (!g_winHttpSetOption(session_0, 3, &timeout, 4))
        log_enabled((char*)0x009B36D8, 1);

    timeout = 0x9C40;
    g_waitForSingleObject(mutex_8, 0xFFFFFFFF);
    g_releaseMutex(mutex_8);
    if (!g_winHttpSetOption(session_0, 7, &timeout, 4))
        log_enabled((char*)0x009B36D8, 1);

    timeout = receiveTimeout;
    g_waitForSingleObject(mutex_8, 0xFFFFFFFF);
    g_releaseMutex(mutex_8);
    if (!g_winHttpSetOption(session_0, 6, &timeout, 4))
        log_enabled((char*)0x009B36D8, 1);

    timeout = resolveTimeout;
    g_waitForSingleObject(mutex_8, 0xFFFFFFFF);
    g_releaseMutex(mutex_8);
    if (!g_winHttpSetOption(session_0, 5, &timeout, 4))
        log_enabled((char*)0x009B36D8, 1);
    return 0;
}
