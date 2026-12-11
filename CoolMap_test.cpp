#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "UnorderedMap.h"

TEST_CASE("UnorderedMap: TypicalCase") {
    UnorderedMap mp;
    mp.insert("one", 1);
    mp.insert("two", 2);
    mp.insert("three", 3);
    CHECK(mp.size() == 3);
    CHECK(mp.contains("two") == true);
    CHECK(mp.get("two") == 2);
    mp.update("two", 22);
    CHECK(mp.get("two") == 22);
    mp.erase("two");
    CHECK(mp.contains("two") == false);
    CHECK(mp.size() == 2);
}

TEST_CASE("UnorderedMap: BoundaryCases_RehashAndBST") {
    UnorderedMap mp;
    char key[16];
    for (int i = 0; i < 25; i++) {
        key[0] = 'k';
        key[1] = '0' + (i / 10);
        key[2] = '0' + (i % 10);
        key[3] = '\0';
        mp.insert(key, i * 10);
    }
    CHECK(mp.size() == 25);
    CHECK(mp.get("k00") == 0);
    CHECK(mp.get("k15") == 150);
    CHECK(mp.get("k24") == 240);
    for (int i = 0; i < 20; i++) {
        key[0] = 'k';
        key[1] = '0' + (i / 10);
        key[2] = '0' + (i % 10);
        key[3] = '\0';
        mp.erase(key);
    }
    CHECK(mp.size() == 5);
    CHECK(mp.get("k24") == 240);
    mp.clear();
    CHECK(mp.size() == 0);
}

TEST_CASE("UnorderedMap: InvalidOperations") {
    UnorderedMap mp;
    CHECK_THROWS(mp.get("none"));
    CHECK_THROWS(mp.update("none", 1));
    CHECK_THROWS(mp.erase("none"));
}
