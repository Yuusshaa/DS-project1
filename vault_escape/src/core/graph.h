#pragma once

#include <string>

#include "constants.h"
#include "dynarray.h"

struct Vertex {
    int id;
    std::string label;
    float x;
    float y;
};

struct Edge {
    int id;
    int from;
    int to;
    int weight;
    int capacity;
    bool directed;
};

struct AdjEntry {
    int to;
    int edgeId;
};

class Graph {
public:
    Graph();

    int addVertex(const std::string& label, float x, float y);
    int addEdge(int from, int to, int weight = 1, int capacity = 0, bool directed = false);

    int vertexCount() const;
    int edgeCount() const;
    const Vertex& vertex(int id) const;
    const Edge& edge(int id) const;
    const Vec<AdjEntry>& adj(int v) const;
    int otherEnd(int edgeId, int v) const;
    bool hasEdge(int u, int v) const;
    int findEdge(int u, int v) const;
    int degree(int v) const;
    int outDegree(int v) const;
    int inDegree(int v) const;
    bool hasNegativeWeight() const;
    bool isFullyUndirected() const;
    bool isFullyDirected() const;
    int matrixEntry(int u, int v) const;
    int matrixWeight(int u, int v) const;

private:
    Vec<Vertex> vertices_;
    Vec<Edge> edges_;
    Vec<Vec<AdjEntry> > adjacency_;

    void checkVertex(int id) const;
    void checkEdge(int id) const;
    void insertAdjacency(int from, int to, int edgeId);
};
