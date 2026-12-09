#include "SFX/SoundGroup.h"

namespace ZE::AHI::OpenAL
{
	SoundGroup::~SoundGroup()
	{
		if (effectSlot != UINT_MAX)
		{
			alDeleteAuxiliaryEffectSlots(1, &effectSlot);
			ZE_AL_CHECK("Error deleting AL effect!");
		}
	}

	Expected<SoundGroup> SoundGroup::Create(SFX::Device& dev, U32 sampleRate, const SFX::SoundGroup* outputGroup) noexcept
	{
		SoundGroup group;
		alGenAuxiliaryEffectSlots(1, &group.effectSlot);
		ZE_AL_RET_FAILED_EXPECT();

		if (outputGroup)
		{
			alAuxiliaryEffectSloti(group.effectSlot, AL_EFFECTSLOT_TARGET_SOFT, outputGroup->Get().oal.GetEffectSlot());
			ZE_AL_RET_FAILED_EXPECT();
		}
		return group;
	}
}