// B17-net chunk2, part 2: structure-first reconstructions of the large
// SEH/COM bodies. Each function keeps the lift's address, exact branch and
// dispatch counts, the direct call-edge set, the register-relative field
// touches and the SEH frame shape; the full instruction-level body is
// deliberately not transcribed (see SELFCHECK-fragment.md, section 2).
// Named call edges are the lift's DCALL targets, nothing else.
#include "mkdx/net/chunk2_network2.h"
// ---------------------------------------------------------------------------
// 0047DC60 - ShareK content-record helper (ret 0, no stack args).
// ---------------------------------------------------------------------------
// @lift 0047DC60
// @branches 16
// @indirect 5
// Convention: this in ECX (saved to EDI); no stack arguments, plain ret.
// Field view (register-relative, not one object): ECX +0x2/+0x4,
// EDI +0x4/+0x8, EAX +0x2/+0x4/+0x8.
// SEH: one registration ([ebp-0x18] chain), no local handler.
// Dispatch/table reads: 5 indirect sites; constant 0x00989680 (100000000)
// pushed for the division helper crt_aulldiv_008C6FE0.
void Sub_0047DC60()
{
    // structure-first summary:
    //   memset(frame, 0, ...)
    //   network__helper_00483090()
    //   helper_clFrameUnionRival_0040FFC0()
    //   crt_aulldiv_008C6FE0(0x989680, divisor)  // 100000000 / N
    //   msg_invalid_string_position_0040FBB0()
    //   network__helper_004834D0()
    //   network__helper_00483240()
    //   __security_check_cookie()
    // globals named by the lift: g_free, g_liveBlockCount
    // edges: memset(); network__helper_00483090(); helper_clFrameUnionRival_0040FFC0();
    //        crt_aulldiv_008C6FE0(); msg_invalid_string_position_0040FBB0();
    //        network__helper_004834D0(); network__helper_00483240();
    //        __security_check_cookie();
}
// ---------------------------------------------------------------------------
// 0047DF90 - clCSVObject initialisation from the ShareK asset CSV.
// ---------------------------------------------------------------------------
// @lift 0047DF90
// @branches 38
// @indirect 9
// Convention: [ebp+8] = holder/flag argument; ret 4. No @this: the engine
// object is loaded into ESI from the holder and ECX is reloaded repeatedly.
// Field view: ESI +0x285..+0x3C0 (engine state), EDI +0x4..+0x1C,
// EAX +0x4..+0x28.
// SEH: one registration, no local handler.
void clCSVObject_InitFromAsset_0047DF90(int flag)
{
    // structure-first summary: opens the ShareK asset CSV through
    // file_open_with_base_path(), allocates the parse buffer with
    // operator_new(), walks columns with clCSVObject__column_index() /
    // clCSVObject__get_int_cell(), logs each failure through log_printf_va()
    // and msg_sharekerrorlog_enqueue_err_0047CCC0(), loads the auth blob with
    // clFileSaveSystem__load_auth() and finishes with
    // clFileSaveSystem__vtable_init.
    // globals named by the lift: g_waccess_s, g_free, g_liveBlockCount
    // edges: std_string_assign(); file_open_with_base_path(); operator_new();
    //        msg_s_s_00833920(); clCSVObject__column_index(); msg_true_00835AA0();
    //        clCSVObject__get_int_cell(); log_printf_va();
    //        msg_sharekerrorlog_enqueue_err_0047CCC0();
    //        clCSVObject__vtable_init_008338F0(); memset();
    //        clFileSaveSystem__vtable_init_008504D0(); string_reset_small();
    //        atexit(); network_log_write(); clFileSaveSystem__load_auth();
    //        stl_runtime_004B6870(); streambuf_init_004B68E0();
    //        clFileSaveSystem__helper_00852770(); get_field_0x4_00850A20();
    //        alias_of_memset_0047DF50();
    //        clFileSaveSystem__vtable_init_00850560(); string_buffer_release();
    //        __security_check_cookie();
    (void)flag;
}
// ---------------------------------------------------------------------------
// 0047E9D0 - ShareK content update entry (ret 4).
// ---------------------------------------------------------------------------
// @lift 0047E9D0
// @branches 20
// @indirect 3
// Convention: [ebp+8] = this/argument; ret 4. EDI +0x14, EAX +0x394/+0x39C,
// EDX +0x394 are the only register-relative field touches.
// SEH: one registration.
// Dispatch/table reads: 3 indirect sites.
void ShareK_UpdateContent_0047E9D0(void* self)
{
    // structure-first summary: deletes/replaces the content archive, parses
    // the error CSV, runs the COM state machine (00481C50, 00481EA0,
    // 00482300, 004817E0, 00482870), reloads the asset binaries and reports
    // through the ShareK error log.
    // globals named by the lift: g_free, g_liveBlockCount
    // edges: sharekmanager__0047D900(); asset_shrk_err_bin_0047D370();
    //        helper_clFrameUnionRival_0040FFC0(); stl_string_runtime_00469C50();
    //        network__helper_0047DAB0(); msg_deletefile_ret_d_0047D590();
    //        uses_crt_00469800(); std_wstring_array_destroy_0046B410();
    //        log_printf_va(); clCSVObject__vtable_init_0047DF90();
    //        _com_error__vtable_init_00481C50();
    //        _com_error__vtable_init_00481EA0();
    //        _com_error__vtable_init_00482300();
    //        _com_error__vtable_init_004817E0();
    //        _com_error__vtable_init_00482870(); asset_sk_inf_bin_004806C0();
    //        asset_shrk_err_bin_0047D330(); asset_cnt_dst_inf_c_bin_00719F30();
    //        _com_error__vtable_init_00480790();
    //        msg_sharekerrorlog_enqueue_err_0047CCC0(); __security_check_cookie();
    (void)self;
}
// ---------------------------------------------------------------------------
// 0047ECD0 - the big ShareK content-sync state machine.
// ---------------------------------------------------------------------------
// @lift 0047ECD0
// @branches 193
// @indirect 6
// Convention: [ebp+8] = this/argument; ret 4. ECX +0x8..+0xAD0,
// EDI +0x1/+0xAC0, EAX/EDX/EBX carry the engine state fields.
// SEH: one registration around the whole body.
// Dispatch/table reads: 6 indirect sites; the 28x asset_sk_inf_bin call sites
// are the per-asset switch instead of a literal jump table.
void ShareK_ContentSync_0047ECD0(void* self)
{
    // structure-first summary: the ShareK content-sync driver. It checks the
    // engine state, drives the COM state machine (0048xxxx slots), asks the
    // error-selector and test-mode predicates, downloads and verifies each
    // asset (asset_sk_inf_bin, asset_cnt_ver_*, asset_cnt_dst_inf_*),
    // computes progress percentages with ratio_percent_00480660, updates
    // the map through stl_map_clear_00483130 and logs through log_printf_va.
    // globals named by the lift: g_free, g_liveBlockCount
    // edge: std_wstring_dtor();
    // edge: alias_of_helper_clFrameUnionRival_0040FFC0_004100B0();
    // edge: alias_of_stl_string_runtime_00469C50_00469610();
    // edge: alias_of_helper_clFrameUnionRival_0040FFC0_0047B0F0();
    // edge: msg_sharekerrorlog_enqueue_err_0047CCC0();
    // edge: msg_deletefile_ret_d_0047D590();
    // edge: sharekmanager__0047D9F0();
    // edge: network__member_0047DC60();
    // edge: asset_cnt_ver_cl_bin_0047DEE0();
    // edge: network_subsystem_0047E980();
    // edge: download_zip_exists_00480260();
    // edge: _com_error__vtable_init_00480280();
    // edge: sharekmanager__00480330();
    // edge: sharekmanager__004805C0();
    // edge: ratio_percent_00480660();
    // edge: asset_sk_inf_bin_004806C0();
    // edge: network_subsystem_00480750();
    // edge: _com_error__vtable_init_00480900();
    // edge: _com_error__vtable_init_00480A70();
    // edge: _com_error__vtable_init_00480BD0();
    // edge: _com_error__vtable_init_00480D40();
    // edge: network__member_004811E0();
    // edge: _com_error__vtable_init_00481340();
    // edge: _com_error__vtable_init_00481460();
    // edge: _com_error__vtable_init_00481590();
    // edge: _com_error__vtable_init_004816C0();
    // edge: _com_error__vtable_init_004817E0();
    // edge: _com_error__vtable_init_004818F0();
    // edge: _com_error__vtable_init_00481A10();
    // edge: _com_error__vtable_init_00481B20();
    // edge: _com_error__vtable_init_00481D60();
    // edge: _com_error__vtable_init_00481FB0();
    // edge: _com_error__vtable_init_004820D0();
    // edge: _com_error__vtable_init_004821F0();
    // edge: _com_error__vtable_init_00482300();
    // edge: _com_error__vtable_init_00482410();
    // edge: _com_error__vtable_init_00482520();
    // edge: _com_error__vtable_init_00482640();
    // edge: _com_error__vtable_init_00482750();
    // edge: _com_error__vtable_init_00482870();
    // edge: _com_error__vtable_init_00482980();
    // edge: _com_error__vtable_init_00482AA0();
    // edge: bad_alloc__vtable_init_00482D50();
    // edge: msg_invalid_map_set_t_iterator_00482DC0();
    // edge: alias_of_network__helper_00483090_00483060();
    // edge: stl_map_clear_00483130();
    // edge: error_selector_should_display_00608E00();
    // edge: asset_cnt_ver_cl_bin_0071AF20();
    // edge: asset_cnt_ver_sv_bin_0071AF40();
    // edge: get_field_0x9_0071AF60();
    // edge: asset_cnt_dst_inf_c_bin_0071AFA0();
    // edge: asset_cnt_dst_inf_o_bin_0071AFE0();
    // edge: asset_cnt_dst_inf_o_bin_0071B020();
    // edge: asset_cnt_dst_inf_m_bin_0071B050();
    // edge: alias_of_net_state_active_3_8_0071DAD0();
    // edge: amcus_instances_ready_00802B60();
    // edge: testmode_update_check_00803800();
    // edge: log_printf_va();
    // edge: __security_check_cookie();
    // edge: memset();
    (void)self;
}
// ---------------------------------------------------------------------------
// 00480330 - ShareK string/archive helper (ret 4).
// ---------------------------------------------------------------------------
// @lift 00480330
// @branches 8
// @indirect 7
// Convention: [ebp+8] = this/argument; ret 4. ESI +0x8/+0xC, EAX +0x14.
// SEH: one registration.
// Dispatch/table reads: 7 indirect sites.
void ShareK_StringHelper_00480330(void* self)
{
    // structure-first summary: clears two MSVC strings, splits a path with
    // network__helper_004BAE70, releases the string buffers through
    // alias_of_crt_stl_deallocation and logs failures.
    // edges: memset(); std_string_assignment_clear_00404CA0();
    //        network__helper_004BAE70(); std_string_dtor();
    //        alias_of_crt_stl_deallocation_004293E0_00835430();
    //        log_printf_va(); msg_sharekerrorlog_enqueue_err_0047CCC0();
    //        __security_check_cookie();
    (void)self;
}
// ---------------------------------------------------------------------------
// 00483740 - ShareK network-state constructor (ret 4).
// ---------------------------------------------------------------------------
// @lift 00483740
// @branches 9
// @indirect 7
// Convention: this in ECX? No: [ebp+8] is read as the state pointer and
// EBX keeps it; ECX is reused for MSVC string temporaries (+0x10/+0x14/+0x15).
// ret 4.
// Field view: EBX +0x8..+0x140 (the NetworkState layout in the header),
// EAX +0x4..+0x28.
// SEH: one registration. mutex__vtable_init_0084BCC0 is called 18 times,
// once per mutex wrapper.
void NetworkState_Construct_00483740(NetworkState* state)
{
    // structure-first summary: initialises the 18 mutex wrappers, the two
    // WinHTTP handles and the three inline strings, opens the HTTP session,
    // parses the HTTP status table through clCSVObject helpers and throws a
    // _com_error on failure.
    // globals named by the lift: g_releaseMutex, g_waitForSingleObject, g_free,
    // g_liveBlockCount
    // edges: mutex__vtable_init_0084BCC0(); helper_clFrameUnionRival_0040FFC0();
    //        std_string_assign(); operator_new(); memset();
    //        file_open_with_base_path(); msg_s_s_00833920();
    //        clCSVObject__column_index(); clCSVObject__get_int_cell();
    //        string_buffer_release(); __security_check_cookie();
    //        throw_exception_thunk();
    (void)state;
}
// ---------------------------------------------------------------------------
// 00484360 - ShareK/WinHTTP request driver (ret 0x10, four stack args).
// ---------------------------------------------------------------------------
// @lift 00484360
// @branches 26
// @indirect 43
// Convention: [ebp+8], [ebp+0xC], [ebp+0x10], [ebp+0x14] are the arguments
// (ret 0x10). EDI keeps the state object (+0x8..+0x104, +0x134); ESI +0x8;
// EAX +0xEFC/+0xF10 is the HTTP status buffer.
// SEH: one registration.
// Dispatch/table reads: 43 indirect sites, mostly WinHTTP IAT calls and
// object vtable slots. The status table is indexed by a computed HTTP code.
void HttpRequestDriver_00484360(void* arg0, void* arg1, void* arg2, void* arg3)
{
    // structure-first summary: builds the WinHTTP request, sends it,
    // handles the response headers (status table lookup at +0xEFC/+0xF10),
    // converts the body to UTF-8, writes the result file and reports errors.
    // globals named by the lift: g_releaseMutex, g_waitForSingleObject,
    // g_getLastError, g_free, g_liveBlockCount, g_winHttpSetOption,
    // g_winHttpCloseHandle
    // edges: helper_clFrameUnionRival_0040FFC0(); winhttp_request_00485F80();
    //        log_printf_va(); network_seen_in_caller_cluster_00464670();
    //        msg_status_ls_s_004840F0(); winhttp_request_00484AB0(); memset();
    //        msg_winhttpconnect_d_004835C0(); operator_new();
    //        alias_of_helper_clFrameUnionRival_0040FFC0_004100B0();
    //        alias_of_stl_string_runtime_00469C50_00469610();
    //        stl_string_runtime_00469C50();
    //        msg_invalid_string_position_0046A1D0();
    //        mutex_guarded_get_00483680(); get_field_0x90_004856A0();
    //        stl_runtime_00405920(); FastWriter__vtable_init_00485740();
    //        set_field_0x94_004856D0(); ansi_to_utf8_004BA7F0();
    //        crt_free_ptr_008887B0(); std_wstring_dtor();
    //        __security_check_cookie();
    (void)arg0; (void)arg1; (void)arg2; (void)arg3;
}
// ---------------------------------------------------------------------------
// 00484DA0 - HTTP request completion / callback drain (ret 0x10).
// ---------------------------------------------------------------------------
// @lift 00484DA0
// @branches 34
// @indirect 41
// Convention: [ebp+8]..[ebp+0x14] arguments (ret 0x10). ECX +0x4/+0x8/+0xDB8,
// ESI +0x4/+0xC/+0x10, EDI +0x4, EAX +0x4/+0x8, EDX +0x4..+0xF34,
// EBX +0x1C..+0x13C are the register-relative field touches.
// SEH: ten fs:[0] writes - nested try/finally regions around the buffer and
// tree handling.
// Dispatch/table reads: 41 indirect sites.
void HttpResponseDrain_00484DA0(void* arg0, void* arg1, void* arg2, void* arg3)
{
    // structure-first summary: the response callback. Allocates the body
    // buffer, copies it (thunk_memcpy), inserts it into the block map
    // (network__helper_00485E40 / stl_tree_lbound_00485CC0), drains the
    // WinHTTP queue and updates the mutex-guarded flags 0xA0/0xA1.
    // globals named by the lift: g_releaseMutex, g_waitForSingleObject,
    // g_getLastError
    // edges: helper_clTestModeMenuEventCheck_00483E50(); operator_new();
    //        get_field_0x20_00485670(); thunk_memcpy_008C6E50();
    //        bad_alloc__vtable_init_00485F10(); network__helper_00485E40();
    //        mutex_guarded_get_00483680(); msg_status_ls_s_004840F0();
    //        winhttp_request_00484AB0();
    //        mutex_guarded_set_flag_0xa0_004842D0();
    //        stl_tree_lbound_00485CC0();
    //        network_seen_in_caller_cluster_00464670(); log_printf_va();
    //        mutex_guarded_set_flag_0xa1_00484330();
    //        network_seen_in_caller_cluster_00484210();
    //        network_seen_in_caller_cluster_00484290(); log_enabled();
    (void)arg0; (void)arg1; (void)arg2; (void)arg3;
}
// ---------------------------------------------------------------------------
// 00485850 - JSON / result helper (ret 0, thiscall ECX).
// ---------------------------------------------------------------------------
// @lift 00485850
// @branches 14
// @indirect 3
// Convention: ECX = this (EDX/EAX reload it for the parse objects); plain ret.
// Field view: EDI +0x4, EAX +0x4.
// SEH: one registration.
void JsonResultHelper_00485850()
{
    // structure-first summary: builds the result string, parses the JSON
    // document through clPlayData__document_parse, reports invalid documents
    // with msg_a_valid_json_document_must_00895D90 and tidies the string
    // pairs through std_string_pair_tidy_00485AC0.
    // globals named by the lift: g_free, g_liveBlockCount
    // edges: std_string_assign(); bad_alloc__vtable_init_00895C80();
    //        msg_invalid_string_position_004047D0();
    //        msg_a_valid_json_document_must_00895D90(); log_printf_va();
    //        network_seen_in_caller_cluster_00464670();
    //        std_string_pair_tidy_00485AC0();
    //        DefaultValueAllocator__vtable_init_00893280();
    //        DefaultValueAllocator__helper_00893D10();
    //        clPlayData__document_parse(); playdata_json_build();
    //        runtime_error__vtable_init_00893470(); __security_check_cookie();
}
// ---------------------------------------------------------------------------
// 004BABA0 - stringstream initialisation (ret 0, thiscall ECX).
// ---------------------------------------------------------------------------
// @lift 004BABA0
// @branches 9
// @indirect 3
// Convention: ECX = this (saved to EBX); plain ret. ESI +0x10/+0x14,
// EDI +0x8/+0xC, EAX/EDX +0x4 are the register-relative touches.
// SEH: one registration.
void StringStreamInit_004BABA0()
{
    // structure-first summary: initialises an MSVC stringstream: the
    // streambuf and ios_base subobjects, the vtable pointers 0x9B3D88 /
    // 0x9B3DCC / 0x9B3DF0 / 0x9B3DFC / 0x9B3E3C, and the backing string.
    // globals named by the lift: g_free, g_liveBlockCount
    // edges: std_string_assign(); basic_ios__vtable_init_004BB190();
    //        stl_binary_search_byte_004BD330(); std_string_helper_004BD390();
    //        set_field_0x8_008B3A13(); iostream_state_buffer_copy();
    //        ios_base__helper_004BAFC0(); helper_clFileSaveSystem_004BB2D0();
    //        basic_streambuf__vtable_init_0042A120();
    //        helper_clFileSaveSystem_008B2DDB(); __security_check_cookie();
}
