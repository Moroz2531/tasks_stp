#include <iostream>
#include <string>

#include "normpath.hpp"

int main(int argc, char** argv) {
  if (argc != 2) {
    std::cerr << "Usage: ./normpath <string>\n";
    return -1;
  }
  try {
    std::string path = normpath(argv[1]);
    std::cout << path << '\n';
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << '\n';
    return -1;
  }
  return 0;
}
