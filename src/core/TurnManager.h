#pragma once

#include "core/MoveTypes.h"
#include "core/Types.h"

namespace mizhen {

class TurnManager {
public:
    TurnManager();

    Camp currentCamp() const { return currentCamp_; }
    TurnPhase phase() const { return phase_; }
    int roundIndex() const { return roundIndex_; }
    bool mergedThisRound() const { return mergedThisRound_; }
    int capturesThisRound() const { return capturesThisRound_; }

    void beginRound(Camp camp);
    void setPhase(TurnPhase phase);
    void markMerged(bool neutral, bool capture);
    void resetRoundFlags();

    bool isSkippedTurn() const;
    void finishRound(bool skipped);

    void restore(Camp camp, TurnPhase phase, int roundIndex);

private:
    Camp currentCamp_;
    TurnPhase phase_;
    int roundIndex_;
    bool mergedThisRound_;
    bool movedInBlankPhase_;
    int capturesThisRound_;
};

}  // namespace mizhen
