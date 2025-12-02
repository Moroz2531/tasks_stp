#include <cstring>
#include <stdexcept>
#include <utility>

#include "String.hpp"

String::String()
    : length_{0}, capacity_{INIT_CAPACITY}, str_{new char[capacity_]()} {}

String::String(const char* str)
    : length_{strlen(str)}, capacity_{length_ + 1}, str_{new char[capacity_]} {
  std::copy(str, str + length_ + 1, str_);
}

String::String(const String& other)
    : length_(other.length_),
      capacity_{other.capacity_},
      str_{new char[capacity_]} {
  std::copy(other.str_, other.str_ + length_ + 1, str_);
}

String::String(String&& other) noexcept
    : length_(std::exchange(other.length_, 0)),
      capacity_(std::exchange(other.capacity_, 0)),
      str_(std::exchange(other.str_, nullptr)) {}

String& String::operator=(const String& other) {
  if (this != &other) {
    String temp{other};
    swap(temp);
  }
  return *this;
}

String& String::operator=(String&& other) noexcept {
  if (this != &other) {
    String temp{std::move(other)};
    swap(temp);
  }
  return *this;
}

String::~String() {
  delete[] str_;
}

char& String::at(std::size_t n) {
  if (n >= length_)
    throw std::out_of_range("Bad address");
  return str_[n];
}

void String::swap(String& other) {
  std::swap(str_, other.str_);
  std::swap(length_, other.length_);
  std::swap(capacity_, other.capacity_);
}
