// ---------------------------------------------------------------------------
// Common.h - shared guest-layout types, globals and runtime services for the
// card/save module (batch B18-card).
//
// The layouts below are trimmed from the validated 1,141-class type corpus
// (docs/validation/RE/types/full-1141/mkdx_types.h): only the fields this
// module touches are named, everything else is reserved padding, and every
// named field keeps its corpus offset in a `// +0xNN` comment.
// ---------------------------------------------------------------------------
#pragma once
#include <stdint.h>
#include <stddef.h>
struct DrawNode;
struct clDrawObj;
struct clEvent;
struct clTaskManager;
struct clSceneManager;
struct clScene;
// Guest runtime services used by the lifted bodies (outside this batch).
void *guest_new(uint32_t size);      // 0x00830CA0  operator new
void guest_delete(void *p);          // 0x00943480  operator delete (through the pointer)
// ---------------------------------------------------------------------------
// Globals (address in the comment is the guest VA).
// ---------------------------------------------------------------------------
extern int32_t g_liveBlockCount;     // 0x00EAF02C  live heap-block counter bumped by operator new
extern void (*g_free)(void *);       // 0x00943480  free-function pointer
extern void *(*g_memmove)(void *, const void *, size_t); // 0x009434BC  move-function pointer
extern int (*g_stringFormat)(char *, size_t, const char *, ...); // 0x009434C4  sprintf-family helper
extern clDrawObj *g_coinDrawObj;     // 0x00EAEE2C  shared draw object used by the coin event
extern int32_t g_eventCount;         // 0x00EAEE30  number of live clEvent objects
extern clEvent **g_eventListBegin;  // 0x00EB87C8  begin of the global event-pointer array
extern clEvent **g_eventListEnd;    // 0x00EB87CC  end of the global event-pointer array
extern clEvent **g_eventListCapacity; // 0x00EB87D0  capacity of the global event-pointer array
extern uint8_t *g_arcadeSys;         // 0x00EC2A08  cabinet/arcade system singleton
extern void *g_sequenceManager;      // 0x00EAEE58  clSequenceManager singleton
extern clSceneManager *g_sceneManager; // 0x00EAEE6C  clSceneManager singleton
extern void *g_continueMenu;         // 0x00EAEE70  continue/cabinet menu object
extern uint8_t *g_cardTaskManager;   // 0x00EC3738  card task manager
extern clTaskManager *g_taskManager; // 0x00EC3740  xelib::clTaskManager singleton
extern void *g_menuRegistrar;        // 0x00EAD0C8  menu registration hook (role not established)
// MSVC std::string (SSO, 0x18 bytes): 16-byte buffer + size + capacity.
struct GuestString18 {
    char buffer[16];     // +0x00
    uint32_t size;       // +0x10
    uint32_t capacity;   // +0x14
};
// ---------------------------------------------------------------------------
// Task/stage bases.
// ---------------------------------------------------------------------------
// xelib::clTaskBase, vtable 0x00A101D0 - intrusive task-list node.
struct clTaskBase {
    uint32_t vtable;             // +0x0000
    int32_t task_type;           // +0x0004
    int32_t task_state;          // +0x0008
    uint32_t task_prev;          // +0x000C
    uint32_t task_next;          // +0x0010
    int32_t task_flags;          // +0x0014
    uint16_t task_state_flags;   // +0x0018
    uint8_t _reserved_001A[0x2];  // +0x001A..0x001C
};
struct TaskListEntry {
    clTaskBase *head;        // +0x00
    clTaskBase *tail;        // +0x04
    uint32_t flags;          // +0x08
};
// xelib::clTaskManager - owns one 12-byte list entry per task type.
struct clTaskManager {
    uint8_t _reserved_0000[0x8]; // +0x0000..0x0008
    TaskListEntry *lists;    // +0x0008
};
// clSequenceBase, vtable 0x009F4D2C - 8-byte polymorphic prefix of every
// clSequence* selector.
struct clSequenceBase {
    uint32_t vtable;             // +0x0000
    uint8_t flag_04;             // +0x0004
    uint8_t _reserved_0005[0x3];  // +0x0005..0x0008
};
// clSequenceMenuNetBase, vtable 0x009F5948 - menu-net sequence base.
struct clSequenceMenuNetBase : clSequenceBase {
    uint8_t _reserved_0008[0xC];   // +0x0008..0x0014
    uint8_t field_014;            // +0x0014
    uint8_t _reserved_0015[0x7];   // +0x0015..0x001C
    uint32_t field_01C;           // +0x001C
    uint8_t _reserved_0020[0x8];   // +0x0020..0x0028
    uint32_t menu_net_state;      // +0x0028
    uint32_t net_state_flags;     // +0x002C
};
// clTestModeMenuTask, vtable 0x00A0E14C - TestMode menu entry base.
struct clTestModeMenuTask {
    uint32_t vtable;                 // +0x0000
    uint32_t list_head;              // +0x0004
    int32_t nav_repeat_timer_prev;    // +0x0008
    int32_t nav_repeat_timer_next;    // +0x000C
};
// clItemBase, vtable 0x009DE6F4 - base of the item objects (97 slots).
struct clItemBase : clTaskBase {
    uint32_t vtable_secondary_1; // +0x001C
    uint32_t vtable_secondary_2; // +0x0020
    uint8_t _reserved_0024[0x34]; // +0x0024..0x0058
    uint32_t field_58;           // +0x0058
    uint8_t _reserved_005C[0xC];  // +0x005C..0x0068
    uint32_t field_68;           // +0x0068
    uint8_t _reserved_006C[0x10]; // +0x006C..0x007C
    uint32_t field_7C;           // +0x007C
    uint8_t _reserved_0080[0x140]; // +0x0080..0x01C0
    ~clItemBase();               // 0x006D3300
};
// clMenuSceneBase, vtable 0x00A088EC - menu scene base (0xA4 bytes).
struct clMenuSceneBase : clTaskBase {
    uint32_t list_node_1c;      // +0x001C
    uint32_t list_node_20;      // +0x0020
    uint32_t list_node_24;      // +0x0024
    uint32_t list_node_28;      // +0x0028
    int32_t current_item_index; // +0x002C
    uint8_t update_enabled;     // +0x0030
    uint8_t flag_31;            // +0x0031
    uint8_t _reserved_0032[0x2]; // +0x0032..0x0034
    int32_t index_34;           // +0x0034
    uint32_t menu_node;         // +0x0038
    uint32_t menu_manager;      // +0x003C
    uint16_t state_40;          // +0x0040
    uint8_t is_active;          // +0x0042
    uint8_t _reserved_0043[0x1]; // +0x0043..0x0044
    int32_t timer;              // +0x0044
    uint8_t _reserved_0048[0x54]; // +0x0048..0x009C
    int32_t current_item_value; // +0x009C
    uint8_t init_flag;          // +0x00A0
    uint8_t _reserved_00A1[0x3]; // +0x00A1..0x00A4
};
// clDrawObj - draw object used by the event draw path: an owning node plus two
// further nodes, each visited through its own vtable.
struct clDrawObj {
    DrawNode *owner_object;      // +0x0000  owning node (called through slots 0x54/0xE8)
    DrawNode *node1;             // +0x0004
    DrawNode *node2;             // +0x0008  called through slot 0x5C
    uint8_t _reserved_000C[0xD];  // +0x000C..0x0019
    uint8_t flag_19;             // +0x0019  gates the node2 update
    uint8_t _reserved_001A[0x20E]; // +0x001A..0x0228 (0x228-byte allocation)
};
void GrowEventVector();          // 0x00691EB0  grows the global event-pointer array
void LoadCoinDrawObject(uint32_t name, uint32_t path, int a, int b, int c,
                        void *arg, void *result); // 0x00847AC0
void ReleaseDrawObjectBuffers(clDrawObj *obj);   // 0x00847CA0
void ConstructMenuScene(clMenuSceneBase *scene, bool updateEnabled); // 0x007E89D0
void ReleaseSceneObject(void *object, int arg);   // 0x00800B20
uint32_t ScenePhaseQuery(void *sceneManager);    // 0x007BDD30
void MenuCommand(uint32_t command);              // 0x00800E60 (argument in ECX)
void ConstructMarioCoinAnimation(void *animation); // 0x007A38A0
void SaveBookkeeping(void *bookkeeping);        // 0x005FD3A0
void AddMenuText(const char *text, uint32_t zero,
                 float x, float y, float z, float w); // 0x00849910 (two register args)
void AssignString(void *str, const char *src);   // 0x00833670 (string in ESI)
void ConstructStringRange(const char *src, size_t off, size_t count); // 0x00403AB0
void AssignStringRange(void *str, const char *src); // 0x00404690
void FreeTaskNode(void *node);                   // 0x005E5CB0
void ConstructTestModeMenuTask(void *task);      // 0x008071F0
void RegisterTestModeMenu(void *menu);           // 0x00806B50
void SaveTestModeRecord(void *record);           // 0x00600F20
// clMenuAnimationBase, vtable 0x009DAB14 - abstract menu-animation base.
struct clMenuAnimationBase {
    uint32_t vtable;             // +0x0000
    float m_time;                // +0x0004
    uint8_t m_advance_time;      // +0x0008
    uint8_t _reserved_0009[0x3];  // +0x0009..0x000C
    uint8_t _reserved_000C[0x58]; // +0x000C..0x0064
    uint32_t interface_64;       // +0x0064  object whose vtable slot 5 takes (hash, value)
    uint8_t _reserved_0068[0x18]; // +0x0068..0x0080
    uint8_t flag_80;             // +0x0080  gates the per-frame handler
    uint8_t _reserved_0081[0x3];  // +0x0081..0x0084
    uint32_t m_param_map;        // +0x0084
    uint32_t m_param_map_ctrl;   // +0x0088
};
// clEvent, vtable 0x009D94FC - base of the race-event objects (25 slots).
// Fields are the subset this batch touches; the full corpus type is
// mkdx_cl_event (0x4A0 bytes of base storage).
struct clEvent {
    clEvent();                   // 0x0069A940
    ~clEvent();                  // 0x0069ACD0

    // Bit set at +0x480 (word size +0x484). Inlined into many methods.
    void SetFlagBit(uint32_t bit)
    {
        uint32_t word = bit / bitset_bits_per_word;
        bitset_words[word] |= 1u << (bit % bitset_bits_per_word);
    }
    bool TestFlagBit(uint32_t bit) const
    {
        uint32_t word = bit / bitset_bits_per_word;
        return (bitset_words[word] & (1u << (bit % bitset_bits_per_word))) != 0;
    }

    // Rebuild the draw matrix at +0x7C (identity, scale, three axis
    // rotations), then hand it to the target object. Only when bit 14 is set.
    void BuildDrawMatrix(void *target, const float angles[3], float scale); // 0x0069B8C0

    uint32_t vtable;             // +0x0000
    uint8_t _reserved_0004[0x20]; // +0x0004..0x0024
    float speed;                 // +0x0024
    char event_name[8];          // +0x0028
    float vec_30[3];             // +0x0030
    float rot_offset_3c[3];      // +0x003C
    float translation_48_x;      // +0x0048
    float translation_48_y;      // +0x004C
    float translation_48_z;      // +0x0050
    uint32_t derived_data_ptr;   // +0x0054
    uint8_t _reserved_0058[0x24]; // +0x0058..0x007C
    float matrix_7C[0x10];        // +0x007C  validated by the NaN check before draw
    uint8_t _reserved_00BC[0x310]; // +0x00BC..0x03CC
    uint32_t state_3cc;          // +0x03CC
    uint8_t _reserved_03D0[0x14]; // +0x03D0..0x03E4
    uint32_t entry_array;        // +0x03E4
    uint32_t entry_index;        // +0x03EC
    uint8_t flag_3f0;            // +0x03F0
    uint8_t _reserved_03F1[0x43]; // +0x03F1..0x0434
    float matrix_434[0x10];      // +0x0434
    uint32_t model_path_474;     // +0x0474
    uint32_t motion_path_478;    // +0x0478
    clDrawObj *draw_object;      // +0x047C  shared draw object (g_coinDrawObj while drawing)
    uint32_t *bitset_words;      // +0x0480
    uint32_t bitset_bits_per_word; // +0x0484
    uint32_t bitset_word_count;  // +0x0488
    float param_48c;             // +0x048C
    float param_490;             // +0x0490
    uint32_t count_494;          // +0x0494
    uint32_t shadow_motion_path_498; // +0x0498
    uint32_t buffer_49c;         // +0x049C
};
extern uint32_t g_ownedObject;      // 0x00EAEE74  shared object cleared on release (role not established)
extern uint8_t *g_bootFlags;         // 0x00EAF4BC  global tested at +0x18 (role not established)
extern uint8_t *g_menuResource;      // 0x00EAEE78  menu resource object (role not established)
extern uint8_t *g_objectEAEE5C;     // 0x00EAEE5C  large shared object (role not established)
extern uint32_t g_audioHandle;      // 0x00EC2A34  handle passed to the audio CHandle init
extern uint8_t *g_objectEC29C0;     // 0x00EC29C0  shared object (role not established)
extern const char g_centerName[];   // 0x009BD4B8  "center" effect name
// Guest function-pointer tables used by the scene state machine.
extern void (*g_sceneCallbackEnter)(clScene *); // 0x00A62168
extern void (*g_sceneCallbackLeave)(clScene *); // 0x00A621D4
extern void (*g_sceneModeTable[])(clScene *);   // 0x00A621D8  indexed by mode_10A0
// ---------------------------------------------------------------------------
// The scene-manager chain shared by the Banapass / card scene methods.
// ---------------------------------------------------------------------------
// clScene - active scene object at [clSceneManager+0x14]. Only the fields
// this module touches are named.
struct clScene {
    uint8_t _reserved_0000[0x450]; // +0x0000..0x0450
    uint32_t submenu;             // +0x0450  object whose vtable slot 5 takes hash params
    uint8_t _reserved_0454[0x28];  // +0x0454..0x047C
    float timer_47C;              // +0x047C
    union {
        struct {
            uint8_t flag_480;     // +0x0480
            uint8_t flag_481;     // +0x0481
        };
        uint16_t word_480;        // +0x0480  written as one 16-bit store
    };
    uint8_t flag_482;             // +0x0482
    uint8_t _reserved_0483[0xA3A]; // +0x0483..0x0EBD
    uint8_t flag_EBD;             // +0x0EBD
    uint8_t _reserved_0EBE[0x2];   // +0x0EBE..0x0EC0
    uint8_t enable_EC0;            // +0x0EC0
    uint8_t _reserved_0EC1[0x1];   // +0x0EC1..0x0EC2
    uint8_t flag_EC2;             // +0x0EC2
    uint8_t _reserved_0EC3[0x1C5]; // +0x0EC3..0x1088
    int32_t state_1088;           // +0x1088
    int32_t value_1090;           // +0x1090
    int32_t state_1098;           // +0x1098
    int32_t mode_10A0;            // +0x10A0
};
// clSceneManager - singleton at 0xEAEE6C.
struct clSceneManager {
    uint8_t _reserved_0000[0x10];  // +0x0000..0x0010
    int32_t state_counter;        // +0x0010  menu state counter/discriminator
    clScene *menu;            // +0x0014  active scene object
    uint8_t _reserved_0018[0xBC];  // +0x0018..0x00D4
    int32_t field_D4;             // +0x00D4
    uint8_t field_D8;             // +0x00D8
    uint8_t field_D9;             // +0x00D9
    uint8_t _reserved_00DA[0x2];   // +0x00DA..0x00DC
    uint32_t field_DC;            // +0x00DC
    uint32_t field_E0;            // +0x00E0
};
// One node of the draw tree: a polymorphic object driven through its vtable.
struct DrawNode {
    uint32_t vtable;             // +0x0000
};
// sprintf-family helper: writes into the buffer passed in EDX, format is the
// first stack argument, the remaining stack words are the varargs.
int FormatString(char *buffer, const char *format, ...); // 0x00607A30
extern const char g_stepFormat[];   // 0x009F4988  "step:%d"
extern uint8_t *g_cardMenuTask;     // 0x00EC3734  card menu task configured on state changes
void *ConstructCardScene(void *object);  // 0x007D5730  constructor of the 0xC8-byte child scene
void SceneObjectCommand(void *sceneObject, int arg); // 0x0078C9A0 (object in EDI)
void CopyFixedString(void *dst, const void *src);     // 0x0081EA60 (length in EDX)
void RaiseSelector(uint32_t code, ...);    // 0x00830E90 (selector code in EAX, message on the stack)
void CheckMenuSelector(uint32_t selector); // 0x0069FCA0  validates 0..6, stores 0xE otherwise
int QueryNetworkSyncState();          // 0x0071D870  network sync state query
uint32_t CabinetStateValue(uint8_t *arcadeSys); // 0x006006D0 (argument in EAX)
