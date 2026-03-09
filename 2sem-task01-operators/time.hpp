#pragma once

#include <compare>
#include <concepts>
#include <iostream>

namespace myTime {

template <std::integral T>
class TimeSpan {
  T seconds_;

 public:
  explicit TimeSpan(T s);
  TimeSpan(const TimeSpan<T>& other);
  ~TimeSpan() = default;

  TimeSpan<T>& operator=(const TimeSpan<T>& rhs);

  TimeSpan<T> operator+(const TimeSpan<T>& rhs) const;
  TimeSpan<T> operator-(const TimeSpan<T>& rhs) const;
  TimeSpan<T>& operator+=(const TimeSpan<T>& rhs);
  TimeSpan<T>& operator-=(const TimeSpan<T>& rhs);

  auto operator<=>(const TimeSpan<T>& rhs) const;
};

template <std::integral T>
class Time {
  T seconds_;

 public:
  explicit Time(T s);
  Time(T d, T h, T m, T s);
  Time(const Time<T>& other);
  ~Time() = default;

  Time<T>& operator=(const Time<T>& rhs);

  TimeSpan<T> operator+(const Time<T>& rhs) const;
  TimeSpan<T> operator-(const Time<T>& rhs) const;
  Time<T>& operator+=(const TimeSpan<T>& rhs);
  Time<T>& operator-=(const TimeSpan<T>& rhs);

  auto operator<=>(const Time<T>& rhs) const;
};

template <std::integral T>
std::ostream& operator<<(std::ostream& os, const Time<T>& t);

namespace literals {
TimeSpan<unsigned long long> operator"" _d(unsigned long long d);
TimeSpan<unsigned long long> operator"" _h(unsigned long long h);
TimeSpan<unsigned long long> operator"" _m(unsigned long long m);
TimeSpan<unsigned long long> operator"" _s(unsigned long long s);
}  // namespace literals

}  // namespace myTime
