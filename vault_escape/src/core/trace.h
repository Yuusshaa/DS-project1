#pragma once

#include <string>

#include "dynarray.h"

class TraceLog {
public:
    void add(const std::string& line);
    int size() const;
    const std::string& line(int i) const;
    void clear();

private:
    Vec<std::string> lines_;
};

std::string fmt(const char* format, ...);
std::string intListToString(const Vec<int>& values);
std::string labelListToString(const class Graph& graph, const Vec<int>& values);
