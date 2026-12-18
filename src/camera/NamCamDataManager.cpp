// ---------------------------------------------------------------------------
// NamCamDataManager.cpp - constructor, destructor and reset.
// ---------------------------------------------------------------------------
#include "mkdx/camera/NamCamDataManager.h"
namespace mkdx {
// 0x00804290 - constructor. Builds the four texture/entry arrays, allocates
// the two backing buffers and resets the object.
// Original ABI: this on the stack (`ret 4`), loaded into ESI.
// @lift 00804290
// @this esi
// @class NamCamDataManager
// @branches 0
// @indirect 0
// @extra 0x08,0x58,0x568,0x6B0,0x700,0xC10 (sub-objects reached with lea)
NamCamDataManager::NamCamDataManager()
{
    data_buffer = nullptr;                 // +0x04
    ConstructArray(entries_a, 0x14, 4, EntryCtor);
    ConstructArray(textures_a, 0x144, 4, clTextureCtor);
    clTextureCtor(&texture_a);
    ConstructArray(entries_b, 0x14, 4, EntryCtor);
    ConstructArray(textures_b, 0x144, 4, clTextureCtor);
    clTextureCtor(&texture_b);

    active_index = -1;                     // +0xD54
    counter_c = 0;                         // +0xDB8
    flag_d = 0;                            // +0xDBC

    data_buffer = OperatorNew(0x36EB0);     // +0x04
    texture_buffer = OperatorNew(0x4150);   // +0x6AC
    Reset();                               // 0x00804500
}
// 0x008043E0 - destructor body: reset, free the two buffers, and tear down
// the textures and entry arrays in reverse construction order.
// @lift 008043E0
// @this esi
// @class NamCamDataManager
// @branches 2
// @indirect 2   (two frees through [0x943480])
// @extra 0x08,0x58,0x568,0x6B0,0x700,0xC10 (sub-objects reached with lea)
NamCamDataManager::~NamCamDataManager()
{
    Reset();                               // 0x00804500
    if (data_buffer != nullptr) {          // +0x04
        --g_liveBlockCount;
        g_free(data_buffer);
        data_buffer = nullptr;
    }
    if (texture_buffer != nullptr) {       // +0x6AC
        --g_liveBlockCount;
        g_free(texture_buffer);
        texture_buffer = nullptr;
    }
    clTextureDtor(&texture_b);
    DestroyArray(textures_b, 0x144, 4, clTextureDtor);
    DestroyArray(entries_b, 0x14, 4, EntryDtor);
    clTextureDtor(&texture_a);
    DestroyArray(textures_a, 0x144, 4, clTextureDtor);
    DestroyArray(entries_a, 0x14, 4, EntryDtor);
}
// 0x00804500 - reset: release every texture, clear the entry arrays, wipe the
// buffers and the state block, and clear the counters.
// Original ABI: this on the stack, loaded into EBX.
// @lift 00804500
// @this ebx
// @class NamCamDataManager
// @branches 1
// @indirect 4   (texture slot 1 called per array element and for the two singles)
// @extra 0xD58,0x08,0x58,0x6B0,0x700 (state block and the four arrays are reached with lea/arithmetic)
void NamCamDataManager::Reset()
{
    int count = 4;
    clTexture *texB = textures_b;          // this + 0x700
    NamcamEntry14 *entryB = entries_b;     // this + 0x6B0
    clTexture *texA = textures_a;          // this + 0x58
    NamcamEntry14 *entryA = entries_a;     // this + 0x08
    do {
        texA->Release();                   // slot 1
        entryA->field00 = 0;
        texB->Release();                   // slot 1
        entryB->field00 = 0;
        ++texA;
        ++texB;
        ++entryA;
        ++entryB;
    } while (--count != 0);

    texture_a.Release();                   // +0x568, slot 1
    texture_b.Release();                   // +0xC10, slot 1
    active_index = -1;                     // +0xD54
    Memset(buffer_0xd58, 0, 0x50);          // +0xD58
    Memset(data_buffer, 0, 0x36EB0);        // +0x04
    Memset(texture_buffer, 0, 0x4150);      // +0x6AC
    counter_a = 0;                         // +0xDA8
    counter_b = 0;                         // +0xDAC
    counter_c = 0;                         // +0xDB8
    flag_d = 0;                            // +0xDBC
}
}
