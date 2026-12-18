// ---------------------------------------------------------------------------
// logic_error.h - the guest's std::logic_error (corpus: RTTI std::logic_error,
// vtable 0x00944630, 2 slots, base std::exception)
// ---------------------------------------------------------------------------
#pragma once

namespace mkdx {
namespace stlx {

// std::exception layout: vtable +0x00, message pointer +0x04.
class exception {
public:
    virtual ~exception();                       // 0x008C6908
    virtual const char *what() const;

    const char *message;                        // +0x04
};

// 0x00944630, 2 slots.
class logic_error : public exception {
public:
    logic_error(const char *message);           // 0x008B2BA9
    virtual ~logic_error();                     // 0x008B2CC0 deleting
};

} // namespace stlx
} // namespace mkdx
