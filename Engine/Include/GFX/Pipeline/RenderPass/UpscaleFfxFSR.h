#pragma once
#if _ZE_FFX_API_ENABLED
#	include "GFX/Pipeline/PassDesc.h"
ZE_WARNING_PUSH
#	include "ffx_upscale.h"
ZE_WARNING_POP

namespace ZE::GFX::Pipeline::RenderPass::UpscaleFfxFSR
{
	struct Resources
	{
		RID Color;
		RID Depth;
		RID MotionVectors;
		RID ReactiveMask;
		RID AliasableRegion;
		RID Output;
	};

	struct ExecuteData final : public PassExecuteData
	{
		static inline U64 SelectedVersionID = UINT64_MAX;

		ffxContext Ctx = nullptr;
		UInt2 DisplaySize = { 0, 0 };
		FfxApiUpscaleQualityMode Quality = FFX_UPSCALE_QUALITY_MODE_NATIVEAA;
		bool SharpeningEnabled = true;
		float Sharpness = 0.7f;
		U64 SelectedVersion = UINT64_MAX;
		U64 PrevSelectedVersion = UINT64_MAX;
		U64 VersionCount = 0;
		std::unique_ptr<U64[]> VersionIds;
		std::unique_ptr<const char* []> VersionNames;

		ExecuteData() = default;
		ZE_CLASS_MOVE(ExecuteData);
		virtual ~ExecuteData();
	};

	constexpr bool Evaluate() noexcept { return Settings::GfxConfig.GetCurrentUpscaler() == UpscalerType::FfxFsr; }

	Expected<UInt2> InnerMemoryQuery(Device& dev, const FrameResourceDesc& desc) noexcept;
	PassDesc GetDesc() noexcept;
	Expected<UpdateOperation> Update(Device& dev, RendererPassBuildData& buildData, ExecuteData& passData) noexcept;
	ExpectedPassExecuteData Initialize(Device& dev, RendererPassBuildData& buildData) noexcept;
	Expected<bool> Prepare(Device& dev, CommandList& cl, RendererPassExecuteData& renderData, PassData& passData) noexcept;
	Expected<bool> Execute(Device& dev, CommandList& cl, RendererPassExecuteData& renderData, PassData& passData) noexcept;
	void DebugUI(PassExecuteData* data) noexcept;
}
#endif