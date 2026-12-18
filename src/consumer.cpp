#include "../lib/consumer.h"

#include <iostream>

Consumer::Consumer(int id, bool verbose, BlockingQueue<Task*>& taskQueue, BlockingQueue<Task*>& resQueue): id(id), verbose(verbose), taskQueue(taskQueue), resQueue(resQueue) {
    this->running = true;
    this->worker = std::thread(&Consumer::run, this);
}

Consumer::~Consumer() {
    this->stop();
}

void Consumer::run() {
    if (this->verbose) std::cout << std::format("[{}] Consumer #{} is running", timestamp(), this->id) << std::endl;

    while (this->running) {
        Task* task;
        if (!this->taskQueue.pop(task)) break;

        if (this->verbose) std::cout << std::format("[{}] Consumer #{} began processing task #{}", timestamp(), this->id, task->id) << std::endl;
        task->process();
        this->resQueue.push(task);
        if (this->verbose) std::cout << std::format("[{}] Consumer #{} finished processing task #{}", timestamp(), this->id, task->id) << std::endl;
    }
}

void Consumer::stop() {
    this->running = false;
    if (this->worker.joinable()) this->worker.join();
}

std::string Consumer::timestamp() {
    auto curTime = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    char buffer[9];
    std::strftime(buffer, sizeof(buffer), "%H:%M:%S", std::localtime(&curTime));
    std::string timestamp(buffer);
    return timestamp;
}
