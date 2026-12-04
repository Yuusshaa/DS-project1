#pragma once

#include <string>

struct LevelInfo {
    int index;
    int act;
    int number;
    std::string id;
    std::string title;
    std::string actTitle;
    std::string algorithm;
    std::string concepts;
    std::string mission;
    std::string objective;
    std::string complexity;
    std::string explanation;
    bool isRoute;
};

LevelInfo makeInfo11();
LevelInfo makeInfo12();
LevelInfo makeInfo21();
LevelInfo makeInfo22();
LevelInfo makeInfo31();
LevelInfo makeInfo32();
LevelInfo makeInfo41();
LevelInfo makeInfo42();
LevelInfo makeInfo51();
LevelInfo makeInfo52();
