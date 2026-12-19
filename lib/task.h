#pragma once
#include <vector>
#include <cstdint>
#include <cstddef>

enum class FilterType {
    Invert,
    Grayscale,
    Red,
    Green,
    Blue,
    Distort
};

class Task {
public:
    size_t id = 0;
    size_t start_row = 0;
    int width = 0;
    int height = 0;
    int channels = 3;
    FilterType filter = FilterType::Invert;

    std::vector<uint8_t> data;

    bool process();

private:
    void invert();
    void grayscale();
    void red();
    void green();
    void blue();
    void distort();
};