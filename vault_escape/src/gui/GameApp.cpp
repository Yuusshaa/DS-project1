#include "GameApp.h"

#include "../core/constants.h"
#include "../core/validator.h"

#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <sstream>
#include <stdexcept>

namespace {

template <typename T>
T maxValue(T left, T right) {
    return left > right ? left : right;
}

template <typename T>
T minValue(T left, T right) {
    return left < right ? left : right;
}

void siftUpMaxHeap(Vec<int>& values, int index) {
    while (index > 0) {
        const int parent = (index - 1) / 2;
        if (values[parent] >= values[index]) {
            return;
        }
        const int temporary = values[parent];
        values[parent] = values[index];
        values[index] = temporary;
        index = parent;
    }
}

void siftDownMaxHeap(Vec<int>& values, int index) {
    while (true) {
        const int left = index * 2 + 1;
        if (left >= values.size()) {
            return;
        }
        int largest = left;
        const int right = left + 1;
        if (right < values.size() && values[right] > values[left]) {
            largest = right;
        }
        if (values[index] >= values[largest]) {
            return;
        }
        const int temporary = values[index];
        values[index] = values[largest];
        values[largest] = temporary;
        index = largest;
    }
}

void buildMaxHeap(Vec<int>& values) {
    for (int index = values.size() / 2 - 1; index >= 0; --index) {
        siftDownMaxHeap(values, index);
    }
}

int extractMax(Vec<int>& values) {
    const int maximum = values[0];
    const int last = values.pop();
    if (!values.empty()) {
        values[0] = last;
        siftDownMaxHeap(values, 0);
    }
    return maximum;
}

void drawCircleGradient(int centerX, int centerY, float radius, Color inner,
                        Color outer) {
#if RAYLIB_VERSION_MAJOR >= 6
    DrawCircleGradient(Vector2{static_cast<float>(centerX),
                               static_cast<float>(centerY)},
                       radius, inner, outer);
#else
    DrawCircleGradient(centerX, centerY, radius, inner, outer);
#endif
}

const int MENU = 0;
const int INSTRUCTIONS = 1;
const int MAP = 2;
const int LEVEL = 3;
const int RESULT = 4;
const int SURVIVAL = 5;
const int SANDBOX = 6;
const int AVL_LAB = 7;

const Rectangle GRAPH_PANEL = {468.0f, 122.0f, 764.0f, 516.0f};
const Color BG_DARK = {11, 13, 16, 255};
const Color BG_TEAL_MID = {13, 20, 22, 255};
const Color COLOR_GOLD = {212, 175, 55, 255};
const Color COLOR_CYAN = {0, 229, 255, 255};
const Color COLOR_RED_ALERT = {255, 59, 48, 255};
const Color COLOR_MUTED = {28, 41, 46, 255};
const int MENU_ITEM_COUNT = 5;
const int MANUAL_TAB_COUNT = 4;
const Rectangle INSTRUCTIONS_BACK_BUTTON = {20.0f, 22.0f, 132.0f, 56.0f};
const Rectangle INSTRUCTIONS_LAUNCH_BUTTON = {422.0f, 704.0f, 436.0f, 64.0f};
const Rectangle MANUAL_CONTENT_RECT = {96.0f, 166.0f, 803.0f, 548.0f};
const Rectangle MANUAL_TAB_RECTS[MANUAL_TAB_COUNT] = {
    {506.0f, 21.0f, 181.0f, 55.0f},
    {695.0f, 21.0f, 194.0f, 55.0f},
    {898.0f, 21.0f, 181.0f, 55.0f},
    {1088.0f, 21.0f, 182.0f, 55.0f}
};
const Rectangle MENU_PREV_BUTTON = {84.0f, 702.0f, 137.0f, 42.0f};
const Rectangle MENU_NEXT_BUTTON = {235.0f, 702.0f, 137.0f, 42.0f};
const Rectangle MAP_BACK_BUTTON = {20.0f, 18.0f, 130.0f, 54.0f};
const Rectangle MAP_LAUNCH_BUTTON = {936.0f, 686.0f, 322.0f, 62.0f};
const Rectangle BRIEFING_BACK_BUTTON = {22.0f, 704.0f, 260.0f, 62.0f};
const Rectangle BRIEFING_LAUNCH_BUTTON = {936.0f, 704.0f, 322.0f, 62.0f};
const Rectangle BRIEFING_TOP_BACK_BUTTON = {20.0f, 20.0f, 132.0f, 54.0f};
const Rectangle RESULT_MAP_BUTTON = {20.0f, 710.0f, 300.0f, 58.0f};
const Rectangle RESULT_RETRY_BUTTON = {490.0f, 710.0f, 300.0f, 58.0f};
const Rectangle RESULT_NEXT_BUTTON = {936.0f, 710.0f, 322.0f, 58.0f};
const Rectangle RESULT_TOP_BACK_BUTTON = {20.0f, 18.0f, 126.0f, 54.0f};
const Rectangle LEVEL_BACK_BUTTON = {20.0f, 18.0f, 126.0f, 54.0f};
const Rectangle LEVEL_GUIDE_BUTTON = {158.0f, 18.0f, 112.0f, 54.0f};
const Rectangle LEVEL_RUN_BUTTON = {20.0f, 718.0f, 142.0f, 46.0f};
const Rectangle LEVEL_STEP_BUTTON = {174.0f, 718.0f, 142.0f, 46.0f};
const Rectangle LEVEL_RESTART_BUTTON = {328.0f, 718.0f, 142.0f, 46.0f};
const Rectangle LEVEL_SPEED_BUTTON = {482.0f, 718.0f, 142.0f, 46.0f};
const Rectangle SURVIVAL_BACK_BUTTON = {20.0f, 18.0f, 122.0f, 52.0f};
const Rectangle SURVIVAL_PAUSE_BUTTON = {152.0f, 18.0f, 122.0f, 52.0f};
const Rectangle SURVIVAL_LEFT_BUTTON = {20.0f, 710.0f, 254.0f, 54.0f};
const Rectangle SURVIVAL_RIGHT_BUTTON = {288.0f, 710.0f, 254.0f, 54.0f};
const Rectangle SURVIVAL_CONFIRM_BUTTON = {556.0f, 710.0f, 314.0f, 54.0f};
const Rectangle SANDBOX_BACK_BUTTON = {20.0f, 18.0f, 122.0f, 52.0f};
const Rectangle SANDBOX_BUILD_BUTTON = {50.0f, 330.0f, 300.0f, 40.0f};
const Rectangle SANDBOX_INSERT_BUTTON = {50.0f, 376.0f, 300.0f, 40.0f};
const Rectangle SANDBOX_EXTRACT_BUTTON = {50.0f, 422.0f, 300.0f, 40.0f};
const Rectangle SANDBOX_HEAPIFY_BUTTON = {50.0f, 468.0f, 300.0f, 40.0f};
const Rectangle SANDBOX_UNDO_BUTTON = {50.0f, 522.0f, 144.0f, 40.0f};
const Rectangle SANDBOX_REDO_BUTTON = {206.0f, 522.0f, 144.0f, 40.0f};
const Rectangle SANDBOX_RESET_BUTTON = {50.0f, 568.0f, 300.0f, 40.0f};
const Rectangle SANDBOX_SWAP_BUTTON = {438.0f, 710.0f, 244.0f, 54.0f};
const Rectangle SANDBOX_BALANCE_BUTTON = {694.0f, 710.0f, 244.0f, 54.0f};
const Rectangle SANDBOX_STEP_BUTTON = {950.0f, 710.0f, 308.0f, 54.0f};
const Rectangle SANDBOX_DATA_FIELD = {62.0f, 224.0f, 276.0f, 36.0f};
const Rectangle SANDBOX_VALUE_FIELD = {62.0f, 286.0f, 276.0f, 34.0f};
const Rectangle SANDBOX_HEAP_PANEL = {405.0f, 112.0f, 850.0f, 490.0f};
const Rectangle AVL_BACK_BUTTON = {20.0f, 18.0f, 122.0f, 52.0f};
const Rectangle AVL_DATA_FIELD = {42.0f, 214.0f, 300.0f, 42.0f};
const Rectangle AVL_LOAD_BUTTON = {42.0f, 278.0f, 300.0f, 44.0f};
const Rectangle AVL_ADVANCE_BUTTON = {20.0f, 710.0f, 440.0f, 54.0f};
const Rectangle AVL_RESET_BUTTON = {472.0f, 710.0f, 220.0f, 54.0f};
const char* SCREEN_ARTWORK_FILES[] = {
    "mission_briefing_artwork.png",
    "avl_gameplay_artwork.png",
    "graph_gameplay_artwork.png",
    "mission_results_artwork.png",
    "endless_survival_artwork.png",
    "sandbox_lab_artwork.png"
};

Rectangle menuButtonRect(int index) {
    const float positions[] = {182.0f, 275.0f, 369.0f, 464.0f, 560.0f};
    return Rectangle{96.0f, positions[index], 246.0f, 62.0f};
}

bool menuItemAvailable(int index) {
    return index >= 0 && index < MENU_ITEM_COUNT;
}

bool inside(Vector2 point, Rectangle rectangle) {
    return CheckCollisionPointRec(point, rectangle);
}

Rectangle manualTabRect(int index) {
    return MANUAL_TAB_RECTS[index];
}

Vector2 mapNodeCenter(int levelIndex) {
    const int row = levelIndex / 5;
    int column = levelIndex % 5;
    if (row == 1) {
        column = 4 - column;
    }
    return Vector2{102.0f + static_cast<float>(column) * 105.0f,
                   270.0f + static_cast<float>(row) * 205.0f};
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
            font.drawText(FR_UI, line, x, y, size, color);
            y += lineHeight;
            line.clear();
            continue;
        }
        std::string candidate = line + character;
        if (!line.empty() && character == ' ' &&
            font.measureText(FR_UI, candidate, size) > width) {
            font.drawText(FR_UI, line, x, y, size, color);
            y += lineHeight;
            line.clear();
        } else if (!line.empty() && font.measureText(FR_UI, candidate, size) > width) {
            std::string::size_type split = line.find_last_of(' ');
            if (split != std::string::npos) {
                std::string remainder = line.substr(split + 1);
                line.erase(split);
                font.drawText(FR_UI, line, x, y, size, color);
                y += lineHeight;
                line = remainder + character;
            } else {
                font.drawText(FR_UI, line, x, y, size, color);
                y += lineHeight;
                line.assign(1, character);
            }
        } else {
            line += character;
        }
    }
    if (!line.empty()) {
        font.drawText(FR_UI, line, x, y, size, color);
        y += lineHeight;
    }
    return y;
}

bool parseNonNegativeInt(const char* text, int& value) {
    if (text == 0 || !std::isdigit(static_cast<unsigned char>(text[0]))) {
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

std::string formatDuration(float seconds) {
    int totalSeconds = maxValue(0, static_cast<int>(seconds));
    char text[16];
    std::snprintf(text, sizeof(text), "%02d:%02d",
                  totalSeconds / 60, totalSeconds % 60);
    return text;
}

Vector2 heapNodeCenter(int index, Rectangle panel) {
    int level = 0;
    int firstIndex = 0;
    while (firstIndex + (1 << level) <= index) {
        firstIndex += 1 << level;
        ++level;
    }
    const int column = index - firstIndex;
    const int nodesOnLevel = 1 << level;
    const float slotWidth = panel.width / static_cast<float>(nodesOnLevel);
    return Vector2{
        panel.x + (static_cast<float>(column) + 0.5f) * slotWidth,
        panel.y + 76.0f + static_cast<float>(level) * 80.0f
    };
}

}

GameApp::GameApp()
    : menuBackdrop_(), mainMenuBackdrop_(), manualBackdrop_(),
      campaignMapBackdrop_(), screenArtwork_(),
      renderer_(font_, ui_),
      statePanel_(font_, ui_),
      controller_(0),
      screen_(MENU), manualTab_(1), currentLevel_(0), selectedLevel_(0),
      speedIndex_(1),
      briefing_(false),
      runStarted_(false), completionRecorded_(false),
      screenshotRequested_(false), debugUi_(false), screenshotFailed_(false),
      shouldClose_(false),
      completionElapsed_(0.0f), menuTime_(0.0f), menuNoticeTimer_(0.0f),
      menuNotice_(), menuFocus_(0), settingsOpen_(false),
      menuGridEnabled_(true), menuGlowEnabled_(true),
      missionElapsed_(0.0f), windowScreenshotPath_(),
      windowScreenshotWidth_(0), windowScreenshotHeight_(0), survivalNodes_(),
      survivalRoot_(NONE),
      survivalCursor_(NONE), survivalDirection_(0), survivalOperation_(0),
      survivalCandidate_(45), survivalLives_(3), survivalScore_(0),
      survivalOperations_(0), survivalSeed_(0x8F9A), survivalElapsed_(0.0f),
      survivalDeadline_(18.0f), survivalPaused_(false), survivalMessage_(),
      avlTree_(), avlSequence_(), avlNextValue_(0), avlPendingPivot_(NONE),
      avlPendingRotation_(AVL_ROTATION_NONE), avlRotationStage_(0),
      avlLastInserted_(NONE), avlOperations_(0), avlDataInput_("50,30,40"),
      avlMessage_(), avlDataFocused_(false),
      sandboxHeap_(), sandboxSorted_(), sandboxUndo_(), sandboxRedo_(),
      sandboxDataInput_("80,55,60,45,40,50"), sandboxValueInput_("45"),
      sandboxMessage_("Enter values, then build or edit the max-heap."),
      sandboxSelectedNode_(NONE), sandboxOperations_(0), sandboxTab_(0),
      sandboxDataFocused_(false), sandboxValueFocused_(false) {}

GameApp::~GameApp() {
    animation_.stop();
    delete controller_;
    controller_ = 0;
    if (menuBackdrop_.id != 0) {
        UnloadTexture(menuBackdrop_);
    }
    if (mainMenuBackdrop_.id != 0) {
        UnloadTexture(mainMenuBackdrop_);
    }
    if (manualBackdrop_.id != 0) {
        UnloadTexture(manualBackdrop_);
    }
    if (campaignMapBackdrop_.id != 0) {
        UnloadTexture(campaignMapBackdrop_);
    }
    for (int i = 0; i < 6; ++i) {
        if (screenArtwork_[i].id != 0) {
            UnloadTexture(screenArtwork_[i]);
        }
    }
    font_.unload();
    ui_.shutdown();
}

bool GameApp::initialize() {
    if (!ui_.initialize()) {
        return false;
    }
    const std::string applicationDirectory = GetApplicationDirectory();
    std::string backdropPath =
        applicationDirectory + "assets/images/city_cockpit_backdrop.png";
    if (!FileExists(backdropPath.c_str())) {
        backdropPath = applicationDirectory +
            "../assets/images/city_cockpit_backdrop.png";
    }
    if (!FileExists(backdropPath.c_str())) {
        std::fprintf(stderr, "Unable to find menu backdrop: %s\n",
                     backdropPath.c_str());
        return false;
    }
    menuBackdrop_ = LoadTexture(backdropPath.c_str());
    if (menuBackdrop_.id == 0) {
        std::fprintf(stderr, "Unable to load menu backdrop: %s\n",
                     backdropPath.c_str());
        return false;
    }
    SetTextureFilter(menuBackdrop_, TEXTURE_FILTER_BILINEAR);
    std::string mainMenuPath =
        applicationDirectory + "assets/images/heist_menu_artwork.png";
    if (!FileExists(mainMenuPath.c_str())) {
        mainMenuPath = applicationDirectory +
            "../assets/images/heist_menu_artwork.png";
    }
    if (!FileExists(mainMenuPath.c_str())) {
        std::fprintf(stderr, "Unable to find main-menu artwork: %s\n",
                     mainMenuPath.c_str());
        return false;
    }
    mainMenuBackdrop_ = LoadTexture(mainMenuPath.c_str());
    if (mainMenuBackdrop_.id == 0) {
        std::fprintf(stderr, "Unable to load main-menu artwork: %s\n",
                     mainMenuPath.c_str());
        return false;
    }
    SetTextureFilter(mainMenuBackdrop_, TEXTURE_FILTER_POINT);
    std::string manualPath =
        applicationDirectory + "assets/images/field_manual_artwork.png";
    if (!FileExists(manualPath.c_str())) {
        manualPath = applicationDirectory +
            "../assets/images/field_manual_artwork.png";
    }
    if (!FileExists(manualPath.c_str())) {
        std::fprintf(stderr, "Unable to find field manual artwork: %s\n",
                     manualPath.c_str());
        return false;
    }
    manualBackdrop_ = LoadTexture(manualPath.c_str());
    if (manualBackdrop_.id == 0) {
        std::fprintf(stderr, "Unable to load field manual artwork: %s\n",
                     manualPath.c_str());
        return false;
    }
    SetTextureFilter(manualBackdrop_, TEXTURE_FILTER_POINT);
    std::string campaignMapPath =
        applicationDirectory + "assets/images/campaign_map_artwork.png";
    if (!FileExists(campaignMapPath.c_str())) {
        campaignMapPath = applicationDirectory +
            "../assets/images/campaign_map_artwork.png";
    }
    if (!FileExists(campaignMapPath.c_str())) {
        std::fprintf(stderr, "Unable to find campaign map artwork: %s\n",
                     campaignMapPath.c_str());
        return false;
    }
    campaignMapBackdrop_ = LoadTexture(campaignMapPath.c_str());
    if (campaignMapBackdrop_.id == 0) {
        std::fprintf(stderr, "Unable to load campaign map artwork: %s\n",
                     campaignMapPath.c_str());
        return false;
    }
    SetTextureFilter(campaignMapBackdrop_, TEXTURE_FILTER_BILINEAR);
    for (int i = 0; i < 6; ++i) {
        std::string artworkPath = applicationDirectory +
            "assets/images/" + SCREEN_ARTWORK_FILES[i];
        if (!FileExists(artworkPath.c_str())) {
            artworkPath = applicationDirectory + "../assets/images/" +
                SCREEN_ARTWORK_FILES[i];
        }
        if (!FileExists(artworkPath.c_str())) {
            std::fprintf(stderr, "Unable to find screen artwork: %s\n",
                         artworkPath.c_str());
            return false;
        }
        screenArtwork_[i] = LoadTexture(artworkPath.c_str());
        if (screenArtwork_[i].id == 0) {
            std::fprintf(stderr, "Unable to load screen artwork: %s\n",
                         artworkPath.c_str());
            return false;
        }
        SetTextureFilter(screenArtwork_[i], TEXTURE_FILTER_BILINEAR);
    }
    font_.load();
    progress_.load("campaign_progress.dat");
    selectedLevel_ = minValue(progress_.nextLevel(),
                              LevelManager::levelCount() - 1);
    animation_.setInterval(0.45f);
    return true;
}

int GameApp::run(int argc, char** argv) {
    if (argc == 3 && std::string(argv[1]) == "--ui-shots") {
        const std::string outputDirectory = argv[2];
        if (outputDirectory.empty()) {
            std::fprintf(stderr, "Usage: vault_escape --ui-shots <outDir>\n");
            return 2;
        }
        if (!DirectoryExists(outputDirectory.c_str()) &&
            MakeDirectory(outputDirectory.c_str()) != 0) {
            std::fprintf(stderr, "Unable to create screenshot directory: %s\n",
                         outputDirectory.c_str());
            return 1;
        }
        std::string prefix = outputDirectory;
        if (prefix[prefix.size() - 1] != '/' &&
            prefix[prefix.size() - 1] != '\\') {
            prefix += "/";
        }
        const int widths[] = {1280, 1920, 1000};
        const int heights[] = {800, 1080, 640};
        const char* sizeNames[] = {"1280x800", "1920x1080", "1000x640"};
        const char* stateNames[] = {
            "menu", "map", "briefing", "gameplay", "result"
        };
        for (int size = 0; size < 3; ++size) {
            SetWindowSize(widths[size], heights[size]);
            for (int state = 0; state < 5; ++state) {
                if (state == 2) {
                    startLevel(0, true);
                } else if (state == 3 || state == 4) {
                    startLevel(0, false);
                    if (state == 4) {
                        for (int step = 0;
                             step < 128 && controller_->isPlaying(); ++step) {
                            if (!controller_->autoStep(false)) {
                                break;
                            }
                        }
                    }
                }
                screen_ = state == 0 ? MENU : state == 1 ? MAP :
                    state == 4 ? RESULT : LEVEL;
                briefing_ = state == 2;
                char filename[64];
                std::snprintf(filename, sizeof(filename), "%s-%s.png",
                              stateNames[state], sizeNames[size]);
                windowScreenshotPath_ = prefix + filename;
                windowScreenshotWidth_ = widths[size];
                windowScreenshotHeight_ = heights[size];
                renderFrame();
                if (screenshotFailed_) {
                    return 1;
                }
            }
        }
        return 0;
    }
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
                     "Usage: vault_escape [--level <0-9> | --shot <0-9> <steps> <out.png> | --ui-shots <outDir>]\n");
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
    selectedLevel_ = levelIndex;
    screen_ = LEVEL;
    briefing_ = showBriefing;
    runStarted_ = false;
    completionRecorded_ = false;
    completionElapsed_ = 0.0f;
    missionElapsed_ = 0.0f;
    animation_.stop();
    speedIndex_ = 1;
    animation_.setInterval(0.45f);
    controller_->buildScene(scene_);
}

void GameApp::startSurvival() {
    std::srand(static_cast<unsigned int>(survivalSeed_));
    survivalScore_ = 0;
    survivalOperations_ = 0;
    survivalLives_ = 3;
    survivalElapsed_ = 0.0f;
    survivalDeadline_ = 18.0f;
    survivalPaused_ = false;
    survivalMessage_ = "Choose the correct branch, then confirm the operation.";
    resetSurvivalTree();
    survivalOperation_ = 0;
    survivalCandidate_ = 45;
    survivalCursor_ = survivalRoot_;
    survivalDirection_ = 0;
    screen_ = SURVIVAL;
}

void GameApp::startAvlLab() {
    avlDataInput_ = "50,30,40";
    avlDataFocused_ = false;
    screen_ = AVL_LAB;
    avlLoadSequence();
}

void GameApp::avlLoadSequence() {
    Vec<int> values;
    std::stringstream input(avlDataInput_);
    std::string token;
    while (std::getline(input, token, ',')) {
        const std::string::size_type first = token.find_first_not_of(" \t");
        if (first == std::string::npos) {
            avlMessage_ = "Load rejected: remove empty entries from the sequence.";
            return;
        }
        const std::string::size_type last = token.find_last_not_of(" \t");
        token = token.substr(first, last - first + 1);
        int value = 0;
        if (!parseNonNegativeInt(token.c_str(), value) || value > 999) {
            avlMessage_ = "Load rejected: use unique whole numbers from 0 to 999.";
            return;
        }
        if (values.contains(value)) {
            avlMessage_ = "Load rejected: AVL keys must be unique.";
            return;
        }
        values.push(value);
        if (values.size() > 15) {
            avlMessage_ = "Load rejected: the lab accepts at most 15 keys.";
            return;
        }
    }
    if (values.empty() || avlDataInput_[avlDataInput_.size() - 1] == ',') {
        avlMessage_ = "Load rejected: enter one or more comma-separated keys.";
        return;
    }

    avlTree_.clear();
    avlSequence_ = values;
    avlNextValue_ = 0;
    avlPendingPivot_ = NONE;
    avlPendingRotation_ = AVL_ROTATION_NONE;
    avlRotationStage_ = 0;
    avlLastInserted_ = NONE;
    avlOperations_ = 0;
    avlDataFocused_ = false;
    avlMessage_ = "Sequence loaded. Insert each key, then resolve any imbalance.";
}

void GameApp::avlAdvance() {
    if (avlPendingRotation_ != AVL_ROTATION_NONE) {
        avlApplyRotation();
        return;
    }
    if (avlNextValue_ >= avlSequence_.size()) {
        avlMessage_ = "Sequence complete. Load another set or reset the lab.";
        return;
    }

    const int value = avlSequence_[avlNextValue_];
    if (!avlTree_.insert(value)) {
        avlMessage_ = "Insert rejected: duplicate keys are not supported.";
        return;
    }
    ++avlNextValue_;
    ++avlOperations_;
    avlLastInserted_ = value;
    avlPendingPivot_ = avlTree_.firstUnbalancedAncestor(value);
    if (avlPendingPivot_ == NONE) {
        avlMessage_ = "Inserted " + std::to_string(value) +
            ". The AVL balance condition still holds.";
        return;
    }

    avlPendingRotation_ =
        avlTree_.rotationFor(avlPendingPivot_, value);
    avlRotationStage_ = 0;
    if (avlPendingRotation_ == AVL_ROTATION_NONE) {
        avlPendingPivot_ = NONE;
        avlMessage_ = "Imbalance detected, but its rotation case is invalid.";
        return;
    }
    const char* rotationName =
        avlPendingRotation_ == AVL_ROTATION_LL ? "LL" :
        avlPendingRotation_ == AVL_ROTATION_RR ? "RR" :
        avlPendingRotation_ == AVL_ROTATION_LR ? "LR" : "RL";
    avlMessage_ = std::string(rotationName) + " imbalance at " +
        std::to_string(avlTree_.node(avlPendingPivot_).value) +
        ". Apply the highlighted rotation step before continuing.";
}

void GameApp::avlApplyRotation() {
    if (avlPendingRotation_ == AVL_ROTATION_NONE ||
        avlPendingPivot_ == NONE) {
        avlMessage_ = "No rotation is pending. Insert the next key first.";
        return;
    }

    const int pivotValue = avlTree_.node(avlPendingPivot_).value;
    bool rotated = false;
    if (avlPendingRotation_ == AVL_ROTATION_LL) {
        rotated = avlTree_.rotateRight(avlPendingPivot_);
    } else if (avlPendingRotation_ == AVL_ROTATION_RR) {
        rotated = avlTree_.rotateLeft(avlPendingPivot_);
    } else if (avlPendingRotation_ == AVL_ROTATION_LR) {
        if (avlRotationStage_ == 0) {
            const int child = avlTree_.node(avlPendingPivot_).left;
            const int childValue = avlTree_.node(child).value;
            rotated = avlTree_.rotateLeft(child);
            if (rotated) {
                avlRotationStage_ = 1;
                ++avlOperations_;
                avlMessage_ = "Step 1/2: left-rotate at " +
                    std::to_string(childValue) +
                    ". Next, right-rotate at " +
                    std::to_string(pivotValue) + ".";
                return;
            }
        } else {
            rotated = avlTree_.rotateRight(avlPendingPivot_);
        }
    } else if (avlPendingRotation_ == AVL_ROTATION_RL) {
        if (avlRotationStage_ == 0) {
            const int child = avlTree_.node(avlPendingPivot_).right;
            const int childValue = avlTree_.node(child).value;
            rotated = avlTree_.rotateRight(child);
            if (rotated) {
                avlRotationStage_ = 1;
                ++avlOperations_;
                avlMessage_ = "Step 1/2: right-rotate at " +
                    std::to_string(childValue) +
                    ". Next, left-rotate at " +
                    std::to_string(pivotValue) + ".";
                return;
            }
        } else {
            rotated = avlTree_.rotateLeft(avlPendingPivot_);
        }
    }
    if (!rotated) {
        avlMessage_ = "Rotation could not be applied; reset and try again.";
        return;
    }

    ++avlOperations_;
    if (avlPendingRotation_ == AVL_ROTATION_LR ||
        avlPendingRotation_ == AVL_ROTATION_RL) {
        avlRotationStage_ = 0;
    }
    avlPendingRotation_ = AVL_ROTATION_NONE;
    avlPendingPivot_ = NONE;
    avlMessage_ = "Rotation complete. Root is " +
        std::to_string(avlTree_.node(avlTree_.root()).value) +
        "; the tree is balanced.";
}

void GameApp::startSandbox() {
    sandboxUndo_.clear();
    sandboxRedo_.clear();
    sandboxSorted_.clear();
    sandboxHeap_.clear();
    sandboxSelectedNode_ = NONE;
    sandboxOperations_ = 0;
    sandboxTab_ = 0;
    sandboxDataFocused_ = false;
    sandboxValueFocused_ = false;
    sandboxDataInput_ = "80,55,60,45,40,50";
    sandboxValueInput_ = "45";
    sandboxBuildHeap();
    sandboxUndo_.clear();
    sandboxRedo_.clear();
    sandboxOperations_ = 0;
    screen_ = SANDBOX;
}

void GameApp::resetSurvivalTree() {
    survivalNodes_.clear();
    survivalRoot_ = NONE;
    const int initialValues[] = {40, 20, 50, 10, 30};
    for (int i = 0; i < 5; ++i) {
        insertSurvivalValue(initialValues[i]);
    }
}

void GameApp::insertSurvivalValue(int value) {
    if (survivalRoot_ == NONE) {
        survivalNodes_.push(SurvivalNode{value, NONE, NONE, true});
        survivalRoot_ = 0;
        return;
    }
    int current = survivalRoot_;
    while (current != NONE) {
        int& child = value < survivalNodes_[current].value
            ? survivalNodes_[current].left : survivalNodes_[current].right;
        if (child == NONE) {
            child = static_cast<int>(survivalNodes_.size());
            survivalNodes_.push(
                SurvivalNode{value, NONE, NONE, true});
            return;
        }
        current = child;
    }
}

void GameApp::deleteSurvivalValue(int value) {
    int parent = NONE;
    int target = survivalRoot_;
    while (target != NONE && survivalNodes_[target].value != value) {
        parent = target;
        target = value < survivalNodes_[target].value
            ? survivalNodes_[target].left : survivalNodes_[target].right;
    }
    if (target == NONE) {
        return;
    }
    if (survivalNodes_[target].left != NONE &&
        survivalNodes_[target].right != NONE) {
        int successorParent = target;
        int successor = survivalNodes_[target].right;
        while (survivalNodes_[successor].left != NONE) {
            successorParent = successor;
            successor = survivalNodes_[successor].left;
        }
        survivalNodes_[target].value = survivalNodes_[successor].value;
        int replacement = survivalNodes_[successor].right;
        if (successorParent == target) {
            survivalNodes_[successorParent].right = replacement;
        } else {
            survivalNodes_[successorParent].left = replacement;
        }
        survivalNodes_[successor].active = false;
        return;
    }
    int replacement = survivalNodes_[target].left != NONE
        ? survivalNodes_[target].left : survivalNodes_[target].right;
    if (parent == NONE) {
        survivalRoot_ = replacement;
    } else if (survivalNodes_[parent].left == target) {
        survivalNodes_[parent].left = replacement;
    } else {
        survivalNodes_[parent].right = replacement;
    }
    survivalNodes_[target].active = false;
}

int GameApp::findSurvivalNode(int value) const {
    int current = survivalRoot_;
    while (current != NONE) {
        if (survivalNodes_[current].value == value) {
            return current;
        }
        current = value < survivalNodes_[current].value
            ? survivalNodes_[current].left : survivalNodes_[current].right;
    }
    return NONE;
}

int GameApp::survivalNodeCount() const {
    int count = 0;
    for (int i = 0; i < survivalNodes_.size(); ++i) {
        if (survivalNodes_[i].active) {
            ++count;
        }
    }
    return count;
}

void GameApp::nextSurvivalOperation() {
    if (survivalNodeCount() >= 14) {
        resetSurvivalTree();
        survivalMessage_ = "District cleared. A fresh BST is online.";
    } else if (survivalNodes_.size() > 64) {
        Vec<int> activeValues;
        for (int i = 0; i < survivalNodes_.size(); ++i) {
            if (survivalNodes_[i].active) {
                activeValues.push(survivalNodes_[i].value);
            }
        }
        survivalNodes_.clear();
        survivalRoot_ = NONE;
        for (int i = 0; i < activeValues.size(); ++i) {
            insertSurvivalValue(activeValues[i]);
        }
    }
    survivalOperation_ = survivalNodeCount() > 5 && std::rand() % 4 == 0
        ? 1 : 0;
    if (survivalOperation_ == 1) {
        Vec<int> activeValues;
        for (int i = 0; i < survivalNodes_.size(); ++i) {
            if (survivalNodes_[i].active) {
                activeValues.push(survivalNodes_[i].value);
            }
        }
        survivalCandidate_ = activeValues[
            std::rand() % activeValues.size()];
    } else {
        do {
            survivalCandidate_ = 10 + std::rand() % 90;
        } while (findSurvivalNode(survivalCandidate_) != NONE);
    }
    survivalCursor_ = survivalRoot_;
    survivalDirection_ = 0;
    survivalDeadline_ = 18.0f;
}

void GameApp::survivalMistake(const std::string& message) {
    if (survivalLives_ <= 0) {
        return;
    }
    --survivalLives_;
    survivalMessage_ = message;
    survivalCursor_ = survivalRoot_;
    survivalDirection_ = 0;
    survivalDeadline_ = 18.0f;
}

void GameApp::chooseSurvivalDirection(int direction) {
    if (survivalPaused_ || survivalLives_ <= 0 ||
        survivalCursor_ == NONE || (direction != -1 && direction != 1)) {
        return;
    }
    survivalDirection_ = direction;
    const int child = direction < 0
        ? survivalNodes_[survivalCursor_].left
        : survivalNodes_[survivalCursor_].right;
    survivalMessage_ = child == NONE
        ? "Leaf selected. Confirm to complete the operation."
        : "Branch selected. Confirm to continue down the tree.";
}

void GameApp::confirmSurvivalOperation() {
    if (survivalPaused_ || survivalLives_ <= 0) {
        return;
    }
    if (survivalCursor_ == NONE) {
        if (survivalOperation_ == 0) {
            insertSurvivalValue(survivalCandidate_);
            ++survivalScore_;
            ++survivalOperations_;
            survivalMessage_ = "Correct: the first key becomes the BST root.";
            nextSurvivalOperation();
        } else {
            survivalMistake("The tree is empty; a delete operation cannot be completed.");
        }
        return;
    }
    const int currentValue = survivalNodes_[survivalCursor_].value;
    if (survivalOperation_ == 1 && currentValue == survivalCandidate_) {
        deleteSurvivalValue(survivalCandidate_);
        ++survivalScore_;
        ++survivalOperations_;
        survivalMessage_ = "Correct: target removed while preserving BST order.";
        nextSurvivalOperation();
        return;
    }
    if (survivalOperation_ == 1 &&
        ((survivalCandidate_ < currentValue &&
          survivalNodes_[survivalCursor_].left == NONE) ||
         (survivalCandidate_ > currentValue &&
          survivalNodes_[survivalCursor_].right == NONE))) {
        survivalMistake("Target is not in this branch. Follow the BST search path.");
        return;
    }
    if (survivalOperation_ == 0 &&
        ((survivalCandidate_ < currentValue &&
          survivalNodes_[survivalCursor_].left == NONE) ||
         (survivalCandidate_ > currentValue &&
          survivalNodes_[survivalCursor_].right == NONE))) {
        const int expectedDirection = survivalCandidate_ < currentValue ? -1 : 1;
        if (survivalDirection_ != expectedDirection) {
            survivalMistake("Wrong branch. Compare the key with the current node.");
            return;
        }
        insertSurvivalValue(survivalCandidate_);
        ++survivalScore_;
        ++survivalOperations_;
        survivalMessage_ = "Correct: key inserted at the proper BST leaf.";
        nextSurvivalOperation();
        return;
    }
    const int expectedDirection = survivalCandidate_ < currentValue ? -1 : 1;
    if (survivalDirection_ != expectedDirection) {
        survivalMistake("Wrong branch. Compare the key with the current node.");
        return;
    }
    const int child = expectedDirection < 0
        ? survivalNodes_[survivalCursor_].left
        : survivalNodes_[survivalCursor_].right;
    if (child == NONE) {
        survivalMistake("The selected child is empty; check the operation type.");
        return;
    }
    survivalCursor_ = child;
    survivalDirection_ = 0;
    survivalMessage_ = "Correct branch. Continue searching from this node.";
}

void GameApp::updateSurvival(float dt) {
    if (survivalPaused_ || survivalLives_ <= 0) {
        return;
    }
    survivalElapsed_ += dt;
    survivalDeadline_ = maxValue(0.0f, survivalDeadline_ - dt);
    if (survivalDeadline_ <= 0.0f) {
        survivalMistake("Time expired. The operation has been reset.");
    }
}

bool GameApp::parseSandboxValues(Vec<int>& values,
                                std::string& error) const {
    values.clear();
    std::stringstream input(sandboxDataInput_);
    std::string token;
    while (std::getline(input, token, ',')) {
        const std::string::size_type first = token.find_first_not_of(" \t");
        if (first == std::string::npos) {
            error = "Empty value in the data list.";
            return false;
        }
        const std::string::size_type last = token.find_last_not_of(" \t");
        token = token.substr(first, last - first + 1);
        int value = 0;
        if (!parseNonNegativeInt(token.c_str(), value) || value > 999) {
            error = "Use comma-separated whole numbers from 0 to 999.";
            return false;
        }
        values.push(value);
        if (values.size() > 15) {
            error = "The heap accepts at most 15 values.";
            return false;
        }
    }
    if (values.empty()) {
        error = "Enter at least one value.";
        return false;
    }
    if (sandboxDataInput_[sandboxDataInput_.size() - 1] == ',') {
        error = "The data list cannot end with a comma.";
        return false;
    }
    return true;
}

void GameApp::sandboxSaveUndo() {
    sandboxUndo_.push(
        SandboxSnapshot{sandboxHeap_, sandboxSorted_, sandboxOperations_});
    if (sandboxUndo_.size() > 30) {
        sandboxUndo_.removeAt(0);
    }
    sandboxRedo_.clear();
}

void GameApp::sandboxBuildHeap() {
    Vec<int> values;
    std::string error;
    if (!parseSandboxValues(values, error)) {
        sandboxMessage_ = "Build rejected: " + error;
        return;
    }
    sandboxSaveUndo();
    sandboxHeap_ = values;
    sandboxSorted_.clear();
    buildMaxHeap(sandboxHeap_);
    sandboxSelectedNode_ = NONE;
    ++sandboxOperations_;
    sandboxMessage_ = "Max-heap built from " +
        std::to_string(sandboxHeap_.size()) + " values.";
}

void GameApp::sandboxInsert() {
    int value = 0;
    if (!parseNonNegativeInt(sandboxValueInput_.c_str(), value) ||
        value > 999) {
        sandboxMessage_ = "Insert rejected: enter an integer from 0 to 999.";
        return;
    }
    if (sandboxHeap_.size() >= 15) {
        sandboxMessage_ = "Insert rejected: the visual heap is limited to 15 nodes.";
        return;
    }
    sandboxSaveUndo();
    sandboxHeap_.push(value);
    siftUpMaxHeap(sandboxHeap_, sandboxHeap_.size() - 1);
    sandboxSelectedNode_ = NONE;
    ++sandboxOperations_;
    sandboxMessage_ = "Inserted " + std::to_string(value) +
        " and restored the max-heap property.";
    sandboxValueInput_.clear();
}

void GameApp::sandboxExtractMax() {
    if (sandboxHeap_.empty()) {
        sandboxMessage_ = "Extract unavailable: build a heap first.";
        return;
    }
    sandboxSaveUndo();
    const int maximum = extractMax(sandboxHeap_);
    sandboxSorted_.push(maximum);
    sandboxSelectedNode_ = NONE;
    ++sandboxOperations_;
    sandboxMessage_ = "Extracted maximum " + std::to_string(maximum) +
        " into the sorted output.";
}

void GameApp::sandboxHeapify() {
    if (sandboxHeap_.empty()) {
        sandboxMessage_ = "Balance unavailable: build a heap first.";
        return;
    }
    sandboxSaveUndo();
    buildMaxHeap(sandboxHeap_);
    sandboxSelectedNode_ = NONE;
    ++sandboxOperations_;
    sandboxMessage_ = "Heapify restored the max-heap order.";
}

void GameApp::sandboxUndoAction(bool redo) {
    Vec<SandboxSnapshot>& source = redo ? sandboxRedo_ : sandboxUndo_;
    Vec<SandboxSnapshot>& destination =
        redo ? sandboxUndo_ : sandboxRedo_;
    if (source.empty()) {
        sandboxMessage_ = redo ? "Nothing to redo." : "Nothing to undo.";
        return;
    }
    destination.push(
        SandboxSnapshot{sandboxHeap_, sandboxSorted_, sandboxOperations_});
    const SandboxSnapshot snapshot = source.pop();
    sandboxHeap_ = snapshot.heap;
    sandboxSorted_ = snapshot.sorted;
    sandboxOperations_ = snapshot.operations;
    sandboxSelectedNode_ = NONE;
    sandboxMessage_ = redo ? "Redid the previous heap operation."
                           : "Undid the previous heap operation.";
}

void GameApp::sandboxReset() {
    sandboxSaveUndo();
    sandboxDataInput_ = "80,55,60,45,40,50";
    sandboxValueInput_ = "45";
    sandboxHeap_.clear();
    sandboxHeap_.push(80);
    sandboxHeap_.push(55);
    sandboxHeap_.push(60);
    sandboxHeap_.push(45);
    sandboxHeap_.push(40);
    sandboxHeap_.push(50);
    buildMaxHeap(sandboxHeap_);
    sandboxSorted_.clear();
    sandboxSelectedNode_ = NONE;
    ++sandboxOperations_;
    sandboxMessage_ = "Lab reset to the default six-value max-heap.";
}

void GameApp::handleSurvivalClick(Vector2 mouse) {
    if (inside(mouse, SURVIVAL_BACK_BUTTON)) {
        screen_ = MENU;
        return;
    }
    if (survivalLives_ <= 0) {
        if (inside(mouse, SURVIVAL_CONFIRM_BUTTON)) {
            startSurvival();
        }
        return;
    }
    if (inside(mouse, SURVIVAL_PAUSE_BUTTON)) {
        survivalPaused_ = !survivalPaused_;
        return;
    }
    if (inside(mouse, SURVIVAL_LEFT_BUTTON)) {
        chooseSurvivalDirection(-1);
    } else if (inside(mouse, SURVIVAL_RIGHT_BUTTON)) {
        chooseSurvivalDirection(1);
    } else if (inside(mouse, SURVIVAL_CONFIRM_BUTTON)) {
        confirmSurvivalOperation();
    }
}

void GameApp::handleAvlClick(Vector2 mouse) {
    if (inside(mouse, AVL_BACK_BUTTON)) {
        avlDataFocused_ = false;
        screen_ = MENU;
        return;
    }
    avlDataFocused_ = inside(mouse, AVL_DATA_FIELD);
    if (avlDataFocused_) {
        return;
    }
    if (inside(mouse, AVL_LOAD_BUTTON)) {
        avlLoadSequence();
    } else if (inside(mouse, AVL_ADVANCE_BUTTON)) {
        avlAdvance();
    } else if (inside(mouse, AVL_RESET_BUTTON)) {
        avlDataInput_ = "50,30,40";
        avlLoadSequence();
    }
}

void GameApp::handleSandboxClick(Vector2 mouse) {
    if (inside(mouse, SANDBOX_BACK_BUTTON)) {
        sandboxDataFocused_ = false;
        sandboxValueFocused_ = false;
        screen_ = MENU;
        return;
    }
    sandboxDataFocused_ = inside(mouse, SANDBOX_DATA_FIELD);
    sandboxValueFocused_ = inside(mouse, SANDBOX_VALUE_FIELD);
    if (inside(mouse, Rectangle{50.0f, 160.0f, 94.0f, 36.0f})) {
        sandboxTab_ = 0;
        return;
    }
    if (inside(mouse, Rectangle{150.0f, 160.0f, 94.0f, 36.0f})) {
        sandboxTab_ = 1;
        return;
    }
    if (inside(mouse, Rectangle{250.0f, 160.0f, 94.0f, 36.0f})) {
        sandboxTab_ = 2;
        return;
    }
    if (inside(mouse, SANDBOX_BUILD_BUTTON)) {
        sandboxBuildHeap();
    } else if (inside(mouse, SANDBOX_INSERT_BUTTON)) {
        sandboxInsert();
    } else if (inside(mouse, SANDBOX_EXTRACT_BUTTON)) {
        sandboxExtractMax();
    } else if (inside(mouse, SANDBOX_HEAPIFY_BUTTON)) {
        sandboxHeapify();
    } else if (inside(mouse, SANDBOX_UNDO_BUTTON)) {
        sandboxUndoAction(false);
    } else if (inside(mouse, SANDBOX_REDO_BUTTON)) {
        sandboxUndoAction(true);
    } else if (inside(mouse, SANDBOX_RESET_BUTTON)) {
        sandboxReset();
    } else if (inside(mouse, SANDBOX_SWAP_BUTTON)) {
        if (sandboxSelectedNode_ <= 0 ||
            sandboxSelectedNode_ >= static_cast<int>(sandboxHeap_.size())) {
            sandboxMessage_ = "Select a non-root node to swap with the root.";
        } else {
            sandboxSaveUndo();
            const int temporary = sandboxHeap_[0];
            sandboxHeap_[0] = sandboxHeap_[sandboxSelectedNode_];
            sandboxHeap_[sandboxSelectedNode_] = temporary;
            buildMaxHeap(sandboxHeap_);
            ++sandboxOperations_;
            sandboxSelectedNode_ = NONE;
            sandboxMessage_ = "Swapped with the root and repaired heap order.";
        }
    } else if (inside(mouse, SANDBOX_BALANCE_BUTTON)) {
        sandboxHeapify();
    } else if (inside(mouse, SANDBOX_STEP_BUTTON)) {
        if (sandboxTab_ == 0) {
            sandboxExtractMax();
        } else if (sandboxTab_ == 1) {
            if (sandboxHeap_.empty()) {
                sandboxMessage_ = "Traversal unavailable: build a heap first.";
            } else {
                std::string traversal = "Level-order traversal:";
                for (int i = 0; i < sandboxHeap_.size(); ++i) {
                    traversal += " " + std::to_string(sandboxHeap_[i]);
                }
                sandboxMessage_ = traversal;
                ++sandboxOperations_;
            }
        } else {
            sandboxBuildHeap();
        }
    } else {
        const Rectangle heapPanel = SANDBOX_HEAP_PANEL;
        for (int i = 0; i < static_cast<int>(sandboxHeap_.size()); ++i) {
            if (CheckCollisionPointCircle(mouse, heapNodeCenter(i, heapPanel),
                                          24.0f)) {
                sandboxSelectedNode_ = i;
                sandboxMessage_ = "Selected heap index " + std::to_string(i) +
                    ". Use Swap Selected to test and repair the order.";
                return;
            }
        }
    }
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
    missionElapsed_ = 0.0f;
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
    menuTime_ = std::fmod(menuTime_ + dt, 100000.0f);
    if (menuNoticeTimer_ > 0.0f) {
        menuNoticeTimer_ = maxValue(0.0f, menuNoticeTimer_ - dt);
    }
    if (screen_ == SURVIVAL) {
        updateSurvival(dt);
        return;
    }
    if (screen_ != LEVEL || controller_ == 0 || briefing_) {
        return;
    }
    if (controller_->isPlaying()) {
        missionElapsed_ += dt;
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
    const bool typing = (screen_ == AVL_LAB && avlDataFocused_) ||
        (screen_ == SANDBOX && (sandboxDataFocused_ || sandboxValueFocused_));
    if (!typing) {
        while (GetCharPressed() > 0) {
        }
    }
    if (IsKeyPressed(KEY_F3)) {
        debugUi_ = !debugUi_;
    }
    if (IsKeyPressed(KEY_F11)) {
        ToggleFullscreen();
    }
    if (IsKeyPressed(KEY_F12)) {
        screenshotRequested_ = true;
    }
    if (IsKeyPressed(KEY_ESCAPE)) {
        if (screen_ == MENU && settingsOpen_) {
            settingsOpen_ = false;
        } else if (screen_ == LEVEL) {
            animation_.stop();
            briefing_ = false;
            screen_ = MENU;
        } else if (screen_ == RESULT || screen_ == INSTRUCTIONS ||
                   screen_ == MAP || screen_ == SURVIVAL ||
                       screen_ == SANDBOX || screen_ == AVL_LAB) {
            screen_ = MENU;
        }
        return;
    }

    if (screen_ == LEVEL && IsKeyPressed(KEY_M)) {
        const bool missionUsesM = !briefing_ &&
            hasEnabledContextKey(KEY_M);
        if (!missionUsesM) {
            animation_.stop();
            briefing_ = false;
            screen_ = MAP;
            return;
        }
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
    } else if (screen_ == INSTRUCTIONS) {
        if (IsKeyPressed(KEY_LEFT)) {
            manualTab_ = (manualTab_ + MANUAL_TAB_COUNT - 1) %
                         MANUAL_TAB_COUNT;
        } else if (IsKeyPressed(KEY_RIGHT)) {
            manualTab_ = (manualTab_ + 1) % MANUAL_TAB_COUNT;
        }
    } else if (screen_ == MAP) {
        if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_UP)) {
            selectedLevel_ = (selectedLevel_ + LevelManager::levelCount() - 1) %
                             LevelManager::levelCount();
        } else if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_DOWN)) {
            selectedLevel_ = (selectedLevel_ + 1) % LevelManager::levelCount();
        } else if (IsKeyPressed(KEY_ENTER)) {
            startLevel(selectedLevel_, true);
            return;
        }
    } else if (screen_ == SURVIVAL) {
        if (survivalLives_ <= 0 && IsKeyPressed(KEY_ENTER)) {
            startSurvival();
        } else if (IsKeyPressed(KEY_P)) {
            survivalPaused_ = !survivalPaused_;
        } else if (IsKeyPressed(KEY_LEFT)) {
            chooseSurvivalDirection(-1);
        } else if (IsKeyPressed(KEY_RIGHT)) {
            chooseSurvivalDirection(1);
        } else if (IsKeyPressed(KEY_ENTER)) {
            confirmSurvivalOperation();
        }
    } else if (screen_ == AVL_LAB) {
        if (avlDataFocused_) {
            if (IsKeyPressed(KEY_BACKSPACE) && !avlDataInput_.empty()) {
                avlDataInput_.erase(avlDataInput_.size() - 1);
            }
            int character = GetCharPressed();
            while (character > 0) {
                if ((character >= '0' && character <= '9') ||
                    character == ',' || character == ' ') {
                    if (avlDataInput_.size() < 40) {
                        avlDataInput_ += static_cast<char>(character);
                    }
                }
                character = GetCharPressed();
            }
        }
        if (IsKeyPressed(KEY_ENTER)) {
            if (avlDataFocused_) {
                avlLoadSequence();
            } else {
                avlAdvance();
            }
        }
    } else if (screen_ == SANDBOX) {
        if (sandboxDataFocused_ || sandboxValueFocused_) {
            if (IsKeyPressed(KEY_BACKSPACE)) {
                std::string& field = sandboxDataFocused_
                    ? sandboxDataInput_ : sandboxValueInput_;
                if (!field.empty()) {
                    field.erase(field.size() - 1);
                }
            }
            int character = GetCharPressed();
            while (character > 0) {
                if (character >= '0' && character <= '9') {
                    std::string& field = sandboxDataFocused_
                        ? sandboxDataInput_ : sandboxValueInput_;
                    if (field.size() < 40) {
                        field += static_cast<char>(character);
                    }
                } else if (character == ',' && sandboxDataFocused_ &&
                           sandboxDataInput_.size() < 40) {
                    sandboxDataInput_ += ',';
                } else if (character == ' ' && sandboxDataFocused_ &&
                           sandboxDataInput_.size() < 40) {
                    sandboxDataInput_ += ' ';
                }
                character = GetCharPressed();
            }
        }
        if (IsKeyPressed(KEY_ENTER)) {
            if (sandboxDataFocused_) {
                sandboxBuildHeap();
            } else if (sandboxValueFocused_) {
                sandboxInsert();
            } else {
                sandboxExtractMax();
            }
        }
    } else if (screen_ == RESULT) {
        if (IsKeyPressed(KEY_ENTER) &&
            currentLevel_ + 1 < LevelManager::levelCount()) {
            startLevel(currentLevel_ + 1, true);
            return;
        }
        if (IsKeyPressed(KEY_R)) {
            restartLevel();
            return;
        }
        if (IsKeyPressed(KEY_M)) {
            screen_ = MAP;
            return;
        }
    } else if (screen_ == MENU) {
        if (!settingsOpen_) {
            if (IsKeyPressed(KEY_UP)) {
                menuFocus_ = (menuFocus_ + MENU_ITEM_COUNT - 1) % MENU_ITEM_COUNT;
            } else if (IsKeyPressed(KEY_DOWN)) {
                menuFocus_ = (menuFocus_ + 1) % MENU_ITEM_COUNT;
            }
            if (IsKeyPressed(KEY_ENTER)) {
                activateMenuItem(menuFocus_);
            } else {
                const int shortcuts[] = {KEY_C, KEY_E, KEY_S, KEY_A, KEY_H};
                for (int i = 0; i < MENU_ITEM_COUNT; ++i) {
                    if (IsKeyPressed(shortcuts[i])) {
                        activateMenuItem(i);
                        break;
                    }
                }
                if (IsKeyPressed(KEY_O)) {
                    activateMenuItem(5);
                } else if (IsKeyPressed(KEY_X)) {
                    activateMenuItem(6);
                }
            }
        }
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
    } else if (screen_ == SURVIVAL) {
        handleSurvivalClick(mouse);
    } else if (screen_ == AVL_LAB) {
        handleAvlClick(mouse);
    } else if (screen_ == SANDBOX) {
        handleSandboxClick(mouse);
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

bool GameApp::hasEnabledContextKey(int key) const {
    if (controller_ == 0 || !controller_->isPlaying()) {
        return false;
    }
    for (int i = 0; i < scene_.buttons.size(); ++i) {
        const ActionButton& button = scene_.buttons[i];
        if (button.enabled && keyCode(button.key) == key) {
            return true;
        }
    }
    return false;
}

Rectangle GameApp::contextualButtonRect(int index) const {
    const int count = maxValue(1, scene_.buttons.size());
    const bool tabbedOptions = count == 7 &&
        scene_.buttons[0].id == ACT_TAB_LIST &&
        scene_.buttons[1].id == ACT_TAB_MATRIX &&
        scene_.buttons[2].id == ACT_TAB_EDGES;
    if (tabbedOptions) {
        const float gap = 12.0f;
        if (index < 3) {
            const float width = (1240.0f - 2.0f * gap) / 3.0f;
            return Rectangle{20.0f + static_cast<float>(index) *
                             (width + gap), 642.0f, width, 32.0f};
        }
        const int optionIndex = index - 3;
        const float width = (1240.0f - 3.0f * gap) / 4.0f;
        return Rectangle{20.0f + static_cast<float>(optionIndex) *
                         (width + gap), 679.0f, width, 34.0f};
    }
    const float gap = 12.0f;
    const float width = (1240.0f - gap * static_cast<float>(count - 1)) /
                        static_cast<float>(count);
    return Rectangle{20.0f + static_cast<float>(index) * (width + gap),
                     665.0f, width, 46.0f};
}

void GameApp::handleMenuClick(Vector2 mouse) {
    if (settingsOpen_) {
        const Rectangle gridToggle = {469.0f, 348.0f, 342.0f, 54.0f};
        const Rectangle glowToggle = {469.0f, 416.0f, 342.0f, 54.0f};
        const Rectangle close = {552.0f, 497.0f, 176.0f, 48.0f};
        if (inside(mouse, gridToggle)) {
            menuGridEnabled_ = !menuGridEnabled_;
        } else if (inside(mouse, glowToggle)) {
            menuGlowEnabled_ = !menuGlowEnabled_;
        } else if (inside(mouse, close)) {
            settingsOpen_ = false;
        }
        return;
    }
    if (inside(mouse, MENU_PREV_BUTTON)) {
        menuFocus_ = maxValue(0, menuFocus_ - 1);
        return;
    }
    if (inside(mouse, MENU_NEXT_BUTTON)) {
        menuFocus_ = minValue(MENU_ITEM_COUNT - 1, menuFocus_ + 1);
        return;
    }
    for (int i = 0; i < MENU_ITEM_COUNT; ++i) {
        if (inside(mouse, menuButtonRect(i))) {
            menuFocus_ = i;
            activateMenuItem(i);
            return;
        }
    }
}

void GameApp::activateMenuItem(int index) {
    if (index == 0) {
        screen_ = MAP;
    } else if (index == 1) {
        startSurvival();
    } else if (index == 2) {
        startSandbox();
    } else if (index == 3) {
        startAvlLab();
    } else if (index == 4) {
        screen_ = INSTRUCTIONS;
    } else if (index == 5) {
        settingsOpen_ = true;
    } else if (index == 6) {
        shouldClose_ = true;
    } else if (!menuItemAvailable(index)) {
        const char* mode = index == 1 ? "ENDLESS SURVIVAL" :
                           index == 2 ? "SANDBOX" : "LOCAL LEADERBOARD";
        menuNotice_ = std::string(mode) +
            " belongs to the Tree Lab module and is not connected in this build.";
        menuNoticeTimer_ = 4.5f;
    }
}

void GameApp::handleInstructionsClick(Vector2 mouse) {
    if (inside(mouse, INSTRUCTIONS_BACK_BUTTON)) {
        screen_ = MENU;
        return;
    }
    for (int tab = 0; tab < MANUAL_TAB_COUNT; ++tab) {
        if (inside(mouse, manualTabRect(tab))) {
            manualTab_ = tab;
            return;
        }
    }
}

void GameApp::handleMapClick(Vector2 mouse) {
    if (inside(mouse, MAP_BACK_BUTTON)) {
        screen_ = MENU;
        return;
    }
    if (inside(mouse, MAP_LAUNCH_BUTTON)) {
        startLevel(selectedLevel_, true);
        return;
    }
    for (int level = 0; level < LevelManager::levelCount(); ++level) {
        if (CheckCollisionPointCircle(mouse, mapNodeCenter(level), 34.0f)) {
            selectedLevel_ = level;
            return;
        }
    }
}

void GameApp::handleLevelClick(Vector2 mouse) {
    if (controller_ == 0 || !controller_->isPlaying()) {
        return;
    }
    if (briefing_) {
        if (inside(mouse, BRIEFING_BACK_BUTTON) ||
            inside(mouse, BRIEFING_TOP_BACK_BUTTON)) {
            briefing_ = false;
            screen_ = MAP;
        } else if (inside(mouse, BRIEFING_LAUNCH_BUTTON)) {
            briefing_ = false;
        }
        return;
    }
    if (inside(mouse, LEVEL_BACK_BUTTON)) {
        animation_.stop();
        screen_ = MAP;
        return;
    }
    if (inside(mouse, LEVEL_GUIDE_BUTTON)) {
        animation_.stop();
        briefing_ = true;
        return;
    }
    if (inside(mouse, LEVEL_RUN_BUTTON)) {
        beginRun();
        return;
    }
    if (inside(mouse, LEVEL_STEP_BUTTON)) {
        animation_.stop();
        controller_->step();
        controller_->buildScene(scene_);
        return;
    }
    if (inside(mouse, LEVEL_RESTART_BUTTON)) {
        restartLevel();
        return;
    }
    if (inside(mouse, LEVEL_SPEED_BUTTON)) {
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
    if (inside(mouse, RESULT_RETRY_BUTTON)) {
        restartLevel();
    } else if (inside(mouse, RESULT_NEXT_BUTTON) &&
               currentLevel_ + 1 < LevelManager::levelCount()) {
        startLevel(currentLevel_ + 1, true);
    } else if (inside(mouse, RESULT_MAP_BUTTON) ||
               inside(mouse, RESULT_TOP_BACK_BUTTON)) {
        screen_ = MAP;
    }
}

void GameApp::drawMenu() {
    drawMainMenuBackground();

    const Rectangle outerPanel = {50.0f, 147.0f, 338.0f, 625.0f};
    DrawRectangleRounded(Rectangle{outerPanel.x + 5.0f, outerPanel.y + 7.0f,
                                   outerPanel.width, outerPanel.height},
                         0.035f, 10, Fade(BLACK, 0.74f));
    DrawRectangleRounded(outerPanel, 0.035f, 10, Color{31, 42, 43, 255});
    DrawRectangleRoundedLines(outerPanel, 0.035f, 10,
                              Color{103, 119, 114, 255});
    DrawRectangleRoundedLines(Rectangle{outerPanel.x + 5.0f,
                                        outerPanel.y + 5.0f,
                                        outerPanel.width - 10.0f,
                                        outerPanel.height - 10.0f},
                              0.035f, 10, Fade(COLOR_CYAN, 0.20f));
    const Rectangle innerPanel = {82.0f, 165.0f, 274.0f, 515.0f};
    DrawRectangleRounded(innerPanel, 0.025f, 8, Color{8, 15, 16, 255});
    DrawRectangleRoundedLines(innerPanel, 0.025f, 8,
                              Fade(Color{93, 113, 108, 255}, 0.85f));

    for (int i = 0; i < 4; ++i) {
        const Rectangle current = menuButtonRect(i);
        const Rectangle next = menuButtonRect(i + 1);
        const float dividerY = current.y + current.height +
            (next.y - (current.y + current.height)) * 0.5f;
        DrawLineEx(Vector2{100.0f, dividerY}, Vector2{338.0f, dividerY},
                   1.0f, Fade(Color{75, 110, 108, 255}, 0.75f));
    }

    const Vector2 bolts[] = {
        {64.0f, 162.0f}, {374.0f, 162.0f},
        {64.0f, 756.0f}, {374.0f, 756.0f}
    };
    for (int i = 0; i < 4; ++i) {
        DrawCircleV(bolts[i], 6.0f, Color{20, 29, 30, 255});
        DrawCircleLines(static_cast<int>(bolts[i].x),
                        static_cast<int>(bolts[i].y), 5.0f,
                        Color{89, 105, 101, 255});
        DrawLineEx(Vector2{bolts[i].x - 2.0f, bolts[i].y},
                   Vector2{bolts[i].x + 2.0f, bolts[i].y},
                   1.0f, Fade(Color{133, 145, 137, 255}, 0.75f));
    }

    Vector2 mouse = ui_.canvasMouse();
    for (int i = 0; i < MENU_ITEM_COUNT; ++i) {
        drawMenuButton(i, inside(mouse, menuButtonRect(i)),
                       menuFocus_ == i && !settingsOpen_);
    }

    const Rectangle menuNavigationButtons[] = {
        MENU_PREV_BUTTON, MENU_NEXT_BUTTON
    };
    const char* menuNavigationLabels[] = {"PREV", "NEXT"};
    for (int i = 0; i < 2; ++i) {
        const Rectangle rect = menuNavigationButtons[i];
        const bool hovered = inside(mouse, rect);
        DrawRectangleRounded(Rectangle{rect.x + 2.0f,
                                       rect.y + 3.0f,
                                       rect.width,
                                       rect.height},
                             0.12f, 8, Fade(BLACK, 0.48f));
        DrawRectangleRounded(rect, 0.12f, 8,
            hovered ? Color{56, 68, 67, 255} : Color{30, 40, 41, 255});
        DrawRectangleRoundedLines(rect, 0.12f, 8,
            Fade(hovered ? Color{196, 206, 194, 255}
                         : Color{91, 105, 101, 255}, 0.95f));
        const float labelSize = 20.0f;
        const float labelWidth = font_.measureText(FR_UI,
            menuNavigationLabels[i], labelSize);
        font_.drawText(FR_UI, menuNavigationLabels[i],
            rect.x + (rect.width - labelWidth) * 0.5f,
            rect.y + 8.0f, labelSize,
            hovered ? RAYWHITE : Color{160, 168, 160, 255});
    }

    if (menuNoticeTimer_ > 0.0f) {
        const Rectangle notice = {452.0f, 708.0f, 420.0f, 58.0f};
        DrawRectangleRounded(notice, 0.08f, 8, Fade(BG_DARK, 0.94f));
        DrawRectangleRoundedLines(notice, 0.08f, 8,
                                  Fade(COLOR_GOLD, 0.68f));
        drawWrapped(font_, menuNotice_, notice.x + 14.0f, notice.y + 12.0f,
                    notice.width - 28.0f, TS_TAG, RAYWHITE, 17.0f);
    }
    if (settingsOpen_) {
        drawMenuSettings();
    }
}

void GameApp::drawMainMenuBackground() const {
    DrawRectangle(0, 0, CANVAS_WIDTH, CANVAS_HEIGHT, Color{6, 9, 10, 255});
    if (mainMenuBackdrop_.id != 0) {
        const Rectangle source = {
            0.0f, 0.0f, static_cast<float>(mainMenuBackdrop_.width),
            static_cast<float>(mainMenuBackdrop_.height)
        };
        const Rectangle destination = {
            0.0f, 0.0f, static_cast<float>(CANVAS_WIDTH),
            static_cast<float>(CANVAS_HEIGHT)
        };
        DrawTexturePro(mainMenuBackdrop_, source, destination,
                       Vector2{0.0f, 0.0f}, 0.0f, WHITE);
    }
    DrawRectangle(0, 0, CANVAS_WIDTH, CANVAS_HEIGHT, Fade(BLACK, 0.12f));
}

void GameApp::drawMenuBackground() const {
    if (menuBackdrop_.id != 0) {
        const Rectangle source = {
            0.0f, 0.0f, static_cast<float>(menuBackdrop_.width),
            static_cast<float>(menuBackdrop_.height)
        };
        const Rectangle destination = {0.0f, 0.0f, 1280.0f, 800.0f};
        DrawTexturePro(menuBackdrop_, source, destination, Vector2{0.0f, 0.0f},
                       0.0f, WHITE);
        DrawRectangleGradientV(0, 0, 1280, 198, Color{5, 9, 13, 255},
                               Color{8, 17, 21, 255});

        if (menuGridEnabled_) {
            for (int x = 462; x < 1280; x += 64) {
                DrawLine(x, 202, x, 500, Fade(COLOR_CYAN, 0.045f));
            }
            for (int y = 214; y < 500; y += 48) {
                DrawLine(448, y, 1280, y, Fade(COLOR_CYAN, 0.04f));
            }
        }

        if (menuGlowEnabled_) {
            const float pulse = 0.5f + 0.5f * std::sin(menuTime_ * 2.4f);
            DrawCircleV(Vector2{1072.0f, 382.0f}, 34.0f,
                        Fade(COLOR_CYAN, 0.035f + pulse * 0.025f));
            DrawCircleV(Vector2{1072.0f, 382.0f}, 7.0f,
                        Fade(COLOR_CYAN, 0.18f + pulse * 0.12f));
        }

        const float scanY = 205.0f + std::fmod(menuTime_ * 45.0f, 316.0f);
        DrawLineEx(Vector2{448.0f, scanY}, Vector2{1270.0f, scanY}, 1.0f,
                   Fade(COLOR_CYAN, 0.10f));
        return;
    }

    DrawRectangleGradientV(0, 0, 1280, 800, BG_DARK, BG_TEAL_MID);
    DrawRectangleGradientV(0, 170, 1280, 345,
                           Color{7, 27, 38, 255}, Color{5, 13, 18, 255});
    drawCircleGradient(846, 390, 430.0f,
                       Fade(Color{0, 132, 165, 255}, 0.17f),
                       Fade(Color{0, 50, 72, 255}, 0.0f));
    drawCircleGradient(495, 416, 330.0f,
                       Fade(Color{191, 102, 57, 255}, 0.075f),
                       Fade(Color{44, 44, 46, 255}, 0.0f));

    if (menuGridEnabled_) {
        for (int x = 0; x < 1280; x += 32) {
            DrawLine(x, 198, x, 540, Fade(COLOR_CYAN, 0.09f));
        }
        for (int y = 198; y < 545; y += 32) {
            DrawLine(0, y, 1280, y, Fade(COLOR_CYAN, 0.075f));
        }
    }

    const int buildingX[] = {0, 52, 118, 184, 255, 326, 395, 471, 544,
        612, 687, 758, 833, 905, 980, 1054, 1128, 1203};
    const int buildingW[] = {48, 57, 57, 62, 62, 58, 68, 64, 59, 66,
        62, 66, 63, 66, 65, 64, 67, 77};
    const int buildingH[] = {105, 154, 126, 187, 145, 210, 170, 234, 162,
        205, 132, 184, 151, 221, 165, 194, 139, 173};
    for (int i = 0; i < 18; ++i) {
        int top = 492 - buildingH[i];
        DrawRectangle(buildingX[i], top, buildingW[i], buildingH[i],
                      Color{6, 15, 21, 255});
        DrawLine(buildingX[i], top, buildingX[i] + buildingW[i], top,
                 Fade(COLOR_CYAN, 0.38f));
        for (int wx = buildingX[i] + 8; wx < buildingX[i] + buildingW[i] - 4;
             wx += 12) {
            for (int wy = top + 10; wy < 480; wy += 16) {
                float phase = std::sin(menuTime_ * 0.7f +
                                       static_cast<float>(i * 13 + wx + wy));
                if (phase > -0.3f) {
                    Color light = ((i + wx + wy) % 4 == 0)
                        ? Color{255, 190, 104, 255} : Color{76, 222, 241, 255};
                    DrawRectangle(wx, wy, 4, 6,
                                  Fade(light, 0.34f + 0.24f * phase));
                }
            }
        }
    }

    const Vector2 route[] = {
        {0.0f, 405.0f}, {180.0f, 376.0f}, {330.0f, 398.0f},
        {520.0f, 345.0f}, {690.0f, 368.0f}, {862.0f, 319.0f},
        {1050.0f, 351.0f}, {1280.0f, 300.0f}
    };
    for (int i = 0; i < 7; ++i) {
        DrawLineEx(route[i], route[i + 1], 1.8f, Fade(COLOR_CYAN, 0.48f));
    }
    const float trace = std::fmod(menuTime_ * 0.18f, 1.0f);
    float traceX = trace * 1280.0f;
    DrawCircleV(Vector2{traceX, 405.0f - trace * 105.0f}, 5.0f,
                Fade(COLOR_CYAN, 0.88f));
    for (int i = 0; i < 8; ++i) {
        DrawCircleV(route[i], i == 3 || i == 6 ? 4.0f : 3.0f,
                    Fade(i == 3 ? COLOR_GOLD : COLOR_CYAN, 0.78f));
    }

    DrawLineEx(Vector2{0.0f, 194.0f}, Vector2{1280.0f, 194.0f}, 3.0f,
               Fade(COLOR_CYAN, 0.34f));
    DrawLineEx(Vector2{0.0f, 199.0f}, Vector2{1280.0f, 199.0f}, 1.0f,
               Fade(COLOR_GOLD, 0.38f));
    DrawLineEx(Vector2{1216.0f, 199.0f}, Vector2{1270.0f, 526.0f}, 9.0f,
               Fade(Color{7, 12, 16, 255}, 0.94f));
    DrawLineEx(Vector2{1215.0f, 199.0f}, Vector2{1268.0f, 526.0f}, 2.0f,
               Fade(COLOR_CYAN, 0.28f));
    UiKit::drawTriangleSafe(Vector2{0.0f, 502.0f}, Vector2{730.0f, 493.0f},
        Vector2{1280.0f, 530.0f}, Fade(Color{7, 11, 13, 255}, 0.97f));
    UiKit::drawTriangleSafe(Vector2{0.0f, 502.0f}, Vector2{1280.0f, 530.0f},
        Vector2{1280.0f, 800.0f}, Fade(Color{7, 11, 13, 255}, 0.98f));
    UiKit::drawTriangleSafe(Vector2{0.0f, 502.0f}, Vector2{1280.0f, 800.0f},
        Vector2{0.0f, 800.0f}, Fade(Color{7, 11, 13, 255}, 0.98f));
    DrawLineEx(Vector2{0.0f, 502.0f}, Vector2{1280.0f, 530.0f}, 2.0f,
               Fade(COLOR_CYAN, 0.45f));

    const Color cockpitTrim = {76, 108, 116, 255};
    DrawCircleLines(574, 645, 83.0f, Fade(cockpitTrim, 0.92f));
    DrawCircleLines(574, 645, 76.0f, Fade(COLOR_CYAN, 0.50f));
    DrawCircleLines(574, 645, 28.0f, Fade(cockpitTrim, 0.95f));
    DrawLineEx(Vector2{574.0f, 617.0f}, Vector2{574.0f, 645.0f}, 6.0f,
               Fade(cockpitTrim, 0.98f));
    DrawLineEx(Vector2{574.0f, 645.0f}, Vector2{526.0f, 690.0f}, 6.0f,
               Fade(cockpitTrim, 0.98f));
    DrawLineEx(Vector2{574.0f, 645.0f}, Vector2{622.0f, 690.0f}, 6.0f,
               Fade(cockpitTrim, 0.98f));

    const Rectangle display = {720.0f, 526.0f, 455.0f, 108.0f};
    DrawRectangleRounded(display, 0.06f, 8, Fade(BG_DARK, 0.88f));
    DrawRectangleRoundedLines(display, 0.06f, 8, Fade(COLOR_CYAN, 0.45f));
    font_.drawText(FR_MONO, "LIVE ROUTE FEED", 741.0f, 535.0f, TS_TAG,
                       Fade(COLOR_CYAN, 0.85f), 0.3f);
    DrawLineEx(Vector2{740.0f, 608.0f}, Vector2{1155.0f, 608.0f}, 1.0f,
               Fade(COLOR_CYAN, 0.24f));
    for (int i = 0; i < 6; ++i) {
        float x = 754.0f + static_cast<float>(i) * 65.0f;
        float height = 20.0f + static_cast<float>((i * 17 + 9) % 44);
        DrawRectangle(x, 600.0f - height, 25.0f, height,
                      Fade(i == 3 ? COLOR_GOLD : COLOR_CYAN, 0.32f));
    }
    DrawLineEx(Vector2{754.0f, 575.0f}, Vector2{819.0f, 557.0f}, 1.5f,
               Fade(COLOR_GOLD, 0.65f));
    DrawLineEx(Vector2{819.0f, 557.0f}, Vector2{884.0f, 566.0f}, 1.5f,
               Fade(COLOR_GOLD, 0.65f));
    DrawLineEx(Vector2{884.0f, 566.0f}, Vector2{949.0f, 541.0f}, 1.5f,
               Fade(COLOR_GOLD, 0.65f));

    if (menuGlowEnabled_) {
        const float pulse = 0.5f + 0.5f * std::sin(menuTime_ * 2.4f);
        DrawCircleV(Vector2{1070.0f, 390.0f}, 30.0f,
                    Fade(COLOR_CYAN, 0.045f + pulse * 0.025f));
        DrawCircleV(Vector2{1070.0f, 390.0f}, 8.0f,
                    Fade(COLOR_CYAN, 0.18f + pulse * 0.12f));
    }
    float scanY = 198.0f + std::fmod(menuTime_ * 48.0f, 338.0f);
    DrawLineEx(Vector2{448.0f, scanY}, Vector2{1270.0f, scanY}, 1.0f,
               Fade(COLOR_CYAN, 0.13f));
}

void GameApp::drawMenuButton(int index, bool hovered, bool focused) const {
    const Rectangle bounds = menuButtonRect(index);
    const bool available = menuItemAvailable(index);
    const Color accent = index == 0 ? COLOR_GOLD :
                         index == 2 ? Color{93, 181, 220, 255} :
                         available ? COLOR_CYAN : Color{99, 157, 167, 255};
    const bool active = hovered || focused;
    if (active && menuGlowEnabled_) {
        DrawRectangleRounded(Rectangle{bounds.x - 4.0f, bounds.y - 3.0f,
                                       bounds.width + 8.0f, bounds.height + 6.0f},
                             0.11f, 8,
                             Fade(accent, 0.08f +
                                 0.035f * std::sin(menuTime_ * 3.0f)));
    }
    DrawRectangleRounded(bounds, 0.10f, 8,
                         active ? Color{25, 34, 34, 255}
                                : Color{27, 38, 38, 255});
    DrawRectangleRoundedLines(bounds, 0.10f, 8,
                              Fade(active ? accent : COLOR_MUTED,
                                   active ? 0.92f : 0.78f));
    DrawRectangleRounded(Rectangle{bounds.x + 2.0f, bounds.y + 2.0f,
                                   bounds.width - 4.0f, 4.0f},
                         0.5f, 4, Fade(RAYWHITE, active ? 0.18f : 0.08f));
    Vector2 iconCenter = {bounds.x + 27.0f, bounds.y + bounds.height * 0.5f};
    drawMenuIcon(index, iconCenter, Fade(accent, active ? 1.0f : 0.78f));
    const char* labels[] = {
        "CAMPAIGN", "ENDLESS SURVIVAL", "SANDBOX LAB",
        "AVL ROTATION LAB", "HOW TO PLAY"
    };
    const float textX = bounds.x + 54.0f;
    const std::string label = index == 0
        ? std::string("CAMPAIGN (") + std::to_string(progress_.totalStars()) +
              "/30)"
        : labels[index];
    float labelSize = 23.0f;
    while (labelSize > 14.0f &&
           font_.measureText(FR_UI, label, labelSize) >
               bounds.x + bounds.width - 12.0f - textX) {
        labelSize -= 1.0f;
    }
    const float labelY =
        bounds.y + (bounds.height - labelSize) * 0.5f - 1.0f;
    const Color labelColor = index == 0
        ? (active ? Color{255, 219, 126, 255} : Color{230, 197, 123, 255})
        : (available ? Color{222, 229, 222, 255}
                     : Color{164, 173, 168, 255});
    font_.drawText(FR_UI, label, textX, labelY, labelSize, labelColor);
    if (active) {
        UiKit::drawTriangleSafe(Vector2{bounds.x + bounds.width - 16.0f,
                             bounds.y + bounds.height * 0.5f},
                     Vector2{bounds.x + bounds.width - 22.0f,
                             bounds.y + bounds.height * 0.5f - 4.0f},
                     Vector2{bounds.x + bounds.width - 22.0f,
                             bounds.y + bounds.height * 0.5f + 4.0f},
                     accent);
    }
}

void GameApp::drawMenuIcon(int index, Vector2 center, Color color) const {
    Camera2D iconCamera = {center, center, 0.0f, 1.25f};
    BeginMode2D(iconCamera);
    if (index == 0) {
        DrawLineEx(Vector2{center.x - 10.0f, center.y - 8.0f},
                   Vector2{center.x, center.y - 12.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x, center.y - 12.0f},
                   Vector2{center.x + 10.0f, center.y - 8.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x - 10.0f, center.y - 8.0f},
                   Vector2{center.x - 10.0f, center.y + 8.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x + 10.0f, center.y - 8.0f},
                   Vector2{center.x + 10.0f, center.y + 8.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x - 10.0f, center.y + 8.0f},
                   Vector2{center.x, center.y + 12.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x, center.y + 12.0f},
                   Vector2{center.x + 10.0f, center.y + 8.0f}, 2.0f, color);
        DrawCircleV(center, 3.0f, color);
    } else if (index == 1) {
        DrawLineEx(Vector2{center.x - 8.0f, center.y - 12.0f},
                   Vector2{center.x + 8.0f, center.y - 12.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x - 8.0f, center.y + 12.0f},
                   Vector2{center.x + 8.0f, center.y + 12.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x - 7.0f, center.y - 10.0f},
                   Vector2{center.x + 6.0f, center.y - 1.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x + 7.0f, center.y - 10.0f},
                   Vector2{center.x - 6.0f, center.y - 1.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x - 6.0f, center.y + 2.0f},
                   Vector2{center.x + 7.0f, center.y + 10.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x + 6.0f, center.y + 2.0f},
                   Vector2{center.x - 7.0f, center.y + 10.0f}, 2.0f, color);
    } else if (index == 2) {
        DrawLineEx(Vector2{center.x - 5.0f, center.y - 12.0f},
                   Vector2{center.x + 5.0f, center.y - 12.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x - 3.0f, center.y - 12.0f},
                   Vector2{center.x - 3.0f, center.y - 4.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x + 3.0f, center.y - 12.0f},
                   Vector2{center.x + 3.0f, center.y - 4.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x - 3.0f, center.y - 4.0f},
                   Vector2{center.x - 10.0f, center.y + 9.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x + 3.0f, center.y - 4.0f},
                   Vector2{center.x + 10.0f, center.y + 9.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x - 10.0f, center.y + 9.0f},
                   Vector2{center.x + 10.0f, center.y + 9.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x - 7.0f, center.y + 3.0f},
                   Vector2{center.x + 7.0f, center.y + 3.0f}, 1.5f, color);
    } else if (index == 3) {
        DrawLineEx(Vector2{center.x, center.y - 10.0f},
                   Vector2{center.x - 8.0f, center.y - 1.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x, center.y - 10.0f},
                   Vector2{center.x + 8.0f, center.y - 1.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x - 8.0f, center.y - 1.0f},
                   Vector2{center.x - 12.0f, center.y + 10.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x - 8.0f, center.y - 1.0f},
                   Vector2{center.x - 3.0f, center.y + 10.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x + 8.0f, center.y - 1.0f},
                   Vector2{center.x + 3.0f, center.y + 10.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x + 8.0f, center.y - 1.0f},
                   Vector2{center.x + 12.0f, center.y + 10.0f}, 2.0f, color);
        DrawCircleV(Vector2{center.x, center.y - 10.0f}, 3.0f, color);
        DrawCircleV(Vector2{center.x - 8.0f, center.y - 1.0f}, 3.0f, color);
        DrawCircleV(Vector2{center.x + 8.0f, center.y - 1.0f}, 3.0f, color);
        DrawCircleV(Vector2{center.x - 12.0f, center.y + 10.0f}, 2.0f, color);
        DrawCircleV(Vector2{center.x - 3.0f, center.y + 10.0f}, 2.0f, color);
        DrawCircleV(Vector2{center.x + 3.0f, center.y + 10.0f}, 2.0f, color);
        DrawCircleV(Vector2{center.x + 12.0f, center.y + 10.0f}, 2.0f, color);
    } else if (index == 4) {
        DrawCircleLines(static_cast<int>(center.x),
                        static_cast<int>(center.y), 11.0f, color);
        DrawCircleLines(static_cast<int>(center.x),
                        static_cast<int>(center.y), 10.0f, color);
        DrawLineEx(Vector2{center.x - 3.0f, center.y - 5.0f},
                   Vector2{center.x - 1.0f, center.y - 8.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x - 1.0f, center.y - 8.0f},
                   Vector2{center.x + 4.0f, center.y - 7.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x + 4.0f, center.y - 7.0f},
                   Vector2{center.x + 5.0f, center.y - 2.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x + 5.0f, center.y - 2.0f},
                   Vector2{center.x, center.y + 2.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x, center.y + 2.0f},
                   Vector2{center.x, center.y + 5.0f}, 2.0f, color);
        DrawCircleV(Vector2{center.x, center.y + 8.0f}, 1.4f, color);
    } else {
        DrawLineEx(Vector2{center.x - 9.0f, center.y - 9.0f},
                   Vector2{center.x - 9.0f, center.y + 9.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x - 9.0f, center.y - 9.0f},
                   Vector2{center.x + 8.0f, center.y - 9.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x + 2.0f, center.y - 15.0f},
                   Vector2{center.x + 10.0f, center.y - 9.0f}, 2.0f, color);
        DrawLineEx(Vector2{center.x + 10.0f, center.y - 9.0f},
                   Vector2{center.x + 2.0f, center.y - 3.0f}, 2.0f, color);
    }
    EndMode2D();
}

void GameApp::drawMenuSettings() const {
    DrawRectangle(0, 0, 1280, 800, Fade(BLACK, 0.72f));
    const Rectangle panel = {430.0f, 260.0f, 420.0f, 314.0f};
    DrawRectangleRounded(panel, 0.04f, 10, Fade(BG_DARK, 0.98f));
    DrawRectangleRoundedLines(panel, 0.04f, 10, Fade(COLOR_CYAN, 0.78f));
    font_.drawText(FR_UI, "INTERFACE SETTINGS", 476.0f, 283.0f, TS_H3, COLOR_GOLD);
    font_.drawText(FR_UI, "Toggle optional interface effects for this session.", 476.0f,
                   316.0f, TS_TAG, Fade(RAYWHITE, 0.70f));

    const Rectangle rows[] = {
        {469.0f, 348.0f, 342.0f, 54.0f},
        {469.0f, 416.0f, 342.0f, 54.0f}
    };
    const char* labels[] = {"GRID OVERLAY", "AMBIENT GLOW"};
    const bool enabled[] = {menuGridEnabled_, menuGlowEnabled_};
    for (int i = 0; i < 2; ++i) {
        DrawRectangleRounded(rows[i], 0.10f, 8, Fade(BG_TEAL_MID, 0.95f));
        DrawRectangleRoundedLines(rows[i], 0.10f, 8, Fade(COLOR_MUTED, 0.95f));
        font_.drawText(FR_UI, labels[i], rows[i].x + 16.0f, rows[i].y + 18.0f, TS_TAG, RAYWHITE);
        const Color stateColor = enabled[i] ? COLOR_CYAN : COLOR_MUTED;
        DrawRectangleRounded(Rectangle{rows[i].x + rows[i].width - 86.0f,
                                       rows[i].y + 13.0f, 70.0f, 28.0f},
                             0.4f, 8, Fade(stateColor, 0.24f));
        DrawRectangleRoundedLines(Rectangle{rows[i].x + rows[i].width - 86.0f,
                                            rows[i].y + 13.0f, 70.0f, 28.0f},
                                  0.4f, 8, stateColor);
        font_.drawText(FR_UI, enabled[i] ? "ON" : "OFF",
                       rows[i].x + rows[i].width - 66.0f,
                       rows[i].y + 19.0f, TS_TAG, stateColor);
    }
    const Rectangle close = {552.0f, 497.0f, 176.0f, 48.0f};
    DrawRectangleRounded(close, 0.12f, 8, Fade(COLOR_CYAN, 0.12f));
    DrawRectangleRoundedLines(close, 0.12f, 8, Fade(COLOR_CYAN, 0.85f));
    font_.drawText(FR_UI, "RETURN", 603.0f, 512.0f, TS_TAG, COLOR_CYAN);
}

void GameApp::drawInstructions() {
    if (manualBackdrop_.id == 0) {
        drawMenuBackground();
        return;
    }

    const Rectangle source = {
        0.0f, 0.0f, static_cast<float>(manualBackdrop_.width),
        static_cast<float>(manualBackdrop_.height)
    };
    const Rectangle destination = {
        0.0f, 0.0f, static_cast<float>(CANVAS_WIDTH),
        static_cast<float>(CANVAS_HEIGHT)
    };
    DrawTexturePro(manualBackdrop_, source, destination,
                   Vector2{0.0f, 0.0f}, 0.0f, WHITE);
    DrawRectangle(0, 0, CANVAS_WIDTH, CANVAS_HEIGHT, Fade(BLACK, 0.10f));

    const char* labels[] = {
        "1. HEIST LOOP", "2. TREES & HEAPS",
        "3. CITY GRAPHS", "4. CONTROLS"
    };
    const Vector2 mouse = ui_.canvasMouse();
    for (int tab = 0; tab < MANUAL_TAB_COUNT; ++tab) {
        const Rectangle bounds = manualTabRect(tab);
        const bool active = tab == manualTab_;
        const bool hovered = inside(mouse, bounds);
        const Color accent = active ? COLOR_GOLD :
                             hovered ? RAYWHITE : Color{99, 111, 109, 255};
        if (active) {
            DrawRectangleRounded(Rectangle{
                bounds.x - 4.0f, bounds.y - 3.0f,
                bounds.width + 8.0f, bounds.height + 6.0f
            }, 0.12f, 8, Fade(COLOR_GOLD,
                0.07f + 0.035f * (0.5f + 0.5f *
                    std::sin(menuTime_ * 2.8f))));
        }
        DrawRectangleRounded(bounds, 0.12f, 8,
            active ? Color{47, 43, 30, 255} : Color{27, 35, 36, 255});
        DrawRectangleRoundedLines(bounds, 0.12f, 8,
                                  Fade(accent, active ? 0.96f : 0.76f));

        float textSize = 19.0f;
        const float spacing = 0.1f;
        while (textSize > 14.0f &&
               font_.measureText(FR_DISPLAY, labels[tab], textSize, spacing) >
                   bounds.width - 18.0f) {
            textSize -= 1.0f;
        }
        const float textWidth = font_.measureText(FR_DISPLAY,
            labels[tab], textSize, spacing);
        font_.drawText(FR_DISPLAY, labels[tab],
            bounds.x + (bounds.width - textWidth) * 0.5f,
            bounds.y + (bounds.height - textSize) * 0.5f - 1.0f,
            textSize, active ? Color{255, 215, 132, 255}
                             : Color{199, 207, 204, 255}, spacing);
    }

    drawManualContent();
}

void GameApp::drawManualContent() const {
    DrawRectangleRounded(MANUAL_CONTENT_RECT, 0.02f, 8,
                         Color{8, 14, 15, 252});
    DrawRectangleRoundedLines(MANUAL_CONTENT_RECT, 0.02f, 8,
                              Fade(Color{110, 125, 119, 255}, 0.84f));

    if (manualTab_ == 0) {
        font_.drawText(FR_DISPLAY, "HEIST LOOP", 123.0f, 184.0f, TS_H2,
                              COLOR_GOLD, 0.5f);
        font_.drawText(FR_UI, "Three clear stages. One clean escape.",
                       124.0f, 221.0f, TS_SMALL, Color{199, 210, 206, 255});

        const char* titles[] = {
            "01  SELECT AN OPERATION",
            "02  WORK THROUGH THE ALGORITHM",
            "03  VALIDATE THE ESCAPE"
        };
        const char* descriptions[] = {
            "Choose a mission from the campaign map.",
            "Trace the active nodes, edges and decisions.",
            "Submit the result and earn up to three stars."
        };
        const Color accents[] = {COLOR_GOLD, COLOR_CYAN, Color{73, 198, 145, 255}};
        for (int i = 0; i < 3; ++i) {
            const Rectangle card = {
                124.0f, 262.0f + static_cast<float>(i) * 105.0f,
                748.0f, 84.0f
            };
            DrawRectangleRounded(card, 0.06f, 8, Color{20, 29, 30, 255});
            DrawRectangleRoundedLines(card, 0.06f, 8,
                                      Fade(accents[i], 0.75f));
            DrawCircleV(Vector2{card.x + 30.0f, card.y + 42.0f},
                        17.0f, Fade(accents[i], 0.16f));
            DrawCircleLines(static_cast<int>(card.x + 30.0f),
                            static_cast<int>(card.y + 42.0f),
                            16.0f, accents[i]);
            font_.drawText(FR_MONO, std::to_string(i + 1),
                card.x + 25.0f, card.y + 32.0f, TS_SMALL, accents[i], 0.0f);
            font_.drawText(FR_DISPLAY, titles[i], card.x + 62.0f,
                card.y + 16.0f, TS_BODY, RAYWHITE, 0.2f);
            font_.drawText(FR_UI, descriptions[i], card.x + 62.0f,
                card.y + 48.0f, TS_LABEL, Color{180, 193, 190, 255});
        }

        font_.drawText(FR_DISPLAY, "ALARM HEAT", 125.0f, 592.0f, TS_SMALL,
                              COLOR_GOLD, 0.3f);
        font_.drawText(FR_UI, "Mistakes increase the alert. Reach the limit and the operation fails.",
                       125.0f, 618.0f, TS_TAG,
                       Color{190, 201, 198, 255});
        const Rectangle heat = {125.0f, 650.0f, 745.0f, 18.0f};
        DrawRectangleRounded(heat, 0.35f, 8, Color{29, 42, 44, 255});
        const Color heatColors[] = {
            COLOR_CYAN, Color{58, 181, 181, 255}, COLOR_GOLD,
            Color{232, 127, 67, 255}, COLOR_RED_ALERT
        };
        const float gap = 5.0f;
        const float width = (heat.width - gap * 4.0f) / 5.0f;
        for (int i = 0; i < 5; ++i) {
            DrawRectangleRounded(Rectangle{
                heat.x + static_cast<float>(i) * (width + gap),
                heat.y + 3.0f, width, 12.0f
            }, 0.25f, 5, Fade(heatColors[i], 0.86f));
        }
    } else if (manualTab_ == 1) {
        font_.drawText(FR_DISPLAY, "TREES & HEAPS", 123.0f, 184.0f, TS_H2,
                              COLOR_GOLD, 0.5f);
        font_.drawText(FR_UI, "Interactive practice modes for balanced trees and priority queues.",
                       124.0f, 221.0f, TS_LABEL, Color{199, 210, 206, 255});

        const char* titles[] = {
            "AVL ROTATION LAB",
            "ENDLESS SURVIVAL  /  BST",
            "SANDBOX LAB  /  MAX-HEAP"
        };
        const char* descriptions[] = {
            "Insert a key sequence and apply LL, RR, LR or RL rotations one step at a time.",
            "Find insertion and deletion paths. Left/Right selects a branch; Enter confirms.",
            "Build and edit a heap, extract the maximum, inspect traversals, and undo actions."
        };
        const Color accents[] = {COLOR_GOLD, COLOR_CYAN,
                                 Color{73, 198, 145, 255}};
        for (int i = 0; i < 3; ++i) {
            const Rectangle card = {
                124.0f, 264.0f + static_cast<float>(i) * 102.0f,
                748.0f, 84.0f
            };
            DrawRectangleRounded(card, 0.06f, 8, Color{20, 29, 30, 255});
            DrawRectangleRoundedLines(card, 0.06f, 8,
                                      Fade(accents[i], 0.75f));
            DrawCircleV(Vector2{card.x + 30.0f, card.y + 42.0f},
                        17.0f, Fade(accents[i], 0.16f));
            DrawCircleLines(static_cast<int>(card.x + 30.0f),
                            static_cast<int>(card.y + 42.0f),
                            16.0f, accents[i]);
            font_.drawText(FR_MONO, std::to_string(i + 1),
                card.x + 25.0f, card.y + 32.0f, TS_SMALL, accents[i], 0.0f);
            font_.drawText(FR_DISPLAY, titles[i], card.x + 62.0f,
                card.y + 15.0f, TS_BODY, RAYWHITE, 0.2f);
            font_.drawText(FR_UI, ui_.fitText(descriptions[i], 660.0f, TS_TAG, font_),
                card.x + 62.0f, card.y + 45.0f, TS_TAG,
                Color{180, 193, 190, 255});
        }
        font_.drawText(FR_UI, "Launch these modes from the main menu. Press A for the AVL Rotation Lab.",
                       124.0f, 592.0f, TS_TAG, UiKit::tealColor());
    } else if (manualTab_ == 2) {
        font_.drawText(FR_DISPLAY, "CITY GRAPHS", 123.0f, 184.0f, TS_H2,
                              COLOR_GOLD, 0.5f);
        font_.drawText(FR_UI, "A district is a node. A street is an edge.",
                       124.0f, 221.0f, TS_SMALL, Color{199, 210, 206, 255});

        const Vector2 nodes[] = {
            {196.0f, 375.0f}, {324.0f, 310.0f}, {324.0f, 440.0f},
            {462.0f, 375.0f}, {600.0f, 310.0f}, {600.0f, 440.0f},
            {738.0f, 375.0f}, {824.0f, 310.0f}
        };
        const int edges[][2] = {
            {0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}, {3, 5},
            {4, 6}, {5, 6}, {6, 7}
        };
        for (int i = 0; i < 9; ++i) {
            const bool routeEdge = i == 0 || i == 2 || i == 4 || i == 6;
            DrawLineEx(nodes[edges[i][0]], nodes[edges[i][1]],
                       routeEdge ? 3.0f : 2.0f,
                       Fade(routeEdge ? COLOR_GOLD : COLOR_CYAN,
                            routeEdge ? 0.94f : 0.62f));
        }
        for (int i = 0; i < 8; ++i) {
            const Color nodeColor = (i == 0 || i == 7) ? COLOR_GOLD :
                                    (i == 3 || i == 6) ? COLOR_CYAN :
                                    Color{107, 130, 128, 255};
            DrawCircleV(nodes[i], 18.0f, Fade(nodeColor, 0.13f));
            DrawCircleV(nodes[i], 11.0f, Color{10, 17, 18, 255});
            DrawCircleLines(static_cast<int>(nodes[i].x),
                            static_cast<int>(nodes[i].y), 11.0f, nodeColor);
            DrawCircleV(nodes[i], 3.5f, nodeColor);
            font_.drawText(FR_MONO, "D" + std::to_string(i + 1),
                nodes[i].x - 12.0f, nodes[i].y + 22.0f, TS_TAG, Color{183, 197, 194, 255}, 0.0f);
        }

        DrawLineEx(Vector2{125.0f, 502.0f}, Vector2{870.0f, 502.0f},
                   1.0f, Fade(COLOR_CYAN, 0.34f));
        const char* captions[] = {
            "NODES  /  DISTRICTS",
            "EDGES  /  STREETS",
            "ROUTE  /  ESCAPE PATH"
        };
        const Color colors[] = {COLOR_GOLD, COLOR_CYAN, Color{73, 198, 145, 255}};
        for (int i = 0; i < 3; ++i) {
            const float x = 128.0f + static_cast<float>(i) * 245.0f;
            DrawCircleV(Vector2{x + 5.0f, 548.0f}, 5.0f, colors[i]);
            font_.drawText(FR_MONO, captions[i], x + 20.0f, 540.0f, TS_TAG, colors[i], 0.0f);
        }
        font_.drawText(FR_UI, "Graph algorithms compare routes, connectivity and cost across the city.",
                       125.0f, 612.0f, TS_LABEL,
                       Color{190, 201, 198, 255});
    } else if (manualTab_ == 3) {
        font_.drawText(FR_DISPLAY, "FIELD CONTROLS", 123.0f, 184.0f, TS_H2,
                              COLOR_GOLD, 0.5f);
        font_.drawText(FR_UI, "Keyboard and mouse inputs for the live operation.",
                       124.0f, 221.0f, TS_SMALL, Color{199, 210, 206, 255});

        const char* keys[] = {
            "CLICK", "SPACE", "G", "ESC / M", "F11", "F12", "ACTIONS"
        };
        const char* descriptions[] = {
            "Select a graph node or street.",
            "Step once, or pause an automatic run.",
            "Run the algorithm automatically.",
            "M returns to the map unless it is a mission action key.",
            "Toggle fullscreen manually.",
            "Save a screenshot.",
            "Use mission-specific action keys."
        };
        for (int i = 0; i < 7; ++i) {
            const float y = 252.0f + static_cast<float>(i) * 60.0f;
            const Rectangle row = {124.0f, y, 748.0f, 49.0f};
            DrawRectangleRounded(row, 0.06f, 8,
                                 Color{20, 29, 30, 255});
            DrawRectangleRoundedLines(row, 0.06f, 8,
                                      Fade(Color{93, 113, 108, 255}, 0.72f));
            const Rectangle keyBox = {136.0f, y + 7.0f, 112.0f, 35.0f};
            const Color color = i == 3 ? COLOR_RED_ALERT :
                                i == 4 || i == 5 ? COLOR_GOLD : COLOR_CYAN;
            DrawRectangleRounded(keyBox, 0.14f, 6, Fade(color, 0.12f));
            DrawRectangleRoundedLines(keyBox, 0.14f, 6, Fade(color, 0.82f));
            float keySize = TS_SMALL;
            while (keySize > TS_TAG &&
                   font_.measureText(FR_MONO, keys[i], keySize, 0.0f) >
                       keyBox.width - 12.0f) {
                keySize -= 1.0f;
            }
            const float keyWidth = font_.measureText(FR_MONO, keys[i], keySize, 0.0f);
            font_.drawText(FR_MONO, keys[i],
                keyBox.x + (keyBox.width - keyWidth) * 0.5f,
                keyBox.y + 10.0f, keySize, color, 0.0f);
            font_.drawText(FR_UI, descriptions[i], 270.0f, y + 15.0f, TS_LABEL,
                           Color{211, 220, 216, 255});
        }
    }
}

void GameApp::drawLegacyInstructions() {
    drawMenuBackground();
    DrawRectangle(0, 0, CANVAS_WIDTH, CANVAS_HEIGHT, Fade(BLACK, 0.32f));
    DrawRectangle(46, 170, 400, 600, BG_DARK);
    DrawRectangle(990, 640, 290, 140, BG_DARK);

    const Rectangle leftPanel = {36.0f, 124.0f, 360.0f, 646.0f};
    const Rectangle centerPanel = {410.0f, 124.0f, 500.0f, 542.0f};
    const Rectangle rightPanel = {926.0f, 124.0f, 330.0f, 646.0f};
    const Rectangle panels[] = {leftPanel, centerPanel, rightPanel};
    for (int i = 0; i < 3; ++i) {
        DrawRectangleRounded(panels[i], 0.025f, 8, BG_DARK);
        DrawRectangleRoundedLines(panels[i], 0.025f, 8,
                                  Fade(COLOR_CYAN, 0.62f));
    }

    const std::string title = "OPERATIONAL MANUAL";
    const std::string separator = " // ";
    const std::string subtitle = "TUTORIAL & CONTROLS";
    float headerSize = 27.0f;
    const float headerSpacing = 1.2f;
    const float headerX = 42.0f;
    float titleWidth = 0.0f;
    float separatorWidth = 0.0f;
    while (headerSize > 20.0f &&
           font_.measureText(FR_DISPLAY, title, headerSize, headerSpacing) +
           font_.measureText(FR_DISPLAY, separator, headerSize, headerSpacing) +
           font_.measureText(FR_DISPLAY, subtitle, headerSize, headerSpacing) >
               INSTRUCTIONS_BACK_BUTTON.x - headerX - 24.0f) {
        headerSize -= 1.0f;
    }
    titleWidth = font_.measureText(FR_DISPLAY, title, headerSize, headerSpacing);
    separatorWidth = font_.measureText(FR_DISPLAY,
        separator, headerSize, headerSpacing);
    font_.drawText(FR_DISPLAY, title, headerX, 24.0f, headerSize,
                          Color{210, 220, 224, 255}, headerSpacing);
    font_.drawText(FR_DISPLAY, separator, headerX + titleWidth, 24.0f,
                          headerSize, COLOR_GOLD, headerSpacing);
    font_.drawText(FR_DISPLAY, subtitle, headerX + titleWidth + separatorWidth,
                          24.0f, headerSize, Color{210, 220, 224, 255},
                          headerSpacing);
    font_.drawText(FR_DISPLAY, "SYSTEM: GRAPH ALGORITHM TRAINING  //  10 OPERATIONS",
                          44.0f, 68.0f, TS_BODY, COLOR_CYAN, 0.8f);

    const Vector2 mouse = ui_.canvasMouse();
    const bool backHovered = inside(mouse, INSTRUCTIONS_BACK_BUTTON);
    DrawRectangleRounded(INSTRUCTIONS_BACK_BUTTON, 0.16f, 8,
                         Fade(COLOR_RED_ALERT, backHovered ? 0.22f : 0.10f));
    DrawRectangleRoundedLines(INSTRUCTIONS_BACK_BUTTON, 0.16f, 8,
        Fade(COLOR_RED_ALERT, backHovered ? 0.95f : 0.72f));
    font_.drawText(FR_DISPLAY, "BACK TO MENU", 1053.0f, 31.0f, TS_TAG,
                          RAYWHITE, 0.4f);
    font_.drawText(FR_MONO, "[ESC]", 1167.0f, 32.0f, TS_TAG,
                       Color{255, 202, 111, 255}, 0.1f);

    const float leftTitleWidth = font_.measureText(FR_DISPLAY,
        "THE HEIST LOOP", TS_H3, 0.6f);
    font_.drawText(FR_DISPLAY, "THE HEIST LOOP",
        leftPanel.x + (leftPanel.width - leftTitleWidth) * 0.5f,
        143.0f, TS_H3, RAYWHITE, 0.6f);

    const Rectangle stepCards[] = {
        {54.0f, 184.0f, 324.0f, 82.0f},
        {54.0f, 286.0f, 324.0f, 82.0f},
        {54.0f, 388.0f, 324.0f, 82.0f}
    };
    const char* stepTitles[] = {
        "01  SELECT AN OPERATION",
        "02  STEP THROUGH THE ALGORITHM",
        "03  VALIDATE THE RESULT"
    };
    const char* stepDetails[] = {
        "Choose from ten graph missions.",
        "Follow active nodes, edges and state.",
        "Prove the result; earn up to 3 stars."
    };
    const Color stepColors[] = {COLOR_GOLD, COLOR_CYAN, COLOR_GOLD};
    for (int i = 0; i < 3; ++i) {
        DrawRectangleRounded(stepCards[i], 0.06f, 8, BG_TEAL_MID);
        DrawRectangleRoundedLines(stepCards[i], 0.06f, 8,
                                  Fade(stepColors[i], 0.68f));
        DrawCircleV(Vector2{stepCards[i].x + 25.0f,
                            stepCards[i].y + 27.0f},
                    12.0f, Fade(stepColors[i], 0.16f));
        DrawCircleLines(static_cast<int>(stepCards[i].x + 25.0f),
                        static_cast<int>(stepCards[i].y + 27.0f),
                        10.0f, stepColors[i]);
        font_.drawText(FR_MONO, std::to_string(i + 1),
            stepCards[i].x + 19.0f, stepCards[i].y + 20.0f, TS_TAG,
            stepColors[i], 0.0f);
        float stepTitleSize = TS_LABEL;
        while (stepTitleSize > TS_TAG &&
               font_.measureText(FR_DISPLAY, stepTitles[i], stepTitleSize, 0.2f) >
                   stepCards[i].width - 60.0f) {
            stepTitleSize -= 1.0f;
        }
        font_.drawText(FR_DISPLAY, stepTitles[i], stepCards[i].x + 47.0f,
            stepCards[i].y + 13.0f, stepTitleSize, RAYWHITE, 0.2f);
        font_.drawText(FR_UI, ui_.fitText(stepDetails[i],
            stepCards[i].width - 60.0f, TS_TAG, font_),
            stepCards[i].x + 47.0f, stepCards[i].y + 43.0f,
            TS_TAG, UiKit::mutedColor());
    }
    for (int i = 0; i < 2; ++i) {
        const float arrowY = stepCards[i].y + stepCards[i].height + 3.0f;
        DrawLineEx(Vector2{216.0f, arrowY},
                   Vector2{216.0f, arrowY + 10.0f}, 2.0f,
                   Fade(i == 0 ? COLOR_CYAN : COLOR_GOLD, 0.8f));
        UiKit::drawTriangleSafe(Vector2{216.0f, arrowY + 14.0f},
                     Vector2{211.0f, arrowY + 8.0f},
                     Vector2{221.0f, arrowY + 8.0f},
                     i == 0 ? COLOR_CYAN : COLOR_GOLD);
    }

    DrawLineEx(Vector2{54.0f, 488.0f}, Vector2{378.0f, 488.0f}, 1.0f,
               Fade(COLOR_CYAN, 0.35f));
    font_.drawText(FR_DISPLAY, "ALARM HEAT", 58.0f, 502.0f, TS_LABEL,
                          COLOR_GOLD, 0.4f);
    font_.drawText(FR_MONO, "MISTAKES RAISE THE ALERT",
                       58.0f, 525.0f, TS_TAG, UiKit::mutedColor(), 0.1f);
    const Rectangle heatTrack = {58.0f, 547.0f, 316.0f, 18.0f};
    DrawRectangleRounded(heatTrack, 0.4f, 8, COLOR_MUTED);
    const Color heatColors[] = {
        COLOR_CYAN, Color{61, 190, 194, 255}, COLOR_GOLD,
        Color{255, 148, 57, 255}, COLOR_RED_ALERT
    };
    const float segmentGap = 4.0f;
    const float segmentWidth =
        (heatTrack.width - segmentGap * 4.0f) / 5.0f;
    const float heatPulse = 0.7f + 0.3f * std::sin(menuTime_ * 3.0f);
    for (int i = 0; i < 5; ++i) {
        DrawRectangleRounded(Rectangle{
            heatTrack.x + static_cast<float>(i) * (segmentWidth + segmentGap),
            heatTrack.y + 3.0f, segmentWidth, 12.0f}, 0.3f, 5,
            Fade(heatColors[i], i == 4 ? heatPulse : 0.72f));
    }
    drawWrapped(font_,
        "At the heat limit, the operation fails. Restart to clear mistakes.",
        58.0f, 578.0f, 312.0f, TS_TAG, UiKit::textColor(), 17.0f);
    font_.drawText(FR_MONO, "10 OPERATIONS  //  5 ALGORITHM FAMILIES",
                       58.0f, 688.0f, TS_TAG, COLOR_CYAN, 0.0f);

    const float centerTitleWidth = font_.measureText(FR_DISPLAY,
        "ALGORITHM STATE & UI GUIDE", TS_H3, 0.45f);
    font_.drawText(FR_DISPLAY, "ALGORITHM STATE & UI GUIDE",
        centerPanel.x + (centerPanel.width - centerTitleWidth) * 0.5f,
        143.0f, TS_H3, RAYWHITE, 0.45f);
    font_.drawText(FR_UI, "State colors show what the algorithm is doing.",
                   438.0f, 174.0f, TS_TAG, UiKit::mutedColor());

    const Vector2 treeRoot = {558.0f, 229.0f};
    const Vector2 treeLeft = {508.0f, 281.0f};
    const Vector2 treeRight = {608.0f, 281.0f};
    const Vector2 treeLeaves[] = {
        {483.0f, 333.0f}, {533.0f, 333.0f},
        {583.0f, 333.0f}, {633.0f, 333.0f}
    };
    DrawLineEx(treeRoot, treeLeft, 2.0f, COLOR_CYAN);
    DrawLineEx(treeRoot, treeRight, 2.0f, Fade(COLOR_MUTED, 0.9f));
    DrawLineEx(treeLeft, treeLeaves[0], 2.0f, COLOR_CYAN);
    DrawLineEx(treeLeft, treeLeaves[1], 2.0f, COLOR_CYAN);
    DrawLineEx(treeRight, treeLeaves[2], 2.0f, COLOR_GOLD);
    DrawLineEx(treeRight, treeLeaves[3], 2.0f, COLOR_RED_ALERT);

    const auto drawGuideNode = [](Vector2 center, Color color, float radius) {
        DrawCircleV(center, radius + 8.0f, Fade(color, 0.08f));
        DrawCircleV(center, radius, BG_DARK);
        DrawCircleLines(static_cast<int>(center.x), static_cast<int>(center.y),
                        radius, color);
        DrawCircleV(center, 3.0f, color);
    };
    drawGuideNode(treeRoot, COLOR_GOLD, 12.0f);
    drawGuideNode(treeLeft, COLOR_CYAN, 11.0f);
    drawGuideNode(treeRight, COLOR_MUTED, 11.0f);
    drawGuideNode(treeLeaves[0], COLOR_CYAN, 10.0f);
    drawGuideNode(treeLeaves[1], COLOR_CYAN, 10.0f);
    drawGuideNode(treeLeaves[2], COLOR_GOLD, 10.0f);
    drawGuideNode(treeLeaves[3], COLOR_RED_ALERT, 10.0f);
    const float calloutX = 704.0f;
    DrawLineEx(Vector2{574.0f, 229.0f}, Vector2{calloutX - 8.0f, 229.0f},
               1.2f, COLOR_GOLD);
    DrawLineEx(Vector2{523.0f, 281.0f}, Vector2{calloutX - 8.0f, 281.0f},
               1.2f, COLOR_CYAN);
    DrawLineEx(Vector2{647.0f, 333.0f}, Vector2{calloutX - 8.0f, 333.0f},
               1.2f, COLOR_RED_ALERT);
    font_.drawText(FR_MONO, "CURRENT", calloutX, 221.0f, TS_TAG,
                       COLOR_GOLD, 0.0f);
    font_.drawText(FR_MONO, "FRONTIER", calloutX, 273.0f, TS_TAG,
                       COLOR_CYAN, 0.0f);
    font_.drawText(FR_MONO, "REJECTED", calloutX, 325.0f, TS_TAG,
                       COLOR_RED_ALERT, 0.0f);

    DrawLineEx(Vector2{430.0f, 358.0f}, Vector2{890.0f, 358.0f}, 1.0f,
               Fade(COLOR_CYAN, 0.28f));
    font_.drawText(FR_DISPLAY, "ROUTE STATE", 438.0f, 369.0f, TS_TAG,
                          COLOR_CYAN, 0.35f);
    const Vector2 routeNodes[] = {
        {472.0f, 453.0f}, {548.0f, 419.0f}, {548.0f, 487.0f},
        {640.0f, 453.0f}, {732.0f, 419.0f}, {732.0f, 487.0f},
        {834.0f, 453.0f}
    };
    DrawLineEx(routeNodes[0], routeNodes[1], 2.5f, COLOR_CYAN);
    DrawLineEx(routeNodes[0], routeNodes[2], 2.5f, COLOR_GOLD);
    DrawLineEx(routeNodes[1], routeNodes[3], 2.5f, COLOR_GOLD);
    DrawLineEx(routeNodes[2], routeNodes[3], 2.5f, COLOR_CYAN);
    DrawLineEx(routeNodes[3], routeNodes[4], 2.5f, COLOR_GOLD);
    DrawLineEx(routeNodes[3], routeNodes[5], 2.5f, COLOR_CYAN);
    DrawLineEx(routeNodes[4], routeNodes[6], 2.5f, COLOR_RED_ALERT);
    DrawLineEx(routeNodes[5], routeNodes[6], 2.5f, COLOR_GOLD);
    for (int i = 0; i < 7; ++i) {
        const Color nodeColor = i == 0 || i == 2 ? COLOR_CYAN :
            i == 4 ? COLOR_RED_ALERT :
            i == 6 || i == 5 ? COLOR_GOLD : COLOR_CYAN;
        drawGuideNode(routeNodes[i], nodeColor, i == 0 || i == 6 ? 12.0f : 10.0f);
    }
    font_.drawText(FR_MONO, "START", 449.0f, 470.0f, TS_TAG,
                       COLOR_CYAN, 0.0f);
    font_.drawText(FR_MONO, "TARGET", 808.0f, 470.0f, TS_TAG,
                       COLOR_GOLD, 0.0f);
    DrawLineEx(Vector2{430.0f, 510.0f}, Vector2{890.0f, 510.0f}, 1.0f,
               Fade(COLOR_CYAN, 0.28f));
    const Color legendColors[] = {COLOR_CYAN, COLOR_GOLD, COLOR_RED_ALERT};
    const char* legendLabels[] = {
        "ACTIVE / FRONTIER",
        "ACCEPTED ROUTE",
        "REJECTED / THREAT"
    };
    for (int i = 0; i < 3; ++i) {
        const float y = 530.0f + static_cast<float>(i) * 34.0f;
        DrawCircleV(Vector2{449.0f, y + 7.0f}, 5.0f, legendColors[i]);
        font_.drawText(FR_MONO, legendLabels[i], 464.0f, y, TS_TAG,
                           legendColors[i], 0.0f);
    }

    float rightTitleSize = 17.0f;
    while (rightTitleSize > 14.0f &&
           font_.measureText(FR_DISPLAY, "INPUTS & OPERATIONS",
               rightTitleSize, 0.3f) > rightPanel.width - 24.0f) {
        rightTitleSize -= 1.0f;
    }
    const float rightTitleWidth = font_.measureText(FR_DISPLAY,
        "INPUTS & OPERATIONS", rightTitleSize, 0.3f);
    font_.drawText(FR_DISPLAY, "INPUTS & OPERATIONS",
        rightPanel.x + (rightPanel.width - rightTitleWidth) * 0.5f,
        143.0f, rightTitleSize, RAYWHITE, 0.3f);
    font_.drawText(FR_UI, "KEYBOARD + MOUSE", 947.0f, 171.0f, TS_TAG,
                   UiKit::mutedColor());
    const char* inputKeys[] = {
        "CLICK", "SPACE", "G", "ESC / M", "F11", "F12", "ACTIONS"
    };
    const char* inputDescriptions[] = {
        "Select a graph node or street.",
        "Step once; pause an auto-run.",
        "Run the algorithm automatically.",
        "M returns to the map unless it is a mission action key.",
        "Manually toggle fullscreen.",
        "Save a screenshot.",
        "Use mission-specific action keys."
    };
    for (int i = 0; i < 7; ++i) {
        const float rowY = 190.0f + static_cast<float>(i) * 64.0f;
        if (i > 0) {
            DrawLineEx(Vector2{946.0f, rowY}, Vector2{1238.0f, rowY},
                       1.0f, Fade(COLOR_MUTED, 0.62f));
        }
        const Rectangle keyRect = {946.0f, rowY + 15.0f, 82.0f, 30.0f};
        const Color keyColor = i == 3 ? COLOR_RED_ALERT :
                               i == 4 || i == 5 ? COLOR_GOLD : COLOR_CYAN;
        DrawRectangleRounded(keyRect, 0.14f, 6, Fade(keyColor, 0.12f));
        DrawRectangleRoundedLines(keyRect, 0.14f, 6,
                                  Fade(keyColor, 0.75f));
        const float keyWidth = font_.measureText(FR_MONO,
            inputKeys[i], TS_TAG, 0.0f);
        font_.drawText(FR_MONO, inputKeys[i],
            keyRect.x + (keyRect.width - keyWidth) * 0.5f,
            keyRect.y + 8.0f, TS_TAG, keyColor, 0.0f);
        drawWrapped(font_, inputDescriptions[i], 1040.0f, rowY + 12.0f,
                    194.0f, TS_TAG, UiKit::textColor(), 16.0f);
    }
    font_.drawText(FR_MONO, "AVL LAB: A  //  ENTER TO STEP",
                       946.0f, 659.0f, TS_TAG, COLOR_CYAN, 0.0f);

    const bool launchHovered = inside(mouse, INSTRUCTIONS_LAUNCH_BUTTON);
    const float launchPulse = 0.5f + 0.5f * std::sin(menuTime_ * 2.5f);
    if (launchHovered) {
        DrawRectangleRounded(Rectangle{
            INSTRUCTIONS_LAUNCH_BUTTON.x - 5.0f,
            INSTRUCTIONS_LAUNCH_BUTTON.y - 4.0f,
            INSTRUCTIONS_LAUNCH_BUTTON.width + 10.0f,
            INSTRUCTIONS_LAUNCH_BUTTON.height + 8.0f}, 0.12f, 8,
            Fade(COLOR_GOLD, 0.08f + launchPulse * 0.06f));
    }
    DrawRectangleRounded(INSTRUCTIONS_LAUNCH_BUTTON, 0.12f, 8,
                         Fade(COLOR_GOLD, 0.10f + launchPulse * 0.06f));
    DrawRectangleRoundedLines(INSTRUCTIONS_LAUNCH_BUTTON, 0.12f, 8,
                              Fade(COLOR_GOLD, 0.82f + launchPulse * 0.18f));
    const float launchKeyWidth = 68.0f;
    const float launchTextLeft = INSTRUCTIONS_LAUNCH_BUTTON.x + 18.0f;
    const float launchTextRight = INSTRUCTIONS_LAUNCH_BUTTON.x +
        INSTRUCTIONS_LAUNCH_BUTTON.width - launchKeyWidth - 24.0f;
    const std::string launchLabel = "LAUNCH PRACTICE SIMULATOR";
    float launchFontSize = 21.0f;
    while (launchFontSize > 16.0f &&
           font_.measureText(FR_DISPLAY, launchLabel, launchFontSize, 0.7f) >
               launchTextRight - launchTextLeft) {
        launchFontSize -= 1.0f;
    }
    const float launchLabelWidth = font_.measureText(FR_DISPLAY,
        launchLabel, launchFontSize, 0.7f);
    font_.drawText(FR_DISPLAY, launchLabel,
        launchTextLeft + (launchTextRight - launchTextLeft -
                         launchLabelWidth) * 0.5f,
        INSTRUCTIONS_LAUNCH_BUTTON.y + 19.0f, launchFontSize,
        COLOR_GOLD, 0.7f);
    const Rectangle enterKey = {
        INSTRUCTIONS_LAUNCH_BUTTON.x + INSTRUCTIONS_LAUNCH_BUTTON.width - 76.0f,
        INSTRUCTIONS_LAUNCH_BUTTON.y + 17.0f, 58.0f, 30.0f
    };
    DrawRectangleRounded(enterKey, 0.14f, 6, Fade(COLOR_GOLD, 0.14f));
    DrawRectangleRoundedLines(enterKey, 0.14f, 6, Fade(COLOR_GOLD, 0.72f));
    const float enterWidth = font_.measureText(FR_MONO, "ENTER", TS_TAG, 0.0f);
    font_.drawText(FR_MONO, "ENTER",
        enterKey.x + (enterKey.width - enterWidth) * 0.5f,
        enterKey.y + 9.0f, TS_TAG, COLOR_GOLD, 0.0f);
}

void GameApp::drawMap() {
    DrawRectangle(0, 0, CANVAS_WIDTH, CANVAS_HEIGHT, BG_DARK);
    if (campaignMapBackdrop_.id != 0) {
        const Rectangle source = {
            0.0f, 0.0f, static_cast<float>(campaignMapBackdrop_.width),
            static_cast<float>(campaignMapBackdrop_.height)
        };
        const Rectangle destination = {0.0f, 0.0f, 1280.0f, 720.0f};
        DrawTexturePro(campaignMapBackdrop_, source, destination,
                       Vector2{0.0f, 0.0f}, 0.0f, WHITE);
    }
    DrawRectangle(0, 0, 1280, 720, Fade(BLACK, 0.18f));

    const auto drawFrame = [](Rectangle rect, Color accent) {
        DrawRectangleRounded(
            Rectangle{rect.x + 4.0f, rect.y + 6.0f, rect.width, rect.height},
            0.035f, 10, Fade(BLACK, 0.72f));
        DrawRectangleRounded(rect, 0.035f, 10, Color{9, 20, 24, 248});
        DrawRectangleRoundedLines(rect, 0.035f, 10,
                                  Color{98, 117, 115, 255});
        DrawRectangleRoundedLines(
            Rectangle{rect.x + 5.0f, rect.y + 5.0f,
                      rect.width - 10.0f, rect.height - 10.0f},
            0.035f, 10, Fade(accent, 0.30f));
    };

    DrawRectangleGradientV(0, 0, 1280, 96, Color{25, 33, 35, 255},
                           Color{12, 21, 24, 255});
    DrawLineEx(Vector2{0.0f, 95.0f}, Vector2{1280.0f, 95.0f},
               2.0f, Color{112, 121, 112, 255});
    DrawLineEx(Vector2{0.0f, 99.0f}, Vector2{1280.0f, 99.0f},
               1.0f, Fade(COLOR_GOLD, 0.35f));

    Vector2 mouse = ui_.canvasMouse();
    ui_.drawButton(MAP_BACK_BUTTON, "MENU", true,
                   inside(mouse, MAP_BACK_BUTTON), "ESC", font_);
    font_.drawText(FR_DISPLAY, "CAMPAIGN", 178.0f, 13.0f, TS_H2,
                          UiKit::goldColor(), 1.0f);
    font_.drawText(FR_DISPLAY, "OPERATIONS MAP", 179.0f, 48.0f, TS_H3,
                          Color{225, 196, 128, 255}, 0.8f);

    const Rectangle sectorA = {552.0f, 20.0f, 250.0f, 55.0f};
    const Rectangle sectorB = {812.0f, 20.0f, 263.0f, 55.0f};
    const Rectangle starCounter = {1087.0f, 20.0f, 171.0f, 55.0f};
    DrawRectangleRounded(sectorA, 0.15f, 8, Color{32, 36, 31, 255});
    DrawRectangleRoundedLines(sectorA, 0.15f, 8,
                              Fade(COLOR_GOLD, 0.92f));
    font_.drawText(FR_DISPLAY, "SECTOR A: VAULT (01-10)",
        sectorA.x + 15.0f, sectorA.y + 17.0f, TS_LABEL,
        Color{239, 209, 137, 255}, 0.2f);
    DrawRectangleRounded(sectorB, 0.15f, 8, Color{25, 33, 36, 255});
    DrawRectangleRoundedLines(sectorB, 0.15f, 8,
                              Fade(Color{103, 119, 119, 255}, 0.85f));
    font_.drawText(FR_DISPLAY, "SECTOR B: CITY (LOCKED)",
        sectorB.x + 14.0f, sectorB.y + 17.0f, TS_LABEL,
        Color{164, 174, 170, 255}, 0.2f);
    DrawRectangleRounded(starCounter, 0.15f, 8, Color{25, 32, 31, 255});
    DrawRectangleRoundedLines(starCounter, 0.15f, 8,
                              Fade(COLOR_GOLD, 0.45f));
    const std::string starText = "STARS " +
        std::to_string(progress_.totalStars()) + "/30";
    const float starTextWidth = font_.measureText(FR_DISPLAY, starText, TS_BODY, 0.5f);
    font_.drawText(FR_DISPLAY, starText,
        starCounter.x + (starCounter.width - starTextWidth) * 0.5f,
        starCounter.y + 17.0f, TS_BODY, Color{239, 209, 137, 255}, 0.5f);

    const Rectangle vaultPanel = {44.0f, 122.0f, 555.0f, 512.0f};
    const Rectangle cityPanel = {758.0f, 122.0f, 480.0f, 512.0f};
    drawFrame(vaultPanel, COLOR_GOLD);
    drawFrame(cityPanel, COLOR_CYAN);
    font_.drawText(FR_DISPLAY, "VAULT OPERATIONS", 70.0f, 139.0f, TS_BODY,
                          Color{234, 213, 160, 255}, 0.6f);
    font_.drawText(FR_MONO, "10 MISSIONS  //  SELECT A NODE",
                       70.0f, 164.0f, TS_TAG, UiKit::mutedColor(), 0.3f);
    DrawLineEx(Vector2{67.0f, 187.0f}, Vector2{576.0f, 187.0f},
               1.0f, Fade(COLOR_CYAN, 0.28f));

    for (int level = 0; level < LevelManager::levelCount() - 1; ++level) {
        const Vector2 from = mapNodeCenter(level);
        const Vector2 to = mapNodeCenter(level + 1);
        const bool cleared = progress_.completed(level);
        const Color pathColor = cleared ? UiKit::greenColor() : COLOR_CYAN;
        DrawLineEx(from, to, 8.0f, Fade(pathColor, cleared ? 0.12f : 0.07f));
        DrawLineEx(from, to, 2.0f,
                   Fade(pathColor, cleared ? 0.72f : 0.30f));
    }

    for (int level = 0; level < LevelManager::levelCount(); ++level) {
        const LevelInfo& info = LevelManager::info(level);
        const Vector2 center = mapNodeCenter(level);
        const bool selected = level == selectedLevel_;
        const bool hovered = CheckCollisionPointCircle(mouse, center, 33.0f);
        const bool cleared = progress_.completed(level);
        const float pulse = 0.72f + 0.28f * std::sin(menuTime_ * 3.2f);
        const Color accent = selected ? COLOR_GOLD :
            cleared ? UiKit::greenColor() : COLOR_CYAN;
        const Color fill = selected ? Color{64, 53, 24, 255} :
            cleared ? Color{14, 53, 44, 255} : Color{13, 31, 37, 255};
        ui_.drawStars(static_cast<int>(center.x),
                      static_cast<int>(center.y - 42.0f),
                      progress_.bestStars(level), 5.0f);
        DrawCircleV(center, selected ? 36.0f : 32.0f,
                    Fade(accent, selected ? 0.10f * pulse : 0.05f));
        DrawCircleV(center, 26.0f, fill);
        DrawCircleLines(static_cast<int>(center.x),
                        static_cast<int>(center.y), 27.0f,
                        hovered ? RAYWHITE : Fade(accent,
                            selected ? 0.94f * pulse : 0.72f));
        DrawCircleLines(static_cast<int>(center.x),
                        static_cast<int>(center.y), 22.0f,
                        Fade(accent, 0.34f));
        const std::string number = level < 9
            ? "0" + std::to_string(level + 1)
            : std::to_string(level + 1);
        const float numberWidth = font_.measureText(FR_MONO, number, TS_SMALL, 0.4f);
        font_.drawText(FR_MONO, number, center.x - numberWidth * 0.5f,
                           center.y - 9.0f, TS_SMALL,
                           selected ? RAYWHITE :
                           cleared ? Color{140, 239, 193, 255} :
                                     Color{165, 212, 217, 255}, 0.4f);
        std::string firstTitleLine = info.title;
        std::string secondTitleLine;
        const float titleWidth = font_.measureText(
            FR_UI, firstTitleLine, TS_TAG);
        if (titleWidth > 100.0f) {
            float bestBalance = 100000.0f;
            std::string::size_type split = info.title.find(' ');
            while (split != std::string::npos) {
                const std::string first = info.title.substr(0, split);
                const std::string second = info.title.substr(split + 1);
                const float firstWidth = font_.measureText(
                    FR_UI, first, TS_TAG);
                const float secondWidth = font_.measureText(
                    FR_UI, second, TS_TAG);
                if (firstWidth <= 100.0f && secondWidth <= 100.0f) {
                    const float balance = firstWidth > secondWidth
                        ? firstWidth - secondWidth : secondWidth - firstWidth;
                    if (balance < bestBalance) {
                        bestBalance = balance;
                        firstTitleLine = first;
                        secondTitleLine = second;
                    }
                }
                split = info.title.find(' ', split + 1);
            }
        }
        const Color titleColor = selected
            ? Color{246, 219, 158, 255} : Color{169, 185, 183, 255};
        if (secondTitleLine.empty()) {
            font_.drawTextCentered(FR_UI, firstTitleLine,
                Rectangle{center.x - 50.0f, center.y + 36.0f, 100.0f, 20.0f},
                TS_TAG, titleColor);
        } else {
            font_.drawTextCentered(FR_UI, firstTitleLine,
                Rectangle{center.x - 50.0f, center.y + 31.0f, 100.0f, 20.0f},
                TS_TAG, titleColor);
            font_.drawTextCentered(FR_UI, secondTitleLine,
                Rectangle{center.x - 50.0f, center.y + 50.0f, 100.0f, 20.0f},
                TS_TAG, titleColor);
        }
    }

    font_.drawText(FR_DISPLAY, "CITY NETWORK", 786.0f, 139.0f, TS_BODY,
                          Color{161, 197, 197, 255}, 0.6f);
    font_.drawText(FR_MONO, "SECTOR B  //  EXPANSION PREVIEW",
                       786.0f, 164.0f, TS_TAG, UiKit::mutedColor(), 0.3f);
    DrawLineEx(Vector2{782.0f, 187.0f}, Vector2{1216.0f, 187.0f},
               1.0f, Fade(COLOR_CYAN, 0.24f));
    const Vector2 cityNodes[] = {
        {820.0f, 250.0f}, {910.0f, 222.0f}, {1000.0f, 250.0f},
        {1090.0f, 222.0f}, {1180.0f, 250.0f}, {865.0f, 332.0f},
        {955.0f, 360.0f}, {1045.0f, 332.0f}, {1135.0f, 360.0f},
        {910.0f, 442.0f}, {1090.0f, 442.0f}
    };
    const int cityEdges[][2] = {
        {0, 1}, {1, 2}, {2, 3}, {3, 4}, {0, 5}, {1, 5},
        {1, 6}, {2, 6}, {2, 7}, {3, 7}, {3, 8}, {4, 8},
        {5, 6}, {6, 7}, {7, 8}, {5, 9}, {6, 9}, {7, 10}, {8, 10}
    };
    for (int edge = 0; edge < 19; ++edge) {
        DrawLineEx(cityNodes[cityEdges[edge][0]],
                   cityNodes[cityEdges[edge][1]], 1.5f,
                   Fade(COLOR_CYAN, 0.20f));
    }
    for (int node = 0; node < 11; ++node) {
        DrawCircleV(cityNodes[node], 10.0f, Color{11, 28, 33, 255});
        DrawCircleLines(static_cast<int>(cityNodes[node].x),
                        static_cast<int>(cityNodes[node].y), 10.0f,
                        Fade(COLOR_CYAN, 0.34f));
    }
    DrawRectangleRounded(Rectangle{819.0f, 276.0f, 360.0f, 126.0f},
                         0.06f, 8, Fade(Color{6, 14, 18, 255}, 0.94f));
    DrawRectangleRoundedLines(Rectangle{819.0f, 276.0f, 360.0f, 126.0f},
                              0.06f, 8, Fade(COLOR_CYAN, 0.38f));
    const Vector2 lockCenter = {999.0f, 308.0f};
    DrawCircleLines(static_cast<int>(lockCenter.x),
                    static_cast<int>(lockCenter.y), 12.0f,
                    Color{141, 160, 156, 255});
    DrawRectangleRounded(Rectangle{985.0f, 306.0f, 28.0f, 22.0f},
                         0.12f, 6, Color{141, 160, 156, 255});
    DrawCircleV(Vector2{999.0f, 316.0f}, 2.2f, Color{17, 26, 28, 255});
    font_.drawText(FR_DISPLAY, "CITY SECTOR LOCKED",
        875.0f, 340.0f, TS_SMALL, Color{204, 214, 208, 255}, 0.4f);
    const std::string preview = "This build includes 10 Vault missions.";
    const float previewWidth = font_.measureText(FR_UI, preview, TS_TAG);
    font_.drawText(FR_UI, preview, 999.0f - previewWidth * 0.5f, 374.0f, TS_TAG, Color{153, 170, 168, 255});
    font_.drawText(FR_MONO, "CITY OPERATIONS ARE NOT AVAILABLE YET",
        841.0f, 525.0f, TS_TAG, Color{154, 174, 172, 255}, 0.3f);

    DrawRectangleGradientV(0, 630, 1280, 170,
                           Color{11, 19, 21, 255},
                           Color{7, 12, 15, 255});
    DrawLineEx(Vector2{0.0f, 630.0f}, Vector2{1280.0f, 630.0f},
               2.0f, Color{91, 104, 98, 255});
    DrawLineEx(Vector2{0.0f, 634.0f}, Vector2{1280.0f, 634.0f},
               1.0f, Fade(COLOR_CYAN, 0.28f));
    const LevelInfo& selectedInfo = LevelManager::info(selectedLevel_);
    const std::string missionNumber = selectedLevel_ < 9
        ? "0" + std::to_string(selectedLevel_ + 1)
        : std::to_string(selectedLevel_ + 1);
    const Rectangle selectedPanel = {22.0f, 686.0f, 886.0f, 62.0f};
    DrawRectangleRounded(selectedPanel, 0.12f, 8, Color{12, 22, 24, 255});
    DrawRectangleRoundedLines(selectedPanel, 0.12f, 8,
                              Fade(Color{99, 121, 117, 255}, 0.9f));
    const std::string selectedTitle = "SELECTED: MISSION " + missionNumber +
        "  //  " + selectedInfo.title;
    const std::string fittedTitle = ui_.fitText(selectedTitle, 842.0f, TS_H3, font_);
    font_.drawText(FR_DISPLAY, fittedTitle, 43.0f, 699.0f, TS_H3,
                          Color{224, 232, 224, 255}, 0.5f);
    const std::string algorithmLabel = "ALGORITHM: " + selectedInfo.algorithm;
    font_.drawText(FR_MONO, ui_.fitText(algorithmLabel, 842.0f, TS_TAG, font_),
        44.0f, 729.0f, TS_TAG, Color{143, 208, 206, 255}, 0.2f);
    const bool launchHovered = inside(mouse, MAP_LAUNCH_BUTTON);
    const float launchPulse = 0.78f + 0.22f * std::sin(menuTime_ * 3.0f);
    DrawRectangleRounded(MAP_LAUNCH_BUTTON, 0.14f, 8,
        launchHovered ? Color{74, 59, 24, 255} : Color{39, 34, 20, 255});
    DrawRectangleRoundedLines(MAP_LAUNCH_BUTTON, 0.14f, 8,
        Fade(COLOR_GOLD, launchHovered ? 1.0f : launchPulse));
    const std::string launchLabel = "OPEN BRIEFING  [ENTER]";
    const float launchWidth = font_.measureText(FR_DISPLAY, launchLabel, TS_BODY, 0.4f);
    font_.drawText(FR_DISPLAY, launchLabel,
        MAP_LAUNCH_BUTTON.x + (MAP_LAUNCH_BUTTON.width - launchWidth) * 0.5f,
        MAP_LAUNCH_BUTTON.y + 22.0f, TS_BODY,
        Color{242, 207, 123, 255}, 0.4f);
    font_.drawText(FR_MONO, "ARROWS TO SELECT   //   ESC TO MENU",
        41.0f, 764.0f, TS_TAG, Color{153, 170, 168, 255}, 0.2f);
}

void GameApp::drawLevel() {
    if (controller_ == 0) {
        return;
    }
    controller_->buildScene(scene_);
    const LevelInfo& info = LevelManager::info(currentLevel_);
    drawReferenceArtwork(currentLevel_ == 2 ? 2 : 1);
    DrawRectangleGradientV(0, 0, 1280, 98, Color{23, 31, 33, 255},
                           Color{10, 17, 20, 255});
    DrawLineEx(Vector2{0.0f, 96.0f}, Vector2{1280.0f, 96.0f},
               2.0f, Color{103, 116, 111, 255});
    const std::string mapKey = !briefing_ &&
        hasEnabledContextKey(KEY_M) ? "" : "M";
    ui_.drawButton(LEVEL_BACK_BUTTON, "MAP", true,
        inside(ui_.canvasMouse(), LEVEL_BACK_BUTTON), mapKey, font_);
    ui_.drawButton(LEVEL_GUIDE_BUTTON, "GUIDE", true,
        inside(ui_.canvasMouse(), LEVEL_GUIDE_BUTTON), "?", font_);
    font_.drawText(FR_DISPLAY_BOLD, ui_.fitText("MISSION " + info.id + ": " +
        info.title, 610.0f, TS_H2, font_), 292.0f, 17.0f, TS_H2,
        UiKit::goldColor(), 0.7f);
    font_.drawText(FR_UI, ui_.fitText(scene_.stageText, 600.0f, TS_TAG, font_),
        294.0f, 55.0f, TS_TAG, UiKit::tealColor());
    const std::string heatText = "HEAT " +
        std::to_string(controller_->score().heat()) + "/" +
        std::to_string(controller_->score().heatCapacity());
    font_.drawText(FR_DISPLAY, heatText, 914.0f, 23.0f, TS_TAG,
                          UiKit::coralColor(), 0.2f);
    font_.drawText(FR_DISPLAY, "MISTAKES " +
        std::to_string(controller_->score().mistakes()), 1036.0f, 23.0f, TS_TAG, UiKit::coralColor(), 0.2f);
    font_.drawText(FR_MONO, formatDuration(missionElapsed_), 1175.0f, 24.0f, TS_SMALL, UiKit::textColor(), 0.2f);

    ui_.drawPanel(Rectangle{48.0f, 122.0f, 400.0f, 516.0f},
                  "NEXT MOVE", font_);
    const float promptBottom = drawWrapped(font_, scene_.prompt,
        64.0f, 169.0f, 368.0f, TS_TAG, UiKit::textColor(), 17.0f);
    const float stateTop = maxValue(238.0f, promptBottom + 10.0f);
    statePanel_.draw(
        Rectangle{48.0f, stateTop, 400.0f, 638.0f - stateTop}, scene_);

    renderer_.drawGraph(GRAPH_PANEL, controller_->graph(), scene_);
    const char* speeds[] = {"SLOW", "NORMAL", "FAST"};
    Vector2 mouse = ui_.canvasMouse();
    DrawRectangleGradientV(0, 638, 1280, 162,
                           Color{18, 27, 30, 255}, Color{8, 13, 16, 255});
    DrawLineEx(Vector2{0.0f, 638.0f}, Vector2{1280.0f, 638.0f},
               2.0f, Color{93, 108, 104, 255});
    for (int i = 0; i < scene_.buttons.size(); ++i) {
        Rectangle rect = contextualButtonRect(i);
        const ActionButton& button = scene_.buttons[i];
        std::string label = button.label;
        if (currentLevel_ == 0 && scene_.stageText == "Question 4/7" &&
            button.id >= ACT_OPTION_0 && button.id <= ACT_OPTION_3) {
            const char* matrixOptions[] = {
                "Docks->Mall=1; Mall->Docks=0",
                "Mall->Docks=0; Docks->Mall=1",
                "Mall->Docks=1; Docks->Mall=1",
                "Mall->Docks=1; Docks->Mall=0"
            };
            label = matrixOptions[button.id - ACT_OPTION_0];
        }
        ui_.drawButton(rect, label, button.enabled, inside(mouse, rect),
                       button.key, font_);
    }
    ui_.drawButton(LEVEL_RUN_BUTTON,
        animation_.running() ? "PAUSE RUN" : "RUN",
        controller_->isPlaying(), inside(mouse, LEVEL_RUN_BUTTON), "G", font_);
    ui_.drawButton(LEVEL_STEP_BUTTON, "STEP",
        controller_->isPlaying(), inside(mouse, LEVEL_STEP_BUTTON), "SPACE", font_);
    ui_.drawButton(LEVEL_RESTART_BUTTON, "RESTART", true,
        inside(mouse, LEVEL_RESTART_BUTTON), "", font_);
    ui_.drawButton(LEVEL_SPEED_BUTTON, speeds[speedIndex_], true,
        inside(mouse, LEVEL_SPEED_BUTTON), "", font_);
    DrawRectangleRounded(Rectangle{646.0f, 718.0f, 612.0f, 46.0f},
                         0.12f, 8, UiKit::panelColor());
    DrawRectangleRoundedLines(Rectangle{646.0f, 718.0f, 612.0f, 46.0f},
                              0.12f, 8, UiKit::borderColor());
    font_.drawText(FR_UI, ui_.fitText(controller_->message(), 584.0f, TS_TAG, font_),
                   660.0f, 733.0f, TS_TAG, UiKit::textColor());
    if (briefing_) {
        drawBriefing();
    }
}

void GameApp::drawBriefing() {
    const LevelInfo& info = LevelManager::info(currentLevel_);
    drawReferenceArtwork(0);
    DrawRectangle(0, 0, 1280, 98, Color{18, 27, 30, 255});
    DrawLineEx(Vector2{0.0f, 96.0f}, Vector2{1280.0f, 96.0f},
               2.0f, Color{103, 116, 111, 255});
    DrawLineEx(Vector2{0.0f, 100.0f}, Vector2{1280.0f, 100.0f},
               1.0f, Fade(COLOR_GOLD, 0.34f));
    const Rectangle back = BRIEFING_TOP_BACK_BUTTON;
    ui_.drawButton(back, "MAP", true, inside(ui_.canvasMouse(), back),
                   "M", font_);
    font_.drawTextCentered(FR_DISPLAY_BOLD, "MISSION BRIEFING",
        Rectangle{170.0f, 16.0f, 850.0f, 62.0f}, TS_H3,
        UiKit::goldColor());
    const std::string starsText = "STARS " +
        std::to_string(progress_.totalStars()) + "/30";
    font_.drawText(FR_DISPLAY, starsText, 1082.0f, 34.0f, TS_H3,
                          Color{239, 209, 137, 255}, 0.5f);

    const Rectangle briefingPanel = {50.0f, 132.0f, 550.0f, 500.0f};
    const Rectangle quickCard = {620.0f, 132.0f, 612.0f, 500.0f};
    const auto drawFrame = [](Rectangle rect, Color accent) {
        DrawRectangleRounded(
            Rectangle{rect.x + 5.0f, rect.y + 7.0f, rect.width, rect.height},
            0.035f, 10, Fade(BLACK, 0.78f));
        DrawRectangleRounded(rect, 0.035f, 10, Color{8, 20, 24, 250});
        DrawRectangleRoundedLines(rect, 0.035f, 10,
                                  Color{99, 116, 112, 255});
        DrawRectangleRoundedLines(
            Rectangle{rect.x + 5.0f, rect.y + 5.0f,
                      rect.width - 10.0f, rect.height - 10.0f},
            0.035f, 10, Fade(accent, 0.38f));
    };
    drawFrame(briefingPanel, COLOR_GOLD);
    drawFrame(quickCard, COLOR_CYAN);
    const std::string missionLine = "OPERATION " + info.id + "  //  " +
        info.actTitle;
    DrawRectangleRounded(Rectangle{76.0f, 154.0f, 466.0f, 34.0f},
                         0.16f, 8, Color{100, 77, 31, 255});
    font_.drawText(FR_DISPLAY, ui_.fitText(missionLine, 440.0f, TS_TAG, font_),
        88.0f, 162.0f, TS_TAG, Color{255, 239, 193, 255}, 0.3f);
    font_.drawText(FR_DISPLAY_BOLD, ui_.fitText(info.title, 474.0f, TS_H3, font_),
        76.0f, 205.0f, TS_H3, Color{232, 236, 228, 255}, 0.4f);
    font_.drawText(FR_UI, ui_.fitText(info.algorithm, 465.0f, TS_LABEL, font_),
        76.0f, 239.0f, TS_LABEL, Color{76, 222, 226, 255});
    font_.drawText(FR_DISPLAY, "HEIST BRIEFING", 76.0f, 274.0f, TS_BODY,
                          Color{79, 212, 219, 255}, 0.5f);
    const float missionHeight = static_cast<float>(font_.drawTextWrapped(
        FR_UI, info.mission, Rectangle{76.0f, 299.0f, 465.0f, 80.0f},
        TS_LABEL, UiKit::textColor(), 1.27f));
    const float missionEnd = 299.0f + missionHeight;
    float objectiveHeadingY = maxValue(383.0f, missionEnd + 9.0f);
    font_.drawText(FR_DISPLAY, "MISSION OBJECTIVE", 76.0f, objectiveHeadingY, TS_SMALL, Color{79, 212, 219, 255}, 0.4f);
    const float objectiveTextY = objectiveHeadingY + 25.0f;
    const float objectiveHeight = static_cast<float>(font_.drawTextWrapped(
        FR_UI, info.objective,
        Rectangle{76.0f, objectiveTextY, 465.0f,
                  maxValue(0.0f, 510.0f - objectiveTextY)},
        TS_LABEL, UiKit::textColor(), 1.27f));
    const float objectiveEnd = objectiveTextY + objectiveHeight;
    const float thresholdsY = minValue(535.0f,
        maxValue(526.0f, objectiveEnd + 11.0f));
    font_.drawText(FR_DISPLAY, "STAR THRESHOLDS", 76.0f, thresholdsY, TS_LABEL, Color{79, 212, 219, 255}, 0.4f);
    ui_.drawStars(122, static_cast<int>(thresholdsY + 43.0f), 3, 14.0f);
    const std::string thresholdText = info.isRoute
        ? "3: optimal, no assists  |  2: within 125%, <=1 event"
        : "3: no mistakes or assists  |  2: up to 2 events";
    font_.drawText(FR_UI, ui_.fitText(thresholdText, 410.0f, TS_TAG, font_),
        160.0f, thresholdsY + 37.0f, TS_TAG, UiKit::textColor());
    font_.drawText(FR_UI, ui_.fitText("Heat limit: " +
        std::to_string(controller_->score().heatCapacity()) +
        "  //  Complexity: " + info.complexity, 465.0f, TS_TAG, font_),
        76.0f, thresholdsY + 62.0f, TS_TAG, UiKit::mutedColor());

    font_.drawText(FR_DISPLAY, "LIVE ALGORITHM QUICK-CARD",
        650.0f, 153.0f, TS_BODY, Color{234, 213, 160, 255}, 0.5f);
    renderer_.drawSceneFit(Rectangle{642.0f, 192.0f, 568.0f, 238.0f},
                           controller_->graph(), scene_);
    font_.drawText(FR_UI, ui_.fitText(info.concepts, 530.0f, TS_TAG, font_),
        650.0f, 443.0f, TS_TAG, Color{154, 193, 194, 255});
    font_.drawText(FR_MONO, "CURRENT MISSION STATE",
        650.0f, 470.0f, TS_TAG, UiKit::mutedColor(), 0.3f);
    const float footerY = 640.0f;
    DrawRectangleGradientV(0, 632, 1280, 168,
                           Color{17, 26, 29, 255}, Color{8, 13, 16, 255});
    DrawLineEx(Vector2{0.0f, 632.0f}, Vector2{1280.0f, 632.0f},
               2.0f, Color{91, 104, 98, 255});
    const Rectangle backButton = BRIEFING_BACK_BUTTON;
    const Rectangle engageButton = BRIEFING_LAUNCH_BUTTON;
    ui_.drawButton(backButton, "BACK TO MAP", true,
        inside(ui_.canvasMouse(), backButton), "", font_);
    ui_.drawButton(engageButton, "ENGAGE MISSION  [ENTER]", true,
        inside(ui_.canvasMouse(), engageButton), "", font_);
    font_.drawText(FR_MONO, "REVIEW THE OBJECTIVE, THEN ENGAGE",
        360.0f, footerY + 22.0f, TS_TAG, Color{155, 176, 173, 255}, 0.3f);
}

void GameApp::drawReferenceArtwork(int index) const {
    if (index < 0 || index >= 6 || screenArtwork_[index].id == 0) {
        return;
    }
    const Rectangle source = {
        0.0f, 0.0f, static_cast<float>(screenArtwork_[index].width),
        static_cast<float>(screenArtwork_[index].height)
    };
    const Rectangle destination = {0.0f, 0.0f, 1280.0f, 720.0f};
    DrawTexturePro(screenArtwork_[index], source, destination,
                   Vector2{0.0f, 0.0f}, 0.0f, WHITE);
    DrawRectangle(0, 0, 1280, 720, Fade(BLACK, 0.16f));
}

void GameApp::drawResult() {
    if (controller_ == 0) {
        return;
    }
    const bool cleared = controller_->isCleared();
    const LevelInfo& info = LevelManager::info(currentLevel_);
    drawReferenceArtwork(3);
    DrawRectangleGradientV(0, 0, 1280, 98, Color{23, 31, 33, 255},
                           Color{10, 17, 20, 255});
    DrawLineEx(Vector2{0.0f, 96.0f}, Vector2{1280.0f, 96.0f},
               2.0f, Color{103, 116, 111, 255});
    const Rectangle back = RESULT_TOP_BACK_BUTTON;
    ui_.drawButton(back, "MAP", true, inside(ui_.canvasMouse(), back),
                   "M", font_);
    const std::string header = "MISSION " + info.id + ": " +
        (cleared ? "DISTRICT CLEARED" : "OPERATION FAILED");
    font_.drawText(FR_DISPLAY, ui_.fitText(header, 650.0f, TS_H2, font_),
        180.0f, 25.0f, TS_H2,
        cleared ? UiKit::greenColor() : UiKit::coralColor(), 0.6f);
    font_.drawText(FR_DISPLAY, "HEAT " +
        std::to_string(controller_->score().heat()) + "/" +
        std::to_string(controller_->score().heatCapacity()), 880.0f, 27.0f, TS_TAG, UiKit::coralColor(), 0.2f);
    font_.drawText(FR_MONO, formatDuration(missionElapsed_), 1150.0f, 25.0f, TS_SMALL, UiKit::textColor(), 0.2f);

    const Rectangle reportPanel = {292.0f, 122.0f, 696.0f, 500.0f};
    DrawRectangleRounded(Rectangle{reportPanel.x + 5.0f, reportPanel.y + 7.0f,
                                   reportPanel.width, reportPanel.height},
                         0.035f, 10, Fade(BLACK, 0.8f));
    DrawRectangleRounded(reportPanel, 0.035f, 10, Color{9, 20, 24, 250});
    DrawRectangleRoundedLines(reportPanel, 0.035f, 10,
        cleared ? Fade(UiKit::greenColor(), 0.88f)
                : Fade(UiKit::coralColor(), 0.88f));
    DrawRectangleRoundedLines(
        Rectangle{reportPanel.x + 5.0f, reportPanel.y + 5.0f,
                  reportPanel.width - 10.0f, reportPanel.height - 10.0f},
        0.035f, 10, Fade(COLOR_CYAN, 0.22f));
    ui_.drawStars(640, 172, controller_->stars(), 17.0f);
    const std::string resultTitle = cleared ? "MISSION ACCOMPLISHED"
                                            : "MISSION FAILED";
    const float resultTitleWidth = font_.measureText(FR_DISPLAY, resultTitle, TS_H2, 0.7f);
    font_.drawText(FR_DISPLAY, resultTitle,
        (CANVAS_WIDTH - resultTitleWidth) * 0.5f, 211.0f, TS_H2,
        cleared ? Color{230, 194, 109, 255} : UiKit::coralColor(), 0.7f);
    const float titleWidth = font_.measureText(FR_UI, info.title, TS_LABEL);
    font_.drawText(FR_UI, info.title, (CANVAS_WIDTH - titleWidth) * 0.5f,
                   251.0f, TS_LABEL, UiKit::tealColor());

    DrawLineEx(Vector2{324.0f, 283.0f}, Vector2{956.0f, 283.0f},
               1.0f, Fade(COLOR_CYAN, 0.3f));
    font_.drawText(FR_DISPLAY, "MISTAKES", 332.0f, 299.0f, TS_TAG,
                          UiKit::tealColor(), 0.2f);
    font_.drawText(FR_DISPLAY, "ASSISTS USED", 654.0f, 299.0f, TS_TAG,
                          UiKit::tealColor(), 0.2f);
    font_.drawText(FR_UI, std::to_string(controller_->score().mistakes()),
                   332.0f, 323.0f, TS_H2, UiKit::textColor());
    font_.drawText(FR_UI, std::to_string(controller_->score().assists()),
                   654.0f, 323.0f, TS_H2, UiKit::textColor());
    font_.drawText(FR_DISPLAY, "HEAT", 332.0f, 355.0f, TS_TAG,
                          UiKit::tealColor(), 0.2f);
    font_.drawText(FR_DISPLAY, "TIME ELAPSED", 654.0f, 355.0f, TS_TAG,
                          UiKit::tealColor(), 0.2f);
    font_.drawText(FR_UI, std::to_string(controller_->score().heat()) + " / " +
                   std::to_string(controller_->score().heatCapacity()),
                   332.0f, 379.0f, TS_BODY, UiKit::textColor());
    font_.drawText(FR_UI, formatDuration(missionElapsed_), 654.0f, 379.0f, TS_BODY, UiKit::textColor());

    Rectangle verification = {320.0f, 421.0f, 640.0f, 198.0f};
    DrawRectangleRounded(verification, 0.045f, 8,
                         Color{10, 29, 29, 255});
    DrawRectangleRoundedLines(verification, 0.045f, 8,
        Fade(cleared ? UiKit::greenColor() : UiKit::coralColor(), 0.82f));
    font_.drawText(FR_DISPLAY, "ALGORITHM VERIFICATION",
        340.0f, 435.0f, TS_LABEL,
        cleared ? UiKit::greenColor() : UiKit::coralColor(), 0.3f);
    const std::string answer = ui_.fitText(controller_->referenceAnswer(),
                                           598.0f, TS_TAG, font_);
    font_.drawText(FR_UI, answer, 340.0f, 462.0f, TS_TAG, UiKit::textColor());
    const std::string explanation = ui_.fitText(info.explanation, 598.0f, TS_TAG, font_);
    font_.drawText(FR_UI, explanation, 340.0f, 488.0f, TS_TAG, UiKit::mutedColor());
    if (controller_->score().autoRunUsed()) {
        font_.drawText(FR_UI, "Auto-run was used; stars are capped at one.",
                       340.0f, 518.0f, TS_TAG, UiKit::coralColor());
    }
    if (currentLevel_ == 2) {
        font_.drawText(FR_UI, "Route cost: " +
                       std::to_string(controller_->score().routeCost()) +
                       "  //  Reference: " +
                       std::to_string(controller_->score().referenceCost()),
                       340.0f, 542.0f, TS_TAG, UiKit::tealColor());
    }

    ValidationReport validationReport = controller_->finalValidation();
    int passed = 0;
    for (int i = 0; i < validationReport.total(); ++i) {
        if (validationReport.check(i).passed) {
            ++passed;
        }
    }
    font_.drawText(FR_UI, "VALIDATION CHECKS: " + std::to_string(passed) + "/" +
        std::to_string(validationReport.total()) + "   //   " + info.complexity,
        340.0f, 588.0f, TS_TAG,
        passed == validationReport.total()
            ? UiKit::greenColor() : UiKit::coralColor());

    Vector2 mouse = ui_.canvasMouse();
    DrawRectangleGradientV(0, 638, 1280, 162,
                           Color{18, 27, 30, 255}, Color{8, 13, 16, 255});
    DrawLineEx(Vector2{0.0f, 638.0f}, Vector2{1280.0f, 638.0f},
               2.0f, Color{93, 108, 104, 255});
    ui_.drawButton(RESULT_MAP_BUTTON, "CAMPAIGN MAP", true,
        inside(mouse, RESULT_MAP_BUTTON), "", font_);
    ui_.drawButton(RESULT_RETRY_BUTTON, "RETRY", true,
        inside(mouse, RESULT_RETRY_BUTTON), "", font_);
    if (currentLevel_ + 1 < LevelManager::levelCount()) {
        ui_.drawButton(RESULT_NEXT_BUTTON, "NEXT MISSION  [ENTER]", true,
            inside(mouse, RESULT_NEXT_BUTTON), "", font_);
    } else {
        ui_.drawButton(RESULT_NEXT_BUTTON, "CAMPAIGN COMPLETE", false,
            false, "", font_);
    }
}

void GameApp::drawSurvivalTree(int node, float x, float y, float offset) {
    if (node == NONE || node < 0 ||
        node >= static_cast<int>(survivalNodes_.size()) ||
        !survivalNodes_[node].active) {
        return;
    }
    const SurvivalNode& current = survivalNodes_[node];
    const Vector2 center = {x, y};
    const float nextOffset = maxValue(28.0f, offset * 0.52f);
    if (current.left != NONE) {
        const Vector2 child = {x - offset, y + 78.0f};
        DrawLineEx(center, child, 4.0f, Fade(COLOR_CYAN, 0.42f));
        drawSurvivalTree(current.left, child.x, child.y, nextOffset);
    }
    if (current.right != NONE) {
        const Vector2 child = {x + offset, y + 78.0f};
        DrawLineEx(center, child, 4.0f, Fade(COLOR_CYAN, 0.42f));
        drawSurvivalTree(current.right, child.x, child.y, nextOffset);
    }
    const bool active = node == survivalCursor_;
    const Color accent = active ? COLOR_GOLD : UiKit::tealColor();
    DrawCircleV(center, active ? 36.0f : 30.0f,
                Fade(accent, active ? 0.14f : 0.07f));
    DrawCircleV(center, 26.0f,
                active ? Color{56, 47, 26, 255} : Color{13, 30, 35, 255});
    DrawCircleLines(static_cast<int>(x), static_cast<int>(y), 27.0f,
                    Fade(accent, active ? 0.98f : 0.78f));
    const std::string value = std::to_string(current.value);
    const float width = font_.measureText(FR_MONO, value, TS_SMALL, 0.2f);
    font_.drawText(FR_MONO, value, x - width * 0.5f, y - 9.0f, TS_SMALL,
                       active ? RAYWHITE : Color{193, 221, 219, 255}, 0.2f);
}

void GameApp::drawSurvival() {
    drawReferenceArtwork(4);
    DrawRectangleGradientV(0, 0, 1280, 94, Color{23, 31, 33, 255},
                           Color{10, 17, 20, 255});
    DrawLineEx(Vector2{0.0f, 94.0f}, Vector2{1280.0f, 94.0f},
               2.0f, Color{103, 116, 111, 255});
    Vector2 mouse = ui_.canvasMouse();
    ui_.drawButton(SURVIVAL_BACK_BUTTON, "QUIT", true,
        inside(mouse, SURVIVAL_BACK_BUTTON), "ESC", font_);
    ui_.drawButton(SURVIVAL_PAUSE_BUTTON,
        survivalPaused_ ? "RESUME" : "PAUSE", true,
        inside(mouse, SURVIVAL_PAUSE_BUTTON), "P", font_);
    font_.drawText(FR_DISPLAY, "ENDLESS SURVIVAL", 298.0f, 15.0f, TS_H2,
                          UiKit::goldColor(), 0.6f);
    font_.drawText(FR_UI, "BST INSERTION / DELETION PROTOCOL",
        300.0f, 52.0f, TS_TAG, UiKit::tealColor());
    font_.drawText(FR_DISPLAY, "SCORE " + std::to_string(survivalScore_ * 100),
        780.0f, 25.0f, TS_TAG, Color{232, 198, 119, 255}, 0.3f);
    font_.drawText(FR_MONO, formatDuration(survivalElapsed_), 962.0f, 26.0f, TS_SMALL, UiKit::textColor(), 0.2f);
    font_.drawText(FR_DISPLAY, "NEXT " +
        formatDuration(survivalDeadline_), 1112.0f, 25.0f, TS_TAG,
        UiKit::coralColor(), 0.2f);

    const Rectangle queuePanel = {20.0f, 114.0f, 310.0f, 532.0f};
    const Rectangle treePanel = {350.0f, 114.0f, 908.0f, 532.0f};
    const auto drawFrame = [](Rectangle rect, Color accent) {
        DrawRectangleRounded(
            Rectangle{rect.x + 4.0f, rect.y + 6.0f, rect.width, rect.height},
            0.035f, 10, Fade(BLACK, 0.74f));
        DrawRectangleRounded(rect, 0.035f, 10, Color{8, 19, 23, 249});
        DrawRectangleRoundedLines(rect, 0.035f, 10,
                                  Color{93, 112, 109, 255});
        DrawRectangleRoundedLines(
            Rectangle{rect.x + 5.0f, rect.y + 5.0f,
                      rect.width - 10.0f, rect.height - 10.0f},
            0.035f, 10, Fade(accent, 0.32f));
    };
    drawFrame(queuePanel, COLOR_GOLD);
    drawFrame(treePanel, COLOR_CYAN);
    font_.drawText(FR_DISPLAY, "OPERATION QUEUE", 42.0f, 134.0f, TS_BODY,
                          Color{224, 228, 219, 255}, 0.4f);
    DrawLineEx(Vector2{40.0f, 165.0f}, Vector2{310.0f, 165.0f},
               1.0f, Fade(COLOR_CYAN, 0.32f));
    font_.drawText(FR_UI, "CURRENT TASK", 42.0f, 188.0f, TS_TAG, UiKit::tealColor());
    const std::string operationName = survivalOperation_ == 0
        ? "INSERT" : "DELETE";
    DrawRectangleRounded(Rectangle{42.0f, 216.0f, 266.0f, 50.0f},
                         0.12f, 8, Color{24, 35, 36, 255});
    DrawRectangleRoundedLines(Rectangle{42.0f, 216.0f, 266.0f, 50.0f},
        0.12f, 8, Fade(survivalOperation_ == 0 ? COLOR_GOLD : COLOR_CYAN, 0.84f));
    font_.drawText(FR_DISPLAY, operationName + " (" +
        std::to_string(survivalCandidate_) + ")",
        58.0f, 231.0f, TS_BODY, Color{236, 214, 162, 255}, 0.4f);
    font_.drawText(FR_UI, "CURRENT NODE", 42.0f, 291.0f, TS_TAG,
                   UiKit::mutedColor());
    const std::string currentNode = survivalCursor_ == NONE
        ? "EMPTY TREE" : std::to_string(survivalNodes_[survivalCursor_].value);
    font_.drawText(FR_MONO, currentNode, 42.0f, 315.0f, TS_H3,
                       UiKit::textColor(), 0.4f);
    font_.drawText(FR_UI, survivalDirection_ < 0 ? "BRANCH: LEFT" :
                   survivalDirection_ > 0 ? "BRANCH: RIGHT" :
                                             "BRANCH: NOT SELECTED",
                   42.0f, 350.0f, TS_TAG, UiKit::tealColor());
    DrawLineEx(Vector2{40.0f, 383.0f}, Vector2{310.0f, 383.0f},
               1.0f, Fade(COLOR_CYAN, 0.3f));
    font_.drawText(FR_DISPLAY, "SYSTEM HEALTH / LIVES", 42.0f, 400.0f, TS_TAG,
                          UiKit::coralColor(), 0.2f);
    for (int i = 0; i < 3; ++i) {
        const Vector2 shield = {65.0f + static_cast<float>(i) * 62.0f, 456.0f};
        const bool alive = i < survivalLives_;
        DrawCircleV(shield, 19.0f,
                    Fade(alive ? UiKit::coralColor() : COLOR_MUTED, 0.18f));
        DrawCircleLines(static_cast<int>(shield.x),
                        static_cast<int>(shield.y), 17.0f,
                        alive ? UiKit::coralColor() : COLOR_MUTED);
        font_.drawText(FR_DISPLAY, alive ? "1" : "0", shield.x - 4.0f,
            shield.y - 8.0f, TS_LABEL,
            alive ? Color{255, 171, 151, 255} : UiKit::mutedColor(), 0.0f);
    }
    font_.drawText(FR_UI, "VALID OPERATIONS: " +
        std::to_string(survivalOperations_), 42.0f, 497.0f, TS_TAG,
        UiKit::textColor());
    font_.drawText(FR_MONO, "SEED: #8F9A", 42.0f, 521.0f, TS_TAG,
                       UiKit::mutedColor(), 0.4f);
    drawWrapped(font_, survivalMessage_, 42.0f, 552.0f, 266.0f, TS_TAG, UiKit::tealColor(), 16.0f);

    font_.drawText(FR_DISPLAY, "BINARY SEARCH TREE", 380.0f, 133.0f, TS_BODY,
                          Color{192, 212, 205, 255}, 0.5f);
    font_.drawText(FR_MONO, "ROOT  //  COMPARE KEY, SELECT BRANCH, CONFIRM",
                       380.0f, 161.0f, TS_TAG, UiKit::mutedColor(), 0.3f);
    if (survivalRoot_ != NONE) {
        drawSurvivalTree(survivalRoot_, 805.0f, 236.0f, 190.0f);
    }

    DrawRectangleGradientV(0, 656, 1280, 144,
                           Color{18, 27, 30, 255}, Color{8, 13, 16, 255});
    DrawLineEx(Vector2{0.0f, 656.0f}, Vector2{1280.0f, 656.0f},
               2.0f, Color{93, 108, 104, 255});
    ui_.drawButton(SURVIVAL_LEFT_BUTTON, "SHIFT LEFT", survivalLives_ > 0,
        inside(mouse, SURVIVAL_LEFT_BUTTON), "LEFT", font_);
    ui_.drawButton(SURVIVAL_RIGHT_BUTTON, "SHIFT RIGHT", survivalLives_ > 0,
        inside(mouse, SURVIVAL_RIGHT_BUTTON), "RIGHT", font_);
    const std::string confirmLabel = survivalLives_ <= 0 ? "RESTART RUN" :
        survivalOperation_ == 0 ? "INSERT NODE  [ENTER]" :
                                  "DELETE TARGET  [ENTER]";
    ui_.drawButton(SURVIVAL_CONFIRM_BUTTON, confirmLabel, true,
        inside(mouse, SURVIVAL_CONFIRM_BUTTON), "", font_);
    if (survivalPaused_ || survivalLives_ <= 0) {
        DrawRectangle(0, 0, 1280, 800, Fade(BLACK, 0.58f));
        const Rectangle overlay = {380.0f, 292.0f, 520.0f, 190.0f};
        DrawRectangleRounded(overlay, 0.04f, 10, Color{10, 20, 23, 252});
        DrawRectangleRoundedLines(overlay, 0.04f, 10,
            survivalLives_ <= 0 ? UiKit::coralColor() : COLOR_GOLD);
        const std::string title = survivalLives_ <= 0
            ? "OPERATION FAILED" : "RUN PAUSED";
        const float width = font_.measureText(FR_DISPLAY, title, TS_H2, 0.6f);
        font_.drawText(FR_DISPLAY, title,
            (1280.0f - width) * 0.5f, 323.0f, TS_H2,
            survivalLives_ <= 0 ? UiKit::coralColor() : UiKit::goldColor(),
            0.6f);
        const std::string hint = survivalLives_ <= 0
            ? "Press Enter or click Restart Run to try again."
            : "Press P or click Resume to continue.";
        const float hintWidth = font_.measureText(FR_UI, hint, TS_TAG);
        font_.drawText(FR_UI, hint, (1280.0f - hintWidth) * 0.5f,
                       373.0f, TS_TAG, UiKit::textColor());
    }
}

void GameApp::drawAvlTreeNode(int index, float x, float y, float offset,
                              int pivot, int child) const {
    if (index == NONE) {
        return;
    }
    const AvlNode& current = avlTree_.node(index);
    const Vector2 center = {x, y};
    const float nextOffset = maxValue(30.0f, offset * 0.52f);
    if (current.left != NONE) {
        const Vector2 next = {x - offset, y + 78.0f};
        DrawLineEx(center, next, 3.0f, Fade(COLOR_CYAN, 0.44f));
        drawAvlTreeNode(current.left, next.x, next.y, nextOffset, pivot, child);
    }
    if (current.right != NONE) {
        const Vector2 next = {x + offset, y + 78.0f};
        DrawLineEx(center, next, 3.0f, Fade(COLOR_CYAN, 0.44f));
        drawAvlTreeNode(current.right, next.x, next.y, nextOffset, pivot, child);
    }

    const bool isPivot = index == pivot;
    const bool isChild = index == child;
    const Color accent = isPivot ? COLOR_GOLD :
                         isChild ? COLOR_CYAN : Color{130, 162, 158, 255};
    DrawCircleV(center, isPivot || isChild ? 29.0f : 24.0f,
                Fade(accent, isPivot || isChild ? 0.18f : 0.07f));
    DrawCircleV(center, 20.0f,
                isPivot ? Color{56, 45, 22, 255} : Color{13, 29, 34, 255});
    DrawCircleLines(static_cast<int>(x), static_cast<int>(y), 21.0f, accent);
    const std::string value = std::to_string(current.value);
    const float valueWidth = font_.measureText(FR_MONO, value, TS_TAG, 0.0f);
    font_.drawText(FR_MONO, value, x - valueWidth * 0.5f, y - 9.0f, TS_TAG,
        isPivot ? Color{255, 227, 164, 255} : UiKit::textColor(), 0.0f);
    const std::string balance = "BF " +
        std::to_string(avlTree_.balanceFactor(index));
    const float balanceWidth = font_.measureText(FR_MONO, balance, TS_TAG, 0.0f);
    font_.drawText(FR_MONO, balance, x - balanceWidth * 0.5f, y + 25.0f, TS_TAG, UiKit::mutedColor(), 0.0f);
}

void GameApp::drawAvlLab() {
    drawReferenceArtwork(1);
    DrawRectangleGradientV(0, 0, 1280, 94, Color{23, 31, 33, 255},
                           Color{10, 17, 20, 255});
    DrawLineEx(Vector2{0.0f, 94.0f}, Vector2{1280.0f, 94.0f},
               2.0f, Color{103, 116, 111, 255});
    Vector2 mouse = ui_.canvasMouse();
    ui_.drawButton(AVL_BACK_BUTTON, "MENU", true,
        inside(mouse, AVL_BACK_BUTTON), "ESC", font_);
    font_.drawText(FR_DISPLAY, "AVL ROTATION LAB", 294.0f, 15.0f, TS_H2,
                          UiKit::goldColor(), 0.6f);
    font_.drawText(FR_UI, "STEP THROUGH INSERTION AND SELF-BALANCING",
        296.0f, 52.0f, TS_TAG, UiKit::tealColor());
    font_.drawText(FR_DISPLAY, "OPERATIONS " +
        std::to_string(avlOperations_), 1012.0f, 27.0f, TS_TAG,
        Color{232, 198, 119, 255}, 0.3f);

    const Rectangle controls = {20.0f, 114.0f, 346.0f, 532.0f};
    const Rectangle treePanel = {386.0f, 114.0f, 872.0f, 532.0f};
    const auto drawFrame = [](Rectangle rect, Color accent) {
        DrawRectangleRounded(
            Rectangle{rect.x + 4.0f, rect.y + 6.0f, rect.width, rect.height},
            0.035f, 10, Fade(BLACK, 0.76f));
        DrawRectangleRounded(rect, 0.035f, 10, Color{8, 19, 23, 250});
        DrawRectangleRoundedLines(rect, 0.035f, 10,
                                  Color{93, 112, 109, 255});
        DrawRectangleRoundedLines(
            Rectangle{rect.x + 5.0f, rect.y + 5.0f,
                      rect.width - 10.0f, rect.height - 10.0f},
            0.035f, 10, Fade(accent, 0.34f));
    };
    drawFrame(controls, COLOR_CYAN);
    drawFrame(treePanel, COLOR_GOLD);
    font_.drawText(FR_DISPLAY, "ROTATION CONSOLE", 42.0f, 134.0f, TS_BODY,
                          Color{223, 229, 222, 255}, 0.4f);
    DrawLineEx(Vector2{42.0f, 165.0f}, Vector2{344.0f, 165.0f},
               1.0f, Fade(COLOR_CYAN, 0.32f));
    font_.drawText(FR_UI, "INSERTION SEQUENCE", 42.0f, 178.0f, TS_TAG,
                   UiKit::tealColor());
    DrawRectangleRounded(AVL_DATA_FIELD, 0.10f, 6, Color{10, 17, 20, 255});
    DrawRectangleRoundedLines(AVL_DATA_FIELD, 0.10f, 6,
        avlDataFocused_ ? COLOR_GOLD : UiKit::borderColor());
    font_.drawText(FR_MONO, ui_.fitText(avlDataInput_, 272.0f, TS_TAG, font_),
        AVL_DATA_FIELD.x + 12.0f, AVL_DATA_FIELD.y + 12.0f, TS_TAG, UiKit::textColor(), 0.1f);
    font_.drawText(FR_UI, "Unique keys, 0-999, up to 15 values.",
        42.0f, 261.0f, TS_TAG, UiKit::mutedColor());
    ui_.drawButton(AVL_LOAD_BUTTON, "LOAD SEQUENCE", true,
        inside(mouse, AVL_LOAD_BUTTON), "", font_);
    DrawLineEx(Vector2{42.0f, 340.0f}, Vector2{344.0f, 340.0f},
               1.0f, Fade(COLOR_CYAN, 0.28f));
    font_.drawText(FR_UI, "NEXT KEY", 42.0f, 360.0f, TS_TAG, UiKit::tealColor());
    const std::string nextKey = avlNextValue_ < avlSequence_.size()
        ? std::to_string(avlSequence_[avlNextValue_]) : "SEQUENCE COMPLETE";
    font_.drawText(FR_MONO, nextKey, 42.0f, 383.0f, TS_BODY,
                       UiKit::textColor(), 0.1f);
    font_.drawText(FR_UI, "ROTATION CASE", 42.0f, 425.0f, TS_TAG,
                   UiKit::tealColor());
    std::string rotationLabel = "READY";
    if (avlPendingRotation_ != AVL_ROTATION_NONE) {
        const char* name =
            avlPendingRotation_ == AVL_ROTATION_LL ? "LL" :
            avlPendingRotation_ == AVL_ROTATION_RR ? "RR" :
            avlPendingRotation_ == AVL_ROTATION_LR ? "LR" : "RL";
        rotationLabel = std::string(name) + " AT " +
            std::to_string(avlTree_.node(avlPendingPivot_).value);
    }
    font_.drawText(FR_MONO, ui_.fitText(rotationLabel, 280.0f, TS_SMALL, font_),
        42.0f, 449.0f, TS_SMALL,
        avlPendingRotation_ == AVL_ROTATION_NONE
            ? UiKit::mutedColor() : UiKit::goldColor(), 0.1f);
    font_.drawText(FR_UI, "TREE SIZE / HEIGHT", 42.0f, 491.0f, TS_TAG,
                   UiKit::tealColor());
    const int treeHeight = avlTree_.root() == NONE
        ? 0 : avlTree_.node(avlTree_.root()).height;
    font_.drawText(FR_MONO, std::to_string(avlTree_.size()) + " / " +
        std::to_string(treeHeight), 42.0f, 515.0f, TS_SMALL,
        UiKit::textColor(), 0.1f);
    font_.drawText(FR_UI, "BALANCE RULE", 42.0f, 551.0f, TS_TAG,
                   UiKit::tealColor());
    font_.drawText(FR_UI, "Every node must keep |BF| <= 1.",
        42.0f, 574.0f, TS_TAG, UiKit::textColor());
    font_.drawText(FR_UI, "Resolve rotations before the next key.",
        42.0f, 596.0f, TS_TAG, UiKit::mutedColor());

    font_.drawText(FR_DISPLAY, "LIVE AVL TREE", 418.0f, 134.0f, TS_BODY,
                          Color{231, 218, 180, 255}, 0.4f);
    font_.drawText(FR_UI, "Gold marks the first unbalanced ancestor; cyan marks its child.",
        418.0f, 162.0f, TS_TAG, UiKit::mutedColor());
    if (avlTree_.root() == NONE) {
        font_.drawText(FR_UI, "Load a sequence, then insert keys to build the tree.",
            638.0f, 350.0f, TS_LABEL, UiKit::mutedColor());
    } else {
        int child = NONE;
        if (avlPendingPivot_ != NONE) {
            const AvlNode& pivot = avlTree_.node(avlPendingPivot_);
            child = avlPendingRotation_ == AVL_ROTATION_LL ||
                    avlPendingRotation_ == AVL_ROTATION_LR
                ? pivot.left : pivot.right;
        }
        drawAvlTreeNode(avlTree_.root(), 822.0f, 231.0f, 260.0f,
                        avlPendingPivot_, child);
    }

    DrawRectangleGradientV(0, 656, 1280, 144,
                           Color{18, 27, 30, 255}, Color{8, 13, 16, 255});
    DrawLineEx(Vector2{0.0f, 656.0f}, Vector2{1280.0f, 656.0f},
               2.0f, Color{93, 108, 104, 255});
    const bool canAdvance = avlPendingRotation_ != AVL_ROTATION_NONE ||
                            avlNextValue_ < avlSequence_.size();
    std::string advanceLabel = "INSERT NEXT KEY";
    if (avlPendingRotation_ != AVL_ROTATION_NONE) {
        if (avlPendingRotation_ == AVL_ROTATION_LL) {
            advanceLabel = "ROTATE RIGHT AT PIVOT";
        } else if (avlPendingRotation_ == AVL_ROTATION_RR) {
            advanceLabel = "ROTATE LEFT AT PIVOT";
        } else if (avlPendingRotation_ == AVL_ROTATION_LR) {
            advanceLabel = avlRotationStage_ == 0
                ? "ROTATE LEFT CHILD" : "ROTATE RIGHT PIVOT";
        } else {
            advanceLabel = avlRotationStage_ == 0
                ? "ROTATE RIGHT CHILD" : "ROTATE LEFT PIVOT";
        }
    } else if (!canAdvance) {
        advanceLabel = "SEQUENCE COMPLETE";
    }
    ui_.drawButton(AVL_ADVANCE_BUTTON, advanceLabel, canAdvance,
        inside(mouse, AVL_ADVANCE_BUTTON), "ENTER", font_);
    ui_.drawButton(AVL_RESET_BUTTON, "RESET LAB", true,
        inside(mouse, AVL_RESET_BUTTON), "", font_);
    font_.drawText(FR_UI, ui_.fitText(avlMessage_, 548.0f, TS_TAG, font_),
        712.0f, 731.0f, TS_TAG, UiKit::tealColor());
}

void GameApp::drawSandboxTreeNode(int index, Rectangle panel) const {
    if (index < 0 || index >= static_cast<int>(sandboxHeap_.size())) {
        return;
    }
    const Vector2 center = heapNodeCenter(index, panel);
    for (int child : {index * 2 + 1, index * 2 + 2}) {
        if (child < static_cast<int>(sandboxHeap_.size())) {
            DrawLineEx(center, heapNodeCenter(child, panel), 3.0f,
                       Fade(COLOR_CYAN, 0.45f));
            drawSandboxTreeNode(child, panel);
        }
    }
    const bool root = index == 0;
    const bool selected = index == sandboxSelectedNode_;
    const Color accent = root ? COLOR_GOLD :
        selected ? COLOR_CYAN : Color{143, 166, 165, 255};
    DrawCircleV(center, selected ? 28.0f : 24.0f,
                Fade(accent, selected ? 0.14f : 0.07f));
    DrawCircleV(center, 20.0f,
                root ? Color{58, 46, 22, 255} : Color{16, 27, 31, 255});
    DrawCircleLines(static_cast<int>(center.x), static_cast<int>(center.y),
                    21.0f, accent);
    const std::string value = std::to_string(sandboxHeap_[index]);
    const float width = font_.measureText(FR_MONO, value, TS_LABEL, 0.0f);
    font_.drawText(FR_MONO, value, center.x - width * 0.5f,
                       center.y - 8.0f, TS_LABEL,
                       root ? Color{255, 224, 157, 255} : RAYWHITE, 0.0f);
}

void GameApp::drawSandbox() {
    drawReferenceArtwork(5);
    DrawRectangleGradientV(0, 0, 1280, 92, Color{23, 31, 33, 255},
                           Color{10, 17, 20, 255});
    DrawLineEx(Vector2{0.0f, 92.0f}, Vector2{1280.0f, 92.0f},
               2.0f, Color{103, 116, 111, 255});
    Vector2 mouse = ui_.canvasMouse();
    ui_.drawButton(SANDBOX_BACK_BUTTON, "MENU", true,
        inside(mouse, SANDBOX_BACK_BUTTON), "ESC", font_);
    font_.drawText(FR_DISPLAY, "SANDBOX LAB", 184.0f, 14.0f, TS_H2,
                          UiKit::goldColor(), 0.5f);
    font_.drawText(FR_UI, "LIVE MAX-HEAP SIMULATION", 186.0f, 50.0f, TS_TAG,
                   UiKit::tealColor());
    font_.drawText(FR_DISPLAY, "ALGO: MAX HEAP / HEAP SORT", 876.0f, 27.0f, TS_LABEL, Color{221, 199, 144, 255}, 0.3f);
    font_.drawText(FR_MONO, "OPERATIONS: " +
        std::to_string(sandboxOperations_), 1082.0f, 62.0f, TS_TAG,
        UiKit::tealColor(), 0.3f);

    const Rectangle controls = {20.0f, 112.0f, 360.0f, 550.0f};
    const Rectangle heapPanel = SANDBOX_HEAP_PANEL;
    const auto drawFrame = [](Rectangle rect, Color accent) {
        DrawRectangleRounded(
            Rectangle{rect.x + 4.0f, rect.y + 6.0f, rect.width, rect.height},
            0.035f, 10, Fade(BLACK, 0.76f));
        DrawRectangleRounded(rect, 0.035f, 10, Color{8, 19, 23, 250});
        DrawRectangleRoundedLines(rect, 0.035f, 10,
                                  Color{93, 112, 109, 255});
        DrawRectangleRoundedLines(
            Rectangle{rect.x + 5.0f, rect.y + 5.0f,
                      rect.width - 10.0f, rect.height - 10.0f},
            0.035f, 10, Fade(accent, 0.32f));
    };
    drawFrame(controls, COLOR_CYAN);
    drawFrame(heapPanel, COLOR_GOLD);
    font_.drawText(FR_DISPLAY, "SIMULATION CONTROLS", 48.0f, 131.0f, TS_BODY, Color{223, 229, 222, 255}, 0.4f);

    const Rectangle tabs[] = {
        {50.0f, 160.0f, 94.0f, 36.0f},
        {150.0f, 160.0f, 94.0f, 36.0f},
        {250.0f, 160.0f, 94.0f, 36.0f}
    };
    const char* tabNames[] = {"BUILD", "TRAVERSE", "REBUILD"};
    for (int i = 0; i < 3; ++i) {
        const bool selected = sandboxTab_ == i;
        DrawRectangleRounded(tabs[i], 0.12f, 6,
            selected ? Color{75, 58, 23, 255} : Color{23, 33, 35, 255});
        DrawRectangleRoundedLines(tabs[i], 0.12f, 6,
            Fade(selected ? COLOR_GOLD : COLOR_MUTED, 0.82f));
        const float width = font_.measureText(FR_DISPLAY, tabNames[i], TS_TAG, 0.0f);
        font_.drawText(FR_DISPLAY, tabNames[i],
            tabs[i].x + (tabs[i].width - width) * 0.5f,
            tabs[i].y + 11.0f, TS_TAG,
            selected ? Color{255, 225, 148, 255} : UiKit::mutedColor(), 0.0f);
    }
    font_.drawText(FR_UI, "DATA INPUT (COMMA-SEPARATED)", 62.0f, 206.0f, TS_TAG, UiKit::tealColor());
    DrawRectangleRounded(SANDBOX_DATA_FIELD, 0.10f, 6,
                         Color{10, 17, 20, 255});
    DrawRectangleRoundedLines(SANDBOX_DATA_FIELD, 0.10f, 6,
        sandboxDataFocused_ ? COLOR_GOLD : UiKit::borderColor());
    font_.drawText(FR_MONO, ui_.fitText(sandboxDataInput_, 250.0f, TS_TAG, font_),
        SANDBOX_DATA_FIELD.x + 9.0f, SANDBOX_DATA_FIELD.y + 10.0f, TS_TAG, UiKit::textColor(), 0.1f);
    font_.drawText(FR_UI, "INSERT / SELECT KEY (0-999)", 62.0f, 270.0f, TS_TAG, UiKit::tealColor());
    DrawRectangleRounded(SANDBOX_VALUE_FIELD, 0.10f, 6,
                         Color{10, 17, 20, 255});
    DrawRectangleRoundedLines(SANDBOX_VALUE_FIELD, 0.10f, 6,
        sandboxValueFocused_ ? COLOR_GOLD : UiKit::borderColor());
    font_.drawText(FR_MONO, sandboxValueInput_, SANDBOX_VALUE_FIELD.x + 9.0f,
        SANDBOX_VALUE_FIELD.y + 9.0f, TS_TAG, UiKit::textColor(), 0.1f);

    ui_.drawButton(SANDBOX_BUILD_BUTTON, "BUILD HEAP", true,
        inside(mouse, SANDBOX_BUILD_BUTTON), "", font_);
    ui_.drawButton(SANDBOX_INSERT_BUTTON, "INSERT KEY", true,
        inside(mouse, SANDBOX_INSERT_BUTTON), "", font_);
    ui_.drawButton(SANDBOX_EXTRACT_BUTTON, "EXTRACT MAX", true,
        inside(mouse, SANDBOX_EXTRACT_BUTTON), "", font_);
    ui_.drawButton(SANDBOX_HEAPIFY_BUTTON, "HEAPIFY / BALANCE", true,
        inside(mouse, SANDBOX_HEAPIFY_BUTTON), "", font_);
    ui_.drawButton(SANDBOX_UNDO_BUTTON, "UNDO",
        !sandboxUndo_.empty(), inside(mouse, SANDBOX_UNDO_BUTTON), "", font_);
    ui_.drawButton(SANDBOX_REDO_BUTTON, "REDO",
        !sandboxRedo_.empty(), inside(mouse, SANDBOX_REDO_BUTTON), "", font_);
    ui_.drawButton(SANDBOX_RESET_BUTTON, "RESET LAB", true,
        inside(mouse, SANDBOX_RESET_BUTTON), "", font_);

    font_.drawText(FR_DISPLAY, "MAX-HEAP STRUCTURE", 432.0f, 133.0f, TS_BODY, Color{231, 218, 180, 255}, 0.4f);
    font_.drawText(FR_MONO, "CLICK A NODE TO SELECT IT",
        432.0f, 161.0f, TS_TAG, UiKit::mutedColor(), 0.3f);
    if (sandboxHeap_.empty()) {
        font_.drawText(FR_UI, "No heap built. Enter data and choose Build Heap.",
            616.0f, 322.0f, TS_LABEL, UiKit::mutedColor());
    } else {
        drawSandboxTreeNode(0, heapPanel);
    }
    font_.drawText(FR_MONO, "ARRAY / LEVEL ORDER", 420.0f, 612.0f, TS_TAG, UiKit::mutedColor(), 0.2f);
    for (int i = 0; i < sandboxHeap_.size(); ++i) {
        const float chipX = 420.0f + static_cast<float>(i) * 54.0f;
        const Rectangle chip = {chipX, 630.0f, 49.0f, 26.0f};
        DrawRectangleRounded(chip, 0.18f, 6,
            i == 0 ? Color{72, 54, 22, 255} : Color{24, 34, 36, 255});
        DrawRectangleRoundedLines(chip, 0.18f, 6,
            Fade(i == 0 ? COLOR_GOLD : COLOR_CYAN, 0.65f));
        const std::string value = std::to_string(sandboxHeap_[i]);
        const float width = font_.measureText(FR_MONO, value, TS_TAG, 0.0f);
        font_.drawText(FR_MONO, value, chip.x + (chip.width - width) * 0.5f,
                           chip.y + 6.0f, TS_TAG, UiKit::textColor(), 0.0f);
    }

    DrawRectangleGradientV(0, 656, 1280, 144,
                           Color{18, 27, 30, 255}, Color{8, 13, 16, 255});
    DrawLineEx(Vector2{0.0f, 656.0f}, Vector2{1280.0f, 656.0f},
               2.0f, Color{93, 108, 104, 255});
    std::string sortedOutput = "SORTED OUTPUT:";
    if (sandboxSorted_.empty()) {
        sortedOutput += " -";
    } else {
        for (int i = 0; i < sandboxSorted_.size(); ++i) {
            sortedOutput += " " + std::to_string(sandboxSorted_[i]);
        }
    }
    font_.drawText(FR_MONO, ui_.fitText(sortedOutput, 820.0f, TS_TAG, font_),
        420.0f, 678.0f, TS_TAG, UiKit::tealColor(), 0.2f);
    ui_.drawButton(SANDBOX_SWAP_BUTTON, "SWAP SELECTED",
        sandboxHeap_.size() > 1, inside(mouse, SANDBOX_SWAP_BUTTON), "", font_);
    ui_.drawButton(SANDBOX_BALANCE_BUTTON, "FORCE BALANCE", true,
        inside(mouse, SANDBOX_BALANCE_BUTTON), "", font_);
    const char* executeLabel = sandboxTab_ == 1
        ? "TRAVERSE" : sandboxTab_ == 2 ? "RECONSTRUCT" : "EXECUTE STEP [ENTER]";
    ui_.drawButton(SANDBOX_STEP_BUTTON, executeLabel, true,
        inside(mouse, SANDBOX_STEP_BUTTON), "", font_);
    DrawRectangleRounded(Rectangle{24.0f, 770.0f, 1232.0f, 24.0f},
                         0.18f, 6, Color{9, 18, 20, 255});
    font_.drawText(FR_UI, ui_.fitText(sandboxMessage_, 1200.0f, TS_TAG, font_),
        36.0f, 775.0f, TS_TAG, UiKit::tealColor());
}

void GameApp::renderFrame() {
    BeginDrawing();
    ui_.beginCanvas();
    ui_.beginDebugFrame(debugUi_);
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
    } else if (screen_ == SURVIVAL) {
        drawSurvival();
    } else if (screen_ == AVL_LAB) {
        drawAvlLab();
    } else if (screen_ == SANDBOX) {
        drawSandbox();
    }
    ui_.drawDebugOverlay(font_);
    ui_.endCanvas();
    if (!windowScreenshotPath_.empty()) {
        const int screenshotWidth = windowScreenshotWidth_ > 0
            ? windowScreenshotWidth_ : GetScreenWidth();
        const int screenshotHeight = windowScreenshotHeight_ > 0
            ? windowScreenshotHeight_ : GetScreenHeight();
        if (!ui_.saveCanvasScaled(windowScreenshotPath_.c_str(),
                                  screenshotWidth, screenshotHeight)) {
            std::fprintf(stderr, "Unable to save window screenshot: %s\n",
                         windowScreenshotPath_.c_str());
            screenshotFailed_ = true;
        }
        windowScreenshotPath_.clear();
        windowScreenshotWidth_ = 0;
        windowScreenshotHeight_ = 0;
    }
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
