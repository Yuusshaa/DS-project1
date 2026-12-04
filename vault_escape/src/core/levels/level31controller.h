#pragma once

#include "../algorithms.h"
#include "../levelcontroller.h"
#include "campaign_graphs.h"

class Level31Controller : public LevelController {
public:
    Level31Controller();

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
    KruskalMachine machine_;
    int selectedEdge_;

    bool processChoice(bool accept);
    void finishIfReady();
};
