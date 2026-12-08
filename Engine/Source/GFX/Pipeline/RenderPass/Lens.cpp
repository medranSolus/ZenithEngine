#include "GFX/Pipeline/RenderPass/Lens.h"
#include "GFX/External/Error.h"
#include "GFX/External/FfxBackendInterface.h"
#include "GUI/DearImGui.h"

namespace ZE::GFX::Pipeline::RenderPass::Lens
{
	ExecuteData::~ExecuteData()
	{
		if (Initialized)
		{
			ZE_FFX_CHECK(ffxLensContextDestroy(&Ctx), "Error destroying Lens context!");
		}
	}

	static Expected<UpdateOperation> Update(Device& dev, RendererPassBuildData& buildData, PassExecuteData* passData, const std::vector<PixelFormat>& formats) noexcept
	{
		ZE_ASSERT(formats.size() == 1, "Incorrect size for Lens initialization formats!");
		return Update(dev, buildData, *static_cast<ExecuteData*>(passData), formats.front());
	}

	static ExpectedPassExecuteData Initialize(Device& dev, RendererPassBuildData& buildData, const std::vector<PixelFormat>& formats, PassInitData* initData) noexcept
	{
		ZE_ASSERT(formats.size() == 1, "Incorrect size for Lens initialization formats!");
		return Initialize(dev, buildData, formats.front());
	}

	PassDesc GetDesc(PixelFormat output) noexcept
	{
		PassDesc desc{ Base(CorePassType::Lens) };
		desc.InitializeFormats.emplace_back(output);
		desc.Init = Initialize;
		desc.Evaluate = Evaluate;
		desc.Execute = Execute;
		desc.Update = Update;
		desc.DebugUI = DebugUI;
		return desc;
	}

	Expected<UpdateOperation> Update(Device& dev, RendererPassBuildData& buildData, ExecuteData& passData, PixelFormat output) noexcept
	{
		if (passData.OutputFormat != output || passData.Update)
		{
			if (passData.Initialized)
			{
				ZE_FFX_LOG_RET_FAILED_EXPECT(ffxLensContextDestroy(&passData.Ctx), "Error destroying Lens context!");
				passData.Initialized = false;
			}
			passData.OutputFormat = output;
			passData.Update = false;

			FfxLensContextDescription dofDesc = {};
			if (passData.HalfPrecision)
			{
				dofDesc.flags = FFX_LENS_MATH_PACKED;
				dofDesc.floatPrecision = FFX_LENS_FLOAT_PRECISION_16BIT;
			}
			else
			{
				dofDesc.flags = FFX_LENS_MATH_NONPACKED;
				dofDesc.floatPrecision = FFX_LENS_FLOAT_PRECISION_32BIT;
			}
			dofDesc.outputFormat = External::FFX::GetSurfaceFormat(output);
			dofDesc.backendInterface = buildData.FfxInterface;
			ZE_FFX_LOG_RET_FAILED_EXPECT(ffxLensContextCreate(&passData.Ctx, &dofDesc), "Error creating Lens context!");
			passData.Initialized = true;

			return UpdateOperation::InternalOnly;
		}
		return UpdateOperation::NoUpdate;
	}

	ExpectedPassExecuteData Initialize(Device& dev, RendererPassBuildData& buildData, PixelFormat output) noexcept
	{
		auto passData = std::make_shared<ExecuteData>();

		auto operation = Update(dev, buildData, *passData, output);
		if (!operation)
			return std::unexpected(operation.error());
		return passData;
	}

	Expected<bool> Execute(Device& dev, CommandList& cl, RendererPassExecuteData& renderData, PassData& passData) noexcept
	{
		ZE_PERF_GUARD("Lens");

		Resources ids = *reinterpret_cast<Resources*>(passData.Resources.get());
		ExecuteData& data = *static_cast<ExecuteData*>(passData.ExecData.get());
		const UInt2 rtSize = renderData.Buffers.GetDimmensions(ids.Color);

		ZE_DRAW_TAG_BEGIN(dev, cl, "Lens", Pixel(0x8B, 0x00, 0x8B));

		FfxLensDispatchDescription desc = {};
		desc.commandList = External::FFX::GetCommandList(cl);
		desc.resource = External::FFX::GetResource(renderData.Buffers, ids.Color, FFX_RESOURCE_STATE_COMPUTE_READ);
		desc.resourceOutput = External::FFX::GetResource(renderData.Buffers, ids.Output, FFX_RESOURCE_STATE_UNORDERED_ACCESS);
		desc.renderSize = { rtSize.X, rtSize.Y };
		desc.grainScale = data.GrainScale;
		desc.grainAmount = data.GrainAmount;

		data.SeedTime += Settings::FrameTime;
		if (data.SeedTime >= data.SeedUpdateRate)
		{
			++data.GrainSeed;
			data.SeedTime -= data.SeedUpdateRate;
		}
		desc.grainSeed = data.GrainSeed;

		desc.chromAb = data.ChromaAberration;
		desc.vignette = data.Vignette;
		ZE_FFX_LOG_RET_FAILED_EXPECT(ffxLensContextDispatch(&data.Ctx, &desc), "Error performing Lens effect!");

		ZE_DRAW_TAG_END(dev, cl);
		return true;
	}

	void DebugUI(PassExecuteData* data) noexcept
	{
		if (ImGui::CollapsingHeader("Lens Effect"))
		{
			ExecuteData& execData = *static_cast<ExecuteData*>(data);

			ImGui::Text("Version " ZE_STRINGIFY_VERSION(ZE_DEPAREN(FFX_LENS_VERSION_MAJOR), ZE_DEPAREN(FFX_LENS_VERSION_MINOR), ZE_DEPAREN(FFX_LENS_VERSION_PATCH)));

			bool update = false;
			ImGui::Columns(2, "##lens_options", false);
			{
				ImGui::Text("Grain scale");
				ImGui::SetNextItemWidth(-1.0f);
				GUI::InputClamp(0.01f, 20.0f, execData.GrainScale,
					ImGui::InputFloat("##lens_grain_scale", &execData.GrainScale, 0.01f, 0.1f, "%.2f"));
				if (ImGui::IsItemHovered())
					ImGui::SetTooltip("Artistic tweaking constant for grain scale");

				ImGui::Text("Chromatic aberration");
				ImGui::SetNextItemWidth(-1.0f);
				GUI::InputClamp(0.0f, 20.0f, execData.ChromaAberration,
					ImGui::InputFloat("##lens_chroma_ab", &execData.ChromaAberration, 0.01f, 1.0f, "%.2f"));
				if (ImGui::IsItemHovered())
					ImGui::SetTooltip("Artistic tweaking constant for chromatic aberration intensity");

				ImGui::Text("Seed update rate");
				ImGui::SetNextItemWidth(-1.0f);
				GUI::InputClamp(0.001, DBL_MAX, execData.SeedUpdateRate,
					ImGui::InputDouble("##lens_seed_update_rate", &execData.SeedUpdateRate, 0.001, 0.01, "%.3f"));
				if (ImGui::IsItemHovered())
					ImGui::SetTooltip("Rate at which the grain seed is updated");
			}
			ImGui::NextColumn();
			{
				ImGui::Text("Grain amount");
				ImGui::SetNextItemWidth(-1.0f);
				update |= GUI::InputClamp(0.0f, 20.0f, execData.GrainAmount,
					ImGui::InputFloat("##lens_grain_amount", &execData.GrainAmount, 0.1f, 1.0f, "%.1f"));
				if (ImGui::IsItemHovered())
					ImGui::SetTooltip("Artistic tweaking constant for how intense the grain is");

				ImGui::Text("Vignette");
				ImGui::SetNextItemWidth(-1.0f);
				update |= GUI::InputClamp(0.0f, 2.0f, execData.Vignette,
					ImGui::InputFloat("##lens_vignette", &execData.Vignette, 0.01f, 0.1f, "%.2f"));
				if (ImGui::IsItemHovered())
					ImGui::SetTooltip("Artistic tweaking constant for vignette intensity");

				ImGui::NewLine();
				ImGui::SetNextItemWidth(-1.0f);
				bool half = execData.HalfPrecision;
				update |= ImGui::Checkbox("Use FP16##lens_half", &half);
				execData.Update = execData.HalfPrecision != half;
				execData.HalfPrecision = half;
			}
			ImGui::Columns(1);

			ImGui::NewLine();
		}
	}
}