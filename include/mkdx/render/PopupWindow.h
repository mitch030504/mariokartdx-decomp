#pragma once
// Popup window wrapper and its globals (B12-render continuation 4).
#include <stdint.h>
namespace render {
// The wrapper whose address is [ebp+8] in 0x007A6160: +0 is the popup object,
// +8 an item record and +0x1D a dirty byte cleared at the end.
struct PopupWrapper {
    void*   popup;      // +0x00 popup object (its +0x58 sink is called)
    uint8_t pad04[0x04]; // +0x04
    void*   item;       // +0x08 object with a +0x40 offset field
    uint8_t pad0C[0x11]; // +0x0C
    uint8_t byte1D;     // +0x1D cleared after the update
};
// Partial views of the popup object and its vtable sink.
struct PopupObject {
    uint8_t pad00[0x58]; // +0x00
    void*   sink;       // +0x58 object with a vtable (slot +0x14 takes hash,flag)
};
struct PopupItem {
    uint8_t pad00[0x40]; // +0x00
    uint32_t field40;    // +0x40 base value
};
// Global state read by the popup update.
extern uint8_t g_popupMode;          // 0x00EAD0D0 mode byte
extern void*   g_popupContextMgr;    // 0x00EAEE6C object with +0x14 context
extern void*   g_sequenceManager;    // 0x00EAEE58 clSequenceManager
extern const char g_popupName[];     // 0x009FA928 "POPUP_ATRCO_WINDOW_SWTEX01"
// Views of the context manager chain and the sequence manager.
struct PopupContextView {
    uint8_t pad00[0x10A0]; // +0x00
    uint32_t field10A0;    // +0x10A0
};
struct PopupContextMgrView {
    uint8_t pad00[0x14]; // +0x00
    void*   field14;    // +0x14
};
struct SequenceManagerView {
    uint8_t pad00[0x3C]; // +0x00
    uint32_t field3C;   // +0x3C
};
void UpdatePopupWindow(PopupWrapper* wrapper); // 0x007A6160
// In-batch helper not yet reconstructed (tools/externals.tsv).
void record20_rgba_append(void* self, const char* name, uint32_t value); // 0x004032E0
}
