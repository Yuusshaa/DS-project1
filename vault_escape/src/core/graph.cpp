#include "graph.h"

#include <stdexcept>

Graph::Graph() {}

int Graph::addVertex(const std::string& label, float x, float y) {
    Vertex item;
    item.id = vertices_.size();
    item.label = label;
    item.x = x;
    item.y = y;
    vertices_.push(item);
    adjacency_.push(Vec<AdjEntry>());
    return item.id;
}

int Graph::addEdge(int from, int to, int weight, int capacity, bool directed) {
    checkVertex(from);
    checkVertex(to);

    Edge item;
    item.id = edges_.size();
    item.from = from;
    item.to = to;
    item.weight = weight;
    item.capacity = capacity;
    item.directed = directed;

    edges_.push(item);
    insertAdjacency(from, to, item.id);
    if (!directed) {
        insertAdjacency(to, from, item.id);
    }
    return item.id;
}

int Graph::vertexCount() const {
    return vertices_.size();
}

int Graph::edgeCount() const {
    return edges_.size();
}

const Vertex& Graph::vertex(int id) const {
    checkVertex(id);
    return vertices_[id];
}

const Edge& Graph::edge(int id) const {
    checkEdge(id);
    return edges_[id];
}

const Vec<AdjEntry>& Graph::adj(int v) const {
    checkVertex(v);
    return adjacency_[v];
}

int Graph::otherEnd(int edgeId, int v) const {
    checkEdge(edgeId);
    const Edge& item = edges_[edgeId];
    if (item.from == v) {
        return item.to;
    }
    if (item.to == v) {
        return item.from;
    }
    return NONE;
}

bool Graph::hasEdge(int u, int v) const {
    return findEdge(u, v) != NONE;
}

int Graph::findEdge(int u, int v) const {
    checkVertex(u);
    checkVertex(v);
    const Vec<AdjEntry>& entries = adjacency_[u];
    for (int i = 0; i < entries.size(); ++i) {
        if (entries[i].to == v) {
            return entries[i].edgeId;
        }
        if (entries[i].to > v) {
            break;
        }
    }
    return NONE;
}

int Graph::degree(int v) const {
    return adj(v).size();
}

int Graph::outDegree(int v) const {
    return adj(v).size();
}

int Graph::inDegree(int v) const {
    checkVertex(v);
    int result = 0;
    for (int i = 0; i < edges_.size(); ++i) {
        const Edge& item = edges_[i];
        if (item.directed) {
            if (item.to == v) {
                ++result;
            }
        } else {
            if (item.from == v) {
                ++result;
            }
            if (item.to == v) {
                ++result;
            }
        }
    }
    return result;
}

bool Graph::hasNegativeWeight() const {
    for (int i = 0; i < edges_.size(); ++i) {
        if (edges_[i].weight < 0) {
            return true;
        }
    }
    return false;
}

bool Graph::isFullyUndirected() const {
    for (int i = 0; i < edges_.size(); ++i) {
        if (edges_[i].directed) {
            return false;
        }
    }
    return true;
}

bool Graph::isFullyDirected() const {
    for (int i = 0; i < edges_.size(); ++i) {
        if (!edges_[i].directed) {
            return false;
        }
    }
    return true;
}

int Graph::matrixEntry(int u, int v) const {
    return hasEdge(u, v) ? 1 : 0;
}

int Graph::matrixWeight(int u, int v) const {
    int edgeId = findEdge(u, v);
    return edgeId == NONE ? 0 : edges_[edgeId].weight;
}

void Graph::checkVertex(int id) const {
    if (id < 0 || id >= vertices_.size()) {
        throw std::out_of_range("Graph vertex id out of range");
    }
}

void Graph::checkEdge(int id) const {
    if (id < 0 || id >= edges_.size()) {
        throw std::out_of_range("Graph edge id out of range");
    }
}

void Graph::insertAdjacency(int from, int to, int edgeId) {
    Vec<AdjEntry>& entries = adjacency_[from];
    AdjEntry item;
    item.to = to;
    item.edgeId = edgeId;

    int i = 0;
    while (i < entries.size() &&
           (entries[i].to < to || (entries[i].to == to && entries[i].edgeId < edgeId))) {
        ++i;
    }
    entries.insertAt(i, item);
}
