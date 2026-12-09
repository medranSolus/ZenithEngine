include_guard(DIRECTORY)

############# CS PERMUTATIONS ##############

# CACAO
add_shader_permutation("CACAOApplyCS" "ZE_CACAO_APPLY_METHOD=FFX_CACAO_NonSmartApply:NS|ZE_CACAO_APPLY_METHOD=FFX_CACAO_NonSmartHalfApply:NSF")
add_shader_permutation("CACAOApplyCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("CACAOBlurCS"
"ZE_CACAO_BLUR_METHOD=FFX_CACAO_EdgeSensitiveBlur2:2\
|ZE_CACAO_BLUR_METHOD=FFX_CACAO_EdgeSensitiveBlur3:3\
|ZE_CACAO_BLUR_METHOD=FFX_CACAO_EdgeSensitiveBlur4:4\
|ZE_CACAO_BLUR_METHOD=FFX_CACAO_EdgeSensitiveBlur5:5\
|ZE_CACAO_BLUR_METHOD=FFX_CACAO_EdgeSensitiveBlur6:6\
|ZE_CACAO_BLUR_METHOD=FFX_CACAO_EdgeSensitiveBlur7:7\
|ZE_CACAO_BLUR_METHOD=FFX_CACAO_EdgeSensitiveBlur8:8")
add_shader_permutation("CACAOBlurCS" "_ZE_HALF_PRECISION:H")
add_shader_permutation("CACAOBlurCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("CACAOGenerateCS"
"ZE_CACAO_GENERATE_METHOD=FFX_CACAO_GenerateQ1:Q1\
|ZE_CACAO_GENERATE_METHOD=FFX_CACAO_GenerateQ2,_ZE_CACAO_NORMAL_DIMMENSIONS:Q2\
|ZE_CACAO_GENERATE_METHOD=FFX_CACAO_GenerateQ3,_ZE_CACAO_NORMAL_DIMMENSIONS,_ZE_CACAO_ADDITIONAL_INPUT:Q3\
|ZE_CACAO_GENERATE_METHOD=FFX_CACAO_GenerateQ3Base,_ZE_CACAO_NORMAL_DIMMENSIONS:Q3B")
add_shader_permutation("CACAOGenerateCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("CACAOImportanceMapGenerateCS" "_ZE_PREFER_WAVE64:W")
add_shader_permutation("CACAOImportanceMapProcessACS" "_ZE_PREFER_WAVE64:W")
add_shader_permutation("CACAOImportanceMapProcessBCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("CACAOPrepareDepthCS" "_ZE_CACAO_PREPARE_DEPTH_HALF:F")
add_shader_permutation("CACAOPrepareDepthCS" "_ZE_CACAO_PREPARE_DOWNSAMPLED:D")
add_shader_permutation("CACAOPrepareDepthCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("CACAOPrepareDepthMipsCS" "_ZE_CACAO_PREPARE_DOWNSAMPLED:D")
add_shader_permutation("CACAOPrepareDepthMipsCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("CACAOPrepareNormalsCS" "_ZE_CACAO_PREPARE_NORMALS_INPUT:I")
add_shader_permutation("CACAOPrepareNormalsCS" "_ZE_CACAO_PREPARE_DOWNSAMPLED:D")
add_shader_permutation("CACAOPrepareNormalsCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("CACAOUpscaleCS" "FFX_CACAO_OPTION_APPLY_SMART=1:S")
add_shader_permutation("CACAOUpscaleCS" "_ZE_HALF_PRECISION:H")
add_shader_permutation("CACAOUpscaleCS" "_ZE_PREFER_WAVE64:W")

# Denoiser
add_shader_permutation("DenoiserReflectionsPrefilterCS" "_ZE_HALF_PRECISION:H")
add_shader_permutation("DenoiserReflectionsPrefilterCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("DenoiserReflectionsReprojectCS" "_ZE_HALF_PRECISION:H")
add_shader_permutation("DenoiserReflectionsReprojectCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("DenoiserReflectionsResolveCS" "_ZE_HALF_PRECISION:H")
add_shader_permutation("DenoiserReflectionsResolveCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("DenoiserShadowsClassificationCS" "_ZE_HALF_PRECISION:H")
add_shader_permutation("DenoiserShadowsClassificationCS" "_ZE_PREFER_WAVE64:W")
add_shader_permutation_rhi("DenoiserShadowsClassificationCS" "_ZE_GPU_AMD:A|_ZE_GPU_NV:V" "DX11")

add_shader_permutation("DenoiserShadowsFilterCS" "ZE_DENOISER_SHADOWS_FILTER_METHOD=DenoiserShadowsFilterPass1:1|ZE_DENOISER_SHADOWS_FILTER_METHOD=DenoiserShadowsFilterPass2:2")
add_shader_permutation("DenoiserShadowsFilterCS" "_ZE_HALF_PRECISION:H")
add_shader_permutation("DenoiserShadowsFilterCS" "_ZE_PREFER_WAVE64:W")
add_shader_permutation_rhi("DenoiserShadowsFilterCS" "_ZE_GPU_AMD:A|_ZE_GPU_NV:V" "DX11")

add_shader_permutation("DenoiserShadowsPrepareMaskCS" "_ZE_HALF_PRECISION:H")
add_shader_permutation("DenoiserShadowsPrepareMaskCS" "_ZE_PREFER_WAVE64:W")
add_shader_permutation_rhi("DenoiserShadowsPrepareMaskCS" "_ZE_GPU_AMD:A|_ZE_GPU_NV:V" "DX11")

# DOF
add_shader_permutation("DOFBlurCS" "FFX_DOF_OPTION_MAX_RING_MERGE_LOG=1:M")
add_shader_permutation("DOFBlurCS" "_ZE_HALF_PRECISION:H")
add_shader_permutation("DOFBlurCS" "_ZE_PREFER_WAVE64:W")
add_shader_permutation_rhi("DOFBlurCS" "_ZE_GPU_AMD:A|_ZE_GPU_NV:V" "DX11")

add_shader_permutation("DOFCompositeCS" "FFX_DOF_OPTION_COMBINE_IN_PLACE=1:C")
add_shader_permutation("DOFCompositeCS" "_ZE_HALF_PRECISION:H")
add_shader_permutation_rhi("DOFCompositeCS" "_ZE_GPU_AMD:A|_ZE_GPU_NV:V" "DX11")

add_shader_permutation("DOFDilateCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("DOFDownsampleColorCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("DOFDownsampleDepthCS" "FFX_DOF_OPTION_REVERSE_DEPTH=1:R")

# FSR1
add_shader_permutation("FSR1RCasCS" "FFX_FSR1_OPTION_RCAS_PASSTHROUGH_ALPHA=1:A")
add_shader_permutation("FSR1EasuCS" "FFX_FSR1_OPTION_APPLY_RCAS=1:S")
add_shader_permutation("FSR1EasuCS" "FFX_FSR1_OPTION_SRGB_CONVERSIONS=1:R")
add_shader_permutation("FSR1EasuCS" "_ZE_HALF_PRECISION:H")
add_shader_permutation("FSR1EasuCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("FSR1RCasCS" "FFX_FSR1_OPTION_RCAS_PASSTHROUGH_ALPHA=1:A")
add_shader_permutation("FSR1RCasCS" "_ZE_HALF_PRECISION:H")
add_shader_permutation("FSR1RCasCS" "_ZE_PREFER_WAVE64:W")

# FSR2
add_shader_permutation("FSR2DepthClipCS" "FFX_FSR2_OPTION_INVERTED_DEPTH=1:I")
add_shader_permutation("FSR2DepthClipCS" "FFX_FSR2_OPTION_LOW_RESOLUTION_MOTION_VECTORS=1:R")
add_shader_permutation("FSR2DepthClipCS" "FFX_FSR2_OPTION_JITTERED_MOTION_VECTORS=1:J")
add_shader_permutation("FSR2DepthClipCS" "_ZE_HALF_PRECISION:H")
add_shader_permutation("FSR2DepthClipCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("FSR2AccumulateCS" "FFX_FSR2_OPTION_APPLY_SHARPENING=1:S")
add_shader_permutation("FSR2AccumulateCS" "FFX_FSR2_OPTION_REPROJECT_USE_LANCZOS_TYPE=1:L")
add_shader_permutation("FSR2AccumulateCS" "FFX_FSR2_OPTION_LOW_RESOLUTION_MOTION_VECTORS=1:R")
add_shader_permutation("FSR2AccumulateCS" "FFX_FSR2_OPTION_JITTERED_MOTION_VECTORS=1:J")
add_shader_permutation("FSR2AccumulateCS" "FFX_FSR2_OPTION_HDR_COLOR_INPUT=1:D")
add_shader_permutation("FSR2AccumulateCS" "_ZE_HALF_PRECISION:H")
add_shader_permutation("FSR2AccumulateCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("FSR2GenerateReactiveCS" "_ZE_HALF_PRECISION:H")
add_shader_permutation("FSR2GenerateReactiveCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("FSR2GenerateTCRCS" "FFX_FSR2_OPTION_JITTERED_MOTION_VECTORS=1:J")
add_shader_permutation("FSR2GenerateTCRCS" "_ZE_HALF_PRECISION:H")
add_shader_permutation("FSR2GenerateTCRCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("FSR2LockCS" "FFX_FSR2_OPTION_INVERTED_DEPTH=1:I")
add_shader_permutation("FSR2LockCS" "_ZE_HALF_PRECISION:H")
add_shader_permutation("FSR2LockCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("FSR2LuminancePyramidCS" "_ZE_PREFER_WAVE64:W")

if(${ZE_PLATFORM_XBOX_SCARLET})
	add_shader_permutation("FSR2RCasCS" "_ZE_HALF_PRECISION:H")
endif()
add_shader_permutation("FSR2RCasCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("FSR2ReconstructPrevDepthCS" "FFX_FSR2_OPTION_INVERTED_DEPTH=1:I")
add_shader_permutation("FSR2ReconstructPrevDepthCS" "FFX_FSR2_OPTION_LOW_RESOLUTION_MOTION_VECTORS=1:R")
add_shader_permutation("FSR2ReconstructPrevDepthCS" "FFX_FSR2_OPTION_JITTERED_MOTION_VECTORS=1:J")
add_shader_permutation("FSR2ReconstructPrevDepthCS" "FFX_FSR2_OPTION_HDR_COLOR_INPUT=1:D")
add_shader_permutation("FSR2ReconstructPrevDepthCS" "_ZE_HALF_PRECISION:H")
add_shader_permutation("FSR2ReconstructPrevDepthCS" "_ZE_PREFER_WAVE64:W")

# FSR3
add_shader_permutation("FSR3PrepareInputsCS" "FFX_FSR3UPSCALER_OPTION_INVERTED_DEPTH=1:I")
add_shader_permutation("FSR3PrepareInputsCS" "FFX_FSR3UPSCALER_OPTION_LOW_RESOLUTION_MOTION_VECTORS=1:R")
add_shader_permutation("FSR3PrepareInputsCS" "FFX_FSR3UPSCALER_OPTION_JITTERED_MOTION_VECTORS=1:J")
add_shader_permutation("FSR3PrepareInputsCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("FSR3LumaPyramidCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("FSR3ShadingChangePyramidCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("FSR3ShadingChangeCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("FSR3PrepareReactivityCS" "_ZE_HALF_PRECISION:H")
add_shader_permutation("FSR3PrepareReactivityCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("FSR3LumaInstabilityCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("FSR3AccumulateCS" "FFX_FSR3UPSCALER_OPTION_APPLY_SHARPENING=1:S")
add_shader_permutation("FSR3AccumulateCS" "FFX_FSR3UPSCALER_OPTION_REPROJECT_USE_LANCZOS_TYPE=1:L")
add_shader_permutation("FSR3AccumulateCS" "FFX_FSR3UPSCALER_OPTION_LOW_RESOLUTION_MOTION_VECTORS=1:R")
add_shader_permutation("FSR3AccumulateCS" "FFX_FSR3UPSCALER_OPTION_JITTERED_MOTION_VECTORS=1:J")
add_shader_permutation("FSR3AccumulateCS" "FFX_FSR3UPSCALER_OPTION_HDR_COLOR_INPUT=1:D")
add_shader_permutation("FSR3AccumulateCS" "_ZE_HALF_PRECISION:H")
add_shader_permutation("FSR3AccumulateCS" "_ZE_PREFER_WAVE64:W")

if(${ZE_PLATFORM_XBOX_SCARLET})
	add_shader_permutation("FSR3RCasCS" "_ZE_HALF_PRECISION:H")
endif()
add_shader_permutation("FSR3RCasCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("FSR3DebugViewCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("FSR3GenerateReactiveCS" "_ZE_HALF_PRECISION:H")
add_shader_permutation("FSR3GenerateReactiveCS" "_ZE_PREFER_WAVE64:W")

# Lens
add_shader_permutation("LensEffectCS" "_ZE_HALF_PRECISION:H")
add_shader_permutation("LensEffectCS" "_ZE_PREFER_WAVE64:W")

# LPM
add_shader_permutation("LPMFilterCS" "_ZE_HALF_PRECISION:H")
add_shader_permutation("LPMFilterCS" "_ZE_PREFER_WAVE64:W")

# SSSR
add_shader_permutation("SSSRClassifyTilesCS" "_ZE_HALF_PRECISION:H")
add_shader_permutation("SSSRClassifyTilesCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("SSSRDepthDownsampleCS" "FFX_SSSR_OPTION_INVERTED_DEPTH=1:I")
add_shader_permutation("SSSRDepthDownsampleCS" "_ZE_HALF_PRECISION:H")

add_shader_permutation("SSSRIntersectCS" "FFX_SSSR_OPTION_INVERTED_DEPTH=1:I")
add_shader_permutation("SSSRIntersectCS" "_ZE_PREFER_WAVE64:W")

add_shader_permutation("SSSRPrepareIndirectCS" "_ZE_PREFER_WAVE64:W")
add_shader_permutation("SSSRPrepareNoiseCS" "_ZE_PREFER_WAVE64:W")

# NIS
add_shader_permutation("NVImageScalingCS" "NIS_HDR_MODE=1:L|NIS_HDR_MODE=2:P")
add_shader_permutation("NVImageScalingCS" "NIS_USE_HALF_PRECISION=1:H")
add_shader_permutation_rhi("NVImageScalingCS" "_ZE_GPU_NV:V" "DX11;DX12")

############# PS PERMUTATIONS ##############

add_shader_permutation("DebugViewPS" "_ZE_UINT_INPUT:U")

add_shader_permutation("PbrPS" "_ZE_OUTPUT_MOTION:M")
add_shader_permutation("PbrPS" "_ZE_OUTPUT_REACTIVE:R")
add_shader_permutation("PbrPS" "_ZE_TRANSPARENT:T")
add_shader_permutation("PbrPS" "_ZE_USE_PARALLAX:P")

add_shader_permutation("ShadowPS" "_ZE_TRANSPARENT:T")
add_shader_permutation("ShadowPS" "_ZE_USE_PARALLAX:P")

add_shader_permutation("LightCombinePS" "_ZE_LIGHT_COMBINE_AO:A")
add_shader_permutation("LightCombinePS" "_ZE_LIGHT_COMBINE_IBL:I")
add_shader_permutation("LightCombinePS" "_ZE_LIGHT_COMBINE_SSR:R")

add_shader_permutation("TonemapPS" "_ZE_EXPOSURE:E|_ZE_REINHARD:R|_ZE_REINHARD_EXTENDED:RX|_ZE_REINHARD_LUMA:RL|_ZE_REINHARD_JODIE:RJ|_ZE_REINHARD_LUMA_WHITE:RW|_ZE_RBDH:H|_ZE_FILMIC_HABLE:F|_ZE_FILMIC_VDR:V|_ZE_ACES:A|_ZE_ACES_NAUTILUS:AN|_ZE_AGX:X|_ZE_KHRONOS_PBR:K|_ZE_GT7:GT7|_ZE_GT7,_GT7_UCS_JZAZBZ:GT7J")

############# VS PERMUTATIONS ##############

add_shader_permutation("LambertDepthVS" "_ZE_PACKED_POSITION:H|_ZE_PACKED_POSITION,_ZE_BBQ_POS_PACK:B")

add_shader_permutation("LambertVS" "_ZE_PACKED_POSITION:H|_ZE_PACKED_POSITION,_ZE_BBQ_POS_PACK:B")
add_shader_permutation("LambertVS" "_ZE_NRM_TAN_DUAL_OCT:O|_ZE_NRM_OCT_TAN_ANGL:A|_ZE_NRM_OCT_TAN_DIAMOND:D")
add_shader_permutation("LambertVS" "_ZE_OUTPUT_MOTION:M")

add_shader_permutation("ShadowCubeDepthVS" "_ZE_PACKED_POSITION:H|_ZE_PACKED_POSITION,_ZE_BBQ_POS_PACK:B")

add_shader_permutation("ShadowCubeVS" "_ZE_PACKED_POSITION:H|_ZE_PACKED_POSITION,_ZE_BBQ_POS_PACK:B")
add_shader_permutation("ShadowCubeVS" "_ZE_NRM_TAN_DUAL_OCT:O|_ZE_NRM_OCT_TAN_ANGL:A|_ZE_NRM_OCT_TAN_DIAMOND:D")

add_shader_permutation("SolidVS" "_ZE_PACKED_POSITION:H|_ZE_PACKED_POSITION,_ZE_BBQ_POS_PACK:B")