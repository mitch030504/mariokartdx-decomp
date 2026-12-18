// vfx13_load_tables.cpp - B14-fx continuation 13, group `vfx`.
// 005E2790 / 005E2D40 / 005E31B0: the three clVfxManager table loaders called by
// 005E2060. They share one template: for every item of the source table, check
// it through [0xEC2B30]/[0xEC2B34], build the item's path strings, allocate and
// register the object, upload it and push it into the manager's vector.
#include "mkdx/fx/vfx13.h"
#include "mkdx/fx/vfx12.h"
#include "mkdx/fx/guest/vfx.h"
namespace mkdx::fx {
namespace {

// The interface at [0xEC2B30] / [0xEC2B34]: only its vtable is used.
struct VfxTableInterface {
    void **vtable_00;          // +0x00
};

// Virtual slot 1 of a guest object with the object in ECX.
inline uint32_t table_vtable_slot1(void *object)
{
    void **vtable = *reinterpret_cast<void ***>(object);
    using Slot = uint32_t (*)(void *);
    return reinterpret_cast<Slot>(vtable[1])(object);
}

// A wide string's buffer: inline when the capacity is < 8, else the heap
// pointer stored in [0].
template <typename WString>
inline wchar_t *wstring_buffer(WString &s)
{
    return s.capacity_14 < 8 ? reinterpret_cast<wchar_t *>(s.buffer_00)
                             : *reinterpret_cast<wchar_t **>(s.buffer_00);
}

inline uint32_t wstring_length(const wchar_t *s)
{
    uint32_t n = 0;
    while (s[n] != L'\0')
        ++n;
    return n;
}

template <typename WString>
inline void reset_wstring(WString &s)
{
    s.capacity_14 = 7;
    s.size_10 = 0;
    *reinterpret_cast<uint16_t *>(s.buffer_00) = 0;
}

} // namespace
// ---------------------------------------------------------------------------
// 005E2790 clVfxManager__load_texture_table_005E2790   [reconstructed]
// ECX = source table (ESI), [ebp+8] = manager; ret 4, returns AL.
// The SEH frame (handler g_8FECD5), the try levels and the stack cookie
// (g_A57ABC) are compiler bookkeeping and are not reconstructed.
//
// For i in [0, src->count_10):
//   item = *(uint32_t *)((uint8_t *)src + src->field_18 + src->offset_9C + i*4)
//          + src + src->field_98;
//   if ([0xEC2B30]->vtable[0x10](item) != 0) continue;
//   build base [ebp-0x48] = L"..."(0x9B4230, 0x10), full path [ebp-0x10C]
//   (008060B0), basename [ebp-0x2C]; release the two temporaries;
//   object = [0x943374](0x1B0); on failure the allocator registration runs
//   ([0x94365C], [0x9434CC], [0x943658]); handle = 005F4C80(object);
//   build [ebp-0x64] = L"..."(0x9B4254, 4) and [ebp-0x9C] = item;
//   ok = 005F4EA0(&[ebp-0x9C], &[ebp-0x2C], handle, &[ebp-0x64]);
//   if ok: push handle into the vector at manager+0x04 (005E3E10 on growth)
//          and [0xEC2B30]->vtable[1](item, handle);
//   else:  build [ebp-0xB8] = L"..."(0x9B4260, 4) and [ebp-0x80] = item;
//          ok2 = 005F4EA0(&[ebp-0x80], &[ebp-0x2C], handle, &[ebp-0xB8]);
//          if ok2: 005E3DB0(&object), [0xEC2B30]->vtable[1](item, handle);
//          else: 0089A260(&[ebp-0xF0], item), 0089A260(&[ebp-0xD4], name),
//                handle->vtable[0](handle, 1), release the temporaries.
// @lift 005E2790
// @this esi   (esi = the incoming ecx, the source table; the manager is reloaded into esi at 005E2A72)
// @class VfxTableSourceA
// @branches 28
// @indirect 17
bool clVfxManager__load_texture_table_005E2790(VfxTableSourceA *src,
                                               VfxBmslnManager *manager)
{
    // SEH handler installed at entry: g_8FECD5 (not reconstructed).
    VfxWString base_48;  // [ebp-0x48]
    VfxWString full_10C; // [ebp-0x10C]
    VfxWString name_2C;  // [ebp-0x2C]
    VfxWString arg_64;   // [ebp-0x64]
    VfxWString item_9C;  // [ebp-0x9C]
    VfxWString arg_B8;   // [ebp-0xB8]
    VfxWString item_80;  // [ebp-0x80]
    uint32_t object_114 = 0;   // [ebp-0x114]
    uint32_t handle_118 = 0;   // [ebp-0x118]
    bool loaded = false;

    // The wstring release: free the heap buffer through [0x943480] and
    // decrement the live-block counter first.
    auto release = [](VfxWString &s) {
        if (s.capacity_14 >= 8) {
            --*reinterpret_cast<int32_t *>(&g_liveBlockCount);
            reinterpret_cast<void (*)(void *)>(g_freeFn_943480)(
                *reinterpret_cast<void **>(s.buffer_00));
        }
    };

    uint32_t count = src->count_10;                                 // +0x10
    for (uint32_t i = 0; i != count; ++i) {
        uint8_t *array = reinterpret_cast<uint8_t *>(src) +
                         src->field_18 + src->offset_9C;            // +0x18 +0x9C
        uint32_t item = *reinterpret_cast<uint32_t *>(array + i * 4);
        item += reinterpret_cast<uint32_t>(src);
        item += src->field_98;                                      // +0x98

        VfxTableInterface *iface =
            reinterpret_cast<VfxTableInterface *>(g_EC2B30);
        if (reinterpret_cast<uint8_t (*)(void *, uint32_t)>(
                iface->vtable_00[0x10 / 4])(iface, item) != 0)
            continue;

        // 005E281E: base_48 = L"..." (0x9B4230, 0x10).
        *reinterpret_cast<uint16_t *>(base_48.buffer_00) = 0;
        base_48.capacity_14 = 7;
        base_48.size_10 = 0;
        guest::helper_clFrameUnionRival_0040FFC0(
            &base_48, reinterpret_cast<const wchar_t *>(&g_9B4230), 0x10);

        // 005E2841: full = base path + base_48.
        guest::clVfxManager__helper_008060B0(&full_10C, &base_48);

        // 005E2871: name = basename of full.
        wchar_t *full_buffer = wstring_buffer(full_10C);
        uint32_t length = wstring_length(full_buffer);
        *reinterpret_cast<uint16_t *>(name_2C.buffer_00) = 0;
        name_2C.capacity_14 = 7;
        name_2C.size_10 = 0;
        guest::helper_clFrameUnionRival_0040FFC0(&name_2C, full_buffer,
                                                length);

        // 005E2891: release full.
        release(full_10C);
        reset_wstring(full_10C);

        // 005E28CE: release base_48.
        release(base_48);

        // 005E28EF: the 0x1B0-byte object.
        void *object = reinterpret_cast<void *>(static_cast<uintptr_t>(
            reinterpret_cast<uint32_t (*)(uint32_t)>(g_943374)(0x1B0)));
        if (object == nullptr) {
            // Allocation failure path: the allocator's registration.
            reinterpret_cast<void (*)(uint32_t, uint32_t)>(g_94365C)(0, 0);
            reinterpret_cast<void (*)(void *, void *, uint32_t, uint32_t)>(
                g_9434CC)(reinterpret_cast<void *>(&g_EAB8A0),
                          reinterpret_cast<void *>(&g_A10178), 0x1B0,
                          static_cast<uint32_t>(g_liveBlockCount));
            reinterpret_cast<void (*)(uint32_t, void *, void *, uint32_t)>(
                g_943658)(0, reinterpret_cast<void *>(&g_EAB8A0),
                          reinterpret_cast<void *>(&g_A10168), 0x51000);
        }
        object_114 = reinterpret_cast<uint32_t>(object);

        if (object != nullptr) {
            handle_118 = static_cast<uint32_t>(
                guest::HandleBase__vtable_init_005F4C80(object));
        } else {
            handle_118 = 0;
        }

        // 005E2974: arg_64 = L"..." (0x9B4254, 4).
        *reinterpret_cast<uint16_t *>(arg_64.buffer_00) = 0;
        arg_64.capacity_14 = 7;
        arg_64.size_10 = 0;
        guest::helper_clFrameUnionRival_0040FFC0(
            &arg_64, reinterpret_cast<const wchar_t *>(&g_9B4254), 4);

        // 005E29BD: item_9C = item string.
        wchar_t *item_buffer = reinterpret_cast<wchar_t *>(item);
        uint32_t item_length = wstring_length(item_buffer);
        *reinterpret_cast<uint16_t *>(item_9C.buffer_00) = 0;
        item_9C.capacity_14 = 7;
        item_9C.size_10 = 0;
        guest::helper_clFrameUnionRival_0040FFC0(&item_9C, item_buffer,
                                                item_length);

        // 005E29DC: 005F4EA0(ECX = &item_9C, EDX = &name_2C, handle, &arg_64).
        uint8_t ok = static_cast<uint8_t>(
            guest::effect_texture_upload(&item_9C, &name_2C, handle_118,
                                         &arg_64));

        if (ok != 0) {
            // 005E2A72: push_back(handle) into manager+0x04.
            VfxManagerVectorView *vec =
                reinterpret_cast<VfxManagerVectorView *>(manager);
            void **end_holder = reinterpret_cast<void **>(&vec->end_08);
            void **begin = reinterpret_cast<void **>(&vec->begin_04); // +0x04
            void **end = reinterpret_cast<void **>(&vec->end_08);     // +0x08
            void **cap = reinterpret_cast<void **>(&vec->cap_0C);     // +0x0C
            if (reinterpret_cast<uint8_t *>(end) <
                    reinterpret_cast<uint8_t *>(&object_114) ||
                reinterpret_cast<uint8_t *>(begin) >
                    reinterpret_cast<uint8_t *>(&object_114)) {
                if (end == cap) {
                    guest::std_vector_length_error_005E3E10(begin);
                    end = reinterpret_cast<void **>(
                        &manager->field_00) + 2;
                }
                if (*end != nullptr)
                    *end = reinterpret_cast<void *>(
                        static_cast<uintptr_t>(handle_118));
                *end_holder = reinterpret_cast<void *>(
                    reinterpret_cast<uint8_t *>(end) + 4);
            } else {
                if (end == cap) {
                    guest::std_vector_length_error_005E3E10(begin);
                    end = reinterpret_cast<void **>(
                        &manager->field_00) + 2;
                }
                uint32_t offset =
                    static_cast<uint32_t>(
                        reinterpret_cast<uint8_t *>(&object_114) -
                        reinterpret_cast<uint8_t *>(begin)) >> 2;
                if (*end != nullptr)
                    *end = begin[offset];
                *end_holder = reinterpret_cast<void *>(
                    reinterpret_cast<uint8_t *>(end) + 4);
            }
            // 005E2AD9: [0xEC2B30]->vtable[1](item, handle).
            VfxTableInterface *iface2 =
                reinterpret_cast<VfxTableInterface *>(g_EC2B30);
            reinterpret_cast<void (*)(void *, uint32_t, uint32_t)>(
                (*reinterpret_cast<void ***>(iface2))[1])(
                iface2, item, handle_118);
            loaded = true;
        } else {
            // 005E2AFB: arg_B8 = L"..." (0x9B4260, 4).
            *reinterpret_cast<uint16_t *>(arg_B8.buffer_00) = 0;
            arg_B8.capacity_14 = 7;
            arg_B8.size_10 = 0;
            guest::helper_clFrameUnionRival_0040FFC0(
                &arg_B8, reinterpret_cast<const wchar_t *>(&g_9B4260), 4);

            wchar_t *item_buffer2 = reinterpret_cast<wchar_t *>(item);
            uint32_t item_length2 = wstring_length(item_buffer2);
            *reinterpret_cast<uint16_t *>(item_80.buffer_00) = 0;
            item_80.capacity_14 = 7;
            item_80.size_10 = 0;
            guest::helper_clFrameUnionRival_0040FFC0(&item_80, item_buffer2,
                                                    item_length2);

            uint8_t ok2 = static_cast<uint8_t>(
                guest::effect_texture_upload(&item_80, &name_2C, handle_118,
                                             &arg_B8));
            if (ok2 != 0) {
                // 005E2BE7: 005E3DB0(&object).
                guest::vfx_cache_insert(&object_114);
                VfxTableInterface *iface3 =
                    reinterpret_cast<VfxTableInterface *>(g_EC2B30);
                reinterpret_cast<void (*)(void *, uint32_t, uint32_t)>(
                    (*reinterpret_cast<void ***>(iface3))[1])(
                    iface3, item, handle_118);
                loaded = true;
            } else {
                // 005E2C14: 0089A260(&[ebp-0xF0], item);
                // 0089A260(&[ebp-0xD4], object->+0x30 name);
                VfxWString a_F0, b_D4;
                guest::alias_of_uses_crt_0089A130_0089A260(&a_F0, item);
                uint32_t named = *reinterpret_cast<uint32_t*>(object_114);
                wchar_t *obj_name = wstring_buffer(
                    *reinterpret_cast<VfxWString *>(named + 0x30));
                guest::alias_of_uses_crt_0089A130_0089A260(&b_D4, obj_name);
                if (handle_118 != 0) {
                    void **obj = *reinterpret_cast<void ***>(
                        static_cast<uintptr_t>(handle_118));
                    reinterpret_cast<void (*)(void *, int32_t)>(
                        obj[0])(reinterpret_cast<void *>(
                                    static_cast<uintptr_t>(handle_118)), 1);
                }
                release(a_F0);
                release(b_D4);
            }
        }

        // 005E2CC9: release the temporaries.
        release(name_2C);
        reset_wstring(name_2C);
    }

    // 005E2D2D: KEEP_security_check_cookie(g_A57ABC ^ ebp).
    guest::KEEP_security_check_cookie(g_A57ABC);
    return loaded;
}
// ---------------------------------------------------------------------------
// 005E31B0 clVfxManager__load_model_texture_table_005E31B0   [reconstructed]
// ECX = source table (ESI), [ebp+8] = manager; ret 4, returns AL.
// Same template as 005E2790 with count_30/field_38, interface [0xEC2B30],
// vector at manager+0x04 and the L"..." literals 0x9B4254, 0x9B4260, 0x9B426C.
// @lift 005E31B0
// @this esi   (esi = the incoming ecx, the source table)
// @class VfxTableSourceC
// @branches 28
// @indirect 17
bool clVfxManager__load_model_texture_table_005E31B0(VfxTableSourceC *src,
                                                     VfxBmslnManager *manager)
{
    // SEH handler installed at entry: g_8FECD5 (not reconstructed).
    VfxWString base_48;
    VfxWString full_10C;
    VfxWString name_2C;
    VfxWString arg_64;
    VfxWString item_9C;
    VfxWString arg_B8;
    VfxWString item_80;
    uint32_t object_114 = 0;
    uint32_t handle_118 = 0;
    bool loaded = false;

    // The wstring release: free the heap buffer through [0x943480] and
    // decrement the live-block counter first.
    auto release = [](VfxWString &s) {
        if (s.capacity_14 >= 8) {
            --*reinterpret_cast<int32_t *>(&g_liveBlockCount);
            reinterpret_cast<void (*)(void *)>(g_freeFn_943480)(
                *reinterpret_cast<void **>(s.buffer_00));
        }
    };

    uint32_t count = src->count_30;                                 // +0x30
    for (uint32_t i = 0; i != count; ++i) {
        uint8_t *array = reinterpret_cast<uint8_t *>(src) +
                         src->field_38 + src->offset_9C;            // +0x38 +0x9C
        uint32_t item = *reinterpret_cast<uint32_t *>(array + i * 4);
        item += reinterpret_cast<uint32_t>(src);
        item += src->field_98;                                      // +0x98

        VfxTableInterface *iface =
            reinterpret_cast<VfxTableInterface *>(g_EC2B30);
        if (reinterpret_cast<uint8_t (*)(void *, uint32_t)>(
                iface->vtable_00[0x10 / 4])(iface, item) != 0)
            continue;

        *reinterpret_cast<uint16_t *>(base_48.buffer_00) = 0;
        base_48.capacity_14 = 7;
        base_48.size_10 = 0;
        guest::helper_clFrameUnionRival_0040FFC0(
            &base_48, reinterpret_cast<const wchar_t *>(&g_9B4254), 4);

        guest::clVfxManager__helper_008060B0(&full_10C, &base_48);

        wchar_t *full_buffer = wstring_buffer(full_10C);
        uint32_t length = wstring_length(full_buffer);
        *reinterpret_cast<uint16_t *>(name_2C.buffer_00) = 0;
        name_2C.capacity_14 = 7;
        name_2C.size_10 = 0;
        guest::helper_clFrameUnionRival_0040FFC0(&name_2C, full_buffer,
                                                length);

        release(full_10C);
        reset_wstring(full_10C);
        release(base_48);

        void *object = reinterpret_cast<void *>(static_cast<uintptr_t>(
            reinterpret_cast<uint32_t (*)(uint32_t)>(g_943374)(0x1B0)));
        if (object == nullptr) {
            reinterpret_cast<void (*)(uint32_t, uint32_t)>(g_94365C)(0, 0);
            reinterpret_cast<void (*)(void *, void *, uint32_t, uint32_t)>(
                g_9434CC)(reinterpret_cast<void *>(&g_EAB8A0),
                          reinterpret_cast<void *>(&g_A10178), 0x1B0,
                          static_cast<uint32_t>(g_liveBlockCount));
            reinterpret_cast<void (*)(uint32_t, void *, void *, uint32_t)>(
                g_943658)(0, reinterpret_cast<void *>(&g_EAB8A0),
                          reinterpret_cast<void *>(&g_A10168), 0x51000);
        }
        object_114 = reinterpret_cast<uint32_t>(object);

        if (object != nullptr) {
            handle_118 = static_cast<uint32_t>(
                guest::HandleBase__vtable_init_005F4C80(object));
        } else {
            handle_118 = 0;
        }

        *reinterpret_cast<uint16_t *>(arg_64.buffer_00) = 0;
        arg_64.capacity_14 = 7;
        arg_64.size_10 = 0;
        guest::helper_clFrameUnionRival_0040FFC0(
            &arg_64, reinterpret_cast<const wchar_t *>(&g_9B4260), 4);

        wchar_t *item_buffer = reinterpret_cast<wchar_t *>(item);
        uint32_t item_length = wstring_length(item_buffer);
        *reinterpret_cast<uint16_t *>(item_9C.buffer_00) = 0;
        item_9C.capacity_14 = 7;
        item_9C.size_10 = 0;
        guest::helper_clFrameUnionRival_0040FFC0(&item_9C, item_buffer,
                                                item_length);

        uint8_t ok = static_cast<uint8_t>(
            guest::effect_texture_upload(&item_9C, &name_2C, handle_118,
                                         &arg_64));

        if (ok != 0) {
            VfxManagerVectorView *vec =
                reinterpret_cast<VfxManagerVectorView *>(manager);
            void **end_holder = reinterpret_cast<void **>(&vec->end_08);
            void **begin = reinterpret_cast<void **>(&vec->begin_04); // +0x04
            void **end = reinterpret_cast<void **>(&vec->end_08);     // +0x08
            void **cap = reinterpret_cast<void **>(&vec->cap_0C);     // +0x0C
            if (reinterpret_cast<uint8_t *>(end) <
                    reinterpret_cast<uint8_t *>(&object_114) ||
                reinterpret_cast<uint8_t *>(begin) >
                    reinterpret_cast<uint8_t *>(&object_114)) {
                if (end == cap) {
                    guest::std_vector_length_error_005E3E10(begin);
                    end = reinterpret_cast<void **>(
                        &manager->field_00) + 2;
                }
                if (*end != nullptr)
                    *end = reinterpret_cast<void *>(
                        static_cast<uintptr_t>(handle_118));
                *end_holder = reinterpret_cast<void *>(
                    reinterpret_cast<uint8_t *>(end) + 4);
            } else {
                if (end == cap) {
                    guest::std_vector_length_error_005E3E10(begin);
                    end = reinterpret_cast<void **>(
                        &manager->field_00) + 2;
                }
                uint32_t offset =
                    static_cast<uint32_t>(
                        reinterpret_cast<uint8_t *>(&object_114) -
                        reinterpret_cast<uint8_t *>(begin)) >> 2;
                if (*end != nullptr)
                    *end = begin[offset];
                *end_holder = reinterpret_cast<void *>(
                    reinterpret_cast<uint8_t *>(end) + 4);
            }
            VfxTableInterface *iface2 =
                reinterpret_cast<VfxTableInterface *>(g_EC2B30);
            reinterpret_cast<void (*)(void *, uint32_t, uint32_t)>(
                (*reinterpret_cast<void ***>(iface2))[1])(
                iface2, item, handle_118);
            loaded = true;
        } else {
            *reinterpret_cast<uint16_t *>(arg_B8.buffer_00) = 0;
            arg_B8.capacity_14 = 7;
            arg_B8.size_10 = 0;
            guest::helper_clFrameUnionRival_0040FFC0(
                &arg_B8, reinterpret_cast<const wchar_t *>(&g_9B426C), 4);

            wchar_t *item_buffer2 = reinterpret_cast<wchar_t *>(item);
            uint32_t item_length2 = wstring_length(item_buffer2);
            *reinterpret_cast<uint16_t *>(item_80.buffer_00) = 0;
            item_80.capacity_14 = 7;
            item_80.size_10 = 0;
            guest::helper_clFrameUnionRival_0040FFC0(&item_80, item_buffer2,
                                                    item_length2);

            uint8_t ok2 = static_cast<uint8_t>(
                guest::effect_texture_upload(&item_80, &name_2C, handle_118,
                                             &arg_B8));
            if (ok2 != 0) {
                guest::vfx_cache_insert(&object_114);
                VfxTableInterface *iface3 =
                    reinterpret_cast<VfxTableInterface *>(g_EC2B30);
                reinterpret_cast<void (*)(void *, uint32_t, uint32_t)>(
                    (*reinterpret_cast<void ***>(iface3))[1])(
                    iface3, item, handle_118);
                loaded = true;
            } else {
                VfxWString a_F0, b_D4;
                guest::alias_of_uses_crt_0089A130_0089A260(&a_F0, item);
                uint32_t named = *reinterpret_cast<uint32_t*>(object_114);
                wchar_t *obj_name = wstring_buffer(
                    *reinterpret_cast<VfxWString *>(named + 0x30));
                guest::alias_of_uses_crt_0089A130_0089A260(&b_D4, obj_name);
                if (handle_118 != 0) {
                    void **obj = *reinterpret_cast<void ***>(
                        static_cast<uintptr_t>(handle_118));
                    reinterpret_cast<void (*)(void *, int32_t)>(
                        obj[0])(reinterpret_cast<void *>(
                                    static_cast<uintptr_t>(handle_118)), 1);
                }
                release(a_F0);
                release(b_D4);
            }
        }

        release(name_2C);
        reset_wstring(name_2C);
    }

    guest::KEEP_security_check_cookie(g_A57ABC);
    return loaded;
}
// ---------------------------------------------------------------------------
// 005E2D40 clVfxManager__load_model_table_005E2D40   [reconstructed]
// ECX = source table (ESI), [ebp+8] = manager; ret 4, returns AL.
// Same template as 005E2790 with count_20/field_28, interface [0xEC2B34],
// vector at manager+0x14, allocator size 0x58, the L"..." literals 0x9B426C and
// 0x9B428C, and the model upload path (005EDC70 / 005EDE10) instead of the
// texture upload.
// @lift 005E2D40
// @this esi   (esi = the incoming ecx, the source table)
// @class VfxTableSourceB
// @branches 24
// @indirect 14
bool clVfxManager__load_model_table_005E2D40(VfxTableSourceB *src,
                                             VfxBmslnManager *manager)
{
    // SEH handler installed at entry: g_8FED4F (not reconstructed).
    VfxWString base_48;
    VfxWString full_E8;
    VfxWString name_2C;
    VfxWString arg_64;
    uint32_t object_E0 = 0;
    uint32_t handle_118 = 0;
    bool loaded = false;

    // The wstring release: free the heap buffer through [0x943480] and
    // decrement the live-block counter first.
    auto release = [](VfxWString &s) {
        if (s.capacity_14 >= 8) {
            --*reinterpret_cast<int32_t *>(&g_liveBlockCount);
            reinterpret_cast<void (*)(void *)>(g_freeFn_943480)(
                *reinterpret_cast<void **>(s.buffer_00));
        }
    };

    uint32_t count = src->count_20;                                 // +0x20
    for (uint32_t i = 0; i != count; ++i) {
        uint8_t *array = reinterpret_cast<uint8_t *>(src) +
                         src->field_28 + src->offset_9C;            // +0x28 +0x9C
        uint32_t item = *reinterpret_cast<uint32_t *>(array + i * 4);
        item += reinterpret_cast<uint32_t>(src);
        item += src->field_98;                                      // +0x98

        VfxTableInterface *iface =
            reinterpret_cast<VfxTableInterface *>(g_EC2B34);
        if (reinterpret_cast<uint8_t (*)(void *, uint32_t)>(
                iface->vtable_00[0x10 / 4])(iface, item) != 0)
            continue;

        *reinterpret_cast<uint16_t *>(base_48.buffer_00) = 0;
        base_48.capacity_14 = 7;
        base_48.size_10 = 0;
        guest::helper_clFrameUnionRival_0040FFC0(
            &base_48, reinterpret_cast<const wchar_t *>(&g_9B426C), 0xE);

        guest::clVfxManager__helper_008060B0(&full_E8, &base_48);

        wchar_t *full_buffer = wstring_buffer(full_E8);
        uint32_t length = wstring_length(full_buffer);
        *reinterpret_cast<uint16_t *>(name_2C.buffer_00) = 0;
        name_2C.capacity_14 = 7;
        name_2C.size_10 = 0;
        guest::helper_clFrameUnionRival_0040FFC0(&name_2C, full_buffer,
                                                length);

        release(full_E8);
        reset_wstring(full_E8);
        release(base_48);

        void *object = reinterpret_cast<void *>(static_cast<uintptr_t>(
            reinterpret_cast<uint32_t (*)(uint32_t)>(g_943374)(0x58)));
        if (object == nullptr) {
            reinterpret_cast<void (*)(uint32_t, uint32_t)>(g_94365C)(0, 0);
            reinterpret_cast<void (*)(void *, void *, uint32_t, uint32_t)>(
                g_9434CC)(reinterpret_cast<void *>(&g_EAB8A0),
                          reinterpret_cast<void *>(&g_A10178), 0x58,
                          static_cast<uint32_t>(g_liveBlockCount));
            reinterpret_cast<void (*)(uint32_t, void *, void *, uint32_t)>(
                g_943658)(0, reinterpret_cast<void *>(&g_EAB8A0),
                          reinterpret_cast<void *>(&g_A10168), 0x51000);
        }
        object_E0 = reinterpret_cast<uint32_t>(object);

        if (object != nullptr) {
            handle_118 = static_cast<uint32_t>(
                guest::M3dgModelHandle__vtable_init_005EDC70(object));
        } else {
            handle_118 = 0;
        }

        *reinterpret_cast<uint16_t *>(arg_64.buffer_00) = 0;
        arg_64.capacity_14 = 7;
        arg_64.size_10 = 0;
        guest::helper_clFrameUnionRival_0040FFC0(
            &arg_64, reinterpret_cast<const wchar_t *>(&g_9B428C), 4);

        uint8_t ok = static_cast<uint8_t>(
            guest::effect__helper_005EDE10(&name_2C, handle_118, &arg_64));

        if (ok != 0) {
            VfxManagerVectorView *vec =
                reinterpret_cast<VfxManagerVectorView *>(manager);
            void **end_holder = reinterpret_cast<void **>(&vec->end_18);
            void **begin = reinterpret_cast<void **>(&vec->begin_14); // +0x14
            void **end = reinterpret_cast<void **>(&vec->end_18);     // +0x18
            void **cap = reinterpret_cast<void **>(&vec->cap_1C);     // +0x1C
            if (reinterpret_cast<uint8_t *>(end) <
                    reinterpret_cast<uint8_t *>(&object_E0) ||
                reinterpret_cast<uint8_t *>(begin) >
                    reinterpret_cast<uint8_t *>(&object_E0)) {
                if (end == cap) {
                    guest::std_vector_length_error_005E3E10(begin);
                    end = reinterpret_cast<void **>(
                        &manager->field_00) + 6;
                }
                if (*end != nullptr)
                    *end = reinterpret_cast<void *>(
                        static_cast<uintptr_t>(handle_118));
                *end_holder = reinterpret_cast<void *>(
                    reinterpret_cast<uint8_t *>(end) + 4);
            } else {
                if (end == cap) {
                    guest::std_vector_length_error_005E3E10(begin);
                    end = reinterpret_cast<void **>(
                        &manager->field_00) + 6;
                }
                uint32_t offset =
                    static_cast<uint32_t>(
                        reinterpret_cast<uint8_t *>(&object_E0) -
                        reinterpret_cast<uint8_t *>(begin)) >> 2;
                if (*end != nullptr)
                    *end = begin[offset];
                *end_holder = reinterpret_cast<void *>(
                    reinterpret_cast<uint8_t *>(end) + 4);
            }
            VfxTableInterface *iface2 =
                reinterpret_cast<VfxTableInterface *>(g_EC2B34);
            reinterpret_cast<void (*)(void *, uint32_t, uint32_t)>(
                (*reinterpret_cast<void ***>(iface2))[1])(
                iface2, item, handle_118);
            loaded = true;
        } else {
            // 005E3086: the failed upload path builds the item string and the
            // object's +0x30 name string and destroys the handle.
            VfxWString a_B8, b_9C;
            guest::alias_of_uses_crt_0089A130_0089A260(
                &a_B8, reinterpret_cast<wchar_t *>(item));
            uint32_t named = *reinterpret_cast<uint32_t *>(object_E0);
            wchar_t *obj_name = wstring_buffer(
                *reinterpret_cast<VfxWString *>(named + 0x30));
            guest::alias_of_uses_crt_0089A130_0089A260(&b_9C, obj_name);
            if (handle_118 != 0) {
                void **obj = *reinterpret_cast<void ***>(
                    static_cast<uintptr_t>(handle_118));
                reinterpret_cast<void (*)(void *, int32_t)>(
                    obj[0])(reinterpret_cast<void *>(
                                static_cast<uintptr_t>(handle_118)), 1);
            }
            release(a_B8);
            release(b_9C);
        }

        // 005E2CC9-style clean-up: release the name string.
        release(name_2C);
        reset_wstring(name_2C);
    }

    guest::KEEP_security_check_cookie(g_A57ABC);
    return loaded;
}
}
