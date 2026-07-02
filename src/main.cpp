#include "xor_encrypt.h"

#include <iostream>

int main() {
    const std::string inputDLL = "Dummy.dll";
    const std::string encryptedDLL = "Dummy_encrypted.dll";
    const std::string decryptedDLL = "Dummy_decrypted.dll";

    // Encrypt the DLL
    if (!xor_encrypt::XorEncryptFile(inputDLL, encryptedDLL)) {
        return 1;
    }

    // Decrypt the DLL (just XOR again with the same key)
    if (!xor_encrypt::XorEncryptFile(encryptedDLL, decryptedDLL)) {
        return 1;
    }

    return 0;
}
