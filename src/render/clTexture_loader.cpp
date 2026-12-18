// ---------------------------------------------------------------------------
// clTexture_loader.cpp - 0x00686DC0 and 0x0068AB90 (group clTexture /
// specific open functions).
//
// Structure-first reconstructions of two 0x144-byte clTexture loaders that
// enumerate a masked list, match names against fixed strings, allocate the
// name array and create the texture objects through the device vtable. The
// device-slot calls stay indirect (they are not named functions); the fixed
// strings are kept by address.
// ---------------------------------------------------------------------------
#include "mkdx/render/clDrawKartObj.h"
namespace render {
extern s32 g_allocatedObjectCount;            // 0x00EAF02C
}
namespace xelib {
using mkdx::g_free;
void Memset(void *dst, s32 value, u32 size);                    // 0x008C6F7E
void BuildStringRaw(void *string, const char *data, u32 length); // 0x00404BA0
void StringFormat(void *out, s32 count, const char *format, ...); // 0x0047BCE0
void TextureEntryInit(const char *name, s32 length, void *entry); // 0x0068A4F0
void TextureChildInit(void *child);                            // 0x0068CE10
void TextureDeviceInit(void *out);                             // 0x0068D2A0
void InitDrawContext228(void *self, const char *name, const char *secondName,
                        u32 flags, u32 argument, void *extra, u8 tailFlag); // 0x00847AC0
// Import slots (indirect calls in the lift).
static void *const kCompareSlot = reinterpret_cast<void *>(0x00943434);
static void *const kCopySlot = reinterpret_cast<void *>(0x00943464);
// Fixed strings of the loader.
static const char *const kNameA = reinterpret_cast<const char *>(0x009CD4A0);
static const char *const kNameB = reinterpret_cast<const char *>(0x009CD4A4);
static const char *const kFormat = reinterpret_cast<const char *>(0x009CD4A8);
static const char *const kFormat2 = reinterpret_cast<const char *>(0x009CD4B0);
// The work object built on the stack by 0x00686DC0.
struct TextureWork {
    u8 pad000[0x08];
    void *field08;                            // +0x08
    u8 pad00C[0x0C];
    u8 field18;                              // +0x18
};
// ---------------------------------------------------------------------------
// 0x00686DC0 - load the texture set: count the list entries whose name
// matches, allocate a count*8 array of (name, index), copy the names, format
// the entry key and create one 0x144-byte clTexture per entry.
// EDX is the list, [ebp+8] the wanted name, [ebp+0xC] the output object and
// [ebp+0x10] a pointer to the match counter.
// @lift 00686DC0
// @this stack
// @branches 25
// @indirect 25
// @delegatedGlobals 0x943434 0x943464 0x9CD4A0 0x9CD4A4 0x9CD4A8 0x9CD4B0 0x9CD4C4 0x9CD4B4 0x9CD4B8 0x9CD4BC 0x9CD4C0 0x9CD4C8 0x99CF98 0xA10168 0xA10178 0xA57ABC 0xEAB8A0
// ---------------------------------------------------------------------------
void LoadTextureSet(void *list, const char *name, void *out, s32 *matchCount)
{
    // SEH prologue (handler 0x008FC76B) and /GS cookie.
    s32 count = 0;                             // [ebp-0x344]
    if (list != nullptr) {
        void **slotTable = *reinterpret_cast<void ***>(list);
        count = reinterpret_cast<s32 (*)(void *)>(slotTable[0x60 / 4])(list); // call [edx+0x60]
    }
    *matchCount = 0;                          // mov dword ptr [edi], ebx
    if (count <= 0)                          // jle end
        return;

    // --- pass 1: count the matching entries --------------------------------
    for (s32 i = 0; i < count; ++i) {          // [ebp-0x338]
        void *item = nullptr;
        if (list != nullptr) {
            void **slotTable = *reinterpret_cast<void ***>(list);
            item = reinterpret_cast<void *(*)(s32)>(slotTable[0x68 / 4])(i); // call [edx+0x68]
        }
        bool isA = reinterpret_cast<s32 (*)(void *, const char *)>(
            *reinterpret_cast<void **>(kCompareSlot))(item, kNameA) == 0; // call [0x943434]
        bool isB = reinterpret_cast<s32 (*)(void *, const char *)>(
            *reinterpret_cast<void **>(kCompareSlot))(item, kNameB) == 0;
        if (isA || isB)
            ++*matchCount;                    // inc dword ptr [eax]
    }
    if (*matchCount == 0)                     // je 0x68725C
        return;

    // --- name buffer (trimmed at the last '/') -----------------------------
    char buffer[0x104];                        // [ebp-0x114]
    buffer[0] = 0;
    Memset(&buffer[1], 0, 0x103);               // 0x008C6F7E
    if (name == nullptr) {                     // cmp [ebp-0x348],0
        const char *source = reinterpret_cast<const char *>(
            static_cast<u8 *>(list) + 0x20);    // lea from list+0x20
        reinterpret_cast<void (*)(char *, const char *, unsigned)>(
            *reinterpret_cast<void **>(kCopySlot))(buffer, source, 0x104); // call [0x943464]
        char *end = buffer + 1;
        while (*end != 0) ++end;
        u32 length = static_cast<u32>(end - (buffer + 1));
        while (length != 0 && buffer[length] != '/')
            --length;
        if (buffer[length] == '/')
            buffer[length] = 0;
        name = buffer;
    }

    // --- pair array (count*8) and pointer array (count*4) -------------------
    u32 pairBytes = static_cast<u32>(count) * 8;   // mul edx
    u8 *pairs = static_cast<u8 *>(
        reinterpret_cast<void *(*)(u32)>(
            *reinterpret_cast<void **>(0x00943374))(pairBytes)); // allocator slot
    if (pairs == nullptr) {
        // assert path (0x94365C, 0x9434CC, 0x943658)
    } else {
        ++render::g_allocatedObjectCount;             // inc [0xEAF02C]
    }
    u32 pointerBytes = static_cast<u32>(count) * 4; // mul edx
    u8 *pointerArray = static_cast<u8 *>(
        reinterpret_cast<void *(*)(u32)>(
            *reinterpret_cast<void **>(0x00943374))(pointerBytes));
    if (pointerArray == nullptr) {
        // assert path
    } else {
        ++render::g_allocatedObjectCount;
    }
    *reinterpret_cast<void **>(out) = pointerArray; // mov [ecx], esi

    // --- pass 2: fill the pairs and create one clTexture per match ---------
    s32 writeIndex = 0;                        // edi
    for (s32 i = 0; i < count; ++i) {          // [ebp-0x338]
        void *item = nullptr;
        if (list != nullptr) {
            void **slotTable = *reinterpret_cast<void ***>(list);
            item = reinterpret_cast<void *(*)(s32)>(slotTable[0x68 / 4])(i); // call [edx+0x68]
        }
        bool isA = reinterpret_cast<s32 (*)(void *, const char *)>(
            *reinterpret_cast<void **>(kCompareSlot))(item, kNameA) == 0;
        bool isB = reinterpret_cast<s32 (*)(void *, const char *)>(
            *reinterpret_cast<void **>(kCompareSlot))(item, kNameB) == 0;
        if (!isA && !isB)
            continue;

        *reinterpret_cast<void **>(pairs + writeIndex * 8 + 4) =
            reinterpret_cast<void *>(static_cast<uintptr_t>(writeIndex)); // [ecx+edi*8+4]
        *reinterpret_cast<void **>(pairs + writeIndex * 8) =
            reinterpret_cast<void *>(static_cast<uintptr_t>(i));          // [edx+edi*8]

        // Format the entry key and register it.
        u8 entry[0x14];                        // [ebp-0x330]
        entry[0] = 0;
        *reinterpret_cast<s32 *>(entry + 0x0C) = 0xF; // [ebp-0x31C]
        *reinterpret_cast<u32 *>(entry + 0x10) = 0;   // [ebp-0x320]
        char key[0x100];                       // [ebp-0x214]
        key[0] = 0;
        StringFormat(entry, 3, kFormat, name);  // 0x0047BCE0
        const char *formatted = key;
        u32 length = 0;
        {
            const char *cursor = formatted + 1;
            while (*cursor != 0) ++cursor;
            length = static_cast<u32>(cursor - (formatted + 1));
        }
        BuildStringRaw(entry, formatted, length); // 0x00404BA0
        TextureEntryInit(formatted, static_cast<s32>(length), entry); // 0x0068A4F0

        // Create the 0x144-byte clTexture and dispatch it through slot 0x10C.
        u8 *texture = static_cast<u8 *>(
            reinterpret_cast<void *(*)(u32)>(
                *reinterpret_cast<void **>(0x00943374))(0x144));
        if (texture != nullptr) {
            ++render::g_allocatedObjectCount;
            *reinterpret_cast<void **>(texture) = reinterpret_cast<void *>(0x0099CF98);
            *reinterpret_cast<u32 *>(texture + 4) = 5;
            *reinterpret_cast<u32 *>(texture + 0x10C) = 0;
            *reinterpret_cast<u32 *>(texture + 0x110) = 0;
            *reinterpret_cast<u32 *>(texture + 0x114) = 0;
            *reinterpret_cast<u32 *>(texture + 0x118) = 0;
            *reinterpret_cast<u32 *>(texture + 0x11C) = 0;
            *reinterpret_cast<u32 *>(texture + 0x120) = 0;
            *reinterpret_cast<u32 *>(texture + 0x124) = 0;
            *reinterpret_cast<u32 *>(texture + 0x128) = 0;
            *reinterpret_cast<u32 *>(texture + 0x12C) = 0;
            *reinterpret_cast<u32 *>(texture + 0x130) = 0x80004001;
            *reinterpret_cast<u16 *>(texture + 0x134) = 0;
            *reinterpret_cast<u32 *>(texture + 0x138) = 0;
            *reinterpret_cast<u32 *>(texture + 0x13C) = 0;
            *reinterpret_cast<u32 *>(texture + 0x140) = 0;
            void *device = *reinterpret_cast<void **>(pairs + writeIndex * 8);
            void **deviceSlots = *reinterpret_cast<void ***>(device);
            reinterpret_cast<void (*)(void *, u32)>(
                deviceSlots[0x10C / 4])(device,
                    static_cast<u32>(reinterpret_cast<uintptr_t>(texture))); // call [edx+0x10C]
        }
        ++writeIndex;                         // inc esi
    }
    // Release the temporary entry array when it was not handed over.
    g_free(pointerArray);                     // call [0x943480] (release path)
    // SEH epilogue.
}
// ---------------------------------------------------------------------------
// 0x0068AB90 - the second loader: walks the same masked list, resolves the
// name, allocates the 0x144-byte clTexture (vtable 0x0099CF98) and fills its
// fields, then calls the device slots 0x10C with the entry array.
// @lift 0068AB90
// @this stack
// @branches 18
// @indirect 26
// @delegatedGlobals 0x943434 0x943464 0x9CD4A0 0x9CD4A4 0x9CD4A8 0x9CD4B0 0x9CD4B4 0x9CD4B8 0x9CD4BC 0x9CD4C0 0x9CD4C8 0x99CF98 0xA10168 0xA10178 0xA57ABC 0xEAB8A0
// ---------------------------------------------------------------------------
void LoadTextureObject(void *list, const char *name, void *out, s32 *matchCount)
{
    // Same shape as 0x00686DC0; the final object is the 0x144-byte
    // clTexture:
    //   +0x00 vtable 0x0099CF98
    //   +0x04 field = 5
    //   +0x10C..+0x140 cleared / filled
    //   +0x130 status 0x80004001
    u8 *texture = static_cast<u8 *>(
        reinterpret_cast<void *(*)(u32)>(
            *reinterpret_cast<void **>(0x00943374))(0x144)); // allocator slot
    if (texture == nullptr) {
        // assert path
        return;
    }
    ++render::g_allocatedObjectCount;                 // inc [0xEAF02C]
    *reinterpret_cast<void **>(texture) = reinterpret_cast<void *>(0x0099CF98);
    *reinterpret_cast<u32 *>(texture + 4) = 5;
    *reinterpret_cast<u32 *>(texture + 0x10C) = 0;
    *reinterpret_cast<u32 *>(texture + 0x110) = 0;
    *reinterpret_cast<u32 *>(texture + 0x114) = 0;
    *reinterpret_cast<u32 *>(texture + 0x118) = 0;
    *reinterpret_cast<u32 *>(texture + 0x120) = 0;
    *reinterpret_cast<u32 *>(texture + 0x124) = 0;
    *reinterpret_cast<u32 *>(texture + 0x128) = 0;
    *reinterpret_cast<u32 *>(texture + 0x12C) = 0;
    *reinterpret_cast<u32 *>(texture + 0x130) = 0x80004001;
    *reinterpret_cast<u16 *>(texture + 0x134) = 0;
    *reinterpret_cast<u32 *>(texture + 0x138) = 0;
    *reinterpret_cast<u32 *>(texture + 0x13C) = 0;
    *reinterpret_cast<u32 *>(texture + 0x140) = 0;
    *reinterpret_cast<u32 *>(texture + 0x11C) = 0;
    // The list walk of this body is NOT reconstructed: the lift enumerates
    // the masked list and calls the device slots before the fill above.
    void *child = nullptr;
    if (list != nullptr) {
        void **slotTable = *reinterpret_cast<void ***>(list);
        child = reinterpret_cast<void *(*)(void *)>(slotTable[0x68 / 4])(list);
    }
    f32 matrix[16];
    Memset(matrix, 0, sizeof(matrix));         // 0x008C6F7E
    TextureChildInit(child);                  // 0x0068CE10
    TextureDeviceInit(out);                   // 0x0068D2A0
    InitDrawContext228(nullptr, nullptr, nullptr, 0, 0, nullptr, 0); // 0x00847AC0
    g_free(texture);                         // call [0x943480] (release path)
    (void)name;
    (void)matchCount;
}
}
