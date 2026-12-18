#pragma once
#include "std_common.h"
namespace mkdx {
    namespace stdx {
struct basic_iostream;   // MSVC std::basic_iostream<char>
void basic_iostream_vtable_init(void *self);
void *basic_iostream_deleting_dtor(void *self, unsigned int flags);
    }
}
