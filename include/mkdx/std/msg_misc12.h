#pragma once
// ---------------------------------------------------------------------------
// msg_misc12.h - msg shapes of the cont-msg8 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "msg_misc10.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
class Target70;
class GroundNode;
class NodeOwner;
class ChainObj;
class SlotOwner;
class Iface;
// ---------------------------------------------------------------------------
// 007AC6A0: a message state whose interface at +0x64 receives slot-5 calls,
// whose +0x14 sub-object holds a target at +0x70, and whose +0x90 sub-object
// holds the name buffer at +0x40.  The target has a vtable (slot +0x24) and a
// record array at +0x1C (stride 0x14: pointer + four floats).
// ---------------------------------------------------------------------------
class Sub14A {
public:
    char _Reserved0[0x70];
    class Target70 *_Sub70;                       // +0x70
};
class Record14QR {
public:
    void *_Ptr0;                                 // +0x00
    float _F4;                                   // +0x04
    float _F8;                                   // +0x08
    float _FC;                                   // +0x0C
    float _F10;                                  // +0x10
};
class Target70 {
public:
    Vtbl24 *_Vtbl0;                              // +0x00
    char _Reserved4[0x1C - 0x04];
    Record14QR *_Records1C;                      // +0x1C
};
class MsgStateAC {
public:
    char _Reserved0[0x14];
    Sub14A *_Sub14;                              // +0x14
    char _Reserved18[0x64 - 0x18];
    PopupInterface7 _Interface64;                // +0x64
    char _Reserved68[0x90 - 0x68];
    NameOwner7 *_NameOwner90;                    // +0x90
    char _Reserved94[0xA0 - 0x94];
    unsigned char _ByteA0;                       // +0xA0
};
// ---------------------------------------------------------------------------
// 0085FC70: recursive search over a node array (element stride 0x2F0).  Each
// element has the field at +0x48 tested by the callback at 0x943434, a child
// count at +0x58 and a child array at +0x5C.  A match stores the element base
// pointer into out[index]; otherwise children with a positive count are
// searched with the same arguments.
// ---------------------------------------------------------------------------
class SfxNode {
public:
    char _Reserved0[0x48];
    std::uint32_t _Field48;                      // +0x48
    char _Reserved4C[0x58 - 0x4C];
    std::int32_t _Count58;                       // +0x58
    SfxNode *_Array5C;                           // +0x5C
};
extern int (*g_match943434)(const void *field, const void *key); // 0x00943434
// ---------------------------------------------------------------------------
// 00612A60: fills four 0x50-byte entries at this+0x2C4.  For each entry the
// chain object reached from [this+0x38]->+0x04->+0x0C supplies a slot owner at
// +0x894 (first word) and, when get_chain() reports a non-zero +0x898, at
// +0x898 (second word).  Each slot owner has an interface pointer at +0x108;
// when non-null its vtable slot +0x5C is called with one of the four label
// addresses at 0x9BB540/0x9BB54C/0x9BB514/0x9BB508, otherwise the word is -1.
// The this pointer arrives in eax and is not kept in a single register.
// ---------------------------------------------------------------------------
class GroundEntry {
public:
    std::uint32_t _Result0;                       // +0x00
    std::uint32_t _Result4;                       // +0x04
    char _Reserved8[0x50 - 0x08];
};
class GroundOwner {
public:
    char _Reserved0[0x38];
    GroundNode *_Node38;                         // +0x38
    char _Reserved3C[0x2C4 - 0x3C];
    GroundEntry *_Entries2C4;                    // +0x2C4
};
class GroundNode {
public:
    char _Reserved0[4];
    NodeOwner *_Owner4;                          // +0x04
};
class NodeOwner {
public:
    char _Reserved0[0xC];
    ChainObj *_ChainC;                           // +0x0C
};
class SlotOwner {
public:
    char _Reserved0[0x108];
    Iface **_Obj108;                             // +0x108
};
class ChainObj {
public:
    char _Reserved0[0x894];
    SlotOwner *_Sub894;                          // +0x894
    SlotOwner *_Sub898;                          // +0x898
};
struct IfaceVtbl {
    void *_Reserved0[0x17];                       // slots 0..0x16
    std::uint32_t (*_Slot5C)(Iface *self,
                             const void *arg);   // +0x5C
};
class Iface {
public:
    IfaceVtbl *_Vtbl0;                           // +0x00
};
extern const char g_label9BB540[];                // 0x009BB540
extern const char g_label9BB54C[];                // 0x009BB54C
extern const char g_label9BB514[];                // 0x009BB514
extern const char g_label9BB508[];                // 0x009BB508
// 0x006770B0 - chain accessor (symbol get_chain_006770B0); returns the chain.
ChainObj *get_chain(GroundNode *node);
// ---------------------------------------------------------------------------
// Callees.
// ---------------------------------------------------------------------------
// 0x004032E0 - partition/symbol name record20_rgba_append; the owner arrives
// in eax and the two stack arguments are the format and the value.
void record20_rgba_append(void *owner, const void *format, const void *value);
// ---------------------------------------------------------------------------
// Functions.
// ---------------------------------------------------------------------------
// 007FD660: popup window configuration (partition name
// msg_popup_atrco_window_swtex01_007FD660).  this+0xC04 is the popup context
// (reused from MsgState7).  It first appends name-owner buffer + 0xB4 to the
// 0x9FA928 format, then issues six slot-5 calls on the interface embedded at
// owner+0x58.
void popup_configure_7FD660(MsgState7 *self);
void popup_configure_7FE0C0(MsgState7 *self);
void popup_get_qr_swtex_panel(MsgStateAC *self, std::uint32_t index);
void find_children(SfxNode *node, void *key, std::uint32_t index,
                   SfxNode **out);
void ground_fill_entries(GroundOwner *self);
    }
}
#pragma pack(pop)
