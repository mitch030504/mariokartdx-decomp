// ---------------------------------------------------------------------------
// intrusive.cpp - reconstructed glue sources, group "intrusive" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/intrusive.h"
namespace mkdx {
    namespace glue {
// 0x008D6150 - intrusive_list_splice_008D6150
// symbol-map: likely
// Splices an intrusive list node into the global list at [0xEAFB50]+0xC and relinks the removed
//   node.
// @lift 008D6150
// @this ecx
// @branches 5
// @indirect 0
uint32_t intrusive_list_splice_008D6150(uint32_t in_eax, uint32_t self)
{
    if (field<uint32_t>(self, 0x8) == 0) {
        if (field<uint32_t>(g_00EAFB50, 0xc) != 0) {
            field<uint32_t>(field<uint32_t>(g_00EAFB50, 0xc), 0x8) = self;
            field<uint32_t>(self, 0xc) = field<uint32_t>(g_00EAFB50, 0xc);
        }
        field<uint32_t>(g_00EAFB50, 0xc) = self;
        field<uint32_t>(self, 0x8) = g_00EAFB50;
    }
    if (field<uint32_t>(in_eax, 0xc) != 0) {
        field<uint32_t>(field<uint32_t>(in_eax, 0xc), 0x8) = field<uint32_t>(in_eax, 0x8);
    }
    if (field<uint32_t>(in_eax, 0x8) != 0) {
        field<uint32_t>(field<uint32_t>(in_eax, 0x8), 0xc) = field<uint32_t>(in_eax, 0xc);
    }
    field<uint32_t>(in_eax, 0xc) = 0;
    field<uint32_t>(in_eax, 0x8) = 0;
    if (field<uint32_t>(self, 0xc) != 0) {
        field<uint32_t>(field<uint32_t>(self, 0xc), 0x8) = in_eax;
        field<uint32_t>(in_eax, 0xc) = field<uint32_t>(self, 0xc);
    }
    field<uint32_t>(self, 0xc) = in_eax;
    field<uint32_t>(in_eax, 0x8) = self;
    field<uint32_t>(in_eax, 0x20) = self;
    return 0;
}
    }
}
