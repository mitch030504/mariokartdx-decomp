// network_chunk4l - B17-net continuation slice 4c3.
// 0x0070 network request configuration helper.
// Reconstructed from B17-net/lift/<VA>.c.
#include "mkdx/net/network_chunk4c3.h"
namespace mkdx {
    namespace net {
extern void json_serializer_strings_init(uint32_t object);  // 00707380
extern void msg_invalid_string_position_004047D0(void *string, uint32_t arg,
                                                 uint32_t zero, uint32_t minusOne);  // 004047D0
extern uint32_t helper_clHttpReq_CommonInfo_0047C710(void *dst, void *src);  // 0047C710
extern void helper_clHttpReq_CommonInfo_0047BA50(uint32_t object);  // 0047BA50
extern void std_vector_assign_14_0047B910(void *vector, uint32_t value);  // 0047B910
extern void clPlayData_JudgeData__destroy(uint32_t object);  // 007D00C0
extern void helper_clFrameUnionRival_0040FFC0(void *string, const char *text,
                                              uint32_t count);  // 0040FFC0
extern uint32_t wstring_equals_two_constants_00468520();  // 00468520
extern void stl_string_runtime_00469C50(void *out, const char *text,
                                        uint32_t mode);  // 00469C50
extern uint32_t msg_1812_00484360(void *self, const void *text, uint32_t a,
                                  uint32_t b, uint32_t c);  // 00484360
// @lift 00707A60
// @this ebx
// @class NetRequestObject2
// @branches 13
// @indirect 1
// @delegatedGlobals 0x00A57ABC
// @extra 0x0
//
// Network request configuration (ret 0x20, object [ebp+8] moved to EBX,
// eight stack arguments). It stores the four arguments at +0x1150/+0x1158/
// +0x115C, initialises the string at +0x117C, rebuilds the four 8-byte-element
// vectors at +0x1880/+0x1890/+0x18A0/+0x18B0, then builds a string at
// [ebp-0x2C] and submits it through 0x00484360 on the worker at +0x1148.
// The one indirect call is the free() import (0x00943480) on the heap string;
// the SEH frame (filter 0x009103A8) and /GS cookie are elided.
uint32_t configureNetworkRequest_00707A60(NetRequestObject2 *self, uint32_t arg1,
                                          uint32_t arg2, uint32_t arg3, uint32_t arg4,
                                          uint32_t arg5, uint32_t arg6, uint32_t arg7,
                                          uint32_t registerEcx, uint32_t registerEdx)
{

    json_serializer_strings_init(reinterpret_cast<uint32_t>(uintptr_t(self)));

    self->field_1158 = arg2;
    self->field_1150 = arg1;
    self->field_115C = arg3;
    msg_invalid_string_position_004047D0(reinterpret_cast<uint8_t *>(self) + 0x117C, arg4,
                                         0, 0xFFFFFFFFu);

    // vector rebuild at +0x1880
    if (self->field_1880 != self->field_1884) {
        self->field_1884 = helper_clHttpReq_CommonInfo_0047C710(
            reinterpret_cast<uint32_t *>(uintptr_t(self->field_1884)),
            reinterpret_cast<uint32_t *>(uintptr_t(self->field_1880)));
    }
    helper_clHttpReq_CommonInfo_0047BA50(arg5);
    if (self->field_1890 != self->field_1894) {
        self->field_1894 = helper_clHttpReq_CommonInfo_0047C710(
            reinterpret_cast<uint32_t *>(uintptr_t(self->field_1894)),
            reinterpret_cast<uint32_t *>(uintptr_t(self->field_1890)));
    }
    std_vector_assign_14_0047B910(&self->field_1890, arg6);

    // 8-byte element move loops: the source range is [end,end), so nothing is
    // copied and only the end pointer is rewritten.
    if (self->field_18A0 != self->field_18A4) {
        uint32_t *src = reinterpret_cast<uint32_t *>(uintptr_t(self->field_18A4));
        uint32_t *dst = reinterpret_cast<uint32_t *>(uintptr_t(self->field_18A0));
        const uint32_t *const end = src;
        while (src != end) {
            dst[0] = src[0];
            dst[1] = src[1];
            src += 2;
            dst += 2;
        }
        self->field_18A4 = reinterpret_cast<uint32_t>(uintptr_t(dst));
    }
    clPlayData_JudgeData__destroy(registerEcx);
    if (self->field_18B0 != self->field_18B4) {
        uint32_t *src = reinterpret_cast<uint32_t *>(uintptr_t(self->field_18B4));
        uint32_t *dst = reinterpret_cast<uint32_t *>(uintptr_t(self->field_18B0));
        const uint32_t *const end = src;
        while (src != end) {
            dst[0] = src[0];
            dst[1] = src[1];
            src += 2;
            dst += 2;
        }
        self->field_18B4 = reinterpret_cast<uint32_t>(uintptr_t(dst));
    }
    clPlayData_JudgeData__destroy(registerEdx);

    self->field_18 = 3;
    self->field_14 = 3;

    // String at [ebp-0x2C] built from 0x9B0E60 with count 0x13.
    uint32_t stringBlock[2] = {0, 0};
    uint32_t stringLength = 7;
    helper_clFrameUnionRival_0040FFC0(stringBlock, g_text_9B0E60, 0x13);
    if (arg7 != 0 && g_netSession != 0 && wstring_equals_two_constants_00468520() != 0)
        stl_string_runtime_00469C50(stringBlock, g_text_9B3404, 2);

    const void *const text = stringLength < 8 ? stringBlock
                                              : reinterpret_cast<const void *>(
                                                    uintptr_t(stringBlock[0]));
    const uint32_t result = msg_1812_00484360(reinterpret_cast<uint8_t *>(self) + 0x1148,
                                             text, 1, 1, arg7);

    if (stringLength >= 8) {
        const uint32_t heap = stringBlock[0];
        g_liveBlockCount -= 1;
        g_free(heap);
    }
    return result;
}
    }
}
