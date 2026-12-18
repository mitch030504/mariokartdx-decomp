#pragma once
// Render-graph glue (B12-render continuation 4).
#include <stdint.h>
#include "mkdx/render/RenderPass2.h"
namespace render {
// The per-frame accumulator passed to RenderGraphExecute in ECX; +0x18 is the
// accumulated frame time in seconds.
struct FrameAccumulator {
    uint8_t pad00[0x18]; // +0x00
    float   time;       // +0x18 accumulated seconds
};
// 1/60 s as a double, read from the PE (0x00A17E48): the graph is skipped while
// less than one frame has accumulated.
extern const double g_frameTimeEpsilon; // 0x00A17E48
extern RendererTargets* g_renderer;     // 0x00EAD0B0 render-manager singleton
void RenderGraphExecute(FrameAccumulator* frame); // 0x00771420
// The 40 passes, in the fixed order RenderGraphExecute calls them. The register
// each pass receives the renderer in is noted at the call site (several are
// custom-convention: this in EAX/ECX/EDI instead of a stack argument).
void RenderPass01FrameTargetsClear(RendererTargets* r); // 0x004096E0 cdecl 1
void RenderPass02SceneTargets(RendererTargets* r);      // 0x00409E60 cdecl 1
void RenderPass03LightsShadows(RendererTargets* r);     // 0x00409910 cdecl 1
void RenderPass04SceneTargets2(RendererTargets* r);     // 0x00409FF0 this EAX
void RenderPass5ForwardSetup(RendererTargets* r);       // 0x0040C440 cdecl 1
void RenderPass06GbufferBind(RendererTargets* r);       // 0x0040A7E0 this EDI
void RenderPass07ForwardCamera(RendererTargets* r);     // 0x0040AD80 this EAX
void RenderPass08StateOnly(RendererTargets* r);         // 0x0040E800 cdecl 1
void RenderPass9ForwardTargets(RendererTargets* r);     // 0x0040AF30 this EAX
void RenderPass10AlphaPass();                          // 0x0040C550 no arg
void RenderPass11AlphaPass();                          // 0x0040B5D0 no arg
void RenderPass12AlphaPass();                          // 0x0040C8F0 no arg
void RenderPass13ForwardTargets(RendererTargets* r);    // 0x0040B030 this EAX
void RenderPass14AlphaPass();                          // 0x0040C720 no arg (called twice)
void RenderPass15Water(RendererTargets* r);             // 0x0040A9D0 this ECX
void RenderPass16ForwardCameraAlpha(RendererTargets* r); // 0x0040D9F0 this EAX
void RenderPass17AlphaPass();                          // 0x0040CB20 no arg
void RenderPass18ForwardTargets(RendererTargets* r);    // 0x0040B130 this EAX
void RenderPass19FullscreenQuad(RendererTargets* r);    // 0x0040DE00 cdecl 1
void RenderPass20AlphaPass();                          // 0x0040B810 no arg
void RenderPass21AlphaPass();                          // 0x0040BA50 no arg
void RenderPass22AlphaPass();                          // 0x0040BC50 no arg
void RenderPass23AlphaPassNoMrt();                     // 0x0040BE50 no arg
void RenderPass24PostBloom();                          // 0x0040DF60 no arg
void RenderPass25AlphaPass();                          // 0x0040C010 no arg
void RenderPass26Godray(RendererTargets* r);            // 0x0040EBA0 cdecl 1
void RenderPass27OrthoCameraSwitch();                   // 0x0040E920 no arg
void RenderPass28MrtRebind(RendererTargets* r);         // 0x0040B230 this EAX
void RenderPass29ForwardTargets(RendererTargets* r);    // 0x0040B300 this EAX
void RenderPass30Godray(RendererTargets* r);            // 0x0040E9C0 this EAX
void RenderPass31Lensflare(RendererTargets* r);         // 0x0040CC50 this EAX
void RenderPass32AlphaSceneBegin();                     // 0x0040A140 no arg
void RenderPass33AlphaPass();                          // 0x0040C240 no arg
void RenderPass34HudSprite(RendererTargets* r);         // 0x0040ED00 cdecl 1
void RenderPass35AlphaPass();                          // 0x0040A360 no arg
void RenderPass36AlphaPass();                          // 0x0040A5B0 no arg
void RenderPass37ForwardTargets(RendererTargets* r);    // 0x0040B400 this EAX
void RenderPass38MrtRebind(RendererTargets* r);         // 0x0040B500 this EAX
void RenderPass39HudSprite(RendererTargets* r);         // 0x0040EF50 cdecl 1
void RenderPass40HudSprite(RendererTargets* r);         // 0x0040F0E0 cdecl 1
}
