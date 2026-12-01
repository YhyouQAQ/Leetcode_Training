#include <fstream>
#include <string>
#include <iostream>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif

int main() {
    std::ifstream in("wow.txt", std::ios::in);
    std::string line;
    getline(in, line);
    std::cout << line << '\n' << "readf" << '\n';
    in.close();
    std::ofstream out("wow.txt",std::ios::app);
    out << "wow_talent" <<'\n';
    out.close();
    std::cout << "writef" << '\n';
    return 0;
}