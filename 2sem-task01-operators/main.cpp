#include <compare>
#include <concepts>
#include <format>
#include <iostream>

namespace myTime {

template <typename T>
concept LargeIntegral = std::integral<T> && (sizeof(T) >= 2);

template <LargeIntegral T>
class TimeSpan {
  T seconds_;

 public:
  TimeSpan(T s) : seconds_{s} {}
  TimeSpan(const TimeSpan<T>& other) : seconds_{other.seconds_} {}
  ~TimeSpan() = default;

  TimeSpan<T>& operator=(const TimeSpan<T>& rhs) {
    if (this != &rhs)
      seconds_ = rhs.seconds_;
    return *this;
  }

  TimeSpan<T>& operator+=(const TimeSpan<T>& rhs) {
    if (this != &rhs)
      seconds_ += rhs.seconds_;
    return *this;
  }

  TimeSpan<T>& operator-=(const TimeSpan<T>& rhs) {
    if (this != &rhs)
      seconds_ -= rhs.seconds_;
    return *this;
  }

  TimeSpan<T> operator+(const TimeSpan<T>& rhs) const {
    return seconds_ + rhs.seconds_;
  }

  TimeSpan<T> operator-(const TimeSpan<T>& rhs) const {
    return seconds_ - rhs.seconds_;
  }

  auto operator<=>(const TimeSpan<T>& rhs) const {
    return seconds_ <=> rhs.seconds_;
  }

  operator T() const { return seconds_; };
};

enum timeOpt {
  MIN_IN_SEC = 60,
  HOUR_IN_SEC = 3600,
  DAY_IN_SEC = 86400,
};

template <LargeIntegral T>
class Time {
  T seconds_;

 public:
  explicit Time(T s) : seconds_{s} {}
  Time(T d, T h, T m, T s)
      : seconds_{DAY_IN_SEC * d + HOUR_IN_SEC * h + MIN_IN_SEC * m + s} {};
  Time(const Time<T>& other) : seconds_{other.seconds_} {}
  ~Time() = default;

  Time<T>& operator=(const Time<T>& rhs) {
    if (this != &rhs)
      seconds_ = rhs.seconds_;
    return *this;
  }

  Time<T>& operator+=(const TimeSpan<T>& rhs) {
    if (this != &rhs)
      seconds_ += rhs.seconds_;
    return *this;
  }

  Time<T>& operator-=(const TimeSpan<T>& rhs) {
    if (this != &rhs)
      seconds_ -= rhs.seconds_;
    return *this;
  }

  TimeSpan<T> operator+(const Time<T>& rhs) const {
    return seconds_ + rhs.seconds_;
  }

  TimeSpan<T> operator-(const Time<T>& rhs) const {
    return seconds_ - rhs.seconds_;
  }

  auto operator<=>(const Time<T>& rhs) const {
    return seconds_ <=> rhs.seconds_;
  }

  operator T() const { return seconds_; };
};

template <LargeIntegral T>
std::ostream& operator<<(std::ostream& os, const Time<T>& t) {
  T d = t / DAY_IN_SEC;
  T h = (t - d * DAY_IN_SEC) / HOUR_IN_SEC;
  T m = ((t - d * DAY_IN_SEC) / HOUR_IN_SEC) / MIN_IN_SEC;
  T s = ((t - d * DAY_IN_SEC) / HOUR_IN_SEC) % MIN_IN_SEC;

  os << std::format("{:02d}d {:02d}h {:02d}m {:02d}s", d, h, m, s) << '\n';
  return os;
}

namespace literals {

TimeSpan<unsigned long long> operator"" _d(unsigned long long d) {
  return DAY_IN_SEC * d;
}

TimeSpan<unsigned long long> operator"" _h(unsigned long long h) {
  return HOUR_IN_SEC * h;
}

TimeSpan<unsigned long long> operator"" _m(unsigned long long m) {
  return MIN_IN_SEC * m;
}

TimeSpan<unsigned long long> operator"" _s(unsigned long long s) {
  return s;
}

}  // namespace literals

}  // namespace myTime

int main() {}