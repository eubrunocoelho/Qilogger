#ifndef KEYBOARD_MONITOR_H
#define KEYBOARD_MONITOR_H

#include "infrastructure/keyboard/KeyboardReader.h"
#include "infrastructure/storage/FileWriter.h"

#include <atomic>
#include <condition_variable>
#include <mutex>
#include <queue>
#include <thread>

class KeyboardMonitor
{
public:
    KeyboardMonitor(
        KeyboardReader &reader,
        FileWriter &writer);

    ~KeyboardMonitor();

    void run();

private:
    void workerLoop();

    KeyboardReader &reader;
    FileWriter &writer;

    std::queue<KeyEvent> queue;
    std::mutex queueMutex;
    std::condition_variable queueCv;

    std::atomic<bool> running{false};
    std::thread worker;
};

#endif