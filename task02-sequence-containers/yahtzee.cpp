#include <algorithm>
#include <array>
#include <iomanip>
#include <iostream>
#include <vector>

using yahtzeRes = std::array<short, 13>;

yahtzeRes
getResult (std::vector<short> &vect)
{
  yahtzeRes res{ 0 };
  std::array<u_int8_t, 6> counter{ 0 };
  short prev{ -1 }, l{ 1 }, max_l{ 1 };
  bool flagsFullHouse[2]{ false };

  for (const auto &i : vect)
    {
      counter[i - 1]++;
      res[i - 1] += i;
      res[12] += i;
      if (l > max_l)
        max_l = l;
      if (prev == i - 1)
        l++;
      else
        l = 1;
      prev = i;
    }
  if (l > max_l)
    max_l = l;
  for (const auto &i : counter)
    {
      if (i == 2)
        flagsFullHouse[0] = true;
      if (i >= 3)
        {
          res[6] = res[12];
          flagsFullHouse[1] = true;
        }
      res[8] = 25 * (flagsFullHouse[0] & flagsFullHouse[1]);
      if (i >= 4)
        res[7] = res[12];
      if (max_l == 4)
        res[9] = 30;
      if (max_l == 5)
        res[10] = 40;
      if (i == 5)
        res[11] = 50;
    }
  return res;
}

void
printResult (yahtzeRes &res)
{
  std::cout << std::setfill (' ');
  std::cout << "Ones:" << std::setw (14) << res[0];
  std::cout << "\nTwos:" << std::setw (14) << res[1];
  std::cout << "\nThrees:" << std::setw (12) << res[2];
  std::cout << "\nFours:" << std::setw (13) << res[3];
  std::cout << "\nFives:" << std::setw (13) << res[4];
  std::cout << "\nSixes:" << std::setw (13) << res[5];
  std::cout << "\nThree Of A Kind:" << std::setw (3) << res[6];
  std::cout << "\nFour Of A Kind:" << std::setw (4) << res[7];
  std::cout << "\nFull House:" << std::setw (8) << res[8];
  std::cout << "\nSmall Straight:" << std::setw (4) << res[9];
  std::cout << "\nLarge Straight:" << std::setw (4) << res[10];
  std::cout << "\nYahtze:" << std::setw (12) << res[11];
  std::cout << "\nChance:" << std::setw (12) << res[12] << '\n';
}

int
main ()
{
  std::vector<short> value;
  short temp;

  value.reserve (5);
  for (int i = 0; i < 5; i++)
    {
      std::cin >> temp;
      if (temp <= 0 || temp >= 7)
        {
          std::cerr << "Error: invalid dice value.\n";
          return -1;
        }
      value.push_back (temp);
    }
  std::ranges::sort (value);
  yahtzeRes res = getResult (value);

  printResult (res);
  return 0;
}