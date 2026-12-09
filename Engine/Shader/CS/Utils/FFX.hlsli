#ifndef FFX_CS_HLSLI
#define FFX_CS_HLSLI

#define FFX_HLSL_SM ZE_HLSL_SHADER_MODEL

#if defined(_ZE_HALF_PRECISION) && ZE_HLSL_SHADER_MODEL >= 62
#	define FFX_HALF 1
#else
#	define FFX_HALF 0
#endif

// Cannot set wave size for SM below 6.6
#if defined(_ZE_PREFER_WAVE64) && ZE_HLSL_SHADER_MODEL >= 66
#	define ZE_CS_WAVE64 [WaveSize(64)]
#else
#	define ZE_CS_WAVE64
#endif
// If forcing wave ops then providing a fallback for SM < 6.0
#ifdef _ZE_FORCE_FFX_WAVE
#	include "WaveOpsEmulation.hlsli"
#elif ZE_HLSL_SHADER_MODEL < 60
// No WaveReadLaneAt() function present below SM6.0
#	define FFX_SPD_NO_WAVE_OPERATIONS 1
#endif
// Wave operations only available for SM6.6+
#if ZE_HLSL_SHADER_MODEL >= 66 || defined(_ZE_FORCE_FFX_WAVE)
#	define FFX_WAVE 1
#endif

// Default options
#ifndef FFX_FSR1_OPTION_APPLY_RCAS
#	define FFX_FSR1_OPTION_APPLY_RCAS 0
#endif
#ifndef FFX_FSR1_OPTION_SRGB_CONVERSIONS
#	define FFX_FSR1_OPTION_SRGB_CONVERSIONS 0
#endif
#ifndef FFX_FSR1_OPTION_RCAS_PASSTHROUGH_ALPHA
#	define FFX_FSR1_OPTION_RCAS_PASSTHROUGH_ALPHA 0
#endif
#ifndef FFX_FSR2_OPTION_JITTERED_MOTION_VECTORS
#	define FFX_FSR2_OPTION_JITTERED_MOTION_VECTORS 0
#endif
#ifndef FFX_FSR2_OPTION_HDR_COLOR_INPUT
#	define FFX_FSR2_OPTION_HDR_COLOR_INPUT 0
#endif
#ifndef FFX_FSR2_OPTION_APPLY_SHARPENING
#	define FFX_FSR2_OPTION_APPLY_SHARPENING 0
#endif
// Only reproject differs between reference (default) and LUT
#ifndef FFX_FSR2_OPTION_REPROJECT_USE_LANCZOS_TYPE
#   define FFX_FSR2_OPTION_REPROJECT_USE_LANCZOS_TYPE 0
#endif
#ifndef FFX_FSR3UPSCALER_OPTION_REPROJECT_USE_LANCZOS_TYPE
#   define FFX_FSR3UPSCALER_OPTION_REPROJECT_USE_LANCZOS_TYPE 0
#endif

// Upsample currently always uses approximation
#define FFX_FSR2_OPTION_UPSAMPLE_USE_LANCZOS_TYPE 2
#define FFX_FSR3UPSCALER_OPTION_UPSAMPLE_USE_LANCZOS_TYPE 2
// Controls which part of code should use half precission even when requested
#define FFX_FSR2_OPTION_UPSAMPLE_SAMPLERS_USE_DATA_HALF 0
#define FFX_FSR2_OPTION_ACCUMULATE_SAMPLERS_USE_DATA_HALF 0
#define FFX_FSR2_OPTION_REPROJECT_SAMPLERS_USE_DATA_HALF 1
#define FFX_FSR2_OPTION_POSTPROCESSLOCKSTATUS_SAMPLERS_USE_DATA_HALF 0
#define FFX_FSR3UPSCALER_OPTION_UPSAMPLE_SAMPLERS_USE_DATA_HALF 0
#define FFX_FSR3UPSCALER_OPTION_ACCUMULATE_SAMPLERS_USE_DATA_HALF 0
#define FFX_FSR3UPSCALER_OPTION_REPROJECT_SAMPLERS_USE_DATA_HALF 1
#define FFX_FSR3UPSCALER_OPTION_POSTPROCESSLOCKSTATUS_SAMPLERS_USE_DATA_HALF 0

#include "WarningGuardOn.hlsli"
#ifdef _ZE_FFX_API
#	include "api/internal/gpu/ffx_core.h"
#else
#	include "ffx_core.h"
#endif
#include "WarningGuardOff.hlsli"

#endif // FFX_CS_HLSLI