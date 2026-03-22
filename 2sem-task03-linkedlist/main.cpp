#include <gtest/gtest.h>
#include <algorithm>
#include <array>
#include <initializer_list>
#include <list>
#include <numeric>
#include <string>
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

// ============================================================================
// ТЕСТЫ ДЛЯ DEDUCTION GUIDES (CTAD)
// ============================================================================

TEST(LinkedListDeductionGuideTest, DeduceFromVectorIterators) {
  std::vector<int> vec = {1, 2, 3, 4, 5};

  // CTAD должен вывести LinkedList<int> из итераторов vector<int>
  LinkedList list(vec.begin(), vec.end());

  EXPECT_EQ(list.size(), 5);
  EXPECT_EQ(list.front(), 1);
  EXPECT_EQ(list.back(), 5);
}

TEST(LinkedListDeductionGuideTest, DeduceFromArrayIterators) {
  std::array<double, 4> arr = {1.5, 2.5, 3.5, 4.5};

  // CTAD должен вывести LinkedList<double>
  LinkedList list(arr.begin(), arr.end());

  EXPECT_EQ(list.size(), 4);
  EXPECT_DOUBLE_EQ(list.front(), 1.5);
  EXPECT_DOUBLE_EQ(list.back(), 4.5);
}

TEST(LinkedListDeductionGuideTest, DeduceFromStringIterators) {
  std::string str = "hello";

  // CTAD должен вывести LinkedList<char>
  LinkedList list(str.begin(), str.end());

  EXPECT_EQ(list.size(), 5);
  EXPECT_EQ(list.front(), 'h');
  EXPECT_EQ(list.back(), 'o');
}

TEST(LinkedListDeductionGuideTest, DeduceFromStdListIterators) {
  std::list<int> stdList = {10, 20, 30};

  // CTAD должен работать с итераторами std::list
  LinkedList list(stdList.begin(), stdList.end());

  EXPECT_EQ(list.size(), 3);
  EXPECT_EQ(list.front(), 10);
  EXPECT_EQ(list.back(), 30);
}

TEST(LinkedListDeductionGuideTest, DeduceFromRawPointers) {
  int arr[] = {100, 200, 300};

  // CTAD должен работать с raw pointer итераторами
  LinkedList list(std::begin(arr), std::end(arr));

  EXPECT_EQ(list.size(), 3);
  EXPECT_EQ(list.front(), 100);
  EXPECT_EQ(list.back(), 300);
}

TEST(LinkedListDeductionGuideTest, DeduceFromEmptyRange) {
  std::vector<int> vec;

  // CTAD должен работать с пустым диапазоном
  LinkedList list(vec.begin(), vec.end());

  EXPECT_EQ(list.size(), 0);
  EXPECT_TRUE(list.empty());
}

TEST(LinkedListDeductionGuideTest, DeduceFromConstIterators) {
  const std::vector<int> vec = {7, 8, 9};

  // CTAD должен вывести LinkedList<int> даже из const_iterator
  LinkedList list(vec.cbegin(), vec.cend());

  EXPECT_EQ(list.size(), 3);
  EXPECT_EQ(list.front(), 7);
}

// ============================================================================
// ТЕСТЫ ДЛЯ BASIC FUNCTIONALITY
// ============================================================================

TEST(LinkedListTest2, DefaultConstructor) {
  LinkedList<int> list;
  EXPECT_TRUE(list.empty());
  EXPECT_EQ(list.size(), 0);
}

TEST(LinkedListTest2, InitializerListConstructor) {
  LinkedList<int> list = {1, 2, 3, 4, 5};
  EXPECT_EQ(list.size(), 5);
  EXPECT_EQ(list.front(), 1);
  EXPECT_EQ(list.back(), 5);
}

TEST(LinkedListTest2, CopyConstructor) {
  LinkedList<int> list1 = {1, 2, 3};
  LinkedList<int> list2(list1);

  EXPECT_EQ(list2.size(), 3);
  EXPECT_EQ(list2.front(), 1);
  EXPECT_EQ(list2.back(), 3);

  // Модификация оригинала не должна влиять на копию
  list1.push_back(4);
  EXPECT_EQ(list1.size(), 4);
  EXPECT_EQ(list2.size(), 3);
}

TEST(LinkedListTest2, MoveConstructor) {
  LinkedList<int> list1 = {1, 2, 3};
  LinkedList<int> list2(std::move(list1));

  EXPECT_EQ(list2.size(), 3);
  EXPECT_EQ(list2.front(), 1);
  EXPECT_TRUE(list1.empty());
}

TEST(LinkedListTest2, CopyAssignment) {
  LinkedList<int> list1 = {1, 2, 3};
  LinkedList<int> list2;

  list2 = list1;

  EXPECT_EQ(list2.size(), 3);
  EXPECT_EQ(list2.front(), 1);
}

TEST(LinkedListTest2, MoveAssignment) {
  LinkedList<int> list1 = {1, 2, 3};
  LinkedList<int> list2;

  list2 = std::move(list1);

  EXPECT_EQ(list2.size(), 3);
  EXPECT_TRUE(list1.empty());
}

TEST(LinkedListTest2, PushFront) {
  LinkedList<int> list;
  list.push_front(3);
  list.push_front(2);
  list.push_front(1);

  EXPECT_EQ(list.size(), 3);
  EXPECT_EQ(list.front(), 1);
  EXPECT_EQ(list.back(), 3);
}

TEST(LinkedListTest2, PushBack) {
  LinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);

  EXPECT_EQ(list.size(), 3);
  EXPECT_EQ(list.front(), 1);
  EXPECT_EQ(list.back(), 3);
}

TEST(LinkedListTest2, Clear) {
  LinkedList<int> list = {1, 2, 3};
  list.clear();

  EXPECT_TRUE(list.empty());
  EXPECT_EQ(list.size(), 0);
}

// ============================================================================
// ТЕСТЫ ДЛЯ ITERATORS
// ============================================================================

TEST(LinkedListIteratorTest, BeginEndIteration) {
  LinkedList<int> list = {1, 2, 3, 4, 5};
  std::vector<int> result;

  for (auto it = list.begin(); it != list.end(); ++it) {
    result.push_back(*it);
  }

  EXPECT_EQ(result, std::vector<int>({1, 2, 3, 4, 5}));
}

TEST(LinkedListIteratorTest, ConstIterator) {
  const LinkedList<int> list = {10, 20, 30};
  std::vector<int> result;

  for (auto it = list.cbegin(); it != list.cend(); ++it) {
    result.push_back(*it);
  }

  EXPECT_EQ(result, std::vector<int>({10, 20, 30}));
}

TEST(LinkedListIteratorTest, ReverseIterator) {
  LinkedList<int> list = {1, 2, 3, 4, 5};
  std::vector<int> result;

  for (auto it = list.rbegin(); it != list.rend(); ++it) {
    result.push_back(*it);
  }

  EXPECT_EQ(result, std::vector<int>({5, 4, 3, 2, 1}));
}

TEST(LinkedListIteratorTest, ConstReverseIterator) {
  const LinkedList<int> list = {5, 4, 3};
  std::vector<int> result;

  for (auto it = list.crbegin(); it != list.crend(); ++it) {
    result.push_back(*it);
  }

  EXPECT_EQ(result, std::vector<int>({3, 4, 5}));
}

TEST(LinkedListIteratorTest, IteratorIncrementDecrement) {
  LinkedList<int> list = {1, 2, 3};
  auto it = list.begin();

  EXPECT_EQ(*it, 1);
  ++it;
  EXPECT_EQ(*it, 2);
  ++it;
  EXPECT_EQ(*it, 3);
  --it;
  EXPECT_EQ(*it, 2);
}

TEST(LinkedListIteratorTest, IteratorPostIncrement) {
  LinkedList<int> list = {1, 2, 3};
  auto it = list.begin();

  auto tmp = it++;
  EXPECT_EQ(*tmp, 1);
  EXPECT_EQ(*it, 2);
}

TEST(LinkedListIteratorTest, IteratorComparison) {
  LinkedList<int> list = {1, 2, 3};
  auto it1 = list.begin();
  auto it2 = list.begin();
  auto it3 = list.end();

  EXPECT_TRUE(it1 == it2);
  EXPECT_FALSE(it1 != it2);
  EXPECT_TRUE(it1 != it3);
  EXPECT_FALSE(it1 == it3);
}

TEST(LinkedListIteratorTest, IteratorToConstIteratorConversion) {
  LinkedList<int> list = {1, 2, 3};
  auto it = list.begin();

  // Проверка конверсии iterator -> const_iterator
  LinkedList<int>::const_iterator cit = it;
  EXPECT_EQ(*cit, 1);
}

// ============================================================================
// ТЕСТЫ ДЛЯ EDGE CASES
// ============================================================================

TEST(LinkedListEdgeCaseTest, SingleElement) {
  LinkedList<int> list;
  list.push_back(42);

  EXPECT_EQ(list.size(), 1);
  EXPECT_EQ(list.front(), 42);
  EXPECT_EQ(list.back(), 42);
}

TEST(LinkedListEdgeCaseTest, MultipleClearAndReuse) {
  LinkedList<int> list = {1, 2, 3};
  list.clear();
  list.push_back(10);
  list.push_back(20);

  EXPECT_EQ(list.size(), 2);
  EXPECT_EQ(list.front(), 10);
  EXPECT_EQ(list.back(), 20);
}

TEST(LinkedListEdgeCaseTest, DeductionGuideWithDifferentTypes) {
  std::vector<std::string> vec = {"hello", "world", "test"};

  // CTAD должен вывести LinkedList<std::string>
  LinkedList list(vec.begin(), vec.end());

  EXPECT_EQ(list.size(), 3);
  EXPECT_EQ(list.front(), "hello");
  EXPECT_EQ(list.back(), "test");
}

TEST(LinkedListEdgeCaseTest, SelfAssignment) {
  LinkedList<int> list = {1, 2, 3};
  list = list;  // Самоприсваивание

  EXPECT_EQ(list.size(), 3);
  EXPECT_EQ(list.front(), 1);
}

// ============================================================================
// ТЕСТЫ ДЛЯ ALGORITHM COMPATIBILITY
// ============================================================================

TEST(LinkedListAlgorithmTest, StdFind) {
  LinkedList<int> list = {1, 2, 3, 4, 5};
  auto it = std::find(list.begin(), list.end(), 3);

  EXPECT_TRUE(it != list.end());
  EXPECT_EQ(*it, 3);
}

TEST(LinkedListAlgorithmTest, StdCount) {
  LinkedList<int> list = {1, 2, 2, 3, 2};
  auto count = std::count(list.begin(), list.end(), 2);

  EXPECT_EQ(count, 3);
}

TEST(LinkedListAlgorithmTest, StdTransform) {
  LinkedList<int> list = {1, 2, 3};
  std::vector<int> result;

  std::transform(list.begin(), list.end(), std::back_inserter(result),
                 [](int x) { return x * 2; });

  EXPECT_EQ(result, std::vector<int>({2, 4, 6}));
}

// ============================================================================
// Запуск тестов
// ============================================================================

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}