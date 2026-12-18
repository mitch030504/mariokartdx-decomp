// ---------------------------------------------------------------------------
// amupdater.h - the AM update/status singleton ([0x00EC29FC]).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class amUpdaterStatus;
class amUpdaterConnection;
class amUpdaterLog;

class amUpdater {
public:
    const char *StatusText();           // 0x00803CE0

    u8 active;                          // +0x00
    u8 pad01[3];
    amUpdaterConnection *connection;    // +0x04
    u8 pad08[0x24];
    amUpdaterStatus *status;            // +0x2C
};

// Network connection object; only the vtable slot called at +0x28 is known.
class amUpdaterConnection {
public:
    virtual bool IsConnected();         // vtable +0x28 (slot 10)
    void *vtable;                       // +0x00
};

class amUpdaterStatus {
public:
    char *Text() { return (char *)this + 0x30; }
    u8 pad00[0x30];
};

// Log sink at [0x00EC2A10]: holds a std::string-like buffer at +0x1490.
class amUpdaterLog {
public:
    u8 pad00[0x1490];
    u8 debugText[0x18];                 // +0x1490
};

extern amUpdater *g_amUpdater;          // 0x00EC29FC
extern amUpdaterLog *g_amUpdaterLog;    // 0x00EC2A10

void LogEnabled(const void *message, int level);                  // 0x00830D10

} // namespace mkdx
