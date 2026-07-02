#include <iostream>
#include <fstream>

bool XorEncryptFile(const char* input, const char* output, uint8_t key = 0x5A) {
    std::ifstream in(input, std::ios::binary);
    if (!in) {
        std::cerr << "Error: cannot open input file '" << input << "'.\n";
        return false;
    }

    std::ofstream out(output, std::ios::binary);
    if (!out) {
        std::cerr << "Error: cannot open output file '" << output << "'.\n";
        return false;
    }

    char c;
    while (in.get(c)) {
        out.put(c ^ key);
        if (!out) {
            std::cerr << "Error: failed to write to '" << output << "'.\n";
            return false;
        }
    }

    if (in.bad()) {
        std::cerr << "Error: read failure on '" << input << "'.\n";
        return false;
    }

    out.flush();
    if (!out) {
        std::cerr << "Error: failed to flush output file '" << output << "'.\n";
        return false;
    }

    std::cout << "Processing complete: " << output << "\n";
    return true;
}

int main() {
    const char* inputDLL = "Dummy.dll";                // Original DLL
    const char* encryptedDLL = "Dummy_encrypted.dll";  // Encrypted output
    const char* decryptedDLL = "Dummy_decrypted.dll";  // Decrypted output

    // Encrypt the DLL
    if (!XorEncryptFile(inputDLL, encryptedDLL)) {
        std::cerr << "Encryption failed.\n";
        return 1;
    }

    // Decrypt the DLL (just XOR again with the same key)
    if (!XorEncryptFile(encryptedDLL, decryptedDLL)) {
        std::cerr << "Decryption failed.\n";
        return 1;
    }

    return 0;
}
