// ---------------------------------------------------------------------------
// clBaseDemoLoader.cpp - from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clBaseDemoLoader.h"
namespace mkdx {
// 0x0061A600 - constructor: installs vtable 0x009BC42C and clears the global
// demo flag at 0x00EAD0ED.
// @lift 0061A600
// @this ecx
// @class clBaseDemoLoader
// @branches 0
// @indirect 0
clBaseDemoLoader::clBaseDemoLoader()
{
    g_demoLoaderFlag = 0;              // 0x00EAD0ED
}
// 0x0061A5C0 - MSVC scalar deleting destructor (slot 0, `ret 4`).
// @lift 0061A5C0
// @this esi   (esi = ecx at entry)
// @class clBaseDemoLoader
// @branches 1
// @indirect 1
clBaseDemoLoader *clBaseDemoLoader::Release(bool deleteThis)
{
    g_demoLoaderFlag = 0;              // 0x00EAD0ED
    if (deleteThis & 1) {
        --g_liveBlockCount;            // 0x00EAF02C
        ::operator delete(this);       // [0x00943480]
    }
    return this;
}
}
