// ---------------------------------------------------------------------------
// CardVenderManager.cpp - see include/mkdx/card/CardVenderManager.h.
// ---------------------------------------------------------------------------
#include "mkdx/card/CardVenderManager.h"
// 0x00771EC0 - lazy singleton accessor; the first call constructs the
// 0x124-byte object.
// @lift 00771EC0
// @this eax   (the freshly allocated object; the function has no this)
// @class CardVenderManager
// @branches 2
// @indirect 0
// @extra 0x00 (the vtable store is `[eax] = ...`, with no explicit +0 offset)
CardVenderManager *CardVenderManager::GetInstance()
{
    if (g_cardVenderManager == nullptr) {
        CardVenderManager *obj = static_cast<CardVenderManager *>(guest_new(0x124));
        if (obj != nullptr) {
            obj->flag_108 = 0;
            obj->flag_110 = 0;
            obj->word_115 = 0;
            obj->vtable = 0x009B5AC4;
            obj->vendor_type = 6;
            obj->dword_117 = 0;
            obj->word_11B = 0;
            obj->dword_120 = 0;
        }
        g_cardVenderManager = obj;
    }
    return g_cardVenderManager;
}
// 0x00604C20 - MSVC scalar deleting destructor (single vtable slot).
// @lift 00604C20
// @this esi   (esi = ecx at entry)
// @class CardVenderManager
// @branches 1
// @indirect 1
// @extra 0x00 (the vtable store is `[esi] = ...`)
void *CardVenderManager::Release(bool deleteThis)
{
    vtable = 0x009B5AC4;
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
