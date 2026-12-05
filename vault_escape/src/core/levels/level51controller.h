#pragma once

#include "../algorithms.h"
#include "../levelcontroller.h"
#include "campaign_graphs.h"

class Level51Controller : public LevelController {
public:
    Level51Controller();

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
    LowLinkMachine machine_;
    IntList selectedBridges_;
    IntList selectedArticulation_;
    bool submitted_;
    ValidationReport report_;

    void submit();
    void selectCorrectAnswer();
};
