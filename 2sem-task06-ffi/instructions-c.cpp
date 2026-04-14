#include <format>
#include <iostream>

class Math {
 public:
  int add(int a, int b) { return a + b; }
  int mult(int a, int b) { return a * b; }
  void greet(const char* name) {
    std::cout << std::format("hello, {}\n", name);
  }
};

extern "C" {
int add(int a, int b);
int mult(int a, int b);
void greet(const char* name);
}

int add(int a, int b) {
  return a + b;
}

int mult(int a, int b) {
  return a * b;
}

void greet(const char* name) {
  printf("hello, %s!\n", name);
}
