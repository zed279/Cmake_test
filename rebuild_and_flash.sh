#!/bin/bash
# 一键重新编译并烧录 STM32 固件

set -e

echo "=========================================="
echo "  重新构建并烧录 STM32F407 固件"
echo "=========================================="

PROJECT_DIR="$(pwd)"
BUILD_DIR="$PROJECT_DIR/build"
TOOLCHAIN_FILE="$PROJECT_DIR/arm-none-eabi-toolchain.cmake"
ELF_FILE="$BUILD_DIR/Cmake_test"
HEX_FILE="$BUILD_DIR/Cmake_test.hex"

echo "? 清理旧的构建目录..."
rm -rf "$BUILD_DIR"
echo "? 清理完成"

echo "??  运行 CMake 配置..."
cmake -B "$BUILD_DIR" -GNinja -DCMAKE_TOOLCHAIN_FILE="$TOOLCHAIN_FILE"
if [ $? -ne 0 ]; then
    echo "? CMake 配置失败！"
    exit 1
fi
echo "? CMake 配置完成"

echo "? 编译项目 (Ninja)..."
ninja -C "$BUILD_DIR"
if [ $? -ne 0 ]; then
    echo "? 编译失败！"
    exit 1
fi
echo "? 编译完成"

echo "? 生成 HEX 文件..."
if [ ! -f "$ELF_FILE" ]; then
    echo "? ELF 文件不存在：$ELF_FILE"
    exit 1
fi
arm-none-eabi-objcopy -O ihex "$ELF_FILE" "$HEX_FILE"
if [ $? -ne 0 ]; then
    echo "? 生成 HEX 失败！"
    exit 1
fi
echo "? HEX 文件已生成：$HEX_FILE"

echo "? 烧录固件到 STM32..."
# 路径转换：将 /c/... 转换为 C:/...
HEX_FILE_WIN=$(cygpath -w "$HEX_FILE")
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg \
    -c "program $HEX_FILE_WIN verify reset exit"
if [ $? -ne 0 ]; then
    echo "? 烧录失败！请检查硬件连接。"
    exit 1
fi
echo "? 烧录成功！芯片已复位并运行新程序。"

echo "=========================================="
echo "  全部完成！"
echo "=========================================="
