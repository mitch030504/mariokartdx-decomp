#pragma once
#include "std_common.h"
namespace mkdx {
    namespace stdx {
struct basic_istringstream;   // MSVC std::basic_istringstream<char>
void basic_istringstream_vtable_init(void *self);
    }
}
