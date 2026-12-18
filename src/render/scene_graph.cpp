// ---------------------------------------------------------------------------
// scene_graph.cpp - locked accessors (group scene-graph, partial: 5 of 18).
// ---------------------------------------------------------------------------
#include "mkdx/render/scene_graph.h"
namespace render {
// The lock state is defined by the d3d9 group (same globals).
extern u8 g_lockInitialized;                  // 0x00A5C33F
extern u8 g_criticalSection[0x18];             // 0x00EABAAC
extern void (*g_enterCriticalSection)(void *); // 0x00943170
extern void (*g_leaveCriticalSection)(void *); // 0x0094316C
// 0x00839740 - set field +0x2C0 under the lock (ret 8).
// @lift 00839740
// @this none
// @class SceneGraphObject
// @branches 2
// @indirect 2   (enter/leave through the import slots)
// @delegatedGlobals 0xA5C33F,0xEABAAC,0x943170,0x94316C
void SetObjectField2C0(SceneGraphObject *object, u32 value)
{
    if (g_lockInitialized)
        g_enterCriticalSection(g_criticalSection);
    object->field2C0 = value;                 // +0x2C0
    if (g_lockInitialized)
        g_leaveCriticalSection(g_criticalSection);
}
// 0x00839780 - read field +0x2C0 under the lock (ret 4).
// @lift 00839780
// @this none
// @class SceneGraphObject
// @branches 2
// @indirect 2
// @delegatedGlobals 0xA5C33F,0xEABAAC,0x943170,0x94316C
u32 GetObjectField2C0(SceneGraphObject *object)
{
    if (g_lockInitialized)
        g_enterCriticalSection(g_criticalSection);
    u32 value = object->field2C0;             // +0x2C0
    if (g_lockInitialized)
        g_leaveCriticalSection(g_criticalSection);
    return value;
}
// 0x00839B10 - read byte +0x2FE under the lock (ret 4).
// @lift 00839B10
// @this none
// @class SceneGraphObject
// @branches 2
// @indirect 2
// @delegatedGlobals 0xA5C33F,0xEABAAC,0x943170,0x94316C
u8 GetObjectByte2FE(SceneGraphObject *object)
{
    if (g_lockInitialized)
        g_enterCriticalSection(g_criticalSection);
    u8 value = object->field2FE;              // +0x2FE
    if (g_lockInitialized)
        g_leaveCriticalSection(g_criticalSection);
    return value;
}
// 0x0083A790 - read field +0x35C under the lock (ret 4).
// @lift 0083A790
// @this none
// @class SceneGraphObject
// @branches 2
// @indirect 2
// @delegatedGlobals 0xA5C33F,0xEABAAC,0x943170,0x94316C
u32 GetObjectField35C(SceneGraphObject *object)
{
    if (g_lockInitialized)
        g_enterCriticalSection(g_criticalSection);
    u32 value = object->field35C;             // +0x35C
    if (g_lockInitialized)
        g_leaveCriticalSection(g_criticalSection);
    return value;
}
// 0x0083A8D0 - read field +0x370 under the lock (ret 4).
// @lift 0083A8D0
// @this none
// @class SceneGraphObject
// @branches 2
// @indirect 2
// @delegatedGlobals 0xA5C33F,0xEABAAC,0x943170,0x94316C
u32 GetObjectField370(SceneGraphObject *object)
{
    if (g_lockInitialized)
        g_enterCriticalSection(g_criticalSection);
    u32 value = object->field370;             // +0x370
    if (g_lockInitialized)
        g_leaveCriticalSection(g_criticalSection);
    return value;
}
}
