#pragma once

#include "core/MoveTypes.h"
#include "core/Types.h"

#include <fstream>
#include <string>

namespace mizhen {

class ReplayLogger {
public:
    explicit ReplayLogger(std::string path);

    bool isOpen() const { return file_.is_open(); }
    void logDirection(int round, Camp camp, Direction dir);
    void logBlankStop(int round, Camp camp);

private:
    std::ofstream file_;
};

}  // namespace mizhen
