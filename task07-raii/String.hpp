#pragma once

#include <cstddef>

class String {
  enum { INIT_CAPACITY = 15 };

  std::size_t length_, capacity_;
  char* str_;

 public:
  String();
  String(const char* str);
  String(const String& other);
  String(String&& other) noexcept;
  ~String();

  String& operator=(const String& other);
  String& operator=(String&& other) noexcept;

  inline const char* c_str() const noexcept { return str_; }
  inline std::size_t size() const noexcept { return length_; }
  inline std::size_t capacity() const noexcept { return capacity_; }

  char& at(std::size_t n);

 private:
  void swap(String& other);
};