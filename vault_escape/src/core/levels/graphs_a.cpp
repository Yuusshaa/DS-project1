#include "campaign_graphs.h"

#include <stdexcept>

Graph buildGraph21() {
    Graph graph;
    graph.addVertex("Vault", 80.0f, 290.0f);
    graph.addVertex("Bank", 270.0f, 175.0f);
    graph.addVertex("Metro", 220.0f, 400.0f);
    graph.addVertex("Docks", 430.0f, 150.0f);
    graph.addVertex("Airfield", 560.0f, 320.0f);
    graph.addVertex("Mall", 405.0f, 430.0f);

    graph.addEdge(0, 1, 9);
    graph.addEdge(0, 2, 4);
    graph.addEdge(2, 1, 3);
    graph.addEdge(1, 3, 6);
    graph.addEdge(2, 3, 9);
    graph.addEdge(3, 4, 5);
    graph.addEdge(1, 5, 2);
    graph.addEdge(5, 4, 6);
    graph.addEdge(2, 5, 8);
    graph.addEdge(0, 3, 15);
    return graph;
}

Graph buildGraph22(int round) {
    if (round != 1 && round != 2) {
        throw std::invalid_argument("Bellman-Ford campaign round must be 1 or 2");
    }

    Graph graph;
    graph.addVertex("Vault", 80.0f, 290.0f);
    graph.addVertex("Market", 230.0f, 390.0f);
    graph.addVertex("Bank", 260.0f, 185.0f);
    graph.addVertex("Docks", 425.0f, 300.0f);
    graph.addVertex("Airfield", 565.0f, 290.0f);
    graph.addVertex("Old Town", 260.0f, 70.0f);
    graph.addVertex("Safehouse", 420.0f, 75.0f);

    graph.addEdge(0, 2, 4, 0, true);
    graph.addEdge(0, 1, 5, 0, true);
    graph.addEdge(2, 1, -2, 0, true);
    graph.addEdge(1, 3, 3, 0, true);
    graph.addEdge(2, 3, 4, 0, true);
    graph.addEdge(3, 4, 5, 0, true);
    graph.addEdge(5, 6, -4, 0, true);
    graph.addEdge(6, 5, 1, 0, true);
    if (round == 2) {
        graph.addEdge(3, 2, -6, 0, true);
    }
    return graph;
}

Graph buildGraph31() {
    Graph graph;
    graph.addVertex("Vault", 80.0f, 290.0f);
    graph.addVertex("Bank", 205.0f, 155.0f);
    graph.addVertex("Market", 220.0f, 420.0f);
    graph.addVertex("Metro", 390.0f, 125.0f);
    graph.addVertex("Mall", 390.0f, 425.0f);
    graph.addVertex("Airfield", 560.0f, 280.0f);

    graph.addEdge(0, 1, 4);
    graph.addEdge(0, 2, 2);
    graph.addEdge(1, 2, 1);
    graph.addEdge(1, 3, 5);
    graph.addEdge(2, 3, 8);
    graph.addEdge(2, 4, 10);
    graph.addEdge(3, 4, 2);
    graph.addEdge(3, 5, 6);
    graph.addEdge(4, 5, 3);
    graph.addEdge(1, 5, 11);
    graph.addEdge(0, 3, 5);
    return graph;
}

Graph buildGraph32() {
    return buildGraph31();
}
