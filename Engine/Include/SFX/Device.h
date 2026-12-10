#pragma once
#if _ZE_AHI_OPENAL
#	include "AHI/OpenAL/Device.h"
#endif
#if _ZE_AHI_XAUDIO2
#	include "AHI/XAudio2/Device.h"
#endif
#include "AHI/Backend.h"

namespace ZE::SFX
{
	// Main Sound Card device
	class Device final
	{
		ZE_AHI_BACKEND(Device);

	public:
		Device() = default;
		ZE_CLASS_MOVE(Device);
		~Device() = default;

		// Sample rate must be multiple of 100 Hz
		static Expected<Device> Create(U32 sampleRate = 0) noexcept { ZE_AHI_BACKEND_CREATE(Device, sampleRate); }
		ZE_AHI_BACKEND_GET(Device);

		// Main Audio API

		constexpr float GetVolume() noexcept { ZE_AHI_BACKEND_CALL_RET(GetVolume); }

		Status SetVolume(float decibels, bool atomic = false) noexcept { ZE_AHI_BACKEND_CALL_RET(SetVolume, decibels, atomic); }
		
		Status ResumeAudio() const noexcept { ZE_AHI_BACKEND_CALL_RET(ResumeAudio); }
		Status PauseAudio() const noexcept { ZE_AHI_BACKEND_CALL_RET(PauseAudio); }

		// If large set of operations changing audio parameters is to be done,
		// it's better to perform it as single atomic update to avoid additional overhead.
		// Only one atomic update can be performed at a time
		Status StartAtomicUpdate() const noexcept { ZE_AHI_BACKEND_CALL_RET(StartAtomicUpdate); }
		Status EndAtomicUpdate() const noexcept { ZE_AHI_BACKEND_CALL_RET(EndAtomicUpdate); }
	};
}