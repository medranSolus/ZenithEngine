#include "GFX/Pipeline/RenderPass/LightCombine.h"

namespace ZE::GFX::Pipeline::RenderPass::LightCombine
{
	static Expected<UpdateOperation> Update(Device& dev, RendererPassBuildData& buildData, PassExecuteData* passData, const std::vector<PixelFormat>& formats) noexcept
	{
		ZE_ASSERT(formats.size() == 1, "Incorrect size for LightCombine initialization formats!");
		return Update(dev, buildData, *static_cast<ExecuteData*>(passData), formats.front());
	}

	static ExpectedPassExecuteData Initialize(Device& dev, RendererPassBuildData& buildData, const std::vector<PixelFormat>& formats, PassInitData* initData) noexcept
	{
		ZE_ASSERT(formats.size() == 1, "Incorrect size for LightCombine initialization formats!");
		return Initialize(dev, buildData, formats.front());
	}

	static std::string GetPsoName(bool isAO, bool isIBL, bool isSSR) noexcept
	{
		std::string base = "LightCombinePS";
		if (isAO || isIBL || isSSR)
			base += '_';
		if (isAO)
			base += 'A';
		if (isIBL)
			base += 'I';
		if (isSSR)
			base += 'R';
		return base;
	}

	PassDesc GetDesc(PixelFormat outputFormat) noexcept
	{
		PassDesc desc{ Base(CorePassType::LightCombine) };
		desc.InitializeFormats.emplace_back(outputFormat);
		desc.Init = Initialize;
		desc.Execute = Execute;
		desc.Update = Update;
		return desc;
	}

	Expected<UpdateOperation> Update(Device& dev, RendererPassBuildData& buildData, ExecuteData& passData, PixelFormat outputFormat) noexcept
	{
		const bool isAO = Settings::GfxConfig.IsActiveAO();
		if (isAO != passData.AmbientOcclusionEnabled || Settings::GfxConfig.IsActiveIBL() != passData.IBLState || Settings::GfxConfig.IsActiveSSSR() != passData.SSRState)
		{
			passData.AmbientOcclusionEnabled = isAO;
			passData.IBLState = Settings::GfxConfig.IsActiveIBL();
			passData.SSRState = Settings::GfxConfig.IsActiveSSSR();

			Resource::PipelineStateDesc psoDesc = {};
			ZE_CODE_RET_FAILED_EXPECT(psoDesc.SetShader(dev, psoDesc.VS, "FullscreenVS", buildData.ShaderCache));
			ZE_CODE_RET_FAILED_EXPECT(psoDesc.SetShader(dev, psoDesc.PS, GetPsoName(passData.AmbientOcclusionEnabled, passData.IBLState, passData.SSRState), buildData.ShaderCache));
			psoDesc.DepthStencil = Resource::DepthStencilMode::DepthOff;
			psoDesc.Culling = Resource::CullMode::None;
			psoDesc.RenderTargetsCount = 1;
			psoDesc.FormatsRT[0] = outputFormat;
			ZE_PSO_SET_NAME(psoDesc, psoDesc.PS->GetName());

			ZE_EXPECT_RET_FAILED(passData.State, Resource::PipelineStateGfx::Create(dev, psoDesc, buildData.BindingLib.GetSchema(passData.BindingIndex)));

			return UpdateOperation::GraphImpact;
		}
		return UpdateOperation::NoUpdate;
	}

	ExpectedPassExecuteData Initialize(Device& dev, RendererPassBuildData& buildData, PixelFormat outputFormat) noexcept
	{
		auto passData = std::make_shared<ExecuteData>();

		Binding::SchemaDesc desc = {};
		desc.AddRange({ 3, 0, 2, Resource::ShaderType::Pixel, Binding::RangeFlag::SRV | Binding::RangeFlag::BufferPack | Binding::RangeFlag::RangeSourceDynamic }); // Direct lighting + SSAO + SSR
		desc.AddRange(buildData.DynamicDataRange, Resource::ShaderType::Pixel);
		desc.AddRange(buildData.SettingsRange, Resource::ShaderType::Pixel);
		desc.AddRange({ 4, 3, 3, Resource::ShaderType::Pixel, Binding::RangeFlag::SRV | Binding::RangeFlag::BufferPack }); // GBuff
		desc.AddRange({ 1, 7, 4, Resource::ShaderType::Pixel, Binding::RangeFlag::SRV | Binding::RangeFlag::BufferPack }); // EnvMap
		desc.AddRange({ 1, 8, 5, Resource::ShaderType::Pixel, Binding::RangeFlag::SRV | Binding::RangeFlag::BufferPack }); // BRDF LUT
		desc.AddRange({ 1, 9, 6, Resource::ShaderType::Pixel, Binding::RangeFlag::SRV | Binding::RangeFlag::BufferPack }); // IrrMap
		desc.AppendSamplers(buildData.Samplers);
		ZE_EXPECT_RET_FAILED(passData->BindingIndex, buildData.BindingLib.AddDataBinding(dev, desc));
		passData->AmbientOcclusionEnabled = Settings::GfxConfig.IsActiveAO();
		passData->IBLState = !Settings::GfxConfig.IsActiveIBL();

		auto operation = Update(dev, buildData, *passData, outputFormat);
		if (!operation)
			return std::unexpected(operation.error());
		return passData;
	}

	Expected<bool> Execute(Device& dev, CommandList& cl, RendererPassExecuteData& renderData, PassData& passData) noexcept
	{
		ZE_PERF_GUARD("Light Combine");
		Resources ids = *reinterpret_cast<Resources*>(passData.Resources.get());
		ExecuteData& data = *static_cast<ExecuteData*>(passData.ExecData.get());

		ZE_ASSERT(data.AmbientOcclusionEnabled == (Settings::GfxConfig.IsActiveAO()),
			"LightCombine pass not updated for changed ssao input settings!");
		ZE_ASSERT(data.IBLState == Settings::GfxConfig.IsActiveIBL(),
			"LightCombine pass not updated for changed IBL settings!");
		ZE_ASSERT(data.SSRState == Settings::GfxConfig.IsActiveSSSR(),
			"LightCombine pass not updated for changed SSSR settings!");

		ZE_DRAW_TAG_BEGIN(dev, cl, "LightCombine", Pixel(0xFF, 0xFF, 0x9F));
		renderData.Buffers.BeginRaster(cl, ids.RenderTarget);

		Binding::Context ctx{ renderData.Bindings.GetSchema(data.BindingIndex) };
		ctx.BindingSchema.SetGraphics(cl);
		data.State.Bind(cl);

		renderData.Buffers.SetSRV(cl, ctx, ids.DirectLight, 1 + (ids.SSAO != INVALID_RID) + (ids.SSR != INVALID_RID));
		renderData.BindRendererDynamicData(cl, ctx);
		renderData.SettingsBuffer.Bind(cl, ctx);
		if (data.IBLState || data.SSRState)
		{
			renderData.Buffers.SetSRV(cl, ctx, ids.GBufferDepth);
			renderData.Buffers.SetSRV(cl, ctx, ids.EnvMap);
			renderData.Buffers.SetSRV(cl, ctx, ids.BrdfLUT);
			if (data.IBLState)
				renderData.Buffers.SetSRV(cl, ctx, ids.IrrMap);
		}
		cl.DrawFullscreen(dev);

		renderData.Buffers.EndRaster(cl);
		ZE_DRAW_TAG_END(dev, cl);
		return true;
	}
}