#include "instructions-c.h"
#include "instructions.hpp"

struct data {
  navigator::UserData d;
};

struct point {
  navigator::Point p;

  point() = default;
  point(double x, double y) : p{x, y} {}
};

struct route {
  navigator::Route r;

  route() = default;
  route(const navigator::Point& pt) : r{pt} {}
};

struct instruction {
  std::unique_ptr<navigator::IInstruction> inst;
};

Route* route_new() {
  return new (std::nothrow) Route();
}

Route* route_new_set(Point* p) {
  return new (std::nothrow) Route((p->p));
}

void route_delete(Route* r) {
  delete r;
}

void route_run(Route* r) {
  r->r.run();
}

void route_pop_inst(Route* r) {
  r->r.popInst();
}

void route_push_inst(Route* r, Instruction* inst) {
  r->r.pushInst(std::move(inst->inst));
  inst_delete(inst);
}

const Data* route_get_data(const Route* r) {
  return (const Data*)(&r->r.get());
}

Instruction* inst_start_new() {
  try {
    auto start = std::make_unique<navigator::Start>();
    return new Instruction(std::move(start));
  } catch (const std::exception& e) {
  }
  return nullptr;
}

Instruction* inst_finish_new() {
  try {
    auto finish = std::make_unique<navigator::Finish>();
    return new Instruction(std::move(finish));
  } catch (const std::exception& e) {
  }
  return nullptr;
}

Instruction* inst_turn_new(int deg) {
  try {
    auto turn = std::make_unique<navigator::Turn>(deg);
    return new Instruction(std::move(turn));
  } catch (const std::exception& e) {
  }
  return nullptr;
}

Instruction* inst_ringroad_new(int leaveSrc, int numSrc) {
  try {
    auto ringroad = std::make_unique<navigator::Ringroad>(leaveSrc, numSrc);
    return new Instruction(std::move(ringroad));
  } catch (const std::exception& e) {
  }
  return nullptr;
}

Instruction* inst_forward_new(double dist) {
  try {
    auto forward = std::make_unique<navigator::Forward>(dist);
    return new Instruction(std::move(forward));
  } catch (const std::exception& e) {
  }
  return nullptr;
}

void inst_delete(Instruction* inst) {
  delete inst;
}

Data* data_new() {
  return new (std::nothrow) Data();
}

void data_delete(Data* d) {
  delete d;
}

const Point* data_get_coord(const Data* d) {
  return (const Point*)(&d->d.pt_);
}

int data_get_deg(const Data* d) {
  return d->d.deg_;
}

int data_check_run(const Data* d) {
  return d->d.isRun_;
}

Point* point_new() {
  return new (std::nothrow) Point();
}

Point* point_new_set(double x, double y) {
  return new (std::nothrow) Point(x, y);
}

void point_delete(Point* p) {
  delete p;
}

void point_set_x_y(Point* p, double x, double y) {
  p->p.x = x;
  p->p.y = y;
}

double point_get_x(const Point* p) {
  return p->p.x;
}

double point_get_y(const Point* p) {
  return p->p.y;
}
