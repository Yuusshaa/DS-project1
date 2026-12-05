#pragma once

class CampaignProgress {
public:
    CampaignProgress();
    void load(const char* path);
    void save(const char* path) const;
    int bestStars(int levelIndex) const;
    bool completed(int levelIndex) const;
    void record(int levelIndex, int stars);
    int totalStars() const;
    int nextLevel() const;

private:
    int stars_[10];
};
