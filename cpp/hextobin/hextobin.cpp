#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cctype>
#include <vector>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " input.hex output.bin\n";
        return 1;
    }

    std::ifstream infile(argv[1]);
    if (!infile) {
        std::cerr << "Cannot open input file: " << argv[1] << "\n";
        return 1;
    }

    std::ofstream outfile(argv[2], std::ios::binary);
    if (!outfile) {
        std::cerr << "Cannot open output file: " << argv[2] << "\n";
        return 1;
    }

    std::string line;
    std::vector<unsigned char> bytes;

    while (std::getline(infile, line)) {
        std::istringstream iss(line);
        std::string hexByte;
        while (iss >> hexByte) {
            if (hexByte.size() != 2) continue; // bỏ qua giá trị không phải byte
            unsigned int byte;
            std::stringstream ss;
            ss << std::hex << hexByte;
            ss >> byte;
            bytes.push_back(static_cast<unsigned char>(byte));
        }
    }

    outfile.write(reinterpret_cast<char*>(bytes.data()), bytes.size());

    std::cout << "Converted " << bytes.size() << " bytes from hex to binary.\n";
    return 0;
}
