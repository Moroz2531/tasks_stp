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
  std::mutex mpub_, msub_;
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
    std::unique_lock<std::mutex> mlock(mpub_);

    pub_.wait(mlock, [&] { return size_ != capacity_ || stopFlag_; });
    if (stopFlag_)
      return -1;
    buf_[head_] = value;
    ++size_;
    head_ = (head_ + 1) % capacity_;
    sub_.notify_one();
    return 0;
  }

  int pop(T& value) noexcept {
    std::unique_lock<std::mutex> mlock(msub_);

    sub_.wait(mlock, [&] { return size_ > 0 || stopFlag_; });
    if (stopFlag_)
      return -1;
    value = std::move(buf_[tail_]);
    --size_;
    tail_ = (tail_ + 1) % capacity_;
    pub_.notify_one();
    return 0;
  }

  void stop() const noexcept {
    stopFlag_ = true;
    pub_.notify_all();
    sub_.notify_all();
  }

  size_t size() const noexcept { return size_; }
};

}  // namespace ringbuf
