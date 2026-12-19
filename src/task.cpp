#include "../lib/task.h"

#include <chrono>
#include <random>

bool Task::process() {
    switch (filter) {
        case FilterType::Invert: invert(); break;
        case FilterType::Grayscale: grayscale(); break;
        case FilterType::Red: red(); break;
        case FilterType::Green: green(); break;
        case FilterType::Blue: blue(); break;
        case FilterType::Distort: distort(); break;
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

void Task::distort() {
    std::vector<uint8_t> processed(this->data.size(), 0);
    for (size_t i = 0; i < this->data.size()-3; i += 3) {
        int start = -std::min(i / 3, static_cast<size_t>(20));
        int end = std::min((this->data.size() - i) / 3, static_cast<unsigned long>(20));
        for (int j = start*3; j < end*3; j += 3) {
            processed[i+j] += this->data[i+j]*1/(end-start);
            processed[i+j+1] += this->data[i+j+1]*1/(end-start);
            processed[i+j+2] += this->data[i+j+2]*1/(end-start);
        }
    }
    this->data = processed;
}
