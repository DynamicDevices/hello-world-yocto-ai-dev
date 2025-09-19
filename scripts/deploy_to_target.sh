#!/bin/bash
# Deploy Hello World Yocto Development to target board
# Optimized for Dynamic Devices Edge boards

set -e

# Target configuration - can be overridden by environment variables
TARGET_IP="${TARGET_IP:-62.3.79.162}"
TARGET_USER="${TARGET_USER:-fio}"
TARGET_PASSWORD="${TARGET_PASSWORD:-fio}"
BUILD_DIR="build_target"
TARGET_DIR="/home/${TARGET_USER}/hello_world_yocto_ai_dev"

echo "=== Deploying Hello World Yocto Development to Target ==="
echo "Target: ${TARGET_USER}@${TARGET_IP}"
echo "Directory: ${TARGET_DIR}"

# Ensure we're in the project root
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
cd "$PROJECT_ROOT"

# Always build to ensure up-to-date binaries
echo "🔨 Building cross-compiled binaries..."
./scripts/build_for_target.sh

echo "✅ Build complete - deploying to target..."

# Create target directory
echo "📁 Creating target directory..."
sshpass -p ${TARGET_PASSWORD} ssh -o StrictHostKeyChecking=no \
    ${TARGET_USER}@${TARGET_IP} "mkdir -p ${TARGET_DIR}"

# Copy all binaries and libraries in single transfer
echo "📦 Copying all binaries in single transfer..."
sshpass -p ${TARGET_PASSWORD} scp -o StrictHostKeyChecking=no \
    ${BUILD_DIR}/hello_world_app \
    ${BUILD_DIR}/hello_world_test \
    ${BUILD_DIR}/hello_world_demo \
    ${BUILD_DIR}/libhello_world.so \
    ${TARGET_USER}@${TARGET_IP}:${TARGET_DIR}/

# Make binaries executable and set library path
echo "🔧 Setting permissions and library path..."
sshpass -p ${TARGET_PASSWORD} ssh -o StrictHostKeyChecking=no ${TARGET_USER}@${TARGET_IP} \
    "chmod +x ${TARGET_DIR}/hello_world_* && echo 'export LD_LIBRARY_PATH=${TARGET_DIR}:\$LD_LIBRARY_PATH' > ${TARGET_DIR}/setup_env.sh"

echo "✅ Deployment complete!"
echo "📍 Binaries are in: ${TARGET_DIR}"
echo ""
echo "🧪 Quick test commands:"
echo "   sshpass -p '${TARGET_PASSWORD}' ssh ${TARGET_USER}@${TARGET_IP} 'cd ${TARGET_DIR} && source setup_env.sh && ./hello_world_test --quick'"
echo "   sshpass -p '${TARGET_PASSWORD}' ssh ${TARGET_USER}@${TARGET_IP} 'cd ${TARGET_DIR} && source setup_env.sh && ./hello_world_app --demo'"
echo "   sshpass -p '${TARGET_PASSWORD}' ssh ${TARGET_USER}@${TARGET_IP} 'cd ${TARGET_DIR} && source setup_env.sh && ./hello_world_demo --full'"
echo ""
echo "🔗 Connect to target:"
echo "   sshpass -p '${TARGET_PASSWORD}' ssh ${TARGET_USER}@${TARGET_IP}"
