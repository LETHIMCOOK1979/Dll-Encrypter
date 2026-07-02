#include "xor_encrypt.h"

#include <fstream>
#include <iostream>
#include <iterator>

namespace xor_encrypt {

void XorBuffer(std::vector<uint8_t>& buffer, uint8_t key) {
    for (auto& byte : buffer) {
        byte ^= key;
    }
}

void XorBufferMultiKey(std::vector<uint8_t>& buffer,
                       const std::vector<uint8_t>& key) {
    if (key.empty()) {
        return;
    }
    for (size_t i = 0; i < buffer.size(); ++i) {
        buffer[i] ^= key[i % key.size()];
    }
}

std::vector<uint8_t> ReadFile(const std::string& path, bool& error) {
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        error = true;
        return {};
    }
    error = false;
    return std::vector<uint8_t>(std::istreambuf_iterator<char>(in),
                                std::istreambuf_iterator<char>());
}

bool WriteFile(const std::string& path, const std::vector<uint8_t>& data) {
    std::ofstream out(path, std::ios::binary);
    if (!out) {
        return false;
    }
    out.write(reinterpret_cast<const char*>(data.data()),
              static_cast<std::streamsize>(data.size()));
    return out.good();
}

bool XorEncryptFile(const std::string& input_path,
                    const std::string& output_path, uint8_t key) {
    bool error = false;
    auto data = ReadFile(input_path, error);
    if (error) {
        std::cerr << "Error opening input file: " << input_path << "\n";
        return false;
    }
    XorBuffer(data, key);
    if (!WriteFile(output_path, data)) {
        std::cerr << "Error writing output file: " << output_path << "\n";
        return false;
    }
    std::cout << "Processing complete: " << output_path << "\n";
    return true;
}

bool XorEncryptFileMultiKey(const std::string& input_path,
                            const std::string& output_path,
                            const std::vector<uint8_t>& key) {
    bool error = false;
    auto data = ReadFile(input_path, error);
    if (error) {
        std::cerr << "Error opening input file: " << input_path << "\n";
        return false;
    }
    XorBufferMultiKey(data, key);
    if (!WriteFile(output_path, data)) {
        std::cerr << "Error writing output file: " << output_path << "\n";
        return false;
    }
    std::cout << "Processing complete: " << output_path << "\n";
    return true;
}

}  // namespace xor_encrypt
