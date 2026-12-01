#include <iostream>
#include <mutex>
#include <thread>
#include <string>

class some_big_object {
    private:
        std::string data;
    public:
        some_big_object(std::string const& value) : data(value) {}

        void show() const {
            std::cout << data << std::endl;
        }

        friend void swap(some_big_object& lhs, some_big_object& rhs) {
            lhs.data.swap(rhs.data);
        }
};

class X {
  private:
    some_big_object some_detail;
    std::mutex m;
  public:
    X(some_big_object const& sd):some_detail(sd){}

    friend void swap(X& lhs, X& rhs) {
        if(&lhs==&rhs)
            return;

        std::scoped_lock guard(lhs.m,rhs.m);
        
        // std::lock(lhs.m, rhs.m);
        // std::lock_guard<std::mutex> lock_a(lhs.m,std::adopt_lock);
        // std::lock_guard<std::mutex> lock_b(rhs.m,std::adopt_lock);

        swap(lhs.some_detail,rhs.some_detail);
    }

    void show() {
        std::lock_guard lock(m);
        some_detail.show();
    }
};

int main() {
    X a(some_big_object("Objeto A"));
    X b(some_big_object("Objeto B"));


    std::cout << "Before Swap" << std::endl;
    a.show();
    b.show();

    std::thread t1([&]() {
        swap(a , b);
    });


    std::thread t2([&]() {
        swap(b , a);
    });

    t1.join();
    t2.join();

    std::cout << "After Swap" << std::endl;
    a.show();
    b.show();

    return 0;
}