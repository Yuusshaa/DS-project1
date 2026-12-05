#pragma once

#include "../levelcontroller.h"
#include "campaign_graphs.h"

class Level11Controller : public LevelController {
public:
    Level11Controller();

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
    int question_;
    int representation_;
    IntList selectedVertices_;

    void answerOption(int option);
    void answerNeighbours();
    void completeQuestion(const std::string& action);
    int correctOption() const;
    std::string questionText() const;
    std::string optionText(int option) const;
    void addRepresentationBlock(Scene& out) const;
};
