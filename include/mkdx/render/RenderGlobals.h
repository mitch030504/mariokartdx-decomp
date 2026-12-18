#pragma once
// B12-render continuation 3, render group: shared render globals.
#include <stdint.h>
namespace render {
// Float constant used by the lensflare pass to reset the camera distance.
extern float g_float_A18408; // 0x00A18408
extern void* g_viewParams;   // 0x00EC29C0 object whose +4/+8 are passed to the d3d10 resource subsystem
extern void* g_context_EC29C4; // 0x00EC29C4 context object (this of 0x887FD0)
extern void* g_fullscreenQuadArg; // 0x00EAF4A8 first argument of the fullscreen-quad draw
extern uint32_t g_renderConstA9F374; // 0x00A9F374 quad colour word 0
extern uint32_t g_renderConstA9F378; // 0x00A9F378 quad colour word 1
extern uint32_t g_renderConstA9F37C; // 0x00A9F37C quad colour word 2
extern uint32_t g_renderConstA9F380; // 0x00A9F380 quad colour word 3
extern void* g_objectBC;     // 0x00EAF4BC object whose 00405D90/00405E70 members run in pass 34
extern uint32_t g_renderFlagsEAF4C8; // 0x00EAF4C8 pass-3 state bits (bit 0 tested, bits 1-2 set)
extern void* g_context_EC29CC; // 0x00EC29CC context whose nested objects get 0060CCD0/0060CD20/0060F450
extern void* g_global_EAEE94; // 0x00EAEE94 role not established (guards 0069DB20 in pass 3)
extern void* g_renderManagerEAF4B0; // 0x00EAF4B0 render manager updated by pass 3 (camera records at +0xEE8)
extern double g_double_A17910; // 0x00A17910 double added to the camera height in pass 3
extern void* g_global_EAEE80; // 0x00EAEE80 role not established (guards the 0x749600 callback)
extern float g_float_99265C;  // 0x0099265C float compared against +0x5E90 (pass 24)
extern double g_double_A17868; // 0x00A17868 y-scale of the 2-vertex quad projection
extern float g_float_992668; // 0x00992668 acos clamp used by the ground-hit query
}
