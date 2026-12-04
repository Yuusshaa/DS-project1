#include "testkit.h"

#include "../src/core/expected.h"
#include "../src/core/levels/campaign_graphs.h"
#include "../src/core/levels/level21controller.h"
#include "../src/core/levels/level22controller.h"
#include "../src/core/levels/level31controller.h"
#include "../src/core/levels/level32controller.h"

static bool sameList(const IntList& left, const IntList& right) {
    if (left.size() != right.size()) {
        return false;
    }
    for (int i = 0; i < left.size(); ++i) {
        if (left[i] != right[i]) {
            return false;
        }
    }
    return true;
}

static void runBot(LevelController& controller) {
    int steps = 0;
    while (controller.isPlaying() && steps < 10000 &&
           controller.autoStep(false)) {
        ++steps;
    }
}

static void testExpectedOutputs(TestKit& tests) {
    Graph fastest = buildGraph21();
    int expectedCost = NONE;
    IntList expectedPath;
    tests.check("Expected lookup contains level 2.1 cost",
                expectedInt("2.1.cost", expectedCost));
    tests.checkEqInt("Level 2.1 shortest route cost", expectedCost,
                     runDijkstra(fastest, 0).dist[4]);
    tests.check("Expected lookup contains level 2.1 path",
                expectedList("2.1.path", expectedPath));
    DijkstraResult shortest = runDijkstra(fastest, 0);
    IntList actualPath;
    int vertex = 4;
    while (vertex != NONE) {
        actualPath.push(vertex);
        if (vertex == 0) {
            break;
        }
        vertex = shortest.parent[vertex];
    }
    for (int left = 0, right = actualPath.size() - 1; left < right;
         ++left, --right) {
        int temp = actualPath[left];
        actualPath[left] = actualPath[right];
        actualPath[right] = temp;
    }
    tests.check("Level 2.1 route matches expected path",
                sameList(expectedPath, actualPath));

    Graph bellmanGraph = buildGraph22(1);
    BellmanFordResult bellman = runBellmanFord(bellmanGraph, 0);
    IntList expectedDistances;
    tests.check("Expected lookup contains level 2.2 round 1 distances",
                expectedList("2.2.round1.dist", expectedDistances));
    tests.check("Level 2.2 distances match expected outputs",
                sameList(expectedDistances, bellman.dist));
    BellmanFordResult cycle = runBellmanFord(buildGraph22(2), 0);
    int expectedCycle = 0;
    tests.check("Expected lookup contains level 2.2 cycle flag",
                expectedInt("2.2.round2.negcycle", expectedCycle));
    tests.checkEqInt("Level 2.2 reachable negative cycle",
                     expectedCycle, cycle.negativeCycle ? 1 : 0);

    int mstWeight = NONE;
    tests.check("Expected lookup contains level 3.1 MST weight",
                expectedInt("3.1.mst", mstWeight));
    MstResult kruskal = runKruskal(buildGraph31());
    tests.checkEqInt("Level 3.1 Kruskal weight", mstWeight, kruskal.totalWeight);
    IntList expectedEdges;
    tests.check("Expected lookup contains level 3.1 MST edges",
                expectedList("3.1.edges", expectedEdges));
    bool kruskalEdgesMatch = expectedEdges.size() == kruskal.edges.size();
    for (int i = 0; i < expectedEdges.size(); ++i) {
        kruskalEdgesMatch = kruskalEdgesMatch &&
                            kruskal.edges.contains(expectedEdges[i]);
    }
    tests.check("Level 3.1 MST edge set matches expected output",
                kruskalEdgesMatch);
    tests.check("Expected lookup contains level 3.2 MST weight",
                expectedInt("3.2.mst", mstWeight));
    MstResult prim = runPrim(buildGraph32(), 0);
    tests.checkEqInt("Level 3.2 Prim weight", mstWeight, prim.totalWeight);
    tests.check("Expected lookup contains level 3.2 MST edges",
                expectedList("3.2.edges", expectedEdges));
    bool primEdgesMatch = expectedEdges.size() == prim.edges.size();
    for (int i = 0; i < expectedEdges.size(); ++i) {
        primEdgesMatch = primEdgesMatch && prim.edges.contains(expectedEdges[i]);
    }
    tests.check("Level 3.2 MST edge set matches expected output", primEdgesMatch);

    int expectedValue = NONE;
    tests.check("Expected lookup contains level 4.1 stuck count",
                expectedInt("4.1.round2.stuck", expectedValue));
    tests.checkEqInt("Level 4.1 round 2 remaining count", 5, expectedValue);
    tests.check("Expected lookup contains level 4.2 round 1 status",
                expectedInt("4.2.round1.bipartite", expectedValue));
    tests.checkEqInt("Level 4.2 round 1 is bipartite", 1, expectedValue);
    tests.check("Expected lookup contains level 4.2 round 2 status",
                expectedInt("4.2.round2.bipartite", expectedValue));
    tests.checkEqInt("Level 4.2 round 2 is not bipartite", 0, expectedValue);
}

static void testDijkstraController(TestKit& tests) {
    Level21Controller controller;
    controller.clickVertex(1);
    tests.checkEqInt("Level 2.1 wrong settlement counts as mistake",
                     1, controller.score().mistakes());
    runBot(controller);
    tests.check("Level 2.1 bot completes optimal route", controller.isCleared());
    tests.checkEqInt("Level 2.1 heat includes the mistake penalty",
                     17, controller.score().heat());
    tests.checkEqInt("Level 2.1 route cost equals reference",
                     15, controller.score().routeCost());
    tests.check("Level 2.1 final validation passes",
                controller.finalValidation().allPassed());
    Scene scene;
    controller.buildScene(scene);
    tests.checkEqInt("Level 2.1 scene includes every graph vertex",
                     controller.graph().vertexCount(), scene.vertices.size());
    tests.check("Level 2.1 scene includes state panels", !scene.blocks.empty());
}

static void testBellmanFordController(TestKit& tests) {
    Level22Controller controller;
    controller.pressAction(ACT_NO_CHANGE);
    tests.checkEqInt("Level 2.2 wrong relaxation decision counts as mistake",
                     1, controller.score().mistakes());
    int steps = 0;
    while (controller.isPlaying() && steps < 10000 &&
           controller.autoStep(false)) {
        ++steps;
    }
    tests.check("Level 2.2 bot detects reachable negative cycle",
                controller.isCleared());
    tests.check("Level 2.2 final validation passes",
                controller.finalValidation().allPassed());
    Scene scene;
    controller.buildScene(scene);
    tests.checkEqInt("Level 2.2 scene matches current graph",
                     controller.graph().edgeCount(), scene.edges.size());

    Level22Controller manual;
    Graph firstRound = buildGraph22(1);
    BellmanFordMachine oracle;
    oracle.init(firstRound, 0);
    while (!oracle.finished()) {
        if (!oracle.nextArcSourceReachable()) {
            oracle.skipUnreachable();
            continue;
        }
        bool relax = oracle.nextArcWouldRelax();
        manual.pressAction(relax ? ACT_RELAX : ACT_NO_CHANGE);
        oracle.decide(relax);
        while (!oracle.finished() && !oracle.nextArcSourceReachable()) {
            oracle.skipUnreachable();
        }
    }
    tests.check("Level 2.2 exposes explicit round transition",
                manual.isPlaying());
    manual.pressAction(ACT_NEXT_ROUND);
    while (manual.isPlaying() && manual.autoStep(false)) {
    }
    tests.check("Level 2.2 explicit transition reaches result",
                manual.isCleared());
}

static void testMstControllers(TestKit& tests) {
    Level31Controller kruskal;
    kruskal.clickEdge(0);
    tests.checkEqInt("Level 3.1 invalid edge pick counts as mistake",
                     1, kruskal.score().mistakes());
    runBot(kruskal);
    tests.check("Level 3.1 Kruskal controller clears", kruskal.isCleared());
    tests.check("Level 3.1 final validation passes",
                kruskal.finalValidation().allPassed());
    Scene kruskalScene;
    kruskal.buildScene(kruskalScene);
    tests.checkEqInt("Level 3.1 scene includes all streets",
                     kruskal.graph().edgeCount(), kruskalScene.edges.size());

    Level32Controller prim;
    runBot(prim);
    tests.check("Level 3.2 Prim controller clears", prim.isCleared());
    tests.check("Level 3.2 final validation passes",
                prim.finalValidation().allPassed());
    Scene primScene;
    prim.buildScene(primScene);
    tests.check("Level 3.2 crossing-edge panel exists",
                !primScene.blocks.empty());
}

int main(int argc, char** argv) {
    TestKit tests("campaign-a", argc, argv);
    testExpectedOutputs(tests);
    testDijkstraController(tests);
    testBellmanFordController(tests);
    testMstControllers(tests);
    return tests.finish();
}
