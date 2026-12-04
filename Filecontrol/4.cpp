#include <string>
#include <fstream>
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

int main() {
    #ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
    #endif
    std::ifstream in("cop.txt");
    long long num;
    long long sum = 0;
    while (std::cin >> num) {
        sum += num;
        std::cout << "!";
    }
    in.close();
    std::ofstream out("cop.txt", std::ios::app);
    


}