// NodeUpdaterInterface.cpp - see include/mkdx/core/NodeUpdaterInterface.h.
#include "mkdx/core/NodeUpdaterInterface.h"
namespace mkdx {
NodeUpdaterInterface::~NodeUpdaterInterface() = default;
// 0x0089C570 - MSVC scalar deleting destructor (vtable slot 0).
// @lift 0089C570
// @this esi   (esi = ecx at entry)
// @class NodeUpdaterInterface
// @branches 1
// @indirect 1
void *NodeUpdaterInterface::Release(bool deleteThis)
{
    this->~NodeUpdaterInterface();
    if (deleteThis & 1) {
        --g_liveBlockCount;                 // 0x00EAF02C
        g_free(this);                       // [0x00943480]
    }
    return this;
}
// 0x0089FBA0 - constructor: base init, then two vtable installs (main object
// and the sub-object at +0xF8).
// @lift 0089FBA0
// @this esi
// @class NodeUpdater
// @branches 0
// @indirect 0
// @extra 0x00 (the main vtable store is `[esi] = ...`, with no explicit +0 offset)
NodeUpdater::NodeUpdater()
{
    NodeUpdaterBaseInit();                  // 0x008A0290
    fieldF8 = (void *)0x00A164F8;
    vtable = (void *)0x00A16894;
    fieldF8 = (void *)0x00A168A4;
}
// 0x0089FE70 - constructor variant that also clears +0x100.
// @lift 0089FE70
// @this esi
// @class NodeUpdaterEx
// @branches 0
// @indirect 0
// @extra 0x00 (the main vtable store is `[esi] = ...`, with no explicit +0 offset)
NodeUpdaterEx::NodeUpdaterEx()
{
    NodeUpdaterBaseInitEx();               // 0x008A0430
    fieldF8 = (void *)0x00A164F8;
    vtable = (void *)0x00A168C8;
    fieldF8 = (void *)0x00A168D8;
    field100 = nullptr;
}
}
