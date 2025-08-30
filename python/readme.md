
---

### 1️⃣ Hex dump từ file nhị phân

```python
# bin2hex.py
import sys

def bin_to_hex(input_file, output_file):
    try:
        with open(input_file, "rb") as f_in, open(output_file, "w") as f_out:
            while byte := f_in.read(16):  # đọc 16 byte mỗi lần
                hex_bytes = ' '.join(f'{b:02X}' for b in byte)
                f_out.write(hex_bytes + '\n')
        print(f"Converted {input_file} -> {output_file} successfully.")
    except Exception as e:
        print(f"Error: {e}")

if __name__ == "__main__":
    if len(sys.argv) != 3:
        print(f"Usage: python {sys.argv[0]} input.bin output.hex")
        sys.exit(1)

    bin_to_hex(sys.argv[1], sys.argv[2])

```

**Cách dùng:**

```bash
python bin2hex.py haisophan.mobi haisophan.hex
```

---

### 2️⃣ Chuyển hex dump về lại binary

```python
import sys

def hex_to_bin(input_file, output_file):
    try:
        with open(input_file, 'r') as f_in, open(output_file, 'wb') as f_out:
            for line in f_in:
                # loại bỏ khoảng trắng đầu cuối, bỏ dòng rỗng
                line = line.strip()
                if not line:
                    continue
                # tách từng byte hex
                for byte_str in line.split():
                    try:
                        byte = int(byte_str, 16)
                        f_out.write(byte.to_bytes(1, 'big'))
                    except ValueError:
                        # bỏ qua nếu không phải hex
                        print(f"Skipping invalid hex: {byte_str}")
        print(f"Hex -> binary conversion done: {output_file}")
    except Exception as e:
        print(f"Error: {e}")

if __name__ == "__main__":
    if len(sys.argv) != 3:
        print(f"Usage: {sys.argv[0]} input.hex output.bin")
        sys.exit(1)
    hex_to_bin(sys.argv[1], sys.argv[2])

```

**Cách dùng:**

```bash
python hex2bin.py haisophan.hex haisophan.mobi
```

---

### ✅ Giải thích

1. **Hex dump**: đọc từng byte, in ra dạng hexa (`02x` đảm bảo 2 ký tự cho mỗi byte).
2. **Hex to binary**: đọc hexa, convert thành số nguyên (`int(hex_byte, 16)`), ghi ra file nhị phân.

---

