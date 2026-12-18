// ---------------------------------------------------------------------------
// clTestModeMenuICCheck.cpp - TestMode menu check object members.
//
// Reconstructed in chunk 3: the input-code mapper, the state predicate, the
// sub-object initialiser and the card-state gate. The very large slot 2
// (0x00818E70) and the 0x006FDC10 helper are recorded as deferred in
// REPORT.md.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTestModeMenuICCheck.h"
namespace mkdx {
void *g_screenRoot;                    // 0x00EC29C0
// 0x006A0CB0 - maps an input code: 0x200 -> 0, 0x800 -> 1, other non-zero
// -> 2, zero -> 3 (neg/sbb/add sequence).
// @lift 006A0CB0
// @this none
// @class clTestModeMenuICCheck
// @branches 2
// @indirect 0
int32_t MapInputCode(int32_t code)
{
    if (code == 0x200)
        return 0;
    if (code == 0x800)
        return 1;
    int32_t nonzero = code != 0 ? -1 : 0;   // neg + sbb eax, eax
    return nonzero + 3;
}
// 0x00818DC0 - true when either (+0xEC set and +0xE4 == 0xFFFFFED3) or
// (+0x14 set and +0x10 == 0xFFFFFED3).
// @lift 00818DC0
// @this eax   (custom ABI: object arrives in eax)
// @class clTestModeMenuICCheck
// @branches 4
// @indirect 0
bool clTestModeMenuICCheck::CheckState()
{
    if (fieldEC != 0 && fieldE4 == static_cast<int32_t>(0xFFFFFED3)) // +0xEC, +0xE4
        return true;
    if (field14 != 0 && field10 == static_cast<int32_t>(0xFFFFFED3)) // +0x14, +0x10
        return true;
    return false;
}
void InitSubObject(TestModeSubObject *object);            // 0x00807100 (object in ECX, also pushed)
void ApplySubObjectDelay(TestModeSubObject *object, int32_t value); // 0x00807290 (object in EAX)
// 0x00818DF0 - initialises the sub-object at +0x04: computes width/26 from the
// global screen object, stores the layout words at +0x10..+0x44 and resets the
// counters.
// @lift 00818DF0
// @this esi   (esi = ecx at entry)
// @class clTestModeMenuICCheck
// @branches 0
// @indirect 0
void clTestModeMenuICCheck::Init()
{
    int32_t extent = *reinterpret_cast<int32_t *>(
        static_cast<uint8_t *>(g_screenRoot) + 0x04);      // 0x00EC29C0 +0x04
    TestModeSubObject *sub = field04;                      // +0x04
    InitSubObject(sub);                                    // 0x00807100
    // signed magic division by 26 (0x4EC4EC4F, sar 3, sign fixup, sar 1)
    int32_t edx = static_cast<int32_t>(
        (static_cast<int64_t>(static_cast<int32_t>(0x4EC4EC4F)) * extent) >> 32);
    edx >>= 3;
    int32_t eax = edx;
    eax = static_cast<int32_t>(static_cast<uint32_t>(eax) >> 31);
    eax += edx;
    int32_t sign = eax >> 31;
    eax -= sign;
    eax >>= 1;
    sub->field04 = eax;               // +0x04 of the sub-object
    sub->field08 = 2;                 // +0x08
    ApplySubObjectDelay(sub, 0xFA);    // 0x00807290
    field1C = 0;                       // +0x1C
    field20 = 0;                       // +0x20
    field2C = 3;                       // +0x2C
    field3C = 3;                       // +0x3C
    field30 = 2;                       // +0x30
    field34 = 2;                       // +0x34
    field38 = 2;                       // +0x38
    field24 = 2;                       // +0x24
    field10 = 1;                       // +0x10
    field28 = 1;                       // +0x28
    field14 = 0;                       // +0x14
    field18 = 0;                       // +0x18
    field44 = 0;                       // +0x44
}
// 0x0082A6F0 - card-state gate: [0xEC3738] (g_cardState), when its +0xFC
// count is below 2, its +0xF0 field becomes 10.
// @lift 0082A6F0
// @this none
// @class clTestModeMenuICCheck
// @branches 1
// @indirect 0
void UpdateCardStateGate()
{
    struct CardStateFields {
        uint8_t pad00[0xF0];           // +0x00
        int32_t fieldF0;               // +0xF0
        uint8_t padF4[0x08];           // +0xF4
        int32_t fieldFC;               // +0xFC
    };
    CardStateFields *card = static_cast<CardStateFields *>(g_cardState); // 0x00EC3738
    if (card->fieldFC < 2)              // signed compare
        card->fieldF0 = 10;
}
// 0x00818D90 - resets the card-state +0xFC counter; when both +0x00 and
// +0x04 are zero it sets +0xF0 to 8 and +0xF4 to 0.
// @lift 00818D90
// @this none
// @class clTestModeMenuICCheck
// @branches 2
// @indirect 0
void clTestModeMenuICCheck::UpdateCardState()
{
    CardStateFields *card = static_cast<CardStateFields *>(g_cardState); // 0x00EC3738
    card->fieldFC = 0;                // +0xFC
    if (card->field00 != 0 || card->field04 != 0)
        return;
    card->fieldF0 = 8;                // +0xF0
    card->fieldF4 = 0;                // +0xF4
}
}
