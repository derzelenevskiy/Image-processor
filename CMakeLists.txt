cmake_minimum_required(VERSION 3.28.3)
project(Image_processor)

set(CMAKE_CXX_STANDARD 26)

add_executable(Image_processor src/main.cpp
        lib/blocking_queue.h
        lib/producer.h
        lib/consumer.h
        src/consumer.cpp
        src/producer.cpp
        src/task.cpp
        lib/task.h)
