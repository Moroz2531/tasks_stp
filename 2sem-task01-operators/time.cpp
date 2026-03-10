#include "time.hpp"

namespace myTime {
namespace literals {

TimeSpan<ull> operator"" _d(ull d) {
  return static_cast<TimeSpan<ull>>(DAY_IN_SEC * d);
}

TimeSpan<ull> operator"" _h(ull h) {
  return static_cast<TimeSpan<ull>>(HOUR_IN_SEC * h);
}

TimeSpan<ull> operator"" _m(ull m) {
  return static_cast<TimeSpan<ull>>(MIN_IN_SEC * m);
}

TimeSpan<ull> operator"" _s(ull s) {
  return static_cast<TimeSpan<ull>>(s);
}

}  // namespace literals

}  // namespace myTime
