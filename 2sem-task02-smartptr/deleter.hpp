#pragma once

template <typename T>
struct DefaultDeleter {
  void operator()(T* ptr) { delete ptr; }
};
