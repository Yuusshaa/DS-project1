#pragma once

#include "../algorithms.h"
#include "../levelcontroller.h"
#include "campaign_graphs.h"

class Level12Controller : public LevelController {
public:
    Level12Controller();

    void restart();
    void clickVertex(int v);
    void clickEdge(int e);
    void pressAction(int actionId);
    bool autoStep(bool assisted);
    void buildScene(Scene& out) const;
    const Graph& graph() const;
    std::string referenceAnswer() const;
    ValidationReport finalValidation() const;

private:
    Graph graph_;
    BfsMachine bfs_;
    DfsMachine dfs_;
    int stage_;
    bool componentQuestion_;
    IntList componentGroup_;
    int componentCount_;
    CycleResult cycle_;

    void floodComponent(int source);
    void finishCycle(int edgeId);
    void advanceTraversal();
};
