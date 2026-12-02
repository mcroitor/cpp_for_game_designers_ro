#include <iostream>
#include <string>

int square(int x){
    return x*x;
}

struct function {
    virtual int operator() (int x) const = 0;
};

struct _square: public function
{
    int operator() (int x) const{
        return x*x;
    }

    const std::string name() const {
        return "square";
    }
};

struct increment: public function
{
    int operator() (int x) const{
        return ++x;
    }

    const std::string name() const {
        return "increment";
    }
};

int calculate(int x, const function& f) {
    return f(x);
}

int main(){
    int a = 42;
    _square square2;
    increment inc;
    std::cout << a << "^2 = " << square(a) << std::endl;
    std::cout << a << "^2 = " << square2(a) << std::endl;
    std::cout << "calculate( "<< a << ", " << square2.name() << ") = " << calculate(a, square2) << std::endl;
    std::cout << "calculate( "<< a << ", " << inc.name() << ") = " << calculate(a, inc) << std::endl;
    return 0;
}

