/*
  SDL3 Vulkan WSI for Nintendo Switch (NVK / VK_NN_vi_surface).
  libvulkan.a is statically linked into the NRO and owns libnx's default NWindow.
*/

#define VK_USE_PLATFORM_VI_NN 1
#include "SDL_internal.h"

#if defined(SDL_VIDEO_VULKAN) && defined(SDL_VIDEO_DRIVER_SWITCH)

#include "../SDL_vulkan_internal.h"
#include "SDL_switchvideo.h"
#include "SDL_switchvulkan.h"

#include <switch.h>

// 静态链接 libvulkan.a：直接引用导出的 vkGetInstanceProcAddr 符号。
extern PFN_vkVoidFunction vkGetInstanceProcAddr(VkInstance instance, const char *pName);


bool Switch_Vulkan_LoadLibrary(SDL_VideoDevice *_this, const char *path)
{
    (void)path;
    if (_this->vulkan_config.loader_handle) {
        return SDL_SetError("Vulkan already loaded");
    }
    // Static libvulkan.a: no dynamic loader; mark a dummy handle so SDL
    // treats Vulkan as loaded and resolve entry points directly.
    _this->vulkan_config.loader_handle = (void *)1;
    SDL_strlcpy(_this->vulkan_config.loader_path, "libvulkan.a",
                SDL_arraysize(_this->vulkan_config.loader_path));
    _this->vulkan_config.vkGetInstanceProcAddr = (void *)&vkGetInstanceProcAddr;
    return true;
}

void Switch_Vulkan_UnloadLibrary(SDL_VideoDevice *_this)
{
    _this->vulkan_config.loader_handle = NULL;
}

char const *const *Switch_Vulkan_GetInstanceExtensions(SDL_VideoDevice *_this, Uint32 *count)
{
    static const char *const extensions[] = {
        VK_KHR_SURFACE_EXTENSION_NAME,
        VK_NN_VI_SURFACE_EXTENSION_NAME,
    };
    if (count) {
        *count = SDL_arraysize(extensions);
    }
    return extensions;
}

bool Switch_Vulkan_CreateSurface(SDL_VideoDevice *_this, SDL_Window *window,
                                 VkInstance instance,
                                 const struct VkAllocationCallbacks *allocator,
                                 VkSurfaceKHR *surface)
{
    (void)window;
    PFN_vkGetInstanceProcAddr gipa =
        (PFN_vkGetInstanceProcAddr)_this->vulkan_config.vkGetInstanceProcAddr;
    PFN_vkCreateViSurfaceNN createSurface =
        (PFN_vkCreateViSurfaceNN)gipa(instance, "vkCreateViSurfaceNN");
    if (!createSurface) {
        return SDL_SetError("VK_NN_vi_surface extension is not enabled");
    }
    VkViSurfaceCreateInfoNN createInfo;
    SDL_zero(createInfo);
    createInfo.sType = VK_STRUCTURE_TYPE_VI_SURFACE_CREATE_INFO_NN;
    createInfo.window = nwindowGetDefault();
    VkResult result = createSurface(instance, &createInfo, allocator, surface);
    if (result != VK_SUCCESS) {
        *surface = VK_NULL_HANDLE;
        return SDL_SetError("vkCreateViSurfaceNN failed: %d", (int)result);
    }
    return true;
}

void Switch_Vulkan_DestroySurface(SDL_VideoDevice *_this, VkInstance instance,
                                  VkSurfaceKHR surface,
                                  const struct VkAllocationCallbacks *allocator)
{
    if (instance && surface) {
        PFN_vkGetInstanceProcAddr gipa =
            (PFN_vkGetInstanceProcAddr)_this->vulkan_config.vkGetInstanceProcAddr;
        PFN_vkDestroySurfaceKHR destroySurface =
            (PFN_vkDestroySurfaceKHR)gipa(instance, "vkDestroySurfaceKHR");
        if (destroySurface) {
            destroySurface(instance, surface, allocator);
        }
    }
}

#endif
