cmake_minimum_required(VERSION 3.31)
project(ZlibMinizipBundleExample)

set(CMAKE_CXX_STANDARD 17)

# 方法1：使用add_subdirectory（推荐用于开发）
# 假设ZlibMinizipBundle在上级目录
add_subdirectory(.. ZlibMinizipBundle)

# 方法2：使用find_package（推荐用于已安装的库）
# find_package(ZlibMinizipBundle REQUIRED)

# 创建示例可执行文件
add_executable(example main.cpp)

# 链接ZlibMinizipBundle库
target_link_libraries(example ZlibMinizipBundle::ZlibMinizipBundle)

# 设置编译器选项
if(MSVC)
    target_compile_options(example PRIVATE /utf-8)
endif()