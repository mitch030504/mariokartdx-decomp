// ---------------------------------------------------------------------------
// Shader.cpp - shader creation, texture-vector insert, interface release.
// ---------------------------------------------------------------------------
#include "mkdx/render/Shader.h"
namespace render {
// Length of a NUL-terminated string (inlined everywhere in the guest).
static u32 StrLen(const char *s)
{
    const char *p = s;
    while (*p)
        ++p;
    return static_cast<u32>(p - s);
}
using mkdx::g_liveBlockCount;
using mkdx::g_free;
ShaderFactory *g_shaderFactory;               // 0x00EC3380
// Lookup used by CreateShader (0x008A9280): (name, key) -> existing shader.
Shader *FindShader(const char *name, const char *key);  // 0x008A9280
// Grow the texture vector to hold one more element (0x008A9420).
void GrowTextureVector(TextureVector *vec);             // 0x008A9420
// Move/construct elements from [end] down to [pos] (0x008A9640).
void MoveTextureElements(void *pos, void *end);          // 0x008A9640
// std::string ctor from (char*, length) used twice for shader keys.
void BuildString(void *out, const char *text, u32 length); // 0x00428F40
void BuildStringRaw(void *out, const char *text, u32 length); // 0x00404BA0
// Release a std::string (0x005F4C20).
void ReleaseString(void *str);                           // 0x005F4C20
// Shader registration test (0x008A9F10): (shader, keyA, keyB) -> bool.
bool RegisterShader(Shader *shader, const char *keyA, int a3); // 0x008A9F10
// 0x008A9050 - find-or-create the shader for (name, a2, a3, a4).
// Original ABI: this in EDX, four stack arguments (`ret 0x10`).
// @lift 008A9050
// @this edx
// @class Shader
// @branches 10
// @indirect 4
// @delegated 0x04,0x08 (factory vtable slots reached after edx is repurposed)
// @delegatedGlobals 0xA57ABC,0xEC3380,0x943480,0xEAF02C
// @extra 0x0 (the shader's vtable store is addressed through ebx)
Shader *ShaderManager::CreateShader(const char *name, const char *a2, int a3, int a4)
{
    Shader *existing = FindShader(name, a2);  // 0x008A9280
    if (existing != nullptr)
        return existing;

    void **factoryVtable = *reinterpret_cast<void ***>(g_shaderFactory);
    Shader *shader = reinterpret_cast<Shader *>(
        reinterpret_cast<void *(*)(void *, u32)>(factoryVtable[1])(
            g_shaderFactory, 0x1C8));         // 0x008A90B4 push 0x1C8
    if (shader == nullptr)
        return nullptr;

    // Construct the ShaderPlatformDependency base in place (0x008A9790 with
    // this in EDX), then override the vtable with the derived one.
    ConstructPlatformDependency(shader);     // 0x008A9790 (this in EDX)
    shader->vtable = reinterpret_cast<void *>(0x00A16E5C);

    u8 keyA[0x1C];                            // [ebp-0x48]
    u8 keyB[0x1C];                            // [ebp-0x2C]
    // Both keys are built from (this + 0x10) and one of the two arguments.
    BuildString(keyA, reinterpret_cast<const char *>(this) + 0x10, reinterpret_cast<u32>(a2)); // 0x00428F40
    BuildString(keyB, reinterpret_cast<const char *>(this) + 0x10, reinterpret_cast<u32>(name)); // 0x00428F40

    // The two string views are normalised to their heap or SSO pointer (the
    // `[x+0x14] < 0x10 ? x` idiom at 0x008A9116/0x008A911A).
    const char *viewA = *reinterpret_cast<u32 *>(keyA + 0x14) < 0x10
        ? reinterpret_cast<const char *>(keyA)
        : *reinterpret_cast<char **>(keyA);
    const char *viewB = *reinterpret_cast<u32 *>(keyB + 0x14) < 0x10
        ? reinterpret_cast<const char *>(keyB)
        : *reinterpret_cast<char **>(keyB);

    (void)viewA;                             // normalised but not passed
    (void)a4;                                // copied into the record struct, not modelled
    bool registered = RegisterShader(shader, viewB, a3); // 0x008A9F10
    if (registered) {
        u8 nameCopyA[0x20];                   // [ebp-0x190]
        u8 nameCopyB[0x20];                   // [ebp-0x174]
        BuildStringRaw(nameCopyA, name, StrLen(name));   // 0x00404BA0
        BuildStringRaw(nameCopyB, a2, StrLen(a2));       // 0x00404BA0
        // NOTE: the registers pass `this` (EDI) as the vector argument of
        // 0x008A9370 and the first key string (ECX) as its position; the exact
        // container identity is not established.
        InsertTextureSlot(reinterpret_cast<TextureVector *>(this), keyA); // 0x008A9370
        ReleaseString(nameCopyA);            // 0x005F4C20
        return shader;
    }
    // Registration failed: hand the object back to the factory.
    void **failVtable = *reinterpret_cast<void ***>(g_shaderFactory);
    reinterpret_cast<void (*)(void *, Shader *)>(failVtable[2])(g_shaderFactory, shader);
    return nullptr;
}
// 0x008A9370 - insert room for one 0x144-byte element at `pos`. The guest
// passes the vector in EDI and the position in ECX.
// @lift 008A9370
// @this edi
// @class TextureVector
// @branches 5
// @indirect 0
// @delegatedGlobals 0xA57ABC
// @extra 0x0 (begin is accessed as [edi] without a displacement)
void InsertTextureSlot(TextureVector *vec, void *pos)
{
    u8 *position = static_cast<u8 *>(pos);
    u8 *end = static_cast<u8 *>(vec->end);    // +0x04
    if (position < static_cast<u8 *>(vec->begin) || position > end) {
        // Out-of-range position: append at the end (same path as end).
        if (end == vec->capacity)             // +0x08
            GrowTextureVector(vec);          // 0x008A9420
        MoveTextureElements(vec->end, vec->end); // 0x008A9640
    } else {
        // index = (position - begin) / 0x144  (signed magic multiply)
        ptrdiff_t index = (position - static_cast<u8 *>(vec->begin)) / 0x144;
        if (end == vec->capacity)
            GrowTextureVector(vec);          // 0x008A9420
        u8 *where = static_cast<u8 *>(vec->begin) + index * 0x144;
        MoveTextureElements(where, vec->end); // 0x008A9640
    }
    vec->end = static_cast<u8 *>(vec->end) + 0x144; // +0x04
}
// 0x008AA630 - release the five interfaces at +0x04..+0x14 through their slot
// 2, then clear +0x20/+0x24. Original ABI: this in ESI.
// @lift 008AA630
// @this esi
// @class Shader
// @branches 5
// @indirect 5
// @extra 0x0 (the vtable slot is never read through a displacement)
Shader::~Shader()
{
    void *slots[5] = { interface04, interface08, interface0C, interface10, interface14 };
    for (int i = 0; i < 5; ++i) {
        if (slots[i] != nullptr) {
            void **vtable = *reinterpret_cast<void ***>(slots[i]);
            reinterpret_cast<void (*)(void *)>(vtable[2])(slots[i]);
        }
    }
    interface04 = nullptr;
    interface08 = nullptr;
    interface0C = nullptr;
    interface10 = nullptr;
    interface14 = nullptr;
    field20 = 0;                             // +0x20
    field24 = 0;                             // +0x24
}
}
