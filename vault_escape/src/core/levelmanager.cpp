#include "levelmanager.h"

#include "constants.h"
#include "levels/campaign_graphs.h"
#include "levels/level11controller.h"
#include "levels/level12controller.h"
#include "levels/level21controller.h"
#include "levels/level22controller.h"
#include "levels/level31controller.h"
#include "levels/level32controller.h"
#include "levels/level41controller.h"
#include "levels/level42controller.h"
#include "levels/level51controller.h"
#include "levels/level52controller.h"

#include <stdexcept>

namespace {

const LevelInfo campaignInfo[LEVEL_COUNT] = {
    makeInfo11(), makeInfo12(), makeInfo21(), makeInfo22(), makeInfo31(),
    makeInfo32(), makeInfo41(), makeInfo42(), makeInfo51(), makeInfo52()
};

void requireSingleRound(int round) {
    if (round != 1) {
        throw std::invalid_argument("This campaign level has only one round");
    }
}

}

int LevelManager::levelCount() {
    return LEVEL_COUNT;
}

const LevelInfo& LevelManager::info(int levelIndex) {
    if (levelIndex < 0 || levelIndex >= LEVEL_COUNT) {
        throw std::out_of_range("Campaign level index out of range");
    }
    return campaignInfo[levelIndex];
}

Graph LevelManager::buildGraph(int levelIndex, int round) {
    switch (levelIndex) {
    case 0:
        requireSingleRound(round);
        return buildGraph11();
    case 1:
        requireSingleRound(round);
        return buildGraph12();
    case 2:
        requireSingleRound(round);
        return buildGraph21();
    case 3:
        return buildGraph22(round);
    case 4:
        requireSingleRound(round);
        return buildGraph31();
    case 5:
        requireSingleRound(round);
        return buildGraph32();
    case 6:
        return buildGraph41(round);
    case 7:
        return buildGraph42(round);
    case 8:
        requireSingleRound(round);
        return buildGraph51();
    case 9:
        requireSingleRound(round);
        return buildGraph52();
    default:
        throw std::out_of_range("Campaign level index out of range");
    }
}

int LevelManager::roundCount(int levelIndex) {
    if (levelIndex < 0 || levelIndex >= LEVEL_COUNT) {
        throw std::out_of_range("Campaign level index out of range");
    }
    return levelIndex == 3 || levelIndex == 6 || levelIndex == 7 ? 2 : 1;
}

LevelController* LevelManager::create(int levelIndex) {
    switch (levelIndex) {
    case 0:
        return new Level11Controller();
    case 1:
        return new Level12Controller();
    case 2:
        return new Level21Controller();
    case 3:
        return new Level22Controller();
    case 4:
        return new Level31Controller();
    case 5:
        return new Level32Controller();
    case 6:
        return new Level41Controller();
    case 7:
        return new Level42Controller();
    case 8:
        return new Level51Controller();
    case 9:
        return new Level52Controller();
    default:
        return 0;
    }
}
