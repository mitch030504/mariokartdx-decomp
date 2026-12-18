// ---------------------------------------------------------------------------
// externals.h - guest functions called by this batch but reconstructed in
// another batch. Declared at the ABI boundary: the guest calling
// convention is flattened and the argument list is not established here.
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#pragma once
#include <cstdint>
namespace mkdx::glue {
// Win32 imports also declared (typed) in mkdx/audio/audio.h; the glue call
// sites use the flattened guest ABI, so these variadic overloads win lookup.
uint32_t CloseHandle(...);
uint32_t ReadFile(...);
uint32_t GetFileSize(...);
uint32_t CreateFileA(...);
uint32_t net_state_active_3_8(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x004015C0
uint32_t base_object_dtor(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00402CD0
uint32_t stl_runtime_00402DE0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00402DE0
uint32_t resource_state_is_ready(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004032B0
uint32_t stl_string_runtime_00403860(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x00403860
uint32_t msg_invalid_string_position_00403AB0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00403AB0
uint32_t uses_crt_00404690(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00404690
uint32_t std_string_dtor(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00404710
uint32_t msg_invalid_string_position_00404740(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x00404740
uint32_t msg_invalid_string_position_004047D0(...);  // argument list not established: flattened guest ABI // 0x004047D0
uint32_t std_string_assign_n(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x00404A90
uint32_t std_string_assign(...);  // argument list not established: flattened guest ABI // 0x00404BA0
uint32_t camera_effect_state_copy(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00405160
uint32_t hud_sprite_draw_quad_00405E70(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00405E70
uint32_t d3d10_resource_effect_registry_00408810(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00408810
uint32_t render_bind_target_set_4e8(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0040F2A0
uint32_t fn_3_component_vector_add_0040F9C0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x0040F9C0
uint32_t vector_length_normalize_0040FA40(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0040FA40
uint32_t msg_invalid_string_position_0040FBB0(...);  // argument list not established: flattened guest ABI // 0x0040FBB0
uint32_t helper_clFrameUnionRival_0040FFC0(...);  // argument list not established: flattened guest ABI // 0x0040FFC0
uint32_t fn_3_component_vector_arithmetic_00410120(...);  // argument list not established: flattened guest ABI // 0x00410120
uint32_t fn_3_component_vector_subtract_00410140(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00410140
uint32_t task_schedule_00410280(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00410280
uint32_t mem_copy_00413270(...);  // argument list not established: flattened guest ABI // 0x00413270
uint32_t cos_wrapper(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00415570
uint32_t sin_wrapper(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00415590
uint32_t helper_clPlayerCar_0041F220(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0041F220
uint32_t single_call_helper_clplayercar_004_0041F240(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0041F240
uint32_t memcpy(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00421770
uint32_t stl_string_runtime_00428320(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x00428320
uint32_t stl_string_runtime_00428C30(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00428C30
uint32_t helper_SpriteAnimeResourcePathProducerLocal_00428F40(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00428F40
uint32_t stl_runtime_004295A0(...);  // argument list not established: flattened guest ABI // 0x004295A0
uint32_t helper_num_get_00429700(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00429700
uint32_t msg_bad_cast_00429BF0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00429BF0
uint32_t stl_runtime_00429D30(...);  // argument list not established: flattened guest ABI // 0x00429D30
uint32_t std_locimp_decref_0042A080(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0042A080
uint32_t helper_num_get_0042A0D0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0042A0D0
uint32_t failure__vtable_init_0042A240(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x0042A240
uint32_t std_list_clear_0042FAB0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0042FAB0
uint32_t clSequenceRace__helper_0042FCC0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0042FCC0
uint32_t Pimpl__member_00430170(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00430170
uint32_t scene_graph_subsystem_004302C0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004302C0
uint32_t helper_clCloneChallengeSelectScene_00433CE0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00433CE0
uint32_t msg_all_netcheck_timeout_auth__00461EE0(...);  // argument list not established: flattened guest ABI // 0x00461EE0
uint32_t network_seen_in_caller_cluster_00464670(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00464670
uint32_t internetclient__004648D0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004648D0
uint32_t asset_boot_limit_bin_004681D0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x004681D0
uint32_t boot__member_004684B0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004684B0
uint32_t std_vector_wstring_destroy_00469670(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00469670
uint32_t network_seen_in_caller_cluster_00469B00(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00469B00
uint32_t stl_string_runtime_00469C50(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x00469C50
uint32_t std_wstreambuf_sputc_0046B560(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0046B560
uint32_t clPlayData_PlayerAll__helper_0046C350(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0046C350
uint32_t helper_clHttpReq_CommonInfo_0046C410(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0046C410
uint32_t string_array9_default_init_0046ED10(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0046ED10
uint32_t clPlayData_PlayerAmid__destroy(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0046EDA0
uint32_t msg_invalid_bitset_n_position_0047BC20(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0047BC20
uint32_t msg_invalid_bitset_n_position_0047BC80(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0047BC80
uint32_t std_vector_string_record_copy_0047C750(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x0047C750
uint32_t std_string_array_destroy_0047C7C0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0047C7C0
uint32_t single_call_security_check_cookie_0048111E(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0048111E
uint32_t clHttpRequestBase__vtable_init_00483740(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0, uint32_t a4 = 0, uint32_t a5 = 0, uint32_t a6 = 0, uint32_t a7 = 0, uint32_t a8 = 0); // 0x00483740
uint32_t helper_clTestModeMenuEventCheck_00483E50(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00483E50
uint32_t msg_1812_00484360(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0); // 0x00484360
uint32_t winhttp_request_00484AB0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00484AB0
uint32_t stl_tree_lbound_00485CC0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00485CC0
uint32_t effect__member_00486600(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00486600
uint32_t race_state_player_record_0048D000(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0048D000
uint32_t stl_runtime_004B6740(...);  // argument list not established: flattened guest ABI // 0x004B6740
uint32_t clGameDemoTask_C02__helper_004B6A20(...);  // argument list not established: flattened guest ABI // 0x004B6A20
uint32_t CHandle__vtable_init_004B75D0(...);  // argument list not established: flattened guest ABI // 0x004B75D0
uint32_t clGameDemoTask_C02__update(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0); // 0x004B7AC0
uint32_t nus3_sound_object_004B7D00(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004B7D00
uint32_t nus3_sound_object_004B7D70(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004B7D70
uint32_t clHudEffectMikeMessage__destroy(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004B86A0
uint32_t font_text_subsystem_004B8C30(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0, uint32_t a4 = 0, uint32_t a5 = 0, uint32_t a6 = 0); // 0x004B8C30
uint32_t font_text_subsystem_004B91C0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x004B91C0
uint32_t Sprite__vtable_init_004B9240(...);  // argument list not established: flattened guest ABI // 0x004B9240
uint32_t msg_data_004B9C80(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004B9C80
uint32_t container_free_block(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004B9DF0
uint32_t std_string_construct_004BA8F0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004BA8F0
uint32_t streambuf_sputn_004BCF90(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0, uint32_t a4 = 0, uint32_t a5 = 0); // 0x004BCF90
uint32_t helper_num_put_004BD000(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0, uint32_t a4 = 0, uint32_t a5 = 0); // 0x004BD000
uint32_t single_call_004BD7BD_004BD7A7(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004BD7A7
uint32_t tail_004BD720_004BD82A(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004BD82A
uint32_t streambuf_write_loop_004BD836(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004BD836
uint32_t msg_invalid_string_position_004BDE50(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x004BDE50
uint32_t vec3_normalize(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004BE280
uint32_t vec3_normalize_copy(...);  // argument list not established: flattened guest ABI // 0x004BE390
uint32_t vec3_scaled_accumulate(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004BE460
uint32_t vfx_particle_alpha_clamp(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004BE560
uint32_t fpu_leaf_004BEA30(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004BEA30
uint32_t set_field_0x4_004BEAB0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004BEAB0
uint32_t clVfx__draw_all_instances(...);  // argument list not established: flattened guest ABI // 0x004C1470
uint32_t clVfx__destroy_instance(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004C1AE0
uint32_t clVfx__is_alive(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004C1B30
uint32_t clVfx__free_draw_nodes(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004C1F70
uint32_t angle_delta_wrap(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004C1FC0
uint32_t vfx_curve_eval(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004C3FD0
uint32_t vfx_particle_billboard_update_m(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004C83A0
uint32_t vfx_particle_billboard_update_n(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004DCA30
uint32_t network__member_004E1F51(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004E1F51
uint32_t vfx_hash_table_register_004F605C(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004F605C
uint32_t vfx_matrix_batch_kernel_004F7E2C(uint32_t self_ = 0, uint32_t a0 = 0); // 0x004F7E2C
uint32_t vfx_particle_batch_update(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x005D4060
uint32_t vfx_matrix_batch_kernel_005D4520(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x005D4520
uint32_t vfx_particle_seed_update(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0); // 0x005D4AB0
uint32_t fpu_leaf_005DA680(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005DA680
uint32_t vfx_curve_billboard_frame_b(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005DA940
uint32_t vfx_hash_table_register_005DAA70(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005DAA70
uint32_t vfx_particle_billboard_update_l(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x005DAEE0
uint32_t vfx_particle_velocity_update(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005DB140
uint32_t vfx_curve_billboard_frame(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005DBAE0
uint32_t uses_crt_005E3880(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005E3880
uint32_t uses_crt_005E3940(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x005E3940
uint32_t alias_of_uses_crt_005E3880_005E3E60(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005E3E60
uint32_t clVfxManager__create_resource(...);  // argument list not established: flattened guest ABI // 0x005E5900
uint32_t vec3_math_helper_005E6580(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x005E6580
uint32_t FilterMotionBlurElement__vtable_init_005E69E0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005E69E0
uint32_t vfx_particle_buffer_helper_005E6ED0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005E6ED0
uint32_t get_field_0x4_005E7590(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x005E7590
uint32_t std_list_erase_005E7640(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005E7640
uint32_t bad_alloc__vtable_init_005E79A0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005E79A0
uint32_t std_vector_length_error_005E79D0(...);  // argument list not established: flattened guest ABI // 0x005E79D0
uint32_t calls_only_get_field_0x4_005E7590_005E8020(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x005E8020
uint32_t std_list_length_error_005E80B0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x005E80B0
uint32_t std_list_length_error_005E83F0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0, uint32_t a4 = 0); // 0x005E83F0
uint32_t Base__vtable_init_005E84F0(...);  // argument list not established: flattened guest ABI // 0x005E84F0
uint32_t bad_alloc__vtable_init_005E964E(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005E964E
uint32_t MassParticle__helper_005E9680(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x005E9680
uint32_t msg_effects_texture_005EA690(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005EA690
uint32_t effect_param_fill_0x1FC(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x005F4700
uint32_t SystemImpl__vtable_init_005F4940(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005F4940
uint32_t Texture__helper_005F4AE0(...);  // argument list not established: flattened guest ABI // 0x005F4AE0
uint32_t string_double_dtor(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005F4C20
uint32_t Pimpl__vtable_init_005F5560(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005F5560
uint32_t thread_object_init_005F56F0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005F56F0
uint32_t race__update(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005F63C0
uint32_t clSequenceBoot__member_005F6F10(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005F6F10
uint32_t network__helper_005F71B0(...);  // argument list not established: flattened guest ABI // 0x005F71B0
uint32_t ASPimpl__vtable_init_005F85A0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005F85A0
uint32_t clSequenceBoot__member_005F8DB0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005F8DB0
uint32_t gameserver_checkalive_start(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005F96E0
uint32_t std_string_throw_005F9BE0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005F9BE0
uint32_t asset_bookkeeping_bin_005FD3A0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005FD3A0
uint32_t asset_bookkeeping_bin_005FD500(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005FD500
uint32_t network__member_005FDD30(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005FDD30
uint32_t frame_timer_accumulate_005FDD90(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005FDD90
uint32_t msg_1_na_mpr0_005FE1C0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x005FE1C0
uint32_t mem_fill_006001B0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x006001B0
uint32_t ArcadeCreditBasicBase__vtable_init_00600310(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x00600310
uint32_t asset_testmode_bin_00600F20(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00600F20
uint32_t asset_testmode_bin_00601050(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00601050
uint32_t banapass_cmd_wrapper(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x00601450
uint32_t allnet_check_page_emit(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00602190
uint32_t clock_validator(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006043A0
uint32_t message_queue_push(...);  // argument list not established: flattened guest ABI // 0x00604470
uint32_t num_put__helper_00604AF0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00604AF0
uint32_t helper_clTestModeMenuRWVender_00604C50(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00604C50
uint32_t single_call_00605465_0060544F(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0060544F
uint32_t tail_006053C4_006054D2(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006054D2
uint32_t msg_00000000000000000000_00605750(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00605750
uint32_t clImpl__helper_00606680(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00606680
uint32_t race_setting_record_init(...);  // argument list not established: flattened guest ABI // 0x00606A80
uint32_t race_setting_flag_init(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00606B20
uint32_t clSequenceCharacterSelect__helper_00607600(...);  // argument list not established: flattened guest ABI // 0x00607600
uint32_t crt_vsprintf_s_256_00607A30(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x00607A30
uint32_t helper_clHttpReq_AMIDInfo_006088C0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006088C0
uint32_t error_selector_should_display_00608E00(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00608E00
uint32_t error_queue_emit(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x006095C0
uint32_t nus3_parse_entry(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x00609990
uint32_t clTaskBase__vtable_init_00609AB0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00609AB0
uint32_t clRivalCar__member_0060AC50(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0060AC50
uint32_t rival_apply_multipliers(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x0060AE70
uint32_t clGameDemoTask_C01__vtable_init_0060B7D0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x0060B7D0
uint32_t clDrawCarObj__vtable_init_0060C4B0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0060C4B0
uint32_t refcount_release_object(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0060D900
uint32_t clTaskBase__vtable_init_0060DB60(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0060DB60
uint32_t clWaterShowerManager__vtable_init_0060E790(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0060E790
uint32_t asset_bin_0060FBB0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0060FBB0
uint32_t clGameDemoMapLoader__member_006100E0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006100E0
uint32_t msg_invalid_string_position_00611410(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x00611410
uint32_t draw_object_any_active_006118C0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006118C0
uint32_t vfx_world_update_00612C00(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00612C00
uint32_t vfx_world_update_00612F60(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00612F60
uint32_t kart_set_helper_00613530(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00613530
uint32_t game_demo_task_helper_00613590(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00613590
uint32_t fpu_leaf_0061CE60(...);  // argument list not established: flattened guest ABI // 0x0061CE60
uint32_t vec3_negate_out(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0061EE60
uint32_t std_vector_base_ctor_0061F8D0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0061F8D0
uint32_t asset_s_st_02d_canm_006201C0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x006201C0
uint32_t clMultiCartManager__vtable_init_00621200(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00621200
uint32_t clSingleCartManager__vtable_init_00622200(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00622200
uint32_t asset_carlibsettingparam_bin_006228C0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006228C0
uint32_t asset_cartbehaviorparam_bin_00624940(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00624940
uint32_t clTaskBase__member_00625AB0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00625AB0
uint32_t mem_copy_006383A0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006383A0
uint32_t clCarActDamageInSky__update(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00648AB0
uint32_t collision_record_init(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0064B430
uint32_t clmakecarbase__00652A33(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00652A33
uint32_t alias_clmakecarbase_00652a33_00652AAD(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00652AAD
uint32_t clmakecarbase__00652F0C(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00652F0C
uint32_t clmakecarbase__00652F50(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00652F50
uint32_t clSkinMeshTest__member_00652F52(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00652F52
uint32_t clmakecarbase__00653583(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00653583
uint32_t alias_of___security_check_cookie_00657ACA(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00657ACA
uint32_t single_call_00837AF0_0065E0F0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0065E0F0
uint32_t car_state_slot_array_get(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0065E8F0
uint32_t clCarActItemUnionTankDriver__helper_0065F0E0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0065F0E0
uint32_t single_call_clmakecarbase_effect_0_006696C0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006696C0
uint32_t clmakecarbase_effect__006696F0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0); // 0x006696F0
uint32_t clCarAct__effect_begin(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x00669830
uint32_t effect_state_predicate_0066A6F0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0066A6F0
uint32_t race_setting_slots_reset_006731F0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006731F0
uint32_t string_keyed_table_lookup_00674BB0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x00674BB0
uint32_t clonekart_log_write(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006756A0
uint32_t conquest_reward_helper_00675B00(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00675B00
uint32_t clCarModelLoadManager__helper_00676DA0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00676DA0
uint32_t clCarModelLoadManager__helper_00676DE0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00676DE0
uint32_t clCarModelLoadManager__helper_00676E30(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00676E30
uint32_t clDrawCarObj__helper_00678060(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00678060
uint32_t clDrawCarObj__helper_006780C0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006780C0
uint32_t car_model_string_copy(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00678180
uint32_t msg_model_driver_don_motion_do_006785C0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x006785C0
uint32_t msg_don_hero_00678BD0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0); // 0x00678BD0
uint32_t cldriverpendulum__0067C930(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x0067C930
uint32_t msg_data_006811C0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006811C0
uint32_t clCharacterSelectScene__member_00682650(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x00682650
uint32_t clDrawKartObj__member_00684AC0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00684AC0
uint32_t asset_normal_kart_bin_00684B20(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x00684B20
uint32_t car_model_path_build(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00684BE0
uint32_t clCarModelLoadManager__helper_00684F50(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00684F50
uint32_t asset_normal_kart_bin_006851B0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006851B0
uint32_t mid_entry_of_00687570(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00687934
uint32_t msg_data_006896F0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x006896F0
uint32_t helper_clDrawKartObj_0068A1E0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0068A1E0
uint32_t car_actor_helper_0068A2A0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0068A2A0
uint32_t camera_effect_state_copy_wrapper_0068A390(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0068A390
uint32_t clItemBananaTrain__state_query(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0068B8E0
uint32_t asset_koura_crash_bin_0068BAC0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x0068BAC0
uint32_t clOriginalMotionData__create_0068CC30(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0068CC30
uint32_t clKartBodyObj__helper_0068D010(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x0068D010
uint32_t draw_object_transform(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x0068D410
uint32_t clCarAct__effect_slot_step(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x0068D510
uint32_t clLineManager__helper_0068DFD0(...);  // argument list not established: flattened guest ABI // 0x0068DFD0
uint32_t clFogCube__vtable_init_0068E0B0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x0068E0B0
uint32_t vfx_dtor_helper_006906F0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006906F0
uint32_t gameeffect__00690940(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x00690940
uint32_t alias_of_clCarActDamageMFire__state_check_00690B20(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00690B20
uint32_t std_map_node_dtor_00697950(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00697950
uint32_t mid_entry_of_00699A10_00699FBC(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00699FBC
uint32_t clTaskBase__vtable_init_0069D6B0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0069D6B0
uint32_t msg_test_0069E5C0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0069E5C0
uint32_t uses_crt_0069EB90(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0069EB90
uint32_t clEvent__member_0069EDC0(...);  // argument list not established: flattened guest ABI // 0x0069EDC0
uint32_t clTankLocalStep5_Broke__member_0069F6E0(...);  // argument list not established: flattened guest ABI // 0x0069F6E0
uint32_t asset_distributeitem_bin_0069FCE0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0069FCE0
uint32_t playdata_json_member_copy(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0069FE40
uint32_t helper_clHttpReq_CloneBattleInfo_006A0250(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006A0250
uint32_t clTaskBase__vtable_init_006A0E60(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006A0E60
uint32_t draw_obj_create_006A1000(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x006A1000
uint32_t clTaskBase__vtable_init_006A3640(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006A3640
uint32_t clTaskBase__helper_006AD360(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006AD360
uint32_t hint_tips_helper_006B4D90(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006B4D90
uint32_t mid_entry_of_006B9C20(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006BA41C
uint32_t clBackGroundLoadTask__helper_006C13E0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0, uint32_t a4 = 0, uint32_t a5 = 0, uint32_t a6 = 0, uint32_t a7 = 0); // 0x006C13E0
uint32_t input_state_test(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006C9FD0
uint32_t input_device_flag_query(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006CA0E0
uint32_t player_input_locked(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x006CAF80
uint32_t input_helper_006CAFE0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006CAFE0
uint32_t item_effect_create_006CDFC0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x006CDFC0
uint32_t clItemBananaGld__effect_spawn(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006D62E0
uint32_t clItemDossun__helper_006DF940(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006DF940
uint32_t clEventManager__helper_006DFC40(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006DFC40
uint32_t asset_chara_p00_pac_006F34F0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006F34F0
uint32_t clXnContBase__member_006F3FB0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006F3FB0
uint32_t itemcategory_record_copy(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006F4210
uint32_t clTaskBase__vtable_init_006F6EF0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006F6EF0
uint32_t asset_jugemu_parts_col_dds_006F7100(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006F7100
uint32_t helper_clCourseSelectScene_006F9C80(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x006F9C80
uint32_t mem_copy_006FCA70(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006FCA70
uint32_t network__member_006FDA90(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006FDA90
uint32_t network__member_006FDB50(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006FDB50
uint32_t http_getOneTimeAmid_006FDCC0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006FDCC0
uint32_t msg_false_006FDDE0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006FDDE0
uint32_t http_judgement_getData_006FDFC0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006FDFC0
uint32_t http_event_getData_006FE0D0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006FE0D0
uint32_t http_contents_getData_006FE120(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006FE120
uint32_t mem_copy_006FE600(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006FE600
uint32_t mem_copy_006FE640(uint32_t self_ = 0, uint32_t a0 = 0); // 0x006FE640
uint32_t alias_of_std_string_assign_007050E0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x007050E0
uint32_t clHttpReq_CloneBattleInfo__helper_00706B10(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00706B10
uint32_t update_record_ctor(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00711040
uint32_t clHttpReq_EventInfo__release_007122C0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007122C0
uint32_t clHttpReq_EventTAInfo__release_00712EF0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00712EF0
uint32_t clHttpReq_EventTAInfo__vector_dtor_00713070(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00713070
uint32_t clSequenceGameOver__helper_00713560(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00713560
uint32_t clNetwork__create_00716B50(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x00716B50
uint32_t num_put__helper_0071BE05(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0071BE05
uint32_t msg_192_168_112_254_0071C0D0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0071C0D0
uint32_t msg_unable_to_allocate_memory__0071C180(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0071C180
uint32_t msg_wsasocket_d_failed_to_get__0071C3C0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0071C3C0
uint32_t msg_shellexecuteex_error_0071C770(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0071C770
uint32_t clNBGameNet__mutex_transaction(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0071D760
uint32_t network_sync_state_query(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0071D870
uint32_t network_sync_float_update(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0071DA30
uint32_t network_destroy_0071DFA0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0071DFA0
uint32_t uses_crt_00720340(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00720340
uint32_t clTaskBase__vtable_init_00721550(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00721550
uint32_t msg_tips_swtex_tips_007224C0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007224C0
uint32_t mem_copy_00724240(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x00724240
uint32_t clFrameRival__helper_0072D8D0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0072D8D0
uint32_t clFrameRival__helper_0072D950(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0072D950
uint32_t asset_kp_l_n_area6_bridge_back_b_0073B6A0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0073B6A0
uint32_t racemap__0073BD20(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0073BD20
uint32_t clFogCube__member_0073E0B0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0073E0B0
uint32_t clTaskBase__vtable_init_00740AA0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00740AA0
uint32_t effect__member_007448F0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x007448F0
uint32_t std_string_copy_00746F10(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00746F10
uint32_t clWaterShowerManager__trigger_scan(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0, uint32_t a4 = 0, uint32_t a5 = 0, uint32_t a6 = 0, uint32_t a7 = 0); // 0x00747760
uint32_t clWaterShowerManager__helper_00747B00(...);  // argument list not established: flattened guest ABI // 0x00747B00
uint32_t clTaskBase__vtable_init_00747E80(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00747E80
uint32_t clRaceStateInitialize__vtable_init_00749870(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00749870
uint32_t clNBGPGNRaceSettingData__vtable_init_00749D90(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00749D90
uint32_t race__member_0074A930(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0074A930
uint32_t clSequenceRace__helper_0074AB00(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0074AB00
uint32_t clSequenceRace__helper_0074AB80(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0074AB80
uint32_t clSequenceRace__helper_0074AC00(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0074AC00
uint32_t clDataDistributeContoller__member_0074AC60(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0074AC60
uint32_t asset_recordranking_02d_01d_02d__0074C320(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0); // 0x0074C320
uint32_t alias_of___security_check_cookie_0074D32D(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0074D32D
uint32_t single_call_security_check_cookie_0074D338(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0074D338
uint32_t mem_copy_0074F210(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x0074F210
uint32_t mem_copy_0074F240(...);  // argument list not established: flattened guest ABI // 0x0074F240
uint32_t race_setting_copy_8byte_table_0075C650(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0075C650
uint32_t d3d10_resource__member_0075C780(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0075C780
uint32_t race_setting_copy_12byte_table_0075C8A0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0075C8A0
uint32_t race_setting_copy_32byte_table_0075C980(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0075C980
uint32_t menu_task_reset(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0075CA60
uint32_t race_setting_record_apply_0075CFF0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0075CFF0
uint32_t msg_18_16_0075E340(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0075E340
uint32_t CHandle__vtable_init_0076A420(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x0076A420
uint32_t alias_of_clRaceStatePreStartDemo__helper_008F16F0_0076A510(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0076A510
uint32_t clCarActDamageSlip__state_check(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0076A540
uint32_t UpdateInfo__member_0076A6F0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0, uint32_t a4 = 0); // 0x0076A6F0
uint32_t clSteerEffect__reset_0076A760(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0076A760
uint32_t asset_carsteereffectparam_bin_0076A800(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0076A800
uint32_t clWaterRipple__vector_grow_0076E4F0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0076E4F0
uint32_t ui_screen_rect_init_007713C0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007713C0
uint32_t race__helper_00773050(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x00773050
uint32_t clBlockSelectScene__helper_007731B0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007731B0
uint32_t msg_select_area_00773430(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00773430
uint32_t clAttractBNPass__helper_007739B0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007739B0
uint32_t counter_slot_assign_00776180(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x00776180
uint32_t param_block_reset_00776440(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00776440
uint32_t param_flags_export_007764F0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x007764F0
uint32_t param_state_export_007765E0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007765E0
uint32_t network__member_0077B0E0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0077B0E0
uint32_t msg_clone_point_avatar_swtex_f_0077B1B0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0077B1B0
uint32_t param_query_enable_007816B0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007816B0
uint32_t msg_area_select_bg_tex_00781B60(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00781B60
uint32_t alias_of_CHandle__vtable_init_004B75D0_007824C0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007824C0
uint32_t msg_tips01_tex_00782500(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00782500
uint32_t param_query_enable_multi_00782B90(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00782B90
uint32_t msg_popup_get_qr_swtex_panel_00783300(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00783300
uint32_t task_subobject_start_once_0078BEC0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0078BEC0
uint32_t helper_clTestModeMenuMonitor_0078BF10(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0078BF10
uint32_t msg_popup_get_qr_swtex_panel_00790F40(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00790F40
uint32_t clMenuAnimationBase__vtable_init_00793330(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00793330
uint32_t msg_popup_get_event_bg_tex_007938F0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0, uint32_t a4 = 0, uint32_t a5 = 0, uint32_t a6 = 0, uint32_t a7 = 0, uint32_t a8 = 0, uint32_t a9 = 0, uint32_t a10 = 0, uint32_t a11 = 0, uint32_t a12 = 0, uint32_t a13 = 0); // 0x007938F0
uint32_t subinterface_param_apply_00794000(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00794000
uint32_t refcount_pair_array_release(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00799550
uint32_t pending_anim_flush_sub_0079A5F0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0079A5F0
uint32_t bad_alloc__vtable_init_0079A7D0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0079A7D0
uint32_t helper_clKartSelectAnimation_007A27E0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007A27E0
uint32_t clSequenceMatching__helper_007A7240(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x007A7240
uint32_t helper_clNameEntryScene_007A9EF0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x007A9EF0
uint32_t helper_clNameEntryAnimation_007AA630(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007AA630
uint32_t msg_popup_atrco_window_swtex01_007AC570(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007AC570
uint32_t clQRReadScene__helper_007AC620(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007AC620
uint32_t clCCSelectScene__update(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007B3A00
uint32_t item_panel_update_007B3A70(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007B3A70
uint32_t notify_state_begin(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007B5690
uint32_t notify_state_end(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007B56C0
uint32_t scene_transition_seconds(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007B65C0
uint32_t boot_record_clear(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007B8240
uint32_t clResultChallengeClearAnimation__tick_007B85B0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007B85B0
uint32_t clAttractBNPass__helper_007B8620(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007B8620
uint32_t asset_eggslotitem_bin_007B88A0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007B88A0
uint32_t helper_clKartSelectScene_007BE7D0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007BE7D0
uint32_t helper_clMemorialPhotoAnimation_007BE800(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007BE800
uint32_t uses_crt_007C00F0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007C00F0
uint32_t audio__member_007C0410(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007C0410
uint32_t msg_invalid_stoi_argument_007C0700(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007C0700
uint32_t clNameEntryAnimation__get_field_0x2_007C2390(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x007C2390
uint32_t clNameEntryAnimation__helper_007C24A0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x007C24A0
uint32_t alias_008C68A1_007C28C0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x007C28C0
uint32_t menu_ui_routine_007C2B10(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007C2B10
uint32_t clEndingRollObjBase__vtable_init_007C36A0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0, uint32_t a4 = 0, uint32_t a5 = 0); // 0x007C36A0
uint32_t std_list_clear_007C41F0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007C41F0
uint32_t msg_loop_image01_tex_007C4A70(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007C4A70
uint32_t CHandle__helper_007C4B80(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007C4B80
uint32_t shape__helper_007D4800(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007D4800
uint32_t menu_draw_helper_007D5970(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007D5970
uint32_t clEventNoticeInGameScene__helper_007E28E0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007E28E0
uint32_t Ref_count__helper_007F16C0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007F16C0
uint32_t clResultChallengeClearAnimation__update(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007FB330
uint32_t clScene__elapsed_frames(...);  // argument list not established: flattened guest ABI // 0x007FB820
uint32_t clTitleScene__helper_007FC0C0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007FC0C0
uint32_t clWholeScene__member_007FC220(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007FC220
uint32_t CHandle__helper_007FC410(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007FC410
uint32_t scene_transition_flag_set(...);  // argument list not established: flattened guest ABI // 0x007FC470
uint32_t msg_popup_atrco_window_swtex_007FFBA0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007FFBA0
uint32_t clContinueScene__helper_007FFFC0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x007FFFC0
uint32_t clContinueScene__helper_00800050(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00800050
uint32_t get_field_0x14_00800150(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00800150
uint32_t get_field_0x18_00800180(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00800180
uint32_t amcus_update_gate_00802B80(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00802B80
uint32_t uses_crt_00802CC0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00802CC0
uint32_t update_check_predicate(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00803280
uint32_t clTestMenuMode__destroy(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00806B50
uint32_t linked_list_set_state_3_00806BD0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00806BD0
uint32_t msg_exit_008075E0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008075E0
uint32_t clTestModeMenuManager__update(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0080777A
uint32_t msg_1_na_mpr0_008083E0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008083E0
uint32_t alias_of_clTestModeMenuEventCheck__vslot2_00A0FEE4_008141D7(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008141D7
uint32_t alias_of_clTestModeMenuEventCheck__vslot2_00A0FEE4_008144E3(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008144E3
uint32_t alias_of_clTestModeMenuEventCheck__vslot2_00A0FEE4_0081457D(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0081457D
uint32_t clTestModeMenuLicense__vtable_init_0081E180(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0081E180
uint32_t vswprintf_c_l_wrapper_0081EA60(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x0081EA60
uint32_t msg_getnetworkparams_failed_2_008264F0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008264F0
uint32_t clTestModeMenuUpDateCheck__member_0082FA54(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0082FA54
uint32_t alias_0082FEE5_0082FD20(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x0082FD20
uint32_t operator_new(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0, uint32_t a4 = 0, uint32_t a5 = 0, uint32_t a6 = 0, uint32_t a7 = 0); // 0x00830CA0
uint32_t operator_delete(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00830D00
uint32_t log_enabled(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00830D10
uint32_t log_printf_va(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0, uint32_t a4 = 0, uint32_t a5 = 0, uint32_t a6 = 0, uint32_t a7 = 0); // 0x00830E90
uint32_t clAppCameraBase__ctor(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x008314E0
uint32_t clGameDemoTask_C19__update(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00831650
uint32_t camera_build_projection_2d(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00831F80
uint32_t clAppCameraManager__update(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008324F0
uint32_t clPlayDemoManager__helper_00832F60(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00832F60
uint32_t helper_time_get_00835500(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00835500
uint32_t helper_time_get_00835550(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00835550
uint32_t num_get__helper_00835760(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00835760
uint32_t draw_quad_4v(...);  // argument list not established: flattened guest ABI // 0x00836510
uint32_t clTexture__vtable_init_00836B40(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00836B40
uint32_t vec3_transform_perspective(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00837BC0
uint32_t vec3_transform_affine(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00837CA0
uint32_t d3dx10_effect_create_from_file(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00838940
uint32_t lazy_singleton_getter(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x0083AFA0
uint32_t window_message_loop_ui_b(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0083FD10
uint32_t dxut_device_removed(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00841970
uint32_t render_set_viewport(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008475A0
uint32_t render_apply_cached_state(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00847640
uint32_t draw_obj_init_from_names(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0, uint32_t a4 = 0, uint32_t a5 = 0); // 0x00847AC0
uint32_t sprite_draw_batch_mode0_00847D70(...);  // argument list not established: flattened guest ABI // 0x00847D70
uint32_t sprite_draw_batch_mode1(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00847DC0
uint32_t sprite_draw_batch_mode2(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00847E10
uint32_t HitPlane__helper_00847E60(...);  // argument list not established: flattened guest ABI // 0x00847E60
uint32_t set_field_0x90_008483A0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008483A0
uint32_t worker_thread_teardown(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008494D0
uint32_t screen_label_append(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x00849910
uint32_t refcounted_resource_release_0084A030(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x0084A030
uint32_t helper_clItemCharaKanban_0084AF40(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x0084AF40
uint32_t mutex__vtable_init_0084BCC0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0084BCC0
uint32_t clQRReadScene__helper_0084BF00(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0084BF00
uint32_t bad_alloc__vtable_init_0084D1B0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x0084D1B0
uint32_t clInputManager__helper_0084E000(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0084E000
uint32_t clInputManager__helper_0084E0D0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0084E0D0
uint32_t clInputManager__enumerate_devices(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0084E210
uint32_t clFileSaveSystem__vtable_init_008504D0(...);  // argument list not established: flattened guest ABI // 0x008504D0
uint32_t thread_handle_release_008534D0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008534D0
uint32_t thread__vtable_init_00853550(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00853550
uint32_t thread__vtable_init_00853610(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00853610
uint32_t thread_priority_init_008536B0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008536B0
uint32_t PlaceHolder__vtable_init_00853730(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00853730
uint32_t helper_SerialControlerWindows_00853AF0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00853AF0
uint32_t alias_of_screen_label_append_00854E70(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0, uint32_t a4 = 0); // 0x00854E70
uint32_t helper_clEventGrd_00859B30(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00859B30
uint32_t mem_copy_0085B1B0(...);  // argument list not established: flattened guest ABI // 0x0085B1B0
uint32_t msg_kp_water_0085E550(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0085E550
uint32_t clSkinMeshTest__member_00864110(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00864110
uint32_t DebuggerWindows__vtable_init_00866DF0(...);  // argument list not established: flattened guest ABI // 0x00866DF0
uint32_t network_log_write(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x00868D60
uint32_t d3d10_resource_loader_a(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008705A0
uint32_t uses_crt_00873900(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00873900
uint32_t clCarActItemKiller__hit_test(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008745D0
uint32_t msg_fff_00874A60(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00874A60
uint32_t clXnContBase__helper_00876A40(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00876A40
uint32_t clXnContBase__filter_speed_cap(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00877000
uint32_t clXnContBase__filter_rpm(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00877140
uint32_t clAbnmlRabbitEar__member_00878F21(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00878F21
uint32_t clTaskBase__member_00878FB0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00878FB0
uint32_t car_render_prepare(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00879650
uint32_t car_suspension_visual_update(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00879A20
uint32_t sprite_anime_drawer_release(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x00884F90
uint32_t clFrameRival__sync_animation(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00885AD0
uint32_t pool_commit_range(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x00885CC0
uint32_t crt_helper_008881C0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008881C0
uint32_t object_member_release_00888280(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00888280
uint32_t sprite_flush_instanced(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0, uint32_t a4 = 0); // 0x008885D0
uint32_t clEventLayerSwitch__helper_0088DD80(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0088DD80
uint32_t stl_map_erase_00890480(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00890480
uint32_t std_map_get_or_insert(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00891070
uint32_t msg_map_set_t_too_long_008919C0(...);  // argument list not established: flattened guest ABI // 0x008919C0
uint32_t DefaultValueAllocator__vtable_init_00892CF0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00892CF0
uint32_t DefaultValueAllocator__vtable_init_00892D80(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00892D80
uint32_t DefaultValueAllocator__vtable_init_00893050(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00893050
uint32_t DefaultValueAllocator__vtable_init_00893280(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00893280
uint32_t runtime_error__vtable_init_008933A0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008933A0
uint32_t runtime_error__vtable_init_00893470(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00893470
uint32_t runtime_error__vtable_init_00893580(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00893580
uint32_t playdata_json_build(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x008938B0
uint32_t clPlayData__bookkeep_access(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00893CE0
uint32_t bad_alloc__vtable_init_00894472(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00894472
uint32_t DefaultValueAllocator__vtable_init_00894560(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00894560
uint32_t stl_map_insert_00894930(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0, uint32_t a4 = 0); // 0x00894930
uint32_t msg_null_008956B0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008956B0
uint32_t json_string_builder(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x00895A80
uint32_t msg_alse_00896360(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x00896360
uint32_t msg_missing_or_object_member_n_00896CFA(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00896CFA
uint32_t single_call_security_check_cookie_00896D81(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00896D81
uint32_t single_call_security_check_cookie_00896D83(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00896D83
uint32_t single_call_008979FB_008979F9(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008979F9
uint32_t msg_empty_escape_sequence_in_s_00897B21(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00897B21
uint32_t tail_008979FB_00897B73(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00897B73
uint32_t msg_bad_escape_sequence_in_str_00897B7A(uint32_t self_ = 0, uint32_t a0 = 0); // 0x00897B7A
uint32_t msg_additional_six_characters__00897C50(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x00897C50
uint32_t bad_alloc__vtable_init_00898050(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x00898050
uint32_t fpu_leaf_00899840(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x00899840
uint32_t fpu_leaf_0089CE70(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0089CE70
uint32_t RenderTexture__helper_0089CF20(uint32_t self_ = 0, uint32_t a0 = 0); // 0x0089CF20
uint32_t Model__helper_0089E320(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x0089E320
uint32_t render_target__init(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008A4180
uint32_t draw_primitive_count_008A8340(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x008A8340
uint32_t vector_length_error_direct(...);  // argument list not established: flattened guest ABI // 0x008A8DD0
uint32_t Bm3RequestResource__helper_008AAA70(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008AAA70
uint32_t jvs_worker_stop(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008AB910
uint32_t network__member_008ABA00(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008ABA00
uint32_t network__member_008ABF40(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008ABF40
uint32_t length_error__vtable_init_008B2BC6(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008B2BC6
uint32_t overflow_error__vtable_init_008B2C60(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008B2C60
uint32_t table_AAA538_set(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008B2F71
uint32_t table_AAA538_lookup(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008B2F99
uint32_t global_get_AAA5A0_008B307F(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008B307F
uint32_t std_init_008B31C5(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x008B31C5
uint32_t tail_008C6F54_008B35A5(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008B35A5
uint32_t helper_numpunct_008B6018(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008B6018
uint32_t helper__Mpunct_008B603A(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008B603A
uint32_t helper_time_get_008B6064(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008B6064
uint32_t bad_alloc__vtable_init_008B67D5(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x008B67D5
uint32_t std_sputc_008B696F(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008B696F
uint32_t money_get__tidy_008B6CC8(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x008B6CC8
uint32_t std_istreambuf_iterator_equal(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008B6EC6
uint32_t std_positive_sign_008B8B10(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008B8B10
uint32_t std_getfmt_008B8B29(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0, uint32_t a4 = 0, uint32_t a5 = 0, uint32_t a6 = 0, uint32_t a7 = 0); // 0x008B8B29
uint32_t helper_time_get_008B8C5F(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0); // 0x008B8C5F
uint32_t std_getfmt_008B8E33(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0, uint32_t a4 = 0, uint32_t a5 = 0, uint32_t a6 = 0, uint32_t a7 = 0); // 0x008B8E33
uint32_t std_grouping_008B8F69(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008B8F69
uint32_t std_curr_symbol_008B8F82(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008B8F82
uint32_t std_negative_sign_008B8F9B(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x008B8F9B
uint32_t money_get__member_008BFECA(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008BFECA
uint32_t money_get__member_008C0411(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008C0411
uint32_t money_get__member_008C292E(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008C292E
uint32_t money_get__member_008C2E75(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008C2E75
uint32_t tail_008C5736_008C524A(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008C524A
uint32_t security_check_cookie(...);  // argument list not established: flattened guest ABI // 0x008C68A1
uint32_t ArrayConstruct(...);  // argument list not established: flattened guest ABI // 0x008C6920
uint32_t ArrayUnwind(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0); // 0x008C69E3
uint32_t atexit(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008C6AED
uint32_t throw_exception_thunk(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x008C6E44
uint32_t thunk_memcpy_008C6E50(...);  // argument list not established: flattened guest ABI // 0x008C6E50
uint32_t crt_eh_prolog3_catch_008C6E8F(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008C6E8F
uint32_t security_failure_stub(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008C6EFB
uint32_t security_check_cookie_report(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008C6F0F
uint32_t memset(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0, uint32_t a4 = 0, uint32_t a5 = 0, uint32_t a6 = 0); // 0x008C6F7E
uint32_t audio_mixer_output_fill_008C8160(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008C8160
uint32_t audio_effect_process_008C9130(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x008C9130
uint32_t network_record_clear(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008C9E60
uint32_t idct_8x8_q11_008CC680(...);  // argument list not established: flattened guest ABI // 0x008CC680
uint32_t network__member_008CC860(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0); // 0x008CC860
uint32_t clNBGPGNAppInfo__member_008D16C0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008D16C0
uint32_t network__member_008D2710(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x008D2710
uint32_t adpcm_decode_block_008D31B0(...);  // argument list not established: flattened guest ABI // 0x008D31B0
uint32_t network__member_008D3320(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0); // 0x008D3320
uint32_t network__member_008D3CA0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0, uint32_t a4 = 0); // 0x008D3CA0
uint32_t boot__helper_008D5D90(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008D5D90
uint32_t intrusive_list_splice_008D6150(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008D6150
uint32_t audio__helper_008D6F70(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008D6F70
uint32_t nus3_sound_command_vlkt_008D76B0(...);  // argument list not established: flattened guest ABI // 0x008D76B0
uint32_t nus3_sound_command_vlkt_008D7740(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008D7740
uint32_t vec3_angle_between_008D8360(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008D8360
uint32_t clNBGPGNAppInfo__member_008D8660(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008D8660
uint32_t audio__helper_008D95E0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008D95E0
uint32_t audio__helper_008D9600(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008D9600
uint32_t bnfa_thread_init_008D9C30(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008D9C30
uint32_t audio__helper_008DAA20(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008DAA20
uint32_t sound_ducking_desc_decode_008DB210(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008DB210
uint32_t sound_group_desc_decode_008DBE60(...);  // argument list not established: flattened guest ABI // 0x008DBE60
uint32_t Font__helper_008DEF30(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008DEF30
uint32_t effect__update(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008DF470
uint32_t msg_null_008E0930(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008E0930
uint32_t msg_masterbus_008E1350(...);  // argument list not established: flattened guest ABI // 0x008E1350
uint32_t msg_null_008E49D0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008E49D0
uint32_t nusound_register_host_callbacks_008E7B00(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x008E7B00
uint32_t msg_null_008E8B30(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008E8B30
uint32_t msg_null_008E9690(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008E9690
uint32_t network__member_008EA110(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008EA110
uint32_t msg_null_008EC060(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008EC060
uint32_t audio_registry_insert_008ECD90(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008ECD90
uint32_t helper_clTestModeMenuSound_008ECDF0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008ECDF0
uint32_t audio_registry_find_008ECEA0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008ECEA0
uint32_t get_field_0x14_008ECF00(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x008ECF00
uint32_t audio_object_find_by_id_008ED310(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008ED310
uint32_t helper_Font_008ED470(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008ED470
uint32_t global_hook_dispatch(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0); // 0x008ED5A0
uint32_t msg_null_008ED600(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008ED600
uint32_t Font__helper_008ED710(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008ED710
uint32_t Font__helper_008ED980(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008ED980
uint32_t Font__helper_008EDA50(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x008EDA50
uint32_t clGameDemoTask_C02__helper_008EE030(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0); // 0x008EE030
uint32_t msg_masterbus_008EEB20(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x008EEB20
uint32_t Font__vslot26_00A14C94(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x008EF580
uint32_t clCarSoundManager__update(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008EFBE0
uint32_t audio_stream_object_init_008F0140(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008F0140
uint32_t nus3_sound_command_volu_008F0CD0(uint32_t self_ = 0, uint32_t a0 = 0, uint32_t a1 = 0); // 0x008F0CD0
uint32_t nus3_sound_object__update(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008F0EE0
uint32_t ftol2(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008F1A20
uint32_t ftol2_x87_path(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008F1A56
uint32_t crt_allshl_008F1B90(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008F1B90
uint32_t thunk_cilog10_008F1BD0(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008F1BD0
uint32_t thunk_ciacos_008F1BD6(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008F1BD6
uint32_t thunk_ciexp_008F1BE8(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008F1BE8
uint32_t thunk_cicos_008F1C00(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008F1C00
uint32_t thunk_cisqrt_008F1C06(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008F1C06
uint32_t thunk_cipow_008F1C0C(uint32_t self_ = 0, uint32_t a0 = 0); // 0x008F1C0C
}
#include "mkdx/glue/model.h"
namespace mkdx {
    namespace glue {
uint32_t fpop(...); // imported guest function
uint32_t fpu_set_cw(...); // imported guest function
uint32_t fpush(...); // imported guest function
float *fst(...); // x87 stack store helper (callee returns a pointer to the stored value)
uint32_t guest_memcpy(...); // imported guest function
uint32_t sub_004013E0(...); // 0x004013E0
uint32_t sub_00401460(...); // 0x00401460
uint32_t sub_00401F80(...); // 0x00401F80
uint32_t sub_00402280(...); // 0x00402280
uint32_t sub_00402CD0(...); // 0x00402CD0
uint32_t sub_00402DE0(...); // 0x00402DE0
uint32_t sub_004032E0(...); // 0x004032E0
uint32_t sub_00403860(...); // 0x00403860
uint32_t sub_00404690(...); // 0x00404690
uint32_t sub_00404710(...); // 0x00404710
uint32_t sub_004047D0(...); // 0x004047D0
uint32_t sub_00404BA0(...); // 0x00404BA0
uint32_t sub_00404CA0(...); // 0x00404CA0
uint32_t sub_00405160(...); // 0x00405160
uint32_t sub_0040F4E0(...); // 0x0040F4E0
uint32_t sub_0040F510(...); // 0x0040F510
uint32_t sub_0040F960(...); // 0x0040F960
uint32_t sub_0040F9C0(...); // 0x0040F9C0
uint32_t sub_0040FA40(...); // 0x0040FA40
uint32_t sub_0040FAD0(...); // 0x0040FAD0
uint32_t sub_0040FBB0(...); // 0x0040FBB0
uint32_t sub_004100B0(...); // 0x004100B0
uint32_t sub_00410120(...); // 0x00410120
uint32_t sub_00410140(...); // 0x00410140
uint32_t sub_00410280(...); // 0x00410280
uint32_t sub_004122B0(...); // 0x004122B0
uint32_t sub_00412300(...); // 0x00412300
uint32_t sub_00412AB0(...); // 0x00412AB0
uint32_t sub_00414FA0(...); // 0x00414FA0
uint32_t sub_004188E0(...); // 0x004188E0
uint32_t sub_00418CD0(...); // 0x00418CD0
uint32_t sub_0041F220(...); // 0x0041F220
uint32_t sub_00428320(...); // 0x00428320
uint32_t sub_004291B0(...); // 0x004291B0
uint32_t sub_004295A0(...); // 0x004295A0
uint32_t sub_00429990(...); // 0x00429990
uint32_t sub_00429A60(...); // 0x00429A60
uint32_t sub_00429D30(...); // 0x00429D30
uint32_t sub_0042A240(...); // 0x0042A240
uint32_t sub_0042FA00(...); // 0x0042FA00
uint32_t sub_0042FAB0(...); // 0x0042FAB0
uint32_t sub_00430150(...); // 0x00430150
uint32_t sub_004315A0(...); // 0x004315A0
uint32_t sub_00431990(...); // 0x00431990
uint32_t sub_00433D20(...); // 0x00433D20
uint32_t sub_00433D40(...); // 0x00433D40
uint32_t sub_00433E10(...); // 0x00433E10
uint32_t sub_00434440(...); // 0x00434440
uint32_t sub_00460100(...); // 0x00460100
uint32_t sub_004601E0(...); // 0x004601E0
uint32_t sub_0046A470(...); // 0x0046A470
uint32_t sub_0046C070(...); // 0x0046C070
uint32_t sub_0046EDA0(...); // 0x0046EDA0
uint32_t sub_0046F630(...); // 0x0046F630
uint32_t sub_0047B0C0(...); // 0x0047B0C0
uint32_t sub_0047BCE0(...); // 0x0047BCE0
uint32_t sub_00485F10(...); // 0x00485F10
uint32_t sub_004B6540(...); // 0x004B6540
uint32_t sub_004B6600(...); // 0x004B6600
uint32_t sub_004B75D0(...); // 0x004B75D0
uint32_t sub_004B7D00(...); // 0x004B7D00
uint32_t sub_004B7D70(...); // 0x004B7D70
uint32_t sub_004B86A0(...); // 0x004B86A0
uint32_t sub_004B8C30(...); // 0x004B8C30
uint32_t sub_004B9DF0(...); // 0x004B9DF0
uint32_t sub_004BA630(...); // 0x004BA630
uint32_t sub_004BA750(...); // 0x004BA750
uint32_t sub_004BDB60(...); // 0x004BDB60
uint32_t sub_004BE280(...); // 0x004BE280
uint32_t sub_004C1920(...); // 0x004C1920
uint32_t sub_004C1AE0(...); // 0x004C1AE0
uint32_t sub_005E3880(...); // 0x005E3880
uint32_t sub_005E3940(...); // 0x005E3940
uint32_t sub_005E3A80(...); // 0x005E3A80
uint32_t sub_005E3AE0(...); // 0x005E3AE0
uint32_t sub_005E3D40(...); // 0x005E3D40
uint32_t sub_005E3E10(...); // 0x005E3E10
uint32_t sub_005E3E60(...); // 0x005E3E60
uint32_t sub_005E3EB0(...); // 0x005E3EB0
uint32_t sub_005E5900(...); // 0x005E5900
uint32_t sub_005E5AB0(...); // 0x005E5AB0
uint32_t sub_005E5B70(...); // 0x005E5B70
uint32_t sub_005E5CB0(...); // 0x005E5CB0
uint32_t sub_005F4BA0(...); // 0x005F4BA0
uint32_t sub_005F4C20(...); // 0x005F4C20
uint32_t sub_005F54B0(...); // 0x005F54B0
uint32_t sub_005F6220(...); // 0x005F6220
uint32_t sub_005F6270(...); // 0x005F6270
uint32_t sub_005F62C0(...); // 0x005F62C0
uint32_t sub_005F6340(...); // 0x005F6340
uint32_t sub_006006D0(...); // imported guest function
uint32_t sub_00604B50(...); // 0x00604B50
uint32_t sub_006064B0(...); // 0x006064B0
uint32_t sub_006068A0(...); // 0x006068A0
uint32_t sub_00606C50(...); // 0x00606C50
uint32_t sub_00607600(...); // 0x00607600
uint32_t sub_00607A30(...); // 0x00607A30
uint32_t sub_00608F50(...); // 0x00608F50
uint32_t sub_00609050(...); // imported guest function
uint32_t sub_00609130(...); // 0x00609130
uint32_t sub_006092E0(...); // imported guest function
uint32_t sub_00609340(...); // imported guest function
uint32_t sub_006096E0(...); // imported guest function
uint32_t sub_00609730(...); // imported guest function
uint32_t sub_0060D900(...); // 0x0060D900
uint32_t sub_0060D960(...); // 0x0060D960
uint32_t sub_0060D9F0(...); // 0x0060D9F0
uint32_t sub_0060DA30(...); // 0x0060DA30
uint32_t sub_00617C60(...); // 0x00617C60
uint32_t sub_0061B630(...); // 0x0061B630
uint32_t sub_0061BFD0(...); // 0x0061BFD0
uint32_t sub_0061C390(...); // 0x0061C390
uint32_t sub_0061CE60(...); // 0x0061CE60
uint32_t sub_0061EE60(...); // 0x0061EE60
uint32_t sub_0061F5E0(...); // 0x0061F5E0
uint32_t sub_0061F6F0(...); // 0x0061F6F0
uint32_t sub_0061F7C0(...); // 0x0061F7C0
uint32_t sub_00625990(...); // 0x00625990
uint32_t sub_00626E80(...); // 0x00626E80
uint32_t sub_00627090(...); // 0x00627090
uint32_t sub_006277D0(...); // 0x006277D0
uint32_t sub_00627820(...); // 0x00627820
uint32_t sub_006280D0(...); // imported guest function
uint32_t sub_006383A0(...); // 0x006383A0
uint32_t sub_0063BA80(...); // 0x0063BA80
uint32_t sub_006416E0(...); // 0x006416E0
uint32_t sub_00641850(...); // imported guest function
uint32_t sub_00641D90(...); // imported guest function
uint32_t sub_00641FD0(...); // 0x00641FD0
uint32_t sub_00642CF0(...); // 0x00642CF0
uint32_t sub_00642DD0(...); // 0x00642DD0
uint32_t sub_006441D0(...); // 0x006441D0
uint32_t sub_00644620(...); // imported guest function
uint32_t sub_00645FB0(...); // imported guest function
uint32_t sub_006465E0(...); // 0x006465E0
uint32_t sub_00646890(...); // imported guest function
uint32_t sub_00646A90(...); // imported guest function
uint32_t sub_0064B2E0(...); // 0x0064B2E0
uint32_t sub_00657390(...); // 0x00657390
uint32_t sub_00657A70(...); // imported guest function
uint32_t sub_00658EB0(...); // 0x00658EB0
uint32_t sub_0065E8F0(...); // 0x0065E8F0
uint32_t sub_00668DA0(...); // imported guest function
uint32_t sub_00669500(...); // 0x00669500
uint32_t sub_006696F0(...); // 0x006696F0
uint32_t sub_00669830(...); // 0x00669830
uint32_t sub_0066ECE0(...); // imported guest function
uint32_t sub_0066ED70(...); // 0x0066ED70
uint32_t sub_00676D10(...); // 0x00676D10
uint32_t sub_006770B0(...); // 0x006770B0
uint32_t sub_00677380(...); // imported guest function
uint32_t sub_00678060(...); // 0x00678060
uint32_t sub_0067B890(...); // 0x0067B890
uint32_t sub_0067E0F0(...); // imported guest function
uint32_t sub_00680740(...); // imported guest function
uint32_t sub_006807C0(...); // imported guest function
uint32_t sub_00680AA0(...); // 0x00680AA0
uint32_t sub_00684AC0(...); // 0x00684AC0
uint32_t sub_00689DB0(...); // 0x00689DB0
uint32_t sub_0068D0A0(...); // 0x0068D0A0
uint32_t sub_0068D240(...); // 0x0068D240
uint32_t sub_0068D2A0(...); // 0x0068D2A0
uint32_t sub_0068D410(...); // 0x0068D410
uint32_t sub_0068D510(...); // 0x0068D510
uint32_t sub_0068DDF0(...); // 0x0068DDF0
uint32_t sub_0068E800(...); // imported guest function
uint32_t sub_0068F670(...); // 0x0068F670
uint32_t sub_0068FE90(...); // imported guest function
uint32_t sub_00690080(...); // 0x00690080
uint32_t sub_00690620(...); // 0x00690620
uint32_t sub_00690760(...); // 0x00690760
uint32_t sub_00690910(...); // 0x00690910
uint32_t sub_00690940(...); // imported guest function
uint32_t sub_00690B40(...); // 0x00690B40
uint32_t sub_006978D0(...); // 0x006978D0
uint32_t sub_00697950(...); // 0x00697950
uint32_t sub_0069E570(...); // 0x0069E570
uint32_t sub_0069E690(...); // imported guest function
uint32_t sub_0069E750(...); // 0x0069E750
uint32_t sub_006A0860(...); // 0x006A0860
uint32_t sub_006A0B90(...); // 0x006A0B90
uint32_t sub_006A2730(...); // 0x006A2730
uint32_t sub_006B50B0(...); // 0x006B50B0
uint32_t sub_006BDFE0(...); // 0x006BDFE0
uint32_t sub_006CAF80(...); // 0x006CAF80
uint32_t sub_006CE390(...); // 0x006CE390
uint32_t sub_006CECD0(...); // 0x006CECD0
uint32_t sub_006E5900(...); // 0x006E5900
uint32_t sub_006F77E0(...); // imported guest function
uint32_t sub_006F7BB0(...); // imported guest function
uint32_t sub_006F8210(...); // 0x006F8210
uint32_t sub_006F82A0(...); // 0x006F82A0
uint32_t sub_006F8390(...); // 0x006F8390
uint32_t sub_006F8F80(...); // 0x006F8F80
uint32_t sub_006F9D30(...); // imported guest function
uint32_t sub_006FBA40(...); // imported guest function
uint32_t sub_006FBD10(...); // imported guest function
uint32_t sub_006FBD60(...); // 0x006FBD60
uint32_t sub_006FBE10(...); // imported guest function
uint32_t sub_006FBFE0(...); // imported guest function
uint32_t sub_006FC100(...); // 0x006FC100
uint32_t sub_006FC740(...); // imported guest function
uint32_t sub_00716DF0(...); // 0x00716DF0
uint32_t sub_00716FE0(...); // 0x00716FE0
uint32_t sub_00717650(...); // 0x00717650
uint32_t sub_00717AD0(...); // 0x00717AD0
uint32_t sub_007180D0(...); // imported guest function
uint32_t sub_007181F0(...); // 0x007181F0
uint32_t sub_00718B00(...); // imported guest function
uint32_t sub_00718C40(...); // 0x00718C40
uint32_t sub_00719280(...); // 0x00719280
uint32_t sub_00719420(...); // 0x00719420
uint32_t sub_0071D340(...); // 0x0071D340
uint32_t sub_0071D560(...); // 0x0071D560
uint32_t sub_0071D700(...); // imported guest function
uint32_t sub_0071D870(...); // 0x0071D870
uint32_t sub_007254B0(...); // 0x007254B0
uint32_t sub_0072E390(...); // 0x0072E390
uint32_t sub_0072E4E0(...); // 0x0072E4E0
uint32_t sub_0072E5E0(...); // 0x0072E5E0
uint32_t sub_0072EBA0(...); // 0x0072EBA0
uint32_t sub_0072EC90(...); // 0x0072EC90
uint32_t sub_00739370(...); // 0x00739370
uint32_t sub_007395D0(...); // 0x007395D0
uint32_t sub_00739920(...); // imported guest function
uint32_t sub_007399E0(...); // imported guest function
uint32_t sub_00739D50(...); // 0x00739D50
uint32_t sub_00739D70(...); // 0x00739D70
uint32_t sub_0073A1C0(...); // 0x0073A1C0
uint32_t sub_0073A480(...); // 0x0073A480
uint32_t sub_0073A5D0(...); // imported guest function
uint32_t sub_0073A940(...); // imported guest function
uint32_t sub_0073AE70(...); // imported guest function
uint32_t sub_0073E0B0(...); // imported guest function
uint32_t sub_0073E120(...); // imported guest function
uint32_t sub_0073FCF0(...); // imported guest function
uint32_t sub_00744660(...); // 0x00744660
uint32_t sub_00744D30(...); // 0x00744D30
uint32_t sub_00744F00(...); // imported guest function
uint32_t sub_00745070(...); // 0x00745070
uint32_t sub_00745E30(...); // 0x00745E30
uint32_t sub_00746A40(...); // 0x00746A40
uint32_t sub_00746EA0(...); // 0x00746EA0
uint32_t sub_0074AD60(...); // imported guest function
uint32_t sub_0074D110(...); // 0x0074D110
uint32_t sub_0074D35E(...); // 0x0074D35E
uint32_t sub_0074D3B2(...); // 0x0074D3B2
uint32_t sub_0074F790(...); // 0x0074F790
uint32_t sub_0075F540(...); // 0x0075F540
uint32_t sub_0076A420(...); // 0x0076A420
uint32_t sub_0076A540(...); // 0x0076A540
uint32_t sub_0076AA20(...); // 0x0076AA20
uint32_t sub_0076B8B0(...); // 0x0076B8B0
uint32_t sub_0076BB50(...); // 0x0076BB50
uint32_t sub_0076D830(...); // imported guest function
uint32_t sub_0076D8B0(...); // imported guest function
uint32_t sub_0076E4F0(...); // imported guest function
uint32_t sub_00771E70(...); // 0x00771E70
uint32_t sub_007737A0(...); // 0x007737A0
uint32_t sub_00773940(...); // 0x00773940
uint32_t sub_0077FA70(...); // 0x0077FA70
uint32_t sub_0077FAF0(...); // imported guest function
uint32_t sub_00791480(...); // 0x00791480
uint32_t sub_00791D00(...); // 0x00791D00
uint32_t sub_007921B0(...); // 0x007921B0
uint32_t sub_00792B00(...); // 0x00792B00
uint32_t sub_00794080(...); // 0x00794080
uint32_t sub_00795690(...); // 0x00795690
uint32_t sub_00796380(...); // 0x00796380
uint32_t sub_00796BE0(...); // 0x00796BE0
uint32_t sub_00798B50(...); // 0x00798B50
uint32_t sub_0079A5F0(...); // imported guest function
uint32_t sub_007B5690(...); // imported guest function
uint32_t sub_007B56C0(...); // imported guest function
uint32_t sub_007B8700(...); // 0x007B8700
uint32_t sub_007BCA40(...); // imported guest function
uint32_t sub_007BD000(...); // 0x007BD000
uint32_t sub_007BD0A0(...); // 0x007BD0A0
uint32_t sub_007BEAB0(...); // imported guest function
uint32_t sub_007C3BA0(...); // 0x007C3BA0
uint32_t sub_007C41F0(...); // 0x007C41F0
uint32_t sub_007C4BF0(...); // imported guest function
uint32_t sub_007C7B10(...); // imported guest function
uint32_t sub_007C8B10(...); // 0x007C8B10
uint32_t sub_007C9360(...); // 0x007C9360
uint32_t sub_007CCE60(...); // 0x007CCE60
uint32_t sub_007D2BC0(...); // imported guest function
uint32_t sub_007D3300(...); // 0x007D3300
uint32_t sub_007D49A0(...); // imported guest function
uint32_t sub_007D4D00(...); // imported guest function
uint32_t sub_007FB6C0(...); // 0x007FB6C0
uint32_t sub_007FB820(...); // 0x007FB820
uint32_t sub_007FC190(...); // 0x007FC190
uint32_t sub_007FC1D0(...); // 0x007FC1D0
uint32_t sub_007FC3E0(...); // 0x007FC3E0
uint32_t sub_00800130(...); // imported guest function
uint32_t sub_008001B0(...); // 0x008001B0
uint32_t sub_00801130(...); // 0x00801130
uint32_t sub_008014D0(...); // 0x008014D0
uint32_t sub_00802B80(...); // imported guest function
uint32_t sub_00802C60(...); // 0x00802C60
uint32_t sub_008033D0(...); // 0x008033D0
uint32_t sub_00803760(...); // 0x00803760
uint32_t sub_00804760(...); // 0x00804760
uint32_t sub_00804EA0(...); // 0x00804EA0
uint32_t sub_00806010(...); // 0x00806010
uint32_t sub_00830CA0(...); // 0x00830CA0
uint32_t sub_00830D00(...); // 0x00830D00
uint32_t sub_00830D10(...); // 0x00830D10
uint32_t sub_00830E90(...); // 0x00830E90
uint32_t sub_008314E0(...); // 0x008314E0
uint32_t sub_00831650(...); // 0x00831650
uint32_t sub_00831F80(...); // 0x00831F80
uint32_t sub_008324F0(...); // 0x008324F0
uint32_t sub_00832FB0(...); // 0x00832FB0
uint32_t sub_00833030(...); // imported guest function
uint32_t sub_00833670(...); // 0x00833670
uint32_t sub_008336F0(...); // 0x008336F0
uint32_t sub_00833920(...); // 0x00833920
uint32_t sub_008342B0(...); // imported guest function
uint32_t sub_00834440(...); // 0x00834440
uint32_t sub_00834B1A(...); // 0x00834B1A
uint32_t sub_00834B1D(...); // 0x00834B1D
uint32_t sub_00834E00(...); // 0x00834E00
uint32_t sub_00834FB0(...); // imported guest function
uint32_t sub_008359A0(...); // imported guest function
uint32_t sub_00836AD0(...); // 0x00836AD0
uint32_t sub_00836B40(...); // 0x00836B40
uint32_t sub_00836CD0(...); // 0x00836CD0
uint32_t sub_00837340(...); // 0x00837340
uint32_t sub_00837920(...); // imported guest function
uint32_t sub_008379F0(...); // 0x008379F0
uint32_t sub_00837A60(...); // 0x00837A60
uint32_t sub_00837AF0(...); // 0x00837AF0
uint32_t sub_00837BC0(...); // 0x00837BC0
uint32_t sub_00837CA0(...); // 0x00837CA0
uint32_t sub_00837FE0(...); // 0x00837FE0
uint32_t sub_00838050(...); // 0x00838050
uint32_t sub_008380C0(...); // 0x008380C0
uint32_t sub_00838180(...); // 0x00838180
uint32_t sub_00838240(...); // 0x00838240
uint32_t sub_008386E0(...); // 0x008386E0
uint32_t sub_00838840(...); // 0x00838840
uint32_t sub_0083AFA0(...); // 0x0083AFA0
uint32_t sub_0083BA30(...); // 0x0083BA30
uint32_t sub_0083C9D0(...); // 0x0083C9D0
uint32_t sub_0083ECF0(...); // 0x0083ECF0
uint32_t sub_00847640(...); // 0x00847640
uint32_t sub_00847AC0(...); // 0x00847AC0
uint32_t sub_00847CA0(...); // 0x00847CA0
uint32_t sub_00847D70(...); // 0x00847D70
uint32_t sub_00847E10(...); // 0x00847E10
uint32_t sub_00848400(...); // 0x00848400
uint32_t sub_008494D0(...); // 0x008494D0
uint32_t sub_008495F0(...); // 0x008495F0
uint32_t sub_00849AB0(...); // 0x00849AB0
uint32_t sub_00849C90(...); // 0x00849C90
uint32_t sub_00849CB0(...); // 0x00849CB0
uint32_t sub_0084A6D0(...); // 0x0084A6D0
uint32_t sub_0084A730(...); // 0x0084A730
uint32_t sub_0084A760(...); // 0x0084A760
uint32_t sub_0084B160(...); // 0x0084B160
uint32_t sub_0084B3A0(...); // 0x0084B3A0
uint32_t sub_0084B5E0(...); // 0x0084B5E0
uint32_t sub_0084C070(...); // 0x0084C070
uint32_t sub_0084D1B0(...); // 0x0084D1B0
uint32_t sub_00850560(...); // 0x00850560
uint32_t sub_008533E0(...); // 0x008533E0
uint32_t sub_008534D0(...); // 0x008534D0
uint32_t sub_00854600(...); // imported guest function
uint32_t sub_00854FB0(...); // 0x00854FB0
uint32_t sub_00855380(...); // 0x00855380
uint32_t sub_00856EE0(...); // 0x00856EE0
uint32_t sub_00857340(...); // 0x00857340
uint32_t sub_00859200(...); // 0x00859200
uint32_t sub_0085A660(...); // 0x0085A660
uint32_t sub_00860B70(...); // imported guest function
uint32_t sub_00862210(...); // imported guest function
uint32_t sub_00862700(...); // 0x00862700
uint32_t sub_00868D60(...); // 0x00868D60
uint32_t sub_00868E10(...); // 0x00868E10
uint32_t sub_00868EC0(...); // 0x00868EC0
uint32_t sub_00869D90(...); // 0x00869D90
uint32_t sub_0086CA90(...); // 0x0086CA90
uint32_t sub_0086CAE0(...); // 0x0086CAE0
uint32_t sub_0086CB70(...); // 0x0086CB70
uint32_t sub_0086F8A0(...); // 0x0086F8A0
uint32_t sub_008705A0(...); // 0x008705A0
uint32_t sub_008736B0(...); // imported guest function
uint32_t sub_00874130(...); // 0x00874130
uint32_t sub_00874160(...); // 0x00874160
uint32_t sub_008745D0(...); // 0x008745D0
uint32_t sub_00879CB0(...); // 0x00879CB0
uint32_t sub_00879CE0(...); // 0x00879CE0
uint32_t sub_0087E2D0(...); // 0x0087E2D0
uint32_t sub_0087F430(...); // 0x0087F430
uint32_t sub_008834F0(...); // 0x008834F0
uint32_t sub_008838D0(...); // 0x008838D0
uint32_t sub_00884670(...); // 0x00884670
uint32_t sub_00884F90(...); // 0x00884F90
uint32_t sub_00885AD0(...); // 0x00885AD0
uint32_t sub_00886270(...); // 0x00886270
uint32_t sub_00886910(...); // 0x00886910
uint32_t sub_008869C0(...); // 0x008869C0
uint32_t sub_00886CD0(...); // 0x00886CD0
uint32_t sub_00886DE0(...); // 0x00886DE0
uint32_t sub_00887070(...); // 0x00887070
uint32_t sub_00887110(...); // 0x00887110
uint32_t sub_00887EB0(...); // 0x00887EB0
uint32_t sub_0088A0A0(...); // 0x0088A0A0
uint32_t sub_0088BC70(...); // 0x0088BC70
uint32_t sub_0088BE60(...); // 0x0088BE60
uint32_t sub_0088D2B0(...); // 0x0088D2B0
uint32_t sub_0088D3A0(...); // 0x0088D3A0
uint32_t sub_0088D840(...); // 0x0088D840
uint32_t sub_0088D8A0(...); // 0x0088D8A0
uint32_t sub_0088DCF0(...); // 0x0088DCF0
uint32_t sub_0088DE70(...); // 0x0088DE70
uint32_t sub_0088FE50(...); // 0x0088FE50
uint32_t sub_008905C0(...); // 0x008905C0
uint32_t sub_00891070(...); // 0x00891070
uint32_t sub_00891470(...); // 0x00891470
uint32_t sub_00892E40(...); // 0x00892E40
uint32_t sub_00892EB0(...); // 0x00892EB0
uint32_t sub_00892F00(...); // 0x00892F00
uint32_t sub_008930B0(...); // 0x008930B0
uint32_t sub_00893120(...); // 0x00893120
uint32_t sub_00893280(...); // 0x00893280
uint32_t sub_00893320(...); // 0x00893320
uint32_t sub_00893A30(...); // 0x00893A30
uint32_t sub_00893AD0(...); // 0x00893AD0
uint32_t sub_00893FD0(...); // 0x00893FD0
uint32_t sub_00894650(...); // 0x00894650
uint32_t sub_008949F0(...); // 0x008949F0
uint32_t sub_00894B20(...); // 0x00894B20
uint32_t sub_00895A60(...); // 0x00895A60
uint32_t sub_00896680(...); // 0x00896680
uint32_t sub_00896790(...); // imported guest function
uint32_t sub_008967E0(...); // imported guest function
uint32_t sub_00897980(...); // 0x00897980
uint32_t sub_008987D0(...); // 0x008987D0
uint32_t sub_0089A230(...); // imported guest function
uint32_t sub_0089A260(...); // 0x0089A260
uint32_t sub_0089FBA0(...); // 0x0089FBA0
uint32_t sub_0089FE70(...); // 0x0089FE70
uint32_t sub_0089FEA0(...); // 0x0089FEA0
uint32_t sub_008A00A0(...); // 0x008A00A0
uint32_t sub_008A0660(...); // 0x008A0660
uint32_t sub_008A0730(...); // 0x008A0730
uint32_t sub_008A0980(...); // 0x008A0980
uint32_t sub_008A0BD0(...); // 0x008A0BD0
uint32_t sub_008A0E20(...); // 0x008A0E20
uint32_t sub_008A0EF0(...); // 0x008A0EF0
uint32_t sub_008A4110(...); // 0x008A4110
uint32_t sub_008A4180(...); // imported guest function
uint32_t sub_008A4210(...); // imported guest function
uint32_t sub_008A42F0(...); // imported guest function
uint32_t sub_008A43D0(...); // imported guest function
uint32_t sub_008A4610(...); // imported guest function
uint32_t sub_008A49A0(...); // imported guest function
uint32_t sub_008A4A40(...); // imported guest function
uint32_t sub_008A4B10(...); // imported guest function
uint32_t sub_008A4B60(...); // imported guest function
uint32_t sub_008A4C40(...); // imported guest function
uint32_t sub_008A4E30(...); // imported guest function
uint32_t sub_008A4ED0(...); // imported guest function
uint32_t sub_008A4F20(...); // imported guest function
uint32_t sub_008A4FC0(...); // imported guest function
uint32_t sub_008A5050(...); // imported guest function
uint32_t sub_008A50E0(...); // imported guest function
uint32_t sub_008A5140(...); // imported guest function
uint32_t sub_008A51D0(...); // imported guest function
uint32_t sub_008A69D0(...); // imported guest function
uint32_t sub_008A6A50(...); // 0x008A6A50
uint32_t sub_008A6AA0(...); // 0x008A6AA0
uint32_t sub_008A6D68(...); // 0x008A6D68
uint32_t sub_008A6D90(...); // 0x008A6D90
uint32_t sub_008A7040(...); // 0x008A7040
uint32_t sub_008A74B0(...); // 0x008A74B0
uint32_t sub_008A8E50(...); // 0x008A8E50
uint32_t sub_008A95A0(...); // 0x008A95A0
uint32_t sub_008AB470(...); // 0x008AB470
uint32_t sub_008B0130(...); // 0x008B0130
uint32_t sub_008B1480(...); // 0x008B1480
uint32_t sub_008B2680(...); // 0x008B2680
uint32_t sub_008B2E19(...); // 0x008B2E19
uint32_t sub_008B2F17(...); // imported guest function
uint32_t sub_008B2F71(...); // 0x008B2F71
uint32_t sub_008B2F99(...); // 0x008B2F99
uint32_t sub_008B307F(...); // imported guest function
uint32_t sub_008B30AF(...); // 0x008B30AF
uint32_t sub_008B31C5(...); // 0x008B31C5
uint32_t sub_008B3631(...); // 0x008B3631
uint32_t sub_008B3A2F(...); // 0x008B3A2F
uint32_t sub_008B3C4F(...); // 0x008B3C4F
uint32_t sub_008B3FA0(...); // 0x008B3FA0
uint32_t sub_008B420E(...); // 0x008B420E
uint32_t sub_008B4313(...); // 0x008B4313
uint32_t sub_008B5C59(...); // 0x008B5C59
uint32_t sub_008C68A1(...); // 0x008C68A1
uint32_t sub_008C68B0(...); // 0x008C68B0
uint32_t sub_008C690E(...); // 0x008C690E
uint32_t sub_008C6920(...); // 0x008C6920
uint32_t sub_008C69E3(...); // 0x008C69E3
uint32_t sub_008C6AED(...); // 0x008C6AED
uint32_t sub_008C6B52(...); // 0x008C6B52
uint32_t sub_008C6E44(...); // 0x008C6E44
uint32_t sub_008C6E50(...); // 0x008C6E50
uint32_t sub_008C6F1E(...); // 0x008C6F1E
uint32_t sub_008C6F7E(...); // 0x008C6F7E
uint32_t sub_008C6F96(...); // 0x008C6F96
uint32_t sub_008C6FAE(...); // 0x008C6FAE
uint32_t sub_008C7050(...); // 0x008C7050
uint32_t sub_008D6040(...); // 0x008D6040
uint32_t sub_008D9E30(...); // imported guest function
uint32_t sub_008D9F10(...); // imported guest function
uint32_t sub_008EF8D0(...); // 0x008EF8D0
uint32_t sub_008EFCB0(...); // 0x008EFCB0
uint32_t sub_008F0EE0(...); // 0x008F0EE0
uint32_t sub_008F15E0(...); // 0x008F15E0
uint32_t sub_008F1A20(...); // 0x008F1A20
uint32_t sub_008F1AE0(...); // imported guest function
uint32_t sub_008F1BDC(...); // 0x008F1BDC
uint32_t sub_008F1BFA(...); // 0x008F1BFA
uint32_t sub_008F1C00(...); // 0x008F1C00
uint32_t sub_008F1C06(...); // 0x008F1C06
uint32_t sub_008F1C0C(...); // 0x008F1C0C
uint32_t sub_008F1C20(...); // 0x008F1C20
    }
}
