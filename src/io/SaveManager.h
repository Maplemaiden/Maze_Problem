#pragma once

#include "core/Game.h"
#include "core/GameState.h"

#include <string>

namespace mizhen {

class SaveManager {
public:
    static GameSnapshot toSnapshot(const Game& game);
    static bool save(const Game& game, const std::string& path);
    static bool load(const std::string& path, Game& game);
};

}  // namespace mizhen
