#pragma once

#include <concepts>
#include <type_traits>
#include <utility>

#include "deleter.hpp"

template <typename T, typename Deleter = DefaultDeleter<T>>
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
    get_deleter()(ptr_);
    ptr_ = p;
  }

 private:
  Deleter& get_deleter() { return *this; }
};

template <typename T, typename Deleter>
class UniquePtr<T[], Deleter> : private Deleter {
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

  T& operator[](size_t index) { return ptr_[index]; }
  const T& operator[](size_t index) const { return ptr_[index]; }

  T* get() { return ptr_; }
  const T* get() const { return ptr_; }

  void reset(T* p = nullptr) {
    get_deleter()(ptr_);
    ptr_ = p;
  }

 private:
  Deleter& get_deleter() { return *this; }
};

template <typename T, typename... Args>
std::enable_if_t<!std::is_array_v<T>, UniquePtr<T>> make_unique(
    Args&&... args) {
  return UniquePtr<T>(new T(std::forward<Args>(args)...));
}

template <typename T>
std::enable_if_t<std::is_unbounded_array_v<T>, UniquePtr<T>> make_unique(
    std::size_t size) {
  using ElementType = std::remove_extent_t<T>;
  return UniquePtr<T>(new ElementType[size]());
}

/*template <typename T, typename... Args>
std::enable_if_t<std::is_bounded_array_v<T>, UniquePtr<T>> make_unique(
    Args&&...) = delete;*/
