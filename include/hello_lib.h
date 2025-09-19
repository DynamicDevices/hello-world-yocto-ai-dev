#ifndef HELLO_LIB_H
#define HELLO_LIB_H

#include "common.h"

/**
 * @brief Initialize the Hello World Yocto Development library
 * 
 * This function initializes the library and performs any necessary setup
 * for Yocto embedded development demonstration with AI IDE integration.
 * 
 * @return HELLO_SUCCESS on success, error code on failure
 */
hello_result_t hello_init(void);

/**
 * @brief Print a greeting message
 * 
 * Prints a customized greeting message that demonstrates the Yocto
 * development workflow and shows build configuration information.
 * 
 * @param name Optional name to include in greeting (can be NULL)
 * @return HELLO_SUCCESS on success, error code on failure
 */
hello_result_t hello_greet(const char *name);

/**
 * @brief Print build and configuration information
 * 
 * Displays comprehensive build information including:
 * - Compilation target (native vs cross-compiled)
 * - Machine configuration for Dynamic Devices boards
 * - GPIO library support
 * - Debug/Release build type
 * - Yocto integration status
 * 
 * @return HELLO_SUCCESS on success, error code on failure
 */
hello_result_t hello_print_build_info(void);

/**
 * @brief Demonstrate Yocto development features
 * 
 * Runs a demonstration that showcases various features for
 * Yocto embedded development:
 * - Cross-compilation workflow
 * - AI IDE integration capabilities
 * - Remote debugging setup
 * - Dynamic Devices board support
 * - BitBake recipe integration
 * 
 * @return HELLO_SUCCESS on success, error code on failure
 */
hello_result_t hello_demo_yocto_features(void);

/**
 * @brief Test GPIO functionality (if available)
 * 
 * Tests GPIO operations if libgpiod is available and configured.
 * This demonstrates embedded-specific functionality for Dynamic
 * Devices boards that can be developed using Yocto workflows.
 * 
 * @return HELLO_SUCCESS on success, error code on failure
 */
hello_result_t hello_test_gpio(void);

/**
 * @brief Display Dynamic Devices board information
 * 
 * Shows information specific to Dynamic Devices hardware platforms
 * including board capabilities and supported features.
 * 
 * @return HELLO_SUCCESS on success, error code on failure
 */
hello_result_t hello_show_board_info(void);

/**
 * @brief Clean up and deinitialize the library
 * 
 * Performs cleanup operations and releases any resources
 * allocated by the library.
 * 
 * @return HELLO_SUCCESS on success, error code on failure
 */
hello_result_t hello_cleanup(void);

#endif // HELLO_LIB_H