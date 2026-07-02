#pragma once

#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace FileUtils {

inline bool readBinaryFile(const std::string& path, std::vector<uint8_t>& buffer) {
    std::ifstream in(path, std::ios::binary | std::ios::ate);
    if (!in) {
        std::cerr << "Error: cannot open input file: " << path << "\n";
        return false;
    }
    auto size = in.tellg();
    in.seekg(0, std::ios::beg);
    buffer.resize(static_cast<size_t>(size));
    if (!in.read(reinterpret_cast<char*>(buffer.data()), size)) {
        std::cerr << "Error: failed to read file: " << path << "\n";
        return false;
    }
    return true;
}

inline bool writeBinaryFile(const std::string& path, const std::vector<uint8_t>& buffer) {
    std::ofstream out(path, std::ios::binary);
    if (!out) {
        std::cerr << "Error: cannot open output file: " << path << "\n";
        return false;
    }
    if (!out.write(reinterpret_cast<const char*>(buffer.data()),
                   static_cast<std::streamsize>(buffer.size()))) {
        std::cerr << "Error: failed to write file: " << path << "\n";
        return false;
    }
    return true;
}

} // namespace FileUtils
