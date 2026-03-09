#include "time.hpp"

namespace myTime {
namespace literals {

TimeSpan<unsigned long long> operator"" _d(unsigned long long d) {
  return static_cast<TimeSpan<unsigned long long>>(DAY_IN_SEC * d);
}

TimeSpan<unsigned long long> operator"" _h(unsigned long long h) {
  return static_cast<TimeSpan<unsigned long long>>(HOUR_IN_SEC * h);
}

TimeSpan<unsigned long long> operator"" _m(unsigned long long m) {
  return static_cast<TimeSpan<unsigned long long>>(MIN_IN_SEC * m);
}

TimeSpan<unsigned long long> operator"" _s(unsigned long long s) {
  return static_cast<TimeSpan<unsigned long long>>(s);
}

}  // namespace literals

}  // namespace myTime
