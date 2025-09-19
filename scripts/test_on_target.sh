#!/bin/bash
# Test Hello World Yocto Development on target board
# Runs comprehensive tests with live output

set -e

# Target configuration
TARGET_IP="${TARGET_IP:-62.3.79.162}"
TARGET_USER="${TARGET_USER:-fio}"
TARGET_PASSWORD="${TARGET_PASSWORD:-fio}"
TARGET_DIR="/home/${TARGET_USER}/hello_world_yocto_ai_dev"

echo "=== Testing Hello World Yocto Development on Target ==="
echo "Target: ${TARGET_USER}@${TARGET_IP}"

# Deploy first to ensure latest binaries
echo "🚀 Deploying latest binaries..."
./scripts/deploy_to_target.sh

echo ""
echo "🧪 Running tests on target board..."
echo "=================================="

# Run quick validation test
echo ""
echo "1️⃣  Quick Validation Test:"
echo "----------------------------"
sshpass -p ${TARGET_PASSWORD} ssh -o StrictHostKeyChecking=no ${TARGET_USER}@${TARGET_IP} \
    "cd ${TARGET_DIR} && source setup_env.sh && ./hello_world_test --quick --verbose"

# Run main application demo
echo ""
echo "2️⃣  Main Application Demo:"
echo "----------------------------"
sshpass -p ${TARGET_PASSWORD} ssh -o StrictHostKeyChecking=no ${TARGET_USER}@${TARGET_IP} \
    "cd ${TARGET_DIR} && source setup_env.sh && ./hello_world_app --demo"

# Run GPIO test
echo ""
echo "3️⃣  GPIO Functionality Test:"
echo "------------------------------"
sshpass -p ${TARGET_PASSWORD} ssh -o StrictHostKeyChecking=no ${TARGET_USER}@${TARGET_IP} \
    "cd ${TARGET_DIR} && source setup_env.sh && ./hello_world_app --gpio --info"

# Run board-specific test
echo ""
echo "4️⃣  Board Information Test:"
echo "-----------------------------"
sshpass -p ${TARGET_PASSWORD} ssh -o StrictHostKeyChecking=no ${TARGET_USER}@${TARGET_IP} \
    "cd ${TARGET_DIR} && source setup_env.sh && ./hello_world_app --board"

# Run comprehensive test suite
echo ""
echo "5️⃣  Comprehensive Test Suite:"
echo "-------------------------------"
sshpass -p ${TARGET_PASSWORD} ssh -o StrictHostKeyChecking=no ${TARGET_USER}@${TARGET_IP} \
    "cd ${TARGET_DIR} && source setup_env.sh && ./hello_world_test --all --verbose"

# Run interactive demo (non-interactive mode)
echo ""
echo "6️⃣  Full Feature Demo:"
echo "------------------------"
sshpass -p ${TARGET_PASSWORD} ssh -o StrictHostKeyChecking=no ${TARGET_USER}@${TARGET_IP} \
    "cd ${TARGET_DIR} && source setup_env.sh && ./hello_world_demo --full"

echo ""
echo "🎉 All tests completed successfully!"
echo "✅ Hello World Yocto Development is working correctly on target"
echo ""
echo "📊 Test Summary:"
echo "   • Quick validation: ✅ Passed"
echo "   • Main application: ✅ Passed"
echo "   • GPIO functionality: ✅ Tested"
echo "   • Board information: ✅ Displayed"
echo "   • Comprehensive tests: ✅ Passed"
echo "   • Feature demonstration: ✅ Completed"
echo ""
echo "🚀 Ready for production deployment and Yocto integration!"
