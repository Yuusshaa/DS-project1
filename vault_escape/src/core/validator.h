#pragma once

#include <string>

#include "graph.h"
#include "dynarray.h"

struct CheckResult {
    std::string name;
    bool passed;
    std::string detail;
};

class ValidationReport {
public:
    void add(const std::string& name, bool passed, const std::string& detail = "");
    void merge(const ValidationReport& other);
    bool allPassed() const;
    int total() const;
    int passedCount() const;
    const CheckResult& check(int i) const;
    std::string toText() const;

private:
    Vec<CheckResult> checks_;
};

ValidationReport validateTraversal(const Graph& g, int source, const IntList& order,
                                   const IntList& parent, const IntList& parentEdge, bool isBfs);
ValidationReport validateComponents(const Graph& g, const IntList& comp, int count);
ValidationReport validateCycle(const Graph& g, const IntList& cycleVertices);
ValidationReport validateShortestPaths(const Graph& g, int source, const IntList& dist,
                                       const IntList& parent);
ValidationReport validateRoute(const Graph& g, const IntList& vertexPath, int claimedCost);
ValidationReport validateNegativeCycle(const Graph& g, int source,
                                       const IntList& cycleVertices);
ValidationReport validateMst(const Graph& g, const IntList& edges, int totalWeight);
ValidationReport compareKruskalPrim(const Graph& g);
ValidationReport validateTopoOrder(const Graph& g, const IntList& order);
ValidationReport validateTopoImpossible(const Graph& g, const IntList& cycle);
ValidationReport validateBipartite(const Graph& g, const IntList& colour);
ValidationReport validateOddCycle(const Graph& g, const IntList& cycleVertices);
ValidationReport validateBridgesArticulation(const Graph& g, const IntList& bridges,
                                             const IntList& artVerts);
ValidationReport validateFlow(const Graph& g, int s, int t, const IntList& flow, int value,
                              const IntList& sourceSide);

int countComponentsExcluding(const Graph& g, int skipVertex, int skipEdge);
