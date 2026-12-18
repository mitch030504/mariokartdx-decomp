// ---------------------------------------------------------------------------
// contents.cpp - reconstructed glue sources, group "contents" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/contents.h"
namespace mkdx {
    namespace glue {
// 0x007B5DD0 - contents_manager_cmd1_007B5DD0
// symbol-map: likely
// contents-manager command 1 handler
// @lift 007B5DD0
// @branches 2
// @indirect 2
uint32_t contents_manager_cmd1_007B5DD0(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r7;
    if (field<uint32_t>(in_edi, 0x108) != 1) {
        r7 = invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x90), 0x18), field<uint32_t>(in_edi, 0x104), in_esi);
        if (r7 == 1) {
            invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x90), 0x14), field<uint32_t>(in_edi, 0x104), 2);
        }
        field<uint32_t>(in_edi, 0x10c) = 1;
    }
    return guest_undefined();
}
// 0x007B5E20 - contents_manager_cmd2_007B5E20
// symbol-map: likely
// contents-manager command 2 handler
// @lift 007B5E20
// @branches 2
// @indirect 2
uint32_t contents_manager_cmd2_007B5E20(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r7;
    if (field<uint32_t>(in_edi, 0x108) != 2) {
        r7 = invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x90), 0x18), field<uint32_t>(in_edi, 0x104), in_esi);
        if (r7 == 1) {
            invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x90), 0x14), field<uint32_t>(in_edi, 0x104), 2);
        }
        field<uint32_t>(in_edi, 0x10c) = 2;
    }
    return guest_undefined();
}
// 0x007B5E70 - contents_manager_cmd3_007B5E70
// symbol-map: likely
// contents-manager command 3 handler
// @lift 007B5E70
// @branches 2
// @indirect 2
uint32_t contents_manager_cmd3_007B5E70(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r7;
    if (field<uint32_t>(in_edi, 0x108) != 3) {
        r7 = invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x90), 0x18), field<uint32_t>(in_edi, 0x104), in_esi);
        if (r7 == 1) {
            invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x90), 0x14), field<uint32_t>(in_edi, 0x104), 2);
        }
        field<uint32_t>(in_edi, 0x10c) = 3;
    }
    return guest_undefined();
}
    }
}
