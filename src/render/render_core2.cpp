// B12-render continuation, render group: general helpers.
#include <cstddef>
#include "mkdx/render/Common2.h"
namespace render {
// @lift 004032E0
// @this eax
// @class render::Record20Sink
// @delegated 0x4 0x8 0xC 0x10
// @branches 1
// @indirect 1
// @cc stdcall 2 (sink in EAX, notify arg at [ebp+8], record key at [ebp+0xC])
//
// Append one 20-byte record. The sink's +8 owner has a vtable object at +0x70;
// it is notified through slot +0x24 with the [ebp+8] argument, then the record
// selected by the key is written at records + key*20. Floats are (0,0,1,1).
void AppendRecord20(Record20Sink* sink, void* notifyArg, uint32_t key)
{
    Record20List* list = sink->records;                  // 0x004032EF +0x70
    if (!list)                                           // 0x004032FF je
        return;
    // [esi] + 0x24, called with the [ebp+8] argument.
    using NotifyFn = void (*)(Record20List*, void*);
    void** vtbl = *reinterpret_cast<void***>(list);
    reinterpret_cast<NotifyFn>(vtbl[0x24 / 4])(list, notifyArg);
    // Repurposed EAX: the record base is [esi+0x1C] + key*20.
    Record20* rec = reinterpret_cast<Record20*>(
        reinterpret_cast<uint8_t*>(list->records) + key * sizeof(Record20));
    rec->key = key;                                      // 0x0040331D
    rec->rgba0 = 0.0f;                                    // 0x00403322
    rec->rgba1 = 0.0f;                                    // 0x00403328
    rec->rgba2 = 1.0f;                                    // 0x0040332E
    rec->rgba3 = 1.0f;                                    // 0x00403331
}
// @lift 004C22B0
// @branches 3
// @indirect 0
// @cc custom: first range pointer in EAX, last in ECX, key pointer at [ebp+8]
//
// std::lower_bound-shaped float search: returns the first element that is not
// less than *key. The x87 compare (`fcompp`, `test ah,0x41`) sends only a
// strictly greater key element right; equal, less and unordered go left.
float* LowerBoundFloat(float* first, float* last, const float* key)
{
    std::ptrdiff_t count = last - first;                  // 0x004C22BD sar 2
    while (count > 0) {
        std::ptrdiff_t half = count / 2;                  // 0x004C22C9..CD
        if (*key > first[half]) {                         // 0x004C22D4 fcompp
            first += half + 1;                           // 0x004C22E2
            count -= half + 1;                           // 0x004C22E0/E6
        } else {
            count = half;                                // 0x004C22EA
        }
    }
    return first;                                        // 0x004C22F0
}
}
