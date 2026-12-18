#pragma once
// clNBGPHeaderDecorder - NBGP packet-header decoder (symbol-map class,
// 1 function). No field layout is visible in its only body, so the class is
// declared empty.
#include <stdint.h>
namespace mkdx {
    namespace net {
class clNBGPHeaderDecorder {
public:
    // 0x00849410 - indirect-dispatch-table entry; returns 0.
    int DecodeHeaderStub(uint32_t arg0, uint32_t arg1);
};
    }
}
