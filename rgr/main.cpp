#include <gtest/gtest.h>
#include <string>
#include "hashmap.hpp"

using namespace containers;

class HashMapTest : public ::testing::Test {
 protected:
  void SetUp() override {
    // Инициализация перед каждым тестом
  }

  void TearDown() override {
    // Очистка после каждого теста
  }
};

// Тест 1: Конструктор по умолчанию
TEST_F(HashMapTest, DefaultConstructor) {
  HashMap<int, std::string> map;
  EXPECT_TRUE(map.empty());
  EXPECT_EQ(map.begin(), map.end());
}

// Тест 2: Оператор [] для вставки и доступа
TEST_F(HashMapTest, BracketOperator) {
  HashMap<std::string, int> map;

  map["one"] = 1;
  map["two"] = 2;
  map["three"] = 3;

  EXPECT_EQ(map["one"], 1);
  EXPECT_EQ(map["two"], 2);
  EXPECT_EQ(map["three"], 3);
  EXPECT_FALSE(map.empty());
}

// Тест 3: Оператор [] для изменения значения
TEST_F(HashMapTest, BracketOperatorUpdate) {
  HashMap<std::string, int> map;
  map["key"] = 100;
  EXPECT_EQ(map["key"], 100);

  map["key"] = 200;
  EXPECT_EQ(map["key"], 200);
}

// Тест 4: Метод at() с корректным ключом
TEST_F(HashMapTest, AtWithValidKey) {
  HashMap<std::string, double> map;
  map["pi"] = 3.14159;
  map["e"] = 2.71828;

  EXPECT_DOUBLE_EQ(map.at("pi"), 3.14159);
  EXPECT_DOUBLE_EQ(map.at("e"), 2.71828);
}

// Тест 5: Метод at() с некорректным ключом (должен бросить исключение)
TEST_F(HashMapTest, AtWithInvalidKey) {
  HashMap<std::string, int> map;
  map["exists"] = 42;

  EXPECT_THROW(map.at("not_exists"), std::out_of_range);
}

// Тест 6: Метод contains()
TEST_F(HashMapTest, ContainsMethod) {
  HashMap<int, std::string> map;
  map[1] = "one";
  map[2] = "two";

  EXPECT_TRUE(map.contains(1));
  EXPECT_TRUE(map.contains(2));
  EXPECT_FALSE(map.contains(3));
}

// Тест 7: Метод empty()
TEST_F(HashMapTest, EmptyMethod) {
  HashMap<int, int> map;
  EXPECT_TRUE(map.empty());

  map[1] = 100;
  EXPECT_FALSE(map.empty());
}

// Тест 8: Метод insert()
TEST_F(HashMapTest, InsertMethod) {
  HashMap<std::string, std::string> map;
  map.insert("name", "John");
  map.insert("city", "New York");

  EXPECT_EQ(map["name"], "John");
  EXPECT_EQ(map["city"], "New York");
}

// Тест 9: Метод insert_or_assign()
TEST_F(HashMapTest, InsertOrAssignMethod) {
  HashMap<int, std::string> map;

  map.insert_or_assign(1, "first");
  EXPECT_EQ(map[1], "first");

  map.insert_or_assign(1, "updated");
  EXPECT_EQ(map[1], "updated");
}

// Тест 10: Метод find() - ключ найден
TEST_F(HashMapTest, FindKeyExists) {
  HashMap<std::string, int> map;
  map["apple"] = 10;
  map["banana"] = 20;

  auto it = map.find("apple");
  EXPECT_NE(it, map.end());
  EXPECT_EQ(it->first,
            "apple");  // предполагая, что итератор имеет first/second
  EXPECT_EQ(it->second, 10);
}

// Тест 11: Метод find() - ключ не найден
TEST_F(HashMapTest, FindKeyNotExists) {
  HashMap<std::string, int> map;
  map["apple"] = 10;

  auto it = map.find("orange");
  EXPECT_EQ(it, map.end());
}

// Тест 12: Итератор begin() и end()
TEST_F(HashMapTest, IteratorBeginEnd) {
  HashMap<int, std::string> map;
  map[1] = "one";
  map[2] = "two";
  map[3] = "three";

  int count = 0;
  for (auto it = map.begin(); it != map.end(); ++it) {
    count++;
  }
  EXPECT_EQ(count, 3);
}

// Тест 14: Метод erase() диапазоном
TEST_F(HashMapTest, EraseRange) {
  HashMap<int, std::string> map;
  map[1] = "one";
  map[2] = "two";
  map[3] = "three";
  map[4] = "four";

  auto first = map.find(4);
  auto last = map.find(2);

  map.erase(first, last);

  EXPECT_FALSE(map.contains(4));
  EXPECT_FALSE(map.contains(3));
  EXPECT_TRUE(map.contains(2));
  EXPECT_TRUE(map.contains(1));
}

// Тест 15: Копирующий конструктор
TEST_F(HashMapTest, CopyConstructor) {
  HashMap<std::string, int> original;
  original["a"] = 1;
  original["b"] = 2;
  original["c"] = 3;

  HashMap<std::string, int> copy(original);

  EXPECT_EQ(copy["a"], 1);
  EXPECT_EQ(copy["b"], 2);
  EXPECT_EQ(copy["c"], 3);

  // Изменение копии не должно влиять на оригинал
  copy["a"] = 100;
  EXPECT_EQ(original["a"], 1);
}

// Тест 16: Перемещающий конструктор
TEST_F(HashMapTest, MoveConstructor) {
  HashMap<std::string, int> original;
  original["x"] = 10;
  original["y"] = 20;

  HashMap<std::string, int> moved(std::move(original));

  EXPECT_EQ(moved["x"], 10);
  EXPECT_EQ(moved["y"], 20);
}

// Тест 17: Оператор присваивания копированием
TEST_F(HashMapTest, CopyAssignment) {
  HashMap<int, double> map1;
  map1[1] = 1.1;
  map1[2] = 2.2;

  HashMap<int, double> map2;
  map2 = map1;

  EXPECT_DOUBLE_EQ(map2[1], 1.1);
  EXPECT_DOUBLE_EQ(map2[2], 2.2);
}

// Тест 18: Оператор присваивания перемещением
TEST_F(HashMapTest, MoveAssignment) {
  HashMap<int, std::string> map1;
  map1[1] = "one";
  map1[2] = "two";

  HashMap<int, std::string> map2;
  map2 = std::move(map1);

  EXPECT_EQ(map2[1], "one");
  EXPECT_EQ(map2[2], "two");
}

// Тест 19: Работа с пользовательским хэшем
struct CustomHash {
  size_t operator()(const std::string& key) const { return key.length(); }
};

TEST_F(HashMapTest, CustomHashFunction) {
  HashMap<std::string, int, CustomHash> map;
  map["a"] = 1;
  map["ab"] = 2;
  map["abc"] = 3;

  EXPECT_EQ(map["a"], 1);
  EXPECT_EQ(map["ab"], 2);
  EXPECT_EQ(map["abc"], 3);
}

// Тест 20: Работа с разными типами ключей
TEST_F(HashMapTest, DifferentKeyTypes) {
  HashMap<int, std::string> int_map;
  int_map[100] = "hundred";
  EXPECT_EQ(int_map[100], "hundred");

  HashMap<double, int> double_map;
  double_map[3.14] = 314;
  EXPECT_EQ(double_map[3.14], 314);

  HashMap<char, bool> char_map;
  char_map['Y'] = true;
  EXPECT_TRUE(char_map['Y']);
}

// Тест 21: Большое количество элементов
TEST_F(HashMapTest, LargeNumberOfElements) {
  HashMap<int, int> map;

  for (int i = 0; i < 1000; ++i) {
    map[i] = i * i;
  }

  for (int i = 0; i < 1000; ++i) {
    EXPECT_EQ(map[i], i * i);
  }

  map.erase(++map.begin(), map.end());

  EXPECT_EQ(map.find(999), map.begin());
  EXPECT_FALSE(map.empty());
}

// Тест 22: Использование r-value reference в operator[]
TEST_F(HashMapTest, RValueReferenceInBracket) {
  HashMap<std::string, int> map;

  std::string key = "temporary";
  map[std::move(key)] = 42;

  EXPECT_EQ(map["temporary"], 42);
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
