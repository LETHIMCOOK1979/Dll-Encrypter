#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <filesystem>

namespace fs = std::filesystem;

static void printUsage(const char* progName) {
    std::cerr << "Usage: " << progName
              << " <input_file> <output_file> <hex_key>\n"
              << "  hex_key: one or more hex bytes, e.g. 5A or 1A2B3C4D\n"
              << "  (must be an even number of hex characters)\n";
}

static bool parseHexKey(const std::string& hexStr, std::vector<uint8_t>& key) {
    if (hexStr.empty() || hexStr.size() % 2 != 0)
        return false;
    key.clear();
    for (size_t i = 0; i < hexStr.size(); i += 2) {
        unsigned int byte = 0;
        try {
            byte = static_cast<unsigned int>(
                std::stoul(hexStr.substr(i, 2), nullptr, 16));
        } catch (...) {
            return false;
        }
        key.push_back(static_cast<uint8_t>(byte));
    }
    return true;
}

static bool validatePaths(const std::string& input, const std::string& output) {
    if (!fs::exists(input)) {
        std::cerr << "Error: input file does not exist: " << input << "\n";
        return false;
    }
    if (!fs::is_regular_file(input)) {
        std::cerr << "Error: input path is not a regular file: " << input << "\n";
        return false;
    }
    fs::path outPath(output);
    fs::path outDir = outPath.parent_path();
    if (!outDir.empty() && !fs::is_directory(outDir)) {
        std::cerr << "Error: output directory does not exist: "
                  << outDir.string() << "\n";
        return false;
    }
    fs::path canonIn  = fs::canonical(input);
    fs::path canonOut = fs::weakly_canonical(outPath);
    if (canonIn == canonOut) {
        std::cerr << "Error: input and output must be different files.\n";
        return false;
    }
    return true;
}

static bool xorEncryptFile(const std::string& input,
                           const std::string& output,
                           const std::vector<uint8_t>& key) {
    std::ifstream in(input, std::ios::binary);
    if (!in) {
        std::cerr << "Error: cannot open input file: " << input << "\n";
        return false;
    }
    std::ofstream out(output, std::ios::binary);
    if (!out) {
        std::cerr << "Error: cannot open output file: " << output << "\n";
        return false;
    }

    char c;
    size_t idx = 0;
    while (in.get(c)) {
        char encrypted = c ^ static_cast<char>(key[idx % key.size()]);
        out.put(encrypted);
        if (!out) {
            std::cerr << "Error: write failed at byte " << idx << "\n";
            return false;
        }
        ++idx;
    }
    if (in.bad()) {
        std::cerr << "Error: read error on input file.\n";
        return false;
    }
    out.flush();
    if (!out) {
        std::cerr << "Error: failed to flush output file.\n";
        return false;
    }
    std::cout << "Processing complete: " << output
              << " (" << idx << " bytes)\n";
    return true;
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        printUsage(argc > 0 ? argv[0] : "dll_encrypter");
        return 1;
    }

    std::string inputFile  = argv[1];
    std::string outputFile = argv[2];
    std::string hexKey     = argv[3];

    std::vector<uint8_t> key;
    if (!parseHexKey(hexKey, key)) {
        std::cerr << "Error: invalid hex key '" << hexKey
                  << "'. Provide an even number of hex characters.\n";
        return 1;
    }

    if (!validatePaths(inputFile, outputFile))
        return 1;

    if (!xorEncryptFile(inputFile, outputFile, key))
        return 1;

    return 0;
}
