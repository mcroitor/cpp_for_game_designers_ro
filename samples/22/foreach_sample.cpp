#include <iostream>
//#include <algorithm>
#include <vector>

template<typename InputIter, typename Func>
void for_each(InputIter begin, InputIter end, Func function){
    while(begin != end){
        function(*begin);
        ++begin;
    }
}

template <class IIter, class T>
IIter find(IIter first, IIter last, const T& val){
    while(first != last){
        if (*first == val) {
            return first;
        }
        ++first;
    }
    return last;
}

template <class IIter, class UPred>
IIter find_if(IIter first, IIter last, const UPred& pred){
    while(first != last){
        if (pred(*first) == true) {
            return first;
        }
        ++first;
    }
    return last;
}


void print(int i);

int main() {
    std::vector<int> data {8, 12, 10, 5, 4, 9, 13, 15};

    for_each(data.begin(), data.end(), print);

    auto p = find(data.begin(), data.end(), 4);
    if (p != data.end()) {
        print (*p);
    } else {
        std::cout << "element not found" << std::endl;
    }
    return 0;
}

void print(int i) {
    std::cout << i << " ";
}
