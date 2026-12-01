#include <exception>
#include <memory>
#include <mutex>
#include <stack>
#include <thread>
#include <iostream>

struct empty_stack:std::exception {
    const char* what() const noexcept override {
        return "Empy Stack";
    }
};

template<typename T> class threadsafe_stack {
  private:
    std::stack<T> data;
    mutable std::mutex m;
  public:
    threadsafe_stack() {}

    threadsafe_stack(const threadsafe_stack& other) {
        std::lock_guard<std::mutex> lock(other.m);
        data=other.data;
    }

    threadsafe_stack& operator=(const threadsafe_stack&) = delete;

    void push(T new_value) {
        std::lock_guard<std::mutex> lock(m);
        data.push(std::move(new_value));
    }

    std::shared_ptr<T> pop() {
        std::lock_guard<std::mutex> lock(m);
        if(data.empty()) throw empty_stack();
        std::shared_ptr<T> const res(std::make_shared<T>(data.top()));
        data.pop();
        return res;
    }

    void pop(T& value) {
        std::lock_guard<std::mutex> lock(m);
        if(data.empty()) throw empty_stack();
        value=data.top();
        data.pop();
    }

    bool empty() const {
        std::lock_guard<std::mutex> lock(m);
        return data.empty();
    }
};

threadsafe_stack<int> s;

void producer() {
    for (uint16_t i = 0; i < 1000; ++i) {
        std::chrono::milliseconds dura(1);
        std::this_thread::sleep_for(dura);

        s.push(i);
    }
}

void consumer() {
    size_t n_hits = 0;
    for (uint16_t i = 0; i < 1000; ++i) {
        std::chrono::milliseconds dura(2);
        std::this_thread::sleep_for(dura);

        int value;
        s.pop(value);
        n_hits += value;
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