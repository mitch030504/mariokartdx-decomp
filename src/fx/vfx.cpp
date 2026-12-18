// vfx.cpp - fx batch B14-fx, group `vfx`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md: every function
// carries its guest VA; reconstructed bodies are original-shaped C++,
// the rest are documented stubs so the whole group stays accounted for.
#include "mkdx/fx/vfx.h"
#include "mkdx/fx/guest/vfx.h"
namespace mkdx::fx {
using namespace guest;
// ---------------------------------------------------------------------------
// 005E5900 clVfxManager__create_resource   [summarized]
// difficulty hard; lifted body 167 lines; this=eax; 9 field
// offsets; 7 branches; 1 indirect dispatches.
// direct calls: clVfxManager__load_bmsln, vfx_record_name_equal, vfx_cache_insert, operator_new
// guest globals: 9434BC
// Lifted body: lift/005E5900.c   facts: notes/facts/005E5900.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E5941 mid_entry_of_005E5900_005E5941   [summarized]
// difficulty medium; lifted body 141 lines; this=eax; 9 field
// offsets; 6 branches; 1 indirect dispatches.
// direct calls: clVfxManager__load_bmsln, vfx_record_name_equal, vfx_cache_insert, operator_new
// guest globals: 9434BC
// Lifted body: lift/005E5941.c   facts: notes/facts/005E5941.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E597D mid_entry_of_005E5900_005E597D   [summarized]
// difficulty medium; lifted body 117 lines; this=eax; 9 field
// offsets; 5 branches; 1 indirect dispatches.
// direct calls: clVfxManager__load_bmsln, vfx_cache_insert, operator_new
// guest globals: 9434BC
// Lifted body: lift/005E597D.c   facts: notes/facts/005E597D.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E5AB0 clVfx__ctor_a   [summarized]
// difficulty medium; lifted body 74 lines; this=esi; 2 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: clVfx__ctor, operator_new, bad_alloc__vtable_init_0084D1B0, length_error__vtable_init_008B2BC6
// guest globals: 9159FB,99C778,A57ABC
// Lifted body: lift/005E5AB0.c   facts: notes/facts/005E5AB0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E5B70 clVfx__ctor_b   [summarized]
// difficulty medium; lifted body 75 lines; this=esi; 2 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: clVfx__ctor, operator_new, bad_alloc__vtable_init_0084D1B0, length_error__vtable_init_008B2BC6
// guest globals: 9159FB,99C778,A57ABC
// Lifted body: lift/005E5B70.c   facts: notes/facts/005E5B70.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E5C30 clVfx__draw_context_create   [summarized]
// difficulty medium; lifted body 45 lines; this=none; 0 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: GfxMemoryAllocator__vtable_init_005F44A0, operator_new
// guest globals: 8F8A3B,A57ABC,EC2B5C
// Lifted body: lift/005E5C30.c   facts: notes/facts/005E5C30.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E5F02 vfx_curve_track_eval_005E5F02   [summarized]
// difficulty medium; lifted body 159 lines; this=edx; 3 field
// offsets; 10 branches; 10 indirect dispatches.
// direct calls: Bm3RequestResource__helper_004BE130, vfx_curve_track_sample_005E6120, vfx_curve_vertex_build_005E6290, vfx_curve_vertex_build_b_005E6420
// guest globals: EC2B68
// Lifted body: lift/005E5F02.c   facts: notes/facts/005E5F02.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E6120 vfx_curve_track_sample_005E6120   [summarized]
// difficulty medium; lifted body 177 lines; this=ebx; 4 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: KEEP_ftol2
// guest globals: A17688,A17A78,A17D60
// Lifted body: lift/005E6120.c   facts: notes/facts/005E6120.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E6290 vfx_curve_vertex_build_005E6290   [summarized]
// difficulty medium; lifted body 158 lines; this=edx; 2 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/005E6290.c   facts: notes/facts/005E6290.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E6420 vfx_curve_vertex_build_b_005E6420   [summarized]
// difficulty medium; lifted body 133 lines; this=ecx; 2 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/005E6420.c   facts: notes/facts/005E6420.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E6ED0 vfx_particle_buffer_helper_005E6ED0   [summarized]
// difficulty medium; lifted body 132 lines; this=esi; 8 field
// offsets; 5 branches; 4 indirect dispatches.
// direct calls: hash_map_bucket_grow_005E7770, calls_only_get_field_0x4_005E7590_005E77F0, Base__vtable_init_005E84F0
// guest globals: 943480,EAF02C
// Lifted body: lift/005E6ED0.c   facts: notes/facts/005E6ED0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E70F0 vfx_asset_map_insert_005E70F0   [summarized]
// difficulty medium; lifted body 70 lines; this=ebx; 1 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: std_list_length_error_005E7300, std_list_length_error_005E7340, std_list_length_error_005E7450, vfx_asset_map_helper_005E7690, UpdateInfo__vtable_init_005E7C30, Root__create
// guest globals: EC2A50
// Lifted body: lift/005E70F0.c   facts: notes/facts/005E70F0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E7190 vfx_asset_map_find_release_005E7190   [summarized]
// difficulty medium; lifted body 48 lines; this=edx; 1 field
// offsets; 2 branches; 1 indirect dispatches.
// direct calls: Base__vtable_init_004C2720, std_list_length_error_005E73C0, vfx_asset_map_helper_005E7690
// guest globals: EC2B28,EC2B50
// Lifted body: lift/005E7190.c   facts: notes/facts/005E7190.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E7690 vfx_asset_map_helper_005E7690   [summarized]
// difficulty medium; lifted body 103 lines; this=eax; 4 field
// offsets; 6 branches; 0 indirect dispatches.
// direct calls: network_seen_in_caller_cluster_00469B00, fnv1a_hash_005EA220
// guest globals: -
// Lifted body: lift/005E7690.c   facts: notes/facts/005E7690.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00612C00 vfx_world_update_00612C00   [summarized]
// difficulty hard; lifted body 339 lines; this=ebx; 26 field
// offsets; 30 branches; 8 indirect dispatches.
// direct calls: clVfxManager__update_world_matrices
// guest globals: -
// Lifted body: lift/00612C00.c   facts: notes/facts/00612C00.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00612F60 vfx_world_update_00612F60   [summarized]
// difficulty hard; lifted body 174 lines; this=eax; 6 field
// offsets; 9 branches; 4 indirect dispatches.
// direct calls: clVfxManager__update_world_matrices, game_demo_effect_create_00612B10, get_chain_006770B0, car_actor_helper_00689920, waterripple__0076E820, clCarActItemKiller__hit_test
// guest globals: 9434D0,98C118,98CF10,A177D8,A17CD8,A17F10,A17F38,EC29CC
// Lifted body: lift/00612F60.c   facts: notes/facts/00612F60.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00690620 clInitialDataLoad__vfx_00690620   [summarized]
// difficulty medium; lifted body 61 lines; this=esi; 4 field
// offsets; 3 branches; 0 indirect dispatches.
// direct calls: clVfxManager__create
// guest globals: A95970,A9A874,EAD0C0
// Lifted body: lift/00690620.c   facts: notes/facts/00690620.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 006906F0 vfx_dtor_helper_006906F0   [summarized]
// difficulty medium; lifted body 42 lines; this=edi; 2 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: calls_only_clVfx__calls_only_clVfx, uses_crt_005E4E60, calls_only_Base__vtable_init_005E84F0_005E7030
// guest globals: A95998,A9A89C,EAD0C0,EC2B58
// Lifted body: lift/006906F0.c   facts: notes/facts/006906F0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00859FC0 vfx_billboard_frame_from_pose   [summarized]
// difficulty easy; lifted body 112 lines; this=none; 0 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: clNamCamSelectScene__helper_00859EC0
// guest globals: A176E0
// Lifted body: lift/00859FC0.c   facts: notes/facts/00859FC0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00899210 vfx_mode_dispatch   [summarized]
// difficulty medium; lifted body 86 lines; this=none; 0 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: vfx_type_update_00898F90, vfx_type_update_00899040, vfx_type_update_008990F0
// guest globals: -
// Lifted body: lift/00899210.c   facts: notes/facts/00899210.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00899280 vfx__helper_00899280   [summarized]
// difficulty easy; lifted body 37 lines; this=none; 0 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: geometry_query_leaf
// guest globals: -
// Lifted body: lift/00899280.c   facts: notes/facts/00899280.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00899530 vfx__helper_00899530   [summarized]
// difficulty easy; lifted body 75 lines; this=none; 0 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/00899530.c   facts: notes/facts/00899530.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 0089A200 alias_of_uses_crt_0089A060_0089A200   [summarized]
// difficulty easy; lifted body 30 lines; this=none; 0 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: uses_crt_0089A060
// guest globals: -
// Lifted body: lift/0089A200.c   facts: notes/facts/0089A200.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 0089A260 alias_of_uses_crt_0089A130_0089A260   [summarized]
// difficulty easy; lifted body 31 lines; this=none; 0 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: uses_crt_0089A130
// guest globals: -
// Lifted body: lift/0089A260.c   facts: notes/facts/0089A260.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 008A3DF0 vfx__helper_008A3DF0   [summarized]
// difficulty medium; lifted body 61 lines; this=eax; 4 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: sort_objects_b
// guest globals: -
// Lifted body: lift/008A3DF0.c   facts: notes/facts/008A3DF0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 008A3F60 vfx__helper_008A3F60   [summarized]
// difficulty medium; lifted body 83 lines; this=eax; 6 field
// offsets; 3 branches; 0 indirect dispatches.
// direct calls: vfx__helper_008A3DF0, sort_objects_b
// guest globals: -
// Lifted body: lift/008A3F60.c   facts: notes/facts/008A3F60.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 008A75D0 vfx__helper_008A75D0   [summarized]
// difficulty medium; lifted body 45 lines; this=none; 0 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/008A75D0.c   facts: notes/facts/008A75D0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 008A87B0 vfx_param_block_reset   [summarized]
// difficulty medium; lifted body 68 lines; this=edi; 2 field
// offsets; 2 branches; 3 indirect dispatches.
// direct calls: vfx__helper_008A75D0, KEEP_security_check_cookie, memset
// guest globals: A57ABC,EC337C
// Lifted body: lift/008A87B0.c   facts: notes/facts/008A87B0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004BE390 vec3_normalize_copy   [summarized]
// difficulty medium; lifted body 70 lines; this=none; 0 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: fn_3_component_vector_arithmetic_00410120
// guest globals: -
// Lifted body: lift/004BE390.c   facts: notes/facts/004BE390.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004BED50 vfx_billboard_frame_45   [summarized]
// difficulty medium; lifted body 156 lines; this=esi; 3 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_type_update_008991A0, vfx__helper_00899280, geometry_query_leaf, vfx__helper_00899530
// guest globals: -
// Lifted body: lift/004BED50.c   facts: notes/facts/004BED50.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004BF540 vec3_lerp_004BF540   [summarized]
// difficulty medium; lifted body 158 lines; this=esi; 3 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vec3_normalize
// guest globals: -
// Lifted body: lift/004BF540.c   facts: notes/facts/004BF540.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004BF680 vec3_copy_004BF680   [summarized]
// difficulty medium; lifted body 124 lines; this=none; 0 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: A176A0
// Lifted body: lift/004BF680.c   facts: notes/facts/004BF680.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004BF780 vec3_basis_interpolate   [summarized]
// difficulty medium; lifted body 144 lines; this=none; 0 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: fn_3_component_vector_arithmetic_00410120, vec3_normalize
// guest globals: -
// Lifted body: lift/004BF780.c   facts: notes/facts/004BF780.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004BFAF0 mat3_interpolate   [summarized]
// difficulty hard; lifted body 390 lines; this=none; 0 field
// offsets; 8 branches; 0 indirect dispatches.
// direct calls: vec3_normalize
// guest globals: A1794C,A179B8,A17E28
// Lifted body: lift/004BFAF0.c   facts: notes/facts/004BFAF0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C0870 clVfxState__reset_transform   [summarized]
// difficulty easy; lifted body 56 lines; this=eax; 12 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/004C0870.c   facts: notes/facts/004C0870.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C0900 clVfxState__ctor   [summarized]
// difficulty easy; lifted body 64 lines; this=ebx; 9 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: clDrawLayerInterface__destroy, clVfxState__reset_transform
// guest globals: -
// Lifted body: lift/004C0900.c   facts: notes/facts/004C0900.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C0A00 clVfxState__dtor   [summarized]
// difficulty medium; lifted body 56 lines; this=esi; 5 field
// offsets; 2 branches; 2 indirect dispatches.
// direct calls: clVfxState__get_asset
// guest globals: 8F8A79,943480,A57ABC,EAF02C
// Lifted body: lift/004C0A00.c   facts: notes/facts/004C0A00.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C0AA0 clVfxState__release_asset   [summarized]
// difficulty easy; lifted body 51 lines; this=none; 0 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: msg_invalid_string_position_0040FBB0, clVfxState__get_asset, vfx_asset_map_insert_005E70F0, Root__create
// guest globals: EC2A50,EC2B58
// Lifted body: lift/004C0AA0.c   facts: notes/facts/004C0AA0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C0B10 clVfxState__get_asset   [summarized]
// difficulty easy; lifted body 35 lines; this=edx; 1 field
// offsets; 2 branches; 1 indirect dispatches.
// direct calls: Base__vtable_init_004C2720, vfx_asset_map_find_release_005E7190
// guest globals: EC2B28,EC2B50,EC2B58
// Lifted body: lift/004C0B10.c   facts: notes/facts/004C0B10.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C0B60 clVfx__ctor   [summarized]
// difficulty medium; lifted body 77 lines; this=esi; 4 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: calls_only_clGameDemoTask_C19__update_004BE0A0, clVfxState__ctor, clVfxState__init_asset, operator_new, clAppCameraBase__ctor
// guest globals: 910C1D,A57ABC
// Lifted body: lift/004C0B60.c   facts: notes/facts/004C0B60.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C0C30 clVfx__dtor   [summarized]
// difficulty medium; lifted body 53 lines; this=esi; 1 field
// offsets; 2 branches; 2 indirect dispatches.
// direct calls: clVfxState__clVfxState, clVfx__release_refs
// guest globals: 8F9CFD,943480,A57ABC,EAF02C
// Lifted body: lift/004C0C30.c   facts: notes/facts/004C0C30.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C0CC0 clVfx__release_refs   [summarized]
// difficulty medium; lifted body 48 lines; this=ebx; 4 field
// offsets; 5 branches; 1 indirect dispatches.
// direct calls: clVfxState__get_asset, vfx_cache_remove
// guest globals: -
// Lifted body: lift/004C0CC0.c   facts: notes/facts/004C0CC0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C0D30 clVfx__update   [summarized]
// difficulty hard; lifted body 206 lines; this=edi; 5 field
// offsets; 7 branches; 2 indirect dispatches.
// direct calls: clDrawLayerInterface__vtable_init_00405A20, handle_bitmap_test_00405AF0, line_geometry_subsystem_00405B40, mem_copy_004BEC30, UpdateInfo__vtable_init_004BF2E0, fpu_leaf_004C07D0, clVfxState__init_asset, clVfx__step, clVfxState__set_field_4, clVfx__free_draw_nodes, mem_copy_004C2680, operator_new, matrix_nan_check_messagebox, KEEP_ftol2
// guest globals: 910BE6,946780,9B4198,9B41E8,A176E0,A17900,A57ABC
// Lifted body: lift/004C0D30.c   facts: notes/facts/004C0D30.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C0FA0 clVfx__draw   [summarized]
// difficulty hard; lifted body 200 lines; this=esi; 3 field
// offsets; 7 branches; 0 indirect dispatches.
// direct calls: camera_effect_state_copy, alias_of_3_component_vector_subtract_00410140_005E1F90, clAppCameraBase__ctor, fpu_leaf_008323A0, clAppCameraManager__update, matrix_nan_check_messagebox, float_nan_check_messagebox, KEEP_security_check_cookie
// guest globals: 9B4198,A57ABC,EAF4B0
// Lifted body: lift/004C0FA0.c   facts: notes/facts/004C0FA0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C1230 clVfx__submit   [summarized]
// difficulty hard; lifted body 138 lines; this=esi; 2 field
// offsets; 3 branches; 0 indirect dispatches.
// direct calls: camera_effect_state_copy, fpu_leaf_004C07D0, vfx_submit_record_004C25C0, clAppCameraBase__ctor, clAppCameraManager__update, effect__member_008A8690, clMenuAnimationBase__member_008A8710, vfx_param_block_reset, KEEP_security_check_cookie
// guest globals: A57ABC,EAF4B0,EC2B5C
// Lifted body: lift/004C1230.c   facts: notes/facts/004C1230.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C1470 clVfx__draw_all_instances   [summarized]
// difficulty hard; lifted body 293 lines; this=eax; 20 field
// offsets; 4 branches; 0 indirect dispatches.
// direct calls: camera_effect_state_copy, fpu_leaf_004C07D0, alias_of_FrameBuffer__member_008A80E0_004C0830, clVfx__is_alive, FrameBuffer__vtable_init_005EF6B0, clAppCameraBase__ctor, clAppCameraManager__update, effect__member_008A8690, clMenuAnimationBase__member_008A8710, vfx_param_block_reset, KEEP_security_check_cookie
// guest globals: 992658,A57ABC,EAF4B0,EC2B5C
// Lifted body: lift/004C1470.c   facts: notes/facts/004C1470.md
// ---------------------------------------------------------------------------
// 004C1900 - set one flag bit in the instance state block: bit
// (7 % divisor) of flags[7 / divisor]. Original ABI: the instance is in EAX.
// The division is unsigned 32-bit, exactly as the lift's `div`.
// @lift 004C1900
// @this esi   (esi = [eax]: the state block)
// @class clVfxInstanceState
// @branches 0
// @indirect 0
void clVfxInstanceState__set_flag_bit7(clVfxInstanceState *self)
{
    const uint32_t quotient = 7u / self->divisor;    // +0x4C
    const uint32_t remainder = 7u % self->divisor;
    reinterpret_cast<uint32_t *>(&self->flags)[quotient] |= 1u << remainder;  // +0x48
}
// ---------------------------------------------------------------------------
// 004C1920 clVfx__attach_source   [summarized]
// difficulty easy; lifted body 39 lines; this=none; 0 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: matrix_nan_check_messagebox
// guest globals: 9B4198
// Lifted body: lift/004C1920.c   facts: notes/facts/004C1920.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C1970 clVfx__set_scale   [summarized]
// difficulty medium; lifted body 75 lines; this=none; 0 field
// offsets; 0 branches; 2 indirect dispatches.
// direct calls: KEEP_security_check_cookie
// guest globals: 9434CC,943658,9B4198,A102E0,A10334,A57ABC
// Lifted body: lift/004C1970.c   facts: notes/facts/004C1970.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C1A10 clVfx__set_visible   [summarized]
// difficulty easy; lifted body 32 lines; this=esi; 2 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/004C1A10.c   facts: notes/facts/004C1A10.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C1A60 clVfx__set_emitter_params   [summarized]
// difficulty easy; lifted body 44 lines; this=eax; 3 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: A17738
// Lifted body: lift/004C1A60.c   facts: notes/facts/004C1A60.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C1AE0 clVfx__destroy_instance   [summarized]
// difficulty easy; lifted body 37 lines; this=esi; 2 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: vfx_cache_remove
// guest globals: -
// Lifted body: lift/004C1AE0.c   facts: notes/facts/004C1AE0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C1B30 clVfx__is_alive   [summarized]
// difficulty medium; lifted body 87 lines; this=esi; 2 field
// offsets; 6 branches; 0 indirect dispatches.
// direct calls: effect__helper_004D6DF0
// guest globals: A17D18
// Lifted body: lift/004C1B30.c   facts: notes/facts/004C1B30.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C1C00 clVfxState__init_asset   [summarized]
// difficulty medium; lifted body 66 lines; this=edi; 2 field
// offsets; 1 branches; 1 indirect dispatches.
// direct calls: std_wstring_dtor, clVfxState__release_asset, single_call_005E37C0_005E3860, KEEP_security_check_cookie
// guest globals: 8FED88,A57ABC
// Lifted body: lift/004C1C00.c   facts: notes/facts/004C1C00.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C1CB0 clVfx__step   [summarized]
// difficulty medium; lifted body 196 lines; this=ebx; 4 field
// offsets; 3 branches; 0 indirect dispatches.
// direct calls: vec3_add_to_00849D80
// guest globals: -
// Lifted body: lift/004C1CB0.c   facts: notes/facts/004C1CB0.md
// ---------------------------------------------------------------------------
// 004C1E70 - release one reference on the asset of a vfx instance. Original
// ABI: the instance is in EAX. The count is decremented atomically; the last
// reference tail-jumps through the asset's vtable slot 1.
// @lift 004C1E70
// @this eax
// @class clVfxInstance
// @branches 2
// @indirect 0   (the final jump is dispatch_jmp, not a dispatch site)
void clVfxInstance__release_asset(clVfxInstance *self)
{
    RefCountedAsset *asset = reinterpret_cast<RefCountedAsset *>(self->asset);  // +0x04
    if (asset == nullptr)
        return;
    if (--asset->count != 0)          // lock xadd at asset+0x08
        return;
    void **vtable = *reinterpret_cast<void ***>(asset);
    using ReleaseFn = void (*)(void *);
    reinterpret_cast<ReleaseFn>(vtable[1])(asset);   // jmp [vtable+4]
}
// ---------------------------------------------------------------------------
// 004C1E90 clVfxState__set_field_4   [summarized]
// difficulty easy; lifted body 35 lines; this=esi; 1 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: atomic_refcount_inc_005E1F50, Ref_count__helper_006AA5B0
// guest globals: -
// Lifted body: lift/004C1E90.c   facts: notes/facts/004C1E90.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C1ED0 clVfx__alloc_draw_node   [summarized]
// difficulty medium; lifted body 61 lines; this=ebx; 1 field
// offsets; 2 branches; 1 indirect dispatches.
// direct calls: (none)
// guest globals: EC2B28,EC2B50
// Lifted body: lift/004C1ED0.c   facts: notes/facts/004C1ED0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C1F70 clVfx__free_draw_nodes   [summarized]
// difficulty easy; lifted body 40 lines; this=eax; 2 field
// offsets; 1 branches; 1 indirect dispatches.
// direct calls: (none)
// guest globals: EC2B28,EC2B50
// Lifted body: lift/004C1F70.c   facts: notes/facts/004C1F70.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C1FC0 angle_delta_wrap   [summarized]
// difficulty medium; lifted body 79 lines; this=none; 0 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/004C1FC0.c   facts: notes/facts/004C1FC0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C20E0 vfx_particle_state_merge_004C20E0   [summarized]
// difficulty hard; lifted body 123 lines; this=ecx; 4 field
// offsets; 3 branches; 0 indirect dispatches.
// direct calls: vfx_particle_state_merge, offset_from_fields_004C2470, vfx_particle_state_merge_004C24B0
// guest globals: 4C2165,4C216C,4C217B,4C218A,4C2195,4C21A0,4C21AB,4C21B7,4C21BF,4C21C6,4C21CD,4C21D4,4C21F0,4C2223
// Lifted body: lift/004C20E0.c   facts: notes/facts/004C20E0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C2300 vfx_particle_state_merge   [summarized]
// difficulty hard; lifted body 124 lines; this=ecx; 4 field
// offsets; 3 branches; 0 indirect dispatches.
// direct calls: vfx_particle_state_merge, offset_from_fields_004C2470, vfx_particle_state_merge_004C24B0
// guest globals: 4C2385,4C238C,4C239B,4C23AA,4C23B5,4C23C0,4C23CB,4C23D7,4C23DF,4C23E6,4C23ED,4C23F4,4C240C,4C243F
// Lifted body: lift/004C2300.c   facts: notes/facts/004C2300.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C2470 offset_from_fields_004C2470   [summarized]
// difficulty easy; lifted body 27 lines; this=esi; 3 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/004C2470.c   facts: notes/facts/004C2470.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C24B0 vfx_particle_state_merge_004C24B0   [summarized]
// difficulty medium; lifted body 91 lines; this=ecx; 4 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: vfx_particle_state_merge, offset_from_fields_004C2470
// guest globals: 4C2508,4C250F,4C251E,4C252D,4C2538,4C2543,4C254E,4C255A,4C257C,4C259D
// Lifted body: lift/004C24B0.c   facts: notes/facts/004C24B0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C25C0 vfx_submit_record_004C25C0   [summarized]
// difficulty medium; lifted body 67 lines; this=esi; 4 field
// offsets; 4 branches; 0 indirect dispatches.
// direct calls: pool_alloc_0x20_004BF450, vfx_particle_state_merge_004C20E0, table_parse_store_004C27C0, vfx_render_object_004C2870, vfx__helper_008A3ED0, vfx__helper_008A3F60
// guest globals: -
// Lifted body: lift/004C25C0.c   facts: notes/facts/004C25C0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C2870 vfx_render_object_004C2870   [summarized]
// difficulty medium; lifted body 45 lines; this=esi; 2 field
// offsets; 3 branches; 3 indirect dispatches.
// direct calls: render_object_transform_batch_d, vfx_billboard_compose_004C38A0, vfx_type_update_004D37A0
// guest globals: -
// Lifted body: lift/004C2870.c   facts: notes/facts/004C2870.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C3650 Font__helper_004C3650   [summarized]
// difficulty hard; lifted body 153 lines; this=ebx; 6 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_curve_billboard_quad, render_object_helper_004D4490, vfx_curve_object_004D9C40, calls_only_vfx_curve_eval_004D9CB0, vfx_curve_object_004DA660, vfx_curve_object_004DB320
// guest globals: 4C36E4,4C36FC,4C3711,4C3726,4C373B,4C3751,4C3756,4C37A8,4C37D4,4C37F7
// Lifted body: lift/004C3650.c   facts: notes/facts/004C3650.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C38A0 vfx_billboard_compose_004C38A0   [summarized]
// difficulty hard; lifted body 362 lines; this=ecx; 9 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_billboard_quad_copy, vfx_billboard_helper_004C54F0, vfx_particle_billboard_update_h, vfx_billboard_helper_004C5B90, vfx_billboard_quad_from_view, vfx_billboard_from_camera_004C67B0, fpu_leaf_004C6880
// guest globals: 4C396C,4C398D,4C39B6,4C39DC,4C3A01,4C3A1E,4C3B5C,4C3B81,4C3C0C,4C3C2D
// Lifted body: lift/004C38A0.c   facts: notes/facts/004C38A0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C3C50 Font__helper_004C3C50   [summarized]
// difficulty hard; lifted body 312 lines; this=ecx; 9 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_billboard_quad_copy, vfx_billboard_helper_004C5CB0, vfx_particle_billboard_update_g, vfx_billboard_quad_from_view, vfx_billboard_helper_004C6690, vfx_billboard_from_camera_004C67B0, fpu_leaf_004C6880
// guest globals: 4C3D15,4C3D2E,4C3D4E,4C3D71,4C3D8B,4C3DA5,4C3ED4,4C3EF5,4C3F78,4C3F9B
// Lifted body: lift/004C3C50.c   facts: notes/facts/004C3C50.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C46A0 vfx_billboard_from_screen_004C46A0   [summarized]
// difficulty medium; lifted body 54 lines; this=esi; 2 field
// offsets; 3 branches; 3 indirect dispatches.
// direct calls: render_object_transform_batch, vfx_billboard_quad_from_screen, vfx_type_update_004D37A0
// guest globals: -
// Lifted body: lift/004C46A0.c   facts: notes/facts/004C46A0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C4720 vfx__helper_004C4720   [summarized]
// difficulty easy; lifted body 30 lines; this=esi; 2 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: vfx__helper_004CC740, alias_of_network__member_005BB770_004CCF40, network__member_004CCFE0
// guest globals: -
// Lifted body: lift/004C4720.c   facts: notes/facts/004C4720.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C4770 vfx__helper_004C4770   [summarized]
// difficulty easy; lifted body 30 lines; this=edi; 2 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: vfx__helper_004CD260, vfx_particle_update_004CDA90, network__member_004CDB30
// guest globals: -
// Lifted body: lift/004C4770.c   facts: notes/facts/004C4770.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C47C0 get_field_0x24_004C47C0   [summarized]
// difficulty easy; lifted body 30 lines; this=edi; 2 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: vfx__helper_004CDDB0, vfx_particle_update_004CE5B0, network__member_004CE650
// guest globals: -
// Lifted body: lift/004C47C0.c   facts: notes/facts/004C47C0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C4800 set_field_0x114_004C4800   [summarized]
// difficulty easy; lifted body 24 lines; this=esi; 2 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: vfx__helper_004CE8D0, vfx_particle_ground_build
// guest globals: -
// Lifted body: lift/004C4800.c   facts: notes/facts/004C4800.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C4840 vfx__helper_004C4840   [summarized]
// difficulty easy; lifted body 30 lines; this=esi; 2 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: vfx__helper_004CF510, vfx_particle_update_004CFCE0, network__member_004CFD80
// guest globals: -
// Lifted body: lift/004C4840.c   facts: notes/facts/004C4840.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C4890 get_field_0x34_004C4890   [summarized]
// difficulty easy; lifted body 29 lines; this=esi; 2 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: calls_only_thunk_memcpy_008C6E50_004BFDB0, vfx_particle_update_004D08D0, network__member_004D0970
// guest globals: -
// Lifted body: lift/004C4890.c   facts: notes/facts/004C4890.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C48E0 vfx_type_update_kernel_004C48E0   [summarized]
// difficulty hard; lifted body 156 lines; this=ebx; 3 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: vfx_mode_dispatch, vfx__helper_00899280, geometry_query_leaf
// guest globals: 4C4900,4C4949,4C4983,4C49BD,4C4A10,4C4A20,4C4A30
// Lifted body: lift/004C48E0.c   facts: notes/facts/004C48E0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C4A40 vfx_type_update_kernel_004C4A40   [summarized]
// difficulty hard; lifted body 156 lines; this=ebx; 3 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: vfx_type_update_008991A0, vfx__helper_00899280, geometry_query_leaf
// guest globals: 4C4A60,4C4AA9,4C4AE3,4C4B1D,4C4B70,4C4B80,4C4B90
// Lifted body: lift/004C4A40.c   facts: notes/facts/004C4A40.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C4BA0 vfx_curve_billboard_quad   [summarized]
// difficulty medium; lifted body 121 lines; this=esi; 3 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, vfx_curve_eval, render_object_helper_004D4490
// guest globals: 4C4BCB,4C4BEA,4C4C02,4C4C28,4C4C76,4C4C80
// Lifted body: lift/004C4BA0.c   facts: notes/facts/004C4BA0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C4D60 vfx_type_update_004C4D60   [summarized]
// difficulty medium; lifted body 64 lines; this=esi; 9 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: vfx_instance_record_build_004CC990, vfx_instance_record_build_004CCAB0, vfx_matrix_batch_004CCC10, vfx_curve_billboard_004CCD80, vfx_geometry_normalize_004CCF80, array60_check_all_004CDA10, network__member_005BBA20
// guest globals: -
// Lifted body: lift/004C4D60.c   facts: notes/facts/004C4D60.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C4E00 vfx_type_update_004C4E00   [summarized]
// difficulty medium; lifted body 64 lines; this=esi; 9 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: vfx_instance_record_build_004CD460, vfx_instance_record_build_004CD580, vfx_matrix_batch_004CD6E0, vfx_curve_billboard_004CD850, array60_check_all_004CDA10, vfx_geometry_normalize_004CDAD0, vfx_particle_update_005C5D90
// guest globals: -
// Lifted body: lift/004C4E00.c   facts: notes/facts/004C4E00.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C4EA0 vfx_type_update_004C4EA0   [summarized]
// difficulty medium; lifted body 64 lines; this=esi; 9 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: vfx_instance_record_build_004CDF90, vfx_instance_record_build_004CE0B0, vfx_matrix_batch_004CE210, vfx_curve_billboard_004CE370, array60_check_all_004CE530, vfx_geometry_normalize_004CE5F0, vfx_particle_update_billboard_e_005C6D70
// guest globals: -
// Lifted body: lift/004C4EA0.c   facts: notes/facts/004C4EA0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C4FE0 vfx_type_update_004C4FE0   [summarized]
// difficulty medium; lifted body 64 lines; this=esi; 9 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: array60_check_all_004CDA10, vfx_instance_record_build_004CF740, vfx_instance_record_build_004CF860, vfx_matrix_batch_004CF9C0, vfx_curve_billboard_004CFB20, vfx_geometry_normalize_004CFD20, vfx_particle_update_005CC9F0
// guest globals: -
// Lifted body: lift/004C4FE0.c   facts: notes/facts/004C4FE0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C5080 vfx_type_update_004C5080   [summarized]
// difficulty medium; lifted body 64 lines; this=esi; 9 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: vfx_instance_record_build_004D0280, vfx_instance_record_build_004D03B0, vfx_matrix_batch_004D0520, vfx_curve_billboard_004D0690, array60_check_all_004D0850, vfx_geometry_normalize_004D0910, vfx_particle_update_005D2E10
// guest globals: -
// Lifted body: lift/004C5080.c   facts: notes/facts/004C5080.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C52A0 vfx_billboard_from_screen_004C52A0   [summarized]
// difficulty medium; lifted body 54 lines; this=esi; 2 field
// offsets; 3 branches; 3 indirect dispatches.
// direct calls: vfx_billboard_quad_from_screen, render_object_transform_batch_b, vfx_type_update_004D37A0
// guest globals: -
// Lifted body: lift/004C52A0.c   facts: notes/facts/004C52A0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C53E0 vfx_billboard_from_screen_004C53E0   [summarized]
// difficulty medium; lifted body 54 lines; this=esi; 2 field
// offsets; 3 branches; 3 indirect dispatches.
// direct calls: vfx_billboard_quad_from_screen, render_object_transform_batch_c, vfx_type_update_004D37A0
// guest globals: -
// Lifted body: lift/004C53E0.c   facts: notes/facts/004C53E0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C5460 vfx_billboard_quad_copy   [summarized]
// difficulty easy; lifted body 61 lines; this=eax; 4 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: render_basis_from_three_vec3
// guest globals: -
// Lifted body: lift/004C5460.c   facts: notes/facts/004C5460.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C54F0 vfx_billboard_helper_004C54F0   [summarized]
// difficulty medium; lifted body 212 lines; this=edi; 4 field
// offsets; 4 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, vec3_pair_range_test_004D38E0
// guest globals: -
// Lifted body: lift/004C54F0.c   facts: notes/facts/004C54F0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C5CB0 vfx_billboard_helper_004C5CB0   [summarized]
// difficulty medium; lifted body 220 lines; this=edi; 4 field
// offsets; 4 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, vec3_pair_range_test_004D38E0
// guest globals: -
// Lifted body: lift/004C5CB0.c   facts: notes/facts/004C5CB0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C6360 vfx_billboard_quad_from_view   [summarized]
// difficulty hard; lifted body 373 lines; this=esi; 2 field
// offsets; 4 branches; 0 indirect dispatches.
// direct calls: fn_3_component_vector_arithmetic_00410120, vec3_normalize, fminf_004C2030, fpu_sub_f32_004C2070
// guest globals: A176A0,A1794C,A179B8
// Lifted body: lift/004C6360.c   facts: notes/facts/004C6360.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C67B0 vfx_billboard_from_camera_004C67B0   [summarized]
// difficulty easy; lifted body 85 lines; this=none; 0 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: vfx_billboard_quad_lerp_004D3980, vfx_billboard_quad_basis_004D3CE0, vfx_billboard_quad_from_camera_004D4050
// guest globals: -
// Lifted body: lift/004C67B0.c   facts: notes/facts/004C67B0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C6880 fpu_leaf_004C6880   [summarized]
// difficulty medium; lifted body 196 lines; this=eax; 1 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/004C6880.c   facts: notes/facts/004C6880.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CC3A0 vfx_billboard_quad_from_screen   [summarized]
// difficulty hard; lifted body 362 lines; this=esi; 9 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_billboard_quad_copy, vfx_billboard_helper_004D7BB0, vfx_particle_billboard_update_d, vfx_billboard_helper_004D8280, vfx_billboard_helper_004D83A0, vfx_billboard_quad_from_camera, vfx_billboard_from_camera_004D9140
// guest globals: 4CC46D,4CC48B,4CC4B1,4CC4D4,4CC4F8,4CC514,4CC652,4CC674,4CC6FC,4CC71D
// Lifted body: lift/004CC3A0.c   facts: notes/facts/004CC3A0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CC740 vfx__helper_004CC740   [summarized]
// difficulty medium; lifted body 208 lines; this=eax; 18 field
// offsets; 5 branches; 3 indirect dispatches.
// direct calls: d3d10_resource__member_004D9220, vfx__helper_004D95D0
// guest globals: -
// Lifted body: lift/004CC740.c   facts: notes/facts/004CC740.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CC990 vfx_instance_record_build_004CC990   [summarized]
// difficulty medium; lifted body 134 lines; this=edi; 5 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: vfx_hash_table_register_004D50B0, vfx_instance_record_init_004D52A0, network__member_004DC850, KEEP_ftol2
// guest globals: -
// Lifted body: lift/004CC990.c   facts: notes/facts/004CC990.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CCAB0 vfx_instance_record_build_004CCAB0   [summarized]
// difficulty medium; lifted body 154 lines; this=esi; 8 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: vfx_hash_table_register_004D50B0, vfx_instance_record_init_004D5130, network__member_004DC850, KEEP_ftol2
// guest globals: -
// Lifted body: lift/004CCAB0.c   facts: notes/facts/004CCAB0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CCD80 vfx_curve_billboard_004CCD80   [summarized]
// difficulty hard; lifted body 153 lines; this=ebx; 6 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_curve_billboard_quad, render_object_helper_004D4490, vfx_curve_object_004D9C40, calls_only_vfx_curve_eval_004D9CB0, vfx_curve_object_004DA660, vfx_curve_object_004DB320
// guest globals: 4CCE0F,4CCE27,4CCE3C,4CCE51,4CCE66,4CCE7C,4CCE81,4CCED3,4CCEFC,4CCF1D
// Lifted body: lift/004CCD80.c   facts: notes/facts/004CCD80.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CCF80 vfx_geometry_normalize_004CCF80   [summarized]
// difficulty easy; lifted body 41 lines; this=esi; 7 field
// offsets; 0 branches; 2 indirect dispatches.
// direct calls: vfx_geometry_normalize_kernel_004D9660
// guest globals: -
// Lifted body: lift/004CCF80.c   facts: notes/facts/004CCF80.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CD260 vfx__helper_004CD260   [summarized]
// difficulty medium; lifted body 180 lines; this=eax; 18 field
// offsets; 4 branches; 3 indirect dispatches.
// direct calls: vfx_matrix_batch_004D99B0, vfx__helper_004D9BB0
// guest globals: -
// Lifted body: lift/004CD260.c   facts: notes/facts/004CD260.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CD460 vfx_instance_record_build_004CD460   [summarized]
// difficulty medium; lifted body 134 lines; this=edi; 5 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: vfx_hash_table_register_004D55A0, vfx_instance_record_init_004D57A0, network__member_004DC850, KEEP_ftol2
// guest globals: -
// Lifted body: lift/004CD460.c   facts: notes/facts/004CD460.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CD580 vfx_instance_record_build_004CD580   [summarized]
// difficulty medium; lifted body 154 lines; this=esi; 8 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: vfx_hash_table_register_004D55A0, vfx_instance_record_init_004D5630, network__member_004DC850, KEEP_ftol2
// guest globals: -
// Lifted body: lift/004CD580.c   facts: notes/facts/004CD580.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CD850 vfx_curve_billboard_004CD850   [summarized]
// difficulty hard; lifted body 153 lines; this=ebx; 6 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_curve_billboard_quad, render_object_helper_004D4490, vfx_curve_object_004D9C40, calls_only_vfx_curve_eval_004D9CB0, vfx_curve_object_004DA660, vfx_curve_object_004DB320
// guest globals: 4CD8DF,4CD8F7,4CD90C,4CD921,4CD936,4CD94C,4CD951,4CD9A3,4CD9CC,4CD9ED
// Lifted body: lift/004CD850.c   facts: notes/facts/004CD850.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CDA10 array60_check_all_004CDA10   [summarized]
// difficulty medium; lifted body 59 lines; this=esi; 5 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/004CDA10.c   facts: notes/facts/004CDA10.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CDA90 vfx_particle_update_004CDA90   [summarized]
// difficulty easy; lifted body 34 lines; this=eax; 7 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_particle_update_005C5AE0
// guest globals: -
// Lifted body: lift/004CDA90.c   facts: notes/facts/004CDA90.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CDAD0 vfx_geometry_normalize_004CDAD0   [summarized]
// difficulty easy; lifted body 41 lines; this=esi; 7 field
// offsets; 0 branches; 2 indirect dispatches.
// direct calls: vfx_geometry_normalize_kernel_004D9D70
// guest globals: -
// Lifted body: lift/004CDAD0.c   facts: notes/facts/004CDAD0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CDF90 vfx_instance_record_build_004CDF90   [summarized]
// difficulty medium; lifted body 134 lines; this=edi; 5 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: vfx_matrix_batch_004D5AA0, vfx_instance_record_init_004D5C90, network__member_004DC850, KEEP_ftol2
// guest globals: -
// Lifted body: lift/004CDF90.c   facts: notes/facts/004CDF90.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CE0B0 vfx_instance_record_build_004CE0B0   [summarized]
// difficulty medium; lifted body 154 lines; this=esi; 8 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: vfx_matrix_batch_004D5AA0, vfx_instance_record_init_004D5B20, network__member_004DC850, KEEP_ftol2
// guest globals: -
// Lifted body: lift/004CE0B0.c   facts: notes/facts/004CE0B0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CE210 vfx_matrix_batch_004CE210   [summarized]
// difficulty medium; lifted body 139 lines; this=esi; 8 field
// offsets; 4 branches; 0 indirect dispatches.
// direct calls: vfx_particle_matrix_update_004F5190
// guest globals: -
// Lifted body: lift/004CE210.c   facts: notes/facts/004CE210.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CE370 vfx_curve_billboard_004CE370   [summarized]
// difficulty hard; lifted body 153 lines; this=ebx; 6 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_curve_billboard_quad, render_object_helper_004D4490, vfx_curve_object_004D9C40, calls_only_vfx_curve_eval_004D9CB0, vfx_curve_object_004DA660, vfx_curve_object_004DB320
// guest globals: 4CE3FF,4CE417,4CE42C,4CE441,4CE456,4CE46C,4CE471,4CE4C3,4CE4EC,4CE50D
// Lifted body: lift/004CE370.c   facts: notes/facts/004CE370.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CE530 array60_check_all_004CE530   [summarized]
// difficulty medium; lifted body 59 lines; this=esi; 5 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/004CE530.c   facts: notes/facts/004CE530.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CE5B0 vfx_particle_update_004CE5B0   [summarized]
// difficulty easy; lifted body 34 lines; this=eax; 7 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_particle_update_billboard_f_005C6AB0
// guest globals: -
// Lifted body: lift/004CE5B0.c   facts: notes/facts/004CE5B0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CE5F0 vfx_geometry_normalize_004CE5F0   [summarized]
// difficulty easy; lifted body 41 lines; this=esi; 7 field
// offsets; 0 branches; 2 indirect dispatches.
// direct calls: vfx_geometry_normalize_kernel_004DA310
// guest globals: -
// Lifted body: lift/004CE5F0.c   facts: notes/facts/004CE5F0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CE8D0 vfx__helper_004CE8D0   [summarized]
// difficulty medium; lifted body 115 lines; this=esi; 10 field
// offsets; 4 branches; 3 indirect dispatches.
// direct calls: network__member_005C7010
// guest globals: -
// Lifted body: lift/004CE8D0.c   facts: notes/facts/004CE8D0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CEE70 vfx__helper_004CEE70   [summarized]
// difficulty medium; lifted body 137 lines; this=ebx; 8 field
// offsets; 4 branches; 0 indirect dispatches.
// direct calls: vfx_particle_position_update_004F5F70
// guest globals: -
// Lifted body: lift/004CEE70.c   facts: notes/facts/004CEE70.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CEFF0 vfx_curve_billboard_004CEFF0   [summarized]
// difficulty hard; lifted body 153 lines; this=ebx; 6 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_curve_billboard_quad, render_object_helper_004D4490, vfx_curve_object_004D9C40, calls_only_vfx_curve_eval_004D9CB0, vfx_curve_object_004DA660, vfx_curve_object_004DB320
// guest globals: 4CF08E,4CF0A6,4CF0BB,4CF0D0,4CF0E5,4CF0FB,4CF100,4CF152,4CF17C,4CF19D
// Lifted body: lift/004CEFF0.c   facts: notes/facts/004CEFF0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CF220 vfx__helper_004CF220   [summarized]
// difficulty easy; lifted body 39 lines; this=esi; 6 field
// offsets; 0 branches; 2 indirect dispatches.
// direct calls: matrix_record_init_array_004DA700
// guest globals: -
// Lifted body: lift/004CF220.c   facts: notes/facts/004CF220.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CF280 vfx_particle_ground_build   [summarized]
// difficulty hard; lifted body 222 lines; this=esi; 8 field
// offsets; 7 branches; 4 indirect dispatches.
// direct calls: parallel_array_push_0x80_004D6270, parallel_array_push_0x80_004D6330, matrix_record_init_array_004DA700
// guest globals: -
// Lifted body: lift/004CF280.c   facts: notes/facts/004CF280.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CF510 vfx__helper_004CF510   [summarized]
// difficulty medium; lifted body 195 lines; this=eax; 18 field
// offsets; 5 branches; 3 indirect dispatches.
// direct calls: vfx_particle_system_update_004DA960, vfx__helper_004DACA0
// guest globals: -
// Lifted body: lift/004CF510.c   facts: notes/facts/004CF510.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CF740 vfx_instance_record_build_004CF740   [summarized]
// difficulty medium; lifted body 134 lines; this=edi; 5 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: vfx_hash_table_register_004D6400, vfx_instance_record_init_004D65F0, network__member_004DC850, KEEP_ftol2
// guest globals: -
// Lifted body: lift/004CF740.c   facts: notes/facts/004CF740.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CF860 vfx_instance_record_build_004CF860   [summarized]
// difficulty medium; lifted body 154 lines; this=esi; 8 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: vfx_hash_table_register_004D6400, vfx_instance_record_init_004D6480, network__member_004DC850, KEEP_ftol2
// guest globals: -
// Lifted body: lift/004CF860.c   facts: notes/facts/004CF860.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CFB20 vfx_curve_billboard_004CFB20   [summarized]
// difficulty hard; lifted body 153 lines; this=ebx; 6 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_curve_billboard_quad, render_object_helper_004D4490, vfx_curve_object_004D9C40, calls_only_vfx_curve_eval_004D9CB0, vfx_curve_object_004DA660, vfx_curve_object_004DB320
// guest globals: 4CFBAF,4CFBC7,4CFBDC,4CFBF1,4CFC06,4CFC1C,4CFC21,4CFC73,4CFC9C,4CFCBD
// Lifted body: lift/004CFB20.c   facts: notes/facts/004CFB20.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CFCE0 vfx_particle_update_004CFCE0   [summarized]
// difficulty easy; lifted body 34 lines; this=eax; 7 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_particle_update_005CC740
// guest globals: -
// Lifted body: lift/004CFCE0.c   facts: notes/facts/004CFCE0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004CFD20 vfx_geometry_normalize_004CFD20   [summarized]
// difficulty easy; lifted body 41 lines; this=esi; 7 field
// offsets; 0 branches; 2 indirect dispatches.
// direct calls: vfx_geometry_normalize_kernel_004DAD70
// guest globals: -
// Lifted body: lift/004CFD20.c   facts: notes/facts/004CFD20.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D0280 vfx_instance_record_build_004D0280   [summarized]
// difficulty medium; lifted body 140 lines; this=esi; 5 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: vfx_hash_table_register_004D68F0, vfx_instance_record_init_004D6AF0, network__member_004DC940, KEEP_ftol2
// guest globals: -
// Lifted body: lift/004D0280.c   facts: notes/facts/004D0280.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D03B0 vfx_instance_record_build_004D03B0   [summarized]
// difficulty medium; lifted body 162 lines; this=edi; 8 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: vfx_hash_table_register_004D68F0, vfx_instance_record_init_004D6980, network__member_004DC940, KEEP_ftol2
// guest globals: -
// Lifted body: lift/004D03B0.c   facts: notes/facts/004D03B0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D0690 vfx_curve_billboard_004D0690   [summarized]
// difficulty hard; lifted body 153 lines; this=ebx; 6 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_curve_billboard_quad, render_object_helper_004D4490, vfx_curve_object_004D9C40, calls_only_vfx_curve_eval_004D9CB0, vfx_curve_object_004DA660, vfx_curve_object_004DB320
// guest globals: 4D071F,4D0737,4D074C,4D0761,4D0776,4D078C,4D0791,4D07E3,4D080C,4D082D
// Lifted body: lift/004D0690.c   facts: notes/facts/004D0690.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D0850 array60_check_all_004D0850   [summarized]
// difficulty medium; lifted body 59 lines; this=esi; 5 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/004D0850.c   facts: notes/facts/004D0850.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D08D0 vfx_particle_update_004D08D0   [summarized]
// difficulty easy; lifted body 34 lines; this=eax; 7 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_particle_update_005D2B60
// guest globals: -
// Lifted body: lift/004D08D0.c   facts: notes/facts/004D08D0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D0910 vfx_geometry_normalize_004D0910   [summarized]
// difficulty easy; lifted body 41 lines; this=esi; 7 field
// offsets; 0 branches; 2 indirect dispatches.
// direct calls: vfx_geometry_normalize_kernel_004DB3F0
// guest globals: -
// Lifted body: lift/004D0910.c   facts: notes/facts/004D0910.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D0CA0 Font__helper_004D0CA0   [summarized]
// difficulty medium; lifted body 71 lines; this=esi; 3 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: Font__member_004C4CA0, vfx_type_update_004C4D60, vfx_type_update_004C4E00, vfx_type_update_004C4EA0, Font__helper_004C4F40, vfx_type_update_004C4FE0, vfx_type_update_004C5080
// guest globals: 4D0CEB,4D0CF5,4D0CFC,4D0D03,4D0D0A,4D0D12,4D0D19,4D0D1E,4D0D34,4D0D55
// Lifted body: lift/004D0CA0.c   facts: notes/facts/004D0CA0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D0D70 vfx_particle_ground_004D0D70   [summarized]
// difficulty medium; lifted body 104 lines; this=edi; 3 field
// offsets; 4 branches; 0 indirect dispatches.
// direct calls: vfx_billboard_from_screen_004C46A0, vfx__helper, vfx__helper_004C4770, get_field_0x24_004C47C0, vfx__helper_004C4840, get_field_0x34_004C4890, vfx__helper_004CE8D0, vfx_particle_ground_build
// guest globals: 4D0DC8,4D0DD5,4D0DE1,4D0DED,4D0DF9,4D0E32,4D0E3E,4D0E4B,4D0E6C,4D0E8D
// Lifted body: lift/004D0D70.c   facts: notes/facts/004D0D70.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D37A0 vfx_type_update_004D37A0   [summarized]
// difficulty hard; lifted body 107 lines; this=edx; 2 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: vfx_billboard_from_screen_004C46A0, vfx__helper, vfx__helper_004C4770, get_field_0x24_004C47C0, set_field_0x114_004C4800, vfx__helper_004C4840, get_field_0x34_004C4890, vfx_billboard_from_screen_004C52A0, vfx_billboard_from_screen_004C53E0, vfx_particle_ground_004D0D70
// guest globals: 4D3818,4D3822,4D382B,4D3834,4D383D,4D3844,4D384D,4D3856,4D385F,4D3869,4D3871,4D3888,4D38B7
// Lifted body: lift/004D37A0.c   facts: notes/facts/004D37A0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D38E0 vec3_pair_range_test_004D38E0   [summarized]
// difficulty medium; lifted body 71 lines; this=none; 0 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/004D38E0.c   facts: notes/facts/004D38E0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D3980 vfx_billboard_quad_lerp_004D3980   [summarized]
// difficulty hard; lifted body 321 lines; this=eax; 7 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: fpu_leaf_004BEA30, vec3_lerp_004BF540, vec3_copy_004BF680
// guest globals: A17868,A17E20
// Lifted body: lift/004D3980.c   facts: notes/facts/004D3980.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D3CE0 vfx_billboard_quad_basis_004D3CE0   [summarized]
// difficulty hard; lifted body 325 lines; this=eax; 4 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, fpu_leaf_004BEA30, vec3_basis_interpolate, render_object_helper_004BF8A0
// guest globals: A17868,A17E20
// Lifted body: lift/004D3CE0.c   facts: notes/facts/004D3CE0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D4050 vfx_billboard_quad_from_camera_004D4050   [summarized]
// difficulty hard; lifted body 391 lines; this=ebx; 4 field
// offsets; 9 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, fpu_leaf_004BFA90, mat3_interpolate
// guest globals: 992668,A17868
// Lifted body: lift/004D4050.c   facts: notes/facts/004D4050.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D4860 vfx_hash_table_register_range_004D4860   [summarized]
// difficulty hard; lifted body 226 lines; this=edx; 3 field
// offsets; 3 branches; 0 indirect dispatches.
// direct calls: vfx_curve_eval, vfx_particle_billboard_update_m, vfx_hash_table_register_004DD360, vfx_curve_billboard_frame_b, vfx_hash_table_register_005DAA70, vfx_particle_billboard_update_l, vfx_particle_velocity_update, vfx_curve_billboard_frame
// guest globals: 4D4929,4D493A,4D4954,4D496C,4D497C,4D49BC,4D49CC,4D49E2,4D4A10,4D4A33
// Lifted body: lift/004D4860.c   facts: notes/facts/004D4860.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D4DD0 vfx_type_update_kernel_004D4DD0   [summarized]
// difficulty hard; lifted body 156 lines; this=ebx; 3 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: vfx_mode_dispatch, vfx__helper_00899280, geometry_query_leaf
// guest globals: 4D4DF0,4D4E39,4D4E73,4D4EAD,4D4F04,4D4F14,4D4F24
// Lifted body: lift/004D4DD0.c   facts: notes/facts/004D4DD0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D4F40 vfx_type_update_kernel_004D4F40   [summarized]
// difficulty hard; lifted body 156 lines; this=ebx; 3 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: vfx_type_update_008991A0, vfx__helper_00899280, geometry_query_leaf
// guest globals: 4D4F60,4D4FA9,4D4FE3,4D501D,4D5074,4D5084,4D5094
// Lifted body: lift/004D4F40.c   facts: notes/facts/004D4F40.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D50B0 vfx_hash_table_register_004D50B0   [summarized]
// difficulty easy; lifted body 55 lines; this=edi; 5 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_hash_table_register_004E2460, vfx_particle_update_variant_a_005D5730
// guest globals: -
// Lifted body: lift/004D50B0.c   facts: notes/facts/004D50B0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D5130 vfx_instance_record_init_004D5130   [summarized]
// difficulty medium; lifted body 141 lines; this=eax; 6 field
// offsets; 6 branches; 3 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/004D5130.c   facts: notes/facts/004D5130.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D52A0 vfx_instance_record_init_004D52A0   [summarized]
// difficulty medium; lifted body 136 lines; this=ecx; 4 field
// offsets; 6 branches; 3 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/004D52A0.c   facts: notes/facts/004D52A0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D55A0 vfx_hash_table_register_004D55A0   [summarized]
// difficulty easy; lifted body 56 lines; this=edi; 5 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_hash_table_register_004ECAD0, vfx_particle_update_variant_b_005D5AF0
// guest globals: -
// Lifted body: lift/004D55A0.c   facts: notes/facts/004D55A0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D5630 vfx_instance_record_init_004D5630   [summarized]
// difficulty medium; lifted body 141 lines; this=eax; 6 field
// offsets; 6 branches; 3 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/004D5630.c   facts: notes/facts/004D5630.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D57A0 vfx_instance_record_init_004D57A0   [summarized]
// difficulty medium; lifted body 136 lines; this=ecx; 4 field
// offsets; 6 branches; 3 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/004D57A0.c   facts: notes/facts/004D57A0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D5AA0 vfx_matrix_batch_004D5AA0   [summarized]
// difficulty easy; lifted body 55 lines; this=edi; 5 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_matrix_batch_kernel_004F3570, vfx_particle_update_variant_c_005D5EB0
// guest globals: -
// Lifted body: lift/004D5AA0.c   facts: notes/facts/004D5AA0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D5B20 vfx_instance_record_init_004D5B20   [summarized]
// difficulty medium; lifted body 141 lines; this=eax; 6 field
// offsets; 6 branches; 3 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/004D5B20.c   facts: notes/facts/004D5B20.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D5C90 vfx_instance_record_init_004D5C90   [summarized]
// difficulty medium; lifted body 136 lines; this=ecx; 4 field
// offsets; 6 branches; 3 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/004D5C90.c   facts: notes/facts/004D5C90.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D6270 parallel_array_push_0x80_004D6270   [summarized]
// difficulty medium; lifted body 72 lines; this=eax; 10 field
// offsets; 2 branches; 1 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/004D6270.c   facts: notes/facts/004D6270.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D6330 parallel_array_push_0x80_004D6330   [summarized]
// difficulty medium; lifted body 73 lines; this=eax; 12 field
// offsets; 2 branches; 1 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/004D6330.c   facts: notes/facts/004D6330.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D6400 vfx_hash_table_register_004D6400   [summarized]
// difficulty easy; lifted body 55 lines; this=edi; 5 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_hash_table_register_004F6020, vfx_particle_update_variant_d_005D61C0
// guest globals: -
// Lifted body: lift/004D6400.c   facts: notes/facts/004D6400.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D6480 vfx_instance_record_init_004D6480   [summarized]
// difficulty medium; lifted body 141 lines; this=eax; 6 field
// offsets; 6 branches; 3 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/004D6480.c   facts: notes/facts/004D6480.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D65F0 vfx_instance_record_init_004D65F0   [summarized]
// difficulty medium; lifted body 136 lines; this=ecx; 4 field
// offsets; 6 branches; 3 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/004D65F0.c   facts: notes/facts/004D65F0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D68F0 vfx_hash_table_register_004D68F0   [summarized]
// difficulty easy; lifted body 60 lines; this=esi; 6 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_hash_table_register_004FC610, vfx_particle_update_variant_e_005D6580
// guest globals: -
// Lifted body: lift/004D68F0.c   facts: notes/facts/004D68F0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D6980 vfx_instance_record_init_004D6980   [summarized]
// difficulty medium; lifted body 141 lines; this=eax; 6 field
// offsets; 6 branches; 3 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/004D6980.c   facts: notes/facts/004D6980.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D6AF0 vfx_instance_record_init_004D6AF0   [summarized]
// difficulty medium; lifted body 136 lines; this=ecx; 4 field
// offsets; 6 branches; 3 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/004D6AF0.c   facts: notes/facts/004D6AF0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D6EE0 vfx_hash_table_register_range_004D6EE0   [summarized]
// difficulty hard; lifted body 226 lines; this=edx; 3 field
// offsets; 3 branches; 0 indirect dispatches.
// direct calls: vfx_curve_eval, vfx_particle_billboard_update_m, vfx_hash_table_register_00503C10, vfx_curve_billboard_frame_b, vfx_hash_table_register_005DAA70, vfx_particle_billboard_update_l, vfx_particle_velocity_update, vfx_curve_billboard_frame
// guest globals: 4D6FA9,4D6FBA,4D6FD4,4D6FEC,4D6FFC,4D703C,4D704C,4D7062,4D7090,4D70B3
// Lifted body: lift/004D6EE0.c   facts: notes/facts/004D6EE0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D7360 vfx_hash_table_register_range_004D7360   [summarized]
// difficulty hard; lifted body 226 lines; this=edx; 3 field
// offsets; 3 branches; 0 indirect dispatches.
// direct calls: vfx_curve_eval, vfx_particle_billboard_update_m, vfx_hash_table_register_00508A90, vfx_curve_billboard_frame_b, vfx_hash_table_register_005DAA70, vfx_particle_billboard_update_l, vfx_particle_velocity_update, vfx_curve_billboard_frame
// guest globals: 4D7429,4D743A,4D7454,4D746C,4D747C,4D74BC,4D74CC,4D74E2,4D7510,4D7533
// Lifted body: lift/004D7360.c   facts: notes/facts/004D7360.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D77E0 vfx_hash_table_register_range_004D77E0   [summarized]
// difficulty hard; lifted body 226 lines; this=edx; 3 field
// offsets; 3 branches; 0 indirect dispatches.
// direct calls: vfx_curve_eval, vfx_particle_billboard_update_m, vfx_hash_table_register_0050D910, vfx_curve_billboard_frame_b, vfx_hash_table_register_005DAA70, vfx_particle_billboard_update_l, vfx_particle_velocity_update, vfx_curve_billboard_frame
// guest globals: 4D78A9,4D78BA,4D78D4,4D78EC,4D78FC,4D793C,4D794C,4D7962,4D7990,4D79B3
// Lifted body: lift/004D77E0.c   facts: notes/facts/004D77E0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D7BB0 vfx_billboard_helper_004D7BB0   [summarized]
// difficulty medium; lifted body 212 lines; this=edi; 4 field
// offsets; 4 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, vec3_pair_range_test_004D38E0
// guest globals: -
// Lifted body: lift/004D7BB0.c   facts: notes/facts/004D7BB0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D83A0 vfx_billboard_helper_004D83A0   [summarized]
// difficulty medium; lifted body 217 lines; this=eax; 1 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/004D83A0.c   facts: notes/facts/004D83A0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D85F0 vfx_billboard_helper_004D85F0   [summarized]
// difficulty medium; lifted body 220 lines; this=edi; 4 field
// offsets; 4 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, vec3_pair_range_test_004D38E0
// guest globals: -
// Lifted body: lift/004D85F0.c   facts: notes/facts/004D85F0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D8CD0 vfx_billboard_quad_from_camera   [summarized]
// difficulty hard; lifted body 373 lines; this=esi; 2 field
// offsets; 4 branches; 0 indirect dispatches.
// direct calls: fn_3_component_vector_arithmetic_00410120, vec3_normalize, fminf_004C2030, fpu_sub_f32_004C2070
// guest globals: A176A0,A1794C,A179B8
// Lifted body: lift/004D8CD0.c   facts: notes/facts/004D8CD0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D9140 vfx_billboard_from_camera_004D9140   [summarized]
// difficulty easy; lifted body 85 lines; this=none; 0 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: vfx_billboard_quad_lerp_005127F0, vfx_billboard_quad_basis_00512B80, vfx_billboard_quad_from_camera_f
// guest globals: -
// Lifted body: lift/004D9140.c   facts: notes/facts/004D9140.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D95D0 vfx__helper_004D95D0   [summarized]
// difficulty medium; lifted body 68 lines; this=eax; 3 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: sort_records_468_005BB300, render_list_build_468_005BB470, render_list_node_005C5A80
// guest globals: -
// Lifted body: lift/004D95D0.c   facts: notes/facts/004D95D0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D9660 vfx_geometry_normalize_kernel_004D9660   [summarized]
// difficulty hard; lifted body 356 lines; this=edi; 7 field
// offsets; 9 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, vec3_normalize_copy
// guest globals: -
// Lifted body: lift/004D9660.c   facts: notes/facts/004D9660.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D9BB0 vfx__helper_004D9BB0   [summarized]
// difficulty medium; lifted body 68 lines; this=eax; 3 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: sort_records_340_005C5610, network__member_005C5780, render_list_node_005C5A80
// guest globals: -
// Lifted body: lift/004D9BB0.c   facts: notes/facts/004D9BB0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D9C40 vfx_curve_object_004D9C40   [summarized]
// difficulty medium; lifted body 49 lines; this=esi; 4 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: vfx_curve_eval, render_object_helper_004D4490
// guest globals: -
// Lifted body: lift/004D9C40.c   facts: notes/facts/004D9C40.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D9CB0 calls_only_vfx_curve_eval_004D9CB0   [summarized]
// difficulty medium; lifted body 99 lines; this=ecx; 1 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_curve_eval
// guest globals: 946774,A176D0
// Lifted body: lift/004D9CB0.c   facts: notes/facts/004D9CB0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004D9D70 vfx_geometry_normalize_kernel_004D9D70   [summarized]
// difficulty hard; lifted body 356 lines; this=edi; 7 field
// offsets; 9 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, vec3_normalize_copy
// guest globals: -
// Lifted body: lift/004D9D70.c   facts: notes/facts/004D9D70.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004DA310 vfx_geometry_normalize_kernel_004DA310   [summarized]
// difficulty hard; lifted body 356 lines; this=edi; 7 field
// offsets; 9 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, vec3_normalize_copy
// guest globals: -
// Lifted body: lift/004DA310.c   facts: notes/facts/004DA310.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004DA660 vfx_curve_object_004DA660   [summarized]
// difficulty medium; lifted body 74 lines; this=esi; 4 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: vfx_curve_eval, render_object_helper_004D4490
// guest globals: -
// Lifted body: lift/004DA660.c   facts: notes/facts/004DA660.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004DA700 matrix_record_init_array_004DA700   [summarized]
// difficulty medium; lifted body 227 lines; this=esi; 3 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/004DA700.c   facts: notes/facts/004DA700.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004DACA0 vfx__helper_004DACA0   [summarized]
// difficulty medium; lifted body 97 lines; this=eax; 3 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: sort_records_308_005CC290, audio__member_005CC400, render_list_node_b_005CC6E0
// guest globals: -
// Lifted body: lift/004DACA0.c   facts: notes/facts/004DACA0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004DAD70 vfx_geometry_normalize_kernel_004DAD70   [summarized]
// difficulty hard; lifted body 356 lines; this=edi; 7 field
// offsets; 9 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, vec3_normalize_copy
// guest globals: -
// Lifted body: lift/004DAD70.c   facts: notes/facts/004DAD70.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004DB0C0 vfx_type_vertex_build_004DB0C0   [summarized]
// difficulty hard; lifted body 216 lines; this=ecx; 4 field
// offsets; 7 branches; 0 indirect dispatches.
// direct calls: vfx_trig_vertex_build_005CCC90, vfx_type_vertex_build_005CDEC0, vfx_ribbon_emitter_update_b, vfx_trig_vertex_build_005D0750, vfx_type_vertex_build_005D1270, vfx_ribbon_emitter_update
// guest globals: -
// Lifted body: lift/004DB0C0.c   facts: notes/facts/004DB0C0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004DB320 vfx_curve_object_004DB320   [summarized]
// difficulty medium; lifted body 87 lines; this=esi; 12 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: vfx_curve_eval, render_object_helper_004D4490
// guest globals: -
// Lifted body: lift/004DB320.c   facts: notes/facts/004DB320.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004DB3F0 vfx_geometry_normalize_kernel_004DB3F0   [summarized]
// difficulty hard; lifted body 356 lines; this=edi; 7 field
// offsets; 9 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, vec3_normalize_copy
// guest globals: -
// Lifted body: lift/004DB3F0.c   facts: notes/facts/004DB3F0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004DB830 vfx_type_update_kernel_004DB830   [summarized]
// difficulty hard; lifted body 156 lines; this=ebx; 3 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: vfx_mode_dispatch, vfx__helper_00899280, geometry_query_leaf
// guest globals: 4DB850,4DB899,4DB8D3,4DB90D,4DB964,4DB974,4DB984
// Lifted body: lift/004DB830.c   facts: notes/facts/004DB830.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004DB9A0 vfx_type_update_kernel_004DB9A0   [summarized]
// difficulty hard; lifted body 156 lines; this=ebx; 3 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: vfx_type_update_008991A0, vfx__helper_00899280, geometry_query_leaf
// guest globals: 4DB9C0,4DBA09,4DBA43,4DBA7D,4DBAD4,4DBAE4,4DBAF4
// Lifted body: lift/004DB9A0.c   facts: notes/facts/004DB9A0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004DBC00 vfx_type_update_kernel_004DBC00   [summarized]
// difficulty hard; lifted body 156 lines; this=ebx; 3 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: vfx_mode_dispatch, vfx__helper_00899280, geometry_query_leaf
// guest globals: 4DBC20,4DBC69,4DBCA3,4DBCDD,4DBD34,4DBD44,4DBD54
// Lifted body: lift/004DBC00.c   facts: notes/facts/004DBC00.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004DBD70 vfx_type_update_kernel_004DBD70   [summarized]
// difficulty hard; lifted body 156 lines; this=ebx; 3 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: vfx_type_update_008991A0, vfx__helper_00899280, geometry_query_leaf
// guest globals: 4DBD90,4DBDD9,4DBE13,4DBE4D,4DBEA4,4DBEB4,4DBEC4
// Lifted body: lift/004DBD70.c   facts: notes/facts/004DBD70.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004DBFD0 vfx_type_update_kernel_004DBFD0   [summarized]
// difficulty hard; lifted body 156 lines; this=ebx; 3 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: vfx_mode_dispatch, vfx__helper_00899280, geometry_query_leaf
// guest globals: 4DBFF0,4DC039,4DC073,4DC0AD,4DC104,4DC114,4DC124
// Lifted body: lift/004DBFD0.c   facts: notes/facts/004DBFD0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004DC140 vfx_type_update_kernel_004DC140   [summarized]
// difficulty hard; lifted body 156 lines; this=ebx; 3 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: vfx_type_update_008991A0, vfx__helper_00899280, geometry_query_leaf
// guest globals: 4DC160,4DC1A9,4DC1E3,4DC21D,4DC274,4DC284,4DC294
// Lifted body: lift/004DC140.c   facts: notes/facts/004DC140.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004E21E0 vfx_particle_spawn_timer_004E21E0   [summarized]
// difficulty medium; lifted body 122 lines; this=edi; 4 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: hash_table_bucket_index_005D56D0, KEEP_ftol2
// guest globals: -
// Lifted body: lift/004E21E0.c   facts: notes/facts/004E21E0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004F5190 vfx_particle_matrix_update_004F5190   [summarized]
// difficulty very-hard; lifted body 1284 lines; this=esi; 10 field
// offsets; 8 branches; 2 indirect dispatches.
// direct calls: vec3_scaled_accumulate, mat4_identity, angle_delta_wrap, fpu_sub_f32_004C2070, vfx_hash_record_build, vfx_particle_batch_update, vfx_matrix_batch_kernel_005D4520, vfx_particle_seed_update
// guest globals: 4F52B3,4F52E0,4F5359,4F5431,4F546D,4F54BA,4F5567,4F5674,4F56B6,4F56F8,4F57AE,4F58A3,4F58FE,4F5968,4F5A28,4F5B5F,4F5B7E,4F5C62,4F5CC7,4F5E19,4F5E5C,4F5E98,A178F8
// Lifted body: lift/004F5190.c   facts: notes/facts/004F5190.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004F5F70 vfx_particle_position_update_004F5F70   [summarized]
// difficulty medium; lifted body 85 lines; this=eax; 3 field
// offsets; 2 branches; 2 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/004F5F70.c   facts: notes/facts/004F5F70.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005127F0 vfx_billboard_quad_lerp_005127F0   [summarized]
// difficulty hard; lifted body 321 lines; this=eax; 7 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: fpu_leaf_004BEA30, vec3_lerp_004BF540, vec3_copy_004BF680
// guest globals: A17868,A17E20
// Lifted body: lift/005127F0.c   facts: notes/facts/005127F0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00512B80 vfx_billboard_quad_basis_00512B80   [summarized]
// difficulty hard; lifted body 325 lines; this=eax; 4 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, fpu_leaf_004BEA30, vec3_basis_interpolate, render_object_helper_004BF8A0
// guest globals: A17868,A17E20
// Lifted body: lift/00512B80.c   facts: notes/facts/00512B80.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00512F20 vfx_billboard_quad_from_camera_f   [summarized]
// difficulty hard; lifted body 391 lines; this=ebx; 4 field
// offsets; 9 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, fpu_leaf_004BFA90, mat3_interpolate
// guest globals: 992668,A17868
// Lifted body: lift/00512F20.c   facts: notes/facts/00512F20.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005BB300 sort_records_468_005BB300   [summarized]
// difficulty medium; lifted body 129 lines; this=edx; 4 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: introsort_468_005DBBF0
// guest globals: -
// Lifted body: lift/005BB300.c   facts: notes/facts/005BB300.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005C5610 sort_records_340_005C5610   [summarized]
// difficulty medium; lifted body 129 lines; this=edx; 4 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: introsort_340_005DC810
// guest globals: -
// Lifted body: lift/005C5610.c   facts: notes/facts/005C5610.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005C5A80 render_list_node_005C5A80   [summarized]
// difficulty easy; lifted body 41 lines; this=eax; 8 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/005C5A80.c   facts: notes/facts/005C5A80.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005C5AE0 vfx_particle_update_005C5AE0   [summarized]
// difficulty hard; lifted body 344 lines; this=ecx; 1 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_billboard_quad_copy, network__helper_005D6C80, network__helper, vfx_particle_billboard_update_i, vfx_billboard_quad_build_005D7CF0, vfx_particle_billboard_update_b, network__helper_005D98A0
// guest globals: 5C5B79,5C5B9C,5C5BC4,5C5BEC,5C5C14,5C5C3A,5C5CFE,5C5D22,5C5D58,5C5D79
// Lifted body: lift/005C5AE0.c   facts: notes/facts/005C5AE0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005C5D90 vfx_particle_update_005C5D90   [summarized]
// difficulty hard; lifted body 330 lines; this=ecx; 1 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_billboard_quad_copy, vfx_particle_billboard_update, vfx_particle_billboard_update_i, vfx_billboard_quad_build_005D7CF0, network__helper_005D98A0, network__helper_005D9B00, network__helper_005DA0D0
// guest globals: 5C5E1E,5C5E3F,5C5E67,5C5E8F,5C5EB5,5C5EDB,5C5F9D,5C5FBF,5C5FF0,5C6011
// Lifted body: lift/005C5D90.c   facts: notes/facts/005C5D90.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005C6AB0 vfx_particle_update_billboard_f_005C6AB0   [summarized]
// difficulty hard; lifted body 354 lines; this=ecx; 1 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_billboard_quad_copy, vfx_billboard_helper_005D7E10, vfx_particle_billboard_update_f, vfx_billboard_quad_from_view_b, vfx_billboard_helper_005D87F0, vfx_billboard_quad_build_005D90E0, vfx_billboard_helper_005D91B0
// guest globals: 5C6B4E,5C6B71,5C6B99,5C6BC1,5C6BE9,5C6C0F,5C6CDB,5C6CFF,5C6D38,5C6D59
// Lifted body: lift/005C6AB0.c   facts: notes/facts/005C6AB0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005C6D70 vfx_particle_update_billboard_e_005C6D70   [summarized]
// difficulty hard; lifted body 333 lines; this=ecx; 1 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_billboard_quad_copy, vfx_billboard_quad_from_view_b, vfx_billboard_helper_005D8910, vfx_particle_billboard_update_e, vfx_billboard_helper_005D8FC0, vfx_billboard_quad_build_005D90E0, vfx_billboard_helper_005D91B0
// guest globals: 5C6DFE,5C6E1F,5C6E47,5C6E6F,5C6E95,5C6EBB,5C6F85,5C6FA7,5C6FD8,5C6FF9
// Lifted body: lift/005C6D70.c   facts: notes/facts/005C6D70.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005CC290 sort_records_308_005CC290   [summarized]
// difficulty medium; lifted body 129 lines; this=edx; 4 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: introsort_308_005DDF90
// guest globals: -
// Lifted body: lift/005CC290.c   facts: notes/facts/005CC290.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005CC6E0 render_list_node_b_005CC6E0   [summarized]
// difficulty easy; lifted body 40 lines; this=eax; 8 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/005CC6E0.c   facts: notes/facts/005CC6E0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005CC740 vfx_particle_update_005CC740   [summarized]
// difficulty hard; lifted body 344 lines; this=ecx; 1 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_billboard_quad_copy, network__helper_005D6C80, network__helper, vfx_particle_billboard_update_i, vfx_particle_billboard_update_b, network__helper_005D98A0, vfx_billboard_quad_build_005D9D50
// guest globals: 5CC7D9,5CC7FC,5CC824,5CC84C,5CC874,5CC89A,5CC95E,5CC982,5CC9B8,5CC9D9
// Lifted body: lift/005CC740.c   facts: notes/facts/005CC740.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005CC9F0 vfx_particle_update_005CC9F0   [summarized]
// difficulty hard; lifted body 330 lines; this=ecx; 1 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_billboard_quad_copy, vfx_particle_billboard_update, vfx_particle_billboard_update_i, network__helper_005D98A0, network__helper_005D9B00, vfx_billboard_quad_build_005D9D50, network__helper_005DA0D0
// guest globals: 5CCA7E,5CCA9F,5CCAC7,5CCAEF,5CCB15,5CCB3B,5CCBFD,5CCC1F,5CCC50,5CCC71
// Lifted body: lift/005CC9F0.c   facts: notes/facts/005CC9F0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005D0750 vfx_trig_vertex_build_005D0750   [summarized]
// difficulty very-hard; lifted body 1085 lines; this=edi; 5 field
// offsets; 7 branches; 2 indirect dispatches.
// direct calls: cos_wrapper, sin_wrapper, vfx_vertex_writer
// guest globals: 5D079D,5D07A7,5D07B1,5D07BB,5D07C1,5D1258,5D9E40,5D9ED0,5D9F50,5D9FB0,625D90,946774,9B3E48,A176C8,A17740
// Lifted body: lift/005D0750.c   facts: notes/facts/005D0750.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005D2B60 vfx_particle_update_005D2B60   [summarized]
// difficulty hard; lifted body 344 lines; this=ecx; 1 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_billboard_quad_copy, network__helper_005D6C80, network__helper, vfx_particle_billboard_update_i, vfx_particle_billboard_update_b, network__helper_005D98A0, vfx_billboard_quad_build_005D9FE0
// guest globals: 5D2BF9,5D2C1C,5D2C44,5D2C6C,5D2C94,5D2CBA,5D2D7E,5D2DA2,5D2DD8,5D2DF9
// Lifted body: lift/005D2B60.c   facts: notes/facts/005D2B60.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005D2E10 vfx_particle_update_005D2E10   [summarized]
// difficulty hard; lifted body 330 lines; this=ecx; 1 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vfx_billboard_quad_copy, vfx_particle_billboard_update, vfx_particle_billboard_update_i, network__helper_005D98A0, network__helper_005D9B00, vfx_billboard_quad_build_005D9FE0, network__helper_005DA0D0
// guest globals: 5D2E9E,5D2EBF,5D2EE7,5D2F0F,5D2F35,5D2F5B,5D301D,5D303F,5D3070,5D3091
// Lifted body: lift/005D2E10.c   facts: notes/facts/005D2E10.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005D5110 vfx__helper_005D5110   [summarized]
// difficulty easy; lifted body 48 lines; this=eax; 1 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: sorted_array_lower_bound_005D3FF0, KEEP_security_check_cookie
// guest globals: A57ABC
// Lifted body: lift/005D5110.c   facts: notes/facts/005D5110.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005D56D0 hash_table_bucket_index_005D56D0   [summarized]
// difficulty easy; lifted body 46 lines; this=eax; 4 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/005D56D0.c   facts: notes/facts/005D56D0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005D5730 vfx_particle_update_variant_a_005D5730   [summarized]
// difficulty hard; lifted body 460 lines; this=ecx; 5 field
// offsets; 10 branches; 0 indirect dispatches.
// direct calls: vfx_curve_eval, vfx_particle_billboard_update_m, fpu_leaf_005DA680, vfx_curve_billboard_frame_b, vfx_hash_table_register_005DAA70, vfx_particle_billboard_update_l, vfx_particle_velocity_update, vfx_curve_billboard_frame
// guest globals: 5D578F,5D57C9,5D583E,5D589F,5D58F0,5D5951,5D5A2E,5D5A73,5D5AAC,5D5ACD
// Lifted body: lift/005D5730.c   facts: notes/facts/005D5730.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005D5AF0 vfx_particle_update_variant_b_005D5AF0   [summarized]
// difficulty hard; lifted body 460 lines; this=ecx; 5 field
// offsets; 10 branches; 0 indirect dispatches.
// direct calls: vfx_curve_eval, vfx_particle_billboard_update_m, fpu_leaf_005DA680, vfx_curve_billboard_frame_b, vfx_hash_table_register_005DAA70, vfx_particle_billboard_update_l, vfx_particle_velocity_update, vfx_curve_billboard_frame
// guest globals: 5D5B4F,5D5B89,5D5BFE,5D5C5F,5D5CB0,5D5D11,5D5DEE,5D5E33,5D5E6C,5D5E8D
// Lifted body: lift/005D5AF0.c   facts: notes/facts/005D5AF0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005D5EB0 vfx_particle_update_variant_c_005D5EB0   [summarized]
// difficulty hard; lifted body 344 lines; this=eax; 4 field
// offsets; 10 branches; 0 indirect dispatches.
// direct calls: vfx_curve_eval, vfx_particle_billboard_update_m, fpu_leaf_005DA680, vfx_curve_billboard_frame_b, vfx_hash_table_register_005DAA70, vfx_particle_billboard_update_l, vfx_particle_velocity_update, vfx_curve_billboard_frame
// guest globals: 5D5F07,5D5F41,5D5FB6,5D6017,5D6068,5D60C9,5D6112,5D6157,5D6188,5D61A9
// Lifted body: lift/005D5EB0.c   facts: notes/facts/005D5EB0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005D61C0 vfx_particle_update_variant_d_005D61C0   [summarized]
// difficulty hard; lifted body 460 lines; this=ecx; 5 field
// offsets; 10 branches; 0 indirect dispatches.
// direct calls: vfx_curve_eval, vfx_particle_billboard_update_m, fpu_leaf_005DA680, vfx_curve_billboard_frame_b, vfx_hash_table_register_005DAA70, vfx_particle_billboard_update_l, vfx_particle_velocity_update, vfx_curve_billboard_frame
// guest globals: 5D621F,5D6259,5D62CE,5D632F,5D6380,5D63E1,5D64BE,5D6503,5D653C,5D655D
// Lifted body: lift/005D61C0.c   facts: notes/facts/005D61C0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005D6580 vfx_particle_update_variant_e_005D6580   [summarized]
// difficulty hard; lifted body 460 lines; this=ecx; 5 field
// offsets; 10 branches; 0 indirect dispatches.
// direct calls: vfx_curve_eval, vfx_particle_billboard_update_m, fpu_leaf_005DA680, vfx_curve_billboard_frame_b, vfx_hash_table_register_005DAA70, vfx_particle_billboard_update_l, vfx_particle_velocity_update, vfx_curve_billboard_frame
// guest globals: 5D65DF,5D6619,5D668E,5D66EF,5D6740,5D67A1,5D687E,5D68C3,5D68FC,5D691D
// Lifted body: lift/005D6580.c   facts: notes/facts/005D6580.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005D6DA0 vfx_billboard_quad_build_005D6DA0   [summarized]
// difficulty easy; lifted body 85 lines; this=none; 0 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: vfx_billboard_quad_lerp_005DBCD0, vfx_billboard_quad_basis_005DC070, vfx_billboard_quad_from_camera_b
// guest globals: -
// Lifted body: lift/005D6DA0.c   facts: notes/facts/005D6DA0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005D7290 network__helper_005D7290   [summarized]
// difficulty medium; lifted body 212 lines; this=edi; 4 field
// offsets; 4 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, vec3_pair_range_test_004D38E0
// guest globals: -
// Lifted body: lift/005D7290.c   facts: notes/facts/005D7290.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005D7CF0 vfx_billboard_quad_build_005D7CF0   [summarized]
// difficulty easy; lifted body 85 lines; this=none; 0 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: vfx_billboard_quad_lerp_005DC8F0, vfx_billboard_quad_basis_005DCC90, vfx_billboard_quad_from_camera_c
// guest globals: -
// Lifted body: lift/005D7CF0.c   facts: notes/facts/005D7CF0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005D7E10 vfx_billboard_helper_005D7E10   [summarized]
// difficulty medium; lifted body 212 lines; this=edi; 4 field
// offsets; 4 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, vec3_pair_range_test_004D38E0
// guest globals: -
// Lifted body: lift/005D7E10.c   facts: notes/facts/005D7E10.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005D84C0 vfx_billboard_quad_from_view_b   [summarized]
// difficulty hard; lifted body 373 lines; this=esi; 2 field
// offsets; 4 branches; 0 indirect dispatches.
// direct calls: fn_3_component_vector_arithmetic_00410120, vec3_normalize, fminf_004C2030, fpu_sub_f32_004C2070
// guest globals: A176A0,A1794C,A179B8
// Lifted body: lift/005D84C0.c   facts: notes/facts/005D84C0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005D8910 vfx_billboard_helper_005D8910   [summarized]
// difficulty medium; lifted body 220 lines; this=edi; 4 field
// offsets; 4 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, vec3_pair_range_test_004D38E0
// guest globals: -
// Lifted body: lift/005D8910.c   facts: notes/facts/005D8910.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005D90E0 vfx_billboard_quad_build_005D90E0   [summarized]
// difficulty easy; lifted body 85 lines; this=none; 0 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: vfx_billboard_quad_lerp_005DD510, vfx_billboard_quad_basis_005DD870, vfx_billboard_quad_from_camera_005DDBE0
// guest globals: -
// Lifted body: lift/005D90E0.c   facts: notes/facts/005D90E0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005D91B0 vfx_billboard_helper_005D91B0   [summarized]
// difficulty medium; lifted body 217 lines; this=eax; 1 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/005D91B0.c   facts: notes/facts/005D91B0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005D98A0 network__helper_005D98A0   [summarized]
// difficulty medium; lifted body 217 lines; this=eax; 1 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/005D98A0.c   facts: notes/facts/005D98A0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005D9B00 network__helper_005D9B00   [summarized]
// difficulty medium; lifted body 220 lines; this=edi; 4 field
// offsets; 4 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, vec3_pair_range_test_004D38E0
// guest globals: -
// Lifted body: lift/005D9B00.c   facts: notes/facts/005D9B00.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005D9D50 vfx_billboard_quad_build_005D9D50   [summarized]
// difficulty easy; lifted body 85 lines; this=none; 0 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: vfx_billboard_quad_lerp_005DE070, vfx_billboard_quad_basis_005DE410, vfx_billboard_quad_from_camera_d
// guest globals: -
// Lifted body: lift/005D9D50.c   facts: notes/facts/005D9D50.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005D9FE0 vfx_billboard_quad_build_005D9FE0   [summarized]
// difficulty easy; lifted body 85 lines; this=none; 0 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: vfx_billboard_quad_lerp_005DEBB0, vfx_billboard_quad_basis_005DEF50, vfx_billboard_quad_from_camera_e
// guest globals: -
// Lifted body: lift/005D9FE0.c   facts: notes/facts/005D9FE0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005DA940 vfx_curve_billboard_frame_b   [summarized]
// difficulty medium; lifted body 115 lines; this=ebx; 7 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: vfx_curve_eval, render_object_helper_004D4490
// guest globals: -
// Lifted body: lift/005DA940.c   facts: notes/facts/005DA940.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005DAA70 vfx_hash_table_register_005DAA70   [summarized]
// difficulty hard; lifted body 497 lines; this=ebx; 18 field
// offsets; 3 branches; 0 indirect dispatches.
// direct calls: render_object_helper_004D4490, vfx_type_update_008991A0
// guest globals: A17908
// Lifted body: lift/005DAA70.c   facts: notes/facts/005DAA70.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005DBAE0 vfx_curve_billboard_frame   [summarized]
// difficulty medium; lifted body 111 lines; this=ecx; 6 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, render_object_helper_004D4490
// guest globals: 5DBB02,5DBB2E,5DBB68,5DBB94,5DBBC8,5DBBD0
// Lifted body: lift/005DBAE0.c   facts: notes/facts/005DBAE0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005DBCD0 vfx_billboard_quad_lerp_005DBCD0   [summarized]
// difficulty hard; lifted body 321 lines; this=eax; 7 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: fpu_leaf_004BEA30, vec3_lerp_004BF540, vec3_copy_004BF680
// guest globals: A17868,A17E20
// Lifted body: lift/005DBCD0.c   facts: notes/facts/005DBCD0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005DC070 vfx_billboard_quad_basis_005DC070   [summarized]
// difficulty hard; lifted body 325 lines; this=eax; 4 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, fpu_leaf_004BEA30, vec3_basis_interpolate, render_object_helper_004BF8A0
// guest globals: A17868,A17E20
// Lifted body: lift/005DC070.c   facts: notes/facts/005DC070.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005DC420 vfx_billboard_quad_from_camera_b   [summarized]
// difficulty hard; lifted body 391 lines; this=ebx; 4 field
// offsets; 9 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, fpu_leaf_004BFA90, mat3_interpolate
// guest globals: 992668,A17868
// Lifted body: lift/005DC420.c   facts: notes/facts/005DC420.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005DC8F0 vfx_billboard_quad_lerp_005DC8F0   [summarized]
// difficulty hard; lifted body 321 lines; this=eax; 7 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: fpu_leaf_004BEA30, vec3_lerp_004BF540, vec3_copy_004BF680
// guest globals: A17868,A17E20
// Lifted body: lift/005DC8F0.c   facts: notes/facts/005DC8F0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005DCC90 vfx_billboard_quad_basis_005DCC90   [summarized]
// difficulty hard; lifted body 325 lines; this=eax; 4 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, fpu_leaf_004BEA30, vec3_basis_interpolate, render_object_helper_004BF8A0
// guest globals: A17868,A17E20
// Lifted body: lift/005DCC90.c   facts: notes/facts/005DCC90.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005DD040 vfx_billboard_quad_from_camera_c   [summarized]
// difficulty hard; lifted body 391 lines; this=ebx; 4 field
// offsets; 9 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, fpu_leaf_004BFA90, mat3_interpolate
// guest globals: 992668,A17868
// Lifted body: lift/005DD040.c   facts: notes/facts/005DD040.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005DD510 vfx_billboard_quad_lerp_005DD510   [summarized]
// difficulty hard; lifted body 321 lines; this=eax; 7 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: fpu_leaf_004BEA30, vec3_lerp_004BF540, vec3_copy_004BF680
// guest globals: A17868,A17E20
// Lifted body: lift/005DD510.c   facts: notes/facts/005DD510.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005DD870 vfx_billboard_quad_basis_005DD870   [summarized]
// difficulty hard; lifted body 325 lines; this=eax; 4 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, fpu_leaf_004BEA30, vec3_basis_interpolate, render_object_helper_004BF8A0
// guest globals: A17868,A17E20
// Lifted body: lift/005DD870.c   facts: notes/facts/005DD870.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005DDBE0 vfx_billboard_quad_from_camera_005DDBE0   [summarized]
// difficulty hard; lifted body 391 lines; this=ebx; 4 field
// offsets; 9 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, fpu_leaf_004BFA90, mat3_interpolate
// guest globals: 992668,A17868
// Lifted body: lift/005DDBE0.c   facts: notes/facts/005DDBE0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005DE070 vfx_billboard_quad_lerp_005DE070   [summarized]
// difficulty hard; lifted body 321 lines; this=eax; 7 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: fpu_leaf_004BEA30, vec3_lerp_004BF540, vec3_copy_004BF680
// guest globals: A17868,A17E20
// Lifted body: lift/005DE070.c   facts: notes/facts/005DE070.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005DE410 vfx_billboard_quad_basis_005DE410   [summarized]
// difficulty hard; lifted body 325 lines; this=eax; 4 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, fpu_leaf_004BEA30, vec3_basis_interpolate, render_object_helper_004BF8A0
// guest globals: A17868,A17E20
// Lifted body: lift/005DE410.c   facts: notes/facts/005DE410.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005DE7C0 vfx_billboard_quad_from_camera_d   [summarized]
// difficulty hard; lifted body 391 lines; this=ebx; 4 field
// offsets; 9 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, fpu_leaf_004BFA90, mat3_interpolate
// guest globals: 992668,A17868
// Lifted body: lift/005DE7C0.c   facts: notes/facts/005DE7C0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005DEBB0 vfx_billboard_quad_lerp_005DEBB0   [summarized]
// difficulty hard; lifted body 321 lines; this=eax; 7 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: fpu_leaf_004BEA30, vec3_lerp_004BF540, vec3_copy_004BF680
// guest globals: A17868,A17E20
// Lifted body: lift/005DEBB0.c   facts: notes/facts/005DEBB0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005DEF50 vfx_billboard_quad_basis_005DEF50   [summarized]
// difficulty hard; lifted body 325 lines; this=eax; 4 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, fpu_leaf_004BEA30, vec3_basis_interpolate, render_object_helper_004BF8A0
// guest globals: A17868,A17E20
// Lifted body: lift/005DEF50.c   facts: notes/facts/005DEF50.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005DF300 vfx_billboard_quad_from_camera_e   [summarized]
// difficulty hard; lifted body 391 lines; this=ebx; 4 field
// offsets; 9 branches; 0 indirect dispatches.
// direct calls: vec3_normalize, fpu_leaf_004BFA90, mat3_interpolate
// guest globals: 992668,A17868
// Lifted body: lift/005DF300.c   facts: notes/facts/005DF300.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E2060 clVfxManager__load_bmsln   [summarized]
// difficulty hard; lifted body 329 lines; this=edx; 2 field
// offsets; 12 branches; 15 indirect dispatches.
// direct calls: helper_clFrameUnionRival_0040FFC0, clVfxManager__load_texture_table, clVfxManager__load_model_table, clVfxManager__load_model_texture_table, clVfxManager__helper, menu__helper_005E3790, std_list_length_error_005E6D90, HandleBase__vtable_init_005EA270, menu__helper_005EA3B0, clVfxManager__helper_008060B0, operator_new, alias_of_uses_crt_0089A060_0089A200, helper_memory_stream_0089A230, KEEP_security_check_cookie
// guest globals: 90F8BE,943480,9B4204,9B4224,A57ABC,EAF02C,EC2B40,EC2B58
// Lifted body: lift/005E2060.c   facts: notes/facts/005E2060.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E26C0 vfx_record_name_equal   [summarized]
// difficulty medium; lifted body 81 lines; this=eax; 2 field
// offsets; 3 branches; 2 indirect dispatches.
// direct calls: network_seen_in_caller_cluster_00469B00, alias_of_uses_crt_0089A060_0089A200, KEEP_security_check_cookie
// guest globals: 8FED88,943480,A57ABC,EAF02C
// Lifted body: lift/005E26C0.c   facts: notes/facts/005E26C0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E2790 clVfxManager__load_texture_table   [summarized]
// difficulty hard; lifted body 425 lines; this=esi; 7 field
// offsets; 17 branches; 17 indirect dispatches.
// direct calls: helper_clFrameUnionRival_0040FFC0, vfx_cache_insert, std_vector_length_error_005E3E10, HandleBase__vtable_init_005F4C80, effect_texture_upload, clVfxManager__helper_008060B0, alias_of_uses_crt_0089A130_0089A260, KEEP_security_check_cookie
// guest globals: 8FECD5,943374,943480,9434CC,943658,94365C,9B4230,9B4254,9B4260,A10168,A10178,A57ABC,EAB8A0,EAF02C,EC2B30
// Lifted body: lift/005E2790.c   facts: notes/facts/005E2790.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E2D40 clVfxManager__load_model_table   [summarized]
// difficulty hard; lifted body 346 lines; this=esi; 7 field
// offsets; 14 branches; 14 indirect dispatches.
// direct calls: helper_clFrameUnionRival_0040FFC0, std_vector_length_error_005E3E10, M3dgModelHandle__vtable_init_005EDC70, effect__helper_005EDE10, clVfxManager__helper_008060B0, alias_of_uses_crt_0089A130_0089A260, KEEP_security_check_cookie
// guest globals: 8FED4F,943374,943480,9434CC,943658,94365C,9B426C,9B428C,A10168,A10178,A57ABC,EAB8A0,EAF02C,EC2B34
// Lifted body: lift/005E2D40.c   facts: notes/facts/005E2D40.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E31B0 clVfxManager__load_model_texture_table   [summarized]
// difficulty hard; lifted body 426 lines; this=esi; 7 field
// offsets; 17 branches; 17 indirect dispatches.
// direct calls: helper_clFrameUnionRival_0040FFC0, vfx_cache_insert, std_vector_length_error_005E3E10, HandleBase__vtable_init_005F4C80, effect_texture_upload, clVfxManager__helper_008060B0, alias_of_uses_crt_0089A130_0089A260, KEEP_security_check_cookie
// guest globals: 8FECD5,943374,943480,9434CC,943658,94365C,9B4254,9B4260,9B426C,A10168,A10178,A57ABC,EAB8A0,EAF02C,EC2B30
// Lifted body: lift/005E31B0.c   facts: notes/facts/005E31B0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E3A80 vfx_cache_remove   [summarized]
// difficulty easy; lifted body 45 lines; this=edi; 1 field
// offsets; 3 branches; 2 indirect dispatches.
// direct calls: (none)
// guest globals: 943480,9434BC,EAF02C
// Lifted body: lift/005E3A80.c   facts: notes/facts/005E3A80.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E3AE0 clVfxManager__update_world_matrices   [summarized]
// difficulty hard; lifted body 176 lines; this=ebx; 2 field
// offsets; 6 branches; 1 indirect dispatches.
// direct calls: mat4_mul, mat4_mul_vec4, vfx_effect_state_update, matrix_nan_check_messagebox, KEEP_security_check_cookie
// guest globals: 94339C,9B4198,A17740,A57ABC
// Lifted body: lift/005E3AE0.c   facts: notes/facts/005E3AE0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E3DB0 vfx_cache_insert   [summarized]
// difficulty medium; lifted body 42 lines; this=edi; 2 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: std_vector_length_error_005E3E10
// guest globals: -
// Lifted body: lift/005E3DB0.c   facts: notes/facts/005E3DB0.md
// ---------------------------------------------------------------------------
// 005E4120 - clVfxManager name accessor (task-name style SSO string at
// +0x1C): lazily assign the default literal at 0x009B4298, then return the
// buffer or the heap pointer depending on capacity.
// NOTE: the corpus records +0x2C/+0x30 as field_2C/limit_30; this body proves
// they are the SSO size and capacity of the string whose buffer starts at
// +0x1C (the corpus' active_flag byte is its first character).
// @lift 005E4120
// @this edi
// @class clVfxManager
// @branches 2
// @indirect 0
const char *clVfxManager__get_name(clVfxManager *self)
{
    if (self->field_2C == 0) {                       // string size, +0x2C
        // 0x5E412D: push 0x9B4298; call 0x833670 (string assign; the symbol
        // map calls it assert_fail, the pilot established the real role)
        assert_fail(&self->active_flag, kDefaultVfxName);
    }
    if (self->limit_30 < 0x10)                       // capacity, +0x30
        return reinterpret_cast<const char *>(&self->active_flag);   // +0x1C
    return *reinterpret_cast<const char **>(&self->active_flag);
}
// ---------------------------------------------------------------------------
// 005E4150 vfx_state_init_005E4150   [summarized]
// difficulty easy; lifted body 167 lines; this=eax; 28 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/005E4150.c   facts: notes/facts/005E4150.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E4750 clVfxManager__update_all   [summarized]
// difficulty medium; lifted body 73 lines; this=esi; 2 field
// offsets; 5 branches; 2 indirect dispatches.
// direct calls: clVfx__clVfx, clVfx__update, clVfx__is_alive
// guest globals: 943480,EAF02C
// Lifted body: lift/005E4750.c   facts: notes/facts/005E4750.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E4810 clVfxManager__draw_all   [summarized]
// difficulty medium; lifted body 126 lines; this=esi; 5 field
// offsets; 2 branches; 2 indirect dispatches.
// direct calls: clVfx__update, clVfx__draw, clVfx__submit
// guest globals: EC2B5C
// Lifted body: lift/005E4810.c   facts: notes/facts/005E4810.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E4A60 vfx_particle_buffer_free   [summarized]
// difficulty hard; lifted body 185 lines; this=edi; 6 field
// offsets; 12 branches; 8 indirect dispatches.
// direct calls: calls_only_worker_stream_read_block_005E1FD0, worker_stream_read_block, calls_only_clVfx__calls_only_clVfx, vfx_particle_buffer_helper_005E6ED0, texture_atlas_release_008A8A50, virtual_object_destroy
// guest globals: 8FCA36,943480,9434BC,A57ABC,EAF02C,EC2B58,EC2B60
// Lifted body: lift/005E4A60.c   facts: notes/facts/005E4A60.md
// ---------------------------------------------------------------------------
// 005E5150 - clVfxManager deleting destructor: run the teardown body, then
// (when bit 0 of the flag is set) account and free the object.
// NOTE: 0x5E5180 is catalogued as `clVfxManager__ctor`, but like the MSVC
// destructor convention it installs the class vtable while tearing the object
// down; the catalog name is kept for the call.
// @lift 005E5150
// @this ecx
// @class clVfxManager
// @branches 1
// @indirect 1
clVfxManager *clVfxManager__Release(clVfxManager *self, bool deleteThis)
{
    clVfxManager__ctor(self);                 // 0x5E5180: teardown body
    if (deleteThis & 1) {
        --g_liveBlockCount;                  // [0xEAF02C]
        using FreeFn = void (*)(void *);
        reinterpret_cast<FreeFn>(g_freeFn_943480)(self);   // [0x943480]
    }
    return self;
}
// ---------------------------------------------------------------------------
// 005E5180 clVfxManager__ctor   [summarized]
// difficulty medium; lifted body 84 lines; this=esi; 7 field
// offsets; 4 branches; 2 indirect dispatches.
// direct calls: bad_alloc__member_005E4620, clVfxManager__destroy
// guest globals: 8F4D83,943480,9B42E8,A101D0,A57ABC,EAF02C,EC3740
// Lifted body: lift/005E5180.c   facts: notes/facts/005E5180.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E5270 clVfxManager__init_tasks   [summarized]
// difficulty hard; lifted body 310 lines; this=ecx; 25 field
// offsets; 24 branches; 0 indirect dispatches.
// direct calls: clVfx__draw_context_create, set_field_0x264_005F46B0, operator_new, Bm3RequestResource__helper_008A89C0
// guest globals: 5E5780,5E57B0,5E57E0,5E5810,5E5840,5E5870,5E58A0,5E58D0,EAD0C0,EAF4B4,EC2B5C
// Lifted body: lift/005E5270.c   facts: notes/facts/005E5270.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E5620 clVfxManager__destroy   [summarized]
// difficulty medium; lifted body 85 lines; this=ecx; 1 field
// offsets; 6 branches; 2 indirect dispatches.
// direct calls: calls_only_clVfx__calls_only_clVfx, vfx_particle_buffer_free, registry_node_unlink_free, operator_delete_wrapper_005F43E0, string_and_string_array_dtor_005F4440, Texture__vtable_init_005F45C0, Texture__helper_005F49E0, texture_atlas_release_008A8A50, virtual_object_destroy
// guest globals: 943480,EAF02C,EC2A50,EC2B5C,EC2B60
// Lifted body: lift/005E5620.c   facts: notes/facts/005E5620.md
// ---------------------------------------------------------------------------
// 005E5720 - clVfxManager per-frame update: make sure the pool flag is
// initialised, then hand the frame time to the pool's update pass.
// @lift 005E5720
// @this esi
// @class clVfxManager
// @branches 2
// @indirect 0
// @delegated 0x3CC (clVfxPool flag, reached after esi is reloaded from +0x38)
void clVfxManager__update(clVfxManager *self, float deltaTime)
{
    if (self->flag_3C == 0)                          // +0x3C
        self->flag_3C = static_cast<uint8_t>(clVfxManager__helper_005E4FD0(self->pool));  // +0x38

    clVfxPool *pool = reinterpret_cast<clVfxPool *>(self->pool);  // +0x38
    if (pool->flag_3CC == 0)                         // +0x3CC
        clVfxManager__update_all(pool, &deltaTime);  // 0x5E4750
}
// 005E5760 - clVfxManager per-frame draw: draw the pool unless its flag is
// set. The stack argument is not read by this body.
// @lift 005E5760
// @this ecx
// @class clVfxManager
// @branches 1
// @indirect 0
void clVfxManager__draw(clVfxManager *self, int32_t /*unused*/)
{
    clVfxPool *pool = reinterpret_cast<clVfxPool *>(self->pool);  // +0x38
    if (pool->flag_3CC == 0)                         // +0x3CC
        clVfxManager__draw_all(pool);                // 0x5E4810
}
}
