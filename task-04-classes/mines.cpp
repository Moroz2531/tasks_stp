#include <cstring>

#include "Board.hpp"

int main(void) {
  int rows, cols, mines_count;
  std::vector<Coord> mines_coords;

  std::cin >> rows >> cols >> mines_count;

  if (rows < 0 || cols < 0 || mines_count < 0) {
    std::cerr << "Numbers cannot be negative!\n";
    return -1;
  }
  for (int i = 0, x, y; i < mines_count; i++) {
    std::cin >> x >> y;
    mines_coords.push_back({x, y});
  }
  try {
    Board board(rows, cols, mines_coords);
    std::string cmd;
    int row, col;

    board.print(std::cout);
    while (1) {
      try {
        std::cin >> cmd;
        if (cmd == "exit")
          break;
        else if (cmd == "open" || cmd == "flag") {
          std::cin >> row >> col;
          if (cmd == "open")
            board.open(row, col);
          else
            board.setFlag(row, col);
          board.print(std::cout);
        } else {
          std::cerr << "Unknown command!\n";
        }
      } catch (const char* e) {
        board.print(std::cout);
        std::cerr << e << '\n';
        if (std::strcmp(e, "You lose!") == 0)
          return -1;
        break;
      }
    }
  } catch (const char* e) {
    std::cerr << e << '\n';
    return -1;
  }
  return 0;
}
