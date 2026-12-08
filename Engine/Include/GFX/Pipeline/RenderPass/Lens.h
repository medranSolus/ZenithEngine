#pragma once
#include "GFX/Pipeline/PassDesc.h"
ZE_WARNING_PUSH
#include "FidelityFX/host/ffx_lens.h"
ZE_WARNING_POP

namespace ZE::GFX::Pipeline::RenderPass::Lens
{
	struct Resources
	{
		RID Color;
		RID Output;
	};

	struct ExecuteData final : public PassExecuteData
	{
		FfxLensContext Ctx = {};
		float GrainScale = 0.01f;
		float GrainAmount = 0.7f;
		float ChromaAberration = 1.65f;
		float Vignette = 0.6f;
		U32 GrainSeed = 0;
		double SeedTime = 0.0f;
		double SeedUpdateRate = 0.02f;
		bool Initialized : 1 = false;
		bool HalfPrecision : 1 = false;
		bool Update : 1 = false;
		PixelFormat OutputFormat = PixelFormat::Unknown;

		ExecuteData() = default;
		ZE_CLASS_MOVE(ExecuteData);
		virtual ~ExecuteData();
	};

	constexpr bool Evaluate() noexcept { return Settings::GfxConfig.IsActiveLensEffect(); }

	PassDesc GetDesc(PixelFormat output) noexcept;
	Expected<UpdateOperation> Update(Device& dev, RendererPassBuildData& buildData, ExecuteData& passData, PixelFormat output) noexcept;
	ExpectedPassExecuteData Initialize(Device& dev, RendererPassBuildData& buildData, PixelFormat output) noexcept;
	Expected<bool> Execute(Device& dev, CommandList& cl, RendererPassExecuteData& renderData, PassData& passData) noexcept;
	void DebugUI(PassExecuteData* data) noexcept;
}