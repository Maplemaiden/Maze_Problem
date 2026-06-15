#include "core/Board.h"

#include "core/Code.h"
#include "core/Player.h"

#include <algorithm>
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

void Board::reset(int size) {
    if (!isValidBoardSize(size)) {
        throw std::invalid_argument("invalid board size: " + std::to_string(size));
    }
    size_ = size;
    grid_.assign(size_, std::vector<Cell>(size_, Cell::makeEmpty()));
}

void Board::placePiece(const Piece& piece) {
    at(piece.row(), piece.col()).setPiece(piece.id(), piece.code());
}

void Board::setEmpty(int row, int col) {
    at(row, col).setEmpty();
}

Camp Board::campOfPiece(int pieceId, const std::vector<Player*>& players) const {
    for (const Player* player : players) {
        if (player && player->findPiece(pieceId)) {
            return player->camp();
        }
    }
    return Camp::Neutral;
}

Camp Board::campOfPiece(int pieceId, const std::vector<const Player*>& players) const {
    for (const Player* player : players) {
        if (player && player->findPiece(pieceId)) {
            return player->camp();
        }
    }
    return Camp::Neutral;
}

bool Board::isBlockedByFriendly(const Cell& target, Camp camp,
                                const std::vector<Player*>& players) const {
    if (!target.hasPiece()) return false;
    return campOfPiece(target.pieceId(), players) == camp;
}

bool Board::canMergeWith(const Piece& piece, const Cell& target, Camp camp,
                         const std::vector<Player*>& players) const {
    if (target.hasNeutralCode()) {
        return Code::canMerge(piece.code(), target.code());
    }
    if (target.hasPiece()) {
        if (isBlockedByFriendly(target, camp, players)) return false;
        return Code::canMerge(piece.code(), target.code());
    }
    return false;
}

SlideResult Board::performMerge(Piece& piece, int fromRow, int fromCol, int targetRow,
                                int targetCol, Camp camp, const std::vector<Player*>& players) {
    SlideResult result;
    result.moved = true;
    result.merged = true;

    Cell& target = at(targetRow, targetCol);
    const Code merged = Code::merge(piece.code(), target.code());
    piece.setCode(merged);

    if (target.hasNeutralCode()) {
        result.mergedNeutral = true;
    } else if (target.hasPiece()) {
        const int enemyId = target.pieceId();
        if (campOfPiece(enemyId, players) != camp) {
            result.capturedEnemy = true;
            result.capturedPieceId = enemyId;
            for (Player* player : players) {
                if (player && player->camp() != camp) {
                    player->removePiece(enemyId);
                }
            }
        }
    }

    setEmpty(fromRow, fromCol);
    piece.setCode(merged);
    piece.setPosition(targetRow, targetCol);
    at(targetRow, targetCol).setPiece(piece.id(), merged);
    return result;
}

SlideResult Board::trySlide(Piece& piece, Direction dir, bool allowMerge, Camp camp,
                            const std::vector<Player*>& players) {
    SlideResult result;
    const DirectionDelta delta = directionDelta(dir);
    const int startRow = piece.row();
    const int startCol = piece.col();

    int nextRow = startRow + delta.dr;
    int nextCol = startCol + delta.dc;
    if (!inBounds(nextRow, nextCol)) {
        return result;
    }

    const Cell& first = at(nextRow, nextCol);
    if (isBlockedByFriendly(first, camp, players)) {
        return result;
    }

    if (!first.isEmpty()) {
        if (allowMerge && canMergeWith(piece, first, camp, players)) {
            return performMerge(piece, startRow, startCol, nextRow, nextCol, camp, players);
        }
        return result;
    }

    setEmpty(startRow, startCol);

    int stopRow = nextRow;
    int stopCol = nextCol;
    while (true) {
        const int aheadRow = stopRow + delta.dr;
        const int aheadCol = stopCol + delta.dc;
        if (!inBounds(aheadRow, aheadCol)) break;

        const Cell& ahead = at(aheadRow, aheadCol);
        if (isBlockedByFriendly(ahead, camp, players)) break;

        if (ahead.isEmpty()) {
            stopRow = aheadRow;
            stopCol = aheadCol;
            continue;
        }

        if (allowMerge && canMergeWith(piece, ahead, camp, players)) {
            piece.setPosition(stopRow, stopCol);
            placePiece(piece);
            return performMerge(piece, stopRow, stopCol, aheadRow, aheadCol, camp, players);
        }
        break;
    }

    piece.setPosition(stopRow, stopCol);
    placePiece(piece);
    result.moved = true;
    result.endedOnBlank = true;
    return result;
}

bool Board::canPieceMoveInDirection(const Piece& piece, Direction dir, bool allowMerge, Camp camp,
                                    const std::vector<const Player*>& players) const {
    const DirectionDelta delta = directionDelta(dir);
    const int nextRow = piece.row() + delta.dr;
    const int nextCol = piece.col() + delta.dc;
    if (!inBounds(nextRow, nextCol)) return false;

    const Cell& cell = at(nextRow, nextCol);
    if (cell.isEmpty()) return true;
    if (cell.hasPiece() && campOfPiece(cell.pieceId(), players) == camp) return false;
    if (allowMerge) {
        if (cell.hasNeutralCode() && Code::canMerge(piece.code(), cell.code())) return true;
        if (cell.hasPiece() && Code::canMerge(piece.code(), cell.code())) return true;
    }
    return false;
}

bool Board::canPieceMoveInDirection(const Piece& piece, Direction dir, bool allowMerge, Camp camp,
                                    const std::vector<Player*>& players) const {
    const DirectionDelta delta = directionDelta(dir);
    const int nextRow = piece.row() + delta.dr;
    const int nextCol = piece.col() + delta.dc;
    if (!inBounds(nextRow, nextCol)) return false;

    const Cell& cell = at(nextRow, nextCol);
    if (cell.isEmpty()) return true;
    if (isBlockedByFriendly(cell, camp, players)) return false;
    if (allowMerge && canMergeWith(piece, cell, camp, players)) return true;
    return false;
}

bool Board::canPieceMove(const Piece& piece, bool allowMerge, Camp camp,
                         const std::vector<Player*>& players) const {
    for (Direction dir : {Direction::Up, Direction::Down, Direction::Left, Direction::Right}) {
        const DirectionDelta delta = directionDelta(dir);
        const int nextRow = piece.row() + delta.dr;
        const int nextCol = piece.col() + delta.dc;
        if (!inBounds(nextRow, nextCol)) continue;

        const Cell& cell = at(nextRow, nextCol);
        if (cell.isEmpty()) return true;
        if (isBlockedByFriendly(cell, camp, players)) continue;
        if (allowMerge && canMergeWith(piece, cell, camp, players)) return true;
        if (!allowMerge) continue;
    }
    return false;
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
    return render({});
}

namespace {

std::string padCellLabel(int value) {
    std::string label = std::to_string(value);
    while (label.size() < 3) {
        label += ' ';
    }
    return label;
}

}  // namespace

std::string Board::render(const std::vector<const Player*>& players) const {
    std::ostringstream oss;
    oss << "   ";
    for (int c = 0; c < size_; ++c) {
        oss << padCellLabel(c);
    }
    oss << '\n';

    for (int r = 0; r < size_; ++r) {
        oss << padCellLabel(r);
        for (int c = 0; c < size_; ++c) {
            const Cell& cell = grid_[r][c];
            if (cell.isEmpty()) {
                oss << "-- ";
            } else if (cell.hasPiece()) {
                const Camp camp = campOfPiece(cell.pieceId(), players);
                const char mark = (camp == Camp::Player2) ? '#' : '*';
                oss << cell.code().toString() << mark;
            } else {
                oss << cell.code().toString() << ' ';
            }
        }
        oss << '\n';
    }
    return oss.str();
}

}  // namespace mizhen
