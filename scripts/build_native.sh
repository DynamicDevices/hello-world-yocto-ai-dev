#!/bin/bash
# Native build script for Hello World Yocto Development
# Builds for local development and testing

set -e

BUILD_DIR="build"
PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

echo "=== Building Hello World Yocto Development (Native) ==="
echo "Compiler: $(gcc --version | head -1)"

# Ensure we're in the project root
cd "$PROJECT_ROOT"

echo "Project root: $PROJECT_ROOT"
echo "Building in: $PROJECT_ROOT/$BUILD_DIR"

# Clean and create build directory
rm -rf ${BUILD_DIR}
mkdir -p ${BUILD_DIR}
cd ${BUILD_DIR}

# Configure with CMake for native compilation
cmake .. \
    -DCMAKE_BUILD_TYPE=Debug \
    -DBUILD_TESTING=ON \
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

# Build the project
make -j$(nproc)

# Update IntelliSense compile commands
if [ -f compile_commands.json ]; then
    echo "📝 Updating IntelliSense compile commands..."
    mkdir -p ../.vscode
    cp compile_commands.json ../.vscode/compile_commands_native.json
    echo "✅ IntelliSense updated"
fi

echo "=== Native build completed successfully ==="
echo "Binaries created:"
ls -la hello_world_* libhello_world.* 2>/dev/null || echo "Some binaries may not have been created"

echo ""
echo "🧪 Quick test commands:"
echo "   cd ${BUILD_DIR} && ./hello_world_test --quick"
echo "   cd ${BUILD_DIR} && ./hello_world_app --demo"
echo "   cd ${BUILD_DIR} && ./hello_world_demo --full"

cd ..
echo "=== Native compilation complete ==="
echo "Binaries are in: ${BUILD_DIR}/"
