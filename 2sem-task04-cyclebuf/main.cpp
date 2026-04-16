#include <signal.h>
#include <chrono>
#include <format>
#include <iostream>
#include <random>
#include <string>
#include <syncstream>
#include <thread>

#include "ringbuf.hpp"

using namespace std::chrono_literals;

struct Creator {
  ringbuf::Queue<int> q_;

  explicit Creator(size_t capacity) : q_(capacity) {}

  void run(double pub_mean,
           double pub_stddev,
           double sub_mean,
           double sub_stddev) {
    auto publisher = [this](std::stop_token stoken, double m, double s) {
      std::random_device rd{};
      std::mt19937 gen{rd()};
      std::normal_distribution dist(m, s);
      while (!stoken.stop_requested()) {
        int randomInt = dist(gen);
        if (!q_.push(randomInt))
          std::osyncstream(std::cout) << std::format(
              "publisher: [number: {}, size: {}]\n", randomInt, q_.size());
        std::this_thread::sleep_for(std::chrono::milliseconds(randomInt));
      }
      q_.stop();
    };
    auto subscriber = [this](std::stop_token stoken, double m, double s) {
      std::random_device rd{};
      std::mt19937 gen{rd()};
      std::normal_distribution dist(m, s);
      int temp{};
      while (!stoken.stop_requested()) {
        int timeSleep = dist(gen);
        if (!q_.pop(temp))
          std::osyncstream(std::cout) << std::format(
              "subscriber: [number: {}, size: {}]\n", temp, q_.size());
        std::this_thread::sleep_for(std::chrono::milliseconds(timeSleep));
      }
      q_.stop();
    };
    std::jthread pub(publisher, pub_mean, pub_stddev);
    std::jthread sub(subscriber, sub_mean, sub_stddev);
    std::this_thread::sleep_for(10s);
  }
};

int main(int argc, char* argv[]) {
  if (argc != 6) {
    std::cerr << std::format(
        "Usage: {} <buf_cap> <pub_mean> <pub_stddev> <sub_mean> "
        "<sub_stddev>\n",
        argv[0]);
    return -1;
  }

  Creator cr(std::atol(argv[1]));
  cr.run(atof(argv[2]), atof(argv[3]), atof(argv[4]), atof(argv[5]));

  std::cout << "Test completed!\n";

  return 0;
}
