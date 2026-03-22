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

TEST(LinkedListTest, FrontAndBack) {
  LinkedList<int> list;
  EXPECT_EQ(list.front(), 0);
  EXPECT_EQ(list.back(), 0);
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
  std::vector<int> source;
  source.push_back(10);
  source.push_back(20);

  LinkedList<int> dest(source.cbegin(), source.cend());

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

#include <deque>
#include <forward_list>
#include <list>
#include <string>
#include <vector>

// Предполагается, что код LinkedList находится в linked_list.h
// #include "linked_list.h"

class LinkedListTest : public ::testing::Test {
 protected:
  void SetUp() override {}
  void TearDown() override {}
};

// Тест для проверки работы deduction guide с std::vector
TEST_F(LinkedListTest, DeductionGuideWithVector) {
  std::vector<int> vec = {1, 2, 3, 4, 5};

  // Используем deduction guide - тип должен вывестись как LinkedList<int>
  LinkedList list(vec.begin(), vec.end());

  // Проверяем, что тип элемента - int
  static_assert(std::is_same_v<typename decltype(list)::value_type, int>,
                "Type should be int");

  EXPECT_EQ(list.size(), 5);

  int i = 1;
  for (const auto& val : list) {
    EXPECT_EQ(val, i);
    i++;
  }
}

// Тест с std::list и double
TEST_F(LinkedListTest, DeductionGuideWithList) {
  std::list<double> lst = {1.1, 2.2, 3.3, 4.4};

  // Deduction guide должен вывести LinkedList<double>
  LinkedList list(lst.begin(), lst.end());

  static_assert(std::is_same_v<typename decltype(list)::value_type, double>,
                "Type should be double");

  EXPECT_EQ(list.size(), 4);

  std::list<double> expected = {1.1, 2.2, 3.3, 4.4};
  auto it = list.begin();
  for (const auto& val : expected) {
    EXPECT_DOUBLE_EQ(*it, val);
    ++it;
  }
}

// Тест с массивом (через указатели)
TEST_F(LinkedListTest, DeductionGuideWithArray) {
  int arr[] = {10, 20, 30, 40, 50};

  // Используем указатели как итераторы
  LinkedList list(std::begin(arr), std::end(arr));

  static_assert(std::is_same_v<typename decltype(list)::value_type, int>,
                "Type should be int");

  EXPECT_EQ(list.size(), 5);

  int i = 0;
  for (const auto& val : list) {
    EXPECT_EQ(val, arr[i]);
    i++;
  }
}

// Тест со строковыми литералами (через std::string)
TEST_F(LinkedListTest, DeductionGuideWithStrings) {
  std::vector<std::string> vec = {"hello", "world", "test"};

  LinkedList list(vec.begin(), vec.end());

  static_assert(
      std::is_same_v<typename decltype(list)::value_type, std::string>,
      "Type should be std::string");

  EXPECT_EQ(list.size(), 3);

  auto it = list.begin();
  EXPECT_EQ(*it, "hello");
  ++it;
  EXPECT_EQ(*it, "world");
  ++it;
  EXPECT_EQ(*it, "test");
}

// Тест с const итераторами
TEST_F(LinkedListTest, DeductionGuideWithConstIterators) {
  const std::vector<char> vec = {'a', 'b', 'c', 'd'};

  // Используем const итераторы
  LinkedList list(vec.cbegin(), vec.cend());

  static_assert(std::is_same_v<typename decltype(list)::value_type, char>,
                "Type should be char");

  EXPECT_EQ(list.size(), 4);

  std::string result;
  for (const auto& val : list) {
    result += val;
  }
  EXPECT_EQ(result, "abcd");
}

// Тест с reverse итераторами
TEST_F(LinkedListTest, DeductionGuideWithReverseIterators) {
  std::vector<int> vec = {1, 2, 3, 4, 5};

  // Используем reverse итераторы
  LinkedList list(vec.rbegin(), vec.rend());

  static_assert(std::is_same_v<typename decltype(list)::value_type, int>,
                "Type should be int");

  EXPECT_EQ(list.size(), 5);

  int i = 5;
  for (const auto& val : list) {
    EXPECT_EQ(val, i);
    i--;
  }
}

// Тест с пользовательским типом
struct Point {
  int x, y;

  Point(int x = 0, int y = 0) : x(x), y(y) {}

  bool operator==(const Point& other) const {
    return x == other.x && y == other.y;
  }
};

TEST_F(LinkedListTest, DeductionGuideWithCustomType) {
  std::vector<Point> points = {{1, 2}, {3, 4}, {5, 6}};

  LinkedList list(points.begin(), points.end());

  static_assert(std::is_same_v<typename decltype(list)::value_type, Point>,
                "Type should be Point");

  EXPECT_EQ(list.size(), 3);

  auto it = list.begin();
  EXPECT_EQ(*it, Point(1, 2));
  ++it;
  EXPECT_EQ(*it, Point(3, 4));
  ++it;
  EXPECT_EQ(*it, Point(5, 6));
}

// Тест на совместимость с initializer_list
TEST_F(LinkedListTest, InitializerListConstructor) {
  // Этот конструктор не использует deduction guide, но проверяет его работу
  LinkedList list = {1, 2, 3, 4, 5};

  EXPECT_EQ(list.size(), 5);

  int i = 1;
  for (const auto& val : list) {
    EXPECT_EQ(val, i);
    i++;
  }
}

// Тест на пустой диапазон
TEST_F(LinkedListTest, EmptyRange) {
  std::vector<int> empty;

  LinkedList list(empty.begin(), empty.end());

  EXPECT_TRUE(list.empty());
  EXPECT_EQ(list.size(), 0);
}

// Тест на совместимость с различными контейнерами
TEST_F(LinkedListTest, CompatibilityWithDifferentContainers) {
  // С std::vector
  std::vector<int> vec = {1, 2, 3};
  LinkedList list1(vec.begin(), vec.end());
  EXPECT_EQ(list1.size(), 3);

  // С std::deque
  std::deque<int> deq = {4, 5, 6};
  LinkedList list2(deq.begin(), deq.end());
  EXPECT_EQ(list2.size(), 3);

  // С std::forward_list (односвязный список)
  std::forward_list<int> fwd = {7, 8, 9};
  LinkedList list3(fwd.begin(), fwd.end());
  EXPECT_EQ(list3.size(), 3);

  // С простым массивом
  int arr[] = {10, 11, 12};
  LinkedList list4(std::begin(arr), std::end(arr));
  EXPECT_EQ(list4.size(), 3);
}

// Тест на производительность (проверка что deduction guide работает во время
// компиляции)
TEST_F(LinkedListTest, CompileTimeTypeDeduction) {
  std::vector<double> vec = {1.1, 2.2, 3.3};

  // Тип должен выводиться во время компиляции
  LinkedList list(vec.begin(), vec.end());

  // Проверяем, что можно присвоить переменной правильного типа
  LinkedList<double> explicit_list = list;
  EXPECT_EQ(explicit_list.size(), 3);
}

// Тест на смешанные типы итераторов
TEST_F(LinkedListTest, MixedIteratorTypes) {
  std::vector<int> vec = {1, 2, 3, 4, 5};

  // Используем разные типы итераторов (begin как const, end как non-const)
  LinkedList list(vec.cbegin(), vec.end());

  static_assert(std::is_same_v<typename decltype(list)::value_type, int>,
                "Type should be int");

  EXPECT_EQ(list.size(), 5);
}

// Тест с итераторами, которые возвращают не const значения
TEST_F(LinkedListTest, NonConstIterators) {
  std::vector<int> vec = {10, 20, 30};

  // Используем обычные итераторы, не const
  LinkedList list(vec.begin(), vec.end());

  // Модифицируем элементы через итератор
  for (auto& val : list) {
    val += 5;
  }

  // Проверяем изменения
  auto it = list.begin();
  EXPECT_EQ(*it, 15);
  ++it;
  EXPECT_EQ(*it, 25);
  ++it;
  EXPECT_EQ(*it, 35);
}

// ============================================================================
// Запуск тестов
// ============================================================================

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}