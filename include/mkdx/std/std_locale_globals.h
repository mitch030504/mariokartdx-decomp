#pragma once
// ---------------------------------------------------------------------------
// std_locale_globals.h - the process-wide locale pointer and its lazy
// initialisation flag (B04-std).
// ---------------------------------------------------------------------------
#include <cstdint>
namespace mkdx {
    namespace stdx {
// 0x008B3053 - one-shot atexit callback registered on first use.
void locale_atexit();
extern void *g_globalLocale_AAA5A0;            // 0x00AAA5A0
extern uint8_t g_globalLocaleInit_AAA5C5;      // 0x00AAA5C5
// 0x008B5C99 - CRT atexit.
int crt_atexit(void *function);
void set_global_locale(void *value);
void delete_global_locale(void **slot);
    }
}
