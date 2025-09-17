#include <cctype>
#include <format>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

void print_usage(const char* program_name) {
  std::cout << "Использование: " << program_name << " <файл>\n";
}

bool is_printable(unsigned char c) {
  return c >= 32 && c <= 127;
}

void hexdump_file(const std::string& filename) {
  std::ifstream file(filename, std::ios::binary);
  if (!file.is_open()) {
    throw std::runtime_error("Не удалось открыть файл: " + filename);
  }

  std::vector<unsigned char> buffer(16);
  size_t offset = 0;
  size_t bytes_read = 0;

  while ((bytes_read = file.readsome((char*)(buffer.data()), 16)) > 0) {
    std::string offset_str = std::format("{:08x}", offset);

    std::string hex_part;
    std::string ascii_part;

    for (size_t i = 0; i < bytes_read; i++) {
      hex_part += std::format("{:02x}", buffer[i]);

      if (is_printable(buffer[i])) {
        ascii_part += (char)(buffer[i]);
      } else {
        ascii_part += '.';
      }
      if (i == 7) {
        hex_part += "  ";
      } else if (i < bytes_read - 1) {
        hex_part += " ";
      }
    }

    std::cout << std::format("{}  {:48}  |{}|\n", offset_str, hex_part,
                             ascii_part);
    offset += bytes_read;
  }

  std::cout << std::format("{:08x}\n", offset);
}

int main(int argc, char* argv[]) {
  if (argc != 2) {
    print_usage(argv[0]);
    return 1;
  }

  std::string filename = argv[1];

  if (filename == "--help" || filename == "-h") {
    print_usage(argv[0]);
    return 0;
  }

  try {
    hexdump_file(filename);
  } catch (const std::exception& e) {
    std::cerr << "Ошибка: " << e.what() << "\n";
    return 1;
  }

  return 0;
}