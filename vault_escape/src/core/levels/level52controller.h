#pragma once

#include "../algorithms.h"
#include "../levelcontroller.h"
#include "campaign_graphs.h"

class Level52Controller : public LevelController {
public:
    Level52Controller();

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
    EdmondsKarpMachine machine_;
    int stage_;
    IntList path_;
    IntList cutSide_;
    int lastBottleneck_;
    ValidationReport report_;

    bool hasResidualHop(int from, int to) const;
    void evaluatePath();
    void enterCutStage();
    void submitCut();
    void toggleCutVertex(int v);
};
