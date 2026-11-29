#pragma once
#include "AOType.h"
#include "TonemapperType.h"
#include "UpscalerType.h"
#include "RayTracingTier.h"
#include "ShaderModel.h"
#include "VendorGPU.h"

namespace ZE::GFX
{
	// Possible graphics features in the engine
	enum class Feature : U8
	{
		SSR, // Screen-space reflections
		DOF, // Depth of Field
		RT, // Ray-tracing
		AsyncQueue,
		IndexBufferU8,
		Count // Number of features
	};
	ZE_ENUM_OPERATORS(Feature, U8);

	// Graphics features configuration info
	class Configuration final
	{
		std::bitset<Base(Feature::Count)> featuresSupport = {};
		RayTracingTier rtTier = RayTracingTier::None;
		ShaderModel shaderModel = ShaderModel::V5_0;
		VendorGPU activeGPU = VendorGPU::Unknown;
		bool hbaoSupport : 1 = false;
		bool ffxFsr : 1 = false;
		bool xess : 1 = false;
		bool dlss : 1 = false;

		bool sssrActive : 1 = false;
		bool dofActive : 1 = false;
		bool iblActive : 1 = false;
		bool imguiActive : 1 = false;
		AOType currentAO = AOType::None;
		UpscalerType currentUpscaler = UpscalerType::None;
		TonemapperType currentTonemapper = TonemapperType::None;

	public:
		Configuration() = default;
		ZE_CLASS_DEFAULT(Configuration);
		~Configuration() = default;

		// Main check if given feature is supported at all
		constexpr bool IsFeatureSupported(Feature feat) const noexcept { return featuresSupport[Base(feat)]; }
		
		// Check if given feature is active currently
		constexpr bool IsActiveSSR() const noexcept { return sssrActive; }
		constexpr bool IsActiveDOF() const noexcept { return dofActive; }
		constexpr bool IsActiveIBL() const noexcept { return iblActive; }
		constexpr bool IsActiveImgui() const noexcept { return imguiActive; }
		constexpr bool IsActiveAO() const noexcept { return currentAO != AOType::None; }
		constexpr bool IsActiveUpscaling() const noexcept { return currentUpscaler != UpscalerType::None; }
		constexpr bool IsActiveTonemapping() const noexcept { return currentTonemapper != TonemapperType::None; }

		// More detailed configuration for given feature
		constexpr AOType GetCurrentAO() const noexcept { return currentAO; }
		constexpr UpscalerType GetCurrentUpscaler() const noexcept { return currentUpscaler; }
		constexpr TonemapperType GetCurrentTonemapper() const noexcept { return currentTonemapper; }

		// Current HW capabilities
		constexpr RayTracingTier GetRayTracingTier() const noexcept { return rtTier; }
		constexpr ShaderModel GetShaderModel() const noexcept { return shaderModel; }
		constexpr VendorGPU GetVendorGPU() const noexcept { return activeGPU; }
		constexpr bool IsAOTypeSupported(AOType type) const noexcept { return type == AOType::HBAO ? hbaoSupport : true; }
		constexpr bool IsUpscalerTypeSupported(UpscalerType type) const noexcept;
	};

#pragma region Functions
	constexpr bool Configuration::IsUpscalerTypeSupported(UpscalerType type) const noexcept
	{
		switch (type)
		{
		default:
			return true;
		case UpscalerType::FfxFsr:
			return ffxFsr;
		case UpscalerType::XeSS:
			return xess;
		case UpscalerType::DLSS:
			return dlss;
		}
	}
#pragma endregion
}