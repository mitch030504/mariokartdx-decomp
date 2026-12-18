// ---------------------------------------------------------------------------
// clSequenceBanapassPossess.h - Banapass "possess card" sequence
// (vtable 0x009F4CE0, base clSequenceMenuNetBase).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/card/Common.h"

struct clSequenceBanapassPossess;

// Globals read by the card setup path.
extern uint32_t g_qrSceneState;      // 0x00EC3758  QR scene state object (the 0x30C vector owner)
extern uint8_t g_demoAutoPadObject;  // 0x00EB8F88  demo auto-pad object
extern uint32_t g_qrPrizeBlock[6];   // 0x00EAEF64  six-slot QR prize block (cleared on card entry)

// Guest string literals used by the sequence.
extern const char g_cardMessage[]; // 0x009F4B30  Shift-JIS message text
extern const char g_stepFormat[];  // 0x009F4988  "step:%d"

// Per-card-state handler table indexed by +0xC4.
extern void (*g_handlerTable[])(clSequenceBanapassPossess *); // 0x00A7A388

struct clSequenceBanapassPossess : clSequenceMenuNetBase {
    clSequenceBanapassPossess();      // 0x0075A830 (object in EAX)
    ~clSequenceBanapassPossess();     // 0x0075A8A0 (not reconstructed yet)
    void *Release(bool deleteThis);   // 0x0075A870 (scalar deleting dtor)
    void ResetState();                // 0x0075ABE0 (vtable slot 2)
    void AppendLabels();              // 0x0075AC40 (vtable slot 3)
    void BuildMessageLabels();        // 0x0079A3E0
    void SetupCardScene();            // 0x0075A970

    uint32_t field_30;  // +0x0030
    uint32_t field_34;  // +0x0034
    uint32_t field_38;  // +0x0038
    uint32_t field_3C;  // +0x003C
    uint32_t field_40;  // +0x0040
    uint8_t field_44;   // +0x0044
    uint8_t _reserved_0045[0x7B]; // +0x0045..0x00C0
    uint32_t field_C0;  // +0x00C0
    uint32_t field_C4;  // +0x00C4
    uint8_t _reserved_00C8[0x244]; // +0x00C8..0x030C
    uint32_t field_30C; // +0x030C
};

// Guest services (outside the batch).
void ConstructSequenceBase(void *self, uint32_t vtable); // 0x00765A20 (vtable in EAX)
void ScreenLabelAppend(int x, int y, const char *text);  // 0x00854E70
void ScreenLabelAppend(int x, int y, const char *format, int value); // 0x00854E70
void DestroyMenuList(void *list); // 0x00765BA0

// Refcounted pointer pair used by the shared-ptr containers.
struct SharedPtrPair {
    void *object;        // +0x00
    uint32_t *control;   // +0x04  [0] strong refs, [1] weak refs
};

void RefcountReleaseObject(void *pair);        // 0x0060D900
void MsgSelect01(void *self, void *out);       // 0x00796A60
void MsgSelectPanel01(void *self, void *out);  // 0x00796B20
void MsgSelectItem(void *self, void *out);     // 0x00796E20
void MsgSelect01B(void *self, void *out);      // 0x00796EE0
void MsgSelect01C(void *self, void *out);      // 0x00796FA0
void AssetCourseBgLookup(void *self, void *out, int index); // 0x007985F0
void ConstructBanapassHasCheckScene(void *obj); // 0x007D5C30
void SequenceStateInit(void *state, const void *source); // 0x0046EF20
void PlaydataRecordReset();                    // 0x00471760
void DestroyPlayDataPlayerAmid(void *state);   // 0x0046EDA0
void DemoAutoPadInit(void *object);            // 0x006A0C30
void PushBackSharedPtrElement(void *vector, void *element); // 0x0079A630
void std_vector_shared_ptr_push_back_00794F10(void *owner, SharedPtrPair source); // 0x00794F10
