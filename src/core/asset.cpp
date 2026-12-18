// asset.cpp - see include/mkdx/core/asset.h.
//
// Every function carries `@lift <VA>` plus the measured annotations, as the
// batch method requires. Register conventions the compiler cannot express are
// written in the `@this` line and in the leading comment.
#include <cstring>
#include <ctime>
#include "mkdx/core/asset.h"
namespace mkdx {
// 0x00403390 - calls the slot at +0x14 of the object held in +0x58.
// ECX points at the +0x58 member itself when the slot runs; EDX carries the
// [ebp+8] value and the stack holds [ebp+8] again plus the entry EDX.
// @lift 00403390
// @this ecx
// @class AssetSlot58Host
// @branches 0
// @indirect 1
void AssetSlot58Host::CallSlot(void *edxArg, void *stackArg)
{
    // real convention: self = ECX, edxValue = EDX, arg1/arg2 = [esp+4]/[esp+8]
    typedef void (*SlotFn)(void *self, void *edxValue, void *arg1, void *arg2);
    SlotFn slot = (SlotFn) * (void **)((u8 *)field58 + 0x14);   // [field58 + 0x14]
    slot(&field58, stackArg, stackArg, edxArg);
}
// 0x0047B0C0 - needle search wrapper: strlen(needle), then forwards to the STL
// string helper 0x0047BCE0 with the string in ECX (inherited from the caller),
// the needle in EDX and [ebp+8] / [ebp+0xC] on the stack ([ebp+0xC] is also
// loaded into EAX before the call).
// @lift 0047B0C0
// @this ecx   (inherited: the string object is already in ECX at entry)
// @class StdStringView
// @branches 1
// @indirect 0
s32 FindNeedle(const char *needle, u32 arg8, u32 argC)
{
    u32 needleLength = 0;
    while (needle[needleLength] != 0)
        needleLength++;
    return StringFindChar((GuestString *)0, arg8, needle, needleLength, argC);
}
// 0x006A7690 - membership test against the id pair table at 0x00A8F318
// (0x00A8F318-0x00A8F350, 7 pairs of dwords). Only the low byte of EAX is
// defined; the upper bytes stay as the caller left them.
// @lift 006A7690
// @this none (the id to test is in ESI)
// @branches 1
// @indirect 0
bool ItemIdPairContains(u32 id)
{
    bool found = false;
    for (const u32 *entry = (const u32 *)0x00A8F318;
         entry < (const u32 *)0x00A8F350; entry += 2) {
        found = found | (id == entry[0]) | (id == entry[1]);
    }
    return found;
}
// 0x006A76C0 - finds `category` in the 0x10-byte records at 0x00A8F350
// (up to 0x00A8F430) and returns the dword at 0x00A8F360 indexed by
// (record index - base). Returns 0 when the category is absent.
// @lift 006A76C0
// @this none (category in EDX, base index in the stack argument)
// @branches 2
// @indirect 0
u32 ItemCategoryTableLookup(u32 category, u32 base)
{
    u32 index = 0;
    for (const u32 *entry = (const u32 *)0x00A8F350;
         entry < (const u32 *)0x00A8F430; entry += 4) {
        if (*entry == category)
            return *(const u32 *)(0x00A8F360 + (index - base) * 4);
        index++;
    }
    return 0;
}
// 0x006D0BF0 - clamps `index` into 1..3 and reads the per-kind table:
// kind 4/6 uses {-1,-1,-1} at 0x009DDBE4, every other kind {102,103,103} at
// 0x009DDBD8. index <= 0 returns -1.
// @lift 006D0BF0
// @this none (index in EAX, kind in ECX)
// @branches 5
// @indirect 0
s32 ItemCategoryParamLookup(s32 index, u32 kind)
{
    if (index <= 0)
        return -1;
    const s32 *table = (kind == 4 || kind == 6) ? (const s32 *)0x009DDBE4
                                                : (const s32 *)0x009DDBD8;
    index--;
    if (index < 0)
        index = 0;
    if (index > 2)
        index = 2;
    return table[index];
}
// 0x006F4640 - searches the 0x14-byte records from 0x00A7B148 to 0x00A7C5FC
// for one whose +0x10 equals keyA and +0x08 equals keyB; when its first dword
// is in 0x86..0x108 the result is keyB+4 (or keyB when that wraps to -1),
// otherwise keyB.
// @lift 006F4640
// @this none (keyA in EAX, keyB in ESI)
// @branches 6
// @indirect 0
u32 ItemCategoryRecordLookup(u32 keyA, u32 keyB)
{
    const u8 *entry = (const u8 *)0x00A7B148;
    do {
        if (*(const u32 *)(entry + 0x10) == keyA &&
            *(const u32 *)(entry + 0x08) == keyB) {
            s32 tag = *(const s32 *)entry;
            if (tag >= 0x86 && tag <= 0x108) {
                u32 next = keyB + 4;
                return next != 0xFFFFFFFF ? next : keyB;
            }
        }
        entry += 0x14;
    } while (entry < (const u8 *)0x00A7C5FC);
    return keyB;
}
// 0x0071AF20 - loads cnt_ver_cl.bin into the boot record's +0xAC0 slot
// (loader id 0xC). The context arrives in EAX.
// @lift 0071AF20
// @this eax
// @class AssetBootContext
// @extra 0x00 (the record load is `[eax]`, with no explicit +0 offset)
// @branches 0
// @indirect 0
void AssetCntVerCl(AssetBootContext *ctx)
{
    AssetBootLimitLoad((const char *)0x009B2E58,   // "cnt_ver_cl.bin"
                       (const char *)0x009B0C88,   // "F:/system/"
                       &ctx->record->cntVerCl, 4, 0xC);
}
// 0x0071AF40 - loads cnt_ver_sv.bin into the boot record's +0xAC8 slot
// (loader id 0xE). The context arrives in EAX.
// @lift 0071AF40
// @this eax
// @class AssetBootContext
// @extra 0x00 (the record load is `[eax]`, with no explicit +0 offset)
// @branches 0
// @indirect 0
void AssetCntVerSv(AssetBootContext *ctx)
{
    AssetBootLimitLoad((const char *)0x009B2E68,   // "cnt_ver_sv.bin"
                       (const char *)0x009B0C88,   // "F:/system/"
                       &ctx->record->cntVerSv, 4, 0xE);
}
// 0x0071AFA0 - copies 0x2B0 bytes from EDX into the boot record's +0x560
// region, then loads cnt_dst_inf_c.bin into the same region (id 0x10).
// @lift 0071AFA0
// @this eax
// @class AssetBootContext
// @extra 0x00 (the record load is `[eax]`, with no explicit +0 offset)
// @branches 0
// @indirect 0
void AssetCntDstInfC(AssetBootContext *ctx, void *src)
{
    std::memcpy(ctx->record->cntDstInfC, src, 0x2B0);
    AssetBootLimitLoad((const char *)0x009B2E98,   // "cnt_dst_inf_c.bin"
                       (const char *)0x009B0C88,   // "F:/system/"
                       ctx->record->cntDstInfC, 0x2B0, 0x10);
}
// 0x0071AFE0 - copies 0x2B0 bytes from EDX into the boot record's +0x810
// region, then loads cnt_dst_inf_o.bin into the same region (id 0x11).
// @lift 0071AFE0
// @this eax
// @class AssetBootContext
// @extra 0x00 (the record load is `[eax]`, with no explicit +0 offset)
// @branches 0
// @indirect 0
void AssetCntDstInfOCopy(AssetBootContext *ctx, void *src)
{
    std::memcpy(ctx->record->cntDstInfO, src, 0x2B0);
    AssetBootLimitLoad((const char *)0x009B2E84,   // "cnt_dst_inf_o.bin"
                       (const char *)0x009B0C88,   // "F:/system/"
                       ctx->record->cntDstInfO, 0x2B0, 0x11);
}
// 0x0071B020 - loads cnt_dst_inf_o.bin into the boot record's +0x810 region
// (id 0x11) without the pre-copy.
// @lift 0071B020
// @this eax
// @class AssetBootContext
// @extra 0x00 (the record load is `[eax]`, with no explicit +0 offset)
// @branches 0
// @indirect 0
void AssetCntDstInfO(AssetBootContext *ctx)
{
    AssetBootLimitLoad((const char *)0x009B2E84,   // "cnt_dst_inf_o.bin"
                       (const char *)0x009B0C88,   // "F:/system/"
                       ctx->record->cntDstInfO, 0x2B0, 0x11);
}
// 0x0071B050 - copies 0x2B0 bytes from EDX into the boot record's +0x2B0
// region, then loads cnt_dst_inf_m.bin into the same region (id 0x12).
// @lift 0071B050
// @this eax
// @class AssetBootContext
// @extra 0x00 (the record load is `[eax]`, with no explicit +0 offset)
// @branches 0
// @indirect 0
void AssetCntDstInfM(AssetBootContext *ctx, void *src)
{
    std::memcpy(ctx->record->cntDstInfM, src, 0x2B0);
    AssetBootLimitLoad((const char *)0x009B2EAC,   // "cnt_dst_inf_m.bin"
                       (const char *)0x009B0C88,   // "F:/system/"
                       ctx->record->cntDstInfM, 0x2B0, 0x12);
}
// 0x005EC570 - shape dispatch: the mode at [[this+0x28]+0x80] selects one of
// the MassParticle setup routines (0..4); other modes return unchanged. The
// switch is a jump table at 0x005EC5D4 (5 entries, verified in the PE).
// @lift 005EC570
// @this ecx
// @class MassParticleSetup
// @branches 6 (ja + the five table cases)
// @indirect 0 (the switch is dispatch_jmp, not a call dispatch)
void MassParticleSetup::SetupByShape(void *shaderSet, void *arg8)
{
    switch (shape->field80) {                        // [[this+0x28]+0x80]
    case 0: AssetSetupVelocityPsh(arg8); break;
    case 1: SetupSphere(shaderSet, arg8); break;
    case 2: SetupCylinder(shaderSet, arg8); break;
    case 3: SetupCube(shaderSet, arg8); break;
    case 4: SetupVelocity(shaderSet, arg8); break;
    default: break;
    }
}
// 0x005EC810 - MassParticle sphere setup. Registers the sphere .vsh/.psh
// pair with the shader initialiser, fills the vertex stream and binds the
// velocity shaders. shaderSet arrives in EAX, arg8 is the stack argument.
// @lift 005EC810
// @this edi   (edi = ecx at entry)
// @class MassParticleSetup
// @branches 0
// @indirect 0
void MassParticleSetup::SetupSphere(void *shaderSet, void *arg8)
{
    void *saved30 = field30;                        // +0x30
    void *saved5C = field5C;                        // +0x5C
    // real convention: ecx = 0x009B43A4, edx = g_massParticle+0x2C,
    // stack = 0x009B45AC, 0x009B458C, 1, 0
    ShaderVtableInit((void *)0x009B43A4, (u8 *)g_massParticle + 0x2C,
                     (void *)0x009B45AC, (void *)0x009B458C, 1, 0);
    // real convention: ecx inherited, eax = shaderSet, stack = arg8,
    // saved30, this, <8A9050 ret>, saved5C, 1
    PshVertexStreamSetup(shaderSet, arg8, saved30, this, saved5C, 1);
    // real stack: 0x009B45CC, 0x009B45F4, saved5C, arg8
    AssetSetupVelocityShader((void *)0x009B45F4, (void *)0x009B45CC,
                             saved5C, arg8);
}
// 0x005EC880 - MassParticle cylinder setup; same shape as SetupSphere with
// the cylinder .vsh/.psh names.
// @lift 005EC880
// @this edi   (edi = ecx at entry)
// @class MassParticleSetup
// @branches 0
// @indirect 0
void MassParticleSetup::SetupCylinder(void *shaderSet, void *arg8)
{
    void *saved30 = field30;                        // +0x30
    void *saved5C = field5C;                        // +0x5C
    // real convention: ecx = 0x009B43A4, edx = g_massParticle+0x2C,
    // stack = 0x009B463C, 0x009B461C, 1, 0
    ShaderVtableInit((void *)0x009B43A4, (u8 *)g_massParticle + 0x2C,
                     (void *)0x009B463C, (void *)0x009B461C, 1, 0);
    // real convention: ecx inherited, eax = shaderSet, stack = arg8,
    // saved30, this, <8A9050 ret>, saved5C, 1
    PshVertexStreamSetup(shaderSet, arg8, saved30, this, saved5C, 1);
    // real stack: 0x009B465C, 0x009B4684, saved5C, arg8
    AssetSetupVelocityShader((void *)0x009B4684, (void *)0x009B465C,
                             saved5C, arg8);
}
// 0x005EC8F0 - MassParticle cube setup; same shape as SetupSphere with the
// cube .vsh/.psh names.
// @lift 005EC8F0
// @this edi   (edi = ecx at entry)
// @class MassParticleSetup
// @branches 0
// @indirect 0
void MassParticleSetup::SetupCube(void *shaderSet, void *arg8)
{
    void *saved30 = field30;                        // +0x30
    void *saved5C = field5C;                        // +0x5C
    // real convention: ecx = 0x009B43A4, edx = g_massParticle+0x2C,
    // stack = 0x009B46C8, 0x009B46AC, 1, 0
    ShaderVtableInit((void *)0x009B43A4, (u8 *)g_massParticle + 0x2C,
                     (void *)0x009B46C8, (void *)0x009B46AC, 1, 0);
    // real convention: ecx inherited, eax = shaderSet, stack = arg8,
    // saved30, this, <8A9050 ret>, saved5C, 1
    PshVertexStreamSetup(shaderSet, arg8, saved30, this, saved5C, 1);
    // real stack: 0x009B46E4, 0x009B4708, saved5C, arg8
    AssetSetupVelocityShader((void *)0x009B4708, (void *)0x009B46E4,
                             saved5C, arg8);
}
// 0x005ECFE0 - when the +0x60/+0x64/+0x68 pointers are all set, forwards the
// shader-set record to the PSH uploader; otherwise falls back to the
// velocity setup. shaderSet arrives in EAX, arg8 is the stack argument.
// @lift 005ECFE0
// @this edi   (edi = ecx at entry)
// @class MassParticleSetup
// @branches 3
// @indirect 0
// @extra 0x16C (the vertex record is reached with lea, never through rd/wr)
void MassParticleSetup::SetupVelocity(void *shaderSet, void *arg8)
{
    if (field60 == nullptr || field64 == nullptr || field68 == nullptr) {
        // real convention: ecx = arg8, edx = field68, eax = field64,
        // esi = shaderSet, edi = this
        AssetSetupVelocityPsh(arg8);
        return;
    }
    // real convention: ecx = field60, edx = field68, esi = this,
    // stack = arg8, shaderSet, field64, &field16C, 1
    AssetPsh(field64, field16C, 1, arg8, shaderSet);
}
// 0x005EE030 - builds an OpenGL-style orthographic projection matrix (column
// major: m00 at +0x00, m11 at +0x14, m22 at +0x28, translation at +0x30..+0x38).
// The output pointer arrives in EAX, the six floats on the stack.
// @lift 005EE030
// @this eax   (the output matrix)
// @branches 0
// @indirect 0
void BuildOrthoMatrix(float *out, float left, float right, float bottom,
                      float top, float nearPlane, float farPlane)
{
    float scaleX = 1.0f / (right - left);          // [ebp+0xC]
    float scaleY = 1.0f / (top - bottom);          // [ebp+8]
    float scaleZ = 1.0f / (nearPlane - farPlane);  // [ebp+0x14]
    out[0] = scaleX + scaleX;
    out[4] = 0.0f;
    out[8] = 0.0f;
    out[0xC] = 0.0f;
    out[0x10] = 0.0f;
    out[0x14] = scaleY + scaleY;
    out[0x18] = 0.0f;
    out[0x1C] = 0.0f;
    out[0x20] = 0.0f;
    out[0x24] = 0.0f;
    out[0x28] = scaleZ + scaleZ;
    out[0x2C] = 0.0f;
    out[0x30] = -(right + left) * scaleX;
    out[0x34] = -(top + bottom) * scaleY;
    out[0x38] = (nearPlane + farPlane) * scaleZ;
    out[0x3C] = 1.0f;
}
// 0x005EE330 - copies eight dwords into the +0x10C..+0x128 block: four from
// EDX and four from ECX. The destination arrives in EAX.
// @lift 005EE330
// @this eax
// @class AssetStreamDest
// @branches 0
// @indirect 0
void CopyStreamParams(AssetStreamDest *dest, const u32 *srcA, const u32 *srcB)
{
    dest->field10C = srcA[0];
    dest->field110 = srcA[1];
    dest->field114 = srcA[2];
    dest->field118 = srcA[3];
    dest->field11C = srcB[0];
    dest->field120 = srcB[1];
    dest->field124 = srcB[2];
    dest->field128 = srcB[3];
}
// 0x00772070 - releases a 0xCC-byte shrk_err record: when the state chain's
// flag is clear it reloads shrk_err.bin into the block and logs, then frees the
// block and returns it. Block pointer in ESI.
// @lift 00772070
// @this none (the block to free is in ESI)
// @branches 2
// @indirect 1
void *ReleaseShrkErrRecord(void *block)
{
    if (g_assetState == nullptr ||
        ((AssetState *)g_assetState)->inner->field394 == 0) {
        AssetBootLimitLoad((const char *)0x009B2AFC, (const char *)0x009B0C88,
                           block, 0xCC, 0x13);
        LogPrintfVa((const char *)0x009B2B78, 3);
    }
    --g_liveBlockCount;
    g_free(block);
    return block;
}
// 0x00744BA0 - scans the 16 0x70-byte slot records at +0x80 and returns the
// index of the first null slot pointer (4 slots per record), or 0x40.
// @lift 00744BA0
// @this ecx   (ecx walks this+0x9C; record fields are reached through it)
// @class AssetSlotTable
// @branches 5
// @indirect 0
// @delegated 0xFFFFFFE4 0x0 0x1C 0x38 (the four slot pointers of the record at this+0x80+i*0x70)
s32 AssetSlotTable::FindFreeSlot()
{
    s32 result = 0;
    AssetSlotRecord *rec = (AssetSlotRecord *)((u8 *)this + 0x80);
    do {
        if (rec->field00 == nullptr)
            return result;
        if (rec->field1C == nullptr)
            return result + 1;
        if (rec->field38 == nullptr)
            return result + 2;
        if (rec->field54 == nullptr)
            return result + 3;
        result += 4;
        rec = (AssetSlotRecord *)((u8 *)rec + 0x70);
    } while (result < 0x40);
    return result;
}
// 0x007C1880 - allocates and initialises the 0x64-byte gp-incentive record,
// registers it through 0x00433F80 and stores it into *out (EDI). Returns the
// out pointer.
// @lift 007C1880
// @this none (out is EDI; the object is fresh from OperatorNew)
// @branches 1
// @indirect 0
void **CreateGpIncentiveReward(void **out)
{
    AssetGpIncentiveReward *obj = (AssetGpIncentiveReward *)OperatorNew(0x64);
    if (obj != nullptr) {
        obj->field00 = 0;
        obj->field04 = 0;
        obj->field08 = 0;
        obj->field10 = 0;
        obj->field14 = 0;
        obj->field18 = 0;
        obj->field1C = 0;
        obj->field20 = 0;
        obj->field28 = 0;
        obj->field5C = 0;
        obj->field60 = 0;
        Memset(obj->sub2C, 0, 0x30);
    }
    *out = obj;
    AssetBinLoadString((void *)0x009FC78C, obj);
    return out;
}
// 0x0071F4C0 - normalises the current time into the event record (+0x50/
// +0x54) and reloads event_ta_last_reset.bin over it (8 bytes, loader id 9).
// The record pointer arrives in ESI; the CRT time calls go through the IAT
// slots 0x009433AC (_time64), 0x009433A0 (_localtime64), 0x009433A4
// (_mktime64).
// @lift 0071F4C0
// @this esi
// @class AssetEventRecord
// @branches 1
// @indirect 3
// @extra 0x00 (the data load is `[esi]`, with no explicit +0 offset)
void RefreshEventResetTime(AssetEventRecord *record)
{
    if (!CrtTimeHelper())
        return;
    RecordRankingParse();
    time_t now = time(nullptr);
    struct tm *parts = localtime(&now);
    time_t normalized = mktime(parts);
    record->data->field54 = (u32)((unsigned long long)normalized >> 32);
    record->data->field50 = (u32)normalized;
    AssetBootLimitLoad((const char *)0x009EE824, (const char *)0x009B0C88,
                       &record->data->field50, 8, 9);
}
// 0x005EE780 - fills the weight table: generates (count/2 + 1) Gaussian
// weights, stores them with a 0x10-byte stride, records the count and stores
// the three scalar parameters. The object is the first stack argument
// ([ebp+8]); the other four are floats/ints on the stack.
// @lift 005EE780
// @this ebx   (ebx = [ebp+8], the kernel object)
// @class MassParticleKernel
// @branches 2
// @indirect 0
// @extra 0x218 0x27C 0x280 0x284 0x288 (table via lea; scalars via float stores)
void MassParticleKernel::SetWeights(float f0C, float f10, float sigma,
                                    s32 count)
{
    float weights[8];
    s32 half = count / 2;                  // cdq / sub / sar
    weightCount = (u32)(half + 1);
    // real: eax = half, esi = half+1, edi = weights, ecx inherited, sigma on
    // the stack (the fstp overwrites the pushed ecx)
    BuildPositionWeights(sigma, weights, half + 1);
    for (s32 i = 0; i < (s32)weightCount; i++)
        weightTable[i].weight = weights[i];
    field27C = f0C;
    field280 = f10;
    field284 = 0.0f;
    field288 = 0.0f;
}
// 0x00850AA0 - stream base of the loader object: when the +0xF0 ready flag is
// set, the +0xE8 bits choose between two stream descriptors and the base is
// descriptor[1] + descriptor[0]; otherwise the result is 0. The object
// arrives in EAX.
// @lift 00850AA0
// @this eax
// @class AssetLoaderObject
// @branches 3
// @indirect 0
// @delegated 0x8 (the descriptor returned by the init call is read at +0x8/+0x0)
u32 AssetLoaderObject::GetStreamBase()
{
    if (readyF0 == 0)
        return 0;
    u32 descriptor[6];
    if ((flagsE8 & 1) != 0) {
        u32 *desc = StreamBufInit((u8 *)this + 8, descriptor);
        return desc[1] + desc[0];
    }
    if ((flagsE8 & 2) != 0) {
        u32 *desc = SharedResourceInit((u8 *)this + 0x18, descriptor);
        return desc[1] + desc[0];
    }
    return 0;
}
// 0x008A84A0 - key cache check: when the cached dwords at +0x1F4/+0x1F8
// differ from the key, stores the key and notifies the manager's +0x68 slot
// with the FrameBuffer helper result. The cache arrives in EDI, the key in
// EDX.
// @lift 008A84A0
// @this edi
// @class AssetKeyCache
// @branches 5
// @indirect 1
// @extra 0x1F4 0x1F8 (the cached dwords are reached through the running pointer edi+0x1F4)
void AssetKeyCache::CheckAndNotify(const AssetKey *key)
{
    bool mismatch = false;
    if ((u8)cachedLo != (u8)key->lo)
        mismatch = true;
    if ((u8)(cachedLo >> 8) != (u8)(key->lo >> 8))
        mismatch = true;
    if (cachedHi == key->hi && !mismatch)
        return;
    cachedLo = key->lo;
    cachedHi = key->hi;
    void *result = FrameBufferHelper8A7630(this);
    if (result == nullptr)
        return;
    AssetManager *mgr = g_assetManager;    // 0x00EC337C
    ((void (*)(AssetManager *, void *, int))mgr->vtable->slot68)(mgr, result, 0);
}
// 0x00797360 - acquires the shared .pac resource for one slot: the slot is
// owner->slots[owner->field304], at owner + index*0x180 + handleOffset. When
// the slot is empty and the owner flag is clear the resource is constructed
// from the asset name; the refcounted handle is then copied to *out and its
// refcount incremented. Parameterised form: the 21 sibling functions differ
// only in asset name and handle offset (see the wrappers below).
// @lift 00797360
// @this eax   (eax = [ebp+8], the owner; out is [ebp+0xC])
// @class PacAssetOwner
// @branches 6
// @indirect 0
// @delegated 0x14 (std::string length of the name built by 0x00402890)
static void AcquirePacSlot(PacAssetOwner *owner, PacHandleRef *out,
                           const char *assetName, u32 handleOffset)
{
    u32 index = owner->field304;                            // +0x304
    PacHandleRef *handle =
        (PacHandleRef *)((u8 *)owner + index * 0x180 + handleOffset);
    void *created = nullptr;
    bool haveName = false;
    GuestString name = {};     // default std::string (guest stores cap 0xF)

    if (handle->object == nullptr && owner->field308 == 0) {  // +0x308
        created = OperatorNew(0x44);                        // 0x00830CA0
        if (created != nullptr) {
            MsgFlashData(assetName, &name);                 // 0x00402890
            const char *text =
                name.capacity >= 0x10 ? name.data.heap : (const char *)&name;
            haveName = true;
            FileResourceVtableInit(created, text);          // 0x00606B90
        }
    }
    New8ByteBlock();                                       // 0x00886910
    if (haveName)
        StdStringDtor(&name);                              // 0x00404710
    out->object = handle->object;
    out->ref = handle->ref;
    if (out->ref != nullptr)
        ++*out->ref;
}
// 0x00797450 - same body as 0x00797360 with asset "common_tex/tex/cart_p00.pac"
// and handle offset 0x14.
// @lift 00797450
// @check manual
// @note identical to 0x00797360 modulo the asset name and the handle offset
// @branches 6
// @indirect 0
void AcquireCartP00Pac(PacAssetOwner *owner, PacHandleRef *out)
{
    AcquirePacSlot(owner, out, (const char *)0x009FA3A4, 0x14);
}
// 0x00797540 - same body as 0x00797360 with asset "common_tex/tex/popup_atr.pac"
// and handle offset 0x24.
// @lift 00797540
// @check manual
// @note identical to 0x00797360 modulo the asset name and the handle offset
// @branches 6
// @indirect 0
void AcquirePopupAtrPac(PacAssetOwner *owner, PacHandleRef *out)
{
    AcquirePacSlot(owner, out, (const char *)0x009FA2BC, 0x24);
}
// 0x00797630 - same body as 0x00797360 with asset "common_tex/tex/popup_bana.pac"
// and handle offset 0x2c.
// @lift 00797630
// @check manual
// @note identical to 0x00797360 modulo the asset name and the handle offset
// @branches 6
// @indirect 0
void AcquirePopupBanaPac(PacAssetOwner *owner, PacHandleRef *out)
{
    AcquirePacSlot(owner, out, (const char *)0x009FA2DC, 0x2c);
}
// 0x00797720 - same body as 0x00797360 with asset "common_tex/tex/popup_bg.pac"
// and handle offset 0x34.
// @lift 00797720
// @check manual
// @note identical to 0x00797360 modulo the asset name and the handle offset
// @branches 6
// @indirect 0
void AcquirePopupBgPac(PacAssetOwner *owner, PacHandleRef *out)
{
    AcquirePacSlot(owner, out, (const char *)0x009F71C4, 0x34);
}
// 0x00797810 - same body as 0x00797360 with asset "common_tex/tex/syogou.pac"
// and handle offset 0x3c.
// @lift 00797810
// @check manual
// @note identical to 0x00797360 modulo the asset name and the handle offset
// @branches 6
// @indirect 0
void AcquireSyogouPac(PacAssetOwner *owner, PacHandleRef *out)
{
    AcquirePacSlot(owner, out, (const char *)0x009FA2FC, 0x3c);
}
// 0x00797900 - same body as 0x00797360 with asset "common_tex/tex/avatar_s.pac"
// and handle offset 0x44.
// @lift 00797900
// @check manual
// @note identical to 0x00797360 modulo the asset name and the handle offset
// @branches 6
// @indirect 0
void AcquireAvatarSPac(PacAssetOwner *owner, PacHandleRef *out)
{
    AcquirePacSlot(owner, out, (const char *)0x009DADA8, 0x44);
}
// 0x007979F0 - same body as 0x00797360 with asset "common_tex/tex/union.pac"
// and handle offset 0x4c.
// @lift 007979F0
// @check manual
// @note identical to 0x00797360 modulo the asset name and the handle offset
// @branches 6
// @indirect 0
void AcquireUnionPac(PacAssetOwner *owner, PacHandleRef *out)
{
    AcquirePacSlot(owner, out, (const char *)0x009FA3C0, 0x4c);
}
// 0x00797C90 - same body as 0x00797360 with asset "common_tex/tex/avatar_hf.pac"
// and handle offset 0x64.
// @lift 00797C90
// @check manual
// @note identical to 0x00797360 modulo the asset name and the handle offset
// @branches 6
// @indirect 0
void AcquireAvatarHfPac(PacAssetOwner *owner, PacHandleRef *out)
{
    AcquirePacSlot(owner, out, (const char *)0x009DB80C, 0x64);
}
// 0x00797D80 - same body as 0x00797360 with asset "common_tex/tex/area_name_area.pac"
// and handle offset 0xa4.
// @lift 00797D80
// @check manual
// @note identical to 0x00797360 modulo the asset name and the handle offset
// @branches 6
// @indirect 0
void AcquireAreaNameAreaPac(PacAssetOwner *owner, PacHandleRef *out)
{
    AcquirePacSlot(owner, out, (const char *)0x009FA3DC, 0xa4);
}
// 0x00797E70 - same body as 0x00797360 with asset "common_tex/tex/area_name_block.pac"
// and handle offset 0xac.
// @lift 00797E70
// @check manual
// @note identical to 0x00797360 modulo the asset name and the handle offset
// @branches 6
// @indirect 0
void AcquireAreaNameBlockPac(PacAssetOwner *owner, PacHandleRef *out)
{
    AcquirePacSlot(owner, out, (const char *)0x009FA400, 0xac);
}
// 0x00797F60 - same body as 0x00797360 with asset "common_tex/tex/area_pie_area_nomal.pac"
// and handle offset 0xb4.
// @lift 00797F60
// @check manual
// @note identical to 0x00797360 modulo the asset name and the handle offset
// @branches 6
// @indirect 0
void AcquireAreaPieAreaNomalPac(PacAssetOwner *owner, PacHandleRef *out)
{
    AcquirePacSlot(owner, out, (const char *)0x009FA424, 0xb4);
}
// 0x00798050 - same body as 0x00797360 with asset "common_tex/tex/area_pie_area_clear.pac"
// and handle offset 0xbc.
// @lift 00798050
// @check manual
// @note identical to 0x00797360 modulo the asset name and the handle offset
// @branches 6
// @indirect 0
void AcquireAreaPieAreaClearPac(PacAssetOwner *owner, PacHandleRef *out)
{
    AcquirePacSlot(owner, out, (const char *)0x009FA44C, 0xbc);
}
// 0x00798140 - same body as 0x00797360 with asset "common_tex/tex/area_pie_block.pac"
// and handle offset 0xc4.
// @lift 00798140
// @check manual
// @note identical to 0x00797360 modulo the asset name and the handle offset
// @branches 6
// @indirect 0
void AcquireAreaPieBlockPac(PacAssetOwner *owner, PacHandleRef *out)
{
    AcquirePacSlot(owner, out, (const char *)0x009FA474, 0xc4);
}
// 0x00798230 - same body as 0x00797360 with asset "common_tex/tex/item_l.pac"
// and handle offset 0xe4.
// @lift 00798230
// @check manual
// @note identical to 0x00797360 modulo the asset name and the handle offset
// @branches 6
// @indirect 0
void AcquireItemLPac(PacAssetOwner *owner, PacHandleRef *out)
{
    AcquirePacSlot(owner, out, (const char *)0x009FA498, 0xe4);
}
// 0x00798320 - same body as 0x00797360 with asset "common_tex/tex/tips.pac"
// and handle offset 0x114.
// @lift 00798320
// @check manual
// @note identical to 0x00797360 modulo the asset name and the handle offset
// @branches 6
// @indirect 0
void AcquireTipsPac(PacAssetOwner *owner, PacHandleRef *out)
{
    AcquirePacSlot(owner, out, (const char *)0x009FA334, 0x114);
}
// 0x00798410 - same body as 0x00797360 with asset "common_tex/tex/area_base.pac"
// and handle offset 0x11c.
// @lift 00798410
// @check manual
// @note identical to 0x00797360 modulo the asset name and the handle offset
// @branches 6
// @indirect 0
void AcquireAreaBasePac(PacAssetOwner *owner, PacHandleRef *out)
{
    AcquirePacSlot(owner, out, (const char *)0x009FA35C, 0x11c);
}
// 0x00798500 - same body as 0x00797360 with asset "common_tex/tex/popup_area.pac"
// and handle offset 0x124.
// @lift 00798500
// @check manual
// @note identical to 0x00797360 modulo the asset name and the handle offset
// @branches 6
// @indirect 0
void AcquirePopupAreaPac(PacAssetOwner *owner, PacHandleRef *out)
{
    AcquirePacSlot(owner, out, (const char *)0x009FA4B4, 0x124);
}
// 0x00798790 - same body as 0x00797360 with asset "common_tex/tex/course_map_p00_g00.pac"
// and handle offset 0x164.
// @lift 00798790
// @check manual
// @note identical to 0x00797360 modulo the asset name and the handle offset
// @branches 6
// @indirect 0
void AcquireCourseMapP00G00Pac(PacAssetOwner *owner, PacHandleRef *out)
{
    AcquirePacSlot(owner, out, (const char *)0x009F6E8C, 0x164);
}
// 0x00798880 - same body as 0x00797360 with asset "common_tex/tex/frame.pac"
// and handle offset 0x16c.
// @lift 00798880
// @check manual
// @note identical to 0x00797360 modulo the asset name and the handle offset
// @branches 6
// @indirect 0
void AcquireFramePac(PacAssetOwner *owner, PacHandleRef *out)
{
    AcquirePacSlot(owner, out, (const char *)0x009ECA20, 0x16c);
}
// 0x00798970 - same body as 0x00797360 with asset "common_tex/tex/chara_p00.pac"
// and handle offset 0x174.
// @lift 00798970
// @check manual
// @note identical to 0x00797360 modulo the asset name and the handle offset
// @branches 6
// @indirect 0
void AcquireCharaP00Pac(PacAssetOwner *owner, PacHandleRef *out)
{
    AcquirePacSlot(owner, out, (const char *)0x009DA1DC, 0x174);
}
// 0x00798A60 - same body as 0x00797360 with asset "common_tex/tex/course_name_p02.pac"
// and handle offset 0x17c.
// @lift 00798A60
// @check manual
// @note identical to 0x00797360 modulo the asset name and the handle offset
// @branches 6
// @indirect 0
void AcquireCourseNameP02Pac(PacAssetOwner *owner, PacHandleRef *out)
{
    AcquirePacSlot(owner, out, (const char *)0x009F6B14, 0x17c);
}
// 0x00684B20 - resolves the normal-kart entry (default 0x009C53B4 when the
// selector is 3 and the +0x21C flag is set), lazily creates the 0x228-byte
// record for the active +0x894 slot, and releases the +0x258 slot when
// present. Two stack arguments, ret 8.
// @lift 00684B20
// @this ebx   (ebx = [ebp+8], the owner)
// @class NormalKartOwner
// @branches 5
// @indirect 0
// @extra 0x258 0x894 (indexed arrays reached through ebx + index*4)
void NormalKartResolve(NormalKartOwner *owner, void *arg)
{
    void *entry;
    if (owner->field224 == 3 && owner->field21C != 0) {  // +0x224, +0x21C
        entry = (void *)0x009C53B4;
    } else {
        u32 index = owner->field22C + owner->field224 * 4;  // +0x22C
        void *item = ((void **)0x00A90820)[index];
        entry = *(void **)((u8 *)item + owner->field228 * 8 + 4);  // +0x228
    }
    void *slot = *(void **)((u8 *)owner + owner->field8A4 * 4 + 0x894);
    if (*(u32 *)((u8 *)slot + 0x108) == 0) {
        void *object = OperatorNew(0x228);              // 0x00830CA0
        if (object != nullptr) {
            ((u32 *)object)[0] = 0;
            ((u32 *)object)[1] = 0;
            ((u32 *)object)[2] = 0;
            ((u32 *)object)[3] = 0;
            *(u16 *)((u8 *)object + 0x18) = 1;
            *(u32 *)((u8 *)object + 0x1C) = 0;
        }
        *(void **)((u8 *)slot + 0x108) = object;
        ClSkinMeshTestCreate(object, arg);             // 0x008479D0
    }
    void *releaseTarget =
        *(void **)((u8 *)owner + owner->field8A4 * 4 + 0x258);
    if (releaseTarget != entry)
        ClSkinMeshTestCreateEx(releaseTarget);         // 0x0068AA00
}
// 0x0074C980 - keyed lookup in the ranking container: compares the five key
// dwords with the node fields at +0x0C..+0x1C and writes the matching node (or
// the end pointer) through the out slot. The key arrives in EAX, the
// container in ECX, the out slot is the stack argument.
// @lift 0074C980
// @this edi   (edi = ecx at entry)
// @class AssetRecordRanking
// @branches 7
// @indirect 0
AssetRankingNode **AssetRecordRanking::Find(const AssetRankingKey *key,
                                            AssetRankingNode **out)
{
    AssetRankingNode *node = (AssetRankingNode *)ClDrawKartObjMember(this); // 0x0074DBF0
    AssetRankingNode *last = end;                    // +0x04
    if (node != last) {
        s32 diff = (s32)(key->k0 - node->n0);
        if (diff == 0)
            diff = (s32)(key->k1 - node->n1);
        if (diff == 0)
            diff = (s32)(key->k2 - node->n2);
        if (diff == 0)
            diff = (s32)(key->k3 - node->n3);
        if (diff == 0)
            diff = (s32)(key->k4 - node->n4);
        if (diff >= 0) {
            *out = node;
            return out;
        }
    }
    *out = last;
    return out;
}
// 0x006CB3C0 - when the item-pro-category state is 3, opens the record at
// 0x009A046C, copies 0x86 bytes (zero-extended) from its +0x18 string into the
// global table at 0x00A8EDB8 and tears the record down. Returns EDI
// unchanged. The SEH frame is compiler scaffolding.
// @lift 006CB3C0
// @this none (the return value is EDI; the source string comes from the local record)
// @branches 3
// @indirect 0
void *LoadItemProCategory(void *ediValue)
{
    if (g_itemProCategory[0] == 3) {                  // 0x00A8EDB8
        ItemCategoryRecord record;
        record.field00 = 0;
        record.field04 = 0;
        record.field08 = 0;
        record.field10 = 0;
        record.field14 = 0;
        record.field18 = 0;
        record.field1C = 0;
        record.field20 = 0;
        record.field28 = 0;
        record.field2C = 0;
        record.field30 = 0;
        record.field34 = 0;
        record.field38 = 0;
        record.field3C = 0;
        record.field40 = 0;
        record.field44 = nullptr;
        record.field48 = 0;
        AssetMapLookupOrOpen((void *)0x009A046C, &record);  // 0x00433E10
        void *entry = record.field44;                // +0x44
        const char *src = entry != nullptr ? (const char *)entry + 0x18 : nullptr;
        u32 *dst = g_itemProCategory;
        do {
            *dst = *(const u8 *)src;
            dst++;
            src += 4;
        } while (dst < g_itemProCategory + 0x86);
        WorkerThreadTeardown(&record);               // 0x008494D0
    }
    return ediValue;
}
}
