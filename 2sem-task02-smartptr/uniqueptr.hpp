#pragma once

#include <utility>

template <typename T>
struct DefaultDeleter {
 public:
  void operator()(T* ptr) { delete ptr; }
};

template <typename T, Deleter = DefaultDeleter<T>>
class UniquePtr : private Deleter {
  T* ptr_;

 public:
  UniquePtr(T* p = nullptr) : ptr_{p} {}
  UniquePtr(std::nullptr_t) : UniquePtr() {}
  UniquePtr(const UniquePtr& rhs) = delete;
  UniquePtr(UniquePtr&& rhs) noexcept
      : ptr_{std::exchange(rhs.ptr_, nullptr)} {}
  ~UniquePtr() { get_deleter()(ptr_); }

  UniquePtr& operator=(const UniquePtr& rhs) = delete;
  UniquePtr& operator=(UniquePtr&& rhs) noexcept {
    if (this != &rhs)
      std::swap(ptr_, rhs.ptr_);
    return *this;
  }
  UniquePtr& operator=(std::nullptr_t) noexcept {
    reset();
    return *this;
  }

  T& operator*() { return *ptr_; }
  const T& operator*() const { return *ptr_; }

  T* operator->() { return ptr_; }
  const T* operator->() const { return ptr_; }

  T* get() { return ptr_; }
  const T* get() const { return ptr_; }

  void reset(T* p = nullptr) {
    delete ptr_;
    ptr_ = p;
  }

 private:
  Deleter& get_deleter() { return *this; }
};
