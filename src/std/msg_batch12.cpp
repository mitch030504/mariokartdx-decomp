// ---------------------------------------------------------------------------
// msg_batch12.cpp - msg slice of the cont-msg8 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "mkdx/std/msg_misc12.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Popup window configuration.  The lift reloads [this+0xC04] before every
// step, then [ctx+0x44] for the interface owner:
//  - name-owner buffer (ctx+0x4C -> +0x40) + 0xB4 is appended to the
//    0x9FA928 format by 0x4032E0 (record20_rgba_append, owner in eax);
//  - six slot-5 interface calls with (magic, flag):
//    0x4E81DD6D/1, 0x4339F01B/0, 0xAB2F97A5/1, 0x3CF36FA3/1, 0x87058538/1,
//    0xA2367105/0.
// @lift 007FD660
// @this esi   (moved from ecx by the prologue)
// @class MsgState7
// @branches 0
// @indirect 6
void popup_configure_7FD660(MsgState7 *self)
{
    record20_rgba_append(self->_SubC04->_InterfaceOwner44,     // +0xC04, +0x44
                         g_popupFormat,                        // 0x009FA928
                         static_cast<char *>(
                             self->_SubC04->_NameOwner4C->_Buf40) + 0xB4); // +0x4C, +0x40
    self->_SubC04->_InterfaceOwner44->_Interface58._Slot5(0x4E81DD6D, 1);
    self->_SubC04->_InterfaceOwner44->_Interface58._Slot5(0x4339F01B, 0);
    self->_SubC04->_InterfaceOwner44->_Interface58._Slot5(0xAB2F97A5, 1);
    self->_SubC04->_InterfaceOwner44->_Interface58._Slot5(0x3CF36FA3, 1);
    self->_SubC04->_InterfaceOwner44->_Interface58._Slot5(0x87058538, 1);
    self->_SubC04->_InterfaceOwner44->_Interface58._Slot5(0xA2367105, 0);
}
// ---------------------------------------------------------------------------
// Same configuration as 007FD660 but the name-owner buffer offset is 0x1B8
// (the six slot-5 calls are identical, verified from this lift).
// @lift 007FE0C0
// @this esi   (moved from ecx by the prologue)
// @class MsgState7
// @branches 0
// @indirect 6
void popup_configure_7FE0C0(MsgState7 *self)
{
    record20_rgba_append(self->_SubC04->_InterfaceOwner44,     // +0xC04, +0x44
                         g_popupFormat,                        // 0x009FA928
                         static_cast<char *>(
                             self->_SubC04->_NameOwner4C->_Buf40) + 0x1B8); // +0x4C, +0x40
    self->_SubC04->_InterfaceOwner44->_Interface58._Slot5(0x4E81DD6D, 1);
    self->_SubC04->_InterfaceOwner44->_Interface58._Slot5(0x4339F01B, 0);
    self->_SubC04->_InterfaceOwner44->_Interface58._Slot5(0xAB2F97A5, 1);
    self->_SubC04->_InterfaceOwner44->_Interface58._Slot5(0x3CF36FA3, 1);
    self->_SubC04->_InterfaceOwner44->_Interface58._Slot5(0x87058538, 1);
    self->_SubC04->_InterfaceOwner44->_Interface58._Slot5(0xA2367105, 0);
}
// ---------------------------------------------------------------------------
// QR swtex panel record.  When the +0xA0 byte is clear the interface at
// +0x64 gets slot 5 with (0xA37071E2, arg), where the lift's
// neg/sbb/and 0xFFFFFFF5/add 0xC computes arg = 0xC when index == 0x18 and 1
// otherwise.  It then builds a 0x14-byte record at
// target->_Records1C[slot24(target, 0x9F64C0)] = {element, 0.0f, 0.0f, 1.0f,
// 1.0f}, where element = nameBuffer + index * 0x14 and the target is
// [this+0x14]->+0x70.  The x87 stores go through stack temps in the lift's
// order (0, 0, 1, 1).
// @lift 007AC6A0
// @this esi   (moved from ecx by the prologue)
// @class MsgStateAC
// @delegated 0x1C   (target record array; esi is reloaded with the target)
// @branches 2
// @indirect 2
void popup_get_qr_swtex_panel(MsgStateAC *self, std::uint32_t index)
{
    if (self->_ByteA0 == 0) {                                  // +0xA0
        std::uint32_t slotArg = (index == 0x18) ? 0xCu : 1u;   // neg/sbb/and/add idiom
        self->_Interface64._Slot5(0xA37071E2, slotArg);        // +0x64, vtable +0x14
    }
    float f0 = 0.0f;                                          // [ebp-0x10]
    float f1 = 0.0f;                                          // [ebp-0x0C]
    float f2 = 1.0f;                                          // [ebp-0x08]
    float f3 = 1.0f;                                          // [ebp-0x04]
    Target70 *target = self->_Sub14->_Sub70;                   // +0x14, +0x70
    char *element = static_cast<char *>(
        self->_NameOwner90->_Buf40) + index * 0x14;           // +0x90, +0x40
    if (target) {
        std::uint32_t slot = target->_Vtbl0->slot24(
            target, const_cast<char *>(g_str9F64C0));           // 0x009F64C0
        Record14QR *rec = &target->_Records1C[slot];           // +0x1C, stride 0x14
        rec->_Ptr0 = element;
        rec->_F4 = f0;
        rec->_F8 = f1;
        rec->_FC = f2;
        rec->_F10 = f3;
    }
}
// ---------------------------------------------------------------------------
// Recursive node search.  The loop walks [node+0x58] elements of stride 0x2F0
// starting at [node+0x5C]; the callback at 0x943434 receives (element+0x48,
// key) and a non-zero result stores the element base pointer into out[index].
// Elements with a positive child count are searched recursively with the same
// arguments (the ecx `this` is only forwarded, never dereferenced).
// @lift 0085FC70
// @this none   (free function; ecx is saved and forwarded to the recursion)
// @branches 5
// @indirect 1
void find_children(SfxNode *node, void *key, std::uint32_t index,
                   SfxNode **out)
{
    if (!node)
        return;
    if (node->_Count58 <= 0)                                   // signed jle
        return;
    std::int32_t offset = 0;
    for (std::int32_t i = 0; i < node->_Count58; ++i, offset += 0x2F0) {
        SfxNode *child = reinterpret_cast<SfxNode *>(
            reinterpret_cast<char *>(node->_Array5C) + offset); // +0x5C
        if (g_match943434(&child->_Field48, key) != 0) {        // +0x48, 0x00943434
            out[index] = child;
            return;
        }
        if (child->_Count58 > 0)                               // +0x58
            find_children(child, key, index, out);
    }
}
// ---------------------------------------------------------------------------
// Ground entry fill.  The four label addresses are stored in a stack array
// before the loop; the loop reloads the chain from [node+0x04]->+0x0C each
// time.  The first interface word is written unconditionally, the second only
// when get_chain(node)->+0x898 is non-zero.  A null interface leaves -1.
// @lift 00612A60
// @this none   (the this pointer arrives in eax; eax is then reused as scratch)
// @branches 4
// @indirect 2
void ground_fill_entries(GroundOwner *self)
{
    GroundNode *node = self->_Node38;                          // +0x38
    const char *labels[4] = {g_label9BB540, g_label9BB54C,
                            g_label9BB514, g_label9BB508};
    GroundEntry *entry = self->_Entries2C4;                    // +0x2C4
    for (std::int32_t i = 0; i < 4; ++i, ++entry) {             // stride 0x50
        Iface *iface = *node->_Owner4->_ChainC->_Sub894->_Obj108; // +0x894, +0x108
        std::uint32_t result;
        if (iface) {                                          // [ecx]
            result = iface->_Vtbl0->_Slot5C(iface, labels[i]); // vtable +0x5C
        } else {
            result = 0xFFFFFFFFu;                              // or eax, -1
        }
        entry->_Result0 = result;
        ChainObj *chain = get_chain(node);                     // 0x006770B0
        if (chain->_Sub898 != 0) {                              // +0x898
            Iface *iface2 = *node->_Owner4->_ChainC->_Sub898->_Obj108;
            std::uint32_t result2;
            if (iface2) {
                result2 = iface2->_Vtbl0->_Slot5C(iface2, labels[i]);
            } else {
                result2 = 0xFFFFFFFFu;
            }
            entry->_Result4 = result2;
        }
    }
}
    }
}
