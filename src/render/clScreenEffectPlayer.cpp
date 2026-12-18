// ---------------------------------------------------------------------------
// clScreenEffectPlayer.cpp - name, deleting dtor and destructor body.
// ---------------------------------------------------------------------------
#include "mkdx/render/clScreenEffectPlayer.h"
namespace xelib {
using mkdx::g_liveBlockCount;
using mkdx::g_free;
ScreenTaskManager *g_taskManager;             // 0x00EC3740
const char kScreenEffectDefaultName[] = "";    // 0x009D8960 (bytes not decoded)
void AssignTaskName(void *string, const char *text); // 0x00833670
void ReleaseInnerObject(void *object);        // 0x005E3E60
// 0x00690D00 - lazily assign the default name and return its characters.
// @lift 00690D00
// @this edi   (edi = ecx at entry)
// @class clScreenEffectPlayer
// @branches 2
// @indirect 0
// @delegated 0x2C,0x30 (string internals)
// @extra 0x1C (string buffer addressed through lea)
const char *clScreenEffectPlayer::Name()
{
    if (nameSize == 0)                    // +0x2C
        AssignTaskName(nameBuffer, kScreenEffectDefaultName); // 0x00833670
    return nameCapacity >= 0x10            // +0x30
        ? *reinterpret_cast<char **>(nameBuffer) : nameBuffer;
}
// 0x00690E60 - MSVC scalar deleting destructor (slot 0).
// @lift 00690E60
// @this esi   (esi = ecx at entry)
// @class clScreenEffectPlayer
// @branches 1
// @indirect 1
void *clScreenEffectPlayer::Release(bool deleteThis)
{
    this->~clScreenEffectPlayer();        // 0x00690E90
    if (deleteThis & 1) {
        g_liveBlockCount -= 1;
        g_free(this);                     // [0x00943480]
    }
    return this;
}
// 0x00690E90 - destructor body: release +0x7C, the nested block at +0x78,
// +0x80, clear +0x88, free the name string, unlink the task node.
// @lift 00690E90
// @this edi   (edi = ecx at entry)
// @class clScreenEffectPlayer
// @branches 9
// @indirect 4
// @delegatedGlobals 0x943480,0xEC3740
// @extra 0x0 (the vtable store is [edi] without a displacement)
clScreenEffectPlayer::~clScreenEffectPlayer()
{
    if (array7C != nullptr) {              // +0x7C
        --g_liveBlockCount;
        g_free(array7C);
        array7C = nullptr;
    }
    if (object78 != nullptr) {             // +0x78
        void *inner = *reinterpret_cast<void **>(object78);
        if (inner != nullptr) {
            ReleaseInnerObject(inner);    // 0x005E3E60
            *reinterpret_cast<void **>(object78) = nullptr;
        }
        --g_liveBlockCount;
        g_free(object78);
        object78 = nullptr;
    }
    if (mask80 != nullptr) {               // +0x80
        --g_liveBlockCount;
        g_free(mask80);
        mask80 = nullptr;
    }
    field88 = 0;                          // +0x88
    if (nameCapacity >= 0x10) {            // +0x30
        --g_liveBlockCount;
        g_free(*reinterpret_cast<char **>(nameBuffer)); // +0x1C
    }
    nameCapacity = 0xF;                   // +0x30
    nameSize = 0;                         // +0x2C
    nameBuffer[0] = 0;                    // +0x1C

    ScreenTaskManagerEntry &entry = g_taskManager->listsA[taskType]; // +0x04
    if (entry.head == this)
        entry.head = taskNext;            // +0x10
    if (entry.tail == this)
        entry.tail = taskPrev;            // +0x0C
    if (taskPrev != nullptr)
        static_cast<clScreenEffectPlayer *>(taskPrev)->taskNext = taskNext;
    if (taskNext != nullptr)
        static_cast<clScreenEffectPlayer *>(taskNext)->taskPrev = taskPrev;
}
}
