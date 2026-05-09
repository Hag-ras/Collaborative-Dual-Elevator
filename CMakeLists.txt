cmake_minimum_required(VERSION 3.30)

project(dual-elevator C)

set(CMAKE_C_STANDARD                11)
set(CMAKE_C_STANDARD_REQUIRED       ON)
set(CMAKE_C_EXTENSIONS              ON)
enable_language(ASM)

set(PROJECT_PATH                         ${CMAKE_CURRENT_SOURCE_DIR})
include(cmake/Device.cmake)
include(cmake/SourceList.cmake)
include(cmake/IncludeList.cmake)

set(LINKER_SCRIPTS_BASE_DIR              ${PROJECT_PATH}/STM32-base/linker/)
set(STARTUP_BASE_DIR                     ${PROJECT_PATH}/STM32-base/startup/)

# ============================================================
#  Build target selection: -DBUILD_MASTER=ON (default) or OFF
# ============================================================
option(BUILD_MASTER "Build Master MCU firmware (ON) or Slave (OFF)" ON)

if(BUILD_MASTER)
    set(EXECUTABLE  elevator-master)
    set(MAIN_FILE   ${PROJECT_PATH}/src/master_main.c)
    set(MCU_DEFINE  MASTER_MCU)
else()
    set(EXECUTABLE  elevator-slave)
    set(MAIN_FILE   ${PROJECT_PATH}/src/slave_main.c)
    set(MCU_DEFINE  SLAVE_MCU)
endif()

# Remove both main files from auto-glob, then add the selected one
list(FILTER SOURCE_LIST EXCLUDE REGEX ".*/src/master_main\\.c$")
list(FILTER SOURCE_LIST EXCLUDE REGEX ".*/src/slave_main\\.c$")
list(FILTER SOURCE_LIST EXCLUDE REGEX ".*/src/main\\.c$")

# Executable
add_executable(${EXECUTABLE}
        ${SOURCE_LIST}
        ${MAIN_FILE}
        ${STARTUP_BASE_DIR}/${SERIES_FOLDER}/${MAPPED_DEVICE}.s
)
# Include
target_include_directories(${EXECUTABLE} PUBLIC ${INCLUDE_LIST})
# Project symbols
target_compile_definitions(${EXECUTABLE} PUBLIC ${COMPILER_DEFINE} ${MCU_DEFINE})
# Compiler options
target_compile_options(${EXECUTABLE} PUBLIC
        ${CPU_PARAMETERS}
        -Wall
        -Wpedantic
        -Wno-unused-parameter
)

# Linker options
target_link_options(${EXECUTABLE} PRIVATE
        ${CPU_PARAMETERS}
        -L${LINKER_SCRIPTS_BASE_DIR}
        -T${LINKER_SCRIPTS_BASE_DIR}/${SERIES_FOLDER}/${DEVICE}.ld
        -Xlinker --gc-sections
        -Wl,-Map=${EXECUTABLE}.map
        --specs=nano.specs
)

# Execute post-build to print size
add_custom_command(TARGET ${EXECUTABLE} POST_BUILD
        COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${EXECUTABLE}>
)
# Convert output to hex and binary
add_custom_command(TARGET ${EXECUTABLE} POST_BUILD
        COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:${EXECUTABLE}> ${EXECUTABLE}.hex
)

add_custom_command(TARGET ${EXECUTABLE} POST_BUILD
        COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${EXECUTABLE}> ${EXECUTABLE}.bin
)
