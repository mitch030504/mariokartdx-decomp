// vfx5.h - B14-fx continuation 5, group `vfx`.
// New shapes of the 004D/005D/005E functions reconstructed in this slice.
#pragma once
#include <stdint.h>
#include "mkdx/fx/vfx3.h"

namespace mkdx::fx {

// 004D52A0 family: instance-record initializers (no flag argument).
void vfx_instance_record_init_004D52A0(VfxRecordInitOwner *self, int32_t index_a,
                                       int32_t index_b, VfxRecordInitSource *source);
void vfx_instance_record_init_004D57A0(VfxRecordInitOwner *self, int32_t index_a,
                                       int32_t index_b, VfxRecordInitSource *source);
void vfx_instance_record_init_004D5C90(VfxRecordInitOwner *self, int32_t index_a,
                                       int32_t index_b, VfxRecordInitSource *source);
void vfx_instance_record_init_004D65F0(VfxRecordInitOwner *self, int32_t index_a,
                                       int32_t index_b, VfxRecordInitSource *source);
void vfx_instance_record_init_004D6AF0(VfxRecordInitOwner *self, int32_t index_a,
                                       int32_t index_b, VfxRecordInitSource *source);

} // namespace mkdx::fx
