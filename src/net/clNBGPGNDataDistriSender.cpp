// clNBGPGNDataDistriSender - NBGP GN data-distribution sender.
#include "mkdx/net/clNBGPGNDataDistriSender.h"
#include <string.h>
#include <string.h>
namespace mkdx {
    namespace net {
// @lift 006F8E50
// @this ecx
// @class clNBGPGNDataDistriSender
// @branches 2
// @indirect 0
// @extra 0xC (payload base is a lea)
//
// `ret 8` (object + two stack arguments).
//   if (available < 0x800) return available - 0x800;
//   if (field_04 != 0xD) return 0;
//   memcpy(payload, src, 0x800); return 0x800;
int clNBGPGNDataDistriSender::ImportPayload(const void *src, int available)
{
    if (available < 0x800)
        return available - 0x800;
    if (field_04 != 0xD)
        return 0;
    memcpy(payload, src, 0x800);
    return 0x800;
}
// @lift 006F8E90
// @this ecx
// @class clNBGPGNDataDistriSender
// @branches 2
// @indirect 0
// @extra 0xC (payload base is a lea)
//
// `ret 8`: same guard with the copy reversed.
int clNBGPGNDataDistriSender::ExportPayload(void *dst, int available)
{
    if (available < 0x800)
        return available - 0x800;
    if (field_04 != 0xD)
        return 0;
    memcpy(dst, payload, 0x800);
    return 0x800;
}
// @lift 006F8ED0
// @class clNBGPGNDataDistriSender
// @branches 0
// @indirect 0
//
// Returns the payload size 0x800; ECX is unused.
int clNBGPGNDataDistriSender::PayloadSize()
{
    return 0x800;
}
void gn_frame_parser_006F83F0(uint32_t arg);              // externals: 0x006F83F0
void *operator_new(uint32_t size);                        // externals: 0x00830CA0
void *clTaskBase__vtable_init_006FC100(void *object);     // externals: 0x006FC100
void clDataDistributeContoller__member_006FBAF0(uint32_t arg0, void *slot,
                                               void *arg1);  // externals: 0x006FBAF0
bool lan_slot_active_predicate();                          // externals: 0x0071D700
// Local frame built by gn_frame_parser_006F83F0 for the 0x9ED740 object.
struct SenderFrame {
    uint32_t vtable;  // 0x009ED740
    int32_t status;   // -1
    uint32_t a2;
    uint32_t a3;
    uint32_t a4;
    uint32_t a5;
    uint8_t b0;
    uint16_t w0;
    uint8_t b1;
};
// @lift 006FAC40
// @branches 0
// @indirect 0
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// `ret 0xC` (three stack arguments; this is not used). Zeroes a 0x7F0-byte
// buffer, builds a SenderFrame immediately before it, fills the frame from
// arg2 with gn_frame_parser_006F83F0, then calls Dispatch(arg0, &frame.a2).
void StoreSlot(void *object, int unused, uint32_t value)
{
    (void)unused;
    struct {
        SenderFrame frame;
        uint8_t buffer[0x7F0];
    } local;
    memset(local.buffer, 0, sizeof(local.buffer));
    local.frame.vtable = 0x009ED740;
    local.frame.status = -1;
    local.frame.a2 = 0;
    local.frame.a3 = 0;
    local.frame.a4 = 0;
    local.frame.a5 = 0;
    local.frame.b0 = 0;
    local.frame.w0 = 0;
    local.frame.b1 = 0;
    gn_frame_parser_006F83F0(value);
    reinterpret_cast<clNBGPGNDataDistriSender *>(object)->Dispatch(object,
                                                                   &local.frame.a2);
}
// @lift 006FC6C0
// @class clNBGPGNDataDistriSender
// @branches 5
// @indirect 0
//
// Two stack arguments; ECX is not used as this. arg0 = [ebp+8],
// arg1 = [ebp+0xC]. When lan_slot_active_predicate() is false: nothing.
// Otherwise it lazily builds the 0x40-byte slot pool at g_slotPool (0xEAEED0):
// operator new then clTaskBase__vtable_init_006FC100. It then scans the two
// pool entries at pool+0x38; when entry[i]+0x89C equals the byte at
// arg1+0xC it calls clDataDistributeContoller__member_006FBAF0 with arg0 in
// EAX, the entry as receiver and arg1 on the stack, and returns.
void clNBGPGNDataDistriSender::Dispatch(void *object, void *frame)
{
    if (!lan_slot_active_predicate())
        return;
    uint8_t *pool = static_cast<uint8_t *>(g_slotPool);
    if (pool == nullptr) {
        void *obj = operator_new(0x40);
        pool = obj ? static_cast<uint8_t *>(clTaskBase__vtable_init_006FC100(obj))
                   : nullptr;
        g_slotPool = pool;
    }
    uint8_t wanted = *reinterpret_cast<uint8_t *>(static_cast<uint8_t *>(frame) + 0xC);
    for (int i = 0; i < 2; ++i) {
        uint32_t entry = *reinterpret_cast<uint32_t *>(pool + 0x38 + i * 4);
        if (*reinterpret_cast<uint32_t *>(entry + 0x89C) == wanted) {
            clDataDistributeContoller__member_006FBAF0(
                reinterpret_cast<uint32_t>(object),
                *reinterpret_cast<void **>(pool + 0x38 + i * 4), frame);
            return;
        }
    }
}
    }
}
