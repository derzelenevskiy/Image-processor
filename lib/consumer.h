#pragma once
#include <thread>

#include "blocking_queue.h"

class Consumer {
    int id;
    bool running;
    const bool verbose;
    std::thread worker;
    BlockingQueue taskQueue;
    BlockingQueue resQueue;

    void run();
    static std::string timestamp();

public:
    Consumer(int id, bool verbose, BlockingQueue& taskQueue, BlockingQueue& resQueue);
    ~Consumer();
    Consumer(const Consumer&) = delete;
    Consumer& operator=(const Consumer&) = delete;

    void stop();
};
