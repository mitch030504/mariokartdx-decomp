#pragma once
// B12-render continuation 7, render group: 4-vertex quad drawer (0x00836510).
// Bounds-checks the rectangle, sets the viewport, selects a draw mode from the
// sprite context's texture type, fills the mode word and submits the sprite
// list, then restores the viewport.
#include <stdint.h>
namespace render {
// The render context this drawer works on (arrives as the second argument in
// EBX): the D3D10 resources and the sprite list it drives.
struct Quad4Context {
    uint8_t pad00[0x4E30]; // +0x00
    void*   field4E30;  // +0x4E30 resource for the default mode (1)
    void*   field4E34;  // +0x4E34 resource for the volume-texture mode (2)
    void*   field4E38;  // +0x4E38 resource for the cube-texture mode (3)
    void*   field4E3C;  // +0x4E3C object receiving the mode word (+0x74)
    void*   field4E40;  // +0x4E40 object receiving the scale float (+0x64)
    void*   field4E44;  // +0x4E44 sprite list (vtable +0x04/+0x10 walked per item)
    uint8_t pad4E48[4]; // +0x4E48
    void*   field4E4C;  // +0x4E4C object whose +0x6C fills the caller's out word
};
// The sprite context (arrives in EAX): only +0x10C is touched here.
struct SpriteContext10C {
    uint8_t pad00[0x10C]; // +0x00
    void*   field10C;   // +0x10C argument of the mode resources' +0x64 slot
};
}
