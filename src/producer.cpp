#include "../lib/producer.h"

Producer::Producer(int id, int width, int height, int chunkHeight, std::vector<uint8_t>& data, BlockingQueue<Task*>& taskQueue, FilterType filter): id(id), width(width), height(height), chunkHeight(chunkHeight), taskQueue(taskQueue), filter(filter) {
    this->data = data;
    this->running = true;
    this->worker = std::thread(&Producer::run, this);
}

Producer::~Producer() {
    //Soft run() finishing
    this->stop();
}

void Producer::run() {
    size_t chunkId = 0;
    for (int y = 0; y < this->height; y += this->chunkHeight) {
        if (!this->running) break;

        //Creating new chunk, initializing its fields
        auto task = new Task();
        task->id = chunkId++;
        task->start_row = y;
        task->width = this->width;
        task->height = std::min(this->chunkHeight, this->height - y);
        task->filter = this->filter;

        //Assigning a slice (stripe) of image to the chunk
        size_t startIndex = y * this->width * 3;
        size_t endIndex = startIndex + (task->height * this->width * 3);
        task->data.assign(this->data.begin() + startIndex, this->data.begin() + endIndex);

        //Pushing the chunk into task queue
        this->taskQueue.push(task);
    }
}

void Producer::stop() {
    this->running = false;
    //Waiting for last iteration to complete
    if (this->worker.joinable()) this->worker.join();
}
