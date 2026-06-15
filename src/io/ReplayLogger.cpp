#include "io/ReplayLogger.h"

namespace mizhen {

ReplayLogger::ReplayLogger(std::string path) : file_(path, std::ios::app) {}

void ReplayLogger::logDirection(int round, Camp camp, Direction dir) {
    if (!file_.is_open()) return;
    const char* campName = (camp == Camp::Player1) ? "P1" : "P2";
    file_ << round << ',' << campName << ",DIR," << directionName(dir) << '\n';
}

void ReplayLogger::logBlankStop(int round, Camp camp) {
    if (!file_.is_open()) return;
    const char* campName = (camp == Camp::Player1) ? "P1" : "P2";
    file_ << round << ',' << campName << ",BLANK_STOP\n";
}

}  // namespace mizhen
