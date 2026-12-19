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
    unsigned int threads = std::thread::hardware_concurrency();
    unsigned int chunkHeight = 64;
    bool verbose = false;
    bool sleep = false;
};

void printUsage(const char* programName) {
    std::cout << "Usage: " << programName
              << " [-i in.png] [-o out.bmp] [-f invert|grayscale|red|green|blue|distort] [-t N] [-k rows] [-v] [-s]\n";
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
            }
            else if (filterName == "red" || filterName == "r") {
                cfg.filter = FilterType::Red;
            }
            else if (filterName == "green" || filterName == "g") {
                cfg.filter = FilterType::Green;
            }
            else if (filterName == "blue" || filterName == "b") {
                cfg.filter = FilterType::Blue;
            }
            else if (filterName == "distort" || filterName == "d") {
                cfg.filter = FilterType::Distort;
            }
            else {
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

    int channels = 0; // нужно для того, чтобы библиотека записала кол-во цветовых каналов
    stbi_uc* raw = stbi_load(path.c_str(), &width, &height, &channels, 3);
    if (!raw) {
        std::cerr << "Load failed: " << stbi_failure_reason() << "\n";
        return {};
    }

    std::vector pixels(raw, raw + width * height * 3);
    stbi_image_free(raw);
    return pixels;
}



std::vector<uint8_t> processImage(std::vector<uint8_t>& input, int width, int height, const Config& cfg) {
    int totalTasks = (height - 1) / cfg.chunkHeight + 1;

    if (cfg.verbose) {
        std::cout << "[" << Consumer::timestamp() << "] Start: "
                  << width << "x" << height
                  << ", tasks=" << totalTasks
                  << ", threads=" << cfg.threads << "\n";
    }

    BlockingQueue<Task*> taskQueue, resultQueue;

    std::deque<Consumer> consumers;
    for (int i = 0; i < cfg.threads; ++i) {
        consumers.emplace_back(i, cfg.verbose, cfg.sleep, taskQueue, resultQueue);
    }

    Producer producer(0, width, height, cfg.chunkHeight, input, taskQueue, cfg.filter);

    std::vector<uint8_t> output(input.size());
    for (int i = 0; i < totalTasks; ++i) {
        Task* task;
        resultQueue.pop(task);

        size_t offset = task->start_row * width * 3;
        std::copy(task->data.begin(), task->data.end(), output.begin() + offset);
        delete task;
    }

    producer.stop();
    taskQueue.stop();
    for (auto& c : consumers) {
        c.stop();
    }

    return output;
}


int main(int argc, char* argv[]) {
    Config cfg;
    int exitCode = 0;
    if (!parseArgs(argc, argv, cfg, exitCode)) {
        return exitCode;
    }

    int width = 0;
    int height = 0;
    std::vector<uint8_t> image = loadImage(cfg.inputPath, width, height);
    if (image.empty()) {
        return 1;
    }

    std::vector<uint8_t> result = processImage(image, width, height, cfg);

    if (!stbi_write_bmp(cfg.outputPath.c_str(), width, height, 3, result.data())) {
        std::cerr << "Save failed\n";
        return 1;
    }

    if (cfg.verbose) {
        std::cout << "[" << Consumer::timestamp() << "] Saved: " << cfg.outputPath << "\n";
    }
    return 0;
}