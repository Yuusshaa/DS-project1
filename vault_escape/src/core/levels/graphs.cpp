#include "campaign_graphs.h"

#include <stdexcept>

Graph buildGraph11() {
    Graph graph;
    graph.addVertex("Vault", 90.0f, 300.0f);
    graph.addVertex("Bank", 250.0f, 130.0f);
    graph.addVertex("Metro", 250.0f, 470.0f);
    graph.addVertex("Park", 460.0f, 130.0f);
    graph.addVertex("Mall", 460.0f, 470.0f);
    graph.addVertex("Docks", 610.0f, 300.0f);

    graph.addEdge(0, 1, 4);
    graph.addEdge(0, 2, 2);
    graph.addEdge(1, 2, 5);
    graph.addEdge(1, 3, 3);
    graph.addEdge(2, 4, 6);
    graph.addEdge(3, 4, 1);
    graph.addEdge(4, 5, 7, 0, true);
    graph.addEdge(5, 3, 2, 0, true);
    return graph;
}

Graph buildGraph12() {
    Graph graph;
    graph.addVertex("Vault", 190.0f, 90.0f);
    graph.addVertex("Bank", 90.0f, 230.0f);
    graph.addVertex("Metro", 290.0f, 230.0f);
    graph.addVertex("Park", 90.0f, 370.0f);
    graph.addVertex("Mall", 290.0f, 370.0f);
    graph.addVertex("Dock", 450.0f, 100.0f);
    graph.addVertex("Pier", 560.0f, 220.0f);
    graph.addVertex("Fort", 470.0f, 360.0f);
    graph.addVertex("Lab", 630.0f, 360.0f);
    graph.addVertex("Isle", 330.0f, 520.0f);

    graph.addEdge(0, 1);
    graph.addEdge(0, 2);
    graph.addEdge(1, 3);
    graph.addEdge(2, 4);
    graph.addEdge(5, 6);
    graph.addEdge(6, 7);
    graph.addEdge(7, 8);
    graph.addEdge(8, 6);
    return graph;
}

Graph buildGraph21() {
    Graph graph;
    graph.addVertex("Vault", 70.0f, 300.0f);
    graph.addVertex("Bank", 210.0f, 140.0f);
    graph.addVertex("Metro", 210.0f, 460.0f);
    graph.addVertex("Park", 380.0f, 300.0f);
    graph.addVertex("Mall", 470.0f, 110.0f);
    graph.addVertex("Docks", 480.0f, 490.0f);
    graph.addVertex("Air", 620.0f, 300.0f);

    graph.addEdge(0, 1, 5);
    graph.addEdge(0, 2, 4);
    graph.addEdge(2, 1, 2);
    graph.addEdge(1, 3, 1);
    graph.addEdge(2, 3, 4);
    graph.addEdge(1, 4, 4);
    graph.addEdge(3, 4, 2);
    graph.addEdge(3, 5, 6);
    graph.addEdge(4, 6, 9);
    graph.addEdge(5, 6, 3);
    return graph;
}

Graph buildGraph22(int round) {
    if (round != 1 && round != 2) {
        throw std::invalid_argument("Bellman-Ford campaign round must be 1 or 2");
    }

    Graph graph;
    graph.addVertex("Vault", 70.0f, 300.0f);
    graph.addVertex("Bank", 230.0f, 120.0f);
    graph.addVertex("Metro", 230.0f, 480.0f);
    graph.addVertex("Park", 390.0f, 300.0f);
    graph.addVertex("Docks", 560.0f, 300.0f);
    graph.addVertex("Air", 610.0f, 500.0f);
    graph.addVertex("Ruins", 480.0f, 70.0f);
    graph.addVertex("Isle", 620.0f, 130.0f);

    graph.addEdge(2, 4, -1, 0, true);
    graph.addEdge(0, 2, 1, 0, true);
    graph.addEdge(4, 5, -1, 0, true);
    graph.addEdge(2, 3, 1, 0, true);
    graph.addEdge(1, 3, 1, 0, true);
    graph.addEdge(0, 1, 3, 0, true);
    graph.addEdge(1, 4, 2, 0, true);
    graph.addEdge(6, 7, -3, 0, true);
    graph.addEdge(7, 6, 1, 0, true);
    if (round == 2) {
        graph.addEdge(4, 1, -6, 0, true);
    }
    return graph;
}

Graph buildGraph31() {
    Graph graph;
    graph.addVertex("Vault", 80.0f, 300.0f);
    graph.addVertex("Bank", 230.0f, 130.0f);
    graph.addVertex("Metro", 230.0f, 470.0f);
    graph.addVertex("Park", 390.0f, 300.0f);
    graph.addVertex("Mall", 470.0f, 120.0f);
    graph.addVertex("Docks", 470.0f, 480.0f);
    graph.addVertex("Air", 600.0f, 300.0f);

    graph.addEdge(0, 1, 13);
    graph.addEdge(0, 2, 19);
    graph.addEdge(1, 2, 12);
    graph.addEdge(1, 3, 14);
    graph.addEdge(2, 3, 8);
    graph.addEdge(1, 4, 15);
    graph.addEdge(3, 4, 6);
    graph.addEdge(3, 5, 11);
    graph.addEdge(2, 5, 1);
    graph.addEdge(4, 6, 5);
    graph.addEdge(5, 6, 10);
    graph.addEdge(3, 6, 3);
    return graph;
}

Graph buildGraph32() {
    Graph graph;
    graph.addVertex("Vault", 90.0f, 300.0f);
    graph.addVertex("Bank", 250.0f, 120.0f);
    graph.addVertex("Metro", 250.0f, 480.0f);
    graph.addVertex("Park", 410.0f, 300.0f);
    graph.addVertex("Mall", 560.0f, 140.0f);
    graph.addVertex("Docks", 560.0f, 460.0f);
    graph.addVertex("Air", 620.0f, 300.0f);

    graph.addEdge(0, 1, 11);
    graph.addEdge(0, 2, 18);
    graph.addEdge(1, 2, 4);
    graph.addEdge(1, 3, 7);
    graph.addEdge(2, 3, 9);
    graph.addEdge(3, 4, 5);
    graph.addEdge(3, 5, 2);
    graph.addEdge(4, 6, 14);
    graph.addEdge(5, 6, 8);
    graph.addEdge(3, 6, 20);
    return graph;
}

Graph buildGraph41(int round) {
    if (round != 1 && round != 2) {
        throw std::invalid_argument("Topological campaign round must be 1 or 2");
    }

    Graph graph;
    graph.addVertex("Plan", 70.0f, 300.0f);
    graph.addVertex("Scout", 200.0f, 150.0f);
    graph.addVertex("Crew", 200.0f, 450.0f);
    graph.addVertex("Gear", 360.0f, 110.0f);
    graph.addVertex("Hack", 360.0f, 300.0f);
    graph.addVertex("Crack", 500.0f, 250.0f);
    graph.addVertex("Run", 630.0f, 300.0f);

    graph.addEdge(0, 1, 1, 0, true);
    graph.addEdge(0, 2, 1, 0, true);
    graph.addEdge(1, 3, 1, 0, true);
    graph.addEdge(1, 4, 1, 0, true);
    graph.addEdge(2, 4, 1, 0, true);
    graph.addEdge(3, 5, 1, 0, true);
    graph.addEdge(4, 5, 1, 0, true);
    graph.addEdge(5, 6, 1, 0, true);
    if (round == 2) {
        graph.addEdge(5, 1, 1, 0, true);
    }
    return graph;
}

Graph buildGraph42(int round) {
    if (round != 1 && round != 2) {
        throw std::invalid_argument("Bipartite campaign round must be 1 or 2");
    }

    Graph graph;
    graph.addVertex("Vault", 330.0f, 60.0f);
    graph.addVertex("Bank", 170.0f, 170.0f);
    graph.addVertex("Metro", 490.0f, 170.0f);
    graph.addVertex("Park", 170.0f, 420.0f);
    graph.addVertex("Mall", 490.0f, 420.0f);
    graph.addVertex("Docks", 330.0f, 530.0f);
    graph.addVertex("Hotel", 60.0f, 500.0f);
    graph.addVertex("Pier", 600.0f, 500.0f);

    graph.addEdge(0, 1);
    graph.addEdge(0, 2);
    graph.addEdge(1, 3);
    graph.addEdge(2, 4);
    graph.addEdge(3, 5);
    graph.addEdge(4, 5);
    graph.addEdge(3, 6);
    graph.addEdge(4, 7);
    if (round == 2) {
        graph.addEdge(1, 2);
    }
    return graph;
}

Graph buildGraph51() {
    Graph graph;
    graph.addVertex("Vault", 80.0f, 200.0f);
    graph.addVertex("Bank", 80.0f, 420.0f);
    graph.addVertex("Metro", 230.0f, 310.0f);
    graph.addVertex("Park", 380.0f, 310.0f);
    graph.addVertex("Mall", 520.0f, 310.0f);
    graph.addVertex("Docks", 610.0f, 170.0f);
    graph.addVertex("Hotel", 600.0f, 440.0f);
    graph.addVertex("Air", 470.0f, 540.0f);

    graph.addEdge(0, 1);
    graph.addEdge(1, 2);
    graph.addEdge(2, 0);
    graph.addEdge(2, 3);
    graph.addEdge(3, 4);
    graph.addEdge(4, 5);
    graph.addEdge(5, 6);
    graph.addEdge(6, 4);
    graph.addEdge(6, 7);
    return graph;
}

Graph buildGraph52() {
    Graph graph;
    graph.addVertex("Vault", 70.0f, 300.0f);
    graph.addVertex("Park", 420.0f, 130.0f);
    graph.addVertex("Metro", 230.0f, 470.0f);
    graph.addVertex("Bank", 230.0f, 130.0f);
    graph.addVertex("Mall", 420.0f, 470.0f);
    graph.addVertex("Air", 600.0f, 300.0f);

    graph.addEdge(1, 5, 1, 5, true);
    graph.addEdge(2, 1, 1, 11, true);
    graph.addEdge(0, 3, 1, 10, true);
    graph.addEdge(0, 2, 1, 7, true);
    graph.addEdge(3, 1, 1, 7, true);
    graph.addEdge(1, 4, 1, 4, true);
    graph.addEdge(2, 4, 1, 10, true);
    graph.addEdge(4, 5, 1, 10, true);
    return graph;
}
