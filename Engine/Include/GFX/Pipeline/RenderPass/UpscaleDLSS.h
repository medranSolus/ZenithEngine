#pragma once
#if _ZE_NGX_ENABLED
#	include "GFX/Pipeline/PassDesc.h"
ZE_WARNING_PUSH
#	include "nvsdk_ngx_params.h"
ZE_WARNING_POP

namespace ZE::GFX::Pipeline::RenderPass::UpscaleDLSS
{
	struct Resources
	{
		RID Color;
		RID Depth;
		RID MotionVectors;
		RID Output;
	};

	struct ExecuteData final : public PassExecuteData
	{
		UInt2 DisplaySize = { 0, 0 };
		NVSDK_NGX_PerfQuality_Value Quality = NVSDK_NGX_PerfQuality_Value_DLAA;
		std::array<NVSDK_NGX_DLSS_Hint_Render_Preset, 6> QualityPresets;
		bool PresetUpdate = true;
		NVSDK_NGX_Parameter* NgxParam = nullptr;
		NVSDK_NGX_Handle* DlssHandle = nullptr;

		ExecuteData() = default;
		ZE_CLASS_MOVE(ExecuteData);
		virtual ~ExecuteData();
	};

	constexpr bool Evaluate() noexcept { return Settings::GfxConfig.GetCurrentUpscaler() == UpscalerType::DLSS; }

	PassDesc GetDesc() noexcept;
	Expected<UpdateOperation> Update(Device& dev, RendererPassBuildData& buildData, ExecuteData& passData) noexcept;
	ExpectedPassExecuteData Initialize(Device& dev, RendererPassBuildData& buildData) noexcept;
	Expected<bool> Execute(Device& dev, CommandList& cl, RendererPassExecuteData& renderData, PassData& passData) noexcept;
	void DebugUI(PassExecuteData* data) noexcept;
}
#endif