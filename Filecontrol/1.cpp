#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ifstream in("text.txt");//1
    std::string line;
    std::vector<std::string> memory;
    while(std::getline(in, line)) {
        memory.push_back(line);
    }
    in.close();//2
    std::ofstream out("out.txt");//3
    for (std::string p : memory) {
        out << p << '\n';
    }
    out.close();
    return 0;
}