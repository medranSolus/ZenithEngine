#ifndef CONSTANTS_LENS_CS_HLSLI
#define CONSTANTS_LENS_CS_HLSLI
#include "Utils/FFX.hlsli"
#define _ZE_FFX_LENS
#include "Utils/FfxSamplers.hlsli"
#include "Buffers.hlsli"

// To correctly use this cbuffer, define 'ZE_LENS_CB_RANGE' to indicate binding range used for constant buffer
struct ConstantsLens
{
	FfxFloat32 grainScale;
	FfxFloat32 grainAmount;
	FfxUInt32 grainSeed;
	FfxUInt32 pad;
        
	FfxUInt32x2 center;
	FfxFloat32 chromAb;
	FfxFloat32 vignette;
};

CBUFFER(lensConsts, ConstantsLens, 0, ZE_LENS_CB_RANGE);

FfxFloat32 GrainScale()
{
	return cb_lensConsts.grainScale;
}

FfxFloat32 GrainAmount()
{
	return cb_lensConsts.grainAmount;
}

FfxUInt32 GrainSeed()
{
	return cb_lensConsts.grainSeed;
}

FfxUInt32x2 Center()
{
	return cb_lensConsts.center;
}

FfxFloat32 Vignette()
{
	return cb_lensConsts.vignette;
}

FfxFloat32 ChromAb()
{
	return cb_lensConsts.chromAb;
}

#include "lens/ffx_lens_resources.h"

#endif // CONSTANTS_LENS_CS_HLSLI