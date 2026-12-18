#include "../lib/consumer.h"

#include <iostream>
#include <chrono>

Consumer::Consumer(int id, bool verbose, bool sleep, BlockingQueue<Task*>& taskQueue, BlockingQueue<Task*>& resQueue): id(id), verbose(verbose), sleep(sleep), taskQueue(taskQueue), resQueue(resQueue) {
    this->running = true;
    this->worker = std::thread(&Consumer::run, this);
}

Consumer::~Consumer() {
    //Soft run() finishing
    this->stop();
}

void Consumer::run() {
    using namespace std::chrono_literals;
    if (this->verbose) std::cout << std::format("[{}] Consumer #{} is running \n", timestamp(), this->id);

    while (this->running) {
        //Extracting task from queue, finishing function execution if empty
        Task* task;
        if (!this->taskQueue.pop(task)) break;
        auto taskId = task->id;
        if (this->verbose) std::cout << std::format("[{}] Consumer #{} began processing task #{}\n", timestamp(), this->id, taskId);
        //Processing chunk according to its FilterType
        task->process();
        //Simulated processing time if sleep flag is true
        if (this->sleep) std::this_thread::sleep_for(1s);
        //Pushing processed chunk to result queue
        this->resQueue.push(task);
        if (this->verbose) std::cout << std::format("[{}] Consumer #{} finished processing task #{}\n", timestamp(), this->id, taskId);
    }
}

void Consumer::stop() {
    this->running = false;
    //Waiting for last iteration to complete
    if (this->worker.joinable()) this->worker.join();
}

//Static method returning timestamp as a string
std::string Consumer::timestamp() {
    auto curTime = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()) % 1000;
    char buffer[13];
    size_t len = std::strftime(buffer, sizeof(buffer), "%H:%M:%S", std::localtime(&curTime));
    std::snprintf(buffer + len, sizeof(buffer) - len, ".%03lld", static_cast<long long>(ms.count()));
    return {buffer};
}
