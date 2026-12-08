#pragma once
#include "AOType.h"
#include "DeviceCaps.h"
#include "DisplayProperties.h"
#include "TonemapperType.h"
#include "UpscalerType.h"

namespace ZE::GFX
{
	// Graphics features configuration info
	class Configuration final
	{
		DisplayProperties displayProps = {};
		DeviceCaps caps = {};
		PixelFormat backbuffer = PixelFormat::B8G8R8A8_UNorm_SRGB;

		// Current configuration
		struct ActiveInfo
		{
			bool asyncAO : 1 = false;
			bool splitRenderSubmissions : 1 = false;
			bool culling : 1 = true;
			bool copySourceDataGPU : 1 = false;
			bool gpuBasedValidation : 1 = false;
			bool pixAttach : 1 = false;
			bool gfxTags : 1 = false;
			bool ibl : 1 = false;
			bool sssr : 1 = false;
			bool dof : 1 = false;
			bool lensEffect : 1 = false;
			bool debugView : 1 = false;
			bool imgui : 1 = false;
		} active;
		AOType currentAO = AOType::None;
		UpscalerType currentUpscaler = UpscalerType::None;
		TonemapperType currentTonemapper = TonemapperType::None;

		void VerifySettings() noexcept;

	public:
		Configuration() = default;
		ZE_CLASS_DEFAULT(Configuration);
		~Configuration() = default;

		constexpr void UpdateMonitor(DisplayProperties&& newProps) noexcept { displayProps = std::move(newProps); }

		// Check if given feature is active currently
		constexpr bool IsActiveAsyncAO() const noexcept { return active.asyncAO; }
		constexpr bool IsActiveSplitRenderSubmissions() const noexcept { return active.splitRenderSubmissions; }
		constexpr bool IsActiveCulling() const noexcept { return active.culling; }
		constexpr bool IsActiveCopySourceDataGPU() const noexcept { return active.copySourceDataGPU; }
		constexpr bool IsActiveGBV() const noexcept { return active.gpuBasedValidation; }
		constexpr bool IsActivePIX() const noexcept { return active.pixAttach; }
		constexpr bool IsActiveGpuTags() const noexcept { return active.gfxTags; }
		constexpr bool IsActiveIBL() const noexcept { return active.ibl; }
		constexpr bool IsActiveSSSR() const noexcept { return active.sssr; }
		constexpr bool IsActiveDOF() const noexcept { return active.dof; }
		constexpr bool IsActiveLensEffect() const noexcept { return active.lensEffect; }
		constexpr bool IsActiveDebugView() const noexcept { return active.debugView; }
		constexpr bool IsActiveImGui() const noexcept { return active.imgui; }
		constexpr bool IsActiveAO() const noexcept { return currentAO != AOType::None; }
		constexpr bool IsActiveUpscaling() const noexcept { return currentUpscaler != UpscalerType::None; }
		constexpr bool IsActiveTonemapping() const noexcept { return currentTonemapper != TonemapperType::None; }

		// Changing current features state
		constexpr void SetAsyncAO(bool state) noexcept { active.asyncAO = state && caps.Support.AsyncQueue; }
		constexpr void SetSplitRenderSubmissions(bool state) noexcept { active.splitRenderSubmissions = state; }
		constexpr void SetCulling(bool state) noexcept { active.culling = state; }
		constexpr void SetCopySourceDataGPU(bool state) noexcept { active.copySourceDataGPU = state; }
		constexpr void SetGBV(bool state) noexcept { active.gpuBasedValidation = state; }
		constexpr void SetPIX(bool state) noexcept { active.pixAttach = state && caps.Support.PIX; }
		constexpr void SetGpuTags(bool state) noexcept { active.gfxTags = state; }
		constexpr void SetIBL(bool state) noexcept { active.ibl = state; }
		constexpr void SetSSSR(bool state) noexcept { active.sssr = state && caps.Support.SSSR; }
		constexpr void SetDOF(bool state) noexcept { active.dof = state && caps.Support.DOF; }
		constexpr void SetLensEffect(bool state) noexcept { active.lensEffect = state; }
		constexpr void SetDebugView(bool state) noexcept { active.debugView = state; }
		constexpr void SetImGui(bool state) noexcept { active.imgui = state; }
		constexpr void SetAO(AOType type) noexcept { if (IsAOTypeSupported(type)) currentAO = type; }
		constexpr void SetUpscaler(UpscalerType type) noexcept { if (IsUpscalerTypeSupported(type)) currentUpscaler = type; }
		constexpr void SetTonemapper(TonemapperType type) noexcept { currentTonemapper = type; }

		// More detailed configuration for given feature
		constexpr AOType GetCurrentAO() const noexcept { return currentAO; }
		constexpr UpscalerType GetCurrentUpscaler() const noexcept { return currentUpscaler; }
		constexpr TonemapperType GetCurrentTonemapper() const noexcept { return currentTonemapper; }

		// Current HW capabilities
		constexpr const DisplayProperties& GetDisplayProps() const noexcept { return displayProps; }
		constexpr const DeviceCaps& GetDeviceCaps() const noexcept { return caps; }
		constexpr PixelFormat GetBackbufferFormat() const noexcept { return backbuffer; }
		constexpr bool IsAOTypeSupported(AOType type) const noexcept { return type == AOType::HBAO ? caps.Support.HBAO : true; }
		constexpr bool IsUpscalerTypeSupported(UpscalerType type) const noexcept;

		void ResetDevice(Device& dev) noexcept;
	};

#pragma region Functions
	constexpr bool Configuration::IsUpscalerTypeSupported(UpscalerType type) const noexcept
	{
		switch (type)
		{
		default:
			return true;
		case UpscalerType::FfxFsr:
			return caps.Support.FfxFsr;
		case UpscalerType::XeSS:
			return caps.Support.XeSS;
		case UpscalerType::DLSS:
			return caps.Support.DLSS;
		}
	}
#pragma endregion
}