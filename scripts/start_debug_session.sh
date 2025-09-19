#!/bin/bash
# Start debug session for Hello World Yocto Development
# Deploys debug build and starts gdbserver on target

set -e

TARGET_IP="${TARGET_IP:-62.3.79.162}"
TARGET_USER="${TARGET_USER:-fio}"
TARGET_PASSWORD="${TARGET_PASSWORD:-fio}"
TARGET_DIR="/home/${TARGET_USER}/debug_hello_world_yocto_ai_dev"
GDB_PORT="${GDB_PORT:-2345}"
EXECUTABLE="${1:-hello_world_app}"
ARGS="${2:---demo}"

echo "=== Starting Debug Session for Hello World Yocto Development ==="
echo "Target: ${TARGET_USER}@${TARGET_IP}"
echo "Executable: ${EXECUTABLE}"
echo "Arguments: ${ARGS}"

# Ensure we're in the project root
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
cd "$PROJECT_ROOT"

# Build debug version first
echo "🔨 Building debug version..."
./scripts/build_debug_target.sh

# Create target directory
echo "📁 Creating debug directory on target..."
sshpass -p ${TARGET_PASSWORD} ssh -o StrictHostKeyChecking=no \
    ${TARGET_USER}@${TARGET_IP} "mkdir -p ${TARGET_DIR}"

# Deploy debug binaries (preserve debug symbols)
echo "📦 Transferring debug binaries..."
sshpass -p ${TARGET_PASSWORD} rsync -avz -e "ssh -o StrictHostKeyChecking=no" \
    --progress build_debug_target/ ${TARGET_USER}@${TARGET_IP}:${TARGET_DIR}/

# Set permissions and library path
sshpass -p ${TARGET_PASSWORD} ssh -o StrictHostKeyChecking=no \
    ${TARGET_USER}@${TARGET_IP} \
    "chmod +x ${TARGET_DIR}/hello_world_* && echo 'export LD_LIBRARY_PATH=${TARGET_DIR}:\$LD_LIBRARY_PATH' > ${TARGET_DIR}/setup_env.sh"

# Kill any existing gdbserver
echo "🔄 Stopping any existing gdbserver..."
sshpass -p ${TARGET_PASSWORD} ssh -o StrictHostKeyChecking=no \
    ${TARGET_USER}@${TARGET_IP} "pkill -f gdbserver || true"

# Wait a moment for cleanup
sleep 2

# Start gdbserver on target
echo "🚀 Starting gdbserver for ${EXECUTABLE}..."
sshpass -p ${TARGET_PASSWORD} ssh -o StrictHostKeyChecking=no \
    ${TARGET_USER}@${TARGET_IP} \
    "cd ${TARGET_DIR} && source setup_env.sh && gdbserver :${GDB_PORT} ./${EXECUTABLE} ${ARGS}" &

# Give gdbserver time to start
sleep 3

# Verify gdbserver is running
echo "🔍 Verifying gdbserver is running..."
if sshpass -p ${TARGET_PASSWORD} ssh -o StrictHostKeyChecking=no \
    ${TARGET_USER}@${TARGET_IP} "pgrep -f gdbserver" > /dev/null; then
    echo "✅ GDB server ready on ${TARGET_IP}:${GDB_PORT}"
    echo "🐛 You can now start debugging in VS Code/Cursor"
    echo ""
    echo "Debug session details:"
    echo "  • Target: ${TARGET_IP}:${GDB_PORT}"
    echo "  • Executable: ${EXECUTABLE}"
    echo "  • Arguments: ${ARGS}"
    echo "  • Debug directory: ${TARGET_DIR}"
    echo ""
    echo "💡 In VS Code/Cursor: Press F5 and select 'Debug on Target Board'"
else
    echo "❌ Failed to start gdbserver"
    exit 1
fi
