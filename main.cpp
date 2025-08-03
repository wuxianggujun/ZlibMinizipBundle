#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <cstring>

// zlib-ng headers
#include "zlib.h"

// minizip-ng headers
#include "zip.h"
#include "unzip.h"

// Test data
const std::string TEST_DATA = "Hello, World! This is a test string for compression and decompression using zlib-ng and minizip-ng libraries. "
                              "We are testing the integration between these two libraries to ensure minizip-ng can properly use zlib-ng for compression.";

// Test zlib-ng compression and decompression functionality
bool testZlibNgCompression() {
    std::cout << "\n=== Testing zlib-ng compression functionality ===" << std::endl;
    
    // Prepare input data
    const char* input = TEST_DATA.c_str();
    uLong inputLen = static_cast<uLong>(TEST_DATA.length());
    
    // Calculate maximum compressed length
    uLong compressedLen = compressBound(inputLen);
    std::vector<Bytef> compressed(compressedLen);
    
    // Compress data
    int result = compress(compressed.data(), &compressedLen, 
                         reinterpret_cast<const Bytef*>(input), inputLen);
    
    if (result != Z_OK) {
        std::cerr << "Compression failed, error code: " << result << std::endl;
        return false;
    }
    
    std::cout << "Original data length: " << inputLen << " bytes" << std::endl;
    std::cout << "Compressed length: " << compressedLen << " bytes" << std::endl;
    std::cout << "Compression ratio: " << (100.0 * compressedLen / inputLen) << "%" << std::endl;
    
    // Decompress data
    uLong decompressedLen = inputLen;
    std::vector<Bytef> decompressed(decompressedLen);
    
    result = uncompress(decompressed.data(), &decompressedLen,
                       compressed.data(), compressedLen);
    
    if (result != Z_OK) {
        std::cerr << "Decompression failed, error code: " << result << std::endl;
        return false;
    }
    
    // Verify decompressed data
    std::string decompressedStr(reinterpret_cast<char*>(decompressed.data()), decompressedLen);
    if (decompressedStr == TEST_DATA) {
        std::cout << "✓ zlib-ng compression and decompression test successful!" << std::endl;
        return true;
    } else {
        std::cerr << "✗ Decompressed data does not match original data!" << std::endl;
        return false;
    }
}

// Test minizip-ng using zlib-ng for ZIP file operations
bool testMinizipNgWithZlibNg() {
    std::cout << "\n=== Testing minizip-ng using zlib-ng compression functionality ===" << std::endl;
    
    const std::string zipFileName = "test.zip";
    const std::string fileInZip = "test.txt";
    
    // Create ZIP file
    zipFile zf = zipOpen(zipFileName.c_str(), APPEND_STATUS_CREATE);
    if (zf == nullptr) {
        std::cerr << "Cannot create ZIP file: " << zipFileName << std::endl;
        return false;
    }
    
    // Add file to ZIP
    zip_fileinfo zi;
    memset(&zi, 0, sizeof(zi));
    int result = zipOpenNewFileInZip(zf, fileInZip.c_str(), &zi,
                                    nullptr, 0, nullptr, 0, nullptr,
                                    Z_DEFLATED, Z_DEFAULT_COMPRESSION);
    
    if (result != ZIP_OK) {
        std::cerr << "Cannot create file in ZIP, error code: " << result << std::endl;
        zipClose(zf, nullptr);
        return false;
    }
    
    // Write data
    result = zipWriteInFileInZip(zf, TEST_DATA.c_str(), static_cast<unsigned int>(TEST_DATA.length()));
    if (result != ZIP_OK) {
        std::cerr << "Cannot write to ZIP file, error code: " << result << std::endl;
        zipCloseFileInZip(zf);
        zipClose(zf, nullptr);
        return false;
    }
    
    // Close file in ZIP
    result = zipCloseFileInZip(zf);
    if (result != ZIP_OK) {
        std::cerr << "Cannot close file in ZIP, error code: " << result << std::endl;
        zipClose(zf, nullptr);
        return false;
    }
    
    // Close ZIP file
    result = zipClose(zf, nullptr);
    if (result != ZIP_OK) {
        std::cerr << "Cannot close ZIP file, error code: " << result << std::endl;
        return false;
    }
    
    std::cout << "✓ ZIP file created successfully: " << zipFileName << std::endl;
    
    // Read ZIP file
    unzFile uf = unzOpen(zipFileName.c_str());
    if (uf == nullptr) {
        std::cerr << "Cannot open ZIP file for reading: " << zipFileName << std::endl;
        return false;
    }
    
    // Go to first file
    result = unzGoToFirstFile(uf);
    if (result != UNZ_OK) {
        std::cerr << "Cannot locate first file in ZIP, error code: " << result << std::endl;
        unzClose(uf);
        return false;
    }
    
    // Get file info
    unz_file_info fileInfo;
    char filename[256];
    result = unzGetCurrentFileInfo(uf, &fileInfo, filename, sizeof(filename),
                                  nullptr, 0, nullptr, 0);
    if (result != UNZ_OK) {
        std::cerr << "Cannot get file info, error code: " << result << std::endl;
        unzClose(uf);
        return false;
    }
    
    std::cout << "File in ZIP: " << filename << std::endl;
    std::cout << "Uncompressed size: " << fileInfo.uncompressed_size << " bytes" << std::endl;
    std::cout << "Compressed size: " << fileInfo.compressed_size << " bytes" << std::endl;
    std::cout << "Compression ratio: " << (100.0 * fileInfo.compressed_size / fileInfo.uncompressed_size) << "%" << std::endl;
    
    // Open file for reading
    result = unzOpenCurrentFile(uf);
    if (result != UNZ_OK) {
        std::cerr << "Cannot open file in ZIP for reading, error code: " << result << std::endl;
        unzClose(uf);
        return false;
    }
    
    // Read file content
    std::vector<char> buffer(fileInfo.uncompressed_size + 1);
    int bytesRead = unzReadCurrentFile(uf, buffer.data(), fileInfo.uncompressed_size);
    if (bytesRead < 0) {
        std::cerr << "Failed to read ZIP file content, error code: " << bytesRead << std::endl;
        unzCloseCurrentFile(uf);
        unzClose(uf);
        return false;
    }
    
    buffer[bytesRead] = '\0';
    std::string extractedData(buffer.data());
    
    // Close file
    unzCloseCurrentFile(uf);
    unzClose(uf);
    
    // Verify extracted data
    if (extractedData == TEST_DATA) {
        std::cout << "✓ minizip-ng using zlib-ng compression and decompression test successful!" << std::endl;
        return true;
    } else {
        std::cerr << "✗ Data extracted from ZIP file does not match original data!" << std::endl;
        std::cerr << "Original data: " << TEST_DATA << std::endl;
        std::cerr << "Extracted data: " << extractedData << std::endl;
        return false;
    }
}

// Display library version information
void showVersionInfo() {
    std::cout << "=== Library Version Information ===" << std::endl;
    std::cout << "zlib version: " << zlibVersion() << std::endl;
    
    // Check if it's zlib-ng
    const char* version = zlibVersion();
    if (strstr(version, "zlib-ng") != nullptr) {
        std::cout << "✓ Using zlib-ng library" << std::endl;
    } else {
        std::cout << "Using standard zlib library" << std::endl;
    }
}

int main() {
    std::cout << "ZlibMinizipBundle - Testing zlib-ng and minizip-ng integration" << std::endl;
    std::cout << "================================================================" << std::endl;
    
    // Show version information
    showVersionInfo();
    
    bool allTestsPassed = true;
    
    // Test zlib-ng compression functionality
    if (!testZlibNgCompression()) {
        allTestsPassed = false;
    }
    
    // Test minizip-ng using zlib-ng functionality
    if (!testMinizipNgWithZlibNg()) {
        allTestsPassed = false;
    }
    
    std::cout << "\n=== Test Results ===" << std::endl;
    if (allTestsPassed) {
        std::cout << "✓ All tests passed! zlib-ng and minizip-ng integration successful." << std::endl;
        return 0;
    } else {
        std::cout << "✗ Some tests failed." << std::endl;
        return 1;
    }
}
