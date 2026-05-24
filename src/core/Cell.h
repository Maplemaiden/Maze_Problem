#pragma once

#include "core/Code.h"
#include "core/Types.h"

namespace mizhen {

class Cell {
public:
    Cell();

    static Cell makeNeutral(const Code& code);
    static Cell makeEmpty();
    static Cell makePiece(int pieceId, const Code& code);

    CellType type() const { return type_; }
    const Code& code() const { return code_; }
    int pieceId() const { return pieceId_; }

    bool isEmpty() const { return type_ == CellType::Empty; }
    bool hasPiece() const { return type_ == CellType::Piece; }
    bool hasNeutralCode() const { return type_ == CellType::NeutralCode; }

    void setNeutral(const Code& code);
    void setEmpty();
    void setPiece(int pieceId, const Code& code);

private:
    CellType type_;
    Code code_;
    int pieceId_;
};

}  // namespace mizhen
