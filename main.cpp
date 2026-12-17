#include <iostream>
#include <string>
#include "Compress.hpp"
#include "Decompress.hpp"

void printUsage(const std::string& programName) {
    std::cout << "Usage:\n"
              << "  " << programName << " compress <input_file> <output_file>\n"
              << "  " << programName << " decompress <input_file> <output_file>\n";
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        printUsage(argv[0]);
        return 1;
    }

    std::string command = argv[1];
    std::string inputPath = argv[2];
    std::string outputPath = argv[3];

    if (command == "compress") {
        compressFile(inputPath, outputPath);
        std::cout << "Compression complete: " << outputPath << "\n";
    } else if (command == "decompress") {
        decompressFile(inputPath, outputPath);
        std::cout << "Decompression complete: " << outputPath << "\n";
    } else {
        std::cout << "Unknown command: " << command << "\n";
        printUsage(argv[0]);
        return 1;
    }

    return 0;
}
