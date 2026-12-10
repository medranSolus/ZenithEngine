#include "SFX/Audio.h"
#include "GUI/DearImGui.h"

namespace ZE::SFX
{
	Expected<Audio> Audio::Create(U32 sampleRate) noexcept
	{
		Audio sfx;
		ZE_EXPECT_RET_FAILED(sfx.device, Device::Create(sampleRate));
		return sfx;
	}

	Status Audio::ShowDebugUI() noexcept
	{
		float decibelsGain = device.GetVolume();
		if (GUI::InputClamp(-60.0f, FLT_MAX, decibelsGain,
			ImGui::InputFloat("Master volume [dB]", &decibelsGain, 1.0f, 10.0f, "%.2f")))
		{
			ZE_CODE_RET_FAILED(device.SetVolume(decibelsGain));
		}
		if (ImGui::IsItemHovered())
			ImGui::SetTooltip("Represents the gain change relative to the original sound level");

		std::string groupName;
		for (U32 i = 0; auto& group : soundGroups)
		{
			// Resolve name
			std::string_view label;
			if (groupNames.contains(i))
				label = groupNames.at(i);
			else
			{
				groupName = "Group " + std::to_string(i);
				label = groupName;
			}

			decibelsGain = group.GetVolume();
			if (GUI::InputClamp(-60.0f, FLT_MAX, decibelsGain,
				ImGui::InputFloat(label.data(), &decibelsGain, 1.0f, 10.0f, "%.2f")))
			{
				ZE_CODE_RET_FAILED(group.SetVolume(decibelsGain));
			}
			++i;
		}
		return {};
	}
}