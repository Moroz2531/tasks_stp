#include <format>
#include <iostream>

#include <unistd.h>

int main(int argc, char* argv[]) {
    
    int opt;
    char* endptr;
    //int count_line = 10, count_bytes;

  while ((opt = getopt(argc, argv, "n:c:")) != -1)
  {
    switch(opt)
    {
        case 'n':
            std::cout << std::strtol(optarg, &endptr, 10) << '\n';
            printf("%s\n", endptr);
            break;
        case 'c':
            std::cout << std::strtol(optarg, &endptr, 10) << '\n';
            printf("%s\n", endptr);
            break;
        default:
            std::cerr << std::format("Usage {} <file> [[-n <lines>] | [-c <bytes>]]\n", argv[0]);
            break;
    }
  }
  return 0;
}