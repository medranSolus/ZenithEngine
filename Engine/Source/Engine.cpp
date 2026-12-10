#include "Engine.h"
#include "Data/Transform.h"

namespace ZE
{
	Expected<bool> Engine::UploadSync()
	{
		GFX::Device& dev = graphics.GetDevice();
		GFX::CommandList& mainList = graphics.GetMainList();
		DiskStatusHandle diskStatus = {};
		ZE_EXPECT_RET_FAILED(diskStatus, assets.GetDisk().SetGPUUploadWaitPoint());
		assets.GetDisk().StartUploadGPU();

		ZE_PERF_GUARD("Update upload data status");
		const bool gpuWorkPending = assets.GetDisk().IsGPUWorkPending(diskStatus);
		if (gpuWorkPending)
		{
			ZE_CODE_RET_FAILED_EXPECT(mainList.Open(dev));
		}

		ZE_CODE_RET_FAILED_EXPECT(assets.GetDisk().WaitForUploadGPU(dev, mainList, diskStatus));
		flags[ExecuteUploadSync] = false;

		if (gpuWorkPending)
		{
			ZE_CODE_RET_FAILED_EXPECT(mainList.Close(dev));
		}
		return gpuWorkPending;
	}

	Status Engine::Init(const EngineParams& params) noexcept
	{
		bool newReplacementStatus = false;
		Allocator::CheckNewReplacement(newReplacementStatus);
		flags[Flags::NewReplacementActive] = newReplacementStatus;
		if (!newReplacementStatus)
		{
			ZE_BREAK();
			Logger::Warning("Failed to replace operator new with custom implementation!");
		}

		flags[Flags::Initialized] = true;
		ZE_PERF_CONFIGURE(SetSingleLineLogEntry, params.SingleLinePerfEntry);

		ZE_EXPECT_RET_FAILED_CODE(window, Window::MainWindow::Create(params.WindowName ? params.WindowName : Settings::GetAppName(), params.Width, params.Height));
		Settings::DisplaySize = { window.GetWidth(), window.GetHeight() };

		// GFX::Pipeline::IsBackbufferSRVInRenderGraph<GFX::Pipeline::RendererPBR>::VALUE);
		ZE_EXPECT_RET_FAILED_CODE(graphics, GFX::Graphics::Create(window, params.GraphicsDescriptorPoolSize, true));
		GFX::Device& dev = graphics.GetDevice();
		Settings::GfxConfig.ResetDevice(dev);
		Settings::GfxConfig.UpdateMonitor(dev.GetDisplayProperties(window));
		Settings::RenderSize = GFX::CalculateRenderSize(dev, Settings::DisplaySize, Settings::GfxConfig.GetCurrentUpscaler(), UINT32_MAX);

		ZE_EXPECT_RET_FAILED_CODE(assets, Data::AssetsStreamer::Create(dev, params.VertexLayout));
		ZE_EXPECT_RET_FAILED_CODE(audioDev, SFX::Device::Create());

		if (params.CustomRendererDesc)
		{
			ZE_ASSERT(params.CustomRendererDesc, "Custom renderer desc is not provided!");
			ZE_CODE_RET_FAILED(graphBuilder.LoadConfig(dev, *params.CustomRendererDesc));
		}
		else
		{
			ZE_CODE_RET_FAILED(graphBuilder.LoadConfig(dev, GFX::Pipeline::CoreRenderer::GetDesc(params.CoreRendererParams)));
		}
		ZE_CODE_RET_FAILED(graphBuilder.ComputeGraph(dev));
		ZE_CODE_RET_FAILED(graphBuilder.FinalizeGraph(dev, graphics.GetSwapChain(), assets, renderGraph));

		// Transform buffers: https://www.gamedev.net/forums/topic/708811-d3d12-best-approach-to-manage-constant-buffer-for-the-frame/5434325/
		// Check for optimization UB code: https://github.com/xiw/stack/
		prevTime = Perf::Get().GetNow();
		// https://www.a23d.co/blog/different-maps-in-pbr-textures
		// https://help.poliigon.com/en/articles/1712652-texture-maps-explained
		// https://stackoverflow.com/questions/48494389/how-does-this-code-sample-from-a-spherical-map

		// Scenes:
		// Intel Sponza - https://www.intel.com/content/www/us/en/developer/topic-technology/graphics-research/samples.html
		// PBRT - https://pbrt.org/scenes-v3
		// Benedikt - https://benedikt-bitterli.me/resources/
		// NVidia - https://developer.nvidia.com/orca
		// OBJ Sponza - https://www.alexandre-pestana.com/pbr-textures-sponza/

		/*
		Frontend of resource managment done in AssetsStreamer
		  - finish saving of resource packs (retrieval of GPU data + saving to disk + compression)
		  - display window for managing resource packs and inspecting details about them + resources inside

		Backend of resource managment is DiskManager, request is created for upload to GPU, after succesful upload resource location is changed to GPU
		  - what if resource if freed before upload finishes? Have to postpone (delete queue till resource is not access anyway)
		  - separate queue for textures when handling their post upload setup steps

		Processing of resources have to be updated to account for their current location. It's impossible to use resource that is still being uploaded. For now sufficient enough should be to call wait
		till all resources are uploaded onto GPU and when new RenderGraph system will be enrolled then proper handling will be introduced (don't display model when data is missing).

		Need to create some form of connection between entities and meshes based on names that will be resolved after loading to memory. Single entity will need to have names of Material and Mesh saved along
		for correct identification later (can be removed after resource is loaded into memory and restored again after removing resource). For that custom scene format will be needed too for saving things like position, etc. (SceneManager).
		Also move object creation functions to SceneManager to not bloat demo app and for later reuse.

		Proper error handling with pop-ups when anything from above fails, try to remove as many possible sources of exceptions as possible. Prioritize especially in DiskManager continuity of execution with reporting error than shutdown.
		If resource failed to upload or something then mark it as on disk/memory and log it accordingly + maybe pop-up.

		MIP generation:
		  - textures after uploading to GPU can have MIP map generation performed (maybe use SPD with technique provided above in links on async compute) as additional step to be triggered in editor
			(but in theory we could use them with worse performance and quality till mip levels are computed, so maybe better to create second resource
			that will be used during computations of MIPs while first one will only have single MIP level and after that switch will happen in the background and single level texture will be deleted)
		  - alpha test: https://asawicki.info/articles/alpha_test.php5
		  - (texture prepare) remap alpha values to following formula: max(alpha, alpha * 1/3 + shader_clamp_value * 2/3). Shader clamping value to be changed to 0.5 for tests
		  - (texture prepare) apply Dilation or Solidify filter to change object edges in texture
		  - different types of filters during mip map generation, ex. https://en.wikipedia.org/wiki/Kaiser_window
		  - check out https://research.nvidia.com/publication/2017-02_hashed-alpha-testing, http://www.ludicon.com/castano/blog/articles/computing-alpha-mipmaps/
		  - bigger concern, maybe create offline module to handle creation of mipmaps since they can be computed manually by artist?
		*/
		return {};
	}

	Engine::~Engine()
	{
		if (flags[Flags::Initialized])
		{
			// Wait till all GPU operations are done
			Status stat = graphics.GetDevice().FlushGPU();
			if (stat)
			{
				ZE_CODE_ERROR(stat, "Failed to flush GPU before shutdown, trying to wait for 2 seconds!");
				try
				{
					std::this_thread::sleep_for(std::chrono::seconds(2));
				}
				catch (std::exception& e)
				{
					Logger::Error("Failed to wait for GPU flush during shutdown, GPU resources might not be properly released! Exception details: " + std::string(e.what()));
				}
			}
			Settings::GetThreadPool().Stop();
			Settings::DataBank.ClearStorage();
		}
	}

	Status Engine::Start(EID camera) noexcept
	{
		GFX::Device& dev = graphics.GetDevice();
		GFX::CommandList& mainList = graphics.GetMainList();

		auto exp = UploadSync();
		if (!exp)
		{
			ZE_CODE_RET_FAILED(exp.error());
		}
		renderGraph.SetCamera(camera);
		renderGraph.UpdateFrameData(dev);
		bool gpuWorkNeeded = false;
		ZE_EXPECT_RET_FAILED_CODE(gpuWorkNeeded, graphBuilder.ExecuteStartupPasses(dev, mainList, renderGraph));
		if (gpuWorkNeeded || *exp)
			dev.ExecuteMain(mainList);

		// In case there has been data loading before start
		Settings::DataBank.MergeLoadedData();

		// Frame 0 is special frame used only for any initialization of graph resources
		Settings::AdvanceFrame();
		prevTime = Perf::Get().GetNow();
		return {};
	}

	Status Engine::ShowDebugUI() noexcept
	{
		if (Settings::GfxConfig.IsActiveImGui())
		{
			if (ImGui::BeginChild("##engine_settings"))
			{
				if (ImGui::CollapsingHeader("Engine info"))
				{
					ImGui::Text(Settings::ENGINE_DISPLAY_NAME);
					ImGui::Text("Version:"); ImGui::SameLine(); ImGui::Text(Settings::ENGINE_VERSION_STR);
					ImGui::Text("UUID:"); ImGui::SameLine(); ImGui::Text(Settings::ENGINE_UUID);

					ImGui::Text("Current RHI:"); ImGui::SameLine();
					switch (Settings::GetGfxApi())
					{
					default:
						ZE_ENUM_UNHANDLED();
					case GfxApiType::None:
					{
						ImGui::Text("No GFX");
						break;
					}
					case GfxApiType::DX11:
					{
						ImGui::Text("DirectX 11");
						break;
					}
					case GfxApiType::DX12:
					{
						ImGui::Text("DirectX 12");
						break;
					}
					case GfxApiType::OpenGL:
					{
						ImGui::Text("OpenGL");
						break;
					}
					case GfxApiType::Vulkan:
					{
						ImGui::Text("Vulkan");
						break;
					}
					}

					ImGui::Text("Current AHI:"); ImGui::SameLine();
					switch (Settings::GetAudioApi())
					{
					default:
						ZE_ENUM_UNHANDLED();
					case AudioApiType::None:
					{
						ImGui::Text("No SFX");
						break;
					}
					case AudioApiType::OpenAL:
					{
						ImGui::Text("OpenAL");
						break;
					}
					case AudioApiType::XAudio2:
					{
						ImGui::Text("XAudio2");
						break;
					}
					}
					ImGui::NewLine();
				}

				if (ImGui::CollapsingHeader("Performance"))
				{
					ImGui::Text("FPS: %.2f", ImGui::GetIO().Framerate);
#if _ZE_MODE_PROFILE
					ImGui::Text("Built-in profiling active"); ImGui::SameLine();
					if (ImGui::Button("Save"))
					{
						ZE_PERF_SAVE();
						flags[Flags::FlushPerfData] = true;
					}
#else
					ImGui::Text("Built-in profiling inactive");
#endif
#ifdef USE_PIX
					if (Settings::GetGfxApi() == GfxApiType::DX12)
					{
						ImGui::BeginDisabled(!Settings::GfxConfig.IsActivePIX());
						if (ImGui::Button("PIX capture"))
							flags[Flags::PixCapture] = true;
						if (ImGui::IsItemHovered())
							ImGui::SetTooltip("Perform GPU capture and save it to file \"capture.wpix\". DX12 only.");
						ImGui::EndDisabled();
					}
#endif
					ImGui::NewLine();
				}

				if (ImGui::CollapsingHeader("Audio"))
				{
					float decibelsGain = audioDev.GetVolume();
					if (GUI::InputClamp(-60.0f, FLT_MAX, decibelsGain,
						ImGui::InputFloat("Master volume [dB]", &decibelsGain, 1.0f, 10.0f, "%.2f")))
					{
						ZE_CODE_RET_FAILED(audioDev.SetVolume(decibelsGain));
					}
					if (ImGui::IsItemHovered())
						ImGui::SetTooltip("Represents the gain change relative to the original sound level");
					ImGui::NewLine();
				}

				if (ImGui::CollapsingHeader("Effects"))
				{
					constexpr std::array<const char*, 4> AO_LEVELS = { "No AO", "XeGTAO", "CACAO", "HBAO+" };
					if (ImGui::BeginCombo("Ambient Occlusion", AO_LEVELS.at(static_cast<U8>(Settings::GfxConfig.GetCurrentAO()))))
					{
						for (GFX::AOType i = GFX::AOType::None; const char* level : AO_LEVELS)
						{
							if (Settings::GfxConfig.IsAOTypeSupported(i))
							{
								const bool selected = i == Settings::GfxConfig.GetCurrentAO();
							if (ImGui::Selectable(level, selected))
									Settings::GfxConfig.SetAO(i);
							if (selected)
								ImGui::SetItemDefaultFocus();
							}
							i = static_cast<GFX::AOType>(static_cast<U8>(i) + 1);
						}
						ImGui::EndCombo();
					}

					constexpr std::array<const char*, 8> UPSCALE_LEVELS = { "None", "FSR 1", "FSR 2", "FSR 3", "Ffx Api FSR", "XeSS", "NIS", "DLSS" };
					if (ImGui::BeginCombo("Upscaling", UPSCALE_LEVELS.at(static_cast<U8>(Settings::GfxConfig.GetCurrentUpscaler()))))
					{
						for (GFX::UpscalerType i = GFX::UpscalerType::None; const char* level : UPSCALE_LEVELS)
						{
							if (Settings::GfxConfig.IsUpscalerTypeSupported(i))
							{
								const bool selected = i == Settings::GfxConfig.GetCurrentUpscaler();
								if (ImGui::Selectable(level, selected))
									Settings::GfxConfig.SetUpscaler(i);
								if (selected)
									ImGui::SetItemDefaultFocus();
							}
							i = static_cast<GFX::UpscalerType>(static_cast<U8>(i) + 1);
						}
						ImGui::EndCombo();
					}

					constexpr std::array<const char*, 16> TONEMAP_LEVELS =
					{
						"None", "Exposure", "Reinhard", "Reinhard Extended", "Reinhard Luma",
						"Reinhard Luma (Jodie)", "Reinhard Luma (White Preservation)", "RomBinDaHouse",
						"Filmic (Hable's)", "Filmic (AMD's VDR)", "ACES", "ACES (Nautilus)", "AgX", "Khronos PBR Neutral",
						"Gran Turismo 7", "LPM"
					};
					if (ImGui::BeginCombo("Tonemapper", TONEMAP_LEVELS.at(static_cast<U8>(Settings::GfxConfig.GetCurrentTonemapper()))))
					{
						for (GFX::TonemapperType i = GFX::TonemapperType::None; const char* level : TONEMAP_LEVELS)
						{
							const bool selected = i == Settings::GfxConfig.GetCurrentTonemapper();
							if (ImGui::Selectable(level, selected))
								Settings::GfxConfig.SetTonemapper(i);
							if (selected)
								ImGui::SetItemDefaultFocus();
							i = static_cast<GFX::TonemapperType>(static_cast<U8>(i) + 1);
						}
						ImGui::EndCombo();
					}

					ImGui::Columns(2, "##effects_box", false);
					{
						ImGui::BeginDisabled(!Settings::GfxConfig.GetDeviceCaps().Support.SSSR);
						bool sssr = Settings::GfxConfig.IsActiveSSSR();
					ImGui::Checkbox("SSSR##enable", &sssr);
						Settings::GfxConfig.SetSSSR(sssr);
					ImGui::EndDisabled();

						bool lensEffect = Settings::GfxConfig.IsActiveLensEffect();
						ImGui::Checkbox("Lens Effect##enable", &lensEffect);
						Settings::GfxConfig.SetLensEffect(lensEffect);
#if !_ZE_MODE_RELEASE
						bool debugView = Settings::GfxConfig.IsActiveDebugView();
						ImGui::Checkbox("Debug view##enable", &debugView);
						Settings::GfxConfig.SetDebugView(debugView);
#endif
					}
					ImGui::NextColumn();
					{
						ImGui::BeginDisabled(!Settings::GfxConfig.GetDeviceCaps().Support.DOF);
						bool dof = Settings::GfxConfig.IsActiveDOF();
						ImGui::Checkbox("Depth of Field##enable", &dof);
						Settings::GfxConfig.SetDOF(dof);
						ImGui::EndDisabled();

						bool ibl = Settings::GfxConfig.IsActiveIBL();
						ImGui::Checkbox("Use IBL", &ibl);
						Settings::GfxConfig.SetIBL(ibl);
					}
					ImGui::Columns(1);
					ImGui::NewLine();
				}

				if (ImGui::CollapsingHeader("Render pass options"))
				{
					ImGui::BeginChild("##renderer_options", {}, ImGuiChildFlags_AlwaysUseWindowPadding);
				ZE_EXPECT_RET_FAILED_CODE(flags[ExecuteUploadSync], graphBuilder.ShowCurrentPassesDebugUI(graphics.GetDevice(), assets, renderGraph));
					ImGui::EndChild();
					ImGui::NewLine();
				}
			}
			ImGui::EndChild();
		}
		return {};
	}

	Expected<double> Engine::BeginFrame(double deltaTime, U64 maxUpdateSteps) noexcept
	{
#ifdef USE_PIX
		if (flags[Flags::PixCapture])
		{
			if (Settings::GetGfxApi() == GfxApiType::DX12)
			{
				Status stat = graphics.GetDevice().FlushGPU();
				if (stat)
				{
					ZE_CODE_WARNING(stat, "Failed to flush GPU execution for PIX capture!");
				}
				HRESULT hr = PIXSetTargetWindow(window.GetHandle());
				if (FAILED(hr))
				{
					ZE_CODE_WARNING(ZE_WIN_ERROR(hr), "Failed to set PIX target window!");
				}

				PIXCaptureParameters params = {};
				params.GpuCaptureParameters.FileName = L"Logs/capture.wpix";
				hr = PIXBeginCapture2(PIX_CAPTURE_GPU, &params);
				if (FAILED(hr))
				{
					ZE_CODE_ERROR(ZE_WIN_ERROR(hr), "Failed to begin PIX capture!");
				}
				else
					flags[Flags::PixCaptureInProgress] = true;
			}
			flags[Flags::PixCapture] = false;
		}
#endif

		ZE_PERF_START("Frame");

		double currentTime = Perf::Get().GetNow();
		double frameTime = currentTime - prevTime;
		prevTime = currentTime;
		Settings::FrameTime = frameTime;

		double maxFrameTime = deltaTime * Utils::SafeCast<double>(maxUpdateSteps);
		if (frameTime > maxFrameTime)
			frameTime = maxFrameTime;

		if (Settings::GfxConfig.IsActiveImGui())
		{
			imgui.StartFrame(window);
			ZE_CODE_RET_FAILED_EXPECT(assets.ShowWindow(graphics.GetDevice()));
		}
		assets.GetDisk().StartUploadGPU();
		return frameTime;
	}

	Status Engine::EndFrame() noexcept
	{
		GFX::Device& dev = graphics.GetDevice();
		GFX::CommandList& mainList = graphics.GetMainList();

		if (window.IsMonitorChanged())
		{
			Settings::GfxConfig.UpdateMonitor(dev.GetDisplayProperties(window));
			window.ProcessMonitorChange();
		}

		if (Settings::GfxConfig.IsActiveImGui())
			imgui.EndFrame();
		ZE_CODE_RET_FAILED(graphics.WaitForFrame());

		// Need to create proper ImGui context in render graph rebuild before it will be possible to run it
		bool imguiDryRun = false;
		if (flags[Flags::SwitchImGui] && !Settings::GfxConfig.IsActiveImGui())
		{
			flags[Flags::SwitchImGui] = false;
			Settings::GfxConfig.SetImGui(true);
			imguiDryRun = true;
		}
		// Update of render graph and it's data
		bool uploadedNeeded = false;
		Status result = graphBuilder.UpdatePassConfiguration(dev, mainList, assets, renderGraph, uploadedNeeded);
		if (result)
		{
			ZE_CODE_ERROR(result, "Error performing update on a render graph!");
			return result;
		}
		renderGraph.UpdateFrameData(dev);

		// Get proper ImGui data ready since it was just enabled
		if (imguiDryRun)
		{
			imgui.StartFrame(window);
			imgui.EndFrame();
		}

		if (uploadedNeeded || flags[ExecuteUploadSync])
		{
			// If any async passes has been processed then sync for initialization of resources
			bool gpuWorkRecorded = false;
			ZE_EXPECT_RET_FAILED_CODE(gpuWorkRecorded, UploadSync());
			if (gpuWorkRecorded && renderGraph.IsAsyncPresent())
			{
				dev.ExecuteMain(mainList);
				U64 fence = 0;
				ZE_EXPECT_RET_FAILED_CODE(fence, dev.SetMainFence());
				ZE_CODE_RET_FAILED(dev.WaitComputeFromMain(fence));
			}
		}

		// Add or remove missing transform components
		auto& worldData = Settings::DataBank.GetWorldData();
		if (Settings::ComputeMotionVectors())
		{
			if (!worldData.all_of<Data::TransformPrevious>(renderGraph.GetCurrentCamera()))
			{
				for (EID id : worldData.view<Data::TransformGlobal>())
					worldData.emplace_or_replace<Data::TransformPrevious>(id, worldData.get<Data::TransformGlobal>(id));
			}
		}
		else if (worldData.all_of<Data::TransformPrevious>(renderGraph.GetCurrentCamera()))
			worldData.clear<Data::TransformPrevious>();

		ZE_CODE_RET_FAILED(renderGraph.Execute(graphics));

		if (flags[Flags::SwitchImGui] && Settings::GfxConfig.IsActiveImGui())
		{
			flags[Flags::SwitchImGui] = false;
			Settings::GfxConfig.SetImGui(false);
		}

		// Move all current transforms to previous state
		if (Settings::ComputeMotionVectors())
		{
			for (EID id : worldData.view<Data::TransformGlobal>())
				static_cast<Data::TransformGlobal&>(worldData.get<Data::TransformPrevious>(id)) = worldData.get<Data::TransformGlobal>(id);
		}

		// Move all uploaded data from loading storage to proper storage
		Settings::DataBank.MergeLoadedData();

		ZE_CODE_RET_FAILED(graphics.Present());

		// Frame marker
		ZE_PERF_STOP();

#if _ZE_MODE_PROFILE
		if (flags[Flags::FlushPerfData])
		{
			ZE_PERF_FLUSH();
			flags[Flags::FlushPerfData] = false;
		}
#endif

#ifdef USE_PIX
		if (flags[Flags::PixCaptureInProgress])
		{
			HRESULT hr = PIXEndCapture(false);
			if (FAILED(hr))
			{
				ZE_CODE_ERROR(ZE_WIN_ERROR(hr), "Failed to end PIX capture!");
			}
			flags[Flags::PixCaptureInProgress] = false;
		}
#endif
		return {};
	}
}