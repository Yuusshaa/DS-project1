#pragma once

#include "../algorithms.h"
#include "../levelcontroller.h"
#include "campaign_graphs.h"

class Level22Controller : public LevelController {
public:
    Level22Controller();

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
    BellmanFordMachine machine_;
    ValidationReport report_;
    int round_;
    bool roundOneValidated_;

    void startRound(int round);
    void skipUnreachableArcs();
    bool decide(bool relax);
    void finishRoundOne();
    void finishNegativeCycle();
};
