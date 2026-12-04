#pragma once

#include "../algorithms.h"
#include "../levelcontroller.h"
#include "campaign_graphs.h"

class Level21Controller : public LevelController {
public:
    Level21Controller();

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
    DijkstraMachine machine_;
    IntList route_;
    int stage_;
    int currentVertex_;
    int routeCost_;

    bool moveTo(int vertex, bool assisted);
    int automaticNextVertex() const;
    void finishSelectionStage();
    void finishRoute();
    ValidationReport validateShortestPaths() const;
};
