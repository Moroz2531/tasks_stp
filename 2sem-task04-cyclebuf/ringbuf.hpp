#pragma once

#include <atomic>
#include <condition_variable>
#include <cstddef>
#include <memory>

namespace ringbuf {

template <typename T>
class Queue {
  const size_t capacity_;
  std::atomic_size_t size_;
  std::unique_ptr<T[]> buf_;
  size_t head_, tail_;
  mutable std::mutex mut_;
  mutable std::condition_variable pub_, sub_;
  mutable std::atomic_bool stopFlag_;

 public:
  explicit Queue(size_t capacity)
      : capacity_{capacity},
        size_{0},
        buf_{std::make_unique<T[]>(capacity)},
        head_{0},
        tail_{0},
        stopFlag_{false} {}

  int push(const T& value) {
    std::unique_lock<std::mutex> mlock(mut_);

    pub_.wait(mlock, [&] { return size_ != capacity_ || stopFlag_.load(); });
    if (stopFlag_.load())
      return -1;
    buf_[head_] = value;
    size_.fetch_add(1);
    head_ = (head_ + 1) % capacity_;
    sub_.notify_one();
    return 0;
  }

  int pop(T& value) {
    std::unique_lock<std::mutex> mlock(mut_);

    sub_.wait(mlock, [&] { return size_ > 0 || stopFlag_.load(); });
    if (stopFlag_.load())
      return -1;
    value = std::move(buf_[tail_]);
    size_.fetch_sub(1);
    tail_ = (tail_ + 1) % capacity_;
    pub_.notify_one();
    return 0;
  }

  void stop() const noexcept {
    std::lock_guard<std::mutex> mlock(mut_);

    stopFlag_.store(true);
    pub_.notify_all();
    sub_.notify_all();
  }

  size_t size() const noexcept { return size_.load(); }
};

}  // namespace ringbuf
