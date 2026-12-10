#pragma once
#include "Device.h"
#include "SoundGroup.h"

namespace ZE::SFX
{
	class Audio final
	{
		Device device;
		std::vector<SoundGroup> soundGroups;
		std::unordered_map<U32, std::string_view> groupNames;

	public:
		Audio() = default;
		ZE_CLASS_MOVE(Audio);
		~Audio() = default;

		static Expected<Audio> Create(U32 sampleRate = 0) noexcept;

		constexpr Device& GetDevice() noexcept { return device; }
		constexpr std::vector<SoundGroup>& GetSoundGroups() noexcept { return soundGroups; }
		constexpr void AddGroupName(U32 groupIndex, std::string_view name) noexcept { ZE_ASSERT(!groupNames.contains(groupIndex), "Name already specified for this index!"); groupNames.emplace(groupIndex, name); }
		constexpr void RemoveGroupName(U32 groupIndex) noexcept { ZE_ASSERT(groupNames.contains(groupIndex), "Sound group without a name already!"); groupNames.erase(groupIndex); }

		Status ShowDebugUI() noexcept;
	};
}