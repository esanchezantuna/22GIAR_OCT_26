#include <thread>
#include <mutex>
#include <iostream>

class some_data {
  private:
    int a;
  public:
    void inc_a(int value) {
        a += value;
    }

    void do_something() {
        std::cout << a << std::endl;
    }
};

class data_wrapper {
  private:
    some_data data;
    std::mutex m;
  public:
    template<typename Function> void process_data(Function func) {
        std::lock_guard<std::mutex> l(m);
        func(data);
    }
};

some_data* unprotected;

void malicious_function(some_data& protected_data) {
    unprotected = &protected_data;
}

data_wrapper x;

void foo() {
    x.process_data(malicious_function);
    unprotected->inc_a(20);
    unprotected->do_something();
}

int main() {
    std::thread t1(foo);
    t1.join();

    return 0;
}