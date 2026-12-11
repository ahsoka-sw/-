#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "PriorityQueue.h"

TEST_CASE("PriorityQueue: TypicalCase") {
    PriorityQueue pq;
    pq.push(10);
    pq.push(50);
    pq.push(30);
    CHECK(pq.size() == 3);
    CHECK(pq.top() == 50);
    CHECK(pq.extractMax() == 50);
    CHECK(pq.top() == 30);
    CHECK(pq.size() == 2);
    pq.pop();
    CHECK(pq.top() == 10);
}

TEST_CASE("PriorityQueue: BoundaryCases_ResizeAndMerge") {
    PriorityQueue pq1;
    for (int i = 1; i <= 15; i++) {
        pq1.push(i);
    }
    CHECK(pq1.size() == 15);
    CHECK(pq1.top() == 15);
    PriorityQueue pq2;
    pq2.push(100);
    pq2.push(200);
    pq1.merge(pq2);
    CHECK(pq1.size() == 17);
    CHECK(pq1.top() == 200);
}

TEST_CASE("PriorityQueue: InvalidOperations") {
    PriorityQueue pq;
    CHECK(pq.empty() == true);
    CHECK_THROWS(pq.top());
    CHECK_THROWS(pq.pop());
    CHECK_THROWS(pq.extractMax());
}

