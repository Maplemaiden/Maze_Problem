#include "core/Player.h"

#include "core/Board.h"

#include <algorithm>
#include <stdexcept>

namespace mizhen {

Player::Player(std::string name, Camp camp) : name_(std::move(name)), camp_(camp) {}

Piece* Player::findPiece(int id) {
    for (Piece& piece : pieces_) {
        if (piece.id() == id) return &piece;
    }
    return nullptr;
}

const Piece* Player::findPiece(int id) const {
    for (const Piece& piece : pieces_) {
        if (piece.id() == id) return &piece;
    }
    return nullptr;
}

bool Player::selectInitialPiece(Board& board, int row, int col, int pieceId) {
    if (!board.inBounds(row, col)) return false;
    Cell& cell = board.at(row, col);
    if (!cell.hasNeutralCode()) return false;

    for (const Piece& existing : pieces_) {
        if (existing.row() == row && existing.col() == col) return false;
    }

    const Code code = cell.code();
    pieces_.emplace_back(pieceId, camp_, code, row, col);
    board.placePiece(pieces_.back());
    return true;
}

void Player::addPiece(Piece piece) {
    pieces_.push_back(std::move(piece));
}

void Player::removePiece(int pieceId) {
    pieces_.erase(
        std::remove_if(pieces_.begin(), pieces_.end(),
                       [pieceId](const Piece& p) { return p.id() == pieceId; }),
        pieces_.end());
}

bool Player::hasAnyMovable(const Board& board, const std::vector<Player*>& players) const {
    const bool allowMerge = true;
    for (const Piece& piece : pieces_) {
        if (board.canPieceMove(piece, allowMerge, camp_, players)) return true;
        if (board.canPieceMove(piece, false, camp_, players)) return true;
    }
    return false;
}

void Player::recordSkip(bool skipped) {
    if (skipped) {
        ++consecutiveSkips_;
    } else {
        consecutiveSkips_ = 0;
    }
}

void Player::resetSkips() {
    consecutiveSkips_ = 0;
}

void Player::setName(const std::string& name) {
    name_ = name;
}

void Player::setConsecutiveSkips(int count) {
    consecutiveSkips_ = count;
}

void Player::clearPieces() {
    pieces_.clear();
}

}  // namespace mizhen
