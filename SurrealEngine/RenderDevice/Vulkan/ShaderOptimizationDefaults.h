#pragma once

#include <surrealgpu/vulkandevice.h>
#include <cctype>
#include <cstring>
#include <string>

inline bool IsArmMaliGpu(const VulkanDevice& device)
{
    const auto& props = device.PhysicalDevice.Properties.Properties;
    if (props.vendorID == 0x13B5)
        return true;
    std::string lower = props.deviceName;
    for (char& c : lower) c = (char)std::tolower((unsigned char)c);
    return lower.find("mali") != std::string::npos || lower.find("immortalis") != std::string::npos;
}

// Performance defaults require matched native-resolution, 4x-AA comparisons.
// The explicit renderer flags remain available for comparisons and fallback.
inline bool UsesQualifiedShaderDefaults(const VulkanDevice& device)
{
#if defined(__APPLE__)
    return true;
#elif defined(__ANDROID__)
    // ARM Mali / Immortalis tile-based GPUs benefit heavily from pipeline caching,
    // in-pass MSAA resolve, final-pass store discard, and specialized lighting.
    if (IsArmMaliGpu(device))
        return true;
    // Qualified on OPD2515: identical captures and repeatable frame-time gains.
    if (std::strcmp(device.PhysicalDevice.Properties.Properties.deviceName, "Adreno (TM) 829") != 0)
        return false;
    VkPhysicalDeviceDriverProperties driver{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DRIVER_PROPERTIES};
    VkPhysicalDeviceProperties2 properties{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2};
    properties.pNext = &driver;
    vkGetPhysicalDeviceProperties2(device.PhysicalDevice.Device, &properties);
    return driver.driverID == VK_DRIVER_ID_QUALCOMM_PROPRIETARY;
#else
    return false;
#endif
}

inline bool UsesMobileFastShadows(const VulkanDevice& device)
{
#if defined(__ANDROID__)
    return IsArmMaliGpu(device);
#else
    (void)device;
    return false;
#endif
}
