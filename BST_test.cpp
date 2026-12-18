#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "BST.h"

TEST_CASE("BST: TypicalCase") {
    BST tree;
    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);
    CHECK(tree.find(50) == true);
    CHECK(tree.find(20) == true);
    CHECK(tree.find(99) == false);
    tree.erase(30);
    CHECK(tree.find(30) == false);
    CHECK(tree.find(20) == true);
    CHECK(tree.find(40) == true);
}

TEST_CASE("BST: BoundaryCases") {
    BST tree;
    CHECK(tree.find(10) == false);
    tree.insert(10);
    tree.insert(10); 
    CHECK(tree.find(10) == true);
    tree.erase(10); 
    CHECK(tree.find(10) == false);
}

TEST_CASE("BST: InvalidOperations") {
    BST tree;
    CHECK_THROWS(tree.erase(10));
    tree.insert(20);
    CHECK_THROWS(tree.erase(99));
}
