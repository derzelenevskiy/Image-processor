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
    if (this->verbose) std::cout << std::format("[{}] Consumer #{} is running", timestamp(), this->id) << std::endl;

    while (this->running) {
        //Extracting task from queue, finishing function execution if empty
        Task* task;
        if (!this->taskQueue.pop(task)) break;

        if (this->verbose) std::cout << std::format("[{}] Consumer #{} began processing task #{}", timestamp(), this->id, task->id) << std::endl;
        //Processing chunk according to its FilterType
        task->process();
        //Simulated processing time is sleep flag is true
        if (this->sleep) std::this_thread::sleep_for(1s);
        //Pushing processed chunk to result queue
        this->resQueue.push(task);
        if (this->verbose) std::cout << std::format("[{}] Consumer #{} finished processing task #{}", timestamp(), this->id, task->id) << std::endl;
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
    char buffer[9];
    std::strftime(buffer, sizeof(buffer), "%H:%M:%S", std::localtime(&curTime));
    std::string timestamp(buffer);
    return timestamp;
}
