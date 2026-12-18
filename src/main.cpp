#include "../lib/blocking_queue.h"
#include "../lib/consumer.h"
#include "../lib/producer.h"
#include "../lib/task.h"

#define STB_IMAGE_IMPLEMENTATION
#include "../lib/stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "../lib/stb_image_write.h"

#include <algorithm>
#include <deque>
#include <iostream>
#include <string>
#include <vector>


struct Config {
    std::string inputPath;
    std::string outputPath = "output.bmp";
    FilterType filter = FilterType::Invert;
    int threads = 4;
    int chunkHeight = 64;
    bool verbose = false;
    bool sleep = false;
};

void printUsage(const char* programName) {
    std::cout << "Usage: " << programName
              << " [-i in.png] [-o out.bmp] [-f invert|grayscale] [-t N] [-k rows] [-v] [-s]\n";
}


bool parseArgs(int argc, char* argv[], Config& cfg, int& exitCode) {
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "-h" || arg == "--help") {
            printUsage(argv[0]);
            exitCode = 0;
            return false;
        } else if (arg == "-v" || arg == "--verbose") {
            cfg.verbose = true;
        } else if (arg == "-s" || arg == "--sleep") {
            cfg.sleep = true;
        } else if ((arg == "-i" || arg == "--input")) {
            i++;
            cfg.inputPath = argv[i];
        } else if ((arg == "-o" || arg == "--output")) {
            i++;
            cfg.outputPath = argv[i];
        } else if ((arg == "-f" || arg == "--filter")) {
            i++;
            std::string filterName = argv[i];
            if (filterName == "grayscale" || filterName == "gray") {
                cfg.filter = FilterType::Grayscale;
            } else {
                cfg.filter = FilterType::Invert;
            }
        } else if ((arg == "-t" || arg == "--threads")) {
            i++;
            cfg.threads = std::stoi(argv[i]);
        } else if ((arg == "-k" || arg == "--chunk")) {
            i++;
            cfg.chunkHeight = std::stoi(argv[i]);
        } else {
            printUsage(argv[0]);
            exitCode = 1;
            return false;
        }
    }
    return true;
}

std::vector<uint8_t> loadImage(const std::string& path, int& width, int& height) {
    if (path.empty()) {
        std::cerr << "Error: input file is required (-i <path>)\n";
        return {};
    }

    int channels = 0; // нужно для того, чтобы билиотека записала кол-во цветовых каналов
    stbi_uc* raw = stbi_load(path.c_str(), &width, &height, &channels, 3);
    if (!raw) {
        std::cerr << "Load failed: " << stbi_failure_reason() << "\n";
        return {};
    }

    std::vector pixels(raw, raw + width * height * 3);
    stbi_image_free(raw);
    return pixels;
}