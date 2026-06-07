#include <iostream>
#include <atomic>
#include <thread>
#include <vector>

class Counter {
public:
    void increment() {
        ++count_;
    }

    int get() const { return count_; }

private:
    std::atomic<int> count_ = 0;
};


int main() {
    Counter counter;
    std::vector<std::thread> threads;

    for (int i = 0; i < 10; ++i)
        threads.emplace_back([&counter]() {
            for (int j = 0; j < 1000; ++j)
                counter.increment();  // 10 threads x 1000 each
        });

    for (auto& t : threads) t.join();
    std::cout << "Expected: 10000\n" << "Got: " << counter.get() << "\n";
}
