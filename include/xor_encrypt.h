#ifndef XOR_ENCRYPT_H
#define XOR_ENCRYPT_H

#include <cstdint>
#include <string>
#include <vector>

namespace xor_encrypt {

constexpr uint8_t kDefaultKey = 0x5A;

// Encrypt/decrypt a buffer in place using XOR with the given key.
void XorBuffer(std::vector<uint8_t>& buffer, uint8_t key = kDefaultKey);

// Encrypt/decrypt a buffer in place using a multi-byte XOR key.
void XorBufferMultiKey(std::vector<uint8_t>& buffer,
                       const std::vector<uint8_t>& key);

// Read the entire contents of a file into a byte vector.
// Returns an empty vector and sets `error` to true if the file cannot be read.
std::vector<uint8_t> ReadFile(const std::string& path, bool& error);

// Write a byte vector to a file.
// Returns false if the file cannot be written.
bool WriteFile(const std::string& path, const std::vector<uint8_t>& data);

// Encrypt/decrypt a file using XOR and write the result to output_path.
// Returns true on success.
bool XorEncryptFile(const std::string& input_path,
                    const std::string& output_path,
                    uint8_t key = kDefaultKey);

// Encrypt/decrypt a file using a multi-byte XOR key.
// Returns true on success.
bool XorEncryptFileMultiKey(const std::string& input_path,
                            const std::string& output_path,
                            const std::vector<uint8_t>& key);

}  // namespace xor_encrypt

#endif  // XOR_ENCRYPT_H
