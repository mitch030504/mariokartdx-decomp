// network_chunk4k - B17-net continuation slice 4c3.
// 0x0067 clone-kart profile dump, 0x0067 draw-object helpers.
// Reconstructed from B17-net/lift/<VA>.c.
#include "mkdx/net/network_chunk4c3.h"
#include <cstring>
namespace mkdx {
    namespace net {
extern void kartLog_00830E90(const char *format, ...);  // 00830E90
// @lift 006756A0
// @branches 3
// @indirect 0
//
// Clone-kart profile debug dump. Two global objects are printed: the profile
// at 0xEAEE5C (std::string blocks at +0x0 and +0x38, integers after) and the
// setting object at 0xEAEEA4 (+0x2C, +0x30 and a 3-entry 0x9C-stride record
// array at +0x108). Each line is one call to the logger 0x00830E90 with the
// format string and the field. String blocks are MSVC std::string layout:
// capacity at +0x14, heap pointer at +0x0 when capacity >= 0x10.
void clonekart_log_write_006756A0()
{
    const uint8_t *const setting = reinterpret_cast<const uint8_t *>(uintptr_t(g_carSetting));
    uint8_t *profile = reinterpret_cast<uint8_t *>(uintptr_t(g_carDisplay));

    const auto u32 = [](const uint8_t *base, uint32_t off) {
        return *reinterpret_cast<const uint32_t *>(base + off);
    };
    const auto f32 = [](const uint8_t *base, uint32_t off) {
        return *reinterpret_cast<const float *>(base + off);
    };
    const auto stringData = [](const uint8_t *block) -> uint32_t {
        return *reinterpret_cast<const uint32_t *>(block + 0x14) >= 0x10
                   ? *reinterpret_cast<const uint32_t *>(block)
                   : reinterpret_cast<uint32_t>(uintptr_t(block));
    };
    const auto logValue = [](const char *format, uint32_t value) {
        kartLog_00830E90(format, value);
    };

    kartLog_00830E90(g_text9BEC20);
    kartLog_00830E90(g_text9BEC70);
    logValue(g_text9BEC88, stringData(profile));
    logValue(g_text9BEC9C, stringData(profile + 0x38));
    logValue(g_text9BECB0, u32(profile, 0x8C));
    logValue(g_text9BECC4, u32(profile, 0xD4));
    logValue(g_text9BECD8, u32(profile, 0x94));
    logValue(g_text9BECEC, u32(profile, 0x98));
    logValue(g_text9BED00, u32(profile, 0xB4));
    logValue(g_text9BED14, u32(setting, 0x2C));
    logValue(g_text9BED28, u32(profile, 0xA0));
    logValue(g_text9BED3C, u32(setting, 0x30));
    logValue(g_text9BED50, u32(profile, 0xA8));
    logValue(g_text9BED64, u32(profile, 0xBC));
    logValue(g_text9BED78, u32(profile, 0xC0));
    logValue(g_text9BED8C, u32(profile, 0xC4));
    logValue(g_text9BEDA0, u32(profile, 0xC8));
    logValue(g_text9BEDB4, u32(profile, 0xCC));
    logValue(g_text9BEDC8, u32(profile, 0xD0));

    uint8_t *entry = reinterpret_cast<uint8_t *>(
        uintptr_t(u32(setting, 0x108)));
    for (uint32_t i = 0; i < 3; ++i, entry += 0x9C) {
        logValue(g_text9BEDDC, i + 1);
        logValue(g_text9BEC88, stringData(entry - 0x20));
        logValue(g_text9BEC9C, stringData(entry));
        logValue(g_text9BECB0, u32(entry, 0x20));
        logValue(g_text9BEDF8, u32(entry, 0x24));
        logValue(g_text9BECC4, u32(entry, 0x28));
        logValue(g_text9BECD8, u32(entry, 0x2C));
        logValue(g_text9BECEC, u32(entry, 0x30));
        logValue(g_text9BED00, u32(entry, 0x34));
        logValue(g_text9BEE0C, u32(entry, 0x3C));
        logValue(g_text9BED14, u32(entry, 0x40));
        logValue(g_text9BED28, u32(entry, 0x44));
        logValue(g_text9BED3C, u32(entry, 0x48));
        logValue(g_text9BED50, u32(entry, 0x4C));
        logValue(g_text9BED64, u32(entry, 0x50));
        logValue(g_text9BED78, u32(entry, 0x54));
        logValue(g_text9BED8C, u32(entry, 0x58));
        logValue(g_text9BEDA0, u32(entry, 0x5C));
        logValue(g_text9BEDB4, u32(entry, 0x60));
        logValue(g_text9BEDC8, u32(entry, 0x64));
        kartLog_00830E90(g_text9BEE20, (double)f32(entry, 0x68));
        kartLog_00830E90(g_text9BEE34, (double)f32(entry, 0x6C));
        kartLog_00830E90(g_text9BEE48, (double)f32(entry, 0x70));
        logValue(g_text9BEE5C, u32(entry, 0x74));
    }
}
extern void std_string_assign_00404BA0(void *block, const char *text, uint32_t length);  // 00404BA0
// @lift 0069FE40
// @this esi
// @class NetPlaydataObject
// @branches 4
// @indirect 1
// @extra 0x188
//
// Play-data object constructor/initialiser (object arrives in ESI, no stack
// args). Eight string blocks are assigned the literal at 0x99CEA0 with
// length 0, every scalar is initialised to 0 or -1, the [0x1B4,0x1BC) range
// is zeroed, the [0x1D0,0x1D4) vector is reset through the memmove IAT slot
// 0x009434BC (length is always 0, the standard clear pattern), and the float
// range [0x2B4,0x2CC) is filled with zeros. Field offsets are literal.
void initPlaydataObject_0069FE40(NetPlaydataObject *self)
{
    uint8_t *const base = reinterpret_cast<uint8_t *>(self);
    std_string_assign_00404BA0(base + 0x004, g_emptyString, 0);
    std_string_assign_00404BA0(base + 0x020, g_emptyString, 0);
    std_string_assign_00404BA0(base + 0x03C, g_emptyString, 0);
    std_string_assign_00404BA0(base + 0x0FC, g_emptyString, 0);
    std_string_assign_00404BA0(base + 0x074, g_emptyString, 0);
    std_string_assign_00404BA0(base + 0x090, g_emptyString, 0);
    std_string_assign_00404BA0(base + 0x058, g_emptyString, 0);
    std_string_assign_00404BA0(base + 0x0AC, g_emptyString, 0);

    self->field_C8 = 0x0;
    self->field_CC = 0x0;
    self->field_D8 = 0xFFFFFFFF;
    self->field_11C = 0x0;
    self->field_120 = 0x0;
    self->field_124 = 0x0;
    self->field_128 = 0x0;
    self->field_12C = 0x0;
    self->field_130 = 0x0;
    self->field_134 = 0x0;
    self->field_138 = 0xFFFFFFFF;
    self->field_13C = 0xFFFFFFFF;
    self->field_140 = 0x0;
    self->field_144 = 0x0;
    self->field_148 = 0x0;
    self->field_14C = 0x0;
    self->field_150 = 0x0;
    self->field_154 = 0x1;
    self->field_158 = 0x1;
    self->field_15C = 0x1;
    self->field_E0 = 0x0;
    self->field_E4 = 0x0;
    self->field_E8 = 0x0;
    self->field_EC = 0x0;
    self->field_F0 = 0x0;
    self->field_F4 = 0x0;
    self->field_F8 = 0x0;
    self->field_184 = 0x0;
    self->field_18C = 0x0;
    self->field_190 = 0x0;
    self->field_160 = 0x0;
    self->field_164 = 0x0;
    self->field_168 = 0x0;
    self->field_16C = 0x0;
    self->field_170 = 0x0;
    self->field_174 = 0x0;
    self->field_1E0 = 0xFFFFFFFF;
    self->field_1E4 = 0xFFFFFFFF;
    self->field_1EC = 0x0;
    self->field_1E8 = 0x0;
    self->field_1F0 = 0xFFFFFFFF;
    self->field_1F4 = 0xFFFFFFFF;
    self->field_1FC = 0x0;
    self->field_1F8 = 0x0;
    self->field_200 = 0xFFFFFFFF;
    self->field_204 = 0xFFFFFFFF;
    self->field_20C = 0x0;
    self->field_208 = 0x0;
    self->field_210 = 0xFFFFFFFF;
    self->field_214 = 0xFFFFFFFF;
    self->field_21C = 0x0;
    self->field_218 = 0x0;
    self->field_220 = 0xFFFFFFFF;
    self->field_224 = 0xFFFFFFFF;
    self->field_22C = 0x0;
    self->field_228 = 0x0;
    self->field_230 = 0xFFFFFFFF;
    self->field_234 = 0xFFFFFFFF;
    self->field_23C = 0x0;
    self->field_238 = 0x0;
    self->field_240 = 0xFFFFFFFF;
    self->field_244 = 0xFFFFFFFF;
    self->field_24C = 0x0;
    self->field_248 = 0x0;
    self->field_250 = 0xFFFFFFFF;
    self->field_254 = 0xFFFFFFFF;
    self->field_25C = 0x0;
    self->field_258 = 0x0;
    self->field_260 = 0xFFFFFFFF;
    self->field_264 = 0xFFFFFFFF;
    self->field_26C = 0x0;
    self->field_268 = 0x0;
    self->field_270 = 0xFFFFFFFF;
    self->field_274 = 0xFFFFFFFF;
    self->field_27C = 0x0;
    self->field_278 = 0x0;
    self->field_180 = 0x0;
    self->field_178 = 0x0;
    self->field_17C = 0x0;
    self->field_194 = 0x0;
    self->field_198 = 0x0;
    self->field_19C = 0x0;
    self->field_1A0 = 0xFFFFFFFF;
    self->field_1A4 = 0x0;
    self->field_1A8 = 0x0;
    self->field_1AC = 0x0;
    self->field_1B0 = 0x0;

    if (base + 0x1B4 != base + 0x1BC)
        std::memset(base + 0x1B4, 0, 0x1BC - 0x1B4);

    self->field_1BC = 0x0;
    self->field_1C0 = 0x0;
    self->field_1C4 = 0x0;
    self->field_1C8 = 0x0;
    self->field_1CC = 0x0;

    if (self->field_1D0 != self->field_1D4) {
        const uint32_t bytes = ((self->field_1D4 - self->field_1D4) >> 2) * 4;
        g_memmove(reinterpret_cast<void *>(uintptr_t(self->field_1D0)),
                  reinterpret_cast<void *>(uintptr_t(self->field_1D4)), bytes);
        self->field_1D4 = self->field_1D0;
    }

    self->field_280 = 0x0;
    self->field_284 = 0x0;
    self->field_288 = 0x0;
    self->field_28C = 0x0;
    self->field_290 = 0x0;
    self->field_294 = 0x0;
    self->field_298 = 0x0;
    self->field_29C = 0x0;
    self->field_2A0 = 0x0;
    self->field_2A4 = 0x0;
    self->field_2A8 = 0x0;
    self->field_2AC = 0x0;
    self->field_2B0 = 0x0;

    for (uint32_t off = 0x2B4; off != 0x2CC; off += 4)
        *reinterpret_cast<float *>(base + off) = 0.0f;

    self->field_2AC = 0x0;
    self->field_D0 = 0x0;
    self->field_D4 = 0x0;
    self->field_2D0 = 0x0;
    self->field_2E0 = 0x0;
    self->field_2E8 = 0x0;
    self->field_2E4 = 0x0;
    self->field_2DC = 0xFFFFFFFF;
}
    }
}
