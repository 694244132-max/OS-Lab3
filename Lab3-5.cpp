#include <iostream>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <atomic>
#include <vector>
#include <chrono>

std::queue<std::function<void()>> tasks; // task queue
std::mutex mtx; // mutex for queue
std::condition_variable cv; // condition variable
std::atomic<bool> done(false); // Flag to stop threads

// Worker thread function
void worker(int id) {
    while (!done) {
        std::function<void()> task;
        {
            std::unique_lock<std::mutex> lock(mtx);
            cv.wait(lock, [] { return !tasks.empty() || done; }); // wait for task
            if (done && tasks.empty()) break;
            task = std::move(tasks.front());
            tasks.pop();
        }
        if (task) {
            std::cout << "Worker " << id << " executing task\n";
            task();
        }
    }
}

int main() {
    std::vector<std::thread> workers;
    for (int i = 1; i <= 3; ++i) {
        workers.emplace_back(worker, i);
    }

    for (int i = 1; i <= 6; ++i) {
        {
            std::lock_guard<std::mutex> lock(mtx);
            tasks.push([i] {
                std::cout << "  -> Running job #" << i << "\n";
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
            });
        }
        cv.notify_one();
    }

    std::this_thread::sleep_for(std::chrono::seconds(1));
    done = true;
    cv.notify_all();

    for (auto& w : workers) {
        if (w.joinable()) w.join();
    }

    std::cout << "Thread pool shut down cleanly.\n";
    return 0;
}