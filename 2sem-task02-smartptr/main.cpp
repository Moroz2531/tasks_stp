#include <gtest/gtest.h>
#include <algorithm>
#include <string>
#include <vector>

#include "sharedptr.hpp"
#include "uniqueptr.hpp"

using namespace containers;

struct SmartPointers : public testing::Test {
  SharedPtr<std::string> sptr{new std::string("123")};
  UniquePtr<std::string> uptr{new std::string("456")};
};

TEST(uniquePtr, alloc) {
  UniquePtr<std::string> ptr1{new std::string()};
  UniquePtr<int> ptr2{new int()};
  UniquePtr<std::string> ptr3{std::move(ptr1)};

  auto ptr_array{make_unique<int[]>(50)};

  {
    UniquePtr<std::string> ptr3{new std::string()};
    ptr1 = std::move(ptr3);
  }
  ptr2.reset();
  ptr2.reset(new int());
  ptr2 = nullptr;
  ptr3 = std::move(ptr1);
}

TEST(sharedPtr, alloc) {
  SharedPtr<std::string> ptr1{new std::string()};
  SharedPtr<int> ptr2{new int()};
  SharedPtr<std::string> ptr3{std::move(ptr1)};

  {
    SharedPtr<std::string> ptr3{new std::string()};
    ptr1 = std::move(ptr3);
  }
  ptr2.reset();
  ptr2.reset(new int());
  ptr2 = nullptr;
  ptr3 = std::move(ptr1);
}

TEST_F(SmartPointers, methods) {
  EXPECT_EQ(sptr->c_str(), *(sptr.get()));
  EXPECT_EQ(uptr->c_str(), *(uptr.get()));
  EXPECT_STREQ(sptr->c_str(), "123");
  EXPECT_STREQ(uptr->c_str(), "456");
  EXPECT_STREQ((*sptr).c_str(), "123");
  EXPECT_STREQ((*uptr).c_str(), "456");

  std::vector<SharedPtr<std::string>> v;
  v.resize(10);
  std::for_each_n(v.begin(), 10, [&](auto& p) { p = sptr; });

  EXPECT_EQ(sptr.use_count(), 11);

  {
    SharedPtr<std::string> ptr3{new std::string()};
    sptr = std::move(ptr3);
  }
  EXPECT_EQ(sptr.use_count(), 1);
  EXPECT_EQ(v[0].use_count(), 10);
}

class TrackedObject {
 public:
  static int constructions;
  static int destructions;
  static int copies;
  static int moves;

  int value;

  TrackedObject(int v = 0) : value(v) { constructions++; }

  TrackedObject(const TrackedObject& other) : value(other.value) {
    constructions++;
    copies++;
  }

  TrackedObject(TrackedObject&& other) noexcept : value(other.value) {
    constructions++;
    moves++;
    other.value = 0;
  }

  ~TrackedObject() { destructions++; }

  static void resetCounters() {
    constructions = 0;
    destructions = 0;
    copies = 0;
    moves = 0;
  }
};

int TrackedObject::constructions = 0;
int TrackedObject::destructions = 0;
int TrackedObject::copies = 0;
int TrackedObject::moves = 0;

// ============ Базовые тесты make_shared ============

TEST(MakeSharedTest, BasicMakeShared) {
  TrackedObject::resetCounters();

  auto ptr = make_shared<TrackedObject>(42);

  ASSERT_NE(ptr.get(), nullptr);
  EXPECT_EQ(ptr->value, 42);
  EXPECT_EQ(ptr.use_count(), 1);
  EXPECT_EQ(TrackedObject::constructions, 1);
  EXPECT_EQ(TrackedObject::copies, 0);
  EXPECT_EQ(TrackedObject::moves, 0);
}

TEST(MakeSharedTest, MakeSharedDefaultConstructor) {
  auto ptr = make_shared<TrackedObject>();

  ASSERT_NE(ptr.get(), nullptr);
  EXPECT_EQ(ptr->value, 0);
  EXPECT_EQ(ptr.use_count(), 1);
}

TEST(MakeSharedTest, MakeSharedWithMultipleArguments) {
  struct Point {
    int x, y, z;
    Point(int a, int b, int c) : x(a), y(b), z(c) {}
  };

  auto ptr = make_shared<Point>(1, 2, 3);

  ASSERT_NE(ptr.get(), nullptr);
  EXPECT_EQ(ptr->x, 1);
  EXPECT_EQ(ptr->y, 2);
  EXPECT_EQ(ptr->z, 3);
  EXPECT_EQ(ptr.use_count(), 1);
}

// ============ Тесты подсчета ссылок ============

TEST(MakeSharedTest, MakeSharedReferenceCounting) {
  auto ptr1 = make_shared<TrackedObject>(100);
  EXPECT_EQ(ptr1.use_count(), 1);

  auto ptr2 = ptr1;
  EXPECT_EQ(ptr1.use_count(), 2);
  EXPECT_EQ(ptr2.use_count(), 2);

  auto ptr3 = ptr1;
  EXPECT_EQ(ptr3.use_count(), 3);

  ptr2.reset();
  EXPECT_EQ(ptr2.use_count(), 0);
  EXPECT_EQ(ptr1.use_count(), 2);
}

TEST(MakeSharedTest, MakeSharedWithCopyAndMove) {
  TrackedObject::resetCounters();

  auto ptr1 = make_shared<TrackedObject>(50);
  EXPECT_EQ(TrackedObject::constructions, 1);

  auto ptr2 = ptr1;  // копирование shared_ptr, не объекта
  EXPECT_EQ(TrackedObject::constructions, 1);  // объект не копировался

  auto ptr3 = std::move(ptr1);
  EXPECT_EQ(TrackedObject::constructions, 1);  // объект не перемещался
}

// ============ Тесты времени жизни ============

TEST(MakeSharedTest, MakeSharedObjectLifetime) {
  TrackedObject::resetCounters();

  {
    auto ptr = make_shared<TrackedObject>(999);
    EXPECT_EQ(TrackedObject::constructions, 1);
    EXPECT_EQ(TrackedObject::destructions, 0);
    EXPECT_EQ(ptr.use_count(), 1);
  }

  // Объект должен уничтожиться при выходе из области видимости
  EXPECT_EQ(TrackedObject::destructions, 1);
}

TEST(MakeSharedTest, MakeSharedMultipleObjects) {
  TrackedObject::resetCounters();

  auto ptr1 = make_shared<TrackedObject>(1);
  auto ptr2 = make_shared<TrackedObject>(2);
  auto ptr3 = make_shared<TrackedObject>(3);

  EXPECT_EQ(TrackedObject::constructions, 3);
  EXPECT_EQ(ptr1->value, 1);
  EXPECT_EQ(ptr2->value, 2);
  EXPECT_EQ(ptr3->value, 3);
  EXPECT_EQ(ptr1.use_count(), 1);
  EXPECT_EQ(ptr2.use_count(), 1);
  EXPECT_EQ(ptr3.use_count(), 1);
}

// ============ Тесты с разными типами ============

TEST(MakeSharedTest, MakeSharedWithString) {
  auto ptr = make_shared<std::string>("Hello, World!");

  ASSERT_NE(ptr.get(), nullptr);
  EXPECT_EQ(*ptr, "Hello, World!");
  EXPECT_EQ(ptr->size(), 13);
  EXPECT_EQ(ptr.use_count(), 1);
}

TEST(MakeSharedTest, MakeSharedWithVector) {
  auto ptr = make_shared<std::vector<int>>(5, 42);

  ASSERT_NE(ptr.get(), nullptr);
  EXPECT_EQ(ptr->size(), 5);
  for (int i = 0; i < 5; i++) {
    EXPECT_EQ((*ptr)[i], 42);
  }
  EXPECT_EQ(ptr.use_count(), 1);
}

// ============ Тесты производительности памяти ============

TEST(MakeSharedTest, MakeSharedSingleAllocation) {
  auto ptr = make_shared<TrackedObject>(123);
  EXPECT_NE(ptr.get(), nullptr);
  EXPECT_EQ(ptr->value, 123);
}

// ============ Тест на утечку памяти ============

TEST(MakeSharedTest, NoMemoryLeak) {
  TrackedObject::resetCounters();

  for (int i = 0; i < 100; i++) {
    auto ptr = make_shared<TrackedObject>(i);
    EXPECT_EQ(ptr->value, i);
  }

  EXPECT_EQ(TrackedObject::constructions, 100);
  EXPECT_EQ(TrackedObject::destructions, 100);
}

// ============ Тест с большими объектами ============

TEST(MakeSharedTest, MakeSharedWithLargeObject) {
  struct LargeObject {
    char data[10000];
    int value;
    LargeObject(int v) : value(v) {
      for (int i = 0; i < 10000; i++)
        data[i] = static_cast<char>(i % 256);
    }
  };

  auto ptr = make_shared<LargeObject>(42);

  ASSERT_NE(ptr.get(), nullptr);
  EXPECT_EQ(ptr->value, 42);
  EXPECT_EQ(ptr->data[0], 0);
  EXPECT_EQ(ptr->data[9999], static_cast<char>(9999 % 256));
  EXPECT_EQ(ptr.use_count(), 1);
}

// ============ Тест с perfect forwarding ============

TEST(MakeSharedTest, MakeSharedPerfectForwarding) {
  struct TestStruct {
    int a;
    double b;
    std::string c;
    TestStruct(int x, double y, const std::string& z) : a(x), b(y), c(z) {}
  };

  auto ptr = ::make_shared<TestStruct>(10, 3.14, std::string("test"));

  ASSERT_NE(ptr.get(), nullptr);
  EXPECT_EQ(ptr->a, 10);
  EXPECT_DOUBLE_EQ(ptr->b, 3.14);
  EXPECT_EQ(ptr->c, "test");
  EXPECT_EQ(ptr.use_count(), 1);
}

// ============ Тест совместного использования ============

TEST(MakeSharedTest, MakeSharedSharedOwnership) {
  auto ptr1 = make_shared<TrackedObject>(555);
  TrackedObject* raw = ptr1.get();

  std::vector<SharedPtr<TrackedObject>> vec;
  for (int i = 0; i < 10; i++) {
    vec.push_back(ptr1);
  }

  EXPECT_EQ(ptr1.use_count(), 11);
  EXPECT_EQ(ptr1.get(), raw);
  EXPECT_EQ(ptr1->value, 555);

  vec.clear();
  EXPECT_EQ(ptr1.use_count(), 1);
  EXPECT_EQ(ptr1.get(), raw);
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
