#include <stack>
#include <thread>
#include <mutex>
#include <iostream>
#include <algorithm>

std::stack<int> s;
std::mutex mutex;

void producer() {
    for (uint16_t i = 0; i < 1000; ++i) {
        std::chrono::milliseconds dura(2);
        std::this_thread::sleep_for(dura);

        s.emplace(i);
    }
}

void consumer() {
    size_t n_hits = 0;
    for (uint16_t i = 0; i < 1000; ++i) {
        std::chrono::milliseconds dura(2);
        std::this_thread::sleep_for(dura);

        if (!s.empty()) {
            int const value = s.top();
            s.pop();
            n_hits += value;
        }
    }

    std::cout << "Hits= " << n_hits << std::endl;
}

int main() {
    // producer();
    // consumer();
    std::thread t1(producer);
    std::thread t2(consumer);

    t1.join();
    t2.join();

    return 0;
}