// B12-render continuation, render group: popup title resource registration.
#include <cstdint>
#include "mkdx/render/Common2.h"
#include "mkdx/render/RenderPopup.h"
namespace render {
// Reconstructed in render_core2.cpp (0x004032E0): sink in EAX, two stack args.
void AppendRecord20(Record20Sink* sink, void* notifyArg, uint32_t key);
// One of the five vtable calls: object at owner+0x58, slot +0x14.
static void InvokeSlot14(void* owner, uint32_t tag, uint32_t arg)
{
    uint8_t* object = static_cast<uint8_t*>(owner) + 0x58;
    void** vtable = *reinterpret_cast<void***>(object);
    reinterpret_cast<void (*)(void*, uint32_t, uint32_t)>(
        vtable[0x14 / 4])(object, tag, arg);
}
// @lift 007FD590
// @this esi
// @class render::PopupRenderer
// @branches 0
// @indirect 5   (vtable slot +0x14 on the +0x58 object, five times)
// @cc thiscall 0
//
// Register the popup title resources: append two records to the sink at
// [self+0xC04]+0x44 (keys from the +0x54 and +0x5C object sizes) and issue five
// tagged calls through the sink's +0x58 vtable object.
void PopupTitleSwtexBack(PopupRenderer* self)
{
    PopupOwner* object = self->fieldC04;                  // 0x007FD595 +0xC04
    void* sizeSource = *reinterpret_cast<void**>(
        reinterpret_cast<uint8_t*>(object) + 0x54);      // 0x007FD59B
    uint32_t keyA = *reinterpret_cast<uint32_t*>(
        static_cast<uint8_t*>(sizeSource) + 0x40) + 0x14; // 0x007FD59E/A4
    void* sink = *reinterpret_cast<void**>(
        reinterpret_cast<uint8_t*>(object) + 0x44);      // 0x007FD5A1
    AppendRecord20(static_cast<Record20Sink*>(sink),
                   const_cast<char*>(g_popupTitleSwtex), keyA); // 0x007FD5AF
    void* sizeSource2 = *reinterpret_cast<void**>(
        reinterpret_cast<uint8_t*>(object) + 0x5C);      // 0x007FD5B4
    uint32_t keyB = *reinterpret_cast<uint32_t*>(
        static_cast<uint8_t*>(sizeSource2) + 0x40) + 0xC8; // 0x007FD5B7/BA
    AppendRecord20(static_cast<Record20Sink*>(sink),
                   const_cast<char*>(g_popupTitleSwtexBack), keyB); // 0x007FD5C7
    uint32_t extra = *reinterpret_cast<uint32_t*>(
        reinterpret_cast<uint8_t*>(object) + 0x24) + 0x44A; // 0x007FD5CC/D5
    InvokeSlot14(sink, 0xA649D964u, extra);               // 0x007FD5E5
    InvokeSlot14(sink, 0x64545C59u, 1);                   // 0x007FD601
    InvokeSlot14(sink, 0x77588537u, 0);                   // 0x007FD61D
    InvokeSlot14(sink, 0xCBEF2761u, 1);                   // 0x007FD639
    InvokeSlot14(sink, 0xADC043E2u, 2);                   // 0x007FD655
}
}
