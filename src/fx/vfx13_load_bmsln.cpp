// vfx13_load_bmsln.cpp - B14-fx continuation 13, group `vfx`.
// 005E2060 clVfxManager::load_bmsln: loads a .bmsln effect file: builds the
// path strings, opens the file, creates the handle and loads the texture,
// model and model-texture tables through 005E2790/005E2D40/005E31B0.
#include "mkdx/fx/vfx13.h"
#include "mkdx/fx/vfx12.h"
#include "mkdx/fx/guest/vfx.h"
namespace mkdx::fx {
namespace {

// The interface at [0xEC2B40]: only its vtable is used (slots 0x10 and 0x04).
struct VfxResourceInterface {
    void **vtable_00;          // +0x00
};

// Virtual slot 1 of a guest object (the lift's `call dword ptr [vtable+4]`
// with the object in ECX).
inline uint32_t vtable_slot1(void *object)
{
    void **vtable = *reinterpret_cast<void ***>(object);
    using Slot = uint32_t (*)(void *);
    return reinterpret_cast<Slot>(vtable[1])(object);
}

} // namespace
// ---------------------------------------------------------------------------
// 005E2060 clVfxManager__load_bmsln_005E2060   [reconstructed]
// [ebp+8] = manager (EBX), [ebp+0xC] = argument passed to the loaders,
// [ebp+0x10] = value stored at manager+0x24. ret 0xC, returns AL.
// The SEH frame (handler g_90F8BE), the try levels at [ebp-4] and the stack
// cookie (g_A57ABC) are compiler bookkeeping and are not reconstructed.
//
// 1. build the name wstring at [ebp-0x2C] (0089A200);
// 2. manager+0x24 = arg10; if [0xEC2B40]->vtable[0x10](name) != 0 skip the
//    whole load;
// 3. path strings: [ebp-0x48] = L"..." (0x9B4204, 0xE), then [ebp-0x80] =
//    base path + that path (008060B0), then [ebp-0x64] = basename of
//    [ebp-0x80] (wcslen + 0040FFC0);
// 4. a 0x50-byte object is created (00830CA0), initialised through
//    005EA270(name) and stored at manager+0x00;
// 5. 005EA3B0(manager->0, [ebp-0x64], name, [ebp-0x48], argC) returns a byte;
//    when it is zero the file handle is closed and 0 is returned;
// 6. otherwise the resource interface's slot 1 gets (name, manager->0), then
//    005E2790 / 005E2D40 / 005E31B0 load the three tables, 005E3760 and
//    005E3790 run, the global buffer owner at [0xEC2B58] is updated through
//    005E6D90, and 1 is returned.
// Direct callee identities are from the batch call registry; the vtable
// targets are marked by slot only.
// @lift 005E2060
// @this ebx   (ebx = [ebp+8], the manager; no incoming ecx)
// @class VfxBmslnManager
// @branches 21
// @indirect 15
bool clVfxManager__load_bmsln_005E2060(VfxBmslnManager *manager, void *argC,
                                      uint32_t arg10)
{
    // SEH handler installed at entry: g_90F8BE (not reconstructed).
    VfxWString name_2C;   // [ebp-0x2C]
    VfxWString path_48;   // [ebp-0x48]
    VfxWString base_64;   // [ebp-0x64]
    VfxWString full_80;   // [ebp-0x80]
    bool loaded = false;

    guest::alias_of_uses_crt_0089A060_0089A200(&name_2C);

    manager->field_24 = arg10;                                     // +0x24

    wchar_t *name_buffer =
        name_2C.capacity_14 < 8
            ? reinterpret_cast<wchar_t *>(name_2C.buffer_00)
            : *reinterpret_cast<wchar_t **>(name_2C.buffer_00);
    VfxResourceInterface *res =
        reinterpret_cast<VfxResourceInterface *>(g_EC2B40);

    // 005E20BC: does the resource already exist?
    if (reinterpret_cast<uint8_t (*)(void *, wchar_t *)>(
            res->vtable_00[0x10 / 4])(res, name_buffer) == 0) {
        // 005E20C8: path_48 = L"..." (0x9B4204, 0xE).
        *reinterpret_cast<uint16_t *>(path_48.buffer_00) = 0;
        path_48.capacity_14 = 7;
        path_48.size_10 = 0;
        guest::helper_clFrameUnionRival_0040FFC0(
            &path_48, reinterpret_cast<const wchar_t *>(&g_9B4204), 0xE);

        // 005E20E6: full_80 = base path + path_48.
        guest::clVfxManager__helper_008060B0(&full_80, &path_48);

        // 005E2103: basename of full_80 (the wcslen at 005E2120).
        wchar_t *full_buffer =
            full_80.capacity_14 < 8
                ? reinterpret_cast<wchar_t *>(full_80.buffer_00)
                : *reinterpret_cast<wchar_t **>(full_80.buffer_00);
        uint32_t length = 0;
        while (full_buffer[length] != L'\0')
            ++length;
        *reinterpret_cast<uint16_t *>(base_64.buffer_00) = 0;
        base_64.capacity_14 = 7;
        base_64.size_10 = 0;
        guest::helper_clFrameUnionRival_0040FFC0(&base_64, full_buffer,
                                                length);

        // 005E213D: release full_80 (threshold 8) and reset it.
        if (full_80.capacity_14 >= 8) {
            --*reinterpret_cast<int32_t *>(&g_liveBlockCount);
            reinterpret_cast<void (*)(void *)>(g_freeFn_943480)(
                *reinterpret_cast<void **>(full_80.buffer_00));
        }
        full_80.capacity_14 = 7;
        full_80.size_10 = 0;
        *reinterpret_cast<uint16_t *>(full_80.buffer_00) = 0;

        // 005E216E: release path_48.
        if (path_48.capacity_14 >= 8) {
            --*reinterpret_cast<int32_t *>(&g_liveBlockCount);
            reinterpret_cast<void (*)(void *)>(g_freeFn_943480)(
                *reinterpret_cast<void **>(path_48.buffer_00));
        }

        // 005E2185: the 0x50-byte handle object.
        void *object = reinterpret_cast<void *>(static_cast<uintptr_t>(
            guest::operator_new(0x50)));
        if (object != nullptr) {
            wchar_t *name_sso =
                name_2C.capacity_14 < 8
                    ? reinterpret_cast<wchar_t *>(name_2C.buffer_00)
                    : *reinterpret_cast<wchar_t **>(name_2C.buffer_00);
            guest::HandleBase__vtable_init_005EA270(object, name_sso);
        }
        manager->field_00 = object;                                // +0x00

        // 005E21C3: path_48 = L"..." (0x9B4224, 4).
        path_48.capacity_14 = 7;
        path_48.size_10 = 0;
        *reinterpret_cast<uint16_t *>(path_48.buffer_00) = 0;
        guest::helper_clFrameUnionRival_0040FFC0(
            &path_48, reinterpret_cast<const wchar_t *>(&g_9B4224), 4);

        // 005E21E8: ECX = manager->0, EDX = &base_64; stack: &name_2C,
        // &path_48, argC.
        uint8_t ok = static_cast<uint8_t>(guest::menu__helper_005EA3B0(
            manager->field_00, &base_64, &name_2C, &path_48, argC));

        // 005E2206: release path_48.
        if (path_48.capacity_14 >= 8) {
            --*reinterpret_cast<int32_t *>(&g_liveBlockCount);
            reinterpret_cast<void (*)(void *)>(g_freeFn_943480)(
                *reinterpret_cast<void **>(path_48.buffer_00));
        }

        if (ok == 0) {
            // 005E2350: close the file: 0089A230(&name_2C, &full_80), then
            // the handle object's first slot when manager->0 is set.
            guest::helper_memory_stream_0089A230(&name_2C, &full_80);
            if (manager->field_00 != nullptr) {
                void **obj = *reinterpret_cast<void ***>(manager->field_00);
                reinterpret_cast<void (*)(void *, int32_t)>(
                    obj[0])(manager->field_00, 1);
                manager->field_00 = nullptr;
            }
            if (full_80.capacity_14 >= 0x10) {  // threshold 0x10 at 005E2375
                --*reinterpret_cast<int32_t *>(&g_liveBlockCount);
                reinterpret_cast<void (*)(void *)>(g_freeFn_943480)(
                    *reinterpret_cast<void **>(full_80.buffer_00));
            }
            path_48.capacity_14 = 0xF;
            path_48.size_10 = 0;
            *reinterpret_cast<uint8_t *>(path_48.buffer_00) = 0;
            if (base_64.capacity_14 >= 8) {
                --*reinterpret_cast<int32_t *>(&g_liveBlockCount);
                reinterpret_cast<void (*)(void *)>(g_freeFn_943480)(
                    *reinterpret_cast<void **>(base_64.buffer_00));
            }
            path_48.capacity_14 = 7;
            path_48.size_10 = 0;
            *reinterpret_cast<uint16_t *>(path_48.buffer_00) = 0;
        } else {
            // 005E223D: the resource interface receives (name, manager->0) in
            // slot 1.
            wchar_t *name_buffer2 =
                name_2C.capacity_14 < 8
                    ? reinterpret_cast<wchar_t *>(name_2C.buffer_00)
                    : *reinterpret_cast<wchar_t **>(name_2C.buffer_00);
            uint32_t owner = reinterpret_cast<uint32_t>(manager->field_00);
            VfxResourceInterface *res2 =
                reinterpret_cast<VfxResourceInterface *>(g_EC2B40);
            void *resObj = *reinterpret_cast<void **>(res2);
            reinterpret_cast<void (*)(void *, wchar_t *, uint32_t)>(
                (*reinterpret_cast<void ***>(resObj))[1])(resObj, name_buffer2,
                                                         owner);

            // 005E225A: the three table loaders, each on the object returned
            // by the interface call.
            manager->state_28 = 1;                                 // +0x28
            if (*reinterpret_cast<uint32_t *>(owner + 0x4C) == 2) {
                uint32_t sub = *reinterpret_cast<uint32_t *>(owner);
                uint32_t first = vtable_slot1(reinterpret_cast<void *>(sub));
                guest::clVfxManager__load_texture_table(first, manager);
                uint32_t second = vtable_slot1(reinterpret_cast<void *>(sub));
                guest::clVfxManager__load_model_table(second, manager);
                uint32_t third = vtable_slot1(reinterpret_cast<void *>(sub));
                guest::clVfxManager__load_model_texture_table(third, manager);
            }
            manager->state_28 = 2;                                 // +0x28
            guest::clVfxManager__helper(manager);                  // 005E3760
            if (static_cast<uint8_t>(
                    guest::menu__helper_005E3790(manager)) == 0) {
                // 005E22BB: the global buffer owner is updated.
                uintptr_t globalOwner = g_EC2B58;
                if (globalOwner != 0) {
                    uint32_t obj = *reinterpret_cast<uint32_t *>(
                        manager->field_00);
                    uint32_t first = vtable_slot1(
                        reinterpret_cast<void *>(obj));
                    uint32_t value = manager->field_24;             // +0x24
                    uint32_t ownerPtr = *reinterpret_cast<uint32_t *>(
                        globalOwner);
                    guest::std_list_length_error_005E6D90(
                        ownerPtr, reinterpret_cast<uint32_t>(&name_2C),
                        first, value);
                }
                manager->state_28 = 3;                             // +0x28
                loaded = true;
            }
        }
    }

    // 005E23CB: release the wstrings again.
    if (full_80.capacity_14 >= 8) {
        --*reinterpret_cast<int32_t *>(&g_liveBlockCount);
        reinterpret_cast<void (*)(void *)>(g_freeFn_943480)(
            *reinterpret_cast<void **>(full_80.buffer_00));
    }
    full_80.capacity_14 = 7;
    full_80.size_10 = 0;
    *reinterpret_cast<uint16_t *>(full_80.buffer_00) = 0;
    if (path_48.capacity_14 >= 8) {
        --*reinterpret_cast<int32_t *>(&g_liveBlockCount);
        reinterpret_cast<void (*)(void *)>(g_freeFn_943480)(
            *reinterpret_cast<void **>(path_48.buffer_00));
    }
    path_48.capacity_14 = 7;
    path_48.size_10 = 0;
    *reinterpret_cast<uint16_t *>(path_48.buffer_00) = 0;

    // 005E2410: KEEP_security_check_cookie(g_A57ABC ^ ebp).
    guest::KEEP_security_check_cookie(g_A57ABC);
    return loaded;
}
}
