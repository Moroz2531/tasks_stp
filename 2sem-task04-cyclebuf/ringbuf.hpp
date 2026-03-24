#pragma once

#include <atomic>
#include <condition_variable>
#include <cstddef>
#include <thread>
#include <utility>

namespace ringbuf {

template <typename T>
class Queue {
  size_t capacity_;
  std::atomic_size_t size_;
  T* buf_;
  size_t indexHead, indexTail;
  std::atomic_bool locked{false};

 public:
  Queue(size_t capacity)
      : capacity_{capacity},
        size_{0},
        buf_{new T[capacity]},
        head_{buf_},
        tail_{buf_} {}

  Queue(const Queue& other)
      : capacity_{other.capacity_},
        size_{other.size_},
        buf_{new T[other.capacity_]},
        head_{buf_},
        tail_{buf_} {}

  Queue(Queue&& other) noexcept
      : capacity_{std::exchange(other.capacity_, 0)},
        size_{std::exchange(other.size_, 0)},
        buf_{std::exchange(other.buf_, nullptr)},
        head_{std::exchange(other.head_, nullptr)},
        tail_{std::exchange(other.tail_, nullptr)} {}

  ~Queue() {
    if (buf_)
      delete[] buf_;
  }

  Queue& operator=(const Queue& rhs) {
    if (this != &rhs)
      Queue(rhs).swap(*this);
    return *this;
  }

  Queue& operator=(Queue&& rhs) noexcept {
    if (this != &rhs)
      Queue(std::move(rhs)).swap(*this);
    return *this;
  }

  void push() noexcept {
    while (size_ == capacity_) {
      std::this_thread::yield();
    }

    size_++;
  }

  void pop() noexcept {}

  size_t size() const noexcept { return size_; }

 private:
  void swap(Queue& rhs) {
    std::swap(capacity_, rhs.capacity_);
    std::swap(size_, rhs.size_);
    std::swap(buf_, rhs.buf_);
    std::swap(head_, rhs.head_);
    std::swap(tail_, rhs.tail_);
  }
};

}  // namespace ringbuf