#pragma once

class ScoreManager {
public:
    ScoreManager();
    void configure(int heatCapacity, int mistakePenalty, bool isRoute, int referenceCost);
    void reset();
    void addMistake();
    void addAssist();
    void addHeat(int amount);
    void markAutoRun();
    void setRouteCost(int cost);
    int heat() const;
    int heatCapacity() const;
    int mistakePenalty() const;
    int mistakes() const;
    int assists() const;
    int routeCost() const;
    int referenceCost() const;
    bool isRoute() const;
    bool autoRunUsed() const;
    bool exhausted() const;
    int computeStars(bool validResult, bool optimal) const;
    static int routeHeatCapacity(int refCost);

private:
    int heat_;
    int heatCapacity_;
    int mistakePenalty_;
    int mistakes_;
    int assists_;
    int routeCost_;
    int referenceCost_;
    bool isRoute_;
    bool autoRunUsed_;
};
