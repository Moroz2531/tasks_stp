#include "instructions.hpp"

using namespace navigator;

void Route::run() noexcept {
  try {
    insts_.at(curInst_)->exec(ud_);
    curInst_ = (curInst_ + 1) % insts_.size();
  } catch (const std::exception& e) {
  }
}

Turn::Turn(int deg) : curDeg_{deg % 360} {
  if (curDeg_ < 0)
    throw std::invalid_argument("Incorrect radians.");
}

Ringroad::Ringroad(int leaveSrc, int numSrc)
    : leaveSrc_{leaveSrc}, numSrc_{numSrc} {
  if (numSrc <= 0 || leaveSrc > numSrc)
    throw std::logic_error("Incorrect ringroad.");
}

void Ringroad::exec(UserData& ud) const noexcept {
  ud.deg_ = (180 + ud.deg_ + leaveSrc_ * (360 / numSrc_)) % 360;
}

void Forward::exec(UserData& ud) const noexcept {
  double rad = ud.deg_ * M_PI / 180;
  ud.pt_.x += dist_ * std::cos(rad);
  ud.pt_.y += dist_ * std::sin(rad);
}
