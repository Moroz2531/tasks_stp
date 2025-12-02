#include <algorithm>
#include <cmath>
#include <format>
#include <iostream>
#include <memory>
#include <numeric>
#include <vector>

class Expression {
 public:
  virtual double eval() const = 0;
  virtual ~Expression() = default;
};

class Number : public Expression {
  double num;

 public:
  Number(double num) : num{num} {};
  double eval() const override final { return num; }
};

class Invalid : public Expression {
 public:
  double eval() const override final {
    return std::numeric_limits<double>::quiet_NaN();
  }
};

class Operation : public Expression {
 protected:
  std::vector<std::shared_ptr<Expression>> ops;

 public:
  void add_operand(std::shared_ptr<Expression>& e) { ops.push_back(e); };
};

class Add : public Operation {
 public:
  double eval() const override final {
    if (!ops.empty())
      return std::accumulate(ops.cbegin() + 1, ops.cend(), ops[0]->eval(),
                             [](auto acc, auto e) { return acc + e->eval(); });
    return std::numeric_limits<double>::quiet_NaN();
  }
};

class Sub : public Operation {
 public:
  double eval() const override final {
    if (!ops.empty())
      return std::accumulate(ops.cbegin() + 1, ops.cend(), ops[0]->eval(),
                             [](auto acc, auto e) { return acc - e->eval(); });
    return std::numeric_limits<double>::quiet_NaN();
  }
};

class Mul : public Operation {
 public:
  double eval() const override final {
    if (!ops.empty())
      return std::accumulate(ops.cbegin() + 1, ops.cend(), ops[0]->eval(),
                             [](auto acc, auto e) { return acc * e->eval(); });
    return std::numeric_limits<double>::quiet_NaN();
  }
};

class Div : public Operation {
 public:
  double eval() const override final {
    if (!ops.empty())
      return std::accumulate(ops.cbegin() + 1, ops.cend(), ops[0]->eval(),
                             [](auto acc, auto e) { return acc / e->eval(); });
    return std::numeric_limits<double>::quiet_NaN();
  }
};

std::shared_ptr<Expression> parse(std::istream& in) {
  std::string str_es;
  std::vector<int> fold_indices;
  std::vector<std::shared_ptr<Expression>> es;

  while (std::getline(in, str_es)) {
    for (auto it = str_es.cbegin(); it != str_es.cend(); it++) {
      if (std::isspace(*it))
        continue;
      if (*it == '(') {
        it++;
        if (*it == '+') {
          es.push_back(std::make_shared<Add>());
        } else if (*it == '-') {
          es.push_back(std::make_shared<Sub>());
        } else if (*it == '*') {
          es.push_back(std::make_shared<Mul>());
        } else if (*it == '/') {
          es.push_back(std::make_shared<Div>());
        } else {
          return std::make_shared<Invalid>();
        }
        fold_indices.push_back(es.size());
      } else if (fold_indices.empty()) {
        return std::make_shared<Invalid>();
      } else if (*it == ')') {
        auto op =
            std::dynamic_pointer_cast<Operation>(es[fold_indices.back() - 1]);
        auto pos = std::min(es.cbegin() + fold_indices.back(), es.cend());
        std::for_each(pos, es.cend(), [&](auto e) { op->add_operand(e); });
        es.erase(pos, es.cend());
        fold_indices.pop_back();
      } else if (std::isdigit(*it)) {
        auto end_it = std::find_if_not(it + 1, str_es.cend(), [](auto c) {
          return std::isdigit(c) || c == '.';
        });
        es.push_back(std::make_shared<Number>(std::stod(str_es.substr(
            std::distance(str_es.cbegin(), it), std::distance(it, end_it)))));
        it = end_it - 1;
      } else
        return std::make_shared<Invalid>();
    }
  }
  return es.size() == 1 ? es[0] : std::make_shared<Invalid>();
}

int main() {
  auto es = parse(std::cin);

  std::cout << std::format("{:.4f}\n", es->eval());
  return 0;
}
