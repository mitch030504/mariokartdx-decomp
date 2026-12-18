// ---------------------------------------------------------------------------
// Shader.h - shader manager entry points (group Shader).
//
// The three bodies do not share one RTTI class:
//   0x008A9050  manager method: find-or-create a 0x1C8-byte shader object
//   0x008A9370  insert a slot into a vector of 0x144-byte elements (clTexture)
//   0x008AA630  release five interface pointers and clear two more
// Names below are LIKELY unless the lift shows the value directly.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace render {

// Vector of 0x144-byte elements (clTexture-sized), MSVC layout.
struct TextureVector {
    void *begin;                              // +0x00
    void *end;                                // +0x04
    void *capacity;                           // +0x08
};

// The shader object created by 0x008A9050: base ShaderPlatformDependency
// (vtable 0x00A16E64) overridden with vtable 0x00A16E5C.
class Shader {
public:
    ~Shader();                                // 0x008AA630

    void *vtable;                             // +0x00
    void *interface04;                        // +0x04
    void *interface08;                        // +0x08
    void *interface0C;                        // +0x0C
    void *interface10;                        // +0x10
    void *interface14;                        // +0x14
    u8 pad18[0x8];                            // +0x18
    u32 field20;                              // +0x20
    u32 field24;                              // +0x24
};

// Factory singleton used by the shader manager.
struct ShaderFactory {
    void *vtable;                             // +0x00
};
extern ShaderFactory *g_shaderFactory;         // 0x00EC3380

// The shader manager (vtable not established): owns the shader records.
class ShaderManager {
public:
    // 0x008A9050 - find an existing shader or build one; returns it or null.
    // The guest passes four arguments on the stack (`ret 0x10`) and this in EDX.
    Shader *CreateShader(const char *name, const char *a2, int a3, int a4);
};

// 0x008A9370 - make room for one element at `pos` in the vector in EDI.
void InsertTextureSlot(TextureVector *vec, void *pos);

// 0x008A9790 - constructs the ShaderPlatformDependency base in place
// (this in EDX), used by CreateShader before it overrides the vtable.
void ConstructPlatformDependency(void *object);

} // namespace render
