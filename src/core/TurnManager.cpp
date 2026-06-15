#include "core/TurnManager.h"

namespace mizhen {

TurnManager::TurnManager()
    : currentCamp_(Camp::Player1),
      phase_(TurnPhase::SelectDirection),
      roundIndex_(1),
      mergedThisRound_(false),
      movedInBlankPhase_(false),
      capturesThisRound_(0) {}

void TurnManager::beginRound(Camp camp) {
    currentCamp_ = camp;
    phase_ = TurnPhase::SelectDirection;
    mergedThisRound_ = false;
    movedInBlankPhase_ = false;
    capturesThisRound_ = 0;
}

void TurnManager::setPhase(TurnPhase phase) {
    phase_ = phase;
    if (phase == TurnPhase::BlankSliding) {
        movedInBlankPhase_ = true;
    }
}

void TurnManager::markMerged(bool /*neutral*/, bool capture) {
    mergedThisRound_ = true;
    if (capture) {
        ++capturesThisRound_;
    }
}

void TurnManager::resetRoundFlags() {
    mergedThisRound_ = false;
    movedInBlankPhase_ = false;
    capturesThisRound_ = 0;
}

bool TurnManager::isSkippedTurn() const {
    return !mergedThisRound_;
}

void TurnManager::finishRound(bool /*skipped*/) {
    ++roundIndex_;
    phase_ = TurnPhase::SelectDirection;
    mergedThisRound_ = false;
    movedInBlankPhase_ = false;
    capturesThisRound_ = 0;
}

void TurnManager::restore(Camp camp, TurnPhase phase, int roundIndex) {
    currentCamp_ = camp;
    phase_ = phase;
    roundIndex_ = roundIndex;
    mergedThisRound_ = false;
    movedInBlankPhase_ = false;
    capturesThisRound_ = 0;
}

}  // namespace mizhen
