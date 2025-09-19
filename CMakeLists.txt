cmake_minimum_required(VERSION 3.16)
project(hello-world-yocto-ai-dev VERSION 1.0.0 LANGUAGES C CXX)

# Set standards
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Build configuration
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Compiler flags for different build types
set(CMAKE_C_FLAGS_DEBUG "-g3 -O0 -Wall -Wextra -DDEBUG -fno-omit-frame-pointer")
set(CMAKE_C_FLAGS_RELEASE "-O2 -Wall -Wextra -DNDEBUG -g")
set(CMAKE_CXX_FLAGS_DEBUG "-g3 -O0 -Wall -Wextra -DDEBUG -fno-omit-frame-pointer")
set(CMAKE_CXX_FLAGS_RELEASE "-O2 -Wall -Wextra -DNDEBUG -g")

# Cross-compilation support
if(CMAKE_CROSSCOMPILING)
    message(STATUS "Cross-compiling for ${CMAKE_SYSTEM_PROCESSOR}")
    add_definitions(-DCROSS_COMPILE)
    # Ensure debug info format is compatible with Yocto cross-compilation debugging
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -gdwarf-4")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -gdwarf-4")
endif()

# Machine-specific configuration for embedded targets
if(DEFINED TARGET_MACHINE)
    message(STATUS "Target Machine: ${TARGET_MACHINE}")
    string(TOUPPER ${TARGET_MACHINE} MACHINE_UPPER)
    string(REPLACE "-" "_" MACHINE_DEFINE ${MACHINE_UPPER})
    add_definitions(-DMACHINE_${MACHINE_DEFINE})
    message(STATUS "Machine Define: MACHINE_${MACHINE_DEFINE}")
else()
    message(STATUS "No target machine specified, using generic configuration")
endif()

# Include directories
include_directories(include)

# Export compile commands for IDE IntelliSense and Yocto development
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Find required packages
find_package(PkgConfig REQUIRED)

# Optional: GPIO support for embedded systems
pkg_check_modules(GPIOD libgpiod)
if(GPIOD_FOUND)
    add_definitions(-DHAVE_LIBGPIOD)
    message(STATUS "Found libgpiod: ${GPIOD_VERSION}")
    
    # Detect libgpiod version for API compatibility
    if(CMAKE_CROSSCOMPILING)
        add_definitions(-DLIBGPIOD_V2)
        message(STATUS "Cross-compiling: Using libgpiod v2.x API")
    elseif(GPIOD_VERSION VERSION_GREATER_EQUAL "2.0")
        add_definitions(-DLIBGPIOD_V2)
        message(STATUS "Using libgpiod v2.x API")
    else()
        add_definitions(-DLIBGPIOD_V1)
        message(STATUS "Using libgpiod v1.x API")
    endif()
endif()

# Source files for the library
set(LIBRARY_SOURCES
    src/hello_lib.c
    src/system_info.c
)

# Header files
set(LIBRARY_HEADERS
    include/hello_lib.h
    include/system_info.h
    include/common.h
)

# Create static library
add_library(hello_world STATIC ${LIBRARY_SOURCES})

# Create shared library
add_library(hello_world_shared SHARED ${LIBRARY_SOURCES})
set_target_properties(hello_world_shared PROPERTIES OUTPUT_NAME hello_world)

# Link optional libraries
if(GPIOD_FOUND)
    target_link_libraries(hello_world ${GPIOD_LIBRARIES})
    target_link_libraries(hello_world_shared ${GPIOD_LIBRARIES})
    target_include_directories(hello_world PRIVATE ${GPIOD_INCLUDE_DIRS})
    target_include_directories(hello_world_shared PRIVATE ${GPIOD_INCLUDE_DIRS})
endif()

# Main application
add_executable(hello_world_app src/main.c)
target_link_libraries(hello_world_app hello_world)

# Test application
add_executable(hello_world_test src/test_main.c)
target_link_libraries(hello_world_test hello_world)

# Demo application with system information
add_executable(hello_world_demo src/demo_main.c)
target_link_libraries(hello_world_demo hello_world)

# Install targets
install(TARGETS hello_world hello_world_shared hello_world_app hello_world_test hello_world_demo
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
)

# Install headers
install(FILES ${LIBRARY_HEADERS} DESTINATION include/hello_world)

# Install documentation
install(FILES 
    README.md
    docs/AI_IDE_SETUP.md
    DESTINATION share/doc/hello_world
)

# Enable testing
enable_testing()
add_test(NAME basic_test COMMAND hello_world_test)
add_test(NAME demo_test COMMAND hello_world_demo --version)

# Custom targets for Yocto development integration
add_custom_target(format
    COMMAND find src include -name "*.c" -o -name "*.h" | xargs clang-format -i
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    COMMENT "Formatting source code for Yocto development"
)

add_custom_target(update_intellisense
    COMMAND ${CMAKE_COMMAND} --build . --target all
    COMMAND ${CMAKE_COMMAND} -E copy_if_different compile_commands.json ${CMAKE_SOURCE_DIR}/.vscode/compile_commands_native.json
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Updating IntelliSense compile commands for Yocto development"
)

# CPack configuration for packaging
set(CPACK_PACKAGE_NAME "hello-world-yocto-ai-dev")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Hello World Template for Yocto AI IDE Development")
set(CPACK_PACKAGE_VENDOR "Dynamic Devices Ltd")
set(CPACK_PACKAGE_CONTACT "info@dynamicdevices.co.uk")
set(CPACK_GENERATOR "DEB;RPM;TGZ")

include(CPack)

# Print configuration summary
message(STATUS "")
message(STATUS "=== Yocto Embedded Development Configuration ===")
message(STATUS "  Project: ${PROJECT_NAME} v${PROJECT_VERSION}")
message(STATUS "  Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  C Compiler: ${CMAKE_C_COMPILER}")
message(STATUS "  Cross-Compiling: ${CMAKE_CROSSCOMPILING}")
message(STATUS "  Install Prefix: ${CMAKE_INSTALL_PREFIX}")
message(STATUS "  GPIO Support: ${GPIOD_FOUND}")
message(STATUS "  Compile Commands: ${CMAKE_EXPORT_COMPILE_COMMANDS}")
message(STATUS "==============================================")
message(STATUS "")
