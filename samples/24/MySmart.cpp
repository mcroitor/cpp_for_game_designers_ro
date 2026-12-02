#include <iostream>

template<typename TYPE>
class MySmartPointer {
    TYPE * value;

public:
    MySmartPointer(TYPE* p): value {p} {}
    ~MySmartPointer() { delete value; }

    const TYPE operator * (void) const { return *value;}
    TYPE& operator * (void) { return *value;}
};

int main() {
    MySmartPointer<int> ptr {new int};

    *ptr = 10;

    std::cout << *ptr;
    return 0;
}