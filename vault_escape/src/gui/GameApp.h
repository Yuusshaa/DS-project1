#pragma once

#include "../core/animation.h"
#include "../core/avltree.h"
#include "../core/levelmanager.h"
#include "../core/progress.h"

#include "GameFont.h"
#include "Renderer.h"
#include "StatePanel.h"
#include "UiKit.h"

#include <string>
#include <vector>

class GameApp {
public:
    GameApp();
    ~GameApp();

    bool initialize();
    int run(int argc, char** argv);

private:
    struct SurvivalNode {
        int value;
        int left;
        int right;
        bool active;
    };

    struct SandboxSnapshot {
        std::vector<int> heap;
        std::vector<int> sorted;
        int operations;
    };

    UiKit ui_;
    GameFont font_;
    Texture2D menuBackdrop_;
    Texture2D mainMenuBackdrop_;
    Texture2D manualBackdrop_;
    Texture2D campaignMapBackdrop_;
    Texture2D screenArtwork_[6];
    Renderer renderer_;
    StatePanel statePanel_;
    CampaignProgress progress_;
    AnimationController animation_;
    LevelController* controller_;
    Scene scene_;
    int screen_;
    int manualTab_;
    int currentLevel_;
    int selectedLevel_;
    int speedIndex_;
    bool briefing_;
    bool runStarted_;
    bool completionRecorded_;
    bool screenshotRequested_;
    bool shouldClose_;
    float completionElapsed_;
    float menuTime_;
    float menuNoticeTimer_;
    std::string menuNotice_;
    int menuFocus_;
    bool settingsOpen_;
    bool menuGridEnabled_;
    bool menuGlowEnabled_;
    float missionElapsed_;
    std::vector<SurvivalNode> survivalNodes_;
    int survivalRoot_;
    int survivalCursor_;
    int survivalDirection_;
    int survivalOperation_;
    int survivalCandidate_;
    int survivalLives_;
    int survivalScore_;
    int survivalOperations_;
    int survivalSeed_;
    float survivalElapsed_;
    float survivalDeadline_;
    bool survivalPaused_;
    std::string survivalMessage_;
    AvlTree avlTree_;
    std::vector<int> avlSequence_;
    std::size_t avlNextValue_;
    int avlPendingPivot_;
    AvlRotation avlPendingRotation_;
    int avlRotationStage_;
    int avlLastInserted_;
    int avlOperations_;
    std::string avlDataInput_;
    std::string avlMessage_;
    bool avlDataFocused_;
    std::vector<int> sandboxHeap_;
    std::vector<int> sandboxSorted_;
    std::vector<SandboxSnapshot> sandboxUndo_;
    std::vector<SandboxSnapshot> sandboxRedo_;
    std::string sandboxDataInput_;
    std::string sandboxValueInput_;
    std::string sandboxMessage_;
    int sandboxSelectedNode_;
    int sandboxOperations_;
    int sandboxTab_;
    bool sandboxDataFocused_;
    bool sandboxValueFocused_;

    void startLevel(int levelIndex, bool showBriefing);
    void restartLevel();
    void beginRun();
    void update(float dt);
    void handleInput();
    void renderFrame();
    void drawMenu();
    void drawInstructions();
    void drawLegacyInstructions();
    void drawMap();
    void drawLevel();
    void drawBriefing();
    void drawResult();
    void drawSurvival();
    void drawAvlLab();
    void drawSandbox();
    void drawReferenceArtwork(int index) const;
    void drawMainMenuBackground() const;
    void drawManualContent() const;
    void drawMenuBackground() const;
    void drawMenuButton(int index, bool hovered, bool focused) const;
    void drawMenuIcon(int index, Vector2 center, Color color) const;
    void drawMenuSettings() const;
    void activateMenuItem(int index);
    void handleMenuClick(Vector2 mouse);
    void handleInstructionsClick(Vector2 mouse);
    void handleMapClick(Vector2 mouse);
    void handleLevelClick(Vector2 mouse);
    void handleResultClick(Vector2 mouse);
    void handleSurvivalClick(Vector2 mouse);
    void handleAvlClick(Vector2 mouse);
    void handleSandboxClick(Vector2 mouse);
    void startSurvival();
    void startAvlLab();
    void startSandbox();
    void updateSurvival(float dt);
    void confirmSurvivalOperation();
    void chooseSurvivalDirection(int direction);
    void resetSurvivalTree();
    void insertSurvivalValue(int value);
    void deleteSurvivalValue(int value);
    void nextSurvivalOperation();
    void survivalMistake(const std::string& message);
    int findSurvivalNode(int value) const;
    int survivalNodeCount() const;
    void drawSurvivalTree(int node, float x, float y, float offset);
    void avlLoadSequence();
    void avlAdvance();
    void avlApplyRotation();
    void drawAvlTreeNode(int node, float x, float y, float offset,
                         int pivot, int child) const;
    void sandboxBuildHeap();
    void sandboxInsert();
    void sandboxExtractMax();
    void sandboxHeapify();
    void sandboxUndoAction(bool redo);
    void sandboxSaveUndo();
    void sandboxReset();
    bool parseSandboxValues(std::vector<int>& values, std::string& error) const;
    void drawSandboxTreeNode(int index, Rectangle panel) const;
    void handleContextKey();
    Rectangle contextualButtonRect(int index) const;
    void saveScreenshot();
};
