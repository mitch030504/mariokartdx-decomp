#pragma once
#include "std_common.h"
#include "basic_streambuf.h"
namespace mkdx {
    namespace stdx {
// Out-of-batch / later-in-group helpers.
extern float helper_num_get_008B5CF6(int a, int b, int c, int d); // 0x008B5CF6
// This group.
float helper_num_get_008B3A84(int a, int b, int c, int d);        // 0x008B3A84
void *helper_num_get_00429700(basic_streambuf *self, void **out); // 0x00429700
    }
}
