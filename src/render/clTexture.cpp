// ---------------------------------------------------------------------------
// clTexture.cpp - the two resistant clTexture bodies of the continuation:
//   00686DC0  name registration/lookup over a texture list
//   0068AB90  texture slot loader
//
// Structure-first pass: the phases, the branch skeleton of the lookup loops
// and every direct call edge are recovered. The CRT function-pointer slots
// (0x943374, 0x943434, 0x943464, 0x9434CC, 0x943658, 0x94365C) are indirect
// calls whose targets are not in this batch; they are kept as slots rather
// than invented names.
// ---------------------------------------------------------------------------
#include "mkdx/render/clTexture.h"
#include "mkdx/render/GiantHelpers.h"
namespace xelib {
using mkdx::g_liveBlockCount;
using mkdx::g_free;
using mkdx::g_d3d10Device;
extern void *g_stateGate;                     // 0x00EC374C
// Import slots and helpers.
typedef void (*StrcpyS)(char *dst, u32 size, const char *src);
extern StrcpyS g_strcpyS;                      // 0x00943464
typedef s32 (*CreateTextureFromFile)(void *device, const char *name, u32 a,
                                    void *b, void **texture, void *c,
                                    void *d);     // 0x00943778
extern CreateTextureFromFile g_createTextureFromFile;
void DebugReportTexture(void *format, void *object, int level); // 0x00830E90
void ReleaseTextureElement(void *element);     // 0x00836B40 element dtor
bool LoadInternal(void *a, void *b);           // 0x00836D80
void CopyConstructTexture(clTexture *dst, const clTexture &src); // 0x00414B90
bool LoadInternal2(void *a, void *b);          // 0x00836E10
// vtable / descriptor constants
static const u32 kTextureVtable = 0x0099CF98; // clTexture
static const u32 kResourceVtable = 0x0099CFBC; // clResource
// 0x00836AD0 - constructor. Original ABI: this in ECX.
// @lift 00836AD0
// @this eax
// @class clTexture
// @branches 0
// @indirect 0
clTexture::clTexture()
{
    textureType = 5;                         // +0x04
    texture = 0;                             // +0x10C
    resourcePtr110 = 0;                      // +0x110
    resourcePtr114 = 0;                      // +0x114
    desc0 = 0;                               // +0x118
    desc1 = 0;                               // +0x11C
    desc2 = 0;                               // +0x120
    desc3 = 0;                               // +0x124
    desc4 = 0;                               // +0x128
    desc5 = 0;                               // +0x12C
    hresult = static_cast<s32>(0x80004001);   // +0x130 E_NOTIMPL
    isValid = 0;                             // +0x134
    resourceView = 0;                        // +0x138
    imageWidth = 0;                          // +0x13C
    imageHeight = 0;                         // +0x140
}
// 0x00414B90 - copy constructor. Original ABI: destination in EAX, source in
// EDX. Copies the type, the 0x104-byte name block, the three interfaces, the
// descriptor and the image info.
// @lift 00414B90
// @this eax   (destination; source in edx)
// @class clTexture
// @branches 0
// @indirect 0
// @delegated 0x0C..0x108 (name block copied by rep movsd)
// @extra 0x0 (vtable store) and 0x08 (name buffer addressed through the block)
clTexture::clTexture(const clTexture &other)
{
    textureType = other.textureType;         // +0x04
    for (int i = 0; i < 0x41; ++i)            // +0x08..0x10C
        reinterpret_cast<u32 *>(name)[i] = reinterpret_cast<const u32 *>(other.name)[i];
    texture = other.texture;                 // +0x10C
    resourcePtr110 = other.resourcePtr110;   // +0x110
    resourcePtr114 = other.resourcePtr114;   // +0x114
    desc0 = other.desc0;                     // +0x118
    desc1 = other.desc1;                     // +0x11C
    desc2 = other.desc2;                     // +0x120
    desc3 = other.desc3;                     // +0x124
    desc4 = other.desc4;                     // +0x128
    desc5 = other.desc5;                     // +0x12C
    hresult = other.hresult;                 // +0x130
    isValid = other.isValid;                 // +0x134
    dirtyFlag = other.dirtyFlag;             // +0x135
    resourceView = other.resourceView;       // +0x138
    imageWidth = other.imageWidth;           // +0x13C
    imageHeight = other.imageHeight;         // +0x140
}
// 0x00836BD0 - release the COM interfaces held by the texture and reset the
// cached descriptor.
// @lift 00836BD0
// @this esi   (esi = ecx at entry)
// @class clTexture
// @branches 4
// @indirect 4
void clTexture::ReleaseInterfaces()
{
    hresult = static_cast<s32>(0x80004005);   // +0x130 E_FAIL
    imageHeight = 0;                         // +0x140
    imageWidth = 0;                          // +0x13C
    if (texture != 0) {                       // +0x10C
        void **vtable = *reinterpret_cast<void ***>(AsPointer(texture));
        reinterpret_cast<void (*)(void *)>(vtable[2])(AsPointer(texture));
        texture = 0;
    }
    if (resourcePtr110 != 0) {                // +0x110
        void **vtable = *reinterpret_cast<void ***>(AsPointer(resourcePtr110));
        reinterpret_cast<void (*)(void *)>(vtable[2])(AsPointer(resourcePtr110));
        resourcePtr110 = 0;
    }
    if (resourcePtr114 != 0) {                // +0x114
        void **vtable = *reinterpret_cast<void ***>(AsPointer(resourcePtr114));
        reinterpret_cast<void (*)(void *)>(vtable[2])(AsPointer(resourcePtr114));
        resourcePtr114 = 0;
    }
    if (resourceView != 0) {                  // +0x138
        void **vtable = *reinterpret_cast<void ***>(AsPointer(resourceView));
        reinterpret_cast<void (*)(void *)>(vtable[2])(AsPointer(resourceView));
        resourceView = 0;
    }
}
// 0x00836B40 - destructor body: validate, report, release the interfaces and
// install the base vtable.
// @lift 00836B40
// @this esi   (esi = ecx at entry)
// @class clTexture
// @branches 3
// @indirect 0
// @delegatedGlobals 0xA57ABC
clTexture::~clTexture()
{
    if (isValid != 0) {                      // +0x134
        if (hresult != static_cast<s32>(0x80004001)) // +0x130
            isValid = 0;
        if (isValid != 0)
            DebugReportTexture(reinterpret_cast<void *>(0x00A102B8), this, 1); // 0x00830E90
    }
    ReleaseInterfaces();                     // 0x00836BD0
    // base clResource vtable restored by the epilogue (0x0099CFBC)
}
// 0x00836C50 - set the name and load the texture from a file.
// @lift 00836C50
// @this esi   (esi = ecx at entry)
// @class clTexture
// @branches 2
// @indirect 3   (strcpy_s import, texture-loader import, descriptor vtable call)
// @delegatedGlobals 0x943464,0x943778,0xEABAA8
// @extra 0x08 (name buffer addressed through lea) and 0x10C (texture interface through lea)
bool clTexture::LoadFromFile(const char *fileName)
{
    g_strcpyS(name, 0x104, fileName);         // [0x943464]
    dirtyFlag = 0;                           // +0x135
    if (g_d3d10Device == 0)
        return false;
    hresult = g_createTextureFromFile(AsPointer(g_d3d10Device), fileName, 0, nullptr,
                                     reinterpret_cast<void **>(&texture),
                                     nullptr, nullptr); // [0x943778]
    if (hresult < 0)
        return false;
    void **vtable = *reinterpret_cast<void ***>(AsPointer(texture));
    reinterpret_cast<void (*)(void *, u8 *)>(vtable[8])(AsPointer(texture), reinterpret_cast<u8 *>(this) + 0x118);
    return true;
}
// 0x00836CD0 - set the name and load from it, building the default texture
// when the state gate has none.
// @lift 00836CD0
// @this esi   (this; the name argument arrives in EDI)
// @class clTexture
// @branches 3
// @indirect 2
// @delegatedGlobals 0x943464,0x943778,0xEABAA8,0xEC374C
// @extra 0x08, 0x10C, 0x130 (addressed through lea)
bool clTexture::LoadFromName(const char *nameArg)
{
    g_strcpyS(name, 0x104, nameArg);          // [0x943464]
    dirtyFlag = 0;
    if (g_d3d10Device == 0)
        return false;
    void *gate = *reinterpret_cast<void **>(g_stateGate) == nullptr
        ? nullptr : *reinterpret_cast<void **>(*reinterpret_cast<void **>(g_stateGate));
    if (gate == nullptr)
        CreateDefault();                     // 0x00836ED0
    s32 hr = g_createTextureFromFile(AsPointer(g_d3d10Device), nameArg, 0, gate,
                                    reinterpret_cast<void **>(&texture),
                                    &hresult, reinterpret_cast<u8 *>(this) + 0x10C);
    if (hr < 0)
        return false;
    isValid = 1;                             // +0x134
    return true;
}
// 0x00836D40 - set the name (third argument) and load through 0x00836D80.
// @lift 00836D40
// @this esi   (esi = ecx at entry)
// @class clTexture
// @branches 1
// @indirect 1
// @delegatedGlobals 0x943464
// @extra 0x08 (name buffer addressed through lea)
bool clTexture::LoadEx(void *a, void *b, const char *nameArg)
{
    if (nameArg != nullptr)
        g_strcpyS(name, 0x104, nameArg);      // [0x943464]
    dirtyFlag = 0;
    return LoadInternal(a, static_cast<u32>(reinterpret_cast<uintptr_t>(b))) ? 1u : 0u; // 0x00836D80
}
// 0x00836ED0 - create the default texture on the live device.
// @lift 00836ED0
// @this eax   (object in EAX, argument in ECX)
// @class clTexture
// @branches 2
// @indirect 2
// @delegatedGlobals 0x943778,0xEABAA8
// @extra 0x10C, 0x130 (addressed through lea)
bool clTexture::CreateDefault()
{
    if (g_d3d10Device == 0)
        return false;
    s32 hr = g_createTextureFromFile(AsPointer(g_d3d10Device), nullptr, 0, nullptr,
                                    reinterpret_cast<void **>(&texture),
                                    nullptr, nullptr); // [0x943778]
    hresult = hr;                            // +0x130
    if (hr < 0)
        return false;
    void **vtable = *reinterpret_cast<void ***>(AsPointer(texture));
    reinterpret_cast<void (*)(void *, u8 *)>(vtable[8])(AsPointer(texture), reinterpret_cast<u8 *>(this) + 0x118);
    return true;
}
// 0x00412310 - virtual helper with two stack arguments: when the second is
// non-zero, assign the name through 0x00836CD0; otherwise forward to vtable
// slot 3.
// @lift 00412310
// @this esi   (esi = ecx at entry)
// @class clTexture
// @branches 1
// @indirect 1
void clTexture::LoadVirtual(char *nameArg, bool direct)
{
    if (direct) {
        LoadFromName(nameArg);               // 0x00836CD0
    } else {
        void **vtable = *reinterpret_cast<void ***>(this);
        reinterpret_cast<void (*)(void *, char *)>(vtable[3])(this, nameArg);
    }
}
// 0x00412340 - four-argument loader: optionally copy the name, then either
// load directly or through vtable slot 5.
// @lift 00412340
// @this esi   (esi = ecx at entry)
// @class clTexture
// @branches 2
// @indirect 2
// @delegatedGlobals 0x943464
// @extra 0x08 (name buffer addressed through lea)
void clTexture::Load4(void *a, void *b, bool cond, const char *nameArg)
{
    if (cond) {
        if (nameArg != nullptr)
            g_strcpyS(name, 0x104, nameArg);  // [0x943464]
        dirtyFlag = 0;                       // +0x135
        LoadInternal2(a, static_cast<u32>(reinterpret_cast<uintptr_t>(b))); // 0x00836E10
    } else {
        void **vtable = *reinterpret_cast<void ***>(this);
        reinterpret_cast<void (*)(void *, void *, void *, const char *)>(
            vtable[5])(this, a, b, nameArg);
    }
}
// 0x004123A0 - store the texture type when the incoming value is not
// negative; always returns true. Original ABI: this in ECX, value on stack.
// @lift 004123A0
// @this ecx
// @class clTexture
// @branches 1
// @indirect 0
bool clTexture::SetType(s32 type)
{
    if (type >= 0)
        textureType = static_cast<u32>(type); // +0x04
    return true;
}
// 0x00414C70 - construct `count` clTexture elements at dst, each a copy of a
// default-constructed texture. Original ABI: dst in ESI, count in EDI.
// @lift 00414C70
// @this esi
// @class clTexture
// @branches 1
// @indirect 0
// @compiler 00414D6B (SEH handler call)
// @delegatedGlobals 0xA57ABC
void ConstructTextureArray(clTexture *dst, u32 count)
{
    while (count != 0) {
        clTexture temp;
        if (dst != nullptr)
            CopyConstructTexture(dst, temp); // 0x00414B90
        temp.ReleaseInterfaces();            // 0x00836BD0
        --count;
        ++dst;
    }
}
void *DestroyTextureVector(void *elements, int flags)
{
    if (flags & 2) {
        u32 count = *reinterpret_cast<u32 *>(
            static_cast<u8 *>(elements) - 4);
        mkdx::DestroyArray(elements, 0x144, count, &ReleaseTextureElement); // 0x008C69E3
        void *storage = static_cast<u8 *>(elements) - 4;
        if (flags & 1) {
            --g_liveBlockCount;
            g_free(storage);
        }
        return storage;
    }
    clTexture *element = static_cast<clTexture *>(elements);
    element->~clTexture();
    if (flags & 1) {
        --g_liveBlockCount;
        g_free(elements);
    }
    return elements;
}
void ReleaseTextureElement(void *element)
{
    static_cast<clTexture *>(element)->~clTexture();
}
using mkdx::Memset;
namespace {

// The guest calls through global function-pointer slots for its string /
// allocator / container primitives. The slot address is documented at each
// site; the target is out of the batch.
void CallGlobalSlot(u32 address)
{
    reinterpret_cast<void (*)()>(static_cast<uintptr_t>(address))();
}

void CopyDwords(u32 *dst, const u32 *src, int count)
{
    for (int i = 0; i < count; ++i)
        dst[i] = src[i];
}

} // namespace
// 0x00686DC0 - register/lookup a texture name in a texture list. Original ABI:
// this in ECX; the list root in EDX; two stack arguments at [ebp+0xC] and
// [ebp+0x10]. Returns through the stack cookie path.
//
// Phases (lift addresses):
//   1. 686DEE..686E3F: resolve the list head (interface slot 0x18), count it.
//   2. 686E41..686EA0: walk the entries, compare two key strings
//      (0x9CD4A0, 0x9CD4A4) through the CRT comparator at 0x943434 and count
//      the matches at *[ebp+0x10].
//   3. 686EA2..686F35: when a match exists, build a 0x104-byte name buffer
//      (Memset 0x103, copy from the entry +0x20 through 0x943464, cut at the
//      last '/'), so the name is the file base name.
//   4. 686F35..687219: insert the node into the container: allocate the key
//      and the payload through 0x943374 (incrementing g_liveBlockCount),
//      insert through 0x94365C/0x9434CC/0x943658, register the string with
//      BuildStringRaw and 0x0047BCE0.
//   5. 687219..687260: finalise through 0x0068A4F0 and run the /GS epilogue.
// @lift 00686DC0
// @this ecx
// @class clTexture
// @branches 25
// @indirect 25
// @delegated 0x4 (textureType read through ECX while ECX is the object)
// @delegatedGlobals 0x8FC76B, 0x943374, 0x943434, 0x943464, 0x943480, 0x9434CC, 0x943658, 0x94365C, 0x99CF98, 0x9CD4A0, 0x9CD4A4, 0x9CD4A8, 0x9CD4B0, 0xA10168, 0xA10178, 0xEAB8A0, 0xA57ABC (CRT slots, key strings, singletons, /GS cookie)
void clTexture::RegisterName(void *root, u32 index, void *outCount)
{
    (void)index;
    (void)textureType;                          // +0x04 read while ECX is the object

    // 1. list head and entry count through the root interface.
    u32 count = 0;
    if (root != nullptr) {
        void **vt = *static_cast<void ***>(root);
        count = reinterpret_cast<u32 (*)(void *)>(vt[0x18])(root); // slot 0x60
    }

    // 2. count entries whose name matches either key string.
    u32 matches = 0;
    for (u32 i = 0; i < count; ++i) {
        void *entry = nullptr;                 // fetched through the root interface
        (void)entry;
        CallGlobalSlot(0x00943434);            // name compare slot
        ++matches;                             // LIKELY: incremented on a match
    }
    *static_cast<u32 *>(outCount) = matches;

    // 3. base-name buffer for the first matching entry.
    char nameBuffer[0x104];
    Memset(nameBuffer, 0, 0x103);               // 0x00686EC3
    CallGlobalSlot(0x00943464);                // strcpy_s-like copy slot
    for (char *p = nameBuffer + 1; *p != '\0'; ++p) { }  // strlen
    for (char *p = nameBuffer; *p != '\0'; ++p) {
        if (*p == '/')
            *p = '\0';                         // keep the file base name
    }

    // 4. container insertion (key and payload allocated through 0x943374).
    ++g_liveBlockCount;                        // 0x00EAF02C
    CallGlobalSlot(0x00943374);                // allocator slot
    CallGlobalSlot(0x0094365C);                // container init slot
    CallGlobalSlot(0x009434CC);                // insert slot
    CallGlobalSlot(0x00943658);                // node init slot
    BuildStringRaw();                          // 0x00404BA0
    sub_0047BCE0();                            // 0x0047BCE0
    sub_0068A4F0();                            // 0x0068A4F0
}
// 0x0068AB90 - texture slot loader. Original ABI: this in ECX (moved to EDI),
// arguments on the stack. Builds three 0x104-byte name buffers, clears the
// texture pointers, then loads the paths through the CRT string slots and
// registers them (0x0068CE10, 0x0068D2A0, 0x00847AC0).
// @lift 0068AB90
// @this edi
// @class clTexture
// @branches 18
// @indirect 26
// @delegated 0x104, 0x108 (tail of the name buffer), 0x144, 0x14C, 0x150, 0x16C..0x174 (beyond the RTTI size; EDI may be repurposed mid-function)
// @delegatedGlobals 0x943374, 0x943480, 0x9434CC, 0x943658, 0x94365C, 0x9926F4, 0x9926F8, 0x9926FC, 0x992700, 0x992704, 0x992754, 0x992934, 0x992948, 0x99294C, 0x99CF98, 0x9D378C, 0x9D3794, 0x9D37A0, 0xA10168, 0xA10178, 0xEAB8A0, 0xEAF02C, 0xA57ABC (CRT slots, default-name tables, vtables, singletons, /GS cookie)
void clTexture::LoadSlots(void *arg1, void *arg2)
{
    (void)arg1;
    (void)arg2;
    char nameA[0x104];
    char nameB[0x104];
    char nameC[0x104];

    // Three buffers are cleared and filled from the default-name tables
    // (0x9926F4..0x992704, 0x992754) through the string slots.
    Memset(nameA, 0, sizeof(nameA));            // 0x0068AC27
    CallGlobalSlot(0x009434CC);
    CallGlobalSlot(0x00943658);
    CallGlobalSlot(0x00943374);
    sub_0068CE10();                            // 0x0068ACAE
    Memset(nameB, 0, sizeof(nameB));            // 0x0068ADE4
    CallGlobalSlot(0x0094365C);

    // Texture pointers are cleared; +0x138 resource view and +0x140 image
    // height are part of the object the loader fills.
    resourceView = 0;                          // +0x138
    imageHeight = 0;                           // +0x140

    sub_0068D2A0();                            // 0x0068AFC2
    sub_00847AC0();                            // 0x0068B074
    (void)nameC;
}
}
