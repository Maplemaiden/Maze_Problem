#pragma once

#include "core/Cell.h"
#include "core/Types.h"

#include <random>
#include <stdexcept>
#include <string>
#include <vector>

namespace mizhen {

class Board {
public:
    explicit Board(int size);

    int size() const { return size_; }
    bool inBounds(int row, int col) const;

    Cell& at(int row, int col);
    const Cell& at(int row, int col) const;

    void randomFillNeutral();
    void randomFillNeutral(unsigned seed);

    int neutralCellCount() const;
    int emptyCellCount() const;
    std::string render() const;

private:
    int size_;
    std::vector<std::vector<Cell>> grid_;

    void fillWithRandom(std::mt19937& rng);
};

}  // namespace mizhen
