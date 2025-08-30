

---

### 1️⃣ Chương trình xuất Hex Dump

```cpp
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

```

**Cách dùng:**

```bash
g++ -std=c++17 -O2 bintohex.cpp -o bintohex.exe
bintohex.exe haisophan.mobi haisophan.hex
```

File `haisophan.hex` sẽ chứa dữ liệu dưới dạng hexa.

---

### 2️⃣ Chương trình từ Hex Dump quay lại Binary

```cpp
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <input_hex_file> <output_bin_file>\n";
        return 1;
    }

    std::ifstream in(argv[1]);
    if (!in) {
        std::cerr << "Cannot open input file\n";
        return 1;
    }

    std::ofstream out(argv[2], std::ios::binary);
    if (!out) {
        std::cerr << "Cannot open output file\n";
        return 1;
    }

    std::string token;
    while (in >> token) {
        // Bỏ qua những token rỗng hoặc newline
        if (token.empty()) continue;

        // Chuyển hex string sang byte
        unsigned int byte;
        std::stringstream ss;
        ss << std::hex << token;
        ss >> byte;

        out.put(static_cast<unsigned char>(byte));
    }

    std::cout << "Conversion finished.\n";
    return 0;
}

```

**Cách dùng:**

```bash
g++ -std=c++17 -O2 hex2bin.cpp -o hex2bin.exe
hex2bin.exe haisophan.hex haisophan_restored.mobi
```

---

### ✅ Giải thích

1. **Hex dump**: Đọc từng byte của file nhị phân, xuất ra giá trị hexa.
2. **Hex to binary**: Đọc các giá trị hexa, chuyển về byte và ghi vào file nhị phân mới.

---

