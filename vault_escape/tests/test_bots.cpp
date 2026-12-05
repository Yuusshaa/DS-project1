#include "testkit.h"

#include "../src/core/levelmanager.h"

static bool sceneMatchesGraph(const LevelController& controller) {
    Scene scene;
    controller.buildScene(scene);
    return scene.vertices.size() == controller.graph().vertexCount() &&
           scene.edges.size() == controller.graph().edgeCount();
}

static bool runPerfectBot(LevelController& controller) {
    int actions = 0;
    bool sceneValid = sceneMatchesGraph(controller);
    while (controller.isPlaying() && actions < 10000) {
        if (!controller.autoStep(false)) {
            break;
        }
        ++actions;
        sceneValid = sceneValid && sceneMatchesGraph(controller);
    }
    return sceneValid;
}

static unsigned int nextRandom(unsigned int& state) {
    state = state * 1664525u + 1013904223u;
    return state;
}

static void testPerfectBots(TestKit& tests) {
    for (int level = 0; level < LEVEL_COUNT; ++level) {
        LevelController* controller = LevelManager::create(level);
        bool sceneValid = runPerfectBot(*controller);
        tests.check(fmt("Level %d perfect bot clears", level).c_str(),
                    controller->isCleared());
        tests.checkEqInt(fmt("Level %d perfect bot earns three stars", level).c_str(),
                         3, controller->stars());
        tests.checkEqInt(fmt("Level %d perfect bot has no mistakes", level).c_str(),
                         0, controller->score().mistakes());
        tests.checkEqInt(fmt("Level %d perfect bot has no assists", level).c_str(),
                         0, controller->score().assists());
        tests.check(fmt("Level %d perfect bot validates", level).c_str(),
                    controller->finalValidation().allPassed());
        tests.check(fmt("Level %d scene sizes stay synchronized", level).c_str(),
                    sceneValid && sceneMatchesGraph(*controller));
        delete controller;
    }
}

static void testStepAndRunBots(TestKit& tests) {
    for (int level = 0; level < LEVEL_COUNT; ++level) {
        LevelController* stepBot = LevelManager::create(level);
        int actions = 0;
        bool sceneValid = sceneMatchesGraph(*stepBot);
        while (stepBot->isPlaying() && actions < 10000) {
            stepBot->step();
            ++actions;
            sceneValid = sceneValid && sceneMatchesGraph(*stepBot);
        }
        tests.check(fmt("Level %d step bot clears", level).c_str(),
                    stepBot->isCleared());
        tests.check(fmt("Level %d step bot records assists", level).c_str(),
                    stepBot->score().assists() > 0);
        tests.check(fmt("Level %d step bot earns at most two stars", level).c_str(),
                    stepBot->stars() <= 2);
        tests.check(fmt("Level %d step bot scene sizes stay synchronized", level).c_str(),
                    sceneValid);
        delete stepBot;

        LevelController* runBot = LevelManager::create(level);
        runBot->run();
        tests.check(fmt("Level %d run bot clears", level).c_str(),
                    runBot->isCleared());
        tests.check(fmt("Level %d run bot records auto-run", level).c_str(),
                    runBot->score().autoRunUsed());
        tests.check(fmt("Level %d run bot earns at most one star", level).c_str(),
                    runBot->stars() <= 1);
        tests.check(fmt("Level %d run bot scene sizes stay synchronized", level).c_str(),
                    sceneMatchesGraph(*runBot));
        delete runBot;
    }
}

static void testFailureAndRestart(TestKit& tests) {
    for (int level = 0; level < LEVEL_COUNT; ++level) {
        LevelController* controller = LevelManager::create(level);
        int attempts = 0;
        bool sceneValid = true;
        while (controller->isPlaying() && attempts < 100) {
            controller->clickVertex(-1);
            ++attempts;
            sceneValid = sceneValid && sceneMatchesGraph(*controller);
        }
        tests.check(fmt("Level %d wrong input reaches failure", level).c_str(),
                    controller->isFailed());
        tests.checkEqInt(fmt("Level %d failed run has zero stars", level).c_str(),
                         0, controller->stars());
        tests.check(fmt("Level %d wrong-input scene sizes stay synchronized", level).c_str(),
                    sceneValid);
        controller->restart();
        tests.check(fmt("Level %d restart returns to playing", level).c_str(),
                    controller->isPlaying());
        tests.checkEqInt(fmt("Level %d restart clears mistakes", level).c_str(),
                         0, controller->score().mistakes());
        tests.checkEqInt(fmt("Level %d restart clears heat", level).c_str(),
                         0, controller->score().heat());
        tests.check(fmt("Level %d restart restores scene sizes", level).c_str(),
                    sceneMatchesGraph(*controller));
        delete controller;

        controller = LevelManager::create(level);
        controller->clickVertex(-1);
        bool completed = runPerfectBot(*controller);
        tests.checkEqInt(fmt("Level %d single mistake is retained", level).c_str(),
                         1, controller->score().mistakes());
        tests.checkEqInt(fmt("Level %d one-mistake bot earns two stars", level).c_str(),
                         2, controller->stars());
        tests.check(fmt("Level %d one-mistake bot clears and validates", level).c_str(),
                    controller->isCleared() &&
                    controller->finalValidation().allPassed() && completed);
        delete controller;
    }
}

static void testRandomCalls(TestKit& tests) {
    unsigned int randomState = 0x5641554Cu;
    for (int level = 0; level < LEVEL_COUNT; ++level) {
        LevelController* controller = LevelManager::create(level);
        bool sceneValid = true;
        for (int i = 0; i < 2000; ++i) {
            unsigned int choice = nextRandom(randomState);
            int kind = static_cast<int>(choice % 3u);
            if (kind == 0) {
                int vertex = static_cast<int>(nextRandom(randomState) %
                    static_cast<unsigned int>(controller->graph().vertexCount() + 4)) - 2;
                controller->clickVertex(vertex);
            } else if (kind == 1) {
                int edge = static_cast<int>(nextRandom(randomState) %
                    static_cast<unsigned int>(controller->graph().edgeCount() + 4)) - 2;
                controller->clickEdge(edge);
            } else {
                int action = static_cast<int>(nextRandom(randomState) % 52u) - 2;
                controller->pressAction(action);
            }
            sceneValid = sceneValid && sceneMatchesGraph(*controller);
        }
        tests.check(fmt("Level %d survives 2000 random input calls", level).c_str(),
                    sceneValid);
        delete controller;
    }
}

int main(int argc, char** argv) {
    TestKit tests("bots", argc, argv);
    testPerfectBots(tests);
    testStepAndRunBots(tests);
    testFailureAndRestart(tests);
    testRandomCalls(tests);
    return tests.finish();
}
