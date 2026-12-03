#include "GFX/Pipeline/RenderPass/Lambertian.h"
#include "GFX/Pipeline/RenderPass/Utils.h"
#include "GFX/Resource/Mesh.h"
#include "GFX/TransformBuffer.h"
#include "GFX/Vertex.h"
#include "Data/Camera.h"
#include "Data/MaterialPBR.h"

namespace ZE::GFX::Pipeline::RenderPass::Lambertian
{
	static Expected<UpdateOperation> Update(Device& dev, RendererPassBuildData& buildData, PassExecuteData* passData, const std::vector<PixelFormat>& formats) noexcept
	{
		ZE_ASSERT(formats.size() == 6, "Incorrect size for Lambertian initialization formats!");
		return Update(dev, buildData, *static_cast<ExecuteData*>(passData),
			formats.at(0), formats.at(1), formats.at(2), formats.at(3), formats.at(4), formats.at(5));
	}

	static ExpectedPassExecuteData Initialize(Device& dev, RendererPassBuildData& buildData, const std::vector<PixelFormat>& formats, PassInitData* initData) noexcept
	{
		ZE_ASSERT(formats.size() == 6, "Incorrect size for Lambertian initialization formats!");
		return Initialize(dev, buildData, formats.at(0), formats.at(1),
			formats.at(2), formats.at(3), formats.at(4), formats.at(5));
	}

	PassDesc GetDesc(PixelFormat formatDS, PixelFormat formatNormal, PixelFormat formatAlbedo,
		PixelFormat formatMaterialParams, PixelFormat formatMotion, PixelFormat formatReactive) noexcept
	{
		PassDesc desc{ Base(CorePassType::Lambertian) };
		desc.InitializeFormats.reserve(6);
		desc.InitializeFormats.emplace_back(formatDS);
		desc.InitializeFormats.emplace_back(formatNormal);
		desc.InitializeFormats.emplace_back(formatAlbedo);
		desc.InitializeFormats.emplace_back(formatMaterialParams);
		desc.InitializeFormats.emplace_back(formatMotion);
		desc.InitializeFormats.emplace_back(formatReactive);
		desc.Init = Initialize;
		desc.Evaluate = Evaluate;
		desc.Execute = Execute;
		desc.Update = Update;
		return desc;
	}

	Expected<UpdateOperation> Update(Device& dev, RendererPassBuildData& buildData, ExecuteData& passData, PixelFormat formatDS, PixelFormat formatNormal,
		PixelFormat formatAlbedo, PixelFormat formatMaterialParams, PixelFormat formatMotion, PixelFormat formatReactive) noexcept
	{
		const bool isMotion = Settings::ComputeMotionVectors();
		const bool isReactive = IsReactiveRequired(Settings::GfxConfig.GetCurrentUpscaler());
		if (isMotion != passData.MotionEnabled || isReactive != passData.ReactiveEnabled)
		{
			passData.MotionEnabled = isMotion;
			passData.ReactiveEnabled = isReactive;

			std::string vsPermSuffix = Vertex::DecodeShaderSuffix(buildData.Assets.GetVertexLayout(), false);
			if (isMotion)
			{
				if (vsPermSuffix.empty())
					vsPermSuffix = "_M";
				else
					vsPermSuffix += 'M';
			}
			const auto& schema = buildData.BindingLib.GetSchema(passData.BindingIndex);

			Resource::PipelineStateDesc psoDesc = {};
			psoDesc.FormatDS = formatDS;
			psoDesc.InputLayout = Vertex::GetLayout(buildData.Assets.GetVertexLayout(), false);
			ZE_CODE_RET_FAILED_EXPECT(psoDesc.SetShader(dev, psoDesc.VS, "LambertVS" + vsPermSuffix, buildData.ShaderCache));
			psoDesc.RenderTargetsCount = 3 + isMotion + isReactive;
			psoDesc.FormatsRT[0] = formatNormal;
			psoDesc.FormatsRT[1] = formatAlbedo;
			psoDesc.FormatsRT[2] = formatMaterialParams;
			psoDesc.FormatsRT[3] = isMotion ? formatMotion : formatReactive;
			psoDesc.FormatsRT[4] = formatReactive;

			std::string shaderName = "PbrPS";
			if (isMotion || isReactive)
			{
				shaderName += "_";
				if (isMotion)
					shaderName += "M";
				if (isReactive)
					shaderName += "R";
			}
			U8 stateIndex = Data::MaterialPBR::GetLastPipelineStateNumber() + 1;
			while (stateIndex--)
			{
				std::string suffix = Data::MaterialPBR::DecodeShaderSuffix(Data::MaterialPBR::GetShaderFlagsForState(stateIndex));
				if ((isMotion || isReactive) && suffix.size())
					suffix.erase(suffix.begin());

				ZE_CODE_RET_FAILED_EXPECT(psoDesc.SetShader(dev, psoDesc.PS, shaderName + suffix, buildData.ShaderCache));

				psoDesc.DepthStencil = Resource::DepthStencilMode::DepthBefore;
				ZE_PSO_SET_NAME(psoDesc, "LambertianSolid" + suffix);
				ZE_EXPECT_RET_FAILED(passData.StatesSolid[stateIndex], Resource::PipelineStateGfx::Create(dev, psoDesc, schema));

				psoDesc.DepthStencil = Resource::DepthStencilMode::StencilOff;
				ZE_PSO_SET_NAME(psoDesc, "LambertianTransparent" + suffix);
				ZE_EXPECT_RET_FAILED(passData.StatesTransparent[stateIndex], Resource::PipelineStateGfx::Create(dev, psoDesc, schema));
			}
			return UpdateOperation::InternalOnly;
		}
		return UpdateOperation::NoUpdate;
	}

	ExpectedPassExecuteData Initialize(Device& dev, RendererPassBuildData& buildData, PixelFormat formatDS, PixelFormat formatNormal,
		PixelFormat formatAlbedo, PixelFormat formatMaterialParams, PixelFormat formatMotion, PixelFormat formatReactive) noexcept
	{
		auto passData = std::make_shared<ExecuteData>();

		Binding::SchemaDesc desc = {};
		desc.AddRange({ 1, 0, 3, Resource::ShaderType::Vertex, Binding::RangeFlag::CBV }); // Transform buffer
		if (buildData.Assets.GetVertexLayout() & Vertex::PackMethod::Position_BBQ)
			desc.AddRange({ 1, 1, 4, Resource::ShaderType::Vertex, Binding::RangeFlag::CBV }); // Internal decode buffer
		desc.AddRange({ 1, 0, 5, Resource::ShaderType::Pixel, Binding::RangeFlag::CBV }); // MaterialPBR buffer
		desc.AddRange({ 4, 0, 2, Resource::ShaderType::Pixel, Binding::RangeFlag::SRV | Binding::RangeFlag::BufferPack }); // Texture, normal, roughness+metal, parallax
		desc.AddRange(buildData.DynamicDataRange, Resource::ShaderType::Vertex | Resource::ShaderType::Pixel);
		desc.AddRange(buildData.SettingsRange, Resource::ShaderType::Vertex | Resource::ShaderType::Pixel);
		desc.AppendSamplers(buildData.Samplers);
		ZE_EXPECT_RET_FAILED(passData->BindingIndex, buildData.BindingLib.AddDataBinding(dev, desc));

		U8 stateIndex = Data::MaterialPBR::GetLastPipelineStateNumber() + 1;
		passData->StatesSolid = std::make_unique<Resource::PipelineStateGfx[]>(stateIndex);
		passData->StatesTransparent = std::make_unique<Resource::PipelineStateGfx[]>(stateIndex);
		passData->MotionEnabled = !Settings::ComputeMotionVectors();
		passData->ReactiveEnabled = !IsReactiveRequired(Settings::GfxConfig.GetCurrentUpscaler());
		auto operation = Update(dev, buildData, *passData, formatDS, formatNormal, formatAlbedo, formatMaterialParams, formatMotion, formatReactive);
		if (!operation)
			return std::unexpected(operation.error());

		Resource::PipelineStateDesc psoDesc = {};
		ZE_CODE_RET_FAILED_EXPECT(psoDesc.SetShader(dev, psoDesc.VS, "LambertDepthVS" + Vertex::DecodeShaderSuffix(buildData.Assets.GetVertexLayout(), true), buildData.ShaderCache));
		psoDesc.FormatDS = formatDS;
		psoDesc.InputLayout = Vertex::GetLayout(buildData.Assets.GetVertexLayout(), true);
		ZE_PSO_SET_NAME(psoDesc, "LambertianDepth");
		ZE_EXPECT_RET_FAILED(passData->StateDepth, Resource::PipelineStateGfx::Create(dev, psoDesc, buildData.BindingLib.GetSchema(passData->BindingIndex)));

		Data::AssureEntityPools<InsideFrustumSolid, InsideFrustumNotSolid>(Settings::DataBank.GetWorldData());
		return passData;
	}

	Expected<bool> Execute(Device& dev, CommandList& cl, RendererPassExecuteData& renderData, PassData& passData) noexcept
	{
		ZE_PERF_GUARD("Lambertian");
		Resources ids = *reinterpret_cast<Resources*>(passData.Resources.get());
		ExecuteData& data = *static_cast<ExecuteData*>(passData.ExecData.get());

		ZE_ASSERT(data.MotionEnabled == Settings::ComputeMotionVectors(),
			"Lambertian pass not updated for changed motion vectors output settings!");
		ZE_ASSERT(data.ReactiveEnabled == IsReactiveRequired(Settings::GfxConfig.GetCurrentUpscaler()),
			"Lambertian pass not updated for changed reactive mask output settings!");

		const Matrix viewProjection = Math::XMLoadFloat4x4(&renderData.DynamicData.ViewProjectionTps);
		const Matrix prevViewProjectionTps = Math::XMMatrixTranspose(Math::XMLoadFloat4x4(&renderData.GraphData.PrevProjection)) * Math::XMLoadFloat4x4(&renderData.GraphData.PrevViewTps);
		const Vector cameraPos = Math::XMLoadFloat3(&renderData.DynamicData.CameraPos);

		// Compute visibility of objects inside camera view
		ZE_PERF_START("Lambertian - frustum culling");
		Math::BoundingFrustum frustum = Data::GetFrustum(Math::XMLoadFloat4x4(&renderData.GraphData.Projection), Settings::MaxRenderDistance);
		frustum.Transform(frustum, 1.0f, Math::XMLoadFloat4(&Settings::DataBank.GetWorldData().get<Data::TransformGlobal>(renderData.GraphData.CurrentCamera).Rotation), cameraPos);
		Utils::FrustumCulling<InsideFrustumSolid, InsideFrustumNotSolid>(Settings::DataBank.GetWorldData().view<Data::RenderLambertian, Data::TransformGlobal, Data::MaterialID, Data::MeshID>(), frustum);
		ZE_PERF_STOP();

		// Use new group visible only in current frustum and sort
		auto solidView = Settings::DataBank.GetWorldData().view<InsideFrustumSolid, Data::RenderLambertian, Data::TransformGlobal, Data::MaterialID, Data::MeshID>();
		auto transparentView = Settings::DataBank.GetWorldData().view<InsideFrustumNotSolid, Data::RenderLambertian, Data::TransformGlobal, Data::MaterialID, Data::MeshID>();

		Binding::Context ctx{ renderData.Bindings.GetSchema(data.BindingIndex) };
		auto& cbuffer = *renderData.DynamicBuffer;

		EID currentMaterial = INVALID_EID;
		U8 currentState = UINT8_MAX;
		bool renderingPerformed = false;
		if (solidView.begin() != solidView.end())
		{
			ZE_PERF_GUARD("Lambertian - solid present");
			renderingPerformed = true;

			ZE_PERF_START("Lambertian - solid view sorting");
			Utils::ViewSortAscending(solidView, cameraPos);
			ZE_PERF_STOP();

			// Depth pre-pass
			ZE_PERF_START("Lambertian Depth");
			ZE_DRAW_TAG_BEGIN(dev, cl, "Lambertian Depth", Pixel(0xC2, 0xC5, 0xCC));
			renderData.Buffers.BeginRasterDepthOnly(cl, ids.DepthStencil);
			ctx.BindingSchema.SetGraphics(cl);
			data.StateDepth.Bind(cl);

			ZE_PERF_START("Lambertian Depth - main loop");
			for (EID entity : solidView)
			{
				ZE_PERF_GUARD("Lambertian Depth - single loop item");
				ZE_DRAW_TAG_BEGIN(dev, cl, ("Mesh_" + std::to_string(static_cast<U64>(entity))).c_str(), PixelVal::Gray);

				const auto& transform = solidView.get<Data::TransformGlobal>(entity);

				Matrix m = Math::XMMatrixTranspose(Math::GetTransform(transform.Position, transform.Rotation, transform.Scale));
				Matrix mvp = viewProjection * m;
				Resource::DynamicBufferAlloc transformAlloc = {};
				if (Settings::ComputeMotionVectors())
				{
					const auto& transformPrev = Settings::DataBank.GetWorldData().get<Data::TransformPrevious>(entity);

					ModelTransformBufferMotion transformBuffer = {};
					Math::XMStoreFloat4x4(&transformBuffer.ModelTps, m);
					Math::XMStoreFloat4x4(&transformBuffer.ModelViewProjectionTps, mvp);
					Math::XMStoreFloat4x4(&transformBuffer.PrevModelViewProjectionTps,
						prevViewProjectionTps * Math::XMMatrixTranspose(Math::GetTransform(transformPrev.Position, transformPrev.Rotation, transformPrev.Scale)));

					ZE_EXPECT_RET_FAILED(transformAlloc, cbuffer.Alloc(dev, &transformBuffer, sizeof(ModelTransformBufferMotion)));
				}
				else
				{
					ModelTransformBuffer transformBuffer = {};
					Math::XMStoreFloat4x4(&transformBuffer.ModelTps, m);
					Math::XMStoreFloat4x4(&transformBuffer.ModelViewProjectionTps, mvp);

					ZE_EXPECT_RET_FAILED(transformAlloc, cbuffer.Alloc(dev, &transformBuffer, sizeof(ModelTransformBuffer)));
				}

				auto& transformInfo = solidView.get<InsideFrustumSolid>(entity);
				transformInfo.Transform = transformAlloc;
				cbuffer.Bind(cl, ctx, transformAlloc);

				auto& mesh = Settings::DataBank.GetAssetsData().get<Resource::Mesh>(solidView.get<Data::MeshID>(entity).ID);
				mesh.BindDecodeBuffer(cl, ctx);
				ctx.Reset();

				mesh.Draw(dev, cl);
				ZE_DRAW_TAG_END(dev, cl);
			}
			ZE_PERF_STOP();

			renderData.Buffers.EndRaster(cl);
			ZE_DRAW_TAG_END(dev, cl);
			ZE_PERF_STOP();

			// Sort by pipeline state
			ZE_PERF_START("Lambertian - solid material sort");
			Settings::DataBank.GetWorldData().sort<Data::MaterialID>([&](const auto& m1, const auto& m2) -> bool
				{
					const U8 state1 = Data::MaterialPBR::GetPipelineStateNumber(Settings::DataBank.GetAssetsData().get<Data::PBRFlags>(m1.ID));
					const U8 state2 = Data::MaterialPBR::GetPipelineStateNumber(Settings::DataBank.GetAssetsData().get<Data::PBRFlags>(m2.ID));
					return state1 < state2;
				});
			solidView.use<Data::MaterialID>();
			currentState = Data::MaterialPBR::GetPipelineStateNumber(Settings::DataBank.GetAssetsData().get<Data::PBRFlags>(solidView.get<Data::MaterialID>(solidView.front()).ID));
			ZE_PERF_STOP();

			// Solid pass
			ZE_PERF_START("Lambertian Solid");
			ZE_DRAW_TAG_BEGIN(dev, cl, "Lambertian Solid", Pixel(0xC2, 0xC5, 0xCC));
			if (data.MotionEnabled || data.ReactiveEnabled)
				renderData.Buffers.BeginRasterSparse(cl, &ids.Normal, ids.DepthStencil, 3 + data.MotionEnabled + data.ReactiveEnabled);
			else
				renderData.Buffers.BeginRaster<3>(cl, &ids.Normal, ids.DepthStencil, true);
			ctx.BindingSchema.SetGraphics(cl);
			data.StatesSolid[currentState].Bind(cl);

			ctx.SetFromEnd(1);
			renderData.BindRendererDynamicData(cl, ctx);
			renderData.SettingsBuffer.Bind(cl, ctx);
			ctx.Reset();

			ZE_PERF_START("Lambertian Solid - main loop");
			for (EID entity : solidView)
			{
				ZE_PERF_GUARD("Lambertian Solid - single loop item");
				ZE_DRAW_TAG_BEGIN(dev, cl, ("Mesh_" + std::to_string(static_cast<U64>(entity))).c_str(), Pixel(0xAD, 0xAD, 0xC9));

				cbuffer.Bind(cl, ctx, solidView.get<InsideFrustumSolid>(entity).Transform);

				auto& mesh = Settings::DataBank.GetAssetsData().get<Resource::Mesh>(solidView.get<Data::MeshID>(entity).ID);
				mesh.BindDecodeBuffer(cl, ctx);

				const Data::MaterialID material = solidView.get<Data::MaterialID>(entity);
				if (currentMaterial != material.ID)
				{
					currentMaterial = material.ID;

					const auto& buffers = Settings::DataBank.GetAssetsData().get<Data::MaterialBuffersPBR>(currentMaterial);
					buffers.BindBuffer(cl, ctx);
					buffers.BindTextures(cl, ctx);

					const U8 state = Data::MaterialPBR::GetPipelineStateNumber(Settings::DataBank.GetAssetsData().get<Data::PBRFlags>(currentMaterial));
					if (currentState != state)
					{
						currentState = state;
						data.StatesSolid[state].Bind(cl);
					}
				}
				ctx.Reset();

				mesh.Draw(dev, cl);
				ZE_DRAW_TAG_END(dev, cl);
			}
			ZE_PERF_STOP();

			renderData.Buffers.EndRaster(cl);
			ZE_DRAW_TAG_END(dev, cl);
			ZE_PERF_STOP();

			currentMaterial = INVALID_EID;
			currentState = UINT8_MAX;
		}

		// Transparent pass
		if (transparentView.begin() != transparentView.end())
		{
			ZE_PERF_GUARD("Lambertian - transparent present");
			renderingPerformed = true;

			ZE_PERF_START("Lambertian - transparent view sorting");
			Utils::ViewSortDescending(transparentView, cameraPos);
			ZE_PERF_STOP();

			ZE_PERF_START("Lambertian Transparent");
			ZE_DRAW_TAG_BEGIN(dev, cl, "Lambertian Transparent", Pixel(0xEC, 0xED, 0xEF));
			if (data.MotionEnabled || data.ReactiveEnabled)
				renderData.Buffers.BeginRasterSparse(cl, &ids.Normal, ids.DepthStencil, 3 + data.MotionEnabled + data.ReactiveEnabled);
			else
				renderData.Buffers.BeginRaster<3>(cl, &ids.Normal, ids.DepthStencil, true);
			ctx.BindingSchema.SetGraphics(cl);

			ctx.SetFromEnd(1);
			renderData.BindRendererDynamicData(cl, ctx);
			renderData.SettingsBuffer.Bind(cl, ctx);
			ctx.Reset();

			ZE_PERF_START("Lambertian Transparent - main loop");
			for (EID entity : transparentView)
			{
				ZE_PERF_GUARD("Lambertian Transparent - single loop item");
				ZE_DRAW_TAG_BEGIN(dev, cl, ("Mesh_" + std::to_string(static_cast<U64>(entity))).c_str(), Pixel(0xD6, 0xD6, 0xE4));

				const auto& transform = transparentView.get<Data::TransformGlobal>(entity);

				Matrix m = Math::XMMatrixTranspose(Math::GetTransform(transform.Position, transform.Rotation, transform.Scale));
				Matrix mvp = viewProjection * m;
				if (Settings::ComputeMotionVectors())
				{
					const auto& transformPrev = Settings::DataBank.GetWorldData().get<Data::TransformPrevious>(entity);

					ModelTransformBufferMotion transformBuffer = {};
					Math::XMStoreFloat4x4(&transformBuffer.ModelTps, m);
					Math::XMStoreFloat4x4(&transformBuffer.ModelViewProjectionTps, mvp);
					Math::XMStoreFloat4x4(&transformBuffer.PrevModelViewProjectionTps,
						prevViewProjectionTps * Math::XMMatrixTranspose(Math::GetTransform(transformPrev.Position, transformPrev.Rotation, transformPrev.Scale)));

					ZE_CODE_RET_FAILED_EXPECT(cbuffer.AllocBind(dev, cl, ctx, &transformBuffer, sizeof(ModelTransformBufferMotion)));
				}
				else
				{
					ModelTransformBuffer transformBuffer = {};
					Math::XMStoreFloat4x4(&transformBuffer.ModelTps, m);
					Math::XMStoreFloat4x4(&transformBuffer.ModelViewProjectionTps, mvp);

					ZE_CODE_RET_FAILED_EXPECT(cbuffer.AllocBind(dev, cl, ctx, &transformBuffer, sizeof(ModelTransformBuffer)));
				}

				auto& mesh = Settings::DataBank.GetAssetsData().get<Resource::Mesh>(transparentView.get<Data::MeshID>(entity).ID);
				mesh.BindDecodeBuffer(cl, ctx);

				const Data::MaterialID material = transparentView.get<Data::MaterialID>(entity);
				if (currentMaterial != material.ID)
				{
					currentMaterial = material.ID;

					const auto& buffers = Settings::DataBank.GetAssetsData().get<Data::MaterialBuffersPBR>(material.ID);
					buffers.BindBuffer(cl, ctx);
					buffers.BindTextures(cl, ctx);

					const U8 state = Data::MaterialPBR::GetPipelineStateNumber(Settings::DataBank.GetAssetsData().get<Data::PBRFlags>(currentMaterial));
					if (currentState != state)
					{
						currentState = state;
						data.StatesTransparent[state].Bind(cl);
					}
				}
				ctx.Reset();

				mesh.Draw(dev, cl);
				ZE_DRAW_TAG_END(dev, cl);
			}
			ZE_PERF_STOP();

			renderData.Buffers.EndRaster(cl);
			ZE_DRAW_TAG_END(dev, cl);
			ZE_PERF_STOP();
		}

		ZE_PERF_START("Lambertian - visibility clear");
		// Remove current visibility
		Settings::DataBank.GetWorldData().clear<InsideFrustumSolid, InsideFrustumNotSolid>();
		ZE_PERF_STOP();
		return renderingPerformed;
	}
}