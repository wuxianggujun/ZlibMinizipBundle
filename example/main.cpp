#include <iostream>
#include <string>
#include <vector>

// 使用ZlibMinizipBundle提供的头文件
#include "zlib.h"
#include "zip.h"
#include "unzip.h"

int main() {
    std::cout << "ZlibMinizipBundle Example" << std::endl;
    std::cout << "=========================" << std::endl;
    
    // 显示zlib版本
    std::cout << "zlib version: " << zlibVersion() << std::endl;
    
    // 测试数据
    const std::string testData = "This is a test string for compression using ZlibMinizipBundle!";
    std::cout << "Original data: " << testData << std::endl;
    
    // 1. 测试zlib-ng压缩
    std::cout << "\n--- Testing zlib-ng compression ---" << std::endl;
    
    uLong originalLen = static_cast<uLong>(testData.length());
    uLong compressedLen = compressBound(originalLen);
    std::vector<Bytef> compressed(compressedLen);
    
    int result = compress(compressed.data(), &compressedLen,
                         reinterpret_cast<const Bytef*>(testData.c_str()), originalLen);
    
    if (result == Z_OK) {
        std::cout << "✓ Compression successful!" << std::endl;
        std::cout << "  Original size: " << originalLen << " bytes" << std::endl;
        std::cout << "  Compressed size: " << compressedLen << " bytes" << std::endl;
        std::cout << "  Compression ratio: " << (100.0 * compressedLen / originalLen) << "%" << std::endl;
        
        // 解压缩测试
        uLong decompressedLen = originalLen;
        std::vector<Bytef> decompressed(decompressedLen);
        
        result = uncompress(decompressed.data(), &decompressedLen,
                           compressed.data(), compressedLen);
        
        if (result == Z_OK) {
            std::string decompressedStr(reinterpret_cast<char*>(decompressed.data()), decompressedLen);
            if (decompressedStr == testData) {
                std::cout << "✓ Decompression successful and data matches!" << std::endl;
            } else {
                std::cout << "✗ Decompression failed: data mismatch" << std::endl;
            }
        } else {
            std::cout << "✗ Decompression failed with error: " << result << std::endl;
        }
    } else {
        std::cout << "✗ Compression failed with error: " << result << std::endl;
    }
    
    // 2. 测试minizip-ng ZIP操作
    std::cout << "\n--- Testing minizip-ng ZIP operations ---" << std::endl;
    
    const std::string zipFileName = "example.zip";
    const std::string fileInZip = "test.txt";
    
    // 创建ZIP文件
    zipFile zf = zipOpen(zipFileName.c_str(), APPEND_STATUS_CREATE);
    if (zf != nullptr) {
        zip_fileinfo zi;
        memset(&zi, 0, sizeof(zi));
        
        result = zipOpenNewFileInZip(zf, fileInZip.c_str(), &zi,
                                    nullptr, 0, nullptr, 0, nullptr,
                                    Z_DEFLATED, Z_DEFAULT_COMPRESSION);
        
        if (result == ZIP_OK) {
            result = zipWriteInFileInZip(zf, testData.c_str(), static_cast<unsigned int>(testData.length()));
            if (result == ZIP_OK) {
                zipCloseFileInZip(zf);
                zipClose(zf, nullptr);
                std::cout << "✓ ZIP file created successfully: " << zipFileName << std::endl;
                
                // 读取ZIP文件
                unzFile uf = unzOpen(zipFileName.c_str());
                if (uf != nullptr) {
                    if (unzGoToFirstFile(uf) == UNZ_OK) {
                        unz_file_info fileInfo;
                        char filename[256];
                        
                        if (unzGetCurrentFileInfo(uf, &fileInfo, filename, sizeof(filename),
                                                 nullptr, 0, nullptr, 0) == UNZ_OK) {
                            std::cout << "  File in ZIP: " << filename << std::endl;
                            std::cout << "  Compressed size: " << fileInfo.compressed_size << " bytes" << std::endl;
                            std::cout << "  Uncompressed size: " << fileInfo.uncompressed_size << " bytes" << std::endl;
                            
                            if (unzOpenCurrentFile(uf) == UNZ_OK) {
                                std::vector<char> buffer(fileInfo.uncompressed_size + 1);
                                int bytesRead = unzReadCurrentFile(uf, buffer.data(), fileInfo.uncompressed_size);
                                
                                if (bytesRead > 0) {
                                    buffer[bytesRead] = '\0';
                                    std::string extractedData(buffer.data());
                                    
                                    if (extractedData == testData) {
                                        std::cout << "✓ ZIP extraction successful and data matches!" << std::endl;
                                    } else {
                                        std::cout << "✗ ZIP extraction failed: data mismatch" << std::endl;
                                    }
                                } else {
                                    std::cout << "✗ Failed to read from ZIP file" << std::endl;
                                }
                                
                                unzCloseCurrentFile(uf);
                            }
                        }
                    }
                    unzClose(uf);
                } else {
                    std::cout << "✗ Failed to open ZIP file for reading" << std::endl;
                }
            } else {
                std::cout << "✗ Failed to write to ZIP file" << std::endl;
                zipCloseFileInZip(zf);
                zipClose(zf, nullptr);
            }
        } else {
            std::cout << "✗ Failed to create file in ZIP" << std::endl;
            zipClose(zf, nullptr);
        }
    } else {
        std::cout << "✗ Failed to create ZIP file" << std::endl;
    }
    
    std::cout << "\n--- Example completed ---" << std::endl;
    std::cout << "This demonstrates how to use ZlibMinizipBundle in your own projects!" << std::endl;
    
    return 0;
}