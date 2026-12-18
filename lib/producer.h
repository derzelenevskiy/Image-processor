#pragma once
#include <thread>
#include <vector>

#include "blocking_queue.h"
#include "task.h"

class Producer {
    const int id;
    bool running;
    const int width;
    const int height;
    const int chunkHeight;
    const FilterType filter;
    std::vector<uint8_t> data;
    std::thread worker;
    BlockingQueue<Task*>& taskQueue;

    void run();

public:
    Producer(int id, int width, int height, int chunkHeight, std::vector<uint8_t>& data, BlockingQueue<Task*>& taskQueue, FilterType filter);

    ~Producer();
    Producer(const Producer&) = delete;
    Producer& operator=(const Producer&) = delete;

    void stop();
};
