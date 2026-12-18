#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "SimpleUnorderedMap.h"

TEST_CASE("SimpleUnorderedMap: TypicalCase") {
    SimpleUnorderedMap mp;
    mp.insert("apple", 5);
    mp.insert("banana", 10);
    CHECK(mp.size() == 2);
    CHECK(mp.contains("apple") == true);
    CHECK(mp.contains("cherry") == false);
    CHECK(mp.get("apple") == 5);
    mp.update("apple", 20);
    CHECK(mp.get("apple") == 20);
    mp.erase("apple");
    CHECK(mp.contains("apple") == false);
    CHECK(mp.size() == 1);
}

TEST_CASE("SimpleUnorderedMap: BoundaryCases") {
    SimpleUnorderedMap mp;
    mp.insert("key", 1);
    mp.insert("key", 2); 
    CHECK(mp.size() == 1);
    CHECK(mp.get("key") == 2);
    mp.clear();
    CHECK(mp.size() == 0);
    CHECK(mp.contains("key") == false);
}

TEST_CASE("SimpleUnorderedMap: InvalidOperations") {
    SimpleUnorderedMap mp;
    CHECK_THROWS(mp.get("missing"));
    CHECK_THROWS(mp.update("missing", 10));
    CHECK_THROWS(mp.erase("missing"));
}
