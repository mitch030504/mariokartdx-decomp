// B12-render continuation 4: the ATRCO popup window update.
#include <cstdint>
#include "mkdx/render/PopupWindow.h"
namespace render {
// @lift 007A6160
// @this ebx
// @class render::PopupWrapper
// @branches 7
// @indirect 5   (popup sink vtable +0x14, five calls)
// @extra 0x0    (wrapper->popup is read at [ebx] with no displacement)
// @cc cdecl 1 (wrapper in [ebp+8], moved to EBX)
//
// Updates the POPUP_ATRCO_WINDOW_SWTEX01 popup: when the mode byte is 1 and the
// context manager's +0x10A0 is 0x24 the update is skipped. The popup sink
// (object at popup+0x58) receives two tagged resets, then a 20-byte record is
// appended with a value chosen by the mode and the sequence manager's +0x3C
// (0x50 offset in sequence 0xA, 0x3C otherwise, plain +0x40 in other modes),
// followed by two more tagged sink calls and one gated on sequence 0xA. The
// +0x1D byte is cleared last.
void UpdatePopupWindow(PopupWrapper* wrapper)
{
    if (g_popupMode == 1) {                                  // 0x007A6163
        PopupContextMgrView* mgr = static_cast<PopupContextMgrView*>(g_popupContextMgr); // [0xEAEE6C]
        PopupContextView* ctx = static_cast<PopupContextView*>(mgr->field14); // [eax+0x14]
        if (ctx->field10A0 == 0x24) {                        // 0x007A6182
            wrapper->byte1D = 0;                            // 0x007A6258
            return;
        }
    }
    PopupObject* popup = static_cast<PopupObject*>(wrapper->popup); // 0x007A616F [ebx]
    {
        void* sink = popup->sink;                            // 0x007A6188 [edi+0x58]
        void** vt = *reinterpret_cast<void***>(sink);
        reinterpret_cast<void (*)(void*, uint32_t, uint32_t)>(vt[0x14 / 4])(
            sink, 0xD6549AFA, 0);                            // 0x007A619A
        sink = popup->sink;                                 // 0x007A619C
        vt = *reinterpret_cast<void***>(sink);
        reinterpret_cast<void (*)(void*, uint32_t, uint32_t)>(vt[0x14 / 4])(
            sink, 0x31C8810F, 0);                            // 0x007A61AD
    }
    PopupItem* item = static_cast<PopupItem*>(wrapper->item); // [ebx+8]
    uint32_t flag;
    if (g_popupMode != 1) {                                  // 0x007A61B6
        record20_rgba_append(popup, g_popupName, item->field40); // 0x007A6209
        flag = 1;                                           // 0x007A620E
    } else {
        SequenceManagerView* seq = static_cast<SequenceManagerView*>(g_sequenceManager); // [0xEAEE58]
        uint32_t value;
        if (seq != nullptr && seq->field3C == 0xA) {          // 0x007A61BF / 0x007A61C5
            value = item->field40 + 0x50;                     // 0x007A61CD
        } else {
            value = item->field40 + 0x3C;                     // 0x007A61E7
        }
        record20_rgba_append(popup, g_popupName, value);      // 0x007A61D8 / 0x007A61F2
        flag = 2;                                           // push 2
    }
    {
        void* sink = popup->sink;                            // 0x007A6210
        void** vt = *reinterpret_cast<void***>(sink);
        reinterpret_cast<void (*)(void*, uint32_t, uint32_t)>(vt[0x14 / 4])(
            sink, 0x4E81DD6D, flag);                         // 0x007A621F (flag pushed above)
        sink = popup->sink;                                 // 0x007A6221
        vt = *reinterpret_cast<void***>(sink);
        reinterpret_cast<void (*)(void*, uint32_t, uint32_t)>(vt[0x14 / 4])(
            sink, 0x87058538, 1);                            // 0x007A6232
    }
    SequenceManagerView* seq = static_cast<SequenceManagerView*>(g_sequenceManager); // 0x007A6234
    if (seq != nullptr && seq->field3C == 0xA) {              // 0x007A623B / 0x007A6241
        void* sink = popup->sink;                            // 0x007A6243
        void** vt = *reinterpret_cast<void***>(sink);
        reinterpret_cast<void (*)(void*, uint32_t, uint32_t)>(vt[0x14 / 4])(
            sink, 0x27B5C307, 1);                            // 0x007A6254
    }
    wrapper->byte1D = 0;                                    // 0x007A6258
}
}
