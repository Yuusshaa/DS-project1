#include "testkit.h"

#include "../src/core/algorithms.h"
#include "../src/core/expected.h"
#include "../src/core/levelmanager.h"
#include "../src/core/levels/campaign_graphs.h"

#include <cmath>
#include <string>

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

static bool sameSet(const IntList& left, const IntList& right) {
    if (left.size() != right.size()) {
        return false;
    }
    for (int i = 0; i < left.size(); ++i) {
        if (!right.contains(left[i])) {
            return false;
        }
    }
    return true;
}

static IntList pathFromParents(const IntList& parent, int source, int target) {
    IntList path;
    int current = target;
    while (current != NONE) {
        path.push(current);
        if (current == source) {
            break;
        }
        current = parent[current];
    }
    if (path.empty() || path.back() != source) {
        path.clear();
        return path;
    }
    for (int left = 0, right = path.size() - 1; left < right;
         ++left, --right) {
        int temp = path[left];
        path[left] = path[right];
        path[right] = temp;
    }
    return path;
}

static float orientation(const Vertex& a, const Vertex& b, const Vertex& c) {
    return (b.x - a.x) * (c.y - a.y) -
           (b.y - a.y) * (c.x - a.x);
}

static bool segmentsCross(const Vertex& a, const Vertex& b,
                          const Vertex& c, const Vertex& d) {
    const float epsilon = 0.001f;
    float abC = orientation(a, b, c);
    float abD = orientation(a, b, d);
    float cdA = orientation(c, d, a);
    float cdB = orientation(c, d, b);
    return ((abC > epsilon && abD < -epsilon) ||
            (abC < -epsilon && abD > epsilon)) &&
           ((cdA > epsilon && cdB < -epsilon) ||
            (cdA < -epsilon && cdB > epsilon));
}

static float pointSegmentDistance(const Vertex& point,
                                  const Vertex& start,
                                  const Vertex& end) {
    float dx = end.x - start.x;
    float dy = end.y - start.y;
    float lengthSquared = dx * dx + dy * dy;
    float t = ((point.x - start.x) * dx + (point.y - start.y) * dy) /
              lengthSquared;
    if (t < 0.0f) {
        t = 0.0f;
    } else if (t > 1.0f) {
        t = 1.0f;
    }
    float nearestX = start.x + t * dx;
    float nearestY = start.y + t * dy;
    float xDistance = point.x - nearestX;
    float yDistance = point.y - nearestY;
    return std::sqrt(xDistance * xDistance + yDistance * yDistance);
}

static bool validGeometry(const Graph& graph) {
    for (int v = 0; v < graph.vertexCount(); ++v) {
        const Vertex& vertex = graph.vertex(v);
        if (vertex.x < 40.0f || vertex.x > 630.0f ||
            vertex.y < 40.0f || vertex.y > 550.0f) {
            return false;
        }
        const Vec<AdjEntry>& entries = graph.adj(v);
        for (int i = 1; i < entries.size(); ++i) {
            if (entries[i - 1].to > entries[i].to ||
                (entries[i - 1].to == entries[i].to &&
                 entries[i - 1].edgeId > entries[i].edgeId)) {
                return false;
            }
        }
    }

    for (int first = 0; first < graph.edgeCount(); ++first) {
        const Edge& edgeA = graph.edge(first);
        const Vertex& a = graph.vertex(edgeA.from);
        const Vertex& b = graph.vertex(edgeA.to);
        for (int v = 0; v < graph.vertexCount(); ++v) {
            if (v == edgeA.from || v == edgeA.to) {
                continue;
            }
            if (pointSegmentDistance(graph.vertex(v), a, b) < 36.0f) {
                return false;
            }
        }
        for (int second = first + 1; second < graph.edgeCount(); ++second) {
            const Edge& edgeB = graph.edge(second);
            if (edgeA.from == edgeB.from || edgeA.from == edgeB.to ||
                edgeA.to == edgeB.from || edgeA.to == edgeB.to) {
                continue;
            }
            if (segmentsCross(a, b, graph.vertex(edgeB.from),
                              graph.vertex(edgeB.to))) {
                return false;
            }
        }
    }
    return true;
}

static void testCampaignGraphs(TestKit& tests) {
    const int vertexCounts[] = {6, 10, 7, 8, 7, 7, 7, 8, 8, 6};
    const int edgeCounts[][2] = {
        {8, 8}, {8, 8}, {10, 10}, {9, 10}, {12, 12},
        {10, 10}, {8, 9}, {8, 9}, {9, 9}, {8, 8}
    };
    const int roundCounts[] = {1, 1, 1, 2, 1, 1, 2, 2, 1, 1};
    for (int level = 0; level < LEVEL_COUNT; ++level) {
        const LevelInfo& info = LevelManager::info(level);
        tests.check(fmt("Level %d has non-empty info", level).c_str(),
                    !info.id.empty() && !info.title.empty() &&
                    !info.actTitle.empty() && !info.algorithm.empty() &&
                    !info.concepts.empty() && !info.mission.empty() &&
                    !info.objective.empty() && !info.complexity.empty() &&
                    !info.explanation.empty());
        tests.checkEqInt(fmt("Level %d round count", level).c_str(),
                         roundCounts[level], LevelManager::roundCount(level));
        tests.check(fmt("Level %d route flag", level).c_str(),
                    info.isRoute == (level == 2));
        for (int round = 1; round <= roundCounts[level]; ++round) {
            Graph graph = LevelManager::buildGraph(level, round);
            tests.checkEqInt(fmt("Level %d round %d vertex count", level, round).c_str(),
                             vertexCounts[level], graph.vertexCount());
            tests.checkEqInt(fmt("Level %d round %d edge count", level, round).c_str(),
                             edgeCounts[level][round - 1], graph.edgeCount());
            tests.check(fmt("Level %d round %d geometry and adjacency", level, round).c_str(),
                        validGeometry(graph));
        }
    }
}

static void testControllerRegistration(TestKit& tests) {
    for (int level = 0; level < LEVEL_COUNT; ++level) {
        LevelController* controller = LevelManager::create(level);
        tests.check(fmt("Level %d controller is registered", level).c_str(),
                    controller != 0);
        if (controller != 0) {
            Scene scene;
            controller->buildScene(scene);
            tests.check(fmt("Level %d initial scene matches graph", level).c_str(),
                        scene.vertices.size() == controller->graph().vertexCount() &&
                        scene.edges.size() == controller->graph().edgeCount());
            delete controller;
        }
    }
}

static void testCampaignAnswers(TestKit& tests) {
    Graph graph11 = buildGraph11();
    tests.checkEqInt("Level 1.1 degree of Bank", 3, graph11.degree(1));
    tests.checkEqInt("Level 1.1 degree of Mall", 3, graph11.degree(4));
    tests.checkEqInt("Level 1.1 directed Mall-Docks matrix", 1,
                     graph11.matrixEntry(4, 5));
    tests.checkEqInt("Level 1.1 reverse Docks-Mall matrix", 0,
                     graph11.matrixEntry(5, 4));

    Graph graph12 = buildGraph12();
    ComponentsResult components = connectedComponents(graph12);
    tests.checkEqInt("Level 1.2 connected components", 3, components.count);
    tests.check("Level 1.2 cycle exists", findCycleUndirected(graph12).found);

    int expected = NONE;
    IntList expectedListValues;
    Graph graph21 = buildGraph21();
    DijkstraResult dijkstra = runDijkstra(graph21, 0);
    tests.check("Expected route cost exists", expectedInt("2.1.cost", expected));
    tests.checkEqInt("Level 2.1 optimal route cost", expected, dijkstra.dist[6]);
    tests.check("Expected route list exists", expectedList("2.1.path", expectedListValues));
    tests.check("Level 2.1 expected path matches machine path",
                sameList(expectedListValues,
                         pathFromParents(dijkstra.parent, 0, 6)));

    BellmanFordResult bellman = runBellmanFord(buildGraph22(1), 0);
    tests.check("Expected Bellman-Ford distances exist",
                expectedList("2.2.round1.dist", expectedListValues));
    tests.check("Level 2.2 distances match expected", sameList(expectedListValues,
                                                               bellman.dist));
    tests.check("Round one ignores unreachable negative cycle", !bellman.negativeCycle);
    bellman = runBellmanFord(buildGraph22(2), 0);
    tests.check("Expected cycle flag exists",
                expectedInt("2.2.round2.negcycle", expected));
    tests.checkEqInt("Level 2.2 detects reachable cycle", expected,
                     bellman.negativeCycle ? 1 : 0);

    MstResult mst = runKruskal(buildGraph31());
    tests.check("Expected level 3.1 weight exists", expectedInt("3.1.mst", expected));
    tests.checkEqInt("Level 3.1 MST weight", expected, mst.totalWeight);
    tests.check("Expected level 3.1 edge set exists",
                expectedList("3.1.edges", expectedListValues));
    tests.check("Level 3.1 MST edge set matches",
                sameSet(expectedListValues, mst.edges));
    mst = runPrim(buildGraph32(), 0);
    tests.check("Expected level 3.2 weight exists", expectedInt("3.2.mst", expected));
    tests.checkEqInt("Level 3.2 MST weight", expected, mst.totalWeight);
    tests.check("Expected level 3.2 edge set exists",
                expectedList("3.2.edges", expectedListValues));
    tests.check("Level 3.2 MST edge set matches",
                sameSet(expectedListValues, mst.edges));

    TopoResult topo = runKahn(buildGraph41(1));
    tests.check("Level 4.1 round one is a DAG", topo.ok);
    topo = runKahn(buildGraph41(2));
    tests.checkEqInt("Expected level 4.1 stuck count exists", 5,
                     expectedInt("4.1.round2.stuck", expected) ? expected : NONE);
    tests.checkEqInt("Level 4.1 round two blocked vertices", expected,
                     topo.remaining.size());
    tests.check("Level 4.1 round two cycle is valid",
                validateTopoImpossible(buildGraph41(2), topo.cycle).allPassed());

    BipartiteResult bipartite = checkBipartite(buildGraph42(1));
    tests.check("Expected level 4.2 first status exists",
                expectedInt("4.2.round1.bipartite", expected));
    tests.checkEqInt("Level 4.2 round one is bipartite", expected,
                     bipartite.bipartite ? 1 : 0);
    bipartite = checkBipartite(buildGraph42(2));
    tests.check("Expected level 4.2 second status exists",
                expectedInt("4.2.round2.bipartite", expected));
    tests.checkEqInt("Level 4.2 round two is not bipartite", expected,
                     bipartite.bipartite ? 1 : 0);
    tests.check("Level 4.2 odd-cycle certificate is valid",
                validateOddCycle(buildGraph42(2), bipartite.oddCycle).allPassed());

    CutResult cuts = findBridgesAndArticulation(buildGraph51());
    tests.check("Expected bridge ids exist", expectedList("5.1.bridges", expectedListValues));
    tests.check("Level 5.1 bridges match expected",
                sameSet(expectedListValues, cuts.bridges));
    tests.check("Expected articulation ids exist",
                expectedList("5.1.articulation", expectedListValues));
    tests.check("Level 5.1 articulation points match expected",
                sameSet(expectedListValues, cuts.articulation));

    FlowResult flow = runEdmondsKarp(buildGraph52(), 0, 5);
    tests.check("Expected level 5.2 flow exists", expectedInt("5.2.maxflow", expected));
    tests.checkEqInt("Level 5.2 maximum flow", expected, flow.value);
}

int main(int argc, char** argv) {
    TestKit tests("levels", argc, argv);
    testCampaignGraphs(tests);
    testControllerRegistration(tests);
    testCampaignAnswers(tests);
    return tests.finish();
}
