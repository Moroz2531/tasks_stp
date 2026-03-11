#include <gtest/gtest.h>
#include <algorithm>
#include <string>
#include <vector>

#include "sharedptr.hpp"
#include "uniqueptr.hpp"

struct SmartPointers : public testing::Test {
  SharedPtr<std::string> sptr{new std::string("123")};
  UniquePtr<std::string> uptr{new std::string("456")};
};

TEST(uniquePtr, alloc) {
  UniquePtr<std::string> ptr1{new std::string()};
  UniquePtr<int> ptr2{new int()};
  UniquePtr<std::string> ptr3{std::move(ptr1)};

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

  SharedPtr<std::string> ptr3{new std::string()};
  sptr = std::move(ptr3);
  EXPECT_EQ(ptr3.use_count(), 0);
  EXPECT_EQ(sptr.use_count(), 1);
  EXPECT_EQ(v[0].use_count(), 10);
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);

  return RUN_ALL_TESTS();
}
