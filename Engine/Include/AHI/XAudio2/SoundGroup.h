#pragma once
#include "SFX/Device.h"

namespace ZE::SFX
{
	class SoundGroup;
}
namespace ZE::AHI::XAudio2
{
	class SoundGroup final
	{
		Ptr<IXAudio2SubmixVoice> submixVoice;
		U32 processingStage = 0;

	public:
		SoundGroup() = default;
		ZE_CLASS_MOVE(SoundGroup);
		~SoundGroup() = default;

		static Expected<SoundGroup> Create(SFX::Device& dev, U32 sampleRate, const SFX::SoundGroup* outputGroup) noexcept;

		Status SetVolume(float decibels, bool atomic) noexcept { return ZE_XA2_ERROR(submixVoice->SetVolume(GetVolumeLevel(decibels), atomic ? DEFERRED_OPERATION_SET : XAUDIO2_COMMIT_NOW)); }

		float GetVolume() noexcept;

		// Audio API Internal

		constexpr IXAudio2SubmixVoice* GetVoice() const noexcept { return submixVoice; }
		constexpr U32 GetStage() const noexcept { return processingStage; }
	};
}