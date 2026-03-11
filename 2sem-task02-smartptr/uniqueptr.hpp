#pragma once

#include <utility>

template <typename T>
class UniquePtr {
  T* ptr_{nullptr};

 public:
  UniquePtr() = default;
  UniquePtr(T* p) : ptr_{p} {}
  UniquePtr(std::nullptr_t) : UniquePtr() {}
  UniquePtr(const UniquePtr& rhs) = delete;
  UniquePtr(UniquePtr&& rhs) noexcept
      : ptr_{std::exchange(rhs.ptr_, nullptr)} {}
  ~UniquePtr() { reset(); }

  UniquePtr& operator=(const UniquePtr& rhs) = delete;
  UniquePtr& operator=(UniquePtr&& rhs) noexcept {
    if (this != &rhs) {
      UniquePtr ptr{std::move(rhs)};
      std::swap(ptr_, ptr.ptr_);
    }
    return *this;
  }
  UniquePtr& operator=(std::nullptr_t) noexcept {
    reset();
    return *this;
  }

  T& operator*() const noexcept { return *ptr_; }
  T* operator->() const noexcept { return ptr_; }
  T* get() const noexcept { return ptr_; }

  void reset(T* p = nullptr) {
    if (ptr_ != nullptr)
      delete ptr_;
    ptr_ = p;
  }
};
