// ---------------------------------------------------------------------------
// clSequenceCloneExp.cpp - from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceCloneExp.h"
#include "mkdx/ui/clSequenceManager.h"
namespace mkdx {
// 0x00760090 - appends three text labels (0x14, y = 0x64/0x74/0x84) through
// 0x00854E70 and then requests sequence 45 (0x2D) from clSequenceManager.
// The strings at 0x009F5078/0x009F508C/0x009F50A8 are Shift-JIS; the last two
// read "Enter        :<game>" and "Shift+Enter:<game>" (game name not
// decoded), the first is not decoded.
// @lift 00760090
// @this none
// @branches 0
// @indirect 0
void InitCloneExpSequence()
{
    AppendScreenLabel(0x14, 0x64, "\225\252\220g\221\316\220\355\214o\214\261\222l\212l\223\276"); // 0x009F5078
    AppendScreenLabel(0x14, 0x74, "Enter        :\203}\203\212\203I\203R\203C\203\223");            // 0x009F508C
    AppendScreenLabel(0x14, 0x84, "\215\266Shift+Enter:\203}\203\212\203I\203R\203C\203\223");    // 0x009F50A8
    g_sequenceManager->pendingSelector = 0x2D;          // [0x00EAEE58]+0x40 = 45
}
}
