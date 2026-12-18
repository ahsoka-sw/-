#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Heap.h"

TEST_CASE("Heap: TypicalCase") {
    Heap hp;
    hp.push(15);
    hp.push(40);
    hp.push(10);
    hp.push(30);
    CHECK(hp.size() == 4);
    CHECK(hp.top() == 40);
    hp.pop();
    CHECK(hp.top() == 30);
    CHECK(hp.size() == 3);
}

TEST_CASE("Heap: BoundaryCases") {
    Heap hp;
    CHECK(hp.empty() == true);
    hp.push(5);
    CHECK(hp.empty() == false);
    CHECK(hp.top() == 5);
    hp.pop();
    CHECK(hp.empty() == true);
    CHECK(hp.size() == 0);
}

TEST_CASE("Heap: InvalidOperations") {
    Heap hp;
    CHECK_THROWS(hp.pop());
    CHECK_THROWS(hp.top());
}
