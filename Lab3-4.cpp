#include <iostream>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <chrono>

std::queue<int> buffer;
const size_t MAX_SIZE = 5;
std::mutex mtx;
std::condition_variable cv_producer;
std::condition_variable cv_consumer;
bool finished = false;

void producer(int items) {
    for (int i = 1; i <= items; ++i) {
        std::unique_lock<std::mutex> lock(mtx);
        cv_producer.wait(lock, [] { return buffer.size() < MAX_SIZE; });

        buffer.push(i);
        std::cout << "Producer produced: " << i << " (Buffer size: " << buffer.size() << ")\n";

        lock.unlock();
        cv_consumer.notify_one();
        std::this_thread::sleep_for(std::chrono::milliseconds(120));
    }

    {
        std::lock_guard<std::mutex> lock(mtx);
        finished = true;
    }
    cv_consumer.notify_all();
}

void consumer(int id) {
    while (true) {
        std::unique_lock<std::mutex> lock(mtx);
        cv_consumer.wait(lock, [] { return !buffer.empty() || finished; });

        if (buffer.empty() && finished) {
            break;
        }

        int item = buffer.front();
        buffer.pop();
        std::cout << "Consumer " << id << " consumed: " << item << " (Buffer size: " << buffer.size() << ")\n";

        lock.unlock();
        cv_producer.notify_one();
        std::this_thread::sleep_for(std::chrono::milliseconds(180));
    }
}

int main() {
    std::thread prod(producer, 10);
    std::thread cons1(consumer, 1);
    std::thread cons2(consumer, 2);

    prod.join();
    cons1.join();
    cons2.join();

    std::cout << "Producer-Consumer finished.\n";
    return 0;
}