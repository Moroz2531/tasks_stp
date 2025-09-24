#include <format>
#include <fstream>
#include <iostream>
#include <string>

#include <unistd.h>

struct Arg {
  const char* filename{nullptr};
  int line{10}, bytes{-1};
};

int main(int argc, char* argv[]) {
  if (argc > 4) {
    std::cerr << "Error: many arguments.\n";
    return -1;
  }

  Arg arg;
  int opt, val, flagOpt = 0, flagGetFilename = 0;
  char* endptr{nullptr};

  for (int i = 1; i < argc; i++) {
    if (argv[i][0] == '-') {
      i++;
      continue;
    }
    if (flagGetFilename) {
      std::cerr
          << "Error: there should not be more than one file per output.\n";
      return -1;
    }
    arg.filename = argv[i];
    flagGetFilename = 1;
  }
  while ((opt = getopt(argc, argv, "n:c:")) != -1) {
    switch (opt) {
      case 'n':
      case 'c':
        if (flagOpt) {
          std::cerr << std::format("Error: extra argument '-{}'.\n", opt);
          return -1;
        }
        val = static_cast<int>(std::strtol(optarg, &endptr, 10));
        if (*endptr) {
          std::cerr << std::format("Error: unknown characters '{}'.\n", optarg);
          return -1;
        }
        if (val < 0) {
          std::cerr << "Error: number must be non-negative.\n";
          return -1;
        }
        if (opt == 'n')
          arg.line = val;
        else
          arg.bytes = val;
        flagOpt = 1;
        break;
      default:
        std::cerr << "Error: unknown argument.\n";
        return -1;
    }
  }
  std::ifstream fin(arg.filename);

  if (arg.filename != nullptr && !fin.is_open()) {
    std::cerr << std::format("Error: unable to open file named '{}'.\n",
                             arg.filename);
    return -1;
  }
  auto& in = (arg.filename != nullptr) ? fin : std::cin;

  if (arg.bytes >= 0) {
    int i = 0;
    for (char c = in.get(); i < arg.bytes && !in.eof(); c = in.get(), i++)
      std::cout << c;
  } else {
    std::string str;

    for (int i = 0; i < arg.line && std::getline(in, str); i++)
      std::cout << str << '\n';
  }
}
