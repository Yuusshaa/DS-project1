#pragma once

#include <string>

#include "graph.h"
#include "queue.h"
#include "minheap.h"
#include "trace.h"

class BfsMachine {
public:
    void init(const Graph& g, int source);
    bool finished() const;
    int queueFront() const;
    bool dequeueAndExpand(int v);
    bool autoStep();
    const Queue<int>& queue() const;
    const IntList& order() const;
    const IntList& lastDiscovered() const;
    int current() const;
    bool discovered(int v) const;
    int dist(int v) const;
    int parent(int v) const;
    int parentEdge(int v) const;
    int stepCount() const;
    std::string lastAction() const;
    std::string stateString() const;

private:
    const Graph* graph_;
    IntList discovered_;
    IntList dist_;
    IntList parent_;
    IntList parentEdge_;
    Queue<int> queue_;
    IntList order_;
    IntList lastDiscovered_;
    int current_;
    int stepCount_;
    std::string lastAction_;
};

class DfsMachine {
public:
    void init(const Graph& g, int source);
    bool finished() const;
    int top() const;
    const IntList& stack() const;
    bool canEnter(int v) const;
    bool enter(int v);
    bool mustBacktrack() const;
    bool backtrack();
    bool autoStep();
    const IntList& order() const;
    bool visited(int v) const;
    int parent(int v) const;
    int disc(int v) const;
    int fin(int v) const;
    int stepCount() const;
    std::string lastAction() const;
    std::string stateString() const;

private:
    const Graph* graph_;
    IntList visited_;
    IntList parent_;
    IntList disc_;
    IntList fin_;
    IntList stack_;
    IntList order_;
    int timer_;
    int stepCount_;
    std::string lastAction_;
};

struct ComponentsResult {
    int count;
    IntList comp;
};

ComponentsResult connectedComponents(const Graph& g, TraceLog* trace = 0);

struct CycleResult {
    bool found;
    IntList vertices;
    IntList edges;
};

CycleResult findCycleUndirected(const Graph& g, TraceLog* trace = 0);

struct BfsResult {
    IntList order;
    IntList dist;
    IntList parent;
    IntList parentEdge;
};

struct DfsResult {
    IntList order;
    IntList parent;
    IntList disc;
    IntList fin;
};

BfsResult runBfs(const Graph& g, int source, TraceLog* trace = 0);
DfsResult runDfs(const Graph& g, int source, TraceLog* trace = 0);

class DijkstraMachine {
public:
    bool init(const Graph& g, int source);
    std::string error() const;
    bool finished() const;
    int minTentative() const;
    bool isValidChoice(int v) const;
    IntList validChoices() const;
    bool settle(int v);
    bool autoStep();
    int dist(int v) const;
    int parent(int v) const;
    int parentEdge(int v) const;
    bool settled(int v) const;
    const IntList& settleOrder() const;
    const IntList& lastRelaxedEdges() const;
    IntList pathTo(int v) const;
    int stepCount() const;
    std::string lastAction() const;
    std::string stateString() const;

private:
    const Graph* graph_;
    int source_;
    IntList dist_;
    IntList parent_;
    IntList parentEdge_;
    IntList settled_;
    IntList settleOrder_;
    IntList lastRelaxedEdges_;
    MinHeap heap_;
    int stepCount_;
    std::string error_;
    std::string lastAction_;

    bool settleMinimum(int v);
};

struct DijkstraResult {
    bool ok;
    std::string error;
    IntList dist;
    IntList parent;
    IntList parentEdge;
    IntList settleOrder;
};

DijkstraResult runDijkstra(const Graph& g, int source, TraceLog* trace = 0);

struct Arc {
    int from;
    int to;
    int weight;
    int edgeId;
};

class BellmanFordMachine {
public:
    void init(const Graph& g, int source);
    bool finished() const;
    int arcCount() const;
    const Arc& arc(int i) const;
    int passNumber() const;
    int nextArc() const;
    bool nextArcSourceReachable() const;
    bool nextArcWouldRelax() const;
    bool decide(bool relax);
    bool skipUnreachable();
    bool autoStep();
    void fastForwardPasses(int n);
    bool inDetectionPass() const;
    bool negativeCycleDetected() const;
    IntList negativeCycle() const;
    int dist(int v) const;
    int parent(int v) const;
    int lastPassChanges() const;
    int stepCount() const;
    std::string lastAction() const;
    std::string stateString() const;

private:
    const Graph* graph_;
    int source_;
    Vec<Arc> arcs_;
    IntList dist_;
    IntList parent_;
    int pass_;
    int nextArc_;
    int lastPassChanges_;
    int lastUpdated_;
    int stepCount_;
    bool negativeCycleDetected_;
    bool finished_;
    IntList negativeCycle_;
    std::string lastAction_;

    void finishPass();
    void detectCycle();
    void applyArc(int arcIndex, bool relax);
};

struct BellmanFordResult {
    IntList dist;
    IntList parent;
    bool negativeCycle;
    IntList cycle;
    int passes;
};

BellmanFordResult runBellmanFord(const Graph& g, int source, TraceLog* trace = 0);

class KruskalMachine {
public:
    void init(const Graph& g);
    bool finished() const;
    const IntList& sortedEdges() const;
    int edgeStatus(int e) const;
    int defaultNext() const;
    bool isValidPick(int e) const;
    bool wouldAccept(int e) const;
    bool process(int e, bool accept);
    bool autoStep();
    int findRoot(int v) const;
    int ufParent(int v) const;
    int ufRank(int v) const;
    int componentCount() const;
    const IntList& acceptedEdges() const;
    int totalWeight() const;
    bool isSpanningTree() const;
    int stepCount() const;
    std::string lastAction() const;
    std::string stateString() const;

private:
    const Graph* graph_;
    IntList sortedEdges_;
    IntList status_;
    IntList ufParent_;
    IntList ufRank_;
    IntList acceptedEdges_;
    int nextIndex_;
    int totalWeight_;
    int componentCount_;
    int stepCount_;
    std::string lastAction_;

    int findRootCompress(int v);
};

class PrimMachine {
public:
    void init(const Graph& g, int start);
    bool finished() const;
    bool inTree(int v) const;
    bool isCrossing(int e) const;
    IntList frontierEdges() const;
    bool isValidPick(int e) const;
    bool addEdge(int e);
    bool autoStep();
    const IntList& treeEdges() const;
    int totalWeight() const;
    bool spansAll() const;
    int stepCount() const;
    std::string lastAction() const;
    std::string stateString() const;

private:
    const Graph* graph_;
    IntList inTree_;
    MinHeap frontier_;
    IntList treeEdges_;
    int totalWeight_;
    int stepCount_;
    std::string lastAction_;

    void addFrontierFrom(int v);
    bool addValidEdge(int e);
};

struct MstResult {
    IntList edges;
    int totalWeight;
    bool spanning;
    int components;
};

MstResult runKruskal(const Graph& g, TraceLog* trace = 0);
MstResult runPrim(const Graph& g, int start, TraceLog* trace = 0);

class KahnMachine {
public:
    void init(const Graph& g);
    bool finished() const;
    bool completed() const;
    bool stuck() const;
    int indegree(int v) const;
    bool removed(int v) const;
    const IntList& ready() const;
    bool isAvailable(int v) const;
    bool take(int v);
    bool autoStep();
    const IntList& order() const;
    IntList remainingVertices() const;
    IntList cycleCertificate() const;
    int stepCount() const;
    std::string lastAction() const;
    std::string stateString() const;

private:
    const Graph* graph_;
    IntList indegree_;
    IntList removed_;
    IntList available_;
    Queue<int> readyQueue_;
    mutable IntList readyView_;
    IntList order_;
    int readyCount_;
    int stepCount_;
    std::string lastAction_;
};

struct TopoResult {
    bool ok;
    IntList order;
    IntList remaining;
    IntList cycle;
};

TopoResult runKahn(const Graph& g, TraceLog* trace = 0);

const int PN_NONE = 0;
const int PN_UNCOLORED = 1;
const int PN_OK = 2;
const int PN_CONFLICT = 3;

class BipartiteMachine {
public:
    void init(const Graph& g, int root);
    bool finished() const;
    int currentVertex() const;
    int pendingNeighbor() const;
    int pendingEdge() const;
    int pendingKind() const;
    bool assign(int colour);
    bool declareConflict();
    bool advance();
    bool autoStep();
    int colour(int v) const;
    const Queue<int>& queue() const;
    bool bipartiteSoFar() const;
    int conflictEdge() const;
    IntList oddCycle() const;
    int stepCount() const;
    std::string lastAction() const;
    std::string stateString() const;

private:
    const Graph* graph_;
    IntList colour_;
    IntList parent_;
    IntList parentEdge_;
    Queue<int> queue_;
    int current_;
    int cursor_;
    int pendingNeighbor_;
    int pendingEdge_;
    int pendingKind_;
    int conflictEdge_;
    bool conflictDeclared_;
    IntList oddCycle_;
    int stepCount_;
    std::string lastAction_;

    void buildOddCycle();
};

struct BipartiteResult {
    bool bipartite;
    IntList colour;
    int conflictEdge;
    IntList oddCycle;
};

BipartiteResult checkBipartite(const Graph& g, TraceLog* trace = 0);

class LowLinkMachine {
public:
    void init(const Graph& g);
    bool finished() const;
    bool autoStep();
    int disc(int v) const;
    int low(int v) const;
    int parent(int v) const;
    const IntList& stack() const;
    const IntList& bridges() const;
    bool isArticulation(int v) const;
    int current() const;
    int stepCount() const;
    std::string lastAction() const;
    std::string stateString() const;

private:
    const Graph* graph_;
    IntList disc_;
    IntList low_;
    IntList parent_;
    IntList parentEdge_;
    IntList adjacencyCursor_;
    IntList articulation_;
    IntList rootChildren_;
    IntList stack_;
    IntList bridges_;
    int timer_;
    int nextRoot_;
    int stepCount_;
    std::string lastAction_;
};

struct CutResult {
    IntList bridges;
    IntList articulation;
    IntList disc;
    IntList low;
};

CutResult findBridgesAndArticulation(const Graph& g, TraceLog* trace = 0);

class EdmondsKarpMachine {
public:
    void init(const Graph& g, int source, int sink);
    bool finished() const;
    int flow(int e) const;
    int residualForward(int e) const;
    int residualBackward(int e) const;
    IntList shortestAugmentingPath() const;
    bool isAugmentingPath(const IntList& vpath) const;
    int bottleneck(const IntList& vpath) const;
    bool augment(const IntList& vpath);
    bool autoStep();
    int flowValue() const;
    int augmentationCount() const;
    const IntList& lastPath() const;
    IntList sourceSide() const;
    int cutCapacity(const IntList& inS) const;
    int stepCount() const;
    std::string lastAction() const;
    std::string stateString() const;

private:
    const Graph* graph_;
    int source_;
    int sink_;
    IntList flow_;
    Vec<Vec<AdjEntry> > incoming_;
    IntList lastPath_;
    int flowValue_;
    int augmentationCount_;
    int stepCount_;
    std::string lastAction_;

    bool applyPath(const IntList& vertices, const IntList& edges,
                   const IntList& directions);
};

struct FlowResult {
    int value;
    IntList flow;
    IntList sourceSide;
    int cutCapacity;
    int augmentations;
};

FlowResult runEdmondsKarp(const Graph& g, int source, int sink, TraceLog* trace = 0);
