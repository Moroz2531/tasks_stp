#pragma once

template <typename T>
struct DefaultDeleter {
  void operator()(T* ptr) { delete ptr; }
};

template <typename T>
struct DefaultDeleter<T[]> {
  void operator()(T* ptr) { delete[] ptr; }
};
