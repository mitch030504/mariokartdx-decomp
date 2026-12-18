// ---------------------------------------------------------------------------
// msg_batch26.cpp - continuation B04-std (cont-msg12), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstring>
#include "mkdx/std/msg_batch26.h"
namespace mkdx {
    namespace stdx {
// @lift 00768AC0
// @this none   (free function; the objects are the 0x00EAEE5C singletons)
// @branches 6
// @indirect 1
void boot_reset_768AC0()
{
    msg_00000000000000000000_00605750();                   // 0x00605750
    uses_crt_0069EB90(g_bootEAEE5C);                        // 0x0069EB90, 0x00EAEE5C
    g_bootEAEE5C->_Byte26F4 = 0;                            // 0x00EAEE5C +0x26F4

    clXnContBase__member_006F3FB0(g_atEAEEB8);              // 0x006F3FB0, 0x00EAEEB8
    conquest_reward_helper_00675B00(
        *(void **)g_ptrEAEEC4);                             // 0x00675B00, 0x00EAEEC4
    (*(unsigned char **)g_ptrAAAC3C)[0x58] = 0;             // 0x00AAAC3C, two loads
    {
        void *inner = *(void **)((char *)g_ptrEAEE6C + 0x18); // 0x00EAEE6C +0x18
        if (inner != 0 && *(unsigned char *)((char *)inner + 0x184) == 0)
            memset_008C6F7E((char *)g_objectEC3738 + 0x20, 0, 0xD0);
    }

    if (g_resetEAEED0 != 0) {                               // 0x00EAEED0
        g_resetEAEED0->_Flag18 = 1;                         // +0x18
        if (g_resetEAEED0 != 0)
            g_resetEAEED0->_Vtbl0->_Slot0(g_resetEAEED0, 1);
    }
    g_resetEAEED0 = 0;                                      // 0x00EAEED0

    if (g_objEC2A00 != 0) {                                 // 0x00EC2A00
        g_bootEAEE5C->_Value8C = g_objEC2A00->_Word28;       // +0x28 -> +0x8C
        const char *text = msg_called_clallnetauthmanager_00462AF0(); // 0x00462AF0
        string_assign_404BA0(&g_bootEAEE5C->_Text38, text,
                             std::strlen(text));            // 0x00404BA0
    } else {
        g_bootEAEE5C->_Value8C = 9;                          // +0x8C
        string_assign_404BA0(&g_bootEAEE5C->_Text38, g_text9F5D2C, 4); // 0x00404BA0
    }
}
    }
}
