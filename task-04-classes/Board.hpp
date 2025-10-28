#ifndef _BOARD_HPP_
#define _BOARD_HPP_

#include <cstdlib>
#include <iostream>
#include <vector>

struct Coord {
  int row, col;
};

class Cell {
  friend class Board;

  bool is_opened_;
  bool has_flag_;
  bool has_mine_;
  size_t mines_count_;

 public:
  Cell();
};

class Board {
  int rows_, cols_;
  size_t mines_count_;
  size_t cells_open_count_;
  std::vector<Cell> cells_;

 public:
  Board(int rows, int cols, const std::vector<Coord>& mines);
  void open(int row, int col);
  void setFlag(int row, int col);
  void print(std::ostream& os) const;

 private:
  size_t transformCoord(int row, int col) const;
};

#endif
