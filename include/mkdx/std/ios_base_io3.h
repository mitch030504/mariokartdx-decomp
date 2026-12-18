#pragma once
// ---------------------------------------------------------------------------
// ios_base_io3.h - continuation of the ios_base reconstruction (B04-std).
// ---------------------------------------------------------------------------
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// --- out-of-batch callees ----------------------------------------------------
void *helper_num_get_00429700(void *self, void **out);   // 0x00429700
void sub_8B2F71(void *self, int arg);                     // 0x008B2F71
void sub_8B2F99(void *self, void *arg);                   // 0x008B2F99
void *msg_bad_cast_004BD8E0(void *locale);                // 0x004BD8E0
char *vcall_forward_slot7_004BBBF0(void *self, void *vbase, char byte40,
                                  int zero, void *locale); // 0x004BBBF0
void stl_runtime_004295A0(void *value);                    // 0x004295A0
void ios_base_epilogue_004BB123();                        // 0x004BB123
// --- this continuation ------------------------------------------------------
void helper_ios_base_004BAFC0(void *iosBase, int p0C);    // 0x004BAFC0
void helper_ios_base_006008B0(void *iosBase, int p0C);    // 0x006008B0
char *get_field_0x18_00600A80(void *self, void *vbase, char byte40,
                              int zero, void *locale);     // 0x00600A80
void mid_entry_of_00600A10_00600A13();                     // 0x00600A13
    }
}
