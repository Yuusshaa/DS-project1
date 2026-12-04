#include "expected.h"

#include "constants.h"

bool expectedInt(const std::string& key, int& value) {
    if (key == "2.1.cost") {
        value = 15;
    } else if (key == "2.2.round2.negcycle") {
        value = 1;
    } else if (key == "3.1.mst" || key == "3.2.mst") {
        value = 13;
    } else if (key == "4.1.round2.stuck") {
        value = 5;
    } else if (key == "4.2.round1.bipartite") {
        value = 1;
    } else if (key == "4.2.round2.bipartite") {
        value = 0;
    } else {
        return false;
    }
    return true;
}

bool expectedList(const std::string& key, IntList& values) {
    values.clear();
    if (key == "2.1.path") {
        values.push(0);
        values.push(2);
        values.push(1);
        values.push(5);
        values.push(4);
        return true;
    }
    if (key == "2.2.round1.dist") {
        values.push(0);
        values.push(2);
        values.push(4);
        values.push(5);
        values.push(10);
        values.push(INF_DIST);
        values.push(INF_DIST);
        return true;
    }
    if (key == "3.1.edges" || key == "3.2.edges") {
        values.push(1);
        values.push(2);
        values.push(3);
        values.push(6);
        values.push(8);
        return true;
    }
    return false;
}
