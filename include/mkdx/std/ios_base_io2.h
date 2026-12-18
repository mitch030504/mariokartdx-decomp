#pragma once
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// ios_base helper that inspects the locale/facet link at [obj+4] and builds a
// diagnostic string.  Field roles beyond the offsets are not established.
void __EH_prolog3_GS(std::uint32_t frame, void *handler); // 0x008C6EC5
void basic_ios__vtable_init_004BB190(void *self);                       // 0x004BB190
void basic_stringstream__vtable_init_004BB240(void *self);              // 0x004BB240
void helper_clFileSaveSystem_004BB2D0(void *self);                      // 0x004BB2D0
void *iostream_state_buffer_copy(void *dst, const void *src);          // 0x004BD630
int ring_buffer_length_006006D0(void *self);                            // 0x006006D0
void single_call_0060088E_00600884(void *self);                         // 0x00600884
void single_call_std_string_assignment__0060088E(void *self, void *vtable); // 0x0060088E
void helper_ios_base_006008B0(void *a, void *b);                        // 0x006008B0
void ios_base__helper_00600893(void);                                   // 0x00600893
void sub_8B2DDB(void *object);                                          // 0x008B2DDB
// This continuation.
void helper_ios_base_00600740(void *self, void *arg, void *obj); // 0x00600740
    }
}
