// ---------------------------------------------------------------------------
// clDrawDriverObj.cpp - driver draw object (group clDrawDriverObj).
// Reconstructed from the lifted bodies in B12-render/lift/<VA>.c.
// ---------------------------------------------------------------------------
#include "mkdx/render/clDrawDriverObj.h"
namespace xelib {
using mkdx::g_liveBlockCount;
using mkdx::g_free;
using mkdx::DestroyArray;
using mkdx::OperatorNew;
using mkdx::ConstructArray;
// Neighbours declared by the batch mapping / call inventory.
void DriverPendulumCtor(void *object);                   // 0x0067C4A0
void KartBodyMember(clDrawDriverObj *self);              // 0x0067A270
void *CarEffectMatrixBuild(void *dst, void *src, f32 a, f32 b); // 0x00838240
void CarActEffectSlotStep(void *object);                 // 0x0068D510
void Mat4Mul(void *dst, const void *src);                 // 0x004188E0
void MatrixNanCheckMessageBox(const char *module, s32 line, const void *m); // 0x008386E0
void MenuAnimationBaseMember(clDrawDriverObj *self, f32 value); // 0x0067AA10
void ArcadeIoMember(clDrawDriverObj *self);              // 0x0067AF90
void DrawObjTransformUpdate(void *context, void *entry, f32 value); // 0x00677690
f32 DriverMotionStateSteeringHelper(clDrawDriverObj *self); // 0x0068D860
s32 MakeCarBaseStatePredicate(s32 index);                // 0x0067DF40
void FpuLeaf(void *dst);                                  // 0x00837A60
void *CameraEffectTransformBatch(void *dst);              // 0x00837340
void *SingleCall00837BC0(void *matrix, void *lanes, void *probe); // 0x00849D50
void MatrixPackColumns(void *lanes);                     // 0x00859FC0
void MsgVector3NanDetect(void *m, s32 line);              // 0x00838840
void TrophyAnimationTaskHelper(void *out, void *scratch, f32 scale); // 0x0085A360
void Mat4MulVec4(void *dst, const void *m, const void *v); // 0x005E3EB0
void HeadJointUpdateA(clDrawDriverObj *self);             // 0x00679700
void HeadJointUpdateB(clDrawDriverObj *self);             // 0x00679910
s32 FloatToInt(f32 value);                                // 0x008F1A20 (__ftol2)
void ConstructEntry40(void *entry);                       // 0x006772D0
void DestroyEntry40(void *entry);                         // 0x00677290
void ConstructEntry44(void *entry);                       // 0x0067C4A0
void DestroyEntry44(void *entry);                         // 0x0067C530
void DestroyEntry6C(void *entry);                         // 0x00625D90
void InitDrawContext(void *context, s32 flag);            // 0x008479D0
namespace {

void SetIdentity(mkdx::Mat4 &m)
{
    for (int i = 0; i < 16; ++i)
        m.m[i] = (i % 5 == 0) ? 1.0f : 0.0f;
}

// Calls a context interface object the way the guest does: the interface is
// `this`, and either the owner/config pair or just the argument is pushed.
void DispatchWithOwner(void *iface, GuestPtr owner, GuestPtr config, GuestPtr arg)
{
    void **vt = *reinterpret_cast<void ***>(iface);
    if (owner != 0)
        reinterpret_cast<void (*)(void *, GuestPtr, GuestPtr, GuestPtr)>(vt[0xF])(
            iface, config, owner, arg);
    else
        reinterpret_cast<void (*)(void *, GuestPtr)>(vt[0xC])(iface, arg);
}

void DispatchNoOwner(void *iface, GuestPtr arg)
{
    void **vt = *reinterpret_cast<void ***>(iface);
    reinterpret_cast<void (*)(void *, GuestPtr)>(vt[0xC])(iface, arg);
}

} // namespace
// 0x00677DA0 - MSVC scalar deleting destructor (vtable slot 0). Original ABI:
// this in ECX (moved to ESI), delete flag on the stack; returns this.
// @lift 00677DA0
// @this esi
// @class clDrawDriverObj
// @branches 1
// @indirect 1
void *clDrawDriverObj::Release(bool deleteThis)
{
    this->~clDrawDriverObj();                     // 0x00677DD0
    if (deleteThis & 1) {
        g_liveBlockCount -= 1;                    // 0x00EAF02C
        g_free(this);                             // [0x00943480]
    }
    return this;
}
// 0x0067A7D0 - vtable slot 2. Original ABI: this in ECX (moved to ESI), one
// stack argument (ret 4). Forwards the argument through the +0x108 context
// interface (the +0x04 sub-interface when 0xEAF4C8 bit 0 is set), dispatches
// the interface selected by +0x1C0, then walks the two 0x40-byte entries at
// +0x300 and forwards each live entry through the context.
// @lift 0067A7D0
// @this esi
// @class clDrawDriverObj
// @branches 15
// @indirect 5
// @delegated 0xFFFFFFFF, 0xB, 0xFFFFFFF7 (ESI is repurposed to the +0x309 entry pointer mid-function; these are entry-relative displacements)
// @extra 0x1C4 (the interface array is indexed with a scaled access the field regex does not match)
void clDrawDriverObj::Slot2(GuestPtr arg)
{
    DriverDrawContext *context = static_cast<DriverDrawContext *>(drawContext); // +0x0108
    if (context->flag18 != 0) {
        void *iface = context->object0;
        if (g_screenFlags & 1) {
            void *alternate = context->object4;
            if (alternate != nullptr)
                iface = alternate;
        }
        if (iface != nullptr)
            DispatchWithOwner(iface, g_screenOwner, g_screenConfig, arg);
    }

    void *selected = array1C4[field1C0];            // +0x01C4, +0x01C0
    if (selected != nullptr) {
        void **vt = *reinterpret_cast<void ***>(selected);
        reinterpret_cast<void (*)(void *, clDrawDriverObj *, GuestPtr)>(vt[4])(
            selected, this, arg);
    }

    DriverEntry40 *entry = reinterpret_cast<DriverEntry40 *>(
        reinterpret_cast<u8 *>(this) + 0x300);
    for (int i = 0; i < 2; ++i,
         entry = reinterpret_cast<DriverEntry40 *>(
             reinterpret_cast<u8 *>(entry) + 0x40)) {
        if (entry->flag08 == 0 || entry->flag09 == 0)
            continue;
        if (!(entry->field14 > static_cast<f32>(g_recordThreshold)))
            continue;
        void *entryObject = entry->object0;
        if (*reinterpret_cast<u8 *>(static_cast<u8 *>(entryObject) + 0x18) == 0)
            continue;
        void *iface = *reinterpret_cast<void **>(entryObject);
        if (g_screenFlags & 1) {
            void *alternate = *reinterpret_cast<void **>(
                static_cast<u8 *>(entryObject) + 4);
            if (alternate != nullptr)
                iface = alternate;
        }
        if (iface != nullptr)
            DispatchWithOwner(iface, g_screenOwner, g_screenConfig, arg);
    }
}
// 0x00677DD0 - destructor body. Original ABI: this in ECX (moved to ESI).
// Releases the +0x900 block and its two sub-pointers, the 32-slot +0x380
// array, the 13 interfaces at +0x1C4, the tracked arrays at +0x238 and the
// 0x44-byte entry pairs, destroys the 0x40/0x44 arrays at +0x300/+0x274,
// restores the +0x230 subobject vtable and runs the base dtor.
// The SEH frame (fs:[0], 0x8F8566 scope table, security cookie) is compiler
// scaffolding and is not reproduced.
// @lift 00677DD0
// @this esi
// @class clDrawDriverObj
// @branches 21
// @indirect 12
// @extra 0x0 (vtable store without displacement), 0x1C4, 0x274, 0x300, 0x380, 0x27C, 0x2B4, 0x2C0, 0x2F8 (reached only through lea edi, [esi+...])
// @delegatedGlobals 0xA57ABC
clDrawDriverObj::~clDrawDriverObj()
{
    vtable = reinterpret_cast<void *>(0x009BF2F4);

    DriverDrawContext *context = static_cast<DriverDrawContext *>(drawContext); // +0x0108
    s32 count = 0;
    if (context != nullptr) {
        void *object = context->object0;
        if (object != nullptr) {
            void **vt = *reinterpret_cast<void ***>(object);
            count = reinterpret_cast<s32 (*)(void *)>(vt[0x60 / 4])(object);
        }
    }
    for (s32 i = 0; i < count; ++i) {
        void *block = field900;                        // +0x0900
        if (block == nullptr)
            continue;
        void **slots = *reinterpret_cast<void ***>(block);
        if (slots == nullptr)
            continue;
        void *slot = slots[i];
        if (slot == nullptr)
            continue;
        void **vt = *reinterpret_cast<void ***>(slot);
        reinterpret_cast<void (*)(void *)>(vt[1])(slot);
        block = field900;
        slots = *reinterpret_cast<void ***>(block);
        slot = slots[i];
        if (slot != nullptr) {
            vt = *reinterpret_cast<void ***>(slot);
            reinterpret_cast<void (*)(void *, int)>(vt[0])(slot, 1);
            slots[i] = nullptr;
        }
    }

    void **block900 = static_cast<void **>(field900);  // +0x0900
    if (block900 != nullptr) {
        if (block900[0] != nullptr) {
            g_liveBlockCount -= 1;
            g_free(block900[0]);
            block900[0] = nullptr;
        }
        block900 = static_cast<void **>(field900);
        if (block900[1] != nullptr) {
            g_liveBlockCount -= 1;
            g_free(block900[1]);
            block900[1] = nullptr;
        }
        if (field900 != nullptr) {
            g_liveBlockCount -= 1;
            g_free(field900);
            field900 = nullptr;
        }
    }

    for (int i = 0; i < 32; ++i) {
        void *&slot = array380[i];                     // +0x0380
        if (slot != nullptr) {
            g_liveBlockCount -= 1;
            g_free(slot);
            slot = nullptr;
        }
    }

    for (int i = 0; i < 13; ++i) {
        void *interface = array1C4[i];                 // +0x01C4
        if (interface != nullptr) {
            void **vt = *reinterpret_cast<void ***>(interface);
            reinterpret_cast<void (*)(void *, int)>(vt[0])(interface, 1);
            array1C4[i] = nullptr;
        }
    }

    if (field238 != nullptr) {                         // +0x0238
        void *data = field238;
        u32 elements = *reinterpret_cast<u32 *>(static_cast<u8 *>(data) - 4);
        DestroyArray(data, 0x6C, elements, DestroyEntry6C);  // 0x008C69E3
        g_liveBlockCount -= 1;
        g_free(static_cast<u8 *>(data) - 4);
        field238 = nullptr;
    }

    if (field270 != nullptr) {                         // +0x0270
        g_liveBlockCount -= 1;
        g_free(field270);
        field270 = nullptr;
    }

    void *entries = reinterpret_cast<u8 *>(this) + 0x2B4;
    for (int i = 0; i < 2; ++i, entries = static_cast<u8 *>(entries) + 0x44) {
        void *&first = *reinterpret_cast<void **>(static_cast<u8 *>(entries) - 0x38);
        if (first != nullptr) {
            void *data = first;
            u32 elements = *reinterpret_cast<u32 *>(static_cast<u8 *>(data) - 4);
            DestroyArray(data, 0x6C, elements, DestroyEntry6C); // 0x008C69E3
            g_liveBlockCount -= 1;
            g_free(static_cast<u8 *>(data) - 4);
            first = nullptr;
        }
        void *&second = *reinterpret_cast<void **>(entries);
        if (second != nullptr) {
            void *data = second;
            u32 elements = *reinterpret_cast<u32 *>(static_cast<u8 *>(data) - 4);
            DestroyArray(data, 0x6C, elements, DestroyEntry6C); // 0x008C69E3
            g_liveBlockCount -= 1;
            g_free(static_cast<u8 *>(data) - 4);
            second = nullptr;
        }
    }

    DestroyArray(&block274, 0x44, 2, DestroyEntry44);  // +0x0274, 0x0067C530
    DestroyArray(&slot300, 0x40, 2, DestroyEntry40);   // +0x0300, 0x006772D0
    vtable230 = reinterpret_cast<void *>(0x009BF338);   // +0x0230

    clDrawObj::~clDrawObj();                            // 0x0068CB00
}
// 0x00677960 - constructor. Original ABI: this at [ebp+8] (moved to ESI),
// owner at [ebp+0xC] (ret 8) - not the MSVC thiscall default. Runs the
// clDrawObj base ctor, stores vtable 0x9BF2F4, resets the world/local/final
// matrices (the parent matrix is left to the base ctor), builds the two
// sub-object arrays at +0x274/+0x300 and the +0x230 pendulum, fills the 13
// interfaces at +0x1C4 from the factory table at 0x9967A4, and copies the
// owner block fields.
// The SEH frame (fs:[0], 0x8F85D6 scope table, security cookie) is compiler
// scaffolding and is not reproduced.
// @lift 00677960
// @this esi
// @class clDrawDriverObj
// @branches 2
// @indirect 2
// @extra 0x0 (vtable store without displacement), 0x1C4 (factory loop stores through a lea-derived pointer), 0x230 (sub-object ctor receives the address), 0x274, 0x300 (array ctor receives the address)
// @delegated 0x08..0x40, 0x48..0x80, 0xC8..0x100 (matrix interiors), 0x1FC..0x22C (block written through &field1F8), 0x384..0x3FC (array written through array380[0])
// @delegatedGlobals 0x8F85D6, 0xA57ABC
clDrawDriverObj::clDrawDriverObj(DriverOwner *owner)
    : clDrawObj()                                        // 0x0068C940
{
    // clDrawObj() base constructor already ran (0x0068C940).
    vtable = reinterpret_cast<void *>(0x009BF2F4);
    field144 = 0.0f;                                      // +0x0144
    field140 = 0.0f;                                      // +0x0140
    field13C = 0.0f;                                      // +0x013C
    field188 = 0;                                         // +0x0188
    field18C = 0;                                         // +0x018C
    field190 = 0x5B8D7F;                                  // +0x0190
    flag194 = 0;                                          // +0x0194 (word store clears +0x0194/+0x0195)
    field198 = 0;                                         // +0x0198
    field19C = 0;                                         // +0x019C
    field1A0 = 0x5B8D7F;                                  // +0x01A0
    flag1A4 = 0;                                          // +0x01A4 (word store clears +0x01A4/+0x01A5)
    field1B4 = 0.0f;                                      // +0x01B4
    field1A8 = 0x3E;                                      // +0x01A8
    field1B8 = g_driverScale;                             // +0x01B8 = [0x992668]
    field1AC = 8;                                         // +0x01AC
    field1B0 = 0;                                         // +0x01B0
    DriverPendulumCtor(&vtable230);                        // +0x0230, 0x0067C4A0
    ConstructArray(&block274, 0x44, 2, ConstructEntry44); // +0x0274, 0x008C6920
    ConstructArray(&slot300, 0x40, 2, ConstructEntry40);  // +0x0300, 0x008C6920

    SetIdentity(matrixWorld);                             // +0x0004
    SetIdentity(matrixLocal);                             // +0x0044
    SetIdentity(matrixFinal);                             // +0x00C4

    field138 = reinterpret_cast<void *>(owner->field28);  // +0x0138
    flag148 = 0;                                          // +0x0148 (word store clears +0x0148/+0x0149)
    field14A = 0;                                         // +0x014A
    field14C = 0;                                         // +0x014C
    state150 = owner->field00;                             // +0x0150
    field154 = owner->field04;                             // +0x0154
    flag158 = owner->field19;                              // +0x0158
    field15C = owner->field14;                             // +0x015C
    field164 = 0.0f;                                      // +0x0164
    field168 = 0.0f;                                      // +0x0168
    field16C = 0.0f;                                      // +0x016C
    field170 = 2;                                         // +0x0170

    s32 tick = g_tickSource();                             // [0x009434D0]
    s32 angle = (tick % 0x78) - 0x3C;
    field174 = static_cast<f32>(angle) + static_cast<f32>(g_timeBias); // +0x0174

    field180 = 0.0f;                                      // +0x0180
    field178 = 2;                                         // +0x0178
    field17C = 2;                                         // +0x017C
    field184 = 1.0f;                                      // +0x0184
    field1BC = 0;                                         // +0x01BC
    field1C0 = 0xE;                                       // +0x01C0
    field160 = owner->field20;                             // +0x0160

    int factoryIndex = 0;
    for (const u32 *factory = g_driverFactoryTable;        // 0x009967A4
         factory != &g_driverFactoryTableEnd;              // 0x0099680C
         factory += 2, ++factoryIndex) {
        void *(*create)() = reinterpret_cast<void *(*)()>(
            static_cast<uintptr_t>(factory[0]));
        array1C4[factoryIndex] = create();
    }
    field2FC = nullptr;                                   // +0x02FC

    u32 *block1F8 = reinterpret_cast<u32 *>(&field1F8);    // +0x01F8
    for (int i = 0; i < 14; ++i)
        block1F8[i] = 0xFFFFFFFFu;

    flags104 = 0;                                         // +0x0104
    for (int i = 0; i < 32; ++i)
        array380[i] = nullptr;                             // +0x0380
    field900 = nullptr;                                   // +0x0900
}
// 0x0067B020 - per-frame transform update. Original ABI: this at [ebp+8]
// (moved to EBX), float at [ebp+0xC] (ret 8); the incoming EDX is pushed to a
// context slot and is kept as an explicit register argument.
// Advances +0x180 toward the bias selected by +0x178/+0x17C, dispatches the
// +0x108 context, builds the reference and scaled matrices and hands the
// scaled matrix to context slot 0x80 with the +0x1F8 handle.
// @lift 0067B020
// @this ebx
// @class clDrawDriverObj
// @branches 22
// @indirect 2
// @delegatedGlobals 0xA57ABC
void clDrawDriverObj::UpdateTransform(f32 value, GuestPtr regEdx)
{
    if (field1C0 != 0 && field1C0 != 1 && field1C0 != 2) { // +0x01C0
        field17C = 2;                                    // +0x017C
        field178 = 2;                                    // +0x0178
    }
    if (static_cast<s32>(reinterpret_cast<intptr_t>(field1F8)) < 0) // +0x01F8
        return;

    if (state150 == 0xA) {                                // +0x0150
        s32 index = (blendMode == 1) ? childIndexB : childIndexA;
        if (MakeCarBaseStatePredicate(index) != 4 && field178 == 1) {
            field17C = 2;
            field178 = 2;
        }
    }

    f32 bias = 0.0f;
    if (field178 != 2) {
        if (field178 == 0) bias = static_cast<f32>(g_stepClamp);
        else if (field178 == 1) bias = -static_cast<f32>(g_stepClamp);
    } else {
        if (field17C == 0) bias = static_cast<f32>(g_stepClamp);
        else if (field17C == 1) bias = -static_cast<f32>(g_stepClamp);
    }

    // x87 sequence (fcomp / fnstsw / test ah): only a value greater than the
    // bias advances towards it, clamped at the bias; the unordered (NaN)
    // comparison takes the subtract path and leaves the value unordered.
    if (field180 > bias) {                               // +0x0180
        f32 next = field180 + value * static_cast<f32>(g_stepScale);
        field180 = (next < bias) ? next : bias;
    } else if (!(field180 <= bias)) {
        field180 -= value * static_cast<f32>(g_stepScale);
    }

    void *iface = *static_cast<void **>(drawContext);    // +0x0108 -> [0]
    if (iface != nullptr) {
        void **vt = *reinterpret_cast<void ***>(iface);
        reinterpret_cast<void (*)(void *, GuestPtr)>(vt[0x70 / 4])(iface, regEdx);
    }

    mkdx::Mat4 reference;                                // [ebp-0x88]
    f32 batchInput[16];                                  // [ebp-0xC8]
    FpuLeaf(&reference);                                 // 0x00837A60
    void *batch = CameraEffectTransformBatch(batchInput); // 0x00837340
    mkdx::Memcpy(&reference, batch, 0x40);
    MatrixNanCheckMessageBox(g_driverModule, 0x69B, &reference); // 0x008386E0

    // A 3-component vector {0, [0x992668], 0} is transformed by the reference
    // matrix and checked; the four-lane result is then packed.
    mkdx::Vec3 probe;
    probe.x = 0.0f;
    probe.y = g_driverScale;
    probe.z = 0.0f;
    mkdx::Vec4 lanes;                                    // [ebp-0xE4]
    const f32 *probed = reinterpret_cast<const f32 *>(
        SingleCall00837BC0(&reference, &lanes, &probe)); // 0x00849D50
    mkdx::Vec3 checked;                                  // [ebp-0xD8]
    checked.x = probed[0];
    checked.y = probed[1];
    checked.z = probed[2];
    MsgVector3NanDetect(&checked, 0x69F);                 // 0x00838840

    mkdx::Mat4 scratch;                                  // [ebp-0xF8]
    mkdx::Vec4 offset;                                   // [ebp-0xD8]
    mkdx::Vec4 column;                                   // [ebp-0xE8]
    f32 scale = field180 * static_cast<f32>(g_matrixScale);
    TrophyAnimationTaskHelper(&offset, &scratch, scale);  // 0x0085A360
    const f32 *src = reinterpret_cast<const f32 *>(&offset);
    column.x = src[0];
    column.y = src[1];
    column.z = src[2];
    column.w = src[3];

    mkdx::Mat4 scaled;                                   // [ebp-0x48]
    for (int i = 0; i < 16; ++i)
        scaled.m[i] = 0.0f;
    scaled.m[0] = 1.0f;
    scaled.m[5] = 1.0f;
    scaled.m[7] = g_driverScale;                         // [0x992668], overwritten by the packing below
    scaled.m[10] = 1.0f;
    scaled.m[15] = 1.0f;
    MatrixPackColumns(&column);                          // 0x00859FC0
    Mat4MulVec4(&reference, &column, &scaled);            // 0x005E3EB0
    MatrixNanCheckMessageBox(g_driverModule, 0x6A8, &scaled); // 0x008386E0

    iface = *static_cast<void **>(drawContext);           // +0x0108 -> [0]
    if (iface != nullptr) {
        void **vt = *reinterpret_cast<void ***>(iface);
        reinterpret_cast<void (*)(void *, GuestPtr, void *)>(vt[0x80 / 4])(
            iface, reinterpret_cast<GuestPtr>(field1F8), &scaled);
    }
}
// 0x0067A340 - per-frame update. Original ABI: this in ECX (moved to EBX),
// float at [ebp+8] (ret 4). The symbol map lists it as dtor_delete_009BF2F4,
// but the body has no vtable store and no release: it is an update.
// Runs the two head-joint updates, decays the +0x188/+0x198 counters by the
// frame time, rebuilds the world/final matrices, dispatches the selected
// +0x1C4 interface and the +0x108 context, and advances the +0x300 entries.
// @lift 0067A340
// @this ebx
// @class clDrawDriverObj
// @branches 33
// @indirect 13
// @extra 0x04, 0x44, 0xC4 (matrix bases reached through lea/movsd only), 0x1C4 (scaled interface index)
// @delegated 0x34, 0x38, 0x3C (matrixWorld translation lanes read individually)
// @delegatedGlobals 0xA57ABC
void clDrawDriverObj::Update(f32 delta)
{
    if (flag148 == 0)                                  // +0x0148
        HeadJointUpdateA(this);                        // 0x00679700
    if (flag149 == 0)                                  // +0x0149
        HeadJointUpdateB(this);                        // 0x00679910

    f32 scaledTime = delta / static_cast<f32>(g_deltaDivisor)
                     * static_cast<f32>(g_deltaScale);
    s32 ticks = FloatToInt(scaledTime);                 // 0x008F1A20

    s32 value = field188 - ticks;                       // +0x0188
    if (value > field190)                              // +0x0190
        value = field190;
    else if (value < field18C)                          // +0x018C
        value = field18C;
    field188 = value;
    flag194 = 1;                                       // +0x0194

    value = field198 - ticks;                          // +0x0198
    if (value > field1A0)                              // +0x01A0
        value = field1A0;
    else if (value < field19C)                          // +0x019C
        value = field19C;
    field198 = value;
    flag1A4 = 1;                                       // +0x01A4

    KartBodyMember(this);                              // 0x0067A270

    // Rebuild world from local and copy it to final.
    mkdx::Mat4 stackMatrix;
    void *built = CarEffectMatrixBuild(&stackMatrix, &matrixLocal, 1.0f, 1.0f); // 0x00838240
    mkdx::Memcpy(&matrixWorld, built, 0x40);
    mkdx::Memcpy(&matrixFinal, &matrixWorld, 0x40);
    CarActEffectSlotStep(this);                        // 0x0068D510

    void *selected = array1C4[field1C0];                // +0x01C4, +0x01C0
    if (selected != nullptr) {
        void **vt = *reinterpret_cast<void ***>(selected);
        reinterpret_cast<void (*)(void *, clDrawDriverObj *, f32)>(vt[3])(
            selected, this, delta);
    }

    // Pack a matrix from the final matrix and the selector value, multiply it
    // by the world matrix, then report and dispatch it.
    mkdx::Mat4 stateMatrix;
    for (int i = 0; i < 16; ++i)
        stateMatrix.m[i] = 0.0f;
    stateMatrix.m[0] = 1.0f;
    stateMatrix.m[5] = 1.0f;
    stateMatrix.m[10] = 1.0f;
    stateMatrix.m[15] = 1.0f;
    stateMatrix.m[12] = matrixWorld.m[12];             // +0x0034
    stateMatrix.m[13] = matrixWorld.m[13];             // +0x0038 (overwritten by +0x34 in the guest)
    stateMatrix.m[14] = matrixWorld.m[14];             // +0x003C
    stateMatrix.m[12] = g_stateFloatTable[state150];   // [0xA91870 + selector*4]
    Mat4Mul(&stateMatrix, &matrixWorld);                // 0x004188E0
    MatrixNanCheckMessageBox(g_driverModule, 0x508, &stateMatrix); // 0x008386E0
    void *iface = *static_cast<void **>(drawContext);   // +0x0108 -> [0]
    if (iface != nullptr) {
        void **vt = *reinterpret_cast<void ***>(iface);
        reinterpret_cast<void (*)(void *, void *)>(vt[0xE8 / 4])(iface, &stateMatrix);
    }

    MenuAnimationBaseMember(this, delta);              // 0x0067AA10
    ArcadeIoMember(this);                              // 0x0067AF90
    UpdateTransform(delta);                            // 0x0067B020

    for (int i = 0; i < 2; ++i) {
        void *entry = reinterpret_cast<u8 *>(this) + 0x300 + i * 0x40;
        DrawObjTransformUpdate(drawContext, entry, delta); // 0x00677690
    }

    // The selector blocks below compare a child value against an FPU
    // constant and, when it matches, forward +0x218/+0x21C through slot 0x7C.
    if (flag158 != 0) {                                // +0x0158
        if (state150 == 0xD) {                          // +0x0150
            s32 childIndex = (blendMode == 1) ? childIndexB : childIndexA;
            if (childIndex == 1) {
                void *child = (blendMode != 0) ? childSlotArray[childIndexB]
                                              : childSlotArray[childIndexA];
                void **childVt = *reinterpret_cast<void ***>(child);
                f32 childValue = reinterpret_cast<f32 (*)(void *)>(childVt[0xD])(child);
                if (childValue >= static_cast<f32>(g_startThreshold)) { // 0xA182E0
                    void *ctx = *static_cast<void **>(drawContext);
                    if (ctx != nullptr) {
                        void **vt = *reinterpret_cast<void ***>(ctx);
                        reinterpret_cast<void (*)(void *, s32, s32)>(vt[0x7C / 4])(
                            ctx, field218, 1);         // +0x0218
                    }
                    ctx = *static_cast<void **>(drawContext);
                    if (ctx != nullptr) {
                        void **vt = *reinterpret_cast<void ***>(ctx);
                        reinterpret_cast<void (*)(void *, s32, s32)>(vt[0x7C / 4])(
                            ctx, field21C, 0);         // +0x021C
                    }
                    return;
                }
            }
        } else if (state150 == 2) {
            s32 childIndex = (blendMode == 1) ? childIndexB : childIndexA;
            if (childIndex == 1) {
                void *child = (blendMode != 0) ? childSlotArray[childIndexB]
                                              : childSlotArray[childIndexA];
                void **childVt = *reinterpret_cast<void ***>(child);
                f32 childValue = reinterpret_cast<f32 (*)(void *)>(childVt[0xD])(child);
                if (!(childValue != static_cast<f32>(g_finishThreshold))) { // 0xA182D8
                    field174 = g_defaultValue;         // 0x00991618
                } else {
                    f32 current = DriverMotionStateSteeringHelper(this); // 0x0068D860
                    current -= delta;
                    if (!(current != static_cast<f32>(g_finishThreshold))) {
                        current = DriverMotionStateSteeringHelper(this);
                        if (current == static_cast<f32>(g_finishThreshold))
                            field174 = g_fallbackValue; // 0x00A8CFE4
                    }
                }
            }
        } else if (state150 == 8) {
            s32 childIndex = (blendMode == 1) ? childIndexB : childIndexA;
            if (childIndex == 1)
                field174 = g_defaultValue;             // 0x00991618
        }
    }
}
// 0x006780C0 - selects a child table entry from the +0x150 selector and the
// +0x160 index, and lazily creates the +0x108 draw context (0x228 bytes).
// Original ABI: this in EAX (moved to ESI). The selected entry is left in EDI
// and never read again by this body.
// @lift 006780C0
// @this esi
// @class clDrawDriverObj
// @branches 10
// @indirect 0
void clDrawDriverObj::SelectStateChild()
{
    bool exact = (field15C == 1);                       // +0x015C
    s32 index = field160;                              // +0x0160
    const u32 *table = nullptr;
    switch (state150) {                                // +0x0150
    case 0xA: if (exact) table = g_driverStateTableA; break; // 0x00996650
    case 0xF: if (exact) table = g_driverStateTableB; break; // 0x009966A4
    case 0x10: if (exact) table = g_driverStateTableC; break; // 0x009966F8
    case 0x13: if (exact) table = g_driverStateTableD; break; // 0x0099674C
    default: break;
    }
    if (table == nullptr)
        table = reinterpret_cast<const u32 *>(
            reinterpret_cast<const u8 *>(g_driverStateTable) + state150 * 0x54); // 0x00995FC0
    [[maybe_unused]] void *selected = AsPointer(table[index * 5 + 5]);

    if (drawContext == nullptr) {                      // +0x0108
        DriverDrawContext *context = static_cast<DriverDrawContext *>(
            OperatorNew(0x228));                       // 0x00830CA0
        if (context != nullptr) {
            context->object0 = nullptr;                // +0x00
            context->object4 = nullptr;                // +0x04
            context->object8 = nullptr;                // +0x08
            *reinterpret_cast<u32 *>(static_cast<u8 *>(static_cast<void *>(context)) + 0xC) = 0;
            context->flag18 = 1;                       // +0x18 (word store)
            context->flag19 = 0;                       // +0x19
            context->field1C = 0;                      // +0x1C
            drawContext = context;
            InitDrawContext(context, 0);               // 0x008479D0
        } else {
            drawContext = nullptr;
            InitDrawContext(nullptr, 0);               // 0x008479D0
        }
    }
}
}
#include "mkdx/render/GiantHelpers.h"
