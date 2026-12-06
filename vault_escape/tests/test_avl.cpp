#include "avltree.h"
#include "constants.h"
#include "testkit.h"

#include <initializer_list>

namespace {

void checkRotation(TestKit& test, std::initializer_list<int> values,
                   AvlRotation expectedRotation, int expectedRoot) {
    AvlTree tree;
    int inserted = 0;
    for (std::initializer_list<int>::const_iterator it = values.begin();
         it != values.end(); ++it) {
        test.check("insert rotation case key", tree.insert(*it));
        inserted = *it;
    }

    const int pivot = tree.firstUnbalancedAncestor(inserted);
    test.check("detect unbalanced ancestor", pivot != NONE);
    if (pivot == NONE) {
        return;
    }
    test.check("classify rotation", tree.rotationFor(pivot, inserted) ==
               expectedRotation);

    if (expectedRotation == AvlRotation::LL) {
        test.check("apply LL rotation", tree.rotateRight(pivot));
    } else if (expectedRotation == AvlRotation::RR) {
        test.check("apply RR rotation", tree.rotateLeft(pivot));
    } else if (expectedRotation == AvlRotation::LR) {
        test.check("apply LR child rotation",
                   tree.rotateLeft(tree.node(pivot).left));
        test.check("apply LR root rotation", tree.rotateRight(pivot));
    } else if (expectedRotation == AvlRotation::RL) {
        test.check("apply RL child rotation",
                   tree.rotateRight(tree.node(pivot).right));
        test.check("apply RL root rotation", tree.rotateLeft(pivot));
    }

    test.checkEqInt("balanced root value", expectedRoot,
                    tree.node(tree.root()).value);
    test.check("rotation preserves AVL balance", tree.isBalanced());
    test.checkEqInt("rotation preserves node count", 3, tree.size());
}

}

int main(int argc, char** argv) {
    TestKit test("avl", argc, argv);

    AvlTree empty;
    test.check("empty tree is balanced", empty.isBalanced());
    test.check("empty tree has no root", empty.root() == NONE);

    AvlTree duplicate;
    test.check("first insert succeeds", duplicate.insert(40));
    test.check("duplicate insert rejected", !duplicate.insert(40));
    test.checkEqInt("duplicate keeps one node", 1, duplicate.size());

    checkRotation(test, {30, 20, 10}, AvlRotation::LL, 20);
    checkRotation(test, {10, 20, 30}, AvlRotation::RR, 20);
    checkRotation(test, {30, 10, 20}, AvlRotation::LR, 20);
    checkRotation(test, {10, 30, 20}, AvlRotation::RL, 20);

    AvlTree subtree;
    const int subtreeValues[] = {50, 30, 70, 20, 40, 10, 25, 60, 80, 90};
    for (int value : subtreeValues) {
        test.check("insert subtree rotation key", subtree.insert(value));
    }
    const int pivot = subtree.node(subtree.root()).left;
    test.check("rotate non-root subtree", subtree.rotateRight(pivot));
    test.checkEqInt("rotation leaves tree root unchanged", 50,
                    subtree.node(subtree.root()).value);
    const int promoted = subtree.node(subtree.root()).left;
    const int rotatedPivot = subtree.node(promoted).right;
    test.checkEqInt("subtree reattached beneath original parent", 20,
                    subtree.node(promoted).value);
    test.checkEqInt("rotation preserves transferred subtree", 25,
                    subtree.node(subtree.node(rotatedPivot).left).value);
    test.check("non-root rotation preserves AVL balance", subtree.isBalanced());

    return test.finish();
}
