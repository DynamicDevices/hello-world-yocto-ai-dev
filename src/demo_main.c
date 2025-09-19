/**
 * @file demo_main.c
 * @brief Demo application for Hello World Yocto Development
 * 
 * Copyright (c) 2025 Dynamic Devices Ltd
 * Author: Alex J Lennon <ajlennon@dynamicdevices.co.uk>
 * License: GPLv3
 */

#include "hello_lib.h"
#include <getopt.h>

static void print_usage(const char *program_name) {
    printf("Usage: %s [OPTIONS]\n", program_name);
    printf("\n");
    printf("Hello World Yocto Development - Interactive Demo\n");
    printf("Comprehensive demonstration of Yocto embedded development features\n");
    printf("\n");
    printf("Options:\n");
    printf("  -f, --full          Run complete feature demonstration\n");
    printf("  -i, --interactive   Interactive mode with prompts\n");
    printf("  -s, --system        Show system information only\n");
    printf("  -b, --board         Show board information only\n");
    printf("  -g, --gpio          Demonstrate GPIO functionality\n");
    printf("  -y, --yocto         Show Yocto-specific features\n");
    printf("  --version           Show version information\n");
    printf("  -h, --help          Show this help message\n");
    printf("\n");
    printf("Examples:\n");
    printf("  %s --full           # Complete demonstration\n", program_name);
    printf("  %s --interactive    # Interactive guided demo\n", program_name);
    printf("  %s --system --gpio  # System info and GPIO demo\n", program_name);
    printf("\n");
    printf("Copyright (c) 2025 Dynamic Devices Ltd\n");
}

static void print_version(void) {
    printf("%s v%s - Demo Application\n", PROJECT_NAME, PROJECT_VERSION);
    printf("%s\n", PROJECT_COPYRIGHT);
    printf("Maintainer: %s\n", PROJECT_MAINTAINER);
}

static hello_result_t interactive_demo(void) {
    char input[10];
    
    printf("\n🎯 Interactive Yocto Development Demo\n");
    printf("=====================================\n");
    
    printf("\nThis demo will showcase the complete Yocto development workflow.\n");
    printf("Press Enter to continue or 'q' to quit: ");
    fflush(stdout);
    
    if (fgets(input, sizeof(input), stdin) && input[0] == 'q') {
        return HELLO_SUCCESS;
    }
    
    // Show greeting
    printf("\n--- Step 1: Project Introduction ---\n");
    CHECK_RESULT(hello_greet("Interactive Demo User"));
    
    printf("\nPress Enter to continue: ");
    fflush(stdout);
    if (fgets(input, sizeof(input), stdin) && input[0] == 'q') {
        return HELLO_SUCCESS;
    }
    
    // Show build information
    printf("\n--- Step 2: Build Configuration ---\n");
    CHECK_RESULT(hello_print_build_info());
    
    printf("\nPress Enter to continue: ");
    fflush(stdout);
    if (fgets(input, sizeof(input), stdin) && input[0] == 'q') {
        return HELLO_SUCCESS;
    }
    
    // Show board information
    printf("\n--- Step 3: Dynamic Devices Board Support ---\n");
    CHECK_RESULT(hello_show_board_info());
    
    printf("\nPress Enter to continue: ");
    fflush(stdout);
    if (fgets(input, sizeof(input), stdin) && input[0] == 'q') {
        return HELLO_SUCCESS;
    }
    
    // Test GPIO
    printf("\n--- Step 4: GPIO Functionality ---\n");
    CHECK_RESULT(hello_test_gpio());
    
    printf("\nPress Enter to continue: ");
    fflush(stdout);
    if (fgets(input, sizeof(input), stdin) && input[0] == 'q') {
        return HELLO_SUCCESS;
    }
    
    // Show Yocto features
    printf("\n--- Step 5: Yocto Development Features ---\n");
    CHECK_RESULT(hello_demo_yocto_features());
    
    printf("\n🎉 Interactive demo completed!\n");
    printf("You've seen the complete Yocto development workflow.\n");
    
    return HELLO_SUCCESS;
}

static hello_result_t full_demo(void) {
    printf("\n🚀 Complete Yocto Development Feature Demo\n");
    printf("==========================================\n");
    
    // Initialize and greet
    CHECK_RESULT(hello_greet("Demo Application"));
    
    // Show all information sections
    CHECK_RESULT(hello_print_build_info());
    CHECK_RESULT(hello_show_board_info());
    CHECK_RESULT(hello_test_gpio());
    CHECK_RESULT(hello_demo_yocto_features());
    
    printf("\n🎯 Demo Summary:\n");
    printf("✅ Project initialization and configuration\n");
    printf("✅ Cross-compilation and build system\n");
    printf("✅ Dynamic Devices board support\n");
    printf("✅ GPIO and hardware integration\n");
    printf("✅ Yocto BitBake recipe compatibility\n");
    printf("✅ AI IDE development workflow\n");
    printf("✅ Remote debugging capabilities\n");
    
    printf("\n💡 Next Steps:\n");
    printf("   • Deploy to target board using deployment scripts\n");
    printf("   • Integrate with meta-dynamicdevices Yocto layer\n");
    printf("   • Set up remote debugging with AI IDE\n");
    printf("   • Customize for your specific embedded application\n");
    
    return HELLO_SUCCESS;
}

int main(int argc, char *argv[]) {
    int full_demo_mode = 0;
    int interactive_mode = 0;
    int show_system = 0;
    int show_board = 0;
    int test_gpio = 0;
    int show_yocto = 0;
    int show_version = 0;
    hello_result_t result;
    
    // Command line options
    static struct option long_options[] = {
        {"full",        no_argument, 0, 'f'},
        {"interactive", no_argument, 0, 'i'},
        {"system",      no_argument, 0, 's'},
        {"board",       no_argument, 0, 'b'},
        {"gpio",        no_argument, 0, 'g'},
        {"yocto",       no_argument, 0, 'y'},
        {"version",     no_argument, 0, 'V'},
        {"help",        no_argument, 0, 'h'},
        {0, 0, 0, 0}
    };
    
    // Parse command line arguments
    int opt;
    int option_index = 0;
    
    while ((opt = getopt_long(argc, argv, "fisbgyVh", long_options, &option_index)) != -1) {
        switch (opt) {
            case 'f':
                full_demo_mode = 1;
                break;
            case 'i':
                interactive_mode = 1;
                break;
            case 's':
                show_system = 1;
                break;
            case 'b':
                show_board = 1;
                break;
            case 'g':
                test_gpio = 1;
                break;
            case 'y':
                show_yocto = 1;
                break;
            case 'V':
                show_version = 1;
                break;
            case 'h':
                print_usage(argv[0]);
                return 0;
            case '?':
                fprintf(stderr, "Try '%s --help' for more information.\n", argv[0]);
                return 1;
            default:
                print_usage(argv[0]);
                return 1;
        }
    }
    
    // Handle version request
    if (show_version) {
        print_version();
        return 0;
    }
    
    // Initialize the library
    result = hello_init();
    if (result != HELLO_SUCCESS) {
        fprintf(stderr, "Failed to initialize library: %d\n", result);
        return 1;
    }
    
    // Execute requested demo mode
    if (interactive_mode) {
        result = interactive_demo();
    } else if (full_demo_mode) {
        result = full_demo();
    } else if (show_system || show_board || test_gpio || show_yocto) {
        // Run specific demonstrations
        if (show_system) {
            CHECK_RESULT(hello_print_build_info());
        }
        if (show_board) {
            CHECK_RESULT(hello_show_board_info());
        }
        if (test_gpio) {
            CHECK_RESULT(hello_test_gpio());
        }
        if (show_yocto) {
            CHECK_RESULT(hello_demo_yocto_features());
        }
    } else {
        // Default: run full demo
        result = full_demo();
    }
    
    if (result != HELLO_SUCCESS) {
        fprintf(stderr, "Demo execution failed: %d\n", result);
        goto cleanup;
    }

cleanup:
    // Clean up the library
    hello_result_t cleanup_result = hello_cleanup();
    if (cleanup_result != HELLO_SUCCESS) {
        fprintf(stderr, "Warning: Failed to cleanup library: %d\n", cleanup_result);
    }
    
    return (result == HELLO_SUCCESS) ? 0 : 1;
}
