#pragma once

#include <cmath>
#include <memory>
#include <stdexcept>
#include <vector>

namespace navigator {

struct Point {
  double x, y;

  Point(double x = 0, double y = 0) : x{x}, y{y} {}
};

struct UserData {
  Point pt_;
  int deg_{0};
  bool isRun_{false};

  UserData() = default;
  UserData(const Point& pt) : pt_{pt} {}
};

class IInstruction {
 public:
  virtual void exec(UserData& ud) const noexcept = 0;
};

class Route {
 public:
  using Instruction = std::unique_ptr<IInstruction>;

  Route() = default;
  Route(const Point& pt) : ud_{pt} {}

  void run() noexcept;
  void popInst() noexcept { insts_.pop_back(); };
  void pushInst(Instruction&& inst) { insts_.push_back(std::move(inst)); }

  const UserData& get() const { return ud_; }

 private:
  using Instructions = std::vector<std::unique_ptr<IInstruction>>;

  size_t curInst_{0};
  Instructions insts_;
  UserData ud_;
};

class Start : public IInstruction {
 public:
  Start() = default;

  void exec(UserData& ud) const noexcept override final { ud.isRun_ = true; }
};

class Finish : public IInstruction {
 public:
  Finish() = default;

  void exec(UserData& ud) const noexcept override final { ud.isRun_ = false; }
};

class Turn : public IInstruction {
 public:
  Turn(int deg = 0);

  void exec(UserData& ud) const noexcept override final { ud.deg_ = curDeg_; }

 private:
  int curDeg_;
};

class Ringroad : public IInstruction {
 public:
  Ringroad(int leaveSrc = 1, int numSrc = 1);

  void exec(UserData& ud) const noexcept override final;

 private:
  int leaveSrc_;
  int numSrc_;
};

class Forward : public IInstruction {
 public:
  Forward(double dist = 0) : dist_{dist} {};

  void exec(UserData& ud) const noexcept override final;

 private:
  double dist_;
};

}  // namespace navigator
