#include <gtest/gtest.h>

#include "time.hpp"

using namespace myTime;
using namespace myTime::literals;

struct TimeTest : public testing::Test {
  Time<short> t_short{20};
  Time<int> t_int{20};
  Time<long> t_long{20};
  Time<long long> t_long_long{20};
  Time<uint16_t> t_uint16{20};
  Time<uint32_t> t_uint32{20};
  Time<u_int64_t> t_uint64{20};

  TimeSpan<short> ts_short{5};
  TimeSpan<int> ts_int{5};
  TimeSpan<long> ts_long{5};
  TimeSpan<long long> ts_long_long{5};
  TimeSpan<uint16_t> ts_uint16{5};
  TimeSpan<uint32_t> ts_uint32{5};
  TimeSpan<u_int64_t> ts_uint64{5};
};

TEST_F(TimeTest, operator_plus) {
  t_short += static_cast<TimeSpan<short>>(20);
  t_int += static_cast<TimeSpan<int>>(20);
  t_long += static_cast<TimeSpan<long>>(20);
  t_long_long += static_cast<TimeSpan<long long>>(20);
  t_uint16 += static_cast<TimeSpan<uint16_t>>(20);
  t_uint32 += static_cast<TimeSpan<uint32_t>>(20);
  t_uint64 += static_cast<TimeSpan<uint64_t>>(20);

  Time<short> temp_short{20};

  EXPECT_EQ(t_short, 40);
  EXPECT_EQ(t_int, 40);
  EXPECT_EQ(t_long, 40);
  EXPECT_EQ(t_long_long, 40);
  EXPECT_EQ(t_uint16, 40);
  EXPECT_EQ(t_uint32, 40);
  EXPECT_EQ(t_uint64, 40);
  EXPECT_EQ(t_short + temp_short, 60);

  ts_short += static_cast<TimeSpan<short>>(20);
  ts_int += static_cast<TimeSpan<int>>(20);
  ts_long += static_cast<TimeSpan<long>>(20);
  ts_long_long += static_cast<TimeSpan<long long>>(20);
  ts_uint16 += static_cast<TimeSpan<uint16_t>>(20);
  ts_uint32 += static_cast<TimeSpan<uint32_t>>(20);
  ts_uint64 += static_cast<TimeSpan<uint64_t>>(20);

  TimeSpan<short> temp_ts_short{20};

  EXPECT_EQ(ts_short, 25);
  EXPECT_EQ(ts_int, 25);
  EXPECT_EQ(ts_long, 25);
  EXPECT_EQ(ts_long_long, 25);
  EXPECT_EQ(ts_uint16, 25);
  EXPECT_EQ(ts_uint32, 25);
  EXPECT_EQ(ts_uint64, 25);
  EXPECT_EQ(ts_short + temp_ts_short, 45);
}

TEST_F(TimeTest, operator_minus) {
  t_short -= static_cast<TimeSpan<short>>(5);
  t_int -= static_cast<TimeSpan<int>>(5);
  t_long -= static_cast<TimeSpan<long>>(5);
  t_long_long -= static_cast<TimeSpan<long long>>(5);
  t_uint16 -= static_cast<TimeSpan<uint16_t>>(5);
  t_uint32 -= static_cast<TimeSpan<uint32_t>>(5);
  t_uint64 -= static_cast<TimeSpan<uint64_t>>(5);

  Time<short> temp_short{20};

  EXPECT_EQ(t_short, 15);
  EXPECT_EQ(t_int, 15);
  EXPECT_EQ(t_long, 15);
  EXPECT_EQ(t_long_long, 15);
  EXPECT_EQ(t_uint16, 15);
  EXPECT_EQ(t_uint32, 15);
  EXPECT_EQ(t_uint64, 15);
  EXPECT_EQ(temp_short - t_short, 5);

  ts_short -= static_cast<TimeSpan<short>>(5);
  ts_int -= static_cast<TimeSpan<int>>(5);
  ts_long -= static_cast<TimeSpan<long>>(5);
  ts_long_long -= static_cast<TimeSpan<long long>>(5);
  ts_uint16 -= static_cast<TimeSpan<uint16_t>>(5);
  ts_uint32 -= static_cast<TimeSpan<uint32_t>>(5);
  ts_uint64 -= static_cast<TimeSpan<uint64_t>>(5);

  TimeSpan<short> temp_ts_short{20};

  EXPECT_EQ(ts_short, 0);
  EXPECT_EQ(ts_int, 0);
  EXPECT_EQ(ts_long, 0);
  EXPECT_EQ(ts_long_long, 0);
  EXPECT_EQ(ts_uint16, 0);
  EXPECT_EQ(ts_uint32, 0);
  EXPECT_EQ(ts_uint64, 0);
  ts_short = static_cast<TimeSpan<short>>(20);
  EXPECT_EQ(temp_ts_short - ts_short, 0);
}

TEST_F(TimeTest, output) {
  testing::internal::CaptureStdout();

  t_int = {2, 20, 57, 59};

  std::cout << t_short << t_int << t_long << t_long_long << t_uint16 << t_uint32
            << t_uint64 << '\n';

  std::string output = testing::internal::GetCapturedStdout();

  EXPECT_EQ(output,
            "00d 00h 00m 20s02d 20h 57m 59s00d 00h 00m 20s00d 00h 00m 20s00d "
            "00h 00m 20s00d 00h 00m 20s00d 00h 00m 20s\n");
}

TEST_F(TimeTest, literals) {
  testing::internal::CaptureStdout();

  std::cout << (20_d + 5_s) << (50_m + 1_d) << (27_s + 17_h) << 3_h << '\n';

  std::string output = testing::internal::GetCapturedStdout();

  EXPECT_EQ(output,
            "20d 00h 00m 05s01d 00h 50m 00s00d 17h 00m 27s00d 03h 00m 00s\n");
}

TEST_F(TimeTest, compare) {
  EXPECT_EQ(((t_short <=> t_int) == 0), 1);
  EXPECT_EQ(((t_short + 20_s <=> t_int) > 0), 1);
  EXPECT_EQ(((t_short <=> t_int + 20_s) < 0), 1);

  TimeSpan<unsigned long long> t1, t2;

  EXPECT_EQ((t1 <=> t2) == 0, 1);
  EXPECT_EQ((t1 + 20_s + 3_d <=> t2) > 0, 1);
  EXPECT_EQ((t1 <=> t2 + 20_d + 5_m) < 0, 1);
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);

  return RUN_ALL_TESTS();
}