#pragma once

#include "../../SDL_internal.h"

#if SDL_VIDEO_DRIVER_SWITCH && SDL_VIDEO_VULKAN

#include "../SDL_sysvideo.h"
#include <vulkan/vulkan.h>

extern bool Switch_Vulkan_LoadLibrary(SDL_VideoDevice *_this, const char *path);
extern void Switch_Vulkan_UnloadLibrary(SDL_VideoDevice *_this);
extern char const *const *Switch_Vulkan_GetInstanceExtensions(SDL_VideoDevice *_this, Uint32 *count);
extern bool Switch_Vulkan_CreateSurface(SDL_VideoDevice *_this, SDL_Window *window,
                                        VkInstance instance,
                                        const struct VkAllocationCallbacks *allocator,
                                        VkSurfaceKHR *surface);
extern void Switch_Vulkan_DestroySurface(SDL_VideoDevice *_this, VkInstance instance,
                                         VkSurfaceKHR surface,
                                         const struct VkAllocationCallbacks *allocator);

#endif
