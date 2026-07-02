#pragma once

#include <cstdint>
#include <vector>

namespace CryptoUtils {

inline void xorTransform(std::vector<uint8_t>& data, uint8_t key) {
    for (auto& byte : data) {
        byte ^= key;
    }
}

} // namespace CryptoUtils
