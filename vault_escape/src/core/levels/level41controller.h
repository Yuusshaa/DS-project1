#pragma once

#include "../algorithms.h"
#include "../levelcontroller.h"
#include "campaign_graphs.h"

class Level41Controller : public LevelController {
public:
    Level41Controller();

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
    KahnMachine machine_;
    int round_;
    bool cycleDeclared_;
    ValidationReport report_;

    void startRound(int round);
    void finishRoundOne();
    void declareImpossible();
};
