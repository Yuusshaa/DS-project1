#include "animation.h"

#include <stdexcept>

AnimationController::AnimationController()
    : interval_(0.45f), elapsed_(0.0f), running_(false) {}

void AnimationController::start() {
    elapsed_ = 0.0f;
    running_ = true;
}

void AnimationController::stop() {
    running_ = false;
    elapsed_ = 0.0f;
}

bool AnimationController::running() const {
    return running_;
}

void AnimationController::setInterval(float seconds) {
    if (seconds <= 0.0f) {
        throw std::invalid_argument("Animation interval must be positive");
    }
    interval_ = seconds;
    if (elapsed_ >= interval_) {
        elapsed_ = 0.0f;
    }
}

float AnimationController::interval() const {
    return interval_;
}

int AnimationController::update(float dt) {
    if (dt < 0.0f) {
        throw std::invalid_argument("Animation delta time cannot be negative");
    }
    if (!running_) {
        return 0;
    }
    elapsed_ += dt;
    if (elapsed_ < interval_) {
        return 0;
    }
    elapsed_ -= interval_;
    return 1;
}
