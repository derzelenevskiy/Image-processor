#include "../lib/task.h"

// #include <thread>
#include <chrono>
#include <random>

bool Task::process() {
    // thread_local std::mt19937 rng(std::random_device{}());
    // std::uniform_int_distribution dist(5, 10);
    // std::this_thread::sleep_for(std::chrono::milliseconds(dist(rng)));

    switch (filter) {
        case FilterType::Invert: invert(); break;
        case FilterType::Grayscale: grayscale(); break;
        case FilterType::Red: red(); break;
        case FilterType::Green: green(); break;
        case FilterType::Blue: blue(); break;
    }
    return true;
}

void Task::invert() {
    for (uint8_t& px : data) {
        px = static_cast<uint8_t>(255 - px);
    }
}

void Task::grayscale() {
    for (size_t i = 0; i + 2 < data.size(); i += channels) {
        const uint8_t r = data[i];
        const uint8_t g = data[i + 1];
        const uint8_t b = data[i + 2];

        const auto gray = static_cast<uint8_t>(0.299 * r + 0.587 * g + 0.114 * b);

        data[i] = gray;
        data[i + 1] = gray;
        data[i + 2] = gray;
    }
}

void Task::red() {
    for (size_t i = 0; i + 2 < this->data.size(); i += this->channels) {
        this->data[i + 1] = 0;
        this->data[i + 2] = 0;
    }
}

void Task::green() {
    for (size_t i = 0; i + 2 < this->data.size(); i += this->channels) {
        this->data[i] = 0;
        this->data[i + 2] = 0;
    }
}

void Task::blue() {
    for (size_t i = 0; i + 2 < this->data.size(); i += this->channels) {
        this->data[i] = 0;
        this->data[i + 1] = 0;
    }
}
