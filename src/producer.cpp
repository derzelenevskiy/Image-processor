#include "../lib/producer.h"

Producer::Producer(int id, int width, int height, int chunkHeight, std::vector<uint8_t>& data, BlockingQueue<Task*>& taskQueue): id(id), width(width), height(height), chunkHeight(chunkHeight), taskQueue(taskQueue) {
    this->data = data;
    this->running = true;
    this->worker = std::thread(&Producer::run, this);
}

Producer::~Producer() {
    this->stop();
}

void Producer::run() {
    size_t chunkId = 0;
    for (int y = 0; y < this->height; y += this->chunkHeight) {
        auto task = new Task();
        task->id = chunkId++;
        task->start_row = y;
        task->rows_count = std::min(this->chunkHeight, this->height - y);
        task->width = this->width;

        size_t startIndex = y * this->width * 3;
        size_t endIndex = startIndex + (task->rows_count * this->width * 3);
        task->data.assign(this->data.begin() + startIndex, this->data.begin() + endIndex);

        this->taskQueue.push(task);
    }
}

void Producer::stop() {
    this->running = false;
    if (this->worker.joinable()) this->worker.join();
}
