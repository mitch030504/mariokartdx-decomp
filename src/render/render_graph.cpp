// B12-render continuation 4: the per-frame render graph executor.
#include <cstdint>
#include "mkdx/render/RenderGraph.h"
#include "mkdx/render/RenderPass.h"
namespace render {
// @lift 00771420
// @this ecx
// @class render::FrameAccumulator
// @branches 4
// @indirect 0
// @cc custom 0 (frame accumulator in ECX; renderer singleton [0xEAD0B0])
//
// Runs the 40 render-graph passes in their fixed order. When the active camera
// enables the gate (+0x3B), a frame that has accumulated less than 1/60 s is
// reset to zero and the graph is skipped. Every pass receives the renderer from
// [0xEAD0B0] - on the stack, or in EAX/ECX/EDI for the custom conventions noted
// in RenderGraph.h; passes without an argument read the singleton themselves.
void RenderGraphExecute(FrameAccumulator* frame)
{
    if (g_activeCamera->byte3B) {                                // 0x00771426
        if (frame->time < g_frameTimeEpsilon) {                  // 0x00771431 fcomp [0xA17E48]
            frame->time = 0.0f;                                 // 0x00771440
            return;                                             // 0x00771446
        }
    }
    RendererTargets* renderer = g_renderer;                      // 0x00771447 [0xEAD0B0]
    if (renderer == nullptr) {                                   // 0x0077144F
        return;
    }
    RenderPass01FrameTargetsClear(renderer);                     // 0x004096E0
    RenderPass02SceneTargets(renderer);                          // 0x00409E60
    RenderPass03LightsShadows(renderer);                         // 0x00409910
    RenderPass04SceneTargets2(renderer);                         // 0x00409FF0 (this EAX)
    RenderPass5ForwardSetup(renderer);                           // 0x0040C440
    RenderPass06GbufferBind(renderer);                           // 0x0040A7E0 (this EDI)
    RenderPass07ForwardCamera(renderer);                         // 0x0040AD80 (this EAX)
    RenderPass08StateOnly(renderer);                             // 0x0040E800
    RenderPass9ForwardTargets(renderer);                         // 0x0040AF30 (this EAX)
    RenderPass10AlphaPass();                                    // 0x0040C550
    RenderPass11AlphaPass();                                    // 0x0040B5D0
    RenderPass12AlphaPass();                                    // 0x0040C8F0
    RenderPass13ForwardTargets(renderer);                        // 0x0040B030 (this EAX)
    RenderPass14AlphaPass();                                    // 0x0040C720
    RenderPass15Water(renderer);                                 // 0x0040A9D0 (this ECX)
    RenderPass16ForwardCameraAlpha(renderer);                    // 0x0040D9F0 (this EAX)
    RenderPass17AlphaPass();                                    // 0x0040CB20
    RenderPass18ForwardTargets(renderer);                        // 0x0040B130 (this EAX)
    RenderPass19FullscreenQuad(renderer);                        // 0x0040DE00
    RenderPass20AlphaPass();                                    // 0x0040B810
    RenderPass21AlphaPass();                                    // 0x0040BA50
    RenderPass22AlphaPass();                                    // 0x0040BC50
    RenderPass14AlphaPass();                                    // 0x0040C720 (second call)
    RenderPass23AlphaPassNoMrt();                               // 0x0040BE50
    RenderPass24PostBloom();                                    // 0x0040DF60
    RenderPass25AlphaPass();                                    // 0x0040C010
    RenderPass26Godray(renderer);                               // 0x0040EBA0
    if (!renderer->byte44A5) {                                  // 0x007714F3
        RenderPass27OrthoCameraSwitch();                        // 0x0040E920
    }
    RenderPass28MrtRebind(renderer);                            // 0x0040B230 (this EAX)
    RenderPass29ForwardTargets(renderer);                       // 0x0040B300 (this EAX)
    RenderPass30Godray(renderer);                               // 0x0040E9C0 (this EAX)
    RenderPass31Lensflare(renderer);                            // 0x0040CC50 (this EAX)
    RenderPass32AlphaSceneBegin();                              // 0x0040A140
    RenderPass33AlphaPass();                                    // 0x0040C240
    RenderPass34HudSprite(renderer);                            // 0x0040ED00
    RenderPass35AlphaPass();                                    // 0x0040A360
    RenderPass36AlphaPass();                                    // 0x0040A5B0
    RenderPass37ForwardTargets(renderer);                       // 0x0040B400 (this EAX)
    RenderPass38MrtRebind(renderer);                            // 0x0040B500 (this EAX)
    RenderPass39HudSprite(renderer);                            // 0x0040EF50
    RenderPass40HudSprite(renderer);                            // 0x0040F0E0
}
}
