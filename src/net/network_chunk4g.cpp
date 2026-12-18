// network_chunk4g - B17-net continuation slice 4c3.
// 0x005D projector helpers: transform an offset into the basis frame.
// Reconstructed from B17-net/lift/<VA>.c.
#include "mkdx/net/network_chunk4c3.h"
#include <cstring>
namespace mkdx {
    namespace net {
namespace {

// Dot-product tail shared by both projectors: the lift copies the 4x4 block
// to the stack, normalizes the three basis columns in place, then subtracts
// the transposed product of the biased offset from the output vector.
void subtractBasisProduct(NetVector3 *out, float *basis, const NetProjectorInput *input)
{
    const float px = input->offset_04;
    const float py = input->offset_08;
    const float pz = input->offset_0C;

    // Columns c0 = basis[0..2], c1 = basis[4..6], c2 = basis[8..10]:
    // each component is c0*p + c1*p + c2*p summed in x87 extended precision
    // and rounded once by the final fstp.
    const double dx = (double)basis[0] * px + (double)basis[4] * py + (double)basis[8] * pz;
    const double dy = (double)basis[1] * px + (double)basis[5] * py + (double)basis[9] * pz;
    const double dz = (double)basis[2] * px + (double)basis[6] * py + (double)basis[10] * pz;

    out->x = (float)((double)out->x - dx);
    out->y = (float)((double)out->y - dy);
    out->z = (float)((double)out->z - dz);
}

}  // namespace
// @lift 005D6C80
// @this ecx
// @class NetProjectorGate
// @branches 1
// @indirect 0
//
// Projector helper. [ebp+8] output vector, [ebp+0xC] input record,
// [ebp+0x10] 4x4 matrix, [ebp+0x14] scalar. EAX holds the axis object whose
// +0x98/+0x9C/+0xA0 fields bias the driving scalar. The gate byte +0x2C is
// read through ECX first.
void projectOffset_005D6C80(NetVector3 *out, NetProjectorInput *input,
                            const float *matrix, float scalar, NetProjectorGate *gate,
                            NetProjectorAxis *axis)
{
    if (gate->field_2C == 0)
        return;

    float basis[16];
    std::memcpy(basis, matrix, sizeof(basis));

    // fld [input]; fmul scalar; three fstp temps for the axis bias.
    const float driving = input->scalar_00 * scalar;
    const float bias0 = axis->axis_98 * driving;
    const float bias1 = axis->axis_9C * driving;
    const float bias2 = axis->axis_A0 * driving;

    // one vec3_normalize per basis column (ESI = &basis[0], [4], [8])
    vec3_normalize(&basis[0]);
    vec3_normalize(&basis[4]);
    vec3_normalize(&basis[8]);

    input->offset_04 += bias0;
    input->offset_08 += bias1;
    input->offset_0C += bias2;

    subtractBasisProduct(out, basis, input);
}
// @lift 005DA0D0
// @this ecx
// @class NetProjectorGate
// @branches 1
// @indirect 0
//
// Same projector as 0x005D6C80, but the driving scalar is
// [arg4->field_18] and the x87 operand order is reversed
// (fld [edx+0x18]; fmul [ebx] instead of fld [ebx]; fmul [ebp+0x14]).
void projectOffset_005DA0D0(NetVector3 *out, NetProjectorInput *input,
                            const float *matrix, NetProjectorScale *scaleObject,
                            NetProjectorGate *gate, NetProjectorAxis *axis)
{
    if (gate->field_2C == 0)
        return;

    float basis[16];
    std::memcpy(basis, matrix, sizeof(basis));

    const float driving = scaleObject->field_18 * input->scalar_00;
    const float bias0 = axis->axis_98 * driving;
    const float bias1 = axis->axis_9C * driving;
    const float bias2 = axis->axis_A0 * driving;

    vec3_normalize(&basis[0]);
    vec3_normalize(&basis[4]);
    vec3_normalize(&basis[8]);

    input->offset_04 += bias0;
    input->offset_08 += bias1;
    input->offset_0C += bias2;

    subtractBasisProduct(out, basis, input);
}
    }
}
