#pragma once

#include "core/Cell.h"
#include "core/MoveTypes.h"
#include "core/Piece.h"
#include "core/Types.h"

#include <random>
#include <stdexcept>
#include <string>
#include <vector>

namespace mizhen {

class Player;

class Board {
public:
    explicit Board(int size);

    int size() const { return size_; }
    bool inBounds(int row, int col) const;

    Cell& at(int row, int col);
    const Cell& at(int row, int col) const;

    void randomFillNeutral();
    void randomFillNeutral(unsigned seed);
    void reset(int size);

    void placePiece(const Piece& piece);
    void setEmpty(int row, int col);

    bool canPieceMove(const Piece& piece, bool allowMerge, Camp camp,
                      const std::vector<Player*>& players) const;
    bool canPieceMoveInDirection(const Piece& piece, Direction dir, bool allowMerge, Camp camp,
                                 const std::vector<Player*>& players) const;
    bool canPieceMoveInDirection(const Piece& piece, Direction dir, bool allowMerge, Camp camp,
                                 const std::vector<const Player*>& players) const;
    SlideResult trySlide(Piece& piece, Direction dir, bool allowMerge, Camp camp,
                         const std::vector<Player*>& players);

    int neutralCellCount() const;
    int emptyCellCount() const;
    std::string render(const std::vector<const Player*>& players) const;
    std::string render() const;

private:
    int size_;
    std::vector<std::vector<Cell>> grid_;

    void fillWithRandom(std::mt19937& rng);
    Camp campOfPiece(int pieceId, const std::vector<Player*>& players) const;
    Camp campOfPiece(int pieceId, const std::vector<const Player*>& players) const;
    bool canMergeWith(const Piece& piece, const Cell& target, Camp camp,
                      const std::vector<Player*>& players) const;
    bool isBlockedByFriendly(const Cell& target, Camp camp,
                             const std::vector<Player*>& players) const;
    SlideResult performMerge(Piece& piece, int fromRow, int fromCol, int targetRow,
                             int targetCol, Camp camp, const std::vector<Player*>& players);
};

}  // namespace mizhen
