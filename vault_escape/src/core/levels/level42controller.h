#pragma once

#include "../algorithms.h"
#include "../levelcontroller.h"
#include "campaign_graphs.h"

class Level42Controller : public LevelController {
public:
    Level42Controller();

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
    BipartiteMachine machine_;
    int round_;
    int selectedCrew_;
    bool conflictDeclared_;
    ValidationReport report_;

    void startRound(int round);
    void advanceToDecision();
    void finishRoundOne();
    void declareConflict();
};
