/**
 * @file main.c
 * @brief Main application for Hello World Yocto Development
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
    printf("Hello World Yocto Development - Main Application\n");
    printf("Demonstrates Yocto embedded development with AI IDE integration\n");
    printf("\n");
    printf("Options:\n");
    printf("  -n, --name NAME     Specify name for greeting\n");
    printf("  -i, --info          Show build and system information\n");
    printf("  -d, --demo          Run full Yocto features demonstration\n");
    printf("  -g, --gpio          Test GPIO functionality\n");
    printf("  -b, --board         Show Dynamic Devices board information\n");
    printf("  -v, --version       Show version information\n");
    printf("  -h, --help          Show this help message\n");
    printf("\n");
    printf("Examples:\n");
    printf("  %s --name \"Developer\"     # Personalized greeting\n", program_name);
    printf("  %s --demo                 # Full feature demonstration\n", program_name);
    printf("  %s --info --gpio          # Show info and test GPIO\n", program_name);
    printf("\n");
    printf("Copyright (c) 2025 Dynamic Devices Ltd\n");
    printf("Contact: info@dynamicdevices.co.uk\n");
}

static void print_version(void) {
    printf("%s v%s\n", PROJECT_NAME, PROJECT_VERSION);
    printf("%s\n", PROJECT_COPYRIGHT);
    printf("Maintainer: %s\n", PROJECT_MAINTAINER);
    printf("License: GPLv3\n");
    printf("\n");
    printf("Built for: %s\n", PLATFORM_STRING);
#ifdef MACHINE_NAME
    printf("Target: %s (%s)\n", MACHINE_NAME, BOARD_DESCRIPTION);
#endif
    printf("GPIO: %s\n", GPIO_API_VERSION);
}

int main(int argc, char *argv[]) {
    hello_result_t result;
    char *name = NULL;
    int show_info = 0;
    int run_demo = 0;
    int test_gpio = 0;
    int show_board = 0;
    int show_version = 0;
    
    // Command line options
    static struct option long_options[] = {
        {"name",    required_argument, 0, 'n'},
        {"info",    no_argument,       0, 'i'},
        {"demo",    no_argument,       0, 'd'},
        {"gpio",    no_argument,       0, 'g'},
        {"board",   no_argument,       0, 'b'},
        {"version", no_argument,       0, 'v'},
        {"help",    no_argument,       0, 'h'},
        {0, 0, 0, 0}
    };
    
    // Parse command line arguments
    int opt;
    int option_index = 0;
    
    while ((opt = getopt_long(argc, argv, "n:idgbvh", long_options, &option_index)) != -1) {
        switch (opt) {
            case 'n':
                name = optarg;
                break;
            case 'i':
                show_info = 1;
                break;
            case 'd':
                run_demo = 1;
                break;
            case 'g':
                test_gpio = 1;
                break;
            case 'b':
                show_board = 1;
                break;
            case 'v':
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
    
    // Execute requested operations
    
    // Always show greeting unless only version was requested
    result = hello_greet(name);
    if (result != HELLO_SUCCESS) {
        fprintf(stderr, "Failed to show greeting: %d\n", result);
        goto cleanup;
    }
    
    // Show build information if requested
    if (show_info) {
        result = hello_print_build_info();
        if (result != HELLO_SUCCESS) {
            fprintf(stderr, "Failed to show build info: %d\n", result);
            goto cleanup;
        }
    }
    
    // Show board information if requested
    if (show_board) {
        result = hello_show_board_info();
        if (result != HELLO_SUCCESS) {
            fprintf(stderr, "Failed to show board info: %d\n", result);
            goto cleanup;
        }
    }
    
    // Test GPIO if requested
    if (test_gpio) {
        result = hello_test_gpio();
        if (result != HELLO_SUCCESS) {
            fprintf(stderr, "Failed to test GPIO: %d\n", result);
            goto cleanup;
        }
    }
    
    // Run full demo if requested
    if (run_demo) {
        result = hello_demo_yocto_features();
        if (result != HELLO_SUCCESS) {
            fprintf(stderr, "Failed to run demo: %d\n", result);
            goto cleanup;
        }
    }
    
    // If no specific options were given, show basic info
    if (!show_info && !run_demo && !test_gpio && !show_board) {
        printf("💡 Tip: Use --help to see all available options\n");
        printf("💡 Try: %s --demo for a full feature demonstration\n", argv[0]);
    }

cleanup:
    // Clean up the library
    hello_result_t cleanup_result = hello_cleanup();
    if (cleanup_result != HELLO_SUCCESS) {
        fprintf(stderr, "Warning: Failed to cleanup library: %d\n", cleanup_result);
    }
    
    return (result == HELLO_SUCCESS) ? 0 : 1;
}
