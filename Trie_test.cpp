#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Trie.h"

TEST_CASE("Trie: TypicalCase") {
    Trie tr;
    tr.insert("apple");
    tr.insert("app");
    CHECK(tr.search("apple") == true);
    CHECK(tr.search("app") == true);
    CHECK(tr.search("ap") == false);
    CHECK(tr.startsWith("ap") == true);
    CHECK(tr.startsWith("bat") == false);
}

TEST_CASE("Trie: BoundaryCases") {
    Trie tr;
    CHECK(tr.search("a") == false);
    CHECK(tr.startsWith("a") == false);
    tr.insert("a");
    CHECK(tr.search("a") == true);
    CHECK(tr.startsWith("a") == true);
}

TEST_CASE("Trie: InvalidOperations") {
    Trie tr;
    CHECK_THROWS(tr.insert(""));
    CHECK_THROWS(tr.insert("Apple")); 
    CHECK_THROWS(tr.insert("app1")); 
    CHECK_THROWS(tr.search(""));
    CHECK_THROWS(tr.startsWith(""));
}

