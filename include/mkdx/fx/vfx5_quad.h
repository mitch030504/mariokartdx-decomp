// vfx5_quad.h - B14-fx continuation 5, group `vfx`.
// New shapes of the 004D/005D/005E functions reconstructed in this slice.
#pragma once
#include <stdint.h>
#include "mkdx/fx/vfx2.h"
#include "mkdx/fx/vfx3.h"
#include "mkdx/fx/guest/vfx.h"

namespace mkdx::fx {

// LIKELY: quad record driven by the 005D quad-triplet helpers (EBX). Only the
// offsets the lifts prove are named; the corpus has no class for it.
struct VfxQuadRecord {
    uint8_t _reserved_00[0x10];  // +0x00
    float normal_10;          // +0x10 plane normal x
    float normal_14;          // +0x14 plane normal y
    float normal_18;          // +0x18 plane normal z
    float normal_1C;          // +0x1C
    float vec_20;             // +0x20 box radius (B) / box center x (C)
    float vec_24;             // +0x24
    float vec_28;             // +0x28
    uint8_t _reserved_2C[0x4];   // +0x2C
    float axis_30;            // +0x30
    float axis_34;            // +0x34
    float axis_38;            // +0x38
    float axis_3C;            // +0x3C
    uint8_t _reserved_40[0x10];  // +0x40
    float scale_50;           // +0x50
    uint8_t _reserved_54[0x10];  // +0x54
    float plane_64;           // +0x64 plane distance, initialised on first use
    float delta_68;           // +0x68 accumulated delta x
    float delta_6C;           // +0x6C accumulated delta y
    float delta_70;           // +0x70 accumulated delta z
    float delta_74;           // +0x74 fourth component read by template C
};

// LIKELY: emitter matrix argument of the quad-triplet helpers ([ebp+0x10]).
struct VfxQuadEmitter {
    float pos_00;             // +0x00
    float pos_04;             // +0x04
    float pos_08;             // +0x08
    uint8_t _reserved_0C[0x34];  // +0x0C
    uint32_t field_40;        // +0x40 entry guard
    uint8_t _reserved_44[0x60];  // +0x44
    float field_A4;           // +0xA4
    float field_A8;           // +0xA8
    float field_AC;           // +0xAC
    float field_B0;           // +0xB0
};

// 005D quad-triplet helpers: lerp (A), basis (B), from-camera (C).
void vfx_billboard_quad_lerp_004D3980(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part);
void vfx_billboard_quad_lerp_005127F0(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part);
void vfx_billboard_quad_lerp_005DBCD0(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part);
void vfx_billboard_quad_lerp_005DC8F0(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part);
void vfx_billboard_quad_lerp_005DD510(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part);
void vfx_billboard_quad_lerp_005DE070(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part);
void vfx_billboard_quad_lerp_005DEBB0(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part);
void vfx_billboard_quad_basis_004D3CE0(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part);
void vfx_billboard_quad_basis_00512B80(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part);
void vfx_billboard_quad_basis_005DC070(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part);
void vfx_billboard_quad_basis_005DCC90(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part);
void vfx_billboard_quad_basis_005DD870(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part);
void vfx_billboard_quad_basis_005DE410(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part);
void vfx_billboard_quad_basis_005DEF50(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part);
void vfx_billboard_quad_from_camera_004D4050(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part);
void vfx_billboard_quad_from_camera_f(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part);
void vfx_billboard_quad_from_camera_b(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part);
void vfx_billboard_quad_from_camera_c(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part);
void vfx_billboard_quad_from_camera_d(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part);
void vfx_billboard_quad_from_camera_e(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part);
void vfx_billboard_quad_from_camera_g(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part);
} // namespace mkdx::fx
