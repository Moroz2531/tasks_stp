#pragma once

template <typename T>
class UniquePtr {
  T* ptr_;

 public:
  UniquePtr() : ptr_{nullptr} {}
  UniquePtr(T* p) : ptr_{p} {}
  UniquePtr(std::nullptr_t) : ptr_{nullptr} {}
  UniquePtr(const UniquePtr& rhs) = delete;
  UniquePtr(UniquePtr&& rhs) noexcept = default;
  ~UniquePtr() { reset(); }

  UniquePtr& operator=(const UniquePtr& rhs) = delete;
  UniquePtr& operator=(UniquePtr&& rhs) noexcept = default;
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
