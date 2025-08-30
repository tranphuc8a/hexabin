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
