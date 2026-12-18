#include "ios_base_io3.h"
namespace mkdx {
    namespace stdx {
namespace {

// Member of a virtual base: the object's first word is the vbtable pointer,
// vbtable[1] the (signed) offset of the virtual base from this subobject.
inline char *vbase_address(void *obj)
{
    void **vbtable = *reinterpret_cast<void ***>(obj);
    const std::ptrdiff_t vbaseOffset =
        reinterpret_cast<std::ptrdiff_t>(vbtable[1]);
    return static_cast<char *>(obj) + vbaseOffset;
}

inline void *vbase_member(void *obj, std::ptrdiff_t memberOffset)
{
    return *reinterpret_cast<void **>(vbase_address(obj) + memberOffset);
}

} // namespace
// ios_base locale initializer: releases the locale at the virtual-base member
// +0x38, installs a fresh locale copy (0x00429700 + 0x004BD8E0), and forwards
// to 0x004BBBF0 (vcall slot 7) with the virtual-base address and the byte at
// +0x40.  Ends by jumping to the shared epilogue 0x004BB123.  p0C is loaded
// into edx before the forwarding call (argument register, not modelled).
// The SEH frame (handler 0x008FB522, cookie at [ebp-0xC]) is scaffolding.
// @lift 004BAFC0
// @branches 8
// @indirect 2
void helper_ios_base_004BAFC0(void *iosBase, int p0C)
{
    int state = 0;                                 // [ebp-0x14] EH state

    void *locale = vbase_member(iosBase, 0x38);
    if (locale != nullptr) {
        void **vptr = *reinterpret_cast<void ***>(locale);
        typedef void (*release_fn)(void *);
        reinterpret_cast<release_fn>(vptr[1])(locale); // [vptr+4]
    }

    if (vbase_member(iosBase, 0x0C) == nullptr) {
        void *p = vbase_member(iosBase, 0x3C);
        if (p != nullptr)
            stl_runtime_004295A0(p);               // 0x004295A0 (argument in esi)
    }

    void *localeCopy = nullptr;                    // [ebp-0x18]
    helper_num_get_00429700(vbase_address(iosBase), &localeCopy); // 0x00429700
    void *const facetHolder = msg_bad_cast_004BD8E0(localeCopy); // 0x004BD8E0

    // Ref-counted release of the locale copy (the 0x0042A0D0 idiom).
    if (localeCopy != nullptr) {
        void *local = nullptr;                     // [ebp-0x1C]
        sub_8B2F71(&local, 0);                      // 0x008B2F71
        std::uint32_t &refs = *reinterpret_cast<std::uint32_t *>(
            static_cast<char *>(localeCopy) + 4);
        if (refs != 0 && refs < 0xFFFFFFFFu)
            --refs;
        void *last = (refs == 0) ? localeCopy : nullptr;
        sub_8B2F99(&local, last);                   // 0x008B2F99
        if (last) {
            void **vptr = *reinterpret_cast<void ***>(last);
            typedef void (*destroy_fn)(void *, int);
            reinterpret_cast<destroy_fn>(vptr[0])(last, 1);
        }
    }

    const char byte40 = *(vbase_address(iosBase) + 0x40);
    char flag = 0;                                 // [ebp-0x30]
    char *const result = vcall_forward_slot7_004BBBF0(
        facetHolder, vbase_address(iosBase), byte40, 0, locale); // 0x004BBBF0
    if (*result != 0)
        state = 4;

    (void)flag;
    (void)p0C;
    (void)state;
    ios_base_epilogue_004BB123();                   // 0x004BB123
}
// Twin of 0x004BAFC0 for the second ios_base virtual-base layout: same
// release/install sequence, forwarding through 0x00600A80 and ending at the
// epilogue entry 0x00600A13.  SEH handler 0x008FC902.  p0C travels in edx.
// @lift 006008B0
// @branches 8
// @indirect 2
void helper_ios_base_006008B0(void *iosBase, int p0C)
{
    int state = 0;                                 // [ebp-0x14] EH state

    void *locale = vbase_member(iosBase, 0x38);
    if (locale != nullptr) {
        void **vptr = *reinterpret_cast<void ***>(locale);
        typedef void (*release_fn)(void *);
        reinterpret_cast<release_fn>(vptr[1])(locale); // [vptr+4]
    }

    if (vbase_member(iosBase, 0x0C) == nullptr) {
        void *p = vbase_member(iosBase, 0x3C);
        if (p != nullptr)
            stl_runtime_004295A0(p);               // 0x004295A0 (argument in esi)
    }

    void *localeCopy = nullptr;                    // [ebp-0x18]
    helper_num_get_00429700(vbase_address(iosBase), &localeCopy); // 0x00429700
    void *const facetHolder = msg_bad_cast_004BD8E0(localeCopy); // 0x004BD8E0

    if (localeCopy != nullptr) {
        void *local = nullptr;                     // [ebp-0x1C]
        sub_8B2F71(&local, 0);                      // 0x008B2F71
        std::uint32_t &refs = *reinterpret_cast<std::uint32_t *>(
            static_cast<char *>(localeCopy) + 4);
        if (refs != 0 && refs < 0xFFFFFFFFu)
            --refs;
        void *last = (refs == 0) ? localeCopy : nullptr;
        sub_8B2F99(&local, last);                   // 0x008B2F99
        if (last) {
            void **vptr = *reinterpret_cast<void ***>(last);
            typedef void (*destroy_fn)(void *, int);
            reinterpret_cast<destroy_fn>(vptr[0])(last, 1);
        }
    }

    const char byte40 = *(vbase_address(iosBase) + 0x40);
    char flag = 0;                                 // [ebp-0x30]
    char *const result = get_field_0x18_00600A80(
        facetHolder, vbase_address(iosBase), byte40, 0, locale); // 0x00600A80
    if (*result != 0)
        state = 4;

    (void)flag;
    (void)p0C;
    (void)state;
    mid_entry_of_00600A10_00600A13();               // 0x00600A13
}
    }
}
