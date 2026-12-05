#include "testkit.h"

#include "../src/core/animation.h"
#include "../src/core/progress.h"
#include "../src/core/scoremanager.h"

#include <cstdio>

static void testHeatAndStars(TestKit& tests) {
    tests.checkEqInt("Route heat capacity for cost 15", 25,
                     ScoreManager::routeHeatCapacity(15));
    tests.checkEqInt("Route heat capacity for cost 1", 4,
                     ScoreManager::routeHeatCapacity(1));
    tests.checkEqInt("Route heat capacity for cost 10", 17,
                     ScoreManager::routeHeatCapacity(10));

    ScoreManager score;
    tests.checkEqInt("Default heat capacity", 100, score.heatCapacity());
    tests.checkEqInt("Default mistake penalty", 20, score.mistakePenalty());
    tests.checkEqInt("No events earns three non-route stars", 3,
                     score.computeStars(true, false));
    score.addAssist();
    tests.checkEqInt("One event earns two non-route stars", 2,
                     score.computeStars(true, false));
    score.addMistake();
    tests.checkEqInt("Two events earn two non-route stars", 2,
                     score.computeStars(true, false));
    score.addAssist();
    tests.checkEqInt("Three events earn one non-route star", 1,
                     score.computeStars(true, false));
    tests.checkEqInt("Invalid result earns zero stars", 0,
                     score.computeStars(false, true));

    ScoreManager route;
    route.configure(100, 2, true, 20);
    route.setRouteCost(20);
    tests.checkEqInt("Optimal event-free route earns three stars", 3,
                     route.computeStars(true, true));
    route.addAssist();
    route.setRouteCost(25);
    tests.checkEqInt("Route threshold boundary earns two stars", 2,
                     route.computeStars(true, false));
    route.addMistake();
    route.setRouteCost(20);
    tests.checkEqInt("Two route events earn one star", 1,
                     route.computeStars(true, true));
    route.reset();
    route.setRouteCost(26);
    tests.checkEqInt("Route above threshold earns one star", 1,
                     route.computeStars(true, false));
    route.markAutoRun();
    tests.checkEqInt("Auto-run caps route stars at one", 1,
                     route.computeStars(true, true));
    tests.check("Route flag remains configured after reset", route.isRoute());
    tests.checkEqInt("Route reference cost remains configured after reset", 20,
                     route.referenceCost());
    ScoreManager autoRun;
    autoRun.markAutoRun();
    tests.checkEqInt("Auto-run caps a perfect non-route result at one star", 1,
                     autoRun.computeStars(true, true));

    ScoreManager exhausted;
    for (int i = 0; i < 4; ++i) {
        exhausted.addMistake();
    }
    tests.check("Heat is not exhausted after four default mistakes",
                !exhausted.exhausted());
    exhausted.addMistake();
    tests.check("Heat is exhausted on the fifth default mistake",
                exhausted.exhausted());
    tests.checkEqInt("Exhausted score earns zero stars", 0,
                     exhausted.computeStars(true, true));

    ScoreManager reset;
    reset.configure(25, 2, true, 15);
    reset.addMistake();
    reset.addAssist();
    reset.addHeat(7);
    reset.setRouteCost(18);
    reset.markAutoRun();
    reset.reset();
    tests.checkEqInt("Reset clears heat", 0, reset.heat());
    tests.checkEqInt("Reset clears mistakes", 0, reset.mistakes());
    tests.checkEqInt("Reset clears assists", 0, reset.assists());
    tests.checkEqInt("Reset clears route cost", 0, reset.routeCost());
    tests.check("Reset clears auto-run flag", !reset.autoRunUsed());
    tests.checkEqInt("Reset retains heat capacity", 25, reset.heatCapacity());
    tests.checkEqInt("Reset retains mistake penalty", 2, reset.mistakePenalty());
    tests.check("Reset retains route mode", reset.isRoute());
    tests.checkEqInt("Reset retains reference cost", 15, reset.referenceCost());
}

static void testAnimation(TestKit& tests) {
    AnimationController animation;
    tests.checkEqInt("Animation starts stopped", 0, animation.running() ? 1 : 0);
    tests.checkEqInt("Animation default interval in milliseconds", 450,
                     static_cast<int>(animation.interval() * 1000.0f + 0.5f));
    tests.checkEqInt("Stopped animation produces no ticks", 0,
                     animation.update(1.0f));
    animation.start();
    tests.check("Animation starts", animation.running());
    tests.checkEqInt("Animation waits for the interval", 0,
                     animation.update(0.44f));
    tests.checkEqInt("Animation emits one due tick", 1,
                     animation.update(0.02f));
    animation.setInterval(0.2f);
    tests.checkEqInt("Animation uses configured interval", 1,
                     animation.update(0.2f));
    animation.stop();
    tests.check("Animation stops", !animation.running());
    tests.checkEqInt("Stopped animation ignores elapsed time", 0,
                     animation.update(0.5f));
}

static void testProgress(TestKit& tests) {
    const char* path = "build/test_progress.tmp";
    std::remove(path);
    CampaignProgress progress;
    progress.load(path);
    tests.checkEqInt("Missing progress file starts at level zero", 0,
                     progress.nextLevel());
    progress.record(0, 2);
    progress.record(0, 1);
    progress.record(1, 3);
    progress.record(3, 1);
    tests.checkEqInt("Progress retains the maximum star count", 2,
                     progress.bestStars(0));
    tests.check("Recorded level is complete", progress.completed(1));
    tests.check("Unrecorded level is incomplete", !progress.completed(2));
    tests.checkEqInt("Total stars are summed", 6, progress.totalStars());
    tests.checkEqInt("Next level is first incomplete index", 2,
                     progress.nextLevel());
    progress.save(path);

    CampaignProgress loaded;
    loaded.load(path);
    tests.checkEqInt("Saved progress reloads level zero", 2,
                     loaded.bestStars(0));
    tests.checkEqInt("Saved progress reloads level one", 3,
                     loaded.bestStars(1));
    tests.checkEqInt("Saved progress reloads total", 6, loaded.totalStars());
    for (int level = 0; level < 10; ++level) {
        loaded.record(level, 3);
    }
    tests.checkEqInt("Campaign next level stays at final index when complete", 9,
                     loaded.nextLevel());
    std::remove(path);
}

int main(int argc, char** argv) {
    TestKit tests("score", argc, argv);
    testHeatAndStars(tests);
    testAnimation(tests);
    testProgress(tests);
    return tests.finish();
}
