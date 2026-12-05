#include "scoremanager.h"

ScoreManager::ScoreManager()
    : heat_(0), heatCapacity_(100), mistakePenalty_(20), mistakes_(0),
      assists_(0), routeCost_(0), referenceCost_(0), isRoute_(false),
      autoRunUsed_(false) {}

void ScoreManager::configure(int heatCapacity, int mistakePenalty,
                             bool isRoute, int referenceCost) {
    heatCapacity_ = heatCapacity;
    mistakePenalty_ = mistakePenalty;
    isRoute_ = isRoute;
    referenceCost_ = referenceCost;
}

void ScoreManager::reset() {
    heat_ = 0;
    mistakes_ = 0;
    assists_ = 0;
    routeCost_ = 0;
    autoRunUsed_ = false;
}

void ScoreManager::addMistake() {
    ++mistakes_;
    heat_ += mistakePenalty_;
}

void ScoreManager::addAssist() {
    ++assists_;
}

void ScoreManager::addHeat(int amount) {
    heat_ += amount;
}

void ScoreManager::markAutoRun() {
    autoRunUsed_ = true;
}

void ScoreManager::setRouteCost(int cost) {
    routeCost_ = cost;
}

int ScoreManager::heat() const {
    return heat_;
}

int ScoreManager::heatCapacity() const {
    return heatCapacity_;
}

int ScoreManager::mistakePenalty() const {
    return mistakePenalty_;
}

int ScoreManager::mistakes() const {
    return mistakes_;
}

int ScoreManager::assists() const {
    return assists_;
}

int ScoreManager::routeCost() const {
    return routeCost_;
}

int ScoreManager::referenceCost() const {
    return referenceCost_;
}

bool ScoreManager::isRoute() const {
    return isRoute_;
}

bool ScoreManager::autoRunUsed() const {
    return autoRunUsed_;
}

bool ScoreManager::exhausted() const {
    return heat_ >= heatCapacity_;
}

int ScoreManager::computeStars(bool validResult, bool optimal) const {
    if (!validResult || exhausted()) {
        return 0;
    }

    int events = mistakes_ + assists_;
    int stars;
    if (isRoute_) {
        if (optimal && events == 0) {
            stars = 3;
        } else if (routeCost_ * 4 <= referenceCost_ * 5 && events <= 1) {
            stars = 2;
        } else {
            stars = 1;
        }
    } else if (events == 0) {
        stars = 3;
    } else if (events <= 2) {
        stars = 2;
    } else {
        stars = 1;
    }
    return autoRunUsed_ && stars > 1 ? 1 : stars;
}

int ScoreManager::routeHeatCapacity(int refCost) {
    return (3 * refCost + 1) / 2 + 2;
}
