#include <gtest/gtest.h>
#include <cstring>

#include "String.hpp"

struct DefaultString : public testing::Test {
  String str;
};

struct ConstCharString : public testing::Test {
  String str{"Hello, World!"};
};

TEST_F(DefaultString, c_str) {
  EXPECT_STREQ(str.c_str(), "");
}

TEST_F(DefaultString, size) {
  EXPECT_EQ(str.size(), 0);
}

TEST_F(DefaultString, capacity) {
  EXPECT_EQ(str.capacity(), 15);
}

TEST_F(DefaultString, at) {
  for (int i = -1; i <= 1; i++)
    EXPECT_THROW(str.at(i), std::out_of_range);
}

TEST_F(ConstCharString, c_str) {
  EXPECT_STREQ(str.c_str(), "Hello, World!");
}

TEST_F(ConstCharString, size) {
  EXPECT_EQ(str.size(), strlen("Hello, World!"));
}

TEST_F(ConstCharString, capacity) {
  EXPECT_EQ(str.capacity(), sizeof("Hello, World!"));
}

TEST_F(ConstCharString, at) {
  const char* str_temp = str.c_str();
  size_t i = 0;

  for (; i < str.size(); i++) {
    EXPECT_NO_THROW(str.at(i));
    EXPECT_EQ(str.at(i), str_temp[i]);
  }
  EXPECT_THROW(str.at(static_cast<size_t>(-1)), std::out_of_range);
  EXPECT_THROW(str.at(i), std::out_of_range);
}

TEST_F(ConstCharString, at_const) {
  EXPECT_NO_THROW(str.at(str.size() - 1));
  auto& c = str.at(str.size() - 1);
  c = 'X';
  EXPECT_EQ(str.at(str.size() - 1), 'X');
}

TEST_F(ConstCharString, CopyConstructor) {
  String str2{str};

  EXPECT_STREQ(str2.c_str(), str.c_str());
  EXPECT_EQ(str2.size(), str.size());
  EXPECT_EQ(str2.capacity(), str.capacity());
}

TEST_F(ConstCharString, CopyAssignment) {
  String str1;

  str1 = str;

  EXPECT_STREQ(str1.c_str(), str.c_str());
  EXPECT_EQ(str1.size(), str.size());
  EXPECT_EQ(str1.capacity(), str.capacity());
}

TEST_F(ConstCharString, MoveAssigment) {
  {
    String str1{"My name is Denis!"};
    str = std::move(str1);
  }
  EXPECT_STREQ(str.c_str(), "My name is Denis!");
  EXPECT_EQ(str.size(), strlen("My name is Denis!"));
}

TEST(String, MoveConstructor) {
  String str1{"I want to test this!"};
  String str2{std::move(str1)};

  EXPECT_STREQ(str2.c_str(), "I want to test this!");
  EXPECT_EQ(str2.size(), strlen("I want to test this!"));
  EXPECT_EQ(str2.capacity(), sizeof("I want to test this!"));
  EXPECT_EQ(str1.size(), 0);
  EXPECT_EQ(str1.capacity(), 0);
  EXPECT_STREQ(str1.c_str(), nullptr);
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);

  return RUN_ALL_TESTS();
}