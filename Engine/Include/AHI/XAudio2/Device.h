#pragma once
#include "XA2.h"

namespace ZE::AHI::XAudio2
{
	class Device final
	{
		ComPtr<IXAudio2> device;
		Ptr<IXAudio2MasteringVoice> masterVoice;

	public:
		Device() = default;
		ZE_CLASS_MOVE(Device);
		~Device() = default;

		static Expected<Device> Create(U32 sampleRate) noexcept;

		Status SetVolume(float decibels, bool atomic) noexcept { return ZE_XA2_ERROR(masterVoice->SetVolume(GetVolumeLevel(decibels), atomic ? DEFERRED_OPERATION_SET : XAUDIO2_COMMIT_NOW)); }

		Status ResumeAudio() const noexcept { return ZE_XA2_ERROR(device->StartEngine()); }
		Status PauseAudio() const noexcept { device->StopEngine(); return {}; }

		Status StartAtomicUpdate() const noexcept { return {}; }
		Status EndAtomicUpdate() const noexcept { return ZE_XA2_ERROR(device->CommitChanges(DEFERRED_OPERATION_SET)); }

		float GetVolume() noexcept;

		// Audio API Internal

		constexpr IXAudio2* GetDevice() const noexcept { return device.Get(); }

		U32 GetSampleRate() noexcept;
	};
}