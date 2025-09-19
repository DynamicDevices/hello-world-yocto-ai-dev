#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

// Version information
#define PROJECT_NAME "Hello World Yocto AI Development"
#define PROJECT_VERSION "1.0.0"
#define PROJECT_DESCRIPTION "Template project for Yocto embedded development with AI IDE integration"
#define PROJECT_MAINTAINER "Alex J Lennon <ajlennon@dynamicdevices.co.uk>"
#define PROJECT_COMPANY "Dynamic Devices Ltd"
#define PROJECT_COPYRIGHT "Copyright (c) 2025 Dynamic Devices Ltd"

// Build configuration
#ifdef DEBUG
    #define DEBUG_PRINT(fmt, ...) \
        fprintf(stderr, "[DEBUG] %s:%d: " fmt "\n", __FILE__, __LINE__, ##__VA_ARGS__)
#else
    #define DEBUG_PRINT(fmt, ...) do {} while(0)
#endif

// Cross-compilation detection
#ifdef CROSS_COMPILE
    #define PLATFORM_STRING "ARM64 (Cross-compiled for Yocto)"
#else
    #define PLATFORM_STRING "Native (Development)"
#endif

// Machine-specific definitions for Dynamic Devices boards
#ifdef MACHINE_IMX93_JAGUAR_EINK
    #define MACHINE_NAME "imx93-jaguar-eink"
    #define HAS_EINK_DISPLAY 1
    #define BOARD_DESCRIPTION "Dynamic Devices Edge EInk Board"
#elif defined(MACHINE_IMX8MM_JAGUAR_SENTAI)
    #define MACHINE_NAME "imx8mm-jaguar-sentai"
    #define HAS_AUDIO_CODEC 1
    #define BOARD_DESCRIPTION "Dynamic Devices Edge AI Board"
#else
    #define MACHINE_NAME "generic"
    #define BOARD_DESCRIPTION "Generic Development Board"
#endif

// GPIO support detection
#ifdef HAVE_LIBGPIOD
    #ifdef LIBGPIOD_V2
        #define GPIO_API_VERSION "libgpiod v2.x"
    #else
        #define GPIO_API_VERSION "libgpiod v1.x"
    #endif
#else
    #define GPIO_API_VERSION "sysfs"
#endif

// Return codes
typedef enum {
    HELLO_SUCCESS = 0,
    HELLO_ERROR_INVALID_PARAM = -1,
    HELLO_ERROR_SYSTEM = -2,
    HELLO_ERROR_GPIO = -3,
    HELLO_ERROR_NOT_SUPPORTED = -4,
    HELLO_ERROR_INIT = -5
} hello_result_t;

// Function result checking macro
#define CHECK_RESULT(call) do { \
    hello_result_t result = (call); \
    if (result != HELLO_SUCCESS) { \
        fprintf(stderr, "Error in %s: %d\n", #call, result); \
        return result; \
    } \
} while(0)

// Safe string copy macro
#define SAFE_STRNCPY(dest, src, size) do { \
    strncpy(dest, src, size - 1); \
    dest[size - 1] = '\0'; \
} while(0)

#endif // COMMON_H