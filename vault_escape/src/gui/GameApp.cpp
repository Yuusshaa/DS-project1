#include "GameApp.h"

#include "../core/constants.h"
#include "../core/validator.h"

#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <stdexcept>

namespace {

const int MENU = 0;
const int INSTRUCTIONS = 1;
const int MAP = 2;
const int LEVEL = 3;
const int RESULT = 4;

const Rectangle GRAPH_PANEL = {268.0f, 76.0f, 694.0f, 654.0f};
const Rectangle STATE_PANEL = {974.0f, 76.0f, 294.0f, 654.0f};

bool inside(Vector2 point, Rectangle rectangle) {
    return CheckCollisionPointRec(point, rectangle);
}

int keyCode(const std::string& key) {
    if (key.size() != 1) {
        return 0;
    }
    unsigned char character = static_cast<unsigned char>(key[0]);
    character = static_cast<unsigned char>(std::toupper(character));
    if (character >= 'A' && character <= 'Z') {
        return KEY_A + static_cast<int>(character - 'A');
    }
    if (character >= '0' && character <= '9') {
        return KEY_ZERO + static_cast<int>(character - '0');
    }
    return 0;
}

float drawWrapped(const GameFont& font, const std::string& text, float x,
                  float y, float width, float size, Color color,
                  float lineHeight) {
    std::string line;
    for (std::string::const_iterator it = text.begin(); it != text.end(); ++it) {
        char character = *it;
        if (character == '\n') {
            font.drawText(line, x, y, size, color);
            y += lineHeight;
            line.clear();
            continue;
        }
        std::string candidate = line + character;
        if (!line.empty() && character == ' ' &&
            font.measureText(candidate, size) > width) {
            font.drawText(line, x, y, size, color);
            y += lineHeight;
            line.clear();
        } else if (!line.empty() && font.measureText(candidate, size) > width) {
            std::string::size_type split = line.find_last_of(' ');
            if (split != std::string::npos) {
                std::string remainder = line.substr(split + 1);
                line.erase(split);
                font.drawText(line, x, y, size, color);
                y += lineHeight;
                line = remainder + character;
            } else {
                font.drawText(line, x, y, size, color);
                y += lineHeight;
                line.assign(1, character);
            }
        } else {
            line += character;
        }
    }
    if (!line.empty()) {
        font.drawText(line, x, y, size, color);
        y += lineHeight;
    }
    return y;
}

bool parseNonNegativeInt(const char* text, int& value) {
    if (text == 0 || text[0] == '\0') {
        return false;
    }
    char* end = 0;
    long parsed = std::strtol(text, &end, 10);
    if (end == text || *end != '\0' || parsed < 0 || parsed > 2147483647L) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

}

GameApp::GameApp()
    : renderer_(font_, ui_), statePanel_(font_, ui_), controller_(0),
      screen_(MENU), currentLevel_(0), speedIndex_(1), briefing_(false),
      runStarted_(false), completionRecorded_(false),
      screenshotRequested_(false), shouldClose_(false),
      completionElapsed_(0.0f) {}

GameApp::~GameApp() {
    animation_.stop();
    delete controller_;
    controller_ = 0;
    font_.unload();
    ui_.shutdown();
}

bool GameApp::initialize() {
    if (!ui_.initialize()) {
        return false;
    }
    font_.load();
    progress_.load("campaign_progress.dat");
    animation_.setInterval(0.45f);
    return true;
}

int GameApp::run(int argc, char** argv) {
    if (argc == 5 && std::string(argv[1]) == "--shot") {
        int level = 0;
        int steps = 0;
        if (!parseNonNegativeInt(argv[2], level) ||
            !parseNonNegativeInt(argv[3], steps) ||
            level >= LevelManager::levelCount()) {
            std::fprintf(stderr, "Usage: vault_escape --shot <level 0-9> <steps> <out.png>\n");
            return 2;
        }
        startLevel(level, false);
        for (int i = 0; i < steps && controller_->isPlaying(); ++i) {
            if (!controller_->autoStep(false)) {
                break;
            }
        }
        renderFrame();
        renderFrame();
        renderFrame();
        if (!ui_.saveCanvas(argv[4])) {
            std::fprintf(stderr, "Unable to save screenshot: %s\n", argv[4]);
            return 1;
        }
        return 0;
    }
    if (argc == 3 && std::string(argv[1]) == "--level") {
        int level = 0;
        if (!parseNonNegativeInt(argv[2], level) ||
            level >= LevelManager::levelCount()) {
            std::fprintf(stderr, "Usage: vault_escape --level <level 0-9>\n");
            return 2;
        }
        startLevel(level, true);
    } else if (argc != 1) {
        std::fprintf(stderr,
                     "Usage: vault_escape [--level <0-9> | --shot <0-9> <steps> <out.png>]\n");
        return 2;
    }

    while (!WindowShouldClose() && !shouldClose_) {
        float dt = GetFrameTime();
        handleInput();
        update(dt);
        renderFrame();
    }
    return 0;
}

void GameApp::startLevel(int levelIndex, bool showBriefing) {
    if (levelIndex < 0 || levelIndex >= LevelManager::levelCount()) {
        throw std::out_of_range("Campaign level index out of range");
    }
    LevelController* nextController = LevelManager::create(levelIndex);
    if (nextController == 0) {
        throw std::runtime_error("Campaign level has no controller");
    }
    delete controller_;
    controller_ = nextController;
    currentLevel_ = levelIndex;
    screen_ = LEVEL;
    briefing_ = showBriefing;
    runStarted_ = false;
    completionRecorded_ = false;
    completionElapsed_ = 0.0f;
    animation_.stop();
    speedIndex_ = 1;
    animation_.setInterval(0.45f);
    controller_->buildScene(scene_);
}

void GameApp::restartLevel() {
    if (controller_ == 0) {
        return;
    }
    animation_.stop();
    controller_->restart();
    screen_ = LEVEL;
    briefing_ = false;
    runStarted_ = false;
    completionRecorded_ = false;
    completionElapsed_ = 0.0f;
    controller_->buildScene(scene_);
}

void GameApp::beginRun() {
    if (controller_ == 0 || briefing_ || !controller_->isPlaying()) {
        return;
    }
    if (!runStarted_) {
        controller_->beginRun();
        runStarted_ = true;
    }
    animation_.start();
}

void GameApp::update(float dt) {
    if (screen_ != LEVEL || controller_ == 0 || briefing_) {
        return;
    }
    if (controller_->isPlaying() && animation_.running() &&
        animation_.update(dt) != 0) {
        controller_->step();
        controller_->buildScene(scene_);
    }
    if (!controller_->isPlaying()) {
        animation_.stop();
        completionElapsed_ += dt;
        if (!completionRecorded_ && completionElapsed_ >= 0.8f) {
            progress_.record(currentLevel_, controller_->stars());
            progress_.save("campaign_progress.dat");
            completionRecorded_ = true;
            screen_ = RESULT;
        }
    }
}

void GameApp::handleInput() {
    if (IsKeyPressed(KEY_F12)) {
        screenshotRequested_ = true;
    }
    if (IsKeyPressed(KEY_ESCAPE)) {
        if (screen_ == LEVEL) {
            animation_.stop();
            screen_ = MAP;
        } else if (screen_ == RESULT || screen_ == INSTRUCTIONS ||
                   screen_ == MAP) {
            screen_ = MENU;
        }
        return;
    }

    if (screen_ == LEVEL && controller_ != 0) {
        if (briefing_) {
            if (IsKeyPressed(KEY_ENTER)) {
                briefing_ = false;
            }
            return;
        }
        if (IsKeyPressed(KEY_G)) {
            beginRun();
            return;
        }
        if (IsKeyPressed(KEY_SPACE) && controller_->isPlaying()) {
            if (animation_.running()) {
                animation_.stop();
            } else {
                controller_->step();
                controller_->buildScene(scene_);
            }
            return;
        }
        handleContextKey();
    } else if (screen_ == MENU && IsKeyPressed(KEY_ENTER)) {
        screen_ = MAP;
    }

    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        return;
    }
    Vector2 mouse = ui_.canvasMouse();
    if (screen_ == MENU) {
        handleMenuClick(mouse);
    } else if (screen_ == INSTRUCTIONS) {
        handleInstructionsClick(mouse);
    } else if (screen_ == MAP) {
        handleMapClick(mouse);
    } else if (screen_ == LEVEL) {
        handleLevelClick(mouse);
    } else if (screen_ == RESULT) {
        handleResultClick(mouse);
    }
}

void GameApp::handleContextKey() {
    if (controller_ == 0 || !controller_->isPlaying()) {
        return;
    }
    for (int i = 0; i < scene_.buttons.size(); ++i) {
        const ActionButton& button = scene_.buttons[i];
        int code = keyCode(button.key);
        if (button.enabled && code != 0 && IsKeyPressed(code)) {
            controller_->pressAction(button.id);
            controller_->buildScene(scene_);
            return;
        }
    }
}

Rectangle GameApp::contextualButtonRect(int index) const {
    return Rectangle{20.0f, 284.0f + static_cast<float>(index) * 42.0f,
                     228.0f, 36.0f};
}

Rectangle GameApp::mapCardRect(int levelIndex) const {
    int column = levelIndex % 2;
    int row = levelIndex / 2;
    return Rectangle{28.0f + static_cast<float>(column) * 620.0f,
                     132.0f + static_cast<float>(row) * 116.0f,
                     596.0f, 88.0f};
}

void GameApp::handleMenuClick(Vector2 mouse) {
    const Rectangle start = {450.0f, 390.0f, 380.0f, 56.0f};
    const Rectangle instructions = {450.0f, 462.0f, 380.0f, 56.0f};
    const Rectangle exit = {450.0f, 534.0f, 380.0f, 56.0f};
    if (inside(mouse, start)) {
        screen_ = MAP;
    } else if (inside(mouse, instructions)) {
        screen_ = INSTRUCTIONS;
    } else if (inside(mouse, exit)) {
        shouldClose_ = true;
    }
}

void GameApp::handleInstructionsClick(Vector2 mouse) {
    if (inside(mouse, Rectangle{28.0f, 28.0f, 140.0f, 42.0f})) {
        screen_ = MENU;
    }
}

void GameApp::handleMapClick(Vector2 mouse) {
    if (inside(mouse, Rectangle{24.0f, 24.0f, 140.0f, 42.0f})) {
        screen_ = MENU;
        return;
    }
    for (int level = 0; level < LevelManager::levelCount(); ++level) {
        if (inside(mouse, mapCardRect(level))) {
            startLevel(level, true);
            return;
        }
    }
}

void GameApp::handleLevelClick(Vector2 mouse) {
    if (controller_ == 0 || !controller_->isPlaying()) {
        return;
    }
    if (briefing_) {
        if (inside(mouse, Rectangle{490.0f, 552.0f, 300.0f, 48.0f})) {
            briefing_ = false;
        }
        return;
    }
    if (inside(mouse, Rectangle{20.0f, 88.0f, 228.0f, 40.0f})) {
        beginRun();
        return;
    }
    if (inside(mouse, Rectangle{20.0f, 136.0f, 228.0f, 40.0f})) {
        animation_.stop();
        controller_->step();
        controller_->buildScene(scene_);
        return;
    }
    if (inside(mouse, Rectangle{20.0f, 184.0f, 228.0f, 40.0f})) {
        restartLevel();
        return;
    }
    if (inside(mouse, Rectangle{20.0f, 232.0f, 228.0f, 40.0f})) {
        const float intervals[] = {0.8f, 0.45f, 0.15f};
        speedIndex_ = (speedIndex_ + 1) % 3;
        animation_.setInterval(intervals[speedIndex_]);
        return;
    }
    for (int i = 0; i < scene_.buttons.size(); ++i) {
        if (inside(mouse, contextualButtonRect(i))) {
            if (scene_.buttons[i].enabled) {
                controller_->pressAction(scene_.buttons[i].id);
                controller_->buildScene(scene_);
            }
            return;
        }
    }
    if (inside(mouse, Rectangle{20.0f, 674.0f, 228.0f, 40.0f})) {
        animation_.stop();
        screen_ = MAP;
        return;
    }
    if (inside(mouse, GRAPH_PANEL)) {
        int vertex = renderer_.vertexAt(controller_->graph(), GRAPH_PANEL, mouse);
        if (vertex != NONE) {
            controller_->clickVertex(vertex);
            controller_->buildScene(scene_);
            return;
        }
        int edge = renderer_.edgeAt(controller_->graph(), scene_,
                                    GRAPH_PANEL, mouse);
        if (edge != NONE) {
            controller_->clickEdge(edge);
            controller_->buildScene(scene_);
        }
    }
}

void GameApp::handleResultClick(Vector2 mouse) {
    const Rectangle retry = {284.0f, 690.0f, 200.0f, 54.0f};
    const Rectangle next = {540.0f, 690.0f, 200.0f, 54.0f};
    const Rectangle map = {796.0f, 690.0f, 200.0f, 54.0f};
    if (inside(mouse, retry)) {
        restartLevel();
    } else if (inside(mouse, next) &&
               currentLevel_ + 1 < LevelManager::levelCount()) {
        startLevel(currentLevel_ + 1, true);
    } else if (inside(mouse, map)) {
        screen_ = MAP;
    }
}

void GameApp::drawMenu() {
    font_.drawText("VAULT HEIST", 372.0f, 166.0f, 58.0f, UiKit::goldColor());
    font_.drawText("The Escape Network", 453.0f, 240.0f, 30.0f, UiKit::textColor());
    font_.drawText("A graph algorithms campaign", 485.0f, 291.0f, 18.0f,
                   UiKit::mutedColor());
    Vector2 mouse = ui_.canvasMouse();
    const Rectangle buttons[] = {
        {450.0f, 390.0f, 380.0f, 56.0f},
        {450.0f, 462.0f, 380.0f, 56.0f},
        {450.0f, 534.0f, 380.0f, 56.0f}
    };
    const char* labels[] = {"Start campaign", "Instructions", "Exit"};
    for (int i = 0; i < 3; ++i) {
        ui_.drawButton(buttons[i], labels[i], true,
                       inside(mouse, buttons[i]), "", font_);
    }
    font_.drawText("C++17 | Raylib 5.5 | Design and Analysis of Algorithms",
                   350.0f, 710.0f, 14.0f, UiKit::mutedColor());
}

void GameApp::drawInstructions() {
    const Rectangle back = {28.0f, 28.0f, 140.0f, 42.0f};
    ui_.drawButton(back, "Back", true, inside(ui_.canvasMouse(), back), "Esc", font_);
    font_.drawText("FIELD MANUAL", 224.0f, 28.0f, 30.0f, UiKit::goldColor());
    ui_.drawPanel(Rectangle{24.0f, 86.0f, 600.0f, 300.0f},
                  "CONTROLS", font_);
    const char* controls[] = {
        "Click vertices and streets to interact with each algorithm.",
        "Space: Step one action. G: Run automatically.",
        "Space pauses an active Run. Restart resets this level.",
        "Esc returns to the previous menu. F12 saves a screenshot.",
        "Action buttons show their shortcut key; disabled actions do nothing."
    };
    for (int i = 0; i < 5; ++i) {
        drawWrapped(font_, controls[i], 44.0f, 132.0f +
                    static_cast<float>(i) * 43.0f, 550.0f, 16.0f,
                    UiKit::textColor(), 19.0f);
    }
    ui_.drawPanel(Rectangle{646.0f, 86.0f, 610.0f, 300.0f},
                  "SCORING AND HEAT", font_);
    drawWrapped(font_,
        "Stars use mistakes plus assists. A valid clean result earns 3 stars; "
        "small event totals earn 2, otherwise 1. Route level 2.1 also grades "
        "route cost against the reference cost. Run caps the result at 1 star.",
        666.0f, 132.0f, 570.0f, 15.0f, UiKit::textColor(), 20.0f);
    drawWrapped(font_,
        "Mistakes add heat. At the heat limit the level fails. Step performs "
        "one assisted action; Run performs assisted actions until completion. "
        "Restarts reset heat and mistakes.",
        666.0f, 232.0f, 570.0f, 15.0f, UiKit::textColor(), 20.0f);
    renderer_.drawLegend(Rectangle{44.0f, 316.0f, 550.0f, 30.0f});
    font_.drawText("Complexity guide", 28.0f, 410.0f, 22.0f, UiKit::goldColor());
    for (int i = 0; i < LevelManager::levelCount(); ++i) {
        const LevelInfo& info = LevelManager::info(i);
        int column = i / 5;
        int row = i % 5;
        float x = 28.0f + static_cast<float>(column) * 620.0f;
        float y = 452.0f + static_cast<float>(row) * 38.0f;
        font_.drawText(info.id + " " + info.algorithm, x, y, 13.0f,
                       UiKit::textColor());
        font_.drawText(ui_.fitText(info.complexity, 300.0f, 12.0f, font_),
                       x + 305.0f, y + 1.0f, 12.0f, UiKit::mutedColor());
    }
}

void GameApp::drawMap() {
    const Rectangle back = {24.0f, 24.0f, 140.0f, 42.0f};
    ui_.drawButton(back, "Menu", true, inside(ui_.canvasMouse(), back), "Esc", font_);
    font_.drawText("CAMPAIGN MAP", 204.0f, 28.0f, 30.0f, UiKit::goldColor());
    font_.drawText("Total stars: " + std::to_string(progress_.totalStars()) +
                   " / 30", 1005.0f, 34.0f, 18.0f, UiKit::textColor());
    int next = progress_.nextLevel();
    for (int level = 0; level < LevelManager::levelCount(); ++level) {
        const LevelInfo& info = LevelManager::info(level);
        Rectangle rect = mapCardRect(level);
        Color border = level == next ? UiKit::goldColor() : UiKit::borderColor();
        DrawRectangleRounded(rect, 0.08f, 8, UiKit::panelColor());
        DrawRectangleRoundedLines(rect, 0.08f, 8, border);
        font_.drawText(info.id + "  " + info.title,
                       rect.x + 14.0f, rect.y + 9.0f, 17.0f,
                       UiKit::textColor());
        font_.drawText(ui_.fitText(info.algorithm, 365.0f, 13.0f, font_),
                       rect.x + 14.0f, rect.y + 36.0f, 13.0f,
                       UiKit::mutedColor());
        int stars = progress_.bestStars(level);
        ui_.drawStars(static_cast<int>(rect.x + rect.width - 92.0f),
                      static_cast<int>(rect.y + 48.0f), stars, 9.0f);
        std::string state = level == next ? "NEXT" :
                            progress_.completed(level) ? "CLEARED" : "NEW";
        font_.drawText(state, rect.x + rect.width - 79.0f,
                       rect.y + 65.0f, 11.0f,
                       level == next ? UiKit::goldColor() : UiKit::mutedColor());
        if (level % 2 == 0) {
            font_.drawText(info.actTitle, rect.x + 14.0f,
                           rect.y + 65.0f, 11.0f, UiKit::tealColor());
        }
    }
    font_.drawText("Select any level to play or replay it.",
                   460.0f, 730.0f, 14.0f, UiKit::mutedColor());
}

void GameApp::drawLevel() {
    if (controller_ == 0) {
        return;
    }
    controller_->buildScene(scene_);
    const LevelInfo& info = LevelManager::info(currentLevel_);
    font_.drawText(info.title, 20.0f, 6.0f, 21.0f, UiKit::goldColor());
    font_.drawText(scene_.stageText, 690.0f, 8.0f, 16.0f, UiKit::tealColor());
    font_.drawText(ui_.fitText(scene_.prompt, 1235.0f, 13.0f, font_),
                   22.0f, 39.0f, 13.0f, UiKit::textColor());

    ui_.drawPanel(Rectangle{12.0f, 76.0f, 244.0f, 654.0f},
                  "CONTROLS", font_);
    Vector2 mouse = ui_.canvasMouse();
    ui_.drawButton(Rectangle{20.0f, 88.0f, 228.0f, 40.0f},
                   animation_.running() ? "Run active" : "Run", true,
                   inside(mouse, Rectangle{20.0f, 88.0f, 228.0f, 40.0f}),
                   "G", font_);
    ui_.drawButton(Rectangle{20.0f, 136.0f, 228.0f, 40.0f},
                   "Step", true, inside(mouse, Rectangle{20.0f, 136.0f, 228.0f, 40.0f}),
                   "Space", font_);
    ui_.drawButton(Rectangle{20.0f, 184.0f, 228.0f, 40.0f},
                   "Restart", true, inside(mouse, Rectangle{20.0f, 184.0f, 228.0f, 40.0f}),
                   "", font_);
    const char* speeds[] = {"Slow 0.8s", "Normal 0.45s", "Fast 0.15s"};
    ui_.drawButton(Rectangle{20.0f, 232.0f, 228.0f, 40.0f},
                   speeds[speedIndex_], true,
                   inside(mouse, Rectangle{20.0f, 232.0f, 228.0f, 40.0f}),
                   "", font_);
    for (int i = 0; i < scene_.buttons.size(); ++i) {
        Rectangle rect = contextualButtonRect(i);
        const ActionButton& button = scene_.buttons[i];
        ui_.drawButton(rect, button.label, button.enabled, inside(mouse, rect),
                       button.key, font_);
    }
    ui_.drawHeatMeter(Rectangle{20.0f, 472.0f, 228.0f, 34.0f},
                      controller_->score().heat(),
                      controller_->score().heatCapacity(), font_);
    font_.drawText("Mistakes: " +
                   std::to_string(controller_->score().mistakes()),
                   26.0f, 520.0f, 16.0f, UiKit::textColor());
    font_.drawText("Assists: " +
                   std::to_string(controller_->score().assists()),
                   26.0f, 550.0f, 16.0f, UiKit::textColor());
    ui_.drawButton(Rectangle{20.0f, 674.0f, 228.0f, 40.0f},
                   "Campaign map", true,
                   inside(mouse, Rectangle{20.0f, 674.0f, 228.0f, 40.0f}),
                   "Esc", font_);

    renderer_.drawGraph(GRAPH_PANEL, controller_->graph(), scene_);
    statePanel_.draw(STATE_PANEL, scene_);
    DrawRectangleRounded(Rectangle{12.0f, 742.0f, 1256.0f, 44.0f},
                         0.12f, 8, UiKit::panelColor());
    DrawRectangleRoundedLines(Rectangle{12.0f, 742.0f, 1256.0f, 44.0f},
                              0.12f, 8, UiKit::borderColor());
    font_.drawText(ui_.fitText(controller_->message(), 1224.0f, 15.0f, font_),
                   26.0f, 754.0f, 15.0f, UiKit::textColor());
    if (briefing_) {
        drawBriefing();
    }
}

void GameApp::drawBriefing() {
    const LevelInfo& info = LevelManager::info(currentLevel_);
    DrawRectangle(0, 0, CANVAS_WIDTH, CANVAS_HEIGHT, Fade(BLACK, 0.68f));
    Rectangle overlay = Rectangle{300.0f, 186.0f, 680.0f, 430.0f};
    DrawRectangleRounded(overlay, 0.035f, 10, UiKit::panelColor());
    DrawRectangleRoundedLines(overlay, 0.035f, 10, UiKit::goldColor());
    font_.drawText(info.title, 334.0f, 216.0f, 26.0f, UiKit::goldColor());
    font_.drawText(info.algorithm, 334.0f, 260.0f, 18.0f, UiKit::tealColor());
    font_.drawText("MISSION", 334.0f, 304.0f, 13.0f, UiKit::goldColor());
    drawWrapped(font_, info.mission, 334.0f, 326.0f, 610.0f, 15.0f,
                UiKit::textColor(), 21.0f);
    font_.drawText("OBJECTIVE", 334.0f, 406.0f, 13.0f, UiKit::goldColor());
    drawWrapped(font_, info.objective, 334.0f, 428.0f, 610.0f, 15.0f,
                UiKit::textColor(), 21.0f);
    font_.drawText("Complexity: " + info.complexity,
                   334.0f, 508.0f, 13.0f, UiKit::mutedColor());
    const Rectangle start = {490.0f, 552.0f, 300.0f, 48.0f};
    ui_.drawButton(start, "Start mission", true,
                   inside(ui_.canvasMouse(), start), "Enter", font_);
}

void GameApp::drawResult() {
    if (controller_ == 0) {
        return;
    }
    bool cleared = controller_->isCleared();
    const LevelInfo& info = LevelManager::info(currentLevel_);
    font_.drawText(cleared ? "MISSION CLEARED" : "MISSION FAILED",
                   386.0f, 24.0f, 34.0f,
                   cleared ? UiKit::greenColor() : UiKit::redColor());
    Rectangle left = Rectangle{28.0f, 86.0f, 584.0f, 568.0f};
    Rectangle right = Rectangle{632.0f, 86.0f, 620.0f, 568.0f};
    ui_.drawPanel(left, info.title, font_);
    ui_.drawPanel(right, "VALIDATION CHECKLIST", font_);
    ui_.drawStars(320, 166, controller_->stars(), 20.0f);
    if (controller_->score().autoRunUsed()) {
        font_.drawText("Auto-run used: stars capped at 1",
                       70.0f, 204.0f, 14.0f, UiKit::coralColor());
    }
    font_.drawText("Mistakes: " +
                   std::to_string(controller_->score().mistakes()) +
                   "    Assists: " +
                   std::to_string(controller_->score().assists()),
                   52.0f, 238.0f, 15.0f, UiKit::textColor());
    font_.drawText("Heat: " + std::to_string(controller_->score().heat()) +
                   " / " + std::to_string(controller_->score().heatCapacity()),
                   52.0f, 264.0f, 15.0f, UiKit::textColor());
    if (currentLevel_ == 2) {
        font_.drawText("Route cost: " +
                       std::to_string(controller_->score().routeCost()),
                       52.0f, 290.0f, 15.0f, UiKit::textColor());
    }
    font_.drawText("REFERENCE ANSWER", 52.0f, 326.0f, 13.0f,
                   UiKit::goldColor());
    drawWrapped(font_, controller_->referenceAnswer(), 52.0f, 348.0f,
                528.0f, 13.0f, UiKit::textColor(), 18.0f);
    font_.drawText("EXPLANATION", 52.0f, 420.0f, 13.0f,
                   UiKit::goldColor());
    drawWrapped(font_, info.explanation, 52.0f, 442.0f,
                528.0f, 12.0f, UiKit::textColor(), 16.0f);
    font_.drawText("Complexity: " + info.complexity,
                   52.0f, 594.0f, 12.0f, UiKit::mutedColor());

    ValidationReport report = controller_->finalValidation();
    BeginScissorMode(650, 132, 584, 492);
    float y = 138.0f;
    for (int i = 0; i < report.total(); ++i) {
        const CheckResult& check = report.check(i);
        Vector2 icon = Vector2{668.0f, y + 8.0f};
        if (check.passed) {
            ui_.drawCheckIcon(icon, 14.0f, UiKit::greenColor());
        } else {
            ui_.drawCrossIcon(icon, 13.0f, UiKit::redColor());
        }
        std::string detail = check.detail.empty()
            ? check.name : check.name + ": " + check.detail;
        font_.drawText(ui_.fitText(detail, 540.0f, 12.0f, font_),
                       686.0f, y, 12.0f,
                       check.passed ? UiKit::textColor() : UiKit::coralColor());
        y += 27.0f;
    }
    EndScissorMode();

    Vector2 mouse = ui_.canvasMouse();
    const Rectangle retry = {284.0f, 690.0f, 200.0f, 54.0f};
    const Rectangle next = {540.0f, 690.0f, 200.0f, 54.0f};
    const Rectangle map = {796.0f, 690.0f, 200.0f, 54.0f};
    ui_.drawButton(retry, "Retry", true, inside(mouse, retry), "", font_);
    if (currentLevel_ + 1 < LevelManager::levelCount()) {
        ui_.drawButton(next, "Next level", true, inside(mouse, next), "", font_);
    }
    ui_.drawButton(map, "Campaign map", true, inside(mouse, map), "", font_);
}

void GameApp::renderFrame() {
    BeginDrawing();
    ui_.beginCanvas();
    if (screen_ == MENU) {
        drawMenu();
    } else if (screen_ == INSTRUCTIONS) {
        drawInstructions();
    } else if (screen_ == MAP) {
        drawMap();
    } else if (screen_ == LEVEL) {
        drawLevel();
    } else if (screen_ == RESULT) {
        drawResult();
    }
    ui_.endCanvas();
    EndDrawing();
    if (screenshotRequested_) {
        saveScreenshot();
    }
}

void GameApp::saveScreenshot() {
    if (!ui_.saveCanvas("vault_escape_screenshot.png")) {
        std::fprintf(stderr, "Unable to save screenshot to vault_escape_screenshot.png\n");
    }
    screenshotRequested_ = false;
}
