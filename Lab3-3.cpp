#include <iostream>
#include <thread>
#include <vector>
#include <shared_mutex>
#include <chrono>

std::shared_mutex rwlock;
int sharedData = 0;

void reader(int id) {
    for (int i = 0; i < 3; i++) {
        rwlock.lock_shared();
        std::cout << "Reader " << id << " read data = " << sharedData << "\n";
        rwlock.unlock_shared();
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
}

void writer(int id) {
    for (int i = 0; i < 3; i++) {
        rwlock.lock();
        sharedData += 10;
        std::cout << "Writer " << id << " updated data = " << sharedData << "\n";
        rwlock.unlock();
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
    }
}

int main() {
    std::vector<std::thread> readers;
    std::vector<std::thread> writers;

    for (int i = 1; i <= 3; ++i) {
        readers.emplace_back(reader, i);
    }
    for (int i = 1; i <= 2; ++i) {
        writers.emplace_back(writer, i);
    }

    for (auto& r : readers) r.join();
    for (auto& w : writers) w.join();

    std::cout << "Final sharedData = " << sharedData << "\n";
    return 0;
}