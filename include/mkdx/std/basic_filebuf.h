#pragma once
#include "std_common.h"
#include "basic_streambuf.h"
namespace mkdx {
    namespace stdx {
// std::basic_filebuf<char, std::char_traits<char>>
//   RTTI: .?AV?$basic_filebuf@DU?$char_traits@D@std@@@std@@
//   vtable 0x0094486C; derives from basic_streambuf<char> (vtable 0x0094482C).
// Only the members touched by this group's lifts are declared; each role is
// exactly what the lift shows and nothing more.
struct basic_filebuf : basic_streambuf {
    std::int32_t state44;    // +0x44  state word; the putc slot is used only when zero
    char backupChar;         // +0x48  one-byte backup slot; its address is compared with the get pointer
    void *myFile;            // +0x54  FILE* handle handed to the CRT slots
};
// CRT dispatch slots (function pointers stored in .rdata, called indirectly).
// The callees of 0x009434EC/0x009434F0 are not established; 0x009434E0 is
// LIKELY fputc (args: character, FILE*) and 0x0094350C LIKELY fflush (one
// FILE* arg, result tested for < 0).
extern void (*g_fileCloseA)(void *);        // 0x009434EC
extern void (*g_fileCloseB)(void *);        // 0x009434F0
extern int (*g_filePutc)(int, void *);      // 0x009434E0
extern int (*g_fileFlush)(void *);          // 0x0094350C
// 0x00428B90 - get-area/backup-character fixup called after storing backupChar.
extern void std_set_back_00428B90(void *self);
// This group.
void basic_filebuf_dtor(basic_filebuf *self);             // 0x00427A70
void basic_filebuf_dtor_base(basic_filebuf *self);        // 0x00427A80
int basic_filebuf_pbackfail(basic_filebuf *self, int c);  // 0x00427C80
int basic_filebuf_sgetc(basic_filebuf *self);             // 0x00427D10
int basic_filebuf_sync(basic_filebuf *self);              // 0x004281C0
    }
}
