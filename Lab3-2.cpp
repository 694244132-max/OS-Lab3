#include <iostream>
#include <thread>
#include <vector>
#include <mutex>

std::mutex cout_mtx;

void workerTask(int id, int count) {
    for (int i = 1; i <= count; ++i) {
        std::lock_guard<std::mutex> lock(cout_mtx);
        std::cout << "[Lab3-2] Thread " << id << " (TID: " << std::this_thread::get_id()
                  << ") step " << i << "\n";
    }
}

int main() {
    const int numThreads = 4;
    std::vector<std::thread> threads;

    for (int i = 1; i <= numThreads; ++i) {
        threads.emplace_back(workerTask, i, 3);
    }

    for (auto& t : threads) {
        if (t.joinable()) {
            t.join();
        }
    }

    std::cout << "All threads completed.\n";
    return 0;
}