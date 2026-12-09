#include "GFX/External/FfxEffects.h"
ZE_WARNING_PUSH
#include "FidelityFX/host/ffx_cacao.h"
#include "FidelityFX/host/ffx_denoiser.h"
#include "FidelityFX/host/ffx_dof.h"
#include "FidelityFX/host/ffx_fsr1.h"
#include "FidelityFX/host/ffx_fsr2.h"
#include "FidelityFX/host/ffx_fsr3upscaler.h"
#include "FidelityFX/host/ffx_lens.h"
#include "FidelityFX/host/ffx_lpm.h"
#include "FidelityFX/host/ffx_sssr.h"
#include "../src/components/cacao/ffx_cacao_private.h"
#include "../src/components/denoiser/ffx_denoiser_private.h"
#include "../src/components/dof/ffx_dof_private.h"
#include "../src/components/fsr1/ffx_fsr1_private.h"
#include "../src/components/fsr2/ffx_fsr2_private.h"
#include "../src/components/fsr3upscaler/ffx_fsr3upscaler_private.h"
#include "../src/components/lens/ffx_lens_private.h"
#include "../src/components/lpm/ffx_lpm_private.h"
#include "../src/components/sssr/ffx_sssr_private.h"
ZE_WARNING_POP

namespace ZE::GFX::External::FFX
{
	// Max of all the effect's needs
	static const U32 SLOTS[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
	static const U32 COUNTS[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };

	FfxErrorCode GetShaderInfoCACAO(Device* dev, FfxPass pass, U32 permutationOptions, FfxShaderBlob& shaderBlob, Resource::Shader* shader) noexcept;
	FfxErrorCode GetShaderInfoDenoiser(Device* dev, FfxPass pass, U32 permutationOptions, FfxShaderBlob& shaderBlob, Resource::Shader* shader) noexcept;
	FfxErrorCode GetShaderInfoDOF(Device* dev, FfxPass pass, U32 permutationOptions, FfxShaderBlob& shaderBlob, Resource::Shader* shader) noexcept;
	FfxErrorCode GetShaderInfoFSR1(Device* dev, FfxPass pass, U32 permutationOptions, FfxShaderBlob& shaderBlob, Resource::Shader* shader) noexcept;
	FfxErrorCode GetShaderInfoFSR2(Device* dev, FfxPass pass, U32 permutationOptions, FfxShaderBlob& shaderBlob, Resource::Shader* shader) noexcept;
	FfxErrorCode GetShaderInfoFSR3(Device* dev, FfxPass pass, U32 permutationOptions, FfxShaderBlob& shaderBlob, Resource::Shader* shader) noexcept;
	FfxErrorCode GetShaderInfoLens(Device* dev, FfxPass pass, U32 permutationOptions, FfxShaderBlob& shaderBlob, Resource::Shader* shader) noexcept;
	FfxErrorCode GetShaderInfoLPM(Device* dev, FfxPass pass, U32 permutationOptions, FfxShaderBlob& shaderBlob, Resource::Shader* shader) noexcept;
	FfxErrorCode GetShaderInfoSSSR(Device* dev, FfxPass pass, U32 permutationOptions, FfxShaderBlob& shaderBlob, Resource::Shader* shader) noexcept;
	FfxErrorCode InitShader(Resource::Shader& shader, Device* dev, const std::string& name) noexcept;
	std::string GetGeneralPermutation(bool fp16, bool wave64) noexcept;

	U64 GetPipelineID(FfxEffect effect, FfxPass passId, U32 permutationOptions) noexcept
	{
		ZE_ASSERT(effect <= UINT8_MAX, "FFX effect id outside of cast range!");
		ZE_ASSERT(passId <= UINT8_MAX, "FFX pass id outside of cast range!");
		switch (effect)
		{
		case FFX_EFFECT_CACAO:
		{
			switch (passId)
			{
			case FFX_CACAO_PASS_CLEAR_LOAD_COUNTER:
			permutationOptions = 0;
			break;
			case FFX_CACAO_PASS_PREPARE_DOWNSAMPLED_DEPTHS:
			case FFX_CACAO_PASS_PREPARE_NATIVE_DEPTHS:
			case FFX_CACAO_PASS_PREPARE_DOWNSAMPLED_DEPTHS_HALF:
			case FFX_CACAO_PASS_PREPARE_NATIVE_DEPTHS_HALF:
			case FFX_CACAO_PASS_PREPARE_DOWNSAMPLED_DEPTHS_AND_MIPS:
			case FFX_CACAO_PASS_PREPARE_NATIVE_DEPTHS_AND_MIPS:
			case FFX_CACAO_PASS_PREPARE_DOWNSAMPLED_NORMALS:
			case FFX_CACAO_PASS_PREPARE_NATIVE_NORMALS:
			case FFX_CACAO_PASS_PREPARE_DOWNSAMPLED_NORMALS_FROM_INPUT_NORMALS:
			case FFX_CACAO_PASS_PREPARE_NATIVE_NORMALS_FROM_INPUT_NORMALS:
			case FFX_CACAO_PASS_GENERATE_Q0:
			case FFX_CACAO_PASS_GENERATE_Q1:
			case FFX_CACAO_PASS_GENERATE_Q2:
			case FFX_CACAO_PASS_GENERATE_Q3:
			case FFX_CACAO_PASS_GENERATE_Q3_BASE:
			case FFX_CACAO_PASS_GENERATE_IMPORTANCE_MAP:
			case FFX_CACAO_PASS_POST_PROCESS_IMPORTANCE_MAP_A:
			case FFX_CACAO_PASS_POST_PROCESS_IMPORTANCE_MAP_B:
			case FFX_CACAO_PASS_APPLY_NON_SMART_HALF:
			case FFX_CACAO_PASS_APPLY_NON_SMART:
			case FFX_CACAO_PASS_APPLY:
			permutationOptions &= CACAO_SHADER_PERMUTATION_FORCE_WAVE64;
			break;
			case FFX_CACAO_PASS_EDGE_SENSITIVE_BLUR_1:
			case FFX_CACAO_PASS_EDGE_SENSITIVE_BLUR_2:
			case FFX_CACAO_PASS_EDGE_SENSITIVE_BLUR_3:
			case FFX_CACAO_PASS_EDGE_SENSITIVE_BLUR_4:
			case FFX_CACAO_PASS_EDGE_SENSITIVE_BLUR_5:
			case FFX_CACAO_PASS_EDGE_SENSITIVE_BLUR_6:
			case FFX_CACAO_PASS_EDGE_SENSITIVE_BLUR_7:
			case FFX_CACAO_PASS_EDGE_SENSITIVE_BLUR_8:
			permutationOptions &= CACAO_SHADER_PERMUTATION_FORCE_WAVE64 | CACAO_SHADER_PERMUTATION_ALLOW_FP16;
			break;
			case FFX_CACAO_PASS_UPSCALE_BILATERAL_5X5:
			break;
			default:
			ZE_FAIL("Invalid pass for CACAO!");
			break;
			}
			break;
		}
		case FFX_EFFECT_DENOISER:
		{
			switch (passId)
			{
			case FFX_DENOISER_PASS_PREPARE_SHADOW_MASK:
			case FFX_DENOISER_PASS_SHADOWS_TILE_CLASSIFICATION:
			case FFX_DENOISER_PASS_FILTER_SOFT_SHADOWS_0:
			case FFX_DENOISER_PASS_FILTER_SOFT_SHADOWS_1:
			case FFX_DENOISER_PASS_FILTER_SOFT_SHADOWS_2:
			case FFX_DENOISER_PASS_REPROJECT_REFLECTIONS:
			case FFX_DENOISER_PASS_PREFILTER_REFLECTIONS:
			case FFX_DENOISER_PASS_RESOLVE_TEMPORAL_REFLECTIONS:
			permutationOptions &= DENOISER_SHADER_PERMUTATION_FORCE_WAVE64 | DENOISER_SHADER_PERMUTATION_ALLOW_FP16;
			break;
			default:
			ZE_FAIL("Invalid pass for Denoiser!");
			break;
			}
			break;
		}
		case FFX_EFFECT_DOF:
		{
			switch (passId)
			{
			case FFX_DOF_PASS_DOWNSAMPLE_DEPTH:
				permutationOptions &= DOF_SHADER_PERMUTATION_REVERSE_DEPTH | DOF_SHADER_PERMUTATION_FORCE_WAVE64;
				break;
			case FFX_DOF_PASS_DOWNSAMPLE_COLOR:
				permutationOptions &= DOF_SHADER_PERMUTATION_USE_FP16 | DOF_SHADER_PERMUTATION_FORCE_WAVE64;
				break;
			case FFX_DOF_PASS_DILATE:
				permutationOptions &= DOF_SHADER_PERMUTATION_FORCE_WAVE64;
				break;
			case FFX_DOF_PASS_BLUR:
				permutationOptions &= DOF_SHADER_PERMUTATION_MERGE_RINGS
					| DOF_SHADER_PERMUTATION_USE_FP16 | DOF_SHADER_PERMUTATION_FORCE_WAVE64;
				break;
			case FFX_DOF_PASS_COMPOSITE:
				permutationOptions &= DOF_SHADER_PERMUTATION_COMBINE_IN_PLACE
					| DOF_SHADER_PERMUTATION_USE_FP16 | DOF_SHADER_PERMUTATION_FORCE_WAVE64;
				break;
			default:
				ZE_FAIL("Invalid pass for DOF!");
				break;
			}
			break;
		}
		case FFX_EFFECT_FSR1:
		{
			switch (passId)
			{
			case FFX_FSR1_PASS_EASU:
			case FFX_FSR1_PASS_EASU_RCAS:
			permutationOptions &= FSR1_SHADER_PERMUTATION_SRGB_CONVERSIONS
				| FSR1_SHADER_PERMUTATION_FORCE_WAVE64 | FSR1_SHADER_PERMUTATION_ALLOW_FP16;
			break;
			case FFX_FSR1_PASS_RCAS:
			permutationOptions &= FSR1_SHADER_PERMUTATION_RCAS_PASSTHROUGH_ALPHA
				| FSR1_SHADER_PERMUTATION_FORCE_WAVE64 | FSR1_SHADER_PERMUTATION_ALLOW_FP16;
			break;
			default:
			ZE_FAIL("Invalid pass for FSR1!");
			break;
			}
			break;
		}
		case FFX_EFFECT_FSR2:
		{
			switch (passId)
			{
			case FFX_FSR2_PASS_DEPTH_CLIP:
			permutationOptions &= FSR2_SHADER_PERMUTATION_FORCE_WAVE64 | FSR2_SHADER_PERMUTATION_ALLOW_FP16 | FSR2_SHADER_PERMUTATION_DEPTH_INVERTED
				| FSR2_SHADER_PERMUTATION_LOW_RES_MOTION_VECTORS | FSR2_SHADER_PERMUTATION_JITTER_MOTION_VECTORS;
			break;
			case FFX_FSR2_PASS_RECONSTRUCT_PREVIOUS_DEPTH:
			permutationOptions &= FSR2_SHADER_PERMUTATION_FORCE_WAVE64 | FSR2_SHADER_PERMUTATION_ALLOW_FP16 | FSR2_SHADER_PERMUTATION_HDR_COLOR_INPUT
				| FSR2_SHADER_PERMUTATION_LOW_RES_MOTION_VECTORS | FSR2_SHADER_PERMUTATION_JITTER_MOTION_VECTORS;
			break;
			case FFX_FSR2_PASS_LOCK:
			permutationOptions &= FSR2_SHADER_PERMUTATION_FORCE_WAVE64 | FSR2_SHADER_PERMUTATION_ALLOW_FP16 | FSR2_SHADER_PERMUTATION_DEPTH_INVERTED;
			break;
			case FFX_FSR2_PASS_ACCUMULATE:
			case FFX_FSR2_PASS_ACCUMULATE_SHARPEN:
			permutationOptions &= FSR2_SHADER_PERMUTATION_FORCE_WAVE64 | FSR2_SHADER_PERMUTATION_ALLOW_FP16
				| FSR2_SHADER_PERMUTATION_HDR_COLOR_INPUT | FSR2_SHADER_PERMUTATION_LOW_RES_MOTION_VECTORS
				| FSR2_SHADER_PERMUTATION_USE_LANCZOS_TYPE | FSR2_SHADER_PERMUTATION_JITTER_MOTION_VECTORS;
			break;
			case FFX_FSR2_PASS_COMPUTE_LUMINANCE_PYRAMID:
			permutationOptions &= FSR2_SHADER_PERMUTATION_FORCE_WAVE64;
			break;
			case FFX_FSR2_PASS_RCAS:
			permutationOptions &= FSR2_SHADER_PERMUTATION_FORCE_WAVE64 | (_ZE_PLATFORM_XBOX_SCARLET ? FSR2_SHADER_PERMUTATION_ALLOW_FP16 : 0);
			break;
			case FFX_FSR2_PASS_GENERATE_REACTIVE:
			permutationOptions &= FSR2_SHADER_PERMUTATION_FORCE_WAVE64 | FSR2_SHADER_PERMUTATION_ALLOW_FP16;
			break;
			case FFX_FSR2_PASS_TCR_AUTOGENERATE:
			permutationOptions &= FSR2_SHADER_PERMUTATION_FORCE_WAVE64 | FSR2_SHADER_PERMUTATION_ALLOW_FP16 | FSR2_SHADER_PERMUTATION_JITTER_MOTION_VECTORS;
			break;
			default:
			ZE_FAIL("Invalid pass for FSR2!");
			break;
			}
			break;
		}
		case FFX_EFFECT_FSR3UPSCALER:
		{
			switch (passId)
			{
			case FFX_FSR3UPSCALER_PASS_PREPARE_INPUTS:
			permutationOptions &= FSR3UPSCALER_SHADER_PERMUTATION_FORCE_WAVE64 | FSR3UPSCALER_SHADER_PERMUTATION_DEPTH_INVERTED
				| FSR3UPSCALER_SHADER_PERMUTATION_LOW_RES_MOTION_VECTORS | FSR3UPSCALER_SHADER_PERMUTATION_JITTER_MOTION_VECTORS;
			break;
			case FFX_FSR3UPSCALER_PASS_LUMA_PYRAMID:
			case FFX_FSR3UPSCALER_PASS_SHADING_CHANGE_PYRAMID:
			case FFX_FSR3UPSCALER_PASS_SHADING_CHANGE:
			case FFX_FSR3UPSCALER_PASS_LUMA_INSTABILITY:
			case FFX_FSR3UPSCALER_PASS_DEBUG_VIEW:
			permutationOptions &= FSR3UPSCALER_SHADER_PERMUTATION_FORCE_WAVE64;
			break;
			case FFX_FSR3UPSCALER_PASS_PREPARE_REACTIVITY:
			case FFX_FSR3UPSCALER_PASS_GENERATE_REACTIVE:
			permutationOptions &= FSR3UPSCALER_SHADER_PERMUTATION_FORCE_WAVE64 | FSR3UPSCALER_SHADER_PERMUTATION_ALLOW_FP16;
			break;
			case FFX_FSR3UPSCALER_PASS_ACCUMULATE:
			case FFX_FSR3UPSCALER_PASS_ACCUMULATE_SHARPEN:
			permutationOptions &= FSR3UPSCALER_SHADER_PERMUTATION_FORCE_WAVE64
				| FSR3UPSCALER_SHADER_PERMUTATION_ALLOW_FP16 | FSR3UPSCALER_SHADER_PERMUTATION_USE_LANCZOS_TYPE
				| FSR3UPSCALER_SHADER_PERMUTATION_ENABLE_SHARPENING | FSR3UPSCALER_SHADER_PERMUTATION_HDR_COLOR_INPUT
				| FSR3UPSCALER_SHADER_PERMUTATION_LOW_RES_MOTION_VECTORS | FSR3UPSCALER_SHADER_PERMUTATION_JITTER_MOTION_VECTORS;
			break;
			case FFX_FSR3UPSCALER_PASS_RCAS:
			permutationOptions &= FSR3UPSCALER_SHADER_PERMUTATION_FORCE_WAVE64 | (_ZE_PLATFORM_XBOX_SCARLET ? FSR3UPSCALER_SHADER_PERMUTATION_ALLOW_FP16 : 0);
			break;
			case FFX_FSR3UPSCALER_PASS_TCR_AUTOGENERATE:
			default:
			ZE_FAIL("Invalid pass for FSR3!");
			break;
			}
			break;
		}
		case FFX_EFFECT_LENS:
		{
			switch (passId)
			{
			case FFX_LENS_PASS_MAIN_PASS:
				permutationOptions &= LENS_SHADER_PERMUTATION_ALLOW_FP16 | LENS_SHADER_PERMUTATION_FORCE_WAVE64;
				break;
			default:
				ZE_FAIL("Invalid pass for Lens!");
				break;
			}
			break;
		}
		case FFX_EFFECT_LPM:
		{
			switch (passId)
			{
			case FFX_LPM_PASS_FILTER:
				permutationOptions &= LPM_SHADER_PERMUTATION_ALLOW_FP16 | LPM_SHADER_PERMUTATION_FORCE_WAVE64;
				break;
			default:
				ZE_FAIL("Invalid pass for LPM!");
				break;
			}
			break;
		}
		case FFX_EFFECT_SSSR:
		{
			switch (passId)
			{
			case FFX_SSSR_PASS_DEPTH_DOWNSAMPLE:
				permutationOptions &= SSSR_SHADER_PERMUTATION_ALLOW_FP16 | SSSR_SHADER_PERMUTATION_DEPTH_INVERTED;
				break;
			case FFX_SSSR_PASS_CLASSIFY_TILES:
				permutationOptions &= SSSR_SHADER_PERMUTATION_ALLOW_FP16 | SSSR_SHADER_PERMUTATION_FORCE_WAVE64;
				break;
			case FFX_SSSR_PASS_PREPARE_BLUE_NOISE_TEXTURE:
			case FFX_SSSR_PASS_PREPARE_INDIRECT_ARGS:
				permutationOptions &= SSSR_SHADER_PERMUTATION_FORCE_WAVE64;
				break;
			case FFX_SSSR_PASS_INTERSECTION:
				permutationOptions &= SSSR_SHADER_PERMUTATION_FORCE_WAVE64 | SSSR_SHADER_PERMUTATION_DEPTH_INVERTED;
				break;
			default:
				ZE_FAIL("Invalid pass for SSSR!");
				break;
			}
			break;
		}
		default:
		ZE_FAIL("Selected effect has not been implemented yet!");
		}
		return static_cast<U64>(effect) | (static_cast<U64>(passId) << 8) | (static_cast<U64>(permutationOptions) << 16);
	}

	FfxErrorCode GetShaderInfo(Device* dev, FfxEffect effect, FfxPass pass, U32 permutationOptions, FfxShaderBlob& shaderBlob, Resource::Shader* shader) noexcept
	{
		FfxErrorCode code = FFX_OK;
		switch (effect)
		{
		default:
			ZE_FAIL("Selected effect has not been implemented yet!");
			return FFX_ERROR_INVALID_ENUM;
		case FFX_EFFECT_CACAO:
			code = GetShaderInfoCACAO(dev, pass, permutationOptions, shaderBlob, shader);
			break;
		case FFX_EFFECT_DENOISER:
			code = GetShaderInfoDenoiser(dev, pass, permutationOptions, shaderBlob, shader);
			break;
		case FFX_EFFECT_DOF:
			code = GetShaderInfoDOF(dev, pass, permutationOptions, shaderBlob, shader);
			break;
		case FFX_EFFECT_FSR1:
			code = GetShaderInfoFSR1(dev, pass, permutationOptions, shaderBlob, shader);
			break;
		case FFX_EFFECT_FSR2:
			code = GetShaderInfoFSR2(dev, pass, permutationOptions, shaderBlob, shader);
			break;
		case FFX_EFFECT_FSR3UPSCALER:
			code = GetShaderInfoFSR3(dev, pass, permutationOptions, shaderBlob, shader);
			break;
		case FFX_EFFECT_LENS:
			code = GetShaderInfoLens(dev, pass, permutationOptions, shaderBlob, shader);
			break;
		case FFX_EFFECT_LPM:
			code = GetShaderInfoLPM(dev, pass, permutationOptions, shaderBlob, shader);
			break;
		case FFX_EFFECT_SSSR:
			code = GetShaderInfoSSSR(dev, pass, permutationOptions, shaderBlob, shader);
			break;
		}
		return code;
	}

	FfxErrorCode GetShaderInfoCACAO(Device* dev, FfxPass pass, U32 permutationOptions, FfxShaderBlob& shaderBlob, Resource::Shader* shader) noexcept
	{
		static const char* cbvNames[] = { "SSAOConstantsBuffer_t" };
		static const char* samplerNames[] = { "g_PointClampSampler", "g_PointMirrorSampler", "g_LinearClampSampler", "g_ViewspaceDepthTapSampler" };
		static constexpr const char** POINT_CLAMP_SAMPLER_NAME = samplerNames;
		static constexpr const char** POINT_MIRROR_SAMPLER_NAME = samplerNames + 1;
		static constexpr const char** LINEAR_CLAMP_SAMPLER_NAME = samplerNames + 2;
		static constexpr const char** GENERATE_SAMPLER_NAMES = samplerNames + 1;
		static constexpr const U32* POINT_CLAMP_SAMPLER_SLOT = SLOTS;
		static constexpr const U32* POINT_MIRROR_SAMPLER_SLOT = SLOTS + 1;
		static constexpr const U32* LINEAR_CLAMP_SAMPLER_SLOT = SLOTS + 2;
		static constexpr const U32* GENERATE_SAMPLER_SLOTS = SLOTS + 1;

		const bool fp16 = permutationOptions & CACAO_SHADER_PERMUTATION_ALLOW_FP16;
		const bool wave64 = permutationOptions & CACAO_SHADER_PERMUTATION_FORCE_WAVE64;
		const bool upscaleSmartApply = permutationOptions & CACAO_SHADER_PERMUTATION_APPLY_SMART;
		const bool prepareDownsampled = pass == FFX_CACAO_PASS_PREPARE_DOWNSAMPLED_DEPTHS
			|| pass == FFX_CACAO_PASS_PREPARE_DOWNSAMPLED_DEPTHS_HALF
			|| pass == FFX_CACAO_PASS_PREPARE_DOWNSAMPLED_DEPTHS_AND_MIPS
			|| pass == FFX_CACAO_PASS_PREPARE_DOWNSAMPLED_NORMALS
			|| pass == FFX_CACAO_PASS_PREPARE_DOWNSAMPLED_NORMALS_FROM_INPUT_NORMALS;

		auto getPreparePermutation = [](bool normalsInput, bool half, bool downsampled, bool wave64) -> std::string
			{
				std::string suffix = "";
				if (normalsInput || half || downsampled || wave64)
				{
					suffix = '_';
					if (normalsInput)
						suffix += 'I';
					if (half)
						suffix += 'F';
					if (downsampled)
						suffix += 'D';
					if (wave64)
						suffix += 'W';
				}
				return suffix;
			};

		bool applyNonSmart = false;
		bool half = false;
		bool inputNormals = false;
		switch (pass)
		{
		case FFX_CACAO_PASS_CLEAR_LOAD_COUNTER:
		{
			static const char* uavNames[] = { "g_RwLoadCounter" };
			static constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				0, 0, 1, 0, 0, 0, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				nullptr, nullptr, nullptr, nullptr, // CBV
				nullptr, nullptr, nullptr, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				nullptr, nullptr, nullptr, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "CACAOClearCounterCS");
			break;
		}
		case FFX_CACAO_PASS_PREPARE_DOWNSAMPLED_DEPTHS_HALF:
		case FFX_CACAO_PASS_PREPARE_NATIVE_DEPTHS_HALF:
			half = true;
			[[fallthrough]];
		case FFX_CACAO_PASS_PREPARE_DOWNSAMPLED_DEPTHS:
		case FFX_CACAO_PASS_PREPARE_NATIVE_DEPTHS:
		{
			static const char* srvNames[] = { "g_DepthIn" };
			static const char* uavNames[] = { "g_RwDeinterleavedDepth" };
			static constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 1, 1, 0, 0, 1, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNames, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				POINT_CLAMP_SAMPLER_NAME, POINT_CLAMP_SAMPLER_SLOT, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "CACAOPrepareDepthCS" + getPreparePermutation(false, half, prepareDownsampled, wave64));
			break;
		}
		case FFX_CACAO_PASS_PREPARE_DOWNSAMPLED_DEPTHS_AND_MIPS:
		case FFX_CACAO_PASS_PREPARE_NATIVE_DEPTHS_AND_MIPS:
		{
			static const char* srvNames[] = { "g_DepthIn" };
			static const char* uavNames[] = { "g_RwDepthMips" };
			static const U32 uavCounts[] = { 4 };
			static constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 1, 1, 0, 0, 1, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNames, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, uavCounts, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				POINT_CLAMP_SAMPLER_NAME, POINT_CLAMP_SAMPLER_SLOT, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "CACAOPrepareDepthMipsCS" + getPreparePermutation(false, false, prepareDownsampled, wave64));
			break;
		}
		case FFX_CACAO_PASS_PREPARE_DOWNSAMPLED_NORMALS_FROM_INPUT_NORMALS:
		case FFX_CACAO_PASS_PREPARE_NATIVE_NORMALS_FROM_INPUT_NORMALS:
			inputNormals = true;
			[[fallthrough]];
		case FFX_CACAO_PASS_PREPARE_DOWNSAMPLED_NORMALS:
		case FFX_CACAO_PASS_PREPARE_NATIVE_NORMALS:
		{
			static const char* srvNames[] = { "g_DepthIn" };
			static const char* srvNamesInputNormals[] = { "g_NormalIn" };
			static const char* uavNames[] = { "g_RwDeinterleavedNormals" };
			const FfxShaderBlob blob =
			{
				nullptr, 0, // Blob, data
				1, 1, 1, 0, 0, 1, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNames, SLOTS, COUNTS, nullptr, // CBV
				inputNormals ? srvNamesInputNormals : srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				POINT_CLAMP_SAMPLER_NAME, POINT_CLAMP_SAMPLER_SLOT, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &blob, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "CACAOPrepareNormalsCS" + getPreparePermutation(inputNormals, false, prepareDownsampled, wave64));
			break;
		}
		case FFX_CACAO_PASS_GENERATE_Q0:
		case FFX_CACAO_PASS_GENERATE_Q1:
		case FFX_CACAO_PASS_GENERATE_Q2:
		case FFX_CACAO_PASS_GENERATE_Q3:
		case FFX_CACAO_PASS_GENERATE_Q3_BASE:
		{
			static const char* srvNames[] = { "g_DeinterleavedDepth", "g_DeinterleavedNormals", "g_LoadCounter", "g_SsaoBufferPong", "g_ImportanceMap" };
			static const char* uavNames[] = { "g_RwSsaoBufferPing" };

			const U8 generateVersion = Utils::SafeCast<U8>(pass - FFX_CACAO_PASS_GENERATE_Q0);
			const FfxShaderBlob blob =
			{
				nullptr, 0, // Blob, data
				1, generateVersion == 3 ? 5U : 2U, 1, 0, 0, 3, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNames, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				GENERATE_SAMPLER_NAMES, GENERATE_SAMPLER_SLOTS, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &blob, sizeof(FfxShaderBlob));

			if (shader)
			{
				std::string name = "CACAOGenerateCS";
				if (generateVersion > 0 || wave64)
				{
					name += '_';
					if (generateVersion > 0)
					{
						name += "Q";
						if (generateVersion == 4)
							name += "3B";
						else
							name += std::to_string(generateVersion);
					}
					if (wave64)
						name += "W";
				}
				return InitShader(*shader, dev, name);
			}
			break;
		}
		case FFX_CACAO_PASS_GENERATE_IMPORTANCE_MAP:
		{
			static const char* srvNames[] = { "g_SsaoBufferPong" };
			static const char* uavNames[] = { "g_RwImportanceMap" };
			static constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 1, 1, 0, 0, 1, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNames, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				POINT_CLAMP_SAMPLER_NAME, POINT_CLAMP_SAMPLER_SLOT, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "CACAOImportanceMapGenerateCS" + GetGeneralPermutation(false, wave64));
			break;
		}
		case FFX_CACAO_PASS_POST_PROCESS_IMPORTANCE_MAP_A:
		{
			static const char* srvNames[] = { "g_ImportanceMap" };
			static const char* uavNames[] = { "g_RwImportanceMapPong" };
			static constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 1, 1, 0, 0, 1, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNames, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				LINEAR_CLAMP_SAMPLER_NAME, LINEAR_CLAMP_SAMPLER_SLOT, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "CACAOImportanceMapProcessACS" + GetGeneralPermutation(false, wave64));
			break;
		}
		case FFX_CACAO_PASS_POST_PROCESS_IMPORTANCE_MAP_B:
		{
			static const char* srvNames[] = { "g_ImportanceMapPong" };
			static const char* uavNames[] = { "g_RwLoadCounter", "g_RwImportanceMap" };
			static constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 1, 2, 0, 0, 1, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNames, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				LINEAR_CLAMP_SAMPLER_NAME, LINEAR_CLAMP_SAMPLER_SLOT, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "CACAOImportanceMapProcessBCS" + GetGeneralPermutation(false, wave64));
			break;
		}
		case FFX_CACAO_PASS_EDGE_SENSITIVE_BLUR_1:
		case FFX_CACAO_PASS_EDGE_SENSITIVE_BLUR_2:
		case FFX_CACAO_PASS_EDGE_SENSITIVE_BLUR_3:
		case FFX_CACAO_PASS_EDGE_SENSITIVE_BLUR_4:
		case FFX_CACAO_PASS_EDGE_SENSITIVE_BLUR_5:
		case FFX_CACAO_PASS_EDGE_SENSITIVE_BLUR_6:
		case FFX_CACAO_PASS_EDGE_SENSITIVE_BLUR_7:
		case FFX_CACAO_PASS_EDGE_SENSITIVE_BLUR_8:
		{
			static const char* srvNames[] = { "g_SsaoBufferPing" };
			static const char* uavNames[] = { "g_RwSsaoBufferPong" };
			static constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 1, 1, 0, 0, 1, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNames, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				POINT_MIRROR_SAMPLER_NAME, POINT_MIRROR_SAMPLER_SLOT, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
			{
				std::string name = "CACAOBlurCS";
				const U8 blurCount = Utils::SafeCast<U8>(pass - FFX_CACAO_PASS_EDGE_SENSITIVE_BLUR_1 + 1);
				if (blurCount > 1 || fp16 || wave64)
				{
					name += '_';
					if (blurCount > 1)
						name += std::to_string(blurCount);
					if (fp16)
						name += "H";
					if (wave64)
						name += "W";
				}
				return InitShader(*shader, dev, name);
			}
			break;
		}
		case FFX_CACAO_PASS_APPLY_NON_SMART_HALF:
			half = true;
			[[fallthrough]];
		case FFX_CACAO_PASS_APPLY_NON_SMART:
			applyNonSmart = true;
			[[fallthrough]];
		case FFX_CACAO_PASS_APPLY:
		{
			static const char* srvNames[] = { "g_SsaoBufferPing" };
			static const char* uavNames[] = { "g_RwOutput" };
			static constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 1, 1, 0, 0, 1, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNames, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				LINEAR_CLAMP_SAMPLER_NAME, LINEAR_CLAMP_SAMPLER_SLOT, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
			{
				std::string name = "CACAOApplyCS";
				if (applyNonSmart || wave64)
				{
					name += '_';
					if (applyNonSmart)
					{
						name += "NS";
						if (half)
							name += "F";
					}
					if (wave64)
						name += "W";
				}
				return InitShader(*shader, dev, name);
			}
			break;
		}
		case FFX_CACAO_PASS_UPSCALE_BILATERAL_5X5:
		{
			static const char* srvNames[] = { "g_DepthIn", "g_DeinterleavedDepth", "g_SsaoBufferPing" };
			static const char* uavNames[] = { "g_RwOutput" };
			static const char* splrNames[] = { "g_PointClampSampler", "g_LinearClampSampler" };
			static const U32 splrSlots[] = { 0, 2 };
			static constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 3, 1, 0, 0, 2, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNames, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				splrNames, splrSlots, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
			{
				std::string name = "CACAOUpscaleCS";
				if (upscaleSmartApply || fp16 || wave64)
				{
					name += '_';
					if (upscaleSmartApply)
						name += "S";
					if (fp16)
						name += "H";
					if (wave64)
						name += "W";
				}
				return InitShader(*shader, dev, name);
			}
			break;
		}
		default:
		{
			ZE_FAIL("Invalid pass for CACAO!");
			return FFX_ERROR_INVALID_ENUM;
		}
		}
		return FFX_OK;
	}

	FfxErrorCode GetShaderInfoDenoiser(Device* dev, FfxPass pass, U32 permutationOptions, FfxShaderBlob& shaderBlob, Resource::Shader* shader) noexcept
	{
		static const char* cbvNamesReflections[] = { "cbDenoiserReflections" };
		static const char* shadowsSamplerNames[] = { "s_trilinerClamp" };
		static const char* reflectionsSamplerNames[] = { "s_LinearSampler" };

		const bool fp16 = permutationOptions & DENOISER_SHADER_PERMUTATION_ALLOW_FP16;
		const bool wave64 = permutationOptions & DENOISER_SHADER_PERMUTATION_FORCE_WAVE64;

		auto getPermutationShadow = [](U8 filterPass, bool fp16, bool wave64) -> std::string
			{
				std::string suffix = "";
				if (filterPass || fp16 || wave64)
				{
					suffix = '_';
					if (filterPass)
						suffix += filterPass == 1 ? '1' : '2';
					if (fp16)
						suffix += 'H';
					if (wave64)
						suffix += 'W';
					if (Settings::GetGfxApi() == GfxApiType::DX11)
					{
						switch (Settings::GfxConfig.GetDeviceCaps().Vendor)
						{
						case VendorGPU::AMD:
							suffix += 'A';
							break;
						case VendorGPU::Nvidia:
							suffix += 'V';
							break;
						default:
							break;
						}
					}
				}
				return suffix;
			};

		switch (pass)
		{
		case FFX_DENOISER_PASS_PREPARE_SHADOW_MASK:
		{
			static const char* cbvName0[] = { "cb0DenoiserShadows" };
			static const char* srvNames[] = { "r_hit_mask_results" };
			static const char* uavNames[] = { "rw_shadow_mask" };
			static constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 1, 0, 0, 1, 0, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvName0, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				nullptr, nullptr, nullptr, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				uavNames, SLOTS, COUNTS, nullptr, // UAV buff
				nullptr, nullptr, nullptr, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "DenoiserShadowsPrepareMaskCS" + getPermutationShadow(0, fp16, wave64));
			break;
		}
		case FFX_DENOISER_PASS_SHADOWS_TILE_CLASSIFICATION:
		{
			static const char* cbvName1[] = { "cb1DenoiserShadows" };
			static const char* srvNames[] = { "r_normal", "r_previous_depth", "r_velocity", "r_depth", "r_previous_moments", "r_history" };
			static const char* uavTexNames[] = { "rw_reprojection_results", "rw_current_moments" };
			static const char* uavBuffNames[] = { "rw_raytracer_result", "rw_tile_metadata" };
			static constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 6, 2, 0, 2, 1, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvName1, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavTexNames, SLOTS + 2, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				uavBuffNames, SLOTS, COUNTS, nullptr, // UAV buff
				shadowsSamplerNames, SLOTS, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "DenoiserShadowsClassificationCS" + getPermutationShadow(0, fp16, wave64));
			break;
		}
		case FFX_DENOISER_PASS_FILTER_SOFT_SHADOWS_0:
		case FFX_DENOISER_PASS_FILTER_SOFT_SHADOWS_1:
		case FFX_DENOISER_PASS_FILTER_SOFT_SHADOWS_2:
		{
			static const char* srvNames[] = { "r_depth", "r_normal", "r_filter_input" };
			static const char* uavTexNames[] = { "rw_history" };
			static const char* uavTexNamesLastPass[] = { "rw_filter_output" };
			static const char* uavBuffNames[] = { "rw_tile_metadata" };
			const FfxShaderBlob blob =
			{
				nullptr, 0, // Blob, data
				1, 2U + fp16, 1, 0, 1, 0, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNamesReflections, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				pass == FFX_DENOISER_PASS_FILTER_SOFT_SHADOWS_2 ? uavTexNamesLastPass : uavTexNames, SLOTS + 1, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				uavBuffNames, SLOTS, COUNTS, nullptr, // UAV buff
				nullptr, nullptr, nullptr, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &blob, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "DenoiserShadowsFilterCS" + getPermutationShadow(Utils::SafeCast<U8>(pass) - FFX_DENOISER_PASS_FILTER_SOFT_SHADOWS_0, fp16, wave64));
			break;
		}
		case FFX_DENOISER_PASS_REPROJECT_REFLECTIONS:
		{
			static const char* srvNames[] = { "r_extracted_roughness", "r_radiance", "r_variance", "r_input_normal", "r_normal_history", "r_radiance_history", "r_roughness_history", "r_depth_history", "r_input_depth_hierarchy", "r_input_motion_vectors", "r_sample_count" };
			static const char* uavTexNames[] = { "rw_reprojected_radiance", "rw_variance", "rw_sample_count", "rw_average_radiance" };
			static const char* uavBuffNames[] = { "rw_denoiser_tile_list" };
			static constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 11, 4, 0, 1, 1, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNamesReflections, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavTexNames, SLOTS + 1, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				uavBuffNames, SLOTS, COUNTS, nullptr, // UAV buff
				reflectionsSamplerNames, SLOTS, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "DenoiserReflectionsReprojectCS" + GetGeneralPermutation(fp16, wave64));
			break;
		}
		case FFX_DENOISER_PASS_PREFILTER_REFLECTIONS:
		{
			static const char* srvNames[] = { "r_radiance", "r_variance", "r_input_normal", "r_extracted_roughness", "r_average_radiance", "r_input_depth_hierarchy" };
			static const char* uavTexNames[] = { "rw_radiance", "rw_variance" };
			static const char* uavBuffNames[] = { "rw_denoiser_tile_list" };
			static constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 6, 2, 0, 1, 1, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNamesReflections, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavTexNames, SLOTS + 1, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				uavBuffNames, SLOTS, COUNTS, nullptr, // UAV buff
				reflectionsSamplerNames, SLOTS, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "DenoiserReflectionsPrefilterCS" + GetGeneralPermutation(fp16, wave64));
			break;
		}
		case FFX_DENOISER_PASS_RESOLVE_TEMPORAL_REFLECTIONS:
		{
			static const char* srvNames[] = { "r_extracted_roughness", "r_radiance", "r_variance", "r_sample_count", "r_average_radiance", "r_reprojected_radiance" };
			static const char* uavTexNames[] = { "rw_radiance", "rw_variance" };
			static const char* uavBuffNames[] = { "rw_denoiser_tile_list" };
			static constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 6, 2, 0, 1, 1, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNamesReflections, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavTexNames, SLOTS + 1, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				uavBuffNames, SLOTS, COUNTS, nullptr, // UAV buff
				reflectionsSamplerNames, SLOTS, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "DenoiserReflectionsResolveCS" + GetGeneralPermutation(fp16, wave64));
			break;
		}
		default:
		{
			ZE_FAIL("Invalid pass for Denoiser!");
			return FFX_ERROR_INVALID_ENUM;
		}
		}
		return FFX_OK;
	}

	FfxErrorCode GetShaderInfoDOF(Device* dev, FfxPass pass, U32 permutationOptions, FfxShaderBlob& shaderBlob, Resource::Shader* shader) noexcept
	{
		static const char* cbvNames[] = { "cbDOF" };
		static const char* uavBuffNames[] = { "rw_internal_globals" };
		static const char* samplerNames[] = { "LinearSampler", "PointSampler" };

		const bool depthReverse = permutationOptions & DOF_SHADER_PERMUTATION_REVERSE_DEPTH;
		const bool combinePlace = permutationOptions & DOF_SHADER_PERMUTATION_COMBINE_IN_PLACE;
		const bool ringsMerge = permutationOptions & DOF_SHADER_PERMUTATION_MERGE_RINGS;
		const bool fp16 = permutationOptions & DOF_SHADER_PERMUTATION_USE_FP16;
		const bool wave64 = permutationOptions & DOF_SHADER_PERMUTATION_FORCE_WAVE64;

		auto getPermutation = [](bool combinePlace, bool ringsMerge, bool fp16, bool wave64, bool hwExt) -> std::string
			{
				std::string suffix = "";
				if (combinePlace || ringsMerge || fp16 || wave64 || hwExt)
				{
					suffix = '_';
					if (combinePlace)
						suffix += 'C';
					if (ringsMerge)
						suffix += 'M';
					if (fp16)
						suffix += 'H';
					if (wave64)
						suffix += 'W';
					if (hwExt && Settings::GetGfxApi() == GfxApiType::DX11)
					{
						switch (Settings::GfxConfig.GetDeviceCaps().Vendor)
						{
						case VendorGPU::AMD:
							suffix += 'A';
							break;
						case VendorGPU::Nvidia:
							suffix += 'V';
							break;
						default:
							break;
						}
					}
				}
				return suffix;
			};
		switch (pass)
		{
		case FFX_DOF_PASS_DOWNSAMPLE_DEPTH:
		{
			static const char* srvNames[] = { "r_input_depth" };
			static const char* uavTexNames[] = { "rw_internal_radius" };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 1, 1, 0, 1, 0, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNames, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavTexNames, SLOTS + 1, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				uavBuffNames, SLOTS, COUNTS, nullptr, // UAV buff
				samplerNames, SLOTS, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, depthReverse ? "DOFDownsampleDepthCS_R" : "DOFDownsampleDepthCS");
			break;
		}
		case FFX_DOF_PASS_DOWNSAMPLE_COLOR:
		{
			static const char* srvNames[] = { "r_input_depth", "r_input_color" };
			static const char* uavNames[] = { "rw_internal_bilat_color" };
			static const U32 uavCounts[] = { 4 };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 2, 1, 0, 0, 0, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNames, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, uavCounts, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				nullptr, nullptr, nullptr, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "DOFDownsampleColorCS" + GetGeneralPermutation(false, wave64));
			break;
		}
		case FFX_DOF_PASS_DILATE:
		{
			static const char* uavTexNames[] = { "rw_internal_radius", "rw_internal_dilated_radius" };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 0, 2, 0, 1, 0, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNames, SLOTS, COUNTS, nullptr, // CBV
				nullptr, nullptr, nullptr, nullptr, // SRV tex
				uavTexNames, SLOTS + 1, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				uavBuffNames, SLOTS, COUNTS, nullptr, // UAV buff
				nullptr, nullptr, nullptr, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "DOFDilateCS" + GetGeneralPermutation(false, wave64));
			break;
		}
		case FFX_DOF_PASS_BLUR:
		{
			static const char* srvNames[] = { "r_internal_dilated_radius", "r_internal_bilat_color" };
			static const char* uavTexNames[] = { "rw_internal_near", "rw_internal_far" };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 2, 2, 0, 1, 0, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNames, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavTexNames, SLOTS + 1, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				uavBuffNames, SLOTS, COUNTS, nullptr, // UAV buff
				samplerNames, SLOTS, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "DOFBlurCS" + getPermutation(false, ringsMerge, fp16, wave64, true));
			break;
		}
		case FFX_DOF_PASS_COMPOSITE:
		{
			static const char* srvNames[] = { "r_internal_dilated_radius", "r_input_depth", "r_input_color", };
			static const char* uavNames[] = { "rw_output_color", "rw_internal_near", "rw_internal_far" };
			const FfxShaderBlob blob =
			{
				nullptr, 0, // Blob, data
				1, 2U + !combinePlace, 3, 0, 0, 0, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNames, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				nullptr, nullptr, nullptr, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &blob, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "DOFCompositeCS" + getPermutation(combinePlace, false, fp16, false, true));
			break;
		}
		default:
		{
			ZE_FAIL("Invalid pass for DOF!");
			return FFX_ERROR_INVALID_ENUM;
		}
		}
		return FFX_OK;
	}

	FfxErrorCode GetShaderInfoFSR1(Device* dev, FfxPass pass, U32 permutationOptions, FfxShaderBlob& shaderBlob, Resource::Shader* shader) noexcept
	{
		static const char* cbvNames[] = { "cbFSR1" };
		static const char* samplerNames[] = { "s_LinearClamp" };

		const bool passAlpha = permutationOptions & FSR1_SHADER_PERMUTATION_RCAS_PASSTHROUGH_ALPHA;
		const bool srgbConversion = permutationOptions & FSR1_SHADER_PERMUTATION_SRGB_CONVERSIONS;
		const bool fp16 = permutationOptions & FSR1_SHADER_PERMUTATION_ALLOW_FP16;
		const bool wave64 = permutationOptions & FSR1_SHADER_PERMUTATION_FORCE_WAVE64;

		auto getPermutation = [](bool passAlpha, bool sharpen, bool srgbConversion, bool fp16, bool wave64) -> std::string
			{
				std::string suffix = "";
				if (passAlpha || sharpen || srgbConversion || fp16 || wave64)
				{
					suffix = '_';
					if (passAlpha)
						suffix += 'A';
					if (sharpen)
						suffix += 'S';
					if (srgbConversion)
						suffix += 'R';
					if (fp16)
						suffix += 'H';
					if (wave64)
						suffix += 'W';
				}
				return suffix;
			};

		bool sharpen = false;
		switch (pass)
		{
		case FFX_FSR1_PASS_EASU_RCAS:
			sharpen = true;
			[[fallthrough]];
		case FFX_FSR1_PASS_EASU:
		{
			static const char* srvNames[] = { "r_input_color" };
			static const char* uavNames[] = { "rw_upscaled_output" };
			static const char* uavNamesSharpen[] = { "rw_internal_upscaled_color" };
			const FfxShaderBlob blob =
			{
				nullptr, 0, // Blob, data
				1, 1, 1, 0, 0, 1, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNames, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				sharpen ? uavNamesSharpen : uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				samplerNames, SLOTS, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &blob, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "FSR1EasuCS" + getPermutation(passAlpha, sharpen, srgbConversion, fp16, wave64));
			break;
		}
		case FFX_FSR1_PASS_RCAS:
		{
			static const char* srvNames[] = { "r_internal_upscaled_color" };
			static const char* uavNames[] = { "rw_upscaled_output" };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 1, 1, 0, 0, 0, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNames, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				nullptr, nullptr, nullptr, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "FSR1RCasCS" + getPermutation(passAlpha, false, false, fp16, wave64));
			break;
		}
		default:
		{
			ZE_FAIL("Invalid pass for FSR1!");
			return FFX_ERROR_INVALID_ENUM;
		}
		}
		return FFX_OK;
	}

	FfxErrorCode GetShaderInfoFSR2(Device* dev, FfxPass pass, U32 permutationOptions, FfxShaderBlob& shaderBlob, Resource::Shader* shader) noexcept
	{
		static const char* samplerNames[] = { "s_LinearClamp" };
		static const char* cbvNamesReactive[] = { "cbFSR2", "cbGenerateReactive" };

		const bool depthInverted = permutationOptions & FSR2_SHADER_PERMUTATION_DEPTH_INVERTED;
		const bool lut = permutationOptions & FSR2_SHADER_PERMUTATION_USE_LANCZOS_TYPE;
		const bool lowResMotionVectors = permutationOptions & FSR2_SHADER_PERMUTATION_LOW_RES_MOTION_VECTORS;
		const bool jitteredMotionVectors = permutationOptions & FSR2_SHADER_PERMUTATION_JITTER_MOTION_VECTORS;
		const bool hdr = permutationOptions & FSR2_SHADER_PERMUTATION_HDR_COLOR_INPUT;
		const bool fp16 = permutationOptions & FSR2_SHADER_PERMUTATION_ALLOW_FP16;
		const bool wave64 = permutationOptions & FSR2_SHADER_PERMUTATION_FORCE_WAVE64;

		auto getPermutation = [](bool depthInverted, bool sharpen, bool lut, bool lowResMotionVectors,
			bool jitteredMotionVectors, bool hdr, bool fp16, bool wave64) -> std::string
			{
				std::string suffix = "";
				if (depthInverted || sharpen || lut || lowResMotionVectors || jitteredMotionVectors || hdr || fp16 || wave64)
				{
					suffix = '_';
					if (depthInverted)
						suffix += 'I';
					if (sharpen)
						suffix += 'S';
					if (lut)
						suffix += 'L';
					if (lowResMotionVectors)
						suffix += 'R';
					if (jitteredMotionVectors)
						suffix += 'J';
					if (hdr)
						suffix += 'D';
					if (fp16)
						suffix += 'H';
					if (wave64)
						suffix += 'W';
				}
				return suffix;
			};

		bool sharpen = false;
		switch (pass)
		{
		case FFX_FSR2_PASS_DEPTH_CLIP:
		{
			static const char* srvNames[] = { "r_input_color_jittered", "r_input_motion_vectors", "r_input_exposure", "r_reactive_mask", "r_transparency_and_composition_mask", "r_reconstructed_previous_nearest_depth", "r_dilated_motion_vectors", "r_previous_dilated_motion_vectors", "r_dilatedDepth", "r_input_depth" };
			static const char* uavNames[] = { "rw_prepared_input_color", "rw_dilated_reactive_masks" };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 10, 2, 0, 0, 1, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNamesReactive, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				samplerNames, SLOTS, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "FSR2DepthClipCS" + getPermutation(depthInverted, false, false, lowResMotionVectors, jitteredMotionVectors, false, fp16, wave64));
			break;
		}
		case FFX_FSR2_PASS_RECONSTRUCT_PREVIOUS_DEPTH:
		{
			static const char* srvNames[] = { "r_input_color_jittered", "r_input_motion_vectors", "r_input_depth", "r_input_exposure" };
			static const char* uavNames[] = { "rw_reconstructed_previous_nearest_depth", "rw_dilated_motion_vectors", "rw_dilatedDepth", "rw_lock_input_luma" };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 4, 4, 0, 0, 0, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNamesReactive, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				nullptr, nullptr, nullptr, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "FSR2ReconstructPrevDepthCS" + getPermutation(depthInverted, false, false, lowResMotionVectors, jitteredMotionVectors, hdr, fp16, wave64));
			break;
		}
		case FFX_FSR2_PASS_LOCK:
		{
			static const char* srvNames[] = { "r_lock_input_luma" };
			static const char* uavNames[] = { "rw_reconstructed_previous_nearest_depth", "rw_new_locks" };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 1, 2, 0, 0, 0, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNamesReactive, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				nullptr, nullptr, nullptr, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "FSR2LockCS" + getPermutation(depthInverted, false, false, false, false, false, fp16, wave64));
			break;
		}
		case FFX_FSR2_PASS_ACCUMULATE_SHARPEN:
			sharpen = true;
			[[fallthrough]];
		case FFX_FSR2_PASS_ACCUMULATE:
		{
			static const char* srvNames[] = { "r_input_exposure", "r_input_motion_vectors", "r_internal_upscaled_color", "r_lock_status", "r_prepared_input_color", "r_luma_history", "r_imgMips", "r_dilated_reactive_masks" };
			static const char* srvNamesLut[] = { "r_input_exposure", "r_input_motion_vectors", "r_internal_upscaled_color", "r_lock_status", "r_prepared_input_color", "r_luma_history", "r_imgMips", "r_dilated_reactive_masks", "r_lanczos_lut" };
			static const char* srvNamesLowRes[] = { "r_input_exposure", "r_dilated_motion_vectors", "r_internal_upscaled_color", "r_lock_status", "r_prepared_input_color", "r_luma_history", "r_imgMips", "r_dilated_reactive_masks" };
			static const char* srvNamesLowResLut[] = { "r_input_exposure", "r_dilated_motion_vectors", "r_internal_upscaled_color", "r_lock_status", "r_prepared_input_color", "r_luma_history", "r_imgMips", "r_dilated_reactive_masks", "r_lanczos_lut" };
			static const char* uavNames[] = { "rw_internal_upscaled_color", "rw_lock_status", "rw_new_locks", "rw_luma_history", "rw_upscaled_output" };
			const FfxShaderBlob blob =
			{
				nullptr, 0, // Blob, data
				1, 8 + static_cast<U32>(lut), 4 + static_cast<U32>(!sharpen), 0, 0, 1, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNamesReactive, SLOTS, COUNTS, nullptr, // CBV
				lut ? (lowResMotionVectors ? srvNamesLowResLut : srvNamesLut) : (lowResMotionVectors ? srvNamesLowRes : srvNames), SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				samplerNames, SLOTS, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &blob, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "FSR2AccumulateCS" + getPermutation(false, sharpen, lut, lowResMotionVectors, jitteredMotionVectors, hdr, fp16, wave64));
			break;
		}
		case FFX_FSR2_PASS_RCAS:
		{
			static const char* cbvNames[] = { "cbFSR2", "cbRCAS" };
			static const char* srvNames[] = { "r_input_exposure", "r_rcas_input" };
			static const char* uavNames[] = { "rw_upscaled_output" };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				2, 2, 1, 0, 0, 0, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNames, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				nullptr, nullptr, nullptr, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "FSR2RCasCS" + GetGeneralPermutation(_ZE_PLATFORM_XBOX_SCARLET ? fp16 : false, wave64));
			break;
		}
		case FFX_FSR2_PASS_COMPUTE_LUMINANCE_PYRAMID:
		{
			static const char* cbvNames[] = { "cbFSR2", "cbSPD" };
			static const char* srvNames[] = { "r_input_color_jittered" };
			static const char* uavNames[] = { "rw_img_mip_shading_change", "rw_img_mip_5", "rw_auto_exposure", "rw_spd_global_atomic" };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				2, 1, 4, 0, 0, 1, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNames, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				samplerNames, SLOTS, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "FSR2LuminancePyramidCS" + GetGeneralPermutation(false, wave64));
			break;
		}
		case FFX_FSR2_PASS_GENERATE_REACTIVE:
		{
			static const char* srvNames[] = { "r_input_color_jittered", "r_input_opaque_only" };
			static const char* uavNames[] = { "rw_output_autoreactive" };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				2, 2, 1, 0, 0, 0, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNamesReactive, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				nullptr, nullptr, nullptr, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "FSR2GenerateReactiveCS" + GetGeneralPermutation(fp16, wave64));
			break;
		}
		case FFX_FSR2_PASS_TCR_AUTOGENERATE:
		{
			static const char* srvNames[] = { "r_input_color_jittered", "r_input_opaque_only", "r_input_motion_vectors", "r_reactive_mask", "r_transparency_and_composition_mask", "r_input_prev_color_pre_alpha", "r_input_prev_color_post_alpha" };
			static const char* uavNames[] = { "rw_output_autoreactive", "rw_output_autocomposition", "rw_output_prev_color_pre_alpha", "rw_output_prev_color_post_alpha" };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				2, 7, 4, 0, 0, 0, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNamesReactive, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				nullptr, nullptr, nullptr, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "FSR2GenerateTCRCS" + getPermutation(false, false, false, false, jitteredMotionVectors, false, fp16, wave64));
			break;
		}
		default:
		{
			ZE_FAIL("Invalid pass for FSR2!");
			return FFX_ERROR_INVALID_ENUM;
		}
		}
		return FFX_OK;
	}

	FfxErrorCode GetShaderInfoFSR3(Device* dev, FfxPass pass, U32 permutationOptions, FfxShaderBlob& shaderBlob, Resource::Shader* shader) noexcept
	{
		static const char* cbvNamesSpd[] = { "cbFSR3Upscaler", "cbSPD" };
		static const char* samplerNames[] = { "s_LinearClamp" };

		const bool depthInverted = permutationOptions & FSR3UPSCALER_SHADER_PERMUTATION_DEPTH_INVERTED;
		const bool lut = permutationOptions & FSR3UPSCALER_SHADER_PERMUTATION_USE_LANCZOS_TYPE;
		const bool lowResMotionVectors = permutationOptions & FSR3UPSCALER_SHADER_PERMUTATION_LOW_RES_MOTION_VECTORS;
		const bool jitteredMotionVectors = permutationOptions & FSR3UPSCALER_SHADER_PERMUTATION_JITTER_MOTION_VECTORS;
		const bool hdr = permutationOptions & FSR3UPSCALER_SHADER_PERMUTATION_HDR_COLOR_INPUT;
		const bool fp16 = permutationOptions & FSR3UPSCALER_SHADER_PERMUTATION_ALLOW_FP16;
		const bool wave64 = permutationOptions & FSR3UPSCALER_SHADER_PERMUTATION_FORCE_WAVE64;

		auto getPermutation = [](bool depthInverted, bool sharpen, bool lut, bool lowResMotionVectors,
			bool jitteredMotionVectors, bool hdr, bool fp16, bool wave64) -> std::string
			{
				std::string suffix = "";
				if (depthInverted || sharpen || lut || lowResMotionVectors || jitteredMotionVectors || hdr || fp16 || wave64)
				{
					suffix = '_';
					if (depthInverted)
						suffix += 'I';
					if (sharpen)
						suffix += 'S';
					if (lut)
						suffix += 'L';
					if (lowResMotionVectors)
						suffix += 'R';
					if (jitteredMotionVectors)
						suffix += 'J';
					if (hdr)
						suffix += 'D';
					if (fp16)
						suffix += 'H';
					if (wave64)
						suffix += 'W';
				}
				return suffix;
			};

		bool sharpen = false;
		switch (pass)
		{
		case FFX_FSR3UPSCALER_PASS_PREPARE_INPUTS:
		{
			static const char* srvNames[] = { "r_input_depth", "r_input_color_jittered", "r_input_motion_vectors" };
			static const char* uavNames[] = { "rw_farthest_depth", "rw_current_luma", "rw_reconstructed_previous_nearest_depth", "rw_dilated_depth", "rw_dilated_motion_vectors" };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 3, 5, 0, 0, 0, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNamesSpd, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				nullptr, nullptr, nullptr, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "FSR3PrepareInputsCS" + getPermutation(depthInverted, false, false, lowResMotionVectors, jitteredMotionVectors, false, false, wave64));
			break;
		}
		case FFX_FSR3UPSCALER_PASS_LUMA_PYRAMID:
		{
			static const char* srvNames[] = { "r_farthest_depth", "r_current_luma" };
			static const char* uavNames[] = { "rw_farthest_depth_mip1", "rw_frame_info", "rw_spd_mip0", "rw_spd_mip1", "rw_spd_mip2", "rw_spd_mip3", "rw_spd_mip4", "rw_spd_mip5", "rw_spd_global_atomic" };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				2, 2, 9, 0, 0, 0, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNamesSpd, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				nullptr, nullptr, nullptr, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "FSR3LumaPyramidCS" + GetGeneralPermutation(false, wave64));
			break;
		}
		case FFX_FSR3UPSCALER_PASS_SHADING_CHANGE_PYRAMID:
		{
			static const char* srvNames[] = { "r_current_luma", "r_previous_luma", "r_dilated_motion_vectors", "r_input_exposure" };
			static const char* uavNames[] = { "rw_spd_mip0", "rw_spd_mip1", "rw_spd_mip2", "rw_spd_mip3", "rw_spd_mip4", "rw_spd_mip5", "rw_spd_global_atomic" };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				2, 4, 7, 0, 0, 0, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNamesSpd, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				nullptr, nullptr, nullptr, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "FSR3ShadingChangePyramidCS" + GetGeneralPermutation(false, wave64));
			break;
		}
		case FFX_FSR3UPSCALER_PASS_SHADING_CHANGE:
		{
			static const char* srvNames[] = { "r_spd_mips" };
			static const char* uavNames[] = { "rw_shading_change" };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 1, 1, 0, 0, 1, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNamesSpd, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				samplerNames, SLOTS, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "FSR3ShadingChangeCS" + GetGeneralPermutation(false, wave64));
			break;
		}
		case FFX_FSR3UPSCALER_PASS_PREPARE_REACTIVITY:
		{
			static const char* srvNames[] = { "r_reactive_mask", "r_transparency_and_composition_mask", "r_accumulation", "r_shading_change", "r_current_luma", "r_reconstructed_previous_nearest_depth", "r_dilated_motion_vectors", "r_dilated_depth", "r_input_exposure" };
			static const char* uavNames[] = { "rw_accumulation", "rw_new_locks", "rw_dilated_reactive_masks" };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 9, 3, 0, 0, 1, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNamesSpd, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				samplerNames, SLOTS, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "FSR3PrepareReactivityCS" + GetGeneralPermutation(fp16, wave64));
			break;
		}
		case FFX_FSR3UPSCALER_PASS_LUMA_INSTABILITY:
		{
			static const char* srvNames[] = { "r_luma_history", "r_current_luma", "r_dilated_motion_vectors", "r_input_exposure", "r_dilated_reactive_masks", "r_farthest_depth_mip1" };
			static const char* uavNames[] = { "rw_luma_history", "rw_luma_instability" };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 6, 2, 0, 0, 1, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNamesSpd, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				samplerNames, SLOTS, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "FSR3LumaInstabilityCS" + GetGeneralPermutation(false, wave64));
			break;
		}
		case FFX_FSR3UPSCALER_PASS_ACCUMULATE_SHARPEN:
			sharpen = true;
			[[fallthrough]];
		case FFX_FSR3UPSCALER_PASS_ACCUMULATE:
		{
			static const char* srvNames[] = { "r_input_color_jittered", "r_input_motion_vectors", "r_internal_upscaled_color", "r_farthest_depth_mip1", "r_luma_instability", "r_input_exposure", "r_dilated_reactive_masks" };
			static const char* srvNamesLut[] = { "r_input_color_jittered", "r_input_motion_vectors", "r_internal_upscaled_color", "r_farthest_depth_mip1", "r_luma_instability", "r_input_exposure", "r_lanczos_lut", "r_dilated_reactive_masks" };
			static const char* srvNamesLowRes[] = { "r_input_color_jittered", "r_internal_upscaled_color", "r_farthest_depth_mip1", "r_luma_instability", "r_dilated_motion_vectors", "r_input_exposure", "r_dilated_reactive_masks" };
			static const char* srvNamesLowResLut[] = { "r_input_color_jittered", "r_internal_upscaled_color", "r_farthest_depth_mip1", "r_luma_instability", "r_dilated_motion_vectors", "r_input_exposure", "r_lanczos_lut", "r_dilated_reactive_masks" };
			static const char* uavNames[] = { "rw_internal_upscaled_color", "rw_upscaled_output", "rw_new_locks" };
			static const char* uavNamesSharpen[] = { "rw_internal_upscaled_color", "rw_new_locks" };
			const FfxShaderBlob blob =
			{
				nullptr, 0, // Blob, data
				1, lut ? 8U : 7U, 3U - static_cast<U32>(sharpen), 0, 0, 1, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNamesSpd, SLOTS, COUNTS, nullptr, // CBV
				lowResMotionVectors ? (lut ? srvNamesLowResLut : srvNamesLowRes) : (lut ? srvNamesLut : srvNames), SLOTS, COUNTS, nullptr, // SRV tex
				sharpen ? uavNamesSharpen : uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				samplerNames, SLOTS, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &blob, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "FSR3AccumulateCS" + getPermutation(false, sharpen, lut, lowResMotionVectors, jitteredMotionVectors, hdr, fp16, wave64));
			break;
		}
		case FFX_FSR3UPSCALER_PASS_RCAS:
		{
			static const char* cbvNames[] = { "cbRCAS" };
			static const char* srvNames[] = { "r_rcas_input", "r_input_exposure" };
			static const char* uavNames[] = { "rw_upscaled_output" };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 2, 1, 0, 0, 0, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNames, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				nullptr, nullptr, nullptr, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "FSR3RCasCS" + GetGeneralPermutation(_ZE_PLATFORM_XBOX_SCARLET ? fp16 : false, wave64));
			break;
		}
		case FFX_FSR3UPSCALER_PASS_DEBUG_VIEW:
		{
			static const char* srvNames[] = { "r_internal_upscaled_color", "r_dilated_motion_vectors", "r_dilated_depth", "r_dilated_reactive_masks" };
			static const char* uavNames[] = { "rw_upscaled_output" };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 4, 1, 0, 0, 1, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNamesSpd, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				samplerNames, SLOTS, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "FSR3DebugViewCS" + GetGeneralPermutation(false, wave64));
			break;
		}
		case FFX_FSR3UPSCALER_PASS_GENERATE_REACTIVE:
		{
			static const char* cbvNames[] = { "cbFSR3Upscaler", "cbGenerateReactive" };
			static const char* srvNames[] = { "r_input_color_jittered", "r_input_opaque_only" };
			static const char* uavNames[] = { "rw_output_autoreactive" };
			static constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				2, 2, 1, 0, 0, 0, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNames, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				nullptr, nullptr, nullptr, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "FSR3GenerateReactiveCS" + GetGeneralPermutation(fp16, wave64));
			break;
		}
		case FFX_FSR3UPSCALER_PASS_TCR_AUTOGENERATE:
		default:
		{
			ZE_FAIL("Invalid pass for FSR3!");
			return FFX_ERROR_INVALID_ENUM;
		}
		}
		return FFX_OK;
	}

	FfxErrorCode GetShaderInfoLens(Device* dev, FfxPass pass, U32 permutationOptions, FfxShaderBlob& shaderBlob, Resource::Shader* shader) noexcept
	{
		static const char* samplerNames[] = { "s_LinearClamp" };
		static const char* cbvNames[] = { "cbLens" };

		const bool fp16 = permutationOptions & LENS_SHADER_PERMUTATION_ALLOW_FP16;
		const bool wave64 = permutationOptions & LENS_SHADER_PERMUTATION_FORCE_WAVE64;

		switch (pass)
		{
		case FFX_LENS_PASS_MAIN_PASS:
		{
			static const char* srvNames[] = { "r_input_texture" };
			static const char* uavNames[] = { "rw_output_texture" };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 1, 1, 0, 0, 0, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNames, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				samplerNames, SLOTS, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "LensEffectCS" + GetGeneralPermutation(fp16, wave64));
			break;
		}
		default:
		{
			ZE_FAIL("Invalid pass for Lens!");

			return FFX_ERROR_INVALID_ENUM;
		}
		}
		return FFX_OK;
	}

	FfxErrorCode GetShaderInfoLPM(Device* dev, FfxPass pass, U32 permutationOptions, FfxShaderBlob& shaderBlob, Resource::Shader* shader) noexcept
	{
		static const char* cbvNames[] = { "cbLPM" };

		const bool fp16 = permutationOptions & LPM_SHADER_PERMUTATION_ALLOW_FP16;
		const bool wave64 = permutationOptions & LPM_SHADER_PERMUTATION_FORCE_WAVE64;

		switch (pass)
		{
		case FFX_LPM_PASS_FILTER:
		{
			static const char* srvNames[] = { "r_input_color" };
			static const char* uavNames[] = { "rw_output_color" };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 1, 1, 0, 0, 0, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNames, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				nullptr, nullptr, nullptr, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "LPMFilterCS" + GetGeneralPermutation(fp16, wave64));
			break;
		}
		default:
		{
			ZE_FAIL("Invalid pass for LPM!");
			return FFX_ERROR_INVALID_ENUM;
		}
		}
		return FFX_OK;
	}

	FfxErrorCode GetShaderInfoSSSR(Device* dev, FfxPass pass, U32 permutationOptions, FfxShaderBlob& shaderBlob, Resource::Shader* shader) noexcept
	{
		static const char* cbvNames[] = { "cbSSSR" };
		static const char* samplerNames[] = { "s_EnvironmentMapSampler" };

		const bool fp16 = permutationOptions & SSSR_SHADER_PERMUTATION_ALLOW_FP16;
		const bool wave64 = permutationOptions & SSSR_SHADER_PERMUTATION_FORCE_WAVE64;
		const bool inverted = permutationOptions & SSSR_SHADER_PERMUTATION_DEPTH_INVERTED;

		auto getPermutation = [](bool depthInverted, bool fp16, bool wave64) -> std::string
			{
				std::string suffix = "";
				if (depthInverted || fp16 || wave64)
				{
					suffix = '_';
					if (depthInverted)
						suffix += 'I';
					if (fp16)
						suffix += 'H';
					if (wave64)
						suffix += 'W';
				}
				return suffix;
			};

		switch (pass)
		{
		case FFX_SSSR_PASS_DEPTH_DOWNSAMPLE:
		{
			static const char* srvNames[] = { "r_input_depth" };
			static const char* uavTexNames[] = { "rw_depth_hierarchy" };
			static const char* uavBuffNames[] = { "rw_spd_global_atomic" };
			static const U32 uavCounts[] = { 7 };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				0, 1, 1, 0, 1, 0, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				nullptr, nullptr, nullptr, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavTexNames, SLOTS + 1, uavCounts, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				uavBuffNames, SLOTS, COUNTS, nullptr, // UAV buff
				nullptr, nullptr, nullptr, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "SSSRDepthDownsampleCS" + getPermutation(inverted, fp16, false));
			break;
		}
		case FFX_SSSR_PASS_CLASSIFY_TILES:
		{
			static const char* srvNames[] = { "r_depth_hierarchy", "r_variance", "r_input_normal", "r_input_environment_map", "r_input_material_parameters" };
			static const char* uavTexNames[] = { "rw_radiance", "rw_extracted_roughness" };
			static const char* uavBuffNames[] = { "rw_ray_counter", "rw_ray_list", "rw_denoiser_tile_list" };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 5, 2, 0, 3, 1, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNames, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavTexNames, SLOTS + 3, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				uavBuffNames, SLOTS, COUNTS, nullptr, // UAV buff
				samplerNames, SLOTS, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "SSSRClassifyTilesCS" + GetGeneralPermutation(fp16, wave64));
			break;
		}
		case FFX_SSSR_PASS_PREPARE_BLUE_NOISE_TEXTURE:
		{
			static const char* srvNames[] = { "r_sobol_buffer", "r_scrambling_tile_buffer" };
			static const char* uavNames[] = { "rw_blue_noise_texture" };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 2, 1, 0, 0, 0, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNames, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavNames, SLOTS, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				nullptr, nullptr, nullptr, nullptr, // UAV buff
				nullptr, nullptr, nullptr, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "SSSRPrepareNoiseCS" + GetGeneralPermutation(false, wave64));
			break;
		}
		case FFX_SSSR_PASS_PREPARE_INDIRECT_ARGS:
		{
			static const char* uavNames[] = { "rw_ray_counter", "rw_intersection_pass_indirect_args" };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				0, 0, 0, 0, 2, 0, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				nullptr, nullptr, nullptr, nullptr, // CBV
				nullptr, nullptr, nullptr, nullptr, // SRV tex
				nullptr, nullptr, nullptr, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				uavNames, SLOTS, COUNTS, nullptr, // UAV buff
				nullptr, nullptr, nullptr, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "SSSRPrepareIndirectCS" + GetGeneralPermutation(false, wave64));
			break;
		}
		case FFX_SSSR_PASS_INTERSECTION:
		{
			static const char* srvNames[] = { "r_blue_noise_texture", "r_depth_hierarchy", "r_input_normal", "r_extracted_roughness", "r_input_color", "r_input_environment_map" };
			static const char* uavTexNames[] = { "rw_radiance" };
			static const char* uavBuffNames[] = { "rw_ray_counter", "rw_ray_list" };
			constexpr FfxShaderBlob BLOB =
			{
				nullptr, 0, // Blob, data
				1, 6, 1, 0, 2, 1, 0, // CBV, SRV tex, UAV tex, SRV buff, UAV buff, samplers, RT
				cbvNames, SLOTS, COUNTS, nullptr, // CBV
				srvNames, SLOTS, COUNTS, nullptr, // SRV tex
				uavTexNames, SLOTS + 2, COUNTS, nullptr, // UAV tex
				nullptr, nullptr, nullptr, nullptr, // SRV buff
				uavBuffNames, SLOTS, COUNTS, nullptr, // UAV buff
				samplerNames, SLOTS, COUNTS, nullptr, // Samplers
				nullptr, nullptr, nullptr, nullptr, // RT acc
			};
			std::memcpy(&shaderBlob, &BLOB, sizeof(FfxShaderBlob));

			if (shader)
				return InitShader(*shader, dev, "SSSRIntersectCS" + getPermutation(inverted, false, wave64));
			break;
		}
		default:
		{
			ZE_FAIL("Invalid pass for SSSR!");
			return FFX_ERROR_INVALID_ENUM;
		}
		}
		return FFX_OK;
	}

	FfxErrorCode InitShader(Resource::Shader& shader, Device* dev, const std::string& name) noexcept
	{
		ZE_ASSERT(dev, "Empty device!");
		auto exp = Resource::Shader::Create(*dev, name);
		if (!exp)
		{
			ZE_CODE_ERROR(exp.error(), "Failed retrieving FFX shader " + name);
			return FFX_ERROR_BACKEND_API_ERROR;
		}
		shader = std::move(exp.value());
		return FFX_OK;
	}

	std::string GetGeneralPermutation(bool fp16, bool wave64) noexcept
	{
		if (fp16)
		{
			if (wave64)
				return "_HW";
			return "_H";
		}
		else if (wave64)
			return "_W";
		return "";
	}
}