#ifdef FFX_DOF_OPTION_COMBINE_IN_PLACE
#	define ZE_DOF_CB_RANGE 5
#else
#	define ZE_DOF_CB_RANGE 6
#endif
#include "CB/ConstantsDOF.hlsli"
#include "WaveOpsEmulation.hlsli"

UAV2D(colorOutput, float4, 0, 0);
UAV2D(near, FfxHalfOpt4, 1, 1);
UAV2D(far, FfxHalfOpt4, 2, 2);
TEXTURE_EX(dilatedRadius, Texture2D<FfxFloat32x2>, 0, 3);
TEXTURE_EX(depthInput, Texture2D<float>, 1, 4);
#ifndef FFX_DOF_OPTION_COMBINE_IN_PLACE
TEXTURE_EX(colorInput, Texture2D<float4>, 2, 5);
#endif

void FfxDofStoreOutput(const in FfxUInt32x2 coord, const in FfxFloat32x4 color)
{
	ua_colorOutput[coord] = color;
}

FfxFloat32x4 FfxDofLoadFullInput(const in FfxUInt32x2 coord)
{
#ifdef FFX_DOF_OPTION_COMBINE_IN_PLACE
    return ua_colorOutput[coord];
#else
	return tx_colorInput[coord];
#endif
}

FfxHalfOpt4 FfxDofLoadNear(const in FfxUInt32x2 coord)
{
	return ua_near[coord];
}

void FfxDofStoreFar(const in FfxUInt32x2 coord, const in FfxHalfOpt4 color)
{
	ua_far[coord] = color;
}

FfxHalfOpt4 FfxDofLoadFar(const in FfxUInt32x2 coord)
{
	return ua_far[coord];
}

FfxFloat32x2 FfxDofLoadDilatedRadius(const in FfxUInt32x2 coord)
{
	return tx_dilatedRadius[coord];
}

FfxFloat32 FfxDofLoadFullDepth(const in FfxUInt32x2 coord)
{
	return tx_depthInput[coord];
}

#ifndef FFX_DOF_OPTION_COMBINE_IN_PLACE
#	define FFX_DOF_OPTION_COMBINE_IN_PLACE 0
#endif

#if defined(_ZE_API_DX11) && defined(_ZE_GPU_AMD)
#	define FFX_DOF_OPTION_NO_QUAD_SWIZ
#endif
#include "WarningGuardOn.hlsli"
#include "dof/ffx_dof_composite.h"
#include "WarningGuardOff.hlsli"

ZE_CS_WAVE64
[numthreads(8, 8, 1)]
void main(const uint3 dtid : SV_DispatchThreadID, const uint3 gtid : SV_GroupThreadID, const uint3 gid : SV_GroupID, const uint gidx : SV_GroupIndex)
{
	FfxDofCombineHalfRes(dtid.xy, gtid.xy, gid.xy, gidx, InputSizeHalf(), InputSize());
}