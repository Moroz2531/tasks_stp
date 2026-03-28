#pragma once

#include <cstddef>
#include <utility>

#include "deleter.hpp"

template <typename T, typename Deleter = DefaultDeleter<T>>
class SharedPtr : private Deleter {
  T* ptr_{nullptr};
  std::size_t* useCount_{nullptr};

 public:
  SharedPtr() = default;
  SharedPtr(T* p) : ptr_{p}, useCount_{new std::size_t(1)} {}
  SharedPtr(std::nullptr_t) : SharedPtr() {}
  SharedPtr(const SharedPtr& rhs) : ptr_{rhs.ptr_}, useCount_{rhs.useCount_} {
    if (useCount_)
      (*useCount_)++;
  }
  SharedPtr(SharedPtr&& rhs) noexcept
      : ptr_{std::exchange(rhs.ptr_, nullptr)},
        useCount_{std::exchange(rhs.useCount_, nullptr)} {}
  ~SharedPtr() { reset(); }

  SharedPtr& operator=(const SharedPtr& rhs) {
    if (this != &rhs) {
      SharedPtr ptr{rhs};
      swap(ptr);
    }
    return *this;
  }

  SharedPtr& operator=(SharedPtr&& rhs) noexcept {
    if (this != &rhs)
      swap(rhs);
    return *this;
  }

  SharedPtr& operator=(std::nullptr_t) noexcept {
    reset();
    return *this;
  }

  T& operator*() { return *ptr_; }
  const T& operator*() const { return *ptr_; }

  T* operator->() { return ptr_; }
  const T* operator->() const { return ptr_; }

  T* get() { return ptr_; }
  const T* get() const { return ptr_; }

  bool operator==(const SharedPtr<T>& rhs) const { return ptr_ == rhs.ptr_; }
  bool operator!=(const SharedPtr<T>& rhs) const { return ptr_ != rhs.ptr_; }

  std::size_t use_count() const noexcept { return useCount_ ? *useCount_ : 0; };

  void reset(T* p = nullptr) {
    if (p) {
      SharedPtr ptr{p};
      swap(ptr);
    } else if (useCount_) {
      if (--(*useCount_) == 0) {
        get_deleter()(ptr_);
        delete useCount_;
        useCount_ = nullptr;
        ptr_ = nullptr;
      }
    }
  }

 private:
  Deleter& get_deleter() { return *this; }

  void swap(SharedPtr& rhs) noexcept {
    std::swap(ptr_, rhs.ptr_);
    std::swap(useCount_, rhs.useCount_);
  }
};
