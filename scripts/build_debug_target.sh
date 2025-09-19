#!/bin/bash
# Debug build script for Hello World Yocto Development
# Builds debug version with symbols for remote debugging

set -e

# Cross-compilation toolchain
export CC=aarch64-linux-gnu-gcc
export CXX=aarch64-linux-gnu-g++
export AR=aarch64-linux-gnu-ar
export STRIP=aarch64-linux-gnu-strip

BUILD_DIR="build_debug_target"
TARGET_MACHINE="${TARGET_MACHINE:-imx93-jaguar-eink}"
PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

echo "=== Building DEBUG version for ${TARGET_MACHINE} ==="
echo "Compiler: $(${CC} --version | head -1)"

# Ensure we're in the project root
cd "$PROJECT_ROOT"

echo "Project root: $PROJECT_ROOT"
echo "Building in: $PROJECT_ROOT/$BUILD_DIR"

# Clean and create build directory
rm -rf ${BUILD_DIR}
mkdir -p ${BUILD_DIR}
cd ${BUILD_DIR}

# Configure for cross-compilation with debug symbols
cmake .. \
    -DCMAKE_SYSTEM_NAME=Linux \
    -DCMAKE_SYSTEM_PROCESSOR=aarch64 \
    -DCMAKE_C_COMPILER=${CC} \
    -DCMAKE_CXX_COMPILER=${CXX} \
    -DCMAKE_FIND_ROOT_PATH_MODE_PROGRAM=NEVER \
    -DCMAKE_FIND_ROOT_PATH_MODE_LIBRARY=ONLY \
    -DCMAKE_FIND_ROOT_PATH_MODE_INCLUDE=ONLY \
    -DTARGET_MACHINE=${TARGET_MACHINE} \
    -DCMAKE_BUILD_TYPE=Debug \
    -DCMAKE_VERBOSE_MAKEFILE=ON

# Build with debug symbols
make -j$(nproc) VERBOSE=1

echo "=== Debug build complete ==="
echo "Debug binaries with symbols:"
ls -la hello_world_* libhello_world.* 2>/dev/null || true

# Verify debug symbols are present
echo "=== Verifying debug symbols ==="
for binary in hello_world_*; do
    if [ -f "$binary" ]; then
        echo "Debug info in $binary:"
        file "$binary"
        aarch64-linux-gnu-objdump -h "$binary" | grep -E "(debug|\.symtab)" || echo "  No debug sections found"
    fi
done

cd ..
echo "=== Debug binaries ready in ${BUILD_DIR}/ ==="
echo "🐛 Ready for remote debugging with GDB"
