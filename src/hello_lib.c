#include "hello_lib.h"
#include "system_info.h"

#ifdef HAVE_LIBGPIOD
#ifdef LIBGPIOD_V2
#include <gpiod.h>
#else
#include <gpiod.h>
#endif
#endif

static int library_initialized = 0;

hello_result_t hello_init(void) {
    DEBUG_PRINT("Initializing Hello World Yocto Development library");
    
    if (library_initialized) {
        DEBUG_PRINT("Library already initialized");
        return HELLO_SUCCESS;
    }
    
    printf("🚀 Initializing %s v%s\n", PROJECT_NAME, PROJECT_VERSION);
    printf("📝 %s\n", PROJECT_DESCRIPTION);
    printf("🏢 %s\n", PROJECT_COPYRIGHT);
    printf("👨‍💻 Maintainer: %s\n", PROJECT_MAINTAINER);
    printf("🏗️  Platform: %s\n", PLATFORM_STRING);
    
#ifdef MACHINE_NAME
    printf("🎯 Target Machine: %s\n", MACHINE_NAME);
    printf("📋 Board: %s\n", BOARD_DESCRIPTION);
#endif

#ifdef HAVE_LIBGPIOD
    printf("🔌 GPIO Support: %s\n", GPIO_API_VERSION);
#else
    printf("🔌 GPIO Support: Not available\n");
#endif

    library_initialized = 1;
    DEBUG_PRINT("Library initialization complete");
    
    return HELLO_SUCCESS;
}

hello_result_t hello_greet(const char *name) {
    if (!library_initialized) {
        fprintf(stderr, "Error: Library not initialized. Call hello_init() first.\n");
        return HELLO_ERROR_INIT;
    }
    
    printf("\n");
    printf("👋 Hello from Yocto Embedded Development!\n");
    
    if (name && strlen(name) > 0) {
        printf("🎉 Welcome, %s!\n", name);
    } else {
        printf("🎉 Welcome, Developer!\n");
    }
    
    printf("\n");
    printf("✨ This project demonstrates:\n");
    printf("   • Yocto BitBake recipe integration\n");
    printf("   • Cross-compilation for ARM64 targets\n");
    printf("   • AI IDE integration (Cursor, VS Code)\n");
    printf("   • Remote debugging capabilities\n");
    printf("   • Dynamic Devices board support\n");
    printf("   • Professional embedded workflows\n");
    printf("   • Rapid deployment to target boards\n");
    printf("\n");
    
    return HELLO_SUCCESS;
}

hello_result_t hello_print_build_info(void) {
    printf("🔧 Build Configuration:\n");
    printf("   • Project: %s v%s\n", PROJECT_NAME, PROJECT_VERSION);
    printf("   • Company: %s\n", PROJECT_COMPANY);
    printf("   • Compiler: %s\n", system_get_compiler_info());
    printf("   • Architecture: %s\n", system_get_architecture());
    
#ifdef DEBUG
    printf("   • Build Type: Debug\n");
#else
    printf("   • Build Type: Release\n");
#endif

#ifdef CROSS_COMPILE
    printf("   • Cross-Compilation: Yes (for Yocto)\n");
#else
    printf("   • Cross-Compilation: No (Native Development)\n");
#endif

#ifdef MACHINE_NAME
    printf("   • Target Machine: %s\n", MACHINE_NAME);
    printf("   • Board Description: %s\n", BOARD_DESCRIPTION);
    
#ifdef HAS_EINK_DISPLAY
    printf("   • E-Ink Display: Supported\n");
#endif

#ifdef HAS_AUDIO_CODEC
    printf("   • Audio Codec: Supported\n");
#endif
#endif

#ifdef HAVE_LIBGPIOD
    printf("   • GPIO Library: %s\n", GPIO_API_VERSION);
#else
    printf("   • GPIO Library: Not available\n");
#endif

    char timestamp[64];
    if (system_get_timestamp(timestamp, sizeof(timestamp)) == HELLO_SUCCESS) {
        printf("   • Current Time: %s\n", timestamp);
    }
    
    // Show Yocto information if available
    char yocto_info[256];
    if (system_get_yocto_info(yocto_info, sizeof(yocto_info)) == HELLO_SUCCESS) {
        printf("   • Yocto Info: %s\n", yocto_info);
    }
    
    return HELLO_SUCCESS;
}

hello_result_t hello_demo_yocto_features(void) {
    printf("\n");
    printf("🥧 Yocto Development Features Demo:\n");
    printf("\n");
    
    // Demonstrate Yocto integration
    printf("1. 🥧 Yocto Integration:\n");
    printf("   • BitBake recipe for automated builds\n");
    printf("   • Cross-compilation toolchain support\n");
    printf("   • Package management and dependencies\n");
    printf("   • Integration with meta-dynamicdevices layer\n");
    printf("\n");
    
    // Demonstrate AI IDE integration
    printf("2. 🧠 AI IDE Integration:\n");
    printf("   • Full IntelliSense with cross-compilation\n");
    printf("   • Automated build and deployment tasks\n");
    printf("   • Real-time error detection and fixes\n");
    printf("   • Symbol navigation across architectures\n");
    printf("\n");
    
    // Demonstrate Dynamic Devices board support
    printf("3. 🏗️  Dynamic Devices Board Support:\n");
    printf("   • imx93-jaguar-eink (Edge EInk)\n");
    printf("   • imx8mm-jaguar-sentai (Edge AI)\n");
    printf("   • Automated GPIO and peripheral setup\n");
    printf("   • Board-specific optimizations\n");
    printf("\n");
    
    // Demonstrate debugging capabilities
    printf("4. 🐛 Remote Debugging:\n");
    printf("   • GDB remote debugging over SSH\n");
    printf("   • Cross-architecture symbol resolution\n");
    printf("   • Live debugging on target hardware\n");
    printf("   • Integration with AI IDE debuggers\n");
    printf("\n");
    
    // Show system information
    printf("5. 📊 System Information:\n");
    CHECK_RESULT(system_print_info());
    
    return HELLO_SUCCESS;
}

hello_result_t hello_show_board_info(void) {
    printf("\n");
    printf("🏗️  Dynamic Devices Board Information:\n");
    
#ifdef MACHINE_IMX93_JAGUAR_EINK
    printf("   • Board: Edge EInk (imx93-jaguar-eink)\n");
    printf("   • SoC: NXP i.MX93 (ARM Cortex-A55)\n");
    printf("   • Features: 6-color E-Ink display, low power\n");
    printf("   • GPIO: libgpiod v2.x support\n");
    printf("   • Use Case: E-paper applications, IoT displays\n");
    
#elif defined(MACHINE_IMX8MM_JAGUAR_SENTAI)
    printf("   • Board: Edge AI (imx8mm-jaguar-sentai)\n");
    printf("   • SoC: NXP i.MX8M Mini (ARM Cortex-A53)\n");
    printf("   • Features: Audio processing, AI acceleration\n");
    printf("   • Audio: TAS2563 codec with PDM microphones\n");
    printf("   • Use Case: AI audio processing, voice applications\n");
    
#else
    printf("   • Board: Generic development board\n");
    printf("   • SoC: Architecture detected at runtime\n");
    printf("   • Features: Basic GPIO and system interfaces\n");
    printf("   • Use Case: General embedded development\n");
#endif

    printf("   • Yocto Support: Full BitBake recipe integration\n");
    printf("   • Development: AI IDE optimized workflow\n");
    printf("   • Debugging: Remote GDB over SSH\n");
    printf("   • Deployment: Automated cross-compilation\n");
    
    return HELLO_SUCCESS;
}

hello_result_t hello_test_gpio(void) {
#ifdef HAVE_LIBGPIOD
    printf("\n");
    printf("🔌 GPIO Functionality Test:\n");
    
#ifdef LIBGPIOD_V2
    printf("   • Using libgpiod v2.x API\n");
    
    // Demonstrate libgpiod v2.x usage (basic check)
    struct gpiod_chip_info *info;
    struct gpiod_chip *chip;
    
    // Try to open the first GPIO chip
    chip = gpiod_chip_open("/dev/gpiochip0");
    if (chip) {
        info = gpiod_chip_get_info(chip);
        if (info) {
            printf("   • GPIO Chip: %s\n", gpiod_chip_info_get_name(info));
            printf("   • Number of lines: %u\n", gpiod_chip_info_get_num_lines(info));
            gpiod_chip_info_free(info);
        }
        gpiod_chip_close(chip);
        printf("   • GPIO access: ✅ Available\n");
    } else {
        printf("   • GPIO access: ⚠️  No GPIO chips found\n");
        printf("   • Note: This is normal in non-embedded environments\n");
    }
    
#else
    printf("   • Using libgpiod v1.x API\n");
    
    // Demonstrate libgpiod v1.x usage (basic check)
    struct gpiod_chip *chip;
    
    chip = gpiod_chip_open_by_name("gpiochip0");
    if (chip) {
        printf("   • GPIO Chip: %s\n", gpiod_chip_name(chip));
        printf("   • Number of lines: %u\n", gpiod_chip_num_lines(chip));
        gpiod_chip_close(chip);
        printf("   • GPIO access: ✅ Available\n");
    } else {
        printf("   • GPIO access: ⚠️  No GPIO chips found\n");
        printf("   • Note: This is normal in non-embedded environments\n");
    }
#endif

    printf("   • GPIO test completed successfully\n");
    printf("   • Ready for Dynamic Devices board deployment\n");
    
#else
    printf("\n");
    printf("🔌 GPIO Functionality Test:\n");
    printf("   • GPIO support not compiled in\n");
    printf("   • To enable: install libgpiod-dev and rebuild\n");
    printf("   • Yocto recipe will automatically include GPIO support\n");
    printf("   • This demonstrates conditional compilation\n");
#endif
    
    return HELLO_SUCCESS;
}

hello_result_t hello_cleanup(void) {
    if (!library_initialized) {
        DEBUG_PRINT("Library not initialized, nothing to clean up");
        return HELLO_SUCCESS;
    }
    
    DEBUG_PRINT("Cleaning up Hello World Yocto Development library");
    
    printf("\n");
    printf("🧹 Cleaning up %s\n", PROJECT_NAME);
    printf("📦 Ready for Yocto packaging and deployment\n");
    printf("👋 Goodbye from Dynamic Devices embedded development!\n");
    
    library_initialized = 0;
    
    return HELLO_SUCCESS;
}