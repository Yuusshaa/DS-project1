#pragma once

#include "levelcontroller.h"
#include "levelinfo.h"

class LevelManager {
public:
    static int levelCount();
    static const LevelInfo& info(int levelIndex);
    static Graph buildGraph(int levelIndex, int round);
    static int roundCount(int levelIndex);
    static LevelController* create(int levelIndex);
};
