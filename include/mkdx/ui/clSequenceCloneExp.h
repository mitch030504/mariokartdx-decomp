// ---------------------------------------------------------------------------
// clSequenceCloneExp.h - clone exp-result sequence (factory selector 43)
// The single body is the inline factory block: it builds three screen labels
// and requests sequence 45 (MarioCoin) from the sequence manager.
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"

namespace mkdx {

void AppendScreenLabel(int x, int y, const char *text); // 0x00854E70
void InitCloneExpSequence();           // 0x00760090

} // namespace mkdx
