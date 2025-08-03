cmake_minimum_required(VERSION 3.31)
project(ZlibMinizipBundle VERSION 1.0.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 11)

# 设置编译器选项
if(MSVC)
    # 设置 UTF-8 编码
    add_compile_options(/utf-8)
    # 设置警告级别
    add_compile_options(/W4)
else()
    # GCC/Clang 编译选项
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# 配置第三方库选项
option(BUILD_SHARED_LIBS "Build shared libraries" OFF)
option(ZLIBMINIZIPBUNDLE_BUILD_TESTS "Build ZlibMinizipBundle tests" ON)

# 配置zlib-ng选项
set(ZLIB_COMPAT ON CACHE BOOL "Compile with zlib compatible API" FORCE)
set(ZLIB_ENABLE_TESTS OFF CACHE BOOL "Build test binaries" FORCE)
set(ZLIBNG_ENABLE_TESTS OFF CACHE BOOL "Test zlib-ng specific API" FORCE)
set(WITH_GTEST OFF CACHE BOOL "Build gtest_zlib" FORCE)
set(WITH_BENCHMARKS OFF CACHE BOOL "Build test/benchmarks" FORCE)
set(WITH_FUZZERS OFF CACHE BOOL "Build test/fuzz" FORCE)
set(WITH_GZFILEOP ON CACHE BOOL "Enable gzFile operations" FORCE)

# 添加zlib-ng子目录
add_subdirectory(third_party/zlib-ng)

# 配置minizip-ng选项 - 确保找到我们的 zlib-ng
set(MZ_ZLIB ON CACHE BOOL "Enables ZLIB compression" FORCE)
set(MZ_BZIP2 OFF CACHE BOOL "Enables BZIP2 compression" FORCE)
set(MZ_LZMA OFF CACHE BOOL "Enables LZMA & XZ compression" FORCE)
set(MZ_ZSTD OFF CACHE BOOL "Enables ZSTD compression" FORCE)
set(MZ_COMPAT ON CACHE BOOL "Enable compatibility layer" FORCE)
set(MZ_BUILD_TESTS OFF CACHE BOOL "Build minizip tests" FORCE)
set(MZ_BUILD_UNIT_TESTS OFF CACHE BOOL "Build minizip unit tests" FORCE)
set(MZ_FETCH_LIBS OFF CACHE BOOL "Disable fetching third-party libraries" FORCE)
set(MZ_FORCE_FETCH_LIBS OFF CACHE BOOL "Don't force fetch external libs" FORCE)

# 向 CMake 暴露 zlib-ng 的头文件和库，让 minizip-ng 正常探测
set(ZLIB_LIBRARY zlibstatic CACHE STRING "ZLIB library" FORCE)
set(ZLIB_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/third_party/zlib-ng CACHE PATH "ZLIB include directory" FORCE)
set(ZLIB_INCLUDE_DIRS ${ZLIB_INCLUDE_DIR} CACHE PATH "ZLIB include directories" FORCE)

# 添加minizip-ng子目录
add_subdirectory(third_party/minizip-ng)

# 确保 minizip-ng 能正确链接到 zlib-ng
target_link_libraries(minizip PUBLIC zlibstatic)

# 创建ZlibMinizipBundle库目标
add_library(ZlibMinizipBundle INTERFACE)
add_library(ZlibMinizipBundle::ZlibMinizipBundle ALIAS ZlibMinizipBundle)

# 链接依赖库到接口库
target_link_libraries(ZlibMinizipBundle INTERFACE
    zlibstatic
    minizip
)

# 设置接口包含目录
target_include_directories(ZlibMinizipBundle INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/third_party/zlib-ng>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/third_party/zlib-ng>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/third_party/minizip-ng>
    $<INSTALL_INTERFACE:include>
)

# 创建测试可执行文件（可选）
if(ZLIBMINIZIPBUNDLE_BUILD_TESTS)
    add_executable(ZlibMinizipBundle_test main.cpp)
    target_link_libraries(ZlibMinizipBundle_test ZlibMinizipBundle::ZlibMinizipBundle)
endif()

# 注意：为了避免复杂的导出冲突，我们主要支持作为子项目使用
# 如果需要安装功能，可以后续添加更复杂的配置

# 可选：简单的安装配置（仅用于开发测试）
option(ZLIBMINIZIPBUNDLE_ENABLE_INSTALL "Enable install targets" OFF)

if(ZLIBMINIZIPBUNDLE_ENABLE_INSTALL)
    include(GNUInstallDirs)
    
    # 只安装我们的接口库
    install(TARGETS ZlibMinizipBundle
        EXPORT ZlibMinizipBundleTargets
        INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    )
    
    # 安装主要头文件
    install(FILES
        ${CMAKE_CURRENT_BINARY_DIR}/third_party/zlib-ng/zconf.h
        ${CMAKE_CURRENT_BINARY_DIR}/third_party/zlib-ng/zlib.h
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    )
    
    install(DIRECTORY
        ${CMAKE_CURRENT_SOURCE_DIR}/third_party/minizip-ng/
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
        FILES_MATCHING PATTERN "*.h"
        PATTERN "test*" EXCLUDE
        PATTERN "fuzz*" EXCLUDE
    )
    
    # 导出目标
    install(EXPORT ZlibMinizipBundleTargets
        FILE ZlibMinizipBundleTargets.cmake
        NAMESPACE ZlibMinizipBundle::
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/ZlibMinizipBundle
    )
endif()

# 显示构建配置信息
message(STATUS "")
message(STATUS "ZlibMinizipBundle Build Configuration:")
message(STATUS "  Build Type:     ${CMAKE_BUILD_TYPE}")
message(STATUS "  Build Shared:   ${BUILD_SHARED_LIBS}")
message(STATUS "  Build Tests:    ${ZLIBMINIZIPBUNDLE_BUILD_TESTS}")
message(STATUS "")
