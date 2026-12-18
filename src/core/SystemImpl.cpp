// SystemImpl.cpp - see include/mkdx/core/SystemImpl.h.
#include "mkdx/core/SystemImpl.h"
namespace mkdx {
void *g_systemVtableHolder = nullptr;
void *g_systemFieldC = nullptr;
void *g_systemField80 = nullptr;
void *g_systemField84 = nullptr;
Renderer *g_rendererImpl = nullptr;
float g_systemColorR = 0.0f;
float g_systemColorG = 0.0f;
float g_systemColorB = 0.0f;
float g_systemColorA = 0.0f;
// 0x005F4940 - constructor of the global system record: installs the vtable
// at [0x00EC3378], binds the device context, runs the per-frame update with
// the renderer timing block and seeds the default colour.
// @lift 005F4940
// @this edi   (edi = eax at entry)
// @class SystemImpl
// @branches 0
// @indirect 0
// @delegated 0x3A0 (write through the DeviceContext at +0x04)
// @extra 0x08 (address taken with lea, never loaded or stored here)
SystemImpl::SystemImpl()
{
    g_systemFieldC = nullptr;                    // 0x00EC337C
    g_systemVtableHolder = (void *)0x009B4E2C;   // 0x00EC3378
    g_systemField80 = nullptr;                   // 0x00EC3380
    DeviceContextInit();                         // 0x008A77A0

    Renderer *renderer = g_rendererImpl;          // 0x00EC29C8
    u32 block[2];
    block[0] = renderer->field28;                 // +0x28
    block[1] = renderer->field2C;                 // +0x2C
    g_systemField80 = &field08;                   // +0x08
    g_systemFieldC = field25C;                    // +0x25C
    SystemImplUpdate(block);                     // 0x008A7A70

    float color = 0.125f;                         // 0x00A17D58
    field04 = (DeviceContext *)g_systemField84;    // +0x04, 0x00EC3384
    g_systemColorR = color;                       // 0x00EC3710
    g_systemColorG = color;                       // 0x00EC3714
    g_systemColorB = color;                       // 0x00EC3718
    g_systemColorA = 1.0f;                        // 0x00EC371C
    field04->field39C = 1.0f;                     // +0x39C
    field04->field3A0 = 1;                        // +0x3A0
}
}
