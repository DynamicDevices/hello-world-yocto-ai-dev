#!/bin/bash
# Stop debug session for Hello World Yocto Development

TARGET_IP="${TARGET_IP:-62.3.79.162}"
TARGET_USER="${TARGET_USER:-fio}"
TARGET_PASSWORD="${TARGET_PASSWORD:-fio}"

echo "=== Stopping Debug Session ==="
echo "Target: ${TARGET_USER}@${TARGET_IP}"

# Kill gdbserver on target
echo "🔄 Stopping gdbserver..."
sshpass -p ${TARGET_PASSWORD} ssh -o StrictHostKeyChecking=no \
    ${TARGET_USER}@${TARGET_IP} "pkill -f gdbserver || true"

echo "✅ Debug session stopped"
echo "🐛 GDB server terminated on target board"
