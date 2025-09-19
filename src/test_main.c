/**
 * @file test_main.c
 * @brief Test application for Hello World Yocto Development
 * 
 * Copyright (c) 2025 Dynamic Devices Ltd
 * Author: Alex J Lennon <ajlennon@dynamicdevices.co.uk>
 * License: GPLv3
 */

#include "hello_lib.h"
#include "system_info.h"
#include <getopt.h>

static void print_usage(const char *program_name) {
    printf("Usage: %s [OPTIONS]\n", program_name);
    printf("\n");
    printf("Hello World Yocto Development - Test Suite\n");
    printf("Validates functionality for Yocto embedded development\n");
    printf("\n");
    printf("Options:\n");
    printf("  -a, --all           Run all tests\n");
    printf("  -l, --library       Test library functions\n");
    printf("  -s, --system        Test system information functions\n");
    printf("  -g, --gpio          Test GPIO functionality\n");
    printf("  -b, --board         Test board-specific functions\n");
    printf("  -q, --quick         Run quick validation tests only\n");
    printf("  -v, --verbose       Enable verbose output\n");
    printf("  -h, --help          Show this help message\n");
    printf("\n");
    printf("Examples:\n");
    printf("  %s --all            # Run complete test suite\n", program_name);
    printf("  %s --quick          # Quick validation\n", program_name);
    printf("  %s --gpio --verbose # Test GPIO with detailed output\n", program_name);
    printf("\n");
    printf("Copyright (c) 2025 Dynamic Devices Ltd\n");
}

static hello_result_t test_library_functions(int verbose) {
    printf("🧪 Testing Library Functions...\n");
    
    if (verbose) printf("   • Testing hello_init()...\n");
    CHECK_RESULT(hello_init());
    
    if (verbose) printf("   • Testing hello_greet()...\n");
    CHECK_RESULT(hello_greet("Test Suite"));
    
    if (verbose) printf("   • Testing hello_print_build_info()...\n");
    CHECK_RESULT(hello_print_build_info());
    
    if (verbose) printf("   • Testing hello_cleanup()...\n");
    CHECK_RESULT(hello_cleanup());
    
    // Re-initialize for other tests
    CHECK_RESULT(hello_init());
    
    printf("✅ Library function tests passed\n");
    return HELLO_SUCCESS;
}

static hello_result_t test_system_functions(int verbose) {
    printf("🧪 Testing System Information Functions...\n");
    
    if (verbose) printf("   • Testing system_get_architecture()...\n");
    const char *arch = system_get_architecture();
    if (!arch) {
        fprintf(stderr, "Failed to get architecture\n");
        return HELLO_ERROR_SYSTEM;
    }
    if (verbose) printf("     Architecture: %s\n", arch);
    
    if (verbose) printf("   • Testing system_get_compiler_info()...\n");
    const char *compiler = system_get_compiler_info();
    if (!compiler) {
        fprintf(stderr, "Failed to get compiler info\n");
        return HELLO_ERROR_SYSTEM;
    }
    if (verbose) printf("     Compiler: %s\n", compiler);
    
    if (verbose) printf("   • Testing system_get_timestamp()...\n");
    char timestamp[64];
    CHECK_RESULT(system_get_timestamp(timestamp, sizeof(timestamp)));
    if (verbose) printf("     Timestamp: %s\n", timestamp);
    
    if (verbose) printf("   • Testing system_get_uptime()...\n");
    long uptime;
    CHECK_RESULT(system_get_uptime(&uptime));
    if (verbose) printf("     Uptime: %ld seconds\n", uptime);
    
    if (verbose) printf("   • Testing system_get_memory_info()...\n");
    long total_kb, available_kb;
    CHECK_RESULT(system_get_memory_info(&total_kb, &available_kb));
    if (verbose) printf("     Memory: %ld KB total, %ld KB available\n", total_kb, available_kb);
    
    if (verbose) printf("   • Testing system_get_yocto_info()...\n");
    char yocto_info[256];
    CHECK_RESULT(system_get_yocto_info(yocto_info, sizeof(yocto_info)));
    if (verbose) printf("     Yocto Info: %s\n", yocto_info);
    
    printf("✅ System function tests passed\n");
    return HELLO_SUCCESS;
}

static hello_result_t test_gpio_functions(int verbose) {
    printf("🧪 Testing GPIO Functions...\n");
    
    if (verbose) printf("   • Testing hello_test_gpio()...\n");
    CHECK_RESULT(hello_test_gpio());
    
    printf("✅ GPIO function tests passed\n");
    return HELLO_SUCCESS;
}

static hello_result_t test_board_functions(int verbose) {
    printf("🧪 Testing Board-Specific Functions...\n");
    
    if (verbose) printf("   • Testing hello_show_board_info()...\n");
    CHECK_RESULT(hello_show_board_info());
    
    if (verbose) printf("   • Testing hello_demo_yocto_features()...\n");
    CHECK_RESULT(hello_demo_yocto_features());
    
    printf("✅ Board function tests passed\n");
    return HELLO_SUCCESS;
}

static hello_result_t run_quick_tests(int verbose) {
    printf("🚀 Running Quick Validation Tests...\n");
    
    // Initialize
    CHECK_RESULT(hello_init());
    
    // Basic greeting test
    CHECK_RESULT(hello_greet("Quick Test"));
    
    // Basic system info
    const char *arch = system_get_architecture();
    if (!arch) return HELLO_ERROR_SYSTEM;
    
    char timestamp[64];
    CHECK_RESULT(system_get_timestamp(timestamp, sizeof(timestamp)));
    
    if (verbose) {
        printf("   • Architecture: %s\n", arch);
        printf("   • Timestamp: %s\n", timestamp);
    }
    
    printf("✅ Quick validation tests passed\n");
    return HELLO_SUCCESS;
}

int main(int argc, char *argv[]) {
    int test_all = 0;
    int test_library = 0;
    int test_system = 0;
    int test_gpio = 0;
    int test_board = 0;
    int quick_test = 0;
    int verbose = 0;
    hello_result_t result = HELLO_SUCCESS;
    
    // Command line options
    static struct option long_options[] = {
        {"all",     no_argument, 0, 'a'},
        {"library", no_argument, 0, 'l'},
        {"system",  no_argument, 0, 's'},
        {"gpio",    no_argument, 0, 'g'},
        {"board",   no_argument, 0, 'b'},
        {"quick",   no_argument, 0, 'q'},
        {"verbose", no_argument, 0, 'v'},
        {"help",    no_argument, 0, 'h'},
        {0, 0, 0, 0}
    };
    
    // Parse command line arguments
    int opt;
    int option_index = 0;
    
    while ((opt = getopt_long(argc, argv, "alsgbqvh", long_options, &option_index)) != -1) {
        switch (opt) {
            case 'a':
                test_all = 1;
                break;
            case 'l':
                test_library = 1;
                break;
            case 's':
                test_system = 1;
                break;
            case 'g':
                test_gpio = 1;
                break;
            case 'b':
                test_board = 1;
                break;
            case 'q':
                quick_test = 1;
                break;
            case 'v':
                verbose = 1;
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
    
    printf("🧪 Hello World Yocto Development - Test Suite\n");
    printf("Copyright (c) 2025 Dynamic Devices Ltd\n");
    printf("\n");
    
    // If no specific tests requested, run quick test
    if (!test_all && !test_library && !test_system && !test_gpio && !test_board && !quick_test) {
        quick_test = 1;
    }
    
    // Run quick tests
    if (quick_test) {
        result = run_quick_tests(verbose);
        if (result != HELLO_SUCCESS) {
            fprintf(stderr, "❌ Quick tests failed: %d\n", result);
            return 1;
        }
        goto cleanup;
    }
    
    // Initialize library for comprehensive tests
    result = hello_init();
    if (result != HELLO_SUCCESS) {
        fprintf(stderr, "❌ Failed to initialize library: %d\n", result);
        return 1;
    }
    
    // Run requested tests
    if (test_all || test_library) {
        result = test_library_functions(verbose);
        if (result != HELLO_SUCCESS) {
            fprintf(stderr, "❌ Library tests failed: %d\n", result);
            goto cleanup;
        }
    }
    
    if (test_all || test_system) {
        result = test_system_functions(verbose);
        if (result != HELLO_SUCCESS) {
            fprintf(stderr, "❌ System tests failed: %d\n", result);
            goto cleanup;
        }
    }
    
    if (test_all || test_gpio) {
        result = test_gpio_functions(verbose);
        if (result != HELLO_SUCCESS) {
            fprintf(stderr, "❌ GPIO tests failed: %d\n", result);
            goto cleanup;
        }
    }
    
    if (test_all || test_board) {
        result = test_board_functions(verbose);
        if (result != HELLO_SUCCESS) {
            fprintf(stderr, "❌ Board tests failed: %d\n", result);
            goto cleanup;
        }
    }
    
    printf("\n🎉 All requested tests completed successfully!\n");
    printf("✅ Ready for Yocto deployment and production use\n");

cleanup:
    // Clean up
    hello_result_t cleanup_result = hello_cleanup();
    if (cleanup_result != HELLO_SUCCESS) {
        fprintf(stderr, "Warning: Failed to cleanup library: %d\n", cleanup_result);
    }
    
    return (result == HELLO_SUCCESS) ? 0 : 1;
}
