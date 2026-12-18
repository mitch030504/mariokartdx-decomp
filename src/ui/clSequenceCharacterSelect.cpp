// ---------------------------------------------------------------------------
// clSequenceCharacterSelect.cpp - from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceCharacterSelect.h"
namespace mkdx {
namespace {
struct VirtualObject {
    virtual void Release(int mode);
};
// Minimal std::string view used by the comparator (size at +0x10).
struct GuestString {
    union { char sso[0x10]; char *data; }; // +0x00
    uint32_t size10;   // +0x10
    uint32_t cap14;    // +0x14
};
} // namespace
// 0x00607600 - string comparator with a custom ABI (EAX = first, EDX =
// second): compares the two buffers over the shorter length with 0x00429D30
// and falls back to the length comparison.
// @lift 00607600
// @this none
// @branches 5
// @indirect 0
int CompareGuestStrings(void *a, void *b)
{
    GuestString *first = static_cast<GuestString *>(a);    // EAX
    GuestString *second = static_cast<GuestString *>(b);   // EDX
    uint32_t firstSize = first->size10;                    // +0x10
    const char *firstData = first->cap14 >= 0x10 ? first->data : reinterpret_cast<char *>(first);  // +0x14
    uint32_t secondSize = second->size10;                  // +0x10
    uint32_t length = secondSize < firstSize ? secondSize : firstSize;
    const char *secondData = second->cap14 >= 0x10 ? second->data : reinterpret_cast<char *>(second);  // +0x14

    int result = fn_00429D30(firstData, secondData, length);  // 0x00429D30
    if (result != 0)
        return result == 0 ? 1 : 0;
    if (secondSize < firstSize)
        return 0;
    return secondSize != firstSize ? 1 : 0;
}
// 0x0075EE70 - deleting destructor wrapper: runs the destructor and, when
// bit 0 of the argument is set, decrements [0x00EAF02C] and frees.
// @lift 0075EE70
// @this esi
// @class clSequenceCharacterSelect
// @branches 1
// @indirect 1
void clSequenceCharacterSelect::Release(bool deleting)
{
    this->~clSequenceCharacterSelect();  // 0x0075EEA0
    if (deleting) {
        --g_liveBlockCount;         // 0x00EAF02C
        FreeMemory(this);           // [0x00943480]
    }
}
// 0x0075EEA0 - destructor body (this in ECX, kept in ESI): vtable 0x009F4E50,
// releases +0x30, then the menu-net base slots +0x2C and +0x28, ending on the
// base vtable 0x009F4D2C.
// @lift 0075EEA0
// @this esi
// @class clSequenceCharacterSelect
// @branches 3
// @indirect 2
clSequenceCharacterSelect::~clSequenceCharacterSelect()
{
    SehChain seh(0x00A57ABC);        // SEH cookie, handler 0x008F4DE8

    // vtable = 0x009F4E50 (implicit)
    if (field30 != nullptr) {        // +0x30
        static_cast<VirtualObject *>(field30)->Release(1);
        field30 = nullptr;
    }
    // vtable = 0x009F5948 (menu-net base, implicit)
    if (subObject2C != nullptr) {    // +0x2C
        ReleaseSequenceNetSlots(subObject2C);  // 0x00765BA0
        subObject2C = nullptr;
    }
    if (field28 != nullptr) {        // +0x28
        --g_liveBlockCount;         // 0x00EAF02C
        g_sequenceNetState = nullptr;  // 0x00EAEE74
        FreeMemory(field28);        // [0x00943480]
        field28 = nullptr;
    }
    // vtable = 0x009F4D2C (base, implicit)
}
}
