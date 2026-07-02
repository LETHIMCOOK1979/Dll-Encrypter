#include "xor_encrypt.h"

#include <gtest/gtest.h>

#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;
using namespace xor_encrypt;

// Helper to create a temporary file with the given contents.
static std::string WriteTempFile(const std::string& name,
                                 const std::vector<uint8_t>& data) {
    auto path = fs::temp_directory_path() / name;
    std::ofstream out(path, std::ios::binary);
    out.write(reinterpret_cast<const char*>(data.data()),
              static_cast<std::streamsize>(data.size()));
    out.close();
    return path.string();
}

// Helper to read a file into a byte vector.
static std::vector<uint8_t> ReadTempFile(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    return std::vector<uint8_t>(std::istreambuf_iterator<char>(in),
                                std::istreambuf_iterator<char>());
}

// ---------- XorBuffer Tests ----------

TEST(XorBufferTest, EmptyBuffer) {
    std::vector<uint8_t> buf;
    XorBuffer(buf, 0x5A);
    EXPECT_TRUE(buf.empty());
}

TEST(XorBufferTest, SingleByte) {
    std::vector<uint8_t> buf = {0x41};  // 'A'
    XorBuffer(buf, 0x5A);
    EXPECT_EQ(buf[0], static_cast<uint8_t>(0x41 ^ 0x5A));
}

TEST(XorBufferTest, MultipleBytesDefaultKey) {
    std::vector<uint8_t> original = {0x00, 0xFF, 0x5A, 0xA5, 0x12};
    std::vector<uint8_t> buf = original;
    XorBuffer(buf, kDefaultKey);

    // Verify each byte is XOR'd with the default key.
    for (size_t i = 0; i < original.size(); ++i) {
        EXPECT_EQ(buf[i], static_cast<uint8_t>(original[i] ^ kDefaultKey));
    }
}

TEST(XorBufferTest, DoubleXorRestoresOriginal) {
    std::vector<uint8_t> original = {0xDE, 0xAD, 0xBE, 0xEF};
    std::vector<uint8_t> buf = original;
    XorBuffer(buf, 0x37);
    // After first XOR, buffer should differ from original.
    EXPECT_NE(buf, original);
    // Second XOR with same key should restore.
    XorBuffer(buf, 0x37);
    EXPECT_EQ(buf, original);
}

TEST(XorBufferTest, ZeroKeyNoChange) {
    std::vector<uint8_t> original = {0x01, 0x02, 0x03};
    std::vector<uint8_t> buf = original;
    XorBuffer(buf, 0x00);
    EXPECT_EQ(buf, original);
}

TEST(XorBufferTest, FullByteKey) {
    std::vector<uint8_t> buf = {0x00, 0xFF};
    XorBuffer(buf, 0xFF);
    EXPECT_EQ(buf[0], 0xFF);
    EXPECT_EQ(buf[1], 0x00);
}

// ---------- XorBufferMultiKey Tests ----------

TEST(XorBufferMultiKeyTest, EmptyKey) {
    std::vector<uint8_t> buf = {0x41, 0x42, 0x43};
    std::vector<uint8_t> original = buf;
    XorBufferMultiKey(buf, {});
    EXPECT_EQ(buf, original);
}

TEST(XorBufferMultiKeyTest, EmptyBuffer) {
    std::vector<uint8_t> buf;
    std::vector<uint8_t> key = {0x5A};
    XorBufferMultiKey(buf, key);
    EXPECT_TRUE(buf.empty());
}

TEST(XorBufferMultiKeyTest, SingleByteKey) {
    std::vector<uint8_t> buf = {0x41, 0x42, 0x43};
    std::vector<uint8_t> key = {0x5A};
    XorBufferMultiKey(buf, key);
    EXPECT_EQ(buf[0], static_cast<uint8_t>(0x41 ^ 0x5A));
    EXPECT_EQ(buf[1], static_cast<uint8_t>(0x42 ^ 0x5A));
    EXPECT_EQ(buf[2], static_cast<uint8_t>(0x43 ^ 0x5A));
}

TEST(XorBufferMultiKeyTest, MultiByteKeyCyclesCorrectly) {
    std::vector<uint8_t> buf = {0x01, 0x02, 0x03, 0x04, 0x05};
    std::vector<uint8_t> key = {0xAA, 0xBB};
    XorBufferMultiKey(buf, key);
    EXPECT_EQ(buf[0], static_cast<uint8_t>(0x01 ^ 0xAA));
    EXPECT_EQ(buf[1], static_cast<uint8_t>(0x02 ^ 0xBB));
    EXPECT_EQ(buf[2], static_cast<uint8_t>(0x03 ^ 0xAA));
    EXPECT_EQ(buf[3], static_cast<uint8_t>(0x04 ^ 0xBB));
    EXPECT_EQ(buf[4], static_cast<uint8_t>(0x05 ^ 0xAA));
}

TEST(XorBufferMultiKeyTest, DoubleXorRestoresOriginal) {
    std::vector<uint8_t> original = {0xDE, 0xAD, 0xBE, 0xEF, 0xCA, 0xFE};
    std::vector<uint8_t> key = {0x12, 0x34, 0x56};
    std::vector<uint8_t> buf = original;
    XorBufferMultiKey(buf, key);
    EXPECT_NE(buf, original);
    XorBufferMultiKey(buf, key);
    EXPECT_EQ(buf, original);
}

// ---------- ReadFile / WriteFile Tests ----------

TEST(FileIOTest, ReadNonexistentFile) {
    bool error = false;
    auto data = ReadFile("/nonexistent/path/file.bin", error);
    EXPECT_TRUE(error);
    EXPECT_TRUE(data.empty());
}

TEST(FileIOTest, WriteAndReadRoundtrip) {
    std::vector<uint8_t> original = {0x48, 0x65, 0x6C, 0x6C, 0x6F};  // "Hello"
    auto path = (fs::temp_directory_path() / "test_write_read.bin").string();

    ASSERT_TRUE(WriteFile(path, original));

    bool error = false;
    auto result = ReadFile(path, error);
    EXPECT_FALSE(error);
    EXPECT_EQ(result, original);

    std::remove(path.c_str());
}

TEST(FileIOTest, WriteEmptyFile) {
    std::vector<uint8_t> empty;
    auto path = (fs::temp_directory_path() / "test_empty.bin").string();

    ASSERT_TRUE(WriteFile(path, empty));

    bool error = false;
    auto result = ReadFile(path, error);
    EXPECT_FALSE(error);
    EXPECT_TRUE(result.empty());

    std::remove(path.c_str());
}

TEST(FileIOTest, WriteLargeFile) {
    std::vector<uint8_t> data(1024 * 1024);  // 1 MB
    for (size_t i = 0; i < data.size(); ++i) {
        data[i] = static_cast<uint8_t>(i & 0xFF);
    }
    auto path = (fs::temp_directory_path() / "test_large.bin").string();

    ASSERT_TRUE(WriteFile(path, data));

    bool error = false;
    auto result = ReadFile(path, error);
    EXPECT_FALSE(error);
    EXPECT_EQ(result, data);

    std::remove(path.c_str());
}

TEST(FileIOTest, WriteToInvalidPath) {
    std::vector<uint8_t> data = {0x01};
    EXPECT_FALSE(WriteFile("/nonexistent_dir/impossible/file.bin", data));
}

// ---------- XorEncryptFile Tests ----------

TEST(XorEncryptFileTest, EncryptAndDecryptRestoresOriginal) {
    std::vector<uint8_t> original = {0x48, 0x65, 0x6C, 0x6C, 0x6F,
                                     0x20, 0x57, 0x6F, 0x72, 0x6C, 0x64};
    auto input_path = WriteTempFile("test_enc_input.bin", original);
    auto encrypted_path =
        (fs::temp_directory_path() / "test_enc_output.bin").string();
    auto decrypted_path =
        (fs::temp_directory_path() / "test_dec_output.bin").string();

    ASSERT_TRUE(XorEncryptFile(input_path, encrypted_path, 0x5A));

    // Encrypted file should differ from original.
    auto encrypted = ReadTempFile(encrypted_path);
    EXPECT_NE(encrypted, original);
    EXPECT_EQ(encrypted.size(), original.size());

    // Decrypt (XOR again with same key).
    ASSERT_TRUE(XorEncryptFile(encrypted_path, decrypted_path, 0x5A));
    auto decrypted = ReadTempFile(decrypted_path);
    EXPECT_EQ(decrypted, original);

    std::remove(input_path.c_str());
    std::remove(encrypted_path.c_str());
    std::remove(decrypted_path.c_str());
}

TEST(XorEncryptFileTest, NonexistentInputFile) {
    auto output_path =
        (fs::temp_directory_path() / "test_no_input_output.bin").string();
    EXPECT_FALSE(XorEncryptFile("/no/such/file.bin", output_path));
}

TEST(XorEncryptFileTest, InvalidOutputPath) {
    std::vector<uint8_t> data = {0x01, 0x02, 0x03};
    auto input_path = WriteTempFile("test_bad_output_input.bin", data);
    EXPECT_FALSE(
        XorEncryptFile(input_path, "/nonexistent_dir/output.bin"));
    std::remove(input_path.c_str());
}

TEST(XorEncryptFileTest, EmptyFile) {
    std::vector<uint8_t> empty;
    auto input_path = WriteTempFile("test_empty_input.bin", empty);
    auto output_path =
        (fs::temp_directory_path() / "test_empty_output.bin").string();

    ASSERT_TRUE(XorEncryptFile(input_path, output_path));
    auto result = ReadTempFile(output_path);
    EXPECT_TRUE(result.empty());

    std::remove(input_path.c_str());
    std::remove(output_path.c_str());
}

TEST(XorEncryptFileTest, CustomKey) {
    std::vector<uint8_t> original = {0xAA, 0xBB, 0xCC};
    auto input_path = WriteTempFile("test_custom_key_input.bin", original);
    auto output_path =
        (fs::temp_directory_path() / "test_custom_key_output.bin").string();

    uint8_t custom_key = 0x37;
    ASSERT_TRUE(XorEncryptFile(input_path, output_path, custom_key));

    auto encrypted = ReadTempFile(output_path);
    for (size_t i = 0; i < original.size(); ++i) {
        EXPECT_EQ(encrypted[i], static_cast<uint8_t>(original[i] ^ custom_key));
    }

    std::remove(input_path.c_str());
    std::remove(output_path.c_str());
}

TEST(XorEncryptFileTest, LargeFileParity) {
    // Test with a 64KB file to ensure no corruption on larger inputs.
    std::vector<uint8_t> original(65536);
    for (size_t i = 0; i < original.size(); ++i) {
        original[i] = static_cast<uint8_t>((i * 7 + 13) & 0xFF);
    }
    auto input_path = WriteTempFile("test_large_enc_input.bin", original);
    auto encrypted_path =
        (fs::temp_directory_path() / "test_large_enc_output.bin").string();
    auto decrypted_path =
        (fs::temp_directory_path() / "test_large_dec_output.bin").string();

    ASSERT_TRUE(XorEncryptFile(input_path, encrypted_path, 0xAB));
    ASSERT_TRUE(XorEncryptFile(encrypted_path, decrypted_path, 0xAB));

    auto decrypted = ReadTempFile(decrypted_path);
    EXPECT_EQ(decrypted, original);

    std::remove(input_path.c_str());
    std::remove(encrypted_path.c_str());
    std::remove(decrypted_path.c_str());
}

// ---------- XorEncryptFileMultiKey Tests ----------

TEST(XorEncryptFileMultiKeyTest, EncryptAndDecryptRestores) {
    std::vector<uint8_t> original = {0x01, 0x02, 0x03, 0x04, 0x05,
                                     0x06, 0x07, 0x08, 0x09, 0x0A};
    std::vector<uint8_t> key = {0xAA, 0xBB, 0xCC};

    auto input_path = WriteTempFile("test_multi_enc_input.bin", original);
    auto encrypted_path =
        (fs::temp_directory_path() / "test_multi_enc_output.bin").string();
    auto decrypted_path =
        (fs::temp_directory_path() / "test_multi_dec_output.bin").string();

    ASSERT_TRUE(XorEncryptFileMultiKey(input_path, encrypted_path, key));

    auto encrypted = ReadTempFile(encrypted_path);
    EXPECT_NE(encrypted, original);

    ASSERT_TRUE(XorEncryptFileMultiKey(encrypted_path, decrypted_path, key));
    auto decrypted = ReadTempFile(decrypted_path);
    EXPECT_EQ(decrypted, original);

    std::remove(input_path.c_str());
    std::remove(encrypted_path.c_str());
    std::remove(decrypted_path.c_str());
}

TEST(XorEncryptFileMultiKeyTest, NonexistentInput) {
    std::vector<uint8_t> key = {0x5A};
    auto output_path =
        (fs::temp_directory_path() / "test_multi_no_input.bin").string();
    EXPECT_FALSE(XorEncryptFileMultiKey("/no/such/file.bin", output_path, key));
}

TEST(XorEncryptFileMultiKeyTest, InvalidOutputPath) {
    std::vector<uint8_t> data = {0x01, 0x02};
    std::vector<uint8_t> key = {0x5A};
    auto input_path = WriteTempFile("test_multi_bad_output.bin", data);
    EXPECT_FALSE(
        XorEncryptFileMultiKey(input_path, "/nonexistent/output.bin", key));
    std::remove(input_path.c_str());
}

TEST(XorEncryptFileMultiKeyTest, EmptyKey) {
    std::vector<uint8_t> original = {0x41, 0x42, 0x43};
    std::vector<uint8_t> key;

    auto input_path = WriteTempFile("test_multi_empty_key_input.bin", original);
    auto output_path =
        (fs::temp_directory_path() / "test_multi_empty_key_output.bin").string();

    ASSERT_TRUE(XorEncryptFileMultiKey(input_path, output_path, key));
    auto result = ReadTempFile(output_path);
    // Empty key means no transformation.
    EXPECT_EQ(result, original);

    std::remove(input_path.c_str());
    std::remove(output_path.c_str());
}
