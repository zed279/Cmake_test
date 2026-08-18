set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)

set(TOOLCHAIN_PATH "C:/DevEnv/GNU-tools-for-STM32/bin")
set(CMAKE_C_COMPILER    ${TOOLCHAIN_PATH}/arm-none-eabi-gcc.exe)
set(CMAKE_CXX_COMPILER  ${TOOLCHAIN_PATH}/arm-none-eabi-g++.exe)
set(CMAKE_ASM_COMPILER  ${TOOLCHAIN_PATH}/arm-none-eabi-gcc.exe)
set(CMAKE_AR            ${TOOLCHAIN_PATH}/arm-none-eabi-ar.exe)
set(CMAKE_OBJCOPY       ${TOOLCHAIN_PATH}/arm-none-eabi-objcopy.exe)
set(CMAKE_OBJDUMP       ${TOOLCHAIN_PATH}/arm-none-eabi-objdump.exe)

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# Target: STM32F407 Cortex-M4
set(MCPU "cortex-m4")
set(MFPU "fpv4-sp-d16")
set(MFLOAT_ABI "hard")

set(CMAKE_C_FLAGS "-mcpu=${MCPU} -mthumb -mfpu=${MFPU} -mfloat-abi=${MFLOAT_ABI}" CACHE INTERNAL "C flags")
set(CMAKE_CXX_FLAGS "-mcpu=${MCPU} -mthumb -mfpu=${MFPU} -mfloat-abi=${MFLOAT_ABI}" CACHE INTERNAL "CXX flags")
set(CMAKE_ASM_FLAGS "-mcpu=${MCPU} -mthumb -mfpu=${MFPU} -mfloat-abi=${MFLOAT_ABI}" CACHE INTERNAL "ASM flags")

