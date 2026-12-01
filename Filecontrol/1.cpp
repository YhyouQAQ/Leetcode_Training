#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
    #ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
    #endif

    std::ifstream in("text.txt");
    if(!in) return 1;
    std::string line;
    std::vector<std::string> lines;
    while (std::getline(in , line)) {
        std::cout << line << '\n';
        lines.push_back(line);
    }
    for(size_t i = 0; i < lines.size(); i++) {
        std::cout << lines[i] << '\n';
    }
    return 0;
}