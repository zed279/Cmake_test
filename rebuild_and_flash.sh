#!/bin/bash
# 一键重新编译并烧录 STM32 固件（优化版）

set -e

PROJECT_DIR="$(pwd)"
BUILD_DIR="$PROJECT_DIR/build"
TOOLCHAIN_FILE="$PROJECT_DIR/arm-none-eabi-toolchain.cmake"
ELF_FILE="$BUILD_DIR/Cmake_test"
HEX_FILE="$BUILD_DIR/Cmake_test.hex"

# 1. 清理
rm -rf "$BUILD_DIR"

# 2. CMake 配置
cmake -B "$BUILD_DIR" -GNinja -DCMAKE_TOOLCHAIN_FILE="$TOOLCHAIN_FILE"

# 3. 编译
ninja -C "$BUILD_DIR"

# 4. 检查 ELF 文件
if [ ! -f "$ELF_FILE" ]; then
    echo "? ELF 文件不存在：$ELF_FILE"
    exit 1
fi

# 5. 生成 HEX 文件
arm-none-eabi-objcopy -O ihex "$ELF_FILE" "$HEX_FILE"

# 6. 路径转换
if command -v cygpath >/dev/null 2>&1; then
    HEX_FILE_WIN=$(cygpath -m "$HEX_FILE")
else
    HEX_FILE_WIN=${HEX_FILE/#\/c\//C:/}
    HEX_FILE_WIN=${HEX_FILE_WIN//\//\\}
fi

echo "转换后路径: $HEX_FILE_WIN"

# 7. 烧录
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg \
    -c "adapter speed 1000" \
    -c "program $HEX_FILE_WIN verify reset exit"


