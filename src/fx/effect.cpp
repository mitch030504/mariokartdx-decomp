// effect.cpp - fx batch B14-fx, group `effect`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md: every function
// carries its guest VA; reconstructed bodies are original-shaped C++,
// the rest are documented stubs so the whole group stays accounted for.
#include "mkdx/fx/effect.h"
#include "mkdx/fx/guest/effect.h"
namespace mkdx::fx {
static void release_triple(void (*release)(void *), void *&ptr, int32_t &count, uint32_t &state);
template <typename T> static void release_triple_86A9B0(void (*release)(void *), T *&ptr, int32_t &count, uint32_t &state);
using namespace guest;
// ---------------------------------------------------------------------------
// 008DE850 effect__member_008DE850   [summarized]
// difficulty medium; lifted body 164 lines; this=esi; 6 field
// offsets; 3 branches; 5 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/008DE850.c   facts: notes/facts/008DE850.md
// ---------------------------------------------------------------------------
// 004D6DF0 - validates up to 0x40 items of an effect list.
// For item i the checked object is field_CC + (int16_t)indices_18[i]; the
// source object at +0x4 supplies the count at +0x10 and one type object per
// item at +0x14. The type code (first dword of the type object) indexes a
// byte table at 0x4D6EB3 (guest image data) that selects one of seven checks
// through the jump table at 0x4D6E94; a zero byte / failed parse means
// invalid. Returns true when the list is empty or all items pass.
// @lift 004D6DF0
// @this ecx
// @class EffectItemCheckView
// @branches 12
// @indirect 0
// @delegatedGlobals 0x4D6E94 0x4D6EB3 0x4D6E48 0x4D6E4E 0x4D6E54 0x4D6E5D 0x4D6E63 0x4D6E6C 0x4D6E75 (jump table, byte table and case labels; all auto-named)
extern const uint8_t g_typeTable_4D6EB3[];  // guest 0x4D6EB3
bool effect_items_valid(EffectItemCheckView *self)
{
    uint32_t base = self->field_CC;         // mov dword ptr [ebp - 8], eax
    if (!base)                             // je 0x4d6e81
        return true;
    EffectItemSource *source = self->field_4;    // mov edx, [ecx + 4]
    uint32_t count = source->count_10;      // mov eax, [edx + 0x10]
    uint32_t n = 0x40;                      // mov dword ptr [ebp - 4], 0x40
    if (static_cast<int32_t>(count) - 0x40 < 0)  // jns 0x4d6e1d
        n = count;                         // mov dword ptr [ebp - 4], eax
    if (!n)                                // je 0x4d6e81
        return true;
    for (uint32_t i = 0; i < n; i++)        // jne 0x4d6e30
    {
        uint32_t item = base + static_cast<int16_t>(self->indices_18[i]); // movsx eax, word ptr [esi]; add eax, [ebp-8]
        EffectTypeObj *typeObj = source->array_14[i];   // mov ecx, [edi]
        uint32_t type = *reinterpret_cast<uint32_t *>(typeObj); // mov ecx, [ecx]
        switch (g_typeTable_4D6EB3[type])   // jmp dword ptr [edx*4 + 0x4d6e94]
        {
        case 0:                            // 0x4D6E48
            if (!*reinterpret_cast<uint8_t *>(item + 0x1C)) return false;
            break;
        case 1:                            // 0x4D6E4E
            if (!*reinterpret_cast<uint8_t *>(item + 0x18)) return false;
            break;
        case 2:                            // 0x4D6E54
            if (!*reinterpret_cast<uint8_t *>(item + 0xB0)) return false;
            break;
        case 3:                            // 0x4D6E5D
            if (!*reinterpret_cast<uint8_t *>(item + 0x28)) return false;
            break;
        case 4:                            // 0x4D6E63
            // register ABI: EAX = item, ECX = type object, EDX = case index
            if (!flags_table_parse_004C29A0(item)) return false;
            break;
        case 5:                            // 0x4D6E6C
            if (!*reinterpret_cast<uint8_t *>(item + 0x98)) return false;
            break;
        default:                           // 0x4D6E75: no check
            break;
        }
    }
    return true;
}
void effect_clear_blocks_00869D90(EffectArrayFullView *self)
{
    void (*release)(void *) = reinterpret_cast<void (*)(void *)>(g_freeFn_943480);
    effect__helper_0086ACB0(reinterpret_cast<EffectArrayView *>(self)); // call 0x86acb0 (same object, narrower view)
    release_triple(release, self->array_58, self->count_5C, self->field_60);
    release_triple(release, self->array_2C, self->count_30, self->field_34);
    release_triple(release, self->array_20, self->count_24, self->field_28);
    release_triple(release, self->array_14, self->count_18, self->field_1C);
}
static void release_triple(void (*release)(void *), void *&ptr, int32_t &count, uint32_t &state)
{
    if (count <= 0 || ptr != nullptr)       // jle / cmp [ptr], 0
    {
        if (ptr)                           // cmp eax, esi
        {
            release(ptr);                  // call ebx
            ptr = nullptr;
        }
    }
    state = 0;                             // [edi + state]
    count = 0;                             // [edi + count]
}
void effect_clear_job_blocks(EffectJobView *self)
{
    void (*release)(void *) = reinterpret_cast<void (*)(void *)>(g_freeFn_943480);
    release_triple_86A9B0(release, self->vector_44, self->count_48, self->field_4C);
    release_triple_86A9B0(release, self->array_38, self->count_3C, self->field_40);
    release_triple_86A9B0(release, self->array_2C, self->count_30, self->field_34);
    release_triple_86A9B0(release, self->array_20, self->count_24, self->field_28);
    release_triple_86A9B0(release, self->array_14, self->count_18, self->field_1C);
}
template <typename T>
static void release_triple_86A9B0(void (*release)(void *), T *&ptr, int32_t &count, uint32_t &state)
{
    if (count <= 0 || ptr != nullptr)       // jle / cmp [ptr], 0
    {
        if (ptr)                           // cmp eax, edi
        {
            release(reinterpret_cast<void *>(ptr));  // call ebx
            ptr = nullptr;
        }
    }
    state = 0;
    count = 0;
}
// 00870C40 - selector-to-enum map. EAX in 0..0x57 indexes a byte table at
// 0x870CEC (guest image data, outside this batch), whose value selects one
// of the 15 jump-table targets at 0x870CAC; each target returns a fixed
// enum value, the last target returns 0. The table contents are data, so
// the selector->index mapping is not reproduced here - only the code.
// @lift 00870C40
// @branches 16
// @indirect 0
// @delegatedGlobals 0x870CAC 0x870CEC 0x870C53 0x870C59 0x870C5F 0x870C65 0x870C6B 0x870C71 0x870C77 0x870C7D 0x870C83 0x870C89 0x870C8F 0x870C95 0x870C9B 0x870CA1 0x870CA7 (jump table, byte table and the case labels they point to; all auto-named)
extern const uint8_t g_selectorTable_870CEC[];  // guest 0x870CEC, 0x58 bytes
uint32_t effect__helper_00870C40(uint32_t selector)
{
    if (selector > 0x57)                   // ja 0x870ca7
        return 0;
    switch (g_selectorTable_870CEC[selector])  // jmp dword ptr [eax*4 + 0x870cac]
    {
    case 0:  return 0x15;                   // 0x870C53
    case 1:  return 0x17;                   // 0x870C59
    case 2:  return 0x19;                   // 0x870C5F
    case 3:  return 0x1C;                   // 0x870C65
    case 4:  return 0x1F;                   // 0x870C6B
    case 5:  return 0x20;                   // 0x870C71
    case 6:  return 0x22;                   // 0x870C77
    case 7:  return 0x24;                   // 0x870C7D
    case 8:  return 0x6F;                   // 0x870C83
    case 9:  return 0x70;                   // 0x870C89
    case 10: return 0x71;                   // 0x870C8F
    case 11: return 0x72;                   // 0x870C95
    case 12: return 0x73;                   // 0x870C9B
    case 13: return 0x74;                   // 0x870CA1
    default: return 0;                     // 0x870CA7
    }
}
struct EffectProbeVtable {
    uint8_t _reserved_00[0x20];      // +0x00..0x20
    void (*slot_20)(void *self, uint32_t value, uint32_t *filter); // +0x20
};
struct EffectCandidateView {
    uint32_t field_0;             // +0x0
    uint32_t field_4;             // +0x4
    uint32_t field_8;             // +0x8
    uint8_t _reserved_C[4];         // +0x0C..0x10
    uint32_t field_10;            // +0x10
    uint8_t _reserved_14[0x648];     // +0x14..0x65C
    uint32_t array_65C;           // +0x65C
    int32_t count_660;           // +0x660
};
struct EffectProbeVtable86B5D0 {
    uint8_t _reserved_00[0x20];      // +0x00..0x20
    void (*slot_20)(void *self, uint32_t value, uint32_t *rect); // +0x20
};
extern const uint8_t g_selectorTable_86EAE4[];  // guest 0x86EAE4, 0x56 bytes
extern const uint8_t g_selectorTable_86EB54[];  // guest 0x86EB54, 0x56 bytes
// Selector -> packed value, exactly the two-level table at 0x86EAE4/0x86EACC
// (and 0x86EB54/0x86EB3C): the byte table holds the jump-table index and the
// jump table holds the target that assigns the value. Read from the image:
//   0x86EACC = {0x86E91B, 0x86E922, 0x86E929, 0x86E930, 0x86E937, 0x86E93E}
//   0x86E93E targets: 0x20, 0x10, 0xA, 8, 5, 0.
static uint32_t pack_selector_0086E800(uint32_t value, const uint8_t *selectors)
{
    if (value == 0 || value - 1 > 0x55)     // dec eax; cmp eax, 0x55; ja
        return 0;                          // xor eax, eax
    switch (selectors[value - 1])          // movzx eax, byte ptr [eax + table]
    {
    case 0: return 0x20;                    // 0x86E91B: mov eax, 0x20
    case 1: return 0x10;                    // 0x86E922: mov eax, 0x10
    case 2: return 0xA;                     // 0x86E929: mov eax, 0xa
    case 3: return 8;                      // 0x86E930: mov eax, 8
    case 4: return 5;                      // 0x86E937: mov eax, 5
    default: return 0;                     // 0x86E93E: xor eax, eax
    }
}
// ---------------------------------------------------------------------------
// 00406D30 clEffectPostEffect__create   [summarized]
// difficulty very-hard; lifted body 1111 lines; this=ebx; 20 field
// offsets; 29 branches; 38 indirect dispatches.
// direct calls: std_string_assign, get_field_0x14_00407F00, clEffectAlphaRendering__create, asset_dummy1111_dds_004199D0, clEffectSpotLightShadow__create, SimpleRendering__create, clEffectGodRayRendering__create, clEffectLensFlare__create, PostEffect_ex_1_2__create, clEffectProjectionShadow__create, clEffectToneBloom__create, clWaterDropManager__create, clEffectWaterRendering__create, clEffectWaterRippleRendering__create, effect__helper_0042C060, TrailLine__create, file_open_with_base_path, operator_new, create_helper_target_256, d3dx10_effect_create_from_file, KEEP_security_check_cookie, memset
// guest globals: 918432,943480,9434CC,98BCBC,992668,99C9C8,99C9EC,99CA1C,99CA4C,99CA7C,99CAAC,99CACC,99CAEC,99CB0C,99CB2C,99CB34,99CB44,99CB54,99CB60,A18190,A57ABC,EABAA8,EAD0B0,EAF02C,EC29C8
// Lifted body: lift/00406D30.c   facts: notes/facts/00406D30.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 0040CD90 asset_bin_0040CD90   [summarized]
// difficulty hard; lifted body 197 lines; this=ecx; 2 field
// offsets; 4 branches; 4 indirect dispatches.
// direct calls: std_string_dtor, std_string_assign, std_string_assignment_clear_00404CA0, helper_clEventGrd_004601E0, file_open_with_base_path, KEEP_security_check_cookie, thunk_memcpy_008C6E50, memset
// guest globals: 40CDF9,40CE60,40CEC7,40CF2B,40D04C,90804C,9434C4,99CBB4,99CBBC,99CBDC,99CBE8,99CC08,99CC28,A57ABC,EC29D0
// Lifted body: lift/0040CD90.c   facts: notes/facts/0040CD90.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 0040D060 asset_bin_0040D060   [summarized]
// difficulty hard; lifted body 515 lines; this=ecx; 2 field
// offsets; 12 branches; 12 indirect dispatches.
// direct calls: std_string_assign, helper_clEventGrd_004601E0, file_open_with_base_path, KEEP_security_check_cookie, memset
// guest globals: 40D0D5,40D2A3,40D466,40D621,40D814,907FEC,943480,9434C4,99CBB4,99CBDC,99CC48,99CC68,99CC88,99CCA8,99CCC8,99CCEC,99CD10,99CD34,99CD58,99CD78,99CD98,99CDB8,99CDD8,99CDFC,99CE20,99CE44,A57ABC,EAF02C,EC29D0
// Lifted body: lift/0040D060.c   facts: notes/facts/0040D060.md
// ---------------------------------------------------------------------------
// 0040D830 - load the material-animation parameter table and copy its 32-byte
// record into the owner at +0x44AC.
// The owner arrives at [ebp+8] (ret 4), not in ECX. The path is built as
// "<RenderParam/MaterialAnimParam>" + resolved name + ".bin": a base string is
// assigned from the literal at 0x99CE68, 00806010 resolves it into a second
// string, the resolved characters are formatted with "%s%s" (0x99CE88,
// 0x99CBB4) through the sprintf pointer [0x9434C4], both strings are freed
// through [0x943480] (live-block counter [0xEAF02C]), and a second string is
// assigned from the resulting path before 004601E0 registers it. The final
// eight dwords come from the pointer the assign helper leaves in the local at
// [ebp-0x150]. The SEH frame is compiler-generated (unwind table g_8FDB8B).
// @lift 0040D830
// @this none
// @branches 4
// @indirect 3
void asset_bin_0040D830(MaterialAnimParamOwner *self)
{
    // SEH frame is compiler-generated (unwind table g_8FDB8B); not reconstructed.
    char path[0x100];                              // [ebp-0x114]
    memset(path + 1, 0, 0xFF);                      // 0040D87C: call 0x8c6f7e
    path[0] = 0;                                   // 0040D876: mov byte ptr [ebp-0x114], bl

    GuestString basePath;                          // [ebp-0x130]
    basePath.capacity_14 = 0xF;                     // 0040D891
    basePath.size_10 = 0;                           // 0040D89B
    basePath.buffer_0[0] = 0;                       // 0040D8A1
    std_string_assign(&basePath, reinterpret_cast<const char *>(g_99CE68), 0x1D); // 0040D8A7

    GuestString fullPath;                          // [ebp-0x14c]
    GuestString *resolved = file_open_with_base_path(&fullPath, &basePath); // 0040D8BB

    // 0040D8C5: capacity test - a long string keeps its data behind the buffer.
    char *resolvedChars = resolved->capacity_14 < 0x10
        ? resolved->buffer_0
        : *reinterpret_cast<char **>(resolved->buffer_0);
    reinterpret_cast<int (*)(char *, size_t, const char *, const char *, const char *)>(
        g_9434C4)(path, 0x100, reinterpret_cast<const char *>(g_99CE88),
                 resolvedChars, reinterpret_cast<const char *>(g_99CBB4)); // 0040D8E3

    // 0040D8F2/0040D929: destroy both strings (capacity >= 0x10 frees the data).
    if (fullPath.capacity_14 >= 0x10) {
        --g_liveBlockCount;                        // 0040D900: dec dword ptr [0xeaf02c]
        reinterpret_cast<void (*)(void *)>(g_freeFn_943480)(fullPath.buffer_0); // 0040D907
    }
    fullPath.capacity_14 = 0xF;                     // 0040D913
    fullPath.size_10 = 0;                           // 0040D91D
    fullPath.buffer_0[0] = 0;                       // 0040D923
    if (basePath.capacity_14 >= 0x10) {
        --g_liveBlockCount;                        // 0040D937
        reinterpret_cast<void (*)(void *)>(g_freeFn_943480)(basePath.buffer_0); // 0040D93E
    }
    basePath.capacity_14 = 0xF;                     // 0040D970
    basePath.size_10 = 0;                           // 0040D97A
    basePath.buffer_0[0] = 0;                       // 0040D980

    // 0040D943: an empty temporary string is constructed at ESP and never read
    // afterwards; the assign call's fourth stack argument is &sourceBlock.
    GuestString temp;
    temp.capacity_14 = 0xF;
    temp.size_10 = 0;
    temp.buffer_0[0] = 0;
    (void)temp;                                 // dead temporary, kept for the stack shape

    uint32_t sourceBlock = 0;                      // 0040D986: [ebp-0x150]
    const char *end = path + 1;                     // 0040D95D/0040D98E
    while (*end)                                   // 0040D994: strlen loop
        ++end;
    std_string_assign(&basePath, path, static_cast<uint32_t>(end - path), &sourceBlock); // 0040D9A9

    helper_clEventGrd_004601E0(0, g_EC29D0);       // 0040D9B2: ECX = 0, EDX = [0xEC29D0]

    uint32_t *src = reinterpret_cast<uint32_t *>(sourceBlock); // 0040D9BD
    for (int i = 0; i < 8; ++i)                     // 0040D9CE: rep movsd, 8 dwords
        self->data_44AC[i] = src[i];

    KEEP_security_check_cookie();                  // 0040D9E3, cookie g_A57ABC
}
// 00410AF0 - builds a 0x9C-byte effect parameter block into the first free
// slot of the 8-entry array at spawner+0x388 and returns the slot index.
//
// Original ABI: the index is in ECX, the return value in EAX; no stack
// arguments. [0xEAD0BC] is the spawner singleton: +0x388 is a pointer to the
// eight slot pointers and +0x3A0 a pointer to 0x34-byte source records (the
// index selects one). A full slot array returns -1.
//
// The block is first filled with the renderer defaults by 00849AB0 (called
// with EAX = block), then patched from the source record, then created:
//   - [0x943374](0x9C) with EAX = block; a non-zero result is the new object.
//     On success camera_block_ctor_00410510(object, block) runs with ESI =
//     object and ECX = block, and the object is stored in the slot.
//   - on failure the object is reported through [0x94365C](0,0),
//     [0x9434CC]([0xEAB8A0], [0xA10178], 0x9C, live count) and
//     [0x943658](0, [0xEAB8A0], [0xA10168], 0x51000); the slot is set to 0.
//     The index is returned in both cases.
// [0xEAF02C] is the live-block counter (incremented once per built block).
// The byte at block+0x8 overlaps the float stored there from source+0xC: the
// image zeroes only that byte (mov byte ptr), so the model is a union.
// @lift 00410AF0
// @this ebx
// @class EffectSpawner
// @branches 4
// @indirect 4
int32_t effect_spawn_matrix_build(uint32_t index)
{
    EffectSpawner *spawner = reinterpret_cast<EffectSpawner *>(g_EAD0BC); // 00410AFD
    if (spawner->records_3A0 == nullptr)          // 00410B03: test eax,eax; je
        return -1;                               // 00410B2E: or eax,-1
    EffectSpawnSource *source = spawner->records_3A0 + index; // imul ecx,ecx,0x34; add ecx,eax
    uint32_t *slots = spawner->slots_388;         // 00410B14: mov eax,[ebx+0x388]
    int32_t slot = 0;                            // 00410B1A: xor edi,edi
    while (slots[slot] != 0)                      // 00410B20: cmp dword ptr [eax],0
    {
        ++slot;                                  // 00410B25: inc edi
        if (slot >= 8)                           // 00410B29: cmp edi,8
            return -1;                           // 00410B2C: jl back / fall to 00410B2E
    }

    EffectSpawnBlock block;                      // 0x9C bytes at [esp+0x10]
    fpu_leaf_00849AB0(&block);                    // 00410B7E: call 0x849ab0 (eax = &block)
    block.value_08 = source->field_C;             // 00410B86: fstp [esp+0x18]
    ++g_liveBlockCount;                         // 00410B8A: inc dword ptr [0xeaf02c]
    block.field_14 = source->field_10;            // 00410B98: fstp [esp+0x20]
    block.field_0C = 2;                          // 00410B9C: mov dword ptr [esp+0x18],2
    block.tag_08 = 0;                            // 00410BA7: mov byte ptr [esp+0x14],0
    block.field_18 = source->field_14;            // 00410BAC
    block.field_20 = source->field_18;            // 00410BB3
    block.field_24 = source->field_1C;            // 00410BBA
    block.field_28 = source->field_20;            // 00410BC1
    block.field_30 = source->field_0;             // 00410BC7
    block.field_34 = source->field_4;             // 00410BCE
    block.field_38 = source->field_8;             // 00410BD5
    block.field_58 = source->field_30;            // 00410BDC
    block.field_60 = source->field_24;            // 00410BE3
    block.field_64 = source->field_28;            // 00410BEA
    block.field_68 = source->field_2C;            // 00410BF1

    // 00410BF5: call [0x943374] with 0x9C pushed and EAX = &block.
    uint32_t object = reinterpret_cast<uint32_t (*)(uint32_t)>(g_943374)(0x9C);
    if (object != 0)                             // 00410BFE: test eax,eax; jne
    {
        // 00410C59: call 0x410510 with ESI = object and ECX = &block.
        camera_block_ctor_00410510(object, &block);
        slots[slot] = object;                    // 00410C64: mov [ecx+edi*4],eax
        return slot;                             // 00410C67: mov eax,edi
    }
    // 00410C04: call [0x94365c] with two zero arguments (eax is 0 here).
    reinterpret_cast<void (*)(uint32_t, uint32_t)>(g_94365C)(0, 0);
    // 00410C1F: call [0x9434cc] (args pushed in reverse: [0xEAB8A0],
    // [0xA10178], 0x9C, live count).
    reinterpret_cast<void (*)(uint32_t, uint32_t, uint32_t, uint32_t)>(g_9434CC)(
        g_EAB8A0, g_A10178, 0x9C, g_liveBlockCount);
    // 00410C39: call [0x943658] with [0xEAB8A0], [0xA10168], 0x51000, 0.
    reinterpret_cast<void (*)(uint32_t, uint32_t, uint32_t, uint32_t)>(g_943658)(
        0, g_EAB8A0, g_A10168, 0x51000);
    slots[slot] = 0;                            // 00410C47: mov [ecx+edi*4],eax (eax = 0)
    return slot;                                 // 00410C4A: mov eax,edi
}
// ---------------------------------------------------------------------------
// 004114C0 asset_bin_004114C0   [summarized]
// difficulty hard; lifted body 224 lines; this=eax; 4 field
// offsets; 4 branches; 4 indirect dispatches.
// direct calls: std_string_assign, fpu_heavy_transform_geometry_00411820, asset_map_lookup_or_open, helper_clEventGrd_004601E0, file_open_with_base_path, operator_new, worker_thread_teardown, KEEP_security_check_cookie, thunk_memcpy_008C6E50, memset
// guest globals: 907F96,943480,9434C4,99CBB4,99CBDC,99CEA4,99CED4,99CF04,A57ABC,EAD0BC,EAEE7C,EAF02C,EC29D0
// Lifted body: lift/004114C0.c   facts: notes/facts/004114C0.md
// ---------------------------------------------------------------------------
// 004138F0 - spotlight parameter asset registration.
//
// No C++ this and no stack arguments (ret): every object is reached through a
// global. The body builds the path
//   "<RenderParam/SpotLight/SpotLightParam...>%02d.bin"
// from the base string selected by an index of the g_PRACEDATA manager, the
// number at entry+4, and the ".bin" literal, then hands the result to
// helper_clEventGrd_004601E0 and copies its 12-byte result into the object at
// g_EAD0B8+0x4EC.
//
// Facts:
//   - g_PRACEDATA [0xEAEE7C] -> +4 -> entry; index = entry[3] (+0xC),
//     number = entry[1] (+4) (00413943-51);
//   - the base string is one of two literals in a 4-entry stack table
//     {A,B,A,B}, A = 0x99CF3C, B = 0x99CF68 (00413957-79); the table slots are
//     later reused as the small-string header of `name` (00413985-95);
//   - sprintf is called through [0x9434C4] with format 0x99CBDC
//     ("%s%02d%s") and arguments resolvedChars, number, ".bin" (0x99CBB4)
//     (004139E3-F4);
//   - both temporary strings are released through [0x943480] with the live
//     block counter [0xEAF02C] decremented (004139FD-413A53);
//   - helper_clEventGrd_004601E0 is thiscall: ECX = &result block, EDX =
//     [0xEC29D0] (00413AC1); the block is {size at +0, data at +4};
//   - thunk_memcpy_008C6E50 copies {data, size} into g_EAD0B8+0x4EC
//     (00413ADA-E1), then fpu_heavy_transform_geometry_00413B20 runs with
//     ECX = g_EAD0B8 (00413AEB).
// The SEH frame (scope table g_907F4B, state dword [ebp-4], cookie g_A57ABC)
// is compiler-generated and is not reconstructed.
//
// @lift 004138F0
// @this none
// @branches 5
// @indirect 3
void asset_bin_004138F0()
{
    // SEH frame: fs:[0] chain + scope table g_907F4B + state dword [ebp-4].
    void *const owner = reinterpret_cast<void *>(g_EAD0B8);     // [ebp-0x154] = [0xEAD0B8]

    char path[0x100];                                          // [ebp-0x110]
    path[0] = 0;                                               // 00413938
    memset(path + 1, 0, 0xFF);                                  // 0041393E: call 0x8C6F7E

    uint32_t *const manager = reinterpret_cast<uint32_t *>(g_PRACEDATA); // 00413943: [0xEAEE7C]
    uint32_t *const entry = reinterpret_cast<uint32_t *>(manager[1]);     // 00413948: [eax+4]
    const int32_t index = static_cast<int32_t>(entry[3]);       // 0041394E: [eax+0xC]
    const uint32_t number = entry[1];                           // 0041394B: [eax+4] -> [ebp-0x14C]

    // 00413957-79: four stack slots hold A,B,A,B; the index is not masked in
    // the lift. The same slots become part of `name` below.
    const char *const bases[4] = {
        reinterpret_cast<const char *>(g_99CF3C),               // [ebp-0x120]
        reinterpret_cast<const char *>(g_99CF68),               // [ebp-0x11C]
        reinterpret_cast<const char *>(g_99CF3C),               // [ebp-0x118]
        reinterpret_cast<const char *>(g_99CF68),               // [ebp-0x114]
    };
    const char *const selected = (&bases[0])[index];           // 00413979: mov edi, [ebp+eax*4-0x120]

    GuestString name;                                          // [ebp-0x12C]
    name.capacity_14 = 0xF;                                     // 00413985
    name.size_10 = 0;                                           // 0041398F
    name.buffer_0[0] = 0;                                       // 00413995

    const char *end = selected;
    while (*end)                                               // 004139A0-A5: strlen loop
        ++end;
    std_string_assign(&name, selected, static_cast<uint32_t>(end - selected)); // 004139B1

    GuestString resolved;                                      // [ebp-0x148]
    GuestString *const r = file_open_with_base_path(&resolved, &name); // 004139C5: out in ECX, base in EDX
    const char *const resolvedChars = r->capacity_14 < 0x10
        ? r->buffer_0
        : *reinterpret_cast<char *const *>(r->buffer_0);        // 004139CA-D6

    reinterpret_cast<int (*)(char *, size_t, const char *, ...)>(g_9434C4)(
        path, 0x100, reinterpret_cast<const char *>(g_99CBDC),
        resolvedChars, number, reinterpret_cast<const char *>(g_99CBB4)); // 004139F4: sprintf

    // 004139FD-413A1A: release `resolved`.
    if (resolved.capacity_14 >= 0x10) {
        --g_liveBlockCount;                                    // 00413A11: dec [0xEAF02C]
        reinterpret_cast<void (*)(void *)>(g_freeFn_943480)(resolved.buffer_0); // 00413A18
    }
    resolved.capacity_14 = 0xF;                                // 00413A30
    resolved.size_10 = 0;                                      // 00413A36
    resolved.buffer_0[0] = 0;                                  // 00413A3C

    // 00413A42-53: release `name`.
    if (name.capacity_14 >= 0x10) {
        --g_liveBlockCount;                                    // 00413A4A
        reinterpret_cast<void (*)(void *)>(g_freeFn_943480)(name.buffer_0); // 00413A51
    }

    // 00413A56-AB4: a temporary string (at ESP in the original) receives the
    // built path and is passed as the this of helper_clEventGrd_004601E0.
    GuestString temp;
    temp.capacity_14 = 0xF;                                    // 00413A74: [edi+0x14]
    temp.size_10 = 0;                                          // 00413A7B: [edi+0x10]
    temp.buffer_0[0] = 0;                                      // 00413A9C
    const char *tempEnd = path;
    while (*tempEnd)                                           // 00413AA1-A6
        ++tempEnd;
    std_string_assign(&temp, path, static_cast<uint32_t>(tempEnd - path)); // 00413AB4

    struct EventGrdResult {
        uint32_t size;                                         // [ebp-0x150]
        const void *data;                                      // [ebp-0x14C]
    } result = {0, nullptr};                                    // 00413A8A/90
    helper_clEventGrd_004601E0(&result, reinterpret_cast<void *>(g_EC29D0)); // 00413AC1: this in ECX, arg in EDX

    thunk_memcpy_008C6E50(reinterpret_cast<uint8_t *>(owner) + 0x4EC,
                         result.data, result.size);            // 00413AE1: memcpy(dst, data, size)

    fpu_heavy_transform_geometry_00413B20(owner);              // 00413AEB: this in ECX

    KEEP_security_check_cookie();                               // 00413B03, cookie g_A57ABC
}
// ---------------------------------------------------------------------------
// 004156F0 clEffectAlphaRendering__create   [summarized]
// difficulty hard; lifted body 1264 lines; this=edi; 99 field
// offsets; 2 branches; 203 indirect dispatches.
// direct calls: d3dx10_effect_create_from_file, KEEP_security_check_cookie
// guest globals: 99CB54,99CB60,99CFDC,99CFE4,99CFF8,99D000,99D008,99D010,99D01C,99D024,99D02C,99D034,99D03C,99D044,99D04C,99D068,99D07C,99D090,99D0A4,99D0BC,99D0D4,99D0EC,99D104,99D11C,99D130,99D150,99D168,99D184,99D19C,99D1B0,99D1C0,99D1D0,99D1E0,99D1EC,99D1FC,99D210,99D224,99D23C,99D254,99D270,99D28C,99D2A4,99D2BC,99D2D4,99D2EC,99D304,99D31C,99D330,99D340,99D34C,99D358,99D370,99D388,99D3A0,99D3B8,99D3D0,99D3E8,99D3F8,99D408,99D41C,99D430,99D440,99D454,99D468,99D47C,99D490,99D4A8,99D4C8,99D4D8,99D4F0,99D508,99D518,99D528,99D538,99D544,99D55C,99D578,99D590,99D5A8,99D5BC,99D5D4,99D5E0,99D5F0,99D600,99D618,99D62C,99D644,99D658,99D66C,99D688,99D69C,99D6B4,99D6C8,99D6DC,99D6F0,99D708,99D720,99D738,99D750,99D768,99D78C,99D7AC,99D7D0,99D7E4,99D7F8,99D80C,99D81C,99D82C,99D83C,99D84C,99D85C,99D868,99D884,A57ABC
// Lifted body: lift/004156F0.c   facts: notes/facts/004156F0.md
// ---------------------------------------------------------------------------
// 00417EB0 - forwards a parameter list to the effect-variable slots.
// list[0] is the used count. The slot at +0x10694 receives the count first
// (slot +0x74). With count 0 the object at +0x10674 receives 0 when
// +0x10800 is 0 else 1; otherwise it receives +0x10800 + count*2, then slots
// +0x1067C..+0x10690 receive list[1..6] (slot +0x64) while the count covers
// them. this in ECX is moved to ESI and is the object all offsets belong to.
// @lift 00417EB0
// @this esi
// @class EffectForwardParamView
// @branches 8
// @indirect 10
void effect_forward_params_00417EB0(EffectForwardParamView *self, uint32_t *list)
{
    uint32_t count = list[0];               // mov edx, dword ptr [edi]
    uint32_t first = self->field_10694;     // mov eax, [esi + 0x10694]
    reinterpret_cast<EffectVarVtable *>(*reinterpret_cast<uint32_t *>(first))->slot_74(first, count); // call [ecx + 0x74]
    if (count == 0)                        // test eax, eax
    {
        uint32_t obj = self->field_10674;   // mov esi, dword ptr [esi + 0x10674]
        if (self->field_10800 == 0)         // cmp [esi + 0x10800], eax; je
            reinterpret_cast<EffectVarVtable *>(*reinterpret_cast<uint32_t *>(obj))->slot_74(obj, 0);
        else
            reinterpret_cast<EffectVarVtable *>(*reinterpret_cast<uint32_t *>(obj))->slot_74(obj, 1);
        return;
    }
    uint32_t obj = self->field_10674;       // mov ecx, dword ptr [esi + 0x10674]
    uint32_t value = self->field_10800 + count * 2; // lea eax, [ebx + eax*2]
    reinterpret_cast<EffectVarVtable *>(*reinterpret_cast<uint32_t *>(obj))->slot_74(obj, value);
    if (static_cast<int32_t>(count) < 1)    // cmp dword ptr [edi], 1; jl
        return;
    reinterpret_cast<EffectVarVtable *>(*reinterpret_cast<uint32_t *>(self->field_1067C))->slot_64(self->field_1067C, list[1]); // cmp [edi], 1
    if (static_cast<int32_t>(count) < 2) return;
    reinterpret_cast<EffectVarVtable *>(*reinterpret_cast<uint32_t *>(self->field_10680))->slot_64(self->field_10680, list[2]); // cmp [edi], 2
    if (static_cast<int32_t>(count) < 3) return;
    reinterpret_cast<EffectVarVtable *>(*reinterpret_cast<uint32_t *>(self->field_10684))->slot_64(self->field_10684, list[3]); // cmp [edi], 3
    if (static_cast<int32_t>(count) < 4) return;
    reinterpret_cast<EffectVarVtable *>(*reinterpret_cast<uint32_t *>(self->field_10688))->slot_64(self->field_10688, list[4]); // cmp [edi], 4
    if (static_cast<int32_t>(count) < 5) return;
    reinterpret_cast<EffectVarVtable *>(*reinterpret_cast<uint32_t *>(self->field_1068C))->slot_64(self->field_1068C, list[5]); // cmp [edi], 5
    if (static_cast<int32_t>(count) < 6) return;
    reinterpret_cast<EffectVarVtable *>(*reinterpret_cast<uint32_t *>(self->field_10690))->slot_64(self->field_10690, list[6]); // cmp [edi], 6
}
// 00417FC0 - clear the two blend-state fallback counters of
// clEffectAlphaRendering. `xor eax, eax` then two stores; eax is left 0.
// @lift 00417FC0
// @this ecx
// @class clEffectAlphaRendering
// @branches 0
// @indirect 0
void clEffectAlphaRendering__reset_counters(clEffectAlphaRendering *self)
{
    self->blend_state_fallback_a = 0;   // +0x10810
    self->blend_state_fallback_b = 0;   // +0x10814
}
// 00417FD0 - select and apply the blend state. The parameter block supplies
// the candidate at +0x18; when it is zero the two fallback counters are tried
// in order. The chosen index is then handed to the blend-state parameter
// object's vtable slot 0x64 together with param[0].
// @lift 00417FD0
// @this ecx
// @class clEffectAlphaRendering
// @branches 2
// @indirect 1
void clEffectAlphaRendering__set_blend_state(clEffectAlphaRendering *self, const uint32_t *param)
{
    self->blend_state_index = param[6];                    // +0x1080C = [edx+0x18]
    if (!self->blend_state_index)
        self->blend_state_index = self->blend_state_fallback_a;   // +0x10810
    if (!self->blend_state_index)
        self->blend_state_index = self->blend_state_fallback_b;   // +0x10814

    effectVarCall(reinterpret_cast<D3D10EffectVariable *>(self->blend_state_target),
                  0x64, param[0]);                         // +0x1065C, vtable[0x64]
}
// 00418020 - forward one pass parameter to the update routine of
// clEffectAlphaRendering (0x418050). Original ABI: this in ECX, the
// parameter at [ebp+8]; the callee pops the argument (`ret 4`).
// @lift 00418020
// @this ecx
// @class clEffectAlphaRendering
// @branches 0
// @indirect 0
void clEffectAlphaRendering__set_pass_param(clEffectAlphaRendering *self, void *param)
{
    clEffectAlphaRendering__update(self, param);   // 0x418050
}
// 00418040 - vtable slot 10 of clEffectAlphaRendering: return the current
// technique index. `mov eax, [ecx+0x106EC]; ret`.
// @lift 00418040
// @this ecx
// @class clEffectAlphaRendering
// @branches 0
// @indirect 0
uint32_t clEffectAlphaRendering__current_technique_index(clEffectAlphaRendering *self)
{
    return self->current_technique_index;   // +0x106EC
}
// 00418770 - bind one parameter object of clEffectAlphaRendering. this in
// ECX, two byte flags on the stack (`ret 8`). When +0x107BC is set it is
// handed to the render object's vtable slot 0x68 (third argument 0);
// otherwise the slot is selected from the render state and the state byte at
// +0x44 is passed along. The slot is published at render state +0xA0.
// @lift 00418770
// @this ecx
// @class clEffectAlphaRendering
// @branches 6
// @indirect 2
// @extra 0x68 0x107BC
void clEffectAlphaRendering__set_depth_stencil_state(clEffectAlphaRendering *self, uint8_t flagA, uint8_t flagB)
{
    void *object = reinterpret_cast<void *>(g_EABAA8);                         // [0xEABAA8]
    RenderMrtState *state = reinterpret_cast<RenderMrtState *>(g_PRENDERSTATE); // [0xEAF49C]
    uint32_t param = *reinterpret_cast<uint32_t *>(reinterpret_cast<uint8_t *>(self) + 0x107BC);   // +0x107BC

    if (param) {
        if (object) {
            void **vtable = *reinterpret_cast<void ***>(object);
            using Fn = void (*)(void *, uint32_t, uint32_t);
            reinterpret_cast<Fn>(vtable[0x68 / 4])(object, param, 0);          // call [ecx+0x68]
        }
    } else {
        uint32_t arg = state->flag_44;                                          // movzx ecx, byte [esi+0x44]
        if (flagA)
            param = flagB ? state->field_2C : state->field_28;                  // +0x2C : +0x28
        else
            param = flagB ? state->field_34 : state->field_30;                  // +0x34 : +0x30
        if (object) {
            void **vtable = *reinterpret_cast<void ***>(object);
            using Fn = void (*)(void *, uint32_t, uint32_t);
            reinterpret_cast<Fn>(vtable[0x68 / 4])(object, param, arg);         // call [edx+0x68]
        }
    }
    state->current_A0 = param;                                                 // [esi+0xA0]
}
// 00419550 - clEffectCascadeDepthBufferShadow::begin_pass (vtable slot 13).
// Binds the 8-slot MRT for the cascade-shadow pass, then selects the cascade
// camera and pushes its viewport.
// The MRT state block is eight dwords: state[0] is the target obtained from the
// lazy singleton (0083AFA0) at +0x188, state[1..7] are zero. The last argument
// of the bind call ([scene+0x8B8]) is pushed first, so it is the depth-stencil
// argument - LIKELY by argument position only. The cascade cache at [0xEAF4B0]
// keeps a current index (+0xEEC), the selected element pointer (+0xEE8, stride
// 0x1A8), the index the element was requested for (+0xEFC) with a float to
// compare (+0xEF0), and a mode byte (+0xF00) that forces two fixed elements.
// The viewport is {0,0,screen.width,screen.height,0.0,1.0} from [0xEC29C0].
// @lift 00419550
// @this ecx
// @class clEffectCascadeDepthBufferShadow
// @delegated 0x4 0x8 0xB4  (ECX is reused for two other objects here, not this)
// @branches 8
// @indirect 4
void clEffectCascadeDepthBufferShadow__begin_pass(clEffectCascadeDepthBufferShadow *self)
{
    uint32_t scene = g_PSCENEROOT;               // 0041956A: mov ebx, dword ptr [0xead0b0]
    uint32_t renderState = g_PRENDERSTATE;       // 00419564: mov eax, dword ptr [0xeaf49c]
    uint32_t singleton = lazy_singleton_getter(); // 00419578: call 0x83afa0
    if (g_A5C33F)                               // 0041957D: cmp byte ptr [0xa5c33f], 0
        reinterpret_cast<void (*)(uint32_t)>(g_943170)(g_EABAAC); // 0041958D: call [0x943170]
    uint32_t target = *reinterpret_cast<uint32_t *>(singleton + 0x188); // 0041959A: mov esi, [esi+0x188]
    if (g_A5C33F)                               // 00419593: cmp byte ptr [0xa5c33f], 0
        reinterpret_cast<void (*)(uint32_t)>(g_94316C)(g_EABAAC); // 004195A7: call [0x94316c]

    uint32_t renderer = g_EABAA8;                // 004195B3: mov ecx, dword ptr [0xeabaa8]
    uint32_t state[8] = {0};                     // 004195C1..004195D9: state[1..7] = 0
    state[0] = target;                          // 004195E7: mov dword ptr [esp+0x24], esi
    EffectRendererVtableCascade *rendererVtable = reinterpret_cast<EffectRendererVtableCascade *>(
        *reinterpret_cast<uint32_t *>(renderer)); // 004195DD/004195DF: call [eax+0x60]
    rendererVtable->slot_60(renderer, 8, state,
                           *reinterpret_cast<uint32_t *>(scene + 0x8B8)); // 004195EB (pushed first)

    *reinterpret_cast<uint32_t *>(renderState + 0xB4) = 1; // 004195F3: mov dword ptr [ecx+0xb4], 1

    uint32_t cascadeIndex = self->cascade_index; // 004195FD: mov ecx, dword ptr [edi+0x10778]
    EffectCascadeCache *cache = reinterpret_cast<EffectCascadeCache *>(g_EAF4B0); // 00419603
    if (cache->index_EEC != cascadeIndex)        // 00419609: cmp dword ptr [esi+0xeec], ecx
    {
        cache->index_EEC = cascadeIndex;         // 0041961B: mov dword ptr [esi+0xeec], ecx
        uint32_t element = reinterpret_cast<uint32_t>(cache) + cascadeIndex * 0x1A8; // 00419613/00419619
        cache->element_EE8 = element;            // 00419621: mov dword ptr [esi+0xee8], eax
        if (cascadeIndex == cache->requested_EFC  // 00419627: cmp ecx, dword ptr [esi+0xefc]
            && cache->compare_EF0 == 0.0f)       // 0041962F fcom; 0041963A jp (unordered skips)
            cache->element_EE8 = reinterpret_cast<uint32_t>(cache) + 0xD40; // 00419642
        if (cache->mode_F00 != 0                 // 00419648: cmp byte ptr [esi+0xf00], bl
            && (cascadeIndex == 0 || cascadeIndex == 1)) // 00419650/00419654
            cache->element_EE8 = reinterpret_cast<uint32_t>(cache) + 0x9F0; // 0041965F
    }

    uint32_t screen = g_PSCREENSIZE;             // 00419665: mov ecx, dword ptr [0xec29c0]
    EffectViewportRect rect;
    rect.left = 0;                              // 0041968D: mov dword ptr [esp+0x38], ebx
    rect.top = 0;                               // 00419691: mov dword ptr [esp+0x3c], ebx
    rect.width = *reinterpret_cast<uint32_t *>(screen + 0x4);  // 00419673: mov dword ptr [esp+0x3c], edx
    rect.height = *reinterpret_cast<uint32_t *>(screen + 0x8); // 00419680: mov dword ptr [esp+0x40], ecx
    rect.min_depth = 0.0f;                       // 004195ED fldz, 0041967A fstp
    rect.max_depth = 1.0f;                       // 0041967E fld1, 00419688 fstp
    rendererVtable->slot_78(renderer, 1, &rect); // 00419695/00419697: call [edx+0x78]
    KEEP_security_check_cookie();                // 004196A8, cookie g_A57ABC
}
// 00419B80 - bind the current MRT slot. this in ECX, two byte flags on the
// stack (`ret 8`). When self->mrt_slot is set it is handed to the render
// object's vtable slot 0x68 (third argument 0); otherwise the slot is picked
// from the render state (flag A selects 0x28/0x2C or 0x30/0x34, flag B the
// pair member) and the state byte at +0x44 is passed along. The chosen slot
// is published at render state +0xA0.
// @lift 00419B80
// @this ecx
// @class clEffectDeferredRendering
// @branches 6
// @extra 0x68
// @indirect 2
void clEffectDeferredRendering__set_mrt_slot(clEffectDeferredRendering *self, uint8_t flagA, uint8_t flagB)
{
    void *object = reinterpret_cast<void *>(g_EABAA8);                    // [0xEABAA8]
    RenderMrtState *state = reinterpret_cast<RenderMrtState *>(g_PRENDERSTATE);  // [0xEAF49C]
    uint32_t slot = self->mrt_slot;                                        // +0x11208

    if (slot) {
        if (object) {
            void **vtable = *reinterpret_cast<void ***>(object);
            using Fn = void (*)(void *, uint32_t, uint32_t);
            reinterpret_cast<Fn>(vtable[0x68 / 4])(object, slot, 0);       // call [ecx+0x68]
        }
    } else {
        uint32_t arg = state->flag_44;                                     // movzx ecx, byte [esi+0x44]
        if (flagA)
            slot = flagB ? state->field_2C : state->field_28;              // +0x2C : +0x28
        else
            slot = flagB ? state->field_34 : state->field_30;              // +0x34 : +0x30
        if (object) {
            void **vtable = *reinterpret_cast<void ***>(object);
            using Fn = void (*)(void *, uint32_t, uint32_t);
            reinterpret_cast<Fn>(vtable[0x68 / 4])(object, slot, arg);     // call [edx+0x68]
        }
    }
    state->current_A0 = slot;                                              // [esi+0xA0]
}
// ---------------------------------------------------------------------------
// 00419C00 deferred_renderer_create   [summarized]
// difficulty hard; lifted body 1551 lines; this=esi; 118 field
// offsets; 3 branches; 242 indirect dispatches.
// direct calls: d3dx10_effect_create_from_file, KEEP_security_check_cookie
// guest globals: 99CB2C,99CB54,99CB60,99CFDC,99CFF8,99D000,99D008,99D010,99D01C,99D024,99D02C,99D034,99D03C,99D044,99DAA0,99DAB0,99DABC,99DAC8,99DADC,99DAF0,99DB04,99DB18,99DB2C,99DB40,99DB5C,99DB70,99DB84,99DB98,99DBA8,99DBB8,99DBC4,99DBD0,99DBDC,99DBF0,99DC04,99DC18,99DC2C,99DC40,99DC54,99DC64,99DC78,99DC8C,99DCA0,99DCB4,99DCC8,99DCDC,99DCF4,99DD08,99DD20,99DD34,99DD48,99DD60,99DD70,99DD80,99DD90,99DDA4,99DDB8,99DDCC,99DDE4,99DDF4,99DE00,99DE0C,99DE20,99DE30,99DE3C,99DE4C,99DE58,99DE64,99DE70,99DE80,99DE94,99DEA8,99DEBC,99DECC,99DEE4,99DEFC,99DF14,99DF2C,99DF40,99DF4C,99DF58,99DF68,99DF7C,99DF90,99DFA4,99DFBC,99DFD4,99DFEC,99E008,99E018,99E020,99E034,99E048,99E05C,99E070,99E084,99E09C,99E0B4,99E0D4,99E0F4,99E118,99E12C,99E140,99E150,99E164,99E178,99E190,99E1A8,99E1B8,99E1D0,99E1E4,99E1F8,99E208,99E21C,99E22C,99E23C,99E24C,99E264,99E278,99E28C,99E2A8,99E2BC,99E2D8,99E2EC,99E300,99E30C,99E31C,99E328,99E33C,99E34C,99E358,99E364,A57ABC,A94F80
// Lifted body: lift/00419C00.c   facts: notes/facts/00419C00.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 0041AEC0 effect__member_0041AEC0   [summarized]
// difficulty medium; lifted body 165 lines; this=edi; 6 field
// offsets; 12 branches; 10 indirect dispatches.
// direct calls: (none)
// guest globals: 943180,9431C0,EC29D4
// Lifted body: lift/0041AEC0.c   facts: notes/facts/0041AEC0.md
// ---------------------------------------------------------------------------
// 0041B070 - reset the deferred renderer: for each of the three parameter
// objects at +0x10B00/+0x10C44/+0x10ECC, call the render object's method at
// vtable offset 0x8C with a zeroed vec4. Then clear +0x111FC/+0x11200.
// The trailing 0x8C68A1 is __security_check_cookie (cookie g_A57ABC).
// @lift 0041B070
// @this edi
// @class clEffectDeferredRendering
// @branches 0
// @indirect 3
// @extra 0x10B00 0x10C44 0x10ECC (parameter objects not named in the corpus layout)
void clEffectDeferredRendering__reset(clEffectDeferredRendering *self)
{
    void *renderObject = reinterpret_cast<void *>(g_EABAA8);   // [0xEABAA8]
    float zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};                  // fldz + 4 stores

    void **vtable = *reinterpret_cast<void ***>(renderObject);  // [esi]
    using Fn = void (*)(void *, void *, float *);
    Fn method = reinterpret_cast<Fn>(vtable[0x8C / 4]);         // [vtable+0x8C]

    void *param = *reinterpret_cast<void **>(reinterpret_cast<uint8_t *>(self) + 0x10B00);
    method(renderObject, param, zero);
    param = *reinterpret_cast<void **>(reinterpret_cast<uint8_t *>(self) + 0x10C44);
    method(renderObject, param, zero);
    param = *reinterpret_cast<void **>(reinterpret_cast<uint8_t *>(self) + 0x10ECC);
    method(renderObject, param, zero);

    self->zero_init_block_111E8[5] = 0;   // +0x111FC
    self->zero_init_block_11200[0] = 0;   // +0x11200

    KEEP_security_check_cookie();          // 0x8C68A1, cookie g_A57ABC
}
// 0041B100 - prepare a deferred-render pass: align the stack, then run the
// geometry-transform helper (0x41B3C0) and the resource/effect registry
// setup (0x41B120) on this object. No return value.
// @lift 0041B100
// @this ecx
// @class clEffectDeferredRendering
// @branches 0
// @indirect 0
void clEffectDeferredRendering__begin_pass(clEffectDeferredRendering *self)
{
    fpu_heavy_transform_geometry_0041B3C0(self);   // 0x41B3C0
    d3d10_resource_effect_registry_0041B120(self);  // 0x41B120
}
// 0041D540 - clEffectDeferredRendering::set_light_list. this in ECX (moved
// to EDI), the list on the stack (ret 4): list[0] is the used count, list[1+k]
// the value for light slot k. Seven slots at +0x10F48 (stride 4) are each
// bound through their own vtable slot +0x64 when the count reaches them; the
// slot at +0x10F60 is bound through slot +0x74 with the count, and the count
// is latched at +0x11168 with +0x11160 set to 0x40 for count 0 else 0.
// @lift 0041D540
// @this edi
// @class clEffectDeferredRenderingLights
// @branches 7
// @indirect 7
void clEffectDeferredRendering__set_light_list(clEffectDeferredRenderingLights *self, uint32_t *list)
{
    for (int k = 0; k < 6; k++)             // cmp [esi], k; jl
    {
        if (static_cast<int32_t>(list[0]) < k)  // jl 0x41d561
            continue;
        uint32_t slot = reinterpret_cast<uint32_t>(self->light_slots[k]); // mov eax, [edi + 0x10f48 + k*4]
        reinterpret_cast<EffectVarVtable *>(*reinterpret_cast<uint32_t *>(slot))->slot_64(
            slot, list[k + 1]);            // call [ecx + 0x64]
    }
    uint32_t slot6 = reinterpret_cast<uint32_t>(self->light_slots[6]); // mov eax, [edi + 0x10f60]
    reinterpret_cast<EffectVarVtable *>(*reinterpret_cast<uint32_t *>(slot6))->slot_74(
        slot6, list[0]);                   // call [ecx + 0x74] (no count test)
    self->field_11168 = list[0];            // mov [edi + 0x11168], ecx
    self->field_11160 = 0;                  // mov [edi + 0x11160], 0
    if (list[0] == 0)                       // cmp [esi], 0
        self->field_11160 = 0x40;           // mov [edi + 0x11160], 0x40
}
// ---------------------------------------------------------------------------
// 0041D610 clEffectDeferredRendering__bind_gbuffer   [summarized]
// difficulty medium; lifted body 162 lines; this=esi; 22 field
// offsets; 5 branches; 5 indirect dispatches.
// direct calls: clEffectBase__get_pass_desc
// guest globals: 98BCBC,EABAA8,EAD0B0,EAF49C
// Lifted body: lift/0041D610.c   facts: notes/facts/0041D610.md
// ---------------------------------------------------------------------------
// 0041D950 - release the seven 0x144-byte MRT sub-objects embedded at
// +0x10624: each one is released through its own vtable slot 1.
// The `lea` at +0x10624 is why no this-relative field offset is listed.
// @lift 0041D950
// @this ecx
// @class clEffectDeferredRendering
// @branches 1
// @indirect 1
void clEffectDeferredRendering__release_mrt_set(clEffectDeferredRendering *self)
{
    for (int i = 0; i < 7; ++i) {
        uint8_t *entry = reinterpret_cast<uint8_t *>(self) + 0x10624 + i * 0x144;
        void **vtable = *reinterpret_cast<void ***>(entry);        // mov eax, [esi]
        using ReleaseFn = void (*)(void *);
        reinterpret_cast<ReleaseFn>(vtable[1])(entry);             // call [eax+4], ecx = entry
    }
}
// 0041DA80 - clEffectDepthBufferShadow::set_shadow_params. this in ECX, one
// stack argument (ret 4). When the shadow map at +0x10624 exists: feeds it to
// the renderer singleton [0xEABAA8] (slot +0x90 with (3, 1.0f, 0)), clears a
// 8-dword state block (slot +0x60), clears the render-state flag at
// [0xEAF49C]+0xB4 and pushes a (arg x arg) viewport rectangle (slot +0x78).
// @lift 0041DA80
// @this ecx
// @class clEffectDepthBufferShadow
// @delegated 0x78 0x90
// @branches 1
// @indirect 3
void clEffectDepthBufferShadow__set_shadow_params(clEffectDepthBufferShadow *self, uint32_t size)
{
    // @delegated 0x78/0x90: ECX is reloaded with the renderer vtable before
    // those accesses - they are vtable slots, not fields of this.
    if (!self->shadow_map)                 // cmp eax, ebx; je 0x41db2e
        return;
    uint32_t renderer = g_EABAA8;           // mov esi, dword ptr [0xeabaa8]
    reinterpret_cast<EffectRendererVtable *>(*reinterpret_cast<uint32_t *>(renderer))->slot_90(
        renderer, reinterpret_cast<uint32_t>(self->shadow_map), 3, 1.0f, 0); // call [ecx + 0x90]
    uint32_t state[8] = {0};
    reinterpret_cast<EffectRendererVtable *>(*reinterpret_cast<uint32_t *>(renderer))->slot_60(
        renderer, 8, state);               // call [eax + 0x60]
    reinterpret_cast<EffectRenderState *>(g_PRENDERSTATE)->field_B4 = 0;           // mov dword ptr [edi + 0xb4], ebx
    EffectRect rect;                       // [ebp - 0x1c] .. [ebp - 0x10]
    rect.left = 0;                         // mov dword ptr [ebp - 0x1c], ebx
    rect.top = 0;                          // mov dword ptr [ebp - 0x18], ebx
    rect.right = size;                     // mov dword ptr [ebp - 0x14], eax
    rect.bottom = size;                    // mov dword ptr [ebp - 0x10], eax
    float near_far[2] = {0.0f, 1.0f};       // [ebp - 0xc], [ebp - 8]
    (void)near_far;
    reinterpret_cast<EffectRendererVtable *>(*reinterpret_cast<uint32_t *>(renderer))->slot_78(
        renderer, 1, &rect, renderer);     // call [ecx + 0x78]
    KEEP_security_check_cookie();          // 0x8C68A1, cookie g_A57ABC
}
// ---------------------------------------------------------------------------
// 0041DB40 clEffectSpotLightShadow__create   [summarized]
// difficulty medium; lifted body 320 lines; this=edi; 13 field
// offsets; 3 branches; 31 indirect dispatches.
// direct calls: d3dx10_effect_create_from_file, KEEP_security_check_cookie
// guest globals: 99CB54,99CB60,99CFDC,99CFF8,99D000,99D008,99D010,99D01C,99D024,99D02C,99D034,99D03C,99D044,99DB98,99DBA8,99DBC4,99DBDC,99DBF0,99DC04,99DC18,99DC2C,99DC40,99DC78,99E3C8,99E3DC,99E3E8,99E3F8,A57ABC
// Lifted body: lift/0041DB40.c   facts: notes/facts/0041DB40.md
// ---------------------------------------------------------------------------
// 0041E240 - clEffectDepthBufferShadow::get_pass. this in ECX, two stack
// arguments (ret 8). Resolves the pass object for (arg0, arg1): a -1 arg1
// asks the object itself first (vtable +0x28); a negative current layer uses
// the flat table at +0x18, otherwise layer*0x80 across the tables at +0x41C.
// A null resolution returns E_FAIL. The pass object's slot +0x10 is called
// with arg0, then the result's slot +0x1C with 0. Finally the cascade index at
// +0x10620 (1..3) selects a renderer slot whose field +0x9C is updated.
// @lift 0041E240
// @this esi
// @class clEffectDepthBufferShadow
// @branches 8
// @indirect 4
uint32_t clEffectDepthBufferShadow__get_pass(clEffectDepthBufferShadow *self, uint32_t arg0, int32_t index)
{
    if (index == -1)                       // cmp eax, -1
        reinterpret_cast<EffectShadowVtable *>(self->vtable)->slot_28(self); // call [eax + 0x28]
    void *pass;
    if (self->current_layer < 0)            // test ecx, ecx; jns
        pass = self->flat_effects[index];   // mov ecx, [esi + eax*4 + 0x18]
    else
        pass = self->layer_effects[(self->current_layer << 7) + index]; // mov ecx, [esi + ecx*4 + 0x41c]
    if (!pass)                             // test ecx, ecx; jne
        return 0x80004005;                  // E_FAIL
    uint32_t resolved = reinterpret_cast<EffectPassVtable *>(*reinterpret_cast<uint32_t *>(pass))->slot_10(pass, arg0); // call [eax + 0x10]
    reinterpret_cast<EffectPassVtable2 *>(*reinterpret_cast<uint32_t *>(resolved))->slot_1C(resolved, 0); // call [ecx + 0x1c]
    uint32_t cascade = static_cast<uint32_t>(self->cascade_index);  // mov eax, [esi + 0x10620]
    if (static_cast<int32_t>(cascade) < 0)  // js 0x41e2d2
        return 0;
    uint32_t selected;
    switch (cascade - 1)                   // dec eax; je / dec eax; je / dec eax; jne
    {
    case 0: selected = reinterpret_cast<EffectRenderState *>(g_PRENDERSTATE)->field_10; break;  // mov esi, [edi + 0x10]
    case 1: selected = reinterpret_cast<EffectRenderState *>(g_PRENDERSTATE)->field_14; break;  // mov esi, [edi + 0x14]
    case 2: selected = reinterpret_cast<EffectRenderState *>(g_PRENDERSTATE)->field_18; break;  // mov esi, [edi + 0x18]
    default: return 0;
    }
    uint32_t renderer = g_EABAA8;           // mov eax, dword ptr [0xeabaa8]
    if (renderer)                          // test eax, eax; je
    {
        reinterpret_cast<EffectRendererVtable *>(*reinterpret_cast<uint32_t *>(renderer))->slot_74(
            renderer, selected);           // call [ecx + 0x74]
        reinterpret_cast<EffectRenderState *>(g_PRENDERSTATE)->field_9C = selected; // mov dword ptr [edi + 0x9c], esi
    }
    return 0;
}
// 0041E2E0 - store the argument as the active cascade index of
// clEffectDepthBufferShadow (`ret 4`, this in ECX, argument at [ebp+8]).
// @lift 0041E2E0
// @this ecx
// @class clEffectDepthBufferShadow
// @branches 0
// @indirect 0
void clEffectDepthBufferShadow__set_cascade(clEffectDepthBufferShadow *self, int32_t cascade)
{
    self->cascade_index = cascade;   // +0x10620
}
// ---------------------------------------------------------------------------
// 0041E390 SimpleRendering__create   [summarized]
// difficulty medium; lifted body 341 lines; this=edi; 19 field
// offsets; 2 branches; 43 indirect dispatches.
// direct calls: d3dx10_effect_create_from_file, KEEP_security_check_cookie
// guest globals: 99CB54,99CB60,99CFDC,99CFF8,99D000,99D008,99D010,99E458,99E46C,99E484,99E49C,99E4B4,99E4CC,99E4E4,99E4FC,99E518,99E530,99E544,99E554,99E564,99E57C,99E590,99E5A4,99E5B8,99E5CC,99E5E4,99E604,A57ABC
// Lifted body: lift/0041E390.c   facts: notes/facts/0041E390.md
// ---------------------------------------------------------------------------
// 0041E9B0 - vtable slot 10 of clEffectForwardRendering: return the current
// technique index. `mov eax, [ecx+0x10650]; ret`.
// @lift 0041E9B0
// @this ecx
// @class clEffectForwardRendering
// @branches 0
// @indirect 0
uint32_t clEffectForwardRendering__current_technique_index(clEffectForwardRendering *self)
{
    return self->current_technique_index;   // +0x10650
}
// 0041EBA0 - bind one parameter object of clEffectForwardRendering. this in
// ECX, two byte flags on the stack (`ret 8`). When +0x10670 is set it is
// handed to the render object's vtable slot 0x68 (third argument 0);
// otherwise the slot is selected from the render state and the state byte at
// +0x44 is passed along. The slot is published at render state +0xA0.
// @lift 0041EBA0
// @this ecx
// @class clEffectForwardRendering
// @branches 6
// @indirect 2
// @extra 0x68 (vtable slot offset of the render object, not a field of this)
void clEffectForwardRendering__set_param(clEffectForwardRendering *self, uint8_t flagA, uint8_t flagB)
{
    void *object = reinterpret_cast<void *>(g_EABAA8);                         // [0xEABAA8]
    RenderMrtState *state = reinterpret_cast<RenderMrtState *>(g_PRENDERSTATE); // [0xEAF49C]
    uint32_t param = reinterpret_cast<uintptr_t>(self->param_block);            // +0x10670

    if (param) {
        if (object) {
            void **vtable = *reinterpret_cast<void ***>(object);
            using Fn = void (*)(void *, uint32_t, uint32_t);
            reinterpret_cast<Fn>(vtable[0x68 / 4])(object, param, 0);          // call [ecx+0x68]
        }
    } else {
        uint32_t arg = state->flag_44;                                          // movzx ecx, byte [esi+0x44]
        if (flagA)
            param = flagB ? state->field_2C : state->field_28;                  // +0x2C : +0x28
        else
            param = flagB ? state->field_34 : state->field_30;                  // +0x34 : +0x30
        if (object) {
            void **vtable = *reinterpret_cast<void ***>(object);
            using Fn = void (*)(void *, uint32_t, uint32_t);
            reinterpret_cast<Fn>(vtable[0x68 / 4])(object, param, arg);         // call [edx+0x68]
        }
    }
    state->current_A0 = param;                                                 // [esi+0xA0]
}
// ---------------------------------------------------------------------------
// 0041ECE0 clEffectGodRayRendering__create   [summarized]
// difficulty medium; lifted body 157 lines; this=edi; 9 field
// offsets; 1 branches; 20 indirect dispatches.
// direct calls: d3dx10_effect_create_from_file, KEEP_security_check_cookie
// guest globals: 99CFDC,99E664,99E678,99E68C,99E69C,99E6B0,99E6C4,99E6D0,99E6DC,99E6EC,99E6FC,A57ABC
// Lifted body: lift/0041ECE0.c   facts: notes/facts/0041ECE0.md
// ---------------------------------------------------------------------------
// 0041EE70 - vtable slot 10 of clEffectGodRayRendering: return the current
// technique index. `mov eax, [ecx+0x10620]; ret`.
// @lift 0041EE70
// @this ecx
// @class clEffectGodRayRendering
// @branches 0
// @indirect 0
uint32_t clEffectGodRayRendering__current_technique_index(clEffectGodRayRendering *self)
{
    return self->current_technique_index;   // +0x10620
}
// 0041EE80 - bind the texture object of clEffectGodRayRendering. this in
// ECX, two byte flags on the stack (`ret 8`). When +0x1064C is set it is
// handed to the render object's vtable slot 0x68 (third argument 0);
// otherwise the slot is selected from the render state and the state byte at
// +0x44 is passed along. The slot is published at render state +0xA0.
// @lift 0041EE80
// @this ecx
// @class clEffectGodRayRendering
// @branches 6
// @indirect 2
// @extra 0x68 (vtable slot offset of the render object, not a field of this)
void clEffectGodRayRendering__set_texture(clEffectGodRayRendering *self, uint8_t flagA, uint8_t flagB)
{
    void *object = reinterpret_cast<void *>(g_EABAA8);                         // [0xEABAA8]
    RenderMrtState *state = reinterpret_cast<RenderMrtState *>(g_PRENDERSTATE); // [0xEAF49C]
    uint32_t texture = reinterpret_cast<uintptr_t>(self->texture);              // +0x1064C

    if (texture) {
        if (object) {
            void **vtable = *reinterpret_cast<void ***>(object);
            using Fn = void (*)(void *, uint32_t, uint32_t);
            reinterpret_cast<Fn>(vtable[0x68 / 4])(object, texture, 0);        // call [ecx+0x68]
        }
    } else {
        uint32_t arg = state->flag_44;                                          // movzx ecx, byte [esi+0x44]
        if (flagA)
            texture = flagB ? state->field_2C : state->field_28;                // +0x2C : +0x28
        else
            texture = flagB ? state->field_34 : state->field_30;                // +0x34 : +0x30
        if (object) {
            void **vtable = *reinterpret_cast<void ***>(object);
            using Fn = void (*)(void *, uint32_t, uint32_t);
            reinterpret_cast<Fn>(vtable[0x68 / 4])(object, texture, arg);       // call [edx+0x68]
        }
    }
    state->current_A0 = texture;                                               // [esi+0xA0]
}
// ---------------------------------------------------------------------------
// 0041F2C0 clEffectLensFlare__create   [summarized]
// difficulty medium; lifted body 193 lines; this=edi; 8 field
// offsets; 2 branches; 21 indirect dispatches.
// direct calls: d3dx10_effect_create_from_file, KEEP_security_check_cookie
// guest globals: 99CB54,99CB60,99CFDC,99CFF8,99DB5C,99DB70,99DB84,99DB98,99DBA8,99DC78,99E764,99E774,99E780,A57ABC
// Lifted body: lift/0041F2C0.c   facts: notes/facts/0041F2C0.md
// ---------------------------------------------------------------------------
// 0041F720 - bind the texture object of clEffectLensFlare. this in ECX, two byte flags on the stack (`ret 8`).
// When +0x10640 is set it is handed to the render object's vtable slot 0x68
// (third argument 0); otherwise the slot is selected from the render state
// and the state byte at +0x44 is passed along. The slot is published at
// render state +0xA0.
// @lift 0041F720
// @this ecx
// @class clEffectLensFlare
// @branches 6
// @indirect 2
// @extra 0x68 (vtable slot offset of the render object, not a field of this)
void clEffectLensFlare__set_texture(clEffectLensFlare *self, uint8_t flagA, uint8_t flagB)
{
    void *object = reinterpret_cast<void *>(g_EABAA8);                         // [0xEABAA8]
    RenderMrtState *state = reinterpret_cast<RenderMrtState *>(g_PRENDERSTATE); // [0xEAF49C]
    uint32_t param = reinterpret_cast<uintptr_t>(self->texture);   // +0x10640

    if (param) {
        if (object) {
            void **vtable = *reinterpret_cast<void ***>(object);
            using Fn = void (*)(void *, uint32_t, uint32_t);
            reinterpret_cast<Fn>(vtable[0x68 / 4])(object, param, 0);          // call [ecx+0x68]
        }
    } else {
        uint32_t arg = state->flag_44;                                          // movzx ecx, byte [esi+0x44]
        if (flagA)
            param = flagB ? state->field_2C : state->field_28;                  // +0x2C : +0x28
        else
            param = flagB ? state->field_34 : state->field_30;                  // +0x34 : +0x30
        if (object) {
            void **vtable = *reinterpret_cast<void ***>(object);
            using Fn = void (*)(void *, uint32_t, uint32_t);
            reinterpret_cast<Fn>(vtable[0x68 / 4])(object, param, arg);         // call [edx+0x68]
        }
    }
    state->current_A0 = param;                                                 // [esi+0xA0]
}
// ---------------------------------------------------------------------------
// 0041F7F0 clEffectNamCam__create   [summarized]
// difficulty medium; lifted body 184 lines; this=edi; 8 field
// offsets; 3 branches; 19 indirect dispatches.
// direct calls: d3dx10_effect_create_from_file, KEEP_security_check_cookie
// guest globals: 99CB54,99CB60,99CFDC,99DB84,99DC78,99E7DC,99E7F0,99E7FC,99E808,99E814,99E820,A57ABC,EABAA8
// Lifted body: lift/0041F7F0.c   facts: notes/facts/0041F7F0.md
// ---------------------------------------------------------------------------
// 0041FA10 - push a blend-state value to the render state and the global
// render object. When [0xEABAA8] is null only the render-state field at
// [0xEAF49C]+0xA4 is written; otherwise the object's method at vtable
// offset 0x64 is called with (object, arg, zeroed vec4, -1). Note that ECX
// holds *object (the vtable pointer), not the object, at that call.
// @lift 0041FA10
// @this none
// @branches 1
// @indirect 1
void clEffectBase__set_blend_state(uint32_t arg)
{
    void *object = reinterpret_cast<void *>(g_EABAA8);        // [0xEABAA8]
    uint32_t *renderState = reinterpret_cast<uint32_t *>(g_PRENDERSTATE);   // [0xEAF49C]

    if (!object) {
        renderState[0xA4 / 4] = arg;                          // [edi+0xA4]
        return;
    }

    float zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};                 // fldz + 4 stores
    void **vtable = *reinterpret_cast<void ***>(object);      // ecx = [eax]
    using Fn = void (*)(void *, uint32_t, float *, int);
    reinterpret_cast<Fn>(vtable[0x64 / 4])(object, arg, zero, -1);   // call [ecx+0x64]

    renderState[0xA4 / 4] = arg;                              // [edi+0xA4]
}
// ---------------------------------------------------------------------------
// 0041FC10 PostEffect_ex_1_2__create   [summarized]
// difficulty hard; lifted body 763 lines; this=esi; 62 field
// offsets; 2 branches; 126 indirect dispatches.
// direct calls: d3dx10_effect_create_from_file, KEEP_security_check_cookie
// guest globals: 918370,99CB2C,99E358,99E774,99E87C,99E894,99E8A8,99E8BC,99E8D0,99E8E4,99E8F8,99E90C,99E91C,99E92C,99E944,99E95C,99E974,99E990,99E9AC,99E9C8,99E9DC,99E9E0,99E9F0,99EA00,99EA0C,99EA18,99EA24,99EA34,99EA48,99EA54,99EA60,99EA6C,99EA7C,99EA8C,99EAAC,99EAB4,99EAC0,99EAD0,99EADC,99EAE8,99EAF8,99EB04,99EB20,99EB2C,99EB3C,99EB48,99EB58,99EB68,99EB78,99EB8C,99EB98,99EBA4,99EBAC,99EBB4,99EBCC,99EBE4,99EBFC,99EC0C,99EC20,99EC38,99EC54,99EC68,99EC74,99EC90,99ECA0,A57ABC,EABAA8
// Lifted body: lift/0041FC10.c   facts: notes/facts/0041FC10.md
// ---------------------------------------------------------------------------
// 00420E00 - clEffectProjectionShadow::reset. this in ECX (moved to EDI).
// Clears the projection-shadow render state: hands the render target at
// +0x10628 and a 4-float clear colour (1,1,1,1) to renderer slot +0x8C,
// clears an 8-dword state block (slot +0x60), sets the render-state flag
// [0xEAF49C]+0xB4 and pushes a 0x400 x 0x400 viewport (slot +0x78).
// @lift 00420E00
// @this edi
// @class clEffectProjectionShadow
// @branches 0
// @indirect 3
void clEffectProjectionShadow__reset(clEffectProjectionShadow *self)
{
    uint32_t renderer = g_EABAA8;           // mov esi, dword ptr [0xeabaa8]
    float clear_color[4] = {1.0f, 1.0f, 1.0f, 1.0f};   // [ebp - 0x14 .. ebp - 8]
    reinterpret_cast<EffectRendererVtable *>(*reinterpret_cast<uint32_t *>(renderer))->slot_8C(
        renderer, reinterpret_cast<uint32_t>(self->render_target), clear_color); // call [eax + 0x8c]
    uint32_t state[8] = {0};
    reinterpret_cast<EffectRendererVtable *>(*reinterpret_cast<uint32_t *>(renderer))->slot_60(
        renderer, 8, state);               // call [eax + 0x60]
    reinterpret_cast<EffectRenderState *>(g_PRENDERSTATE)->field_B4 = 1; // mov dword ptr [ebx + 0xb4], 1
    EffectRect rect;                       // [ebp - 0x2c .. ebp - 0x20]
    rect.left = 0;                         // mov dword ptr [ebp - 0x2c], eax
    rect.top = 0;                          // mov dword ptr [ebp - 0x28], eax
    rect.right = 0x400;                    // mov dword ptr [ebp - 0x24], eax
    rect.bottom = 0x400;                   // mov dword ptr [ebp - 0x20], eax
    reinterpret_cast<EffectRendererVtable *>(*reinterpret_cast<uint32_t *>(renderer))->slot_78(
        renderer, 1, &rect, renderer);     // call [ecx + 0x78]
    KEEP_security_check_cookie();          // 0x8C68A1, cookie g_A57ABC
}
// 00420ED0 - clEffectProjectionShadow::begin_pass. this in ECX (unused apart
// from the ABI). Gets a singleton (0083AFA0) and its +0x188 field, optionally
// releases two globals guarded by the byte at [0xA5C33F], clears an 8-dword
// state block on the renderer [0xEABAA8] (slot +0x60), sets the render-state
// flag [0xEAF49C]+0xB4 and pushes a 0x550 x 0x300 viewport (slot +0x78).
// @lift 00420ED0
// @this ecx
// @class clEffectProjectionShadow
// @delegated 0x78
// @branches 2
// @indirect 4
void clEffectProjectionShadow__begin_pass(clEffectProjectionShadow *self)
{
    (void)self;
    uint32_t scene = g_PSCENEROOT;          // mov ebx, dword ptr [0xead0b0]
    uint32_t renderState = g_PRENDERSTATE;  // mov edi, dword ptr [0xeaf49c]
    uint32_t singleton = lazy_singleton_getter(); // call 0x83afa0
    uint32_t value = singleton;             // mov esi, eax
    if (g_A5C33F)                          // cmp byte ptr [0xa5c33f], 0
        reinterpret_cast<void (*)(uint32_t)>(g_943170)(g_EABAAC); // call dword ptr [0x943170]
    value = *reinterpret_cast<uint32_t *>(value + 0x188); // mov esi, [esi + 0x188]
    if (g_A5C33F)                          // cmp byte ptr [0xa5c33f], 0
        reinterpret_cast<void (*)(uint32_t)>(g_94316C)(g_EABAAC); // call dword ptr [0x94316c]
    uint32_t state[8] = {0};
    state[0] = value;                      // mov dword ptr [ebp - 0x3c], esi
    uint32_t renderer = g_EABAA8;           // mov ecx, dword ptr [0xeabaa8]
    reinterpret_cast<EffectRendererVtable *>(*reinterpret_cast<uint32_t *>(renderer))->slot_60(
        renderer, 8, state);               // call [eax + 0x60]
    reinterpret_cast<EffectRenderState *>(renderState)->field_B4 = 1; // mov dword ptr [edi + 0xb4], 1
    EffectRect rect;                       // [ebp - 0x1c .. ebp - 0x10]
    rect.left = 0;                         // mov dword ptr [ebp - 0x1c], ebx
    rect.top = 0;                          // mov dword ptr [ebp - 0x18], ebx
    rect.right = 0x550;                    // mov dword ptr [ebp - 0x14], 0x550
    rect.bottom = 0x300;                   // mov dword ptr [ebp - 0x10], 0x300
    reinterpret_cast<EffectRendererVtable *>(*reinterpret_cast<uint32_t *>(renderer))->slot_78(
        renderer, 1, &rect, renderer);     // call [ecx + 0x78] (ECX holds the renderer vtable here, not this)
    KEEP_security_check_cookie();          // 0x8C68A1, cookie g_A57ABC
    (void)scene;
}
// ---------------------------------------------------------------------------
// 00420FB0 clEffectProjectionShadow__create   [summarized]
// difficulty medium; lifted body 211 lines; this=ecx; 7 field
// offsets; 2 branches; 12 indirect dispatches.
// direct calls: d3dx10_effect_create_from_file, KEEP_security_check_cookie
// guest globals: 99CB54,99CB60,99CFDC,99CFF8,99D000,99D008,99D010,99DB98,99DBA8,99ECB4,A57ABC
// Lifted body: lift/00420FB0.c   facts: notes/facts/00420FB0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00421470 clEffectRetouch__create   [summarized]
// difficulty medium; lifted body 231 lines; this=edi; 12 field
// offsets; 2 branches; 29 indirect dispatches.
// direct calls: d3dx10_effect_create_from_file, KEEP_security_check_cookie
// guest globals: 99CB54,99CB60,99CFDC,99DC78,99EA54,99ED1C,99ED28,99ED38,99ED44,99ED4C,99ED58,99ED64,99ED70,99ED80,99ED8C,99ED9C,A57ABC
// Lifted body: lift/00421470.c   facts: notes/facts/00421470.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00421C50 clEffectToneBloom__create   [summarized]
// difficulty medium; lifted body 248 lines; this=esi; 19 field
// offsets; 2 branches; 38 indirect dispatches.
// direct calls: d3dx10_effect_create_from_file, KEEP_security_check_cookie
// guest globals: 99CB2C,99E9DC,99EA7C,99EAB4,99EF9C,99EFA8,99EFAC,99EFB0,99EFB4,99EFB8,99EFBC,99EFC0,99EFC4,99EFD4,99EFE8,99EFFC,99F014,99F020,99F02C,99F03C,A57ABC,A94EE8,EABAA8
// Lifted body: lift/00421C50.c   facts: notes/facts/00421C50.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00422780 effecttonebloom__00422780   [summarized]
// difficulty very-hard; lifted body 1084 lines; this=esi; 22 field
// offsets; 2 branches; 17 indirect dispatches.
// direct calls: render_apply_technique_pass, helper_clPlayerCar_0041F220, fpu_heavy_transform_geometry_00424360, clItemKouraParadice__member_004275B0, KEEP_security_check_cookie, KEEP_ArrayConstruct, KEEP_ArrayUnwind, thunk_ciatan_008F1BE2, thunk_cisin_008F1BFA, thunk_cicos_008F1C00, thunk_cipow_008F1C0C
// guest globals: 418B50,625D90,8F5E9C,9434CC,943658,99F048,A102E0,A10334,A17688,A176D0,A176D8,A17740,A177D8,A179A8,A17FD0,A18070,A18078,A57ABC,EABAA8,EAD0B0,EAF49C,EB1310,EB1314,EB1318,EB131C,EB1320,EB1324,EB1328,EB132C,EB1330,EB1334,EB1338,EB133C,EB1340,EB1344,EB1348,EB134C,EB1350,EB1354,EB1358,EB135C,EB1360,EB1364,EB1368,EB136C,EB1370,EB1374,EB1378,EB137C,EB1380,EB1384,EB1388,EB138C,EB1390,EC29D8,EC59A0,EC5B18,EC5B1C,EC5B20,EC5B24,EC5B28
// Lifted body: lift/00422780.c   facts: notes/facts/00422780.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00424680 clWaterDropManager__create   [summarized]
// difficulty medium; lifted body 128 lines; this=ecx; 6 field
// offsets; 0 branches; 11 indirect dispatches.
// direct calls: d3dx10_effect_create_from_file, KEEP_security_check_cookie
// guest globals: 99CB54,99CB60,99CFDC,99CFF8,99F080,99F098,99F0B0,99F0C4,A57ABC
// Lifted body: lift/00424680.c   facts: notes/facts/00424680.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004252A0 clEffectWaterRendering__create   [summarized]
// difficulty hard; lifted body 742 lines; this=edi; 51 field
// offsets; 2 branches; 107 indirect dispatches.
// direct calls: d3dx10_effect_create_from_file, KEEP_security_check_cookie
// guest globals: 99CB54,99CB60,99CFDC,99CFF8,99D000,99D008,99D010,99D01C,99D024,99D02C,99D034,99D03C,99D044,99D538,99DB5C,99DB70,99DB84,99DB98,99DBA8,99DBB8,99DBC4,99DBD0,99DBDC,99DBF0,99DC04,99DC18,99DC2C,99DC40,99DC54,99DC64,99E774,99F0D8,99F0EC,99F104,99F11C,99F134,99F14C,99F164,99F170,99F184,99F198,99F1B0,99F1BC,99F1CC,99F1DC,99F1EC,99F1FC,99F208,99F21C,99F22C,99F23C,99F250,99F264,99F278,99F290,99F2B0,99F2C4,99F2E0,99F2F8,99F310,99F324,99F33C,99F348,99F354,99F360,A57ABC
// Lifted body: lift/004252A0.c   facts: notes/facts/004252A0.md
// ---------------------------------------------------------------------------
// 00425FA0 - vtable slot 10 of clEffectWaterRendering: return the current
// technique index. `mov eax, [ecx+0x106E0]; ret`.
// @lift 00425FA0
// @this ecx
// @class clEffectWaterRendering
// @branches 0
// @indirect 0
uint32_t clEffectWaterRendering__current_technique_index(clEffectWaterRendering *self)
{
    return self->current_technique_index;   // +0x106E0
}
// 00426350 - bind one parameter object of clEffectWaterRendering. this in
// ECX, two byte flags on the stack (`ret 8`). When +0x1070C is set it is
// handed to the render object's vtable slot 0x68 (third argument 0);
// otherwise the slot is selected from the render state and the state byte at
// +0x44 is passed along. The slot is published at render state +0xA0.
// @lift 00426350
// @this ecx
// @class clEffectWaterRendering
// @branches 6
// @indirect 2
// @extra 0x68 (vtable slot offset of the render object, not a field of this)
void clEffectWaterRendering__set_param(clEffectWaterRendering *self, uint8_t flagA, uint8_t flagB)
{
    void *object = reinterpret_cast<void *>(g_EABAA8);                         // [0xEABAA8]
    RenderMrtState *state = reinterpret_cast<RenderMrtState *>(g_PRENDERSTATE); // [0xEAF49C]
    uint32_t param = reinterpret_cast<uintptr_t>(self->param_handle);   // +0x1070C

    if (param) {
        if (object) {
            void **vtable = *reinterpret_cast<void ***>(object);
            using Fn = void (*)(void *, uint32_t, uint32_t);
            reinterpret_cast<Fn>(vtable[0x68 / 4])(object, param, 0);          // call [ecx+0x68]
        }
    } else {
        uint32_t arg = state->flag_44;                                          // movzx ecx, byte [esi+0x44]
        if (flagA)
            param = flagB ? state->field_2C : state->field_28;                  // +0x2C : +0x28
        else
            param = flagB ? state->field_34 : state->field_30;                  // +0x34 : +0x30
        if (object) {
            void **vtable = *reinterpret_cast<void ***>(object);
            using Fn = void (*)(void *, uint32_t, uint32_t);
            reinterpret_cast<Fn>(vtable[0x68 / 4])(object, param, arg);         // call [edx+0x68]
        }
    }
    state->current_A0 = param;                                                 // [esi+0xA0]
}
// ---------------------------------------------------------------------------
// 00426760 clEffectWaterRippleRendering__create   [summarized]
// difficulty medium; lifted body 456 lines; this=edi; 25 field
// offsets; 2 branches; 55 indirect dispatches.
// direct calls: d3dx10_effect_create_from_file, KEEP_security_check_cookie
// guest globals: 99CB54,99CB60,99CFDC,99CFF8,99D000,99D008,99D010,99D01C,99D024,99D02C,99D034,99D03C,99D044,99D538,99DADC,99DAF0,99DB04,99DB18,99DB2C,99DB5C,99DB70,99DB84,99DB98,99DBA8,99DBB8,99DBC4,99DBDC,99DBF0,99DC04,99DC18,99DC2C,99DC40,99DC54,99DCA0,99F164,99F184,99F1FC,99F3C4,99F3E0,A57ABC
// Lifted body: lift/00426760.c   facts: notes/facts/00426760.md
// ---------------------------------------------------------------------------
// 00426F60 - vtable slot 10 of clEffectWaterRippleRendering: return the
// current technique index. `mov eax, [ecx+0x1067C]; ret`.
// @lift 00426F60
// @this ecx
// @class clEffectWaterRippleRendering
// @branches 0
// @indirect 0
uint32_t clEffectWaterRippleRendering__current_technique_index(clEffectWaterRippleRendering *self)
{
    return self->current_technique_index;   // +0x1067C
}
// ---------------------------------------------------------------------------
// 00426F70 effect__member_00426F70   [summarized]
// difficulty medium; lifted body 162 lines; this=esi; 11 field
// offsets; 3 branches; 12 indirect dispatches.
// direct calls: KEEP_security_check_cookie
// guest globals: A57ABC
// Lifted body: lift/00426F70.c   facts: notes/facts/00426F70.md
// ---------------------------------------------------------------------------
// 004270D0 - bind the parameter state object of clEffectWaterRippleRendering. this in ECX, two byte flags on the stack (`ret 8`).
// When +0x10688 is set it is handed to the render object's vtable slot 0x68
// (third argument 0); otherwise the slot is selected from the render state
// and the state byte at +0x44 is passed along. The slot is published at
// render state +0xA0.
// @lift 004270D0
// @this ecx
// @class clEffectWaterRippleRendering
// @branches 6
// @indirect 2
// @extra 0x68 (vtable slot offset of the render object, not a field of this)
void clEffectWaterRippleRendering__set_param(clEffectWaterRippleRendering *self, uint8_t flagA, uint8_t flagB)
{
    void *object = reinterpret_cast<void *>(g_EABAA8);                         // [0xEABAA8]
    RenderMrtState *state = reinterpret_cast<RenderMrtState *>(g_PRENDERSTATE); // [0xEAF49C]
    uint32_t param = reinterpret_cast<uintptr_t>(self->param_state_object);   // +0x10688

    if (param) {
        if (object) {
            void **vtable = *reinterpret_cast<void ***>(object);
            using Fn = void (*)(void *, uint32_t, uint32_t);
            reinterpret_cast<Fn>(vtable[0x68 / 4])(object, param, 0);          // call [ecx+0x68]
        }
    } else {
        uint32_t arg = state->flag_44;                                          // movzx ecx, byte [esi+0x44]
        if (flagA)
            param = flagB ? state->field_2C : state->field_28;                  // +0x2C : +0x28
        else
            param = flagB ? state->field_34 : state->field_30;                  // +0x34 : +0x30
        if (object) {
            void **vtable = *reinterpret_cast<void ***>(object);
            using Fn = void (*)(void *, uint32_t, uint32_t);
            reinterpret_cast<Fn>(vtable[0x68 / 4])(object, param, arg);         // call [edx+0x68]
        }
    }
    state->current_A0 = param;                                                 // [esi+0xA0]
}
// ---------------------------------------------------------------------------
// 0042C980 TrailLine__create   [summarized]
// difficulty medium; lifted body 196 lines; this=esi; 8 field
// offsets; 4 branches; 18 indirect dispatches.
// direct calls: d3dx10_effect_create_from_file, KEEP_security_check_cookie, memset
// guest globals: 99CB2C,99CB54,99CFF8,99F86C,99F874,99F8CC,99F8DC,99F8E4,99F8EC,99F8F4,99F900,A57ABC,EABAA8
// Lifted body: lift/0042C980.c   facts: notes/facts/0042C980.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00434440 asset_start_cam_chara_canm_00434440   [summarized]
// difficulty very-hard; lifted body 35594 lines; this=eax; 1 field
// offsets; 2 branches; 13 indirect dispatches.
// direct calls: std_string_dtor, std_string_assignment_clear_00404CA0, stl_table_string_for_bulk_load_004607E0, stl_table_string_for_bulk_load_00460990, file_open_with_base_path, KEEP_security_check_cookie, crt_alloca_probe_008C70A0
// guest globals: 907E26,9434C4,99CF04,9A0354,9A03CC,9A03F0,9A040C,9A0424,9A0448,9A046C,9A048C,9A04A8,9A04D4,9A04F4,9A0518,9A0544,9A0578,9A05A0,9A05C8,9A05F0,9A0618,9A0640,9A0668,9A0690,9A06B8,9A06E0,9A0708,9A0730,9A0758,9A0780,9A07A8,9A07D0,9A07F8,9A0820,9A0848,9A0870,9A0898,9A08C0,9A08E8,9A0910,9A0938,9A0960,9A0988,9A09B0,9A09D8,9A0A00,9A0A28,9A0A50,9A0A78,9A0AA0,9A0AC8,9A0AF0,9A0B18,9A0B40,9A0B68,9A0B90,9A0BB8,9A0BE0,9A0C08,9A0C30,9A0C58,9A0C80,9A0CA8,9A0CD0,9A0CF8,9A0D20,9A0D48,9A0D74,9A0DA0,9A0DCC,9A0DF8,9A0E24,9A0E50,9A0E7C,9A0EA8,9A0ED4,9A0F00,9A0F2C,9A0F58,9A0F84,9A0FB0,9A0FDC,9A1008,9A1034,9A1060,9A108C,9A10B8,9A10E4,9A1110,9A113C,9A1168,9A1194,9A11C0,9A11EC,9A1218,9A1244,9A1270,9A129C,9A12C8,9A12F4,9A1320,9A134C,9A1378,9A13A4,9A13D0,9A13FC,9A1428,9A1454,9A1480,9A14AC,9A14D8,9A1504,9A1530,9A155C,9A1588,9A15B4,9A15E0,9A1608,9A1630,9A1658,9A1680,9A16A8,9A16D0,9A16F8,9A1720,9A1748,9A1770,9A1798,9A17C0,9A17E8,9A1810,9A1838,9A1860,9A1888,9A18B0,9A18D8,9A1900,9A1928,9A1950,9A1978,9A19A0,9A19C8,9A19F0,9A1A18,9A1A40,9A1A68,9A1A90,9A1AB8,9A1AE0,9A1B08,9A1B30,9A1B58,9A1B80,9A1BA8,9A1BD0,9A1BF8,9A1C20,9A1C48,9A1C70,9A1C98,9A1CC0,9A1CE8,9A1D10,9A1D38,9A1D60,9A1D88,9A1DB0,9A1DD8,9A1E00,9A1E28,9A1E50,9A1E78,9A1EA0,9A1EC8,9A1EF0,9A1F18,9A1F40,9A1F68,9A1F90,9A1FB8,9A1FE0,9A2008,9A2030,9A2058,9A2080,9A20A8,9A20D0,9A20F8,9A2120,9A2148,9A2170,9A2198,9A21C0,9A21E8,9A2210,9A2238,9A2260,9A2288,9A22B0,9A22D8,9A2300,9A2328,9A2350,9A2378,9A23A0,9A23C8,9A23F0,9A2418,9A2440,9A2468,9A2490,9A24B8,9A24E0,9A2508,9A2530,9A2558,9A2580,9A25B4,9A25E8,9A261C,9A2650,9A2684,9A26B8,9A26EC,9A2720,9A2754,9A2788,9A27BC,9A27F0,9A2824,9A2858,9A288C,9A28C0,9A28F4,9A2928,9A295C,9A2990,9A29C4,9A29F8,9A2A2C,9A2A60,9A2A94,9A2AC8,9A2AFC,9A2B30,9A2B64,9A2B98,9A2BCC,9A2C00,9A2C34,9A2C68,9A2C9C,9A2CD0,9A2D04,9A2D38,9A2D6C,9A2DA0,9A2DD4,9A2E08,9A2E3C,9A2E70,9A2EA4,9A2EC8,9A2EEC,9A2F10,9A2F34,9A2F58,9A2F7C,9A2FA0,9A2FC4,9A2FE8,9A300C,9A3030,9A3054,9A3078,9A309C,9A30C0,9A30E4,9A3108,9A312C,9A3150,9A3174,9A3198,9A31BC,9A31E0,9A3204,9A3228,9A324C,9A3270,9A3294,9A32B8,9A32DC,9A3304,9A332C,9A3354,9A337C,9A33A4,9A33CC,9A33F4,9A341C,9A3444,9A346C,9A3494,9A34C8,9A34FC,9A3530,9A3564,9A3598,9A35CC,9A3600,9A3634,9A3668,9A369C,9A36D0,9A3704,9A3738,9A376C,9A37A0,9A37D4,9A3808,9A383C,9A3870,9A38A4,9A38D8,9A390C,9A3940,9A3974,9A39A8,9A39DC,9A3A10,9A3A44,9A3A78,9A3AAC,9A3AE0,9A3B14,9A3B48,9A3B7C,9A3BB0,9A3BE4,9A3C18,9A3C4C,9A3C80,9A3CB4,9A3CE8,9A3D1C,9A3D50,9A3D84,9A3DB0,9A3DDC,9A3E08,9A3E34,9A3E64,9A3E94,9A3EC4,9A3EF4,9A3F24,9A3F54,9A3F78,9A3FA4,9A3FD0,9A3FF8,9A4020,9A4048,9A4070,9A4098,9A40C0,9A40E8,9A4110,9A4138,9A4160,9A4188,9A41B0,9A41D8,9A4200,9A4228,9A4250,9A4278,9A42A0,9A42C8,9A42E8,9A4314,9A4340,9A4370,9A4394,9A43B8,9A43DC,9A43FC,9A4424,9A4450,9A4470,9A4494,9A44B8,9A44D8,9A4504,9A4530,9A4558,9A4580,9A459C,9A45C8,9A45F0,9A461C,9A4640,9A4664,9A468C,9A46B4,9A46DC,9A4704,9A472C,9A4754,9A477C,9A47A4,9A47CC,9A47F4,9A481C,9A4844,9A486C,9A4894,9A48BC,9A48E4,9A490C,9A4934,9A495C,9A4984,9A49A4,9A49D0,9A49FC,9A4A28,9A4A54,9A4A80,9A4AA0,9A4AC4,9A4AE8,9A4B0C,9A4B30,9A4B54,9A4B78,9A4B9C,9A4BC4,9A4BE0,9A4C04,9A4C30,9A4C50,9A4C74,9A4C94,9A4CC0,9A4CE4,9A4D10,9A4D3C,9A4D68,9A4D94,9A4DC0,9A4DEC,9A4E18,9A4E44,9A4E70,9A4E9C,9A4EC4,9A4EF8,9A4F2C,9A4F60,9A4F94,9A4FC8,9A4FFC,9A5030,9A5064,9A5098,9A50CC,9A5100,9A5134,9A5168,9A519C,9A51D0,9A5204,9A5238,9A526C,9A52A0,9A52D4,9A5308,9A533C,9A5370,9A53A4,9A53D8,9A540C,9A5440,9A5474,9A54A8,9A54DC,9A5510,9A5544,9A5578,9A55AC,9A55E0,9A5614,9A5648,9A567C,9A56B0,9A56E4,9A5718,9A574C,9A5780,9A57B4,9A57E8,9A581C,9A5850,9A5884,9A58B8,9A58EC,9A5924,9A595C,9A5994,9A59CC,9A5A04,9A5A3C,9A5A74,9A5AAC,9A5AE4,9A5B1C,9A5B54,9A5B8C,9A5BC4,9A5BFC,9A5C34,9A5C6C,9A5CA4,9A5CDC,9A5D14,9A5D4C,9A5D84,9A5DBC,9A5DF4,9A5E2C,9A5E64,9A5E9C,9A5ED4,9A5F0C,9A5F44,9A5F7C,9A5FB4,9A5FEC,9A6024,9A605C,9A6094,9A60CC,9A6104,9A613C,9A6174,9A61AC,9A61E4,9A621C,9A6254,9A628C,9A62C4,9A62FC,9A6334,9A636C,9A63A4,9A63DC,9A6414,9A644C,9A6484,9A64BC,9A64F4,9A652C,9A6564,9A659C,9A65D4,9A660C,9A6644,9A667C,9A66B4,9A66EC,9A6724,9A675C,9A6794,9A67CC,9A6804,9A683C,9A6874,9A68AC,9A68E4,9A691C,9A6954,9A698C,9A69C4,9A69FC,9A6A34,9A6A6C,9A6AA4,9A6ADC,9A6B14,9A6B4C,9A6B84,9A6BBC,9A6BF4,9A6C2C,9A6C64,9A6C9C,9A6CD4,9A6D0C,9A6D44,9A6D7C,9A6DB4,9A6DEC,9A6E24,9A6E5C,9A6E94,9A6ECC,9A6F04,9A6F3C,9A6F74,9A6FAC,9A6FE4,9A701C,9A7054,9A708C,9A70C4,9A70FC,9A7134,9A716C,9A71A4,9A71DC,9A7214,9A724C,9A7284,9A72BC,9A72F4,9A732C,9A7364,9A739C,9A73D4,9A740C,9A7444,9A747C,9A74B4,9A74EC,9A7524,9A755C,9A7594,9A75CC,9A7604,9A763C,9A7674,9A76AC,9A76E4,9A771C,9A7754,9A778C,9A77B4,9A77DC,9A7804,9A782C,9A7854,9A787C,9A78A4,9A78CC,9A78F4,9A791C,9A7944,9A796C,9A7994,9A79BC,9A79E4,9A7A0C,9A7A34,9A7A5C,9A7A84,9A7AAC,9A7AD8,9A7B04,9A7B30,9A7B5C,9A7B88,9A7BB4,9A7BE0,9A7C0C,9A7C38,9A7C64,9A7C90,9A7CBC,9A7CE8,9A7D14,9A7D40,9A7D6C,9A7D98,9A7DC4,9A7DF0,9A7E1C,9A7E48,9A7E74,9A7EA0,9A7ECC,9A7EF8,9A7F24,9A7F50,9A7F7C,9A7FA8,9A7FD4,9A8000,9A802C,9A8058,9A8084,9A80B0,9A80DC,9A8108,9A8134,9A8160,9A818C,9A81B8,9A81E4,9A8210,9A823C,9A8268,9A8294,9A82C0,9A82EC,9A8318,9A8344,9A8370,9A839C,9A83C8,9A83F4,9A8420,9A844C,9A8478,9A84A4,9A84D0,9A84FC,9A8528,9A8554,9A8580,9A85AC,9A85D8,9A8604,9A8630,9A865C,9A8688,9A86B4,9A86E0,9A870C,9A8738,9A8764,9A8790,9A87BC,9A87E8,9A8814,9A8840,9A886C,9A8898,9A88C4,9A88F0,9A891C,9A8954,9A8978,9A89A4,9A89CC,9A89F8,9A8A1C,9A8A40,9A8A64,9A8A88,9A8AAC,9A8AE4,9A8B20,9A8B5C,9A8B9C,9A8BB8,9A8BF0,9A8C28,9A8C60,9A8C9C,9A8CD0,9A8CF8,9A8D20,9A8D58,9A8D90,9A8DC4,9A8DF8,9A8E28,9A8E44,9A8E78,9A8E9C,9A8EBC,9A8EE0,9A8F08,9A8F38,9A8F5C,9A8F7C,9A8FA0,9A8FC8,9A8FF8,9A9018,9A903C,9A9064,9A9094,9A90B4,9A90DC,9A9100,9A9124,9A9144,9A9168,9A9190,9A91B0,9A91D0,9A91F4,9A921C,9A9248,9A9278,9A929C,9A92C0,9A92E4,9A9308,9A932C,9A9350,9A9374,9A9398,9A93BC,9A93E4,9A940C,9A942C,9A9450,9A9478,9A94A4,9A94D4,9A94F4,9A9518,9A9540,9A956C,9A9590,9A95B4,9A95DC,9A9604,9A962C,9A9654,9A9674,9A9698,9A96C0,9A96EC,9A9710,9A9730,9A9754,9A977C,9A97A8,9A97C8,9A97EC,9A9814,9A9840,9A985C,9A9878,9A9894,9A98B0,9A98D0,9A98F0,9A9910,9A992C,9A994C,9A996C,9A998C,9A99AC,9A99CC,9A99F0,9A9A08,9A9A24,9A9A40,9A9A5C,9A9A78,9A9A94,9A9AB0,9A9ACC,9A9AE8,9A9B08,9A9B28,9A9B40,9A9B5C,9A9B78,9A9B94,9A9BB0,9A9BCC,9A9BE4,9A9C00,9A9C1C,9A9C38,9A9C50,9A9C68,9A9C80,9A9C98,9A9CBC,9A9CE0,9A9D0C,9A9D38,9A9D58,9A9D7C,9A9D9C,9A9DC0,9A9DD8,9A9DF0,9A9E08,9A9E20,9A9E40,9A9E60,9A9E88,9A9EB0,9A9ECC,9A9EE8,9A9F04,9A9F20,9A9F3C,9A9F58,9A9F74,9A9F90,9A9FAC,9A9FC8,9A9FE4,9AA000,9AA01C,9AA038,9AA054,9AA070,9AA08C,9AA0A8,9AA0C4,9AA0E0,9AA0FC,9AA118,9AA134,9AA150,9AA16C,9AA188,9AA1A4,9AA1C0,9AA1DC,9AA1F8,9AA214,9AA230,9AA24C,9AA268,9AA284,9AA2A0,9AA2BC,9AA2D8,9AA2F4,9AA310,9AA32C,9AA348,9AA364,9AA380,9AA39C,9AA3B8,9AA3D4,9AA3F0,9AA40C,9AA428,9AA444,9AA460,9AA47C,9AA498,9AA4B4,9AA4D0,9AA4EC,9AA508,9AA524,9AA540,9AA55C,9AA578,9AA594,9AA5B0,9AA5CC,9AA5E8,9AA604,9AA620,9AA63C,9AA658,9AA674,9AA690,9AA6AC,9AA6C8,9AA6E4,9AA700,9AA71C,9AA738,9AA754,9AA770,9AA78C,9AA7A8,9AA7C4,9AA7E0,9AA7FC,9AA818,9AA834,9AA850,9AA86C,9AA888,9AA8A4,9AA8C0,9AA8DC,9AA8F8,9AA914,9AA930,9AA954,9AA970,9AA98C,9AA9A8,9AA9C4,9AA9E0,9AA9FC,9AAA18,9AAA34,9AAA50,9AAA6C,9AAA88,9AAAA4,9AAAC0,9AAADC,9AAAF8,9AAB14,9AAB30,9AAB4C,9AAB68,9AAB84,9AABA0,9AABBC,9AABD8,9AABF4,9AAC10,9AAC2C,9AAC48,9AAC64,9AAC80,9AAC9C,9AACB8,9AACDC,9AACF8,9AAD14,9AAD30,9AAD4C,9AAD68,9AAD84,9AADA0,9AADBC,9AADD8,9AADF4,9AAE10,9AAE2C,9AAE48,9AAE64,9AAE80,9AAE9C,9AAEB8,9AAED4,9AAEF0,9AAF0C,9AAF28,9AAF44,9AAF60,9AAF7C,9AAF98,9AAFB4,9AAFD0,9AAFEC,9AB008,9AB024,9AB040,9AB05C,9AB07C,9AB0A0,9AB0C0,9AB0E4,9AB104,9AB128,9AB148,9AB16C,9AB18C,9AB1B0,9AB1D0,9AB1F4,9AB214,9AB238,9AB258,9AB27C,9AB29C,9AB2C0,9AB2E0,9AB304,9AB324,9AB348,9AB368,9AB38C,9AB3AC,9AB3D0,9AB3F0,9AB414,9AB434,9AB458,9AB478,9AB49C,9AB4BC,9AB4E0,9AB500,9AB524,9AB544,9AB568,9AB588,9AB5AC,9AB5CC,9AB5F0,9AB610,9AB634,9AB654,9AB678,9AB698,9AB6BC,9AB6DC,9AB700,9AB720,9AB744,9AB764,9AB788,9AB7A8,9AB7CC,9AB7F4,9AB81C,9AB844,9AB864,9AB888,9AB8A8,9AB8CC,9AB8EC,9AB910,9AB930,9AB954,9AB974,9AB998,9AB9B8,9AB9DC,9AB9FC,9ABA20,9ABA40,9ABA64,9ABA90,9ABABC,9ABAE8,9ABB14,9ABB40,9ABB6C,9ABB98,9ABBC4,9ABBF0,9ABC1C,9ABC48,9ABC74,9ABCA0,9ABCCC,9ABCF8,9ABD24,9ABD50,9ABD7C,9ABDA8,9ABDD4,9ABE00,9ABE2C,9ABE58,9ABE84,9ABEB0,9ABEDC,9ABF08,9ABF34,9ABF60,9ABF8C,9ABFB8,9ABFE4,9AC010,9AC03C,9AC068,9AC094,9AC0C0,9AC0EC,9AC118,9AC144,9AC170,9AC19C,9AC1C8,9AC1F4,9AC220,9AC254,9AC288,9AC2BC,9AC2F0,9AC324,9AC358,9AC38C,9AC3C0,9AC3F4,9AC420,9AC44C,9AC478,9AC4A4,9AC4D0,9AC4FC,9AC528,9AC554,9AC580,9AC5AC,9AC5D8,9AC604,9AC630,9AC65C,9AC688,9AC6B4,9AC6DC,9AC704,9AC72C,9AC754,9AC77C,9AC7A4,9AC7CC,9AC7F4,9AC828,9AC85C,9AC890,9AC8C4,9AC8F0,9AC91C,9AC948,9AC974,9AC9A4,9AC9D4,9ACA04,9ACA34,9ACA60,9ACA8C,9ACAB8,9ACAE4,9ACB14,9ACB44,9ACB74,9ACBA4,9ACBD0,9ACBFC,9ACC28,9ACC54,9ACC80,9ACCAC,9ACCD8,9ACD04,9ACD34,9ACD64,9ACD94,9ACDC4,9ACDF4,9ACE24,9ACE54,9ACE84,9ACEB4,9ACEE4,9ACF14,9ACF44,9ACF78,9ACFAC,9ACFE0,9AD014,9AD04C,9AD084,9AD0BC,9AD0F4,9AD124,9AD154,9AD184,9AD1B4,9AD1E4,9AD214,9AD244,9AD274,9AD2A4,9AD2D4,9AD304,9AD334,9AD364,9AD394,9AD3C4,9AD3F4,9AD424,9AD458,9AD48C,9AD4C0,9AD4F4,9AD528,9AD55C,9AD590,9AD5C4,9AD5F8,9AD62C,9AD660,9AD694,9AD6C8,9AD6FC,9AD730,9AD764,9AD798,9AD7CC,9AD800,9AD834,9AD860,9AD88C,9AD8B8,9AD8E4,9AD910,9AD93C,9AD968,9AD994,9AD9C0,9AD9EC,9ADA18,9ADA44,9ADA7C,9ADAB4,9ADAEC,9ADB24,9ADB5C,9ADB94,9ADBCC,9ADC04,9ADC2C,9ADC54,9ADC7C,9ADCA4,9ADCCC,9ADCFC,9ADD2C,9ADD5C,9ADD64,9ADD6C,9ADD74,9ADD7C,9ADD84,9ADD90,9ADD98,9ADDA0,9ADDA4,9ADDAC,9ADDB4,9ADDBC,9ADDC4,9ADDCC,9ADDD8,9ADDE4,9ADDEC,9ADDF8,9ADE20,9ADE50,9ADE80,9ADEB0,9ADEE0,9ADF10,9ADF40,9ADF70,9ADFA8,9ADFE0,9AE018,9AE050,9AE088,9AE0C0,9AE0F0,9AE128,9AE160,9AE198,9AE1D0,9AE208,9AE240,9AE26C,9AE2A4,9AE2DC,9AE314,9AE348,9AE380,9AE3B8,9AE3F0,9AE420,9AE42C,9AE438,9AE440,9AE46C,9AE498,9AE4C4,9AE4F8,9AE52C,9AE55C,9AE58C,9AE5BC,9AE5EC,9AE61C,9AE64C,9AE67C,9AE6AC,9AE6DC,9AE70C,9AE73C,9AE76C,9AE79C,9AE7CC,9AE7FC,9AE82C,9AE85C,9AE88C,9AE8BC,9AE8EC,9AE91C,9AE94C,9AE97C,9AE9AC,9AE9DC,9AEA0C,9AEA3C,9AEA6C,9AEA9C,9AEACC,9AEAFC,9AEB2C,9AEB5C,9AEB8C,9AEBBC,9AEBEC,9AEC1C,9AEC4C,9AEC7C,9AECAC,9AECDC,9AED0C,9AED3C,9AED6C,9AED9C,9AEDCC,9AEDFC,9AEE2C,9AEE5C,9AEE8C,9AEEBC,9AEEEC,9AEF1C,9AEF4C,9AEF7C,9AEFAC,9AEFDC,9AF00C,9AF03C,9AF06C,9AF09C,9AF0CC,9AF0FC,9AF12C,9AF15C,9AF18C,9AF1BC,9AF1EC,9AF21C,9AF24C,9AF27C,9AF2AC,9AF2DC,9AF30C,9AF33C,9AF36C,9AF39C,9AF3CC,9AF3FC,9AF42C,9AF45C,9AF48C,9AF4BC,9AF4EC,9AF51C,9AF54C,9AF57C,9AF5AC,9AF5DC,9AF60C,9AF63C,9AF66C,9AF69C,9AF6CC,9AF6FC,9AF72C,9AF75C,9AF78C,9AF7BC,9AF7EC,9AF81C,9AF84C,9AF87C,9AF8AC,9AF8DC,9AF90C,9AF93C,9AF96C,9AF99C,9AF9CC,9AF9FC,9AFA2C,9AFA5C,9AFA8C,9AFABC,9AFAEC,9AFB1C,9AFB4C,9AFB7C,9AFBAC,9AFBDC,9AFC0C,9AFC3C,9AFC6C,9AFC9C,9AFCCC,9AFCFC,9AFD2C,9AFD5C,9AFD8C,9AFDBC,9AFDEC,9AFE1C,9AFE4C,9AFE7C,9AFEAC,9AFEDC,9AFF0C,9AFF3C,9AFF6C,9AFF9C,9AFFCC,9AFFFC,9B002C,9B005C,9B008C,9B00BC,9B00EC,9B011C,9B014C,9B017C,9B01AC,9B01DC,9B020C,9B023C,9B026C,9B029C,9B02CC,9B02FC,9B032C,9B035C,9B038C,9B03BC,9B03EC,9B041C,9B044C,9B047C,9B04AC,9B04DC,9B050C,9B053C,9B056C,9B059C,9B05CC,9B05FC,9B0628,9B0654,A57ABC
// Lifted body: lift/00434440.c   facts: notes/facts/00434440.md
// ---------------------------------------------------------------------------
// 00486600 - initialises six render slots and the post-effect state block.
// The six 0xF8-byte slots start at +0xB8; each pass zeroes the next slot's
// header fields (the loop's pointer runs one slot ahead) and stamps the
// constant 6 at +0x38. Then the 3x3 state block at +0x67C is filled from the
// global at [0xA94B80] (zero where the lift stores ECX=0) and the two tail
// fields are cleared.
// @lift 00486600
// @this edx
// @class EffectPostStateView
// @branches 1
// @indirect 0
void effect_post_state_init(EffectPostStateView *self)
{
    EffectRenderSlot *slot = reinterpret_cast<EffectRenderSlot *>(
        reinterpret_cast<uint8_t *>(self) + 0xB8);   // lea eax, [edx + 0xbc]
    for (int i = 0; i < 6; i++)              // mov esi, 6; dec esi; jne
    {
        slot->field_8 = 0;                  // mov [eax + 4], 0
        ++slot;                             // add eax, 0xf8
        slot->field_0 = 0;                  // mov [eax - 0xf8], 0
        slot->field_4 = 0;                  // mov [eax - 0xfc], 0
        slot->field_1C = 0;                 // mov [eax - 0xe0], ecx
        slot->field_20 = 0;                 // mov [eax - 0xdc]
        slot->field_24 = 0;                 // mov [eax - 0xd8]
        slot->field_28 = 0;                 // mov [eax - 0xd4]
        slot->field_2C = 0;                 // mov [eax - 0xd0]
        slot->byte_30 = 0;                  // mov byte [eax - 0xcc], cl
        slot->field_31 = 0;                 // mov [eax - 0xcb], ecx
        slot->field_38 = 6;                 // mov [eax - 0xc4], 6
        slot->field_3C = 0;                 // mov [eax - 0xc0], ecx
        slot->field_40 = 0;                 // mov [eax - 0xbc], ecx
    }
    self->field_67C = g_A94B80;             // mov [edx + 0x67c], eax
    self->field_680 = g_A94B80;             // mov [edx + 0x680], eax
    self->field_684 = g_A94B80;             // mov [edx + 0x684], eax
    self->field_688 = g_A94B80;             // mov [edx + 0x688], eax
    self->field_68C = g_A94B80;             // mov [edx + 0x68c], eax
    self->field_690 = g_A94B80;             // mov [edx + 0x690], eax
    self->field_694 = g_A94B80;             // mov [edx + 0x694], eax
    self->field_698 = g_A94B80;             // mov [edx + 0x698], eax
    self->field_69C = 0;                    // mov [edx + 0x69c], ecx
    self->field_6A0 = 0;                    // mov [edx + 0x6a0], ecx
    self->field_6A4 = 0;                    // mov [edx + 0x6a4], ecx
    self->field_6A8 = 0;                    // mov [edx + 0x6a8], ecx
    self->field_6B4 = 0;                    // mov word [edx + 0x6b4], cx
    self->field_6B8 = 0;                    // mov [edx + 0x6b8], ecx
}
// 004BE180 - float acos wrapper: wrap the angle with 0x4C1FC0 (x, scale,
// 1.0), then let the CRT thunk 0x8F1BD6 (_CIacos) compute acos. The argument
// and result of the thunk travel on the x87 stack, so the C++ call shape is
// nominal; the store/reload pair rounds the result to float.
// @lift 004BE180
// @this none
// @branches 0
// @indirect 0
float fpu_acos_wrapper(float x)
{
    angle_delta_wrap(x, *reinterpret_cast<const float *>(&g_992668), 1.0f);  // 0x4C1FC0
    return static_cast<float>(thunk_ciacos_008F1BD6());                      // 0x8F1BD6
}
// 004BE360 - x87 polynomial on three floats read through EAX.
// With A = p[1], B = p[0], C = p[2] the sequence
//   fld p[1]; fld p[0]; fld p[2]; fld st(1); fmulp st(2);
//   fld st(2); fmulp st(3); faddp st(2); fmul st(0), st(0); faddp st(1)
// computes ((A*A) + C) + (B*B)*(B*B) in extended precision, rounded to float
// by the store/reload before returning. The catalog name
// "vec3_length_squared" does NOT match the arithmetic (that would be
// A*A + B*B + C*C); the formula above is what the x87 sequence does.
// @lift 004BE360
// @this none
// @branches 0
// @indirect 0
float vec3_length_squared_004BE360(const float *p)
{
    float A = p[1];              // fld [eax+4]
    float B = p[0];              // fld [eax]
    float C = p[2];              // fld [eax+8]
    float B2 = B * B;            // fld st(1); fmulp st(2)
    float A2 = A * A;            // fld st(2); fmulp st(3)
    float sum = A2 + C;          // faddp st(2)
    B2 = B2 * B2;                // fmul st(0), st(0)
    return sum + B2;             // faddp st(1), stored and reloaded as float
}
// 004BE650 - fills a float4 with a random point of an axis-aligned box.
//
// Original ABI (not MSVC thiscall): ECX is the xorshift state object, the
// three stack arguments are out at [ebp+8], center at [ebp+0xC] and extent at
// [ebp+0x10], ret 0xC. For each of the three components:
//     u = (double)(uint32_t)state_C * 2^-32      (uniform in [0,1))
//     out[i] = (center[i] - extent[i]) + 2*extent[i]*u
// so out[i] sweeps [center[i] - extent[i], center[i] + extent[i]) for a
// non-negative extent (the formula is the image's; a negative extent only
// mirrors the interval).
// The state advances once per component, but only when byte +0x10 is set;
// otherwise all three components reuse the same state_C.
//
// The x87 stack model (read from the image, not from the lift: the lift drops
// the `fxch` instructions):
//   `fsubp st(2),st` + `fxch st(1)` leaves {extent, center}; `faddp` makes
//   center+extent; `fsubp st(2),st` turns the saved center into 2*extent.
//   `fild` converts state_C as signed; a negative value is corrected by
//   adding the float 2^32 at [0xA17688], which yields (double)(uint32_t).
//   The double at [0xA17A78] is K = 2^-32 (PE bytes: 00 00 00 00 00 00 F0 3D).
//   `fmul st(1),st` / `fmulp st(1),st` (blocks 0 and 2, with an `fxch` between)
//   or `fmul st,st(3)` / `fmulp st(2),st` (block 1) compute 2*extent*u; K is
//   left on the x87 stack between blocks and consumed by the next one.
//   The final `faddp` adds center-extent and the store rounds once to float.
//
// The catalog name `table_insert` (symbols_b14) does not describe the body:
// the writes are four floats at [eax] and the reads are the RNG state and two
// vec3s. No table or map access appears in the function.
// @lift 004BE650
// @this ecx
// @class EffectJitterState
// @delegated 0x4 0x8  (the xorshift update runs in effectJitterAdvance, effect.h)
// @branches 6
// @indirect 0
void table_insert(EffectJitterState *self, float *out, const float *center, const float *extent)
{
    for (int i = 0; i < 3; ++i)              // three unrolled blocks in the image
    {
        if (self->byte_10)                  // cmp byte ptr [ecx+0x10],0
            effectJitterAdvance(self);
        int32_t r = static_cast<int32_t>(self->state_C); // mov esi,[ecx+0xc]
        double u = static_cast<double>(r);   // fild dword ptr [edx]
        if (r < 0)                          // jns
            u += static_cast<double>(*reinterpret_cast<float *>(&g_A17688)); // fadd [0xa17688] = 2^32
        u *= *reinterpret_cast<double *>(&g_A17A78);         // fmul qword [0xa17a78] = 2^-32
        out[i] = static_cast<float>((center[i] - extent[i]) + 2.0 * extent[i] * u); // faddp; fstp
    }
    out[3] = 1.0f;                          // fld1; fstp [eax+0xc]
}
// 004BE930 - computes a jittered 4-float value.
// Three stack args (ret 0xC): the output at [ebp+8], a flag byte at [ebp+0xC]
// and a float pointer at [ebp+0x10]; EDX is a second float pointer and ECX
// the xorshift state object. With the flag clear it tail-calls table_insert
// with (out, esi, edx). Otherwise it advances the state (only when the byte
// at +0x10 is set) and writes {v, v, v, 1.0f} with
//   v = B + 2*(A-B) * ((float)(int)state_C * K),   K = double [0xA17A78]
// where A = *esi, B = *edx; a negative state_C is corrected to unsigned by
// adding the float at [0xA17688].
// @lift 004BE930
// @this ecx
// @class EffectJitterState
// @branches 3
// @indirect 0
void effect_value_jitter_004BE930(EffectJitterState *self, float *out, uint32_t use_random, float *pa, float *pb)
{
    if (!use_random)                       // cmp byte ptr [ebp + 0xc], 0
    {
        mkdx::fx::table_insert(self, out, pa, pb); // call 0x4be650 (qualified: guest::table_insert is the scaffold)
        return;
    }
    double a = *pa;                        // fld dword ptr [esi]
    double b = *pb;                        // fld dword ptr [edx]
    double diff = a - b;                   // fsubp st(2)
    if (self->byte_10)                     // cmp byte ptr [ecx + 0x10], 0
    {
        uint32_t t = self->state_0 ^ (self->state_0 << 11);  // shl edx, 0xb; xor edx, esi
        self->state_0 = self->state_4;      // mov [ecx], esi
        self->state_4 = self->state_8;      // mov [ecx + 4], esi
        self->state_8 = self->state_C;      // mov [ecx + 8], esi
        self->state_C = self->state_C ^ (self->state_C >> 19) ^ t ^ (t >> 8); // shr 0xb; xor; shr 8; xor
    }
    int32_t rnd = static_cast<int32_t>(self->state_C);  // mov ecx, [ecx + 0xc]
    double sum = a + diff;                 // faddp st(1) -> 2A - B
    double rndf = static_cast<double>(rnd); // fild dword ptr [ebp + 0xc]
    if (rnd < 0)                           // jns 0x4be9b4
        rndf += static_cast<double>(*reinterpret_cast<float *>(&g_A17688)); // fadd dword ptr [0xa17688]
    rndf *= *reinterpret_cast<double *>(&g_A17A78);  // fmul qword ptr [0xa17a78]
    float v = static_cast<float>(b + (sum - b) * rndf); // (2A-2B) * rndf + B
    out[0] = v;                            // fst dword ptr [eax]
    out[1] = v;                            // fstp dword ptr [eax + 4]
    out[2] = v;                            // fld [eax]; fstp [eax + 8]
    out[3] = 1.0f;                         // fld1; fstp [eax + 0xc]
}
// ---------------------------------------------------------------------------
// 004C2070 fpu_sub_f32_004C2070   [summarized]
// difficulty easy; lifted body 44 lines; this=none; 0 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: 946774
// Lifted body: lift/004C2070.c   facts: notes/facts/004C2070.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C3FD0 vfx_curve_eval   [summarized]
// difficulty hard; lifted body 218 lines; this=edx; 1 field
// offsets; 3 branches; 0 indirect dispatches.
// direct calls: vfx_curve_cubic_004BEF00, vfx_curve_cubic_004BEF70, get_field_0x4_004C41B0
// guest globals: 4C406D,4C40A3,4C40C9,4C4105,4C4144,A176D0
// Lifted body: lift/004C3FD0.c   facts: notes/facts/004C3FD0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C6C30 vfx_hash_table_register_004C6C30   [summarized]
// difficulty very-hard; lifted body 2629 lines; this=esi; 28 field
// offsets; 21 branches; 1 indirect dispatches.
// direct calls: alias_of_thunk_cipow_008F1C0C_0040F9A0, fn_3_component_vector_arithmetic_00410120, cos_wrapper, sin_wrapper, vec3_normalize, vfx_particle_alpha_clamp, table_insert, vfx_particle_seed_update_b, table_insert_wrapper, vfx_curve_track_update, angle_delta_wrap, vfx_curve_eval, vfx_hash_record_build, vfx_particle_billboard_update_n, vfx_type_update_008991A0, vfx_hash_table_register_008A7170
// guest globals: 4C6C8F,4C6CBE,4C6D2D,4C6DC8,4C6E4C,4C6EAC,4C6FAA,4C7029,4C70E1,4C711E,4C7543,4C78E4,4C7CBF,4C7D6F,4C7DB3,4C7EB2,4C7F12,4C835C,4C836C,4C837C,4C8390,99A770,A17688,A176A0,A177D8,A17908,A17A78,A17AC0,A17D68,A18270,EC2B34
// Lifted body: lift/004C6C30.c   facts: notes/facts/004C6C30.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004C85D0 vfx_matrix_batch_kernel_004C85D0   [summarized]
// difficulty very-hard; lifted body 4429 lines; this=ebx; 20 field
// offsets; 49 branches; 0 indirect dispatches.
// direct calls: vec3_scaled_accumulate, vfx_particle_alpha_clamp, fpu_leaf_004BE620, mat4_identity, angle_delta_wrap, fpu_sub_f32_004C2070, vfx_hash_record_build, vfx_particle_batch_update, vfx_matrix_batch_kernel_005D4520, vfx_particle_seed_update
// guest globals: 4C8611,4C863F,4C8698,4C874D,4C8780,4C87C8,4C8856,4C8917,4C898B,4C8A32,4C8B02,4C8C28,4C8C8D,4C8D3C,4C8DDF,4C8E93,4C8EBE,4C8EF3,4C8F61,4C901B,4C9072,4C90D3,4C9174,4C9268,4C930C,4C938F,4C9471,4C94FA,4C9591,4C964A,4C973B,4C9804,4C9875,4C9910,4C99C5,4C9ABE,4C9B64,4C9C37,4C9CF1,4C9E04,4C9EC2,4C9F98,4CA08E,4CA204,4CA2CA,4CA3A8,4CA4DA,4CA637,4CA6BA,4CA755,4CA801,4CA8DA,4CA963,4CAA21,4CAAE8,4CABD4,4CACD1,4CADB9,4CAEDF,4CAFF9,4CB0FE,4CB21B,4CB2C4,4CB5D4
// Lifted body: lift/004C85D0.c   facts: notes/facts/004C85D0.md
// ---------------------------------------------------------------------------
// 004CCC10 - runs the matrix batch kernel over the records of the batch state
// and accumulates the element counts it returns.
//
// Original ABI: ESI = this (the batch state), [ebp+8] = one argument forwarded
// unchanged to the kernel, ret 4 (the return register ends as the loop end pointer; no return value is established, so the reconstruction is void).
//
// The state layout is proven by the lift but its class is not established:
// +0x08 is a kernel argument, +0x20 the base of a stride-sized element array,
// +0x24 the base of a 4-byte slot array, +0x28 the running slot count (reset
// here), +0x2C the 0x60-byte record array, +0x34 the record id to match,
// +0x40 the record count and +0x44 the live-record count (reset here).
// The records are 0x60 bytes: +0x34 owner pointer (owner+0xE4 gates the
// record), +0x38/+0x3C/+0x40 element indices, +0x44 id, +0x48 result.
// The element stride of this variant is 0x1D4 (it is a parameter of the
// kernel, so it is written out here rather than hidden in the call).
//
// @lift 004CCC10
// @this esi
// @class VfxMatrixBatchState
// @branches 7
// @indirect 0
void vfx_matrix_batch_004CCC10(VfxMatrixBatchState *self, uint32_t arg)
{
    uint8_t *const end = reinterpret_cast<uint8_t *>(self->records_2C)
                       + self->record_count_40 * 0x60;   // 004CCC16: lea eax,[eax+eax*2]; shl eax,5; add eax,edi
    self->entry_count_28 = 0;                            // 004CCC28: mov [esi+0x28], ebx (ebx = 0)
    self->live_count_44 = 0;                             // 004CCC2B: mov [esi+0x44], ebx

    for (uint8_t *it = reinterpret_cast<uint8_t *>(self->records_2C); // 004CCC1E: mov edi,[esi+0x2c]
         it != end;                                     // 004CCC31/004CCC33: cmp edi,eax; je
         it += 0x60)                                    // 004CCD5B: add edi,0x60
    {
        VfxMatrixBatchRecord *rec = reinterpret_cast<VfxMatrixBatchRecord *>(it);
        VfxBatchOwner *owner = static_cast<VfxBatchOwner *>(rec->owner_34); // 004CCC40: mov ecx,[edi-0xc]
        if (owner->active_E4 == 0)                        // 004CCC43: cmp byte ptr [ecx+0xe4],0
        {
            rec->result_48 = 0;                          // 004CCC4C: mov [edi+8], ebx
            continue;                                   // 004CCC4F: jmp
        }
        uint32_t result;
        if (rec->id_44 == self->match_id_34)              // 004CCC54: mov eax,[edi+4]; cmp eax,[esi+0x34]
        {
            uint32_t slot_a = 0;                         // [ebp-4]
            if (self->matrix_base_20 != 0)                // 004CCC68: cmp [esi+0x20], ebx; je
            {
                // 004CCC6D..004CCC9E (call at 004CCC9F): arg5 is the raw
                // index, arg6/arg7 are pointers into the element array
                // (index * 0x1D4 + base).
                slot_a = self->entries_24 + self->entry_count_28 * 4; // 004CCC79: lea edx,[ebx+edx*4]
                slot_a = vfx_matrix_batch_kernel_004E5F20(self->matrix_base_20 + rec->index_40 * 0x1D4, self->matrix_base_20 + rec->index_3C * 0x1D4, rec->index_40, &slot_a, arg, self->field_08, &self->context_58);
            }
            uint32_t slot_b = 0;                         // [ebp-8]
            if (self->matrix_base_20 != 0)                // 004CCCB3: cmp [esi+0x20], eax; je
            {
                // 004CCCB8..004CCCEB (call at 004CCCEC): the slot continues
                // after slot_a.
                slot_b = self->entries_24 + (self->entry_count_28 + slot_a) * 4; // 004CCCC6: lea eax,[ebx+eax*4]
                slot_b = vfx_matrix_batch_kernel_004E5F20(self->matrix_base_20 + rec->index_38 * 0x1D4, self->matrix_base_20 + rec->index_40 * 0x1D4, rec->index_38, &slot_b, arg, self->field_08, &self->context_58);
            }
            result = slot_b + slot_a;                    // 004CCCF7: add eax, ebx
        }
        else
        {
            // 004CCCFB: a record of another id still consumes one slot.
            uint32_t slot = 0;                           // [ebp-8]
            result = 0;                                  // 004CCD01: xor eax, eax
            if (self->matrix_base_20 != 0)                // 004CCD03: test edx,edx; je
            {
                slot = self->entries_24 + self->entry_count_28 * 4; // 004CCD0D: lea eax,[ebx+eax*4]
                // call at 004CCD3B
                result = vfx_matrix_batch_kernel_004E5F20(self->matrix_base_20 + rec->index_38 * 0x1D4, self->matrix_base_20 + (rec->id_44 + rec->index_38) * 0x1D4, rec->index_38, &slot, arg, self->field_08, &self->context_58);
            }
        }
        rec->result_48 = result;                        // 004CCD43: mov [edi+8], eax
        self->entry_count_28 += result;                  // 004CCD4A: add [esi+0x28], ecx
        self->live_count_44 += (result != 0) ? 1 : 0;    // 004CCD53: setne dl; 004CCD56: add [esi+0x44], edx
    }
}
// 004CD6E0 - runs the matrix batch kernel over the records of the batch state
// and accumulates the element counts it returns. Twin of 004CCC10: the body is
// the same algorithm, only the element stride (0x154) and the kernel
// (004EEA60) differ.
//
// Original ABI: ESI = this (the batch state), [ebp+8] = one argument forwarded
// unchanged to the kernel, ret 4 (the return register ends as the loop end pointer; no return value is established, so the reconstruction is void).
//
// The state layout is proven by the lift but its class is not established:
// +0x08 is a kernel argument, +0x20 the base of a stride-sized element array,
// +0x24 the base of a 4-byte slot array, +0x28 the running slot count (reset
// here), +0x2C the 0x60-byte record array, +0x34 the record id to match,
// +0x40 the record count and +0x44 the live-record count (reset here).
// The records are 0x60 bytes: +0x34 owner pointer (owner+0xE4 gates the
// record), +0x38/+0x3C/+0x40 element indices, +0x44 id, +0x48 result.
//
// @lift 004CD6E0
// @this esi
// @class VfxMatrixBatchState
// @branches 7
// @indirect 0
void vfx_matrix_batch_004CD6E0(VfxMatrixBatchState *self, uint32_t arg)
{
    uint8_t *const end = reinterpret_cast<uint8_t *>(self->records_2C)
                       + self->record_count_40 * 0x60;   // 004CD6E6: lea eax,[eax+eax*2]; shl eax,5; add eax,edi
    self->entry_count_28 = 0;                            // 004CD6F8: mov [esi+0x28], ebx (ebx = 0)
    self->live_count_44 = 0;                             // 004CD6FB: mov [esi+0x44], ebx

    for (uint8_t *it = reinterpret_cast<uint8_t *>(self->records_2C); // 004CD6EE: mov edi,[esi+0x2c]
         it != end;                                     // 004CD701/004CD703: cmp edi,eax; je
         it += 0x60)                                    // 004CD82B: add edi,0x60
    {
        VfxMatrixBatchRecord *rec = reinterpret_cast<VfxMatrixBatchRecord *>(it);
        VfxBatchOwner *owner = static_cast<VfxBatchOwner *>(rec->owner_34); // 004CD710: mov ecx,[edi-0xc]
        if (owner->active_E4 == 0)                        // 004CD713: cmp byte ptr [ecx+0xe4],0
        {
            rec->result_48 = 0;                          // 004CD71C: mov [edi+8], ebx
            continue;                                   // 004CD71F: jmp
        }
        uint32_t result;
        if (rec->id_44 == self->match_id_34)              // 004CD724: mov eax,[edi+4]; cmp eax,[esi+0x34]
        {
            uint32_t slot_a = 0;                         // [ebp-4]
            if (self->matrix_base_20 != 0)                // 004CD738: cmp [esi+0x20], ebx; je
            {
                slot_a = self->entries_24 + self->entry_count_28 * 4; // 004CD749: lea edx,[ebx+edx*4]
                // call at 004CD76F
                slot_a = vfx_matrix_batch_kernel_004EEA60(self->matrix_base_20 + rec->index_40 * 0x154, self->matrix_base_20 + rec->index_3C * 0x154, rec->index_40, &slot_a, arg, self->field_08, &self->context_58);
            }
            uint32_t slot_b = 0;                         // [ebp-8]
            if (self->matrix_base_20 != 0)                // 004CD783: cmp [esi+0x20], eax; je
            {
                slot_b = self->entries_24 + (self->entry_count_28 + slot_a) * 4; // 004CD796: lea eax,[ebx+eax*4]
                // call at 004CD7BC
                slot_b = vfx_matrix_batch_kernel_004EEA60(self->matrix_base_20 + rec->index_38 * 0x154, self->matrix_base_20 + rec->index_40 * 0x154, rec->index_38, &slot_b, arg, self->field_08, &self->context_58);
            }
            result = slot_b + slot_a;                    // 004CD7C7: add eax, ebx
        }
        else
        {
            uint32_t slot = 0;                           // [ebp-8]
            result = 0;                                  // 004CD7CB: xor eax, eax
            if (self->matrix_base_20 != 0)                // 004CD7D3: test edx,edx; je
            {
                slot = self->entries_24 + self->entry_count_28 * 4; // 004CD7DD: lea eax,[ebx+eax*4]
                // call at 004CD80B
                result = vfx_matrix_batch_kernel_004EEA60(self->matrix_base_20 + rec->index_38 * 0x154, self->matrix_base_20 + (rec->id_44 + rec->index_38) * 0x154, rec->index_38, &slot, arg, self->field_08, &self->context_58);
            }
        }
        rec->result_48 = result;                        // 004CD813: mov [edi+8], eax
        self->entry_count_28 += result;                  // 004CD81A: add [esi+0x28], ecx
        self->live_count_44 += (result != 0) ? 1 : 0;    // 004CD823: setne dl; 004CD826: add [esi+0x44], edx
    }
}
// 004CF9C0 - runs the 6-argument matrix batch kernel over the records of the
// batch state and accumulates the element counts it returns. Same algorithm
// as 004CCC10 with stride 0x134, but the kernel (004F7DC0) has no context
// argument, so only five arguments follow the state argument.
//
// Original ABI: ESI = this (the batch state), [ebp+8] = one argument forwarded
// unchanged to the kernel, ret 4 (the return register ends as the loop end pointer; no return value is established, so the reconstruction is void).
//
// State: +0x08 kernel argument, +0x20 element array base, +0x24 4-byte slot
// array base, +0x28 running slot count (reset here), +0x2C record array,
// +0x34 record id to match, +0x40 record count, +0x44 live-record count
// (reset here). Records are 0x60 bytes: +0x34 owner (owner+0xE4 gates the
// record), +0x38/+0x3C/+0x40 element indices, +0x44 id, +0x48 result.
//
// @lift 004CF9C0
// @this esi
// @class VfxMatrixBatchState
// @branches 7
// @indirect 0
void vfx_matrix_batch_004CF9C0(VfxMatrixBatchState *self, uint32_t arg)
{
    uint8_t *const end = reinterpret_cast<uint8_t *>(self->records_2C)
                       + self->record_count_40 * 0x60;   // 004CF9C6: lea eax,[eax+eax*2]; shl eax,5; add eax,edi
    self->entry_count_28 = 0;                            // 004CF9D8: mov [esi+0x28], ebx (ebx = 0)
    self->live_count_44 = 0;                             // 004CF9DB: mov [esi+0x44], ebx

    for (uint8_t *it = reinterpret_cast<uint8_t *>(self->records_2C); // 004CF9CE: mov edi,[esi+0x2c]
         it != end;                                     // 004CF9E1/004CF9E3: cmp edi,eax; je
         it += 0x60)                                    // 004CFAFF: add edi,0x60
    {
        VfxMatrixBatchRecord *rec = reinterpret_cast<VfxMatrixBatchRecord *>(it);
        VfxBatchOwner *owner = static_cast<VfxBatchOwner *>(rec->owner_34); // 004CF9F0: mov ecx,[edi-0xc]
        if (owner->active_E4 == 0)                        // 004CF9F3: cmp byte ptr [ecx+0xe4],0
        {
            rec->result_48 = 0;                          // 004CF9FC: mov [edi+8], ebx
            continue;                                   // 004CF9FF: jmp
        }
        uint32_t result;
        if (rec->id_44 == self->match_id_34)              // 004CFA04: mov eax,[edi+4]; cmp eax,[esi+0x34]
        {
            uint32_t slot_a = 0;                         // [ebp-4]
            if (self->matrix_base_20 != 0)                // 004CFA18: cmp [esi+0x20], ebx; je
            {
                slot_a = self->entries_24 + self->entry_count_28 * 4; // 004CFA29: lea edx,[ebx+edx*4]
                // call at 004CFA4B
                slot_a = vfx_matrix_batch_kernel_004F7DC0(self->matrix_base_20 + rec->index_40 * 0x134, self->matrix_base_20 + rec->index_3C * 0x134, rec->index_40, &slot_a, arg, self->field_08);
            }
            uint32_t slot_b = 0;                         // [ebp-8]
            if (self->matrix_base_20 != 0)                // 004CFA5F: cmp [esi+0x20], eax; je
            {
                slot_b = self->entries_24 + (self->entry_count_28 + slot_a) * 4; // 004CFA72: lea eax,[ebx+eax*4]
                // call at 004CFA94
                slot_b = vfx_matrix_batch_kernel_004F7DC0(self->matrix_base_20 + rec->index_38 * 0x134, self->matrix_base_20 + rec->index_40 * 0x134, rec->index_38, &slot_b, arg, self->field_08);
            }
            result = slot_b + slot_a;                    // 004CFA9F: add eax, ebx
        }
        else
        {
            uint32_t slot = 0;                           // [ebp-8]
            result = 0;                                  // 004CFAA9: xor eax, eax
            if (self->matrix_base_20 != 0)                // 004CFAAB: test edx,edx; je
            {
                slot = self->entries_24 + self->entry_count_28 * 4; // 004CFAB5: lea eax,[ebx+eax*4]
                // call at 004CFADF
                result = vfx_matrix_batch_kernel_004F7DC0(self->matrix_base_20 + rec->index_38 * 0x134, self->matrix_base_20 + (rec->id_44 + rec->index_38) * 0x134, rec->index_38, &slot, arg, self->field_08);
            }
        }
        rec->result_48 = result;                        // 004CFAE7: mov [edi+8], eax
        self->entry_count_28 += result;                  // 004CFAEE: add [esi+0x28], ecx
        self->live_count_44 += (result != 0) ? 1 : 0;    // 004CFAF7: setne dl; 004CFAFA: add [esi+0x44], edx
    }
}
// 004D0520 - runs the matrix batch kernel over the records of a batch state
// and accumulates the element counts it returns. Same algorithm as 004CCC10
// (stride 0x160, kernel 004FF3B0), but every field of the state sits 0xC bytes
// later: +0x2C/+0x30/+0x34/+0x38/+0x40/+0x4C/+0x50 instead of
// +0x20/+0x24/+0x28/+0x2C/+0x34/+0x40/+0x44, and the kernel context is +0x64
// instead of +0x58. Whether that is a different class version or a pointer
// into a subobject is not established; it is modelled as its own LIKELY view.
//
// Original ABI: ESI = this (the batch state), [ebp+8] = one argument forwarded
// unchanged to the kernel, ret 4 (the return register ends as the loop end pointer; no return value is established, so the reconstruction is void).
//
// State: +0x08 kernel argument, +0x2C element array base, +0x30 4-byte slot
// array base, +0x34 running slot count (reset here), +0x38 record array,
// +0x40 record id to match, +0x4C record count, +0x50 live-record count
// (reset here), +0x64 kernel context passed by address.
// Records are 0x60 bytes: +0x34 owner (owner+0xE4 gates the record),
// +0x38/+0x3C/+0x40 element indices, +0x44 id, +0x48 result.
//
// @lift 004D0520
// @this esi
// @class VfxMatrixBatchStateShifted
// @branches 7
// @indirect 0
void vfx_matrix_batch_004D0520(VfxMatrixBatchStateShifted *self, uint32_t arg)
{
    uint8_t *const end = reinterpret_cast<uint8_t *>(self->records_38)
                       + self->record_count_4C * 0x60;   // 004D0526: lea eax,[eax+eax*2]; shl eax,5; add eax,edi
    self->entry_count_34 = 0;                            // 004D0538: mov [esi+0x34], ebx (ebx = 0)
    self->live_count_50 = 0;                             // 004D053B: mov [esi+0x50], ebx

    for (uint8_t *it = reinterpret_cast<uint8_t *>(self->records_38); // 004D052E: mov edi,[esi+0x38]
         it != end;                                     // 004D0541/004D0543: cmp edi,eax; je
         it += 0x60)                                    // 004D066B: add edi,0x60
    {
        VfxMatrixBatchRecord *rec = reinterpret_cast<VfxMatrixBatchRecord *>(it);
        VfxBatchOwner *owner = static_cast<VfxBatchOwner *>(rec->owner_34); // 004D0550: mov ecx,[edi-0xc]
        if (owner->active_E4 == 0)                        // 004D0553: cmp byte ptr [ecx+0xe4],0
        {
            rec->result_48 = 0;                          // 004D055C: mov [edi+8], ebx
            continue;                                   // 004D055F: jmp
        }
        uint32_t result;
        if (rec->id_44 == self->match_id_40)              // 004D0564: mov eax,[edi+4]; cmp eax,[esi+0x40]
        {
            uint32_t slot_a = 0;                         // [ebp-4]
            if (self->matrix_base_2C != 0)                // 004D0578: cmp [esi+0x2c], ebx; je
            {
                slot_a = self->entries_30 + self->entry_count_34 * 4; // 004D0589: lea edx,[ebx+edx*4]
                // call at 004D05AF
                slot_a = vfx_matrix_batch_kernel_004FF3B0(self->matrix_base_2C + rec->index_40 * 0x160, self->matrix_base_2C + rec->index_3C * 0x160, rec->index_40, &slot_a, arg, self->field_08, &self->context_64);
            }
            uint32_t slot_b = 0;                         // [ebp-8]
            if (self->matrix_base_2C != 0)                // 004D05C3: cmp [esi+0x2c], eax; je
            {
                slot_b = self->entries_30 + (self->entry_count_34 + slot_a) * 4; // 004D05D6: lea eax,[ebx+eax*4]
                // call at 004D05FC
                slot_b = vfx_matrix_batch_kernel_004FF3B0(self->matrix_base_2C + rec->index_38 * 0x160, self->matrix_base_2C + rec->index_40 * 0x160, rec->index_38, &slot_b, arg, self->field_08, &self->context_64);
            }
            result = slot_b + slot_a;                    // 004D0607: add eax, ebx
        }
        else
        {
            uint32_t slot = 0;                           // [ebp-8]
            result = 0;                                  // 004D0611: xor eax, eax
            if (self->matrix_base_2C != 0)                // 004D0613: test edx,edx; je
            {
                slot = self->entries_30 + self->entry_count_34 * 4; // 004D061D: lea eax,[ebx+eax*4]
                // call at 004D064B
                result = vfx_matrix_batch_kernel_004FF3B0(self->matrix_base_2C + rec->index_38 * 0x160, self->matrix_base_2C + (rec->id_44 + rec->index_38) * 0x160, rec->index_38, &slot, arg, self->field_08, &self->context_64);
            }
        }
        rec->result_48 = result;                        // 004D0653: mov [edi+8], eax
        self->entry_count_34 += result;                  // 004D065A: add [esi+0x34], ecx
        self->live_count_50 += (result != 0) ? 1 : 0;    // 004D0663: setne dl; 004D0666: add [esi+0x50], edx
    }
}
// ---------------------------------------------------------------------------
// 004D35E0 effect__member_004D35E0   [summarized]
// difficulty hard; lifted body 181 lines; this=ecx; 8 field
// offsets; 10 branches; 0 indirect dispatches.
// direct calls: effect__helper_004D6DF0, effect__state_predicate, effect__helper_005D3A80
// guest globals: -
// Lifted body: lift/004D35E0.c   facts: notes/facts/004D35E0.md
// ---------------------------------------------------------------------------
// 004D4460 - copy a vec4 through a zeroed destination: the x87 code stores
// 0.0 to all four dwords first, then overwrites them with the source dwords.
// Original ABI (no stack arguments): destination in EAX, source in ECX.
// The redundant zero store is kept - it is what the guest does.
// @lift 004D4460
// @this none
// @branches 0
// @indirect 0
void effect__vec4_zero_then_copy(float *out, const float *in)
{
    out[0] = 0.0f;                       // fldz
    out[1] = 0.0f;                       // fst  [eax+4]
    out[2] = 0.0f;                       // fst  [eax+8]
    out[3] = 0.0f;                       // fstp [eax+0xC]
    out[0] = in[0];                      // [ecx]
    out[1] = in[1];                      // [ecx+4]
    out[2] = in[2];                      // [ecx+8]
    out[3] = in[3];                      // [ecx+0xC]
}
// 004D99B0 - vfx matrix batch: transforms one batch of 0x154-byte elements
// and caches the result on each element.
//
// ABI (from the lift): plain cdecl, no this. Two arguments arrive in
// registers (EAX and ECX are pushed to the first call), seven on the stack:
//   [ebp+0x08]  element array base (also the ECX "this" of the sub-call)
//   [ebp+0x0C]  element count (also pushed to the sub-call)
//   [ebp+0x10]  index array: element index = indexList[i]
//   [ebp+0x14]  accumulator object; [esi+0x114] += callResult - delta
//   [ebp+0x18]  command list owner: mask at +0x10, entries at +0x14
//   [ebp+0x1C]  delta (EBX), subtracted from the sub-call result
//   [ebp+0x20]  mode byte: 1 selects 005BBCC0, anything else 005C2060
//
// Behaviour:
//   1. one of two batch sub-kernels is called (005BBCC0 for mode 1, else
//      005C2060) with this = [ebp+8] and the pushed arguments state, EAX,
//      list, delta, count, ECX (004D99C6-D7 / 004D99DE-E9);
//   2. state->field_114 += result - delta (004D99EE-F0);
//   3. the command list is scanned: n = min(mask_10, 0x40) entries at
//      entries_14, and a type tag 0x13 is looked for at the first dword of
//      each entry (004D99F6-4D9A23); with no match, or count <= 0, stop;
//   4. for every element i < count (004D9A40-4D9B97):
//        element = [ebp+8] + indexList[i] * 0x154
//        out[0..3] = M * element->vec_88 with the 4x4 at element->matrix_0,
//                    plus element->offset_13C[0..2] added to xyz
//        if any component differs from element->cached_12C[0..3] (or the
//        comparison is unordered), the four components are written back.
//
// LIKELY: the element is a matrix-batch record (stride 0x154 matches
// 004EEA60); matrix_0 points at a row-major 4x4; cached_12C is a cached
// world-space result. The type tag 0x13 is a command id (not established).
//
// @lift 004D99B0
// @this ecx
// @class VfxMatrixElement154
// @branches 12
// @indirect 0
void vfx_matrix_batch_004D99B0(uint32_t regEax, uint32_t regEcx, VfxMatrixElement154 *elements, int32_t count, const uint32_t *indexList, VfxBatchAccum *state, VfxCommandList *list, int32_t delta, uint8_t mode)
{
    // 004D99B6-CA: the mode byte selects the sub-kernel; this = elements,
    // stack arguments state, regEax, list, delta, count, regEcx.
    uint32_t result;
    if (mode == 1)
        result = vfx_matrix_batch_kernel_005BBCC0(elements, regEcx, count, delta, list, regEax, state); // 004D99D7
    else
        result = trig_table_build(elements, regEcx, count, delta, list, regEax, state);               // 004D99E9

    state->field_114 += static_cast<int32_t>(result) - delta;   // 004D99EE-F0

    // 004D99F6-4D9A23: scan the command list for a type-0x13 command.
    int32_t scan = list->mask_10;                               // 004D99F6
    if (scan - 0x40 >= 0)                                       // 004D99F9-4D9A02: js skips the clamp
        scan = 0x40;                                           // min(scan, 0x40)
    bool hasType13 = false;                                    // cl
    if (scan != 0)                                             // 004D9A07-09
    {
        const uint32_t *entry = list->entries_14;               // 004D9A0F
        do
        {
            if (*reinterpret_cast<const uint32_t *>(*entry) == 0x13) // 004D9A14
                hasType13 = true;                              // 004D9A19: mov cl,1
            ++entry;                                           // 004D9A1B
        } while (--scan != 0);                                 // 004D9A1E-1F
    }
    if (!hasType13)                                            // 004D9A21-23
        return;
    if (count <= 0)                                            // 004D9A2E-30
        return;

    for (int32_t i = 0; i < count; ++i)                         // 004D9A40-4D9B97
    {
        VfxMatrixElement154 *element = reinterpret_cast<VfxMatrixElement154 *>(
            reinterpret_cast<uint8_t *>(elements) + indexList[i] * 0x154); // 004D9A43-4C

        const float *m = reinterpret_cast<const float *>(element->matrix_0); // 004D9A4F
        const float *v = element->vec_88;                       // 004D9A51: v.x/y/z/w at +0x88..0x94

        float out0 = m[0x10 / 4] * v[1] + m[0] * v[0] + m[0x20 / 4] * v[2] + m[0x30 / 4] * v[3]; // 004D9A51-78
        float out1 = m[0x14 / 4] * v[1] + m[1] * v[0] + m[0x24 / 4] * v[2] + m[0x34 / 4] * v[3]; // 004D9A7D-A5
        float out2 = m[0x18 / 4] * v[1] + m[2] * v[0] + m[0x28 / 4] * v[2] + m[0x38 / 4] * v[3]; // 004D9AAA-D2
        float out3 = m[0x1C / 4] * v[1] + m[3] * v[0] + m[0x2C / 4] * v[2] + m[0x3C / 4] * v[3]; // 004D9AD7-FF

        out0 += element->offset_13C[0];                         // 004D9B04-0D
        out1 += element->offset_13C[1];                         // 004D9B10-19
        out2 += element->offset_13C[2];                         // 004D9B1C-25

        // 004D9B28-B6E: fucompp against the cached values; store when any
        // comparison is unordered or not equal.
        if (!(out0 == element->cached_12C[0] &&
              out1 == element->cached_12C[1] &&
              out2 == element->cached_12C[2] &&
              out3 == element->cached_12C[3]))
        {
            element->cached_12C[0] = out0;                      // 004D9B73
            element->cached_12C[1] = out1;                      // 004D9B7C
            element->cached_12C[2] = out2;                      // 004D9B85
            element->cached_12C[3] = out3;                      // 004D9B8E
        }
    }
}
// ---------------------------------------------------------------------------
// 004DC2B0 vfx_hash_record_build   [summarized]
// difficulty very-hard; lifted body 598 lines; this=edi; 3 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: table_insert, vfx_curve_cubic_004BEF00, vfx_curve_cubic_004BEF70, sorted_array_lower_bound_key_004D47E0
// guest globals: 4DC60A,4DC63B,4DC655,4DC681,4DC6BE,4DC6E9,4DC6FE,4DC727,4DC761,4DC784,4DC796,4DC7BF,4DC810,4DC824,4DC838,946774,A176D0
// Lifted body: lift/004DC2B0.c   facts: notes/facts/004DC2B0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004DD360 vfx_hash_table_register_004DD360   [summarized]
// difficulty very-hard; lifted body 2733 lines; this=esi; 34 field
// offsets; 23 branches; 1 indirect dispatches.
// direct calls: alias_of_thunk_cipow_008F1C0C_0040F9A0, fn_3_component_vector_arithmetic_00410120, cos_wrapper, sin_wrapper, vec3_normalize, vfx_particle_alpha_clamp, table_insert, vfx_particle_seed_update_b, table_insert_wrapper, vfx_curve_track_update, angle_delta_wrap, vfx_curve_eval, vfx_hash_record_build, vfx_particle_billboard_update_n, vfx_type_update_008991A0, vfx_hash_table_register_008A7170
// guest globals: 4DD4ED,4DD51C,4DD58B,4DD626,4DD6AA,4DD70A,4DD808,4DD887,4DD93D,4DD978,4DDDA1,4DE136,4DE515,4DE5C1,4DE60B,4DE71A,4DE789,4DEBCC,4DEBDC,4DEBEC,4DEC00,99A770,A17688,A176A0,A176D0,A177D8,A178F8,A17908,A17A78,A17AC0,A17D68,A18270,EC2B34
// Lifted body: lift/004DD360.c   facts: notes/facts/004DD360.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004DEC10 vfx_matrix_batch_kernel_004DEC10   [summarized]
// difficulty very-hard; lifted body 4918 lines; this=ebx; 20 field
// offsets; 50 branches; 0 indirect dispatches.
// direct calls: vec3_scaled_accumulate, vfx_particle_alpha_clamp, fpu_leaf_004BE620, mat4_identity, angle_delta_wrap, fpu_sub_f32_004C2070, vfx_hash_record_build, vfx_particle_batch_update, vfx_matrix_batch_kernel_005D4520, vfx_particle_seed_update
// guest globals: 4DEC51,4DEC85,4DECE7,4DEDB1,4DEDE4,4DEE2F,4DEECE,4DEFA9,4DF026,4DF0CA,4DF1AE,4DF2F4,4DF362,4DF40E,4DF4CB,4DF569,4DF594,4DF5CC,4DF64B,4DF71E,4DF775,4DF7D9,4DF88B,4DF996,4DFA43,4DFAFA,4DFB9F,4DFC9B,4DFD3B,4DFE00,4DFF0B,4E0065,4E00DF,4E0177,4E0246,4E0362,4E0413,4E04E6,4E05BC,4E06F1,4E07C3,4E08B0,4E09C8,4E0B69,4E0C43,4E0D38,4E0E8F,4E1017,4E10A3,4E1150,4E1219,4E130C,4E13A0,4E146C,4E154F,4E165C,4E1758,4E1854,4E199F,4E1AFF,4E1C18,4E1D53,4E1E2F,4E20DC
// Lifted body: lift/004DEC10.c   facts: notes/facts/004DEC10.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004DEC40 vfx_matrix_batch_kernel_004DEC40   [summarized]
// difficulty very-hard; lifted body 4898 lines; this=ebx; 20 field
// offsets; 50 branches; 0 indirect dispatches.
// direct calls: vec3_scaled_accumulate, vfx_particle_alpha_clamp, fpu_leaf_004BE620, mat4_identity, angle_delta_wrap, fpu_sub_f32_004C2070, vfx_hash_record_build, vfx_particle_batch_update, vfx_matrix_batch_kernel_005D4520, vfx_particle_seed_update
// guest globals: 4DEC51,4DEC85,4DECE7,4DEDB1,4DEDE4,4DEE2F,4DEECE,4DEFA9,4DF026,4DF0CA,4DF1AE,4DF2F4,4DF362,4DF40E,4DF4CB,4DF569,4DF594,4DF5CC,4DF64B,4DF71E,4DF775,4DF7D9,4DF88B,4DF996,4DFA43,4DFAFA,4DFB9F,4DFC9B,4DFD3B,4DFE00,4DFF0B,4E0065,4E00DF,4E0177,4E0246,4E0362,4E0413,4E04E6,4E05BC,4E06F1,4E07C3,4E08B0,4E09C8,4E0B69,4E0C43,4E0D38,4E0E8F,4E1017,4E10A3,4E1150,4E1219,4E130C,4E13A0,4E146C,4E154F,4E165C,4E1758,4E1854,4E199F,4E1AFF,4E1C18,4E1D53,4E1E2F,4E20DC
// Lifted body: lift/004DEC40.c   facts: notes/facts/004DEC40.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004E2460 vfx_hash_table_register_004E2460   [summarized]
// difficulty very-hard; lifted body 6258 lines; this=ebx; 62 field
// offsets; 81 branches; 1 indirect dispatches.
// direct calls: alias_of_thunk_cipow_008F1C0C_0040F9A0, fn_3_component_vector_arithmetic_00410120, cos_wrapper, sin_wrapper, vec3_normalize, vfx_particle_alpha_clamp, table_insert, vfx_particle_seed_update_b, table_insert_wrapper, default_transform_init_004BEFC0, vfx_curve_track_update, angle_delta_wrap, vfx_curve_eval, vfx_hash_record_build, vfx_particle_billboard_update_n, vfx_type_update_008991A0, vfx_hash_table_register_008A7170
// guest globals: 4E263F,4E2646,4E26A8,4E2744,4E27C8,4E2842,4E298C,4E2A2D,4E2B01,4E2B3A,4E2F4A,4E330D,4E372D,4E37D0,4E37FC,4E3922,4E39AA,4E3A58,4E453C,4E45E3,4E50D9,4E51A9,4E551C,4E5641,4E59EC,4E5B3A,4E5B5F,4E5C31,4E5C49,4E5D12,4E5E8C,4E5E9C,4E5EAC,4E5EC0,4E5ED0,4E5EF4,4E5F0C,99A770,9B3E48,A17688,A176A0,A176D0,A177D8,A178F8,A17908,A17A78,A17AC0,A17D68,A18270,EC2B34
// Lifted body: lift/004E2460.c   facts: notes/facts/004E2460.md
// ---------------------------------------------------------------------------
// 004E5F20 - vfx_matrix_batch_kernel_004E5F20: one element of a vfx matrix batch.
//
// ABI: no C++ this. Six stack arguments (frame 0x1780, ret with no
// cleanup, so the caller owns the stack):
//   [ebp+0x8]  element array start -> EBX
//   [ebp+0xC]  element array end (EBX is compared against it)
//   [ebp+0x10]  dword advanced once per element (role not established)
//   [ebp+0x14]  slot pointer; its pointee is unwrapped at entry and the pointer advances by 4 per element
//   [ebp+0x18]  owner object whose vtable slots +4 / +8 are called at entry / exit
//   [ebp+0x1C]  state object (the selector fields live here)
//   [ebp+0x20]  second object passed to the entry vtable call as EDI
// EBX walks the element array by 0x1D4 bytes until it equals [ebp+0xC];
// [ebp+0x14] (the unwrapped slot pointer) advances by 4 and [ebp+0x10] by 1 per
// element. The epilogue returns the element index ([ebp-0x1C]).
//
// Structure (all VAs are guest):
//   1. 004E5F20: stack probe via 008C70A0 for the 0x1780 frame, then the
//      argument unpacks and one virtual call owner->[0]->[+4] with the 3-dword
//      local [ebp-0x1BC] = { state, state, element }.
//   2. Setup: reads the state fields used by the selectors, unwraps the slot
//      pointer, and loads the x87 constant set (0xA178F8, 1.0, 0.0, 1.0).
//   3. Per element: a gate on element bytes +0x20/+0x21/+0x22 (fraction and
//      remainder bookkeeping) and the selector dispatches below.
//        mode      [ebp-0x20] = (((uint32_t)state->field_3E0 << 2 | state->field_320) << 2) | state->field_264
//        element   ((((uint32_t)state->field_178 << 2) | state->field_1EC) << 2 | state->field_104) - 1
//      clamped to 62 and dispatched through the
//      63-entry table at 0x4EC988.
//   4. Shared tail 004EC952: the slot pointer +4, the index +1, the
//      [ebp+0x10] dword +1, then the loop test at 004E5FCA.
//   5. Epilogue 004EC96C: owner->[0]->[+8] call, return the index.
//
// Remainder: the case bodies are NOT reconstructed. The dispatch tables below
// are exact (read from the PE); each row gives the case label, its lift span
// and the direct calls it makes. The direct-call inventory of the whole kernel:
//   - vec3_scaled_accumulate(...) x109
//   - vfx_particle_alpha_clamp(...) x42
//   - fpu_leaf_004BE620(...) x32
//   - mat4_identity(...) x128
//   - angle_delta_wrap(...) x90
//   - fpu_sub_f32_004C2070(...) x16
//   - effect__helper(...) x24
//   - render_object_helper_004D4490(...) x4
//   - vfx_hash_record_build(...) x112
//   - vfx_particle_batch_update(...) x6
//   - vfx_matrix_batch_kernel_005D4520(...) x24
//   - vfx_particle_seed_update(...) x24
//   - get_chain_005DA8E0(...) x1
//   - get_chain_005DA900(...) x1
//   - vfx_matrix_batch_kernel__helper_005DA920(...) x1
//   - crt_alloca_probe_008C70A0(...) x1
//
// @lift 004E5F20
// @this none (no C++ this: the objects are stack arguments EBX/EDI/ESI)
// @branches 231
// @indirect 2
// @delegatedGlobals 0x4E60A8 0x4E60E5 0x4E615E 0x4E6243 0x4E627C 0x4E62EB 0x4E63A9 0x4E64C0 0x4E654E 0x4E6619 0x4E6708 0x4E6890 0x4E692C 0x4E69F9 0x4E6B0A 0x4E6C5D 0x4E6C8E 0x4E6CF5 0x4E6D9A 0x4E6EA9 0x4E6EF7 0x4E6F90 0x4E705E 0x4E718D 0x4E724C 0x4E7320 0x4E7453 0x4E75AB 0x4E765A 0x4E771E 0x4E7859 0x4E79B7 0x4E7A55 0x4E7B12 0x4E7C21 0x4E7D8E 0x4E7E64 0x4E7F59 0x4E80A0 0x4E8245 0x4E8377 0x4E84C8 0x4E866B 0x4E8878 0x4E89B2 0x4E8B0A 0x4E8CB5 0x4E8EBE 0x4E8F5F 0x4E9030 0x4E9132 0x4E9290 0x4E9363 0x4E9451 0x4E955C 0x4E96D5 0x4E980A 0x4E9970 0x4E9B06 0x4E9CEC 0x4E9E29 0x4E9F7B 0x4EA119 0x4EA319 0x4EA467 0x4EA4C7 0x4EA61F 0x4EA655 0x4EA72C 0x4EABBE 0x4EACD8 0x4EB12D 0x4EB2A8 0x4EB7F8 0x4EB9B8 0x4EBF46 0x4EBF74 0x4EC39B 0x4EC437 0x4EC988 0x4ECA84 0x4ECA98 0x9B3E48 0xA178F8 0xEC2AF8 0xEC2AFC 0xEC2B00 0xEC2B04 0xEC2B08 0xEC2B0C (dispatch tables, case labels and mode tables; all auto-named)
uint32_t vfx_matrix_batch_kernel_004E5F20(uint32_t elem, uint32_t elemEnd, uint32_t argIndex, uint32_t *slot, uint32_t ownerArg, uint32_t stateArg, uint32_t *context)
{
    // ABI roles are read from the callee: [ebp+8]/[ebp+0xC] bound the element
    // walk, [ebp+0x10] is the element index, [ebp+0x14] is the slot pointer,
    // [ebp+0x18] the owner object, [ebp+0x1C] the state object, [ebp+0x20] is the third pointer preserved in EDI.
    uint8_t *const iter = reinterpret_cast<uint8_t *>(elem);       // [ebp+8]
    uint8_t *const iterEnd = reinterpret_cast<uint8_t *>(elemEnd); // [ebp+0xC]
    VfxMatrixKernelOwner *const owner = reinterpret_cast<VfxMatrixKernelOwner *>(ownerArg); // [ebp+0x18]
    VfxMatrixKernelState *const state = reinterpret_cast<VfxMatrixKernelState *>(stateArg); // [ebp+0x1C]
    (void)context;  // [ebp+0x20], only pushed to the entry vtable local
    // ---- 1. prologue -------------------------------------------------------
    // 004E5F20: mov eax,0x1780; call 008C70A0 (__chkstk probe), then
    // the argument unpacks below and one virtual call [edx+4] (ECX = owner).
    void *local[3] = {state, state, iter};      // [ebp-0x1BC]
    owner->vtable_00->method_04(local);           // call [edx+4], one stack arg

    // ---- 2. setup ----------------------------------------------------------
    const int32_t mode = (((uint32_t)state->field_3E0 << 2 | state->field_320) << 2) | state->field_264;        // [ebp-0x20]
    int32_t index = 0;                  // [ebp-0x1C], the returned element count
    uint32_t slotCursor = *slot;         // [ebp+0x18] = [[ebp+0x18]] (a slot address)
    (void)mode;

    // ---- 3. per-element loop ----------------------------------------------
    // The x87 constant set is loaded once before the loop.
    for (uint8_t *elem = iter; elem != iterEnd; elem += 0x1D4)
    {
        // Element gate (L_...): not reconstructed. It reads element bytes
        // +0x20/+0x21/+0x22 and dwords +0x10/+0x14/+0x18, updates the
        // fraction/remainder fields and the x87 ratio written to +0x18.
        (void)elem;

        // Direct-call inventory of the case bodies (remainder; the exact
        // per-case distribution is in the table rows below):
        //   - vec3_scaled_accumulate(...) x109
        //   - vfx_particle_alpha_clamp(...) x42
        //   - fpu_leaf_004BE620(...) x32
        //   - mat4_identity(...) x128
        //   - angle_delta_wrap(...) x90
        //   - fpu_sub_f32_004C2070(...) x16
        //   - effect__helper(...) x24
        //   - render_object_helper_004D4490(...) x4
        //   - vfx_hash_record_build(...) x112
        //   - vfx_particle_batch_update(...) x6
        //   - vfx_matrix_batch_kernel_005D4520(...) x24
        //   - vfx_particle_seed_update(...) x24
        //   - get_chain_005DA8E0(...) x1
        //   - get_chain_005DA900(...) x1
        //   - vfx_matrix_batch_kernel__helper_005DA920(...) x1
        //   - crt_alloca_probe_008C70A0(...) x1

        // ---- main element selector: table at 0x004EC988, 63 entries (guard: element byte +0x21 == 0 (L_004E6048 tests [ebp+0xB] first)).
        // idx  target      lift lines  direct calls in the region
        //   0  0x004E60A8     20       vec3_scaled_accumulate
        //   1  0x004E60E5     25       vfx_hash_record_build,mat4_identity
        //   2  0x004E615E     38       vfx_hash_record_build,vec3_scaled_accumulate
        //   3  0x004E6243     22       vec3_scaled_accumulate,vfx_particle_alpha_clamp
        //   4  0x004E627C     36       vec3_scaled_accumulate,vfx_particle_alpha_clamp
        //   5  0x004E62EB     54       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp
        //   6  0x004E63A9     49       vec3_scaled_accumulate,vfx_hash_record_build
        //   7  0x004E64C0     45       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //   8  0x004E654E     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //   9  0x004E6619     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  10  0x004E6708     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  11  0x004E6890     38       vfx_hash_record_build,mat4_identity
        //  12  0x004E692C     37       vfx_hash_record_build,mat4_identity
        //  13  0x004E69F9     37       vfx_hash_record_build,mat4_identity
        //  14  0x004E6B0A     37       vfx_hash_record_build,mat4_identity
        //  15  0x004E6C5D     12       vec3_scaled_accumulate
        //  16  0x004E6C8E     34       vec3_scaled_accumulate
        //  17  0x004E6CF5     36       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity
        //  18  0x004E6D9A     49       vec3_scaled_accumulate,vfx_hash_record_build
        //  19  0x004E6EA9     29       vec3_scaled_accumulate,vfx_particle_alpha_clamp
        //  20  0x004E6EF7     50       vec3_scaled_accumulate,vfx_particle_alpha_clamp
        //  21  0x004E6F90     39       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity
        //  22  0x004E705E     50       vec3_scaled_accumulate,vfx_hash_record_build
        //  23  0x004E718D     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  24  0x004E724C     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  25  0x004E7320     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  26  0x004E7453     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  27  0x004E75AB     37       vfx_hash_record_build,mat4_identity
        //  28  0x004E765A     37       vfx_hash_record_build,mat4_identity
        //  29  0x004E771E     37       vfx_hash_record_build,mat4_identity
        //  30  0x004E7859     37       vfx_hash_record_build,mat4_identity
        //  31  0x004E79B7     42       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  32  0x004E7A55     54       vfx_hash_record_build,mat4_identity,vec3_scaled_accumulate,fpu_leaf_004BE620
        //  33  0x004E7B12     72       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  34  0x004E7C21     58       vfx_hash_record_build,mat4_identity
        //  35  0x004E7D8E     61       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp,fpu_leaf_004BE620
        //  36  0x004E7E64     73       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp,fpu_leaf_004BE620
        //  37  0x004E7F59     91       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp,fpu_leaf_004BE620
        //  38  0x004E80A0     68       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity
        //  39  0x004E8245     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  40  0x004E8377     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  41  0x004E84C8     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  42  0x004E866B     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  43  0x004E8878     37       vfx_hash_record_build,mat4_identity
        //  44  0x004E89B2     37       vfx_hash_record_build,mat4_identity
        //  45  0x004E8B0A     37       vfx_hash_record_build,mat4_identity
        //  46  0x004E8CB5     37       vfx_hash_record_build,mat4_identity
        //  47  0x004E8EBE     46       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  48  0x004E8F5F     47       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620,vec3_scaled_accumulate
        //  49  0x004E9030     65       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  50  0x004E9132     77       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  51  0x004E9290     60       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620,vfx_particle_alpha_clamp
        //  52  0x004E9363     67       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620,vfx_particle_alpha_clamp
        //  53  0x004E9451     72       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  54  0x004E955C     87       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  55  0x004E96D5     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  56  0x004E980A     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  57  0x004E9970     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  58  0x004E9B06     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  59  0x004E9CEC     37       vfx_hash_record_build,mat4_identity
        //  60  0x004E9E29     37       vfx_hash_record_build,mat4_identity
        //  61  0x004E9F7B     37       vfx_hash_record_build,mat4_identity
        //  62  0x004EA119     37       vfx_hash_record_build,mat4_identity
        static const uint32_t kDispatch004E5F20_4EC988[63] = {
            0x004E60A8, 0x004E60E5, 0x004E615E, 0x004E6243, 0x004E627C, 0x004E62EB, 0x004E63A9, 0x004E64C0, 0x004E654E, 0x004E6619, 0x004E6708, 0x004E6890, 0x004E692C, 0x004E69F9, 0x004E6B0A, 0x004E6C5D, 0x004E6C8E, 0x004E6CF5, 0x004E6D9A, 0x004E6EA9, 0x004E6EF7, 0x004E6F90, 0x004E705E, 0x004E718D, 0x004E724C, 0x004E7320, 0x004E7453, 0x004E75AB, 0x004E765A, 0x004E771E, 0x004E7859, 0x004E79B7, 0x004E7A55, 0x004E7B12, 0x004E7C21, 0x004E7D8E, 0x004E7E64, 0x004E7F59, 0x004E80A0, 0x004E8245, 0x004E8377, 0x004E84C8, 0x004E866B, 0x004E8878, 0x004E89B2, 0x004E8B0A, 0x004E8CB5, 0x004E8EBE, 0x004E8F5F, 0x004E9030, 0x004E9132, 0x004E9290, 0x004E9363, 0x004E9451, 0x004E955C, 0x004E96D5, 0x004E980A, 0x004E9970, 0x004E9B06, 0x004E9CEC, 0x004E9E29, 0x004E9F7B, 0x004EA119
        };
        (void)kDispatch004E5F20_4EC988;  // case bodies are not reconstructed (remainder)
        // ---- second selector: table at 0x004ECA84, 5 entries (guard: not reconstructed).
        // idx  target      lift lines  direct calls in the region
        //   0  0x004EA61F     15       -
        //   1  0x004EA319     14       -
        //   2  0x004EA467     12       -
        //   3  0x004EA4C7     32       vfx_matrix_batch_kernel__helper_005DA920
        //   4  0x004EA61F     15       -
        static const uint32_t kDispatch004E5F20_4ECA84[5] = {
            0x004EA61F, 0x004EA319, 0x004EA467, 0x004EA4C7, 0x004EA61F
        };
        (void)kDispatch004E5F20_4ECA84;  // case bodies are not reconstructed (remainder)
        // ---- mode selector: table at 0x004ECA98, 12 entries (guard: [ebp-0x20] mode value, bound 0xB at 004EA641).
        // idx  target      lift lines  direct calls in the region
        //   0  0x004EA655     19       angle_delta_wrap
        //   1  0x004EA72C     38       effect__helper,vfx_particle_seed_update
        //   2  0x004EABBE     52       vfx_particle_batch_update,angle_delta_wrap
        //   3  0x004EACD8     64       vfx_particle_batch_update,angle_delta_wrap,effect__helper,vfx_particle_seed_update
        //   4  0x004EB12D     53       angle_delta_wrap
        //   5  0x004EB2A8     38       effect__helper,vfx_particle_seed_update
        //   6  0x004EB7F8     81       vfx_particle_batch_update,angle_delta_wrap
        //   7  0x004EB9B8     64       vfx_particle_batch_update,angle_delta_wrap,effect__helper,vfx_particle_seed_update
        //   8  0x004EBF46     20       angle_delta_wrap
        //   9  0x004EBF74     38       effect__helper,vfx_particle_seed_update
        //  10  0x004EC39B     52       vfx_particle_batch_update,angle_delta_wrap
        //  11  0x004EC437     64       vfx_particle_batch_update,angle_delta_wrap,effect__helper,vfx_particle_seed_update
        static const uint32_t kDispatch004E5F20_4ECA98[12] = {
            0x004EA655, 0x004EA72C, 0x004EABBE, 0x004EACD8, 0x004EB12D, 0x004EB2A8, 0x004EB7F8, 0x004EB9B8, 0x004EBF46, 0x004EBF74, 0x004EC39B, 0x004EC437
        };
        (void)kDispatch004E5F20_4ECA98;  // case bodies are not reconstructed (remainder)

        // ---- shared tail 004EC952 ------------------------------------
        slotCursor += 4;                    // add [ebp+0x18],4
        ++index;                       // inc [ebp-0x1C]
        ++argIndex;                    // inc [ebp+0x10]
    }

    (void)slotCursor;  // advanced per element; the case bodies consume it
    (void)argIndex;    // advanced per element alongside the return counter

    // ---- 5. epilogue 004EC96C -----------------------------------------
    void *out[3] = {nullptr, nullptr, nullptr};
    owner->vtable_00->method_08(out);    // call [edx+8], ECX = owner
    return static_cast<uint32_t>(index); // mov eax,[ebp-0x1C]
}
// ---------------------------------------------------------------------------
// 004ECAD0 vfx_hash_table_register_004ECAD0   [summarized]
// difficulty very-hard; lifted body 3401 lines; this=esi; 34 field
// offsets; 37 branches; 1 indirect dispatches.
// direct calls: alias_of_thunk_cipow_008F1C0C_0040F9A0, fn_3_component_vector_arithmetic_00410120, cos_wrapper, sin_wrapper, vec3_normalize, vfx_particle_alpha_clamp, table_insert, vfx_particle_seed_update_b, table_insert_wrapper, vfx_curve_track_update, angle_delta_wrap, vfx_curve_eval, vfx_hash_record_build, vfx_particle_billboard_update_n, vfx_type_update_008991A0, vfx_hash_table_register_008A7170
// guest globals: 4ECC73,4ECC7A,4ECCDC,4ECD78,4ECDFC,4ECE76,4ECFC0,4ED061,4ED135,4ED16E,4ED57C,4ED92A,4EDD1D,4EDDC2,4EDDC9,4EDEE1,4EDF69,4EE010,4EE30F,4EE3A4,4EE6DA,4EE79D,4EE7CF,4EE896,4EE8AD,4EE8E7,4EE9EC,4EE9FC,4EEA0C,4EEA20,4EEA30,4EEA48,99A770,9B3E48,A17688,A176A0,A176D0,A177D8,A178F8,A17908,A17A78,A17AC0,A17D68,A18270,EC2AF8,EC2AFC,EC2B00,EC2B04,EC2B08,EC2B0C,EC2B34
// Lifted body: lift/004ECAD0.c   facts: notes/facts/004ECAD0.md
// ---------------------------------------------------------------------------
// 004EEA60 - vfx_matrix_batch_kernel_004EEA60: one element of a vfx matrix batch.
//
// ABI: no C++ this. Six stack arguments (frame 0x11B8, ret with no
// cleanup, so the caller owns the stack):
//   [ebp+0x8]  element array start -> EBX
//   [ebp+0xC]  element array end (EBX is compared against it)
//   [ebp+0x10]  dword advanced once per element (role not established)
//   [ebp+0x14]  slot pointer; its pointee is unwrapped at entry and the pointer advances by 4 per element
//   [ebp+0x18]  owner object whose vtable slots +4 / +8 are called at entry / exit
//   [ebp+0x1C]  state object (the selector fields live here)
//   [ebp+0x20]  second object passed to the entry vtable call as EDI
// EBX walks the element array by 0x154 bytes until it equals [ebp+0xC];
// [ebp+0x14] (the unwrapped slot pointer) advances by 4 and [ebp+0x10] by 1 per
// element. The epilogue returns the element index ([ebp-0x14]).
//
// Structure (all VAs are guest):
//   1. 004EEA60: stack probe via 008C70A0 for the 0x11B8 frame, then the
//      argument unpacks and one virtual call owner->[0]->[+4] with the 3-dword
//      local [ebp-0x78] = { state, state, element }.
//   2. Setup: reads the state fields used by the selectors, unwraps the slot
//      pointer, and loads the x87 constant set (0xA178F8, 1.0, 0.0, 1.0).
//   3. Per element: a gate on element bytes +0x20/+0x21/+0x22 (fraction and
//      remainder bookkeeping) and the selector dispatches below.
//        mode      [ebp-0x20] = ((uint32_t)state->field_264 << 2) | state->field_298
//        element   ((((uint32_t)state->field_178 << 2) | state->field_1EC) << 2 | state->field_104) - 1
//      clamped to 62 and dispatched through the
//      63-entry table at 0x4F3448.
//   4. Shared tail 004F3415: the slot pointer +4, the index +1, the
//      [ebp+0x10] dword +1, then the loop test at 004EEAED.
//   5. Epilogue 004F342D: owner->[0]->[+8] call, return the index.
//
// Remainder: the case bodies are NOT reconstructed. The dispatch tables below
// are exact (read from the PE); each row gives the case label, its lift span
// and the direct calls it makes. The direct-call inventory of the whole kernel:
//   - vec3_scaled_accumulate(...) x106
//   - vfx_particle_alpha_clamp(...) x41
//   - fpu_leaf_004BE620(...) x32
//   - mat4_identity(...) x128
//   - angle_delta_wrap(...) x11
//   - fpu_sub_f32_004C2070(...) x16
//   - vfx_hash_record_build(...) x112
//   - vfx_particle_batch_update(...) x2
//   - vfx_matrix_batch_kernel_005D4520(...) x2
//   - vfx_particle_seed_update(...) x2
//   - get_chain_005DAA10(...) x1
//   - get_chain_005DAA30(...) x1
//   - vfx_matrix_batch_kernel__helper_005DAA50(...) x1
//   - crt_alloca_probe_008C70A0(...) x1
//
// @lift 004EEA60
// @this none (no C++ this: the objects are stack arguments EBX/EDI/ESI)
// @branches 173
// @indirect 2
// @delegatedGlobals 0x4EEBBC 0x4EEBF9 0x4EEC72 0x4EED57 0x4EED90 0x4EEDFF 0x4EEEBD 0x4EEFD4 0x4EF062 0x4EF12D 0x4EF21C 0x4EF3A4 0x4EF440 0x4EF50D 0x4EF61E 0x4EF771 0x4EF7A2 0x4EF809 0x4EF8AB 0x4EF9A5 0x4EF9F3 0x4EFA8C 0x4EFB3E 0x4EFC6D 0x4EFD2C 0x4EFE00 0x4EFF11 0x4F007E 0x4F012D 0x4F01F1 0x4F02ED 0x4F044B 0x4F04E9 0x4F05A6 0x4F06B5 0x4F0822 0x4F08F8 0x4F09ED 0x4F0B34 0x4F0CD9 0x4F0E0B 0x4F0F56 0x4F10F9 0x4F1306 0x4F1440 0x4F1598 0x4F1743 0x4F194C 0x4F19ED 0x4F1ABE 0x4F1BDF 0x4F1D28 0x4F1DFB 0x4F1EE9 0x4F2023 0x4F219C 0x4F22D1 0x4F2437 0x4F25BB 0x4F27AD 0x4F28EA 0x4F2A3C 0x4F2BAB 0x4F2DA8 0x4F2F17 0x4F2F77 0x4F30E7 0x4F310C 0x4F3137 0x4F324D 0x4F32A6 0x4F3400 0x4F3448 0x4F3544 0x4F3558 0x9B3E48 0xA178F8 0xEC2AF8 0xEC2AFC 0xEC2B00 0xEC2B04 0xEC2B08 0xEC2B0C (dispatch tables, case labels and mode tables; all auto-named)
uint32_t vfx_matrix_batch_kernel_004EEA60(uint32_t elem, uint32_t elemEnd, uint32_t argIndex, uint32_t *slot, uint32_t ownerArg, uint32_t stateArg, uint32_t *context)
{
    // ABI roles are read from the callee: [ebp+8]/[ebp+0xC] bound the element
    // walk, [ebp+0x10] is the element index, [ebp+0x14] is the slot pointer,
    // [ebp+0x18] the owner object, [ebp+0x1C] the state object, [ebp+0x20] is the third pointer preserved in EDI.
    uint8_t *const iter = reinterpret_cast<uint8_t *>(elem);       // [ebp+8]
    uint8_t *const iterEnd = reinterpret_cast<uint8_t *>(elemEnd); // [ebp+0xC]
    VfxMatrixKernelOwner *const owner = reinterpret_cast<VfxMatrixKernelOwner *>(ownerArg); // [ebp+0x18]
    VfxMatrixKernelState *const state = reinterpret_cast<VfxMatrixKernelState *>(stateArg); // [ebp+0x1C]
    (void)context;  // [ebp+0x20], only pushed to the entry vtable local
    // ---- 1. prologue -------------------------------------------------------
    // 004EEA60: mov eax,0x11B8; call 008C70A0 (__chkstk probe), then
    // the argument unpacks below and one virtual call [edx+4] (ECX = owner).
    void *local[3] = {state, state, iter};      // [ebp-0x78]
    owner->vtable_00->method_04(local);           // call [edx+4], one stack arg

    // ---- 2. setup ----------------------------------------------------------
    const int32_t mode = ((uint32_t)state->field_264 << 2) | state->field_298;        // [ebp-0x20]
    int32_t index = 0;                  // [ebp-0x14], the returned element count
    uint32_t slotCursor = *slot;         // [ebp+0x18] = [[ebp+0x18]] (a slot address)
    (void)mode;

    // ---- 3. per-element loop ----------------------------------------------
    // The x87 constant set is loaded once before the loop.
    for (uint8_t *elem = iter; elem != iterEnd; elem += 0x154)
    {
        // Element gate (L_...): not reconstructed. It reads element bytes
        // +0x20/+0x21/+0x22 and dwords +0x10/+0x14/+0x18, updates the
        // fraction/remainder fields and the x87 ratio written to +0x18.
        (void)elem;

        // Direct-call inventory of the case bodies (remainder; the exact
        // per-case distribution is in the table rows below):
        //   - vec3_scaled_accumulate(...) x106
        //   - vfx_particle_alpha_clamp(...) x41
        //   - fpu_leaf_004BE620(...) x32
        //   - mat4_identity(...) x128
        //   - angle_delta_wrap(...) x11
        //   - fpu_sub_f32_004C2070(...) x16
        //   - vfx_hash_record_build(...) x112
        //   - vfx_particle_batch_update(...) x2
        //   - vfx_matrix_batch_kernel_005D4520(...) x2
        //   - vfx_particle_seed_update(...) x2
        //   - get_chain_005DAA10(...) x1
        //   - get_chain_005DAA30(...) x1
        //   - vfx_matrix_batch_kernel__helper_005DAA50(...) x1
        //   - crt_alloca_probe_008C70A0(...) x1

        // ---- main element selector: table at 0x004F3448, 63 entries (guard: [ebp+0xB] == 0 at 004EEB89).
        // idx  target      lift lines  direct calls in the region
        //   0  0x004EEBBC     20       vec3_scaled_accumulate
        //   1  0x004EEBF9     25       vfx_hash_record_build,mat4_identity
        //   2  0x004EEC72     38       vfx_hash_record_build,vec3_scaled_accumulate
        //   3  0x004EED57     22       vec3_scaled_accumulate,vfx_particle_alpha_clamp
        //   4  0x004EED90     36       vec3_scaled_accumulate,vfx_particle_alpha_clamp
        //   5  0x004EEDFF     54       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp
        //   6  0x004EEEBD     49       vec3_scaled_accumulate,vfx_hash_record_build
        //   7  0x004EEFD4     45       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //   8  0x004EF062     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //   9  0x004EF12D     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  10  0x004EF21C     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  11  0x004EF3A4     38       vfx_hash_record_build,mat4_identity
        //  12  0x004EF440     37       vfx_hash_record_build,mat4_identity
        //  13  0x004EF50D     37       vfx_hash_record_build,mat4_identity
        //  14  0x004EF61E     37       vfx_hash_record_build,mat4_identity
        //  15  0x004EF771     12       vec3_scaled_accumulate
        //  16  0x004EF7A2     34       vec3_scaled_accumulate
        //  17  0x004EF809     36       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity
        //  18  0x004EF8AB     44       vec3_scaled_accumulate,vfx_hash_record_build
        //  19  0x004EF9A5     29       vec3_scaled_accumulate,vfx_particle_alpha_clamp
        //  20  0x004EF9F3     50       vec3_scaled_accumulate,vfx_particle_alpha_clamp
        //  21  0x004EFA8C     42       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity
        //  22  0x004EFB3E     50       vec3_scaled_accumulate,vfx_hash_record_build
        //  23  0x004EFC6D     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  24  0x004EFD2C     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  25  0x004EFE00     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  26  0x004EFF11     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  27  0x004F007E     37       vfx_hash_record_build,mat4_identity
        //  28  0x004F012D     37       vfx_hash_record_build,mat4_identity
        //  29  0x004F01F1     37       vfx_hash_record_build,mat4_identity
        //  30  0x004F02ED     37       vfx_hash_record_build,mat4_identity
        //  31  0x004F044B     42       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  32  0x004F04E9     54       vfx_hash_record_build,mat4_identity,vec3_scaled_accumulate,fpu_leaf_004BE620
        //  33  0x004F05A6     72       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  34  0x004F06B5     58       vfx_hash_record_build,mat4_identity
        //  35  0x004F0822     61       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp,fpu_leaf_004BE620
        //  36  0x004F08F8     73       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp,fpu_leaf_004BE620
        //  37  0x004F09ED     91       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp,fpu_leaf_004BE620
        //  38  0x004F0B34     68       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity
        //  39  0x004F0CD9     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  40  0x004F0E0B     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  41  0x004F0F56     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  42  0x004F10F9     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  43  0x004F1306     37       vfx_hash_record_build,mat4_identity
        //  44  0x004F1440     37       vfx_hash_record_build,mat4_identity
        //  45  0x004F1598     37       vfx_hash_record_build,mat4_identity
        //  46  0x004F1743     37       vfx_hash_record_build,mat4_identity
        //  47  0x004F194C     46       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  48  0x004F19ED     47       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620,vec3_scaled_accumulate
        //  49  0x004F1ABE     61       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  50  0x004F1BDF     72       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  51  0x004F1D28     60       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620,vfx_particle_alpha_clamp
        //  52  0x004F1DFB     67       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620,vfx_particle_alpha_clamp
        //  53  0x004F1EE9     71       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  54  0x004F2023     87       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  55  0x004F219C     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  56  0x004F22D1     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  57  0x004F2437     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  58  0x004F25BB     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  59  0x004F27AD     37       vfx_hash_record_build,mat4_identity
        //  60  0x004F28EA     37       vfx_hash_record_build,mat4_identity
        //  61  0x004F2A3C     37       vfx_hash_record_build,mat4_identity
        //  62  0x004F2BAB     37       vfx_hash_record_build,mat4_identity
        static const uint32_t kDispatch004EEA60_4F3448[63] = {
            0x004EEBBC, 0x004EEBF9, 0x004EEC72, 0x004EED57, 0x004EED90, 0x004EEDFF, 0x004EEEBD, 0x004EEFD4, 0x004EF062, 0x004EF12D, 0x004EF21C, 0x004EF3A4, 0x004EF440, 0x004EF50D, 0x004EF61E, 0x004EF771, 0x004EF7A2, 0x004EF809, 0x004EF8AB, 0x004EF9A5, 0x004EF9F3, 0x004EFA8C, 0x004EFB3E, 0x004EFC6D, 0x004EFD2C, 0x004EFE00, 0x004EFF11, 0x004F007E, 0x004F012D, 0x004F01F1, 0x004F02ED, 0x004F044B, 0x004F04E9, 0x004F05A6, 0x004F06B5, 0x004F0822, 0x004F08F8, 0x004F09ED, 0x004F0B34, 0x004F0CD9, 0x004F0E0B, 0x004F0F56, 0x004F10F9, 0x004F1306, 0x004F1440, 0x004F1598, 0x004F1743, 0x004F194C, 0x004F19ED, 0x004F1ABE, 0x004F1BDF, 0x004F1D28, 0x004F1DFB, 0x004F1EE9, 0x004F2023, 0x004F219C, 0x004F22D1, 0x004F2437, 0x004F25BB, 0x004F27AD, 0x004F28EA, 0x004F2A3C, 0x004F2BAB
        };
        (void)kDispatch004EEA60_4F3448;  // case bodies are not reconstructed (remainder)
        // ---- second selector: table at 0x004F3544, 5 entries (guard: not reconstructed).
        // idx  target      lift lines  direct calls in the region
        //   0  0x004F30E7      6       -
        //   1  0x004F2DA8     10       -
        //   2  0x004F2F17     12       -
        //   3  0x004F2F77     28       vfx_matrix_batch_kernel__helper_005DAA50
        //   4  0x004F30E7      6       -
        static const uint32_t kDispatch004EEA60_4F3544[5] = {
            0x004F30E7, 0x004F2DA8, 0x004F2F17, 0x004F2F77, 0x004F30E7
        };
        (void)kDispatch004EEA60_4F3544;  // case bodies are not reconstructed (remainder)
        // ---- mode selector: table at 0x004F3558, 6 entries (guard: not reconstructed).
        // idx  target      lift lines  direct calls in the region
        //   0  0x004F310C     12       -
        //   1  0x004F324D     38       vfx_particle_batch_update,angle_delta_wrap
        //   2  0x004F3400      7       -
        //   3  0x004F3400      7       -
        //   4  0x004F3137     35       vfx_particle_seed_update
        //   5  0x004F32A6     64       vfx_particle_batch_update,angle_delta_wrap,vfx_particle_seed_update
        static const uint32_t kDispatch004EEA60_4F3558[6] = {
            0x004F310C, 0x004F324D, 0x004F3400, 0x004F3400, 0x004F3137, 0x004F32A6
        };
        (void)kDispatch004EEA60_4F3558;  // case bodies are not reconstructed (remainder)

        // ---- shared tail 004F3415 ------------------------------------
        slotCursor += 4;                    // add [ebp+0x18],4
        ++index;                       // inc [ebp-0x14]
        ++argIndex;                    // inc [ebp+0x10]
    }

    (void)slotCursor;  // advanced per element; the case bodies consume it
    (void)argIndex;    // advanced per element alongside the return counter

    // ---- 5. epilogue 004F342D -----------------------------------------
    void *out[3] = {nullptr, nullptr, nullptr};
    owner->vtable_00->method_08(out);    // call [edx+8], ECX = owner
    return static_cast<uint32_t>(index); // mov eax,[ebp-0x14]
}
// ---------------------------------------------------------------------------
// 004F6020 vfx_hash_table_register_004F6020   [summarized]
// difficulty very-hard; lifted body 3169 lines; this=ebx; 38 field
// offsets; 29 branches; 1 indirect dispatches.
// direct calls: alias_of_thunk_cipow_008F1C0C_0040F9A0, fn_3_component_vector_arithmetic_00410120, cos_wrapper, sin_wrapper, vec3_normalize, vfx_particle_alpha_clamp, table_insert, vfx_particle_seed_update_b, table_insert_wrapper, vfx_curve_track_update, angle_delta_wrap, vfx_curve_eval, vfx_hash_record_build, vfx_particle_billboard_update_n, vfx_type_update_008991A0, vfx_hash_table_register_008A7170
// guest globals: 4F61B0,4F61B7,4F6219,4F62B5,4F6339,4F63B3,4F64FD,4F659E,4F6672,4F66AB,4F6AB1,4F6E59,4F729F,4F7344,4F734B,4F7463,4F74EB,4F7592,4F789A,4F792F,4F7C68,4F7D26,4F7D60,4F7D70,4F7D80,4F7D94,4F7DA4,99A770,A17688,A176A0,A176D0,A177D8,A178F8,A17908,A17A78,A17AC0,A17D68,A18270,EC2B34
// Lifted body: lift/004F6020.c   facts: notes/facts/004F6020.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004F605C vfx_hash_table_register_004F605C   [summarized]
// difficulty very-hard; lifted body 3143 lines; this=ebx; 38 field
// offsets; 28 branches; 1 indirect dispatches.
// direct calls: alias_of_thunk_cipow_008F1C0C_0040F9A0, fn_3_component_vector_arithmetic_00410120, cos_wrapper, sin_wrapper, vec3_normalize, vfx_particle_alpha_clamp, table_insert, vfx_particle_seed_update_b, table_insert_wrapper, vfx_curve_track_update, angle_delta_wrap, vfx_curve_eval, vfx_hash_record_build, vfx_particle_billboard_update_n, vfx_type_update_008991A0, vfx_hash_table_register_008A7170
// guest globals: 4F61B0,4F61B7,4F6219,4F62B5,4F6339,4F63B3,4F64FD,4F659E,4F6672,4F66AB,4F6AB1,4F6E59,4F729F,4F7344,4F734B,4F7463,4F74EB,4F7592,4F789A,4F792F,4F7C68,4F7D26,4F7D60,4F7D70,4F7D80,4F7D94,4F7DA4,99A770,A17688,A176A0,A176D0,A177D8,A178F8,A17908,A17A78,A17AC0,A17D68,A18270,EC2B34
// Lifted body: lift/004F605C.c   facts: notes/facts/004F605C.md
// ---------------------------------------------------------------------------
// 004F7DC0 - vfx_matrix_batch_kernel_004F7DC0: one element of a vfx matrix batch.
//
// ABI: no C++ this. Six stack arguments (frame 0x119C, ret with no
// cleanup, so the caller owns the stack):
//   [ebp+0x8]  element array start -> EBX
//   [ebp+0xC]  element array end (EBX is compared against it)
//   [ebp+0x10]  dword advanced once per element (role not established)
//   [ebp+0x14]  slot pointer; its pointee is unwrapped at entry and the pointer advances by 4 per element
//   [ebp+0x18]  owner object whose vtable slots +4 / +8 are called at entry / exit
//   [ebp+0x1C]  state object (the selector fields live here)
// EBX walks the element array by 0x134 bytes until it equals [ebp+0xC];
// [ebp+0x14] (the unwrapped slot pointer) advances by 4 and [ebp+0x10] by 1 per
// element. The epilogue returns the element index ([ebp-0x8]).
//
// Structure (all VAs are guest):
//   1. 004F7DC0: stack probe via 008C70A0 for the 0x119C frame, then the
//      argument unpacks and one virtual call owner->[0]->[+4] with the 3-dword
//      local [ebp-0x5C] = { state, state, element }.
//   2. Setup: reads the state fields used by the selectors, unwraps the slot
//      pointer, and loads the x87 constant set (0xA178F8, 1.0, 0.0, 1.0).
//   3. Per element: a gate on element bytes +0x20/+0x21/+0x22 (fraction and
//      remainder bookkeeping) and the selector dispatches below.
//        mode      [ebp-0xC] = ((uint32_t)state->field_264 << 2) | state->field_298
//        element   ((((uint32_t)state->field_178 << 2) | state->field_1EC) << 2 | state->field_104) - 1
//      clamped to 62 and dispatched through the
//      63-entry table at 0x4FC4F8.
//   4. Shared tail 004FC4AF: the slot pointer +4, the index +1, the
//      [ebp+0x10] dword +1, then the loop test at 004F7E2C.
//   5. Epilogue 004FC4DF: owner->[0]->[+8] call, return the index.
//
// Remainder: the case bodies are NOT reconstructed. The dispatch tables below
// are exact (read from the PE); each row gives the case label, its lift span
// and the direct calls it makes. The direct-call inventory of the whole kernel:
//   - vec3_scaled_accumulate(...) x121
//   - vfx_particle_alpha_clamp(...) x42
//   - fpu_leaf_004BE620(...) x32
//   - mat4_identity(...) x128
//   - angle_delta_wrap(...) x11
//   - fpu_sub_f32_004C2070(...) x16
//   - vfx_hash_record_build(...) x112
//   - vfx_particle_batch_update(...) x2
//   - vfx_matrix_batch_kernel_005D4520(...) x2
//   - vfx_particle_seed_update(...) x2
//   - crt_alloca_probe_008C70A0(...) x1
//
// @lift 004F7DC0
// @this none (no C++ this: the objects are stack arguments EBX/EDI/ESI)
// @branches 135
// @indirect 2
// @delegatedGlobals 0x4F7F05 0x4F7F42 0x4F7FBC 0x4F80A7 0x4F80E0 0x4F814F 0x4F820A 0x4F831E 0x4F83AD 0x4F8475 0x4F857F 0x4F86E6 0x4F8766 0x4F8830 0x4F894F 0x4F8A86 0x4F8AB7 0x4F8B1E 0x4F8BD1 0x4F8CDD 0x4F8D2B 0x4F8DA9 0x4F8E85 0x4F8FB1 0x4F906D 0x4F912F 0x4F922E 0x4F93B3 0x4F9445 0x4F9509 0x4F9637 0x4F977A 0x4F9815 0x4F98CB 0x4F99E8 0x4F9B52 0x4F9C25 0x4F9D13 0x4F9E68 0x4FA00A 0x4FA139 0x4FA283 0x4FA401 0x4FA5FC 0x4FA733 0x4FA88C 0x4FAA21 0x4FAC27 0x4FACD7 0x4FADA9 0x4FAEC0 0x4FB04B 0x4FB11E 0x4FB20C 0x4FB35C 0x4FB51C 0x4FB642 0x4FB799 0x4FB91D 0x4FBB30 0x4FBC67 0x4FBDC6 0x4FBF35 0x4FC1B1 0x4FC1DC 0x4FC2F1 0x4FC34E 0x4FC4A9 0x4FC4F8 0x4FC5F4 0xA178F8 (dispatch tables, case labels and mode tables; all auto-named)
uint32_t vfx_matrix_batch_kernel_004F7DC0(uint32_t elem, uint32_t elemEnd, uint32_t argIndex, uint32_t *slot, uint32_t ownerArg, uint32_t stateArg)
{
    // ABI roles are read from the callee: [ebp+8]/[ebp+0xC] bound the element
    // walk, [ebp+0x10] is the element index, [ebp+0x14] is the slot pointer,
    // [ebp+0x18] the owner object, [ebp+0x1C] the state object.
    uint8_t *const iter = reinterpret_cast<uint8_t *>(elem);       // [ebp+8]
    uint8_t *const iterEnd = reinterpret_cast<uint8_t *>(elemEnd); // [ebp+0xC]
    VfxMatrixKernelOwner *const owner = reinterpret_cast<VfxMatrixKernelOwner *>(ownerArg); // [ebp+0x18]
    VfxMatrixKernelState *const state = reinterpret_cast<VfxMatrixKernelState *>(stateArg); // [ebp+0x1C]

    // ---- 1. prologue -------------------------------------------------------
    // 004F7DC0: mov eax,0x119C; call 008C70A0 (__chkstk probe), then
    // the argument unpacks below and one virtual call [edx+4] (ECX = owner).
    void *local[3] = {state, state, iter};      // [ebp-0x5C]
    owner->vtable_00->method_04(local);           // call [edx+4], one stack arg

    // ---- 2. setup ----------------------------------------------------------
    const int32_t mode = ((uint32_t)state->field_264 << 2) | state->field_298;        // [ebp-0xC]
    int32_t index = 0;                  // [ebp-0x8], the returned element count
    uint32_t slotCursor = *slot;         // [ebp+0x14] = [[ebp+0x14]] (a slot address)
    (void)mode;

    // ---- 3. per-element loop ----------------------------------------------
    // The x87 constant set is loaded once before the loop.
    for (uint8_t *elem = iter; elem != iterEnd; elem += 0x134)
    {
        // Element gate (L_...): not reconstructed. It reads element bytes
        // +0x20/+0x21/+0x22 and dwords +0x10/+0x14/+0x18, updates the
        // fraction/remainder fields and the x87 ratio written to +0x18.
        (void)elem;

        // Direct-call inventory of the case bodies (remainder; the exact
        // per-case distribution is in the table rows below):
        //   - vec3_scaled_accumulate(...) x121
        //   - vfx_particle_alpha_clamp(...) x42
        //   - fpu_leaf_004BE620(...) x32
        //   - mat4_identity(...) x128
        //   - angle_delta_wrap(...) x11
        //   - fpu_sub_f32_004C2070(...) x16
        //   - vfx_hash_record_build(...) x112
        //   - vfx_particle_batch_update(...) x2
        //   - vfx_matrix_batch_kernel_005D4520(...) x2
        //   - vfx_particle_seed_update(...) x2
        //   - crt_alloca_probe_008C70A0(...) x1

        // ---- main element selector: table at 0x004FC4F8, 63 entries (guard: element byte +0x21 == 0 (test cl,cl at L_004F7E93)).
        // idx  target      lift lines  direct calls in the region
        //   0  0x004F7F05     10       -
        //   1  0x004F7F42     34       vfx_hash_record_build,mat4_identity,vec3_scaled_accumulate
        //   2  0x004F7FBC     37       vfx_hash_record_build,vec3_scaled_accumulate
        //   3  0x004F80A7     19       vec3_scaled_accumulate
        //   4  0x004F80E0     36       vec3_scaled_accumulate,vfx_particle_alpha_clamp
        //   5  0x004F814F     53       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp
        //   6  0x004F820A     49       vec3_scaled_accumulate,vfx_hash_record_build
        //   7  0x004F831E     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //   8  0x004F83AD     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //   9  0x004F8475     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  10  0x004F857F     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  11  0x004F86E6     38       vfx_hash_record_build,mat4_identity
        //  12  0x004F8766     37       vfx_hash_record_build,mat4_identity
        //  13  0x004F8830     37       vfx_hash_record_build,mat4_identity
        //  14  0x004F894F     37       vfx_hash_record_build,mat4_identity
        //  15  0x004F8A86     12       vec3_scaled_accumulate
        //  16  0x004F8AB7     34       vec3_scaled_accumulate
        //  17  0x004F8B1E     33       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity
        //  18  0x004F8BD1     49       vec3_scaled_accumulate,vfx_hash_record_build
        //  19  0x004F8CDD     29       vec3_scaled_accumulate,vfx_particle_alpha_clamp
        //  20  0x004F8D2B     36       vec3_scaled_accumulate,vfx_particle_alpha_clamp
        //  21  0x004F8DA9     64       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp
        //  22  0x004F8E85     50       vec3_scaled_accumulate,vfx_hash_record_build
        //  23  0x004F8FB1     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  24  0x004F906D     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  25  0x004F912F     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  26  0x004F922E     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  27  0x004F93B3     37       vfx_hash_record_build,mat4_identity
        //  28  0x004F9445     37       vfx_hash_record_build,mat4_identity
        //  29  0x004F9509     37       vfx_hash_record_build,mat4_identity
        //  30  0x004F9637     37       vfx_hash_record_build,mat4_identity
        //  31  0x004F977A     41       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  32  0x004F9815     48       vfx_hash_record_build,mat4_identity,vec3_scaled_accumulate,fpu_leaf_004BE620
        //  33  0x004F98CB     61       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  34  0x004F99E8     58       vfx_hash_record_build,mat4_identity
        //  35  0x004F9B52     60       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp,fpu_leaf_004BE620
        //  36  0x004F9C25     67       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp,fpu_leaf_004BE620
        //  37  0x004F9D13     80       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp,fpu_leaf_004BE620
        //  38  0x004F9E68     68       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity
        //  39  0x004FA00A     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  40  0x004FA139     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  41  0x004FA283     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  42  0x004FA401     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  43  0x004FA5FC     37       vfx_hash_record_build,mat4_identity
        //  44  0x004FA733     37       vfx_hash_record_build,mat4_identity
        //  45  0x004FA88C     37       vfx_hash_record_build,mat4_identity
        //  46  0x004FAA21     37       vfx_hash_record_build,mat4_identity
        //  47  0x004FAC27     37       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  48  0x004FACD7     47       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620,vec3_scaled_accumulate
        //  49  0x004FADA9     61       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  50  0x004FAEC0     77       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  51  0x004FB04B     60       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620,vfx_particle_alpha_clamp
        //  52  0x004FB11E     67       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620,vfx_particle_alpha_clamp
        //  53  0x004FB20C     71       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  54  0x004FB35C     87       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  55  0x004FB51C     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  56  0x004FB642     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  57  0x004FB799     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  58  0x004FB91D     44       vfx_hash_record_build,mat4_identity,fpu_sub_f32_004C2070
        //  59  0x004FBB30     37       vfx_hash_record_build,mat4_identity
        //  60  0x004FBC67     37       vfx_hash_record_build,mat4_identity
        //  61  0x004FBDC6     37       vfx_hash_record_build,mat4_identity
        //  62  0x004FBF35     37       vfx_hash_record_build,mat4_identity
        static const uint32_t kDispatch004F7DC0_4FC4F8[63] = {
            0x004F7F05, 0x004F7F42, 0x004F7FBC, 0x004F80A7, 0x004F80E0, 0x004F814F, 0x004F820A, 0x004F831E, 0x004F83AD, 0x004F8475, 0x004F857F, 0x004F86E6, 0x004F8766, 0x004F8830, 0x004F894F, 0x004F8A86, 0x004F8AB7, 0x004F8B1E, 0x004F8BD1, 0x004F8CDD, 0x004F8D2B, 0x004F8DA9, 0x004F8E85, 0x004F8FB1, 0x004F906D, 0x004F912F, 0x004F922E, 0x004F93B3, 0x004F9445, 0x004F9509, 0x004F9637, 0x004F977A, 0x004F9815, 0x004F98CB, 0x004F99E8, 0x004F9B52, 0x004F9C25, 0x004F9D13, 0x004F9E68, 0x004FA00A, 0x004FA139, 0x004FA283, 0x004FA401, 0x004FA5FC, 0x004FA733, 0x004FA88C, 0x004FAA21, 0x004FAC27, 0x004FACD7, 0x004FADA9, 0x004FAEC0, 0x004FB04B, 0x004FB11E, 0x004FB20C, 0x004FB35C, 0x004FB51C, 0x004FB642, 0x004FB799, 0x004FB91D, 0x004FBB30, 0x004FBC67, 0x004FBDC6, 0x004FBF35
        };
        (void)kDispatch004F7DC0_4FC4F8;  // case bodies are not reconstructed (remainder)
        // ---- mode selector: table at 0x004FC5F4, 6 entries (guard: element byte +0x21 != 0 (L_004FC19E), bound 5 at 004FC1A4).
        // idx  target      lift lines  direct calls in the region
        //   0  0x004FC1B1     11       -
        //   1  0x004FC2F1     39       vfx_particle_batch_update,angle_delta_wrap
        //   2  0x004FC4A9      8       -
        //   3  0x004FC4A9      8       -
        //   4  0x004FC1DC     37       vfx_particle_seed_update
        //   5  0x004FC34E     65       vfx_particle_batch_update,angle_delta_wrap,vfx_particle_seed_update
        static const uint32_t kDispatch004F7DC0_4FC5F4[6] = {
            0x004FC1B1, 0x004FC2F1, 0x004FC4A9, 0x004FC4A9, 0x004FC1DC, 0x004FC34E
        };
        (void)kDispatch004F7DC0_4FC5F4;  // case bodies are not reconstructed (remainder)

        // ---- shared tail 004FC4AF ------------------------------------
        slotCursor += 4;                    // add [ebp+0x14],4
        ++index;                       // inc [ebp-0x8]
        ++argIndex;                    // inc [ebp+0x10]
    }

    (void)slotCursor;  // advanced per element; the case bodies consume it
    (void)argIndex;    // advanced per element alongside the return counter

    // ---- 5. epilogue 004FC4DF -----------------------------------------
    void *out[3] = {nullptr, nullptr, nullptr};
    owner->vtable_00->method_08(out);    // call [edx+8], ECX = owner
    return static_cast<uint32_t>(index); // mov eax,[ebp-0x8]
}
// ---------------------------------------------------------------------------
// 004F7E2C vfx_matrix_batch_kernel_004F7E2C   [summarized]
// difficulty very-hard; lifted body 5614 lines; this=ebx; 25 field
// offsets; 51 branches; 1 indirect dispatches.
// direct calls: vec3_scaled_accumulate, vfx_particle_alpha_clamp, fpu_leaf_004BE620, mat4_identity, angle_delta_wrap, fpu_sub_f32_004C2070, vfx_hash_record_build, vfx_particle_batch_update, vfx_matrix_batch_kernel_005D4520, vfx_particle_seed_update
// guest globals: 4F7F05,4F7F42,4F7FBC,4F80A7,4F80E0,4F814F,4F820A,4F831E,4F83AD,4F8475,4F857F,4F86E6,4F8766,4F8830,4F894F,4F8A86,4F8AB7,4F8B1E,4F8BD1,4F8CDD,4F8D2B,4F8DA9,4F8E85,4F8FB1,4F906D,4F912F,4F922E,4F93B3,4F9445,4F9509,4F9637,4F977A,4F9815,4F98CB,4F99E8,4F9B52,4F9C25,4F9D13,4F9E68,4FA00A,4FA139,4FA283,4FA401,4FA5FC,4FA733,4FA88C,4FAA21,4FAC27,4FACD7,4FADA9,4FAEC0,4FB04B,4FB11E,4FB20C,4FB35C,4FB51C,4FB642,4FB799,4FB91D,4FBB30,4FBC67,4FBDC6,4FBF35,4FC1B1,4FC1DC,4FC2F1,4FC34E,4FC4A9,4FC4F8,4FC5F4,A178F8
// Lifted body: lift/004F7E2C.c   facts: notes/facts/004F7E2C.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004FC610 vfx_hash_table_register_004FC610   [summarized]
// difficulty very-hard; lifted body 4954 lines; this=ebx; 43 field
// offsets; 59 branches; 1 indirect dispatches.
// direct calls: alias_of_thunk_cipow_008F1C0C_0040F9A0, fn_3_component_vector_arithmetic_00410120, cos_wrapper, sin_wrapper, vec3_normalize, vfx_particle_alpha_clamp, table_insert, vfx_particle_seed_update_b, default_transform_init_004BEFC0, vfx_curve_track_update, angle_delta_wrap, vfx_curve_eval, vfx_hash_record_build, vfx_particle_billboard_update_n, vfx_type_update_008991A0, vfx_hash_table_register_008A7170, KEEP_security_check_cookie
// guest globals: 4FC7CA,4FC7DF,4FC82C,4FC871,4FC8EE,4FC968,4FCAB2,4FCB53,4FCC27,4FCC60,4FD06C,4FD411,4FD7FB,4FD89D,4FD8A4,4FD9BC,4FDA44,4FDB6A,4FE12E,4FE1D1,4FE7B2,4FE879,4FEBC2,4FEC8F,4FEFD9,4FF0CA,4FF0FA,4FF1E4,4FF1FC,4FF2D0,4FF314,4FF324,4FF334,4FF348,4FF358,4FF37C,4FF394,99A770,9B3E48,A17688,A176D0,A177D8,A178F8,A17908,A17A78,A17AC0,A17D68,A18270,A57ABC,EC2B34
// Lifted body: lift/004FC610.c   facts: notes/facts/004FC610.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004FC66E vfx_hash_table_register_004FC66E   [summarized]
// difficulty very-hard; lifted body 4920 lines; this=esi; 41 field
// offsets; 58 branches; 1 indirect dispatches.
// direct calls: alias_of_thunk_cipow_008F1C0C_0040F9A0, fn_3_component_vector_arithmetic_00410120, cos_wrapper, sin_wrapper, vec3_normalize, vfx_particle_alpha_clamp, table_insert, vfx_particle_seed_update_b, default_transform_init_004BEFC0, vfx_curve_track_update, angle_delta_wrap, vfx_curve_eval, vfx_hash_record_build, vfx_particle_billboard_update_n, vfx_type_update_008991A0, vfx_hash_table_register_008A7170, KEEP_security_check_cookie
// guest globals: 4FC7CA,4FC7DF,4FC82C,4FC871,4FC8EE,4FC968,4FCAB2,4FCB53,4FCC27,4FCC60,4FD06C,4FD411,4FD7FB,4FD89D,4FD8A4,4FD9BC,4FDA44,4FDB6A,4FE12E,4FE1D1,4FE7B2,4FE879,4FEBC2,4FEC8F,4FEFD9,4FF0CA,4FF0FA,4FF1E4,4FF1FC,4FF2D0,4FF314,4FF324,4FF334,4FF348,4FF358,4FF37C,4FF394,99A770,A17688,A176D0,A177D8,A178F8,A17908,A17A78,A17AC0,A17D68,A18270,EC2B34
// Lifted body: lift/004FC66E.c   facts: notes/facts/004FC66E.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 004FDE76 effect__member_004FDE76   [summarized]
// difficulty hard; lifted body 303 lines; this=ebx; 9 field
// offsets; 5 branches; 0 indirect dispatches.
// direct calls: vfx_particle_billboard_update_n, mid_entry_of_004FC610
// guest globals: A17688,A17A78
// Lifted body: lift/004FDE76.c   facts: notes/facts/004FDE76.md
// ---------------------------------------------------------------------------
// 004FF3B0 - vfx_matrix_batch_kernel_004FF3B0: one element of a vfx matrix batch.
//
// ABI: no C++ this. Six stack arguments (frame 0x1780, ret with no
// cleanup, so the caller owns the stack):
//   [ebp+0x8]  element array start -> EBX
//   [ebp+0xC]  element array end (EBX is compared against it)
//   [ebp+0x10]  dword advanced once per element (role not established)
//   [ebp+0x14]  slot pointer; its pointee is unwrapped at entry and the pointer advances by 4 per element
//   [ebp+0x18]  owner object whose vtable slots +4 / +8 are called at entry / exit
//   [ebp+0x1C]  state object (the selector fields live here)
//   [ebp+0x20]  second object passed to the entry vtable call as EDI
// EBX walks the element array by 0x160 bytes until it equals [ebp+0xC];
// [ebp+0x14] (the unwrapped slot pointer) advances by 4 and [ebp+0x10] by 1 per
// element. The epilogue returns the element index ([ebp-0x1C]).
//
// Structure (all VAs are guest):
//   1. 004FF3B0: stack probe via 008C70A0 for the 0x1780 frame, then the
//      argument unpacks and one virtual call owner->[0]->[+4] with the 3-dword
//      local [ebp-0x9C] = { state, state, element }.
//   2. Setup: reads the state fields used by the selectors, unwraps the slot
//      pointer, and loads the x87 constant set (0xA178F8, 1.0, 0.0, 1.0).
//   3. Per element: a gate on element bytes +0x20/+0x21/+0x22 (fraction and
//      remainder bookkeeping) and the selector dispatches below.
//        mode      [ebp-0x24] = ((uint32_t)state->field_25C << 2) | state->field_2C0
//        element   ((((uint32_t)state->field_174 << 2) | state->field_1E8) << 2 | state->field_100) - 1
//      clamped to 62 and dispatched through the
//      63-entry table at 0x503ACC.
//   4. Shared tail 00503A99: the slot pointer +4, the index +1, the
//      [ebp+0x10] dword +1, then the loop test at 004FF44C.
//   5. Epilogue 00503AB1: owner->[0]->[+8] call, return the index.
//
// Remainder: the case bodies are NOT reconstructed. The dispatch tables below
// are exact (read from the PE); each row gives the case label, its lift span
// and the direct calls it makes. The direct-call inventory of the whole kernel:
//   - vec3_scaled_accumulate(...) x105
//   - vfx_particle_alpha_clamp(...) x41
//   - fpu_leaf_004BE620(...) x32
//   - mat4_identity(...) x128
//   - angle_delta_wrap(...) x20
//   - effect__helper(...) x2
//   - vfx_hash_record_build(...) x112
//   - vfx_particle_batch_update(...) x2
//   - vfx_matrix_batch_kernel_005D4520(...) x4
//   - vfx_particle_seed_update(...) x4
//   - get_chain_005DBA80(...) x1
//   - get_chain_005DBAA0(...) x1
//   - vfx_matrix_batch_kernel__helper_005DBAC0(...) x1
//   - crt_alloca_probe_008C70A0(...) x1
//
// @lift 004FF3B0
// @this none (no C++ this: the objects are stack arguments EBX/EDI/ESI)
// @branches 145
// @indirect 2
// @delegatedGlobals 0x4FF51B 0x4FF558 0x4FF5D1 0x4FF6A2 0x4FF6DB 0x4FF74A 0x4FF808 0x4FF91F 0x4FF985 0x4FFA1E 0x4FFADB 0x4FFC09 0x4FFC84 0x4FFD25 0x4FFE23 0x4FFF64 0x4FFF95 0x4FFFFC 0x5000B2 0x5001C1 0x50020F 0x5002A8 0x500387 0x5004B6 0x500543 0x500600 0x5006F4 0x50082F 0x5008BD 0x500960 0x500A6A 0x500BD6 0x500C74 0x500D31 0x500E3A 0x500FA7 0x50107D 0x501172 0x5012B2 0x501457 0x501557 0x501675 0x5017DF 0x5019A5 0x501ABB 0x501BEF 0x501D6F 0x501F60 0x502001 0x5020D2 0x5021F0 0x50234E 0x502404 0x5024F2 0x50260F 0x502788 0x50288C 0x502980 0x502AD2 0x502C7D 0x502D96 0x502E83 0x502FCE 0x5031A7 0x5032F5 0x503355 0x5034AD 0x5034D3 0x50350A 0x50376D 0x5037E6 0x503A7E 0x503ACC 0x503BC8 0x503BDC 0x9B3E48 0xA178F8 0xEC2AF8 0xEC2AFC 0xEC2B00 0xEC2B04 0xEC2B08 0xEC2B0C (dispatch tables, case labels and mode tables; all auto-named)
uint32_t vfx_matrix_batch_kernel_004FF3B0(uint32_t elem, uint32_t elemEnd, uint32_t argIndex, uint32_t *slot, uint32_t ownerArg, uint32_t stateArg, uint32_t *context)
{
    // ABI roles are read from the callee: [ebp+8]/[ebp+0xC] bound the element
    // walk, [ebp+0x10] is the element index, [ebp+0x14] is the slot pointer,
    // [ebp+0x18] the owner object, [ebp+0x1C] the state object, [ebp+0x20] is the third pointer preserved in EDI.
    uint8_t *const iter = reinterpret_cast<uint8_t *>(elem);       // [ebp+8]
    uint8_t *const iterEnd = reinterpret_cast<uint8_t *>(elemEnd); // [ebp+0xC]
    VfxMatrixKernelOwner *const owner = reinterpret_cast<VfxMatrixKernelOwner *>(ownerArg); // [ebp+0x18]
    VfxMatrixKernelState *const state = reinterpret_cast<VfxMatrixKernelState *>(stateArg); // [ebp+0x1C]
    (void)context;  // [ebp+0x20], only pushed to the entry vtable local
    // ---- 1. prologue -------------------------------------------------------
    // 004FF3B0: mov eax,0x1780; call 008C70A0 (__chkstk probe), then
    // the argument unpacks below and one virtual call [edx+4] (ECX = owner).
    void *local[3] = {state, state, iter};      // [ebp-0x9C]
    owner->vtable_00->method_04(local);           // call [edx+4], one stack arg

    // ---- 2. setup ----------------------------------------------------------
    const int32_t mode = ((uint32_t)state->field_25C << 2) | state->field_2C0;        // [ebp-0x24]
    int32_t index = 0;                  // [ebp-0x1C], the returned element count
    uint32_t slotCursor = *slot;         // [ebp+0x18] = [[ebp+0x18]] (a slot address)
    (void)mode;

    // ---- 3. per-element loop ----------------------------------------------
    // The x87 constant set is loaded once before the loop.
    for (uint8_t *elem = iter; elem != iterEnd; elem += 0x160)
    {
        // Element gate (L_...): not reconstructed. It reads element bytes
        // +0x20/+0x21/+0x22 and dwords +0x10/+0x14/+0x18, updates the
        // fraction/remainder fields and the x87 ratio written to +0x18.
        (void)elem;

        // Direct-call inventory of the case bodies (remainder; the exact
        // per-case distribution is in the table rows below):
        //   - vec3_scaled_accumulate(...) x105
        //   - vfx_particle_alpha_clamp(...) x41
        //   - fpu_leaf_004BE620(...) x32
        //   - mat4_identity(...) x128
        //   - angle_delta_wrap(...) x20
        //   - effect__helper(...) x2
        //   - vfx_hash_record_build(...) x112
        //   - vfx_particle_batch_update(...) x2
        //   - vfx_matrix_batch_kernel_005D4520(...) x4
        //   - vfx_particle_seed_update(...) x4
        //   - get_chain_005DBA80(...) x1
        //   - get_chain_005DBAA0(...) x1
        //   - vfx_matrix_batch_kernel__helper_005DBAC0(...) x1
        //   - crt_alloca_probe_008C70A0(...) x1

        // ---- main element selector: table at 0x00503ACC, 63 entries (guard: [ebp+0xB] == 0 at 004FF4E8).
        // idx  target      lift lines  direct calls in the region
        //   0  0x004FF51B     20       vec3_scaled_accumulate
        //   1  0x004FF558     25       vfx_hash_record_build,mat4_identity
        //   2  0x004FF5D1     33       vfx_hash_record_build
        //   3  0x004FF6A2     22       vec3_scaled_accumulate,vfx_particle_alpha_clamp
        //   4  0x004FF6DB     36       vec3_scaled_accumulate,vfx_particle_alpha_clamp
        //   5  0x004FF74A     54       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp
        //   6  0x004FF808     49       vec3_scaled_accumulate,vfx_hash_record_build
        //   7  0x004FF91F     30       vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp
        //   8  0x004FF985     43       vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp,vec3_scaled_accumulate
        //   9  0x004FFA1E     52       vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp
        //  10  0x004FFADB     62       vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp
        //  11  0x004FFC09     33       vfx_hash_record_build,mat4_identity
        //  12  0x004FFC84     46       vfx_hash_record_build,mat4_identity,vec3_scaled_accumulate,vfx_particle_alpha_clamp
        //  13  0x004FFD25     59       vfx_hash_record_build,mat4_identity,vec3_scaled_accumulate,vfx_particle_alpha_clamp
        //  14  0x004FFE23     63       vfx_hash_record_build,mat4_identity
        //  15  0x004FFF64     12       vec3_scaled_accumulate
        //  16  0x004FFF95     34       vec3_scaled_accumulate
        //  17  0x004FFFFC     52       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity
        //  18  0x005000B2     49       vec3_scaled_accumulate,vfx_hash_record_build
        //  19  0x005001C1     29       vec3_scaled_accumulate,vfx_particle_alpha_clamp
        //  20  0x0050020F     50       vec3_scaled_accumulate,vfx_particle_alpha_clamp
        //  21  0x005002A8     65       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp
        //  22  0x00500387     50       vec3_scaled_accumulate,vfx_hash_record_build
        //  23  0x005004B6     43       vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp,vec3_scaled_accumulate
        //  24  0x00500543     41       vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp,vec3_scaled_accumulate
        //  25  0x00500600     67       vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp,vec3_scaled_accumulate
        //  26  0x005006F4     72       vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp,vec3_scaled_accumulate
        //  27  0x0050082F     33       vfx_hash_record_build,mat4_identity,vec3_scaled_accumulate
        //  28  0x005008BD     48       vfx_hash_record_build,mat4_identity,vec3_scaled_accumulate,vfx_particle_alpha_clamp
        //  29  0x00500960     54       vfx_hash_record_build,mat4_identity,vec3_scaled_accumulate
        //  30  0x00500A6A     70       vfx_hash_record_build,mat4_identity,vec3_scaled_accumulate
        //  31  0x00500BD6     42       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  32  0x00500C74     54       vfx_hash_record_build,mat4_identity,vec3_scaled_accumulate,fpu_leaf_004BE620
        //  33  0x00500D31     71       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  34  0x00500E3A     58       vfx_hash_record_build,mat4_identity
        //  35  0x00500FA7     61       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp,fpu_leaf_004BE620
        //  36  0x0050107D     73       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp,fpu_leaf_004BE620
        //  37  0x00501172     89       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp,fpu_leaf_004BE620
        //  38  0x005012B2     68       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity
        //  39  0x00501457     68       vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp,fpu_leaf_004BE620
        //  40  0x00501557     79       vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp,vec3_scaled_accumulate,fpu_leaf_004BE620
        //  41  0x00501675     96       vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp,fpu_leaf_004BE620
        //  42  0x005017DF     84       vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp
        //  43  0x005019A5     75       vfx_hash_record_build,mat4_identity,vec3_scaled_accumulate,vfx_particle_alpha_clamp,fpu_leaf_004BE620
        //  44  0x00501ABB     86       vfx_hash_record_build,mat4_identity,vec3_scaled_accumulate,vfx_particle_alpha_clamp,fpu_leaf_004BE620
        //  45  0x00501BEF    103       vfx_hash_record_build,mat4_identity,vec3_scaled_accumulate,vfx_particle_alpha_clamp,fpu_leaf_004BE620
        //  46  0x00501D6F     87       vfx_hash_record_build,mat4_identity
        //  47  0x00501F60     46       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  48  0x00502001     37       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  49  0x005020D2     61       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  50  0x005021F0     77       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  51  0x0050234E     51       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  52  0x00502404     47       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  53  0x005024F2     75       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  54  0x0050260F     87       vec3_scaled_accumulate,vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  55  0x00502788     73       vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp,fpu_leaf_004BE620
        //  56  0x0050288C     64       vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp,fpu_leaf_004BE620
        //  57  0x00502980     88       vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp,fpu_leaf_004BE620
        //  58  0x00502AD2     98       vfx_hash_record_build,mat4_identity,vfx_particle_alpha_clamp,fpu_leaf_004BE620
        //  59  0x00502C7D     79       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620,vec3_scaled_accumulate,vfx_particle_alpha_clamp
        //  60  0x00502D96     62       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  61  0x00502E83     86       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        //  62  0x00502FCE     96       vfx_hash_record_build,mat4_identity,fpu_leaf_004BE620
        static const uint32_t kDispatch004FF3B0_503ACC[63] = {
            0x004FF51B, 0x004FF558, 0x004FF5D1, 0x004FF6A2, 0x004FF6DB, 0x004FF74A, 0x004FF808, 0x004FF91F, 0x004FF985, 0x004FFA1E, 0x004FFADB, 0x004FFC09, 0x004FFC84, 0x004FFD25, 0x004FFE23, 0x004FFF64, 0x004FFF95, 0x004FFFFC, 0x005000B2, 0x005001C1, 0x0050020F, 0x005002A8, 0x00500387, 0x005004B6, 0x00500543, 0x00500600, 0x005006F4, 0x0050082F, 0x005008BD, 0x00500960, 0x00500A6A, 0x00500BD6, 0x00500C74, 0x00500D31, 0x00500E3A, 0x00500FA7, 0x0050107D, 0x00501172, 0x005012B2, 0x00501457, 0x00501557, 0x00501675, 0x005017DF, 0x005019A5, 0x00501ABB, 0x00501BEF, 0x00501D6F, 0x00501F60, 0x00502001, 0x005020D2, 0x005021F0, 0x0050234E, 0x00502404, 0x005024F2, 0x0050260F, 0x00502788, 0x0050288C, 0x00502980, 0x00502AD2, 0x00502C7D, 0x00502D96, 0x00502E83, 0x00502FCE
        };
        (void)kDispatch004FF3B0_503ACC;  // case bodies are not reconstructed (remainder)
        // ---- second selector: table at 0x00503BC8, 5 entries (guard: not reconstructed).
        // idx  target      lift lines  direct calls in the region
        //   0  0x005034AD      6       -
        //   1  0x005031A7     14       -
        //   2  0x005032F5     12       -
        //   3  0x00503355     32       vfx_matrix_batch_kernel__helper_005DBAC0
        //   4  0x005034AD      6       -
        static const uint32_t kDispatch004FF3B0_503BC8[5] = {
            0x005034AD, 0x005031A7, 0x005032F5, 0x00503355, 0x005034AD
        };
        (void)kDispatch004FF3B0_503BC8;  // case bodies are not reconstructed (remainder)
        // ---- mode selector: table at 0x00503BDC, 6 entries (guard: [ebp-0x24] mode value, bound 5 at 005034C3).
        // idx  target      lift lines  direct calls in the region
        //   0  0x005034D3     22       angle_delta_wrap
        //   1  0x0050376D     49       vfx_particle_batch_update,angle_delta_wrap
        //   2  0x00503A7E      7       -
        //   3  0x00503A7E      7       -
        //   4  0x0050350A     36       vfx_particle_seed_update
        //   5  0x005037E6     65       vfx_particle_batch_update,angle_delta_wrap,vfx_particle_seed_update
        static const uint32_t kDispatch004FF3B0_503BDC[6] = {
            0x005034D3, 0x0050376D, 0x00503A7E, 0x00503A7E, 0x0050350A, 0x005037E6
        };
        (void)kDispatch004FF3B0_503BDC;  // case bodies are not reconstructed (remainder)

        // ---- shared tail 00503A99 ------------------------------------
        slotCursor += 4;                    // add [ebp+0x18],4
        ++index;                       // inc [ebp-0x1C]
        ++argIndex;                    // inc [ebp+0x10]
    }

    (void)slotCursor;  // advanced per element; the case bodies consume it
    (void)argIndex;    // advanced per element alongside the return counter

    // ---- 5. epilogue 00503AB1 -----------------------------------------
    void *out[3] = {nullptr, nullptr, nullptr};
    owner->vtable_00->method_08(out);    // call [edx+8], ECX = owner
    return static_cast<uint32_t>(index); // mov eax,[ebp-0x1C]
}
// ---------------------------------------------------------------------------
// 00503C10 vfx_hash_table_register_00503C10   [summarized]
// difficulty very-hard; lifted body 2733 lines; this=esi; 34 field
// offsets; 23 branches; 1 indirect dispatches.
// direct calls: alias_of_thunk_cipow_008F1C0C_0040F9A0, fn_3_component_vector_arithmetic_00410120, cos_wrapper, sin_wrapper, vec3_normalize, vfx_particle_alpha_clamp, table_insert, vfx_particle_seed_update_b, table_insert_wrapper, vfx_curve_track_update, angle_delta_wrap, vfx_curve_eval, vfx_hash_record_build, vfx_particle_billboard_update_n, vfx_type_update_008991A0, vfx_hash_table_register_008A7170
// guest globals: 503D9D,503DCC,503E3B,503ED6,503F5A,503FBA,5040B8,504137,5041ED,504228,504651,5049E6,504DC5,504E71,504EBB,504FCA,505039,50547C,50548C,50549C,5054B0,99A770,A17688,A176A0,A176D0,A177D8,A178F8,A17908,A17A78,A17AC0,A17D68,A18270,EC2B34
// Lifted body: lift/00503C10.c   facts: notes/facts/00503C10.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005054C0 vfx_matrix_batch_kernel_005054C0   [summarized]
// difficulty very-hard; lifted body 4918 lines; this=ebx; 20 field
// offsets; 50 branches; 0 indirect dispatches.
// direct calls: vec3_scaled_accumulate, vfx_particle_alpha_clamp, fpu_leaf_004BE620, mat4_identity, angle_delta_wrap, fpu_sub_f32_004C2070, vfx_hash_record_build, vfx_particle_batch_update, vfx_matrix_batch_kernel_005D4520, vfx_particle_seed_update
// guest globals: 505501,505535,505597,505661,505694,5056DF,50577E,505859,5058D6,50597A,505A5E,505BA4,505C12,505CBE,505D7B,505E19,505E44,505E7C,505EFB,505FCE,506025,506089,50613B,506246,5062F3,5063AA,50644F,50654B,5065EB,5066B0,5067BB,506915,50698F,506A27,506AF6,506C12,506CC3,506D96,506E6C,506FA1,507073,507160,507278,507419,5074F3,5075E8,50773F,5078C7,507953,507A00,507AC9,507BBC,507C50,507D1C,507DFF,507F0C,508008,508104,50824F,5083AF,5084C8,508603,5086DF,50898C
// Lifted body: lift/005054C0.c   facts: notes/facts/005054C0.md
// ---------------------------------------------------------------------------
// 00508A90 - vfx_hash_table_register_00508A90: one registration step of the
// vfx hash table.
//
// ABI (from the lift): no C++ this. Three stack arguments, ret (caller owns
// the stack):
//   [ebp+0x08]  table object -> EDI: byte at +0xC, dwords at +0x40/+0x44 and
//               +0x48/+0x4C, byte at +0x50
//   [ebp+0x0C]  hash state -> EBX: four dwords at +0x0..+0xC, byte at +0x10
//   [ebp+0x10]  output record -> ESI: byte at +0x10, byte at +0x12, dwords at
//               +0x0/+0x4
// The frame is 0x7C bytes ([ebp-0x10] caches a key sum; [ebp+0xC] is reused
// as a local by the compiler after the state argument was copied to EBX).
//
// Structure (all VAs guest):
//   1. 00508A90-46: prologue reconstructed below - the output header is
//      filled from the table, then for each of the two key pairs
//      {+0x48,+0x4C} and {+0x40,+0x44} the state is mixed (shift-xor hash)
//      and a 32-bit division derives the bucket index.
//   2. The body (lines 47-2733, 107 label regions) is remainder. It probes
//      the table and dispatches through the four exact PE tables below.
//   3. 0050A2F3-F9: epilogue - pop edi/esi/ebx, ret.
//
// The table/state field-offset facts are read from the lift, not named
// members: the same EBX/EDI registers hold different objects across the body,
// so no single @this is claimed.
//
// @lift 00508A90
// @this none (no C++ this: table in EDI, state in EBX, output in ESI - all stack arguments)
// @branches 112
// @indirect 1
// @delegatedGlobals 0x508C1D 0x508C4C 0x508CBB 0x508D56 0x508DDA 0x508E3A 0x508F38 0x508FB7 0x50906D 0x5090A8 0x5094D1 0x509866 0x509C45 0x509CF1 0x509D3B 0x509E4A 0x509EB9 0x50A2FC 0x50A30C 0x50A31C 0x50A330 0x99A770 0xA17688 0xA176A0 0xA176D0 0xA177D8 0xA178F8 0xA17908 0xA17A78 0xA17AC0 0xA17D68 0xA18270 0xEC2B34 (dispatch tables, case labels, constants and globals; all auto-named)
uint32_t vfx_hash_table_register_00508A90(HashTable *table, HashState *state, OutRecord *out)
{
    // ---- 1. prologue (00508A90-00508B26), reconstructed ----------------
    // 00508A90-A0: push ebp/ebx/esi/edi, frame 0x7C; table = [ebp+8],
    // state = [ebp+0xC], out = [ebp+0x10].
    out->byte_12 = table->byte_50;                              // 00508AA2-5
    out->byte_10 = table->byte_C & 1;                           // 00508AA8-AE

    uint32_t keySum = table->field_48 + table->field_4C;        // 00508AB1-B7, cached [ebp-0x10]
    uint32_t keyDelta = table->field_48 - table->field_4C;      // 00508AB4-BA, reused [ebp+0xC]

    if (state->byte_10 != 0)                                    // 00508ABC-C6
    {
        // Shift-xor mix of the four state words (00508AC8-F6). The same
        // sequence is repeated for the second key pair at 00508B28-6D.
        uint32_t a = state->field_0;                            // 00508AC8
        uint32_t b = state->field_4;                            // 00508AD4
        uint32_t c = state->field_8;                            // 00508ACA
        uint32_t d = state->field_C;                            // 00508ADC
        uint32_t mixed = (a << 11) ^ a;                         // 00508ACF-D2
        state->field_4 = c;                                    // 00508AD7
        state->field_0 = b;                                    // 00508ADA
        mixed = (((d >> 11) ^ mixed) >> 8) ^ d ^ mixed;         // 00508AE1-EB
        state->field_8 = d;                                    // 00508AED
        state->field_C = mixed;                                // 00508AF3
        keyDelta = keySum - table->field_48;                   // 00508AF0: reloaded [ebp+0xC]
    }

    // 00508AF9-B26: bucket = (keySum == keyDelta) ? keySum
    //   : (state->field_C % (keySum - keyDelta)) + keyDelta, clamped at 0,
    //   shifted into the high half of out->field_0; out->field_4 cleared.
    uint32_t bucket;
    if (keySum == keyDelta) {                                  // 00508AF9-FF
        bucket = keySum;
    } else {
        const uint32_t divisor = keySum - keyDelta;            // 00508B01
        bucket = state->field_C % divisor + keyDelta;          // 00508B03-0A: div
    }
    out->field_4 = 0;                                           // 00508B19
    out->field_0 = (bucket & -(bucket <= 0x7FFFFFFFu ? 1u : 0u)) << 16; // 00508B0D-26: max(bucket,0)

    // ---- 2. remainder -------------------------------------------------
    // The body from 00508B28 (the second key pair mix, then the probes and
    // the four dispatches) is not reconstructed.
// Remainder: the case bodies are NOT reconstructed. The dispatch tables below
// are exact (read from the PE); each row gives the case label, its lift span
// and the direct calls it makes. The direct-call inventory of the whole body
// (16 targets, 44 sites):
//   - alias_of_thunk_cipow_008F1C0C_0040F9A0(...) x1
//   - fn_3_component_vector_arithmetic_00410120(...) x1
//   - cos_wrapper(...) x2
//   - sin_wrapper(...) x2
//   - vec3_normalize(...) x3
//   - vfx_particle_alpha_clamp(...) x3
//   - table_insert(...) x12
//   - vfx_particle_seed_update_b(...) x1
//   - table_insert_wrapper(...) x5
//   - vfx_curve_track_update(...) x1
//   - angle_delta_wrap(...) x1
//   - vfx_curve_eval(...) x1
//   - vfx_hash_record_build(...) x6
//   - vfx_particle_billboard_update_n(...) x1
//   - vfx_type_update_008991A0(...) x3
//   - vfx_hash_table_register_008A7170(...) x1
//

    HashRecord probe = {};
    (void)probe;

    // selector at 00508C16 (index r_eax): table at 0x0050A2FC, 4 entries (bound 3).
    // idx  target      lift lines  direct calls in the region
    //   0  0x00508C1D     17       004BE930x1,004BE560x1
    //   1  0x00508C4C     35       004BE930x3,004BE560x1
    //   2  0x00508CBB     54       004DC2B0x1
    //   3  0x00508D56     34       004DC2B0x1,004BE930x1
    static const uint32_t kDispatch00508A90_0050A2FC[4] = {
        0x00508C1D, 0x00508C4C, 0x00508CBB, 0x00508D56
    };
    (void)kDispatch00508A90_0050A2FC;  // case bodies are not reconstructed (remainder)

    // selector at 00508DD3 (index r_eax): table at 0x0050A30C, 4 entries (bound 3).
    // idx  target      lift lines  direct calls in the region
    //   0  0x00508DDA     39       004BE650x1
    //   1  0x00508E3A     93       004BE650x3
    //   2  0x00508F38     49       004DC2B0x1
    //   3  0x00508FB7     57       004DC2B0x1,004BE650x1
    static const uint32_t kDispatch00508A90_0050A30C[4] = {
        0x00508DDA, 0x00508E3A, 0x00508F38, 0x00508FB7
    };
    (void)kDispatch00508A90_0050A30C;  // case bodies are not reconstructed (remainder)

    // selector at 00509066 (index r_eax): table at 0x0050A31C, 5 entries (bound 4).
    // idx  target      lift lines  direct calls in the region
    //   0  0x0050906D     17       -
    //   1  0x00509866     31       -
    //   2  0x005090A8     38       -
    //   3  0x005094D1     28       -
    //   4  0x00509C45     18       -
    static const uint32_t kDispatch00508A90_0050A31C[5] = {
        0x0050906D, 0x00509866, 0x005090A8, 0x005094D1, 0x00509C45
    };
    (void)kDispatch00508A90_0050A31C;  // case bodies are not reconstructed (remainder)

    // selector at 00509CEA (index r_eax): table at 0x0050A330, 4 entries (bound 3).
    // idx  target      lift lines  direct calls in the region
    //   0  0x00509CF1     23       004BE650x1
    //   1  0x00509D3B     57       004BE650x3
    //   2  0x00509E4A     33       004DC2B0x1
    //   3  0x00509EB9     41       004DC2B0x1,004BE650x1
    static const uint32_t kDispatch00508A90_0050A330[4] = {
        0x00509CF1, 0x00509D3B, 0x00509E4A, 0x00509EB9
    };
    (void)kDispatch00508A90_0050A330;  // case bodies are not reconstructed (remainder)

    return 0;  // 0050A2F3-F9: epilogue (pop edi/esi/ebx, ret); the body is remainder
}
// ---------------------------------------------------------------------------
// 00508A93 vfx_hash_table_register_00508A93   [summarized]
// difficulty very-hard; lifted body 2731 lines; this=esi; 34 field
// offsets; 23 branches; 1 indirect dispatches.
// direct calls: alias_of_thunk_cipow_008F1C0C_0040F9A0, fn_3_component_vector_arithmetic_00410120, cos_wrapper, sin_wrapper, vec3_normalize, vfx_particle_alpha_clamp, table_insert, vfx_particle_seed_update_b, table_insert_wrapper, vfx_curve_track_update, angle_delta_wrap, vfx_curve_eval, vfx_hash_record_build, vfx_particle_billboard_update_n, vfx_type_update_008991A0, vfx_hash_table_register_008A7170
// guest globals: 508C1D,508C4C,508CBB,508D56,508DDA,508E3A,508F38,508FB7,50906D,5090A8,5094D1,509866,509C45,509CF1,509D3B,509E4A,509EB9,50A2FC,50A30C,50A31C,50A330,99A770,A17688,A176A0,A176D0,A177D8,A178F8,A17908,A17A78,A17AC0,A17D68,A18270,EC2B34
// Lifted body: lift/00508A93.c   facts: notes/facts/00508A93.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00508A97 vfx_hash_table_register_00508A97   [summarized]
// difficulty very-hard; lifted body 2729 lines; this=esi; 34 field
// offsets; 23 branches; 1 indirect dispatches.
// direct calls: alias_of_thunk_cipow_008F1C0C_0040F9A0, fn_3_component_vector_arithmetic_00410120, cos_wrapper, sin_wrapper, vec3_normalize, vfx_particle_alpha_clamp, table_insert, vfx_particle_seed_update_b, table_insert_wrapper, vfx_curve_track_update, angle_delta_wrap, vfx_curve_eval, vfx_hash_record_build, vfx_particle_billboard_update_n, vfx_type_update_008991A0, vfx_hash_table_register_008A7170
// guest globals: 508C1D,508C4C,508CBB,508D56,508DDA,508E3A,508F38,508FB7,50906D,5090A8,5094D1,509866,509C45,509CF1,509D3B,509E4A,509EB9,50A2FC,50A30C,50A31C,50A330,99A770,A17688,A176A0,A176D0,A177D8,A178F8,A17908,A17A78,A17AC0,A17D68,A18270,EC2B34
// Lifted body: lift/00508A97.c   facts: notes/facts/00508A97.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00508A9B vfx_hash_table_register_00508A9B   [summarized]
// difficulty very-hard; lifted body 2727 lines; this=esi; 34 field
// offsets; 23 branches; 1 indirect dispatches.
// direct calls: alias_of_thunk_cipow_008F1C0C_0040F9A0, fn_3_component_vector_arithmetic_00410120, cos_wrapper, sin_wrapper, vec3_normalize, vfx_particle_alpha_clamp, table_insert, vfx_particle_seed_update_b, table_insert_wrapper, vfx_curve_track_update, angle_delta_wrap, vfx_curve_eval, vfx_hash_record_build, vfx_particle_billboard_update_n, vfx_type_update_008991A0, vfx_hash_table_register_008A7170
// guest globals: 508C1D,508C4C,508CBB,508D56,508DDA,508E3A,508F38,508FB7,50906D,5090A8,5094D1,509866,509C45,509CF1,509D3B,509E4A,509EB9,50A2FC,50A30C,50A31C,50A330,99A770,A17688,A176A0,A176D0,A177D8,A178F8,A17908,A17A78,A17AC0,A17D68,A18270,EC2B34
// Lifted body: lift/00508A9B.c   facts: notes/facts/00508A9B.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 0050A340 vfx_matrix_batch_kernel_0050A340   [summarized]
// difficulty very-hard; lifted body 4918 lines; this=ebx; 20 field
// offsets; 50 branches; 0 indirect dispatches.
// direct calls: vec3_scaled_accumulate, vfx_particle_alpha_clamp, fpu_leaf_004BE620, mat4_identity, angle_delta_wrap, fpu_sub_f32_004C2070, vfx_hash_record_build, vfx_particle_batch_update, vfx_matrix_batch_kernel_005D4520, vfx_particle_seed_update
// guest globals: 50A381,50A3B5,50A417,50A4E1,50A514,50A55F,50A5FE,50A6D9,50A756,50A7FA,50A8DE,50AA24,50AA92,50AB3E,50ABFB,50AC99,50ACC4,50ACFC,50AD7B,50AE4E,50AEA5,50AF09,50AFBB,50B0C6,50B173,50B22A,50B2CF,50B3CB,50B46B,50B530,50B63B,50B795,50B80F,50B8A7,50B976,50BA92,50BB43,50BC16,50BCEC,50BE21,50BEF3,50BFE0,50C0F8,50C299,50C373,50C468,50C5BF,50C747,50C7D3,50C880,50C949,50CA3C,50CAD0,50CB9C,50CC7F,50CD8C,50CE88,50CF84,50D0CF,50D22F,50D348,50D483,50D55F,50D80C
// Lifted body: lift/0050A340.c   facts: notes/facts/0050A340.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 0050D910 vfx_hash_table_register_0050D910   [summarized]
// difficulty very-hard; lifted body 2733 lines; this=esi; 34 field
// offsets; 23 branches; 1 indirect dispatches.
// direct calls: alias_of_thunk_cipow_008F1C0C_0040F9A0, fn_3_component_vector_arithmetic_00410120, cos_wrapper, sin_wrapper, vec3_normalize, vfx_particle_alpha_clamp, table_insert, vfx_particle_seed_update_b, table_insert_wrapper, vfx_curve_track_update, angle_delta_wrap, vfx_curve_eval, vfx_hash_record_build, vfx_particle_billboard_update_n, vfx_type_update_008991A0, vfx_hash_table_register_008A7170
// guest globals: 50DA9D,50DACC,50DB3B,50DBD6,50DC5A,50DCBA,50DDB8,50DE37,50DEED,50DF28,50E351,50E6E6,50EAC5,50EB71,50EBBB,50ECCA,50ED39,50F17C,50F18C,50F19C,50F1B0,99A770,A17688,A176A0,A176D0,A177D8,A178F8,A17908,A17A78,A17AC0,A17D68,A18270,EC2B34
// Lifted body: lift/0050D910.c   facts: notes/facts/0050D910.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 0050F1C0 vfx_matrix_batch_kernel_0050F1C0   [summarized]
// difficulty very-hard; lifted body 4918 lines; this=ebx; 20 field
// offsets; 50 branches; 0 indirect dispatches.
// direct calls: vec3_scaled_accumulate, vfx_particle_alpha_clamp, fpu_leaf_004BE620, mat4_identity, angle_delta_wrap, fpu_sub_f32_004C2070, vfx_hash_record_build, vfx_particle_batch_update, vfx_matrix_batch_kernel_005D4520, vfx_particle_seed_update
// guest globals: 50F201,50F235,50F297,50F361,50F394,50F3DF,50F47E,50F559,50F5D6,50F67A,50F75E,50F8A4,50F912,50F9BE,50FA7B,50FB19,50FB44,50FB7C,50FBFB,50FCCE,50FD25,50FD89,50FE3B,50FF46,50FFF3,5100AA,51014F,51024B,5102EB,5103B0,5104BB,510615,51068F,510727,5107F6,510912,5109C3,510A96,510B6C,510CA1,510D73,510E60,510F78,511119,5111F3,5112E8,51143F,5115C7,511653,511700,5117C9,5118BC,511950,511A1C,511AFF,511C0C,511D08,511E04,511F4F,5120AF,5121C8,512303,5123DF,51268C
// Lifted body: lift/0050F1C0.c   facts: notes/facts/0050F1C0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00523AC0 vfx_type_update_kernel_00523AC0   [summarized]
// difficulty very-hard; lifted body 18433 lines; this=eax; 20 field
// offsets; 94 branches; 25 indirect dispatches.
// direct calls: vec3_add, fpu_leaf_004BEA30, float_to_uint8, fpu_leaf_00898D00, vfx_type_update_00898F90, vfx_type_update_00899040, vfx_type_update_008990F0, vfx_type_update_008991A0, vfx_mode_dispatch, vfx_type_update_008992E0, fpu_leaf_008996F0, vec3_read_float_triplet, KEEP_security_check_cookie
// guest globals: 523B34,523B41,523B4E,523B5B,523B68,534DF8,5D6940,5D6A00,5D6B80,5D6C30,5D6E90,9B3E48,A176C8,A57ABC
// Lifted body: lift/00523AC0.c   facts: notes/facts/00523AC0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005256A0 vfx_type_update_kernel_005256A0   [summarized]
// difficulty hard; lifted body 1106 lines; this=eax; 19 field
// offsets; 5 branches; 2 indirect dispatches.
// direct calls: vec3_add, fpu_leaf_004BEA30, float_to_uint8, fpu_leaf_00898D00, fpu_leaf_008996F0, vec3_read_float_triplet, KEEP_security_check_cookie
// guest globals: A176C8
// Lifted body: lift/005256A0.c   facts: notes/facts/005256A0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00525F72 mid_entry_of_00523AC0   [summarized]
// difficulty hard; lifted body 588 lines; this=esi; 4 field
// offsets; 4 branches; 2 indirect dispatches.
// direct calls: vfx_type_update_kernel_005256A0, float_to_uint8, KEEP_security_check_cookie
// guest globals: A176C8
// Lifted body: lift/00525F72.c   facts: notes/facts/00525F72.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00534E10 vfx_type_update_kernel_00534E10   [summarized]
// difficulty very-hard; lifted body 19230 lines; this=esi; 22 field
// offsets; 82 branches; 25 indirect dispatches.
// direct calls: fpu_leaf_004BE260, vec3_add, fpu_leaf_004BEA30, float_to_uint8, fpu_leaf_00898D00, vfx_type_update_008990F0, vfx_type_update_008991A0, vfx_type_update_008992E0, fpu_leaf_008996F0, vfx_type_update_008998C0, vfx_frame_from_two_vectors, KEEP_security_check_cookie
// guest globals: 534E8E,534E9B,534EA8,534EB5,534EC2,546864,5D6940,5D6A00,5D6B80,5D6C30,5D6E90,9B3E48,A176C8,A57ABC
// Lifted body: lift/00534E10.c   facts: notes/facts/00534E10.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00546880 vfx_type_update_kernel_00546880   [summarized]
// difficulty very-hard; lifted body 28831 lines; this=eax; 23 field
// offsets; 119 branches; 25 indirect dispatches.
// direct calls: fn_3_component_vector_arithmetic_00410120, vec3_normalize, fpu_leaf_004BE2F0, vec3_add, fpu_leaf_004BE430, fpu_leaf_004BE4B0, fpu_leaf_004BE4E0, fpu_leaf_004BE530, fpu_leaf_004BEA30, float_to_uint8, fpu_leaf_00898D00, vfx_type_update_00898F90, vfx_type_update_00899040, vfx_type_update_008990F0, vfx_type_update_008991A0, vfx_mode_dispatch, vfx_type_update_008992E0, fpu_leaf_008996F0, vec3_read_float_triplet, KEEP_security_check_cookie
// guest globals: 5468EE,5468FB,546908,546915,546922,5635F0,5D6940,5D6A00,5D6B80,5D6C30,5D6E90,98BCBC,9B3E48,A176C8,A177D8,A57ABC
// Lifted body: lift/00546880.c   facts: notes/facts/00546880.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00563620 vfx_type_update_kernel_00563620   [summarized]
// difficulty very-hard; lifted body 19112 lines; this=edi; 28 field
// offsets; 131 branches; 25 indirect dispatches.
// direct calls: fn_3_component_vector_arithmetic_00410120, fpu_acos_wrapper, fpu_leaf_004BE210, fpu_leaf_004BE260, vec3_normalize, fpu_leaf_004BE2F0, fpu_leaf_004BE330, vec3_length_squared_004BE360, vec3_add, fpu_leaf_004BE490, fpu_leaf_004BE4E0, fpu_leaf_004BE9F0, fpu_leaf_004BEA30, angle_delta_wrap, float_to_uint8, fpu_leaf_00898D00, vfx_type_update_00898F90, vfx_type_update_00899040, vfx_type_update_008990F0, vfx_type_update_008991A0, vfx_mode_dispatch, vfx_type_update_008992E0, vfx_ground_hit_dispatch, geometry_query_leaf, vfx_type_update_008995E0, fpu_leaf_008996F0, vec3_read_float_triplet, KEEP_security_check_cookie, thunk_ciacos_008F1BD6
// guest globals: 56369A,5636A7,5636B4,5636C1,5636CE,573528,5D6940,5D6A00,5D6B80,5D6C30,5D6E90,992668,9B3E48,A176C8,A176D0,A17868,A57ABC
// Lifted body: lift/00563620.c   facts: notes/facts/00563620.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00573540 vfx_type_update_kernel_00573540   [summarized]
// difficulty very-hard; lifted body 22006 lines; this=eax; 26 field
// offsets; 137 branches; 25 indirect dispatches.
// direct calls: fn_3_component_vector_arithmetic_00410120, fpu_acos_wrapper, fpu_leaf_004BE1F0, fpu_leaf_004BE210, fpu_leaf_004BE250, fpu_leaf_004BE260, vec3_normalize, fpu_leaf_004BE2F0, fpu_leaf_004BE330, vec3_length_squared_004BE360, vec3_add, fpu_leaf_004BE490, fpu_leaf_004BE4E0, fpu_leaf_004BE530, fpu_leaf_004BE9F0, fpu_leaf_004BEA30, float_to_uint8, fpu_leaf_00898D00, fpu_leaf_00898D40, vfx_type_update_00898F90, vfx_type_update_00899040, vfx_type_update_008990F0, vfx_type_update_008991A0, vfx_mode_dispatch, vfx_type_update_008992E0, vfx_ground_hit_dispatch, geometry_query_leaf, vfx_type_update_008995E0, fpu_leaf_008996F0, vec3_read_float_triplet, KEEP_security_check_cookie, thunk_ciacos_008F1BD6
// guest globals: 5735C1,5735CE,5735DB,5735E8,5735F5,5861E8,5D6940,5D6A00,5D6B80,5D6C30,5D6E90,946774,992668,9B3E48,A176C8,A176D0,A17868,A57ABC
// Lifted body: lift/00573540.c   facts: notes/facts/00573540.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00586200 vfx_matrix_batch_kernel_00586200   [summarized]
// difficulty very-hard; lifted body 8306 lines; this=eax; 25 field
// offsets; 20 branches; 13 indirect dispatches.
// direct calls: cos_wrapper, sin_wrapper, vec3_add, fpu_leaf_004BE500, fpu_leaf_004BEA30, vfx_type_update_008990F0, vfx_type_update_008992E0, fpu_leaf_008996F0, KEEP_security_check_cookie
// guest globals: 586274,586281,58628E,58629B,5862A8,58DC24,5D6940,5D6A00,5D6B80,5D6C30,5D6E90,9B3E48,A176C8,A57ABC
// Lifted body: lift/00586200.c   facts: notes/facts/00586200.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 0058DC40 vfx_type_update_kernel_0058DC40   [summarized]
// difficulty very-hard; lifted body 8466 lines; this=eax; 26 field
// offsets; 20 branches; 13 indirect dispatches.
// direct calls: fn_3_component_vector_arithmetic_00410120, vec3_normalize, vec3_add, fpu_leaf_004BE500, fpu_leaf_004BEA30, float_to_uint8, fpu_leaf_00898D00, vfx_type_update_00898F90, vfx_type_update_00899040, vfx_type_update_008990F0, vfx_type_update_008991A0, vfx_type_update_008992E0, fpu_leaf_008996F0, alias_of_vfx_type_update_008991A0_00899740, KEEP_security_check_cookie
// guest globals: 58DCB1,58DCBE,58DCCB,58DCD8,58DCE5,595904,5D6940,5D6A00,5D6B80,5D6C30,5D6E90,9B3E48,A176C8,A57ABC
// Lifted body: lift/0058DC40.c   facts: notes/facts/0058DC40.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00595920 vfx_matrix_batch_kernel_00595920   [summarized]
// difficulty very-hard; lifted body 8727 lines; this=esi; 17 field
// offsets; 20 branches; 13 indirect dispatches.
// direct calls: vec3_add, fpu_leaf_004BE500, fpu_leaf_004BEA30, fpu_leaf_00898D00, vfx_type_update_00898F90, vfx_type_update_00899040, vfx_type_update_008990F0, vfx_type_update_008992E0, fpu_leaf_008996F0, vfx_type_update_008998C0, vfx_frame_from_two_vectors, KEEP_security_check_cookie
// guest globals: 59599E,5959AB,5959B8,5959C5,5959D2,59D8BC,5D6940,5D6A00,5D6B80,5D6C30,5D6E90,9B3E48,A176C8,A57ABC
// Lifted body: lift/00595920.c   facts: notes/facts/00595920.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 0059D8E0 vfx_type_update_kernel_0059D8E0   [summarized]
// difficulty very-hard; lifted body 11889 lines; this=eax; 26 field
// offsets; 49 branches; 13 indirect dispatches.
// direct calls: fn_3_component_vector_arithmetic_00410120, fpu_leaf_004BE250, vec3_normalize, fpu_leaf_004BE2F0, vec3_add, fpu_leaf_004BE500, fpu_leaf_004BE530, fpu_leaf_004BEA30, float_to_uint8, fpu_leaf_00898D00, vfx_type_update_00898F90, vfx_type_update_00899040, vfx_type_update_008990F0, vfx_type_update_008991A0, vfx_type_update_008992E0, fpu_leaf_008996F0, alias_of_vfx_type_update_008991A0_00899740, KEEP_security_check_cookie
// guest globals: 59D94E,59D95B,59D968,59D975,59D982,5A9510,5D6940,5D6A00,5D6B80,5D6C30,5D6E90,98BCBC,9B3E48,A176C8,A177D8,A57ABC
// Lifted body: lift/0059D8E0.c   facts: notes/facts/0059D8E0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005A9530 vfx_type_update_kernel_005A9530   [summarized]
// difficulty very-hard; lifted body 9834 lines; this=edi; 25 field
// offsets; 47 branches; 13 indirect dispatches.
// direct calls: fn_3_component_vector_arithmetic_00410120, fpu_acos_wrapper, fpu_leaf_004BE210, fpu_leaf_004BE250, vec3_normalize, fpu_leaf_004BE2F0, vec3_length_squared_004BE360, vec3_add, fpu_leaf_004BE500, fpu_leaf_004BE9F0, fpu_leaf_004BEA30, angle_delta_wrap, float_to_uint8, fpu_leaf_00898D00, vfx_type_update_00898F90, vfx_type_update_00899040, vfx_type_update_008990F0, vfx_type_update_008991A0, vfx_type_update_008992E0, vfx_ground_hit_dispatch, geometry_query_leaf, vfx_type_update_008995E0, fpu_leaf_008996F0, alias_of_vfx_type_update_008991A0_00899740, KEEP_security_check_cookie, thunk_ciacos_008F1BD6
// guest globals: 5A95AE,5A95BB,5A95C8,5A95D5,5A95E2,5B1664,5D6940,5D6A00,5D6B80,5D6C30,5D6E90,992668,9B3E48,A176C8,A176D0,A17868,A57ABC
// Lifted body: lift/005A9530.c   facts: notes/facts/005A9530.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005B1680 vfx_type_update_kernel_005B1680   [summarized]
// difficulty very-hard; lifted body 11364 lines; this=eax; 26 field
// offsets; 55 branches; 13 indirect dispatches.
// direct calls: fn_3_component_vector_arithmetic_00410120, fpu_acos_wrapper, fpu_leaf_004BE210, fpu_leaf_004BE250, vec3_normalize, fpu_leaf_004BE2F0, fpu_leaf_004BE330, vec3_length_squared_004BE360, vec3_add, fpu_leaf_004BE490, fpu_leaf_004BE500, fpu_leaf_004BE530, fpu_leaf_004BE9F0, fpu_leaf_004BEA30, angle_delta_wrap, float_to_uint8, fpu_leaf_00898D00, fpu_leaf_00898D40, vfx_type_update_00898F90, vfx_type_update_00899040, vfx_type_update_008990F0, vfx_type_update_008991A0, vfx_type_update_008992E0, vfx_ground_hit_dispatch, geometry_query_leaf, vfx_type_update_008995E0, fpu_leaf_008996F0, alias_of_vfx_type_update_008991A0_00899740, KEEP_security_check_cookie, thunk_ciacos_008F1BD6
// guest globals: 5B1704,5B1711,5B171E,5B172B,5B1738,5BB2EC,5D6940,5D6A00,5D6B80,5D6C30,5D6E90,946774,992668,9B3E48,A176C8,A176D0,A17868,A57ABC
// Lifted body: lift/005B1680.c   facts: notes/facts/005B1680.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005BBCC0 vfx_matrix_batch_kernel_005BBCC0   [summarized]
// difficulty very-hard; lifted body 6530 lines; this=edi; 9 field
// offsets; 26 branches; 25 indirect dispatches.
// direct calls: cos_wrapper, sin_wrapper, sin_cos_004BE1C0, vfx_trig_quad_build, float_to_uint8, KEEP_security_check_cookie
// guest globals: 5BBD31,5BBD3E,5BBD4B,5BBD58,5BBD65,5C2044,5D6C30,5D6E90,5D6EC0,5D6F80,5D7100,9B3E48,A176C8,A57ABC,A95418
// Lifted body: lift/005BBCC0.c   facts: notes/facts/005BBCC0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005C2060 trig_table_build   [summarized]
// difficulty very-hard; lifted body 3555 lines; this=ebx; 7 field
// offsets; 7 branches; 13 indirect dispatches.
// direct calls: cos_wrapper, sin_wrapper, vfx_trig_quad_build, KEEP_security_check_cookie
// guest globals: 5C20D1,5C20DE,5C20EB,5C20F8,5C2105,5C55F4,5D6C30,5D6E90,5D6EC0,5D6F80,5D7100,9B3E48,A176C8,A57ABC,A95418
// Lifted body: lift/005C2060.c   facts: notes/facts/005C2060.md
// ---------------------------------------------------------------------------
// 005D31D0 - searches the 0x14-byte record list at self+0xB0 for a key range
// and returns a clamped sum of the record costs inside it.
//
// Original ABI (register + stack mix): EDI = this (record list owner),
// EDX = gate owner, ECX = coefficient block, [ebp+8] = counter argument,
// [ebp+0xC] = parameter block; ret 8, 7 branches.
//
// The key is  f = 1 - param.field_8  and  g = param.field_C * coeff.field_18 + f.
// A first lower_bound (004D4400) searches for f - arg.field_4 and an upper
// bound (005DF6F0) searches for g - arg.field_4, both over the whole record
// array. The records in [lower, upper) are summed through __ftol2 of their
// float at +0xC. When the upper bound reaches the end of the array the counter
// is updated: arg.field_4 = g and arg.field_0 = max(arg.field_0 - 1, 0).
// The return value is max(sum, 0) as a signed comparison.
//
// The x87 stack was read from the image: `fsubrp` gives 1-p8; the product
// pC*c18 is added to f with `faddp st(2)` + `fxch st(1)` (the lift drops the
// fxch); the leftover f is then reduced by arg.field_4. Both search records
// are 0x14 bytes at [ebp-0x18] with the key at +0x10, and the image also
// pushes the dword at [ebp-0x1C] (the key's bit pattern with its low byte
// cleared) as a second stack argument; 005DF6F0 reads only the key pointer.
// @lift 005D31D0
// @this edi
// @class EffectRecordListOwner
// @branches 7
// @indirect 0
uint32_t effect__helper_005D31D0(EffectRecordListOwner *self, EffectCountArg *arg, EffectKeyParam *param, EffectGateOwner *gate, EffectKeyCoeffs *coeff)
{
    uint32_t sum = 0;                                  // [ebp-0x28]
    if (!(gate->flags_130 & 1)                          // test byte ptr [edx+0x130],1
        && self->field_80 == 1                          // cmp dword ptr [edi+0x80],1
        && self->byte_A4 == 0                           // cmp byte ptr [edi+0xa4],0
        && arg->field_0 == 0)                           // cmp dword ptr [ebx],0
        return 0;                                      // 005D3339: xor eax,eax

    float f = 1.0f - param->field_8;                    // fld [eax+8]; fld1; fsubrp st(1),st
    int32_t byteCount = self->count_AC * 0x14;          // lea esi,[esi+esi*4]; add esi,esi; add esi,esi
    float g = param->field_C * coeff->field_18 + f;     // fmul [ecx+0x18]; faddp st(2),st; fxch st(1)
    EffectRecord14 *end = reinterpret_cast<EffectRecord14 *>(
        reinterpret_cast<uint8_t *>(self->records_B0) + byteCount); // lea eax,[ecx+esi]

    EffectRecord14 record;                             // built at [ebp-0x18]
    record.field_0 = 1;                                // mov dword ptr [ebp-0x18],1
    record.field_4 = 0.0f;                              // fldz; fst [ebp-0x14]
    record.field_8 = 0.0f;                              //       fst [ebp-0x10]
    record.field_C = 0.0f;                              //       fstp [ebp-0xc]
    record.key_10 = f - arg->field_4;                   // fsub [ebx+4]; fstp [ebp-8]
    // The dword at [ebp-0x1C]: the key's bits with the low byte cleared.
    uint32_t packed = *reinterpret_cast<uint32_t *>(&record.key_10) & 0xFFFFFF00u;
    // 004D4400: begin in ECX, end in EAX, key = [ebp+8], extra dword = [ebp+0xC].
    EffectRecord14 *lower = record14_lower_bound_float_004D4400(
        self->records_B0, end, &record, packed);        // 005D3273: call 0x4d4400

    record.field_0 = 1;                                // mov dword ptr [ebp-0x18],1
    record.field_4 = 0.0f;                              // fldz; fst [ebp-0x14]
    record.field_8 = 0.0f;                              //       fst [ebp-0x10]
    record.field_C = 0.0f;                              //       fstp [ebp-0xc]
    record.key_10 = g - arg->field_4;                   // fsub [ebx+4]; fstp [ebp-8]
    packed = *reinterpret_cast<uint32_t *>(&record.key_10) & 0xFFFFFF00u;
    // 005DF6F0 (reconstructed in this batch as effect__binary_search_005DF6F0):
    // same register ABI; it is the upper bound on key_10.
    uint8_t *upperRaw = effect__helper_005DF6F0(
        reinterpret_cast<uint8_t *>(self->records_B0),
        reinterpret_cast<uint8_t *>(end),
        reinterpret_cast<const uint8_t *>(&record)); // 005D32B1: call 0x5df6f0
    EffectRecord14 *upper = reinterpret_cast<EffectRecord14 *>(upperRaw);

    for (EffectRecord14 *it = lower; it != upper; ++it) // [ebp-0x20] walks to [ebp-0x1C]
        sum += static_cast<uint32_t>(KEEP_ftol2(it->field_C)); // fld [eax+0xc]; call 0x8f1a20

    if (upper == end)                                  // cmp eax,[edi+0xb0]+esi
    {
        arg->field_4 = g;                              // fld [ebp-0x24]; fstp [ebx+4]
        arg->field_0 = (static_cast<int32_t>(arg->field_0) > 1) // dec; neg; setns; dec; and
                           ? arg->field_0 - 1 : 0;
    }
    KEEP_security_check_cookie(g_A57ABC);               // mov eax,[0xa57abc]; xor eax,ebp; call 0x8c68a1
    return (static_cast<int32_t>(sum) > 0) ? sum : 0;   // neg; setns; dec; and
}
// 005D3530 - effect emitter helper: scans a keyed record range and
// accumulates a per-record integer.
//
// ABI (read from the callee): no stack frame prologue argument unpack - this
// is in EDI, two more objects arrive in EDX (gate, byte +0x130 tested) and
// ECX (rate, float at +0x18), and two arguments are on the stack ([ebp+8] a
// {count, value} pair, [ebp+0xC] a float block read at +8/+0xC; ret 8).
//
// Behaviour (all VAs guest):
//   - early out (005D3540-6D): when gate->byte_130 bit 0 is clear and
//     self->field_98 == 1 and self->gate_BC == 0 and countArg->count == 0,
//     return 0;
//   - two keys are derived: key0 = 1 - param[2] - countArg->value
//     (005D3573-7F, 005D35B0-B3) and key1 = key0 + param[3] * rate->f_18
//     (005D3591-AD);
//   - a 0x14-byte search record {kind = 1, x = y = z = 0, w = key} is built
//     twice ([ebp-0x18]) together with a packed dword that is the key's bit
//     pattern with its low byte cleared ([ebp-0x1C]);
//   - record14_lower_bound_float_004D4400 and
//     effect__binary_search_005DF6F0 are called with begin = self->array_C8
//     (ECX), end = self->array_C8 + self->count_C4*0x14 (EAX), key =
//     &record, plus the packed dword as a second stack argument the callee
//     does not read (005D35D3, 005D3611); both return bound pointers;
//   - the range [lo, hi) is walked by 0x14 bytes and __ftol2 (008F1A20,
//     float on the x87 stack) converts each record's float at +0xC, summed
//     into [ebp-0x28] (005D3630-4A);
//   - when hi == end, countArg->value_4 is set to key1 and countArg->count is
//     decremented, clamped at 0 (005D364F-74);
//   - the result is max(sum, 0) (005D3676-87).
//
// LIKELY: the 0x14-byte records are hash entries keyed on the float at +0x10
// (proven by 005DF6F0's own reconstruction) and the summed dword at +0xC is a
// counter (its use is not established here). The two "packed" dwords are
// pushed but never read by either callee; their construction (float bits with
// the low byte zeroed) is kept verbatim.
//
// @lift 005D3530
// @this edi
// @class EffectEmitterView
// @branches 7
// @indirect 0
uint32_t effect__member_005D3530(EffectEmitterView *self, EffectGateOwner *gate, EffectRateView *rate, EffectCountView *countArg, const float *param)
{
    if (!(gate->flags_130 & 1))                                 // 005D3540: test byte [edx+0x130],1
    {
        if (self->field_98 == 1 &&                              // 005D3559
            self->gate_BC == 0 &&                              // 005D3561
            countArg->count_0 == 0)                            // 005D356A
        {
            KEEP_security_check_cookie();                       // 005D36A1, cookie g_A57ABC
            return 0;                                          // 005D369E
        }
    }

    const float fraction = 1.0f - param[2];                     // 005D3573-7F: fld/fld1/fsubrp
    const uint32_t span = self->count_C4 * 0x14;                // 005D3581-8F: lea esi,[esi+esi*4] *4

    float key1 = fraction + param[3] * rate->field_18;          // 005D3591-AD
    float key0 = fraction - countArg->value_4;                  // 005D35B0-B3

    // ---- first bound: record14_lower_bound_float_004D4400 ----------------
    EffectSearchRecord record;                                 // [ebp-0x18]
    record.kind_0 = 1;                                          // 005D3584/005D358D
    record.x_4 = record.y_8 = record.z_C = 0.0f;                // 005D35B8-BE
    record.w_10 = key0;                                         // 005D35C8: [ebp-8] = key0

    uint32_t packed0 = float_bits(key0);                        // 005D35CB: [ebp-0x1C]
    packed0 &= 0xFFFFFF00u;                                     // 005D35C4: low byte cleared

    uint8_t *const base = self->array_C8;                       // 005D359E
    uint8_t *lo = record14_lower_bound_float_004D4400(base, base + span, &record, packed0); // 005D35D3

    // ---- second bound: effect__binary_search_005DF6F0 --------------------
    float key2 = key1 - countArg->value_4;                      // 005D35DB
    record.kind_0 = 1;                                          // 005D35ED
    record.x_4 = record.y_8 = record.z_C = 0.0f;                // 005D35F6-FC
    record.w_10 = key2;                                        // 005D3606: [ebp-8]

    uint32_t packed1 = float_bits(key2);                        // 005D3609
    packed1 &= 0xFFFFFF00u;                                     // 005D3602: low byte cleared
    (void)packed1;                                             // pushed as the second stack argument

    uint8_t *hi = effect__helper_005DF6F0(base, base + span,
                                                reinterpret_cast<const uint8_t *>(&record)); // 005D3611, packed1 pushed second

    // ---- walk [lo, hi) accumulating the integer at record+0xC ------------
    int32_t sum = 0;                                           // [ebp-0x28]
    for (uint8_t *p = lo; p != hi; p += 0x14)                   // 005D3630-4A
        sum += static_cast<int32_t>(KEEP_ftol2(*reinterpret_cast<const float *>(p + 0xC))); // 008F1A20, argument on x87 stack

    if (hi == base + span)                                      // 005D364F-5A
    {
        countArg->value_4 = key1;                               // 005D3662
        int32_t next = countArg->count_0 - 1;                   // 005D3661
        countArg->count_0 = next > 0 ? static_cast<uint32_t>(next) : 0u; // 005D3667-74
    }

    KEEP_security_check_cookie();                               // 005D368E, cookie g_A57ABC
    return sum > 0 ? static_cast<uint32_t>(sum) : 0u;           // 005D3676-87
}
// 005D3A10 - state predicate with a one-word stack argument (ret 4).
// EAX is the gated object, ESI a second object whose byte +0x130 bit 0 forces
// a true result, ECX ([ebp+8]) is the stack argument (a {begin, end} pair at
// +0x4/+0x8). EDX is live-in on the state-0 path and read as a second
// {begin, end} pair at +0x0/+0x4 - which role it plays at the call site is
// not established. Semantics of the states are game logic, only the
// comparisons are proven.
// @lift 005D3A10
// @this eax
// @class EffectGateView
// @branches 7
// @indirect 0
bool effect_state_predicate(EffectGateView *self, EffectGateOwner *owner, EffectRange *range, EffectRange *range_edx)
{
    if (self->field_E8 != 0)                    // cmp dword ptr [eax + 0xe8], 0
        return false;                          // xor al, al
    if (owner->flags_130 & 1)                   // test byte ptr [esi + 0x130], 1
        return true;                           // mov al, 1
    if (self->field_FC != 0)                    // cmp byte ptr [eax + 0xfc], 0
        return false;
    uint32_t state = self->field_50;            // mov eax, [eax + 0x50]
    if (state == 0)                            // je 0x5d3a51
    {
        if (--state != 0)                      // dec eax; jne -> false
            return false;
        return range->value_4 >= range->value_8; // setge al
    }
    if (range_edx->value_0 < range_edx->value_4)  // jl 0x5d3a66
        return true;
    if (range->value_4 >= range->value_8)         // jge 0x5d3a66
        return true;
    return false;                              // xor eax, eax
}
// 005D3A80 - gate/predicate with this in ECX, register arguments in ESI
// (flags) and EDX (a signed range pair), and one stack argument at [ebp+8]
// (`ret 4`). Returns true when:
//   - field_E8 == 1 and flags[0x130] bit 0 is set; or
//   - field_E8 == 1, field_10C == 0 and field_50 == 0 and range[0] < range[1]; or
//   - field_E8 == 1, field_10C == 0, field_50 == 1 and arg[0] == 0.
// Every other case returns false.
// @lift 005D3A80
// @this ecx
// @class EffectGateView
// @branches 5
// @indirect 0
bool effect__gate_005D3A80(EffectGateView *self, uint32_t *arg, uint8_t *flags, const int32_t *range)
{
    if (self->field_E8 != 1)                 // +0xE8
        return false;
    if (flags[0x130] & 1)                    // [esi+0x130]
        return true;
    if (self->field_10C != 0)                // +0x10C
        return false;

    uint32_t state = self->field_50;         // +0x50
    if (state == 0)
        return range[0] < range[1];          // signed compare [edx] vs [edx+4]
    if (state != 1)
        return false;
    return arg[0] == 0;                     // cmp dword ptr [ecx], 0
}
// 005D3AD0 - advances one effect record by an amount converted from a float
// accumulator, optionally re-arming its ring slot.
//
// Original ABI (register + stack mix): EDI = xorshift state (this),
// ESI = record state, EDX = rate source, [ebp+8] = ring owner,
// [ebp+0xC] = gate owner; ret 8, 11 branches.
//
// Gate: when bit 0 of gate+0x130 is clear the body is skipped unless the ring
// owner is active (field_7C != 0 or byte_90 != 0) or the record still has
// field_4 < field_8. A positive record field_C is consumed one per call.
// Otherwise the per-frame delta is
//     v = rate.field_18 * record.field_10 + record.field_0
// stored back into field_0 and truncated through __ftol2. Without ring byte_90
// the delta is clamped to the remaining span (field_8 - field_4). A delta < 1
// ends the call. The delta is added to field_4 and subtracted from the float
// accumulator (fisub), then the ring slot is re-armed: when gate byte_100 is 1
// the slot is renewed only every divisor_88-th id (005DA320), otherwise the
// record field_C is cleared and the xorshift advances; when gate byte_100 is
// not 1 the next ring slot is converted back through fild/__ftol2.
// 005DA320 is the reconstructed effect_ring_next (ring in ECX = [ebp+8],
// cursor in EAX = EDI); its EffectRingView fields sit at +0x98/+0x9C of the
// owner, and EDI is the same xorshift state as EffectJitterState.
// @lift 005D3AD0
// @this edi
// @class EffectJitterState
// @delegated 0x4 0x8 0xC  (the xorshift update runs in effectJitterAdvance, effect.h)
// @branches 11
// @indirect 0
uint32_t effect__member_005D3AD0(EffectJitterState *rng, EffectRecordState *record, EffectRateView *rate, EffectRingOwner *ring, EffectGateOwner *gate)
{
    if (!(gate->flags_130 & 1)                      // 005D3AD7: test byte ptr [eax+0x130],1
        && ring->field_7C == 0                      // 005D3AE4: cmp dword ptr [eax+0x7c],0
        && ring->byte_90 == 0                       // 005D3AEA: cmp byte ptr [eax+0x90],0
        && record->field_4 < record->field_8)       // 005D3AF6: cmp ecx,[esi+8]; jge
        return 0;                                  // L_005D3B06: xor eax,eax
    if (record->field_C > 0)                        // L_005D3AFB: test eax,eax; jle
    {
        --record->field_C;                         // 005D3B02: dec eax
        return 0;                                  // L_005D3B06
    }
    // L_005D3B0F
    float v = rate->field_18 * record->field_10 + record->field_0; // fld [edx+0x18]; fmul [esi+0x10]; fadd [esi]
    record->field_0 = v;                           // 005D3B1D: fst [esi]
    int32_t delta = KEEP_ftol2(v);                  // 005D3B1F: call 0x8f1a20
    if (ring->byte_90 == 0)                         // 005D3B27: cmp byte ptr [ecx+0x90],0
    {
        int32_t span = record->field_8 - record->field_4; // 005D3B35/005D3B38
        if (delta - span >= 0)                      // 005D3B3D: sub edx,eax; js
            delta = span;                          // 005D3B41
    }
    if (delta < 1)                                 // 005D3B46: cmp ebx,1; jl
        return 0;                                  // L_005D3B06
    record->field_4 += delta;                      // 005D3B4D: add dword ptr [esi+4],ebx
    record->field_0 -= static_cast<float>(delta);   // fld [esi]; fisub [ebp-4]; fstp [esi]
    int32_t index = record->field_4;                // 005D3B56: mov eax,[esi+4]
    if (gate->byte_100 == 1)                        // 005D3B5B: cmp byte ptr [edx+0x100],1
    {
        // 005D3B65: cdq; idiv [ecx+0x88] - only the remainder is used.
        int32_t remainder = index % ring->divisor_88;
        if (remainder == 0)                        // 005D3B6B: test edx,edx
        {
            // 005DA320 is registered as effect__helper_005DA320(...) and is
            // reconstructed as effect_ring_next.
            record->field_C = static_cast<int32_t>(effect_ring_next( // 005D3B71: call 0x5da320
                reinterpret_cast<EffectRingView *>(ring),
                reinterpret_cast<EffectRingCursor *>(rng)));
            return static_cast<uint32_t>(delta);   // 005D3B79: mov eax,ebx
        }
        record->field_C = 0;                       // 005D3B82
        if (rng->byte_10)                          // 005D3B89: cmp byte ptr [edi+0x10],0
            effectJitterAdvance(rng);              // 005D3B8F..005D3BB9
        return static_cast<uint32_t>(delta);       // 005D3BB4: mov eax,ebx
    }
    // L_005D3BC3
    // 005DA320 is registered as effect__helper_005DA320(...) and is
    // reconstructed as effect_ring_next.
    uint32_t slot = effect_ring_next(               // 005D3BC5: call 0x5da320
        reinterpret_cast<EffectRingView *>(ring),
        reinterpret_cast<EffectRingCursor *>(rng));
    record->field_C = KEEP_ftol2(static_cast<float>(slot)); // fild [ebp+8]; 005D3BD0: call 0x8f1a20
    return static_cast<uint32_t>(delta);           // 005D3BD8: mov eax,ebx
}
// 005D71B0 - vfx_trig_quad_build: fills two 4-float rows of a 2D
// rotation/scale matrix. Source in EAX (angle float at +0x60), row0 pointer
// on the stack (ret 4), row1 in EDI, coefficient block in ESI
// (+0x8/+0xC/+0x10 and +0x18/+0x1C/+0x20).
// angle = -src->angle_60 - g_A95418; s = sin(angle), c = cos(angle);
//   row0 = (S8*s  + S18*c, S0C*s + S1C*c, S10*s + S20*c, 1)
//   row1 = (S18*s - S8*c,  S1C*s - S0C*c, S20*s - S10*c, 1)
// (x87 computes the products in extended precision; the stores truncate to
// float, which the double intermediates below keep.)
// @lift 005D71B0
// @this eax
// @class EffectMatrixSource
// @branches 0
// @indirect 0
void vfx_trig_quad_build(EffectMatrixSource *src, float *row0, float *row1, EffectTrigCoeffs *coeff)
{
    float angleBase = *reinterpret_cast<float *>(&g_A95418);  // fsub dword ptr [0xa95418]
    float angle = -src->angle_60 - angleBase;   // fchs; fsub
    float s = sin_wrapper(angle);               // call 0x415590 -> [ebp - 4]
    float cc = cos_wrapper(angle);              // call 0x415570 -> [ebp + 8]
    row0[0] = static_cast<float>(coeff->s8 * s + coeff->s18 * cc);   // fmulp / faddp
    row0[1] = static_cast<float>(coeff->sC * s + coeff->s1C * cc);
    row0[2] = static_cast<float>(coeff->s10 * s + coeff->s20 * cc);
    row0[3] = 1.0f;                             // fld1; fst [ebx + 0xc]
    row1[0] = static_cast<float>(coeff->s18 * s - coeff->s8 * cc);
    row1[1] = static_cast<float>(coeff->s1C * s - coeff->sC * cc);
    row1[2] = static_cast<float>(coeff->s20 * s - coeff->s10 * cc);
    row1[3] = 1.0f;                             // fstp [edi + 0xc]
}
// 005DA320 - ring slot allocator. ECX is the ring owner (base at +0x98, slot
// count at +0x9C); EAX is a cursor holding an xorshift128 state (4 words) and
// an advance flag byte at +0x10. When the flag is set the state advances,
// then the slot is base + state[3] % count (unsigned); count 0 returns base.
// The generator is xorshift128 with shifts 11/8/19:
//   t = s0 ^ (s0 << 11); s0=s1; s1=s2; s2=s3; s3 ^= s3 >> 19 ^ t ^ (t >> 8).
// @lift 005DA320
// @this ecx
// @class EffectRingView
// @branches 2
// @indirect 0
uint32_t effect_ring_next(EffectRingView *ring, EffectRingCursor *cursor)
{
    if (cursor->advance_10)                     // cmp byte ptr [eax + 0x10], 0
    {
        uint32_t t = cursor->state_0 ^ (cursor->state_0 << 11);  // shl ecx, 0xb; xor ecx, edx
        cursor->state_0 = cursor->state_4;      // mov [eax], s1
        cursor->state_4 = cursor->state_8;      // mov [eax + 4], s2
        cursor->state_8 = cursor->state_C;      // mov [eax + 8], s3
        cursor->state_C = cursor->state_C ^ (cursor->state_C >> 19) ^ t ^ (t >> 8);  // shr 0xb; xor t; shr 8; xor s3; xor t
    }
    uint32_t count = ring->count_9C;            // [ecx + 0x9C]
    if (!count)                                // test edi, edi
        return ring->base_98;                  // mov eax, esi
    return ring->base_98 + cursor->state_C % count;  // div edi; lea eax, [edx + esi]
}
// 005DF6F0 - binary search (upper bound) over records of 0x14 bytes in
// [begin, end), keyed on the float at record+0x10 against key+0x10.
// Original ABI: begin in ECX, end in EAX, key at [ebp+8]; returns the
// insertion position as a pointer. Elements equal to the key are passed.
// @lift 005DF6F0
// @this none
// @branches 3
// @indirect 0
uint8_t *effect__binary_search_005DF6F0(uint8_t *begin, uint8_t *end, const uint8_t *key)
{
    int32_t count = static_cast<int32_t>(end - begin) / 0x14;   // imul 0x66666667, sar 3, +sign
    uint8_t *pos = begin;
    while (count > 0) {
        int32_t half = count / 2;                                // sar
        uint8_t *mid = pos + half * 0x14;                        // lea [ecx+ecx*4], *4
        float midValue = *reinterpret_cast<const float *>(mid + 0x10);
        float keyValue = *reinterpret_cast<const float *>(key + 0x10);
        if (midValue > keyValue) {                              // fcompp / test ah,0x41
            count = half;
        } else {
            pos = mid + 0x14;
            count -= half + 1;
        }
    }
    return pos;
}
// ---------------------------------------------------------------------------
// 005EDE10 effect__helper_005EDE10   [summarized]
// difficulty hard; lifted body 154 lines; this=edi; 3 field
// offsets; 7 branches; 5 indirect dispatches.
// direct calls: helper_clFileSaveSystem_00485DD0, helper_clFileSaveSystem_005EA5D0, uses_crt_00849420, BinProcesser__vtable_init_00849560, helper_memory_stream_0089A230, effect__helper_008A62D0, KEEP_security_check_cookie
// guest globals: 5EDFF0,8FEA9B,943480,A57ABC,EAF02C
// Lifted body: lift/005EDE10.c   facts: notes/facts/005EDE10.md
// ---------------------------------------------------------------------------
// 005EDFF0 - three stack arguments (arg0, count, state):
// when count <= 0 it stores 3 at state+0x54; otherwise it runs 0x8A62D0
// (arg0 arrives in ESI and state in EDI - no stack arguments) and stores 2.
// Always returns true.
// @lift 005EDFF0
// @this none
// @branches 1
// @indirect 0
bool effect__helper_005EDFF0(void *arg0, int32_t count, EffectStateView *state)
{
    if (count <= 0) {
        state->field_54 = 3;           // [edi+0x54]
        return true;
    }
    // 0x8A62D0 receives arg0 in ESI and state in EDI (no stack arguments).
    effect__helper_008A62D0(reinterpret_cast<EffectResourceObj *>(arg0), state);
    state->field_54 = 2;               // [edi+0x54]
    return true;
}
// 005F4700 - fills a 0x25C-byte parameter block from the cached render state.
//
// Original ABI: [ebp+8] = parameter block (EBX), no register this, ret 4.
//
// The block at [ebp+8] holds a pointer at +0x4 to an owner object. Three
// 4x4 matrices are built from the cache object [0xEAF4B0]+0xEE8 (source
// slices at +0x34, +0x74, +0xB4) by the FPU leaf 004C07D0, which takes the
// source in ECX and the destination in EAX (no stack arguments). They are
// copied to owner+0x30C / owner+0x34C and to block+0xE0 / +0x120 / +0x160
// (16 dwords each, rep movsd). Three member calls run on the owner object
// between the copies (008A8690, 008A8710, 008A87B0 - all register-only).
// The tail copies scalars out of the light state [0xEAF4B8] into
// block+0x1FC..+0x258 and writes 0.0/1.0 into the gaps.
//
// The block class and the [0xEAF4B8] class are not established; every field
// written here is proven by a store, its role is not.
//
// @lift 005F4700
// @this ebx (EBX holds the stack argument, not a C++ this)
// @class EffectParamBlock
// @branches 0
// @indirect 0
void effect_param_fill_0x1FC(EffectParamBlock *block)
{
    uint8_t *cache = reinterpret_cast<uint8_t *>(g_EAF4B0);    // 005F470C: mov eax,[0xeaf4b0]
    uint8_t *state = *reinterpret_cast<uint8_t **>(cache + 0xEE8); // 005F4716: mov esi,[eax+0xee8]
    uint8_t *owner = reinterpret_cast<uint8_t *>(block->owner_04); // 005F4747: mov edi,[ebx+4]

    float m0[16], m1[16], m2[16];
    fpu_leaf_004C07D0(reinterpret_cast<float *>(state + 0x34), m0);  // 005F4724: ECX = state+0x34, EAX = &m0
    fpu_leaf_004C07D0(reinterpret_cast<float *>(state + 0x74), m1);  // 005F4733: ECX = state+0x74, EAX = &m1
    fpu_leaf_004C07D0(reinterpret_cast<float *>(state + 0xB4), m2);  // 005F4742: ECX = state+0xB4, EAX = &m2

    auto copy16 = [](float *dst, const float *src) {
        for (int i = 0; i < 16; ++i)
            dst[i] = src[i];
    };
    copy16(reinterpret_cast<float *>(owner + 0x30C), m0);      // 005F4759: rep movsd, edi = owner+0x30C
    copy16(reinterpret_cast<float *>(owner + 0x34C), m1);      // 005F476D: rep movsd, edi = owner+0x34C

    effect__member_008A8690(reinterpret_cast<EffectHolder *>(owner)); // 005F4772: ESI = owner
    clMenuAnimationBase__member_008A8710(owner);                 // 005F4777: ESI = owner
    vfx_param_block_reset(owner);                                // 005F477E: EDI = ESI = owner

    copy16(block->matrix_0E0, m2);                              // 005F4795: rep movsd, edi = block+0xE0
    copy16(block->matrix_120, m0);                              // 005F47A6: rep movsd, edi = block+0x120
    copy16(block->matrix_160, m1);                              // 005F47B7: rep movsd, edi = block+0x160

    uint8_t *light = reinterpret_cast<uint8_t *>(g_EAF4B8);      // 005F47B9: mov eax,[0xeaf4b8]
    block->field_1FC = *reinterpret_cast<float *>(light + 0x38); // 005F47D7
    block->field_200 = *reinterpret_cast<float *>(light + 0x3C); // 005F47E7
    block->field_204 = *reinterpret_cast<float *>(light + 0x40); // 005F47F1
    block->field_208 = 0.0f;                                     // 005F47FB: fldz
    block->field_20C = *reinterpret_cast<float *>(light + 0x44); // 005F481A
    block->field_210 = *reinterpret_cast<float *>(light + 0x48); // 005F4828
    block->field_214 = *reinterpret_cast<float *>(light + 0x4C); // 005F4836
    block->field_218 = 0.0f;                                     // 005F483C: fldz
    block->field_21C = *reinterpret_cast<float *>(light + 0x08); // 005F4866
    block->field_220 = *reinterpret_cast<float *>(light + 0x0C); // 005F4870
    block->field_224 = *reinterpret_cast<float *>(light + 0x10); // 005F487A
    block->field_228 = *reinterpret_cast<float *>(light + 0x14); // 005F4880
    block->field_22C = *reinterpret_cast<float *>(light + 0x28); // 005F48A8
    block->field_230 = *reinterpret_cast<float *>(light + 0x2C); // 005F48B6
    block->field_234 = *reinterpret_cast<float *>(light + 0x30); // 005F48C0
    block->field_238 = *reinterpret_cast<float *>(light + 0x34); // 005F48C6
    block->field_23C = *reinterpret_cast<float *>(light + 0x18); // 005F48EC
    block->field_240 = *reinterpret_cast<float *>(light + 0x1C); // 005F48FC
    block->field_244 = *reinterpret_cast<float *>(light + 0x20); // 005F4912
    block->field_248 = *reinterpret_cast<float *>(light + 0x24); // 005F4918
    block->field_24C = 1.0f;                                     // 005F4906: fld1; fst
    block->field_250 = 1.0f;                                     // 005F490C: fst
    block->field_254 = *reinterpret_cast<float *>(light + 0x58); // 005F4921
    block->field_258 = 1.0f;                                     // 005F4927: fstp
}
// ---------------------------------------------------------------------------
// 005F4EA0 effect_texture_upload   [summarized]
// difficulty medium; lifted body 137 lines; this=esi; 1 field
// offsets; 5 branches; 4 indirect dispatches.
// direct calls: uses_crt_00404690, std_string_assign, helper_clFileSaveSystem_005EA5D0, helper_memory_stream_0089A230, Texture__vtable_init_008A8B20, KEEP_security_check_cookie
// guest globals: 8FE940,943480,A57ABC,EAF02C,EC2B60
// Lifted body: lift/005F4EA0.c   facts: notes/facts/005F4EA0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00621CC0 effect__member_00621CC0   [summarized]
// difficulty hard; lifted body 239 lines; this=esi; 3 field
// offsets; 10 branches; 13 indirect dispatches.
// direct calls: clPlayerCar__vtable_init_00660390, scoped_mutex_006F9D30, KEEP_security_check_cookie
// guest globals: 91989C,943180,9431C0,943374,9434CC,943658,94365C,A10168,A10178,A57ABC,A7AF18,EAB8A0,EAEED4,EAEED6,EAEEE0,EAF02C,EB8FF4,EB9020,EB904C,EB9078,EC373C,EC3750
// Lifted body: lift/00621CC0.c   facts: notes/facts/00621CC0.md
// ---------------------------------------------------------------------------
// 00625EE0 - default vtable slot 10: `xor eax, eax; ret`. Returns 0 without
// touching the object (catalog: clEffectBase::current_technique_index; the
// base default, overridden by the rendering subclasses).
// @lift 00625EE0
// @this none
// @branches 0
// @indirect 0
uint32_t clEffectBase__current_technique_index(void *self)
{
    (void)self;
    return 0;
}
// 00627660 - empty body: `ret 8`. Two dword stack arguments are popped and
// nothing is read or written (catalog: clEffectBase::noop_stub). The callee
// cleans the stack, so the ABI is thiscall/stdcall; which of the two is not
// established by the body.
// @lift 00627660
// @this none
// @branches 0
// @indirect 0
void clEffectBase__noop_stub(void *self, uint32_t arg0, uint32_t arg1)
{
    (void)self;   // this register (ecx in a thiscall) is never touched
    (void)arg0;
    (void)arg1;
}
// ---------------------------------------------------------------------------
// 006465E0 effect__member_006465E0   [summarized]
// difficulty hard; lifted body 283 lines; this=eax; 4 field
// offsets; 4 branches; 0 indirect dispatches.
// direct calls: fn_3_component_vector_arithmetic_0040F960, vector_length_normalize_0040FA40, fn_3_component_vector_arithmetic_00410120, clCarActItemKiller__hit_test
// guest globals: 946774,98CF10,A176C0,A177F0,A17990,A179A8,A17A58,A17F38
// Lifted body: lift/006465E0.c   facts: notes/facts/006465E0.md
// ---------------------------------------------------------------------------
// 0066A6F0 - FPU predicate on a float sum: [eax+0xE0] + [eax+0xE4] is
// compared (x87 extended precision) against the double constant g_A178C0.
// Returns 1 only when the sum is strictly greater (C3=C0=0 after fcomp);
// equal, smaller and unordered all return 0.
// @lift 0066A6F0
// @this eax
// @class EffectTimeView
// @branches 1
// @indirect 0
bool effect__time_gt_0066A6F0(EffectTimeView *self)
{
    // +0xE0/+0xE4 are loaded as float and added in extended precision.
    double sum = static_cast<double>(self->field_E0) + static_cast<double>(self->field_E4);
    return sum > *reinterpret_cast<const double *>(&g_A178C0);   // 0xA178C0
}
// 0066A710 - FPU predicate on a float sum: [eax+0xE0] + [eax+0xE4] is
// compared against the double constant g_A178B8. Returns 1 when the
// comparison is ordered (C2=0), 0 when it is unordered (a NaN operand).
// The constant only participates in the compare, so any finite value works
// for the ordered test - but the original address is kept.
// @lift 0066A710
// @this eax
// @class EffectTimeView
// @branches 1
// @indirect 0
bool effect__time_ordered_0066A710(EffectTimeView *self)
{
    double sum = static_cast<double>(self->field_E0) + static_cast<double>(self->field_E4);
    double threshold = *reinterpret_cast<const double *>(&g_A178B8);   // 0xA178B8
    // x86 fcomp: unordered sets C2; the C0/C3 bits do not matter here.
    return !(sum != sum) && !(threshold != threshold);
}
// ---------------------------------------------------------------------------
// 0066B020 effect_helper_0066B020   [summarized]
// difficulty medium; lifted body 113 lines; this=ebx; 3 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: alias_of_car_state_slot_array_get_00658F50, single_call_clmakecarbase_effect_0_006696C0, set_field_0x9_006697D0, effect_state_predicate_0066A6F0, KEEP_security_check_cookie
// guest globals: A178B8,A178C0
// Lifted body: lift/0066B020.c   facts: notes/facts/0066B020.md
// ---------------------------------------------------------------------------
// 006D2990 - empty body: `ret 4`. One dword stack argument is popped and
// nothing is read or written (catalog: clEffectBase::noop_arg). Callee-clean
// ABI; whether a this pointer is also passed is not established.
// @lift 006D2990
// @this none
// @branches 0
// @indirect 0
void clEffectBase__noop_arg(void *self, uint32_t arg)
{
    (void)self;
    (void)arg;
}
// 006EE160 - binds the effect transform. Optional reset of the 3-float
// scale vector at +0xAC (0,1,0) when +0x1F4 is set; then two virtual calls on
// the vtable (slot +0x10C with +0x70, slot +0x108 with none), whose product
// is stored at +0xC4; then the billboard pose builder with the object at
// +0x7C, two integer arguments (stack +8/+0xC), four floats (stack
// +0x10..+0x1C) and the scale vector at +0xAC (ret 0x18 = 6 arguments).
// @lift 006EE160
// @this ecx
// @class EffectMethodView
// @branches 1
// @indirect 2
void effect_bind_transform(EffectMethodView *self, uint32_t arg_8, uint32_t arg_C, float f_10, float f_14, float f_18, float f_1C)
{
    if (self->field_1F4)                   // cmp dword ptr [esi + 0x1f4], 0
    {
        self->scale_AC = 0.0f;              // fldz; fst [ebp-0xc] -> +0xAC
        self->scale_B0 = 1.0f;              // fld1; fstp [ebp-8] -> +0xB0
        self->scale_B4 = 0.0f;              // fstp [ebp-4] -> +0xB4
    }
    double scale = self->vtable_0->get_scale_10C(self, self->field_70); // call [eax+0x10c]
    float value = self->vtable_0->get_value_108(self);                  // call [eax+0x108]
    self->field_C4 = static_cast<float>(value * scale);                 // fmul qword; fstp dword
    clItemBase__build_billboard_pose(self, self->field_7C, arg_8, arg_C,
                    f_10, f_14, f_18, f_1C, &self->scale_AC);           // call 0x6d4670
}
// ---------------------------------------------------------------------------
// 006F6610 race_state_update_006F6610   [summarized]
// difficulty hard; lifted body 462 lines; this=ebx; 5 field
// offsets; 9 branches; 0 indirect dispatches.
// direct calls: race_state_table_lookup, KEEP_security_check_cookie
// guest globals: A57ABC,A7CE00,A7CE14,A7CE28,A7D418,A7D42C,A7D684,A7D6AC,A7D710,A7D774,A7D850,A7D864,A7D878,A7D88C,A7D968,A7D97C,A7D990,EAEE5C
// Lifted body: lift/006F6610.c   facts: notes/facts/006F6610.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00723190 effect__member_00723190   [summarized]
// difficulty hard; lifted body 206 lines; this=esi; 1 field
// offsets; 8 branches; 5 indirect dispatches.
// direct calls: std_string_assign, std_vector_string_insert_0047B370, uses_crt_0071B090, menu_selector_for_mode_00722A90, mem_copy_00723930, mem_copy_007239B0, helper_clMatchingScene_00855220, KEEP_security_check_cookie, memset
// guest globals: 90A646,943380,9433AC,94347C,943480,99CEA0,9B2A28,A57ABC,EAF02C,EC2A20
// Lifted body: lift/00723190.c   facts: notes/facts/00723190.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00738740 effect_vector_grow_00738740   [summarized]
// difficulty hard; lifted body 177 lines; this=esi; 3 field
// offsets; 5 branches; 5 indirect dispatches.
// direct calls: vfx_cache_remove, gameeffect__00690940, uses_crt_00856EE0, length_error__vtable_init_008B2BC6
// guest globals: 943374,9434CC,943658,94365C,99C72C,A10168,A10178,EAB8A0,EAF02C
// Lifted body: lift/00738740.c   facts: notes/facts/00738740.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 007387EF effect_vector_reserve_007387EF   [summarized]
// difficulty medium; lifted body 110 lines; this=esi; 2 field
// offsets; 2 branches; 0 indirect dispatches.
// direct calls: effect_vector_grow_00738740, uses_crt_00856EE0, length_error__vtable_init_008B2BC6
// guest globals: 99C72C
// Lifted body: lift/007387EF.c   facts: notes/facts/007387EF.md
// ---------------------------------------------------------------------------
// 007448F0 - dispatch one handler from a 20x4 table of guest function
// pointers, selected as table[row][column] (index = column + row*4).
// The 80-entry table is built on the stack; every entry is reproduced below
// exactly as the lift stores it (rows of four, repeating row default 0x742450).
// When the singleton at [0xEAD0B0] exists its byte at +0x44A6 is cleared, then
// the selected handler is called with ECX = [object+0x2524] and no stack
// arguments (the lift pushes nothing).
// @lift 007448F0
// @this none
// @branches 1
// @indirect 1
// @delegatedGlobals 0x741B70 0x741CE0 0x741E40 0x741FC0 0x742150 0x7422B0 0x742450 0x742460 0x7425E0 0x742760 0x7428E0 0x742A60 0x742BE0 0x742D60 0x742E20 0x742ED0 0x742FA0 0x743090 0x743180 0x743270 0x743340 0x743410 0x7434F0 0x7435C0 0x743690 0x743770 0x743850 0x743930 0x743A10 0x743AF0 0x743BD0 0x743CB0 0x743D80 0x743E50 0x743F20 0x743FF0 0x7440B0 0x744170 0x744240 0x744320 0x7443F0 (handler addresses stored in the table; all auto-named)
void effect__helper_007448F0(uint32_t object, uint32_t row, uint32_t column)
{
    uint32_t handlerTable[80] = {
        // row 0
        0x00741B70u, 0x00741CE0u, 0x00741E40u, 0x00742450u,
        // row 1
        0x00741FC0u, 0x00742150u, 0x007422B0u, 0x00742450u,
        // row 2
        0x00742460u, 0x007425E0u, 0x00742760u, 0x00742450u,
        // row 3
        0x007428E0u, 0x00742A60u, 0x00742BE0u, 0x00742450u,
        // row 4
        0x00742D60u, 0x00742E20u, 0x00742ED0u, 0x00742450u,
        // row 5
        0x00742FA0u, 0x00743090u, 0x00743180u, 0x00742450u,
        // row 6
        0x00743270u, 0x00743340u, 0x00743410u, 0x00742450u,
        // row 7
        0x007434F0u, 0x007435C0u, 0x00743690u, 0x00742450u,
        // row 8
        0x00743770u, 0x00743850u, 0x00743930u, 0x00742450u,
        // row 9
        0x00743A10u, 0x00743AF0u, 0x00743BD0u, 0x00742450u,
        // row 10
        0x00743CB0u, 0x00743CB0u, 0x00743E50u, 0x00743CB0u,
        // row 11
        0x00743D80u, 0x00743D80u, 0x00743F20u, 0x00743D80u,
        // row 12
        0x00744170u, 0x00744170u, 0x00744240u, 0x00744170u,
        // row 13
        0x00744320u, 0x00744320u, 0x007443F0u, 0x00744320u,
        // row 14
        0x00742D60u, 0x00742E20u, 0x00742ED0u, 0x00742450u,
        // row 15
        0x00742FA0u, 0x00743090u, 0x00743180u, 0x00742450u,
        // row 16
        0x00743FF0u, 0x00743FF0u, 0x00743FF0u, 0x00743FF0u,
        // row 17
        0x007440B0u, 0x007440B0u, 0x007440B0u, 0x007440B0u,
        // row 18
        0x00743770u, 0x00743770u, 0x00743770u, 0x00743770u,
        // row 19
        0x00743A10u, 0x00743A10u, 0x00743A10u, 0x00743A10u,
    };
    uint32_t ecxArg = *reinterpret_cast<uint32_t *>(object + 0x2524); // 00744B85: mov ecx, [eax+0x2524]
    uint32_t index = column + row * 4;            // 00744B6F: lea edx, [ecx + eax*4]
    if (g_PSCENEROOT != 0)                        // 00744B77: test eax, eax
        *reinterpret_cast<uint8_t *>(g_PSCENEROOT + 0x44A6) = 0; // 00744B7B: mov byte ptr [eax+0x44a6], 0
    using Handler = void (*)(uint32_t);
    reinterpret_cast<Handler>(handlerTable[index])(ecxArg); // 00744B92: call edx
}
// ---------------------------------------------------------------------------
// 00769910 SimpleShadow__create   [summarized]
// difficulty medium; lifted body 174 lines; this=edi; 10 field
// offsets; 3 branches; 21 indirect dispatches.
// direct calls: effect__member_00769AC0, d3dx10_effect_create_from_file, KEEP_security_check_cookie
// guest globals: 99CB2C,99CB54,9F5D98,9F5DAC,9F5DB4,9F5DB8,9F5DC0,9F5DC8,9F5DD0,9F5DDC,9F5DEC,A57ABC,EABAA8
// Lifted body: lift/00769910.c   facts: notes/facts/00769910.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 00769AC0 effect__member_00769AC0   [summarized]
// difficulty medium; lifted body 204 lines; this=eax; 12 field
// offsets; 3 branches; 4 indirect dispatches.
// direct calls: KEEP_security_check_cookie
// guest globals: 94677C,9915B0,A57ABC,EABAA8
// Lifted body: lift/00769AC0.c   facts: notes/facts/00769AC0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 0076BC90 clTireTrace__create   [summarized]
// difficulty medium; lifted body 207 lines; this=ecx; 7 field
// offsets; 2 branches; 12 indirect dispatches.
// direct calls: d3dx10_effect_create_from_file, KEEP_security_check_cookie, memset
// guest globals: 99CB2C,99CB54,99CB60,99CFF8,99F734,99F8DC,9F5DFC,9F5E10,A57ABC,EABAA8
// Lifted body: lift/0076BC90.c   facts: notes/facts/0076BC90.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 0076C760 clTireTraceNml__create   [summarized]
// difficulty medium; lifted body 230 lines; this=ecx; 7 field
// offsets; 2 branches; 12 indirect dispatches.
// direct calls: d3dx10_effect_create_from_file, KEEP_security_check_cookie, memset
// guest globals: 99CB2C,99CB54,99CB60,99CFF8,99D000,99D008,99D010,99F734,99F8DC,9F5E10,9F5E4C,A57ABC,EABAA8
// Lifted body: lift/0076C760.c   facts: notes/facts/0076C760.md
// ---------------------------------------------------------------------------
// 0076E260 - push a float into up to three parameter objects of the slot set
// at [eax+0x48]. Original ABI: the set object in EAX, the float at [ebp+8].
// Slot +0x08 (only when byte +0x19 is set) receives vtable[0x10] with
// (float, 0); objects +0x00 and +0x04 receive vtable[0x28] with (float).
// The pushed object register is overwritten by the float in place, so each
// callee sees the object in ECX and the float on the stack.
// @lift 0076E260
// @this none
// @branches 5
// @indirect 3
void effect_param_dispatch_float_0076E260(EffectParamSet *set, float value)
{
    EffectParamSlot *slot = reinterpret_cast<EffectParamSlot *>(set->field_48);  // +0x48
    if (!slot)
        return;

    if (slot->flag_19 && slot->object_08) {      // cmp byte [esi+0x19], 0 / cmp [esi+8], 0
        D3D10EffectVariable *obj = reinterpret_cast<D3D10EffectVariable *>(slot->object_08);
        void **vtable = *reinterpret_cast<void ***>(obj);
        using Fn = void (*)(void *, float, uint32_t);
        reinterpret_cast<Fn>(vtable[0x10 / 4])(obj, value, 0);   // call [edx+0x10]
    }
    if (slot->object_00) {                      // cmp [esi], 0
        D3D10EffectVariable *obj = reinterpret_cast<D3D10EffectVariable *>(slot->object_00);
        void **vtable = *reinterpret_cast<void ***>(obj);
        using Fn = void (*)(void *, float);
        reinterpret_cast<Fn>(vtable[0x28 / 4])(obj, value);      // call [edx+0x28]
    }
    if (slot->object_04) {                      // cmp [esi+4], 0
        D3D10EffectVariable *obj = reinterpret_cast<D3D10EffectVariable *>(slot->object_04);
        void **vtable = *reinterpret_cast<void ***>(obj);
        using Fn = void (*)(void *, float);
        reinterpret_cast<Fn>(vtable[0x28 / 4])(obj, value);      // call [edx+0x28]
    }
}
// ---------------------------------------------------------------------------
// 007B6F50 effect__member_007B6F50   [summarized]
// difficulty hard; lifted body 165 lines; this=ebx; 5 field
// offsets; 5 branches; 2 indirect dispatches.
// direct calls: msg_invalid_string_position_004047D0, helper_clTestModeMenuEventCheck_00483E50, state_machine_set_00773940, clResultChallengeClearAnimation__tick_007B85B0, log_enabled, log_printf_va
// guest globals: 943180,9431C0,9FC3F0,9FC428,9FC43C,9FC454,9FC468,9FC478,9FC490,9FC4A8,EAEE6C,EC2A0C,EC2A28,EC3738
// Lifted body: lift/007B6F50.c   facts: notes/facts/007B6F50.md
// ---------------------------------------------------------------------------
// 007E1EC0 - effect update step. Calls slot 8 of the callback embedded at
// +0x64 of the object at +0xC0 with id 0x60378038; when the answer is 2 or 4
// it marks the singleton at [0xEAEE6C] (+0x1C -> +0x3C = 2), sends four
// (id, value) pairs through slot 5 of the callbacks at +0xC8 / +0xC0 and
// resets its own state to "4, weight 0, flag 1".
// @lift 007E1EC0
// @this ecx
// @class EffectUpdateView
// @delegated 0x64 0x3C
// @branches 2
// @indirect 5
// NOTE: ecx is reloaded with two other objects before the 0x64 / 0x3C
// accesses (the embedded callback and the singleton inner object), which is
// why they are declared delegated rather than as members of this class.
void effect_update_step(EffectUpdateView *self)
{
    int result = self->field_C0->callback_64.slot_08(0x60378038); // mov edx, [eax+0x20]; call edx
    if (result != 2 && result != 4)          // cmp al, 2 / cmp al, 4
        return;
    reinterpret_cast<EffectSingleton *>(g_EAEE6C)->field_1C->field_3C = 2; // mov ecx, [eax+0x1c]; mov [ecx+0x3c], 2
    EffectCallbackHost *host = self->field_C8;
    host->callback_64.slot_05(0x24EC03C3, 2);  // mov eax, [edx+0x14]; call eax
    host->callback_64.slot_05(0xBAB4304B, 0);  // push 0
    self->field_C0->callback_64.slot_05(0xE4C10579, 2);
    self->field_C0->callback_64.slot_05(0xA95C6965, 2);
    self->field_C0->byte_B5 = 0;               // mov byte ptr [ebx + 0xb5], 0
    self->field_DC = 0.0f;                     // fldz; fstp [esi + 0xdc]
    self->field_D8 = 4;                       // mov dword ptr [esi + 0xd8], 4
    self->field_E0 = 1;                       // mov byte ptr [esi + 0xe0], 1
}
// ---------------------------------------------------------------------------
// 00835E20 Polygon2D__create   [summarized]
// difficulty medium; lifted body 196 lines; this=esi; 11 field
// offsets; 1 branches; 21 indirect dispatches.
// direct calls: d3dx10_effect_create_from_file, KEEP_security_check_cookie
// guest globals: 99CB2C,99CB54,99CB60,99CFF8,99F734,99F8DC,A10240,A10254,A10260,A1026C,A1027C,A10288,A10298,A102A4,A102B0,A57ABC,EABAA8
// Lifted body: lift/00835E20.c   facts: notes/facts/00835E20.md
// ---------------------------------------------------------------------------
// 00838940 - d3dx10_effect_create_from_file: build a path, force the .cfx
// extension, and create the effect through the D3DX-style entry point.
//
// ABI (from the lift): no this. ECX holds a source string at entry; one stack
// argument at [ebp+8] is forwarded to the create call; ret (caller cleans).
//
// Behaviour:
//   - if g_EABAA8 is null, return 0 (00838977-8A);
//   - a GuestString is built from ECX (strlen loop + std_string_assign), then
//     effect__helper_00866E40 resolves it into a second GuestString with ECX
//     as the destination (008389AD-D5);
//   - the resolved characters are copied into the 0x103-byte path buffer
//     through [0x943470] (dst, src, 0x103) (008389F3);
//   - both strings are released through [0x943480], decrementing the live
//     block counter [0xEAF02C] (008389FF-8A4C);
//   - the last '.' of the path is located; when the extension is longer than
//     three characters, ".cfx" (0xA10388) is written over it through
//     [0x943358] and the success (return 0) sets the flag [ebp-0x14D]
//     (00838A55-98);
//   - flags = flag ? 0x802 : 0x800, then the create call through [0x94377C]
//     is made with twelve pushed arguments in this order (last pushed first):
//       path, 0, 0, [ebp+8], flags, 0, g_EABAA8, 0, 0,
//       &effectOut, &errorBlob?, &extra
//     (00838AB1-AE1);
//   - the result is the HRESULT-style test: hr < 0 returns 0, otherwise the
//     effect pointer [ebp-0x154] (00838AE7-F3).
//
// LIKELY: [0x94377C] is the D3DX10 effect creation entry point and
// [0x943358]/[0x943470] are CRT copy helpers; their exact identities are not
// established. The SEH frame (scope table g_8FDA3B, cookie g_A57ABC) is
// compiler-generated and not reconstructed.
//
// @lift 00838940
// @this none
// @branches 12
// @indirect 5
uint32_t d3dx10_effect_create_from_file(const char *ecxPath, const char *stackArg)
{
    // SEH frame: fs:[0] chain, scope table g_8FDA3B, state dword [ebp-4].
    if (!g_EABAA8)                                             // 00838984-86
        return 0;                                              // 00838988-8A

    char path[0x104];                                          // [ebp-0x114], 0x103 usable
    GuestString name;                                          // [ebp-0x130]
    name.capacity_14 = 0xF;                                     // 00838997
    name.size_10 = 0;                                           // 008389A1
    name.buffer_0[0] = 0;                                       // 008389A7

    const char *end = ecxPath;
    while (*end)                                               // 008389B0-B5
        ++end;
    std_string_assign(&name, ecxPath, static_cast<uint32_t>(end - ecxPath)); // 008389C1

    GuestString resolved;                                      // [ebp-0x14C]
    GuestString *const r = effect__helper_00866E40(&resolved, &name); // 008389D5: ECX = &resolved
    const char *const chars = r->capacity_14 < 0x10
        ? r->buffer_0
        : *reinterpret_cast<char *const *>(r->buffer_0);        // 008389DA-E6
    reinterpret_cast<uint32_t (*)(char *, const char *, uint32_t)>(g_943470)(
        path, chars, 0x103);                                    // 008389F3

    if (resolved.capacity_14 >= 0x10) {                         // 00838A02
        --g_liveBlockCount;                                    // 00838A10
        reinterpret_cast<void (*)(void *)>(g_freeFn_943480)(resolved.buffer_0); // 00838A17
    }
    resolved.capacity_14 = 0xF;                                // 00838A1C
    resolved.size_10 = 0;                                      // 00838A26
    resolved.buffer_0[0] = 0;                                  // 00838A2C

    if (name.capacity_14 >= 0x10) {                             // 00838A32
        --g_liveBlockCount;                                    // 00838A40
        reinterpret_cast<void (*)(void *)>(g_freeFn_943480)(name.buffer_0); // 00838A47
    }

    // 00838A4C-98: force the ".cfx" extension when the current one is longer
    // than three characters.
    int32_t length = 0;
    while (path[length])                                       // 00838A55-5A
        ++length;
    bool forcedCfx = false;                                    // [ebp-0x14D]
    int32_t dot = length - 1;                                   // 00838A5E
    if (dot >= 0) {
        while (path[dot] != '.') {                              // 00838A67-71
            if (--dot < 0)
                break;
        }
        if (dot >= 0 && length - dot > 3) {                     // 00838A75-7A
            const uint32_t copyResult =
                reinterpret_cast<uint32_t (*)(char *, const char *, uint32_t)>(g_943358)(
                    path + dot, reinterpret_cast<const char *>(g_A10388), 4); // 00838A8B
            if (copyResult == 0)                                // 00838A94-96
                forcedCfx = true;                              // 00838A98
        }
    }

    const uint32_t flags = forcedCfx ? 0x802 : 0x800;           // 00838A9F-AB1

    uint32_t extra1 = 0;                                       // [ebp-0x164]
    uint32_t extra2 = 0;                                       // [ebp-0x15C]
    uint32_t effectOut = 0;                                     // [ebp-0x154]
    const int32_t hr =
        reinterpret_cast<int32_t (*)(const char *, uint32_t, uint32_t, const char *,
                                     uint32_t, uint32_t, uintptr_t, uint32_t, uint32_t,
                                     uint32_t *, uint32_t *, uint32_t *)>(g_94377C)(
            path, 0, 0, stackArg, flags, 0, g_EABAA8, 0, 0,
            &effectOut, &extra2, &extra1);                      // 00838AE1

    KEEP_security_check_cookie();                               // 00838B0C, cookie g_A57ABC
    return hr < 0 ? 0 : effectOut;                              // 00838AE7-F3
}
// 00838B20 - xelib::clEffectBase constructor (vtable 0x00A10394).
// Original ABI: this in EDX (the caller passes it in ecx as well).
// It clears the owned pointers, zeroes the three effect tables (0x80 entries
// each) and marks the layer index empty (-1).
// @lift 00838B20
// @this edx
// @class XelibClEffectBase
// @branches 1
// @indirect 0
void clEffectBase__ctor(XelibClEffectBase *self)
{
    self->field_08 = 0;                          // +0x08
    self->field_04 = 0;                          // +0x04
    self->field_010 = 0;                         // +0x10
    self->field_014 = 0;                         // +0x14

    self->vtable = reinterpret_cast<void *>(kVtableClEffectBase);  // +0x00
    self->current_layer = -1;                    // +0x0C

    for (int i = 0; i < 0x80; ++i)                // rep stosd at +0x18
        self->flat_effects[i] = nullptr;          // +0x18 + 4*i
    self->flat_layer = nullptr;                  // +0x218

    for (int i = 0; i < 0x80; ++i) {
        self->table_21C[i] = 0;                   // +0x21C + 4*i
        for (int j = 0; j < 0x80; ++j)            // rep stosd at +0x41C + i*0x200
            self->layer_effects[i * 0x80 + j] = nullptr;
        self->layers[i] = nullptr;               // +0x1041C + 4*i
    }
    self->field_1061C = 0;                       // +0x1061C
}
// 00838BC0 - clEffectBase::get_pass_desc. this in ECX (moved to ESI), two
// stack arguments: an output pointer at [ebp+8] and an index at [ebp+0xC]
// (ret 8). Resolves the pass and the layer for the index (the flat tables at
// +0x18/+0x218 when the current layer is negative, the layered ones at
// +0x41C/+0x1041C otherwise), returns E_FAIL when either is null, asks the
// renderer for the layer, then the pass for an 8-byte descriptor and stores
// its second dword into the output.
// @lift 00838BC0
// @this ecx
// @class XelibClEffectBase
// @branches 6
// @indirect 3
uint32_t clEffectBase__get_pass_desc(XelibClEffectBase *self, uint32_t *out, int32_t index)
{
    uint32_t renderer = g_EABAA8;           // mov ebx, dword ptr [0xeabaa8]
    if (!renderer)                         // test ebx, ebx
        return 0x80004005;                 // E_FAIL
    if (index == -1)                       // cmp eax, -1
        reinterpret_cast<EffectShadowVtable *>(self->vtable)->slot_28(self); // call [eax + 0x28]
    void *pass;
    if (self->current_layer < 0)            // test ecx, ecx; jns
        pass = self->flat_effects[index];   // mov edi, [esi + eax*4 + 0x18]
    else
        pass = self->layer_effects[(self->current_layer << 7) + index]; // mov edi, [esi + edx*4 + 0x41c]
    void *layer;
    if (self->current_layer < 0)            // jns 0x838c18
        layer = self->flat_layer;           // mov ecx, [esi + 0x218]
    else
        layer = self->layers[self->current_layer]; // mov ecx, [esi + ecx*4 + 0x1041c]
    if (!pass || !layer)                   // test edi, edi / test ecx, ecx
        return 0x80004005;                 // E_FAIL
    reinterpret_cast<EffectRendererVtable *>(*reinterpret_cast<uint32_t *>(renderer))->slot_2C(
        renderer, reinterpret_cast<uint32_t>(layer)); // call [eax + 0x2c]
    uint32_t desc[2];                      // [ebp - 0xc], [ebp - 8]
    reinterpret_cast<EffectPassVtable3 *>(*reinterpret_cast<uint32_t *>(pass))->slot_4(
        pass, desc);                       // call [edx + 4]
    *out = desc[1];                        // mov dword ptr [edx], eax
    return 0;
}
// 00838C60 - resolve a pass entry and prepare it. this in ECX, two stack
// arguments ([ebp+8] forwarded to the pass, [ebp+0xC] the pass index; -1
// asks the vtable slot at +0x28 for the index). The entry comes from the
// flat table when current_layer < 0, else from the per-layer table. Returns
// E_FAIL (0x80004005) when the entry is missing, 0 otherwise.
// @lift 00838C60
// @this ecx
// @class XelibClEffectBase
// @branches 3
// @indirect 3
int32_t clEffectBase__get_pass(XelibClEffectBase *self, void *arg, int32_t index)
{
    uint32_t slot;
    if (index == -1) {
        void **vtable = *reinterpret_cast<void ***>(self);          // [esi]
        using Fn = uint32_t (*)(void *);
        slot = reinterpret_cast<Fn>(vtable[0x28 / 4])(self);        // call [eax+0x28], ecx = self
    } else {
        slot = static_cast<uint32_t>(index);
    }

    void *entry;
    if (self->current_layer < 0)                                   // +0x0C
        entry = self->flat_effects[slot];                           // +0x18 + slot*4
    else
        entry = self->layer_effects[self->current_layer * 0x80 + slot];  // +0x41C

    if (!entry)
        return static_cast<int32_t>(0x80004005);                    // E_FAIL

    void **vtable = *reinterpret_cast<void ***>(entry);
    using PrepareFn = void *(*)(void *, void *);
    void *pass = reinterpret_cast<PrepareFn>(vtable[0x10 / 4])(entry, arg);  // call [eax+0x10]

    void **passVtable = *reinterpret_cast<void ***>(pass);          // ecx = [eax]
    using SetFn = void (*)(void *, uint32_t);
    reinterpret_cast<SetFn>(passVtable[0x1C / 4])(pass, 0);         // call [ecx+0x1C]
    return 0;
}
// 0083F400 - queries whether a recorded render state is active.
// Reads byte +0x2F6 of a singleton first (returned as-is when set), else the
// +0x398 pointer: non-null answers true, otherwise a chain of five
// sub-queries decides. The byte at [0xA5C33F] guards debug printing through
// the pointers at [0x943170] / [0x94316C] with the stream at [0xEABAAC].
// @lift 0083F400
// @this -
// @branches 13
// @indirect 6
bool effect_record_state_query_0083F400()
{
    uint32_t state = lazy_singleton_getter();      // call 0x83afa0
    if (g_A5C33F)                                 // cmp byte ptr [0xa5c33f], 0
        reinterpret_cast<void (*)(uint32_t)>(g_943170)(g_EABAAC); // call [0x943170]
    uint8_t flag = reinterpret_cast<EffectSceneStateView *>(state)->byte_2F6; // mov bl, [esi + 0x2f6]
    if (g_A5C33F)
        reinterpret_cast<void (*)(uint32_t)>(g_94316C)(g_EABAAC); // call [0x94316c]
    state = lazy_singleton_getter();               // call 0x83afa0
    if (flag)                                     // test bl, bl
    {
        if (g_A5C33F)
            reinterpret_cast<void (*)(uint32_t)>(g_943170)(g_EABAAC);
        flag = reinterpret_cast<EffectSceneStateView *>(state)->byte_2F5; // mov bl, [esi + 0x2f5]
        if (g_A5C33F)
            reinterpret_cast<void (*)(uint32_t)>(g_94316C)(g_EABAAC);
        return flag != 0;                         // mov al, bl
    }
    if (g_A5C33F)
        reinterpret_cast<void (*)(uint32_t)>(g_943170)(g_EABAAC);
    uint32_t target = reinterpret_cast<EffectSceneStateView *>(state)->field_398; // mov esi, [esi + 0x398]
    if (g_A5C33F)
        reinterpret_cast<void (*)(uint32_t)>(g_94316C)(g_EABAAC);
    if (target)                                   // test esi, esi
        return true;                              // jne 0x83f4f2
    if (get_field_0x39C(lazy_singleton_getter())) return true; // call 0x83aa50
    if (clItemBananaTrain__helper_0083AA90(lazy_singleton_getter())) return true; // call 0x83aa90
    if (get_field_0x3AC(lazy_singleton_getter())) return true; // call 0x83ab50
    if (get_field_0x3A4(lazy_singleton_getter())) return true; // call 0x83aad0
    if (get_field_0x3A8(lazy_singleton_getter())) return true; // call 0x83ab10
    return false;                                 // xor? eax stays 0
}
// ---------------------------------------------------------------------------
// 00840A10 effect__lock_update   [summarized]
// difficulty hard; lifted body 228 lines; this=eax; 7 field
// offsets; 6 branches; 14 indirect dispatches.
// direct calls: set_field_0x180_00838F30, set_field_0x184_00838F70, get_field_0x184_00838FB0, set_field_0x18C, lazy_singleton_getter, KEEP_security_check_cookie
// guest globals: 94316C,943170,99CE90,A57ABC,A5C33F,EABAAC
// Lifted body: lift/00840A10.c   facts: notes/facts/00840A10.md
// ---------------------------------------------------------------------------
// 00847560 - selector-driven field copy: selector 1/2/3 picks +0x10/+0x14/
// +0x18 of the object, anything else returns immediately. The picked value
// is first offered to the global render object at [0xEABAA8] through its
// vtable slot 0x74, then stored at +0x9C.
// The original ABI has this in ESI.
// @lift 00847560
// @this esi
// @class EffectSelectorView
// @branches 4
// @indirect 1
void effect__helper_00847560(EffectSelectorView *self, uint32_t selector)
{
    void *value;
    switch (selector) {
    case 1: value = self->field_10; break;   // +0x10
    case 2: value = self->field_14; break;   // +0x14
    case 3: value = self->field_18; break;   // +0x18
    default: return;
    }

    if (g_EABAA8) {
        void **vtable = *reinterpret_cast<void ***>(&g_EABAA8);
        using Fn = void (*)(void *, void *);
        reinterpret_cast<Fn>(vtable[0x74 / 4])(reinterpret_cast<void *>(g_EABAA8), value);
    }
    self->field_9C = value;                  // +0x9C
}
// ---------------------------------------------------------------------------
// 00848240 PositionColor3D__create   [summarized]
// difficulty medium; lifted body 130 lines; this=ecx; 6 field
// offsets; 1 branches; 11 indirect dispatches.
// direct calls: d3dx10_effect_create_from_file, KEEP_security_check_cookie
// guest globals: 99CB2C,99CB54,99CFF8,99F864,99F86C,99F874,99F8DC,A11014,A57ABC,EABAA8
// Lifted body: lift/00848240.c   facts: notes/facts/00848240.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 0085BD60 effect__helper_0085BD60   [summarized]
// difficulty medium; lifted body 133 lines; this=none; 0 field
// offsets; 4 branches; 0 indirect dispatches.
// direct calls: effect__helper_0085BE40
// guest globals: -
// Lifted body: lift/0085BD60.c   facts: notes/facts/0085BD60.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 0085C1D0 collision_capsule_intersect   [summarized]
// difficulty hard; lifted body 306 lines; this=ebx; 6 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: fn_3_component_vector_arithmetic_0040F960, fn_3_component_vector_add_0040F9C0, fn_3_component_vector_subtract_00410140, vec3_negate_out, helper_clHitObjectBase_0064B2E0, mem_copy_0064B370, collision_record_init, collision_capsule_closest_point, copy_30h_record, single_call_00837BC0_00849D50, KEEP_security_check_cookie, thunk_rtdynamiccast_008F1CD2
// guest globals: A182A0,A57ABC,AA4B2C,AA4B50
// Lifted body: lift/0085C1D0.c   facts: notes/facts/0085C1D0.md
// ---------------------------------------------------------------------------
// 0085CEB0 - constant-false predicate: `xor eax, eax; ret 4`. One stack
// argument is popped, the object is not touched (catalog:
// clEffectBase::predicate_false).
// @lift 0085CEB0
// @this none
// @branches 0
// @indirect 0
int clEffectBase__predicate_false(void *self, uint32_t arg)
{
    (void)self;
    (void)arg;
    return 0;
}
// ---------------------------------------------------------------------------
// 00861BA0 effect__member_00861BA0   [summarized]
// difficulty hard; lifted body 425 lines; this=ebx; 28 field
// offsets; 35 branches; 8 indirect dispatches.
// direct calls: effect__helper_00847560, mem_copy_0085DB10, get_field_0x310_00864420, effect__helper_00864750, clSkinMeshTest__helper_008647B0, get_chain_00864920, KEEP_security_check_cookie
// guest globals: A57ABC,EABAA8,EAF49C
// Lifted body: lift/00861BA0.c   facts: notes/facts/00861BA0.md
// ---------------------------------------------------------------------------
// 00864420 - two-level signed-index lookup: index in ESI, object in ECX.
// The slot count at +0x310 selects an 8-byte {table, values} pair at +0x3E0;
// table[index] is a signed row id into values[]. Every bound is checked and
// 0 is returned on any miss (the table pointers are tested for null, the ids
// for sign). Only +0x310 and the +0x3E0 pair are proven about the object.
// @lift 00864420
// @this ecx
// @class EffectLookupTable
// @branches 5
// @indirect 0
uint32_t get_field_0x310_00864420(EffectLookupTable *self, int32_t index)
{
    if (index < 0)                                   // jns
        return 0;
    int32_t slot = self->count_310;                   // +0x310
    if (slot < 0)                                    // js
        return 0;
    void *table = self->entries_3E0[slot].table;      // +0x3E0 + slot*8
    if (!table)                                      // je
        return 0;
    void *values = self->entries_3E0[slot].values;    // +0x3E4 + slot*8
    if (!values)                                     // je
        return 0;
    int32_t row = static_cast<int32_t *>(table)[index];
    if (row < 0)                                     // js
        return 0;
    return static_cast<uint32_t *>(values)[row];
}
// 00864750 - two-level signed-index lookup (12-byte entry form). Index in
// ESI, object in EDX, mask at [ebp+8] (`ret 4`). The slot count at +0x314
// selects a {table, values, mask} triple at +0x420; mask[index] must be
// non-zero after ANDing with the argument, table[index] is a signed row id
// into values[]. 0 is returned on any miss.
// @lift 00864750
// @this edx
// @class EffectLookupTable3
// @branches 7
// @indirect 0
uint32_t effect__lookup_00864750(int32_t index, EffectLookupTable3 *self, uint32_t mask)
{
    if (index < 0)                                   // jns
        return 0;
    int32_t slot = self->count_314;                   // +0x314
    if (slot < 0)                                    // js
        return 0;
    EffectLookupEntry3 *entry = &self->entries_420[slot];   // +0x420 + slot*12
    if (!entry->table)                                // je
        return 0;
    if (!entry->values)                               // je
        return 0;
    if (!entry->mask)                                 // je
        return 0;
    if ((static_cast<uint32_t *>(entry->mask)[index] & mask) == 0)   // test/je
        return 0;
    int32_t row = static_cast<int32_t *>(entry->table)[index];
    if (row < 0)                                     // js
        return 0;
    return static_cast<uint32_t *>(entry->values)[row];
}
// ---------------------------------------------------------------------------
// 008699D0 effect__record_clear   [summarized]
// difficulty hard; lifted body 231 lines; this=none; 0 field
// offsets; 10 branches; 0 indirect dispatches.
// direct calls: factory_ready_check, effect_record_state_query_0083F300, effect_record_state_query_0083F400, effect_singleton_init_00869C80, effect__helper_0086B420, effect__helper_0086B5D0, display_manager_get_0086CA00, effect__helper_0086E390, effect__helper_0086E4A0, effect__helper_00870940, effect_desc_init_00870A30, KEEP_security_check_cookie, memset
// guest globals: A57ABC
// Lifted body: lift/008699D0.c   facts: notes/facts/008699D0.md
// ---------------------------------------------------------------------------
// 00869C80 - lazy singleton accessor for [0xEAF584].
// First call: sets bit 0 of [0xEC5B70], allocates 0x64 bytes (operator new
// 0x830CA0), runs the constructor 0x869D10 on the block (its EAX result is
// what gets stored), and registers the destructor with atexit (0x8C6AED).
// Then, when the singleton exists but its first byte is still 0, two values
// are produced by 0x83B6A0 and consumed by 0x869E30. Returns the singleton.
// @lift 00869C80
// @this none
// @branches 5
// @indirect 0
uint32_t *effect_singleton_init_00869C80()
{
    if (!(g_EC5B70 & 1)) {                       // test byte [0xEC5B70], 1
        g_EC5B70 |= 1;                          // or dword [0xEC5B70], eax
        if (!g_EAF584) {                        // cmp [0xEAF584], 0
            uint32_t *created = static_cast<uint32_t *>(operator_new(0x64));   // 0x830CA0
            if (created)
                created = effect__helper_00869D10(created);                    // 0x869D10
            g_EAF584 = reinterpret_cast<uintptr_t>(created);   // [0xEAF584] = eax
        }
        atexit(&g_942DB0);                      // 0x8C6AED, destructor address
    }

    uint32_t *object = reinterpret_cast<uint32_t *>(g_EAF584);
    if (!object)
        return object;
    if (*reinterpret_cast<uint8_t *>(object) != 0)   // cmp byte [eax], 0
        return object;

    uint32_t valueA, valueB;                     // [ebp-8], [ebp-4]
    clSkinMeshTest__member_0083B6A0(&valueA, &valueB);   // 0x83B6A0
    effect__member_00869E30(valueA, valueB);             // 0x869E30
    return reinterpret_cast<uint32_t *>(g_EAF584);
}
// ---------------------------------------------------------------------------
// 00869E30 effect__member_00869E30   [summarized]
// difficulty hard; lifted body 471 lines; this=ebx; 11 field
// offsets; 20 branches; 23 indirect dispatches.
// direct calls: lazy_singleton_getter, d3d9_create_interface, effect__helper_0086A4A0, effect__helper_0086ACB0, effect__helper_0086AEF0, uses_crt_0086F7F0, uses_crt_0086F8A0, KEEP_security_check_cookie
// guest globals: 86AEA0,90840B,94316C,943170,9431EC,943300,943318,943374,943384,9433D4,943480,9434CC,943658,94365C,A10168,A10178,A11E08,A57ABC,A5C33F,EAB8A0,EABAAC,EAF02C,EAF584
// Lifted body: lift/00869E30.c   facts: notes/facts/00869E30.md
// ---------------------------------------------------------------------------
// 0086A710 - register one effect entry per (owner element, constant, pass).
// Three stack arguments (ret 0xC): source [ebp+8], manager [ebp+0xc], owner
// [ebp+0x10]; the mask object arrives in ECX. For every element of the
// owner's array the function walks the six-entry constant table {0x15, 0x16,
// 0x23, 0x17, 0x19, 0x18} twice: the source object's vtable slots +0x24
// (always) and +0x28 (when the source flag at +0x10 is set), plus the source
// callback at +0x8, are asked first. A 0x58-byte entry is then allocated,
// filled, registered through 0086AA60/0086AAF0/0086ABA0/0086AC40 and appended
// to the mask's array at +0x138 (count +0x13C, grown by 0086F8A0). Failed
// slots are freed through 0086A9B0 and the global free function; an
// allocation failure reports 0x58/count and returns E_OUTOFMEMORY after a
// message box.
// @lift 0086A710
// @this esi
// @class EffectJobView
// @branches 14
// @indirect 9
uint32_t effect__helper_0086A710(EffectSlotSource *source, EffectSlotManager *manager, EffectSlotOwner *owner, EffectSlotMask *mask)
{
    uint32_t cookie = g_A57ABC ^ reinterpret_cast<uint32_t>(source); // stack cookie: xor with ebp
    const uint32_t constants[6] = {0x15, 0x16, 0x23, 0x17, 0x19, 0x18}; // [ebp - 0x1c .. - 8]
    int32_t outer = 0;                  // [ebp - 0x34]
    if (owner->count_4 <= 0)            // 0086A766: cmp dword ptr [eax + 4], edi
    {
        KEEP_security_check_cookie(cookie); // 0086A94C
        return 0;                      // 0086A942: xor eax, eax
    }
    do
    {
        uint32_t element = owner->array_0[outer]; // 0086A770: mov eax, dword ptr [edx + ecx*4]
        for (int inner = 0; inner < 6; inner++) // 0086A929: jb 0x86a77d
        {
            uint32_t constant = constants[inner]; // 0086A77D: mov ecx, dword ptr [ebp + eax*4 - 0x1c]
            for (int pass = 0; pass < 2; pass++) // 0086A919: jl 0x86a789
            {
                if (pass == 0 && manager->count_654 == 0) // 0086A78B / 0086A796
                    continue;
                int32_t result = source->object_4->vtable_0->slot_24( // 0086A7BB: call eax
                    source->object_4, manager->field_0, mask->field_4, element,
                    constant, static_cast<uint32_t>(pass));
                if (result < 0)                // 0086A7BF: js 0x86a912
                    continue;
                if (source->flag_10 != 0)       // 0086A7C5: cmp byte ptr [ebx + 0x10], 0
                {
                    result = source->object_4->vtable_0->slot_28( // 0086A7F0: call eax
                        source->object_4, manager->field_0, mask->field_4, element,
                        0x80000, 3, constant);
                    if (result < 0)            // 0086A7F4: js 0x86a912
                        continue;
                }
                if (source->callback_8 != 0)    // 0086A7FF: je 0x86a827
                {
                    using CallbackFn = int32_t (*)(uint32_t target, uint32_t element, uint32_t constant, uint32_t pass, uint32_t arg);
                    if (!reinterpret_cast<CallbackFn>(source->callback_8)( // 0086A81D: call eax
                            reinterpret_cast<uint32_t>(mask) + 8, element, constant,
                            static_cast<uint32_t>(pass != 0), source->callback_arg_C))
                        continue;              // 0086A821: je 0x86a912
                }

                ++g_liveBlockCount;            // 0086A827: inc dword ptr [0xeaf02c]
                using AllocFn = void *(*)(uint32_t);
                EffectJobView *entry = reinterpret_cast<EffectJobView *>(
                    reinterpret_cast<AllocFn>(g_943374)(0x58)); // 0086A82F: call dword ptr [0x943374]
                if (entry == nullptr)          // 0086A83C: je 0x86a957
                {
                    reinterpret_cast<void (*)(uint32_t, uint32_t)>(g_94365C)(0, 0); // 0086A959
                    reinterpret_cast<void (*)(uintptr_t, uintptr_t, uint32_t, uint32_t)>(g_9434CC)( // 0086A972
                        g_EAB8A0, g_A10178, 0x58, g_liveBlockCount);
                    reinterpret_cast<uint32_t (*)(uint32_t, uintptr_t, uintptr_t, uint32_t)>(g_943658)( // 0086A98B
                        0, g_EAB8A0, g_A10168, 0x51000);
                    KEEP_security_check_cookie(cookie); // 0086A99E
                    return 0x8007000E;         // E_OUTOFMEMORY
                }
                auto release_entry = [&entry]() {
                    effect__helper_0086A9B0(entry); // 0086A8A7 / 0086A8F8: call 0x86a9b0 (effect_clear_job_blocks)
                    --g_liveBlockCount;        // 0086A8AC / 0086A8FD: dec dword ptr [0xeaf02c]
                    reinterpret_cast<void (*)(void *)>(g_freeFn_943480)(entry); // 0086A8B3 / 0086A904: call dword ptr [0x943480]
                };

                entry->array_14 = nullptr;     // 0086A848: mov dword ptr [esi + 0x14], edi
                entry->count_18 = 0;           // 0086A84B
                entry->field_1C = 0;           // 0086A84E
                entry->array_20 = nullptr;     // 0086A851
                entry->count_24 = 0;           // 0086A854
                entry->field_28 = 0;           // 0086A857
                entry->array_2C = nullptr;     // 0086A85A
                entry->count_30 = 0;           // 0086A85D
                entry->field_34 = 0;           // 0086A860
                entry->array_38 = nullptr;     // 0086A863
                entry->count_3C = 0;           // 0086A866
                entry->field_40 = 0;           // 0086A869
                entry->vector_44 = nullptr;    // 0086A86C
                entry->count_48 = 0;           // 0086A86F
                entry->field_4C = 0;           // 0086A872
                entry->field_0 = manager->field_0; // 0086A875 / 0086A877
                entry->field_4 = mask->field_4;    // 0086A879 / 0086A882
                entry->field_8 = element;          // 0086A88E
                entry->field_C = constant;         // 0086A891
                entry->field_10 = (pass != 0) ? 1 : 0; // 0086A88B / 0086A894
                effect__helper_0086AA60(entry, source); // 0086A897: call 0x86aa60 (effect_submit_items)
                effect__helper_0086AAF0(source);   // 0086A89D: call 0x86aaf0
                if (entry->count_24 == 0)       // 0086A8A2: cmp dword ptr [esi + 0x24], edi
                {
                    release_entry();          // 0086A8AC..B3
                    continue;                  // 0086A8BC: jmp 0x86a90f
                }
                effect__helper_0086ABA0(entry, source); // 0086A8BF: call 0x86aba0 (effect_process_jobs)
                effect__helper_0086AC40(       // 0086A8CA: call 0x86ac40
                    reinterpret_cast<EffectIterView *>(source),
                    reinterpret_cast<EffectMaskView *>(mask),
                    reinterpret_cast<EffectVectorView *>(entry));
                entry->field_54 = reinterpret_cast<uint32_t>(mask); // 0086A8D2
                entry->field_50 = manager->field_0; // 0086A8DB
                EffectArrayView2 *array = reinterpret_cast<EffectArrayView2 *>(
                    reinterpret_cast<uint8_t *>(mask) + 0x138); // 0086A8D5: add edi, 0x138
                int32_t capacity = array->count_13C + 1; // 0086A8DE / 0086A8E1
                if (static_cast<int32_t>(uses_crt_0086F8A0(static_cast<uint32_t>(capacity))) < 0) // 0086A8E2: call 0x86f8a0
                {
                    release_entry();          // 0086A8FD..904
                    continue;
                }
                static_cast<EffectJobView **>(array->array_138)[array->count_13C] = entry; // 0086A8F0
                array->count_13C++;           // 0086A8F3
            }
        }
        outer++;                           // 0086A935: inc ecx
    } while (outer < owner->count_4);      // 0086A939: cmp ecx, dword ptr [eax + 4]
    KEEP_security_check_cookie(cookie);     // 0086A94C
    return 0;                              // 0086A942: xor eax, eax
}
// 0086AA60 - submits every element of the array at +0x14 to a COM-style
// interface ([stack arg + 4], ret 4): slot +0x28 with (self, this->0, this->4,
// this->8, 2, 1, item), then on a non-negative result slot +0x30 with
// (self, this->0, this->4, this->8, this->0xC, item). A non-negative second
// result appends the item to the vector at +0x14 after growing it
// (0086F8A0, new count in EAX, vector in EDI).
// @lift 0086AA60
// @this esi
// @class EffectJobView
// @branches 5
// @indirect 2
void effect_submit_items(EffectJobView *self, EffectJobArg *arg)
{
    for (int32_t i = 0; i < self->count_18; i++)       // jle 0x86aae8 / jl 0x86aa76
    {
        uint32_t item = static_cast<uint32_t *>(self->array_14)[i]; // mov ebx, [eax + ecx*4]
        EffectComObj *com = arg->field_4;              // mov eax, [edi + 4]
        int32_t result = com->vtable_0->submit_28(com,
            reinterpret_cast<uint32_t>(com),          // push eax
            self->field_0,                            // push [esi]
            self->field_4,                            // push [esi + 4]
            self->field_8,                            // push [esi + 8]
            2,                                        // push 2
            1,                                        // push 1
            item);                                    // push ebx
        if (result < 0)                               // js 0x86aadb
            continue;
        result = com->vtable_0->submit_30(com,
            reinterpret_cast<uint32_t>(com),          // push eax
            self->field_0,                            // push [esi]
            self->field_4,                            // push [esi + 4]
            self->field_8,                            // push [esi + 8]
            self->field_C,                            // push [esi + 0xc]
            item);                                    // push ebx
        if (result < 0)                               // js 0x86aadb
            continue;
        int32_t index = self->count_18;               // mov eax, [esi + 0x18]; EDI = &vector
        int32_t grown = uses_crt_0086F8A0(index + 1);  // call 0x86f8a0
        if (grown < 0)                                // js 0x86aad8
            continue;
        static_cast<uint32_t *>(self->array_14)[index] = item; // mov [edx + ecx*4], ebx
        self->count_18++;                             // inc dword ptr [edi + 4]
    }
}
// 0086ABA0 - processes the cross product of two element arrays (+0x14 x
// +0x20) through a COM-style interface taken from [stack arg + 4]: for each
// pair it calls vtable slot +0x2C with (com object, this->0, this->4, item,
// this->0x10, entry, 0). Negative results append the {item, entry} pair to
// the vector at +0x44 after growing it (0086F950, new count in EAX).
// The stack argument is a single pointer (ret 4).
// @lift 0086ABA0
// @this esi
// @class EffectJobView
// @branches 6
// @indirect 1
void effect_process_jobs(EffectJobView *self, EffectJobArg *arg)
{
    for (int32_t i = 0; i < self->count_18; i++)       // jle 0x86ac29 / jl 0x86abb2
    {
        uint32_t item = static_cast<uint32_t *>(self->array_14)[i]; // mov edx, [eax + ecx*4]
        for (int32_t j = 0; j < self->count_24; j++)   // jle 0x86ac20 / jl 0x86abc5
        {
            uint32_t entry = static_cast<uint32_t *>(self->array_20)[j]; // mov ebx, [ecx + eax*4]
            EffectComObj *com = arg->field_4;          // mov eax, [edx + 4]
            int32_t result = com->vtable_0->process_2C(com,
                reinterpret_cast<uint32_t>(com),       // push eax
                self->field_0,                        // push [esi]
                self->field_4,                        // push [esi + 4]
                item,                                 // push [ebp - 4]
                self->field_10,                       // push [esi + 0x10]
                entry,                                // push ebx
                0);                                   // push 0
            if (result >= 0)                          // jns 0x86ac11
                continue;
            int32_t index = self->count_48;           // mov eax, [esi + 0x48]
            // vector at +0x44 is in EDI; EAX = new count and ECX is a leftover
            // vtable pointer, as in the original.
            int32_t grown = uses_crt_0086F950(index + 1);  // call 0x86f950
            if (grown < 0)                            // js 0x86ac11
                continue;
            self->vector_44[index].first = item;       // mov [eax + ecx*8], edx
            self->vector_44[index].second = entry;     // mov [eax + ecx*8 + 4], ebx
            self->count_48++;                         // inc dword ptr [edi + 4]
        }
    }
}
// 0086AC40 - collect type ids from a->array_2C[0..a->count_30) into the
// vector at c+0x38. When c+0x10 is set the ids 2/4/8 are skipped; an id that
// is non-zero must also be present in the mask b+0x1C. Before each append
// 0x86F8A0 grows the vector (needed count in EAX, vector in EDI); the append
// is dropped when it reports a negative result. Three stack arguments,
// `ret 0xC`; no this register.
// @lift 0086AC40
// @this none
// @branches 9
// @indirect 0
void effect__helper_0086AC40(EffectIterView *a, EffectMaskView *b, EffectVectorView *c)
{
    for (int32_t i = 0; i < a->count_30; ++i) {                  // +0x30
        uint32_t type = static_cast<uint32_t *>(a->array_2C)[i]; // +0x2C
        if (c->field_10 != 0) {                                  // +0x10
            if (type == 2 || type == 4 || type == 8)
                continue;
        }
        if (type != 0 && (b->field_1C & type) == 0)              // +0x1C
            continue;

        int32_t result = uses_crt_0086F8A0(&c->vector_38, c->vector_38.count + 1);  // 0x86F8A0
        if (result < 0)
            continue;
        c->vector_38.data[c->vector_38.count] = type;            // [edi], [edi+4]
        ++c->vector_38.count;
    }
}
// 0086ACB0 - clear a dynamic array held at +0x58: every non-null element is
// destroyed (0x86AEF0), its live-block counter decremented and the block
// freed through the global free function; the array itself is then freed and
// the count/state fields at +0x5C/+0x60 are zeroed.
// Original ABI: the object is in EDI.
// @lift 0086ACB0
// @this edi
// @class EffectArrayView
// @branches 4
// @indirect 2
void effect__helper_0086ACB0(EffectArrayView *self)
{
    for (int32_t i = 0; i < self->count_5C; ++i) {           // +0x5C
        void *entry = static_cast<void **>(self->array_58)[i];   // +0x58
        if (!entry)
            continue;
        effect__helper_0086AEF0();                          // 0x86AEF0, entry in ESI
        --g_liveBlockCount;                                 // [0xEAF02C]
        using FreeFn = void (*)(void *);
        reinterpret_cast<FreeFn>(g_freeFn_943480)(entry);   // [0x943480]
    }

    if (self->array_58) {
        using FreeFn = void (*)(void *);
        reinterpret_cast<FreeFn>(g_freeFn_943480)(self->array_58);
        self->array_58 = nullptr;                            // +0x58
    }
    self->count_5C = 0;                                     // +0x5C
    self->field_60 = 0;                                     // +0x60
}
// 0086ADC0 - returns a constant selected by a value in EAX.
//
// Original ABI: the argument arrives in EAX (no stack argument, no this).
// The value is shifted by -0x14 and range-checked against 0x10; the 17-entry
// jump table at 0x86ADF8 (read from the PE) maps each index to one of the
// case labels below. Several indices share a target, so the table is written
// as the exact index -> constant mapping.
//
// @lift 0086ADC0
// @this none
// @branches 8
// @indirect 0
// @delegatedGlobals 0x86ADCF 0x86ADD5 0x86ADDB 0x86ADE1 0x86ADE7 0x86ADED 0x86ADF3 0x86ADF8 (jump table and case labels; all auto-named)
uint32_t effect__helper_0086ADC0(uint32_t value)
{
    // 0086ADC0: add eax,-0x14; 0086ADC3: cmp eax,0x10; 0086ADC6: ja default
    // Exact PE table at 0x86ADF8 (index -> target -> returned constant):
    //   0,1,2 -> 0086ADCF -> 8      6 -> 0086ADDB -> 4      11 -> 0086ADE7 -> 0xA
    //   3,4,5 -> 0086ADD5 -> 5      7 -> 0086ADE1 -> 2      12 -> 0086ADCF -> 8
    //   8 -> 0086ADF3 -> 0          9 -> 0086ADE1 -> 2      13,14 -> 0086ADF3 -> 0
    //   10 -> 0086ADDB -> 4        15 -> 0086ADE7 -> 0xA   16 -> 0086ADED -> 0x10
    switch (value - 0x14)
    {
    case 0: case 1: case 2: case 12: return 8;  // 0086ADCF: mov eax,8
    case 3: case 4: case 5: return 5;           // 0086ADD5: mov eax,5
    case 6: case 10: return 4;                  // 0086ADDB: mov eax,4
    case 7: case 9: return 2;                   // 0086ADE1: mov eax,2
    case 11: case 15: return 0xA;               // 0086ADE7: mov eax,0xa
    case 16: return 0x10;                       // 0086ADED: mov eax,0x10
    default: return 0;                         // 0086ADF3: xor eax,eax
    }
}
// 0086AE40 - returns a constant selected by a value in EAX.
//
// Original ABI: the argument arrives in EAX (no stack argument, no this).
// The value is shifted by -0x46 and range-checked against 0xD; the 5-entry
// jump table at 0x86AE74 maps the low values to the return constants below.
// Indices 5..13 are inside the range check but outside the PE table (the
// next dwords are not code pointers), so their behaviour is not established;
// the lift leaves them to dispatch_jmp. The selector byte table at 0x86AE88
// is read before the jump (movzx eax, byte ptr [eax + 0x86ae88]).
//
// @lift 0086AE40
// @this none
// @branches 6
// @indirect 0
// @delegatedGlobals 0x86AE56 0x86AE5C 0x86AE62 0x86AE68 0x86AE6E 0x86AE74 0x86AE88 (jump table, selector bytes and case labels; all auto-named)
uint32_t effect__helper_0086AE40(uint32_t value)
{
    // 0086AE40: add eax,-0x46; 0086AE43: cmp eax,0xD; 0086AE46: ja default
    switch (value - 0x46)
    {
    case 0: return 0x10;   // 0086AE62, table[0] = 0x0086AE62
    case 1: return 0x20;   // 0086AE56, table[1] = 0x0086AE56
    case 2: return 0x0F;   // 0086AE68, table[2] = 0x0086AE68
    case 3: return 0x18;   // 0086AE5C, table[3] = 0x0086AE5C
    case 4: return 0x00;   // 0086AE6E, table[4] = 0x0086AE6E
    default: return 0;    // 0086AE6E: xor eax,eax
    }
}
// 0086AEF0 - releases the tracked block array of an effect owner.
// For every non-null element the element is torn down (0086AFB0), the live
// block count is decremented and the element is freed through the release
// function pointer at [0x943480]. The array itself is freed and cleared
// (the clear is duplicated in the original), then the 0x650 block.
// @lift 0086AEF0
// @this esi
// @class EffectOwnerBlockView
// @branches 8
// @indirect 4
void effect_release_blocks(EffectOwnerBlockView *self)
{
    void (*release)(void *) = reinterpret_cast<void (*)(void *)>(g_freeFn_943480);
    if (self->count_660 > 0)                // jle 0x86af2d (signed)
    {
        for (int32_t i = 0; i < self->count_660; i++)   // jl 0x86af00
        {
            EffectArrayView2 *block = self->array_65C[i]; // mov edi, [eax + ebx*4]
            if (!block)                    // test edi, edi
                continue;
            effect__helper_0086AFB0(block); // call 0x86afb0
            g_liveBlockCount--;            // dec dword ptr [0xeaf02c]
            release(block);                // call dword ptr [0x943480]
        }
    }
    if (self->array_65C)                    // cmp eax, ebx
    {
        release(self->array_65C);          // call edi
        self->array_65C = nullptr;
    }
    self->field_664 = 0;
    self->count_660 = 0;
    if (self->array_65C)                    // duplicated clear in the original
    {
        release(self->array_65C);
        self->array_65C = nullptr;
    }
    self->field_664 = 0;
    self->count_660 = 0;
    // The 0x654 test is redundant for the release itself (both paths reach it
    // when 0x650 is non-null); the exact shape is preserved.
    if (self->field_654 <= 0 || self->field_650 != 0)
    {
        if (self->field_650)               // cmp dword ptr [esi + 0x650], ebx
        {
            release(reinterpret_cast<void *>(self->field_650));
            self->field_650 = 0;
        }
    }
    self->field_658 = 0;
    self->field_654 = 0;
}
// 0086AFB0 - clear the dynamic array held at +0x138 (same shape as
// 0x0086ACB0): every non-null element is destroyed (0x86A9B0), the live-block
// counter decremented and the block freed through the global free function.
// The array is then freed and cleared, and the free-and-clear block for
// +0x138 is executed twice in the guest (kept as-is).
// Original ABI: the object is in EDI.
// @lift 0086AFB0
// @this edi
// @class EffectArrayView2
// @branches 5
// @indirect 3
void effect__helper_0086AFB0(EffectArrayView2 *self)
{
    for (int32_t i = 0; i < self->count_13C; ++i) {          // +0x13C
        void *entry = static_cast<void **>(self->array_138)[i];   // +0x138
        if (!entry)
            continue;
        effect__helper_0086A9B0();                          // 0x86A9B0, entry in ESI
        --g_liveBlockCount;                                 // [0xEAF02C]
        using FreeFn = void (*)(void *);
        reinterpret_cast<FreeFn>(g_freeFn_943480)(entry);   // [0x943480]
    }

    if (self->array_138) {
        using FreeFn = void (*)(void *);
        reinterpret_cast<FreeFn>(g_freeFn_943480)(self->array_138);
        self->array_138 = nullptr;                           // +0x138
    }
    self->field_140 = 0;                                    // +0x140
    self->count_13C = 0;                                    // +0x13C

    // Second, identical free-and-clear block (the guest repeats it).
    if (self->array_138) {
        using FreeFn = void (*)(void *);
        reinterpret_cast<FreeFn>(g_freeFn_943480)(self->array_138);
        self->array_138 = nullptr;                           // +0x138
    }
    self->count_13C = 0;                                    // +0x13C
    self->field_140 = 0;                                    // +0x140
}
// 0086B420 - pick a renderable element and copy its 0x48-byte record out.
// Three stack slots are read ([ebp+8] output, [ebp+0xc] and the filter base
// pushed back to the caller) and two more args arrive in ECX/EDX; the callee
// pops only 4 bytes (ret 4). After the D3D and singleton setup it walks the
// effect singleton's array at +0x58 and, for every candidate sub-list
// (+0x65C, count +0x660) and every entry of its +0x138 array, asks the probe
// (0086B7C0) whether the entry applies and measures it with 0086BB20. The
// measured float replaces `best` whenever the x87 comparison is ordered -
// the ordering itself is discarded, only the NaN guard is used. With no
// element found it returns 0x80040902 (DXGI_ERROR_NOT_FOUND); otherwise
// 0086C000 fills a 0x48-byte local that is copied to the output and 0 is
// returned.
// @lift 0086B420
// @this -
// @branches 13
// @indirect 3
uint32_t effect__helper_0086B420(uint32_t *out, uint32_t arg1, uint32_t ecx_arg, uint32_t edx_arg)
{
    uint32_t cookie = g_A57ABC ^ reinterpret_cast<uint32_t>(out); // stack cookie: xor with ebp
    float best = *reinterpret_cast<float *>(&g_992668); // 0086B436: fld dword ptr [0x992668]
    d3d9_create_interface();               // 0086B456: call 0x83ee10
    void *singleton = lazy_singleton_getter(); // 0086B45B: call 0x83afa0
    if (g_A5C33F != 0)                      // 0086B462: cmp byte ptr [0xa5c33f], bl
        reinterpret_cast<void (*)(void *)>(g_943170)(reinterpret_cast<void *>(g_EABAAC)); // 0086B46F
    uint32_t probe = *reinterpret_cast<uint32_t *>(singleton); // 0086B475: mov ecx, dword ptr [esi]
    if (g_A5C33F != 0)                      // 0086B47A
        reinterpret_cast<void (*)(void *)>(g_94316C)(reinterpret_cast<void *>(g_EABAAC)); // 0086B487
    EffectSlotOwner *owner = reinterpret_cast<EffectSlotOwner *>(
        reinterpret_cast<uint8_t *>(effect_singleton_init_00869C80()) + 0x58); // 0086B492: lea edi, [eax + 0x58]

    uint32_t best_element = 0;             // [ebp - 0x1c]
    for (int32_t index = 0; index < owner->count_4; index++) // 0086B49E / 0086B567
    {
        EffectCandidateView *candidate = reinterpret_cast<EffectCandidateView *>(owner->array_0[index]); // 0086B4A6
        uint32_t filter[4];                // [ebp - 0x14 .. - 4]
        reinterpret_cast<EffectProbeVtable *>(*reinterpret_cast<uint32_t *>(probe))->slot_20( // 0086B4B9: call eax
            reinterpret_cast<void *>(probe), candidate->field_0, filter);

        int32_t list_count = candidate->count_660; // 0086B4BB: mov eax, dword ptr [esi + 0x660]
        if (list_count <= 0)               // 0086B4C3: jle
            continue;
        uint32_t *list = reinterpret_cast<uint32_t *>(candidate->array_65C); // 0086B4C9
        for (int32_t n = 0; n < list_count; n++) // 0086B551: dec dword ptr [ebp - 0x30]
        {
            EffectArrayView2 *array = reinterpret_cast<EffectArrayView2 *>(list[n]); // 0086B4D5: mov eax, dword ptr [esi]
            int32_t remaining = array->count_13C; // 0086B4D7: mov ecx, [eax + 0x13c]
            if (remaining <= 0)            // 0086B4DF: jle
                continue;
            uint32_t *entries = static_cast<uint32_t *>(array->array_138); // 0086B4E1
            for (int32_t k = 0; k < remaining; k++) // 0086B545: dec edi
            {
                uint32_t element = entries[k]; // 0086B4F0: mov esi, dword ptr [ebx]
                EffectCandidateView *item = reinterpret_cast<EffectCandidateView *>(element);
                if (item->field_10 != 0 && item->field_8 != filter[3]) // 0086B4F2 / 0086B4FB
                    continue;
                if (static_cast<uint32_t>(effect__helper_0086B7C0(element, ecx_arg, edx_arg)) == 0) // 0086B509: call 0x86b7c0
                    continue;              // 0086B513: je
                float value = effect__helper_0086BB20(element, arg1, filter); // 0086B51E: call 0x86bb20
                if (value == value)        // 0086B536: jp (NaN guard only)
                {
                    best = value;          // 0086B538: fstp dword ptr [ebp - 0x28]
                    best_element = element; // 0086B53B: mov dword ptr [ebp - 0x1c], esi
                }
            }
        }
    }

    if (best_element == 0)                 // 0086B570: test eax, eax
    {
        KEEP_security_check_cookie(cookie); // 0086B581
        return 0x80040902;                // 0086B574: DXGI_ERROR_NOT_FOUND
    }
    uint32_t local[0x12];                  // [ebp - 0x90], 0x12 dwords
    effect__helper_0086C000(local, best_element, edx_arg); // 0086B599: call 0x86c000 (ecx = ecx_arg)
    for (int i = 0; i < 0x12; i++)          // 0086B5AF: rep movsd
        out[i] = local[i];
    (void)best;                            // only the compare's NaN guard is used
    KEEP_security_check_cookie(cookie);     // 0086B5BB
    return 0;                              // 0086B5B8: xor eax, eax
}
// 0086B5D0 - fill a 0x48-byte render record from a source record, with the
// same per-field request overrides as 0086E4A0. The output is in ESI
// (live-in), the source at [ebp+8] and the request at [ebp+0xc]; ret (the
// caller cleans). The record is zeroed first (0x48 bytes). Disabled fields
// take the documented defaults, enabled ones are copied from the source. Two
// fields are resolved through the singleton's vtable slot +0x20, which fills
// a four-dword rect at [ebp-0x14]; 0086ADC0 classifies the value at rect[3]
// and rect[0]/rect[1] (a result below 8 selects 0x16 for the first and
// 0x50/0x47 for the format at +0x38).
// @lift 0086B5D0
// @this esi
// @class EffectRecordOut
// @branches 20
// @indirect 4
void effect__helper_0086B5D0(const EffectRecordOut *src, const EffectRecordRequest *request, EffectRecordOut *out)
{
    uint32_t cookie = g_A57ABC ^ reinterpret_cast<uint32_t>(out); // stack cookie: xor with ebp
    memset(out, 0, 0x48);                  // 0086B623: call 0x8c6f7e
    d3d9_create_interface();               // 0086B5E5: call 0x83ee10
    void *singleton = lazy_singleton_getter(); // 0086B5EA: call 0x83afa0
    if (g_A5C33F != 0)                      // 0086B5EF
        reinterpret_cast<void (*)(void *)>(g_943170)(reinterpret_cast<void *>(g_EABAAC)); // 0086B5FF
    uint32_t probe = *reinterpret_cast<uint32_t *>(singleton); // 0086B60C: mov eax, dword ptr [edi]
    if (g_A5C33F != 0)                      // 0086B605
        reinterpret_cast<void (*)(void *)>(g_94316C)(reinterpret_cast<void *>(g_EABAAC)); // 0086B618

    if (request->field_4 == 0)              // 0086B62E
        out->field_0 = 0;                  // 0086B634
    else
        out->field_0 = src->field_0;       // 0086B63E
    if (request->field_C == 0)              // 0086B640
        out->field_4 = 1;                  // 0086B646
    else
        out->field_4 = src->field_4;       // 0086B652
    if (request->field_10 == 0)             // 0086B655
        out->field_30 = 1;                 // 0086B65B
    else
        out->field_30 = src->field_30;     // 0086B667

    if (request->field_14 == 0)             // 0086B66A
    {
        uint32_t rect[4];                  // [ebp - 0x14 .. - 4]
        reinterpret_cast<EffectProbeVtable86B5D0 *>(*reinterpret_cast<uint32_t *>(probe))->slot_20( // 0086B680: call eax
            reinterpret_cast<void *>(probe), out->field_0, rect);
        if (out->field_30 == 0 &&           // 0086B682
            static_cast<uint32_t>(effect__helper_0086ADC0(rect[3])) < 8) // 0086B68D / 0086B695
            out->field_8 = 0x16;           // 0086B697
        else
            out->field_8 = rect[3];        // 0086B6A3
    }
    else
    {
        out->field_8 = src->field_8;       // 0086B6A0
    }

    if (request->field_18 == 0)             // 0086B6A6
        out->field_C = 0x40;               // 0086B6AC
    else
        out->field_C = src->field_C;       // 0086B6B8

    if (request->field_1C == 0)             // 0086B6BB
    {
        if (out->field_30 != 0)            // 0086B6C1
        {
            out->field_10 = 0x280;         // 0086B6C7
            out->field_14 = 0x1E0;         // 0086B6CE
        }
        else
        {
            uint32_t rect[4];              // [ebp - 0x14 .. - 4]
            reinterpret_cast<EffectProbeVtable86B5D0 *>(*reinterpret_cast<uint32_t *>(probe))->slot_20( // 0086B6E7: call eax
                reinterpret_cast<void *>(probe), out->field_0, rect);
            out->field_10 = rect[0];       // 0086B6EF
            out->field_14 = rect[1];       // 0086B6F2
        }
    }
    else
    {
        out->field_10 = src->field_10;     // 0086B6FD
        out->field_14 = src->field_14;     // 0086B700
    }

    if (request->field_20 == 0)             // 0086B705
        out->field_18 = out->field_8;      // 0086B70D
    else
        out->field_18 = src->field_18;     // 0086B715
    if (request->field_24 == 0)             // 0086B718
        out->field_1C = 1;                // 0086B71D
    else
        out->field_1C = src->field_1C;     // 0086B729
    if (request->field_28 == 0)             // 0086B72C
    {
        out->field_20 = 0;                // 0086B731
        out->field_24 = 0;                // 0086B734
    }
    else
    {
        out->field_20 = src->field_20;     // 0086B73F
        out->field_24 = src->field_24;     // 0086B742
    }
    if (request->field_2C == 0)             // 0086B745
        out->field_28 = 1;                // 0086B74A
    else
        out->field_28 = src->field_28;     // 0086B756
    if (request->field_30 == 0 && request->field_34 == 0) // 0086B759 / 0086B75E
    {
        uint32_t value = out->field_18;    // 0086B763
        uint32_t probeResult = effect__helper_0086ADC0(value); // 0086B766
        uint32_t format = (probeResult < 8) // 0086B76B: cmp eax, 8; sbb edx, edx
            ? 0x50 : 0x47;                // and edx, 9; add edx, 0x47
        out->field_38 = format;           // 0086B776
    }
    else
    {
        out->field_38 = src->field_38;     // 0086B77E
    }
    if (request->field_38 == 0)             // 0086B781
        out->field_3C = 2;                // 0086B786
    else
        out->field_3C = src->field_3C;     // 0086B792
    if (request->field_3C == 0)             // 0086B795
        out->field_40 = 0;                // 0086B79A
    else
        out->field_40 = src->field_40;     // 0086B7A2
    out->field_44 = request->field_40 == 0 ? 0 : src->field_44; // 0086B7A5 / 0086B7AD
    KEEP_security_check_cookie(cookie);     // 0086B7B7
}
// ---------------------------------------------------------------------------
// 0086B7C0 effect__helper_0086B7C0   [summarized]
// difficulty hard; lifted body 340 lines; this=ebx; 14 field
// offsets; 14 branches; 0 indirect dispatches.
// direct calls: effect__helper_0086AE40, get_field_0x4_0086F6D0
// guest globals: 86B93C,86B943,86B94A,86B951,86B958,86B9A4,86B9AB,86B9B2,86B9B9,86B9E8,86B9EF,86B9F6,86B9FD,86BAB4,86BAC8,86BAD8,86BAEC,86BAFC,86BB10
// Lifted body: lift/0086B7C0.c   facts: notes/facts/0086B7C0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 0086BB20 effect__helper_0086BB20   [summarized]
// difficulty hard; lifted body 549 lines; this=edi; 13 field
// offsets; 13 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: 86BBB6,86BBBD,86BBC4,86BBCB,86BBD2,86BBD9,86BBE0,86BBF1,86BBF8,86BBFF,86BC06,86BC0D,86BC14,86BC1B,86BC6A,86BC6E,86BD29,86BD30,86BD37,86BD3E,86BD45,86BD4C,86BD53,86BD64,86BD6B,86BD72,86BD79,86BD80,86BD87,86BD8E,86BEC8,86BF0C,86BF50,86BF5C,86BF70,86BFB4,A17740,A177E0,A17880,A178D0,A179A8,A179B0
// Lifted body: lift/0086BB20.c   facts: notes/facts/0086BB20.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 0086C000 effect__helper_0086C000   [summarized]
// difficulty very-hard; lifted body 791 lines; this=edi; 17 field
// offsets; 31 branches; 15 indirect dispatches.
// direct calls: d3d10_render_state_init, lazy_singleton_getter, d3d9_create_interface, effect__helper_0086C900, uses_crt_0086F740, uses_crt_0086F8A0, KEEP_security_check_cookie, atexit, memset
// guest globals: 86C27E,86C283,86C28C,86C295,86C29E,86C2A7,86C2B0,86C2D6,86C2DD,86C2E4,86C2EB,86C2F2,86C32A,86C331,86C338,86C33F,86C346,86C3CF,86C3D6,86C3DD,86C3E4,86C415,86C41C,86C423,86C42A,86C828,86C86C,86C880,86C890,86C8A4,86C8B4,86C8C8,86C8D8,86C8EC,942A90,94316C,943170,943374,943480,9434CC,943658,94365C,A10168,A10178,A57ABC,A5C33F,EAB8A0,EABAAC,EAF02C,EAF4EC,EC5B68
// Lifted body: lift/0086C000.c   facts: notes/facts/0086C000.md
// ---------------------------------------------------------------------------
// 0086C900 - nearest-entry query over a table. this in ECX. When +0x10 is
// zero the four stack values are copied to the output and 0 is returned.
// Otherwise the table at owner(+0x50)->+0x650 (count at +0x654, stride
// 0x10) is scanned for entries whose +0xC equals this->+0x8; the entry with
// the smallest |+0x4 - arg3| + |+0x0 - arg2| wins (0x186A0 = none). The
// winning entry is copied to the output; a zero first field counts as no
// match, which copies the arguments instead and returns E_FAIL.
// @lift 0086C900
// @this ecx
// @class EffectQueryView
// @delegated 0x0 0x4 0xC
// @branches 7
// @indirect 0
// NOTE: ECX is reloaded with table entries after the loop starts, so the
// 0x0/0x4/0xC offsets are entry fields, not fields of this.
uint32_t effect_query_0086C900(EffectQueryView *self, EffectQueryRect *out, uint32_t x, uint32_t y, uint32_t z, uint32_t w)
{
    if (self->field_10 == 0)                // cmp dword ptr [ecx + 0x10], edi
    {
        out->value_0 = x;                  // mov [eax], ecx
        out->value_4 = y;                  // mov [eax + 4], edx
        out->value_8 = z;                  // mov [eax + 8], ecx
        out->value_C = w;                  // mov [eax + 0xc], edx
        return 0;
    }
    EffectQueryOwner *owner = reinterpret_cast<EffectQueryOwner *>(self->field_50); // mov eax, [ecx + 0x50]
    int32_t count = owner->count_654;       // mov edx, [eax + 0x654]
    uint32_t key = self->field_8;           // mov ecx, [ecx + 8]
    EffectQueryEntry *entry = static_cast<EffectQueryEntry *>(owner->array_650); // mov ecx, [eax + 0x650]
    int32_t best = 0x186A0;                 // mov ebx, 0x186a0
    int32_t bestFirst = 0;                  // mov dword ptr [ebp - 4], edi
    EffectQueryRect candidate = {0, 0, 0, 0}; // [ebp - 0x18 .. - 0x10]
    for (int32_t i = 0; i < count; i++, entry++)  // jl 0x86c960
    {
        if (entry->field_C != key)         // cmp dword ptr [ecx + 0xc], esi
            continue;
        int32_t dx = static_cast<int32_t>(entry->field_4) - static_cast<int32_t>(y);
        int32_t dy = static_cast<int32_t>(entry->field_0) - static_cast<int32_t>(x);
        int32_t dist = (dx < 0 ? -dx : dx) + (dy < 0 ? -dy : dy); // cdq/xor/sub pairs
        if (dist < best)                   // cmp esi, ebx; jge
        {
            candidate.value_0 = static_cast<int32_t>(entry->field_0); // [ebp - 0x18]
            candidate.value_4 = static_cast<int32_t>(entry->field_4); // [ebp - 0x14]
            candidate.value_8 = static_cast<int32_t>(entry->field_8); // [ebp - 0x10]
            candidate.value_C = static_cast<int32_t>(entry->field_C);
            best = dist;                   // mov ebx, esi
            bestFirst = static_cast<int32_t>(entry->field_0); // mov edi, [ecx]
            if (dist == 0)                 // test esi, esi; je
                break;
        }
    }
    if (!bestFirst)                        // test edi, edi
    {
        out->value_0 = x;                  // mov [eax], ecx
        out->value_4 = y;                  // mov [eax + 4], edx
        out->value_8 = z;                  // mov [eax + 8], ecx
        out->value_C = w;                  // mov [eax + 0xc], edx
        return 0x80004005;                 // E_FAIL
    }
    out->value_0 = candidate.value_0;       // mov [eax], edi
    out->value_4 = candidate.value_4;       // mov [eax + 4], ecx
    out->value_8 = candidate.value_8;       // mov [eax + 8], edx
    out->value_C = candidate.value_C;       // mov [eax + 0xc], ecx
    return 0;
}
// 0086E390 - picks the nearest renderable element and copies its 0x5C-byte
// matrix out. No this: four stack arguments (plain ret; the caller cleans).
// For every item of the display manager's array (+0x38, count +0x3C) it
// builds a surface descriptor (0086F620), then walks the item's element
// array (+0x244, count +0x248): an element that passes the filter
// (0086E620 with arg1/arg2) is measured by 0086E800 (arg3) and replaces the
// current best when the value is ordered (the comparison result itself is
// discarded - only the NaN guard is used). No element found returns
// 0x80040902 (DXGI_ERROR_NOT_FOUND); otherwise 0086EBB0 fills a 0x5C-byte
// local matrix that is copied to *out and 0 is returned.
// @lift 0086E390
// @this -
// @branches 7
// @indirect 0
uint32_t effect_pick_nearest_0086E390(EffectPickOut *out, uint32_t a1, uint32_t a2, uint32_t a3)
{
    float best = *reinterpret_cast<float *>(&g_992668);  // fld dword ptr [0x992668]
    EffectDisplayManager *mgr = display_manager_get_0086CA00(); // call 0x86ca00
    void *bestElement = nullptr;           // mov dword ptr [ebp - 8], esi
    for (int32_t i = 0; i < static_cast<int32_t>(mgr->count_3C); i++) // jle 0x86e45b
    {
        EffectRenderItem *item = static_cast<EffectRenderItem *>(static_cast<void *>(mgr->array_38[i])); // mov edi, [eax + ecx*4]
        EffectSurfaceDesc desc;            // [ebp - 0x30]
        effect__helper_0086F620(reinterpret_cast<EffectDisplayRequest *>(item->field_0), 0, &desc); // call 0x86f620
        if (static_cast<int32_t>(item->count_248) <= 0)  // jle 0x86e448
            continue;
        uint32_t *array = static_cast<uint32_t *>(item->array_244); // mov edi, [edi + 0x244]
        int32_t left = static_cast<int32_t>(item->count_248);        // [ebp - 0xc]
        while (left)                   // jne 0x86e400
        {
            uint32_t element = *array;  // mov esi, dword ptr [edi]
            if (effect__helper_0086E620(reinterpret_cast<EffectRecord *>(*reinterpret_cast<uint32_t *>(element)),
                                   reinterpret_cast<EffectRecord *>(a1),
                                   reinterpret_cast<EffectRecordRequest *>(a2))) // call 0x86e620
            {
                float value = effect__helper_0086E800(reinterpret_cast<EffectRecord *>(element), reinterpret_cast<EffectRecord *>(a3)); // call 0x86e800
                if (value == value)     // fcomp; jp 0x86e43e (NaN guard only)
                {
                    best = value;       // fstp dword ptr [ebp - 0x10]
                    bestElement = reinterpret_cast<void *>(element); // mov [ebp - 8], esi
                }
            }
            array++;                   // add edi, 4
            left--;                    // dec dword ptr [ebp - 0xc]
        }
    }
    if (!bestElement)                      // test eax, eax
        return 0x80040902;                // DXGI_ERROR_NOT_FOUND
    uint32_t local[0x17];                   // [ebp - 0x90], 0x17 dwords
    effect__helper_0086EBB0(local, reinterpret_cast<uint32_t>(bestElement), a1, a2); // call 0x86ebb0
    for (int i = 0; i < 0x17; i++)          // rep movsd
        out->dwords[i] = local[i];
    (void)best;                            // only the compare's NaN guard is used
    return 0;
}
// 0086E4A0 - fill an effect record from a source record and a request mask.
// EDI is the record being built (live-in, not a stack argument): [ebp+8] is
// the source record and [ebp+0xc] the request that enables or disables single
// fields. The record is zeroed first (0x5C bytes), then a 0x280x0x1E0 surface
// descriptor is resolved for request 0 through 0086F620. A disabled field
// takes the default shown by the request handling, an enabled one is copied
// from the source record.
// @lift 0086E4A0
// @this edi
// @class EffectRecord
// @branches 15
// @indirect 0
void effect__helper_0086E4A0(EffectRecord *self, const EffectRecord *src, const EffectRecordRequest *request)
{
    memset(self, 0, 0x5C);                  // 0086E4B1: call 0x8c6f7e
    uint32_t request_handle = self->field_0; // 0086E4B6: mov ecx, dword ptr [edi]
    EffectSurfaceDesc desc;
    desc.width_0 = 0x280;                   // 0086E4C7: mov dword ptr [ebp - 0x1c], 0x280
    desc.height_4 = 0x1E0;                  // 0086E4CE: mov dword ptr [ebp - 0x18], 0x1e0
    desc.field_8 = 0;                       // 0086E4BD: mov dword ptr [ebp - 0x14], esi
    desc.field_C = 0;                       // 0086E4C0: mov dword ptr [ebp - 0x10], esi
    desc.format_10 = 0x1D;                  // 0086E4D5: mov dword ptr [ebp - 0xc], 0x1d
    desc.field_14 = 0;                      // 0086E4DC: mov dword ptr [ebp - 8], eax
    desc.field_18 = 0;                      // 0086E4DF: mov dword ptr [ebp - 4], eax
    effect__helper_0086F620(reinterpret_cast<EffectDisplayRequest *>(request_handle), 0, &desc); // 0086E4E2: call 0x86f620

    if (request->field_4 == 0)              // 0086E4EC: cmp dword ptr [ebx + 4], esi
        self->field_0 = 0;                  // 0086E4F1: mov dword ptr [edi], esi
    else
        self->field_0 = src->field_0;       // 0086E4F5: mov ecx, dword ptr [eax]
    if (request->field_C == 0)              // 0086E4F9: cmp dword ptr [ebx + 0xc], esi
        self->field_4 = 0;                  // 0086E4FE: mov dword ptr [edi + 4], esi
    else
        self->field_4 = src->field_4;       // 0086E503: mov edx, dword ptr [eax + 4]

    uint32_t one = 1;                      // 0086E509: mov ecx, 1
    if (request->field_10 == 0)             // 0086E50E: cmp dword ptr [ebx + 0x10], esi
        self->field_3C = one;              // 0086E513: mov dword ptr [edi + 0x3c], ecx
    else
        self->field_3C = src->field_3C;     // 0086E518: mov edx, dword ptr [eax + 0x3c]
    if (request->field_8 == 0)              // 0086E51E: cmp dword ptr [ebx + 8], esi
        self->field_8 = 0;                  // 0086E523: mov dword ptr [edi + 8], esi
    else
        self->field_8 = src->field_8;       // 0086E528: mov edx, dword ptr [eax + 8]

    self->field_48 = src->field_48;         // 0086E52E: mov edx, dword ptr [eax + 0x48]
    if (request->field_1C == 0)             // 0086E534: cmp dword ptr [ebx + 0x1c], esi
    {
        if (self->field_3C != 0)            // 0086E539: cmp dword ptr [edi + 0x3c], esi
        {
            self->width_C = 0x280;          // 0086E53E: mov dword ptr [edi + 0xc], 0x280
            self->height_10 = 0x1E0;        // 0086E545: mov dword ptr [edi + 0x10], 0x1e0
        }
        else
        {
            self->width_C = desc.width_0;   // 0086E54E: mov edx, dword ptr [ebp - 0x1c]
            self->height_10 = desc.height_4; // 0086E554: mov edx, dword ptr [ebp - 0x18]
        }
    }
    else
    {
        self->width_C = src->width_C;       // 0086E559: mov edx, dword ptr [eax + 0xc]
        self->height_10 = src->height_10;   // 0086E55F: mov edx, dword ptr [eax + 0x10]
    }

    uint32_t format = desc.format_10;       // 0086E565: mov edx, dword ptr [ebp - 0xc]
    if (request->field_20 != 0)             // 0086E568: cmp dword ptr [ebx + 0x20], esi
        format = src->format_1C;            // 0086E56D: mov edx, dword ptr [eax + 0x1c]
    self->format_1C = format;               // 0086E570: mov dword ptr [edi + 0x1c], edx
    self->field_30 = 0x20;                  // 0086E573: mov dword ptr [edi + 0x30], 0x20

    if (request->field_24 == 0)             // 0086E57A: cmp dword ptr [ebx + 0x24], esi
        self->field_34 = 2;                 // 0086E57F: mov dword ptr [edi + 0x34], 2
    else
        self->field_34 = src->field_34;     // 0086E588: mov edx, dword ptr [eax + 0x34]
    if (request->field_28 == 0)             // 0086E58E: cmp dword ptr [ebx + 0x28], esi
    {
        self->field_28 = 0;                // 0086E593: mov dword ptr [edi + 0x28], esi
        self->field_2C = 0;                // 0086E596: mov dword ptr [edi + 0x2c], esi
    }
    else
    {
        self->field_28 = src->field_28;     // 0086E59B: mov edx, dword ptr [eax + 0x28]
        self->field_2C = src->field_2C;     // 0086E5A1: mov edx, dword ptr [eax + 0x2c]
    }
    if (request->field_2C == 0)             // 0086E5A7: cmp dword ptr [ebx + 0x2c], esi
        self->field_40 = 0;                 // 0086E5AC: mov dword ptr [edi + 0x40], esi
    else
        self->field_40 = src->field_40;     // 0086E5B1: mov edx, dword ptr [eax + 0x40]

    if (request->field_30 == 0 && request->field_34 == 0) // 0086E5B7 / 0086E5BC
    {
        self->flag_54 = static_cast<uint8_t>(one); // 0086E5C1: mov byte ptr [edi + 0x54], cl
        self->field_58 = 0x28;              // 0086E5C4: mov dword ptr [edi + 0x58], 0x28
    }
    else
    {
        self->flag_54 = src->flag_54;       // 0086E5CD: mov dl, byte ptr [eax + 0x54]
        self->field_58 = src->field_58;     // 0086E5D3: mov edx, dword ptr [eax + 0x58]
    }
    if (request->field_38 == 0)             // 0086E5D9: cmp dword ptr [ebx + 0x38], esi
        self->field_50 = 0;                 // 0086E5DE: mov dword ptr [edi + 0x50], esi
    else
        self->field_50 = src->field_50;     // 0086E5E3: mov edx, dword ptr [eax + 0x50]
    if (request->field_3C == 0)             // 0086E5E9: cmp dword ptr [ebx + 0x3c], esi
    {
        self->field_14 = 0;                // 0086E5EE: mov dword ptr [edi + 0x14], esi
        self->field_18 = 0;                // 0086E5F1: mov dword ptr [edi + 0x18], esi
    }
    else
    {
        self->field_14 = src->field_14;     // 0086E5F6: mov edx, dword ptr [eax + 0x14]
        self->field_18 = src->field_18;     // 0086E5FC: mov edx, dword ptr [eax + 0x18]
    }
    if (request->field_40 == 0)             // 0086E602: cmp dword ptr [ebx + 0x40], esi
        self->field_4C = one;               // 0086E609: mov dword ptr [edi + 0x4c], ecx
    else
        self->field_4C = src->field_4C;     // 0086E610: mov eax, dword ptr [eax + 0x4c]
}
// 0086E620 - predicate: does the wanted record match the current record under
// a request mask? Three stack arguments (plain ret): wanted at [ebp+8],
// current at [ebp+0xc] and the mask at [ebp+0x10]. Every mask dword that is
// exactly 1 enables one check: scalar field equality (with two deliberately
// crossed field pairs), a lookup in the wanted record's +0x34 entry list
// (entry[0]/entry[1] must equal current +0xC/+0x10), a paired-array search
// (wanted +0x14 against current +0x28, wanted +0x20 must be greater than
// current +0x2C) and a final ratio scan over the same entry list. The ratio
// entry[8]/entry[0xC] - current[0x14]/current[0x18] (a zero denominator means
// 1.0f, ints are converted unsigned) is passed to 0041F220 and the scan
// succeeds as soon as the result compares below the double at 0xA17740.
// Returns 1 (al) when every enabled check passes, 0 otherwise.
// @lift 0086E620
// @this esi
// @class EffectRecord
// @branches 30
// @indirect 0
uint32_t effect__helper_0086E620(const EffectRecord *wanted, const EffectRecord *current, const EffectRecordRequest *mask)
{
    // unsigned int -> float, the x87 fild plus its 2^32 correction at 0xA17688
    auto to_unsigned_float = [](uint32_t value) -> float {
        double d = static_cast<int32_t>(value); // fild dword ptr [...]
        if (static_cast<int32_t>(value) < 0)    // jns
            d += *reinterpret_cast<float *>(&g_A17688); // fadd dword ptr [0xa17688]
        return static_cast<float>(d);
    };
    if (mask->field_4 == 1)                 // 0086E637: cmp dword ptr [eax + 4], edx
    {
        if (wanted->field_0 != current->field_0) // 0086E63E: cmp edi, dword ptr [esi]
            return 0;                      // 0086E6AA: xor al, al
    }
    if (mask->field_C == 1)                 // 0086E642: cmp dword ptr [eax + 0xc], edx
    {
        if (wanted->field_4 != current->field_4) // 0086E64A
            return 0;
    }
    if (mask->field_10 == 1)                // 0086E64F: cmp dword ptr [eax + 0x10], edx
    {
        if (wanted->width_C != current->field_3C) // 0086E657: cmp edi, dword ptr [esi + 0x3c]
            return 0;
    }
    if (mask->field_8 == 1)                 // 0086E65C: cmp dword ptr [eax + 8], edx
    {
        if (wanted->field_8 != current->field_8) // 0086E664
            return 0;
    }

    if (mask->field_1C == 1)                // 0086E669: cmp dword ptr [eax + 0x1c], edx
    {
        EffectRecordList *list = reinterpret_cast<EffectRecordList *>(wanted->field_34); // 0086E66E: mov ecx, [ecx + 0x34]
        int32_t count = list->count_6C;     // 0086E671: mov ebx, dword ptr [ecx + 0x6c]
        if (count <= 0)                     // 0086E678: jle
            return 0;
        EffectRecordEntry *entry = list->entries_68; // 0086E680: mov edx, [ecx + 0x68]
        uint32_t index = 0;                // 0086E674: xor eax, eax
        for (;;)
        {
            if (entry->field_0 == current->width_C &&   // 0086E692: cmp [ebp - 0x34], ecx
                entry->field_4 == current->height_10)   // 0086E69D: cmp ecx, [esi + 0x10]
                break;
            index++;                       // 0086E6A2: inc eax
            entry = reinterpret_cast<EffectRecordEntry *>(reinterpret_cast<uint8_t *>(entry) + 0x1C); // 0086E6A3: add edx, 0x1c
            if (static_cast<int32_t>(index) >= count) // 0086E6A6: cmp eax, ebx
                return 0;
        }
    }

    if (mask->field_20 == 1)                // 0086E6BE: cmp dword ptr [eax + 0x20], edx
    {
        if (wanted->field_8 != current->format_1C) // 0086E6C6: cmp edi, dword ptr [esi + 0x1c]
            return 0;
    }
    if (mask->field_28 == 1)                // 0086E6CB: cmp dword ptr [eax + 0x28], edx
    {
        int32_t count = static_cast<int32_t>(wanted->field_18); // 0086E6D0: mov edx, [ecx + 0x18]
        if (count <= 0)                     // 0086E6D7: jle
            return 0;
        uint32_t *values = reinterpret_cast<uint32_t *>(wanted->field_14); // 0086E6D9: mov edi, [ecx + 0x14]
        uint32_t *limits = reinterpret_cast<uint32_t *>(wanted->field_20); // 0086E6E8: mov ebx, [ecx + 0x20]
        uint32_t index = 0;                // 0086E6D3: xor eax, eax
        for (;;)
        {
            if (values[index] == current->field_28) // 0086E6E3: cmp [edi + eax*4], ebx
            {
                if (limits[index] > current->field_2C) // 0086E6F1: ja
                    break;
            }
            index++;                       // 0086E6F3: inc eax
            if (static_cast<int32_t>(index) >= count) // 0086E6F4: cmp eax, edx
                return 0;
        }
    }

    if (mask->field_3C != 1)                // 0086E709: cmp dword ptr [eax + 0x3c], edx
        return 1;                          // 0086E7EA: mov al, 1
    EffectRecordList *list = reinterpret_cast<EffectRecordList *>(wanted->field_34); // 0086E712: mov eax, [ecx + 0x34]
    int32_t count = list->count_6C;         // 0086E715: mov ecx, dword ptr [eax + 0x6c]
    if (count <= 0)                         // 0086E724: jle
        return 0;
    EffectRecordEntry *entry = list->entries_68; // 0086E740: mov ebx, dword ptr [eax + 0x68]
    int32_t index = 0;                      // 0086E718: mov dword ptr [ebp - 8], 0
    for (;;)
    {
        // unsigned int -> float conversions (fild + 2^32 correction at 0xA17688)
        float current14 = to_unsigned_float(current->field_14); // 0086E72D
        float current18 = to_unsigned_float(current->field_18); // 0086E786
        float numerator = to_unsigned_float(entry->field_8);   // 0086E797
        float denominator = entry->field_C     // 0086E771: fild [ebp - 0x28]
            ? to_unsigned_float(entry->field_C)
            : 1.0f;                            // 0086E753: fld1
        if (current18 == 0.0f)              // 0086E786 / 0086E789: jns
            current18 = 1.0f;              // 0086E753: fld1
        float ratio = numerator / denominator - current14 / current18; // 0086E7A4: fdiv; fdiv; fsubp
        if (static_cast<double>(helper_clPlayerCar_0041F220(ratio)) < *reinterpret_cast<double *>(&g_A17740)) // 0086E7BE: fcomp qword ptr [0xa17740]
            return 1;                      // 0086E7EA: mov al, 1
        index++;                           // 0086E7D1: inc eax
        entry = reinterpret_cast<EffectRecordEntry *>(reinterpret_cast<uint8_t *>(entry) + 0x1C); // 0086E7D2: add ebx, 0x1c
        if (index >= count)                 // 0086E7D8: cmp eax, dword ptr [ebp - 0x14]
            return 0;                      // 0086E7E1: xor al, al
    }
}
// 0086E800 - weighted distance of a current record against a wanted record.
// Two stack arguments (plain ret): wanted at [ebp+8] (EDI), current at
// [ebp+0xc] (EBX); the score is returned in st0 (float).
// The score starts at 0 and accumulates penalties: equal id fields add the
// double constants at 0xA179B0 (1000), 0xA17B20 (500), 0xA178D0 (100),
// 0xA17740 (0.1) and 0xA177E0 (10). The 0x1C-byte entry list at wanted+0x34
// then adds 1.0 when an entry equals current +0xC/+0x10 and again when an
// entry is >= both; the paired arrays wanted +0x14/+0x20 (count +0x18) add
// 1.0 when a value equals current +0x28 and its limit is above current +0x2C.
// Finally the ratio scan (entry[8]/entry[0xC] - current[0x14]/current[0x18],
// fed to 0041F220) adds 1.0 (0xA176D0) when any entry is below 0.1.
// wanted+0x8 and current+0x1C are packed through the selector tables and
// faded as 0.9 - 0.2*|a-b|; that comparison against 1.0 has no effect on the
// result - both arms add 1.0 - it only leaves a stale value on the x87 stack.
// @lift 0086E800
// @this edi
// @class EffectRecord
// @branches 45
// @indirect 0
// @delegatedGlobals 0x86EACC 0x86EAE4 0x86EB3C 0x86EB54 0x86E91B 0x86E922 0x86E929 0x86E930 0x86E937 0x86E93E 0x86E954 0x86E95B 0x86E962 0x86E969 0x86E970 0x86E977 (jump tables, selector byte tables and their targets; all auto-named)
float effect__helper_0086E800(const EffectRecord *wanted, const EffectRecord *current)
{
    // unsigned int -> float, the x87 fild plus its 2^32 correction at 0xA17688
    auto to_unsigned_float = [](uint32_t value) -> float {
        double d = static_cast<int32_t>(value); // fild dword ptr [...]
        if (static_cast<int32_t>(value) < 0)    // jns
            d += *reinterpret_cast<float *>(&g_A17688); // fadd dword ptr [0xa17688]
        return static_cast<float>(d);
    };
    float score = 0.0f;                    // [ebp - 8], starts as fldz/fstp
    if (wanted->field_0 == current->field_0) // 0086E818: cmp eax, dword ptr [ebx]
        score += *reinterpret_cast<double *>(&g_A179B0);   // fadd qword ptr [0xa179b0], 1000.0
    if (wanted->height_10 == current->field_8) // 0086E82A: cmp ecx, dword ptr [ebx + 8]
        score += *reinterpret_cast<double *>(&g_A17B20);   // fadd qword ptr [0xa17b20], 500.0
    if (wanted->field_4 == current->field_4) // 0086E83E: cmp eax, dword ptr [ebx + 4]
        score += *reinterpret_cast<double *>(&g_A178D0);   // fadd qword ptr [0xa178d0], 100.0
    if (wanted->field_4 == 1)               // 0086E84F: cmp eax, 1
        score += *reinterpret_cast<double *>(&g_A17740);   // fadd qword ptr [0xa17740], 0.1
    if (wanted->width_C == current->field_3C) // 0086E863: cmp edx, dword ptr [ebx + 0x3c]
        score += *reinterpret_cast<double *>(&g_A177E0);   // fadd qword ptr [0xa177e0], 10.0

    EffectRecordList *list = reinterpret_cast<EffectRecordList *>(wanted->field_34); // 0086E874: mov esi, [edi + 0x34]
    bool exact = false;                    // [ebp - 1]
    bool exceeds = false;                  // [ebp - 2]
    if (list != nullptr)                   // 0086E884: test esi, esi
    {
        int32_t remaining = list->count_6C; // 0086E888: mov ecx, [esi + 0x6c]
        if (remaining > 0)                  // 0086E88D: jle
        {
            EffectRecordEntry *entry = list->entries_68; // 0086E892: mov eax, [esi + 0x68]
            do
            {
                if (entry->field_0 == current->width_C)    // 0086E8AA: cmp ecx, edx
                {
                    if (entry->field_4 == current->height_10) // 0086E8AE: cmp esi, [ebx + 0x10]
                        exact = true;  // 0086E8B6: mov byte ptr [ebp - 1], 1
                }
                if (entry->field_0 >= current->width_C &&  // 0086E8BC: jb
                    entry->field_4 >= current->height_10)  // 0086E8C1: jb
                    exceeds = true;    // 0086E8C3: mov byte ptr [ebp - 2], 1
                entry++;               // 0086E8C7: add eax, 0x1c
            } while (--remaining);     // 0086E8CA: dec dword ptr [ebp - 0x10]
            if (exact)                 // 0086E8CF: cmp byte ptr [ebp - 1], 0
                score += 1.0f;         // 0086E8D5: fadd st(1)
            if (exceeds)               // 0086E8DD: cmp byte ptr [ebp - 2], 0
                score += 1.0f;         // 0086E8E9: fadd st(1)
        }
    }

    if (wanted->field_8 == current->format_1C) // 0086E8F7: cmp eax, ecx
    {
        score += 1.0f;                     // 0086E8FD: fadd st(1)
    }
    else
    {
        uint32_t packed_wanted = pack_selector_0086E800(wanted->field_8, g_selectorTable_86EAE4); // 0086E90D
        uint32_t packed_current = pack_selector_0086E800(current->format_1C, g_selectorTable_86EB54); // 0086E946
        uint32_t diff = packed_wanted > packed_current // 0086E979: sub; cdq; xor; sub (abs)
            ? packed_wanted - packed_current
            : packed_current - packed_wanted;
        float faded = static_cast<float>(*reinterpret_cast<double *>(&g_A179A8) // 0.9
            - diff * *reinterpret_cast<double *>(&g_A17880));                  // 0.2
        if (faded > 1.0f)                   // 0086E992: fcom st(2)
        {
            // 0086E99B: fstp st(2) - keeps `faded` on the x87 stack, never read
        }
        // both arms converge at 0086E9A1 and add 1.0
        score += 1.0f;                     // 0086E9A9: fadd dword ptr [ebp - 8]
    }

    int32_t pair_count = static_cast<int32_t>(wanted->field_18); // 0086E9AC: mov ecx, [edi + 0x18]
    bool pair_found = false;
    for (int32_t i = 0; i < pair_count; i++) // 0086E9B6: jle
    {
        uint32_t *values = reinterpret_cast<uint32_t *>(wanted->field_14); // 0086E9B8
        if (values[i] == current->field_28) // 0086E9BE: cmp dword ptr [edx + eax*4], esi
        {
            uint32_t *limits = reinterpret_cast<uint32_t *>(wanted->field_20); // 0086E9C3
            if (limits[i] > current->field_2C) // 0086E9C9: ja
            {
                pair_found = true;         // 0086E9CC: ja 0x86ea13
                break;
            }
        }
    }
    if (pair_found)                        // 0086EA13: fadd dword ptr [ebp - 8]
        score += 1.0f;                     // 0086EA19: fstp dword ptr [ebp - 8]

    bool reached = false;                  // [ebp + 0xb] = 0
    if (list != nullptr)                   // 0086E9DF: test esi, esi
    {
        int32_t count = list->count_6C;     // 0086E9E7: mov eax, [esi + 0x6c]
        if (count > 0)                     // 0086E9EC: jle
        {
            float current14 = to_unsigned_float(current->field_14); // 0086E9F5
            int32_t current18 = static_cast<int32_t>(current->field_18); // [ebp - 0x14]
            EffectRecordEntry *entry = list->entries_68; // 0086EA08: mov ebx, [esi + 0x68]
            do
            {
                float entry_C = entry->field_C // 0086EA37 / 0086EA3E
                    ? to_unsigned_float(entry->field_C) : 1.0f; // 0086EA23: fld1
                float current18f = current18 // 0086EA4F / 0086EA53
                    ? to_unsigned_float(static_cast<uint32_t>(current18)) : 1.0f; // 0086EA23: fld1
                float entry_8 = to_unsigned_float(entry->field_8); // 0086EA67
                float ratio = entry_8 / entry_C - current14 / current18f; // 0086EA74: fdiv; fdiv; fsubp
                if (static_cast<double>(helper_clPlayerCar_0041F220(ratio)) < *reinterpret_cast<double *>(&g_A17740)) // 0086EA8E: fcomp qword ptr [0xa17740]
                    reached = true;        // 0086EA9E: mov byte ptr [ebp + 0xb], 1
                entry++;                   // 0086EAA2: add ebx, 0x1c
            } while (--count);             // 0086EAA5: dec dword ptr [ebp - 0xc]
        }
    }
    if (reached)                           // 0086EAAE: cmp byte ptr [ebp + 0xb], 0
        score += *reinterpret_cast<double *>(&g_A176D0); // fadd qword ptr [0xa176d0], 1.0
    return score;                          // 0086EAC0: fld dword ptr [ebp - 8]
}
// 0086F620 - fills a surface descriptor from the display manager.
// ESI is the output descriptor (live-in, not an argument), [ebp+8] is the
// request argument, and this (ECX) is unused apart from being saved in EDI.
// Returns 0 on success or 0x80070057 (E_INVALIDARG) when the output is null.
// The 0x1C access through ECX is a vtable slot of the object created by
// display_manager_get_0086CA00, not a field of this.
// @lift 0086F620
// @this ecx
// @class EffectDisplayRequest
// @delegated 0x1C
// @branches 3
// @indirect 1
int32_t effect__helper_0086F620(EffectDisplayRequest *self, uint32_t request, EffectSurfaceDesc *desc)
{
    if (!desc)                             // test esi, esi
        return static_cast<int32_t>(0x80070057);  // E_INVALIDARG
    uint32_t cookie = g_A57ABC ^ reinterpret_cast<uint32_t>(self); // stack cookie
    EffectSurface *surface = display_manager_get_0086CA00();      // call 0x86ca00
    EffectSurfaceInfo *info = sprite__helper_0086DFC0(surface, request); // call 0x86dfc0
    if (info != nullptr)                   // cmp eax, ecx
    {
        desc->width_0 = 0x280;              // 640
        desc->height_4 = 0x1E0;             // 480
        desc->field_8 = 0;
        desc->field_C = 0;
        desc->format_10 = 0x1D;
        desc->field_18 = 0;
        desc->field_14 = 0;
        EffectRectProvider *provider = info->field_8;    // mov eax, [eax + 8]
        EffectRect rect;
        provider->vtable_0->get_rect_1C(provider, &rect); // call [ecx + 0x1c]
        desc->width_0 = rect.right - rect.left;           // [ebp-0x18] - [ebp-0x20]
        desc->height_4 = rect.bottom - rect.top;          // [ebp-0x14] - [ebp-0x1c]
    }
    if (desc->format_10 == 0x57)            // cmp dword ptr [esi + 0x10], 0x57
        desc->format_10 = 0x1C;
    KEEP_security_check_cookie(cookie);     // call 0x8c68a1
    return 0;
}
// 00870940 - builds a 0x48-byte sampler-like descriptor from a source block.
// The source arrives in EAX (moved to ESI), the destination in ECX.
// Filter mode +0x4 is mapped 0->1, 1->2, 2->4 (else 1); +0x8/+0x18 receive
// the selector map 00870C40; +0x40 is 0x3C or src(0x14)/src(0x18); +0x44 is
// selected by src(0x4C) through the jump table at 0x870A1C (0 ->
// 0x80000000, 1 -> 2, 2 -> 4, 3 -> 8, else 0).
// @lift 00870940
// @this ecx
// @class EffectSamplerDescView
// @branches 10
// @indirect 0
// @delegatedGlobals 0x870A1C 0x8709EF 0x8709F8 0x870A01 0x870A0A 0x870A13 (jump table and case labels; all auto-named)
void effect_sampler_desc_00870940(EffectSamplerSourceView *source, EffectSamplerDescView *desc)
{
    desc->field_0 = source->field_0;        // mov [ecx], eax
    uint32_t mode = source->field_4;        // mov eax, [esi + 4]
    uint32_t mapped = 1;                    // mov edx, 1
    if (mode == 0)                         // jne 0x870958
        desc->field_4 = mapped;            // mov [ecx + 4], edx
    else if (mode == 1)                    // cmp eax, edx; jne
        desc->field_4 = 2;                 // mov [ecx + 4], 2
    else if (mode == 2)                    // cmp eax, 2; jne
        desc->field_4 = 4;                 // mov [ecx + 4], 4
    uint32_t mapped_enum = effect__helper_00870C40(source->field_1C); // call 0x870c40
    desc->field_8 = mapped_enum;           // mov [ecx + 8], eax
    desc->field_18 = mapped_enum;          // mov [ecx + 0x18], eax
    desc->field_1C = source->field_34;      // mov eax, [esi + 0x34]
    desc->field_20 = source->field_28;      // mov eax, [esi + 0x28]
    desc->field_10 = source->field_C;       // mov edi, [esi + 0xc]
    desc->field_24 = source->field_2C;      // mov eax, [esi + 0x2c]
    desc->field_14 = source->field_10;      // mov edi, [esi + 0x10]
    desc->field_2C = source->field_38;      // mov eax, [esi + 0x38]
    desc->field_C = 0x40;                   // mov [ecx + 0xc], 0x40
    desc->field_28 = 1;                    // mov [ecx + 0x28], edx
    desc->field_30 = source->field_3C;      // mov eax, [esi + 0x3c]
    desc->field_34 = 1;                    // mov [ecx + 0x34], edx
    desc->field_38 = 0x53;                  // mov [ecx + 0x38], 0x53
    desc->field_3C = 0;                    // mov [ecx + 0x3c], 0
    uint32_t divisor = source->field_18;    // mov edi, [esi + 0x18]
    if (divisor == 0)                      // test edi, edi
        desc->field_40 = 0x3C;             // mov [ecx + 0x40], 0x3c
    else
        desc->field_40 = source->field_14 / divisor; // xor edx, edx; div edi
    switch (source->field_4C)              // cmp esi, 4; ja / jmp [esi*4 + 0x870a1c]
    {
    case 0: desc->field_44 = 0x80000000; break;  // 0x8709EF
    case 1: desc->field_44 = 2; break;           // 0x8709F8
    case 2: desc->field_44 = 4; break;           // 0x870A01
    case 3: desc->field_44 = 8; break;           // 0x870A0A
    default: desc->field_44 = 0; break;          // 0x870A13
    }
}
// 00870A30 - fills a second sampler-like descriptor from a source block.
// Source in EDX, destination in ECX. Filter +0x4 is mapped 1->0, 2->1, 4->2;
// the source fields +0x10/+0x14/+0x18 go to +0xC/+0x10/+8; 00870B10 fills
// +0x1C; +0x28/+0x2C swap the pair +0x20/+0x24 when the mode at +0x20 is 1;
// +0x34/+0x38/+0x30/+0x3C copy +0x1C/+0x2C/(constant 0x20)/+0x30; and the
// address mode +0x44 selects +0x4C/+0x50.
// @lift 00870A30
// @this ecx
// @class EffectSamplerDescView
// @branches 10
// @indirect 0
void effect_sampler_desc2_00870A30(EffectSamplerSourceView *source, EffectSamplerDescView *desc)
{
    desc->field_0 = source->field_0;        // mov [ecx], eax
    uint32_t mode = source->field_4;        // mov eax, [edx + 4]
    if (mode == 1)                         // cmp eax, 1; jne
        desc->field_4 = 0;                 // mov [ecx + 4], esi
    else if (mode == 2)                    // cmp eax, 2; jne
        desc->field_4 = 1;                 // mov [ecx + 4], 1
    else if (mode == 4)                    // cmp eax, 4; jne
        desc->field_4 = 2;                 // mov [ecx + 4], 2
    desc->field_C = source->field_10;       // mov [ecx + 0xc], eax
    desc->field_10 = source->field_14;      // mov [ecx + 0x10], eax
    desc->field_8 = 0;                     // mov [ecx + 8], esi
    desc->field_14 = 0;                    // mov [ecx + 0x14], esi
    desc->field_18 = 0;                    // mov [ecx + 0x18], esi
    desc->field_1C = jump_table_lookup_00870B10(); // call 0x870b10
    uint32_t m = source->field_20;          // mov eax, [edx + 0x20]
    if (m == 1)                           // cmp eax, 1
    {
        desc->field_28 = source->field_24;  // mov [ecx + 0x28], eax
        desc->field_2C = 0;                // mov [ecx + 0x2c], esi
    }
    else
    {
        desc->field_28 = m;                // mov [ecx + 0x28], eax
        desc->field_2C = source->field_24;  // mov [ecx + 0x2c], eax
    }
    desc->field_34 = source->field_1C;      // mov [ecx + 0x34], eax
    desc->field_38 = source->field_2C;      // mov [ecx + 0x38], eax
    desc->field_30 = 0x20;                  // mov [ecx + 0x30], 0x20
    desc->field_3C = source->field_30;      // mov [ecx + 0x3c], eax
    desc->field_48 = 0;                    // mov [ecx + 0x48], esi
    uint32_t addr = source->field_44;       // mov edx, [edx + 0x44]
    if (addr > 4)                          // cmp edx, 4; ja
    {
        if (addr == 8)                     // cmp edx, 8
        {
            desc->field_50 = 0;            // mov [ecx + 0x50], esi
            desc->field_4C = 4;            // mov [ecx + 0x4c], 4
        }
        else if (addr == 0x80000000)       // cmp edx, 0x80000000
        {
            desc->field_4C = 0;            // mov [ecx + 0x4c], esi
            desc->field_50 = 0;            // mov [ecx + 0x50], esi
        }
        else
        {
            desc->field_50 = 0;            // L_00870AD2
            desc->field_4C = 1;
        }
    }
    else if (addr == 4)                    // je 0x870ade
    {
        desc->field_50 = 0;                // L_00870ADE
        desc->field_4C = 3;
    }
    else
    {
        uint32_t v = addr - 1;             // dec edx
        if (v == 0)                        // je 0x870ad2
        {
            desc->field_50 = 0;            // L_00870AD2
            desc->field_4C = 1;
        }
        else
        {
            v--;                          // dec edx
            if (v != 0)                    // jne 0x870ad2
            {
                desc->field_50 = 0;        // L_00870AD2
                desc->field_4C = 1;
            }
            else
            {
                desc->field_50 = 0;        // fall through at 0x870ac6
                desc->field_4C = 2;
            }
        }
    }
}
// 00873150 - spatial hit query: tests one element against a record built from
// an argument block, fills a query scratch object and continues in the
// big hit-test function.
//
// ABI (from the lift): this in EDI, two stack arguments ([ebp+8] returned and
// kept, [ebp+0xC] a dword block read at +0x0..+0x14), ret 8. ESI holds the
// scratch object at [ebp-0xA8] (0x68 bytes).
//
// Behaviour:
//   1. helper_clHitObjectBase_0064B2E0 constructs the scratch object (this in
//      ESI) (00873177);
//   2. the two array fields of `this` are required (0087317F-8B);
//   3. a 0x30-byte record at [ebp-0xE0] is filled with six dwords from the
//      argument block and six zero floats (00873191-1CB);
//   4. effect__helper_0085BD60 compares record halves against this+0xC and
//      must return true (008731FC-203);
//   5. for each of this->count_4 elements (stride 0x78) vec3_cross_helper_0085B9A0
//      is tried; on a hit the squared length is computed with
//      fn_3_component_vector_subtract_00410140 and
//      fn_3_component_vector_arithmetic_00410120, the scratch object is filled
//      (active flag +1, three floats at +0x1C, distance at +0x28, face at
//      +0x2C = 0x80000000, three floats at +0x4) and the walk stops
//      (00873258-F2);
//   6. mem_copy_006441D0 runs on the scratch object and [ebp+8] is returned
//      (008732F9-31D).
//
// LIKELY: this is a sphere/box hit query over an element array; the exact
// meaning of the record halves and the query fields is not established.
//
struct QueryScratch {
    uint32_t active_0;             // +0x0 set to 1 on a hit
    uint32_t field_4;              // +0x4
    uint32_t field_8;              // +0x8
    uint32_t field_C;              // +0xC
    uint8_t _reserved_10[0xC];       // +0x10..0x1C
    float pos_1C[3];               // +0x1C..0x24
    float distance_28;             // +0x28
    uint32_t face_2C;              // +0x2C set to 0x80000000
    uint8_t _reserved_30[0x38];      // +0x30..0x68
};
// 0x30-byte record at [ebp-0xE0]: six dwords from the argument block followed
// by six floats zeroed before the comparisons.
struct HitRecord {
    uint32_t dword_0;             // +0x0
    uint32_t dword_4;             // +0x4
    uint32_t dword_8;             // +0x8
    uint32_t dword_C;             // +0xC
    uint32_t dword_10;            // +0x10
    uint32_t dword_14;            // +0x14
    float f_18;                   // +0x18
    float f_1C;                   // +0x1C
    float f_20;                   // +0x20
    float f_24;                   // +0x24
    float f_28;                   // +0x28
    float f_2C;                   // +0x2C
};
// @lift 00873150
// @this edi
// @class EffectSpatialQuery
// @branches 6
// @indirect 0
uint32_t effect__member_00873150(EffectSpatialQuery *self, uint32_t arg8, const uint32_t *block)
{
    QueryScratch query;                                        // [ebp-0xA8]
    helper_clHitObjectBase_0064B2E0(&query);                   // 00873177: this in ESI
    const uint32_t saved = arg8;                                // [ebp-0xB0]

    if (self->count_4 && self->array_8)                         // 0087317F-8B
    {
        HitRecord record;                                      // [ebp-0xE0]
        record.dword_0 = block[0];                              // 00873193
        record.dword_4 = block[1];                              // 0087319E
        record.dword_8 = block[2];                              // 00873195
        record.dword_C = block[3];                              // 008731B3
        record.dword_10 = block[4];                             // 008731E0
        record.dword_14 = block[5];                             // 008731C8
        record.f_18 = 0.0f;                                     // 00873198
        record.f_1C = 0.0f;                                     // 008731A1
        record.f_20 = 0.0f;                                     // 008731AD
        record.f_24 = 0.0f;                                     // 008731B6
        record.f_28 = 0.0f;                                     // 008731C2
        record.f_2C = 0.0f;                                     // 008731CB

        if (static_cast<bool>(
                effect__helper_0085BD60(&record, &record.dword_C, &self->field_C))) // 008731FC
        {
            int32_t best = 0;                                  // [ebp-0xAC]
            if (self->count_4 > 0)                              // 00873213-15
            {
                for (uint32_t offset = 0;;) {
                    uint8_t *const element =
                        reinterpret_cast<uint8_t *>(self->array_8) + offset; // 00873220-31
                    if (static_cast<bool>(vec3_cross_helper_0085B9A0(
                            element, block, &record.f_24, &record.f_18)))     // 00873235
                    {
                        query.active_0 = 1;                        // 0087326B
                        const float *const v = fn_3_component_vector_subtract_00410140(
                            &record.f_24, &record.dword_C, &record); // 00873272
                        const float lengthSq = v[0] * v[0] + v[1] * v[1] + v[2] * v[2]; // 00873277-8E
                        query.distance_28 = static_cast<float>(
                            fn_3_component_vector_arithmetic_00410120(lengthSq)); // 0087329F
                        query.pos_1C[0] = record.f_18;              // 008732B9
                        query.pos_1C[1] = record.f_1C;              // 008732C5
                        query.pos_1C[2] = record.f_20;              // 008732D1
                        query.field_4 = record.f_24;               // 008732E0
                        query.field_8 = record.f_28;               // 008732E6
                        query.field_C = record.f_2C;               // 008732EC
                        query.face_2C = 0x80000000u;                // 008732F2
                        break;                                     // 008732AD: falls to the epilogue
                    }
                    if (++best >= self->count_4)                    // 00873244-51
                        break;
                    offset += 0x78;                                // 00873245
                }
            }
        }
    }

    mem_copy_006441D0(saved, &query);                           // 00873307: EAX = saved, EDX = &query
    KEEP_security_check_cookie();                               // 00873315, cookie g_A57ABC
    return saved;                                              // 0087330F
}
// ---------------------------------------------------------------------------
// 00874300 effect__member_00874300   [summarized]
// difficulty hard; lifted body 217 lines; this=edi; 7 field
// offsets; 7 branches; 0 indirect dispatches.
// direct calls: vector_length_normalize_0040FA40, fpu_leaf_0061CE60, helper_clHitObjectBase_0064B2E0, mem_copy_0064B370, event_helper_0069A8D0, clracecamera__helper_0084C120, KEEP_security_check_cookie, KEEP_ArrayUnwind
// guest globals: 625D90,8FD488,A176EC,A57ABC,EAF4CC,EAF4D0,EAF4D4
// Lifted body: lift/00874300.c   facts: notes/facts/00874300.md
// ---------------------------------------------------------------------------
// 00899400 - build an identity 4x4 matrix on the stack, pass it to
// vfx_type_update_008995E0 (matrix in EDI, float argument on the stack),
// then hand its result to geometry_query_leaf (result in EDX, the second
// argument pushed twice). Two stack arguments, `ret 8`.
// @lift 00899400
// @this none
// @branches 0
// @indirect 0
void vfx_ground_hit_dispatch_00899400(void *arg, float value)
{
    float matrix[16] = {
        1.0f, 0.0f, 0.0f, 0.0f,     // [ebp-0x40]: 1.0 then zeros
        0.0f, 1.0f, 0.0f, 0.0f,     // [ebp-0x30]: 1.0 at +4
        0.0f, 0.0f, 1.0f, 0.0f,     // [ebp-0x20]: 1.0 at +8
        0.0f, 0.0f, 0.0f, 1.0f,     // [ebp-0x10]: 1.0 at +12
    };
    uint32_t handle = vfx_type_update_008995E0(matrix, value);   // 0x8995E0
    geometry_query_leaf(handle, arg, arg);                        // 0x899460
}
// 00899740 - forwarding helper: read a vec3 through EAX, then pass it to
// the vfx type update 0x8991A0 together with the stack argument.
// Original ABI: vec3 pointer in EAX, one argument at [ebp+8], `ret 4`.
// @lift 00899740
// @this none
// @branches 0
// @indirect 0
void alias_of_vfx_type_update_00899740(const float *vec, void *arg)
{
    vfx_type_update_008991A0(arg, vec[0], vec[1], vec[2]);   // 0x8991A0
}
// 00899770 - forwarding helper: read a vec3 through EAX, then pass it to
// the vfx mode dispatch 0x899210 together with the stack argument.
// Original ABI: vec3 pointer in EAX, one argument at [ebp+8], `ret 4`.
// @lift 00899770
// @this none
// @branches 0
// @indirect 0
void vec3_read_float_triplet(const float *vec, void *arg)
{
    vfx_mode_dispatch(arg, vec[0], vec[1], vec[2]);   // 0x899210
}
// 00899D20 - builds a 4x4 frame (view-style matrix) from two vectors.
//
// Original ABI: EDI = out (16 floats), EAX = b, EBX = a (= [ebp+8]), and the
// third vector up at [ebp+0xC]; ret 8. The x87 stack was read from the image
// (the lift drops `fxch` instructions, so its variable model alone is not
// trustworthy):
//   N = normalize(a - b)                     first call 004BE280 (esi = &N)
//   M = normalize(up x N)                    second call 004BE280 (esi = &M)
//   C = N x M
//   out = { M.x, C.x, N.x, 0,   M.y, C.y, N.y, 0,   M.z, C.z, N.z, 0,
//           -dot(M,a), -dot(C,a), -dot(N,a), 1 }
// The columns are M, C, N and the translation row uses a, so this is a
// world-to-view style frame (LIKELY: 34 callers are ribbon emitter updates).
// vec3_normalize (004BE280) normalizes three floats in place and leaves
// esi = the vector; a zero-length vector is left unchanged (fcom/test ah,0x41).
// The image computes the products in x87 extended precision and rounds once
// at each `fstp dword`; the C++ below rounds each float operation to float.
// @lift 00899D20
// @this none
// @branches 0
// @indirect 0
void vfx_frame_from_two_vectors(float *out, const float *a, const float *b, const float *up)
{
    float n[3] = { a[0] - b[0], a[1] - b[1], a[2] - b[2] };  // fld/fsub, stored at [ebp-0x10..-8]
    vec3_normalize(n);                                     // 00899D64: call 0x4be280 (esi = n)

    float m[3];
    m[0] = up[1] * n[2] - up[2] * n[1];                     // [ebp-0x20]
    m[1] = up[2] * n[0] - up[0] * n[2];                     // [ebp-0x1C]
    m[2] = up[0] * n[1] - up[1] * n[0];                     // [ebp-0x18]
    vec3_normalize(m);                                     // 00899DC8: call 0x4be280 (esi = m)

    float c[3];
    c[0] = n[1] * m[2] - n[2] * m[1];                       // [ebp-0x30]
    c[1] = n[2] * m[0] - n[0] * m[2];                       // [ebp-0x2C]
    c[2] = n[0] * m[1] - n[1] * m[0];                       // [ebp-0x28]

    out[0x0] = m[0];  out[0x1] = c[0];  out[0x2] = n[0];  out[0x3] = 0.0f;
    out[0x4] = m[1];  out[0x5] = c[1];  out[0x6] = n[1];  out[0x7] = 0.0f;
    out[0x8] = m[2];  out[0x9] = c[2];  out[0xA] = n[2];  out[0xB] = 0.0f;
    out[0xC] = -(m[0] * a[0] + m[1] * a[1] + m[2] * a[2]);  // [edi+0x30], negated after fchs
    out[0xD] = -(c[0] * a[0] + c[1] * a[1] + c[2] * a[2]);  // [edi+0x34]
    out[0xE] = -(n[0] * a[0] + n[1] * a[1] + n[2] * a[2]);  // [edi+0x38]
    out[0xF] = 1.0f;                                       // fld1; fstp [edi+0x3c]
}
// 008A5BF0 - fixes up a self-relative resource blob into absolute pointers.
// `out` arrives in EAX and `in` on the stack (ret 4). The output records the
// blob base twice, then for each of the in->count_2C entries at base+0x20
// chains the next-entry pointer (+0xC = entry + 0x10 + entry->4). Rows at
// base+0x30 (in->count_34 rows, 0x140 bytes apart, 16 dwords each) have each
// entry translated: non-negative values become base(+0xC) + value, negative
// ones become null. Finally three more in-relative offsets are made absolute.
// No `this`: ECX is saved and never read.
// @lift 008A5BF0
// @this -
// @branches 6
// @indirect 0
void effect_resource_fixup_008A5BF0(EffectResourceOut *out, EffectResourceIn *in)
{
    out->field_0 = reinterpret_cast<uint32_t>(in);   // mov [eax], ebx
    out->field_4 = in;                              // mov [eax + 4], ebx
    out->field_8 = reinterpret_cast<uint32_t>(in) + in->field_20; // mov ecx, [ebx+0x20]; add ecx, ebx
    out->field_C = reinterpret_cast<uint32_t>(in) + in->field_28; // mov edx, [ebx+0x28]; add edx, ebx
    uint32_t offset = 0;                    // xor ecx, ecx
    for (uint32_t i = 0; i < in->count_2C; i++)   // jbe 0x8a5c3a
    {
        uint8_t *entry = reinterpret_cast<uint8_t *>(out->field_C) + offset; // lea esi, [edx + ecx]
        offset += 0x10;                    // add ecx, 0x10
        uint8_t *next = reinterpret_cast<uint8_t *>(out->field_C) + offset;   // add edx, ecx
        offset += *reinterpret_cast<uint32_t *>(entry + 4);                  // add ecx, [esi + 4]
        *reinterpret_cast<uint32_t *>(entry + 0xC) = reinterpret_cast<uint32_t>(next); // mov [esi + 0xC], edx
    }
    uint32_t rowOffset = 0;                 // mov dword ptr [ebp + 8], 0
    for (uint32_t j = 0; j < out->field_4->count_34; j++)  // jbe 0x8a5c94
    {
        uint32_t *row = reinterpret_cast<uint32_t *>(out->field_10 + rowOffset); // mov edx, [eax+0x10]; add edx, [ebp+8]
        for (uint32_t k = 0; k < 0x10; k++) // jb 0x8a5c60
        {
            int32_t value = static_cast<int32_t>(row[k]);  // mov esi, [edx + ecx*4]
            if (value >= 0)                // js 0x8a5c71
                row[k] = out->field_C + static_cast<uint32_t>(value); // add edi, esi; mov [edx+ecx*4], edi
            else
                row[k] = 0;                // mov dword ptr [edx + ecx*4], 0
        }
        rowOffset += 0x140;                // add dword ptr [ebp + 8], 0x140
    }
    out->field_14 = reinterpret_cast<uint32_t>(in) + in->field_38; // [eax+0x14]
    out->field_18 = reinterpret_cast<uint32_t>(in) + in->field_40; // [eax+0x18]
    out->field_1C = reinterpret_cast<uint32_t>(in) + in->field_48; // [eax+0x1c]
}
// 008A62D0 - create the handle stored at out+8: mark the resource object,
// allocate a 0x30-byte block from the singleton at [0xEC2B50] (vtable slot 1,
// args 0x30 and 0), stamp a 0x20/0 header on it, charge 0x20 to [0xEC2B28]
// and keep the payload at block+0x10. out+4 receives the resource.
// Original ABI: resource in ESI, out in EDI (no stack arguments).
// @lift 008A62D0
// @this edi
// @class EffectStateView
// @branches 3
// @indirect 1
void effect__helper_008A62D0(EffectResourceObj *resource, EffectStateView *out)
{
    out->field_4 = resource;                     // +0x04
    if (!(resource->flags_9 & 1)) {              // test byte ptr [esi+9], 1
        model_handle_copy(resource);            // 0x8A7280
        resource->flags_9 |= 1;                 // or byte ptr [esi+9], 1
    }

    void **vtable = *reinterpret_cast<void ***>(&g_EC2B50);
    using AllocFn = void *(*)(void *, uint32_t, uint32_t);
    uint8_t *block = static_cast<uint8_t *>(
        reinterpret_cast<AllocFn>(vtable[1])(reinterpret_cast<void *>(g_EC2B50), 0x30, 0));

    if (block) {
        *reinterpret_cast<uint32_t *>(block) = 0x20;        // [eax]
        *reinterpret_cast<uint32_t *>(block + 4) = 0;       // [eax+4]
        g_EC2B28 += 0x20;                                  // add [0xEC2B28], 0x20
        uint8_t *payload = block + 0x10;
        if (payload) {
            out->field_8 = effect__helper_008A5BF0(out->field_4);   // 0x8A5BF0
            return;
        }
    }
    out->field_8 = 0;                            // +0x08
}
// 008A8690 - fill a handle from the singleton at [0xEC337C] (vtable slot
// 0xF0), read one dword out of it (slot 0x1C), release the handle (slot 8)
// and publish the dword at self+0x1F0. Original ABI: this in ESI, no stack
// arguments. The trailing 0x8C68A1 is __security_check_cookie (cookie
// g_A57ABC).
// @lift 008A8690
// @this esi
// @class EffectHolder
// @branches 2
// @indirect 3
void effect__member_008A8690(EffectHolder *self)
{
    void *source = reinterpret_cast<void *>(g_EC337C);   // [0xEC337C]
    void *handle = nullptr;                             // [ebp-0x30]
    uint32_t block[10] = {};                              // [ebp-0x2C..ebp-8]

    void **vtable = *reinterpret_cast<void ***>(source);  // [ecx]
    using FillFn = void (*)(void *, uint32_t *);
    reinterpret_cast<FillFn>(vtable[0xF0 / 4])(source, reinterpret_cast<uint32_t *>(&handle));  // call [eax+0xF0]

    if (handle) {
        void **handleVtable = *reinterpret_cast<void ***>(handle);  // [eax]
        using ReadFn = void (*)(void *, uint32_t *);
        reinterpret_cast<ReadFn>(handleVtable[0x1C / 4])(handle, block);  // call [ecx+0x1C]
    }

    uint32_t value = block[1];                            // [ebp-0x28]
    if (handle) {
        void **handleVtable = *reinterpret_cast<void ***>(handle);
        using ReleaseFn = void (*)(void *);
        reinterpret_cast<ReleaseFn>(handleVtable[8 / 4])(handle);      // call [ecx+8]
    }
    self->field_1F0 = value;                              // +0x1F0

    KEEP_security_check_cookie();                         // 0x8C68A1, cookie g_A57ABC
}
// 008DE850 - walk the update entry array of the context at this+0x30 and
// dispatch every entry whose key passes the range filter.
// The first vtable call (this->iterator_34's slot 0x68) writes a key into a
// stack local; a non-zero return aborts. With no callback (this+0x180) the
// cached key is still refreshed. Depending on whether the cached key
// (this+0x17C) is below or above the new key, one of two filters runs over the
// 16-byte entries at context+0xCC:
//   - cached key below new key: keep entries with key > cached key (when the
//     cached key is non-zero) and key <= new key;
//   - otherwise: keep entries with key < context+0xA8, or key <= new key, or
//     key inside [0xA8,0xAC] and key > cached key.
// Kept entries call this's vtable slot 0xBC (which writes a second local) and
// then the callback at this+0x180 with six arguments; the element pointer is
// the array base + index*0x10 + entry->payload (0 when payload is 0).
// @lift 008DE850
// @this esi
// @class EffectMemberView
// @branches 18
// @indirect 5
void effect__member_008DE850(EffectMemberView *self)
{
    EffectUpdateContext *context = reinterpret_cast<EffectUpdateContext *>(self->context_30); // 008DE850: mov eax, [esi+0x30]
    if (!context->entries_CC)                    // 008DE856: cmp dword ptr [eax+0xcc], 0
        return;
    uint32_t iterator = self->iterator_34;       // 008DE863: mov ecx, [esi+0x34]
    uint32_t newKey;                             // [esp] - written by slot 0x68 (LIKELY out)
    uint32_t status = reinterpret_cast<EffectMemberVtable *>(
        *reinterpret_cast<uint32_t *>(iterator))->slot_68(iterator, &newKey); // 008DE86F: call [edx+0x68]
    if (status != 0)                             // 008DE871: test eax, eax
        return;
    if (self->callback_180 == 0) {                // 008DE879: cmp dword ptr [esi+0x180], eax
        self->currentKey_17C = newKey;            // 008DEA1E: mov [esi+0x17c], ecx
        return;
    }
    if (self->currentKey_17C == newKey)           // 008DE88E: cmp eax, ecx
        return;

    auto dispatchEntry = [&](EffectUpdateEntry *entry, uint32_t index) {
        uint32_t element = entry->payload_8
            ? reinterpret_cast<uint32_t>(context->entries_CC) + index * 0x10 + entry->payload_8
            : 0;                                 // 008DE8EE..008DE8FF / 008DE9B3..008DE9C4
        uint32_t local = 0;                      // 008DE90E: mov dword ptr [esp+0x14], 0
        reinterpret_cast<EffectMemberVtable *>(self->vtable_0)->slot_BC(
            reinterpret_cast<uint32_t>(self), &local); // 008DE916: call [edx+0xbc]
        using Callback = void (*)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
        reinterpret_cast<Callback>(self->callback_180)( // 008DE936: call [esi+0x180]
            self->callbackArg_184, entry->key_0, element, entry->value_4, local,
            self->field_4);
    };

    if (self->currentKey_17C < newKey)            // 008DE88E/008DE8A2: jae goes to the second loop
    {
        for (uint32_t i = 0; i < context->count_C8; ++i) // 008DE8B4/008DE950
        {
            EffectUpdateEntry *entry = &context->entries_CC[i];
            if (self->currentKey_17C != 0       // 008DE8D4: cached key non-zero?
                && entry->key_0 <= self->currentKey_17C) // 008DE8E6: jbe skips
                continue;
            if (entry->key_0 > newKey)           // 008DE8E8: ja skips
                continue;
            dispatchEntry(entry, i);
        }
    }
    else
    {
        for (uint32_t i = 0; i < context->count_C8; ++i) // 008DE973/008DEA15
        {
            EffectUpdateEntry *entry = &context->entries_CC[i];
            if (entry->key_0 >= context->range_Begin_A8) // 008DE99B: jb keeps
            {
                if (entry->key_0 > newKey)       // 008DE99D/008DE9A1: jbe keeps
                {
                    if (entry->key_0 > context->range_End_AC) // 008DE9A9: ja skips
                        continue;
                    if (entry->key_0 <= self->currentKey_17C) // 008DE9B1: jbe skips
                        continue;
                }
            }
            dispatchEntry(entry, i);
        }
    }
    self->currentKey_17C = newKey;                // 008DE95D / 008DEA21: mov [esi+0x17c], ecx
}
}
