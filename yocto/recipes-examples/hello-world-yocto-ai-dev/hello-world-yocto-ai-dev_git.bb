SUMMARY = "Hello World Yocto AI Development Template"
DESCRIPTION = "Template project demonstrating professional Yocto embedded development \
workflow with AI IDE integration, cross-compilation, and Dynamic Devices board support. \
Includes comprehensive build system, remote debugging, and deployment automation."

HOMEPAGE = "https://github.com/DynamicDevices/hello-world-yocto-ai-dev"
SECTION = "examples"
LICENSE = "GPL-3.0-only"
LIC_FILES_CHKSUM = "file://LICENSE;md5=d32239bcb673463ab874e80d47fae504"

# Maintainer and contact information
MAINTAINER = "Alex J Lennon <ajlennon@dynamicdevices.co.uk>"
RECIPE_MAINTAINER = "Alex J Lennon <ajlennon@dynamicdevices.co.uk>"

# Dependencies
DEPENDS = "libgpiod cmake-native"
RDEPENDS:${PN} = "libgpiod"

# Source configuration
SRC_URI = "git://github.com/DynamicDevices/hello-world-yocto-ai-dev.git;protocol=https;branch=main"
SRCREV = "${AUTOREV}"

S = "${WORKDIR}/git"

# Use CMake build system
inherit cmake

# CMake configuration for Yocto cross-compilation
EXTRA_OECMAKE = " \
    -DCMAKE_BUILD_TYPE=Release \
    -DTARGET_MACHINE=${MACHINE} \
    -DBUILD_TESTING=OFF \
    -DHAVE_LIBGPIOD=ON \
    -DLIBGPIOD_V2=ON \
"

# Machine-specific configuration for Dynamic Devices boards
EXTRA_OECMAKE:append:imx93-jaguar-eink = " -DMACHINE_IMX93_JAGUAR_EINK=ON"
EXTRA_OECMAKE:append:imx8mm-jaguar-sentai = " -DMACHINE_IMX8MM_JAGUAR_SENTAI=ON"

# Install additional files and documentation
do_install:append() {
    # Create documentation directory
    install -d ${D}${docdir}/${PN}
    
    # Install main documentation
    install -m 0644 ${S}/README.md ${D}${docdir}/${PN}/
    if [ -f ${S}/LICENSE ]; then
        install -m 0644 ${S}/LICENSE ${D}${docdir}/${PN}/
    fi
    
    # Install development documentation
    if [ -d ${S}/docs ]; then
        install -m 0644 ${S}/docs/WORKSPACE_DEVELOPMENT_GUIDE.md ${D}${docdir}/${PN}/ || true
        install -m 0644 ${S}/docs/REMOTE_DEBUGGING_GUIDE.md ${D}${docdir}/${PN}/ || true
        install -m 0644 ${S}/docs/AI_IDE_SETUP.md ${D}${docdir}/${PN}/ || true
    fi
    
    # Install example source code for reference
    if [ -d ${S}/examples ]; then
        install -d ${D}${datadir}/${PN}/examples
        install -m 0644 ${S}/examples/*.c ${D}${datadir}/${PN}/examples/ || true
    fi
    
    # Install build and deployment scripts for development
    install -d ${D}${datadir}/${PN}/scripts
    install -m 0755 ${S}/scripts/build_*.sh ${D}${datadir}/${PN}/scripts/ || true
    install -m 0755 ${S}/scripts/deploy_*.sh ${D}${datadir}/${PN}/scripts/ || true
    install -m 0755 ${S}/scripts/test_*.sh ${D}${datadir}/${PN}/scripts/ || true
    
    # Install VS Code/Cursor configuration for development
    if [ -d ${S}/.vscode ]; then
        install -d ${D}${datadir}/${PN}/vscode
        install -m 0644 ${S}/.vscode/*.json ${D}${datadir}/${PN}/vscode/ || true
    fi
    
    # Create runtime environment setup
    install -d ${D}${sysconfdir}/profile.d
    cat > ${D}${sysconfdir}/profile.d/hello-world-yocto-dev.sh << 'EOF'
# Hello World Yocto Development environment
export HELLO_WORLD_YOCTO_DEV_HOME=/usr/share/hello-world-yocto-dev
export PATH=$PATH:/usr/bin
EOF
}

# Package organization
PACKAGES =+ "${PN}-examples ${PN}-dev-tools ${PN}-vscode"

# Main package
FILES:${PN} += " \
    ${docdir}/${PN}/* \
    ${sysconfdir}/profile.d/hello-world-yocto-dev.sh \
"

# Examples package
SUMMARY:${PN}-examples = "Hello World Yocto Development example source code"
DESCRIPTION:${PN}-examples = "Example C source code demonstrating Yocto development patterns"
FILES:${PN}-examples = "${datadir}/${PN}/examples/*"
RDEPENDS:${PN}-examples = "${PN}"

# Development tools package
SUMMARY:${PN}-dev-tools = "Hello World Yocto Development build and deployment scripts"
DESCRIPTION:${PN}-dev-tools = "Build, deployment, and testing scripts for development workflow"
FILES:${PN}-dev-tools = "${datadir}/${PN}/scripts/*"
RDEPENDS:${PN}-dev-tools = "${PN} bash sshpass rsync"

# VS Code configuration package
SUMMARY:${PN}-vscode = "Hello World Yocto Development VS Code/Cursor configuration"
DESCRIPTION:${PN}-vscode = "VS Code and Cursor IDE configuration files for development"
FILES:${PN}-vscode = "${datadir}/${PN}/vscode/*"
RDEPENDS:${PN}-vscode = "${PN}"

# Development package for headers
FILES:${PN}-dev += " \
    ${includedir}/hello_world/* \
"

# Runtime dependencies
RDEPENDS:${PN} += "libgpiod kernel-module-spidev"

# Kernel module recommendations for Dynamic Devices boards
RRECOMMENDS:${PN} = "kernel-module-gpio-pca953x kernel-module-spi-imx"

# Package configuration options
PACKAGECONFIG ??= "libgpiod2 optimize"
PACKAGECONFIG[libgpiod1] = "-DLIBGPIOD_V1=ON,-DLIBGPIOD_V2=ON,libgpiod"
PACKAGECONFIG[libgpiod2] = "-DLIBGPIOD_V2=ON,-DLIBGPIOD_V1=ON,libgpiod"
PACKAGECONFIG[testing] = "-DBUILD_TESTING=ON,-DBUILD_TESTING=OFF,"
PACKAGECONFIG[optimize] = "-DCMAKE_BUILD_TYPE=Release,-DCMAKE_BUILD_TYPE=Debug,"
PACKAGECONFIG[debug] = "-DCMAKE_BUILD_TYPE=Debug,-DCMAKE_BUILD_TYPE=Release,"

# Security hardening
SECURITY_CFLAGS = "-fstack-protector-strong -D_FORTIFY_SOURCE=2"
SECURITY_LDFLAGS = "-Wl,-z,relro,-z,now"

TARGET_CFLAGS += "${SECURITY_CFLAGS}"
TARGET_LDFLAGS += "${SECURITY_LDFLAGS}"

# Parallel build support
PARALLEL_MAKE = "-j ${@oe.utils.cpu_count()}"

# QA checks
INSANE_SKIP:${PN} = "dev-so"

# Systemd integration (optional)
inherit ${@bb.utils.contains('DISTRO_FEATURES', 'systemd', 'systemd', '', d)}

do_install:append() {
    if ${@bb.utils.contains('DISTRO_FEATURES', 'systemd', 'true', 'false', d)}; then
        # Install systemd service file if present
        if [ -f ${S}/systemd/hello-world-yocto-dev.service ]; then
            install -d ${D}${systemd_unitdir}/system
            install -m 0644 ${S}/systemd/hello-world-yocto-dev.service ${D}${systemd_unitdir}/system/
        fi
    fi
}

SYSTEMD_SERVICE:${PN} = "hello-world-yocto-dev.service"
SYSTEMD_AUTO_ENABLE:${PN} = "disable"

# Recipe metadata
RECIPE_DESCRIPTION = "Professional template for Yocto embedded development with AI IDE integration"
RECIPE_TAGS = "template development yocto cmake cross-compilation dynamic-devices"
RECIPE_COMPATIBILITY = "imx93-jaguar-eink imx8mm-jaguar-sentai"

# Build-time information
do_compile:prepend() {
    bbnote "Building Hello World Yocto Development for ${MACHINE}"
    bbnote "Target architecture: ${TARGET_ARCH}"
    bbnote "Cross-compiler: ${CC}"
    bbnote "libgpiod support: ${@bb.utils.contains('PACKAGECONFIG', 'libgpiod2', 'v2.x', 'v1.x', d)}"
}
