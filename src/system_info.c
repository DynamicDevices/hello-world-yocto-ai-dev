#include "system_info.h"
#include <sys/utsname.h>
#include <sys/sysinfo.h>

const char* system_get_architecture(void) {
    static struct utsname uname_info;
    static int initialized = 0;
    
    if (!initialized) {
        if (uname(&uname_info) != 0) {
            return "unknown";
        }
        initialized = 1;
    }
    
    return uname_info.machine;
}

const char* system_get_compiler_info(void) {
    static char compiler_info[256];
    static int initialized = 0;
    
    if (!initialized) {
#ifdef __GNUC__
        snprintf(compiler_info, sizeof(compiler_info), 
                "GCC %d.%d.%d", __GNUC__, __GNUC_MINOR__, __GNUC_PATCHLEVEL__);
#ifdef CROSS_COMPILE
        strncat(compiler_info, " (cross-compiler)", sizeof(compiler_info) - strlen(compiler_info) - 1);
#endif
#elif defined(__clang__)
        snprintf(compiler_info, sizeof(compiler_info), 
                "Clang %d.%d.%d", __clang_major__, __clang_minor__, __clang_patchlevel__);
#else
        SAFE_STRNCPY(compiler_info, "Unknown compiler", sizeof(compiler_info));
#endif
        initialized = 1;
    }
    
    return compiler_info;
}

hello_result_t system_get_timestamp(char *buffer, size_t buffer_size) {
    if (!buffer || buffer_size == 0) {
        return HELLO_ERROR_INVALID_PARAM;
    }
    
    time_t current_time;
    struct tm *time_info;
    
    time(&current_time);
    time_info = localtime(&current_time);
    
    if (!time_info) {
        return HELLO_ERROR_SYSTEM;
    }
    
    if (strftime(buffer, buffer_size, "%Y-%m-%d %H:%M:%S %Z", time_info) == 0) {
        return HELLO_ERROR_SYSTEM;
    }
    
    return HELLO_SUCCESS;
}

hello_result_t system_get_uptime(long *uptime_seconds) {
    if (!uptime_seconds) {
        return HELLO_ERROR_INVALID_PARAM;
    }
    
    struct sysinfo sys_info;
    
    if (sysinfo(&sys_info) != 0) {
        return HELLO_ERROR_SYSTEM;
    }
    
    *uptime_seconds = sys_info.uptime;
    return HELLO_SUCCESS;
}

hello_result_t system_get_memory_info(long *total_kb, long *available_kb) {
    struct sysinfo sys_info;
    
    if (sysinfo(&sys_info) != 0) {
        return HELLO_ERROR_SYSTEM;
    }
    
    if (total_kb) {
        *total_kb = (sys_info.totalram * sys_info.mem_unit) / 1024;
    }
    
    if (available_kb) {
        *available_kb = (sys_info.freeram * sys_info.mem_unit) / 1024;
    }
    
    return HELLO_SUCCESS;
}

hello_result_t system_get_yocto_info(char *buffer, size_t buffer_size) {
    if (!buffer || buffer_size == 0) {
        return HELLO_ERROR_INVALID_PARAM;
    }
    
    FILE *fp;
    char line[256];
    
    // Try to read Yocto version information
    fp = fopen("/etc/os-release", "r");
    if (fp) {
        while (fgets(line, sizeof(line), fp)) {
            if (strncmp(line, "PRETTY_NAME=", 12) == 0) {
                // Extract the pretty name, removing quotes
                char *start = strchr(line, '"');
                if (start) {
                    start++; // Skip opening quote
                    char *end = strrchr(start, '"');
                    if (end) {
                        *end = '\0';
                        SAFE_STRNCPY(buffer, start, buffer_size);
                        fclose(fp);
                        return HELLO_SUCCESS;
                    }
                }
            }
        }
        fclose(fp);
    }
    
    // Try alternative Yocto identification
    fp = fopen("/etc/version", "r");
    if (fp) {
        if (fgets(buffer, buffer_size, fp)) {
            // Remove newline
            char *newline = strchr(buffer, '\n');
            if (newline) *newline = '\0';
            fclose(fp);
            return HELLO_SUCCESS;
        }
        fclose(fp);
    }
    
    // Fallback - check for common Yocto indicators
    struct utsname uname_info;
    if (uname(&uname_info) == 0) {
        if (strstr(uname_info.version, "yocto") || 
            strstr(uname_info.version, "poky") ||
            strstr(uname_info.version, "lmp")) {
            snprintf(buffer, buffer_size, "Yocto-based system (%s)", uname_info.sysname);
            return HELLO_SUCCESS;
        }
    }
    
    // No Yocto information found
    SAFE_STRNCPY(buffer, "Non-Yocto system", buffer_size);
    return HELLO_SUCCESS;
}

hello_result_t system_print_info(void) {
    struct utsname uname_info;
    char timestamp[64];
    char yocto_info[256];
    long uptime_seconds;
    long total_memory_kb, available_memory_kb;
    
    printf("   📊 System Information:\n");
    
    // Basic system info
    if (uname(&uname_info) == 0) {
        printf("      • OS: %s %s\n", uname_info.sysname, uname_info.release);
        printf("      • Architecture: %s\n", uname_info.machine);
        printf("      • Hostname: %s\n", uname_info.nodename);
    }
    
    // Compiler information
    printf("      • Compiler: %s\n", system_get_compiler_info());
    
    // Current time
    if (system_get_timestamp(timestamp, sizeof(timestamp)) == HELLO_SUCCESS) {
        printf("      • Current Time: %s\n", timestamp);
    }
    
    // System uptime
    if (system_get_uptime(&uptime_seconds) == HELLO_SUCCESS) {
        long days = uptime_seconds / 86400;
        long hours = (uptime_seconds % 86400) / 3600;
        long minutes = (uptime_seconds % 3600) / 60;
        printf("      • Uptime: %ld days, %ld hours, %ld minutes\n", days, hours, minutes);
    }
    
    // Memory information
    if (system_get_memory_info(&total_memory_kb, &available_memory_kb) == HELLO_SUCCESS) {
        printf("      • Memory: %ld MB total, %ld MB available\n", 
               total_memory_kb / 1024, available_memory_kb / 1024);
    }
    
    // Yocto information
    if (system_get_yocto_info(yocto_info, sizeof(yocto_info)) == HELLO_SUCCESS) {
        printf("      • Distribution: %s\n", yocto_info);
    }
    
    // Build-specific information
#ifdef CROSS_COMPILE
    printf("      • Build Target: Cross-compiled for Yocto\n");
#else
    printf("      • Build Target: Native development\n");
#endif

#ifdef MACHINE_NAME
    printf("      • Target Machine: %s\n", MACHINE_NAME);
#endif

    return HELLO_SUCCESS;
}
