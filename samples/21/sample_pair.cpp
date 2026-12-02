#include <iostream>

template<typename TYPE1, typename TYPE2>
struct pair {
    TYPE1 first;
    TYPPE2 second;
};

int main() {
    pair<int, double> p = {1, 2.0};

    std::cout << p.first << " " << p.second;
    return 0;
}