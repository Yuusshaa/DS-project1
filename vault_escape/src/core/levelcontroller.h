#pragma once

#include <string>

#include "graph.h"
#include "scene.h"
#include "scoremanager.h"
#include "trace.h"
#include "validator.h"

class LevelController {
public:
    explicit LevelController(int levelIndex);
    virtual ~LevelController() {}

    virtual void restart() = 0;
    virtual void clickVertex(int v) = 0;
    virtual void clickEdge(int e) = 0;
    virtual void pressAction(int actionId) = 0;
    virtual bool autoStep(bool assisted) = 0;
    virtual void buildScene(Scene& out) const = 0;
    virtual const Graph& graph() const = 0;
    virtual std::string referenceAnswer() const = 0;
    virtual ValidationReport finalValidation() const = 0;

    void beginRun();
    void step();
    void run();
    int levelIndex() const;
    int state() const;
    bool isPlaying() const;
    bool isCleared() const;
    bool isFailed() const;
    int stars() const;
    const ScoreManager& score() const;
    const std::string& message() const;
    const TraceLog& log() const;

protected:
    void registerMistake(const std::string& why);
    void registerCorrect(const std::string& what);
    void clearLevel(bool resultValid, bool optimal);
    void failLevel(const std::string& why);

    ScoreManager score_;
    int state_;
    int levelIndex_;
    bool optimal_;
    std::string message_;
    TraceLog log_;
};
