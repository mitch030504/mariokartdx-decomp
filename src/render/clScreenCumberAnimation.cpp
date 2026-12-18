// ---------------------------------------------------------------------------
// clScreenCumberAnimation.cpp - name helper, dtor, table release and update.
// ---------------------------------------------------------------------------
#include "mkdx/render/clScreenCumberAnimation.h"
namespace xelib {
using mkdx::g_liveBlockCount;
using mkdx::g_free;
const char kScreenCumberDefaultName[] = "";   // 0x009EE890 (bytes not decoded)
TaskManager *g_taskManager;                   // 0x00EC3740
void FreeRegistryNode(void *node);             // 0x005E5CB0
void ReleaseSubObject(void *object);           // 0x00402CD0
void DestroyStringBuffer(void *buffer);        // 0x00402DE0
void SetSpriteParameter(void *owner, float value); // 0x00884F90
void AssignTaskName(void *string, const char *text); // 0x00833670
// 0x00721520 - lazily assign the default task name and return its characters.
// @lift 00721520
// @this edi   (edi = ecx at entry)
// @class clScreenCumberAnimation
// @branches 2
// @indirect 0
// @delegated 0x2C,0x30 (string internals)
// @extra 0x1C (the string buffer is addressed through lea)
const char *clScreenCumberAnimation::Name()
{
    if (nameSize == 0)                    // +0x2C
        AssignTaskName(nameBuffer, kScreenCumberDefaultName); // 0x00833670
    return nameCapacity >= 0x10            // +0x30
        ? *reinterpret_cast<char **>(nameBuffer) : nameBuffer;
}
// 0x00721640 - MSVC scalar deleting destructor (slot 0).
// @lift 00721640
// @this esi   (esi = ecx at entry)
// @class clScreenCumberAnimation
// @branches 1
// @indirect 1
void *clScreenCumberAnimation::Release(bool deleteThis)
{
    this->~clScreenCumberAnimation();     // 0x00721670
    if (deleteThis & 1) {
        g_liveBlockCount -= 1;
        g_free(this);                     // [0x00943480]
    }
    return this;
}
// 0x00721670 - destructor body: release +0x38/+0x3C/+0x40, free the name
// string, unlink from the task manager.
// @lift 00721670
// @this edi   (edi = ecx at entry)
// @class clScreenCumberAnimation
// @branches 8
// @indirect 3
// @delegatedGlobals 0x943480,0xEC3740,0xA57ABC
// @extra 0x0 (the vtable store is [edi] without a displacement)
clScreenCumberAnimation::~clScreenCumberAnimation()
{
    if (node38 != nullptr) {               // +0x38
        FreeRegistryNode(node38);         // 0x005E5CB0
        node38 = nullptr;
    }
    if (node3C != nullptr) {               // +0x3C
        ReleaseSubObject(node3C);         // 0x00402CD0
        --g_liveBlockCount;
        g_free(node3C);
        node3C = nullptr;
    }
    if (node40 != nullptr) {               // +0x40
        --g_liveBlockCount;
        g_free(node40);
        node40 = nullptr;
    }
    count48 = 0;                          // +0x48
    if (nameCapacity >= 0x10) {            // +0x30
        --g_liveBlockCount;
        g_free(*reinterpret_cast<char **>(nameBuffer)); // +0x1C
    }
    nameCapacity = 0xF;                   // +0x30
    nameSize = 0;                         // +0x2C
    nameBuffer[0] = 0;                    // +0x1C

    // Inlined clTaskBase destructor: unlink the node.
    TaskManagerEntry &entry = g_taskManager->listsA[taskType]; // +0x04
    if (entry.head == this)
        entry.head = taskNext;            // +0x10
    if (entry.tail == this)
        entry.tail = taskPrev;            // +0x0C
    if (taskPrev != nullptr)
        static_cast<clScreenCumberAnimation *>(taskPrev)->taskNext = taskNext;
    if (taskNext != nullptr)
        static_cast<clScreenCumberAnimation *>(taskNext)->taskPrev = taskPrev;
}
// 0x00721890 - active predicate: every entry of the first table must report
// state 2 or 4 through the +0x3C object's slot 8, and no entry of the +0x40
// array may be non-null. Returns a bool in AL.
// @lift 00721890
// @this edi
// @class clScreenCumberAnimation
// @branches 6
// @indirect 1
// @extra 0x0 (the object's vtable is loaded as [object+0x58]'s first dword)
bool clScreenCumberAnimation::IsActive()
{
    // Table 0xA9BB00..0xA9BB80, 8 entries of 0x10 bytes.
    for (u8 *table = reinterpret_cast<u8 *>(0x00A9BB00);
         table < reinterpret_cast<u8 *>(0x00A9BB80); table += 0x10) {
        void *object = node3C;             // +0x3C
        void **vtable = *reinterpret_cast<void ***>(
            static_cast<u8 *>(object) + 0x58);
        u8 state = reinterpret_cast<u8 (*)(void *, void *)>(vtable[8])(
            static_cast<u8 *>(object) + 0x58, *reinterpret_cast<void **>(table));
        if (state != 2 && state != 4)
            return true;
    }
    if (count48 != 0) {                    // +0x48
        u32 *element = static_cast<u32 *>(node40); // +0x40
        for (u32 i = 0; i < count48; ++i, ++element) {
            if (*element != 0)
                return false;
        }
    }
    return true;
}
// 0x007218F0 - release the two objects of every entry of the second table
// through slot 5 of the +0x3C object's +0x58 interface.
// @lift 007218F0
// @this edi
// @class clScreenCumberAnimation
// @branches 1
// @indirect 2
// @extra 0x0 (the object's vtable is loaded through the +0x58 interface)
void clScreenCumberAnimation::ReleaseTableSlots()
{
    for (u8 *table = reinterpret_cast<u8 *>(0x00A9BAF8);
         table < reinterpret_cast<u8 *>(0x00A9BB78); table += 0x10) {
        void *object = node3C;             // +0x3C
        void **vtable = *reinterpret_cast<void ***>(
            static_cast<u8 *>(object) + 0x58);
        void *first = *reinterpret_cast<void **>(table);
        reinterpret_cast<void (*)(void *, void *, int)>(vtable[5])(
            static_cast<u8 *>(object) + 0x58, first, 0);
        void *second = *reinterpret_cast<void **>(table + 8);
        reinterpret_cast<void (*)(void *, void *, int)>(vtable[5])(
            static_cast<u8 *>(object) + 0x58, second, 0);
    }
}
// 0x00721930 - per-frame update of the animation.
// @lift 00721930
// @this edi   (edi = ecx at entry)
// @class clScreenCumberAnimation
// @branches 7
// @indirect 1
// @delegated 0x74,0x75,0x08,0x58 (fields of the object reached through +0x3C)
// @extra 0x0 (the vtable pointer of that object)
void clScreenCumberAnimation::Update(float deltaTime)
{
    if (node38 != nullptr &&                 // +0x38
        *reinterpret_cast<u8 *>(static_cast<u8 *>(node3C) + 0x74) != 0 &&
        !IsActive()) {                       // 0x00721890
        if (node38 != nullptr) {
            FreeRegistryNode(node38);        // 0x005E5CB0
            node38 = nullptr;
        }
        ReleaseTableSlots();                 // 0x007218F0
    }

    u8 *object = static_cast<u8 *>(node3C);   // +0x3C
    u8 *state = *reinterpret_cast<u8 **>(object + 8);
    object[0x75] = 1;
    if (state != nullptr) {
        if (object[0x74] == 0)
            DestroyStringBuffer(object);     // 0x00402DE0
        void *linked = *reinterpret_cast<void **>(object + 8);
        if (linked != nullptr) {
            SetSpriteParameter(linked, deltaTime); // 0x00884F90
            void **vtable = *reinterpret_cast<void ***>(object + 0x58);
            reinterpret_cast<void (*)(void *)>(vtable[2])(object + 0x58);
        }
    }
}
}
