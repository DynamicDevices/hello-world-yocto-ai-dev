# AI IDE Setup and Integration Guide

**Complete setup guide for Cursor and VS Code integration with Hello World Yocto AI Development**

This guide covers the comprehensive AI IDE integration features that make this project a powerful template for modern embedded development.

## 🤖 AI IDE Integration Overview

This project is specifically optimized for **AI-powered development environments**, particularly:
- **Cursor IDE** (AI-first development environment)
- **Visual Studio Code** with AI extensions
- **Any IDE** supporting Language Server Protocol (LSP)

## 🚀 Quick Setup

### Prerequisites

```bash
# Install required tools
sudo apt-get install -y \
    build-essential cmake git \
    gcc-aarch64-linux-gnu g++-aarch64-linux-gnu \
    gdb-multiarch libgpiod-dev sshpass rsync

# Install Cursor IDE (recommended)
# Download from: https://cursor.sh/
```

### Project Setup

1. **Clone and open in Cursor**:
   ```bash
   git clone https://github.com/DynamicDevices/hello-world-yocto-ai-dev.git
   cd hello-world-yocto-ai-dev
   cursor .  # or code . for VS Code
   ```

2. **Install recommended extensions** (auto-prompted):
   - C/C++ Extension Pack
   - CMake Tools
   - Python (for build scripts)

3. **Build and configure IntelliSense**:
   ```bash
   ./scripts/build_native.sh
   ```

## 🧠 AI-Enhanced Development Features

### 1. Intelligent Code Completion

**Cross-Architecture Awareness**:
- IntelliSense knows about both native (x86_64) and target (ARM64) builds
- Automatic symbol resolution across compilation targets
- Context-aware suggestions for embedded development patterns

**AI-Powered Suggestions**:
- **Cursor**: Ask AI about code patterns: "How do I add GPIO control?"
- **Smart completions**: AI suggests embedded-specific functions
- **Error resolution**: AI helps fix cross-compilation issues

### 2. Visual Remote Debugging

#### **One-Click Debugging Workflow**

1. **Set breakpoints**: Click in the gutter next to line numbers
2. **Start debugging**: Press **F5** → Select "Debug on Target Board"
3. **Automatic setup**: 
   - Builds debug version with symbols
   - Deploys to target board (62.3.79.162)
   - Starts gdbserver automatically
   - Connects debugger to target

#### **Debug Configurations Available**

| Configuration | Purpose | Usage |
|---------------|---------|-------|
| **Debug on Target Board** | Remote ARM64 debugging | F5 → Select this for target debugging |
| **Debug Native App** | Local x86_64 debugging | F5 → For local development |
| **Debug Native Tests** | Test suite debugging | F5 → Debug test failures |
| **Attach to Target Process** | Attach to running process | For debugging running applications |

#### **Visual Debugging Features**

**Breakpoint Management**:
- ✅ **Click to set/remove** breakpoints
- ✅ **Conditional breakpoints**: Right-click → Add condition
- ✅ **Logpoints**: Print values without stopping execution
- ✅ **Function breakpoints**: Break on function entry

**Variable Inspection**:
- ✅ **Watch window**: Monitor specific variables
- ✅ **Locals panel**: See all local variables and their values
- ✅ **Hover inspection**: Mouse over variables to see values
- ✅ **Memory view**: Inspect raw memory contents

**Execution Control**:
- ✅ **F5**: Continue execution
- ✅ **F10**: Step over (next line)
- ✅ **F11**: Step into (enter functions)
- ✅ **Shift+F11**: Step out (exit current function)
- ✅ **Ctrl+Shift+F5**: Restart debugging

### 3. AI-Assisted Problem Solving

#### **Cursor AI Integration**

**Code Analysis**:
```
Ask Cursor: "Why is this GPIO initialization failing?"
AI Response: Analyzes your code and suggests libgpiod v2.x API fixes
```

**Debugging Help**:
```
Ask Cursor: "Explain this ARM64 assembly in the disassembly view"
AI Response: Breaks down the assembly instructions and their purpose
```

**Cross-Compilation Issues**:
```
Ask Cursor: "Fix this cross-compilation error for ARM64"
AI Response: Suggests proper compiler flags and library paths
```

#### **Smart Error Resolution**

- **Compilation errors**: AI suggests fixes for cross-compilation issues
- **Runtime errors**: AI analyzes crash dumps and suggests solutions
- **Performance issues**: AI recommends optimization strategies

### 4. Automated Build Integration

#### **Build Tasks (Ctrl+Shift+P → "Tasks: Run Task")**

| Task | Description | Shortcut |
|------|-------------|----------|
| **Build Native** | Local development build | Ctrl+Shift+B |
| **Build Cross-Compile** | ARM64 target build | - |
| **Deploy to Target** | Upload binaries to board | - |
| **Test on Target** | Run comprehensive tests | - |
| **Build Debug Target** | Debug build for remote debugging | - |

#### **Integrated Terminal**

- **Environment variables**: Pre-configured for target board
- **Script execution**: All build scripts run in IDE terminal
- **Live output**: See build/deploy progress in real-time

## 🔧 Configuration Details

### IntelliSense Configuration

The project includes two IntelliSense configurations:

#### **Linux-Native** (Development)
```json
{
    "name": "Linux-Native",
    "compilerPath": "/usr/bin/gcc",
    "intelliSenseMode": "linux-gcc-x64",
    "compileCommands": "${workspaceFolder}/.vscode/compile_commands_native.json"
}
```

#### **Linux-Cross-ARM64** (Target)
```json
{
    "name": "Linux-Cross-ARM64", 
    "compilerPath": "/usr/bin/aarch64-linux-gnu-gcc",
    "intelliSenseMode": "linux-gcc-arm64",
    "defines": ["CROSS_COMPILE", "MACHINE_IMX93_JAGUAR_EINK"]
}
```

### Debug Configuration

#### **Remote Debugging Setup**
```json
{
    "name": "Debug on Target Board",
    "type": "cppdbg",
    "miDebuggerPath": "/usr/bin/gdb-multiarch",
    "miDebuggerServerAddress": "62.3.79.162:2345",
    "setupCommands": [
        {"text": "set architecture aarch64"},
        {"text": "set sysroot /usr/aarch64-linux-gnu"}
    ]
}
```

## 🎯 Development Workflows

### 1. Feature Development Workflow

```mermaid
graph LR
    A[Edit Code] --> B[AI Suggestions]
    B --> C[Build Native]
    C --> D[Local Testing]
    D --> E[Cross-Compile]
    E --> F[Deploy to Target]
    F --> G[Remote Debug]
    G --> A
```

**Steps**:
1. **Edit code** with AI-powered completions
2. **Build locally**: `Ctrl+Shift+B`
3. **Test locally**: Run native tests
4. **Cross-compile**: `./scripts/build_for_target.sh`
5. **Deploy**: `./scripts/deploy_to_target.sh`
6. **Debug remotely**: Press `F5` → "Debug on Target Board"

### 2. Debugging Workflow

```mermaid
graph TD
    A[Issue Detected] --> B[Set Breakpoints]
    B --> C[Press F5]
    C --> D[Select Debug Config]
    D --> E[Auto Deploy & Connect]
    E --> F[Visual Debugging]
    F --> G[Fix Issue]
    G --> H[Test Fix]
```

**Steps**:
1. **Identify issue** in code or tests
2. **Set breakpoints** by clicking in gutter
3. **Start debugging**: Press `F5`
4. **Select configuration**: "Debug on Target Board"
5. **Debug visually**: Inspect variables, step through code
6. **Fix and verify**: Make changes and re-test

### 3. AI-Assisted Development

#### **Code Generation**
```
Prompt: "Generate a function to read GPIO pin state using libgpiod v2"
AI: Provides complete function with error handling
```

#### **Code Review**
```
Prompt: "Review this embedded C code for best practices"
AI: Suggests improvements for memory safety, error handling
```

#### **Documentation**
```
Prompt: "Add Doxygen comments to this function"
AI: Generates comprehensive API documentation
```

## 🛠️ Advanced Features

### 1. Multi-Target Development

**Switch between targets easily**:
- Change `TARGET_MACHINE` environment variable
- Rebuild with different board configurations
- Debug on different Dynamic Devices boards

### 2. Performance Profiling

**Integrated profiling**:
- Build with profiling flags
- Analyze performance on target hardware
- AI-assisted optimization suggestions

### 3. Memory Debugging

**Advanced debugging tools**:
- Memory view for inspecting raw memory
- Watch expressions for complex data structures
- AI analysis of memory usage patterns

## 🔍 Troubleshooting

### Common Issues

#### **IntelliSense Not Working**
```bash
# Rebuild compile commands
./scripts/build_native.sh
# Check .vscode/compile_commands_native.json exists
```

#### **Remote Debugging Connection Failed**
```bash
# Check target board connectivity
ping 62.3.79.162
# Verify gdbserver is running
./scripts/start_debug_session.sh
```

#### **Cross-Compilation Errors**
```bash
# Install ARM64 toolchain
sudo apt-get install gcc-aarch64-linux-gnu g++-aarch64-linux-gnu
```

### AI Debugging Assistant

**Ask Cursor for help**:
- "Why can't I connect to the remote debugger?"
- "How do I fix this cross-compilation error?"
- "Explain this ARM64 assembly code"

## 📚 Additional Resources

### Documentation
- **[Remote Debugging Guide](REMOTE_DEBUGGING_GUIDE.md)** - Detailed GDB setup
- **[Workspace Development Guide](WORKSPACE_DEVELOPMENT_GUIDE.md)** - Complete workflow

### AI IDE Resources
- **Cursor Documentation**: [cursor.sh/docs](https://cursor.sh/docs)
- **VS Code C++ Extension**: [Microsoft C++ Extension](https://marketplace.visualstudio.com/items?itemName=ms-vscode.cpptools)

### Dynamic Devices Support
- **Website**: [dynamicdevices.co.uk](https://dynamicdevices.co.uk)
- **Contact**: info@dynamicdevices.co.uk
- **Maintainer**: Alex J Lennon <ajlennon@dynamicdevices.co.uk>

---

This AI IDE integration makes embedded development as intuitive and powerful as modern web development, bringing the benefits of AI-assisted coding to the embedded systems world.
