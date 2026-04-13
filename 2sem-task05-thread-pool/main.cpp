#include <gtest/gtest.h>
#include <cmath>

#include "threadpool.hpp"

TEST(ThreadPool, Base) {
  std::vector<std::pair<size_t, std::future<size_t>>> v;
  std::vector<std::pair<int, std::future<int>>> v1;

  {
    auto f = [](size_t a, size_t b) -> size_t { return a + b; };
    auto f1 = [](int a, int b) -> int { return b - a; };

    ThreadPool tp(100);
    v.reserve(50000);
    v1.reserve(50000);
    for (size_t i = 0; i < 50000; ++i) {
      v.push_back(std::pair(f(i, i + 1), tp.enqueue(f, i, i + 1)));
      v1.push_back(
          std::pair(f1(i * 10, i),
                    tp.enqueue([](int a, int b) { return b - a; }, i * 10, i)));
    }
  }
  for (auto& [num, fut] : v)
    EXPECT_EQ(num, fut.get());
  for (auto& [num, fut] : v1)
    EXPECT_EQ(num, fut.get());
  EXPECT_EQ(v.size() + v1.size(), 100000);
}

TEST(ThreadPool, Pi) {
  constexpr size_t count_comp = 1000000;
  constexpr size_t num_threads = 6;

  EXPECT_EQ(count_comp, 1000000);

  std::vector<std::future<double>> futures;

  auto getNum = [](long index) -> double {
    return (1 - (2 * (index & 1))) * 4.0l / (2.0l * index + 1);
  };
  double result_1thread = 0;
  double result = 0;

  futures.reserve(count_comp);
  {
    ThreadPool tp(num_threads);
    for (size_t i = 0; i < count_comp; ++i) {
      futures.push_back(tp.enqueue(getNum, i));
      result_1thread += getNum(i);
    }
  }
  for (auto& f : futures)
    result += f.get();
  EXPECT_EQ(result, result_1thread);
}

int main(int argc, char* argv[]) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
