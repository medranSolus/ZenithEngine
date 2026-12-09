#ifndef WAVE_OPS_EMULATION_HLSLI
#define WAVE_OPS_EMULATION_HLSLI
// Facilities to emulate support of wave intrinsics on targets that don't support them natively

#ifdef _ZE_API_DX11
#   define ZE_UAV_EXT_SLOT u63
#	ifdef _ZE_GPU_AMD
#       define AmdDxExtShaderIntrinsicsUAVSlot ZE_UAV_EXT_SLOT
#		include "ags_shader_intrinsics_dx11.hlsl"

// Pure AGS-supported intrinsics with extensions

uint WaveActiveBitAnd(const in uint expr)
{
    return AmdDxExtShaderIntrinsics_WaveActiveBitAnd(expr);
}

uint WaveActiveBitOr(const in uint expr)
{
    return AmdDxExtShaderIntrinsics_WaveActiveBitOr(expr);
}

uint WaveActiveBitXor(const in uint expr)
{
    return AmdDxExtShaderIntrinsics_WaveActiveBitXor(expr);
}

uint WaveActiveCountBits(bool bBit)
{
    uint2 ballot = AmdDxExtShaderIntrinsics_Ballot(bBit);
    return countbits(ballot.x) + countbits(ballot.y);
}

float WaveActiveMax(const in float expr)
{
    return AmdDxExtShaderIntrinsics_WaveActiveMax(expr);
}

uint WaveActiveMax(const in uint expr)
{
    return AmdDxExtShaderIntrinsics_WaveActiveMax(expr);
}

float WaveActiveMin(const in float expr)
{
    return AmdDxExtShaderIntrinsics_WaveActiveMin(expr);
}

uint WaveActiveMin(const in uint expr)
{
    return AmdDxExtShaderIntrinsics_WaveActiveMin(expr);
}

float WaveActiveProduct(const in float expr)
{
    return AmdDxExtShaderIntrinsics_WaveActiveProduct(expr);
}

uint WaveActiveProduct(const in uint expr)
{
    return AmdDxExtShaderIntrinsics_WaveActiveProduct(expr);
}

float WaveActiveSum(const in float expr)
{
    return AmdDxExtShaderIntrinsics_WaveActiveSum(expr);
}

uint WaveActiveSum(const in uint expr)
{
    return AmdDxExtShaderIntrinsics_WaveActiveSum(expr);
}

bool WaveActiveAllTrue(const in bool expr)
{
    uint2 ballot = AmdDxExtShaderIntrinsics_Ballot(expr);
    uint2 execMask = AmdDxExtShaderIntrinsics_Ballot(true);
    return (ballot.x == execMask.x) && (ballot.y == execMask.y);
}

bool WaveActiveAnyTrue(const in bool expr)
{
    return any(AmdDxExtShaderIntrinsics_Ballot(expr) != 0);
}

uint4 WaveActiveBallot(const in bool expr)
{
	return uint4(AmdDxExtShaderIntrinsics_Ballot(expr), 0, 0);
}

uint WaveGetLaneCount()
{
	return AmdDxExtShaderIntrinsics_GetWaveSize();
}

uint WaveGetLaneIndex()
{
	return AmdDxExtShaderIntrinsics_LaneId();
}

float WavePrefixProduct(const in float value)
{
    return AmdDxExtShaderIntrinsics_WavePrefixProduct(value);
}

uint WavePrefixProduct(const in uint value)
{
    return AmdDxExtShaderIntrinsics_WavePrefixProduct(value);
}

float WavePrefixSum(const in float value)
{
    return AmdDxExtShaderIntrinsics_WavePrefixSum(value);
}

uint WavePrefixSum(const in uint value)
{
    return AmdDxExtShaderIntrinsics_WavePrefixSum(value);
}

float WaveReadLaneFirst(const in float expr)
{
	return AmdDxExtShaderIntrinsics_ReadfirstlaneF(expr);
}

float2 WaveReadLaneFirst(const in float2 expr)
{
	return float2(WaveReadLaneFirst(expr.x), WaveReadLaneFirst(expr.y));
}

float3 WaveReadLaneFirst(const in float3 expr)
{
	return float3(WaveReadLaneFirst(expr.xy), WaveReadLaneFirst(expr.z));
}

float4 WaveReadLaneFirst(const in float4 expr)
{
	return float4(WaveReadLaneFirst(expr.xy), WaveReadLaneFirst(expr.zw));
}

uint WaveReadLaneFirst(const in uint expr)
{
	return AmdDxExtShaderIntrinsics_ReadfirstlaneU(expr);
}

uint2 WaveReadLaneFirst(const in uint2 expr)
{
	return uint2(WaveReadLaneFirst(expr.x), WaveReadLaneFirst(expr.y));
}

uint3 WaveReadLaneFirst(const in uint3 expr)
{
	return uint3(WaveReadLaneFirst(expr.xy), WaveReadLaneFirst(expr.z));
}

uint4 WaveReadLaneFirst(const in uint4 expr)
{
	return uint4(WaveReadLaneFirst(expr.xy), WaveReadLaneFirst(expr.zw));
}

bool WaveReadLaneFirst(const in bool expr)
{
	return bool(AmdDxExtShaderIntrinsics_ReadfirstlaneU(uint(expr)));
}

float WaveReadLaneAt(const in float expr, const in uint laneIndex)
{
	return AmdDxExtShaderIntrinsics_ReadlaneF(expr, laneIndex);
}

float2 WaveReadLaneAt(const in float2 expr, const in uint laneIndex)
{
	return float2(WaveReadLaneAt(expr.x, laneIndex), WaveReadLaneAt(expr.y, laneIndex));
}

float3 WaveReadLaneAt(const in float3 expr, const in uint laneIndex)
{
	return float3(WaveReadLaneAt(expr.xy, laneIndex), WaveReadLaneAt(expr.z, laneIndex));
}

float4 WaveReadLaneAt(const in float4 expr, const in uint laneIndex)
{
	return float4(WaveReadLaneAt(expr.xy, laneIndex), WaveReadLaneAt(expr.zw, laneIndex));
}

uint WaveReadLaneAt(const in uint expr, const in uint laneIndex)
{
	return AmdDxExtShaderIntrinsics_ReadlaneU(expr, laneIndex);
}

uint2 WaveReadLaneAt(const in uint2 expr, const in uint laneIndex)
{
	return uint2(WaveReadLaneAt(expr.x, laneIndex), WaveReadLaneAt(expr.y, laneIndex));
}

uint3 WaveReadLaneAt(const in uint3 expr, const in uint laneIndex)
{
	return uint3(WaveReadLaneAt(expr.xy, laneIndex), WaveReadLaneAt(expr.z, laneIndex));
}

uint4 WaveReadLaneAt(const in uint4 expr, const in uint laneIndex)
{
	return uint4(WaveReadLaneAt(expr.xy, laneIndex), WaveReadLaneAt(expr.zw, laneIndex));
}

bool WaveReadLaneAt(const in bool expr, const in uint laneIndex)
{
	return bool(AmdDxExtShaderIntrinsics_ReadlaneU(uint(expr), laneIndex));
}

// Intrinsics depending on others

float QuadReadAcrossDiagonal(const in float localValue)
{
    return WaveReadLaneAt(localValue, WaveGetLaneIndex() ^ 3U);
}

uint QuadReadAcrossDiagonal(const in uint localValue)
{
    return WaveReadLaneAt(localValue, WaveGetLaneIndex() ^ 3U);
}

float QuadReadLaneAt(const in float sourceValue, const in uint quadLaneID)
{
    uint quadBase = WaveGetLaneIndex() & ~3U;
    return WaveReadLaneAt(sourceValue, quadBase + (quadLaneID & 3U));
}

uint QuadReadLaneAt(const in uint sourceValue, const in uint quadLaneID)
{
    uint quadBase = WaveGetLaneIndex() & ~3U;
    return WaveReadLaneAt(sourceValue, quadBase + (quadLaneID & 3U));
}

float QuadReadAcrossX(const in float localValue)
{
    return WaveReadLaneAt(localValue, WaveGetLaneIndex() ^ 1U);
}

float2 QuadReadAcrossX(const in float2 localValue)
{
    return WaveReadLaneAt(localValue, WaveGetLaneIndex() ^ 1U);
}

uint QuadReadAcrossX(const in uint localValue)
{
    return WaveReadLaneAt(localValue, WaveGetLaneIndex() ^ 1U);
}

uint2 QuadReadAcrossX(const in uint2 localValue)
{
    return WaveReadLaneAt(localValue, WaveGetLaneIndex() ^ 1U);
}

float QuadReadAcrossY(const in float localValue)
{
    return WaveReadLaneAt(localValue, WaveGetLaneIndex() ^ 2U);
}

float2 QuadReadAcrossY(const in float2 localValue)
{
    return WaveReadLaneAt(localValue, WaveGetLaneIndex() ^ 2U);
}

uint QuadReadAcrossY(const in uint localValue)
{
    return WaveReadLaneAt(localValue, WaveGetLaneIndex() ^ 2U);
}

uint2 QuadReadAcrossY(const in uint2 localValue)
{
    return WaveReadLaneAt(localValue, WaveGetLaneIndex() ^ 2U);
}

bool WaveActiveAllEqual(const in float expr)
{
	return WaveActiveAllTrue(expr == WaveReadLaneFirst(expr));
}

uint WavePrefixCountBits(const in bool bBit)
{
    uint laneId = WaveGetLaneIndex();
    uint4 ballot = WaveActiveBallot(bBit);

    uint maskLow  = (laneId < 32) ? ((1U << laneId) - 1) : 0xFFFFFFFF;
    uint maskHigh = (laneId >= 32) ? ((1U << (laneId - 32)) - 1) : 0;

    return countbits(ballot.x & maskLow) + countbits(ballot.y & maskHigh);
}
#	elif defined(_ZE_GPU_NV)
#       define NV_SHADER_EXTN_SLOT ZE_UAV_EXT_SLOT
#       include "nvHLSLExtns.h"

// Pure NVAPI-supported intrinsics with extensions

float QuadReadAcrossDiagonal(const in float localValue)
{
    return asfloat(NvShflXor(asint(localValue), 3));
}

uint QuadReadAcrossDiagonal(const in uint localValue)
{
    return asuint(NvShflXor(asint(localValue), 3));
}

float QuadReadAcrossX(const in float localValue)
{
    return asfloat(NvShflXor(asint(localValue), 1));
}

float2 QuadReadAcrossX(const in float2 localValue)
{
    return float2(QuadReadAcrossX(localValue.x), QuadReadAcrossX(localValue.y));
}

uint QuadReadAcrossX(const in uint localValue)
{
    return asuint(NvShflXor(asint(localValue), 1));
}

uint2 QuadReadAcrossX(const in uint2 localValue)
{
    return uint2(QuadReadAcrossX(localValue.x), QuadReadAcrossX(localValue.y));
}

float QuadReadAcrossY(const in float localValue)
{
    return asfloat(NvShflXor(asint(localValue), 2));
}

float2 QuadReadAcrossY(const in float2 localValue)
{
    return float2(QuadReadAcrossY(localValue.x), QuadReadAcrossY(localValue.y));
}

uint QuadReadAcrossY(const in uint localValue)
{
    return asuint(NvShflXor(asint(localValue), 2));
}

uint2 QuadReadAcrossY(const in uint2 localValue)
{
    return uint2(QuadReadAcrossY(localValue.x), QuadReadAcrossY(localValue.y));
}

uint WaveActiveBitAnd(const in uint expr)
{
    uint v = expr;
    for (uint mask = 16; mask > 0; mask >>= 1)
        v &= asuint(NvShflXor(asint(v), mask));
    return v;
}

uint WaveActiveBitOr(const in uint expr)
{
    uint v = expr;
    for (uint mask = 16; mask > 0; mask >>= 1)
        v |= asuint(NvShflXor(asint(v), mask));
    return v;
}

uint WaveActiveBitXor(const in uint expr)
{
    uint v = expr;
    for (uint mask = 16; mask > 0; mask >>= 1)
        v ^= asuint(NvShflXor(asint(v), mask));
    return v;
}

uint WaveActiveCountBits(bool bBit)
{
    return countbits(NvBallot(bBit));
}

float WaveActiveMax(const in float expr)
{
    float v = expr;
    for (uint mask = 16; mask > 0; mask >>= 1)
        v = max(v, asfloat(NvShflXor(asint(v), mask)));
    return v;
}

uint WaveActiveMax(const in uint expr)
{
    uint v = expr;
    for (uint mask = 16; mask > 0; mask >>= 1)
        v = max(v, asuint(NvShflXor(asint(v), mask)));
    return v;
}

float WaveActiveMin(const in float expr)
{
    float v = expr;
    for (uint mask = 16; mask > 0; mask >>= 1)
        v = min(v, asfloat(NvShflXor(asint(v), mask)));
    return v;
}

uint WaveActiveMin(const in uint expr)
{
    uint v = expr;
    for (uint mask = 16; mask > 0; mask >>= 1)
        v = min(v, asuint(NvShflXor(asint(v), mask)));
    return v;
}

float WaveActiveProduct(const in float expr)
{
    float v = expr;
    for (uint mask = 16; mask > 0; mask >>= 1)
        v *= asfloat(NvShflXor(asint(v), mask));
    return v;
}

uint WaveActiveProduct(const in uint expr)
{
    uint v = expr;
    for (uint mask = 16; mask > 0; mask >>= 1)
        v *= asuint(NvShflXor(asint(v), mask));
    return v;
}

float WaveActiveSum(const in float expr)
{
    float v = expr;
    for (uint mask = 16; mask > 0; mask >>= 1)
        v += asfloat(NvShflXor(asint(v), mask));
    return v;
}

uint WaveActiveSum(const in uint expr)
{
    uint v = expr;
    for (uint mask = 16; mask > 0; mask >>= 1)
        v += asuint(NvShflXor(asint(v), mask));
    return v;
}

bool WaveActiveAllTrue(const in bool expr)
{
    return NvAll(expr);
}

bool WaveActiveAnyTrue(const in bool expr)
{
    return NvAny(expr);
}

uint4 WaveActiveBallot(const in bool expr)
{
    return uint4(NvBallot(expr), 0, 0, 0);
}

uint WaveGetLaneCount()
{
	return NV_WARP_SIZE;
}

uint WaveGetLaneIndex()
{
	return NvGetLaneId();
}

float WaveReadLaneFirst(const in float expr)
{
    uint firstLane = firstbitlow(NvBallot(true));
	return asfloat(NvShfl(asint(expr), firstLane));
}

float2 WaveReadLaneFirst(const in float2 expr)
{
    uint firstLane = firstbitlow(NvBallot(true));
	return asfloat(NvShfl(asint(expr), firstLane));
}

float3 WaveReadLaneFirst(const in float3 expr)
{
    uint firstLane = firstbitlow(NvBallot(true));
	return asfloat(int3(NvShfl(asint(expr.xy), firstLane), NvShfl(asint(expr.z), firstLane)));
}

float4 WaveReadLaneFirst(const in float4 expr)
{
    uint firstLane = firstbitlow(NvBallot(true));
	return asfloat(NvShfl(asint(expr), firstLane));
}

uint WaveReadLaneFirst(const in uint expr)
{
    uint firstLane = firstbitlow(NvBallot(true));
	return asuint(NvShfl(asint(expr), firstLane));
}

uint2 WaveReadLaneFirst(const in uint2 expr)
{
    uint firstLane = firstbitlow(NvBallot(true));
	return asuint(NvShfl(asint(expr), firstLane));
}

uint3 WaveReadLaneFirst(const in uint3 expr)
{
    uint firstLane = firstbitlow(NvBallot(true));
	return asuint(int3(NvShfl(asint(expr.xy), firstLane), NvShfl(asint(expr.z), firstLane)));
}

uint4 WaveReadLaneFirst(const in uint4 expr)
{
    uint firstLane = firstbitlow(NvBallot(true));
	return asuint(NvShfl(asint(expr), firstLane));
}

bool WaveReadLaneFirst(const in bool expr)
{
    uint firstLane = firstbitlow(NvBallot(true));
	return bool(NvShfl(int(expr), firstLane));
}

float WaveReadLaneAt(const in float expr, const in uint laneIndex)
{
	return asfloat(NvShfl(asint(expr), laneIndex));
}

float2 WaveReadLaneAt(const in float2 expr, const in uint laneIndex)
{
	return asfloat(NvShfl(asint(expr), laneIndex));
}

float3 WaveReadLaneAt(const in float3 expr, const in uint laneIndex)
{
	return asfloat(int3(NvShfl(asint(expr.xy), laneIndex), NvShfl(asint(expr.z), laneIndex)));
}

float4 WaveReadLaneAt(const in float4 expr, const in uint laneIndex)
{
	return asfloat(NvShfl(asint(expr), laneIndex));
}

uint WaveReadLaneAt(const in uint expr, const in uint laneIndex)
{
	return asuint(NvShfl(asint(expr), laneIndex));
}

uint2 WaveReadLaneAt(const in uint2 expr, const in uint laneIndex)
{
	return asuint(NvShfl(asint(expr), laneIndex));
}

uint3 WaveReadLaneAt(const in uint3 expr, const in uint laneIndex)
{
	return asuint(int3(NvShfl(asint(expr.xy), laneIndex), NvShfl(asint(expr.z), laneIndex)));
}

uint4 WaveReadLaneAt(const in uint4 expr, const in uint laneIndex)
{
	return asuint(NvShfl(asint(expr), laneIndex));
}

bool WaveReadLaneAt(const in bool expr, const in uint laneIndex)
{
	return bool(NvShfl(int(expr), laneIndex));
}

// Intrinsics depending on others

float QuadReadLaneAt(const in float sourceValue, const in uint quadLaneID)
{
    uint quadBase = WaveGetLaneIndex() & ~3U;
    return WaveReadLaneAt(sourceValue, quadBase + (quadLaneID & 3U));
}

uint QuadReadLaneAt(const in uint sourceValue, const in uint quadLaneID)
{
    uint quadBase = WaveGetLaneIndex() & ~3U;
    return WaveReadLaneAt(sourceValue, quadBase + (quadLaneID & 3U));
}

bool WaveActiveAllEqual(const in float expr)
{
    return NvAll(expr == WaveReadLaneFirst(expr));
}

uint WavePrefixCountBits(const in bool bBit)
{
    uint laneId = WaveGetLaneIndex();
    uint mask = NvBallot(bBit);
    uint lowerMask = (laneId == 0) ? 0 : ((1U << laneId) - 1);
    return countbits(mask & lowerMask);
}

float WavePrefixProduct(const in float value)
{
    uint laneId = WaveGetLaneIndex();
    float inc = value;
    for (uint delta = 1; delta < 32; delta <<= 1)
    {
        float up = asfloat(NvShflUp(asint(inc), delta));
        if (laneId >= delta)
        {
            inc *= up;
        }
    }
    float exc = asfloat(NvShflUp(asint(inc), 1));
    return (laneId == 0) ? 1.0f : exc;
}

uint WavePrefixProduct(const in uint value)
{
    uint laneId = WaveGetLaneIndex();
    uint inc = value;
    for (uint delta = 1; delta < 32; delta <<= 1)
    {
        uint up = asuint(NvShflUp(asint(inc), delta));
        if (laneId >= delta)
            inc *= up;
    }
    uint exc = asuint(NvShflUp(asint(inc), 1));
    return (laneId == 0) ? 1 : exc;
}

float WavePrefixSum(const in float value)
{
    uint laneId = WaveGetLaneIndex();
    float inc = value;
    for (uint delta = 1; delta < 32; delta <<= 1)
    {
        float up = asfloat(NvShflUp(asint(inc), delta));
        if (laneId >= delta)
            inc += up;
    }
    float exc = asfloat(NvShflUp(asint(inc), 1));
    return (laneId == 0) ? 0.0f : exc;
}

uint WavePrefixSum(const in uint value)
{
    uint laneId = WaveGetLaneIndex();
    uint inc = value;
    for (uint delta = 1; delta < 32; delta <<= 1)
    {
        uint up = asuint(NvShflUp(asint(inc), delta));
        if (laneId >= delta)
            inc += up;
    }
    uint exc = asuint(NvShflUp(asint(inc), 1));
    return (laneId == 0) ? 0 : exc;
}
#	else
// No HW specific extensions available, plain fallback required
#		define ZE_DEFAULT_LANE_SIZE 32

float QuadReadAcrossDiagonal(const in float localValue)
{
    return 0.0f;
}

uint QuadReadAcrossDiagonal(const in uint localValue)
{
    return 0;
}

float QuadReadLaneAt(const in float sourceValue, const in uint quadLaneID)
{
    return 0.0f;
}

uint QuadReadLaneAt(const in uint sourceValue, const in uint quadLaneID)
{
    return 0;
}

float QuadReadAcrossX(const in float localValue)
{
    return 0.0f;
}

float2 QuadReadAcrossX(const in float2 localValue)
{
    return 0.0f;
}

uint QuadReadAcrossX(const in uint localValue)
{
    return 0;
}

uint2 QuadReadAcrossX(const in uint2 localValue)
{
    return 0;
}

float QuadReadAcrossY(const in float localValue)
{
    return 0.0f;
}

float2 QuadReadAcrossY(const in float2 localValue)
{
    return 0.0f;
}

uint QuadReadAcrossY(const in uint localValue)
{
    return 0;
}

uint2 QuadReadAcrossY(const in uint2 localValue)
{
    return 0;
}

bool WaveActiveAllEqual(const in float expr)
{
    return false;
}

uint WaveActiveBitAnd(const in uint expr)
{
    return 0;
}

uint WaveActiveBitOr(const in uint expr)
{
    return 0;
}

uint WaveActiveBitXor(const in uint expr)
{
    return 0;
}

uint WaveActiveCountBits(bool bBit)
{
    return 0;
}

float WaveActiveMax(const in float expr)
{
    return 0.0f;
}

uint WaveActiveMax(const in uint expr)
{
    return 0;
}

float WaveActiveMin(const in float expr)
{
    return 0.0f;
}

uint WaveActiveMin(const in uint expr)
{
    return 0;
}

float WaveActiveProduct(const in float expr)
{
    return 0.0f;
}

uint WaveActiveProduct(const in uint expr)
{
    return 0;
}

float WaveActiveSum(const in float expr)
{
    return 0.0f;
}

uint WaveActiveSum(const in uint expr)
{
    return 0;
}

bool WaveActiveAllTrue(const in bool expr)
{
    return false;
}

bool WaveActiveAnyTrue(const in bool expr)
{
    return false;
}

uint4 WaveActiveBallot(const in bool expr)
{
    return uint4(0, 0, 0, 0);
}

uint WaveGetLaneCount()
{
	return 0;
}

uint WaveGetLaneIndex()
{
	return 0;
}

uint WavePrefixCountBits(const in bool bBit)
{
    return 0;
}

float WavePrefixProduct(const in float value)
{
    return 0.0f;
}

uint WavePrefixProduct(const in uint value)
{
    return 0;
}

float WavePrefixSum(const in float value)
{
    return 0.0f;
}

uint WavePrefixSum(const in uint value)
{
    return 0;
}

float WaveReadLaneFirst(const in float expr)
{
	return 0.0f;
}

float2 WaveReadLaneFirst(const in float2 expr)
{
	return 0.0f;
}

float3 WaveReadLaneFirst(const in float3 expr)
{
	return 0.0f;
}

float4 WaveReadLaneFirst(const in float4 expr)
{
	return 0.0f;
}

uint WaveReadLaneFirst(const in uint expr)
{
	return 0;
}

uint2 WaveReadLaneFirst(const in uint2 expr)
{
	return 0;
}

uint3 WaveReadLaneFirst(const in uint3 expr)
{
	return 0;
}

uint4 WaveReadLaneFirst(const in uint4 expr)
{
	return 0;
}

bool WaveReadLaneFirst(const in bool expr)
{
	return false;
}

float WaveReadLaneAt(const in float expr, const in uint laneIndex)
{
	return 0.0f;
}

float2 WaveReadLaneAt(const in float2 expr, const in uint laneIndex)
{
	return 0.0f;
}

float3 WaveReadLaneAt(const in float3 expr, const in uint laneIndex)
{
	return 0.0f;
}

float4 WaveReadLaneAt(const in float4 expr, const in uint laneIndex)
{
	return 0.0f;
}

uint WaveReadLaneAt(const in uint expr, const in uint laneIndex)
{
	return 0;
}

uint2 WaveReadLaneAt(const in uint2 expr, const in uint laneIndex)
{
	return 0;
}

uint3 WaveReadLaneAt(const in uint3 expr, const in uint laneIndex)
{
	return 0;
}

uint4 WaveReadLaneAt(const in uint4 expr, const in uint laneIndex)
{
	return 0;
}

bool WaveReadLaneAt(const in bool expr, const in uint laneIndex)
{
	return false;
}
#	endif

bool WaveIsFirstLane()
{
	return WaveGetLaneIndex() == 0;
}
#endif

#endif // WAVE_OPS_EMULATION_HLSLI