# ZlibMinizipBundle

这个项目解决了zlib-ng和minizip-ng依赖库的问题，确保minizip-ng能够正确使用zlib-ng的压缩功能。

## 功能特性

- ✅ 集成了zlib-ng高性能压缩库
- ✅ 集成了minizip-ng ZIP文件操作库
- ✅ 解决了minizip-ng与zlib-ng的依赖链接问题
- ✅ 提供了完整的测试用例
- ✅ 支持作为CMake库被其他项目依赖

## 构建项目

### 前提条件

- CMake 3.31 或更高版本
- C++17 兼容的编译器
- Git（用于克隆子模块）

### 构建步骤

```bash
# 克隆项目
git clone <your-repo-url>
cd ZlibMinizipBundle

# 创建构建目录
mkdir build && cd build

# 配置项目
cmake ..

# 构建项目
cmake --build . --config Release

# 运行测试（可选）
./ZlibMinizipBundle_test
```

## 作为依赖库使用

### 推荐方式：使用add_subdirectory

在你的项目中：

```cmake
# 添加ZlibMinizipBundle作为子目录
add_subdirectory(path/to/ZlibMinizipBundle)

# 链接到你的目标
target_link_libraries(your_target ZlibMinizipBundle::ZlibMinizipBundle)
```

### 可选方式：使用find_package（需要先安装）

如果需要安装功能，可以启用安装选项：

```bash
cd ZlibMinizipBundle/build
cmake .. -DZLIBMINIZIPBUNDLE_ENABLE_INSTALL=ON
cmake --build . --config Release
cmake --install . --prefix /path/to/install
```

然后在你的CMakeLists.txt中：

```cmake
find_package(ZlibMinizipBundle REQUIRED)
target_link_libraries(your_target ZlibMinizipBundle::ZlibMinizipBundle)
```

**注意**：由于第三方库导出的复杂性，推荐使用add_subdirectory方式。

## 使用示例

### 基本的zlib-ng压缩

```cpp
#include "zlib.h"
#include <vector>
#include <string>

std::string data = "Hello, World!";
uLong compressedLen = compressBound(data.length());
std::vector<Bytef> compressed(compressedLen);

int result = compress(compressed.data(), &compressedLen, 
                     reinterpret_cast<const Bytef*>(data.c_str()), 
                     data.length());
```

### 使用minizip-ng创建ZIP文件

```cpp
#include "zip.h"
#include "unzip.h"

// 创建ZIP文件
zipFile zf = zipOpen("test.zip", APPEND_STATUS_CREATE);
zip_fileinfo zi = {};

zipOpenNewFileInZip(zf, "test.txt", &zi, nullptr, 0, nullptr, 0, nullptr,
                    Z_DEFLATED, Z_DEFAULT_COMPRESSION);
zipWriteInFileInZip(zf, data.c_str(), data.length());
zipCloseFileInZip(zf);
zipClose(zf, nullptr);
```

## 项目结构

```
ZlibMinizipBundle/
├── CMakeLists.txt          # 主CMake配置文件
├── main.cpp                # 测试程序
├── README.md               # 项目说明
├── cmake/                  # CMake配置文件
│   └── ZlibMinizipBundleConfig.cmake.in
└── third_party/            # 第三方库
    ├── zlib-ng/            # zlib-ng库
    └── minizip-ng/         # minizip-ng库
```

## 配置选项

- `BUILD_SHARED_LIBS`: 构建共享库（默认：OFF）
- `ZLIBMINIZIPBUNDLE_BUILD_TESTS`: 构建测试程序（默认：ON）

## 许可证

本项目遵循相关第三方库的许可证：
- zlib-ng: zlib许可证
- minizip-ng: zlib许可证

## 贡献

欢迎提交Issue和Pull Request！

## 问题排查

### 常见问题

1. **编译错误：找不到zlib函数**
   - 确保zlib-ng正确构建并链接

2. **minizip-ng错误-109**
   - 这通常表示minizip-ng没有正确检测到zlib支持
   - 检查CMake配置中的ZLIB_LIBRARY和ZLIB_INCLUDE_DIR设置

3. **链接错误**
   - 确保按正确顺序链接库：先zlib-ng，后minizip-ng