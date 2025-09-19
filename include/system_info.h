#ifndef SYSTEM_INFO_H
#define SYSTEM_INFO_H

#include "common.h"

/**
 * @brief Get system architecture information
 * 
 * Returns a string describing the current system architecture,
 * useful for demonstrating cross-compilation in Yocto environments.
 * 
 * @return String describing the architecture (do not free)
 */
const char* system_get_architecture(void);

/**
 * @brief Get compiler information
 * 
 * Returns information about the compiler used to build this binary,
 * including version and target architecture for Yocto builds.
 * 
 * @return String describing the compiler (do not free)
 */
const char* system_get_compiler_info(void);

/**
 * @brief Get current timestamp
 * 
 * Returns the current system time as a formatted string.
 * Useful for demonstrating real-time debugging capabilities.
 * 
 * @param buffer Buffer to store the timestamp string
 * @param buffer_size Size of the buffer
 * @return HELLO_SUCCESS on success, error code on failure
 */
hello_result_t system_get_timestamp(char *buffer, size_t buffer_size);

/**
 * @brief Get system uptime
 * 
 * Returns the system uptime in seconds, demonstrating system
 * call integration in Yocto embedded environments.
 * 
 * @param uptime_seconds Pointer to store uptime in seconds
 * @return HELLO_SUCCESS on success, error code on failure
 */
hello_result_t system_get_uptime(long *uptime_seconds);

/**
 * @brief Get memory usage information
 * 
 * Retrieves basic memory usage statistics, useful for
 * embedded system monitoring and Yocto image optimization.
 * 
 * @param total_kb Pointer to store total memory in KB (can be NULL)
 * @param available_kb Pointer to store available memory in KB (can be NULL)
 * @return HELLO_SUCCESS on success, error code on failure
 */
hello_result_t system_get_memory_info(long *total_kb, long *available_kb);

/**
 * @brief Get Yocto build information
 * 
 * Attempts to retrieve Yocto-specific build information from
 * the target system, if available.
 * 
 * @param buffer Buffer to store Yocto info string
 * @param buffer_size Size of the buffer
 * @return HELLO_SUCCESS on success, error code on failure
 */
hello_result_t system_get_yocto_info(char *buffer, size_t buffer_size);

/**
 * @brief Print comprehensive system information
 * 
 * Displays all available system information in a formatted output,
 * demonstrating the complete Yocto development environment setup.
 * 
 * @return HELLO_SUCCESS on success, error code on failure
 */
hello_result_t system_print_info(void);

#endif // SYSTEM_INFO_H