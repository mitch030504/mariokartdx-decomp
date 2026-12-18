#include "ios_base_io2.h"
namespace mkdx {
    namespace stdx {
namespace {

inline std::uint32_t rd32(const void *p)
{
    return *reinterpret_cast<const std::uint32_t *>(p);
}

inline std::uint8_t rd8(const void *p)
{
    return *reinterpret_cast<const std::uint8_t *>(p);
}

} // namespace
// ios_base helper: classifies the locale/facet link at [obj+4] (a byte flag at
// +0, a count at +0x1C compared with the argument, a count at +0x20 compared
// with zero) into a selector 1..3, then
//   1 -> 0x00600884,
//   2 -> builds a stringstream on the stack and formats through 0x006008B0,
//   3 -> tail-calls 0x0060088E with a vtable constant (0x009B5444; the
//        0x0099CEA0 alternative is unreachable because the selector is 1..3).
// The SEH frame and its state word are scaffolding, not reproduced.
// @lift 00600740
// @this ecx   (copied to esi; no field is accessed directly through ecx)
// @branches 6
// @indirect 0
void helper_ios_base_00600740(void *self, void *arg, void *obj)
{
    // SEH prolog at 0x008FE8FB is inlined scaffolding (no helper call).
    void *const argp = arg;
    char *const p = static_cast<char *>(obj);
    void *field = *reinterpret_cast<void **>(p + 4);

    int selector;
    if (rd8(field) != 0) {
        selector = 3;
    } else {
        const std::uint32_t count = rd32(static_cast<char *>(field) + 0x1C);
        const bool fits = count >= reinterpret_cast<std::uintptr_t>(argp);
        if (fits) {
            selector = 3;
        } else if (rd32(static_cast<char *>(field) + 0x20) != 0) {
            selector = 2;
        } else if (count == 0) {
            selector = 1;
        } else {
            selector = 2;
        }
    }

    if (selector == 1) {
        single_call_0060088E_00600884(self);          // 0x00600884
        return;
    }
    if (selector == 2) {
        // Build a stringstream, format through 0x006008B0 and destroy it.
        char stream[0xBC];
        basic_ios__vtable_init_004BB190(stream);       // 0x004BB190
        int built = ring_buffer_length_006006D0(obj);  // 0x006006D0
        char text[0xAC];
        void *p1 = iostream_state_buffer_copy(text, reinterpret_cast<void *>(0x009B5434)); // 0x004BD630
        helper_ios_base_006008B0(p1, reinterpret_cast<void *>(built)); // 0x006008B0
        iostream_state_buffer_copy(text, reinterpret_cast<void *>(0x009B5420)); // 0x004BD630
        helper_clFileSaveSystem_004BB2D0(stream);     // 0x004BB2D0  (ecx = stream, eax = self)
        char base[0x5C];
        basic_stringstream__vtable_init_004BB240(base); // 0x004BB240
        *reinterpret_cast<void **>(base) = g_vt_9447D4;
        sub_8B2DDB(base);                            // 0x008B2DDB
        ios_base__helper_00600893();                 // 0x00600893  (epilogue)
        return;
    }
    // selector == 3
    single_call_std_string_assignment__0060088E(self, reinterpret_cast<void *>(0x009B5444)); // 0x0060088E
    ios_base__helper_00600893();                     // 0x00600893  (epilogue)
}
    }
}
