#pragma once

#include "core/GameConfig.h"

#include <string>

namespace mizhen {

class ConfigManager {
public:
    static GameConfig load(const std::string& path = "data/config.ini");
    static bool save(const GameConfig& config, const std::string& path = "data/config.ini");
};

}  // namespace mizhen
