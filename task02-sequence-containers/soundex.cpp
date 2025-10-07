#include <algorithm>
#include <ctype.h>
#include <iomanip>
#include <iostream>
#include <vector>

void
replStr (std::string &change, std::string &replace, char value)
{
  std::replace_if (
      change.begin (), change.end (),
      [&replace] (char x)
        {
          return std::find (replace.cbegin (), replace.cend (), x)
                 != replace.end ();
        },
      value);
}

template <typename Predicate>
void
remStr (std::string &ch, int offs, Predicate pred)
{
  auto it = std::remove_if (ch.begin () + offs, ch.end (), pred);
  ch.erase (it, ch.end ());
}

int
main (int argc, char *argv[])
{
  if (argc != 2)
    {
      std::cerr << "Usage: ./soundex <name>\n";
      return -1;
    }

  std::string str{ argv[1] };
  auto itRange = std::find_if (
      str.cbegin (), str.cend (),
      [] (char x) { return (x < 'A' || x > 'Z') && (x < 'a' || x > 'z'); });

  if (itRange != str.cend ())
    {
      std::cout << "0000\n";
      return 0;
    }

  char firstElement = str[0];

  remStr (str, 1, [] (char x) { return (x == 'h' || x == 'w'); });

  std::string r1 ("bfpv"), r2 ("cgjkqsxz"), r3 ("dt");
  std::string r4 ("l"), r5 ("mn"), r6 ("r"), r7 ("aeiouy");

  replStr (str, r1, '1');
  replStr (str, r2, '2');
  replStr (str, r3, '3');
  replStr (str, r4, '4');
  replStr (str, r5, '5');
  replStr (str, r6, '6');

  str.erase (std::unique (str.begin (), str.end ()), str.end ());
  remStr (str, 1, [&r7] (char x) { return r7.find (x) != std::string::npos; });

  str[0] = toupper (firstElement);
  if (str.size () > 4)
    str.resize (4);

  std::cout << str << std::setw (5 - str.size ()) << std::setfill ('0');
  std::cout << '\n';

  return 0;
}