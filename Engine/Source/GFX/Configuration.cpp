#include "GFX/Configuration.h"
#include "GFX/External/InterfaceStorage.h"

namespace ZE::GFX
{
	void Configuration::VerifySettings() noexcept
	{
		active.asyncAO &= caps.Support.AsyncQueue;
		active.pixAttach &= caps.Support.PIX;
		active.dof &= caps.Support.DOF;
		active.sssr &= caps.Support.SSSR;
		if (!IsAOTypeSupported(currentAO))
			currentAO = AOType::None;
		if (!IsUpscalerTypeSupported(currentUpscaler))
			currentUpscaler = UpscalerType::None;
	}

	void Configuration::ResetDevice(Device& dev) noexcept
	{
		caps = dev.GetCapabilities();
		caps.Support.FfxFsr &= _ZE_FFX_API_ENABLED;
		caps.Support.XeSS &= _ZE_XESS_ENABLED;
		caps.Support.DLSS = false;
#if _ZE_DLSS_ENABLED
		if (caps.Vendor == VendorGPU::Nvidia)
		{
			auto ngx = External::InterfaceStorage::CreateConnectionNGX(dev);
			if (ngx)
			{
				caps.Support.DLSS = ngx->IsFeatureAvailable(dev, NVSDK_NGX_Feature_SuperSampling);
				External::InterfaceStorage::ReleaseConnectionNGX();
			}
		}
#endif
		VerifySettings();
	}
}