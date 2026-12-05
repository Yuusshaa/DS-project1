#include "levelcontroller.h"

#include "constants.h"

LevelController::LevelController(int levelIndex)
    : state_(STATE_PLAYING), levelIndex_(levelIndex), optimal_(false) {
    score_.configure(100, 20, false, 0);
}

void LevelController::beginRun() {
    score_.markAutoRun();
}

void LevelController::step() {
    if (isPlaying() && autoStep(true)) {
        score_.addAssist();
        if (isCleared()) {
            int earnedStars = stars();
            message_ = fmt("Level cleared with %d star%s.", earnedStars,
                           earnedStars == 1 ? "" : "s");
        }
    }
}

void LevelController::run() {
    beginRun();
    int steps = 0;
    while (isPlaying() && steps < 10000) {
        autoStep(true);
        ++steps;
    }
}

int LevelController::levelIndex() const {
    return levelIndex_;
}

int LevelController::state() const {
    return state_;
}

bool LevelController::isPlaying() const {
    return state_ == STATE_PLAYING;
}

bool LevelController::isCleared() const {
    return state_ == STATE_CLEARED;
}

bool LevelController::isFailed() const {
    return state_ == STATE_FAILED;
}

int LevelController::stars() const {
    return isCleared() ? score_.computeStars(true, optimal_) : 0;
}

const ScoreManager& LevelController::score() const {
    return score_;
}

const std::string& LevelController::message() const {
    return message_;
}

const TraceLog& LevelController::log() const {
    return log_;
}

void LevelController::registerMistake(const std::string& why) {
    score_.addMistake();
    message_ = "Wrong: " + why;
    if (score_.exhausted()) {
        failLevel("Heat limit reached");
    }
}

void LevelController::registerCorrect(const std::string& what) {
    message_ = "Correct: " + what;
    log_.add(what);
}

void LevelController::clearLevel(bool resultValid, bool optimal) {
    if (!resultValid) {
        failLevel("Validation failed");
        return;
    }
    state_ = STATE_CLEARED;
    optimal_ = optimal;
    int earnedStars = score_.computeStars(true, optimal_);
    message_ = fmt("Level cleared with %d star%s.", earnedStars,
                   earnedStars == 1 ? "" : "s");
}

void LevelController::failLevel(const std::string& why) {
    state_ = STATE_FAILED;
    optimal_ = false;
    message_ = "Failed: " + why;
}
