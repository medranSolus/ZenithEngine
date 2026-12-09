#pragma once
#include "SFX/Device.h"

namespace ZE::SFX
{
	class SoundGroup;
}
namespace ZE::AHI::OpenAL
{
	class SoundGroup final
	{
		Move<ALuint, UINT_MAX> effectSlot;

	public:
		SoundGroup() = default;
		ZE_CLASS_MOVE(SoundGroup);
		~SoundGroup();

		static Expected<SoundGroup> Create(SFX::Device& dev, U32 sampleRate, const SFX::SoundGroup* outputGroup) noexcept;

		Status SetVolume(float decibels, bool atomic) noexcept { alAuxiliaryEffectSlotf(effectSlot, AL_EFFECTSLOT_GAIN, GetGainLevel(decibels)); ZE_AL_RET_FAILED(); return {}; }

		// Audio API Internal

		constexpr ALuint GetEffectSlot() const noexcept { return effectSlot; }
	};
}