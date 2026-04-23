#include <forward_list>
#include <functional>
#include <iostream>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <unordered_map>

#include "hashmap.hpp"

template <typename T,
          typename Hash = std::hash<T>,
          typename Deleter = std::default_delete<T>>
class Test : private Hash, private Deleter {
  T buf_;

 public:
  Test(T other) : buf_{other} {}

  size_t hash() { return this->Hash::operator()(buf_); }
};

struct hello {
  std::pair<size_t, int> pair;
  size_t hash;
};

int main() {
  containers::HashMap<size_t, int> map;

  std::cout << map.empty() << ' ' << (map.begin() == map.end()) << ' '
            << map.empty() << '\n';

  map[5] = 10;
  map[6] = 2;
  std::cout << &map[5] << ' ' << &map[6] << '\n';
  map[6] = 3;

  auto it10 = map.find(6);
  it10->second = 5;

  auto it3 = map.begin();
  std::cout << it3->first << ' ' << it3->second << '\n';

  std::cout << &map[6] << ' ' << map[6] << '\n';

  for (auto& i : map) {
    std::cout << i.first << ' ' << i.second << '\n';
    i.second = 1000;
  }
  std::cout << '\n';

  for (auto i : map) {
    std::cout << i.first << ' ' << i.second << '\n';
  }
  std::cout << '\n';

  containers::List<size_t> testing;

  testing.push_front(1);
  auto it = testing.push_front(2);
  testing.push_front(3);

  std::cout << "first\n";
  for (auto i : testing) {
    std::cout << i << ' ';
  }
  std::cout << '\n';

  testing.erase_after(it);

  std::cout << "second\n";
  for (auto i : testing) {
    std::cout << i << ' ';
  }
  std::cout << '\n';

  std::string s{"hello, world!"};

  size_t size = std::hash<std::string>{}(s);

  Test<std::string> test("hello, world!");

  std::cout << test.hash() % 120 << '\n';

  std::optional<int> op;

  std::unordered_map<size_t, std::string> s2;

  std::pair<size_t, int>* teset{new std::pair<size_t, int>(2, 1)};
  std::pair<size_t, int>* teset2{new std::pair<size_t, int>(*teset)};

  teset2->first = 7;
  teset2->second = 5;

  std::cout << teset->first << ' ' << teset->second << ' ' << teset2->first
            << ' ' << teset2->second << '\n';

  delete teset;
  delete teset2;

  std::cout << size % 120 << '\n';
  std::cout << sizeof(std::unordered_map<int, int>) << '\n';

  std::cout << sizeof(std::pair<size_t, int>) << '\n';
  std::cout << sizeof(std::unordered_multimap<std::string, size_t>::iterator)
            << '\n';
  std::cout << sizeof(std::set<size_t>::iterator) << '\n';
  return 0;
}
