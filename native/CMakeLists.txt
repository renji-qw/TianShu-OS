# SPDX-License-Identifier: AGPL-3.0-only
# Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
#
# native C 侧分层骨架。编译器只在构建期出现，不安装进任何最终镜像；
# build/ 为临时目录，由 .gitignore 排除，不入库。
cmake_minimum_required(VERSION 3.16)
# CMake 的 project(VERSION) 只接受纯数字段（major.minor.patch[.tweak]），
# 不接受预发布后缀；故 VERSION 用数值 1.0.3，完整版本串由 TS_VERSION 承载。
# 等价语义：project(tianshu-native VERSION 1.0.3-beta LANGUAGES C)。
project(tianshu-native VERSION 1.0.3 LANGUAGES C)
set(TS_VERSION "1.0.3-beta")

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# 通用 x86-64 基线：不默认启用 -march；仅显式指定 TS_TARGET_CPU 时才开启。
# 禁止 -ffast-math 及任何改变浮点语义的开关，禁止混淆。
set(TS_WARN -Wall -Wextra -Wpedantic -Werror)
add_compile_options(-O2 -flto ${TS_WARN})
if(DEFINED TS_TARGET_CPU AND NOT "${TS_TARGET_CPU}" STREQUAL "")
    message(STATUS "TS_TARGET_CPU=${TS_TARGET_CPU} (explicit target only)")
    add_compile_options(-march=${TS_TARGET_CPU})
endif()

enable_testing()

set(TS_INC ${CMAKE_CURRENT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/src)

# 各模块源（每模块 .c + .h，独立职责，见 ALIGN.md 登记）。
set(TS_SRCS
    src/drv/framebuffer.c
    src/drv/input.c
    src/drv/block.c
    src/codec/raster.c
    src/codec/config.c
    src/mm/pool.c
    src/mm/reclaim.c
    src/util/ring.c
    src/util/atomic.c
    src/util/time.c
    src/util/log.c
    src/ipc/ffi.c
    src/ipc/align_io.c
)

add_library(tianshu_native STATIC ${TS_SRCS})
target_include_directories(tianshu_native PUBLIC ${TS_INC})

# 对外工具：align_dump 与 Rust 同输入逐字段比对（只做 ABI 反序列化回显）。
add_executable(align_dump src/align_dump.c)
target_link_libraries(align_dump PRIVATE tianshu_native)

# 每模块一测 + align_test。
set(TS_TESTS
    test_framebuffer test_input test_block
    test_raster test_config
    test_pool test_reclaim
    test_ring test_atomic test_time test_log
    test_ffi
)
foreach(t ${TS_TESTS})
    add_executable(${t} tests/${t}.c)
    target_link_libraries(${t} PRIVATE tianshu_native)
    add_test(NAME ${t} COMMAND ${t})
endforeach()

add_executable(align_test tests/align_test.c)
target_link_libraries(align_test PRIVATE tianshu_native m)
add_test(NAME align_test COMMAND align_test
    ${CMAKE_CURRENT_SOURCE_DIR}/../evidence/align_input.bin ${CMAKE_CURRENT_SOURCE_DIR}/../evidence/align_expected.txt)
