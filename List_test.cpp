#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "List.h"

TEST_CASE("List: TypicalCase") {
    List lst;
    lst.push_back(10);
    lst.push_back(20);
    lst.push_front(5);
    CHECK(lst.size() == 3);
    CHECK(lst.get(0) == 5);
    CHECK(lst.get(1) == 10);
    CHECK(lst.get(2) == 20);
    lst.pop_front();
    CHECK(lst.get(0) == 10);
    lst.pop_back();
    CHECK(lst.size() == 1);
    CHECK(lst.get(0) == 10);
}

TEST_CASE("List: BoundaryCases") {
    List lst;
    lst.push_front(99);
    CHECK(lst.size() == 1);
    CHECK(lst.get(0) == 99);
    lst.pop_back();
    CHECK(lst.size() == 0);
    lst.push_back(77);
    lst.pop_front();
    CHECK(lst.size() == 0);
}

TEST_CASE("List: InvalidOperations") {
    List lst;
    CHECK_THROWS(lst.pop_front());
    CHECK_THROWS(lst.pop_back());
    CHECK_THROWS(lst.get(0));
    lst.push_back(1);
    CHECK_THROWS(lst.get(-1));
    CHECK_THROWS(lst.get(1));
}

