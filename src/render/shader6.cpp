// ---------------------------------------------------------------------------
// shader6.cpp - the shader reflection body 0x008AA1E0 (continuation pass
// cont-backend6-res).
// ---------------------------------------------------------------------------
#include <cstring>
#include "mkdx/render/shader6.h"
namespace d3d10_draw {
// ---------------------------------------------------------------------------
// 0x008AA1E0 - reflect a compiled shader
// ---------------------------------------------------------------------------
// 0x008AA1E0 - thiscall (this ECX -> ESI) with three stack arguments
// ([ebp+8]=arg8, [ebp+0xC]=argC, [ebp+0x10]=arg10) and a hidden EDX input.
// The body:
//   * asks the D3D10 device [0xEC337C] (vtable +0x13C and +0x148) for the
//     constant-block descriptors of this+0x20 / this+0x24, filling this+0x08
//     and this+0x0C; any failure returns false after 0x8AA630;
//   * resolves two block objects through the indirect helper [0x94375C]
//     (arg8 / EDX with this+0x20 / this+0x24 and a local out pointer), then
//     seeds the 4-dword array [ebp-0x1DC] with {2, 4, 0x10000, 0};
//   * for both blocks: vtable +0x0C fills the descriptor at [ebp-0x284],
//     then a loop over its +0x0C count reads each element (vtable +0x10,
//     then +0x00 into [ebp-0x214]) and keeps [element+0x6C] at [ebp-0x1E0];
//     when that is non-zero the device vtable +0x11C is called with it and
//     this+0x10 / this+0x14. The last element pointers are kept at
//     [ebp-0x1F8] (first block) and [ebp-0x1F0] (second block);
//   * builds two parallel name tables (0xA58BB8..0xA58C84 into this+0xB8,
//     0xA58C88..0xA58CCC into this+0x184): each name becomes a std::string
//     (0x404BA0) and is handed to 0x8A9880 / 0x8A9A60 with the element
//     captured before (the first helper receives the second block's element
//     in ECX - the original reuses the slot);
//   * releases both block objects and zeroes the [ebp-0x1DC] array;
//   * when arg10 > 0 walks arg10 0x10-byte index entries: for each, appends
//     the semantic name of the indexed entry (0x8A9C50) to a 0x1C-byte
//     record and accumulates it into the [ebp-0x1DC] array;
//   * finally calls device vtable +0x138 with the record array, arg10, arg8,
//     this+0x20 and this+0x04; zero returns true, otherwise the five
//     interfaces at this+0x04..+0x14 are released through vtable +0x08,
//     this+0x20/+0x24 are cleared and false is returned.
// Note: the std::string is modelled as its MSVC 0x1C-byte SSO layout; the
// stack arrays [ebp-0x1CC] (0x1C-byte records) and [ebp-0x1DC] (4 dwords)
// are indexed by the original, their extents are not bounds in the image.
// @lift 008AA1E0
// @this esi the shader object (arrives in ECX)
// @class ShaderReflectObject
// @branches 26
// @indirect 20
// @extra 0x04 0xB8 0x184   (reached by lea/add, not by a load or store)
// @delegatedGlobals 0xA57ABC   (/GS cookie, compiler prologue only)
bool ShaderReflect(ShaderReflectObject *self, GuestPtr edxArg, u32 arg8,
                   u32 argC, s32 arg10)
{
    GuestPtr device = g_pD3D10DeviceEC337C;        // 0x00EC337C
    bool ok = [&]() -> bool {
        // 0x008AA1F3: first constant-block reflection.
        if (VCallRet(device, 0x13C, arg8, self->resource20,
                     &self->field08) != 0)
            return false;
        if (VCallRet(device, 0x148, edxArg, self->resource24,
                     &self->field0C) != 0)
            return false;

        // 0x008AA266: resolve the two block objects.
        u32 object1E4 = 0;                          // [ebp-0x1E4]
        u32 object1EC = 0;                          // [ebp-0x1EC]
        u32 current1E0 = 0;                        // [ebp-0x1E0]
        u32 element1F8 = 0;                        // [ebp-0x1F8]
        u32 element1F0 = 0;                        // [ebp-0x1F0]
        if (reinterpret_cast<u32 (*)(u32, u32, u32 *)>(AsPointer(
                g_fn94375C))(arg8, self->resource20, &object1E4) != 0)
            return false;
        if (reinterpret_cast<u32 (*)(u32, u32, u32 *)>(AsPointer(
                g_fn94375C))(edxArg, self->resource24, &object1EC) != 0)
            return false;

        // 0x008AA2A4: seed the accumulator array, then describe block 1.
        u32 counts1DC[4];                          // [ebp-0x1DC]
        counts1DC[0] = 2;
        counts1DC[1] = 4;
        counts1DC[2] = 0x10000;
        counts1DC[3] = 0;
        ShaderDesc desc284;                        // [ebp-0x284]
        ElementDesc element214;                    // [ebp-0x214]
        VCall(object1E4, 0x0C, &desc284);
        for (u32 i = 0; i < desc284.count0C; ++i) { // +0x0C
            GuestPtr element = VCallRet(object1E4, 0x10, i);
            VCall(element, 0x00, &element214);
            current1E0 = element214.field6C;        // +0x6C
            element1F8 = element;
        }
        if (current1E0 != 0) {
            if (VCallRet(device, 0x11C, &current1E0, 0u,
                         &self->field10) != 0)
                return false;
        }

        // 0x008AA357: describe block 2.
        VCall(object1EC, 0x0C, &desc284);
        for (u32 i = 0; i < desc284.count0C; ++i) { // +0x0C
            GuestPtr element = VCallRet(object1EC, 0x10, i);
            VCall(element, 0x00, &element214);
            current1E0 = element214.field6C;        // +0x6C
            element1F0 = element;
        }
        if (current1E0 != 0) {
            if (VCallRet(device, 0x11C, &current1E0, 0u,
                         &self->field14) != 0)
                return false;
        }

        // 0x008AA3E4: the first name table.
        u32 *dest = &self->nameTableB8[0];          // +0xB8
        for (const GuestPtr *names = reinterpret_cast<const GuestPtr *>(
                 AsPointer(g_nameTableA58BB8));     // 0x00A58BB8
             names < reinterpret_cast<const GuestPtr *>(
                 AsPointer(g_nameTableEndA58C84)); // 0x00A58C84
             ++names, ++dest) {
            GuestString str;                       // [ebp-0x374]
            str.capacity = 0xF;                    // +0x14
            str.size = 0;                          // +0x10
            str.buffer[0] = 0;                      // +0x00
            const char *text = reinterpret_cast<const char *>(
                AsPointer(*names));
            StdStringAssign(AsGuestPtr(&str), text,
                            static_cast<u32>(strlen(text))); // 0x00404BA0
            *dest = d3d10_draw_helper_008A9880(
                element1F0, element1F8, str);       // 0x008A9880
        }

        // 0x008AA470: the second name table.
        dest = &self->nameTable184;                // +0x184
        for (const GuestPtr *names = reinterpret_cast<const GuestPtr *>(
                 AsPointer(g_nameTableA58C88));     // 0x00A58C88
             names < reinterpret_cast<const GuestPtr *>(
                 AsPointer(g_nameTableEndA58CCC)); // 0x00A58CCC
             ++names, ++dest) {
            GuestString str;                       // [ebp-0x374]
            str.capacity = 0xF;                    // +0x14
            str.size = 0;                          // +0x10
            str.buffer[0] = 0;                      // +0x00
            const char *text = reinterpret_cast<const char *>(
                AsPointer(*names));
            StdStringAssign(AsGuestPtr(&str), text,
                            static_cast<u32>(strlen(text))); // 0x00404BA0
            *dest = d3d10_draw_helper_008A9A60(
                object1EC, object1E4, str);         // 0x008A9A60
        }

        // 0x008AA4D9: release the two block objects.
        if (object1E4 != 0) {
            VCall(object1E4, 0x08);
            object1E4 = 0;
        }
        if (object1EC != 0) {
            VCall(object1EC, 0x08);
            object1EC = 0;
        }

        // 0x008AA505: the accumulator array is reset, then arg10 records are
        // walked.
        for (u32 &v : counts1DC)
            v = 0;
        u8 records1CC[0x1C * 16];                   // [ebp-0x1CC]
        if (arg10 > 0) {
            const u8 *indexRecord = reinterpret_cast<const u8 *>(
                AsPointer(static_cast<GuestPtr>(argC))); // [ebp-0x200]
            u8 *record = records1CC;
            s32 remaining = arg10;
            do {
                u32 index = *reinterpret_cast<const u32 *>(indexRecord);
                u32 base = counts1DC[index];       // [ebp + index*4 - 0x1DC]
                u32 length = shader_semantic_name(
                    AsGuestPtr(record),
                    reinterpret_cast<const u32 *>(indexRecord),
                    base);                         // 0x008A9C50
                indexRecord += 0x10;
                record += 0x1C;
                --remaining;
                counts1DC[index] = base + length;
            } while (remaining != 0);
        }

        // 0x008AA572: final device call with the record array.
        if (VCallRet(device, 0x138, records1CC, arg10, arg8,
                     self->resource20, &self->field04) == 0)
            return true;

        // 0x008AA5A3: failure cleanup.
        if (self->field04 != 0) {
            VCall(self->field04, 0x08);
            self->field04 = 0;                     // +0x04
        }
        if (self->field08 != 0) {
            VCall(self->field08, 0x08);
            self->field08 = 0;                     // +0x08
        }
        if (self->field0C != 0) {
            VCall(self->field0C, 0x08);
            self->field0C = 0;                     // +0x0C
        }
        if (self->field10 != 0) {
            VCall(self->field10, 0x08);
            self->field10 = 0;                     // +0x10
        }
        if (self->field14 != 0) {
            VCall(self->field14, 0x08);
            self->field14 = 0;                     // +0x14
        }
        self->resource20 = 0;                      // +0x20
        self->resource24 = 0;                      // +0x24
        return false;
    }();
    if (!ok)
        Shader__helper_008AA630();                 // 0x008AA630
    return ok;
}
}
