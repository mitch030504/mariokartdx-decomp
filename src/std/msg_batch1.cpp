// ---------------------------------------------------------------------------
// msg_batch1.cpp - small msg helpers of the B04-std continuation
// (MK_AGP3_FINAL.exe v1.18.16).  Two of these are mid-entries of larger
// functions: they have no prologue/epilogue and their tail calls return to
// this function's caller.
// ---------------------------------------------------------------------------
#include "msg_misc1.h"
#include "std_containers.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Format a last-error code through the error helper; the count 1 travels in
// eax, the two stack arguments are the table and the code.
// @lift 0071C880
// @branches 0
// @indirect 0
void msg_getlasterror_code(std::uint32_t code)
{
    error_helper(1, g_errorTable_9EE6E0, code);   // 0x00830E90
}
// ---------------------------------------------------------------------------
// Mid-entry switch stub: map the selector into 0x86..0x108 and tail-call the
// default handler, or the case handler with the value advanced by 0xC.
// Register convention: ecx = selector, eax = value.
// @lift 007B41F6
// @branches 0
// @indirect 0
void dispatch_7B41F6(std::uint32_t selector, std::uint32_t value)
{
    std::uint32_t index = selector - 0x86;
    if (index > 0x82) {
        tail_7B42C8(index);                  // 0x007B42C8
        return;
    }
    tail_7B42CB(value + 0xC, index);         // 0x007B42CB
}
// ---------------------------------------------------------------------------
// msg_false: format two message tables, then clear the flag at +0x13B4.
// @lift 00463A00
// @this eax   (the object; [ebp+8])
// @class MsgObject
// @branches 0
// @indirect 0
void msg_false(MsgObject *self)
{
    error_helper(3, g_msgTable_9B0E88, reinterpret_cast<std::uint32_t>(g_msgTable_9B2338));   // 0x00830E90
    self->_Flag = 0;                        // +0x13B4
}
// ---------------------------------------------------------------------------
// Tree walker: descend to the leftmost non-nil node; the tree head is at
// +0x08 and the node nil flag at +0x15.  Returns the tree object unchanged
// when the head is nil.
// @lift 00485D70
// @this eax   (the tree object on entry)
// @class TreeHead8
// @branches 2
// @indirect 0
MapNode *tree_leftmost(TreeHead8 *self)
{
    MapNode *node = static_cast<MapNode *>(self->_Head);   // +0x08
    if (node->_Isnil)                                      // +0x15
        return reinterpret_cast<MapNode *>(self);
    MapNode *result = node;
    while (!node->_Isnil) {
        result = node;
        node = result->_Left;                              // +0x08
    }
    return result;
}
// ---------------------------------------------------------------------------
// Initialise a 0x4C-byte object, then set the flag at +0x04.
// @lift 005F7190
// @this eax   (the object; [ebp+8])
// @class Object4
// @branches 0
// @indirect 0
void set_field_0x4(Object4 *self)
{
    init_helper_8AD460(0x4C, 1);            // 0x008AD460 (flag also in eax = 1)
    self->_Flag = 1;                       // +0x04
}
// ---------------------------------------------------------------------------
// Second tree walker (nil flag at +0x19).
// @lift 0088F720
// @this eax   (the tree object on entry)
// @class TreeHead8
// @branches 2
// @indirect 0
MapNode2 *tree_leftmost_b(TreeHead8 *self)
{
    MapNode2 *node = static_cast<MapNode2 *>(self->_Head);   // +0x08
    if (node->_Isnil)                                        // +0x19
        return reinterpret_cast<MapNode2 *>(self);
    MapNode2 *result = node;
    while (!node->_Isnil) {
        result = node;
        node = result->_Left;                                // +0x08
    }
    return result;
}
// ---------------------------------------------------------------------------
// Mid-entry dispatch through the table at +0x64: call the function at
// table+0x14 with 0x0BBEEDE7.
// @lift 006BB93D
// @this ebx   (the object)
// @class Object64
// @branches 0
// @indirect 1
void dispatch_64(Object64 *self)
{
    void *table = self->_Table;             // +0x64
    void *fn = *reinterpret_cast<void **>(static_cast<char *>(table) + 0x14);
    reinterpret_cast<void (*)(std::uint32_t)>(fn)(0x0BBEEDE7u);
}
// ---------------------------------------------------------------------------
// vsprintf_s wrapper, 64-byte buffer.  The third argument is the address of
// the first variadic slot ([ebp+0xC]) in the guest; the callee consumes the
// varargs, so the facsimile keeps it as an opaque pointer.
// @lift 0075F540
// @branches 0
// @indirect 1
int vsprintf_s_64(char *buffer, const char *format, void *args)
{
    return g_vsprintf_s(buffer, 0x40, format, args);   // [0x00943394]
}
// ---------------------------------------------------------------------------
// vsprintf_s wrapper, 0x104-byte buffer.
// @lift 007728B0
// @branches 0
// @indirect 1
int vsprintf_s_260(char *buffer, const char *format, void *args)
{
    return g_vsprintf_s(buffer, 0x104, format, args);  // [0x00943394]
}
    }
}
