#pragma once
// Render-graph pass helpers, second set (B12-render continuation).
#include <stdint.h>
namespace render {
// Partial view of the renderer object at 0x00EAD0B0 (the d3d10 group's header
// has the full class; the type corpus names it mkdx_no_rtti_scene_root). The
// members ascend by address; fields are added by the pass that needs them.
struct RendererTargets {
    int32_t  field00;   // +0x0000 LIKELY camera/effect slot count (clamps +0xEC29B8)
    float    float04;   // +0x0004 LIKELY per-frame angle delta
    float    float08;   // +0x0008 LIKELY accumulated angle
    uint8_t  pad0C[0x340]; // +0x000C
    int32_t  field34C;  // +0x034C LIKELY pass selector (2 full pass, 1 simple pass, else return)
    uint8_t  pad350[0x2D8]; // +0x0350
    void*    field628;  // +0x628 LIKELY argument of the +0x106A4 object's +0x64 method (pass 20)
    void*    field62C;   // +0x62C MRT source for pass 19
    uint8_t  pad630[0x30]; // +0x630
    uint8_t  field660[4]; // +0x660 address published to +0x10624
    uint8_t  pad664[0x10C]; // +0x664
    void*    field770;  // +0x770 MRT slot 0 of the pass-16 binds / 0x40F380 argument
    uint8_t  pad774[0x140]; // +0x774
    void*    field8B0;  // +0x8B0 copied into the +0x4498 block (pass 24)
    void*    field8B8;    // +0x8B8 depth-stencil target
    uint8_t  pad8BC[0x13C]; // +0x8BC
    void*    field9F8;   // +0x9F8 MRT slot read by pass 12
    uint8_t  pad9FC[0x144]; // +0x9FC
    void*    fieldB40;   // +0xB40 depth target passed to device +0x90 in pass 3
    uint8_t  padB44[0x13C]; // +0x0B44
    void*    fieldC80;  // +0x0C80 LIKELY render target used when +0x5E74 is set
    uint8_t  padC84[0xA50]; // +0x0C84
    uint8_t  field16D4[0x144]; // +0x16D4 LIKELY array of 0x144-byte camera/effect records
    uint8_t  pad1818[0x2A4C]; // +0x1818
    void*    field4464;   // +0x4464 target checked by pass 30
    void*    field4468;   // +0x4468 render owner (also stored to [0xEAF4C4])
    void*    field446C;   // +0x446C source for [0xEAF4C4]
    uint8_t  pad4470[0x04]; // +0x4470
    void*    field4474;   // +0x4474 context whose +0x1065C byte and +0x10674 byte pass 3 writes
    void*    field4478;   // +0x4478 render context A
    void*    field447C;   // +0x447C render context B (vtable +0x30 called)
    void*    field4480;   // +0x4480 second render context (pass 15 publishes it as sprite context)
    void*    field4484;   // +0x4484 third render context (pass 15's publication target)
    void*    field4488;   // +0x4488 destination of the +0x10AFC copy (pass 31)
    void*    field448C;   // +0x448C target checked by pass 30
    void*    field4490;  // +0x4490 effect object (+0x18/+0x1C/+0x24, 0x4247F0 this)
    void*    field4494;  // +0x4494 parameter object (+0x5030 index, 0x421EE0 this)
    void*    field4498;  // +0x4498 parameter object (+0x33C..+0x3A4, 0x420410 this)
    void*    field449C;   // +0x449C first MRT
    uint8_t  pad44A0[0x04]; // +0x44A0
    uint8_t  byte44A4;    // +0x44A4 gate of the pass-1 matrix uploads
    uint8_t  byte44A5;    // +0x44A5 when set the pass is skipped
    uint8_t  byte44A6;   // +0x44A6 pass-3 loop gate
    uint8_t  byte44A7;   // +0x44A7 pass-3 loop skip at index 2
    uint8_t  byte44A8;   // +0x44A8 pass-3 selector for the index-1 calls
    uint8_t  pad44A9[0x27]; // +0x44A9
    void*    field44D0;   // +0x44D0 viewport argument (pass / technique apply)
    void*    field44D4;   // +0x44D4 viewport argument
    void*    field44D8;   // +0x44D8 render target applied before the pass (pass 8)
    void*    field44DC;   // +0x44DC
    void*    field44E0;   // +0x44E0 render target restored after the pass (pass 8)
    void*    field44E4;   // +0x44E4
    void*    field44E8;   // +0x44E8 render target (pass 30)
    void*    field44EC;   // +0x44EC
    void*    field44F0;   // +0x44F0 depth-stencil target (pass 30)
    void*    field44F4;   // +0x44F4 depth target for the +0x68 bind
    void*    field44F8;   // +0x44F8 depth-stencil target (pass 26)
    void*    field44FC;   // +0x44FC depth-stencil target (pass 30)
    void*    field4500;   // +0x4500 depth target for the pass-7 else path
    void*    field4504;   // +0x4504 written to +0x10670
    uint8_t  pad4508[0x04]; // +0x4508
    void*    field450C;   // +0x450C sprite batch object (0: else path)
    uint8_t  field4510[0x110]; // +0x4510 embedded block whose address is published
    void*    field4620;  // +0x4620 MRT slot 0 of the pass-3 viewport bind
    uint8_t  pad4624[0x30]; // +0x4624
    uint8_t  field4654[0x0C]; // +0x4654 embedded block, address published to +0x10624 (pass 15)
    uint8_t  pad4660[0x84]; // +0x4660
    void*    field4E4;   // +0x4E4 renderer word copied into the +0x4494/+0x4498 blocks
    void*    field4E8;   // +0x4E8 MRT slot-0 source (copied to +0x449C)
    uint8_t  pad4EC[0x4278]; // +0x4EC
    void*    field4764;  // +0x4764 MRT slot 0 of the pass-15 bind
    uint8_t  pad4768[0x30]; // +0x4768
    uint8_t  field4798[0x04]; // +0x4798 embedded block, address published to +0x10628
    uint8_t  pad479C[0x10C]; // +0x479C
    void*    field48A8;  // +0x48A8 MRT slot 1 of the pass-15 bind / +0x8C upload target
    uint8_t  pad48AC[0x30]; // +0x48AC
    uint8_t  field48DC[0x04]; // +0x48DC embedded block, address published to +0x1062C
    uint8_t  pad48E0[0x10C]; // +0x48E0
    void*    field49EC;  // +0x49EC MRT slot 2 of the pass-15 bind
    uint8_t  pad49F0[0x30]; // +0x49F0
    uint8_t  field4A20[0x04]; // +0x4A20 embedded block, address published to +0x10630
    uint8_t  pad4A24[0x10C]; // +0x4A24
    void*    field4B30;  // +0x4B30 MRT slot 3 of the pass-15 bind
    uint8_t  pad4B34[0x30]; // +0x4B34
    uint8_t  field4B64[0x04]; // +0x4B64 embedded block, address published to +0x10634
    uint8_t  pad4B68[0x10C]; // +0x4B68
    void*    field4C74;  // +0x4C74 MRT slot 4 of the pass-15 bind / slot 0 of the second bind
    uint8_t  pad4C78[0x30]; // +0x4C78
    uint8_t  field4CA8[0x04]; // +0x4CA8 embedded block, 0x41F130 this
    uint8_t  pad4CAC[0x10C]; // +0x4CAC
    void*    field4DB8;  // +0x4DB8 MRT slot 0 of the pass-24 bind / +0x8C upload source
    uint8_t  pad4DBC[0x30]; // +0x4DBC
    uint8_t  field4DEC[0x04]; // +0x4DEC embedded block, 0x41F130 this
    uint8_t  pad4DF0[0x10C]; // +0x4DF0
    void*    field4EFC;  // +0x4EFC MRT slot 0 of the pass-24 binds 2 and 4
    uint8_t  pad4F00[0x30]; // +0x4F00
    uint8_t  field4F30[0x04]; // +0x4F30 embedded block, 0x41F130 this
    uint8_t  pad4F34[0x10C]; // +0x4F34
    void*    field5040;  // +0x5040 MRT slot 0 of the pass-24 bind 3
    uint8_t  pad5044[0x30]; // +0x5044
    uint8_t  field5074[0x04]; // +0x5074 embedded block published to +0x4490+0x18
    uint8_t  pad5078[0x140]; // +0x5078
    uint8_t  field51B8[0x04]; // +0x51B8 embedded block published to +0x4490+0x1C
    uint8_t  pad51BC[0x10C]; // +0x51BC
    void*    field52C8;  // +0x52C8 +0x8C upload source (pass 24)
    uint8_t  pad52CC[0x24]; // +0x52CC
    uint32_t field52F0;  // +0x52F0 gate of the +0x8C upload (pass 24)
    uint8_t  pad52F4[0x8E4]; // +0x52F4
    uint8_t  field5BD8[0x04]; // +0x5BD8 embedded block published to +0x4498+0x32C
    uint8_t  pad5BDC[0x140]; // +0x5BDC
    uint8_t  field5D1C[0x04]; // +0x5D1C embedded block published to +0x4498+0x330
    uint8_t  pad5D20[0x140]; // +0x5D20
    uint8_t  byte5E60;   // +0x5E60 (corpus: low byte of uint16_t field_5E60)
    uint8_t  byte5E61;   // +0x5E61 (corpus: high byte of uint16_t field_5E60)
    uint8_t  pad5E62[0x12]; // +0x5E62
    uint32_t field5E74;  // +0x5E74 LIKELY target-source selector
    uint8_t  pad5E78[0x08]; // +0x5E78
    uint8_t  byte5E80;   // +0x5E80 copied to +0x37C (pass 24)
    uint8_t  pad5E81[0x03]; // +0x5E81
    float    float5E84;  // +0x5E84
    float    float5E88;  // +0x5E88
    uint8_t  byte5E8C;   // +0x5E8C copied to +0x37D (pass 24)
    uint8_t  pad5E8D[0x03]; // +0x5E8D
    float    float5E90;  // +0x5E90
    float    float5E94;  // +0x5E94
    uint8_t  byte5E98;   // +0x5E98 copied to +0x37E (pass 24)
    uint8_t  pad5E99[0x03]; // +0x5E99
    int32_t  field5E9C;  // +0x5E9C clamped to 0..0xB (pass 24)
    float    float5EA0;  // +0x5EA0
    float    float5EA4;  // +0x5EA4
    float    float5EA8;  // +0x5EA8
    uint8_t  pad5EAC[0x04]; // +0x5EAC
    float    float5EB0;  // +0x5EB0 divisor (pass 24)
    uint32_t field5EB4;  // +0x5EB4
    uint8_t  pad5EB8[0x48]; // +0x5EB8
    float    float5F00;  // +0x5F00 LIKELY
    float    float5F04;  // +0x5F04 LIKELY
    float    float5F08;  // +0x5F08 LIKELY
    uint8_t  pad5F0C[0x04]; // +0x5F0C
    uint8_t  byte5F10;   // +0x5F10 pass-30 enable byte
    uint8_t  pad5F11[0x03]; // +0x5F11
    float    float5F14;  // +0x5F14
    float    float5F18;  // +0x5F18
    uint8_t  pad5F1C[0x04]; // +0x5F1C
    float    float5F20;  // +0x5F20 LIKELY
    float    float5F24;  // +0x5F24 LIKELY
    float    float5F28;  // +0x5F28 LIKELY
    float    float5F2C;  // +0x5F2C LIKELY
    float    float5F30;  // +0x5F30 LIKELY
    float    float5F34;  // +0x5F34
    float    float5F38;  // +0x5F38
    float    float5F3C;  // +0x5F3C
    float    float5F40;  // +0x5F40
    float    float5F44;  // +0x5F44
    float    float5F48;  // +0x5F48
    float    float5F4C;  // +0x5F4C LIKELY
    float    float5F50;  // +0x5F50 LIKELY
    uint8_t  pad5F54[0x1C]; // +0x5F54
    float    float5F70;  // +0x5F70
    uint8_t  pad5F74[0x20]; // +0x5F74
    uint32_t field5F94;  // +0x5F94
    uint32_t field5F98;  // +0x5F98
    uint32_t field5F9C;  // +0x5F9C
    uint32_t field5FA0;  // +0x5FA0
    uint32_t field5FA4;  // +0x5FA4
    uint32_t field5FA8;  // +0x5FA8
    uint32_t field5FAC;  // +0x5FAC
};
// Partial view of the render state at 0x00EAF49C.
struct RenderStateView {
    uint8_t  pad00[0x44]; // +0x00
    uint8_t  byte44;    // +0x44
    uint8_t  pad45[0x3B]; // +0x45
    void*    field80;   // +0x80 blend object (pass 30)
    void*    field84;   // +0x84 blend object
    void*    field88;   // +0x88 blend object (pass 30)
    uint8_t  pad8C[0x10]; // +0x8C
    void*    field9C;   // +0x9C render target (current)
    void*    fieldA0;   // +0xA0 depth-stencil state (current)
    void*    fieldA4;   // +0xA4 blend state (current)
    void*    fieldA8;   // +0xA8 render target (current, second copy)
    void*    fieldAC;   // +0xAC depth-stencil state (current, second copy)
    void*    fieldB0;   // +0xB0 blend state (current, second copy)
    uint32_t fieldB4;   // +0xB4 bind counter
};
extern RenderStateView* g_pRenderState; // 0x00EAF49C
extern void*             g_spriteContext; // 0x00EAF4C4
extern void*             g_global_EAEE84; // 0x00EAEE84 role not established
extern void*             g_lineRingOwner; // 0x00EAF4AC owns the line/strip rings
extern void*             g_submitCtx;   // 0x00EC29C0 object supplying two words to SetViewport (pass 2)
extern void*             g_presentCtx;  // 0x00EC29C4 object whose +0x44 goes to device slot +0x2C (pass 2)
extern uint8_t           g_frameStepGate; // 0x00EAD0D2 LIKELY nonzero: skip the frame-index step (pass 6)
extern int32_t           g_effectIndex;  // 0x00EC29B8 LIKELY index into the 0x144-byte records at renderer+0x16D4
extern void*             g_resourceA4;  // 0x00EAF4A4 LIKELY d3d10 resource object handed to 0x849660 (pass 40)
}
