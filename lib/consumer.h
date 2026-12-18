#pragma once
#include <thread>

#include "blocking_queue.h"
#include "task.h"

class Consumer {
    const int id;
    bool running;
    const bool verbose;
    std::thread worker;
    BlockingQueue<Task*>& taskQueue;
    BlockingQueue<Task*>& resQueue;

    void run();
    static std::string timestamp();

public:
    Consumer(int id, bool verbose, BlockingQueue<Task*>& taskQueue, BlockingQueue<Task*>& resQueue);
    ~Consumer();
    Consumer(const Consumer&) = delete;
    Consumer& operator=(const Consumer&) = delete;

    void stop();
};
