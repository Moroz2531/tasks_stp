#include "threadpool.hpp"

ThreadPool::ThreadPool(size_t num_threads, size_t size_queue)
    : qtasks_{size_queue} {
  threads_.reserve(num_threads);
  for (size_t i = 0; i < num_threads; ++i)
    threads_.emplace_back(&ThreadPool::runLoop, this);
}

ThreadPool::~ThreadPool() {
  flagStop_.store(true);
  while (qtasks_.size())
    std::this_thread::yield();
  qtasks_.stop();
  for (auto& t : threads_) {
    t.join();
  }
}

void ThreadPool::runLoop() {
  std::function<void()> func;
  while (!flagStop_.load() || qtasks_.size()) {
    if (!qtasks_.pop(func))
      func();
  }
}
