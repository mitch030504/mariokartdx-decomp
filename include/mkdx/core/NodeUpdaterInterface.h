// ---------------------------------------------------------------------------
// NodeUpdaterInterface.h - scene-graph node updater interface.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class NodeUpdaterInterface {
public:
    virtual void *Release(bool deleteThis); // 0x0089C570 (vtable slot 0)
    virtual ~NodeUpdaterInterface();

    void *vtable;                           // +0x00
};

class NodeUpdater : public NodeUpdaterInterface {
public:
    NodeUpdater();                          // 0x0089FBA0 (this in ESI)
    void *fieldF8;                          // +0xF8
};

class NodeUpdaterEx : public NodeUpdaterInterface {
public:
    NodeUpdaterEx();                        // 0x0089FE70 (this in ESI)
    void *fieldF8;                          // +0xF8
    void *field100;                         // +0x100
};

void NodeUpdaterBaseInit();                 // 0x008A0290
void NodeUpdaterBaseInitEx();               // 0x008A0430

} // namespace mkdx
