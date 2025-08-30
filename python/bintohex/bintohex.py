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
