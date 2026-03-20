#include "linkedlist.hpp"

#include <algorithm>
#include <iostream>
#include <iterator>

int main() {
  LinkedList<int> list;

  std::reverse(list.begin(), list.end());
}