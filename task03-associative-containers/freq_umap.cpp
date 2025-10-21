#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <unordered_map>
#include <vector>

struct Words {
  std::string key;
  unsigned int value;
};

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

  std::unordered_map<std::string, unsigned int> dict;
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

  std::vector<Words> orderDict;
  orderDict.reserve(dict.size());

  const auto start2 = std::chrono::steady_clock::now();

  std::transform(
      dict.cbegin(), dict.cend(), std::back_inserter(orderDict),
      [](const auto& pair) { return Words{pair.first, pair.second}; });

  std::sort(orderDict.begin(), orderDict.end(),
            [](const auto& a, const auto& b) {
              if (a.value != b.value)
                return a.value > b.value;
              return a.key < b.key;
            });

  const auto finish2 = std::chrono::steady_clock::now();
  const auto durationSort =
      std::chrono::duration_cast<std::chrono::microseconds>((finish2 - start2));

  int maxDigit;

  if (orderDict.size())
    maxDigit = std::to_string(orderDict[0].value).length();

  int i{0};

  for (const auto& it : orderDict) {
    std::cout << std::setw(maxDigit) << it.value << ' ' << it.key << '\n';
    if (++i >= 10)
      break;
  }
  std::cout << "build: " << durationMap.count() << '\n';
  std::cout << "sort: " << durationSort.count() << '\n';
  return 0;
}
