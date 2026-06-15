#pragma once

#include "core/Piece.h"

#include <string>
#include <vector>

namespace mizhen {

class Player {
public:
    Player() = default;
    Player(std::string name, Camp camp);

    const std::string& name() const { return name_; }
    Camp camp() const { return camp_; }
    const std::vector<Piece>& pieces() const { return pieces_; }
    std::vector<Piece>& pieces() { return pieces_; }
    int consecutiveSkips() const { return consecutiveSkips_; }

    bool hasPieces() const { return !pieces_.empty(); }
    Piece* findPiece(int id);
    const Piece* findPiece(int id) const;

    bool hasAnyMovable(const class Board& board,
                       const std::vector<Player*>& players) const;

    bool selectInitialPiece(class Board& board, int row, int col, int pieceId);
    void addPiece(Piece piece);
    void removePiece(int pieceId);
    void recordSkip(bool skipped);
    void resetSkips();
    void setName(const std::string& name);
    void setConsecutiveSkips(int count);
    void clearPieces();

private:
    std::string name_;
    Camp camp_ = Camp::Player1;
    std::vector<Piece> pieces_;
    int consecutiveSkips_ = 0;
};

}  // namespace mizhen
