#pragma once
#include <fstream>
#include <iostream>
#include <string>
#include "Huffman.hpp"

inline void decompressFile(const std::string& inputPath, const std::string& outputPath) {
    std::ifstream in(inputPath, std::ios::binary);
    if (!in) {
        std::cout << "Could not open compressed file.\n";
        return;
    }

    // 1. Read the binary header
    uint64_t totalBytes = 0;
    uint64_t ucount = 0;
    in.read(reinterpret_cast<char*>(&totalBytes), sizeof(totalBytes));
    in.read(reinterpret_cast<char*>(&ucount), sizeof(ucount));

    uint64_t freq[256] = {0};
    for (uint64_t i = 0; i < ucount; i++) {
        unsigned char ch = 0;
        uint64_t count = 0;
        in.read(reinterpret_cast<char*>(&ch), sizeof(ch));
        in.read(reinterpret_cast<char*>(&count), sizeof(count));
        freq[ch] = count;
    }

    // 2. Open output file
    std::ofstream out(outputPath, std::ios::binary);
    if (!out) {
        std::cout << "Could not open output file.\n";
        return;
    }

    // Edge case: empty original file
    if (totalBytes == 0) {
        return;
    }

    // 3. Rebuild the exact same Huffman tree
    auto root = buildTree(freq);
    if (!root) {
        return;
    }

    // Edge case: file contained only one unique character (e.g., "aaaaa")
    if (root->isLeaf()) {
        for (uint64_t i = 0; i < totalBytes; i++) {
            out.put(static_cast<char>(root->ch));
        }
        return;
    }

    // 4. Read packed bytes and walk the tree bit-by-bit (MSB to LSB)
    const HuffmanNode* curr = root.get();
    uint64_t bytesWritten = 0;
    char c;

    while (in.get(c) && bytesWritten < totalBytes) {
        unsigned char byte = static_cast<unsigned char>(c);

        for (int i = 7; i >= 0 && bytesWritten < totalBytes; i--) {
            int bit = (byte >> i) & 1;
            curr = (bit == 0) ? curr->left.get() : curr->right.get();

            if (curr->isLeaf()) {
                out.put(static_cast<char>(curr->ch));
                bytesWritten++;
                curr = root.get();
            }
        }
    }
}
