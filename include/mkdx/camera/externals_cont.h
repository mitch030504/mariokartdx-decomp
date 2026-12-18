// ---------------------------------------------------------------------------
// externals_cont.h - declarations of in-batch helpers that the continuation
// pass calls before they are reconstructed themselves. Every entry is listed
// in tools/externals.tsv with its VA; they are replaced by real MAPPING names
// as their own reconstruction lands.
// ---------------------------------------------------------------------------
#pragma once
#include "Common.h"
#include "clCamera.h"
namespace mkdx {
bool Sub_0042D750(void *self);            // 0x0042D750
void Sub_0042DBE0(void *self);            // 0x0042DBE0
void Sub_0042E880(void *self);            // 0x0042E880
void Sub_00830E90(void *arg);             // 0x00830E90 (EAX = 1 at the call)
void Sub_007A8F60();                      // 0x007A8F60
void Sub_007A8CF0(int arg);               // 0x007A8CF0 (this in ECX)
void Sub_007A8E70(int arg);               // 0x007A8E70 (this in ECX)
void Sub_007A90B0();                      // 0x007A90B0
void Sub_008F0B00();                      // 0x008F0B00 (returns in AL)
void Sub_008F0E60(int arg);               // 0x008F0E60
void Sub_008491B0(void *store);           // 0x008491B0
void *Sub_0084B5E0(int arg);              // 0x0084B5E0
void Sub_00849AB0(void *block);           // 0x00849AB0
void Sub_00410580(void *entry);           // 0x00410580
void Sub_0061C6D0(void *object);          // 0x0061C6D0
void Sub_0061EC60(void *object);          // 0x0061EC60
void Sub_008324F0(void *manager);         // 0x008324F0
void Sub_008326E0(void *node);            // 0x008326E0
void Sub_00405160(void *dst, void *src);  // 0x00405160
}
