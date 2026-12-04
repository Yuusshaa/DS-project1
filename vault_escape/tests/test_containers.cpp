#include "testkit.h"

#include "../src/core/graph.h"
#include "../src/core/minheap.h"
#include "../src/core/queue.h"
#include "../src/core/sorting.h"
#include "../src/core/trace.h"

struct StableItem {
    int key;
    int order;
};

static bool stableItemLess(const StableItem& left, const StableItem& right) {
    return left.key < right.key;
}

static bool heapItemLess(const HeapItem& left, const HeapItem& right) {
    if (left.key != right.key) {
        return left.key < right.key;
    }
    if (left.a != right.a) {
        return left.a < right.a;
    }
    return left.b < right.b;
}

static void testVec(TestKit& tests) {
    Vec<int> values;
    tests.check("Vec starts empty", values.empty());

    for (int i = 0; i < 8; ++i) {
        values.push(i);
    }
    values.push(values[0]);
    tests.checkEqInt("Vec grows and preserves aliased push value", 0, values[8]);
    tests.checkEqInt("Vec size after growth", 9, values.size());
    tests.checkEqInt("Vec back", 0, values.back());
    tests.checkEqInt("Vec pop", 0, values.pop());
    tests.checkEqInt("Vec size after pop", 8, values.size());

    Vec<int> copy(values);
    copy[0] = 100;
    tests.checkEqInt("Vec copy is deep", 0, values[0]);
    copy = values;
    tests.checkEqInt("Vec copy assignment", 0, copy[0]);
    copy[0] = 100;
    tests.checkEqInt("Vec assignment is deep", 0, values[0]);
    copy = values;
    tests.checkEqInt("Vec assignment copies contents", values[3], copy[3]);
    copy = copy;
    tests.checkEqInt("Vec self assignment", values[3], copy[3]);

    values.insertAt(2, 42);
    tests.checkEqInt("Vec insertAt shifts right", 42, values[2]);
    tests.checkEqInt("Vec insertAt retains following item", 2, values[3]);
    values.removeAt(2);
    tests.checkEqInt("Vec removeAt shifts left", 2, values[2]);
    tests.checkEqInt("Vec indexOf", 5, values.indexOf(5));
    tests.check("Vec contains", values.contains(7));
    tests.checkEqInt("Vec absent indexOf", -1, values.indexOf(99));

    values.resize(10, -1);
    tests.checkEqInt("Vec resize grows", 10, values.size());
    tests.checkEqInt("Vec resize fill", -1, values[9]);
    values.resize(3, -1);
    tests.checkEqInt("Vec resize truncates", 3, values.size());
    values.assign(4, 6);
    tests.checkEqInt("Vec assign size", 4, values.size());
    tests.checkEqInt("Vec assign fill", 6, values[3]);
    values.clear();
    tests.check("Vec clear", values.empty());
    tests.checkEqInt("Vec empty pop returns default", 0, values.pop());
}

static void testQueue(TestKit& tests) {
    Queue<int> queue;
    tests.check("Queue starts empty", queue.empty());
    tests.checkEqInt("Queue empty pop returns default", 0, queue.pop());
    for (int i = 0; i < 100; ++i) {
        queue.push(i);
    }
    tests.checkEqInt("Queue size", 100, queue.size());
    tests.checkEqInt("Queue front", 0, queue.front());
    tests.checkEqInt("Queue at is relative to front", 50, queue.at(50));
    for (int i = 0; i < 37; ++i) {
        tests.checkEqInt("Queue FIFO pop", i, queue.pop());
    }
    tests.checkEqInt("Queue size after pops", 63, queue.size());
    queue.push(100);
    tests.checkEqInt("Queue remains FIFO after append", 37, queue.front());
    for (int i = 37; i <= 100; ++i) {
        tests.checkEqInt("Queue drains in order", i, queue.pop());
    }
    tests.check("Queue empty after drain", queue.empty());
    queue.push(8);
    queue.clear();
    tests.check("Queue clear", queue.empty());
}

static void testMinHeap(TestKit& tests) {
    MinHeap heap;
    heap.push(4, 2, 0);
    heap.push(1, 3, 0);
    heap.push(1, 1, 4);
    heap.push(1, 1, 2);
    tests.checkEqInt("MinHeap size", 4, heap.size());
    HeapItem first = heap.top();
    tests.checkEqInt("MinHeap top key", 1, first.key);
    tests.checkEqInt("MinHeap top tie by a", 1, first.a);
    tests.checkEqInt("MinHeap top tie by b", 2, first.b);

    HeapItem previous = heap.pop();
    while (!heap.empty()) {
        HeapItem current = heap.pop();
        tests.check("MinHeap pop order", !heapItemLess(current, previous));
        previous = current;
    }
    tests.check("MinHeap empty pop defaults", heap.pop().key == 0);
    heap.push(7, 0);
    heap.clear();
    tests.check("MinHeap clear", heap.empty());
}

static void testSort(TestKit& tests) {
    Vec<StableItem> values;
    StableItem items[] = {{3, 0}, {1, 1}, {2, 2}, {1, 3}, {3, 4}, {1, 5}};
    for (int i = 0; i < 6; ++i) {
        values.push(items[i]);
    }
    mergeSort(values, stableItemLess);
    tests.checkEqInt("mergeSort orders keys", 1, values[0].key);
    tests.checkEqInt("mergeSort preserves equal-key order one", 1, values[0].order);
    tests.checkEqInt("mergeSort preserves equal-key order two", 3, values[1].order);
    tests.checkEqInt("mergeSort preserves equal-key order three", 5, values[2].order);
    tests.checkEqInt("mergeSort handles final key", 3, values[5].key);
}

static void testGraph(TestKit& tests) {
    Graph graph;
    tests.checkEqInt("first vertex gets stable id zero", 0, graph.addVertex("A", 10.0f, 20.0f));
    graph.addVertex("B", 30.0f, 40.0f);
    graph.addVertex("C", 50.0f, 60.0f);
    graph.addVertex("D", 70.0f, 80.0f);

    tests.checkEqInt("first edge gets stable id zero", 0, graph.addEdge(0, 2, 5));
    graph.addEdge(0, 1, 3);
    graph.addEdge(0, 1, 2);
    graph.addEdge(2, 1, 4, 0, true);

    tests.checkEqInt("Graph vertex count", 4, graph.vertexCount());
    tests.checkEqInt("Graph edge count", 4, graph.edgeCount());
    tests.checkEqStr("Graph vertex label", "C", graph.vertex(2).label);
    tests.check("Undirected edge appears in both adjacency lists",
                graph.hasEdge(0, 2) && graph.hasEdge(2, 0));
    tests.check("Directed edge preserves direction",
                graph.hasEdge(2, 1) && !graph.hasEdge(1, 2));
    tests.checkEqInt("Parallel edges return first edge id", 1, graph.findEdge(0, 1));
    tests.checkEqInt("Adjacency sorted by destination then edge id", 1, graph.adj(0)[0].edgeId);
    tests.checkEqInt("Second parallel edge follows first", 2, graph.adj(0)[1].edgeId);
    tests.checkEqInt("Degree counts adjacency entries", 3, graph.degree(0));
    tests.checkEqInt("Directed out degree", 2, graph.outDegree(1));
    tests.checkEqInt("In degree includes directed incoming arcs", 3, graph.inDegree(1));
    tests.checkEqInt("Matrix entry respects direction", 0, graph.matrixEntry(1, 2));
    tests.checkEqInt("Matrix weight uses first matching edge", 3, graph.matrixWeight(0, 1));
    tests.checkEqInt("Missing matrix weight is zero", 0, graph.matrixWeight(0, 3));
    tests.check("Mixed graph is neither fully directed nor undirected",
                !graph.isFullyDirected() && !graph.isFullyUndirected());
    tests.checkEqInt("otherEnd returns opposite endpoint", 2, graph.otherEnd(0, 0));
    graph.addEdge(3, 0, -1, 0, true);
    tests.check("Graph detects negative edge weight", graph.hasNegativeWeight());

    TraceLog trace;
    trace.add("start");
    trace.add("finish");
    tests.checkEqInt("TraceLog size", 2, trace.size());
    tests.checkEqStr("TraceLog line", "finish", trace.line(1));
    trace.clear();
    tests.checkEqInt("TraceLog clear", 0, trace.size());

    IntList list;
    list.push(0);
    list.push(2);
    list.push(5);
    tests.checkEqStr("Integer list formatting", "[0, 2, 5]", intListToString(list));
    IntList labelIds;
    labelIds.push(0);
    labelIds.push(2);
    labelIds.push(3);
    tests.checkEqStr("Label list formatting", "[A, C, D]",
                     labelListToString(graph, labelIds));
    tests.checkEqStr("Formatted trace line", "edge 3: 7", fmt("edge %d: %d", 3, 7));
}

int main(int argc, char** argv) {
    TestKit tests("containers", argc, argv);
    testVec(tests);
    testQueue(tests);
    testMinHeap(tests);
    testSort(tests);
    testGraph(tests);
    return tests.finish();
}
