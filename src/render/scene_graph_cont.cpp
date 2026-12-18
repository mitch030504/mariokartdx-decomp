// ---------------------------------------------------------------------------
// scene_graph_cont.cpp - scene-graph continuation (group scene-graph).
// ---------------------------------------------------------------------------
#include "mkdx/render/scene_graph_cont.h"
namespace render {
// 0x00431560 - range predicate: with no volume or disabled it accepts; a zero
// [start,end] pair rejects; otherwise the position (an incoming ECX register
// argument) must lie in [-end, start].
// @lift 00431560
// @this eax
// @class SceneRangeCheck
// @branches 6
// @indirect 0
bool SceneRangeCheck::AcceptsPosition(s32 position)
{
    if (volume == nullptr)                   // +0x04
        return true;
    if (enabled == 0)                         // +0x10
        return true;
    s32 startValue = start;                   // +0x08
    s32 endValue = end;                       // +0x0C
    if (startValue == 0 && endValue == 0)
        return false;
    s32 originValue = *volume->origin;        // [volume+0x3A4][0]
    s32 lowerBound = -endValue;
    if (lowerBound > position - originValue)
        return false;
    if (position - originValue > startValue)
        return false;
    return true;
}
}
