#include "progress.h"

#include <cerrno>
#include <cstdio>
#include <stdexcept>
#include <string>

CampaignProgress::CampaignProgress() {
    for (int i = 0; i < 10; ++i) {
        stars_[i] = 0;
    }
}

void CampaignProgress::load(const char* path) {
    if (path == 0 || path[0] == '\0') {
        throw std::invalid_argument("Progress file path cannot be empty");
    }
    for (int i = 0; i < 10; ++i) {
        stars_[i] = 0;
    }

    errno = 0;
    FILE* file = std::fopen(path, "r");
    if (file == 0) {
        if (errno == ENOENT) {
            return;
        }
        throw std::runtime_error("Unable to open campaign progress file");
    }

    char magic[32];
    int version = 0;
    bool valid = std::fscanf(file, "%31s %d", magic, &version) == 2 &&
                 std::string(magic) == "VAULT_ESCAPE_PROGRESS" &&
                 version == 1;
    for (int i = 0; valid && i < 10; ++i) {
        int value = 0;
        if (std::fscanf(file, "%d", &value) != 1 || value < 0 || value > 3) {
            valid = false;
        } else {
            stars_[i] = value;
        }
    }
    char extra = '\0';
    if (valid && std::fscanf(file, " %c", &extra) == 1) {
        valid = false;
    }
    int closeResult = std::fclose(file);
    if (!valid || closeResult != 0) {
        for (int i = 0; i < 10; ++i) {
            stars_[i] = 0;
        }
        throw std::runtime_error("Invalid campaign progress file");
    }
}

void CampaignProgress::save(const char* path) const {
    if (path == 0 || path[0] == '\0') {
        throw std::invalid_argument("Progress file path cannot be empty");
    }
    FILE* file = std::fopen(path, "w");
    if (file == 0) {
        throw std::runtime_error("Unable to write campaign progress file");
    }
    bool valid = std::fprintf(file, "VAULT_ESCAPE_PROGRESS 1\n") >= 0;
    for (int i = 0; valid && i < 10; ++i) {
        valid = std::fprintf(file, "%d%c", stars_[i], i == 9 ? '\n' : ' ') >= 0;
    }
    int closeResult = std::fclose(file);
    if (!valid || closeResult != 0) {
        throw std::runtime_error("Unable to finish writing campaign progress file");
    }
}

int CampaignProgress::bestStars(int levelIndex) const {
    if (levelIndex < 0 || levelIndex >= 10) {
        throw std::out_of_range("Campaign level index out of range");
    }
    return stars_[levelIndex];
}

bool CampaignProgress::completed(int levelIndex) const {
    return bestStars(levelIndex) >= 1;
}

void CampaignProgress::record(int levelIndex, int stars) {
    if (levelIndex < 0 || levelIndex >= 10 || stars < 0 || stars > 3) {
        throw std::out_of_range("Campaign progress value out of range");
    }
    if (stars > stars_[levelIndex]) {
        stars_[levelIndex] = stars;
    }
}

int CampaignProgress::totalStars() const {
    int total = 0;
    for (int i = 0; i < 10; ++i) {
        total += stars_[i];
    }
    return total;
}

int CampaignProgress::nextLevel() const {
    for (int i = 0; i < 10; ++i) {
        if (stars_[i] == 0) {
            return i;
        }
    }
    return 9;
}
