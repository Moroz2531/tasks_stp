#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

void print_usage(const char* program_name) {
  std::cerr << "Использование: " << program_name
            << " [OPTION {n, c}]... [FILE]...\n";
}

void print_file_header(const std::string& filename, int file_count) {
  if (file_count > 1) {
    if (filename == "-") {
      std::cout << "==> стандартный ввод <==\n";
    } else {
      std::cout << "==> " << filename << " <==\n";
    }
  }
}

void process_file(std::istream& input,
                  const std::string& filename,
                  int line_count,
                  int byte_count,
                  int file_count,
                  bool is_stdin) {
  if (!is_stdin) {
    print_file_header(filename, file_count);
  }

  if (byte_count > 0) {
    char ch = 0;
    int bytes_read = 0;
    while (input.get(ch) && bytes_read < byte_count) {
      std::cout << ch;
      bytes_read++;
    }
  } else {
    std::string line;
    int lines_read = 0;
    while (std::getline(input, line) && lines_read < line_count) {
      std::cout << line << '\n';
      lines_read++;
    }
  }

  if (!is_stdin && (file_count > 1)) {
    std::cout << '\n';
  }
}

bool parse_flags(int argc,
                 char* argv[],
                 int& line_count,
                 int& byte_count,
                 std::vector<std::string>& files) {
  bool ret_status = true;
  for (int i = 1; i < argc; i++) {
    std::string arg = argv[i];

    if (arg == "--help") {
      print_usage(argv[0]);
      ret_status = false;
    } else if (arg == "-n" || arg == "--lines") {
      if (i + 1 < argc) {
        line_count = std::atoi(argv[++i]);
        byte_count = -1;
        if (line_count == 0 && argv[i] != std::string("0")) {
          std::cerr << "Ошибка: опция " << arg
                    << " требует целочисленный аргумент\n";
          ret_status = false;
        }
      } else {
        std::cerr << "Ошибка: опция " << arg << " требует аргумент\n";
        ret_status = false;
      }
    } else if (arg == "-c" || arg == "--bytes") {
      if (i + 1 < argc) {
        byte_count = std::atoi(argv[++i]);
        line_count = -1;
        if (byte_count == 0 && argv[i] != std::string("0")) {
          std::cerr << "Ошибка: опция " << arg
                    << " требует целочисленный аргумент\n";
          ret_status = false;
        }
      } else {
        std::cerr << "Ошибка: опция " << arg << " требует аргумент\n";
        ret_status = false;
      }
    } else if (arg[0] == '-' && arg[1] != 'n' && arg[1] != 'c') {
      std::cerr << "Неизвестная опция: " << arg << '\n';
      print_usage(argv[0]);
      ret_status = false;
    } else {
      files.push_back(arg);
    }
  }
  return ret_status;
}

int main(int argc, char* argv[]) {
  std::vector<std::string> files;
  int line_count = 10;
  int byte_count = -1;

  bool can_read = parse_flags(argc, argv, line_count, byte_count, files);

  if (files.empty()) {
    files.push_back("-");
  }

  int file_count = files.size();
  bool has_error = false;
  if (can_read)
    for (const auto& filename : files) {
      if (filename == "-") {
        process_file(std::cin, filename, line_count, byte_count, file_count,
                     true);
      } else {
        std::ifstream file(filename);
        if (!file.is_open()) {
          std::cerr << "head: невозможно открыть '" << filename
                    << "' для чтения\n";
          has_error = true;
          continue;
        }

        process_file(file, filename, line_count, byte_count, file_count, false);
        file.close();
      }
    }

  return has_error ? 1 : 0;
}