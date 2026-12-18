#pragma once
#include "std_common.h"
namespace mkdx {
    namespace stdx {
struct basic_istream;   // MSVC std::basic_istream<char> (opaque so far)
void basic_istream_vtable_init(basic_istream *self);
    }
}
