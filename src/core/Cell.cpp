#include "core/Cell.h"

namespace mizhen {

Cell::Cell() : type_(CellType::Empty), pieceId_(-1) {}

Cell Cell::makeNeutral(const Code& code) {
    Cell cell;
    cell.type_ = CellType::NeutralCode;
    cell.code_ = code;
    cell.pieceId_ = -1;
    return cell;
}

Cell Cell::makeEmpty() {
    return Cell();
}

Cell Cell::makePiece(int pieceId, const Code& code) {
    Cell cell;
    cell.type_ = CellType::Piece;
    cell.code_ = code;
    cell.pieceId_ = pieceId;
    return cell;
}

void Cell::setNeutral(const Code& code) {
    type_ = CellType::NeutralCode;
    code_ = code;
    pieceId_ = -1;
}

void Cell::setEmpty() {
    type_ = CellType::Empty;
    pieceId_ = -1;
}

void Cell::setPiece(int pieceId, const Code& code) {
    type_ = CellType::Piece;
    code_ = code;
    pieceId_ = pieceId;
}

}  // namespace mizhen
