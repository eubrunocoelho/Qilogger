#include "KeyboardMonitor.h"

#include <windows.h>

KeyboardMonitor::KeyboardMonitor(
    KeyboardReader &reader,
    FileWriter &writer) : reader(reader), writer(writer) {}

KeyboardMonitor::~KeyboardMonitor()
{
    running = false;
    queueCv.notify_all();
    if (worker.joinable())
        worker.join();

    reader.stop();
}

void KeyboardMonitor::run()
{
    running = true;

    // Thread que escreve no ficheiro (não bloqueaia o hook).
    worker = std::thread(&KeyboardMonitor::workerLoop, this);

    // Instala o hook global. O callback só enfileira.
    const bool ok = reader.start([this](const KeyEvent &event)
                                 {
        // ESC encerra o monitor
        if (event.pressed && event.virtualKey == VK_ESCAPE)
        {
            running = false;
            queueCv.notify_all();
            PostQuitMessage(0);
            return;
        }
        {
            std::lock_guard<std::mutex> lock(queueMutex);
            queue.push(event);
        }
        queueCv.notify_one(); });

    if (!ok)
        return;

    // Bombeia mensagens: obrigatório para o hook funcionar.
    reader.pumpMessages();
}

void KeyboardMonitor::workerLoop()
{
    while (true)
    {
        KeyEvent event{};

        {
            std::unique_lock<std::mutex> lock(queueMutex);
            queueCv.wait(lock, [this]
                         { return !queue.empty() || !running; });

            if (queue.empty() && !running)
                break;

            event = queue.front();
            queue.pop();
        }

        writer.write(event);
    }

    // Drena o que restar.
    std::lock_guard<std::mutex> lock(queueMutex);
    while (!queue.empty())
    {
        writer.write(queue.front());
        queue.pop();
    }
}