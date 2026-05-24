#pragma once

#include "core/Code.h"
#include "core/Types.h"

namespace mizhen {

class Piece {
public:
    Piece() = default;
    Piece(int id, Camp camp, const Code& code, int row, int col);

    int id() const { return id_; }
    Camp camp() const { return camp_; }
    const Code& code() const { return code_; }
    int row() const { return row_; }
    int col() const { return col_; }

    void setCode(const Code& code) { code_ = code; }
    void setPosition(int row, int col);

private:
    int id_ = -1;
    Camp camp_ = Camp::Player1;
    Code code_;
    int row_ = 0;
    int col_ = 0;
};

}  // namespace mizhen
