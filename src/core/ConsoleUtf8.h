#pragma once

#ifdef _WIN32
#include <windows.h>
#endif

namespace mizhen {

inline void setupConsoleUtf8() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
}

}  // namespace mizhen
