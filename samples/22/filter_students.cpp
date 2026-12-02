#include <iostream>
#include <algorithm>
#include <string>
#include <list>
#include <vector>

struct StudentData {
    std::wstring name;
    int median;

//    StudentData(const std::wstring& n, int m) : name(n), median(m) {}
};

void print(const StudentData& s) {
    std::wcout << s.name << ": " << s.median << std::endl;
}

bool the_best(const StudentData& s) {
    return s.median == 10;
}

int main() {
    std::locale::global(std::locale("en_US"));
    std::list<StudentData> students {
        {std::wstring(L"Zara Vitalie"), 9},
        {std::wstring(L"Oancea Alexandra"), 3},
        {std::wstring(L"Papanaga Damian"), 8},
        {std::wstring(L"Cernenchi Mihaela"), 10},
        {std::wstring(L"Șandrean Beatrice-Victoria"), 2},
        {std::wstring(L"Moscaliuc Dumitru"), 6},
    };

    std::vector<StudentData> the_bests;

    std::cout << "students:" << std::endl;
    std::for_each(students.begin(), students.end(), print);
    
    std::copy_if(students.begin(), students.end(), std::back_inserter(the_bests), the_best);
    
    std::cout << "best students:" << std::endl;
    std::for_each(the_bests.begin(), the_bests.end(), print);

    return 0;
}