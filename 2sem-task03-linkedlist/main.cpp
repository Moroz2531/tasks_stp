#include <gtest/gtest.h>
#include <algorithm>
#include <initializer_list>
#include <numeric>
#include <vector>

#include "linkedlist.hpp"

// ============================================================================
// Тесты конструкторов и базовой функциональности
// ============================================================================

TEST(LinkedListTest, DefaultConstructor) {
  LinkedList<int> list;
  EXPECT_TRUE(list.empty());
  EXPECT_EQ(list.size(), 0);
}

TEST(LinkedListTest, PushBack) {
  LinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);

  EXPECT_EQ(list.size(), 3);
  EXPECT_FALSE(list.empty());
  EXPECT_EQ(list.front(), 1);
  EXPECT_EQ(list.back(), 3);
}

TEST(LinkedListTest, PushFront) {
  LinkedList<int> list;
  list.push_front(3);
  list.push_front(2);
  list.push_front(1);

  EXPECT_EQ(list.size(), 3);
  EXPECT_EQ(list.front(), 1);
  EXPECT_EQ(list.back(), 3);
}

TEST(LinkedListTest, FrontAndBackAccess) {
  LinkedList<int> list;
  list.push_back(42);

  EXPECT_EQ(list.front(), 42);
  EXPECT_EQ(list.back(), 42);
}

TEST(LinkedListTest, Clear) {
  LinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.clear();

  EXPECT_TRUE(list.empty());
  EXPECT_EQ(list.size(), 0);

  // Проверка работоспособности после очистки
  list.push_back(10);
  EXPECT_EQ(list.front(), 10);
  EXPECT_EQ(list.back(), 10);
}

// ============================================================================
// Тесты конструкторов инициализации
// ============================================================================

TEST(LinkedListTest, InitializerListConstructor) {
  LinkedList<int> list = {1, 2, 3, 4, 5};
  EXPECT_EQ(list.size(), 5);
  EXPECT_EQ(list.front(), 1);
  EXPECT_EQ(list.back(), 5);
}

// ============================================================================
// Тесты копирования и перемещения
// ============================================================================

TEST(LinkedListTest, CopyConstructor) {
  LinkedList<int> source;
  source.push_back(10);
  source.push_back(20);

  LinkedList<int> dest(source);

  EXPECT_EQ(dest.size(), source.size());
  EXPECT_EQ(dest.front(), 10);
  EXPECT_EQ(dest.back(), 20);

  // Убедимся, что это глубокая копия
  source.push_back(30);
  EXPECT_EQ(dest.size(), 2);
  EXPECT_EQ(source.size(), 3);
}

TEST(LinkedListTest, CopyAssignment) {
  LinkedList<int> source;
  source.push_back(5);

  LinkedList<int> dest;
  dest.push_back(1);
  dest.push_back(2);

  dest = source;

  EXPECT_EQ(dest.size(), 1);
  EXPECT_EQ(dest.front(), 5);
}

TEST(LinkedListTest, MoveConstructor) {
  LinkedList<int> source;
  source.push_back(1);
  source.push_back(2);

  LinkedList<int> dest(std::move(source));

  EXPECT_EQ(dest.size(), 2);
  EXPECT_EQ(dest.front(), 1);
  EXPECT_EQ(dest.back(), 2);

  // Источник должен быть пуст после перемещения
  EXPECT_TRUE(source.empty());
  EXPECT_EQ(source.size(), 0);
}

TEST(LinkedListTest, MoveAssignment) {
  LinkedList<int> source;
  source.push_back(100);

  LinkedList<int> dest;
  dest.push_back(1);

  dest = std::move(source);

  EXPECT_EQ(dest.size(), 1);
  EXPECT_EQ(dest.front(), 100);
  EXPECT_TRUE(source.empty());
}

// ============================================================================
// Тесты итераторов
// ============================================================================

TEST(LinkedListTest, ForwardIteration) {
  LinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);

  std::vector<int> result;
  for (int val : list) {
    result.push_back(val);
  }

  EXPECT_EQ(result.size(), 3);
  EXPECT_EQ(result[0], 1);
  EXPECT_EQ(result[1], 2);
  EXPECT_EQ(result[2], 3);
}

TEST(LinkedListTest, ReverseIteration) {
  LinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);

  std::vector<int> result;
  for (auto it = list.rbegin(); it != list.rend(); ++it) {
    result.push_back(*it);
  }

  EXPECT_EQ(result.size(), 3);
  // Ожидаем обратный порядок
  EXPECT_EQ(result[0], 3);
  EXPECT_EQ(result[1], 2);
  EXPECT_EQ(result[2], 1);
}

TEST(LinkedListTest, ConstIteration) {
  const LinkedList<int> list = {10, 20, 30};

  std::vector<int> result;
  for (auto it = list.cbegin(); it != list.cend(); ++it) {
    result.push_back(*it);
  }

  EXPECT_EQ(result.size(), 3);
  EXPECT_EQ(result[0], 10);
}

// ============================================================================
// Тесты конструктора диапазона (Range Constructor)
// ============================================================================

TEST(LinkedListTest, RangeConstructor) {
  LinkedList vec = {100, 200, 300};

  LinkedList<int> list(vec.begin(), vec.end());
  vec.clear();
  EXPECT_EQ(list.size(), 3);
  EXPECT_EQ(list.front(), 100);
  EXPECT_EQ(list.back(), 300);
}

// ----------------------------------------------------------------------------
// std::find
// ----------------------------------------------------------------------------

TEST(LinkedListSTLTest, FindElementExists) {
  LinkedList<int> list;
  list.push_back(10);
  list.push_back(20);
  list.push_back(30);
  list.push_back(40);

  auto it = std::find(list.begin(), list.end(), 30);

  EXPECT_NE(it, list.end());
  EXPECT_EQ(*it, 30);
}

TEST(LinkedListSTLTest, FindElementNotFound) {
  LinkedList<int> list;
  list.push_back(10);
  list.push_back(20);
  list.push_back(30);

  auto it = std::find(list.begin(), list.end(), 50);

  EXPECT_EQ(it, list.end());
}

TEST(LinkedListSTLTest, FindFirstElement) {
  LinkedList<int> list;
  list.push_back(5);
  list.push_back(10);
  list.push_back(15);

  auto it = std::find(list.begin(), list.end(), 5);

  EXPECT_NE(it, list.end());
  EXPECT_EQ(it, list.begin());
}

TEST(LinkedListSTLTest, FindLastElement) {
  LinkedList<int> list;
  list.push_back(5);
  list.push_back(10);
  list.push_back(15);

  auto it = std::find(list.begin(), list.end(), 15);

  EXPECT_NE(it, list.end());
  EXPECT_EQ(*it, 15);
}

TEST(LinkedListSTLTest, FindWithDuplicates) {
  LinkedList<int> list;
  list.push_back(10);
  list.push_back(20);
  list.push_back(10);
  list.push_back(30);

  auto it = std::find(list.begin(), list.end(), 10);

  EXPECT_NE(it, list.end());
  EXPECT_EQ(*it, 10);
  // std::find возвращает первое вхождение
  EXPECT_EQ(it, list.begin());
}

TEST(LinkedListSTLTest, FindEmptyList) {
  LinkedList<int> list;

  auto it = std::find(list.begin(), list.end(), 42);

  EXPECT_EQ(it, list.end());
}

TEST(LinkedListSTLTest, FindWithString) {
  LinkedList<std::string> list;
  list.push_back("hello");
  list.push_back("world");
  list.push_back("test");

  auto it = std::find(list.begin(), list.end(), std::string("world"));

  EXPECT_NE(it, list.end());
  EXPECT_EQ(*it, "world");
}

// ----------------------------------------------------------------------------
// std::reverse
// ----------------------------------------------------------------------------

TEST(LinkedListSTLTest, ReverseNonEmptyList) {
  LinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);
  list.push_back(4);
  list.push_back(5);

  std::reverse(list.begin(), list.end());

  EXPECT_EQ(list.size(), 5);
  EXPECT_EQ(list.front(), 5);
  EXPECT_EQ(list.back(), 1);

  std::vector<int> result;
  for (int val : list) {
    result.push_back(val);
  }

  EXPECT_EQ(result[0], 5);
  EXPECT_EQ(result[1], 4);
  EXPECT_EQ(result[2], 3);
  EXPECT_EQ(result[3], 2);
  EXPECT_EQ(result[4], 1);
}

TEST(LinkedListSTLTest, ReverseSingleElement) {
  LinkedList<int> list;
  list.push_back(42);

  std::reverse(list.begin(), list.end());

  EXPECT_EQ(list.size(), 1);
  EXPECT_EQ(list.front(), 42);
  EXPECT_EQ(list.back(), 42);
}

TEST(LinkedListSTLTest, ReverseTwoElements) {
  LinkedList<int> list;
  list.push_back(10);
  list.push_back(20);

  std::reverse(list.begin(), list.end());

  EXPECT_EQ(list.front(), 20);
  EXPECT_EQ(list.back(), 10);
}

TEST(LinkedListSTLTest, ReverseEmptyList) {
  LinkedList<int> list;

  std::reverse(list.begin(), list.end());

  EXPECT_TRUE(list.empty());
  EXPECT_EQ(list.size(), 0);
}

TEST(LinkedListSTLTest, ReverseWithStrings) {
  LinkedList<std::string> list;
  list.push_back("A");
  list.push_back("B");
  list.push_back("C");

  std::reverse(list.begin(), list.end());

  EXPECT_EQ(list.front(), "C");
  EXPECT_EQ(list.back(), "A");
}

// ----------------------------------------------------------------------------
// std::sort
// Примечание: std::sort требует RandomAccessIterator.
// Для linked list это обычно не поддерживается.
// Тестируем через копирование в вектор или используем альтернативы.
// ----------------------------------------------------------------------------

TEST(LinkedListSTLTest, SortViaVectorCopy) {
  LinkedList<int> list;
  list.push_back(5);
  list.push_back(2);
  list.push_back(8);
  list.push_back(1);
  list.push_back(9);

  // Копируем в вектор, сортируем, сравниваем
  std::vector<int> vec(list.begin(), list.end());
  std::sort(vec.begin(), vec.end());

  EXPECT_EQ(vec[0], 1);
  EXPECT_EQ(vec[1], 2);
  EXPECT_EQ(vec[2], 5);
  EXPECT_EQ(vec[3], 8);
  EXPECT_EQ(vec[4], 9);
}

TEST(LinkedListSTLTest, SortDescendingViaVectorCopy) {
  LinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);
  list.push_back(4);
  list.push_back(5);

  std::vector<int> vec(list.begin(), list.end());
  std::sort(vec.begin(), vec.end(), std::greater<int>());

  EXPECT_EQ(vec[0], 5);
  EXPECT_EQ(vec[4], 1);
}

TEST(LinkedListSTLTest, IsSortedCheck) {
  LinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);
  list.push_back(4);
  list.push_back(5);

  std::vector<int> vec(list.begin(), list.end());

  EXPECT_TRUE(std::is_sorted(vec.begin(), vec.end()));
}

TEST(LinkedListSTLTest, IsSortedCheckUnsorted) {
  LinkedList<int> list;
  list.push_back(5);
  list.push_back(1);
  list.push_back(3);
  list.push_back(2);
  list.push_back(4);

  std::vector<int> vec(list.begin(), list.end());

  EXPECT_FALSE(std::is_sorted(vec.begin(), vec.end()));
}

TEST(LinkedListSTLTest, SortStringList) {
  LinkedList<std::string> list;
  list.push_back("banana");
  list.push_back("apple");
  list.push_back("cherry");

  std::vector<std::string> vec(list.begin(), list.end());
  std::sort(vec.begin(), vec.end());

  EXPECT_EQ(vec[0], "apple");
  EXPECT_EQ(vec[1], "banana");
  EXPECT_EQ(vec[2], "cherry");
}

// ----------------------------------------------------------------------------
// Комбинированные тесты с несколькими алгоритмами
// ----------------------------------------------------------------------------

TEST(LinkedListSTLTest, FindAfterReverse) {
  LinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);
  list.push_back(4);
  list.push_back(5);

  std::reverse(list.begin(), list.end());

  auto it = std::find(list.begin(), list.end(), 3);

  EXPECT_NE(it, list.end());
  EXPECT_EQ(*it, 3);
}

TEST(LinkedListSTLTest, MultipleOperations) {
  LinkedList<int> list;
  list.push_back(10);
  list.push_back(5);
  list.push_back(8);
  list.push_back(3);
  list.push_back(12);

  // Найти минимальный элемент
  auto min_it = std::min_element(list.begin(), list.end());
  EXPECT_NE(min_it, list.end());
  EXPECT_EQ(*min_it, 3);

  // Найти максимальный элемент
  auto max_it = std::max_element(list.begin(), list.end());
  EXPECT_NE(max_it, list.end());
  EXPECT_EQ(*max_it, 12);

  // Проверить наличие элемента
  bool has_eight = std::find(list.begin(), list.end(), 8) != list.end();
  EXPECT_TRUE(has_eight);

  // Проверить отсутствие элемента
  bool has_hundred = std::find(list.begin(), list.end(), 100) != list.end();
  EXPECT_FALSE(has_hundred);
}

TEST(LinkedListSTLTest, CountAlgorithm) {
  LinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(1);
  list.push_back(3);
  list.push_back(1);

  int count = std::count(list.begin(), list.end(), 1);

  EXPECT_EQ(count, 3);
}

TEST(LinkedListSTLTest, AllOfAlgorithm) {
  LinkedList<int> list;
  list.push_back(2);
  list.push_back(4);
  list.push_back(6);
  list.push_back(8);

  bool all_even =
      std::all_of(list.begin(), list.end(), [](int n) { return n % 2 == 0; });

  EXPECT_TRUE(all_even);
}

TEST(LinkedListSTLTest, AnyOfAlgorithm) {
  LinkedList<int> list;
  list.push_back(1);
  list.push_back(3);
  list.push_back(5);
  list.push_back(8);

  bool any_even =
      std::any_of(list.begin(), list.end(), [](int n) { return n % 2 == 0; });

  EXPECT_TRUE(any_even);
}

TEST(LinkedListSTLTest, NoneOfAlgorithm) {
  LinkedList<int> list;
  list.push_back(1);
  list.push_back(3);
  list.push_back(5);
  list.push_back(7);

  bool none_even =
      std::none_of(list.begin(), list.end(), [](int n) { return n % 2 == 0; });

  EXPECT_TRUE(none_even);
}

TEST(LinkedListSTLTest, TransformToVector) {
  LinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);
  list.push_back(4);
  list.push_back(5);

  std::vector<int> result(5);
  std::transform(list.begin(), list.end(), result.begin(),
                 [](int n) { return n * 2; });

  EXPECT_EQ(result[0], 2);
  EXPECT_EQ(result[1], 4);
  EXPECT_EQ(result[2], 6);
  EXPECT_EQ(result[3], 8);
  EXPECT_EQ(result[4], 10);
}

TEST(LinkedListSTLTest, AccumulateSum) {
  LinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);
  list.push_back(4);
  list.push_back(5);

  int sum = std::accumulate(list.begin(), list.end(), 0);

  EXPECT_EQ(sum, 15);
}

// ----------------------------------------------------------------------------
// Тесты с const итераторами
// ----------------------------------------------------------------------------

TEST(LinkedListSTLTest, FindWithConstIterator) {
  const LinkedList<int> list = {10, 20, 30, 40};

  auto it = std::find(list.cbegin(), list.cend(), 30);

  EXPECT_NE(it, list.cend());
  EXPECT_EQ(*it, 30);
}

TEST(LinkedListSTLTest, ReverseWithConstIterator) {
  LinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);

  // std::reverse требует не-const итераторы
  std::reverse(list.begin(), list.end());

  const LinkedList<int>& const_ref = list;
  auto it = std::find(const_ref.cbegin(), const_ref.cend(), 2);

  EXPECT_NE(it, const_ref.cend());
}

// ============================================================================
// Запуск тестов
// ============================================================================

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}