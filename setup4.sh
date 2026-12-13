#!/usr/bin/env bash

set -e

echo "Detecting distro..."

# Detect distro
if [ -f /etc/os-release ]; then
    . /etc/os-release
    DISTRO=$ID
else
    echo "Cannot detect Linux distro!"
    exit 1
fi

echo "Detected: $DISTRO"

# Function to check command exists
command_exists() {
    command -v "$1" &> /dev/null
}

install_deps() {

    case "$DISTRO" in
        fedora|rhel|centos)
            echo "Using dnf..."
            sudo dnf install -y \
                gcc-c++ \
                cmake \
                ninja-build \
                raylib-devel \
                nlohmann-json-devel \
                mesa-libGL-devel \
                libX11-devel
            ;;

        ubuntu|debian)
            echo "Using apt..."
            sudo apt update
            sudo apt install -y \
                g++ \
                cmake \
                ninja-build \
                libraylib-dev \
                nlohmann-json3-dev \
                libgl1-mesa-dev \
                libx11-dev
            ;;

        arch)
            echo "Using pacman..."
            sudo pacman -Sy --noconfirm \
                gcc \
                cmake \
                ninja \
                raylib \
                nlohmann-json \
                mesa \
                libx11
            ;;

        *)
            echo "Unsupported distro: $DISTRO"
            exit 1
            ;;
    esac
}

echo "Checking dependencies..."

NEED_INSTALL=false

# Compiler check
if ! command_exists g++; then
    echo "g++ not found"
    NEED_INSTALL=true
fi

# CMake check
if ! command_exists cmake; then
    echo "CMake not found"
    NEED_INSTALL=true
fi

# Ninja check
if ! command_exists ninja; then
    echo "Ninja not found"
    NEED_INSTALL=true
fi

# Raylib check
if ! ldconfig -p 2>/dev/null | grep -q raylib; then
    echo "raylib not found"
    NEED_INSTALL=true
fi

# nlohmann/json check
if ! printf '#include <nlohmann/json.hpp>\n' | g++ -x c++ -E - >/dev/null 2>&1; then
    echo "nlohmann/json not found"
    NEED_INSTALL=true
fi

if [ "$NEED_INSTALL" = true ]; then
    install_deps
else
    echo "All dependencies already installed"
fi

echo ""
echo "=================================="
echo "All dependencies are ready!"
echo "=================================="
echo ""
echo "You can now configure your project:"
echo "  cmake -S . -B build -G Ninja"
echo ""
echo "And compile it using:"
echo "  cmake --build build"
echo ""
