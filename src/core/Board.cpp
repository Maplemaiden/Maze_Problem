#include "core/Board.h"

#include "core/Code.h"

#include <sstream>

namespace mizhen {

Board::Board(int size) : size_(size) {
    if (!isValidBoardSize(size)) {
        throw std::invalid_argument("invalid board size: " + std::to_string(size));
    }
    grid_.assign(size_, std::vector<Cell>(size_, Cell::makeEmpty()));
}

bool Board::inBounds(int row, int col) const {
    return row >= 0 && row < size_ && col >= 0 && col < size_;
}

Cell& Board::at(int row, int col) {
    if (!inBounds(row, col)) {
        throw std::out_of_range("board index out of range");
    }
    return grid_[row][col];
}

const Cell& Board::at(int row, int col) const {
    if (!inBounds(row, col)) {
        throw std::out_of_range("board index out of range");
    }
    return grid_[row][col];
}

void Board::randomFillNeutral() {
    std::random_device rd;
    std::mt19937 rng(rd());
    fillWithRandom(rng);
}

void Board::randomFillNeutral(unsigned seed) {
    std::mt19937 rng(seed);
    fillWithRandom(rng);
}

void Board::fillWithRandom(std::mt19937& rng) {
    for (int r = 0; r < size_; ++r) {
        for (int c = 0; c < size_; ++c) {
            grid_[r][c] = Cell::makeNeutral(Code::random(rng));
        }
    }
}

int Board::neutralCellCount() const {
    int count = 0;
    for (int r = 0; r < size_; ++r) {
        for (int c = 0; c < size_; ++c) {
            if (grid_[r][c].hasNeutralCode()) ++count;
        }
    }
    return count;
}

int Board::emptyCellCount() const {
    int count = 0;
    for (int r = 0; r < size_; ++r) {
        for (int c = 0; c < size_; ++c) {
            if (grid_[r][c].isEmpty()) ++count;
        }
    }
    return count;
}

std::string Board::render() const {
    std::ostringstream oss;
    oss << "   ";
    for (int c = 0; c < size_; ++c) {
        oss << (c % 10) << ' ';
    }
    oss << '\n';

    for (int r = 0; r < size_; ++r) {
        oss << (r % 10) << "  ";
        for (int c = 0; c < size_; ++c) {
            const Cell& cell = grid_[r][c];
            if (cell.isEmpty()) {
                oss << "-- ";
            } else if (cell.hasPiece()) {
                oss << cell.code().toString() << '*';
            } else {
                oss << cell.code().toString() << ' ';
            }
        }
        oss << '\n';
    }
    return oss.str();
}

}  // namespace mizhen
