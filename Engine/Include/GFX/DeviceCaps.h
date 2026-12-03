#pragma once
#include "RayTracingTier.h"
#include "VendorGPU.h"

namespace ZE::GFX
{
	// Current device capabilities
	struct DeviceCaps
	{
		VendorGPU Vendor = VendorGPU::Unknown;
		U8 MaxRenderTargets = 0;
		RayTracingTier RtTier = RayTracingTier::None;
		struct
		{
			bool SSSR : 1 = true;
			bool DOF : 1 = true;
			bool PIX : 1 = true;
			bool AsyncQueue : 1 = true;
			bool IndexBufferU8 : 1 = true;
			bool HBAO : 1 = true;
			bool FfxFsr : 1 = true;
			bool XeSS : 1 = true;
			bool DLSS : 1 = true;
		} Support;
	};
}