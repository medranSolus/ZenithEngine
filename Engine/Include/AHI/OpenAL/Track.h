#pragma once
#include "SFX/AudioBuffer.h"
#include "SFX/SoundGroup.h"

namespace ZE::AHI::OpenAL
{
	class Track final
	{
		Move<ALuint, UINT_MAX> buffer;
		Move<ALuint, UINT_MAX> source;
		std::shared_ptr<U8[]> audioData;

	public:
		Track() = default;
		ZE_CLASS_MOVE(Track);
		~Track();

		static Expected<Track> Create(SFX::Device& dev, const SFX::AudioBuffer& data, const SFX::SoundGroup* group) noexcept;

		float GetVolume() noexcept { float gain = 0.0f; alGetSourcef(source, AL_GAIN, &gain); return GetDecibelsLevel(gain); }
		float GetPitch() noexcept { float pitch = 0.0f; alGetSourcef(source, AL_PITCH, &pitch); return GetSemitonesLevel(pitch); }

		Status SetVolume(float decibels, bool atomic) noexcept { alSourcef(source, AL_GAIN, GetGainLevel(decibels)); ZE_AL_RET_FAILED(); return {}; }
		Status SetPitch(float semitones, bool atomic) noexcept { alSourcef(source, AL_PITCH, GetPitchLevel(semitones)); ZE_AL_RET_FAILED(); return {}; }

		Status Resume() noexcept { return ResumePlayback(source); }
		Status Pause() noexcept { alSourcePause(source); ZE_AL_RET_FAILED(); return {}; }

		Status Play(U32 loopCount) noexcept;
		Status Stop() noexcept;
	};
}