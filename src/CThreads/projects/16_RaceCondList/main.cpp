#include <list>
#include <thread>
#include <mutex>
#include <iostream>
#include <algorithm>

std::list<int> list;
std::mutex mutex;

void addToList(int new_value) {
  std::lock_guard guard(mutex);
  list.push_back(new_value);
}

bool contains(int value) {
  std::lock_guard guard(mutex);
  return std::find(list.begin(), list.end(), value) != list.end();
}

void producer() {
    for (uint16_t i = 0; i < 1000; ++i) {
        std::chrono::milliseconds dura(2);
        std::this_thread::sleep_for(dura);

        addToList(i);
    }
}

void consumer() {
    size_t n_hits = 0;
    for (uint16_t i = 0; i < 1000; ++i) {
        std::chrono::milliseconds dura(2);
        std::this_thread::sleep_for(dura);

        if (contains(i)) {
            ++n_hits;
        }
    }

    std::cout << "Hits= " << n_hits << std::endl;
}

int main() {
    std::thread t1(producer);
    std::thread t2(consumer);

    t1.join();
    t2.join();

    return 0;
}