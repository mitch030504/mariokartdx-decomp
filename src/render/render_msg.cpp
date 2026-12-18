// B12-render continuation 3: item-select popup resource registration.
#include <cstdint>
#include "mkdx/render/Common2.h"
#include "mkdx/render/MsgItemSelect.h"
namespace render {
using u32 = uint32_t;
// Reconstructed by an earlier pass (MAPPING.tsv): sink in EAX, notifyArg at
// [ebp+8], record key at [ebp+0xC].
void AppendRecord20(Record20Sink* sink, const char* notifyArg, void* key);
// One tagged call into the vtable object at [self->field84 + 0x58].
static void CallTagged(void* list, u32 tag, void* value)
{
    void* sub = static_cast<uint8_t*>(list) + 0x58;
    void** vt = *reinterpret_cast<void***>(sub);
    reinterpret_cast<void (*)(void*, u32, void*)>(vt[0x14 / 4])(sub, tag, value);
}
// @lift 0079B6F0
// @this esi
// @class render::MsgItemSelect
// @branches 5
// @indirect 6   (owner vtable +8 once, then five +0x14 calls on the +0x58 object)
// @cc custom 0 (this in ESI; ret)
//
// Registers the item-select popup resources. After the owner's virtual is
// active and the popup state is not in mode 0x86, it issues five tagged calls
// (0xC3E3CE08, 0xB863608D, 0xF7101347, 0x50082B3C, 0x2622E0B1) against the
// +0x58 vtable object of the +0x84 sink, then appends three 20-byte records:
// the type back/font keys from the +0x8C/+0x9C tables and the back key from the
// +0xA4 table selected by the 0/1/2 state at +0x11C.
void RegisterItemSelectPopupResources(MsgItemSelect* self)
{
    void** ownerVt = *reinterpret_cast<void***>(self);     // 0x0079B6F0
    bool active = reinterpret_cast<bool (*)(void*)>(ownerVt[8 / 4])(self); // 0x0079B6F7
    if (!active) {                                        // 0x0079B6FB
        return;
    }
    void* state = self->field1A0;                          // 0x0079B702
    uint8_t* stateBytes = static_cast<uint8_t*>(state);
    if (*reinterpret_cast<u32*>(stateBytes + 0x20C) == 0x86) { // 0x0079B708
        return;
    }
    void* list = self->field84;                            // 0x0079B718
    void* slot = *reinterpret_cast<void**>(stateBytes + 0x204); // 0x0079B71E
    CallTagged(list, 0xC3E3CE08, slot);                    // 0x0079B734
    CallTagged(list, 0xB863608D, reinterpret_cast<void*>(1)); // 0x0079B7B8
    CallTagged(list, 0xF7101347, reinterpret_cast<void*>(0)); // 0x0079B7D1
    u32 mode = *reinterpret_cast<u32*>(stateBytes + 0x20C); // 0x0079B7DF
    CallTagged(list, 0x50082B3C, reinterpret_cast<void*>(mode)); // 0x0079B7F5
    mode = *reinterpret_cast<u32*>(stateBytes + 0x20C);    // 0x0079B7FD
    CallTagged(list, 0x2622E0B1,
               reinterpret_cast<void*>(mode + 0x6C));      // 0x0079B81C

    u32 index = *reinterpret_cast<u32*>(stateBytes + 0x20C); // 0x0079B73C
    u32* table = static_cast<u32*>(self->field100);        // 0x0079B742
    void* recordsA = static_cast<void*>(
        *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(self->field8C) + 0x40));
    void* keyA = static_cast<uint8_t*>(recordsA) + table[index * 2] * 20; // 0x0079B748-57
    AppendRecord20(static_cast<Record20Sink*>(list),
                   g_itemSelectPopSwtexTypeBack, keyA);    // 0x0079B766

    index = *reinterpret_cast<u32*>(stateBytes + 0x20C);   // 0x0079B771
    void* recordsB = static_cast<void*>(
        *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(self->field9C) + 0x40));
    void* keyB = static_cast<uint8_t*>(recordsB) + table[index * 2 + 1] * 20; // 0x0079B77D-8D
    AppendRecord20(static_cast<Record20Sink*>(list),
                   g_itemSelectPopSwtexTypeFont, keyB);    // 0x0079B79C

    u32 selected;                                         // 0x0079B824
    switch (self->field11C) {                              // 0x0079B826-3B
    case 0:  selected = 2; break;
    case 1:  selected = 0; break;
    case 2:  selected = 1; break;
    default: selected = 0; break;
    }
    void* recordsC = static_cast<void*>(
        *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(self->fieldA4) + 0x40));
    void* keyC = static_cast<uint8_t*>(recordsC) + selected * 20; // 0x0079B842-4E
    AppendRecord20(static_cast<Record20Sink*>(list),
                   g_itemSelectPopSwtexBack, keyC);        // 0x0079B85D
}
}
