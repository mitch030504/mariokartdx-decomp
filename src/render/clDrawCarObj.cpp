// ---------------------------------------------------------------------------
// clDrawCarObj.cpp - car draw object (group clDrawCarObj) and the 0x1C-byte
// item it owns, plus the clDrawObj visibility predicate reached from it.
// ---------------------------------------------------------------------------
#include "mkdx/render/clDrawCarObj.h"
#include "mkdx/render/clDrawKartObj.h"
#include "mkdx/render/clDrawDriverObj.h"
#include "mkdx/render/GiantHelpers.h"
namespace xelib {
using mkdx::g_liveBlockCount;
using mkdx::g_free;
using mkdx::OperatorNew;
// In-batch functions of this group not reconstructed in this slice yet
// (declared as stubs; the mapping fragment records them).
// In-batch neighbours (some reconstructed in this slice).
bool CanDrawChild(void *child);                         // 0x00684AC0
void ApplyWeightToItem(clDrawCarItem *item, f32 weight); // 0x00676A80
// Out-of-batch neighbours.
void ReportLine(const char *module, s32 line, void *object); // 0x006785C0
void DispatchChildMethod(void *object);                // 0x00684F50
void ReportChildLine(void *object, const char *module, s32 line, s32 value); // 0x00678BD0
void LinkChildC(void *child);                                          // 0x006856A0
void *CreateDrawChild(s32 index);                       // 0x006811C0
void DrawDriverState(void *object);                     // 0x006780C0
void LinkChild(void *child, void *object);              // 0x00684B20
bool CarContextAcceptA(void *owner);                    // 0x00676DA0
void DrawCarState(void *object);                        // 0x00678180
void LinkChildB(void *child);                           // 0x00684BE0
bool CarContextAcceptB(void *owner);                    // 0x00676DE0
void ReportCarChild(void *owner);                       // 0x00676D40
bool CarContextAcceptC(void *owner);                    // 0x00676E30
void ConstructKartDrawObject(void *object, void *owner); // 0x006830A0
// CRT slots used by the allocation-failure paths (function pointers in the
// guest image; the exact CRT identities are not established beyond the call
// sequence: allocate, new-handler, two diagnostic reports).
void *(*g_debugAlloc)(std::size_t);           // 0x00943374
void (*g_newHandler)();                      // 0x0094365C
void (*g_reportAlloc)();                     // 0x009434CC
void (*g_reportAllocTail)();                 // 0x00943658
namespace {
void *DebugAlloc(std::size_t size)
{
    void *p = g_debugAlloc(size);
    if (p == nullptr) {
        g_newHandler();
        g_reportAlloc();
        g_reportAllocTail();
    }
    return p;
}
} // namespace
using mkdx::Memset;
// 0x007259A0 - giant constructor. Original ABI: this in ECX (moved to ESI);
// the SEH frame (fs:[0], 0x9196E0 scope table) and the /GS cookie are
// compiler scaffolding.
//
// Flow (lift addresses):
//   1. 7259E6..725A00: sub_00728740, a 0x2C-byte scratch block is cleared
//      (Memset) and default names are read from 0xEB8F88..0xEB8FE0.
//   2. 725A50..725AA0: first child: OperatorNew, clDrawCarObj construction
//      (0x00676C50), two interface registrations (0x00678BD0, 0x006856A0).
//   3. 725B24..725C00: 0x0071D700, 0x00674B30, 0x0071D700.
//   4. 725C18..725D30: scratch clear, two allocations, a 0x00676940 item,
//      two interface registrations - the same block as 2 with an item.
//   5. 725D88..7260B0: two more repetitions of the block (Memset, alloc,
//      car ctor, registrations), with 0x00606A80 and 0x00727100 between.
//   6. 726170..726CF0: further repetitions (0x0071D700, car ctor,
//      registrations) and 0x00410280.
//   7. 726D00..727180: tail: clears, the remaining registrations, epilogue.
//
// Multiplicities in the lift: OperatorNew x14, Memset x12, clDrawCarObj ctor
// x8, 0x00678BD0 x12, 0x006856A0 x12, 0x00676940 x4, 0x0071D700 x4,
// 0x00606A80 x2, 0x00410280 x2, 0x00674B30 / 0x00727100 / 0x00728740 /
// 0x007CE8F0 x1.
// @lift 007259A0
// @this esi
// @class clDrawCarObj
// @branches 190
// @indirect 29
// @delegated 0x4..0xC, 0x20, 0x3C..0x44, 0x4C, 0x64, 0x7F, 0x98, 0x378, 0x37C, 0x398, 0x39C, 0x3C8 (whole-object initialisation; individual members are not established beyond the cont-draw prefix)
// @delegatedGlobals 0xA57ABC, 0xEAF02C, 0x725B14, 0x725B52, 0x725B5A, 0x725BB8, 0x725C15, 0x725C41, 0x725D88, 0x725FFB, 0x726384, 0x726504, 0x72693F, 0x7270C0, 0x7270E4, 0x727D20, 0x727D60, 0x727DA0, 0x727E60, 0x728480, 0x9196E0, 0x943374, 0x9434CC, 0x943658, 0x94365C, 0x995C70, 0x9BEF88, 0xA10168, 0xA10178, 0xA178A0, 0xA178A8, 0xA7ADB4, 0xA7AF18, 0xEAB8A0, 0xEAEDA8, 0xEAEDBC, 0xEAEE5C, 0xEAEEA4, 0xEAEED4, 0xEAEED6, 0xEAEEE0, 0xEAF4B4, 0xEB8F88, 0xEB8F98, 0xEB8F9C, 0xEB8FD8, 0xEB8FDC, 0xEB8FE0, 0xEB8FF4, 0xEB8FF8, 0xEB9000, 0xEB9006, 0xEB90A8, 0xEB90B0, 0xEC372C, 0xEC373C, 0xEC3750 (vtable, SEH scope table, CRT slots, default-name tables, singletons, /GS cookie)
void clDrawCarObj::ConstructGiant()
{
    sub_00728740();                            // 0x007259E6
    u8 scratch[0x2C];                          // stack scratch block
    Memset(scratch, 0, sizeof scratch);         // 0x007259F5 (x12 in the lift)

    // Eight unrolled child blocks: allocate, construct a car draw object and
    // register its two interfaces.
    for (int i = 0; i < 8; ++i) {
        std::size_t size = 0;                  // pushed size is part of the un-decoded block
        void *child = OperatorNew(size);       // 0x00725A50 (x14)
        (void)child;
        clDrawCarObj_ctor();                   // 0x00725A6C (x8)
        sub_00678BD0();                        // 0x00725A95 (x12)
        sub_006856A0();                        // 0x00725A9E (x12)
        if ((i & 1) == 0)
            ConstructCarItem();                // 0x00725CD5 (x4)
    }

    sub_0071D700();                            // 0x00725B2C (x4)
    sub_00674B30();                            // 0x00725BB1
    sub_007CE8F0();                            // 0x00725C29
    sub_00606A80();                            // 0x00726027 (x2)
    sub_00727100();                            // 0x0072603C
    sub_007180D0();                            // 0x007180D0
    sub_00410280();                            // (x2)
}
// 0x00676C50 - constructor of clDrawCarObj. Original ABI: this on the stack
// ([ebp+8]). Stores vtable 0x9BEF88, allocates the 0x1C-byte item and
// constructs it; +0x04 receives the item (null when allocation failed).
// @lift 00676C50
// @this ebx   (ebx = [ebp+8] at entry)
// @class clDrawCarObj
// @branches 1
// @indirect 0
// @extra 0x0 (vtable store has no displacement)
// @delegatedGlobals 0xA57ABC (/GS cookie set up by the compiler)
clDrawCarObj::clDrawCarObj()
{
    vtable = reinterpret_cast<void *>(0x009BEF88);
    clDrawCarItem *sub = static_cast<clDrawCarItem *>(OperatorNew(0x1C)); // 0x00830CA0
    item = (sub != nullptr) ? ConstructCarItem(sub) : nullptr;
}
// 0x00676CC0 - releasing destructor (vtable slot 0; the body itself frees).
// Original ABI: this in ECX (moved to EDI), delete flag on the stack.
// @lift 00676CC0
// @this edi
// @class clDrawCarObj
// @branches 2
// @indirect 1
// @extra 0x0 (vtable store has no displacement)
void *clDrawCarObj::Release(bool deleteThis)
{
    vtable = reinterpret_cast<void *>(0x009BEF88);
    if (item != nullptr) {                   // +0x04
        item->~clDrawCarItem();              // 0x00677250
        item = nullptr;
    }
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// 0x00676D10 - drawable predicate: the +0x08 draw object must be visible and
// the +0x0C one must accept drawing. Original ABI: this in EAX.
// @lift 00676D10
// @this eax
// @class clDrawCarObj
// @branches 2
// @indirect 0
bool clDrawCarObj::IsDrawable()
{
    clDrawCarItem *sub = item;               // +0x04
    if (!static_cast<clDrawObj *>(sub->drawA)->IsVisible())  // 0x00678060
        return false;
    if (!static_cast<clDrawKartObj *>(sub->drawB)->CanDrawChild())   // 0x00684AC0
        return false;
    return true;
}
// 0x00676D40 - diagnostic report: the module string and line 0x3D go to
// 0x006785C0 with the +0x08 object in ECX, then the +0x0C object is
// tail-dispatched through 0x00684F50. Original ABI: this in ESI.
// @lift 00676D40
// @this esi
// @class clDrawCarObj
// @branches 0
// @indirect 0
void clDrawCarObj::Report()
{
    clDrawCarItem *sub = item;               // +0x04
    ReportLine(g_reportModule, 0x3D, sub->drawA);   // 0x006785C0
    DispatchChildMethod(sub->drawB);        // 0x00684F50 (tail)
}
// 0x00676F70 - forward a weight to the +0x04 item. Original ABI: this in ECX,
// float argument on the stack (ret 4).
// @lift 00676F70
// @this ecx
// @class clDrawCarObj
// @branches 0
// @indirect 0
void clDrawCarObj::SetWeight(f32 weight)
{
    ApplyWeightToItem(item, weight);         // 0x00676A80
}
// 0x00676F90 - when both children accept drawing, forward the blend factor
// to vtable slot 1 of each. Original ABI: this in ECX, float on the stack.
// @lift 00676F90
// @this ecx
// @class clDrawCarObj
// @branches 2
// @indirect 2
void clDrawCarObj::SetBlend(f32 blend)
{
    clDrawCarItem *sub = item;               // +0x04
    if (static_cast<clDrawObj *>(sub->drawA)->IsVisible() &&  // 0x00678060
        static_cast<clDrawKartObj *>(sub->drawB)->CanDrawChild()) {     // 0x00684AC0
        void **vtA = *reinterpret_cast<void ***>(sub->drawA);
        reinterpret_cast<void (*)(void *, f32)>(vtA[1])(sub->drawA, blend);
        void **vtB = *reinterpret_cast<void ***>(sub->drawB);
        reinterpret_cast<void (*)(void *, f32)>(vtB[1])(sub->drawB, blend);
    }
}
// 0x00676FE0 - execute both children unless the item's state gates them.
// Bit 1 of +0x18 (with +0x14 set) gates everything, bits 1-2 of +0x10 the
// +0x08 object, bit 0 of +0x10 the +0x0C object. Original ABI: this in ECX,
// one stack argument (ret 4).
// @lift 00676FE0
// @this ecx
// @class clDrawCarObj
// @branches 4
// @indirect 2
void clDrawCarObj::Execute(GuestPtr arg)
{
    clDrawCarItem *sub = item;               // +0x04
    if (sub->flag14 != 0 && (sub->flags18 & 2) != 0)
        return;
    if ((sub->flags10 & 6) == 0) {
        void **vt = *reinterpret_cast<void ***>(sub->drawA);
        reinterpret_cast<void (*)(void *, GuestPtr)>(vt[2])(sub->drawA, arg);
    }
    if ((sub->flags10 & 1) == 0) {
        void **vt = *reinterpret_cast<void ***>(sub->drawB);
        reinterpret_cast<void (*)(void *, GuestPtr)>(vt[2])(sub->drawB, arg);
    }
}
// 0x00677020 - tail-dispatch vtable slot 3 of the +0x0C object; when that
// object is null just discard the argument (ret 4). The final jump is an
// indirect tail call (dispatch_jmp), not counted by @indirect.
// Original ABI: this in ECX.
// @lift 00677020
// @this ecx
// @class clDrawCarObj
// @branches 1
// @indirect 0
// @extra 0x04 (this arrives in c->ecx, so the +0x04 read is not a _r_ access)
void *clDrawCarObj::GetDrawObject()
{
    clDrawCarItem *sub = item;               // +0x04
    if (sub->drawB == nullptr)
        return nullptr;
    void **vt = *reinterpret_cast<void ***>(sub->drawB);
    return reinterpret_cast<void *(*)(void *)>(vt[3])(sub->drawB);
}
// 0x00677250 - destroying destructor of the 0x1C-byte item: releases the two
// child objects through vtable slot 0 (delete flag 1), then frees the item.
// Original ABI: this in ECX (moved to ESI); returns this in EAX.
// @lift 00677250
// @this esi
// @class clDrawCarItem
// @branches 2
// @indirect 3
clDrawCarItem::~clDrawCarItem()
{
    if (drawA != nullptr) {                  // +0x08
        void **vt = *reinterpret_cast<void ***>(drawA);
        reinterpret_cast<void (*)(void *, int)>(vt[0])(drawA, 1);
        drawA = nullptr;
    }
    if (drawB != nullptr) {                  // +0x0C
        void **vt = *reinterpret_cast<void ***>(drawB);
        reinterpret_cast<void (*)(void *, int)>(vt[0])(drawB, 1);
        drawB = nullptr;
    }
    --g_liveBlockCount;
    g_free(this);
}
// 0x00678060 - clDrawObj visibility predicate. Original ABI: this in ESI.
// True when the draw context's first object reports ready at vtable slot 7
// and the selected child slot (+0x124 or +0x128 depending on +0x12C) holds
// a non-null child.
// @lift 00678060
// @this esi
// @class clDrawObj
// @branches 6
// @indirect 1
bool clDrawObj::IsVisible()
{
    if (drawContext == nullptr)             // +0x0108
        return false;
    void *inner = *static_cast<void **>(drawContext);
    if (inner != nullptr) {
        void **vt = *reinterpret_cast<void ***>(inner);
        if (!reinterpret_cast<bool (*)(void *)>(vt[7])(inner))   // +0x1C
            return false;
    }
    if (childSlotArray == nullptr)          // +0x0114
        return false;
    void *child = (blendMode == 0)           // +0x012C
                      ? childSlotArray[childIndexA]   // +0x0124
                      : childSlotArray[childIndexB];  // +0x0128
    return child != nullptr;
}
// 0x0064E950 - state machine step of the large car draw context.
// Original ABI: this in EDI. The +0xC3C selector dispatches through a
// four-entry jump table; each case advances one stage.
// @lift 0064E950
// @this edi
// @class CarDrawContext
// @branches 8
// @indirect 0
void CarDrawContext::Step()
{
    switch (stateC3C) {                                // +0x0C3C
    case 0: {
        void *object = CreateDrawChild(field390);       // +0x0390, 0x006811C0
        clDrawCarItem *item = ownerD0->item;            // +0x00D0 -> +0x04
        DrawDriverState(item->drawA);                  // +0x08, 0x006780C0
        LinkChild(item->drawB, object);                 // +0x0C, 0x00684B20
        stateC3C = 1;
        return;
    }
    case 1: {
        if (!CarContextAcceptA(ownerD0))               // 0x00676DA0
            return;
        clDrawCarItem *item = ownerD0->item;
        DrawCarState(item->drawA);                     // 0x00678180
        LinkChildB(item->drawB);                       // 0x00684BE0
        stateC3C = 2;
        return;
    }
    case 2:
        if (!CarContextAcceptB(ownerD0))               // 0x00676DE0
            return;
        ReportCarChild(ownerD0);                       // 0x00676D40
        stateC3C = 3;
        return;
    case 3:
        if (CarContextAcceptC(ownerD0))                // 0x00676E30
            stateC3C = 4;
        return;
    default:
        return;
    }
}
// 0x00676940 - builds the 0x1C-byte item. Original ABI: item in ESI, source
// object in EDI (a register argument, not a stack parameter); returns the item
// in EAX. Copies the source ids, allocates the 0x904-byte driver object and
// the 0x1164-byte kart object, and links the selected kart child when the
// source flag is set. The SEH frame (fs:[0], 0x8FE6D6 scope table, security
// cookie) is compiler scaffolding and is not reproduced.
// @lift 00676940
// @this esi
// @class clDrawCarItem
// @branches 3
// @indirect 0
// @extra 0x0 (vtable store without displacement)
// @delegatedGlobals 0xA57ABC
clDrawCarItem *ConstructCarItem(clDrawCarItem *item, void *source)
{
    CarItemSource *src = static_cast<CarItemSource *>(source); // EDI
    item->vtable = src->field00;                       // +0x00
    item->field04 = src->field04;                      // +0x04
    item->drawA = nullptr;                             // +0x08
    item->drawB = nullptr;                             // +0x0C
    item->flags10 = 0;                                 // +0x10
    item->flag14 = 0;                                  // +0x14
    item->flags18 = 0;                                 // +0x18

    clDrawDriverObj *driver = static_cast<clDrawDriverObj *>(OperatorNew(0x904)); // 0x00830CA0
    if (driver != nullptr)
        new (driver) clDrawDriverObj(static_cast<DriverOwner *>(source)); // 0x00677960
    item->drawA = driver;                             // +0x08

    clDrawKartObj *kart = static_cast<clDrawKartObj *>(OperatorNew(0x1164)); // 0x00830CA0
    if (kart != nullptr)
        ConstructKartDrawObject(kart, source);         // 0x006830A0
    item->drawB = kart;                               // +0x0C

    if (src->flag18 != 0) {                            // +0x18
        void *child = kart->childArray894[kart->childIndex8A4]; // +0x0894, +0x08A4
        *reinterpret_cast<u32 *>(static_cast<u8 *>(child) + 0x104) = 1;
        *reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(driver) + 0x104) = 1;
    }
    return item;
}
// 0x00727100 - fills a CarParamBlock for a selector 0..3: per-case constants,
// then eight dwords from a global table, then (when the owner flag at +0x98 is
// clear and the singleton at 0xEAEEA4 exists) a 0x27-dword copy from the
// singleton record and a threshold check. Original ABI: self in EAX, selector
// in EDX, owner at [ebp+8] (ret 4); the fourth jump-table case uses the
// incoming ESI as the table pointer (kept as an explicit register argument).
// @lift 00727100
// @this eax
// @class CarParamBlock
// @branches 7
// @indirect 0
// @extra 0x0 (the eight header dwords are copied by rep movsd)
void CarParamInit(CarParamBlock *self, s32 selector, void *owner, const u32 *regEsi)
{
    if (selector <= 3) {
        const u32 *values = regEsi;
        switch (selector) {
        case 0:
            self->field54 = 0;                        // +0x54
            self->field60 = 0;                        // +0x60
            self->field70 = 0x61;                     // +0x70
            self->field74 = 0x1E;                     // +0x74
            self->field78 = 0x59;                     // +0x78
            self->field40 = 0xC;                      // +0x40
            self->field48 = 0;                        // +0x48
            values = g_carParamTable0;                // 0x009EF054
            break;
        case 1:
            self->field54 = 1;
            self->field60 = 5;
            self->field70 = 0x58;
            self->field74 = 0x29;
            self->field78 = 0x3E;
            self->field40 = 0x23;
            self->field48 = 7;
            values = g_carParamTable1;                // 0x009EF060
            break;
        case 2:
            self->field54 = 2;
            self->field60 = 7;
            self->field70 = 0x36;
            self->field74 = 0x21;
            self->field78 = 0x1E;
            self->field40 = 0x1C;
            self->field48 = 0xE;
            values = g_carParamTable2;                // 0x009EF06C
            break;
        default:
            break;
        }
        self->field50 = 0;                            // +0x50
        self->field68 = 0;                            // +0x68
        for (int i = 0; i < 8; ++i)
            self->header[i] = values[i];              // +0x00..+0x1C
    }

    CarParamOwner *paramOwner = static_cast<CarParamOwner *>(owner); // [ebp+8]
    void *singleton = AsPointer(g_carParamSource); // 0x00EAEEA4
    if (paramOwner->flag98 == 0) {                     // +0x98
        if (singleton == nullptr)
            return;
        u8 *record = static_cast<u8 *>(singleton) + selector * 0x9C;
        mkdx::Memcpy(self, record + 0xE8, 0x27 * 4);
        f32 value = *reinterpret_cast<f32 *>(record + 0x170);
        f32 threshold = static_cast<f32>(g_paramThreshold); // 0x00A178A8
        if (!(value != value || threshold != threshold)) // x87 ordered comparison
            *reinterpret_cast<f32 *>(record + 0x170) = g_paramDefault; // 0x00A178A0
    } else {
        self->field60 = *reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(paramOwner) + selector * 4 + 0x4C);
        self->field68 = *reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(paramOwner) + selector * 4 + 0x64);
    }
}
// 0x0064E540 - constructor/initialiser of the car draw context. Original ABI:
// this at [ebp+8] (moved to EBX), source object in ECX (moved to EDI, ret 4).
// Allocates the 8-byte item owner (vtable 0x9BEF88) and its 0x1C-byte item,
// stores them at +0xD0, and copies the source fields into +0x38C/+0x390/
// +0x398. The SEH frame (fs:[0], 0x919296 scope table, security cookie) is
// compiler scaffolding and is not reproduced.
// @lift 0064E540
// @this ebx
// @class CarDrawContext
// @branches 4
// @indirect 0
// @delegatedGlobals 0xA57ABC
CarDrawContext::CarDrawContext(void *source)
{
    CarDrawSource *src = static_cast<CarDrawSource *>(source); // ECX/EDI
    CarOwner8 *owner = static_cast<CarOwner8 *>(OperatorNew(8)); // 0x00830CA0
    if (owner != nullptr) {
        owner->vtable = reinterpret_cast<void *>(0x009BEF88);  // +0x00
        clDrawCarItem *item = static_cast<clDrawCarItem *>(OperatorNew(0x1C));
        if (item != nullptr)
            item = ConstructCarItem(item, src);                 // 0x00676940
        owner->item = item;                                   // +0x04
    }
    ownerD0 = owner;                                          // +0x00D0
    clDrawCarItem *item = (ownerD0 != nullptr) ? ownerD0->item : nullptr;
    void *child = nullptr;
    if (item != nullptr) {
        child = item->drawB;                                  // +0x0C
    }
    if (child != nullptr)
        *reinterpret_cast<s32 *>(static_cast<u8 *>(child) + 4) = src->field28; // +0x28
    field38C = src->field00;                                  // +0x038C
    field390 = src->field04;                                  // +0x0390
    field398 = src->field20;                                  // +0x0398
    stateC3C = 0;                                            // +0x0C3C
    if (src->field04 != 0) {
        bool empty = (flag394 == 0);                          // +0x0394
        field3A8 = (empty ? 1 : 0) + 1;                        // +0x03A8
    } else {
        field3A8 = 1;
    }
}
// 0x00620540 - attaches one item to the 0x21-entry registry at +0x650
// (stride 0x24): finds the first empty slot, allocates the 8-byte owner and
// its item, and fills the +0x658..+0x66C descriptor from the source.
// Original ABI: source in ECX (moved to EDI), registry at [ebp+8] (ret 4);
// returns the slot index (or -1).
// @lift 00620540
// @this edi
// @class CarDrawSource
// @branches 6
// @indirect 0
// @extra 0x0 (first source field read without displacement)
// @delegatedGlobals 0xA57ABC
s32 AttachCarItem(CarDrawSource *source, void *registry)
{
    if (source->field00 != 0xE)                               // +0x00
        return -1;
    u8 *slot = static_cast<u8 *>(registry) + 0x650;
    s32 index = 0;
    while (*reinterpret_cast<u32 *>(slot) != 0) {
        ++index;
        slot += 0x24;
        if (index >= 0x21)
            return -1;
    }
    if (index == -1)                                          // dead after the loop
        return -1;

    CarOwner8 *owner = static_cast<CarOwner8 *>(OperatorNew(8)); // 0x00830CA0
    if (owner != nullptr) {
        owner->vtable = reinterpret_cast<void *>(0x009BEF88); // +0x00
        clDrawCarItem *item = static_cast<clDrawCarItem *>(OperatorNew(0x1C));
        if (item != nullptr)
            item = ConstructCarItem(item, source);            // 0x00676940
        owner->item = item;                                  // +0x04
    }

    u8 *entry = static_cast<u8 *>(registry) + index * 0x24;
    *reinterpret_cast<CarOwner8 **>(entry + 0x650) = owner;   // +0x650
    void *driver = CreateDrawChild(source->field04);          // +0x04, 0x006811C0
    clDrawCarItem *item = (owner != nullptr) ? owner->item : nullptr;
    if (item != nullptr)
        DrawDriverState(item->drawA);                        // 0x006780C0
    if (item != nullptr)
        LinkChild(item->drawB, driver);                       // 0x00684B20
    *reinterpret_cast<u32 *>(static_cast<u8 *>(registry) + (index * 9 + 0x195) * 4) = 1;
    *reinterpret_cast<s32 *>(entry + 0x658) = source->field00; // +0x658
    *reinterpret_cast<s32 *>(entry + 0x65C) = source->field04; // +0x65C
    *reinterpret_cast<s32 *>(entry + 0x660) = source->field20; // +0x660
    *reinterpret_cast<s32 *>(entry + 0x664) = source->field0C; // +0x664
    *reinterpret_cast<u8 *>(entry + 0x668) = source->field19;  // +0x668
    *reinterpret_cast<s32 *>(entry + 0x66C) = source->field14; // +0x66C
    return index;
}
// 0x007D5490 - binds four 0x2C-byte descriptors: target at [ebp+8], source at
// [ebp+0xC], argument at [ebp+0x10] (ret 0xC). The incoming ECX is not used.
// Lazily creates the 0x228 context at target+0x40, fills the four owner slots
// at +0x3F4 (8-byte owner + 0x1C item each), reports each child and copies the
// descriptor from source to target+0x408.
// @lift 007D5490
// @branches 8
// @indirect 8
// @delegatedGlobals 0xA57ABC
void BindSlotArray(void *target, void *source, void *argument)
{
    u8 *t = static_cast<u8 *>(target);
    *reinterpret_cast<void **>(t + 0x3C) = argument;          // +0x3C
    if (*reinterpret_cast<void **>(t + 0x40) == nullptr) {     // +0x40
        u8 *context = static_cast<u8 *>(OperatorNew(0x228));  // 0x00830CA0
        if (context != nullptr) {
            *reinterpret_cast<u32 *>(context + 0x00) = 0;
            *reinterpret_cast<u32 *>(context + 0x04) = 0;
            *reinterpret_cast<u32 *>(context + 0x08) = 0;
            *reinterpret_cast<u32 *>(context + 0x0C) = 0;
            *reinterpret_cast<u16 *>(context + 0x18) = 1;
            *reinterpret_cast<u32 *>(context + 0x1C) = 0;
        }
        *reinterpret_cast<u8 **>(t + 0x40) = context;
    }

    void **slot = reinterpret_cast<void **>(t + 0x3F4);       // +0x3F4
    u8 *src = static_cast<u8 *>(source);
    u8 *dst = t + 0x408;                                       // +0x408
    for (int i = 0; i < 4; ++i, ++slot, src += 0x2C, dst += 0x2C) {
        if (*slot == nullptr) {
            ++mkdx::g_liveBlockCount;
            CarOwner8 *owner = static_cast<CarOwner8 *>(DebugAlloc(8));
            if (owner != nullptr) {
                owner->vtable = reinterpret_cast<void *>(0x009BEF88); // +0x00
                ++mkdx::g_liveBlockCount;
                clDrawCarItem *item = static_cast<clDrawCarItem *>(DebugAlloc(0x1C));
                if (item != nullptr)
                    item = ConstructCarItem(item, src);        // 0x00676940
                owner->item = item;                           // +0x04
            }
            *slot = owner;
        }
        CarOwner8 *owner = static_cast<CarOwner8 *>(*slot);
        clDrawCarItem *item = owner->item;
        ReportChildLine(item->drawA, g_reportModule, 0x3D, 0); // 0x00678BD0
        LinkChildC(item->drawB);                              // 0x006856A0
        mkdx::Memcpy(dst, src, 0x2C);
    }
    *reinterpret_cast<u8 *>(t + 0x58) = 1;                     // +0x58
    *reinterpret_cast<u8 *>(t + 0x5B) = 0;                     // +0x5B
}
}
