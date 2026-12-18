// ---------------------------------------------------------------------------
// ui_externs.h - out-of-chunk helpers used by the B19-ui-cont1 groups.
// Every entry carries its guest VA; tools/externals.tsv mirrors them for the
// self-check's name -> VA resolution.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

namespace mkdx {

// MSVCR100 vsprintf_s wrapper: formats a va_list into a 64-byte buffer
// (destination in EDX, format and va_list on the stack).
void vsprintf_s_64_wrapper(char *buffer, const char *format, const char *args); // 0x0075F540

// Appends a label record (x in ECX, y in EDX, text and params on the stack).
void screen_label_append(int32_t x, int32_t y, const char *text, int32_t param,
                         float r, float g, float b, float a); // 0x00849910

// CRT GS cookie check (cookie in ECX).
void __security_check_cookie(uint32_t cookie);                    // 0x008C68A1

// Input-lock predicate; the ready flag arrives in EAX (custom ABI).
bool player_input_locked(uint32_t ready);                         // 0x006CAF80

// Out-of-chunk helpers reached by the demo-task slots.
void *ConstructProductCamera(void *memory);                       // 0x0061FA10
void stl_runtime_insert();                                       // 0x00405100
void stl_list_append(void *object);                              // 0x00405660

// Menu object helpers (out of chunk).
void menu_alloc(void *memory, int flag);                         // 0x007E89D0
void clMenuAnimationBase_vtable_init(void *object);             // 0x007A9BA0

// Sequence helper constructors (out of chunk).
void *ConstructCloneCourseSelectObject(void *memory);            // 0x007DBFF0

// Shift-JIS cancel message stored at 0x009F4F20.
extern const char kCloneChallengeCancelText[];

} // namespace mkdx
