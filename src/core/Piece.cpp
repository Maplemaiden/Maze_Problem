#include "core/Piece.h"

namespace mizhen {

Piece::Piece(int id, Camp camp, const Code& code, int row, int col)
    : id_(id), camp_(camp), code_(code), row_(row), col_(col) {}

void Piece::setPosition(int row, int col) {
    row_ = row;
    col_ = col;
}

}  // namespace mizhen
