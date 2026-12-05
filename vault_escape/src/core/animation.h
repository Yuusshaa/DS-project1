#pragma once

class AnimationController {
public:
    AnimationController();
    void start();
    void stop();
    bool running() const;
    void setInterval(float seconds);
    float interval() const;
    int update(float dt);

private:
    float interval_;
    float elapsed_;
    bool running_;
};
