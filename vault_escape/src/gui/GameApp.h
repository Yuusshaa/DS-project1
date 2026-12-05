#pragma once

#include "../core/animation.h"
#include "../core/levelmanager.h"
#include "../core/progress.h"

#include "GameFont.h"
#include "Renderer.h"
#include "StatePanel.h"
#include "UiKit.h"

#include <string>

class GameApp {
public:
    GameApp();
    ~GameApp();

    bool initialize();
    int run(int argc, char** argv);

private:
    UiKit ui_;
    GameFont font_;
    Renderer renderer_;
    StatePanel statePanel_;
    CampaignProgress progress_;
    AnimationController animation_;
    LevelController* controller_;
    Scene scene_;
    int screen_;
    int currentLevel_;
    int speedIndex_;
    bool briefing_;
    bool runStarted_;
    bool completionRecorded_;
    bool screenshotRequested_;
    bool shouldClose_;
    float completionElapsed_;

    void startLevel(int levelIndex, bool showBriefing);
    void restartLevel();
    void beginRun();
    void update(float dt);
    void handleInput();
    void renderFrame();
    void drawMenu();
    void drawInstructions();
    void drawMap();
    void drawLevel();
    void drawBriefing();
    void drawResult();
    void handleMenuClick(Vector2 mouse);
    void handleInstructionsClick(Vector2 mouse);
    void handleMapClick(Vector2 mouse);
    void handleLevelClick(Vector2 mouse);
    void handleResultClick(Vector2 mouse);
    void handleContextKey();
    Rectangle contextualButtonRect(int index) const;
    Rectangle mapCardRect(int levelIndex) const;
    void saveScreenshot();
};
