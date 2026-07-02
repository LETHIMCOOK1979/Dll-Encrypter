#include <iostream>
#include <string>
#include <vector>

#include "CryptoUtils.h"
#include "FileUtils.h"

static const uint8_t DEFAULT_KEY = 0x5A;

bool processFile(const std::string& input, const std::string& output, uint8_t key = DEFAULT_KEY) {
    std::vector<uint8_t> data;
    if (!FileUtils::readBinaryFile(input, data)) {
        return false;
    }
    CryptoUtils::xorTransform(data, key);
    if (!FileUtils::writeBinaryFile(output, data)) {
        return false;
    }
    std::cout << "Processing complete: " << output << "\n";
    return true;
}

int main() {
    const std::string inputDLL      = "Dummy.dll";
    const std::string encryptedDLL  = "Dummy_encrypted.dll";
    const std::string decryptedDLL  = "Dummy_decrypted.dll";

    // Encrypt the DLL
    if (!processFile(inputDLL, encryptedDLL)) {
        return 1;
    }

    // Decrypt the DLL (just XOR again with the same key)
    if (!processFile(encryptedDLL, decryptedDLL)) {
        return 1;
    }

    return 0;
}
