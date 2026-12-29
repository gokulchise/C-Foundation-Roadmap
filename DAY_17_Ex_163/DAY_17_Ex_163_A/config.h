#ifndef CONFIG_H
#define CONFIG_H

#define PLATFORM_HOST  1
#define PLATFORM_STM32 2

#ifndef TARGET_PLATFORM
#define TARGET_PLATFORM PLATFORM_HOST
#endif

#if TARGET_PLATFORM != PLATFORM_HOST && TARGET_PLATFORM != PLATFORM_STM32
#error "Unsupported target platform"
#endif

#endif
