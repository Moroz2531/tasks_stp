#pragma once

#include <cstddef>
#include <new>
#include <utility>

#include "deleter.hpp"

namespace containers {

template <typename T>
struct ControlBlock {
  std::size_t useCount;
  T obj;

  template <typename... Args>
  ControlBlock(Args&&... args)
      : useCount(1), obj{std::forward<Args>(args)...} {}
};

template <typename T, typename Deleter = DefaultDeleter<T>>
class SharedPtr : private Deleter {
  ControlBlock<T>* cptr_{nullptr};
  T* ptr_{nullptr};
  std::size_t* useCount_{nullptr};

  template <typename U, typename... Args>
  friend SharedPtr<U> make_shared(Args&&... args);

  template <typename... Args>
  SharedPtr(ControlBlock<T>* ptr)
      : cptr_{ptr}, ptr_{&cptr_->obj}, useCount_{&cptr_->useCount} {}

 public:
  SharedPtr() = default;
  SharedPtr(T* p) : ptr_{p}, useCount_{new std::size_t(1)} {}
  SharedPtr(std::nullptr_t) : SharedPtr() {}
  SharedPtr(const SharedPtr& rhs)
      : cptr_{rhs.cptr_}, ptr_{rhs.ptr_}, useCount_{rhs.useCount_} {
    if (useCount_)
      (*useCount_)++;
  }
  SharedPtr(SharedPtr&& rhs) noexcept
      : cptr_{std::exchange(rhs.cptr_, nullptr)},
        ptr_{std::exchange(rhs.ptr_, nullptr)},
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

  bool operator==(const SharedPtr& rhs) const { return ptr_ == rhs.ptr_; }
  bool operator!=(const SharedPtr& rhs) const { return ptr_ != rhs.ptr_; }

  std::size_t use_count() const noexcept { return useCount_ ? *useCount_ : 0; };

  void reset(T* p = nullptr) {
    if (p) {
      SharedPtr ptr{p};
      swap(ptr);
    } else if (useCount_) {
      if (--(*useCount_) == 0) {
        if (cptr_) {
          delete cptr_;
        } else {
          get_deleter()(ptr_);
          delete useCount_;
        }
      }
      cptr_ = nullptr;
      useCount_ = nullptr;
      ptr_ = nullptr;
    }
  }

 private:
  Deleter& get_deleter() { return *this; }

  void swap(SharedPtr& rhs) noexcept {
    std::swap(cptr_, rhs.cptr_);
    std::swap(ptr_, rhs.ptr_);
    std::swap(useCount_, rhs.useCount_);
  }
};

template <typename T, typename... Args>
SharedPtr<T> make_shared(Args&&... args) {
  return SharedPtr<T>(new ControlBlock<T>(std::forward<Args>(args)...));
}

}  // namespace containers
