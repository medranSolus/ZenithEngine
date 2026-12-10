#include "AHI/XAudio2/Device.h"

namespace ZE::AHI::XAudio2
{
	Expected<Device> Device::Create(U32 sampleRate) noexcept
	{
		// Make sure that COM is initialized
		ZE_XA2_RET_FAILED_EXPECT(CoInitializeEx(nullptr, COINIT_MULTITHREADED));

		Device dev = {};
		ZE_XA2_RET_FAILED_EXPECT(XAudio2Create(&dev.device,
			_ZE_DEBUG_AUDIO_API ? XAUDIO2_DEBUG_ENGINE : 0, XAUDIO2_DEFAULT_PROCESSOR));

#if _ZE_DEBUG_AUDIO_API
		XAUDIO2_DEBUG_CONFIGURATION debugConf = {};
		debugConf.TraceMask = XAUDIO2_LOG_WARNINGS;
		debugConf.BreakMask = XAUDIO2_LOG_ERRORS;
		debugConf.LogThreadID = false;
		debugConf.LogFileline = true;
		debugConf.LogFunctionName = true;
		debugConf.LogTiming = true;
		dev.device->SetDebugConfiguration(&debugConf, nullptr);
#endif
		if (sampleRate != XAUDIO2_DEFAULT_SAMPLERATE)
			sampleRate = ComputeSampleRate(sampleRate);
		ZE_XA2_RET_FAILED_EXPECT(dev.device->CreateMasteringVoice(&dev.masterVoice,
			XAUDIO2_DEFAULT_CHANNELS, sampleRate, 0, nullptr, nullptr, AudioCategory_GameMedia));
		return dev;
	}

	float Device::GetVolume() noexcept
	{
		float volume = 0.0f;
		masterVoice->GetVolume(&volume);
		return GetDecibelsLevel(volume);
	}

	U32 Device::GetSampleRate() noexcept
	{
		XAUDIO2_VOICE_DETAILS details = {};
		masterVoice->GetVoiceDetails(&details);
		return details.InputSampleRate;
	}
}