// chunk4c_network_b - SEH-framed container update (008938B0).
#include "mkdx/net/chunk4c_network.h"
namespace mkdx {
    namespace net {
// ---------------------------------------------------------------------------
// @lift 008938B0
// @this ebx
// @class JsonObject
// @extra 0x0
// @branches 4
// @indirect 0
// @delegatedGlobals 0x00A57ABC
// ---------------------------------------------------------------------------
// net::playdata_json_build (parent name, stdcall, 2 arguments, ret 8).
//
// Shape (LIKELY): associative-container insert of `value` into `obj`:
//  - empty container (nonEmpty_08 == 0): allocate a 0x10-byte node, construct
//    it, link it as the first node through 0x893320 and destroy the temporary
//    through 0x893280;
//  - non-empty: lower_bound the key (0x894650), and when the key is absent
//    (0x892F00 false) allocate/construct/insert (0x892E40, 0x893120,
//    0x8949F0, 0x894B20, 0x893A30) and return the value slot node+0x18.
//
// SEH registration (handler 0x00909E0B, state slots at ebp-4 and ebp-8,
// cookie at 0xA57ABC) is compiler scaffolding and is elided, as in the pilot.
// The helper roles are LIKELY: the parent symbol names for them
// (DefaultValueAllocator__vtable_init, clPlayData_Bookkeep__record) are
// legacy heuristics and are not trusted here. Their register ABI is kept by
// passing the live values in the order the lift shows.
int playdata_json_build(JsonObject *obj, uint32_t value)
{
    JsonPair pair;   // ebp-0x38 / ebp-0x34
    JsonSeed seed;   // ebp-0x30 / ebp-0x2C
    JsonHint hint;   // ebp-0x28 / ebp-0x24 / ebp-0x20
    uint32_t node;   // ebp-0x3C

    if (obj->nonEmpty_08 == 0) {
        // 008938E5: the lift reads [ebp-0x30] before writing it. This is the
        // uninitialised slot of the original build, preserved here as a read
        // of an uninitialised local (never "fixed" to 0).
        seed.masked_00 = (seed.masked_00 & 0xFFFFFE06u) | 6u; // 008938E9/EE
        seed.zero_04 = 0;                                     // 008938F9
        node = operator_new(0x10);                            // 008938FD: call 0x830CA0
        if (node != 0)
            node = tree_node_construct_00893FD0(node);        // 00893913: call 0x893FD0
        else
            node = 0;                                        // 0089391A: xor eax, eax
        pair.first_00 = node;                                // 0089391C
        tree_insert_first_00893320(&pair.first_00,
                                   (uint32_t)(uintptr_t)obj); // 0089392E
        // 0089393F: the result left in EAX is the function result; the helper
        // returns it, so it is passed straight through.
        return (int)tree_temp_destroy_00893280(&pair.first_00); // 0089393F
    }

    pair.first_00 = 0;                                     // 00893947
    pair.second_04 = value;                                // 0089394F
    JsonNode *root = (JsonNode *)(uintptr_t)obj->root_00;  // 0089395B
    JsonNode *found = (JsonNode *)(uintptr_t)tree_helper_00894650(
        (uint32_t)(uintptr_t)root);                        // 00893963: call 0x894650
    if (found != (JsonNode *)(uintptr_t)root->field_04 &&
        tree_helper_00892F00((uint32_t)(uintptr_t)found + 0x10,
                             (uint32_t)(uintptr_t)&pair)) { // 00893974
        uint32_t slot = (uint32_t)(uintptr_t)found + 0x18;  // 0089397D
        tree_helper_00892EB0((uint32_t)(uintptr_t)&pair);   // 0089398C
        return (int)slot;                                  // 00893991: mov eax, edi
    }

    // Insert path. The helpers fill `pair`/`hint` through their pointers; the
    // register-only roles are LIKELY.
    tree_helper_00892E40((uint32_t)(uintptr_t)&pair,
                         (uint32_t)(uintptr_t)&hint);       // 008939B0
    tree_helper_00893120((uint32_t)(uintptr_t)&hint.extra_08,
                         g_jsonAllocator);                 // 008939C3
    root = (JsonNode *)(uintptr_t)(*(uint32_t *)(uintptr_t)obj); // 008939D0: edi = [edx]
    uint32_t hintValue = tree_helper_008949F0(
        (uint32_t)(uintptr_t)root,
        (uint32_t)(uintptr_t)&hint.node_00);                // 008939D9
    tree_helper_00894B20((uint32_t)(uintptr_t)root, hintValue,
                         (uint32_t)(uintptr_t)found,
                         (uint32_t)(uintptr_t)&node);       // 008939E6, out slot in ESI
    tree_helper_00893A30((uint32_t)(uintptr_t)&hint.node_00); // 008939F9
    return (int)(node + 0x18);                              // 008939FE: lea eax, [esi+0x18]
}
    }
}
