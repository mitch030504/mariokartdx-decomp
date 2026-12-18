// ---------------------------------------------------------------------------
// msg_batch81.cpp - continuation B04-std (cont-msg17), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch81.h"
namespace mkdx {
    namespace stdx {
// The 0x18-byte string temporary used three times on the stack.
struct TmpString81 {
    char _Buf0[0x10];                                        // +0x00
    std::uint32_t _Size10;                                   // +0x10
    std::uint32_t _Cap14;                                    // +0x14
};
// @lift 004B9C80
// @this edi
// @class MsgObject81
// @extra 0x0   (offset 0 is written without an explicit +0x0)
// @branches 4
// @indirect 3
MsgObject81 *construct_004B9C80(MsgObject81 *self)
{
    self->_Field1C = 0;                                      // 004B9CAF
    self->_Field20 = 0;                                      // 004B9CB2
    self->_Field00 = 0;                                      // 004B9CB5
    self->_Field04 = 0;                                      // 004B9CB7
    self->_Field08 = 0;                                      // 004B9CBA
    self->_Byte10 = 0;                                       // 004B9CBD
    self->_Field14 = 0;                                      // 004B9CC1
    self->_Field18 = 0;                                      // 004B9CC4
    self->_Field28 = 0;                                      // 004B9CC7

    MsgAlloc81 *alloc = static_cast<MsgAlloc81 *>(operator_new(0x18)); // 004B9CCF
    if (alloc != 0) {                                        // 004B9CD9
        alloc->_Field0 = 0;                                  // 004B9CDB
        alloc->_Field4 = 0;                                  // 004B9CDD
        alloc->_Byte8 = 0;                                   // 004B9CE0
        alloc->_FieldC = 0;                                  // 004B9CE4
        alloc->_Field14 = 0;                                 // 004B9CE7
    }
    self->_Ptr2C = alloc;                                    // 004B9CEE
    self->_Field30 = 0;                                      // 004B9CF1
    self->_Field34 = 0;                                      // 004B9CF4
    self->_Byte38 = 0;                                       // 004B9CF7
    self->_StrCap50 = 0xF;                                   // 004B9CFB
    self->_StrSize4C = 0;                                    // 004B9D02
    self->_StrBuf3C[0] = 0;                                  // 004B9D05

    TmpString81 tmp1;                                        // [ebp-0x64]
    TmpString81 tmp2;                                        // [ebp-0x48]
    TmpString81 tmp3;                                        // [ebp-0x2C]
    tmp3._Cap14 = 0xF;                                        // 004B9D17 area (init before the calls)
    tmp3._Size10 = 0;                                        // 004B9D17 area
    tmp3._Buf0[0] = 0;                                       // 004B9D17 area

    void *r1 = helper_428F40(&tmp1, g_ptrA953D8, g_text99C75C); // 004B9D1B
    void *r2 = helper_429020(r1, g_text9B3D3C);               // 004B9D2D: edx = 0x9B3D3C
    void *r3 = helper_429020(r2, g_table99A794[g_indexEAEC58]); // 004B9D47
    string_assign_404690(&self->_StrBuf3C, r3);               // 004B9D57: ecx = edi + 0x3C

    // The three temporaries are destroyed in reverse order.
    if (tmp3._Cap14 >= 0x10) {                               // 004B9D6A
        --g_liveBlockCount;                                 // 004B9D6F
        g_opDelete(*reinterpret_cast<void **>(tmp3._Buf0));  // 004B9D76: call [0x943480]
    }
    tmp3._Cap14 = 0xF;                                       // 004B9D7B
    tmp3._Size10 = 0;                                        // 004B9D82
    tmp3._Buf0[0] = 0;                                       // 004B9D89
    if (tmp2._Cap14 >= 0x10) {                               // 004B9D90
        --g_liveBlockCount;                                 // 004B9D95
        g_opDelete(*reinterpret_cast<void **>(tmp2._Buf0));  // 004B9D9C
    }
    tmp2._Cap14 = 0xF;                                       // 004B9DA1
    tmp2._Size10 = 0;                                        // 004B9DA8
    tmp2._Buf0[0] = 0;                                       // 004B9DAF
    if (tmp1._Cap14 >= 0x10) {                               // 004B9DB6
        --g_liveBlockCount;                                 // 004B9DBB
        g_opDelete(*reinterpret_cast<void **>(tmp1._Buf0));  // 004B9DC2
    }
    tmp1._Cap14 = 0xF;                                       // 004B9DC7 area
    tmp1._Size10 = 0;
    tmp1._Buf0[0] = 0;
    __security_check_cookie();                               // 004B9DDB (scaffolding)
    return self;                                            // 004B9DC7: eax = edi
}
    }
}
