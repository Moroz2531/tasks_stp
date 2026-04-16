#pragma once

#include <functional>
#include <future>

#include "ringbuf.hpp"

class ThreadPool {
  std::vector<std::thread> threads_;
  ringbuf::Queue<std::function<void()>> qtasks_;
  std::atomic_bool flagStop_{false};

 public:
  explicit ThreadPool(size_t num_threads, size_t size_queue = 100);
  ThreadPool(const ThreadPool& other) = delete;
  ThreadPool(ThreadPool& other) noexcept = delete;
  ~ThreadPool();

  ThreadPool& operator=(const ThreadPool& rhs) = delete;
  ThreadPool& operator=(ThreadPool&& rhs) noexcept = delete;

 public:
  template <typename F, typename... Args>
  auto enqueue(F f, Args&&... args) {
    using return_type = typename std::invoke_result_t<F, Args...>;

    auto task = std::make_shared<std::packaged_task<return_type()>>(
        std::bind(std::forward<F>(f), std::forward<Args>(args)...));
    qtasks_.push([task]() { (*task)(); });
    return task->get_future();
  }

 private:
  void runLoop();
};
