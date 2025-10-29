#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <unordered_map>
#include <vector>

using Dictionary = std::unordered_map<std::string, unsigned int>;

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
  std::string key;
  // dict.reserve(318474);

  std::chrono::microseconds durationMap(0);

  while (std::getline(fin, key)) {
    const auto start1 = std::chrono::steady_clock::now();

    dict[key]++;

    const auto finish1 = std::chrono::steady_clock::now();
    durationMap += std::chrono::duration_cast<std::chrono::microseconds>(
        (finish1 - start1));
  }
  std::vector<Dictionary::const_iterator> iterations;
  iterations.reserve(dict.size());

  const auto start2 = std::chrono::steady_clock::now();

  for (auto it = dict.cbegin(); it != dict.cend(); it++)
    iterations.push_back(it);

  std::partial_sort(
      iterations.begin(),
      iterations.begin() + std::min(10, static_cast<int>(iterations.size())),
      iterations.end(), [](const auto& a, const auto& b) {
        if (a->second != b->second)
          return a->second > b->second;
        return a->first < b->first;
      });

  const auto finish2 = std::chrono::steady_clock::now();
  const auto durationSort =
      std::chrono::duration_cast<std::chrono::microseconds>((finish2 - start2));

  int maxDigit;

  if (!iterations.empty())
    maxDigit = std::to_string(iterations[0]->second).length();

  int i{0};

  for (const auto& it : iterations) {
    std::cout << std::setw(maxDigit) << it->second << ' ' << it->first << '\n';
    if (++i >= 10)
      break;
  }
  std::cout << "build: " << durationMap.count() << '\n';
  std::cout << "sort: " << durationSort.count() << '\n';
  return 0;
}
