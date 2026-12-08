#define ZE_LENS_CB_RANGE 2
#include "CB/ConstantsLens.hlsli"
#include "Utils.hlsli"
#if FFX_HALF
#	define FfxFloat FfxFloat16
#	define FfxFloat3 FfxFloat16x3
#else
#	define FfxFloat FfxFloat32
#	define FfxFloat3 FfxFloat32x3
#endif

UAV2D(outputColor, FfxFloat32x4, 0, 0);
TEXTURE_EX(inputColor, Texture2D<float4>, 0, 1);

void StoreLensOutput(const in FfxInt32x2 pxPos, const in FfxFloat3 color)
{
	ua_outputColor[pxPos] = FfxFloat32x4(color, 1.0f);
}

FfxFloat FfxLensSampleR(const in FfxFloat32x2 pxPos)
{
	return FfxFloat(tx_inputColor.SampleLevel(splr_LinearClamp, pxPos, 0).r);
}

FfxFloat FfxLensSampleG(const in FfxFloat32x2 pxPos)
{
	return FfxFloat(tx_inputColor.SampleLevel(splr_LinearClamp, pxPos, 0).g);
}

FfxFloat FfxLensSampleB(const in FfxFloat32x2 pxPos)
{
	return FfxFloat(tx_inputColor.SampleLevel(splr_LinearClamp, pxPos, 0).b);
}

#include "WarningGuardOn.hlsli"
#include "lens/ffx_lens.h"
#include "WarningGuardOff.hlsli"

ZE_CS_WAVE64
[numthreads(64, 1, 1)]
void main(const uint gtid : SV_GroupThreadID, const uint2 gid : SV_GroupID)
{
	FfxLens(gtid, gid);
}