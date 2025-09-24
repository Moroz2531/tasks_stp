#include <cctype>
#include <format>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

bool is_printable(unsigned char c) {
  return c >= 32 && c <= 126;
}

int main(int argc, char* argv[]) {
  char* filename = nullptr;
  if (argc > 2) {
    std::cerr << std::format("Usage: ./{} [file].\n", argv[0]);
    return -1;
  } else if (argc == 2)
    filename = argv[1];

  std::ifstream fin(filename, std::ios::binary);
  if (filename != nullptr && !fin.is_open()) {
    std::cerr << "Error: file is not open.\n";
    return -1;
  }
  auto& in = (filename != nullptr) ? fin : std::cin;
  char buf[16];
  size_t offset = 0, bytes_read = 0;

  std::string data;
  std::cin >> data;
  std::cout << data << '\n';

  while ((bytes_read = in.readsome(buf, 16)) > 0) {
    std::string offset_str = std::format("{:08x}", offset);

    std::string hex_part;
    std::string ascii_part;

    for (size_t i = 0; i < bytes_read; i++) {
      hex_part += std::format("{:02x}", buf[i]);

      if (is_printable(buf[i]))
        ascii_part += buf[i];
      else
        ascii_part += '.';

      if (i == 7)
        hex_part += "  ";
      else if (i < bytes_read - 1)
        hex_part += " ";
    }
    std::cout << std::format("{}  {:48}  |{}|\n", offset_str, hex_part,
                             ascii_part);
    offset += bytes_read;
  }
  std::cout << std::format("{:08x}\n", offset);
  return 0;
}