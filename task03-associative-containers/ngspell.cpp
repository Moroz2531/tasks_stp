#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <set>
#include <unordered_map>
#include <vector>

using Dictionary = std::set<std::string>;
using ReserveIndex =
    std::unordered_map<std::string, std::set<const std::string*>>;
using Counter = std::unordered_map<const std::string*, unsigned int>;

int main(int argc, char* argv[]) {
  if (argc != 2) {
    std::cerr << "Usage: ./<freq_map> <file.txt>\n";
    return -1;
  }

  std::ifstream fin(argv[1]);

  if (!fin.is_open()) {
    std::cerr << "Error: the file is not open.\n";
    return -1;
  }

  Dictionary dict;
  ReserveIndex indx;
  std::string key;

  while (std::getline(fin, key)) {
    if (key.length() < 3 || dict.find(key) != dict.end())
      continue;
    dict.insert(key);

    const auto it = dict.find(key);

    for (size_t i = 0; i < key.size() - 2; i++)
      indx[key.substr(i, 3)].insert(&*it);
  }
  if (dict.empty()) {
    std::cout << "Error: dictionary is empty!\n";
    return -1;
  }

  Counter counter;
  std::cout << "Input: (exit: \":q\")\n";

  while (1) {
    std::getline(std::cin, key);
    if (key == ":q")
      break;
    for (int i = 0; i < static_cast<int>(key.size()) - 2; i++) {
      const auto it = indx.find(key.substr(i, 3));
      if (it != indx.end()) {
        for (const auto i : it->second)
          counter[i]++;
      }
    }

    std::vector<Counter::const_iterator> itr;
    itr.reserve(counter.size());

    for (auto it = counter.cbegin(); it != counter.cend(); it++)
      itr.push_back(it);
    std::sort(itr.begin(), itr.end(), [](const auto& a, const auto& b) {
      if (a->second != b->second)
        return a->second > b->second;
      return *a->first < *b->first;
    });

    for (const auto& it : itr) {
      std::cout << std::setw(itr[0]->second) << it->second << ' ' << *it->first
                << '\n';
    }
    std::cout << '\n';
    counter.clear();
  }
  return 0;
}
