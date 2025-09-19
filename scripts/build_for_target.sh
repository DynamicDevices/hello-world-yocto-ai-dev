#!/bin/bash
# Cross-compilation script for Hello World Yocto Development
# Builds for ARM64 target boards (Dynamic Devices Edge boards)

set -e

# Cross-compilation settings
export CC=aarch64-linux-gnu-gcc
export CXX=aarch64-linux-gnu-g++
export AR=aarch64-linux-gnu-ar
export STRIP=aarch64-linux-gnu-strip

# Target-specific settings
TARGET_MACHINE="${TARGET_MACHINE:-imx93-jaguar-eink}"
BUILD_DIR="build_target"
PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

echo "=== Cross-compiling Hello World Yocto Development for ${TARGET_MACHINE} ==="
echo "Compiler: $(${CC} --version | head -1)"

# Ensure we're in the project root
cd "$PROJECT_ROOT"

echo "Project root: $PROJECT_ROOT"
echo "Building in: $PROJECT_ROOT/$BUILD_DIR"

# Clean and create build directory
rm -rf ${BUILD_DIR}
mkdir -p ${BUILD_DIR}
cd ${BUILD_DIR}

# Configure with CMake for cross-compilation
cmake .. \
    -DCMAKE_SYSTEM_NAME=Linux \
    -DCMAKE_SYSTEM_PROCESSOR=aarch64 \
    -DCMAKE_C_COMPILER=${CC} \
    -DCMAKE_CXX_COMPILER=${CXX} \
    -DCMAKE_FIND_ROOT_PATH_MODE_PROGRAM=NEVER \
    -DCMAKE_FIND_ROOT_PATH_MODE_LIBRARY=ONLY \
    -DCMAKE_FIND_ROOT_PATH_MODE_INCLUDE=ONLY \
    -DTARGET_MACHINE=${TARGET_MACHINE} \
    -DCMAKE_BUILD_TYPE=Release

# Build the project
make -j$(nproc)

echo "=== Cross-compilation completed successfully ==="
echo "Binaries created:"
ls -la hello_world_* libhello_world.* 2>/dev/null || echo "Some binaries may not have been created"

# Verify architecture
echo "=== Verifying target architecture ==="
file hello_world_* libhello_world.* 2>/dev/null || true

echo ""
echo "🎯 Target deployment ready for:"
echo "   • Dynamic Devices Edge EInk (imx93-jaguar-eink)"
echo "   • Dynamic Devices Edge AI (imx8mm-jaguar-sentai)"
echo "   • Other ARM64 Yocto-based systems"

cd ..
echo "=== Cross-compilation complete ==="
echo "Binaries are in: ${BUILD_DIR}/"
