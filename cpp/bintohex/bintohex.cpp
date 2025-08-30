#include <iostream>
#include <fstream>
#include <iomanip>

int main(int argc, char* argv[]) {
    if (argc != 3) { 
        std::cerr << "Usage: " << argv[0] << " <input> <output>\n"; 
        return 1; 
    }

    std::ifstream file(argv[1], std::ios::binary);
    if (!file) { std::cerr << "Cannot open input\n"; return 1; }

    std::ofstream out(argv[2], std::ios::binary);
    if (!out) { std::cerr << "Cannot open output\n"; return 1; }

    const size_t bufSize = 4096;
    unsigned char buffer[bufSize];
    size_t count = 0;

    while (file.read(reinterpret_cast<char*>(buffer), bufSize) || file.gcount() > 0) {
        size_t n = file.gcount();
        for (size_t i = 0; i < n; ++i) {
            out << std::hex << std::setw(2) << std::setfill('0') << (int)buffer[i] << " ";
            count++;
            if (count % 16 == 0) out << "\n";
        }
    }
    if (count % 16 != 0) out << "\n";

    return 0;
}