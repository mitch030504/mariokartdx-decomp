// amupdater.cpp - see include/mkdx/core/amupdater.h.
#include "mkdx/core/amupdater.h"
namespace mkdx {
amUpdater *g_amUpdater = nullptr;
amUpdaterLog *g_amUpdaterLog = nullptr;
// 0x00803CE0 - returns the status text at status+0x30, mirroring it into the
// debug log buffer when the debug sink is enabled.
// @lift 00803CE0
// @this eax   (the singleton is loaded from [0x00EC29FC])
// @class amUpdater
// @branches 5
// @indirect 1
// @extra 0x00 (the `active` byte is read as [eax], with no explicit +0 offset)
const char *amUpdater::StatusText()
{
    amUpdaterStatus *s;
    if (!active) {
        s = status;                                    // +0x2C
    } else {
        amUpdaterConnection *conn = connection;        // +0x04
        if (conn->IsConnected())                       // call [edx + 0x28]
            LogEnabled((const void *)0x0099BFF4, 1);   // 0x00830D10
        s = status;
    }

    char *text = s->Text();                             // +0x30
    if (g_amUpdater != nullptr) {
        amUpdaterLog *log = g_amUpdaterLog;
        if (log != nullptr) {
            // inline strlen: the lift walks bytes from text+1 to the NUL
            const char *p = text + 1;
            while (*p)
                ++p;
            size_t length = (size_t)(p - (text + 1));
            StringAssign(log->debugText, text, length);     // 0x00404BA0
        }
    }
    return text;
}
}
