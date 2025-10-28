#include "Board.hpp"

Cell::Cell()
    : is_opened_(false), has_flag_(false), has_mine_(false), mines_count_(0) {}

Board::Board(int rows, int cols, const std::vector<Coord>& mines) {
  rows_ = rows;
  cols_ = cols;
  mines_count_ = mines.size();
  cells_open_count_ = 0;
  cells_.resize(rows * cols);

  for (const auto& [row, col] : mines) {
    try {
      auto& cell = cells_.at(transformCoord(row, col));
      cell.has_mine_ = true;
    } catch (const std::exception& e) {
      throw "Mine is out of coordinates!";
    }
  }
}

void Board::open(int row, int col) {
  if (row < 0 || row >= rows_ || col < 0 || col >= cols_)
    return;

  auto& cell = cells_.at(transformCoord(row, col));

  if (cell.is_opened_ || cell.has_flag_)
    return;

  cell.is_opened_ = true;
  cells_open_count_++;

  if (cell.has_mine_)
    throw "You lose!";

  std::vector<std::pair<int, int>> coords{
      {row - 1, col},     {row + 1, col},     {row, col - 1},
      {row, col + 1},     {row + 1, col + 1}, {row - 1, col - 1},
      {row - 1, col + 1}, {row + 1, col - 1}};

  for (const auto& [row, col] : coords) {
    try {
      if (row < 0 || col < 0)
        continue;
      const auto& neighb = cells_.at(transformCoord(row, col));
      cell.mines_count_ += neighb.has_mine_;
    } catch (const std::exception& e) {
    }
  }
  if (cells_open_count_ + mines_count_ == cells_.size())
    throw "You win!";
  if (cell.mines_count_)
    return;

  for (const auto& [row, col] : coords)
    open(row, col);
}

void Board::setFlag(int row, int col) {
  try {
    if (row < 0 || col < 0)
      throw "row or col is not be negative!";

    auto& cell = cells_.at(transformCoord(row, col));
    cell.has_flag_ ^= true;
    cell.is_opened_ ^= true;
  } catch (const std::exception& e) {
    std::cout << "You is out of coordinates!\n";
  } catch (const char* e) {
    std::cout << e << '\n';
  }
}

void Board::print(std::ostream& os) const {
  auto it = cells_.cbegin();

  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++, it++) {
      if (it->is_opened_) {
        if (it->mines_count_)
          os << it->mines_count_;
        else if (it->has_mine_)
          os << '*';
        else if (it->has_flag_)
          os << 'F';
        else
          os << '.';
      } else
        os << '#';
    }
    os << '\n';
  }
}

size_t Board::transformCoord(int row, int col) const {
  return row * cols_ + col;
}
