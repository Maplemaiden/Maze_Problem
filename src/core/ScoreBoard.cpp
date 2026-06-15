#include "core/ScoreBoard.h"

namespace mizhen {

int ScoreBoard::campIndex(Camp camp) {
    return camp == Camp::Player1 ? 0 : 1;
}

int ScoreBoard::score(Camp camp) const {
    return scores_[campIndex(camp)];
}

void ScoreBoard::reset() {
    scores_[0] = 0;
    scores_[1] = 0;
}

void ScoreBoard::addMergeNeutral(Camp camp) {
    scores_[campIndex(camp)] += 1;
}

void ScoreBoard::addCapture(Camp camp) {
    scores_[campIndex(camp)] += 1;
}

void ScoreBoard::applyRoundBonuses(Camp camp, int capturesThisRound) {
    if (capturesThisRound >= 5) {
        scores_[campIndex(camp)] += 10;
    } else if (capturesThisRound >= 3) {
        scores_[campIndex(camp)] += 5;
    }
}

void ScoreBoard::applyAnnihilationBonus(Camp camp) {
    scores_[campIndex(camp)] += 20;
}

void ScoreBoard::setScores(int score1, int score2) {
    scores_[0] = score1;
    scores_[1] = score2;
}

}  // namespace mizhen
