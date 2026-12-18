// clNetwork - network singleton object.
#include "mkdx/net/clNetwork.h"
#include "mkdx/net/clHttpAdministrator.h"  // VtableObject
namespace mkdx {
    namespace net {
void *operator_new(uint32_t size);  // externals: 0x00830CA0
uint32_t Coroutine__vtable_init_00718510(void *engine, int p1);  // externals: 0x00718510
void clNBGameNet__vtable_init_00718880(void *owner, uint32_t a1, void *engine,
                                      int p1, void *p3, int p2, void *p4);  // externals: 0x00718880
void clClientReceiver__vtable_init_006F9620(void *engine);  // externals: 0x006F9620
// @lift 00716B50
// @branches 2
// @indirect 0
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// Singleton accessor, cdecl with two stack arguments. Reads g_netSyncObject
// (0xEC3750), g_testModeSlot (0xA7AF20) and g_netExtra (0xEAEEE4). When the
// singleton is null it allocates 0x14 bytes and, if the allocation succeeds,
// constructs it with (object, arg0, arg1, extra, slotValue) - the object is
// the first argument of the 5-argument constructor; the result is stored back
// in g_netSyncObject (0 when allocation failed).
void EnsureNetwork(int arg0, int arg1)
{
    clNetwork *net = static_cast<clNetwork *>(g_netSyncObject);
    void *slotValue = g_testModeSlot;
    void *extra = g_netExtra;
    if (net == nullptr) {
        clNetwork *obj = static_cast<clNetwork *>(operator_new(0x14));
        if (obj)
            obj = obj->Construct(arg0, arg1, extra, slotValue);
        else
            obj = nullptr;
        g_netSyncObject = obj;
    }
}
// @lift 00716BD0
// @branches 3
// @indirect 0
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// Constructor, `ret 0x14` (five stack arguments; ECX is not used as this).
// p1 = [ebp+0xC], p2 = [ebp+0x10], p3 = [ebp+0x14], p4 = [ebp+0x18]; the
// object is p0 = [ebp+8].
// Stores the vtable 0x009EDE94 and zeroes field_08/field_0C/field_10, then
// allocates a 0x1A0-byte engine and calls Coroutine__vtable_init_00718510 with
// it; the engine field receives that call's return value. When it is null the
// function returns the object. Otherwise it zeroes engine+0x154, the word at
// +0x15C, the byte at +0x15E and the dword at +0x158; when g_netSyncOwner is
// null it allocates 0x14184 bytes and calls clNBGameNet__vtable_init_00718880
// (or stores 0 on allocation failure) and publishes the result in
// g_netSyncOwner. Finally engine+0x17C and engine+0x180 are zeroed and the
// object is returned.
// 0x00718880 receives owner/esi/edi on the stack plus p1/p4, and p3 in ECX
// and p2 in EDX (the register-argument ABI seen throughout this binary).
// The SEH registration is compiler scaffolding and is not reproduced.
clNetwork *clNetwork::Construct(int p1, int p2, void *p3, void *p4)
{
    vtable = 0x009EDE94;
    field_08 = 0;
    field_0C = 0;
    field_10 = 0;
    void *eng = operator_new(0x1A0);
    if (eng)
        eng = reinterpret_cast<void *>(Coroutine__vtable_init_00718510(eng, p1));
    engine = eng;
    if (!engine)
        return this;
    *reinterpret_cast<uint32_t *>(static_cast<uint8_t *>(engine) + 0x154) = 0;
    *reinterpret_cast<uint16_t *>(static_cast<uint8_t *>(engine) + 0x15C) = 0;
    *reinterpret_cast<uint8_t *>(static_cast<uint8_t *>(engine) + 0x15E) = 0;
    *reinterpret_cast<uint32_t *>(static_cast<uint8_t *>(engine) + 0x158) = 0;
    if (g_netSyncOwner == nullptr) {
        void *owner = operator_new(0x14184);
        if (owner)
            clNBGameNet__vtable_init_00718880(owner, static_cast<uint32_t>(p2) + 0x4E84,
                                             engine, p1, p3, p2, p4);
        else
            owner = nullptr;
        g_netSyncOwner = owner;
    }
    *reinterpret_cast<uint32_t *>(static_cast<uint8_t *>(engine) + 0x17C) = 0;
    *reinterpret_cast<uint32_t *>(static_cast<uint8_t *>(engine) + 0x180) = 0;
    return this;
}
// @lift 00716D00
// @this ecx
// @class clNetwork
// @branches 2
// @indirect 2
// @extra 0x0 0x4 (vtable stored at [edi]; engine reached through EDI = ECX)
//
// Destructor body, plain `ret`. Stores the vtable 0x009EDE94, releases
// g_netSyncOwner through its vtable slot 0 with argument 1 when present,
// clears that global, then destroys the engine: installs vtable 0x009EDDDC at
// engine+0x178, calls 0x006F9620(engine), decrements the live block counter,
// frees the engine and clears engine. The two indirect sites are the virtual
// release and the free import.
void clNetwork::Destroy()
{
    vtable = 0x009EDE94;
    if (g_netSyncOwner != nullptr)
        reinterpret_cast<VtableObject *>(g_netSyncOwner)->Destroy(1);
    void *eng = engine;
    g_netSyncOwner = nullptr;
    if (eng) {
        *reinterpret_cast<uint32_t *>(static_cast<uint8_t *>(eng) + 0x178) = 0x009EDDDC;
        clClientReceiver__vtable_init_006F9620(eng);
        --g_liveBlockCount;
        g_free(eng);
        engine = nullptr;
    }
}
    }
}
